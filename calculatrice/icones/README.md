# Icône définitive de Rose Studio

Seule la variante définitive est conservée : `v3plus_noire.nwa`, qui s'affiche
sous le nom **Rose Studio** (tuile noire + rose officielle, base V3+).

- taille : 92 928 o
- sha256 : `31dbe93d4c4313ec9629e487f8390cc7a2fe0490cdb3867a0087d95ed4efd8f6`
- icône : tuile noire, rose officielle (`docs/assets/img/logorose.svg`)
- contenu : base V3+ (`calculatrice/ui6_v3plus.c`) reconstruite avec la
  lecture des scripts embarqués (`eadk_external_data`, lot `ROSEPK01`) et le
  redessin différentiel par lignes (méthode A, officielle)

Les six autres variantes (`rose_rouge`, `rose_noire`, `rose_rouge_blanche`,
`rose_ancienne`, `rose_mini`, `v3plus_rouge`), leurs captures PNG/NWI et les
scripts de génération ont été supprimés : l'utilisateur a choisi la tuile
noire. L'historique reste disponible dans git.

Le flasheur du site propose cette app dans `docs/outils/flasher/apps/rose-studio.nwa`.
