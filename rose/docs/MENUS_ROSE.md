# Menus animés de Rose en Rose pur

Constat daté : 12/12/2026, worktree `fork-rose-0198-release`, moteur
`rose/target/release/rose` (0.1.98, C0 auto-hébergé sous qemu-aarch64).

## 1. Les menus actuels, avant ce chantier

Recherche `menu|aide|repl` dans `compilateur/*.rose`, `scripts/`, `jardins/`,
`rose/` :

| Fichier | Rôle actuel | Forme |
|---|---|---|
| `compilateur/moteur_complet.rose:14550` (`mc_menu_texte`) | menu de `rose methode` | texte statique numéroté 1-6, aucun choix reçu → défaut JIT |
| `compilateur/moteur_complet.rose:27791` | dispatch `rose methode` | écrit le menu + la valeur en une seule écriture |
| `compilateur/cli_rose.rose:11-65` | `rose aide`, `rose help <cmd>`, `rose info` | longs textes plats |
| `compilateur/repl_rose.rose:677-807` | bannière et `:help` de la console | cadre ASCII 46 colonnes, texte fixe |

Aucun de ces menus n'est animé, aucun ne lit une touche : le choix passe par
un numéro tapé. Il n'existe pas d'écran de réglages ni de page info
interactive.

## 2. Le prototype fourni (rose.py, 2 273 lignes, Rich)

Lu : palette et effets (l. 40-160), bandeau/animations (l. 160-400),
menu/Clavier/rendu_menu/réglages/info (l. 1685-2273). Le compilateur Python
embarqué du prototype (lexeur, parseur, vérifieur, RIR, émetteur) n'a PAS été
repris : Rose a déjà son moteur.

## 3. Ce qui a été repris du prototype

- l'en-tête à deux colonnes : la marque à gauche, titre + sous-titre + version
  + tirets animés à droite ;
- la palette rouge → vert en 24 pas (RGB de marque `#FE0401` / `#81CE24`),
  avec interpolation exacte ;
- la barre de sélection : fond animé en vague, flash blanc qui parcourt ;
- le ticker défilant, la gerbe d'étincelles, les tirets en flux ;
- le menu d'items (icône, nom sur 12 colonnes, description, détail de
  l'item sélectionné, ligne de touches) ;
- l'écran de réglages : 9 réglages, jauge `▰▱` par valeur, bascule des
  booléens, cycle des choix, reset, hasard, export ;
- la page info : emblème, pipeline, tableau moteur, chiffres clés, notations,
  codes de diagnostic, chantier ;
- l'écran de diagnostic : code, fichier:ligne:colonne, source avec caret,
  règle, correctif ;
- le redessin différentiel (équivalent du Live de Rich) ;
- la sobriété terminal : pas de fenêtre, pas de souris, 80×24 par défaut.

## 4. Ce qui a été écarté (et pourquoi)

- **le compilateur Python du prototype** : Rose a son propre moteur ;
- **l'horloge et le sommeil** : le moteur n'expose ni `temps()` utilisable, ni
  `sommeil()` (voir §5) ; l'animation est pilotée par un compteur d'images
  `$t`, ce qui la rend déterministe et capturable ;
- **le clavier brut (termios/select/msvcrt)** : impossible en Rose pur sur ce
  moteur ; le clavier est un script de touches (une par ligne), comme
  `rose console < script` ;
- **le vrai logo ascii.txt rééchantillonné en braille** : la marque est un
  petit dessin de rose écrit à la main, colorié caractère par caractère ;
- **la persistance JSON des réglages** : pas de sérialisation JSON dans le
  moteur ; l'état se lit/écrit avec `mn_encode_reglages` /
  `mn_decode_reglages` (format `cle|nom|valeur|…` par ligne) et l'hôte peut
  l'écrire avec `ecrire_bytes` ;
- **la largeur réelle du terminal** : aucune primitive ne la donne ; largeur
  et hauteur sont des paramètres (défaut 80×24).

## 5. Ce que le moteur expose réellement (mesuré)

| Besoin | Mesure | Conséquence |
|---|---|---|
| horloge | `temps()`, `millisecondes()`, `duree(n)` → chaîne vide | animation par compteur d'images |
| sommeil | `sommeil` → « Fonction inconnue » | une image par tour de boucle ; l'hôte cadence s'il peut |
| hasard | `hasard(n)` → 1, 2, … ; `graine(n)` → vide | LCG propre (`mn_lcg`) pour un rendu déterministe |
| terminal | `terminal()` attend 1 argument : c'est `terminal(n)` (la somme 1!+…+n!), pas le terminal ; aucune taille de terminal exposée | largeur/hauteur en paramètres |
| entrée | `lire_texte("/dev/stdin")` lit tout stdin quand il est redirigé depuis un fichier ; vide sur un tube ; pas de lecture brute | clavier = fichier de touches |
| sortie | `ecrire_bytes("/dev/stdout", …)` et `>>` fonctionnent, ANSI compris (`caractere(27)`) | rendu ANSI exact |
| .so ascii | `briques/console/libasciiverse_exact.so` et `libjardin_core.so` ABSENTS du worktree | `ascii_ui`/`ascii` non exécutables ici ; menus.rose est 100 % Rose |

