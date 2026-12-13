/* Rose Flasheur - firmware NumWorks : lecture d'un fichier DfuSe (.dfu),
 * extraction de version, comparaison et plan de flashage.
 *
 * Format DfuSe (UM0391) :
 *   "DfuSe" | version u8 | taille u32 | nb cibles u8
 *   par cible : "Target" | alt u8 | nommé u32 | nom 255 o | taille u32 |
 *               nb éléments u32
 *     par élément : adresse u32 | taille u32 | données
 *   suffixe 16 o : device u16 | product u16 | vendor u16 | dfu u16 |
 *                  "UFD" | longueur u8 | crc32 u32
 */
(function (root) {
  'use strict';

  function u16(b, p) { return b[p] | (b[p + 1] << 8); }
  function u32(b, p) { return (b[p] | (b[p + 1] << 8) | (b[p + 2] << 16) | (b[p + 3] << 24)) >>> 0; }
  function texte(b) { return new TextDecoder().decode(b); }
  function cString(b) {
    const fin = b.indexOf(0);
    return texte(b.subarray(0, fin < 0 ? b.length : fin));
  }
  function hex32(v) { return '0x' + (v >>> 0).toString(16).padStart(8, '0'); }

  function parseDfuSe(bytes) {
    const b = bytes instanceof Uint8Array ? bytes : new Uint8Array(bytes);
    if (b.length < 11 + 16 || texte(b.subarray(0, 5)) !== 'DfuSe') {
      throw new Error('Ce fichier n\'est pas un .dfu DfuSe (signature absente).');
    }
    const version = b[5];
    const tailleAnnoncee = u32(b, 6);
    const nbCibles = b[10];
    // Le champ dwLength de DfuSe exclut le suffixe de 16 octets.
    if (tailleAnnoncee !== b.length && tailleAnnoncee !== b.length - 16) {
      throw new Error('Longueur incohérente : ' + b.length + ' octets lus, ' + tailleAnnoncee + ' annoncés.');
    }
    let p = 11;
    const elements = [];
    let alternate = 0;
    let nomCible = '';
    for (let t = 0; t < nbCibles; t++) {
      if (texte(b.subarray(p, p + 6)) !== 'Target') throw new Error('Bloc cible invalide (signature « Target » absente).');
      alternate = b[p + 6];
      p += 7;
      const nomme = u32(b, p); p += 4;
      nomCible = nomme ? cString(b.subarray(p, p + 255)) : '';
      p += 255;
      const tailleCible = u32(b, p);
      const nbElements = u32(b, p + 4);
      p += 8;
      const debutCible = p;
      for (let i = 0; i < nbElements; i++) {
        if (p + 8 > b.length) throw new Error('Élément ' + i + ' tronqué.');
        const address = u32(b, p);
        const size = u32(b, p + 4);
        p += 8;
        if (p + size > b.length) throw new Error('Données de l\'élément ' + hex32(address) + ' tronquées.');
        elements.push({ address, size, data: b.subarray(p, p + size) });
        p += size;
      }
      if (p - debutCible !== tailleCible) throw new Error('Taille de cible incohérente.');
    }
    if (p + 16 > b.length) throw new Error('Suffixe DfuSe manquant.');
    const suffixe = {
      device: u16(b, p), product: u16(b, p + 2), vendor: u16(b, p + 4), dfu: u16(b, p + 6),
      ufd: texte(b.subarray(p + 8, p + 11)), longueur: b[p + 11], crc: u32(b, p + 12),
    };
    return { version, elements, alternate, nomCible, suffixe };
  }

  /* Cherche l'en-tête noyau (F00DC0DE + « x.y.z ») au début des éléments. */
  function extraireVersion(elements) {
    const magie = [0xF0, 0x0D, 0xC0, 0xDE];
    for (const el of elements) {
      const limite = Math.min(el.size - 16, 512);
      for (let o = 0; o <= limite; o += 4) {
        if (el.data[o] !== magie[0] || el.data[o + 1] !== magie[1] ||
            el.data[o + 2] !== magie[2] || el.data[o + 3] !== magie[3]) continue;
        const v = cString(el.data.subarray(o + 4, o + 12));
        if (/^\d+\.\d+(\.\d+)?/.test(v)) return v;
      }
    }
    return null;
  }

  /* Compare deux versions numériques (« 26.4.2 ») : -1, 0 ou 1. */
  function comparerVersions(a, b) {
    const na = String(a || '').match(/\d+/g) || [];
    const nb = String(b || '').match(/\d+/g) || [];
    const n = Math.max(na.length, nb.length);
    for (let i = 0; i < n; i++) {
      const x = parseInt(na[i] || '0', 10);
      const y = parseInt(nb[i] || '0', 10);
      if (x !== y) return x < y ? -1 : 1;
    }
    return 0;
  }

  /* Vérifie chaque élément contre la carte mémoire DFU et calcule les pages
   * à effacer. Renvoie { ok, elements:[{ element, pages, ok, erreur }] }. */
  function planifierFlash(memoryLayout, elements) {
    const pagesToErase = root.RoseFlasher && root.RoseFlasher.pagesToErase;
    if (!pagesToErase) throw new Error('pagesToErase indisponible.');
    const plan = elements.map((element) => {
      try {
        const pages = pagesToErase(memoryLayout, element.address, element.size);
        return { element, pages, ok: true, erreur: null };
      } catch (e) {
        return { element, pages: [], ok: false, erreur: e.message };
      }
    });
    return { ok: plan.every((p) => p.ok), elements: plan };
  }

  /* Exécute un plan validé sur un objet DFU (effacement puis écriture de
   * chaque élément). Séparé du DOM pour être testable avec un DFU simulé. */
  async function executerPlanFirmware(dfu, plan, onProgress) {
    const totalPages = plan.elements.reduce((n, e) => n + e.pages.length, 0) || 1;
    const totalOctets = plan.elements.reduce((n, e) => n + e.element.size, 0) || 1;
    let pagesFaites = 0, octetsFaits = 0;
    for (const pe of plan.elements) {
      if (!pe.ok) throw new Error('Élément inaccessible : ' + hex32(pe.element.address) + ' (' + pe.erreur + ').');
      for (const page of pe.pages) {
        await dfu.eraseSegment(page);
        pagesFaites++;
        if (onProgress) onProgress({ phase: 'erase', p: (pagesFaites / totalPages) * 0.5 });
      }
      await dfu.download(pe.element.address, pe.element.data, (p) => {
        if (onProgress) onProgress({ phase: 'write', p: 0.5 + 0.5 * (octetsFaits + p * pe.element.size) / totalOctets });
      });
      octetsFaits += pe.element.size;
    }
    if (onProgress) onProgress({ phase: 'fin', p: 1 });
  }

  root.RoseFlasher = root.RoseFlasher || {};
  Object.assign(root.RoseFlasher, {
    parseDfuSe, extraireVersion, comparerVersions, planifierFlash, executerPlanFirmware,
  });
})(typeof globalThis !== 'undefined' ? globalThis : this);
