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
      fichier: 'apps/variantes/v3plus_noire.nwa',
      versionRose: '0.1.98',
      sha256: 'a60327641606f472d93eb8c16c5b4e6b8017534080454a2431e4e31b668585ce',
      description: 'Le moteur Rose avec l\'application complète autour : éditeur de code, menus, palette de symboles, écrans de réglages et interface de la calculatrice. Version définitive, icône tuile noire + rose.',
      points: ['éditeur + menus + UI', 'palette de symboles', 'version définitive (tuile noire)'],
    },
  ];

  /* Les 7 variantes d'icônes : même app complète que Rose Studio, seule
   * l'icône change - pour choisir son look avant d'installer. */
  const VARIANTES = [
    {
      id: 'rose-rouge', nom: 'Rose Rouge', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/rose_rouge.nwa', versionRose: '0.1.98',
      sha256: '5a3e2845a8986a4802905165ca5ad8e695ad1e16796d8aa77da63722398fee9e',
      description: 'App complète, icône rose rouge.',
    },
    {
      id: 'rose-noire', nom: 'Rose Noire', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/rose_noire.nwa', versionRose: '0.1.98',
      sha256: '038176db3d89e4ce7be1f5a3458109b252629b9d8375f2d0951b7300d0726819',
      description: 'App complète, icône rose noire.',
    },
    {
      id: 'rose-rouge-blanche', nom: 'Rose Rouge B', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/rose_rouge_blanche.nwa', versionRose: '0.1.98',
      sha256: 'b2d53a75ca3997a1209eba5e2a757979ec5bf6792f965144ae631c656736bd49',
      description: 'App complète, icône rose rouge et blanche.',
    },
    {
      id: 'rose-ancienne', nom: 'Rose Ancienne', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/rose_ancienne.nwa', versionRose: '0.1.98',
      sha256: 'a9e706031ff58cf4fd6cd56fc903b3875cbb1da71a172478e9269f23d7f2f23a',
      description: 'App complète, ancienne icône historique.',
    },
    {
      id: 'rose-mini', nom: 'Rose Mini', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/rose_mini.nwa', versionRose: '0.1.98',
      sha256: '36077e80a1c0b40989f1c5f92bc54c57d2e13533b90413a34f08ce820ccf717d',
      description: 'App complète, icône compacte.',
    },
    {
      id: 'v3plus-rouge', nom: 'V3+ Rouge', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/v3plus_rouge.nwa', versionRose: '0.1.98',
      sha256: 'db7535aeb565df4c64b3723aac970625150bf8065817ec6ee7f21772c6f172c1',
      description: 'App complète, tuile V3+ rouge.',
    },
    {
      id: 'v3plus-noire', nom: 'Rose Studio', surtitre: 'VARIANTE D\'ICÔNE',
      fichier: 'apps/variantes/v3plus_noire.nwa', versionRose: '0.1.98',
      sha256: 'a60327641606f472d93eb8c16c5b4e6b8017534080454a2431e4e31b668585ce',
      description: 'App complète, tuile noire - la version définitive de Rose Studio.',
    },
  ];

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.CATALOGUE = CATALOGUE;
  root.RoseFlasher.VARIANTES = VARIANTES;
})(typeof globalThis !== 'undefined' ? globalThis : this);
