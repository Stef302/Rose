# RAM de compilation Rose : postes mesurés et réductions

**Constat daté** : 2026-12-11, worktree `fork-rose-0198-release` (HEAD `96dedb8`),
20 cœurs, 121 Go de RAM. **Ce document est un constat, pas une consigne** : tous
les chiffres sont à re-mesurer après un changement de moteur, de C0 ou de machine.

| Élément | Valeur |
|---|---|
| C0 | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf` (ELF G5 aarch64 ; `rir`, `aot-rir`) |
| Source | `compilateur/moteur_complet.rose`, 1 044 857 o, md5 `572fd817c9abf3b9796e956daae32694`, 1 333 fonctions de premier niveau |
| RIR du moteur | 1 652 346 o, 1 334 blocs, md5 `3d008a6bb60f5aa732626e6b982e5bd3` |
| Mesure | `/usr/bin/time -v` (Maximum resident set size) ; agrégat : `memory.peak` du cgroup |
| Garde-fou | chaque run lourd sous `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0` |
| Parallélisme | au plus 2 runs lourds en parallèle (partagé avec d'autres agents de la machine) |
| Artefacts | `/tmp/opencode/ram_comp/` (volatil) |

## 0. Verdict en une page

Les étapes du build sont des **processus séparés et séquentiels** : le pic d'une
chaîne est le **MAX des étapes**, pas leur somme (mesuré, §3). Aujourd'hui :

| chaîne | plus gros poste | pic de la chaîne |
|---|---|---:|
| ELF moteur (`rir` puis `aot-rir`) | `aot-rir` : 1,30 GiB | **1,31 GiB** (chaîne mesurée) |
| Windows moteur (RIR puis PE puis setup) | PE : 1,04 GiB | **1,04 GiB** |
| un seul processus (`C0 moteur.rose`) | front-end + émission cumulés | **> 12 GiB** (commentaire du script, non re-mesuré ici) |

Réductions mesurées et diffables :

1. **Front-end shardé sur l'étape ELF** (diff A) : le RIR shardé est **identique
   octet pour octet** au monolithique. K=4 par=4 : 283 s au lieu de 1 436 s
   (5,1×) et 922 MiB agrégés au lieu de 1 097 MiB (−16 %) ; K=4 par=2 : 573 s
   et **631 MiB (−42 %)**.
2. **Un seul RIR par source, partagé entre l'ELF et le PE** (diff B) : supprime
   un front-end entier par build (24 min et 1,07 GiB monolithique ; 4 min 43 et
   0,90 GiB shardé), et le RIR est en plus réutilisé entre deux exécutions.
3. **Rejeté, mesuré** : `$x_meta` creuse dans l'émetteur PE gagne 51 MiB
   (−4,8 %) mais coûte 9× le temps (73 s au lieu de 8 s).

## 1. Pics par étape (mesures du jour)

Chaque ligne est un run réel sous le scope 4G. « Agrégé » = `memory.peak` du
cgroup contenant TOUS les processus simultanés (pas le max d'un seul).

| étape | commande | temps | pic |
|---|---|---:|---:|
| front-end RIR monolithique | `fix25.elf rir` | 23 min 56 s (1 435,8 s CPU) | 1 123 168 Kio = **1,07 GiB** |
| front-end RIR shardé K=4 par=4 | 4 × `fix25.elf rir` | 283 s | **943 956 Kio agrégé = 922 MiB** (shards : 328/497/340/334 Mo) |
| front-end RIR shardé K=4 par=2 | 4 × `fix25.elf rir` | 573 s | **645 816 Kio agrégé = 631 MiB** (shards : 328/497/341/334 Mo) |
| émission ELF (`aot-rir`) | `fix25.elf aot-rir` | 88,0 s CPU / 1 min 28 s | **1 360 112 Kio = 1,30 GiB** |
| émission PE moteur | `emetteur_pe_x64.elf` | 8,0 s | **1 089 696 Kio = 1,04 GiB** |
| setup PE | `pe_stub_ressources.elf` | 0,02 s | 45 920 Kio = 45 Mo |
| précomp émetteur PE (`rir`) | `fix25.elf rir` | 20,4 s | 114 768 Kio |
| précomp émetteur PE (`aot-rir`) | `fix25.elf aot-rir` | 1,5 s | 111 632 Kio |
| précomp générateur setup (`rir`/`aot-rir`) | | 2,7 s / 0,2 s | 34 128 / 48 272 Kio |
| précomp shell (`rir`/`aot-rir`) | | 1,5 s / 0,15 s | 27 728 / 31 152 Kio |
| précomp tray (`rir`/`aot-rir`) | | 1,7 s / 0,18 s | 31 088 / 33 552 Kio |

**Le plus gros poste restant est `aot-rir` sur l'ELF du moteur : 1,30 GiB.**
Vient ensuite l'émission PE : 1,04 GiB. Le front-end (1,07 GiB monolithique) est
le troisième et devient 0,92 GiB (par=4) ou 0,63 GiB (par=2) en shardé.

## 2. Front-end shardé : prototype et A/B

Prototype (scripts déjà présents dans le dépôt, aucun fichier modifié) :

```
scripts/decouper_shards.py compilateur/moteur_complet.rose 4 /tmp/opencode/ram_comp/k4/shards
scripts/reassembler_rir.py assemble.rir .../manifeste.json shard_0.rir shard_1.rir shard_2.rir shard_3.rir
# chaque shard : fix25.elf rir shard_i.rose  (sous systemd-run --scope -p MemoryMax=2G)
```

**Équivalence prouvée sur la source complète** : les RIR assemblés des runs
K=4 par=4 et K=4 par=2 ont le même md5 que le RIR monolithique
(`3d008a6bb60f5aa732626e6b982e5bd3`, 1 652 346 o) et le `reassembler_rir.py
--verifier` ne signale aucun écart de bloc. Ce n'est pas un échantillon : c'est
le moteur entier.

| config | temps | pic agrégé | RAM vs mono | temps vs mono |
|---|---:|---:|---:|---:|
| monolithique | 1 436 s | 1 097 MiB (1,07 GiB) | — | — |
| shards K=4, par=2 | 573 s | 631 MiB | **−42 %** | 2,5× |
| shards K=4, par=4 | 283 s | 922 MiB | −16 % | 5,1× |

Lecture : le pic par shard (328-497 Mo) n'est PAS le pic de l'étape ; ce qui
compte est le cumul des shards simultanés. `par=4` est le meilleur compromis
temps ; `par=2` si la RAM est la contrainte. Le shard le plus lourd (497 Mo)
est le n° 1 : l'équilibrage par octets de `decouper_shards.py` n'équilibre pas
le coût de compilation.

## 3. Le pic d'une chaîne est un MAX, pas une somme

Le front-end puis l'émission sont deux processus successifs : le pic d'une
chaîne est le MAX des étapes, pas leur somme. **Mesuré en vrai** sur la chaîne
ELF complète shardée K=4 par=4 (front-end + réassemblage + `aot-rir` dans le
MÊME cgroup 4G) : `memory.peak` = **1 372 668 Kio = 1,31 GiB** pour 376 s au
total (283 s de front-end, 89 s d'émission, le reste de réassemblage), et l'ELF
produit est identique au md5 (`06a89fa3…`) à l'émission seule sur le même RIR.
La somme des étapes serait 0,90 + 1,30 = 2,20 GiB : la chaîne réelle est
1,31 GiB, soit le max (1,30 GiB d'`aot-rir` + 12 MiB de résidus/page cache).
**Sharder le front-end ne baisse donc pas le pic de la chaîne ELF** : c'est
`aot-rir` qui le fixe. De même, la chaîne Windows est
`max(0,92 ; 1,04 ; 0,05) = 1,04 GiB` (PE) quand le RIR est shardé.

La « somme front-end + émission » n'apparaît que dans le chemin MONO-PROCESSUS
(`C0 moteur.rose`, quand C0 n'expose pas `rir`/`aot-rir`) : l'allocateur bump ne
libère rien, d'où > 12 GiB (commentaire du script, non re-mesuré ici). Le
script évite déjà ce chemin avec C0 ; il ne faut pas le re-introduire.

## 4. Un seul RIR par source (ELF et PE)

Aujourd'hui `build-sans-cargo.sh --windows` calcule le RIR **deux fois** : une
fois pour l'ELF (section 1, `"$C0" rir`), une fois pour le PE (section 5,
`"$ELF" rir`). Le RIR est une interface : le même texte alimente `aot-rir` et
l'émetteur PE.

**Preuve que le producteur ne change pas le RIR** (md5 identiques) :

| programme | RIR | C0 `fix25.elf` | ELF auto-hébergé (`moteur_shard.elf`) |
|---|---|---:|---:|
| `tests_selfhost/t01_entiers.rose` | 263 o | `efded1f2…` | `efded1f2…` |
| `compilateur/pe_stub_ressources.rose` | | `57f9f60e…` | `57f9f60e…` |
| `compilateur/emetteur_pe_x64.rose` | 200 167 o | `d4b23eac…` | `d4b23eac…` |
| `compilateur/moteur_complet.rose` (shardé K=4) | 1 652 346 o | `3d008a6b…` | `3d008a6b…` |

La dernière ligne est la plus forte : le RIR COMPLET du moteur produit par
C0 et celui produit par l'ELF auto-hébergé sont **identiques octet pour octet**
(md5 `3d008a6bb60f5aa732626e6b982e5bd3`), et les pics par shard sont les mêmes
à 200 Kio près (330/499/343/336 Ko contre 328/497/340/334 Ko). Le RIR ne dépend
pas du producteur : le cache croisé du diff B est sûr.

Gain du diff B : un front-end en moins par build. Avec le RIR shardé :
−283 s et −922 MiB de pic ; monolithique : −1 436 s et −1 097 MiB. Il ajoute
aussi un cache du RIR de l'ELF entre deux exécutions (même source + même C0),
donc un rebuild sans front-end du tout.

## 5. Où va le reste : attribution sur `aot-rir`

Préfixes du RIR (même méthode que `PE_MEMOIRE.md`) : `$principal` seul puis
`$principal` + K fonctions, sous le scope 4G.

| entrée | fonctions réelles | pic | temps CPU |
|---|---:|---:|---:|
| `$principal` seul (110 663 o) | 1 | 300 112 Kio = 293 MiB | 1,4 s |
| + 10 fonctions | 11 | 302 032 Kio | 1,4 s |
| + 50 | 51 | 354 512 Kio | 1,9 s |
| + 200 | 201 | 449 232 Kio | 4,1 s |
| + 500 | 501 | 701 872 Kio | 17,6 s |
| complet | 1 334 | 1 360 112 Kio | 88,0 s |
| tous les corps neutres sauf `$principal` | 1 | 342 672 Kio | 6,8 s |

Deux conclusions mesurées :

- le squelette (1 334 en-têtes, tables, helpers) coûte 335 MiB ; les **corps
  réels** coûtent le reste : `(1 360 112 − 342 672) / 1 333 ≈ 763 Kio par
  fonction`, soit ~42 Kio par op RIR (24 518 ops). C'est là qu'attaquer un
  futur chantier, pas dans le parsing des en-têtes ;
- `$principal` seul pèse déjà 293 MiB : il n'est pas le problème unique, la
  croissance est quasi linéaire en fonctions.

## 6. Autres pistes mesurées

- **`$x_meta` creuse dans l'émetteur PE** (prototype dans
  `/tmp/opencode/ram_comp/pe_sparse.rose`, jamais dans le dépôt) : `$x_meta`
  passe d'une chaîne par octet émis à une table index→marque. PE produit
  **identique au md5** (`07e1077d…`), pic 1 089 696 → 1 037 216 Kio (−51 MiB,
  −4,8 %), mais temps 8,0 s → 73,3 s (**9× plus lent** : un `cle_existe` par
  octet). **Rejeté** en l'état ; une variante à curseur séquentiel (parcours
  croissant des marques, sans table) garderait les 51 MiB sans le coût temps,
  mais le gain reste marginal.
- **Setup PE** : 46 Mo, 0,02 s. Négligeable, rien à gagner.
- **Précomp des 4 ELF Windows** : le plus gros est l'émetteur PE (115 Mo au
  `rir`, 20 s) ; les quatre en parallèle restent sous ~300 Mo. Pas un poste.

## 7. Diffs prêts à appliquer

Fichiers de patch : `/tmp/opencode/ram_comp/varA/patch.diff` et
`/tmp/opencode/ram_comp/varB/patch.diff` (volatils). Les deux s'appliquent
proprement par `patch -p1` depuis la racine du dépôt sur `scripts/build-sans-cargo.sh`
de HEAD `96dedb8` et passent `bash -n`. Ils sont indépendants (régions
différentes) mais se combinent mal dans la section 1 : appliquer A puis B (ou B
puis A) en revérifiant le contexte.

### Diff A — front-end shardé pour le RIR de l'étape ELF

Réutilise `build_shards.sh --rir-seulement` (déjà présent), mêmes variables
que le chemin Windows (`ROSE_SHARDS`, `ROSE_PAR`, `ROSE_SHARD_MEMOIRE`), et le
même garde-fou de référence quand `ref_<md5 source>.rir` existe.

```diff
--- a/scripts/build-sans-cargo.sh
+++ b/scripts/build-sans-cargo.sh
@@ -176,9 +176,25 @@
   # l'OOM. En DEUX processus (rir puis aot-rir, le RIR transite par un fichier)
   # le pic est 1,24 Gio + 1,36 Gio. On préfère ce chemin quand C0 l'expose.
   if "$C0" aide 2>/dev/null | grep -q 'rir prog.rose'; then
