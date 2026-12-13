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
      fichier: 'apps/rose-studio.nwa',
      versionRose: '0.1.98',
      sha256: 'a60327641606f472d93eb8c16c5b4e6b8017534080454a2431e4e31b668585ce',
      description: 'Le moteur Rose avec l\'application complète autour : éditeur de code, menus, palette de symboles, écrans de réglages et interface de la calculatrice. Version définitive, icône tuile noire + rose.',
      points: ['éditeur + menus + UI', 'palette de symboles', 'version définitive (tuile noire)'],
    },
  ];

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.CATALOGUE = CATALOGUE;
})(typeof globalThis !== 'undefined' ? globalThis : this);
