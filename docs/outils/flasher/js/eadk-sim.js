/* Rose Flasheur - EADK simulée au-dessus de l'interpréteur Thumb.
 *
 * Reproduit le contrat de l'EADK NumWorks (eadk.h) tel que les apps .nwa
 * l'utilisent : svc #2 luminosité, #18 draw_string (via la trampoline
 * userland), #20 rectangle uniforme, #23 événements, #45 aléatoire,
 * #48/#49/#50 temps, #21 vblank, #33/#34 état du clavier.
 *
 * L'écran est un tampon RGB565 320x240 ; le rendu texte est délégué à un
 * « peintre » fourni par l'hôte (canvas du navigateur, fonte bitmap pour les
 * tests Node). Aucun accès DOM ici.
 */
(function (root) {
  'use strict';

  const LARGEUR = 320;
  const HAUTEUR = 240;

  function rgb565VersRgb(c) {
    const r = ((c >> 11) & 0x1F), g = ((c >> 5) & 0x3F), b = c & 0x1F;
    return [
      Math.round((r * 255) / 31),
      Math.round((g * 255) / 63),
      Math.round((b * 255) / 31),
    ];
  }

  class Ecran {
    constructor() {
      this.largeur = LARGEUR;
      this.hauteur = HAUTEUR;
      this.pixels = new Uint16Array(LARGEUR * HAUTEUR);
      this.peintreTexte = null; // function(x, y, texte, grande, fg, bg, ecran)
    }
    effacer(couleur) { this.pixels.fill(couleur || 0); }
    rectangle(x, y, w, h, couleur) {
      x = x | 0; y = y | 0; w = w | 0; h = h | 0;
      if (w <= 0 || h <= 0) return;
      let x0 = Math.max(0, x), y0 = Math.max(0, y);
      let x1 = Math.min(LARGEUR, x + w), y1 = Math.min(HAUTEUR, y + h);
      for (let yy = y0; yy < y1; yy++) {
        this.pixels.fill(couleur, yy * LARGEUR + x0, yy * LARGEUR + x1);
      }
    }
    texte(x, y, texte, grande, fg, bg) {
      if (this.peintreTexte) {
        this.peintreTexte(x, y, texte, grande, fg, bg, this);
        return;
      }
      /* à défaut de peintre : fond uniforme, pas de glyphes */
      if (bg) {
        const adv = grande ? 11 : 7;
        this.rectangle(x, y, adv * texte.length, grande ? 20 : 12, bg);
      }
    }
    pixel(x, y) { return this.pixels[y * LARGEUR + x]; }
    /* Empreinte stable du tampon (tests). */
    empreinte() {
      let h1 = 0x811c9dc5, h2 = 0;
      const p = this.pixels;
      for (let i = 0; i < p.length; i++) {
        h1 = Math.imul(h1 ^ p[i], 16777619) >>> 0;
        h2 = (h2 + p[i] * (i + 1)) >>> 0;
      }
      return (h1.toString(16) + '-' + h2.toString(16));
    }
  }

  class EadkSim {
    /* opts :
     *   ecran      : Ecran fourni (sinon créé)
     *   evenements : fonction () -> tableau d'événements disponibles (consumés)
     *   mode       : 'test' (jamais de suspension) ou 'navigateur'
     *   suspendre  : function(delaiMs) appelée quand l'app attend un événement
     *   journal    : function(ligne) trace texte (tests)
     */
    constructor(cpu, opts) {
      opts = opts || {};
      this.cpu = cpu;
      this.ecran = opts.ecran || new Ecran();
      this.file = [];                 // événements en attente (codes eadk)
      this.mode = opts.mode || 'test';
      this.suspendre = opts.suspendre || null;
      this.journal = opts.journal || null;
      this.millis = 0;
      this.graine = 0x1234567;
      this.luminosite = 255;
      this.clavier = 0n;
      this.evenementsFournis = opts.evenements || null;
      this.attenteEvenement = false;
      cpu.svc = (n) => this.svc(n);
    }

    trace(ligne) { if (this.journal) this.journal(ligne); }

    /* Ajoute un événement à la file (DOM, test...). */
    evenement(code) { this.file.push(code & 0xFFFF); }

    /* Remplit la file depuis le fournisseur (test déterministe). */
    remplir() {
      if (!this.evenementsFournis) return;
      const ev = this.evenementsFournis();
      if (ev && ev.length) { for (const e of ev) this.file.push(e & 0xFFFF); }
    }

    svc(n) {
      const cpu = this.cpu, r = cpu.r, m = cpu.m;
      switch (n) {
        case 1: // backlight_brightness
          r[0] = this.luminosite;
          return;
        case 2: // backlight_set_brightness
          this.luminosite = r[0] & 0xFF;
          return;
        case 18: { // draw_string (trampoline)
          const texte = lireChaine(m, r[0] >>> 0, 256);
          const point = r[1] >>> 0;
          const x = point & 0xFFFF, y = (point >>> 16) & 0xFFFF;
          const grande = r[2] !== 0;
          const fg = r[3] & 0xFFFF;
          const bg = m.demi(r[13] >>> 0) & 0xFFFF;
          this.ecran.texte(x, y, texte, grande, fg, bg);
          this.trace('S ' + x + ' ' + y + ' ' + (grande ? 1 : 0) + ' ' + fg + ' ' + bg + ' ' + texte);
          return;
        }
        case 19: { // push_rect (pixels)
          const rect = r[0] >>> 0, px = r[1] >>> 0;
          const x = rect & 0xFFFF, y = (rect >>> 16) & 0xFFFF;
          const w = r[2] & 0xFFFF, h = (r[2] >>> 16) & 0xFFFF;
          for (let j = 0; j < h; j++) {
            for (let i = 0; i < w; i++) {
              const c = m.demi(px + 2 * (j * w + i));
              const xx = x + i, yy = y + j;
              if (xx < LARGEUR && yy < HAUTEUR) this.ecran.pixels[yy * LARGEUR + xx] = c;
            }
          }
          return;
        }
        case 20: { // push_rect_uniform
          const rect = r[0] >>> 0;
          const x = rect & 0xFFFF, y = (rect >>> 16) & 0xFFFF;
          const w = r[1] & 0xFFFF, h = (r[1] >>> 16) & 0xFFFF;
          const c = r[2] & 0xFFFF;
          this.ecran.rectangle(x, y, w, h, c);
          this.trace('R ' + x + ' ' + y + ' ' + w + ' ' + h + ' ' + c);
          return;
        }
        case 21: // wait_for_vblank
          r[0] = 0;
          return;
        case 23: { // event_get(int32_t *timeout)
          const ptr = r[0] >>> 0;
          let timeout = ptr ? (m.mot(ptr) | 0) : -1;
          if (this.file.length) {
            r[0] = this.file.shift();
            this.trace('E ' + (r[0] & 0xFFFF));
            return;
          }
          this.remplir();
          if (this.file.length) {
            r[0] = this.file.shift();
            this.trace('E ' + (r[0] & 0xFFFF));
            return;
          }
          if (timeout === 0) { r[0] = 223; this.trace('E 223'); return; }
          if (this.mode === 'navigateur' && this.suspendre) {
            this.attenteEvenement = true;
            this.cpu.attente = true;
            this.suspendre(timeout > 0 ? timeout : -1);
            return;
          }
          /* mode test : pas d'attente réelle, l'horloge avance */
          this.millis += timeout > 0 ? timeout : 1;
          r[0] = 223;
          this.trace('E 223');
          return;
        }
        case 33: // _eadk_keyboard_scan_low
          r[0] = Number(this.clavier & 0xFFFFFFFFn) | 0;
          return;
        case 34: // _eadk_keyboard_scan_high
          r[0] = Number(this.clavier >> 32n) | 0;
          return;
        case 45: { // random
          let s = this.graine >>> 0;
          s ^= s << 13; s >>>= 0; s ^= s >>> 17; s ^= s << 5; s >>>= 0;
          this.graine = s;
          r[0] = s | 0;
          return;
        }
        case 48: // timing_millis
          r[0] = this.millis | 0;
          r[1] = Math.floor(this.millis / 4294967296) | 0;
          this.trace('T ' + this.millis);
          return;
        case 49: // msleep
          this.millis = (this.millis + (r[0] >>> 0)) >>> 0;
          return;
        case 50: // usleep
          this.millis = (this.millis + Math.floor((r[0] >>> 0) / 1000)) >>> 0;
          return;
        default:
          throw new Error('svc EADK non implémenté : ' + n);
      }
    }

    /* Écrit la table trampoline et le stub draw_string dans la mémoire. */
    installerTrampoline(trampolineStart, stubAdresse) {
      const m = this.cpu.m;
      /* svc #18 ; bx lr */
      m.ecrireDemi(stubAdresse, 0xDF12);
      m.ecrireDemi(stubAdresse + 2, 0x4770);
      m.ecrireMot(trampolineStart, (stubAdresse | 1) >>> 0);
    }
  }

  function lireChaine(memoire, adresse, max) {
    let s = '';
    for (let i = 0; i < max; i++) {
      const c = memoire.octet(adresse + i);
      if (!c) break;
      s += String.fromCharCode(c);
    }
    return s;
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.Ecran = Ecran;
  root.RoseFlasher.EadkSim = EadkSim;
  root.RoseFlasher.rgb565VersRgb = rgb565VersRgb;
  root.RoseFlasher.LARGEUR_ECRAN = LARGEUR;
  root.RoseFlasher.HAUTEUR_ECRAN = HAUTEUR;
})(typeof globalThis !== 'undefined' ? globalThis : this);