-    ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 6000000 \
-        timeout "$TLIMIT" "$C0" rir "$SOURCE" > "$OUT/moteur.rir" 2> "$ERR" )
-    crc=$?
+    # Front-end shardé optionnel (même RIR au bit près, garde-fou si une
+    # référence de la MÊME source existe déjà) : mesuré dans
+    # rose/docs/RAM_COMPILATION.md (K=4 par=4 : 922 MiB agrégé contre le
+    # monolithique, et ~5x plus rapide (283 s contre 1 436 s)).
+    if [[ "${ROSE_SHARDS:-0}" -gt 1 ]]; then
+      REF_SH=()
+      REF_RIR="$OUT/ref_$(md5sum "$SOURCE" | cut -d' ' -f1).rir"
+      [[ -s "$REF_RIR" ]] && REF_SH=(--reference "$REF_RIR")
+      bash "$ROOT/scripts/build_shards.sh" --c0 "$C0" --source "$SOURCE" \
+        --sortie "$OUT/moteur.rir" --shards "${ROSE_SHARDS}" \
+        --par "${ROSE_PAR:-4}" --memoire "${ROSE_SHARD_MEMOIRE:-2G}" \
+        --rir-seulement --travail "$OUT/shards_front_elf" "${REF_SH[@]}" \
+        > "$ERR" 2>&1
+      crc=$?
+    else
+      ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 6000000 \
+          timeout "$TLIMIT" "$C0" rir "$SOURCE" > "$OUT/moteur.rir" 2> "$ERR" )
+      crc=$?
+    fi
     if [[ $crc -eq 0 && -s "$OUT/moteur.rir" ]]; then
       ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 6000000 \
           timeout "$TLIMIT" "$C0" aot-rir "$OUT/moteur.rir" -o "$ELF.tmp" 2>> "$ERR" )
