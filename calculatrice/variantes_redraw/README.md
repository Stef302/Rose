# Variantes de redessin de Rose Studio (A/B/C/D)

Quatre `.nwa` de test, tous bâtis sur **Rose V3+** (`calculatrice/ui6_v3plus.c`,
la base qui survit à la veille sans bouillie) avec la lecture des scripts
embarqués. Le nom affiché par la calculatrice est « Rose Studio - A/B/C/D ».

Le même source sert aux quatre méthodes : `-DROSE_REDRAW=1..4` (0 = V3+
d'origine). Le nom d'app vient de `-DROSE_APP_NOM`.

| Méthode | Principe |
|---|---|
| **A** | Redessin différentiel : seules les lignes / zones modifiées sont repeintes (2 lignes de menu ou de liste, 1 ligne d'éditeur + curseur). |
| **B** | Aucun redessin sur Idle/None/Timeout : seuls les événements réels repeignent ; au repos, seul le curseur clignote. |
| **C** | Zone de contenu seule : la barre de titre n'est redessinée que si son texte change (écran, numéro de ligne) ; sinon on efface et repeint sous le bandeau. |
| **D** | Double tampon de la liste d'affichage : la trame (rectangles + textes) est comparée à la précédente, seules les opérations absentes ou recouvertes sont rejouées ; trame identique = zéro appel. |

## Mesures (qemu ARM, EADK simulée, trames reconstruites puis comparées pixel à pixel)

Scénarios rejoués : repos (6 Idle), flèches du menu (4), flèches dans l'éditeur
(6, après ouverture d'un script embarqué), ON_OFF (événement 8, écran perdu
puis repeint, 2 fois). `R` = appels `push_rect_uniform` par événement.

| Méthode | Flèche menu | Flèche éditeur | Au repos (Idle) | Après ON_OFF | Taille `.nwa` | SHA-256 | Lien raw |
|---|---|---|---|---|---|---|---|
| V3+ origine (réf.) | 4 | 4 | 4 | 4 | 87 496 o | `e2637522…` | [apps/rose-studio.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/docs/outils/flasher/apps/rose-studio.nwa) |
| **A** | **2** | **1–2** | **0** | 4 puis 0 | 90 076 o | `be8ffefcbaf7975b124c3ba420ed0daede92060dd4869af23b2100c108736f53` | [rose_studio_A.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_A.nwa) |
| **B** | 4 | 4 | **0** | 4 puis 0 | 88 432 o | `c0afb19231e790ca934b488dd966f308964b42ab07781c321a5cedab167400d2` | [rose_studio_B.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_B.nwa) |
| **C** | 3 | 3–4 | **0** | 4 puis 0 | 88 908 o | `04c0745f642da6258f7bd3b60ccc4fa544d35c0b3594ed10ecf169b6e089335e` | [rose_studio_C.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_C.nwa) |
| **D** | **2** | **2** | **0** | 4 puis 0 | 91 388 o | `7a67ee2fc24195a1d3d1708e65d36eae6a2dc5f3f3a843c3fdb5284040d27e04` | [rose_studio_D.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_D.nwa) |

- Toutes les trames finales sont **identiques pixel à pixel** à la référence
  (hash et RLE comparés, 5 scénarios × 5 modes) ; y compris après ON_OFF, où
  l'écran est vidé puis doit être entièrement repeint.
- `A` gagne sur toutes les flèches ; `B` ne gagne qu'au repos ; `C` est
  intermédiaire ; `D` gagne sur les flèches et le repos mais coûte cher quand
  l'écran change entièrement (12–13 rectangles à l'ouverture d'un écran).
- Aucune variante ne change le traitement ON_OFF de la V3+ : l'événement 8
  repeint toujours tout (et invalide le tampon de D).

## Validation

Chaque `.nwa` est validé `nwlink nwa-name` (« Rose Studio - X ») et
`nwlink nwa-bin … -d script.bin` (données externes acceptées). Les `.bin`
produits ne sont pas livrés.
