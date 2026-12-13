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
      sha256: '97ac871b8dbabfaafd6f1cbb569061c8abb8f234b30567b69d69d6fff332946f',
      description: 'Le moteur Rose avec l\'application complète autour : éditeur de code, menus, palette de symboles, écrans de réglages et interface de la calculatrice. Version définitive, icône tuile noire + rose.',
      points: ['éditeur + menus + UI', 'palette de symboles', 'version définitive (tuile noire)'],
    },
  ];

  /* Captures réelles de l'UI Rose Studio (rejouées depuis les traces qemu
   * calculatrice/clavier_qemu/captures_ui par scripts/rendre_captures_flasher.py). */
  const CAPTURES = [
    { fichier: 'captures/menu.png', titre: 'Menu', alt: 'Menu principal de Rose Studio : Editeur, Exemples, Aide, A propos.' },
    { fichier: 'captures/edition.png', titre: 'Éditeur et console', alt: 'Éditeur de code Rose, script saisi et résultat = 24 affiché par la console.' },
    { fichier: 'captures/symboles.png', titre: 'Palette de symboles', alt: 'Palette de symboles de l\'éditeur : opérateurs, parenthèses, comparaisons.' },
    { fichier: 'captures/exemples.png', titre: 'Exemples', alt: 'Liste des exemples de scripts Rose fournis avec l\'application.' },
  ];

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.CATALOGUE = CATALOGUE;
  root.RoseFlasher.CAPTURES = CAPTURES;
})(typeof globalThis !== 'undefined' ? globalThis : this);
