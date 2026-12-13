/* Rose Flasheur - catalogue des applications Rose pour NumWorks.
 *
 * Métadonnées seulement (pas de DOM) : la page les affiche et les tests Node
 * vérifient que les fichiers, noms et empreintes correspondent.
 */
(function (root) {
  'use strict';

  /* Contenu éditorial (non régénéré par le script de synchronisation). */
  const ROSE_STUDIO = {
    surtitre: 'TOUTE L\'APP AUTOUR',
    description: 'Le moteur Rose avec l\'application complète autour : éditeur de code, menus, palette de symboles, écrans de réglages et interface de la calculatrice. Version définitive, icône tuile noire + rose.',
    points: ['éditeur + menus + UI', 'palette de symboles', 'version définitive (tuile noire)'],
  };

  /* Bloc CATALOGUE régénéré par scripts/sync_catalogue_flasher.sh : nom,
   * version, SHA-256 et taille sont lus dans le .nwa officiel. */
  const CATALOGUE = [
    // CATALOGUE:DEBUT (généré par scripts/sync_catalogue_flasher.sh)
    {
      ...ROSE_STUDIO,
      id: 'rose-studio',
      nom: 'Rose Studio',
      fichier: 'apps/rose-studio.nwa',
      versionRose: '0.1.98',
      sha256: '046fc6e62f4952e801b256c936634ae14e963394d5d6f2938a17e31828ebc4b3',
      taille: 101144,
    },
    // CATALOGUE:FIN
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
