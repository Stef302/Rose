# Banc clavier qemu de Rose Studio

Preuve que **chaque** code d'événement de `eadk.h` produit l'effet attendu dans
l'éditeur de Rose Studio (`calculatrice/ui6.c`) : 124 événements distincts,
128 tests (certains événements sont rejoués dans deux contextes).

## Le banc

- `stub_clavier.c` : EADK simulée. Les événements sont lus **sur stdin**
  (2 octets little-endian par `eadk_event_get`), les appels d'écran sont
  capturés sur stdout (`R x y w h couleur`, `S x y large fg bg texte`,
  `E code`). Marques spéciales : 65000 = veille avec horloge qui court,
  64999 = veille horloge arrêtée, 65532 = QUIT.
- `build_clavier.sh` : compile l'UI **réelle du dépôt** (`ui6.c`, portée sur
  la HAL `calculatrice/hal.h`) et la lie à l'EADK simulée et au moteur Mini
  Rose construit depuis les sources du dépôt par la même chaîne que le banc
  de parité (`calculatrice/tests_hal/construire_moteur.sh`). Les en-têtes
  `exemples_inc.h` / `jardin_inc.h` sont générés par `gen_exemples.py` /
  `gen_inc.py` depuis les sources uniques du dépôt.
- `captures_ui.py` : compare 4 captures brutes (menu, édition, exemples,
  symboles) entre l'UI d'avant (commit de référence) et l'UI portée.
- `test_clavier.py` : rejoue `[OK, préparation, touche testée, QUIT]` pour
  chaque événement, reconstruit l'écran final (texte des lignes, sélection,
  curseur) et compare à l'attendu. Il vérifie aussi la **complétude** :
  tout `eadk_event_*` de `eadk.h` doit avoir son test.

```sh
cd calculatrice/clavier_qemu
./build_clavier.sh
python3 test_clavier.py          # 128 touches testées, 0 échec
```

Résultat mesuré le 13/12/2026 : `128 touches testees, 0 echec(s)`.

Captures avant/après le portage HAL (mêmes scénarios d'événements, sortie
brute du banc comparée) :

```sh
python3 captures_ui.py
# capture menu      : IDENTIQUE (14 lignes)
# capture edition   : IDENTIQUE (695 lignes)
# capture exemples  : IDENTIQUE (191 lignes)
# capture symboles  : IDENTIQUE (162 lignes)
# 4 capture(s) sur 4 identiques
```

Les captures de l'UI portée sont conservées dans `captures_ui/*.txt`.

`build_clavier.sh` produit enfin le **`.nwa` complet** de l'app portée dans
le dossier de travail (`/tmp/opencode/clavier_hal`) : « Rose Studio »,
`.nwa` 95172 o / `.bin` 60240 o, validé par `nwlink`.

## Choix de correspondance (documentés)

| Touche | Effet | Pourquoi |
|---|---|---|
| `×` / `÷` | insère `*` / `/` | syntaxe ASCII du langage Rose ; `×` et `÷` restent disponibles par la palette TOOLBOX |
| `x10^x` (`ee`) | insère `×10^` | le lexeur Rose accepte `×` ; `1×10^3` = 1000 |
| `e^x` (`exp`) | insère `e^` | notation puissance |
| `x²` (`square`) | insère `²` | alias Unicode accepté par le lexeur (palette) |
| `x,n,t` | insère `x` | touche de variable usuelle |
| `var` | insère `$` | préfixe de variable locale Rose (`$t`) |
| `STO` | insère `=` | affectation Rose |
| `SHIFT` / `ALPHA` / `ALPHA lock` | aucun effet | modificateurs résolus par le firmware : les touches décalées arrivent comme événements distincts (`shift_left`, `upper_a`, …) |
| `SHIFT`+flèches | sélection multi-lignes | gauche/droite traversent les lignes, haut/bas étendent la sélection |
| `CUT` / `COPY` / `PASTE` | presse-papier de l'app | couper/copier la sélection (ou la ligne), coller (multi-lignes) |
| `CLEAR` | vide la ligne courante | |

## Tableau touche → effet (le même que vérifie `test_clavier.py`)

