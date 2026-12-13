# Variantes de redessin de Rose Studio (A/B/C/D)

Quatre `.nwa` de test, tous bâtis sur **Rose V3+** (`calculatrice/ui6_v3plus.c`,
la base qui survit à la veille sans bouillie) avec la lecture des scripts
embarqués. Le nom affiché par la calculatrice est « Rose Studio - A/B/C/D ».

Reconstruits depuis la source à jour (HEAD `102d0b8`, md5
`8b39ce24303be6567453b53c241e87e0` de `ui6_v3plus.c`) : rien n'était en attente
dans `git status` pour ce fichier. Le backend HAL EADK (`hal_eadk.c`) est lié
pour les données externes, l'interpréteur et les runtimes sont ceux de la V3.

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
| **A** | **2** | **1–2** | **0** | 4 puis 0 | 92 120 o | `3e13f617a7d24a5801c16a47eba60a29dfbb26f82d7ab552fed144137daed950` | [rose_studio_A.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_A.nwa) |
| **B** | 4 | 4 | **0** | 4 puis 0 | 90 476 o | `2596a781f798afe7fb55a158a407165e811d4337465c3e2921e8754d6a192553` | [rose_studio_B.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_B.nwa) |
| **C** | 3 | 3–4 | **0** | 4 puis 0 | 90 956 o | `6eff6c5183c97065159d6c67e0a380b4d4908f500c2415909f816dd356ee2f84` | [rose_studio_C.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_C.nwa) |
| **D** | **2** | **2** | **0** | 4 puis 0 | 93 432 o | `1995b15b68fc10f973161d66c54b0096a1b8b205c2d5fadc693eed4ed701674e` | [rose_studio_D.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_D.nwa) |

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