## 6. API livrée : `jardins/menus.rose`

Préfixe `mn_`, 90 fonctions, toutes pures : même entrée → même sortie.

### Rendu et effets

| Fonction | Rôle |
|---|---|
| `mn_fg(col)`, `mn_fd(col)`, `mn_gras()`, `mn_fin()` | séquences ANSI truecolor |
| `mn_rgb(r,g,b)`, `mn_c_rouge()`, `mn_c_vert()`, `mn_c_or()`, `mn_c_cyan()`, `mn_c_gris()`, `mn_c_blanc()`, `mn_c_sombre()`, `mn_c_nuit()` | couleurs 0xRRGGBB |
| `mn_lerp(a,b,num,den)`, `mn_pal(i)` | interpolation exacte et palette 24 pas |
| `mn_vague(t,i,periode)` | triangle entier 0..23 (le sinus du prototype) |
| `mn_repete`, `mn_ajuster`, `mn_ajuster_droite`, `mn_centre`, `mn_tronque`, `mn_contient`, `mn_enveloppe`, `mn_etiquette` | chaînes |
| `mn_largeur(s)`, `mn_brut(s)`, `mn_completer(s,n)`, `mn_centrer_ansi(s,n)`, `mn_debut(l)`, `mn_nb(l)` | largeur VISIBLE (ANSI ignoré), texte brut, listes |
| `mn_scintille(mot,t)`, `mn_tirets(t,n)`, `mn_gerbe(t,n,densite)`, `mn_bandeau(titre,t,sous,n)`, `mn_ticker(t,n,msg)`, `mn_barre(texte,t,n)`, `mn_jauge(num,den,n,t)` | effets animés |
| `mn_marque(t)`, `mn_embleme(t)` | la rose (6×9) et l'emblème encadré (12×46) |

### Écrans

| Fonction | Sortie |
|---|---|
| `mn_items_principal()` | 8 entrées `cle|icone|nom|desc|detail` |
| `mn_items_methode()` | les 6 façons d'exécuter de `rose methode` (clés = noms de méthode) |
| `mn_rendu_accueil(t,largeur,hauteur)` | page d'accueil (hauteur exacte) |
| `mn_rendu_menu(items,sel,t,titre,sous,largeur,hauteur)` | menu complet |
| `mn_reglages_defaut()`, `mn_rendu_reglages(reglages,sel,t,largeur,hauteur)` | réglages |
| `mn_rendu_info(t,largeur)` | page info (longue, chaque ligne ≤ largeur) |
| `mn_diag_exemple()`, `mn_rendu_diagnostic(diag,source,t,largeur,hauteur)` | diagnostic |
| `mn_rendu_fondu(avant,apres,k,n)` | transition (balayage vertical) |
| `mn_diff(avant,apres)` | redessin différentiel ANSI |
| `mn_jouer_menu(items,cles,t,frames,titre,sous,largeur,hauteur)` | `[transcript ANSI, choix]` |
| `mn_jouer_reglages(reglages,cles,t,frames,largeur,hauteur)` | `[transcript ANSI, réglages encodés]` |

Conventions : `$t` est un compteur d'images ; `$sel` et les index de touches
sont 1-based ; les listes rendues sont rembourrées à l'index 0 (sentinelle
vide, le vérificateur refuse `[]`) ; les listes de données littérales
passées en argument peuvent ne pas l'être (`mn_debut` détecte).

Script de touches : une touche par ligne (`haut`, `bas`, `gauche`,
`droite`, `entree`/`espace`, `q`/`echap`, un chiffre `1`-`9`, ou `z`/`s`/`k`/`j`
pour vi) ; les lignes vides sont ignorées. Un script épuisé arrête la boucle
sans choix.

## 7. Captures

Deux formes, toutes deux générées par `jardins/tests/menus_demo.rose` :

- `jardins/tests/captures/*.ans` : transcripts ANSI bruts (truecolor),
  rejouables avec `cat capture.ans` dans un terminal. 9 fichiers :
  `01_accueil`, `02_menu`, `03_selection`, `04_reglages`, `05_info`,
  `06_diagnostic`, `07_transition` (balayage), `08_session_menu` et
  `09_session_reglages` (redessin différentiel, touches rejouées) ;