```

### Diff B — un seul RIR par source, ELF et PE

Trois ajouts : clé de cache `source|C0`, réutilisation croisée (cache ELF ou RIR
Windows déjà produit), amorçage du cache Windows par le RIR validé de l'ELF.

```diff
--- a/scripts/build-sans-cargo.sh
+++ b/scripts/build-sans-cargo.sh
@@ -154,6 +154,11 @@
 ERR="$OUT/moteur.err"
 MD5_C0="$(md5sum "$C0" | cut -d' ' -f1)"
 MD5_SRC="$(md5sum "$SOURCE" | cut -d' ' -f1)"
+# Cache du RIR du moteur : le RIR ne dépend que du source, mais la clé
+# contient AUSSI l'empreinte de C0 (on ne réutilise que ce qu'on a produit).
+RIR_ELF="$OUT/moteur.rir"
+RIR_ELF_MD5="$OUT/moteur.rir.md5"
+RIR_CLE="$MD5_SRC|$MD5_C0"
 
 # ── 1. Compilation du moteur par C0, sous garde-fou mémoire ─────────────
 # Cache d'ELF : si l'ELF déjà produit a été généré depuis EXACTEMENT la même
@@ -175,14 +180,40 @@
   # (allocateur bump sans libération) : > 12 Gio sur le moteur complet, tué par
   # l'OOM. En DEUX processus (rir puis aot-rir, le RIR transite par un fichier)
   # le pic est 1,24 Gio + 1,36 Gio. On préfère ce chemin quand C0 l'expose.
