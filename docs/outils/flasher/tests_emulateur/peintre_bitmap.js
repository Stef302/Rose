/* Peintre de texte bitmap pour les tests Node (pas de canvas) : utilise la
 * police 7x14 générée dans police_bitmap.js, agrandie x2 pour la grande. */
(function (root) {
  'use strict';
  const police = root.RoseFlasher.POLICE_BITMAP;

  function peindreTexte(x, y, texte, grande, fg, bg, ecran) {
    const echelle = grande ? 2 : 1;
    const larg = police.large * echelle, haut = police.haut * echelle;
    const y0 = y | 0, x0 = x | 0;
    if (bg) ecran.rectangle(x0, y0, larg * texte.length, haut, bg);
    let cx = x0;
    for (let k = 0; k < texte.length; k++) {
      const code = texte.charCodeAt(k);
      const idx = (code >= 32 && code < 127) ? code - 32 : 95;
      for (let j = 0; j < police.haut; j++) {
        const bits = police.donnees[idx * police.haut + j];
        if (!bits) continue;
        for (let i = 0; i < police.large; i++) {
          if (!(bits & (1 << i))) continue;
          const px = cx + i * echelle, py = y0 + j * echelle;
          if (echelle === 1) {
            if (px >= 0 && px < ecran.largeur && py >= 0 && py < ecran.hauteur) {
              ecran.pixels[py * ecran.largeur + px] = fg;
            }
          } else {
            ecran.rectangle(px, py, echelle, echelle, fg);
          }
        }
      }
      cx += larg;
    }
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.peindreTexteBitmap = peindreTexte;
})(typeof globalThis !== 'undefined' ? globalThis : this);
