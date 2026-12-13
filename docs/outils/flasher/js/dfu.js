/* Rose Flasheur - protocole DFU sur WebUSB pour calculatrices NumWorks.
 *
 * Ré-implémentation documentée à partir de l'AN3156 (DFU STM32) et du
 * comportement de nwlink install-nwa (voir docs/outils/flasher/README.md).
 * Aucune dépendance : uniquement l'API WebUSB du navigateur.
 */
(function (root) {
  'use strict';

  const VID = 0x0483;                       // STMicroelectronics
  const PID = {
    EPSILON: 0xA291,                       // calculatrice en fonctionnement
    SCANDIUM: 0xA51A,
    ST_DFU: 0xDF11,                        // bootloader DFU STM32 (mode reset+6)
  };

  const DFU = { DNLOAD: 1, UPLOAD: 2, GETSTATUS: 3, CLRSTATUS: 4, GETSTATE: 5, ABORT: 6 };
  const STATE = {
    APP_IDLE: 0, APP_DETACH: 1, DFU_IDLE: 2, DOWNLOAD_SYNC: 3, DOWNLOAD_BUSY: 4,
    DOWNLOAD_IDLE: 5, MANIFEST_SYNC: 6, MANIFEST: 7, MANIFEST_WAIT_RESET: 8,
    UPLOAD_IDLE: 9, ERROR: 10,
  };
  const STATUS_OK = 0;
  const SET_ADDRESS_PREFIX = 0x21;
  const ERASE_PREFIX = 0x41;

  const FLASH_MAGIC = 'F00DC0DE';
  const USERLAND_MAGIC = 'FEEDC0DE';
  const SLOT_MAGIC = 'BADBEEEF'; // 0xEFEEDBBA, cf. SlotInfo d'Epsilon

  const MODELS = {
    N0100: { name: 'N0100', RAMAddressStart: 0x20000000, RAMAddressEnd: 0x20010000, InternalFlashStart: 0x08000000, InternalFlashEnd: 0x08100000, ExternalFlashStart: -1, ExternalFlashEnd: -1, ElectronicSignatureAddress: 536836624 },
    N0110: { name: 'N0110', RAMAddressStart: 0x20000000, RAMAddressEnd: 0x20040000, InternalFlashStart: 0x08000000, InternalFlashEnd: 0x08080000, ExternalFlashStart: 0x90000000, ExternalFlashEnd: 0x90800000, ElectronicSignatureAddress: 535853584 },
    N0115: { name: 'N0115', RAMAddressStart: 0x20000000, RAMAddressEnd: 0x20040000, InternalFlashStart: 0x08000000, InternalFlashEnd: 0x08080000, ExternalFlashStart: 0x90000000, ExternalFlashEnd: 0x90800000, ElectronicSignatureAddress: 535853584 },
    N0120: { name: 'N0120', RAMAddressStart: 0x24000000, RAMAddressEnd: 0x24050000, InternalFlashStart: 0x08000000, InternalFlashEnd: 0x08080000, ExternalFlashStart: 0x90000000, ExternalFlashEnd: 0x90800000, ElectronicSignatureAddress: 535947264 },
    N0200: { name: 'N0200', RAMAddressStart: -1, RAMAddressEnd: -1, InternalFlashStart: 0x98000000, InternalFlashEnd: 0x98040000, ExternalFlashStart: -1, ExternalFlashEnd: -1, ElectronicSignatureAddress: -1 },
  };

  const HEADER0 = { offset: 428, size: 24 };
  const HEADER1 = { offset: 452, size: 32 };
  const HEADER2 = { slotInfoSize: 16, kernelHeaderSize: 24, userlandMaxHeaderSize: 48, userlandISRSize: 8 };

  /* ---------- utilitaires purs (testables) ---------- */

  function magic(str) {
    const out = new Uint8Array(str.length / 2);
    for (let i = 0; i < out.length; i++) out[i] = parseInt(str.substr(2 * i, 2), 16);
    return out;
  }
  function startsWith(data, m) {
    if (data.length < m.length) return false;
    for (let i = 0; i < m.length; i++) if (data[i] !== m[i]) return false;
    return true;
  }
  function endsWith(data, m) {
    return data.length >= m.length && startsWith(data.subarray(data.length - m.length), m);
  }
  function cString(data) {
    const end = data.indexOf(0);
    return new TextDecoder('utf-8').decode(data.subarray(0, end < 0 ? data.length : end));
  }
  function toHex(data) {
    let out = '';
    for (let i = 0; i < data.length; i++) out += data[i].toString(16).padStart(2, '0').toUpperCase();
    return out;
  }

  /* "Internal Flash/0x08000000/4*16Kg,1*64Kg/0x90000000/..." ->
   * [{ name, address, lastAddress, size, nbPage, pageSize, type }] */
  function parseMemoryLayout(str) {
    const parts = str.split('/');
    const name = parts[0];
    const out = [];
    const re = /(\d+)\*(\d+)([BKM])(\w)/;
    for (let i = 1; i < parts.length; i += 2) {
      let addr = parseInt(parts[i], 0);
      for (const seg of parts[i + 1].split(',')) {
        const m = seg.match(re);
        if (!m) continue;
        const nbPage = parseInt(m[1], 10);
        let pageSize = parseInt(m[2], 10);
        const mult = m[3];
        if (mult === 'K') pageSize *= 1024;
        if (mult === 'M') pageSize *= 1024 * 1024;
        const size = nbPage * pageSize;
        out.push({ name, address: addr, lastAddress: addr + size - 1, size, nbPage, pageSize, type: m[4] });
        addr += size;
      }
    }
    return out;
  }

  /* Vrai si la carte mémoire contient la flash interne (0x08000000) :
   * conservé pour les tests, mais la sélection d'interface utilise le
   * recouvrement avec TOUTES les fenêtres de flash (interne + QSPI). */
  function contientFlashInterne(layout) {
    return (layout || []).some((s) => s.address < 0x09000000 && s.lastAddress >= 0x08000000);
  }

  function hex32(v) { return '0x' + (v >>> 0).toString(16).padStart(8, '0'); }

  /* Fenêtres de flash connues du modèle : interne (0x08000000…) et
   * externe QSPI/OctoSPI (0x90000000…). Si le modèle est inconnu, on prend
   * les deux fenêtres standard. */
  function fenetresFlash(modele) {
    const fenetres = [];
    if (modele) {
      if (modele.InternalFlashStart >= 0) fenetres.push({ debut: modele.InternalFlashStart, fin: modele.InternalFlashEnd });
      if (modele.ExternalFlashStart >= 0) fenetres.push({ debut: modele.ExternalFlashStart, fin: modele.ExternalFlashEnd });
    }
    if (!fenetres.length) {
      fenetres.push({ debut: 0x08000000, fin: 0x09000000 }); // flash interne STM32
      fenetres.push({ debut: 0x90000000, fin: 0x90800000 }); // QSPI/OctoSPI 8 Mio
    }
    return fenetres;
  }

  /* Octets de la carte mémoire qui recouvrent une fenêtre de flash. */
  function scoreLayoutFlash(layout, fenetres) {
    let score = 0;
    for (const s of layout || []) {
      for (const f of fenetres) {
        const a = Math.max(s.address, f.debut);
        const b = Math.min(s.lastAddress + 1, f.fin);
        if (b > a) score += b - a;
      }
    }
    return score;
  }

  function decrireLayout(layout) {
    return (layout || []).map((s) => hex32(s.address) + ' + ' + hex32(s.size) + ' (' + s.nbPage + '×' + s.pageSize + ' o)').join(', ') || '(vide)';
  }

  /* Dump hexadécimal 16 octets par ligne, avec ASCII imprimable. */
  function hexdump(base, bytes) {
    const lignes = [];
    for (let o = 0; o < bytes.length; o += 16) {
      const bloc = bytes.subarray(o, o + 16);
      const hexa = Array.from(bloc).map((b) => b.toString(16).padStart(2, '0')).join(' ');
      const ascii = Array.from(bloc).map((b) => (b >= 32 && b < 127 ? String.fromCharCode(b) : '.')).join('');
      lignes.push(hex32(base + o) + '  ' + hexa.padEnd(47) + '  ' + ascii);
    }
    return lignes;
  }

  /* Vrai si toute la zone des apps externes est couverte par la carte
   * mémoire DFU (les segments peuvent être contigus ou non). */
  function zoneAppsCouverte(layout, firmware) {
    if (!firmware || !Number.isFinite(firmware.externalAppsFlashStart) || !Number.isFinite(firmware.externalAppsFlashEnd)) return false;
    const debut = firmware.externalAppsFlashStart;
    const fin = firmware.externalAppsFlashEnd;
    if (fin <= debut) return false;
    const segs = (layout || [])
      .filter((s) => s.lastAddress >= debut && s.address < fin)
      .sort((a, b) => a.address - b.address);
    let pos = debut;
    for (const s of segs) {
      if (s.address > pos) break;
      pos = Math.max(pos, s.lastAddress + 1);
      if (pos >= fin) return true;
    }
    return pos >= fin;
  }

  /* Modèle d'après le produit USB + bcdDevice (sans carte mémoire). */
  function modeleDepuisProduit(productName, bcdDevice) {
    if (productName !== 'NumWorks Calculator' && productName !== 'NumWorks Scientific Calculator') return null;
    switch (bcdDevice) {
      case 512: return MODELS.N0200;
      case 288: return MODELS.N0120;
      case 277: return MODELS.N0115;
      case 272: return MODELS.N0110;
      default: return null;
    }
  }

  /* ---------- erreurs WebUSB (diagnostic lisible) ---------- */

  const USB_ERREURS = {
    SecurityError: 'WebUSB a été bloqué par le navigateur. Vérifie que la page est en HTTPS (ou http://localhost), qu\'elle n\'est pas dans une iframe sans allow="usb", et qu\'aucune politique Permissions-Policy usb=() ne l\'interdit. Sur Linux, Chrome peut aussi avoir besoin que l\'appareil ne soit pas revendiqué par un driver noyau.',
    NetworkError: 'L\'appareil a refusé la requête ou s\'est déconnecté. Débranche/rebranche la calculatrice, et ferme tout autre onglet ou logiciel qui l\'utilise (my.numworks.com, NumWorks Workshop, un autre flasheur, une VM…).',
    NotFoundError: 'Appareil introuvable : il a été débranché ou la permission USB a expiré. Reclique sur « Connecter ».',
    InvalidStateError: 'L\'appareil est déjà utilisé par un autre onglet/programme, ou la fenêtre de sélection a été annulée.',
    NotAllowedError: 'Permission refusée : autorise l\'accès USB dans la fenêtre du navigateur.',
    NotSupportedError: 'Ce navigateur ne supporte pas WebUSB (utilise Chrome, Edge ou Opera).',
    AbortError: 'Sélection annulée ou transfert interrompu.',
    TypeError: 'Argument WebUSB invalide (navigateur trop ancien ?).',
  };

  function usbErrorInfo(e) {
    const name = (e && e.name) || 'Error';
    const message = (e && e.message) || String(e);
    return { name, message, hint: USB_ERREURS[name] || '' };
  }

  function formaterErreurUsb(e) {
    const { name, message, hint } = usbErrorInfo(e);
    const tete = name + (message && message !== name ? ' : ' + message : '');
    return hint ? tete + '\n→ ' + hint : tete;
  }

  /* ---------- énumération des interfaces ---------- */

  /* Toutes les interfaces/alternates exposées, DFU (classe 0xFE, sous-classe 1)
   * d'abord, protocole 2 avant 1, alternate 0 avant les autres. */
  function listerCandidatsDfu(configurations) {
    const tous = [];
    for (const cfg of configurations || []) {
      for (const itf of cfg.interfaces) {
        for (const alt of itf.alternates) {
          tous.push({
            configurationValue: cfg.configurationValue,
            interfaceNumber: itf.interfaceNumber,
            alternateSetting: alt.alternateSetting,
            interfaceClass: alt.interfaceClass,
            interfaceSubclass: alt.interfaceSubclass,
            interfaceProtocol: alt.interfaceProtocol,
          });
        }
      }
    }
    const dfu = tous.filter((c) => c.interfaceClass === 0xFE && c.interfaceSubclass === 1);
    const rang = (c) => (c.interfaceProtocol === 2 ? 0 : c.interfaceProtocol === 1 ? 1 : 2);
    return (dfu.length ? dfu : tous).sort(
      (a, b) => rang(a) - rang(b) || a.alternateSetting - b.alternateSetting || a.interfaceNumber - b.interfaceNumber,
    );
  }

  /* Descripteur fonctionnel DFU (type 0x21) de l'interface/alternate voulus :
   * { bmAttributes, wDetachTimeOut, wTransferSize, bcdDFUVersion }. */
  function parseDfuFunctionalDescriptor(bytes, interfaceNumber, alternateSetting) {
    let itf = -1, alt = 0;
    for (let o = 0; o + 2 <= bytes.length;) {
      const len = bytes[o], type = bytes[o + 1];
      if (!len) break;
      if (type === 4) { itf = bytes[o + 2]; alt = bytes[o + 3]; }
      else if (type === 0x21 && itf === interfaceNumber && alt === alternateSetting) {
        const dv = new DataView(bytes.buffer, bytes.byteOffset + o, len);
        return {
          bmAttributes: dv.getUint8(2),
          wDetachTimeOut: dv.getUint16(3, true),
          wTransferSize: dv.getUint16(5, true),
          bcdDFUVersion: dv.getUint16(7, true),
        };
      }
      o += len;
    }
    return null;
  }

  function parseSlotInfo(data) {
    const m = magic(SLOT_MAGIC);
    if (!startsWith(data, m) || !endsWith(data, m)) return null;
    const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
    return { kernelHeaderAddress: dv.getUint32(4, true), userlandHeaderAddress: dv.getUint32(8, true) };
  }

  function parseFirmwareHeader(data, info) {
    const m = magic(FLASH_MAGIC);
    if (!startsWith(data, m)) return false;
    info.version = cString(data.subarray(4));
    info.patch = cString(data.subarray(12));
    const rest = data.subarray(20);
    if (!startsWith(rest, m)) {
      const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
      info.storageAddress = dv.getUint32(20, true);
      if (!startsWith(data.subarray(24), m)) info.storageSize = dv.getUint32(24, true);
    }
    return true;
  }

  /* Renvoie l'offset de la fin de l'en-tête userland (ou -1). */
  function parseUserlandHeader(data, info) {
    if (!startsWith(data, magic(USERLAND_MAGIC))) return -1;
    info.userlandVersion = cString(data.subarray(4));
    const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
    let n = 12;
    info.storageAddress = dv.getUint32(n, true); n += 4;
    info.storageSize = dv.getUint32(n, true); n += 4;
    info.externalAppsFlashStart = dv.getUint32(n, true); n += 4;
    info.externalAppsFlashEnd = dv.getUint32(n, true); n += 4;
    if (startsWith(data.subarray(n), magic(USERLAND_MAGIC))) return n;
    info.externalAppsRamStart = dv.getUint32(n, true); n += 4;
    info.externalAppsRamEnd = dv.getUint32(n, true); n += 4;
    if (startsWith(data.subarray(n), magic(USERLAND_MAGIC))) return n;
    info.deviceNameFlashStart = dv.getUint32(n, true); n += 4;
    info.deviceNameFlashEnd = dv.getUint32(n, true); n += 4;
    return n;
  }

  function isAddressValidFlash(model, addr, len) {
    const end = addr + len;
    const okInternal = model.InternalFlashStart <= addr && end <= model.InternalFlashEnd;
    const okExternal = model.ExternalFlashStart >= 0 && model.ExternalFlashStart <= addr && end <= model.ExternalFlashEnd;
    if (!okInternal && !okExternal) {
      throw new Error('Adresse ' + addr + ' (longueur ' + len + ') hors de la flash connue du modèle.');
    }
  }
  function isAddressValidRAM(model, addr, len) {
    const end = addr + len;
    if (!(model.RAMAddressStart <= addr && end <= model.RAMAddressEnd)) {
      throw new Error('Adresse ' + addr + ' (longueur ' + len + ') hors de la RAM connue du modèle.');
    }
  }

  /* Frames DFU : [0x21, adresse 4 octets LE] / [0x41, adresse 4 octets LE]. */
  function setAddressFrame(address) {
    const buf = new ArrayBuffer(5);
    const dv = new DataView(buf);
    dv.setUint8(0, SET_ADDRESS_PREFIX);
    dv.setUint32(1, address, true);
    return buf;
  }
  function eraseFrame(address) {
    const buf = new ArrayBuffer(5);
    const dv = new DataView(buf);
    dv.setUint8(0, ERASE_PREFIX);
    dv.setUint32(1, address, true);
    return buf;
  }

  function bytesOf(dataView) {
    return new Uint8Array(dataView.buffer, dataView.byteOffset, dataView.byteLength);
  }

  /* Pages à effacer pour écrire `length` octets à partir de `address`.
   * Même parcours que nwlink : on trouve le segment contenant l'adresse,
   * la page exacte, puis on accumule les tailles de page jusqu'à couvrir
   * la longueur demandée. Renvoie la liste des adresses de page. */
  function pagesToErase(memoryLayout, address, length) {
    let firstSeg = -1, firstPage = -1, lastSeg = -1, lastPage = -1;
    let done = 0;
    outer:
    for (let h = 0; h < memoryLayout.length; h++) {
      if (firstSeg < 0) {
        if (address > memoryLayout[h].lastAddress) continue;
        firstSeg = h;
      }
      for (let p = 0; p < memoryLayout[h].nbPage; p++) {
        if (firstPage < 0) {
          if (address !== memoryLayout[h].address + p * memoryLayout[h].pageSize) continue;
          firstPage = p;
        }
        done += memoryLayout[h].pageSize;
        if (done >= length) { lastSeg = h; lastPage = p; break outer; }
      }
    }
    if (firstSeg < 0 || firstPage < 0 || lastSeg < 0) {
      throw new Error('Impossible de planifier l\'effacement : adresse ' + address + ' / longueur ' + length + ' hors de la carte mémoire.');
    }
    const pages = [];
    for (let d = firstSeg; d <= lastSeg; d++) {
      const from = d === firstSeg ? firstPage : 0;
      const to = d === lastSeg ? lastPage + 1 : memoryLayout[d].nbPage;
      for (let m = from; m < to; m++) pages.push(memoryLayout[d].address + m * memoryLayout[d].pageSize);
    }
    return pages;
  }

  function detectModel(productName, bcdDevice, memoryLayout, serialNumber) {
    const isCalc = productName === 'NumWorks Calculator';
    const isSci = productName === 'NumWorks Scientific Calculator';
    const isBoot = productName === 'STM32  BOOTLOADER';
    if (!isCalc && !isSci && !isBoot) {
      throw new Error('Modèle non reconnu (produit USB : ' + JSON.stringify(productName) + ').');
    }
    let model = modeleDepuisProduit(productName, bcdDevice);
    if (!model && memoryLayout && memoryLayout.length) {
      const last = memoryLayout[memoryLayout.length - 1].lastAddress;
      model = (last > 135135232 && last < 2415919104) ? MODELS.N0100 : MODELS.N0110;
    }
    return model;
  }

  /* ---------- classe DFU WebUSB ---------- */

  class DfuDevice {
    constructor(device, transferSize) {
      this.device = device;
      this.transferSize = transferSize || 2048;
      this.interfaceNumber = 0;
      this.alternateSetting = 0;
      this.infos = null;
      this.diagnostic = [];
      this.onDiagnostic = null;
    }

    note(message) {
      this.diagnostic.push(message);
      if (this.onDiagnostic) this.onDiagnostic(message);
    }

    /* Ouvre le sélecteur WebUSB (doit être appelé depuis un clic). */
    static async request(pids) {
      if (!navigator.usb) {
        throw new Error('WebUSB n\'est pas disponible dans ce navigateur (Chrome/Edge/Opera requis ; pas d\'iframe sans allow="usb").');
      }
      const list = pids || [PID.EPSILON, PID.SCANDIUM, PID.ST_DFU];
      try {
        const device = await navigator.usb.requestDevice({ filters: list.map((p) => ({ vendorId: VID, productId: p })) });
        return new DfuDevice(device);
      } catch (e) {
        if (e && (e.name === 'NotFoundError' || e.name === 'AbortError')) {
          throw new Error('Aucune calculatrice sélectionnée (fenêtre annulée).');
        }
        throw e;
      }
    }

    /* Ouvre l'appareil, choisit une configuration, puis essaie CHAQUE
     * interface/alternate DFU exposée jusqu'à trouver celle qui donne accès
     * à la flash interne. Chaque tentative est consignée dans .diagnostic. */
    async open() {
      const d = this.device;
      const etiquette = (c) => 'interface ' + c.interfaceNumber + ' alt ' + c.alternateSetting +
        ' (classe ' + hex32(c.interfaceClass) + '/' + c.interfaceSubclass + '/' + c.interfaceProtocol + ')';

      if (!d.opened) {
        try {
          await d.open();
          this.note('Appareil ouvert : ' + (d.productName || '?') + ' (' + hex32(d.vendorId) + ':' + hex32(d.productId) + ', série ' + (d.serialNumber || '?') + ').');
        } catch (e) {
          const info = usbErrorInfo(e);
          throw new Error('Impossible d\'ouvrir l\'appareil (' + info.name + ') : ' + info.message + (info.hint ? '\n→ ' + info.hint : ''));
        }
      }

      // Identité et fenêtres de flash : le bcdDevice suffit le plus souvent,
      // sinon on se rabattra sur la carte mémoire.
      let modele = null;
      let bcdDevice = 0;
      try {
        const desc = await this.getDeviceDescriptor();
        bcdDevice = (desc[13] << 8) + desc[12];
        modele = modeleDepuisProduit(d.productName, bcdDevice);
        this.note('bcdDevice=' + bcdDevice + (modele ? ' → ' + modele.name : ' (modèle à déduire de la carte mémoire)') + '.');
      } catch (e) {
        this.note('Descripteur d\'appareil illisible : ' + ((e && e.name) || 'Error') + ' ' + (e && e.message ? e.message : e));
      }
      const fenetres = fenetresFlash(modele);
      this.note('Fenêtres de flash prises en compte : ' + fenetres.map((f) => hex32(f.debut) + '→' + hex32(f.fin)).join(', ') + '.');

      // WebUSB n'autorise selectConfiguration que si l'appareil n'est pas
      // déjà configuré : ne jamais l'appeler à l'aveugle (InvalidStateError).
      try {
        if (!d.configuration) {
          const configs = d.configurations || [];
          const avecDfu = configs.find((c) => c.interfaces.some((i) => i.alternates.some((a) => a.interfaceClass === 0xFE && a.interfaceSubclass === 1)));
          const cfg = avecDfu || configs[0];
          const value = cfg ? cfg.configurationValue : 1;
          await d.selectConfiguration(value);
          this.note('Configuration ' + value + ' sélectionnée (appareil non configuré).');
        } else {
          this.note('Configuration déjà active : ' + d.configuration.configurationValue + '.');
        }
      } catch (e) {
        const info = usbErrorInfo(e);
        throw new Error('selectConfiguration a échoué (' + info.name + ') : ' + info.message + (info.hint ? '\n→ ' + info.hint : ''));
      }

      const candidats = listerCandidatsDfu(d.configuration ? [d.configuration] : d.configurations);
      this.note(candidats.length + ' interface(s)/alternate(s) à essayer.');
      if (!candidats.length) throw new Error('Aucune interface USB exposée par la calculatrice.');

      const essais = [];
      const erreurs = [];
      for (const c of candidats) {
        try {
          const itf = d.configuration.interfaces.find((i) => i.interfaceNumber === c.interfaceNumber);
          if (!itf) throw new Error('interface absente de la configuration active');
          if (!itf.claimed) await d.claimInterface(c.interfaceNumber);
          await d.selectAlternateInterface(c.interfaceNumber, c.alternateSetting);
          this.interfaceNumber = c.interfaceNumber;
          this.alternateSetting = c.alternateSetting;

          const layout = await this.getMemoryLayout();
          const configDescriptor = this.lastConfigDescriptor;
          const score = scoreLayoutFlash(layout, fenetres);
          this.note(etiquette(c) + ' : segments ' + decrireLayout(layout) + ' ; recouvrement flash ' + score + ' octet(s).');

          let appsCouverte = null;
          let firmware = null;
          if (score > 0) {
            let modeleEssai = modele;
            if (!modeleEssai) {
              try { modeleEssai = detectModel(d.productName, bcdDevice, layout, d.serialNumber); } catch (e) { /* inconnu */ }
            }
            if (modeleEssai) {
              try {
                firmware = await this.uploadHeader(layout, modeleEssai);
                appsCouverte = zoneAppsCouverte(layout, firmware);
                this.note('  en-têtes lus : firmware ' + firmware.version + ', zone apps ' +
                  (Number.isFinite(firmware.externalAppsFlashStart) ? hex32(firmware.externalAppsFlashStart) + '→' + hex32(firmware.externalAppsFlashEnd) : 'inconnue') +
                  ' ; ' + (appsCouverte ? 'couverte par cette interface' : 'NON couverte') + '.');
              } catch (e) {
                this.note('  lecture des en-têtes impossible : ' + ((e && e.name) || 'Error') + ' ' + (e && e.message ? e.message : e));
              }
            }
          }
          essais.push({ c, layout, score, appsCouverte, firmware, configDescriptor });
        } catch (e) {
          const info = usbErrorInfo(e);
          erreurs.push(etiquette(c) + ' : ' + info.name + ' - ' + info.message);
          this.note(etiquette(c) + ' : ÉCHEC ' + info.name + ' - ' + info.message);
        }
      }

      // Priorité à l'interface qui couvre réellement la zone des apps
      // externes, puis au plus grand recouvrement avec la flash.
      essais.sort((a, b) => ((b.appsCouverte ? 1 : 0) - (a.appsCouverte ? 1 : 0)) || (b.score - a.score));
      this.essais = essais;
      const meilleur = essais[0];
      if (!meilleur || (meilleur.score <= 0 && meilleur.appsCouverte !== true)) {
        throw new Error('Aucune interface DFU ne donne accès à la flash de la calculatrice.' + (erreurs.length ? '\n' + erreurs.join('\n') : ''));
      }
      this.interfaceNumber = meilleur.c.interfaceNumber;
      this.alternateSetting = meilleur.c.alternateSetting;
      await d.selectAlternateInterface(this.interfaceNumber, this.alternateSetting);
      this.memoryLayout = meilleur.layout;
      this.firmwarePreLu = meilleur.firmware;
      const fd = meilleur.configDescriptor
        ? parseDfuFunctionalDescriptor(meilleur.configDescriptor, this.interfaceNumber, this.alternateSetting)
        : null;
      if (fd) this.note('Descripteur DFU : wTransferSize=' + fd.wTransferSize + ', bcdDFUVersion=0x' + fd.bcdDFUVersion.toString(16) + '.');
      this.note('Interface DFU retenue : ' + etiquette(meilleur.c) + '.');
      return this;
    }

    async close() {
      if (this.device.opened) await this.device.close();
    }

    /* Cherche une interface/alternate dont la carte mémoire couvre TOUS les
     * éléments d'un .dfu, et bascule dessus si nécessaire. */
    async planifierFirmware(elements) {
      const planifier = root.RoseFlasher && root.RoseFlasher.planifierFlash;
      if (!planifier) throw new Error('planifierFlash indisponible.');
      const essais = (this.essais || []).slice();
      if (!essais.some((e) => e.layout === this.memoryLayout)) {
        essais.push({
          c: { interfaceNumber: this.interfaceNumber, alternateSetting: this.alternateSetting },
          layout: this.memoryLayout,
        });
      }
      let meilleur = null;
      for (const essai of essais) {
        const plan = planifier(essai.layout, elements);
        if (!meilleur) meilleur = { essai, plan };
        if (plan.ok) { meilleur = { essai, plan }; break; }
      }
      if (meilleur && meilleur.plan.ok) {
        const e = meilleur.essai;
        if (e.c.interfaceNumber !== this.interfaceNumber || e.c.alternateSetting !== this.alternateSetting) {
          this.note('Firmware : bascule sur interface ' + e.c.interfaceNumber + ' alt ' + e.c.alternateSetting + ' (couvre tous les éléments).');
          this.interfaceNumber = e.c.interfaceNumber;
          this.alternateSetting = e.c.alternateSetting;
          await this.device.selectAlternateInterface(this.interfaceNumber, this.alternateSetting);
        }
        this.memoryLayout = e.layout;
        return { ok: true, plan: meilleur.plan, layout: e.layout };
      }
      return { ok: false, plan: meilleur ? meilleur.plan : { ok: false, elements: [] }, layout: this.memoryLayout };
    }

    async requestIn(request, length, value) {
      const r = await this.device.controlTransferIn({
        requestType: 'class', recipient: 'interface', request,
        value: value || 0, index: this.interfaceNumber,
      }, length);
      if (r.status !== 'ok') throw new Error('controlTransferIn : statut ' + r.status);
      return r.data;
    }

    async requestOut(request, data, value) {
      const r = await this.device.controlTransferOut({
        requestType: 'class', recipient: 'interface', request,
        value: value || 0, index: this.interfaceNumber,
      }, data);
      if (r.status !== 'ok') throw new Error('controlTransferOut : statut ' + r.status);
      return r.bytesWritten;
    }

    async getState() {
      const dv = await this.requestIn(DFU.GETSTATE, 1);
      return dv.getUint8(0);
    }

    async getStatus() {
      const dv = await this.requestIn(DFU.GETSTATUS, 6);
      return {
        status: dv.getUint8(0),
        pollTimeout: dv.getUint32(1, true) & 0xFFFFFF,
        state: dv.getUint8(4),
      };
    }

    async abortToIdle() {
      await this.requestOut(DFU.ABORT);
      let state = await this.getState();
      if (state === STATE.ERROR) {
        await this.requestOut(DFU.CLRSTATUS);
        state = await this.getState();
      }
      if (state !== STATE.DFU_IDLE) throw new Error('État ' + state + ' au lieu de DFU_IDLE (2).');
    }

    sleep(ms) { return new Promise((r) => setTimeout(r, ms)); }

    async pollUntil(predicate, pollTimeout) {
      let st = await this.getStatus();
      if (st.status !== STATUS_OK) throw new Error('Statut DFU ' + st.status + ' au lieu de OK (0).');
      let wait = pollTimeout != null ? pollTimeout : st.pollTimeout;
      while (!predicate(st.state) && st.state !== STATE.ERROR) {
        if (wait) await this.sleep(wait);
        st = await this.getStatus();
        if (st.status !== STATUS_OK) throw new Error('Statut DFU ' + st.status + ' au lieu de OK (0).');
      }
      return st;
    }

    async setAddress(address) {
      let st;
      do {
        await this.requestOut(DFU.DNLOAD, setAddressFrame(address));
        st = await this.pollUntil((s) => s !== STATE.DOWNLOAD_BUSY, 0);
      } while (st.state !== STATE.DOWNLOAD_IDLE);
    }

    async eraseSegment(address) {
      let state = await this.getState();
      if (state !== STATE.DFU_IDLE) await this.abortToIdle();
      await this.requestOut(DFU.DNLOAD, eraseFrame(address), 0);
      let st = await this.getStatus();
      if (st.status !== STATUS_OK) throw new Error('Effacement refusé (statut ' + st.status + ').');
      while (st.state === STATE.DOWNLOAD_BUSY) {
        st = await this.pollUntil((s) => s !== STATE.DOWNLOAD_BUSY);
        if (st.status !== STATUS_OK) throw new Error('Effacement refusé (statut ' + st.status + ').');
      }
    }

    async upload(address, length, progress, alt) {
      const altSetting = alt || 0;
      await this.device.selectAlternateInterface(this.interfaceNumber, altSetting);
      try {
        const state = await this.getState();
        if (state !== STATE.DFU_IDLE) await this.abortToIdle();
        await this.setAddress(address);
        await this.abortToIdle();
        const out = new Uint8Array(length);
        let done = 0;
        let block = 2;
        if (progress) progress(0);
        while (done < length) {
          const want = Math.min(this.transferSize, length - done);
          const dv = await this.requestIn(DFU.UPLOAD, want, block++);
          const chunk = bytesOf(dv);
          if (chunk.byteLength === 0) break;
          out.set(chunk, done);
          done += chunk.byteLength;
          if (progress) progress(done / length);
        }
        await this.abortToIdle();
        return out;
      } finally {
        if (altSetting !== 0) {
          try { await this.device.selectAlternateInterface(this.interfaceNumber, 0); } catch (e) { /* débranché */ }
        }
      }
    }

    async download(address, data, progress, alt) {
      const altSetting = alt || 0;
      await this.device.selectAlternateInterface(this.interfaceNumber, altSetting);
      try {
        let pos = 0;
        let addr = address;
        if (progress) progress(0);
        while (pos < data.length) {
          const chunkLen = Math.min(data.length - pos, this.transferSize);
          await this.setAddress(addr);
          const written = await this.requestOut(DFU.DNLOAD, data.slice(pos, pos + chunkLen), 2);
          await this.pollUntil((s) => s === STATE.DOWNLOAD_IDLE);
          addr += chunkLen;
          pos += written;
          if (progress) progress(pos / data.length);
        }
      } finally {
        if (altSetting !== 0) {
          try { await this.device.selectAlternateInterface(this.interfaceNumber, 0); } catch (e) { /* débranché */ }
        }
      }
    }

    /* Quitte le DFU : adresse de saut puis DNLOAD vide -> MANIFEST. */
    async leave(address) {
      await this.setAddress(address);
      await this.requestOut(DFU.DNLOAD, new ArrayBuffer(0), 2);
      await this.pollUntil((s) => s === STATE.MANIFEST);
    }

    /* ---------- lecture des descripteurs ---------- */

    async getConfiguration() {
      const dv = await this.device.controlTransferIn({ requestType: 'standard', recipient: 'device', request: 8, value: 0, index: 0 }, 1);
      if (dv.status !== 'ok') throw new Error('getConfiguration : ' + dv.status);
      return dv.data.getUint8(0);
    }

    async getInterface() {
      const dv = await this.device.controlTransferIn({ requestType: 'standard', recipient: 'interface', request: 10, value: 0, index: this.interfaceNumber }, 1);
      if (dv.status !== 'ok') throw new Error('getInterface : ' + dv.status);
      return dv.data.getUint8(0);
    }

    async getConfigurationDescriptor(index) {
      let dv = await this.device.controlTransferIn({ requestType: 'standard', recipient: 'device', request: 6, value: index | (2 << 8), index: 0 }, 4);
      if (dv.status !== 'ok') throw new Error('getConfigurationDescriptor (taille) : ' + dv.status);
      const total = dv.data.getUint16(2, true);
      dv = await this.device.controlTransferIn({ requestType: 'standard', recipient: 'device', request: 6, value: index | (2 << 8), index: 0 }, total);
      if (dv.status !== 'ok') throw new Error('getConfigurationDescriptor : ' + dv.status);
      return dv.data;
    }

    async getStringDescriptor(index) {
      const dv = await this.device.controlTransferIn({ requestType: 'standard', recipient: 'device', request: 6, value: index | (3 << 8), index: 1033 }, 255);
      if (dv.status !== 'ok') throw new Error('getStringDescriptor : ' + dv.status);
      const bytes = bytesOf(dv.data);
      if (bytes[1] !== 3) throw new Error('Type de descripteur inattendu : ' + bytes[1]);
      // bLength, bDescriptorType puis chaîne UTF-16LE.
      const u16 = new Uint16Array(bytes.buffer.slice(bytes.byteOffset + 2, bytes.byteOffset + (bytes.byteLength & ~1)));
      return new TextDecoder('utf-16le').decode(u16);
    }

    async getDeviceDescriptor() {
      const dv = await this.device.controlTransferIn({ requestType: 'standard', recipient: 'device', request: 6, value: 1 << 8, index: 0 }, 255);
      if (dv.status !== 'ok') throw new Error('getDeviceDescriptor : ' + dv.status);
      return bytesOf(dv.data);
    }

    /* Lit la carte mémoire publiée par la calculatrice (chaîne du descripteur
     * d'interface, format DfuSe). */
    async getMemoryLayout() {
      const config = await this.getConfiguration();
      const descriptor = await this.getConfigurationDescriptor(config - 1);
      const bytes = bytesOf(descriptor);
      this.lastConfigDescriptor = bytes;
      // GET_INTERFACE renvoie l'alternate setting actif (pas le numéro
      // d'interface) : c'est une vérification, pas la source du numéro.
      let altActif = this.alternateSetting;
      try { altActif = await this.getInterface(); } catch (e) { /* certains appareils refusent */ }
      const chercher = (alt) => {
        let offset = 9;
        while (offset < bytes.length) {
          const len = bytes[offset];
          const type = bytes[offset + 1];
          if (type === 4 && bytes[offset + 2] === this.interfaceNumber && bytes[offset + 3] === alt) {
            return bytes[offset + 8];
          }
          offset += len;
        }
        return -1;
      };
      // GET_INTERFACE peut être buggé ou absent : on retombe sur l'alternate
      // qu'on vient de sélectionner, puis sur n'importe quel alternate de
      // l'interface.
      let iInterface = chercher(altActif);
      if (iInterface < 0 && altActif !== this.alternateSetting) iInterface = chercher(this.alternateSetting);
      if (iInterface < 0) {
        let offset = 9;
        while (offset < bytes.length && iInterface < 0) {
          const len = bytes[offset];
          if (bytes[offset + 1] === 4 && bytes[offset + 2] === this.interfaceNumber) iInterface = bytes[offset + 8];
          offset += len;
        }
      }
      if (iInterface <= 0) throw new Error('Cette interface n\'a pas de chaîne de description mémoire (iInterface=' + iInterface + ').');
      return parseMemoryLayout(await this.getStringDescriptor(iInterface));
    }

    async getSerialNumber(model) {
      const serial = this.device.serialNumber;
      if (serial && serial.length === 16) return serial;
      const sig = await this.upload(model.ElectronicSignatureAddress - 1, 13);
      const hex = toHex(sig.subarray(1, 13));
      const chars = (hex.match(/\w{2}/g) || []).map((h) => String.fromCharCode(parseInt(h, 16))).join('');
      return btoa(chars);
    }

    async detectModel(memoryLayout) {
      const desc = await this.getDeviceDescriptor();
      const bcdDevice = (desc[13] << 8) + desc[12];
      return detectModel(this.device.productName, bcdDevice, memoryLayout, this.device.serialNumber);
    }

    /* ---------- extraction des infos de la calculatrice ---------- */

    async uploadHeader(memoryLayout, model) {
      const info = {
        version: '0.0.0', patch: '0000000', userlandVersion: 'unknown',
        trampolineAddress: 'unknown',
        externalAppsFlashStart: 'unknown', externalAppsFlashEnd: 'unknown',
        externalAppsRamStart: 'unknown', externalAppsRamEnd: 'unknown',
        deviceNameFlashStart: 'unknown', deviceNameFlashEnd: 'unknown',
        storageAddress: 'unknown', storageSize: 4096,
      };
      const lire = async (adresse, taille, alt) => {
        try {
          if (alt) isAddressValidRAM(model, adresse, taille);
          else isAddressValidFlash(model, adresse, taille);
          return await this.upload(adresse, taille, undefined, alt || 0);
        } catch (e) {
          this.note('lecture ' + hex32(adresse) + ' (' + taille + ' o) impossible : ' +
            ((e && e.name) || 'Error') + ' ' + (e && e.message ? e.message : e));
          return null;
        }
      };
      const lireHeaderFirmware = async (offset, size) => {
        const data = await lire(memoryLayout[0].address + offset, size, 0);
        if (data && startsWith(data, magic(FLASH_MAGIC)) && endsWith(data, magic(FLASH_MAGIC))) {
          parseFirmwareHeader(data, info);
          return true;
        }
        return false;
      };
      if (await lireHeaderFirmware(HEADER0.offset, HEADER0.size)) return info;
      if (await lireHeaderFirmware(HEADER1.offset, HEADER1.size)) return info;

      // Slot info en RAM (alternate 1) : pointeurs vers les en-têtes.
      let slot = null;
      const slotRaw = await lire(model.RAMAddressStart, HEADER2.slotInfoSize, 1);
      if (slotRaw) {
        slot = parseSlotInfo(slotRaw);
        if (slot) {
          this.note('Slot info : noyau ' + hex32(slot.kernelHeaderAddress) + ', userland ' + hex32(slot.userlandHeaderAddress) + '.');
        } else {
          this.note('Slot info absente/corrompue à ' + hex32(model.RAMAddressStart) +
            ' (début : ' + toHex(slotRaw.subarray(0, 4)) + ', attendu ' + SLOT_MAGIC + ').');
        }
      }

      if (slot) {
        const kernel = await lire(slot.kernelHeaderAddress, HEADER2.kernelHeaderSize, 0);
        if (kernel) parseFirmwareHeader(kernel, info);
        const userland = await lire(slot.userlandHeaderAddress, HEADER2.userlandMaxHeaderSize, 0);
        if (userland && startsWith(userland, magic(USERLAND_MAGIC))) {
          const p = parseUserlandHeader(userland, info);
          if (p >= 0 && startsWith(userland.subarray(p), magic(USERLAND_MAGIC))) {
            info.trampolineAddress = slot.userlandHeaderAddress + p + magic(USERLAND_MAGIC).length + HEADER2.userlandISRSize;
            return info;
          }
        }
        this.note('En-tête userland illisible ou invalide à ' + hex32(slot.userlandHeaderAddress) + '.');
      }

      // Repli : l'en-tête userland est au début de la zone userland, c'est à
      // dire à la base d'un slot + 64 Kio (kernel) ou + 128 Kio (kernel +
      // données supplémentaires). On tente aussi le début des segments DFU.
      const bases = new Set();
      for (const seg of memoryLayout) bases.add(seg.address);
      if (model.ExternalFlashStart >= 0) {
        bases.add(model.ExternalFlashStart);
        bases.add(model.ExternalFlashStart + (model.ExternalFlashEnd - model.ExternalFlashStart) / 2);
      }
      for (const base of bases) {
        for (const offset of [0x10000, 0x20000]) {
          const adresse = base + offset;
          const data = await lire(adresse, HEADER2.userlandMaxHeaderSize, 0);
          if (data && startsWith(data, magic(USERLAND_MAGIC))) {
            const p = parseUserlandHeader(data, info);
            if (p >= 0 && startsWith(data.subarray(p), magic(USERLAND_MAGIC))) {
              info.trampolineAddress = adresse + p + magic(USERLAND_MAGIC).length + HEADER2.userlandISRSize;
              this.note('En-tête userland trouvé par adresse de repli : ' + hex32(adresse) + '.');
              return info;
            }
          }
        }
      }
      throw new Error('En-tête userland introuvable (slot info puis adresses de repli). ' +
        'Fais un DUMP MÉMOIRE et envoie le journal.');
    }

    async extractInfos() {
      if (this.infos) return this.infos;
      const memoryLayout = this.memoryLayout || await this.getMemoryLayout();
      const model = await this.detectModel(memoryLayout);
      const firmware = this.firmwarePreLu || await this.uploadHeader(memoryLayout, model);
      const serialNumber = await this.getSerialNumber(model);
      this.infos = { serialNumber, model, memoryLayout, firmware };
      return this.infos;
    }
  }

  root.RoseFlasher = root.RoseFlasher || {};
  Object.assign(root.RoseFlasher, {
    DFU: DFU, DFU_STATE: STATE, USB_IDS: { VID, PID }, MODELS, DfuDevice,
    parseMemoryLayout, parseSlotInfo, parseFirmwareHeader, parseUserlandHeader,
    setAddressFrame, eraseFrame, detectModel, isAddressValidFlash, isAddressValidRAM,
    magic, startsWith, endsWith, cString, toHex, pagesToErase,
    contientFlashInterne, usbErrorInfo, formaterErreurUsb,
    listerCandidatsDfu, parseDfuFunctionalDescriptor,
    fenetresFlash, scoreLayoutFlash, decrireLayout, zoneAppsCouverte, modeleDepuisProduit,
    hexdump,
  });
})(typeof globalThis !== 'undefined' ? globalThis : this);
