/* Rose Flasheur - catalogue des applications Rose pour NumWorks.
 *
 * Métadonnées seulement (pas de DOM) : la page les affiche et les tests Node
 * vérifient que les fichiers, noms et empreintes correspondent.
 */
(function (root) {
  'use strict';

  const CATALOGUE = [
    {
      id: 'rose-studio',
      nom: 'Rose Studio',
      surtitre: 'TOUTE L\'APP AUTOUR',
      fichier: 'apps/rose-studio.nwa',
      versionRose: '0.1.98',
      sha256: 'c32a405cc9a0a15914c20034aa96081fbfe4c89ba857c2da307e00b25972daaf',
      description: 'Le moteur Rose avec l\'application complète autour : éditeur de code, menus, palette de symboles, écrans de réglages et interface de la calculatrice. Version définitive, icône tuile noire + rose.',
      points: ['éditeur + menus + UI', 'palette de symboles', 'version définitive (tuile noire)'],
    },
  ];

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.CATALOGUE = CATALOGUE;
})(typeof globalThis !== 'undefined' ? globalThis : this);