- le mode `mono` (sans couleur) :

```
─── MENU ──────────────────────────────────────────────────
   ,-.      R O S E   ·   S T U D I O
  /   \     langage compilé en français · exact · sans silence
 |  .  |    v0.1.98 · MIT · #81CE24 ✦ #FE0401
  \   /     ─·─═─·─═─·─═─·─═─·─═─·─═─·─═─·
   `-|
     |

                     ✧✦    ✧      ·             + ✦          +     ✧        ·✦

 ▶ ⚙  COMPILER     jetons → arbre → vérif → RIR → 3 voies
   ✖  ERREURS      le diagnostic, rien que le diagnostic
   ◆  EXPLIQUER    pourquoi · règle · correctif · test gelé
   ✿  RÉGLAGES     logo · animation · rendu · accent
   ❀  INFO         la rose plein format · moteur · notations
   ▤  CHARGER      un fichier .rose de votre disque
   ⚄  HASARD       un cas tiré au sort
   ⏻  QUITTER      à bientôt dans le jardin

  le source se fait scanner, l'arbre pousse, la RIR s'émet, la porte triple tom…

  ↑↓ déplacer  ⏎ ouvrir  1-8 direct  q retour
```

```
─── RÉGLAGES ──────────────────────────────────────────────────
 ▶ Largeur du logo               15      ◀ ▰✦▰▰▱▱▱▱▱▱▱▱▱▱ ▶
   Hauteur du logo               7  ◀ ▰▰▰▰✦▱▱▱▱▱▱▱▱▱ ▶
   Épaisseur du tracé         0.34  ◀ ▰▰✦▰▰▱▱▱▱▱▱▱▱▱ ▶
   Rendu du logo           braille  ◀ ▱▱▱▱▱▱▱▱▱▱▱▱▱▱ ▶
   Dominante vert ↔ rouge      50%  ◀ ▰▰▰▰▰✦▰▱▱▱▱▱▱▱ ▶
   Vitesse d'animation          1×  ◀ ✦▰▰▰▱▱▱▱▱▱▱▱▱▱ ▶
   Densité des gerbes          16%  ◀ ▰▰▰✦▰▰▱▱▱▱▱▱▱▱ ▶
   Bandeau défilant            OUI  ◀ ✦▰▰▰▰▰▰▰▰▰▰▰▰▰ ▶
   En-tête compact             NON  ◀ ▱▱▱▱▱▱▱▱▱▱▱▱▱▱ ▶
```

```
─── DIAGNOSTIC ──────────────────────────────────────────────────
  ─·─═─·  ERREURS  ─═─·─═   exemples/division.rose

  ✗ erreur[E102]  exemples/division.rose:7:17

     4 │ }
     5 │
     6 │ >> division(10, 2)
     7 │ >> division(10, 0)
       │                 ^
     8 │ >> division(7, 3)

  règle      une division entière par zéro n'a pas de valeur : le programme
  règle      s'arrête avant d'écrire un résultat faux.
  correctif  vérifiez le diviseur avec si ($d != 0) { ... } avant l'opération.
```

La page info complète (92 lignes) est dans `05_info.ans` ; elle se réaffiche
en clair avec `menus_demo.rose info` (mode `mono` seulement pour les autres
écrans).

## 8. Tests et démo

```sh
./rose/target/release/rose jardins/tests/menus.rose          # tests du jardin
./rose/target/release/rose jardins/tests/menus_demo.rose mono
./rose/target/release/rose jardins/tests/menus_demo.rose captures
./rose/target/release/rose jardins/tests/menus_demo.rose session [CLES]
./rose/target/release/rose jardins/tests/menus_demo.rose info
```

## 9. Intégration

Le composite `compilateur/moteur_complet.rose` (qui contient le dispatch CLI)
est réservé à un autre agent : il n'a PAS été modifié ici. Le branchement
prévu, dès que son propriétaire l'applique :

```rose
# dans le dispatch de `rose methode`, remplacer l'écriture statique de
# mc_menu_texte() par le menu animé (importer "jardins/menus.rose") :
$cles = mn_cles(lire_texte("/dev/stdin"))
$r = mn_jouer_menu(mn_items_methode(), $cles, 0, 3,
                   "R O S E   ·   M É T H O D E", "choisissez comment exécuter votre programme", 80, 24)
ecrire_bytes("/dev/stdout", $r[1] + "\n")
# $r[2] = interprete | jit | aot | comp | transpile | bc (ou quit)
if ($r[2] == "") { $r[2] = "jit" }   # script épuisé : défaut historique
```

Aucune commande existante n'est modifiée : le jardin et la démo sont des
ajouts, et `rose` continue de fonctionner à l'identique (non-régression
vérifiée par les tests existants, cf. rapport).
