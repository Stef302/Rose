/* Rose Flasheur - catalogue des applications Rose pour NumWorks.
 *
 * Métadonnées seulement (pas de DOM) : la page les affiche et les tests Node
 * vérifient que les fichiers, noms et empreintes correspondent.
 */
(function (root) {
  'use strict';

  const CATALOGUE = [
    {
      id: 'mini-rose',
      nom: 'Mini Rose',
      surtitre: 'LE MOTEUR SEUL',
      fichier: 'apps/mini-rose.nwa',
      versionRose: '0.1.98',
      sha256: '8dd726f44ad2205ecee058dcb811e2f44653c93810b3191f3647eb597f4e652e',
      description: 'La variante minimale du langage : le moteur Rose réduit à l\'essentiel, sans menus ni éditeur. Sur l\'écran de la calculatrice, tu lances, tu calcules, tu quittes.',
      points: ['moteur Rose minimal', 'sans reset : retour à l\'accueil à l\'allumage', 'la plus petite des deux'],
    },
    {
      id: 'rose-studio',
      nom: 'Rose Studio',
      surtitre: 'TOUTE L\'APP AUTOUR',
      fichier: '../../telechargements/Rose-Studio.nwa',
      versionRose: '0.1.98',
      sha256: '08ab4b13fe76fae2b7ef002ef6c7c297198104e73fb0f0bb43e9dcc3a18172e5',
      description: 'Le moteur Rose avec l\'application complète autour : éditeur de code, menus, palette de symboles, écrans de réglages et interface de la calculatrice.',
      points: ['éditeur + menus + UI', 'palette de symboles', 'pour écrire et lancer du Rose sur la machine'],
    },
  ];

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.CATALOGUE = CATALOGUE;
})(typeof globalThis !== 'undefined' ? globalThis : this);