| touche (eadk) | code | préparation | effet vérifié |
|---|---|---|---|
| `zero` | 48 | — | insère `0` |
| `one` | 42 | — | insère `1` |
| `two` | 43 | — | insère `2` |
| `three` | 44 | — | insère `3` |
| `four` | 36 | — | insère `4` |
| `five` | 37 | — | insère `5` |
| `six` | 38 | — | insère `6` |
| `seven` | 30 | — | insère `7` |
| `eight` | 31 | — | insère `8` |
| `nine` | 32 | — | insère `9` |
| `plus` | 45 | — | insère `+` |
| `minus` | 46 | — | insère `-` |
| `multiplication` | 39 | — | insère `*` |
| `division` | 40 | — | insère `/` |
| `power` | 23 | — | insère `^` |
| `left_parenthesis` | 33 | — | insère `(` |
| `right_parenthesis` | 34 | — | insère `)` |
| `comma` | 22 | — | insère `,` |
| `dot` | 49 | — | insère `.` |
| `equal` | 81 | — | insère `=` |
| `sto` | 77 | — | insère `=` |
| `lower` | 82 | — | insère `<` |
| `greater` | 83 | — | insère `>` |
| `percent` | 125 | — | insère `%` |
| `exclamation` | 157 | — | insère `!` |
| `underscore` | 76 | — | insère `_` |
| `colon` | 122 | — | insère `:` |
| `semicolon` | 123 | — | insère `;` |
| `double_quotes` | 124 | — | insère `"` |
| `space` | 154 | — | insère ` ` |
| `question` | 156 | — | insère `?` |
| `left_bracket` | 72 | — | insère `[` |
| `right_bracket` | 73 | — | insère `]` |
| `left_brace` | 74 | — | insère `{` |
| `right_brace` | 75 | — | insère `}` |
| `pi` | 27 | — | insère `π` |
| `sqrt` | 28 | — | insère `√` |
| `square` | 29 | — | insère `²` |
| `imaginary` | 21 | — | insère `i` |
| `ee` | 50 | — | insère `×10^` |
| `xnt` | 14 | — | insère `x` |
| `var` | 15 | — | insère `$` |
| `ans` | 51 | — | insère `ans` |
| `exp` | 18 | — | insère `e^` |
| `ln` | 19 | — | insère `ln(` |
| `log` | 20 | — | insère `log(` |
| `sine` | 24 | — | insère `sin(` |
| `cosine` | 25 | — | insère `cos(` |
| `tangent` | 26 | — | insère `tan(` |
| `arcsine` | 78 | — | insère `asin(` |
| `arccosine` | 79 | — | insère `acos(` |
| `arctangent` | 80 | — | insère `atan(` |
| `lower_a` | 126 | — | insère `a` |
| `lower_b` | 127 | — | insère `b` |
| `lower_c` | 128 | — | insère `c` |
| `lower_d` | 129 | — | insère `d` |
| `lower_e` | 130 | — | insère `e` |
| `lower_f` | 131 | — | insère `f` |
| `lower_g` | 132 | — | insère `g` |
| `lower_h` | 133 | — | insère `h` |
| `lower_i` | 134 | — | insère `i` |
| `lower_j` | 135 | — | insère `j` |
| `lower_k` | 136 | — | insère `k` |
| `lower_l` | 137 | — | insère `l` |
| `lower_m` | 138 | — | insère `m` |
| `lower_n` | 139 | — | insère `n` |
| `lower_o` | 140 | — | insère `o` |
| `lower_p` | 141 | — | insère `p` |
| `lower_q` | 142 | — | insère `q` |
| `lower_r` | 144 | — | insère `r` |
| `lower_s` | 145 | — | insère `s` |
| `lower_t` | 146 | — | insère `t` |
| `lower_u` | 147 | — | insère `u` |
| `lower_v` | 148 | — | insère `v` |
| `lower_w` | 150 | — | insère `w` |
| `lower_x` | 151 | — | insère `x` |
| `lower_y` | 152 | — | insère `y` |
| `lower_z` | 153 | — | insère `z` |
| `upper_a` | 180 | — | insère `A` |
| `upper_b` | 181 | — | insère `B` |
| `upper_c` | 182 | — | insère `C` |
| `upper_d` | 183 | — | insère `D` |
| `upper_e` | 184 | — | insère `E` |
| `upper_f` | 185 | — | insère `F` |
| `upper_g` | 186 | — | insère `G` |
| `upper_h` | 187 | — | insère `H` |
| `upper_i` | 188 | — | insère `I` |
| `upper_j` | 189 | — | insère `J` |
| `upper_k` | 190 | — | insère `K` |
| `upper_l` | 191 | — | insère `L` |
| `upper_m` | 192 | — | insère `M` |
| `upper_n` | 193 | — | insère `N` |
| `upper_o` | 194 | — | insère `O` |
| `upper_p` | 195 | — | insère `P` |
| `upper_q` | 196 | — | insère `Q` |
| `upper_r` | 198 | — | insère `R` |
| `upper_s` | 199 | — | insère `S` |
| `upper_t` | 200 | — | insère `T` |
| `upper_u` | 201 | — | insère `U` |
| `upper_v` | 202 | — | insère `V` |
| `upper_w` | 204 | — | insère `W` |
| `upper_x` | 205 | — | insère `X` |
| `upper_y` | 206 | — | insère `Y` |
| `upper_z` | 207 | — | insère `Z` |
| `left` | 0 | lower_a lower_b | curseur x=11 |
| `right` | 3 | lower_a lower_b left left | curseur x=11 |
| `up` | 1 | lower_a ok lower_b | curseur x=11 |
| `down` | 2 | lower_a ok lower_b up | curseur x=11 |
| `ok` | 4 | lower_a | écran « ligne 2 » |
| `back` | 5 | lower_a | écran « ROSE STUDIO » |
| `shift` | 12 | — | aucun effet |
| `alpha` | 13 | — | aucun effet |
| `alpha_lock` | 67 | — | aucun effet |
| `toolbox` | 16 | — | écran « SYMBOLES » |
| `backspace` | 17 | lower_a | insère `` |
| `exe` | 52 | greater greater one plus two | résultat `= 3` |
| `shift_left` | 54 | lower_a lower_b | sélection `b` |
| `shift_right` | 57 | lower_a lower_b left left | sélection `a` |
| `shift_up` | 55 | lower_a ok lower_b lower_c | sélection `bc` |
| `shift_down` | 56 | lower_a lower_b ok lower_c up up left puis lower_z après | insère `zc`, écran « ligne 1 » |
| `cut` | 68 | lower_a lower_b shift_left | insère `a` |
| `copy` | 69 | lower_a lower_b shift_left puis right paste après | insère `abb` |
| `paste` | 70 | lower_a copy | insère `aa` |
| `cut_multiligne` | 68 | lower_a ok lower_b up left shift_down puis paste après | insère `a`, insère `b` |
| `clear` | 71 | lower_a lower_b | insère `` |
| `on_off` | 8 | — | repeint l’écran |
| `espace insere` | 154 | — | insère ` ` |
| `idle` | 223 | — | curseur x=4 |
