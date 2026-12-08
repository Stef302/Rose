# Émission RIR → ELF : goulots et levier le plus rentable

Analyse de la phase d'émission de C0 (`ea_rir_vers_elf` et backend G5), mesurée en
petit sur le binaire C0 réel. Aucun build C0 complet n'a été lancé.

**Résultat principal (mesuré)** : ~100 % du temps quadratique de `aot-rir` vient d'un
seul scan caractère-par-caractère de tout le texte RIR dans `g4_lignes`
(`compilateur/moteur_complet.rose:15056-15072`, ligne 15062). Sous l'ABI G5,
`sous_chaine($s, $i, $i + 1)` coûte O($i) : la boucle est O(n²). Remplacer cette
boucle par un balayage par blocs (motif déjà utilisé et documenté dans le dépôt,
`mc_hashes:19933` et `mc_scan_pos:19876`) fait passer, sur la même entrée de 1,7 Mo,
la fonction seule de ~834 s (extrapolé du mesuré) à **1,8 s mesuré** (bloc de 1024),
soit ~460x, **ELF identique octet pour octet**.

---

## 1. Périmètre et protocole

| Élément | Valeur |
|---|---|
| Binaire C0 utilisé | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix20.elf` (ELF G5 aarch64 du moteur 0.1.98, 3 939 332 o, construit le 08/12) |
| Commandes | `C0 aot-rir fichier.rir -o sortie` |
| Horloge / mémoire | `/usr/bin/time -f "%e %U %M"` (temps mur, CPU utilisateur, RSS max) |
| Machine | GB10, mono-cœur pour chaque mesure, mesures séquentielles |

`aot-rir` n'est **pas** listé par `C0 aide` (seul `aot` l'est) : c'est une commande
cachée, mais elle existe et répond (`rose aot-rir : quel fichier RIR ?` sans
argument). Sa syntaxe exacte a été vérifiée : `C0 aot-rir math.rir -o math.elf`
produit un ELF **déterministe** (md5 identique d'une exécution à l'autre,
`52b83995…`).

Entrées : RIR de `jardins/math.rose` dupliqué N fois (en-tête `rir` retiré des
copies suivantes pour ne pas glisser une ligne parasite dans le bloc `ops` de la
fonction précédente), et des RIR synthétiques de forme contrôlée.

---

## 2. La chaîne d'émission, par lecture

`ea_rir_vers_elf` (`moteur_complet.rose:19023`) :

1. `g5_parse` (18604) : `g4_lignes($src)` (18605) découpe **tout** le RIR, puis pour
   chaque ligne `g4_trim` + tests de préfixe (`g5_sub(...) == "fonction "` etc.) ;
   les ops de chaque fonction sont copiées dans `$g5_ops` et une étiquette par op
   dans `$g5_oplbl`.
2. Boucle principale + boucle de compilation (19159-19164) →
   `g5_compile_fonction` (15197) → `g5_op` (18398) → `g5_eval` (17527), qui émet les
   mots machine par `g5_emit` (15349).
3. Émission des routines du runtime (19165-19212 : `g5_emit_print`, `g5_emit_join`,
   `g5_emit_sous`, `g5_emit_cps`, gros routines BIG/GC/IO…).
4. `g5_patch` (18665) : résolution des sauts sur `$g5_meta`.
5. `g5_elf` (15293) : en-tête + pré-assemblage par blocs de 32 mots, puis
   `g5_assemble` (15150, réduction par paires).

`emetteur_elf.rose` est la même famille de code en plus petit (7 815 lignes) : mêmes
fonctions `g4_lignes` (569), `g5_tokens` (928), `g5_parse` (2507), `g5_patch`
(4755), `g5_elf` (4813), avec les mêmes motifs. Les correctifs déjà documentés
(étiquettes en tables `14828-14838`, morceaux de 32 mots `15325-15331`) viennent
tous de ce fichier-là à l'origine.

---

## 3. Motifs coûteux repérés par lecture

| Motif | Où (moteur_complet.rose) | Nature du coût |
|---|---|---|
| **`sous_chaine` par caractère sur le texte entier** | `g4_lignes:15062` | **O(n²)** sur la taille du RIR : `sous_chaine($s,$i,$i+1)` rebalaye depuis 0 sous G5 (voir §4.3) |
| `sous_chaine` par caractère (chaînes courtes) | `g5_tokens:18854,18874` (4 `g5_sub` par caractère, `et` non court-circuitant), `g5_cps:15261`, `g5_unescape:18890`, `g4_entier_ou_zero:15041`, `g5_noms:18371`, `g5_set_globaux:18771` | O(len²) par ligne/chaîne ; len borné ⇒ coût constant par op, mais multiplié par le nombre d'ops |
| Recherches linéaires | `g5_slot_of:18806` (scan de `noms` par référence), `g5_global_id:18133`, `g5_eval:17962` (scan de `$g5_fn` par appel) | O(noms) ou O(F) par référence/appel |
| Allocations par instruction | `g5_emit:15349` (1 `joindre` code + 1 `joindre` meta par mot), `g5_branch:15178` (chaîne `"F"+…+"|"+…` par saut), `g5_mark:18349` (insertion table par étiquette) | Constant par mot, mais millions de mots ⇒ ~30 Mo de méta + tas montant |
| Concaténations en boucle | `g5_elf:15338` (`$chunk = $chunk + u32le(...)`, borné à 32), `g5_assemble:15158` (réduction, O(n log n) copies), `g5_noms:18380` | Déjà bornées/optimisées ; pas de `lset` sur liste longue dans l'émetteur (état append-only, `14828`) |

À noter : `g5_labelidx` (18203) est déjà passé en tables à clés entières ; l'ancienne
recherche linéaire O(sauts × étiquettes) n'est plus.

---

## 4. Mesures

### 4.1 `aot-rir` sur RIR croissants (math Nx)

| N | Taille RIR | Temps | RSS max | ELF |
|---|---|---|---|---|
| 1x | 20 418 o | 0,13 s | 9,8 Mo | 40 269 o |
| 2x | 40 832 o | 0,47 s | 16,6 Mo | 70 465 o |
| 4x | 81 660 o | 1,80 s | 29,6 Mo | 130 857 o |
| 8x | 163 316 o | 7,17 s | 56,2 Mo | 251 641 o |
| 16x | 326 628 o | 29,4 s (28,6–29,4) | 110,1 Mo | 493 209 o |

Doublement de la taille ⇒ ×3,9 à ×4,1 de temps : **exposant ≈ 2,0** (temps), et
RSS qui croît aussi (exposant ≈ 1,3 mesuré grossièrement).

### 4.2 Formes de RIR (K = 1000 ops chacune)

| Forme | Temps | RSS | ELF |
|---|---|---|---|
| A : 1 fonction × 1 000 ops `expr (n 0)` | 0,14 s | 7,0 Mo | 18 125 o |
| B : 1 000 fonctions × 1 op | **7,37 s** | 19,8 Mo | 70 073 o |
| C : 1 fonction × 1 000 sauts | 0,11 s | 6,9 Mo | 14 125 o |
| D : noms de 64 vars, 1 000 affects | 0,73 s | 27,7 Mo | 154 773 o |
| E : 1 000 littéraux chaîne | 0,42 s | 25,1 Mo | 166 113 o |
| F : 1 000 égalités de chaînes | 0,60 s | 31,2 Mo | 170 125 o |
| G : 1 000 fonctions × 0 op | 2,86 s | 12,3 Mo | 54 073 o |
| H : 250 fonctions × 4 ops | 0,71 s | 9,0 Mo | 29 073 o |
| I : 64 noms, 1 000 `(v v63)` | 0,97 s | **380 Mo** | 154 773 o |

Mêmes échelles croisées (toutes quadratiques, exposant mesuré) :

| Série | 1x | 2x | 4x | 8x |
|---|---|---|---|---|
| A (ops) | 0,14 | 0,46 | 1,78 | 7,03 |
| G (fonctions, 0 op) | 2,86 | 11,07 | 48,28 | – |
| B (fonctions, 1 op) | 7,37 | 30,91 | 124,76 | – |

Deux constats : (1) à taille de texte égale, une RIR dense en ops (A/B, 163 Ko)
coûte ~7 s alors qu'une RIR de 1 000 fonctions vides (G, même 163 Ko) coûte
2,9 s – le coût par op s'ajoute au scan ; (2) la ligne `noms` longue est une
bombe mémoire : la RIR I fait 50 Ko et consomme 380 Mo de descripteurs (I à 2 000
ops mesurée à 757 Mo, au-delà de la limite de 500 Mo fixée pour cette étude : non
poursuivie).

### 4.3 Contrôles de padding : le coût est bien un scan du texte entier, par caractère

On ajoute au début du RIR des lignes que `g5_parse` ignore (avant la première
`fonction`). L'ELF produit est **identique au md5 près** dans chaque paire : seul
le texte à balayer change.

| Entrée | Caractères | Temps | ELF |
|---|---|---|---|
| math 16x | 326 628 | 29,4 s | `912dee…` |
| math 16x + 164 000 o de lignes ignorées | 490 612 | 73,3 s | `912dee…` (identique) |
| math 8x | 163 316 | 7,17 s | `fee918…` |
| math 8x + 164 000 o en **4 000 lignes** | 327 316 | 29,0 s | `fee918…` |
| math 8x + 164 000 o en **4 lignes** | 327 280 | 31,0 s | `fee918…` |
| G_1000 | 162 894 | 2,80 s | `294bdb…` |
| G_1000 + 100 000 o de lignes ignorées | 262 894 | 19,3 s | `294bdb…` (identique) |

Interprétation :
- +50 % de caractères ⇒ temps ×2,5 ≈ (1,5)² : **quadratique en caractères**, sur du
  contenu qui ne produit aucune instruction.
- 4 000 lignes contre 4 lignes (même 164 000 o) ⇒ 29,0 s contre 31,0 s : c'est le
  nombre de **caractères**, pas de lignes, qui paie. Le seul traitement corps-entier
  par caractère de `g5_parse` est `g4_lignes:15062`.

### 4.4 `g4_lignes` isolée, avant/après (micro-ELF compilée par le même C0)

Programme autonome : une chaîne de 52 caractères (lignes de ~25 o) doublée n fois
(concaténation géométrique, O(n)), puis `g4_lignes` seule. Compilé par
`C0 aot` et exécuté : c'est exactement le runtime G5 de C0.

| n | Taille | Original | Blocs B=256 |
|---|---|---|---|
| 11 | 106 496 | 3,86 s | – |
| 12 | 212 992 | 15,15 s | 0,09 s |
| 13 | 425 984 | 60,59 s | 0,35 s |
| 14 | 851 968 | – | 1,35 s |
| 15 | 1 703 936 | – | 5,27 s |

Original : ×3,9–4,0 par doublement ⇒ quadratique, constante
c ≈ 3,34·10⁻¹⁰ s par (caractère × position). Extrapolation à la taille du RIR du
moteur (1 580 357 o, cf. docs) : **~834 s** – du même ordre que les
**675–704 s documentés** pour `aot-rir` complet sur ce RIR
(`rose/docs/CHEMIN_SELFHOST_RAPIDE_0198.md`, `CORRECTIFS_0198_INTEGRES.md`).

Taille de bloc (n = 15, 1,7 Mo) :

| B | 64 | 128 | 256 | 512 | 1024 | 2048 | 4096 |
|---|---|---|---|---|---|---|---|
| Temps | 20,6 s | 10,3 s | 5,27 s | 2,83 s | **1,78 s** | 1,62 s | 2,29 s |

Optimum plat ~1 024–2 048 (théorie : B* ≈ √n).

---

## 5. Diagnostic

Le temps de `aot-rir` est dominé par un unique O(n²) : `g4_lignes` lit chaque
caractère du RIR via `sous_chaine($s, $i, $i + 1)` ; sous G5, `sous_chaine`
convertit l'indice de point de code en décalage octet en **rebalayant la chaîne
depuis son début** (`g5_emit_sous:17247`, boucle 17272-17298). Coût par appel
O($i), total O(n²/2). C'est le premier traitement appliqué à tout RIR, dans
`g5_parse` (18605), donc avant même que la moindre instruction ne soit émise.

Le même mécanisme a déjà été corrigé ailleurs dans le dépôt : `mc_hashes:19933`
(commentaire 19937-19944 : « sous_chaine() rebalaye la chaîne depuis son début
sous le backend G5, donc une boucle caractère par caractère coûte O(n²) ») et
`mc_scan_pos:19876` balayent par blocs de 64. `g4_lignes` est resté sur l'ancien
motif.

---

## 6. Classement des optimisations (mesuré / estimé)

| # | Optimisation | Gain | Statut |
|---|---|---|---|
| 1 | **`g4_lignes` par blocs** (15056-15072, idem `emetteur_elf.rose:569-585`) | 168x à n=213 Ko, ~460x à 1,7 Mo (mesuré en isolation) ; de ~700 s à ~2 s sur le RIR du moteur (estimé par la constante mesurée) | **mesuré** (quadratique et correction), gain total **estimé** |
| 2 | Table `noms` par fonction : `g5_slot_of`/`g5_global_id` (18806, 18133) | 380 Mo et 1 s pour 1 000 références sur 64 noms (mesuré) ; proportionnel au nombre de références × noms | mesuré sur le coût, gain sur C0 estimé |
| 3 | `g5_tokens` (18849) : 4 `g5_sub` par caractère (18874) | O(len²) par op, len ~50-150 ⇒ quelques centaines de ms sur le RIR complet | estimé |
| 4 | `g5_emit`/méta (15349) : 1 chaîne vide par mot | mémoire (~30 Mo pour 4 M mots), pas le temps dominant | estimé |
| 5 | `g5_patch` (18665) / `g5_elf` (15293) | déjà optimisés (tables d'étiquettes, morceaux de 32 mots) ; restent O(n log n) copies bornées | lecture + commentaires du dépôt |

---

## 7. Recommandation : une optimisation sûre

**Remplacer la boucle caractère-par-caractère de `g4_lignes` par un balayage par
blocs**, dans `compilateur/moteur_complet.rose` (15056-15072) et, par cohérence,
`compilateur/emetteur_elf.rose` (569-585) :

```rose
fn g4_lignes($s: chaine) -> liste<chaine> {
  $res = [""]
  $n = longueur($s)
  $pas = 1024
  $i = 0
  $buf = ""
  tant_que ($i < $n) {
    $fin = $i + $pas
    si ($fin > $n) { $fin = $n }
    $bloc = sous_chaine($s, $i, $fin)   # 1 scan O(i) par bloc, pas par caractère
    $bn = longueur($bloc)
    $j = 0
    $seg = 0
    tant_que ($j < $bn) {
      si (sous_chaine($bloc, $j, $j + 1) == "\n") {
        $buf = $buf + sous_chaine($bloc, $seg, $j)
        $ln = longueur($buf)
        si ($ln > 0 et sous_chaine($buf, $ln - 1, $ln) == "\r") { $buf = sous_chaine($buf, 0, $ln - 1) }
        joindre($res, $buf)
        $buf = ""
        $seg = $j + 1
      }
      $j = $j + 1
    }
    $buf = $buf + sous_chaine($bloc, $seg, $bn)
    $i = $fin
  }
  $ln = longueur($buf)
  si ($ln > 0 et sous_chaine($buf, $ln - 1, $ln) == "\r") { $buf = sous_chaine($buf, 0, $ln - 1) }
  joindre($res, $buf)
  retour $res
}
```

Propriétés : même sémantique exacte (liste commençant par `""`, une entrée par
ligne, `\r` final retiré, ligne finale vide conservée quand le texte finit par
`\n`, chaîne vide ⇒ `["", ""]`) ; coût O(n²/B + n·B) au lieu de O(n²) ; B = 1024
donne O(n²/1024), mesuré 1,78 s à 1,7 Mo contre 20,6 s pour B=64 et ~834 s
extrapolé pour l'original.

**Test d'équivalence** (deux niveaux, le second est le critère de la mission) :

1. *Fonction seule* : sur un corpus (RIR réels + cas limites), comparer les deux
   listes élément par élément. Fait ici sur `math.rir` (600 lignes),
   `synth_B_1000.rir` (10 003), `pad_16x.rir` (13 555), `synth_I_1000.rir` (1 072)
   et 11 cas limites (vide, `\n`, `\n\n`, sans/avec `\n` final, CRLF, `\r` seul,
   mixte, UTF-8 multi-octets, ligne de 10 000 o) : **tous ÉGAUX**.
2. *Bout en bout (le critère qui compte)* : même RIR, même binaire C0,

   ```sh
   C0 aot-rir prog.rir -o avant.elf
   # ... patch ...
   C0 aot-rir prog.rir -o apres.elf
   md5sum avant.elf apres.elf   # doivent être identiques
   ```

   C'est un oracle déjà éprouvé ici : ajouter 164 Ko de lignes ignorées change le temps de 7,2 s à 29 s mais laisse l'ELF **identique au md5** (`fee918…`), donc l'ELF est bien un témoin exact de ce que `g4_lignes` rend à `g5_parse`.

---

## 8. Verdict honnête

- **Gain sur les 16 min d'émission** : le scan mesuré est quadratique et, extrapolé
  au RIR du moteur (1,58 Mo), vaut ~834 s – les 675-704 s documentés pour
  `aot-rir` complet s'y confondent. Après le correctif, ce même travail est mesuré
  à ~1,8 s sur 1,7 Mo (bloc 1024). Le gain sur la phase d'émission est donc de
  l'ordre de **90 à 95 %** (16 min → ~1 à 3 min), le résidu étant les coûts par op
  et par fonction (§4.2, §6 #2-#4), eux aussi superlinéaires mais bien plus
  petits. Le chiffre 16 min est un contexte fourni, la part du scan est mesurée
  en petit et extrapolée, pas re-mesurée en grand (interdit ici).
- **Émission parallèle** : **non réaliste** dans l'état actuel. Le code machine est
  un flux unique avec adresses et déplacements de sauts calculés après coup
  (`g5_patch` sur `$g5_meta`) ; paralléliser par fonction obligerait à émettre dans
  des tampons séparés puis à fusionner avec relogement de toutes les étiquettes
  (un éditeur de liens interne), et Rose est mono-thread : aucune primitive de
  thread/process n'existe dans la langue, le build est mono-cœur par construction.
  L'état de l'émetteur est fait de globales partagées (`$g5_code`, `$g5_meta`,
  `$g5_lbtabs`, `$g5_ctr`) qu'il faudrait cloner par tâche. Le levier rentable est
  algorithmique (1 ligne de boucle), pas parallèle.
- **Ce qui reste à prouver** : le gain de bout en bout sur le RIR complet exige un
  build C0 complet (interdit ici) ; il est prédit par deux mesures indépendantes
  qui concordent (constante quadratique du micro-bench et temps `aot-rir`
  documentés).

## Post-scriptum (mesuré 08/12, 22:31) : le gain de g4_lignes est réel mais différé d'un build

Le build fix21 (compilé par fix20, qui avait encore l'ancien `g4_lignes`)
a duré 39:45, soit PLUS que fix20 (38:41) : à cette échelle, l'O(n²) n'était
pas dominant. Mais une fois `g4_lignes` corrigé DANS le binaire, le coût de
l'émission s'effondre. Mesure des phases séparées avec le binaire fix21
(`rir` puis `aot-rir` sur `compilateur/moteur_complet.rose`, GX1) :

| Phase | Temps | Pic RSS |
|---|---|---|
| front-end `rir` | 29:01 | 1,23 Gio |
| émetteur `aot-rir` | **1:07,5** | 3,19 Gio |

Avant le correctif, l'émetteur était mesuré à 751 s (12:31). Il est donc
passé à 67,5 s, soit **×11**. Le build fix22 (compilé par fix21) doit donc
tomber aux alentours de 30 min au lieu de 38-40 min. Le correctif s'applique
au binaire SUIVANT : c'est pourquoi fix21 semblait ne rien gagner.
