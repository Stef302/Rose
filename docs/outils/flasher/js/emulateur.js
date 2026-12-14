/* Rose Flasheur - interpréteur ARMv7-M Thumb (Cortex-M7) en JavaScript pur.
 *
 * Exécute une app NumWorks .nwa liée (ELF ARM 32 bits Thumb) dans le
 * navigateur : mémoire plate à régions, registres, drapeaux APSR, blocs IT,
 * et un aiguillage `svc` vers l'EADK simulée (eadk-sim.js).
 *
 * Aucune dépendance, aucun accès DOM : utilisable dans la page comme sous
 * Node. Le sous-ensemble d'instructions couvert est celui réellement présent
 * dans les .nwa Rose (voir docs/outils/flasher/tests_emulateur/), plus les
 * variantes proches des mêmes familles de codage ; toute autre instruction
 * lève une erreur explicite avec l'adresse et les demi-mots, jamais un faux
 * résultat.
 *
 * Encodages vérifiés contre llvm-mc (désassembleur de référence) et
 * l'exécution est comparée à qemu-arm par les tests.
 */
(function (root) {
  'use strict';

  /* ---------- mémoire plate à régions ---------- */

  class Memoire {
    constructor() {
      this.regions = []; // { base, taille, donnees: Uint8Array }
    }
    /* Ajoute une région (aucune fusion avec un recouvrement antérieur). */
    ajouter(base, taille, donnees) {
      base = base >>> 0;
      const d = donnees || new Uint8Array(taille);
      if (d.length !== taille) throw new Error('région mémoire : taille incohérente');
      this.regions = this.regions.filter((r) =>
        r.base + r.taille <= base || r.base >= base + taille);
      this.regions.push({ base, taille, donnees: d });
      this.regions.sort((a, b) => a.base - b.base);
      return d;
    }
    region(a) {
      const rs = this.regions;
      for (let i = 0; i < rs.length; i++) {
        const r = rs[i];
        if (a >= r.base && a < r.base + r.taille) return r;
      }
      return null;
    }
    octet(a) {
      const r = this.region(a >>> 0);
      return r ? r.donnees[(a >>> 0) - r.base] : 0;
    }
    demi(a) {
      a = a >>> 0;
      const r = this.region(a);
      if (r && a + 1 < r.base + r.taille) {
        const o = a - r.base;
        return r.donnees[o] | (r.donnees[o + 1] << 8);
      }
      return this.octet(a) | (this.octet(a + 1) << 8);
    }
    mot(a) {
      a = a >>> 0;
      const r = this.region(a);
      if (r && a + 3 < r.base + r.taille) {
        const o = a - r.base, d = r.donnees;
        return (d[o] | (d[o + 1] << 8) | (d[o + 2] << 16) | (d[o + 3] << 24)) >>> 0;
      }
      return (this.octet(a) | (this.octet(a + 1) << 8) |
        (this.octet(a + 2) << 16) | (this.octet(a + 3) << 24)) >>> 0;
    }
    ecrireOctet(a, v) {
      const r = this.region(a >>> 0);
      if (r) r.donnees[(a >>> 0) - r.base] = v & 0xFF;
    }
    ecrireDemi(a, v) {
      a = a >>> 0;
      const r = this.region(a);
      if (r && a + 1 < r.base + r.taille) {
        const o = a - r.base;
        r.donnees[o] = v & 0xFF; r.donnees[o + 1] = (v >> 8) & 0xFF;
        return;
      }
      this.ecrireOctet(a, v); this.ecrireOctet(a + 1, v >> 8);
    }
    ecrireMot(a, v) {
      a = a >>> 0;
      const r = this.region(a);
      if (r && a + 3 < r.base + r.taille) {
        const o = a - r.base, d = r.donnees;
        d[o] = v & 0xFF; d[o + 1] = (v >> 8) & 0xFF;
        d[o + 2] = (v >> 16) & 0xFF; d[o + 3] = (v >> 24) & 0xFF;
        return;
      }
      this.ecrireOctet(a, v); this.ecrireOctet(a + 1, v >> 8);
      this.ecrireOctet(a + 2, v >> 16); this.ecrireOctet(a + 3, v >> 24);
    }
    lireOctets(a, n) {
      const out = new Uint8Array(n);
      for (let i = 0; i < n; i++) out[i] = this.octet(a + i);
      return out;
    }
    ecrireOctets(a, d) {
      for (let i = 0; i < d.length; i++) this.ecrireOctet(a + i, d[i]);
    }
  }

  /* signe-étend v sur `bits` bits */
  function sx(v, bits) {
    const s = 32 - bits;
    return (v << s) >> s;
  }

  /* ARMv7-M ThumbExpandImm.
   * unrot = 0 : imm8 tel quel.
   * unrot = 1..3 : imm8 recopié sur deux ou quatre octets (mesuré sur
   *   llvm-mc ET qemu : « cmp.w r0, #-1 » = 0xF1B0 0x3FFF -> 0xFFFFFFFF).
   * unrot >= 4 : rotation droite de 0x80|imm8<6:0> de 2*unrot + imm8<7>. */
  function thumbExpandImm(unrot, imm8) {
    if (unrot === 0) return imm8;
    if (unrot === 1) return Math.imul(imm8, 0x00010001) | 0;
    if (unrot === 2) return Math.imul(imm8, 0x01000100) | 0;
    if (unrot === 3) return Math.imul(imm8, 0x01010101) | 0;
    const v = (0x80 | (imm8 & 0x7F)) >>> 0;
    const n = (2 * unrot + (imm8 >> 7)) & 31;
    return n === 0 ? v | 0 : (((v >>> n) | (v << (32 - n))) | 0);
  }

  /* ---------- processeur ---------- */

  class Thumb {
    constructor(memoire) {
      this.m = memoire || new Memoire();
      this.r = new Int32Array(16);
      this.N = 0; this.Z = 0; this.C = 0; this.V = 0;
      this.itstate = 0;
      this.svc = null;           // function(numero, cpu)
      this.erreur = null;
      this.instructions = 0;
      this.attente = false;       // l'EADK a suspendu l'exécution (événement)
      this.pileLimite = 0;       // borne basse de la pile (garde de 32 Kio)
      this.traceSvc = null;      // function(numero) pour les tests
    }

    /* Charge un binaire plat d'app .nwa (en-tête .eadk_app_info à `flashBase`)
     * et prépare la RAM. Si opts.entree est absent, l'offset d'entrée est lu
     * dans l'en-tête (mot 20). */
    chargerBinaire(binaire, opts) {
      const o = opts || {};
      const flashBase = o.flashBase !== undefined ? o.flashBase : 0x90000000;
      const ramBase = o.ramBase !== undefined ? o.ramBase : 0x24000000;
      const ramTaille = o.ramTaille !== undefined ? o.ramTaille : 0x50000;
      const flashTaille = o.flashTaille !== undefined ? o.flashTaille : Math.max(binaire.length, 1);
      const flash = new Uint8Array(flashTaille);
      flash.set(binaire);
      this.m.ajouter(flashBase, flashTaille, flash);
      this.m.ajouter(ramBase, ramTaille, new Uint8Array(ramTaille));
      this.ramBase = ramBase; this.ramTaille = ramTaille;
      this.flashBase = flashBase;
      /* Pile de 32 Kio, région SÉPARÉE de la RAM de l'app : sur la
       * calculatrice, la pile userland de l'EADK n'est pas dans la fenêtre
       * RAM allouée à l'app (le tas de l'app peut utiliser toute la fenêtre,
       * _heap_end = ORIGIN(RAM) + LENGTH(RAM) dans le script de link). */
      const pileBase = o.pileBase !== undefined ? o.pileBase : 0x20000000;
      const pileTaille = o.pileTaille !== undefined ? o.pileTaille : 0x8000;
      this.m.ajouter(pileBase, pileTaille, new Uint8Array(pileTaille));
      this.r[13] = (pileBase + pileTaille) >>> 0;
      this.pileLimite = pileBase >>> 0;
      let entree = o.entree;
      if (entree === undefined) {
        const magie = this.m.mot(flashBase);
        entree = magie === 0xDEC0BEBA
          ? (flashBase + this.m.mot(flashBase + 20)) >>> 0
          : flashBase;
      }
      this.r[15] = entree >>> 0;
      this.r[15] &= ~1;
      return this;
    }

    /* Charge un ELF exécutable (segments PT_LOAD), pour les bancs de test. */
    chargerELF(elf, opts) {
      if (elf[0] !== 0x7F || elf[1] !== 0x45 || elf[2] !== 0x4C || elf[3] !== 0x46) {
        throw new Error('ce fichier n\'est pas un ELF');
      }
      const o = opts || {};
      const dv = new DataView(elf.buffer, elf.byteOffset, elf.byteLength);
      const entree = dv.getUint32(24, true);
      const phoff = dv.getUint32(28, true);
      const phentsize = dv.getUint16(42, true);
      const phnum = dv.getUint16(44, true);
      for (let i = 0; i < phnum; i++) {
        const ph = phoff + i * phentsize;
        if (dv.getUint32(ph, true) !== 1) continue; // PT_LOAD
        const offset = dv.getUint32(ph + 4, true);
        const vaddr = dv.getUint32(ph + 8, true);
        const filesz = dv.getUint32(ph + 16, true);
        const memsz = dv.getUint32(ph + 20, true);
        const d = new Uint8Array(Math.max(memsz, 1));
        d.set(elf.subarray(offset, offset + filesz), 0);
        this.m.ajouter(vaddr, d.length, d);
      }
      /* pile : 1 Mio dans un espace dédié */
      const pileBase = o.pileBase !== undefined ? o.pileBase : 0x40000000;
      const pileTaille = o.pileTaille !== undefined ? o.pileTaille : 0x100000;
      this.m.ajouter(pileBase, pileTaille, new Uint8Array(pileTaille));
      this.r[13] = (pileBase + pileTaille - 0x1000) >>> 0;
      this.pileLimite = (pileBase + pileTaille - 0x8000) >>> 0;
      this.r[15] = entree & ~1;
      return this;
    }

    /* Écrit le PC en marquant un saut explicite (pour ne pas écraser la
     * cible d'un branchement qui tombe sur l'instruction suivante). */
    sauter(valeur) { this.r[15] = valeur | 0; this.saute = true; }

    /* --- drapeaux --- */
    setNZ(v) { this.N = (v >> 31) & 1; this.Z = v === 0 ? 1 : 0; }

    cond(c) {
      switch (c) {
        case 0: return this.Z === 1;
        case 1: return this.Z === 0;
        case 2: return this.C === 1;
        case 3: return this.C === 0;
        case 4: return this.N === 1;
        case 5: return this.N === 0;
        case 6: return this.V === 1;
        case 7: return this.V === 0;
        case 8: return this.C === 1 && this.Z === 0;
        case 9: return this.C === 0 || this.Z === 1;
        case 10: return this.N === this.V;
        case 11: return this.N !== this.V;
        case 12: return this.Z === 0 && this.N === this.V;
        case 13: return this.Z === 1 || this.N !== this.V;
        default: return true;
      }
    }

    /* --- ALU avec drapeaux --- */
    add(a, b, c, setFlags) {
      const s = (a >>> 0) + (b >>> 0) + c;
      const res = s | 0;
      if (setFlags) {
        this.N = (res >> 31) & 1;
        this.Z = res === 0 ? 1 : 0;
        this.C = s > 0xFFFFFFFF ? 1 : 0;
        this.V = (((a ^ res) & (b ^ res)) >>> 31) & 1;
      }
      return res;
    }
    sub(a, b, c, setFlags) {
      const s = (a >>> 0) - (b >>> 0) - c;
      const res = s | 0;
      if (setFlags) {
        this.N = (res >> 31) & 1;
        this.Z = res === 0 ? 1 : 0;
        this.C = s >= 0 ? 1 : 0;
        this.V = (((a ^ b) & (a ^ res)) >>> 31) & 1;
      }
      return res;
    }
    lsl(v, n, setFlags) {
      if (n === 0) return v;
      if (setFlags) { this.C = (v >>> (32 - n)) & 1; this.setNZ(v << n); }
      return v << n;
    }
    lsr(v, n, setFlags) {
      if (n === 0) return v;
      if (setFlags) { this.C = (v >>> (n - 1)) & 1; this.setNZ(v >>> n); }
      return v >>> n;
    }
    asr(v, n, setFlags) {
      if (n === 0) return v;
      if (setFlags) { this.C = (v >>> (n - 1)) & 1; this.setNZ(v >> n); }
      return v >> n;
    }
    ror(v, n, setFlags) {
      const m = n & 31;
      if (n === 0) return v;
      const res = m === 0 ? v : ((v >>> m) | (v << (32 - m)));
      if (setFlags) { this.C = (res >>> 31) & 1; this.setNZ(res); }
      return res;
    }

    /* Décalage par type (0 LSL, 1 LSR, 2 ASR, 3 ROR) - forme registre. */
    decaler(type, v, n, setFlags) {
      n &= 0xFF;
      if (type === 0) {
        if (n === 0) return v;
        if (n < 32) return this.lsl(v, n, setFlags);
        if (setFlags) { this.C = n === 32 ? (v & 1) : 0; this.setNZ(0); }
        return 0;
      }
      if (type === 1) {
        if (n === 0) return v;
        if (n < 32) return this.lsr(v, n, setFlags);
        if (setFlags) { this.C = n === 32 ? ((v >>> 31) & 1) : 0; this.setNZ(0); }
        return 0;
      }
      if (type === 2) {
        if (n === 0) return v;
        if (n < 32) return this.asr(v, n, setFlags);
        if (setFlags) { this.C = (v >>> 31) & 1; this.setNZ(v >> 31); }
        return v >> 31;
      }
      const m = n & 31;
      if (n === 0) return v;
      if (m === 0) { if (setFlags) { this.C = (v >>> 31) & 1; this.setNZ(v); } return v; }
      return this.ror(v, m, setFlags);
    }

    /* --- exécution --- */
    pas() {
      const a = this.r[15] >>> 0;
      const hw = this.m.demi(a);
      this.r[15] = (a + 4) | 0;
      let taille = 2;
      let itCond = 14;
      let enIT = false;
      if (this.itstate) {
        enIT = true;
        itCond = (this.itstate >> 4) & 0xF;
      }
      this.dansIT = enIT;
      this.saute = false;
      try {
        if ((hw >> 11) >= 0b11101) {
          taille = 4;
          const hw2 = this.m.demi(a + 2);
          if (!enIT || this.cond(itCond)) this.exec32(hw, hw2, a);
        } else if (!enIT || this.cond(itCond)) {
          this.exec16(hw, a);
        }
      } catch (e) {
        if (!this.erreur) {
          this.erreur = {
            message: String(e && e.message ? e.message : e),
            adresse: a, hw, itstate: this.itstate,
          };
        }
        throw e;
      } finally {
        this.dansIT = false;
        if (enIT) {
          if ((this.itstate & 7) === 0) this.itstate = 0;
          else this.itstate = (this.itstate & 0xE0) | ((this.itstate << 1) & 0x1F);
        }
        if (!this.saute) this.r[15] = (a + taille) | 0;
      }
      this.instructions++;
    }

    /* Exécute au plus n instructions ; s'arrête si l'EADK suspend (attente) ou
     * si arret() devient vrai. Renvoie le nombre d'instructions faites. */
    executer(n, arret) {
      let i = 0;
      this.attente = false;
      while (i < n) {
        if (arret && arret()) break;
        this.pas();
        i++;
        if (this.attente) break;
      }
      return i;
    }

    /* Garde de pile : appelée par les empilements. */
    verifierPile(nouveauSp) {
      if (this.pileLimite && (nouveauSp >>> 0) < this.pileLimite) {
        throw new Error('débordement de pile (SP 0x' + (nouveauSp >>> 0).toString(16) +
          ' sous 0x' + this.pileLimite.toString(16) + ')');
      }
    }

    /* ---------- 16 bits ---------- */
    exec16(hw, a) {
      const r = this.r;
      /* Dans un bloc IT, le S implicite des instructions 16 bits est ignoré
       * (les drapeaux ne changent pas), sauf pour cmp/cmn/tst/teq. */
      const sf = this.dansIT ? 0 : 1;
      /* 000xx : décalages immédiats / add-sub registre */
      if ((hw & 0xE000) === 0x0000) {
        const op = (hw >> 11) & 3;
        const rd = hw & 7;
        if (op < 3) {
          const rm = (hw >> 3) & 7;
          let n = (hw >> 6) & 0x1F;
          if (op === 0) r[rd] = this.lsl(r[rm], n, !!sf);
          else if (op === 1) { if (n === 0) n = 32; r[rd] = this.lsr(r[rm], n, !!sf); }
          else { if (n === 0) n = 32; r[rd] = this.asr(r[rm], n, !!sf); }
          return;
        }
        /* 00011 : ADD/SUB (reg) : 0001 10S Rm Rn Rd */
        if ((hw & 0xFC00) === 0x1800) {
          const rn = (hw >> 3) & 7, rm = (hw >> 6) & 7;
          if (hw & 0x0200) r[rd] = this.sub(r[rn], r[rm], 0, !!sf);
          else r[rd] = this.add(r[rn], r[rm], 0, !!sf);
          return;
        }
        /* 0001 11 : ADD/SUB imm3 : 0001 11S0 imm3 Rn Rd */
        const rn3 = (hw >> 3) & 7, imm3 = (hw >> 6) & 7;
        if (hw & 0x0200) r[rd] = this.sub(r[rn3], imm3, 0, !!sf);
        else r[rd] = this.add(r[rn3], imm3, 0, !!sf);
        return;
      }
      /* 001xx : MOV/CMP/ADD/SUB imm8 */
      if ((hw & 0xE000) === 0x2000) {
        const sous = (hw >> 11) & 3;
        const v = hw & 0xFF;
        const rd8 = (hw >> 8) & 7;
        if (sous === 0) { r[rd8] = v; if (sf) this.setNZ(v); }
        else if (sous === 1) { this.sub(r[rd8], v, 0, true); }
        else if (sous === 2) { r[rd8] = this.add(r[rd8], v, 0, !!sf); }
        else { r[rd8] = this.sub(r[rd8], v, 0, !!sf); }
        return;
      }
      /* 010000 : ALU registre : 0100 00 op Rm Rdn */
      if ((hw & 0xFC00) === 0x4000) {
        const op = (hw >> 6) & 0xF;
        const dn = hw & 7, rm = (hw >> 3) & 7;
        const sfA = (op === 8 || op === 10 || op === 11) ? 1 : sf;
        switch (op) {
          case 0x0: r[dn] = r[dn] & r[rm]; if (sfA) this.setNZ(r[dn]); break;
          case 0x1: r[dn] = r[dn] ^ r[rm]; if (sfA) this.setNZ(r[dn]); break;
          case 0x2: r[dn] = this.lsl(r[dn], r[rm] & 0xFF, !!sfA); break;
          case 0x3: r[dn] = this.lsr(r[dn], (r[rm] & 0xFF) || 32, !!sfA); break;
          case 0x4: r[dn] = this.asr(r[dn], (r[rm] & 0xFF) || 32, !!sfA); break;
          case 0x5: r[dn] = this.add(r[dn], r[rm], this.C, !!sfA); break;
          case 0x6: r[dn] = this.sub(r[dn], r[rm], this.C, !!sfA); break;
          case 0x7: r[dn] = this.ror(r[dn], r[rm] & 0xFF, !!sfA); break;
          case 0x8: this.setNZ(r[dn] & r[rm]); break;
          case 0x9: r[dn] = this.sub(0, r[rm], 0, !!sfA); break;
          case 0xA: this.sub(r[dn], r[rm], 0, true); break;
          case 0xB: this.add(r[dn], r[rm], 0, true); break;
          case 0xC: r[dn] = r[dn] | r[rm]; if (sfA) this.setNZ(r[dn]); break;
          case 0xD: r[dn] = Math.imul(r[dn], r[rm]); if (sfA) this.setNZ(r[dn]); break;
          case 0xE: r[dn] = r[dn] & ~r[rm]; if (sfA) this.setNZ(r[dn]); break;
          case 0xF: r[dn] = ~r[rm]; if (sfA) this.setNZ(r[dn]); break;
        }
        return;
      }
      /* 010001 : registres spéciaux / BX / BLX */
      if ((hw & 0xFC00) === 0x4400) {
        const op = (hw >> 8) & 3;
        const rdn = (hw & 7) | ((hw >> 4) & 8);
        const rm = (hw >> 3) & 0xF;
        const vdn = r[rdn] >>> 0, vm = r[rm] >>> 0;
        if (op === 0) {
          const res = this.add(vdn, vm, 0, false);
          if (rdn === 15) this.sauter(res & ~1);
          else r[rdn] = res;
        } else if (op === 1) {
          this.sub(vdn, vm, 0, true);
        } else if (op === 2) {
          if (rdn === 15) this.sauter(vm & ~1);
          else r[rdn] = vm;
        } else {
          if (hw & 0x0080) { // BLX
            if (vm & 1) { r[14] = ((a + 2) | 1) | 0; this.sauter(vm & ~1); }
            else throw new Error('BLX vers ARM (état non Thumb) non supporté');
          } else {
            this.sauter(vm & ~1);
          }
        }
        return;
      }
      /* 01001 : LDR littéral */
      if ((hw & 0xF800) === 0x4800) {
        const rt = (hw >> 8) & 7;
        const adr = (((a + 4) & ~3) + ((hw & 0xFF) << 2)) >>> 0;
        r[rt] = this.m.mot(adr) | 0;
        return;
      }
      /* 0101xx : LDR/STR registre offset */
      if ((hw & 0xF000) === 0x5000) {
        const op = (hw >> 9) & 7;
        const rm = (hw >> 6) & 7, rn = (hw >> 3) & 7, rt = hw & 7;
        const adr = (r[rn] + r[rm]) >>> 0;
        switch (op) {
          case 0: this.m.ecrireMot(adr, r[rt]); break;
          case 1: this.m.ecrireDemi(adr, r[rt]); break;
          case 2: this.m.ecrireOctet(adr, r[rt]); break;
          case 3: r[rt] = sx(this.m.octet(adr), 8); break;
          case 4: r[rt] = this.m.mot(adr) | 0; break;
          case 5: r[rt] = this.m.demi(adr); break;
          case 6: r[rt] = this.m.octet(adr); break;
          case 7: r[rt] = sx(this.m.demi(adr), 16); break;
        }
        return;
      }
      /* 0110x/0111x/1000x : LDR/STR imm5 (mot/octet/demi) */
      if ((hw & 0xE000) === 0x6000 || (hw & 0xF000) === 0x8000) {
        const code = (hw >> 12) & 7; // 6 = mot, 7 = octet, 0 = demi
        const l = (hw >> 11) & 1;
        const imm = (hw >> 6) & 0x1F;
        const rn = (hw >> 3) & 7, rt = hw & 7;
        if (code === 7) {
          const adr = (r[rn] + imm) >>> 0;
          if (l) r[rt] = this.m.octet(adr); else this.m.ecrireOctet(adr, r[rt]);
        } else if (code === 0) {
          const adr = (r[rn] + (imm << 1)) >>> 0;
          if (l) r[rt] = this.m.demi(adr); else this.m.ecrireDemi(adr, r[rt]);
        } else {
          const adr = (r[rn] + (imm << 2)) >>> 0;
          if (l) r[rt] = this.m.mot(adr) | 0; else this.m.ecrireMot(adr, r[rt]);
        }
        return;
      }
      /* 1001x : SP relatif */
      if ((hw & 0xF000) === 0x9000) {
        const l = (hw >> 11) & 1;
        const rt = (hw >> 8) & 7;
        const adr = (r[13] + ((hw & 0xFF) << 2)) >>> 0;
        if (l) r[rt] = this.m.mot(adr) | 0; else this.m.ecrireMot(adr, r[rt]);
        return;
      }
      /* 1010x : ADR / ADD SP */
      if ((hw & 0xF000) === 0xA000) {
        const sp = (hw >> 11) & 1;
        const rd = (hw >> 8) & 7;
        const imm = (hw & 0xFF) << 2;
        if (sp) r[rd] = (r[13] + imm) >>> 0;
        else r[rd] = (((a + 4) & ~3) + imm) >>> 0;
        return;
      }
      /* 1011 : divers */
      if ((hw & 0xF000) === 0xB000) {
        this.exec16_misc(hw, a);
        return;
      }
      /* 1100x : LDM/STM */
      if ((hw & 0xF000) === 0xC000) {
        const l = (hw >> 11) & 1;
        const rn = (hw >> 8) & 7;
        let adr = r[rn] >>> 0;
        for (let i = 0; i < 8; i++) {
          if (hw & (1 << i)) {
            if (l) r[i] = this.m.mot(adr) | 0;
            else this.m.ecrireMot(adr, r[i]);
            adr = (adr + 4) >>> 0;
          }
        }
        r[rn] = adr;
        return;
      }
      /* 1101 : condition / UDF / SVC */
      if ((hw & 0xF000) === 0xD000) {
        const c = (hw >> 8) & 0xF;
        if (c === 0xE) {
          if ((hw & 0xFF00) === 0xDE00) throw new Error('UDF');
          if ((hw & 0xFF00) === 0xDF00) { this.faireSvc(hw & 0xFF); return; }
          throw new Error('encodage 1101 1110 inconnu');
        }
        if (c === 0xF) { this.faireSvc(hw & 0xFF); return; }
        if (this.cond(c)) {
          const off = sx(hw & 0xFF, 8) << 1;
          this.sauter((((a + 4) + off) | 0) & ~1);
        }
        return;
      }
      /* 11100 : B */
      if ((hw & 0xF800) === 0xE000) {
        const off = sx(hw & 0x7FF, 11) << 1;
        this.sauter((((a + 4) + off) | 0) & ~1);
        return;
      }
      throw new Error('instruction Thumb 16 non supportée 0x' + hw.toString(16));
    }

    exec16_misc(hw, a) {
      const r = this.r;
      /* 1011 0000 : ADD/SUB SP imm7 */
      if ((hw & 0xFF00) === 0xB000) {
        const sub = (hw >> 7) & 1;
        const imm = (hw & 0x7F) << 2;
        r[13] = sub ? (r[13] - imm) >>> 0 : (r[13] + imm) >>> 0;
        if (sub) this.verifierPile(r[13]);
        return;
      }
      /* 1011 00 i 1 imm5 : CBZ/CBNZ (imm6 = i:imm5) */
      if ((hw & 0xF500) === 0xB100) {
        const nz = (hw >> 11) & 1;
        const rn = hw & 7;
        const imm6 = (((hw >> 9) & 1) << 5) | ((hw >> 3) & 0x1F);
        const off = imm6 << 1;
        const v = r[rn];
        if ((v !== 0) === (nz === 1)) this.sauter((((a + 4) + off) | 0) & ~1);
        return;
      }
      /* 1011 0010 : extend 16 bits */
      if ((hw & 0xFF00) === 0xB200) {
        const op = (hw >> 6) & 3, rn = (hw >> 3) & 7, rd = hw & 7;
        const v = r[rn];
        if (op === 0) r[rd] = sx(v & 0xFFFF, 16);
        else if (op === 1) r[rd] = sx(v & 0xFF, 8);
        else if (op === 2) r[rd] = v & 0xFFFF;
        else r[rd] = v & 0xFF;
        return;
      }
      /* 1011 0101 : REV / REV16 / REVSH */
      if ((hw & 0xFF00) === 0xBA00) {
        const op = (hw >> 6) & 3, rn = (hw >> 3) & 7, rd = hw & 7;
        const v = r[rn] >>> 0;
        if (op === 0) r[rd] = (((v & 0xFF) << 24) | ((v & 0xFF00) << 8) | ((v >>> 8) & 0xFF00) | (v >>> 24)) | 0;
        else if (op === 1) r[rd] = ((((v & 0xFF) << 8) | ((v >>> 8) & 0xFF)) |
          ((((v >>> 16) & 0xFF) << 24) | (((v >>> 24) & 0xFF) << 16))) | 0;
        else if (op === 3) r[rd] = sx(((v & 0xFF) << 8) | ((v >>> 8) & 0xFF), 16);
        else throw new Error('REV op 2 invalide');
        return;
      }
      /* 1011 010x / 1011 110x : PUSH / POP */
      if ((hw & 0xFE00) === 0xB400 || (hw & 0xFE00) === 0xBC00) {
        const l = (hw >> 11) & 1;
        const liste = hw & 0xFF;
        const extra = (hw >> 8) & 1;
        let n = 0;
        for (let i = 0; i < 8; i++) if (liste & (1 << i)) n++;
        if (extra) n++;
        let sp = r[13] >>> 0;
        if (!l) {
          sp = (sp - 4 * n) >>> 0;
          this.verifierPile(sp);
          let p = sp;
          for (let i = 0; i < 8; i++) if (liste & (1 << i)) { this.m.ecrireMot(p, r[i]); p = (p + 4) >>> 0; }
          if (extra) this.m.ecrireMot(p, r[14]);
        } else {
          let p = sp;
          for (let i = 0; i < 8; i++) if (liste & (1 << i)) { r[i] = this.m.mot(p) | 0; p = (p + 4) >>> 0; }
          if (extra) { this.sauter(this.m.mot(p) & ~1); p = (p + 4) >>> 0; }
          sp = p;
        }
        r[13] = sp;
        return;
      }
      /* 1011 1111 : IT / indices */
      if ((hw & 0xFF00) === 0xBF00) {
        const cond = (hw >> 4) & 0xF;
        if (cond === 0xF) return; // hint (NOP, YIELD...)
        const masque = hw & 0xF;
        if (masque === 0) { this.itstate = 0; return; }
        this.itstate = (cond << 4) | masque;
        return;
      }
      /* 1011 0110 : SETEND / CPS */
      if ((hw & 0xFFE0) === 0xB660) return;
      throw new Error('instruction Thumb 16 (misc) non supportée 0x' + hw.toString(16));
    }

    faireSvc(numero) {
      if (this.traceSvc) this.traceSvc(numero);
      if (!this.svc) throw new Error('svc ' + numero + ' sans gestionnaire');
      this.svc(numero, this);
    }

    /* ---------- 32 bits ---------- */
    exec32(hw1, hw2, a) {
      /* données (registre décalé) */
      if ((hw1 & 0xFE00) === 0xEA00) return this.opDonneesRegistre(hw1, hw2, a);
      /* multi-registres / double / table */
      if ((hw1 & 0xFE00) === 0xE800 || (hw1 & 0xFE00) === 0xE900) return this.opMulti(hw1, hw2, a);
      /* immédiats (hw2[15] = 0) */
      if ((hw1 & 0xF800) === 0xF000 && (hw2 & 0x8000) === 0) {
        if ((hw1 & 0x0200) === 0) return this.opImmediatModifie(hw1, hw2, a);
        return this.opImmediatBinaire(hw1, hw2, a);
      }
      /* divers/branches (hw2[15] = 1) */
      if ((hw1 & 0xF800) === 0xF000 && (hw2 & 0x8000)) {
        /* MRS / MSR / indices : 1111 0011 111x / 1111 0011 100x / 1111 0011 101x */
        if ((hw1 & 0xFFF0) === 0xF3E0) { // MRS
          const rd = (hw2 >> 8) & 15;
          this.r[rd] = 0; // pas de système simulé : APSR/primitives à 0
          return;
        }
        if ((hw1 & 0xFFF0) === 0xF380 || (hw1 & 0xFFF0) === 0xF390) return; // MSR : no-op
        if ((hw1 & 0xFFF0) === 0xF3A0) return; // hints (NOP.W, YIELD, WFE...)
        return this.opBranche(hw1, hw2, a);
      }
      /* chargement/stockage simple */
      if ((hw1 & 0xFE00) === 0xF800) return this.opChargeSimple(hw1, hw2, a);
      /* données (registre) : décalages, extension, CLZ, multiplications */
      if ((hw1 & 0xFE00) === 0xFA00 || (hw1 & 0xFF00) === 0xFB00) {
        return this.opDonneesRegistre2(hw1, hw2, a);
      }
      throw new Error('instruction Thumb-2 non supportée ' +
        hw1.toString(16) + ' ' + hw2.toString(16));
    }

    /* 1110 1010 op S Rn | 0 imm3 Rd imm2 type Rm */
    opDonneesRegistre(hw1, hw2, a) {
      const r = this.r;
      const op = (hw1 >> 5) & 0xF;
      const s = (hw1 >> 4) & 1;
      const rn = hw1 & 15;
      const rd = (hw2 >> 8) & 15;
      const imm3 = (hw2 >> 12) & 7, imm2 = (hw2 >> 6) & 3, type = (hw2 >> 4) & 3;
      const rm = hw2 & 15;
      const nShift = (imm3 << 2) | imm2;
      /* décalage immédiat : 1110 1010 0 1? 1111 ... (op = 0010, Rn = 1111) */
      if (op === 2 && rn === 15) {
        if (type === 3 && imm2 === 0) { // RRX
          const v = r[rm] >>> 0;
          const res = ((this.C << 31) | (v >>> 1)) | 0;
          this.C = v & 1;
          if (s) this.setNZ(res);
          r[rd] = res;
          return;
        }
        const n = type === 0 ? nShift : (nShift === 0 ? 32 : nShift);
        r[rd] = this.decaler(type, r[rm] >>> 0, n, !!s);
        return;
      }
      const vn = rn === 15 ? (a + 4) >>> 0 : r[rn] >>> 0;
      const vm = this.decaler(type, r[rm] >>> 0, nShift, false);
      let res;
      switch (op) {
        case 0: res = vn & vm; break;                 // AND / TST
        case 1: res = vn & ~vm; break;                // BIC
        case 2: res = vn | vm; break;                 // ORR
        case 3: res = rn === 15 ? ~vm : (vn | ~vm); break; // ORN / MVN
        case 4: res = vn ^ vm; break;                 // EOR / TEQ
        case 6: {                                     // PKH
          const tb = (hw2 >> 5) & 1;
          if (tb) {
            const dec = this.asr(r[rm] >>> 0, nShift || 32, false);
            res = ((vn & 0xFFFF0000) | ((dec >>> 0) & 0xFFFF)) | 0;
          } else {
            const dec = this.lsl(r[rm] >>> 0, nShift, false);
            res = ((vn & 0xFFFF) | ((dec >>> 0) & 0xFFFF0000)) | 0;
          }
          r[rd] = res;
          return;
        }
        case 8: res = this.add(vn, vm, 0, !!s); break;    // ADD / CMN
        case 10: res = this.add(vn, vm, this.C, !!s); break; // ADC
        case 11: res = this.sub(vn, vm, this.C ? 0 : 1, !!s); break; // SBC
        case 13: res = this.sub(vn, vm, 0, !!s); break;   // SUB / CMP
        case 14: res = this.sub(vm, vn, 0, !!s); break;    // RSB
        default: throw new Error('op donnée 32 registre ' + op + ' non supporté');
      }
      if (rd === 15) {
        if (!s) this.sauter(res & ~1);
        else if (op === 0 || op === 4) this.setNZ(res); // TST / TEQ
      } else {
        r[rd] = res;
        if (s && (op === 0 || op === 1 || op === 2 || op === 3 || op === 4)) this.setNZ(res);
      }
    }

    /* 1110 100x ... : LDM/STM, LDRD/STRD, TBB/TBH */
    opMulti(hw1, hw2, a) {
      const r = this.r;
      /* TBB/TBH : 1110 1000 1101 Rn | 1111 0000 00H0 Rt imm5 */
      if ((hw1 & 0xFFF0) === 0xE8D0 && (hw2 & 0xFFE0) === 0xF000) {
        const rn = hw1 & 15;
        const h = (hw2 >> 4) & 1, rt = hw2 & 15;
        const imm5 = (hw2 >> 5) & 0x1F;
        const base = ((r[rn] >>> 0) + ((r[rt] >>> 0) << h) + (imm5 << h)) >>> 0;
        const idx = h ? this.m.demi(base) : this.m.octet(base);
        this.sauter((((a + 4) + (idx << 1)) | 0) & ~1);
        return;
      }
      /* LDRD/STRD : 1110 100 P U 1 W L Rn | Rt Rt2 imm8 */
      if ((hw1 & 0xFE40) === 0xE840) {
        const p = (hw1 >> 8) & 1, u = (hw1 >> 7) & 1, w = (hw1 >> 5) & 1, l = (hw1 >> 4) & 1;
        const rn = hw1 & 15;
        const rt = (hw2 >> 12) & 15, rt2 = (hw2 >> 8) & 15;
        const imm = (hw2 & 0xFF) << 2;
        const base = rn === 15 ? ((a + 4) & ~3) >>> 0 : r[rn] >>> 0;
        const delta = u ? imm : -imm;
        const adr = p ? ((base + delta) >>> 0) : base;
        if (l) {
          r[rt] = this.m.mot(adr) | 0;
          r[rt2] = this.m.mot((adr + 4) >>> 0) | 0;
        } else {
          this.m.ecrireMot(adr, r[rt]);
          this.m.ecrireMot((adr + 4) >>> 0, r[rt2]);
        }
        if (w || !p) r[rn] = (base + delta) >>> 0;
        return;
      }
      /* LDM/STM (dont PUSH.W/POP.W) : 1110 100 P U 0 W L Rn */
      if ((hw1 & 0xFE40) === 0xE800) {
        const p = (hw1 >> 8) & 1, u = (hw1 >> 7) & 1, w = (hw1 >> 5) & 1, l = (hw1 >> 4) & 1;
        const rn = hw1 & 15;
        let n = 0;
        for (let i = 0; i < 16; i++) if (hw2 & (1 << i)) n++;
        const base = rn === 15 ? ((a + 4) & ~3) >>> 0 : r[rn] >>> 0;
        const delta = u ? 4 * n : -4 * n;
        let adr = p ? ((base + (u ? 0 : delta)) >>> 0) : base;
        for (let i = 0; i < 16; i++) {
          if (hw2 & (1 << i)) {
            if (l) {
              if (i === 15) this.sauter(this.m.mot(adr) & ~1);
              else r[i] = this.m.mot(adr) | 0;
            } else this.m.ecrireMot(adr, r[i]);
            adr = (adr + 4) >>> 0;
          }
        }
        if (w && (!l || !(hw2 & (1 << rn)))) r[rn] = (base + delta) >>> 0;
        return;
      }
      throw new Error('opMulti non supporté ' + hw1.toString(16) + ' ' + hw2.toString(16));
    }

    /* 1111 0 i 0 op S Rn | 0 imm3 Rd imm8 */
    opImmediatModifie(hw1, hw2, a) {
      const r = this.r;
      const i = (hw1 >> 10) & 1;
      const op = (hw1 >> 5) & 0xF;
      const s = (hw1 >> 4) & 1;
      const rn = hw1 & 15;
      const imm3 = (hw2 >> 12) & 7, rd = (hw2 >> 8) & 15, imm8 = hw2 & 0xFF;
      const imm = thumbExpandImm((i << 3) | imm3, imm8);
      let vn;
      if (rn === 15) {
        if (op === 2 || op === 3) vn = 0; // MOV / MVN
        else vn = (a + 4) >>> 0;
      } else vn = r[rn] >>> 0;
      let res;
      switch (op) {
        case 0: res = vn & imm; break;                    // AND / TST
        case 1: res = vn & ~imm; break;                   // BIC
        case 2: res = rn === 15 ? imm : (vn | imm); break; // ORR / MOV
        case 3: res = rn === 15 ? ~imm : (vn | ~imm); break; // ORN / MVN
        case 4: res = vn ^ imm; break;                    // EOR / TEQ
        case 8: res = this.add(vn, imm, 0, !!s); break;   // ADD / CMN
        case 10: res = this.add(vn, imm, this.C, !!s); break; // ADC
        case 11: res = this.sub(vn, imm, this.C ? 0 : 1, !!s); break; // SBC
        case 13: res = this.sub(vn, imm, 0, !!s); break;  // SUB / CMP
        case 14: res = this.sub(imm, vn, 0, !!s); break;   // RSB
        default: throw new Error('op donnée immédiat ' + op + ' non supporté');
      }
      if (rd === 15) {
        if (!s) this.sauter(res & ~1);
        else if (op === 0 || op === 4) this.setNZ(res);
      } else {
        r[rd] = res;
        if (s && (op === 0 || op === 2 || op === 3 || op === 4)) this.setNZ(res);
      }
    }

    /* 1111 0 i 10 op(5) Rn | 0 imm3 Rd imm8 */
    opImmediatBinaire(hw1, hw2) {
      const r = this.r;
      const i = (hw1 >> 10) & 1;
      const opd = (hw1 >> 4) & 0x1F;
      const rn = hw1 & 15;
      const imm3 = (hw2 >> 12) & 7, rd = (hw2 >> 8) & 15, imm8 = hw2 & 0xFF;
      const imm16 = (i << 11) | (imm3 << 8) | imm8;
      const imm4 = hw1 & 0xF;
      if (opd === 0x00) { r[rd] = (r[rn] + imm16) | 0; return; }   // ADDW
      if (opd === 0x0A) { r[rd] = (r[rn] - imm16) | 0; return; }   // SUBW
      if (opd === 0x04) { r[rd] = ((imm4 << 12) | imm16) | 0; return; } // MOVW
      if (opd === 0x0C) { // MOVT
        r[rd] = ((r[rd] & 0xFFFF) | (((imm4 << 12) | imm16) << 16)) | 0;
        return;
      }
      if (opd === 0x10) { // SSAT
        const sat = Math.max(-(1 << imm16), Math.min((1 << imm16) - 1, r[rn]));
        r[rd] = sat | 0; this.setNZ(r[rd]);
        return;
      }
      if (opd === 0x14) { // SBFX
        const lsb = (imm3 << 2) | ((hw2 >> 6) & 3);
        const width = (hw2 & 0x1F) + 1;
        r[rd] = sx((r[rn] >>> lsb) & ((width === 32 ? 0xFFFFFFFF : (1 << width) - 1)), width);
        return;
      }
      if (opd === 0x16) { // BFI / BFC
        const lsb = (imm3 << 2) | ((hw2 >> 6) & 3);
        const msb = hw2 & 0x1F;
        const width = msb - lsb + 1;
        if (width <= 0 || width > 32) throw new Error('BFI largeur invalide');
        const masque = (width === 32 ? -1 : ((1 << width) - 1) << lsb) >>> 0;
        const src = rn === 15 ? 0 : r[rn];
        r[rd] = ((r[rd] & ~masque) | (src << lsb & masque)) | 0;
        return;
      }
      if (opd === 0x1C) { // UBFX
        const lsb = (imm3 << 2) | ((hw2 >> 6) & 3);
        const width = (hw2 & 0x1F) + 1;
        r[rd] = (r[rn] >>> lsb) & (width === 32 ? 0xFFFFFFFF : (1 << width) - 1) | 0;
        return;
      }
      throw new Error('op binaire immédiat ' + opd.toString(16) + ' non supporté');
    }

    /* 1111 0 S ... : B<cond>.W, B.W, BL, BLX */
    opBranche(hw1, hw2, a) {
      const r = this.r;
      const s = (hw1 >> 10) & 1;
      const j1 = (hw2 >> 13) & 1, j2 = (hw2 >> 11) & 1;
      const i1 = 1 - (j1 ^ s), i2 = 1 - (j2 ^ s);
      /* B<cond>.W (T3) : 1111 0 S cond imm6 | 10 J1 0 J2 imm11
       * offset = S:J2:J1:imm6:imm11:0 (vérifié sur 224 sauts de test.elf). */
      if ((hw2 & 0xD000) === 0x8000) {
        const cond = (hw1 >> 6) & 0xF;
        const imm6 = hw1 & 0x3F;
        const imm11 = hw2 & 0x7FF;
        let off = (s << 20) | (j2 << 19) | (j1 << 18) | (imm6 << 12) | (imm11 << 1);
        off = (off << 11) >> 11;
        if (this.cond(cond)) this.sauter((((a + 4) + off) | 0) & ~1);
        return;
      }
      const imm10 = hw1 & 0x3FF;
      const imm11 = hw2 & 0x7FF;
      let off = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1);
      off = (off << 7) >> 7;
      const cible = (((a + 4) + off) | 0) >>> 0;
      if ((hw2 & 0xD000) === 0xD000) { // BL
        r[14] = ((a + 4) | 1) | 0;
        this.sauter(cible & ~1);
      } else if ((hw2 & 0xD000) === 0x9000) { // B.W
        this.sauter(cible & ~1);
      } else {
        throw new Error('branchement 32 non supporté ' + hw1.toString(16) + ' ' + hw2.toString(16));
      }
    }

    /* 1111 1000 0 size L Rn | ... */
    opChargeSimple(hw1, hw2, a) {
      const r = this.r;
      const signe = (hw1 >> 8) & 1;
      const l = (hw1 >> 4) & 1;
      const taille = (hw1 >> 5) & 3; // 0 octet, 1 demi, 2 mot
      const rn = hw1 & 15;
      const rt = (hw2 >> 12) & 15;
      const base = rn === 15 ? ((a + 4) & ~3) >>> 0 : r[rn] >>> 0;
      let adr, recharge = 0;
      if ((hw1 >> 7) & 1) {
        /* forme imm12 : Rt imm12 (hw1<7> = 1) */
        adr = (base + (hw2 & 0xFFF)) >>> 0;
      } else if ((hw2 & 0x0800) === 0) {
        /* forme registre : Rt 000000 imm2 Rm */
        const rm = hw2 & 15, dec = (hw2 >> 4) & 3;
        adr = (base + ((r[rm] >>> 0) << dec)) >>> 0;
      } else {
        /* forme imm8 pré/post-index : Rt 1 P U W imm8 */
        const p = (hw2 >> 10) & 1, u = (hw2 >> 9) & 1, w = (hw2 >> 8) & 1;
        const imm8 = hw2 & 0xFF;
        const delta = u ? imm8 : -imm8;
        adr = p ? ((base + delta) >>> 0) : base;
        if (w || !p) recharge = (base + delta) >>> 0;
      }
      if (l) {
        if (signe) {
          if (taille === 0) r[rt] = sx(this.m.octet(adr), 8);
          else if (taille === 1) r[rt] = sx(this.m.demi(adr), 16);
          else throw new Error('LDRS word non supporté');
        } else {
          if (taille === 0) r[rt] = this.m.octet(adr);
          else if (taille === 1) r[rt] = this.m.demi(adr);
          else r[rt] = this.m.mot(adr) | 0;
        }
      } else {
        if (taille === 0) this.m.ecrireOctet(adr, r[rt]);
        else if (taille === 1) this.m.ecrireDemi(adr, r[rt]);
        else this.m.ecrireMot(adr, r[rt]);
      }
      if (recharge) r[rn] = recharge;
      if (l && rt === 15) this.saute = true;
    }

    /* 1111 101x : données registre (décalages, extension, CLZ) / multiplies */
    opDonneesRegistre2(hw1, hw2) {
      const r = this.r;
      const rn = hw1 & 15;
      const rd = (hw2 >> 8) & 15;
      const rm = hw2 & 15;
      if ((hw1 & 0xFF00) === 0xFA00) {
        /* CLZ : 1111 1010 1011 Rn | 1111 Rd 1000 Rm */
        if ((hw1 & 0xFFF0) === 0xFAB0 && (hw2 & 0xF0F0) === 0xF080) {
          let v = r[rm] >>> 0, c = 0;
          while (c < 32 && !(v & 0x80000000)) { v <<= 1; c++; }
          r[rd] = c;
          return;
        }
        /* RBIT : 1111 1010 1001 Rn | 1111 Rd 1010 Rm */
        if ((hw1 & 0xFFF0) === 0xFA90 && (hw2 & 0xF0F0) === 0xF0A0) {
          let v = r[rm] >>> 0, out = 0;
          for (let k = 0; k < 32; k++) { out = (out << 1) | (v & 1); v >>>= 1; }
          r[rd] = out | 0;
          return;
        }
        /* extension : 1111 1010 0 1 op Rn | 1111 Rd imm2 rot Rm */
        if ((hw2 & 0x00F0) === 0x0080) {
          const rot = (hw2 >> 4) & 3;
          let v = r[rm] >>> 0;
          if (rot) v = ((v >>> (rot * 8)) | (v << (32 - rot * 8))) >>> 0;
          const base = hw1 & 0xF0; // 0x00 SXTH, 0x10 UXTH, 0x40 SXTB, 0x50 UXTB
          const ajoute = rn !== 15;
          let res;
          const addend = ajoute ? r[rn] : 0;
          if (base === 0x00) res = sx(v & 0xFFFF, 16) + addend;
          else if (base === 0x10) res = (v & 0xFFFF) + addend;
          else if (base === 0x40) res = sx(v & 0xFF, 8) + addend;
          else if (base === 0x50) res = (v & 0xFF) + addend;
          else throw new Error('extension 32 non supportée ' + hw1.toString(16));
          r[rd] = res | 0;
          return;
        }
        /* décalage registre : 1111 1010 0 type S Rn | 1111 Rd 0000 Rm */
        if ((hw2 & 0xF0F0) === 0xF000) {
          const type = (hw1 >> 5) & 3;
          const s = (hw1 >> 4) & 1;
          r[rd] = this.decaler(type, r[rn] >>> 0, r[rm] & 0xFF, !!s);
          return;
        }
        throw new Error('op données 32 registre non supporté ' +
          hw1.toString(16) + ' ' + hw2.toString(16));
      }
      /* 1111 1011 : multiplications / divisions */
      const opx = (hw1 >> 4) & 0xF;
      const ra = (hw2 >> 12) & 15;
      const opx2 = (hw2 >> 4) & 0xF;
      /* DSP : SMMUL/SMMLA/SMMLS (opx 5 et 6), SMUAD/SMLAD (2),
       * SMULxy/SMLAxy (1), SMULW/SMLAW (3) - extensions DSP de Cortex-M7. */
      if (opx >= 1 && opx <= 6 && (hw1 & 0xFF00) === 0xFB00 && (hw2 & 0x00C0) === 0) {
        const arrondi = (hw2 >> 4) & 1;
        if (opx === 5 || opx === 6) {
          let p = BigInt(r[rn]) * BigInt(r[rm]);
          if (opx === 6) p = (BigInt(ra === 15 ? 0 : r[ra]) << 32n) - p;
          else p = (BigInt(ra === 15 ? 0 : r[ra]) << 32n) + p;
          if (arrondi) p += 0x80000000n;
          r[rd] = Number(BigInt.asIntN(32, p >> 32n));
          return;
        }
        if (opx === 1) { // SMULxy / SMLAxy
          const x = (hw2 >> 5) & 1, y = (hw2 >> 6) & 1;
          const va = x ? (r[rn] >> 16) : sx(r[rn] & 0xFFFF, 16);
          const vb = y ? (r[rm] >> 16) : sx(r[rm] & 0xFFFF, 16);
          r[rd] = (va * vb + (ra === 15 ? 0 : r[ra])) | 0;
          return;
        }
        if (opx === 2) { // SMUAD / SMLAD
          const echange = (hw2 >> 5) & 1;
          const m2 = echange ? (((r[rm] & 0xFFFF) << 16) | (r[rm] >>> 16)) : r[rm];
          const p1 = sx(r[rn] & 0xFFFF, 16) * sx(m2 & 0xFFFF, 16);
          const p2 = (r[rn] >> 16) * (m2 >> 16);
          r[rd] = (p1 + p2 + (ra === 15 ? 0 : r[ra])) | 0;
          return;
        }
        if (opx === 3) { // SMULW / SMLAW
          const y = (hw2 >> 6) & 1;
          const vb = y ? (r[rm] >> 16) : sx(r[rm] & 0xFFFF, 16);
          const p = (BigInt(r[rn]) * BigInt(vb)) >> 16n;
          r[rd] = Number(BigInt.asIntN(32, p + BigInt(ra === 15 ? 0 : r[ra])));
          return;
        }
      }
      if ((hw1 & 0xFFF0) === 0xFB00) { // MUL/MLA/MLS
        const produit = Math.imul(r[rn], r[rm]) | 0;
        let res;
        if (ra === 15) res = produit;
        else if (opx2 === 0) res = (produit + r[ra]) | 0;
        else if (opx2 === 1) res = (r[ra] - produit) | 0;
        else throw new Error('op multiplication 32 non supportée');
        r[rd] = res;
        return;
      }
      if ((hw1 & 0xFFF0) === 0xFB90 || (hw1 & 0xFFF0) === 0xFBB0) { // SDIV/UDIV
        const sd = (hw1 & 0xF0) === 0x90;
        const num = sd ? r[rn] : r[rn] >>> 0;
        const den = sd ? r[rm] : r[rm] >>> 0;
        if (den === 0) { r[rd] = 0; return; }
        r[rd] = sd ? (num / den) | 0 : (((num / den) >>> 0) | 0);
        return;
      }
      if ((hw1 & 0xFF80) === 0xFB80) { // SMULL/UMULL/SMLAL/UMLAL
        let res;
        if (opx === 0x8) {
          res = BigInt(r[rn]) * BigInt(r[rm]);
          r[ra] = Number(BigInt.asIntN(32, res));
          r[rd] = Number(BigInt.asIntN(32, res >> 32n));
        } else if (opx === 0xA) {
          res = BigInt(r[rn] >>> 0) * BigInt(r[rm] >>> 0);
          r[ra] = Number(BigInt.asUintN(32, res));
          r[rd] = Number(BigInt.asUintN(32, res >> 32n));
        } else if (opx === 0xC) {
          const acc = BigInt.asIntN(64, (BigInt(r[rd] >>> 0) << 32n) | BigInt(r[ra] >>> 0));
          res = acc + BigInt(r[rn]) * BigInt(r[rm]);
          const v = BigInt.asUintN(64, res);
          r[ra] = Number(v & 0xFFFFFFFFn); r[rd] = Number(v >> 32n);
        } else if (opx === 0xE) {
          const acc = (BigInt(r[rd] >>> 0) << 32n) | BigInt(r[ra] >>> 0);
          res = acc + BigInt(r[rn] >>> 0) * BigInt(r[rm] >>> 0);
          const v = BigInt.asUintN(64, res);
          r[ra] = Number(v & 0xFFFFFFFFn); r[rd] = Number(v >> 32n);
        } else throw new Error('multiplication longue non supportée ' + opx);
        return;
      }
      throw new Error('op multiplication 32 non supportée ' +
        hw1.toString(16) + ' ' + hw2.toString(16));
    }
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.Memoire = Memoire;
  root.RoseFlasher.Thumb = Thumb;
  root.RoseFlasher.thumbExpandImm = thumbExpandImm;
})(typeof globalThis !== 'undefined' ? globalThis : this);