+  rir_reutilise=0
+  if [[ -s "$RIR_ELF" && -s "$RIR_ELF_MD5" ]] &&
+     [[ "$(cat "$RIR_ELF_MD5")" == "$RIR_CLE" ]]; then
+    rir_reutilise=1
+    echo "RÉUTILISATION RIR ELF : $(stat -c%s "$RIR_ELF") octets"
+  elif [[ $WINDOWS -eq 1 && -s "$OUT/moteur_complet.rir" && -s "$OUT/moteur_complet.rir.md5" ]] &&
+       [[ "$(cat "$OUT/moteur_complet.rir.md5")" == "$MD5_SRC" ]]; then
+    # Le RIR déjà produit pour le PE (même source) sert aussi à l'ELF : le RIR
+    # est identique qu'il soit produit par C0 ou par l'ELF auto-hébergé
+    # (mesuré sur les 3 programmes + le moteur complet ; voir RAM_COMPILATION.md).
+    cp "$OUT/moteur_complet.rir" "$RIR_ELF"
+    printf '%s\n' "$RIR_CLE" > "$RIR_ELF_MD5"
+    rir_reutilise=1
+    echo "RÉUTILISATION RIR ELF depuis le RIR Windows"
+  fi
   if "$C0" aide 2>/dev/null | grep -q 'rir prog.rose'; then
