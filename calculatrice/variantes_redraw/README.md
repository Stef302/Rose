# Variantes de redessin de Rose Studio (A/B/C/D)

Quatre `.nwa` de test, tous bâtis sur **Rose V3+** (`calculatrice/ui6_v3plus.c`,
la base qui survit à la veille sans bouillie) avec la lecture des scripts
embarqués. Le nom affiché par la calculatrice est « Rose Studio - A/B/C/D ».

Reconstruits depuis la source à jour (HEAD `bc21291`, qui inclut le lot
`ROSEPK01` vide automatique et les scripts via la HAL), plus les correctifs
de cette passe : affichage UTF-8 fidèle (séquences de 1 à 4 octets copiées
entières, jamais d'octet isolé) et gestionnaire de scripts (BACK de
l'éditeur → liste → menu). Le même source sert aux quatre méthodes :
`-DROSE_REDRAW=1..4` (0 = V3+ d'origine). Le nom d'app vient de
`-DROSE_APP_NOM`.

## Gestionnaire de scripts

- Menu → **Scripts** (présent seulement si des scripts sont embarqués, ou si
  le lot est invalide) → liste nom + taille.
- OK ouvre le script dans l'éditeur ; **BACK revient à la liste**, puis
  **BACK au menu**, puis quitte. L'éditeur ne garde pas le script embarqué
  (le menu Editeur retrouve le script précédent, ou un éditeur vide).
- Un script tronqué (plus de 16 lignes ou 44 colonnes) est annoncé :
  « embarque (tronque) : lecture seule ».

| Méthode | Principe |
|---|---|
| **A** | Redessin différentiel : seules les lignes / zones modifiées sont repeintes (2 lignes de menu ou de liste, 1 ligne d'éditeur + curseur). |
| **B** | Aucun redessin sur Idle/None/Timeout : seuls les événements réels repeignent ; au repos, seul le curseur clignote. |
| **C** | Zone de contenu seule : la barre de titre n'est redessinée que si son texte change (écran, numéro de ligne) ; sinon on efface et repeint sous le bandeau. |
| **D** | Double tampon de la liste d'affichage : la trame (rectangles + textes) est comparée à la précédente, seules les opérations absentes ou recouvertes sont rejouées ; trame identique = zéro appel. |

## Mesures (qemu ARM, EADK simulée, trames reconstruites puis comparées pixel à pixel)

Scénarios rejoués : repos (6 Idle), flèches du menu (4), flèches dans
l'éditeur (6, après ouverture d'un script embarqué), ON_OFF (événement 8,
écran perdu puis repeint, 2 fois). `R` = appels `push_rect_uniform` par
événement.

| Méthode | Flèche menu | Flèche éditeur | Au repos (Idle) | Après ON_OFF | Taille `.nwa` | SHA-256 | Lien raw |
|---|---|---|---|---|---|---|---|
| V3+ origine (réf.) | 4 | 4 | 4 | 4 | 87 496 o | `e2637522…` | [apps/rose-studio.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/docs/outils/flasher/apps/rose-studio.nwa) |
| **A** | **2** | **1–2** | **0** | 4 puis 0 | 92 932 o | `458016c3d89469763a43f69e0f0912867c3990557ed11fad31028face8e6fc21` | [rose_studio_A.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_A.nwa) |
| **B** | 4 | 4 | **0** | 4 puis 0 | 91 212 o | `431f1d832398e31f21e266e12847041ce4e3df7bb60d29ca8979343138da0226` | [rose_studio_B.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_B.nwa) |
| **C** | 3 | 3–4 | **0** | 4 puis 0 | 91 724 o | `9c57054e5ec494bd0f49497cec271784081d30a8c8e474eb221e7aef3d160bcb` | [rose_studio_C.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_C.nwa) |
| **D** | **2** | **2** | **0** | 4 puis 0 | 94 040 o | `e8d8bcfc0f103d50af8ab3f6f52b17a9fe2ea0793aaff0ca3c972d549105f306` | [rose_studio_D.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_D.nwa) |

- Toutes les trames finales sont **identiques pixel à pixel** à la référence
  (hash et RLE comparés, 5 scénarios × 5 modes) ; y compris après ON_OFF, où
  l'écran est vidé puis doit être entièrement repeint.
- `A` gagne sur toutes les flèches ; `B` ne gagne qu'au repos ; `C` est
  intermédiaire ; `D` gagne sur les flèches et le repos mais coûte cher quand
  l'écran change entièrement (12–13 rectangles à l'ouverture d'un écran).
- Aucune variante ne change le traitement ON_OFF de la V3+ : l'événement 8
  repeint toujours tout (et invalide le tampon de D).

## Tests de cette passe

- UTF-8 : lot de 4 scripts (accents + `√π`, ligne longue, emoji 4 octets,
  coupe au milieu d'un `é`) ouvert par rejeu de touches ; chaque ligne
  affichée est décodée UTF-8 valide, préfixe octet pour octet de la source, et
  la troncature tombe sur une frontière de séquence.
- Navigation : ouverture d'un script, BACK → liste, BACK → menu, BACK → sortie
  propre ; puis menu → Editeur et vérification que le script embarqué n'est
  plus rouvert.
- Non-régression : les 4 captures UI (menu, éditeur, exemples, symboles) sont
  octet pour octet identiques à la source d'avant correctifs ; lot vide ==
  aucune donnée (pas d'entrée Scripts).
- Chaque `.nwa` est validé `nwlink nwa-name` (« Rose Studio - X ») et
  `nwlink nwa-bin … -d script.bin`.