-    ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 6000000 \
-        timeout "$TLIMIT" "$C0" rir "$SOURCE" > "$OUT/moteur.rir" 2> "$ERR" )
-    crc=$?
+    if [[ $rir_reutilise -eq 0 ]]; then
+      ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 6000000 \
+          timeout "$TLIMIT" "$C0" rir "$SOURCE" > "$OUT/moteur.rir" 2> "$ERR" )
+      crc=$?
+    else
+      crc=0
+    fi
     if [[ $crc -eq 0 && -s "$OUT/moteur.rir" ]]; then
+      printf '%s\n' "$RIR_CLE" > "$RIR_ELF_MD5"
       ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 6000000 \
           timeout "$TLIMIT" "$C0" aot-rir "$OUT/moteur.rir" -o "$ELF.tmp" 2>> "$ERR" )
       crc=$?
+      # Un seul front-end par source : le RIR validé qui vient de servir à
+      # l'ELF alimente aussi le cache du RIR Windows (section 5).
+      if [[ $WINDOWS -eq 1 && $crc -eq 0 ]]; then
+        cp "$OUT/moteur.rir" "$OUT/moteur_complet.rir"
+        printf '%s\n' "$MD5_SRC" > "$OUT/moteur_complet.rir.md5"
+      fi
     fi
   else
     ( cd "$OUT" && bash "$ROOT/scripts/garde_fou_mem.sh" 12000000 \
```

## 8. Limites et non-fait

- Le diff A n'a pas été exécuté par `build-sans-cargo.sh` lui-même : c'est son
  cœur (`build_shards.sh --rir-seulement` avec les mêmes arguments) qui a été
  mesuré, RIR final comparé au monolithique. Le diff B est vérifié par
  `bash -n` + `patch --dry-run`, pas par un build complet (il faudrait une
  exécution `--windows` entière).
- Le pic « Windows » suppose le RIR shardé ; avec le RIR monolithique il est
  de 1,07 GiB (front-end) et non 0,92.
- La mesure de chaîne (1 372 668 Kio) inclut le réassemblage Python et la page
  cache des RIR : elle est plus haute que `aot-rir` seul (1 360 112 Kio) de
  12,3 MiB, ce qui ne change pas la conclusion (max, pas somme).
- Les chiffres de temps ont été pris sur une machine partagée avec d'autres
  agents (scopes visibles dans le journal systemd) : les RSS sont exacts, les
  temps sont à ±10 % près. Le temps du PE (8 s) contredit un ancien constat de
  `PE_MEMOIRE.md` (91 min) : re-mesuré ici avec l'émetteur courant, c'est 8 s ;
  la mémoire, elle, est cohérente (1,04 GiB contre 1,06 GiB documentés).
- `aot-rir` reste à 1,30 GiB : c'est le prochain chantier, avec la piste des
  corps de fonctions (§5, ~763 Kio par fonction). Non traité ici.

## 9. Émission ELF et PE : tables de noms, jetons, métadonnées sparse (mesuré)

**Constat daté** : 2026-12-11 (soir), worktree `fork-rose-0198-release`. Même
protocole que les sections précédentes : C0 `fix25.elf`, scope 4G, `/usr/bin/time -v`,
au plus deux runs lourds en parallèle. Variantes en COPIES dans
`/tmp/opencode/ram_emission2/` (volatil) ; **aucun fichier du dépôt modifié**.
RIR d'entrée : `/tmp/opencode/win_build/moteur_complet.rir` (1 650 268 o, md5
`c30228a9…`, 1 333 fonctions, 24 552 ops) ; c'est le RIR dont `aot-rir` reproduit
`fix25.elf` OCTET POUR OCTET, ce qui sert de référence d'identité.

### Résultat en une page

| étape | avant | après | gain | ELF/PE |
|---|---:|---:|---:|---|
| `aot-rir` moteur (ELF) | 1 359 664 Kio (1,30 Gio) | **842 748 Kio** | −505 Mio (−38,0 %) | identique au md5 |
| + jetons (ELF) | 842 748 Kio | **767 064 Kio** | −579 Mio au total (−43,6 %) | identique au md5 |
| émission PE moteur | 1 088 644 Kio | **1 036 020 Kio** | −51 Mio (−4,8 %) | identique au md5 |
| + jetons (PE) | 1 036 020 Kio | **960 896 Kio** | −125 Mio au total (−11,7 %) | identique au md5 |

ELF produit : md5 `3a8ecc40497f1d237506baae03541b5c` dans les quatre cas de
l'ELF (c'est `fix25.elf` lui-même). PE produit :
`f26399f1f4833a1857dd2e656b653a2c` (identique à `win_build/rose_complet.exe`).
Temps : `aot-rir` 88,0 s → 48,9 s (la table de noms supprime aussi du temps
quadratique) ; PE 8,03 s → 8,30 s (les jetons ne coûtent rien, la métadonnée
sparse +6 %).

**Conséquence sur les chaînes** : le pic de la chaîne ELF n'est plus `aot-rir`
mais le front-end shardé (922 Mio à K=4 par=4, 631 Mio à par=2). La chaîne
Windows est `max(front-end ; PE)` = 938 Mio.

### 9.1 Où partait le 1,30 Gio (sonde de phases)

Une copie instrumentée de `moteur_complet.rose` (sonde lisant
`/proc/self/status` aux frontières de phases, ELF produit identique au md5)
donne, en RSS échantillonné toutes les 50 ms :

| phase | RSS à la sortie | delta |
|---|---:|---:|
| début | 4 Mio | — |
| `g5_parse` du RIR | 207 Mio | +203 Mio |
| compilation des corps (1 333 fonctions) | 1 002 Mio | +795 Mio (dont `$principal` seul : 230 Mio) |
| routines runtime G5 | 1 002 Mio | ~0 |
| `g5_patch` | 1 209 Mio | +207 Mio |
| `g5_elf` | 1 209 Mio | ~0 à l'échantillon |

(`/usr/bin/time` est autoritaire pour le total : 1 359 MiB ; l'échantillonneur
manque les pics des 0,2 s finales.) Le budget est dominé par la compilation des
corps, puis le parse et le patch. L'allocateur G5 (`g5_alloc_inline`, bump) **ne
libère jamais** : le pic est la SOMME de toutes les allocations du processus, donc
chaque allocation retirée se retrouve intégralement dans le pic.

### 9.2 Cause n° 1 : résolution des noms quadratique (diff C)

`g5_slot_of` rebalayait la chaîne `noms` de la fonction à CHAQUE référence
`(v …)` (et `g5_global_id` refaisait la même chose sur les globales), en
matérialisant des sous-chaînes par entrée : coût quadratique en descripteurs
jamais libérés.

Attribution sans changer l'émetteur : RIR du moteur avec toutes les lignes
`noms` vidées → **807 356 Kio** au lieu de 1 359 664 Kio (−539 Mio).

Correctif (même motif que celui déjà en place dans l'émetteur PE,
`x_noms_tab`) : une table `nom -> slot` construite UNE fois par fonction dans
`g5_parse`, et une table pour les globales ; `g5_slot_of`/`g5_global_id`
deviennent des lookups. Équivalence vérifiée recherche par recherche (7 720
références locales + 281 globales, 0 écart) sur le RIR complet.

**Piège mesuré (bootstrap)** : le conteneur doit être une TABLE, pas une liste.
`joindre($liste, …)` peut remplacer le descripteur de la liste ; le runtime ne
réécrit le slot global que si le nom est déclaré dans le RIR D'ENTRÉE. Une liste
globale NOUVELLE (absente de l'ancien RIR) perd donc ses ajouts au premier
agrandissement : mesuré avec un conteneur liste, ELF du moteur différent
(md5 `0ed63eb7…` au lieu de `3a8ecc40…`) pour 840 248 Kio.
Une table met à jour son descripteur en place : aucun ajout perdu, quel que
soit le RIR d'entrée.

### 9.3 Cause n° 2 : jetons (diff D, diff F)

`g5_tokens` (ELF) et `x_tokens` (PE) faisaient cinq `sous_chaine` par
caractère : une pour le caractère, quatre pour le comparer à `(`, `)`, espace,
tabulation. Réécrits avec un seul `sous_chaine` par caractère et des
comparaisons d'ORDINAUX (entiers). Mesuré sur le RIR du moteur : −74 Mio
(ELF) et −73 Mio (PE), sorties identiques au md5.

### 9.4 Émetteur PE : métadonnées sparse (diff E)

`$x_meta` avait une entrée par OCTET émis (2,77 M pour le moteur), chaque entrée
matérialisant le littéral `""`. Remplacé par deux listes sparse (offset, marque)
pour les seuls sauts/appels IAT, consommées par un curseur séquentiel dans
`x_patch` (les positions sont croissantes). PE identique au md5 ; −51 Mio pour
+6 % de temps. C'est le même gain que la piste `$x_meta` creuse de la section 6
(51 Mio) mais SANS le coût 9× de la table `cle_existe` par octet.

### 9.5 Diffs prêts à appliquer

Fichiers : `/tmp/opencode/ram_emission2/diffs/{C,D,E,F}_*.diff` (volatils).
C et D s'appliquent sur `compilateur/moteur_complet.rose`
(md5 `ce7b6e04…`), E sur `compilateur/emetteur_pe_x64.rose`, F après E.
`patch -p1 --dry-run` passe pour C, D et E sur les fichiers actuels.

