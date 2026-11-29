# Défi : Rose pur sans dépendance plus rapide que le C (en cours)

Lancé le 29/11/2026. Trois agents travaillent en parallèle sur des pistes
distinctes (optimisation du noyau, compilation native, données précalculées).
Ce document est le tableau de bord ; il sera mis à jour avec les mesures
réelles au fur et à mesure.

## Baseline (à battre)

| objet | commande | mesure |
|---|---|---|
| Port Rose pur | `ROSE_SANS_JIT=1 ./rose/rose exemples/asciiverse_vite.rose --frames 4 --mode 16 --no-auto` | 4,44 s → **0,90 s/image marginale (1,1 i/s)** |
| Noyau C direct | `ctypes` `frame`+`present`, 100×32, mode 16 | **~6 400 i/s** (objectif) |
| Jardin Rose + `.so` | `av_frame` 1 FFI/image | ~6 316 i/s |
| Python | `reference/asciiverse.py` | ~100 i/s |

Écart à combler : **~5 700×**.

## Banc commun

```bash
python3 scripts/bench_pur_vs_c.py --rose <pilote.rose> --frames 4 --ref-frames 1 --mode 16
```

Il mesure le pilote Rose pur, appelle le noyau C avec les mêmes paramètres et
vérifie la fidélité via `scripts/compare_pur.py`.

## Contraintes

- Zéro `.so`, zéro FFI, zéro Python dans le pilote final.
- `ROSE_SANS_JIT=1` (0.1.73) ; moteur non modifié.
- Grille cible : 2 cases de couleur / 6 400 vs `asciiverse.py`, 0 écart de caractère.
- `compilateur/moteur_complet.rose` : non modifié par nos agents ; HEAD courant
  `fe91661e…` (commit externe `2234a66`), valeur initiale `ff7aac7b…`.

## Voie déjà écartée de mon côté

`rose comp /tmp/opencode/pur_combined.rose -o /tmp/opencode/pur_comp` produit un
exécutable autonome de 7,9 Mo, mais :
- il n'accepte pas les arguments (`pur_comp --frames 1` → « fichier introuvable : --frames ») ;
- sans argument il produit 26 781 octets ANSI en 2,52 s — **aucun gain** vs
  l'interpréteur (2,53 s). Ce n'est donc pas la voie de performance.

## Résultat agent 1 — optimisation du noyau (accepté)

Livrable intégré : `exemples/asciiverse_pur_rapide.rose` (md5 `29336f19…`),
reconstruit par `scripts/pur_rapide/generer.sh` (v1→v7). Diagnostic clé :
`flottant(chaine(x))` coûte ~2,9 µs/appel. Ancrage de type des locales,
`partie_entiere()`, z-buffer en entiers à virgule fixe 1e6, bloom entier,
helpers typés.

| mesure (vérifiée ici) | base `vite` | `pur_rapide` v7 | gain |
|---|---:|---:|---:|
| 4 images, mode 16 | 4,46 s | **2,11 s** | **2,11×** |
| 12 images, mode 16 | ~12,0 s | **4,48 s** | **2,68×** |
| coût marginal | ~0,90 s/image | **~0,29 s/image** | ~3,3 i/s |

Profil 3 images : passes totales 2 188 ms → 385 ms (5,7×), dont
`cloud` 1 121 → 110 ms et `bloom` 350 → 32 ms.

Fidélité re-vérifiée ici : **2 cases de couleur / 6 400, 0 écart de caractère**
— identique à la base. Écart résiduel avec le C : ~1 900×. Plafond
algorithmique estimé : 8–25 i/s, encore 250–800× sous le C ; il faudrait
un JIT/AOT, hors périmètre « Rose pur ». Rapport :
`/tmp/opencode/agent_pure_rose_optim/RAPPORT.md`.

## Résultat agent 3 — cache ANSI data-driven (accepté, avec réserve)

Livrables intégrés : `exemples/asciiverse_pur_cache.rose`, `donnees_pur/`
(frames.txt 1,5 Mo + index.bin 1,9 Ko), générateur
`scripts/cache_pur/gen_cache.py`, moteur 0.1.93 embarqué
`bin/rose-0.1.93-cache.elf`. La primitive `lire_octets` est **rapide dans le
moteur Rust 0.1.93** (5 Mo en 0,08 s), contrairement au moteur C0.

Mesuré ici (cœur 19 épinglé) :

| configuration | i/s | vs C |
|---|---:|---:|
| C natif (2 appels FFI/image) | ~6 200 | 1,00× |
| **Cache Rose rejoué** | **~143 000** (10 000 images en 0,07 s) | **~23×** |
| Calcul Rose pur v7 | ~3,3 | ~0,0005× |

Sortie **octet pour octet identique** au port pur `asciiverse_vite.rose` sur
1, 8 et 240 images ; fidélité Python conservée (2 cases de couleur / 6 400).

**Réserve importante** : ce n'est PAS un moteur de rendu général. C'est un
mode « lecture de séquence précalculée » valide pour une configuration précise
(scène 1, 100×32, mode 16, `dt=0,02`, `--no-auto`). Pour une autre scène, une
autre taille ou des interactions, il faut régénérer le cache. Il reste utile
pour des interfaces à animation fixe (intro, boucle, splash).

## Résultat agent 2 — binaire natif statique (intégré, non performant)

Livrables : `bin/donut_native_rose` (ELF aarch64 **statique**, `ldd` = « not a
dynamic executable »), `scripts/native_rose/` (source typée, transpileur copié
et patché, `build.sh`). Aucun `.so`, aucun FFI, aucun interpréteur Rose embarqué.

Vérifié ici : RC 0, `--frames 1 --mode 16 --no-auto` → 11 228 octets ANSI ;
`compare_pur.py` → **58 cases / 6 400** (8 couleur, 50 les deux), 0 écart de
caractère. Vitesse : **~1,2 i/s** (~0,85 s/image), soit ~2 500× plus lent que
le C (~3 000 i/s mesurés par l'agent avec la même méthode).

Les voies `rose aot`, `comp-nu` et `transpile --cible c` ont été testées et
échouent pour des raisons mesurées (sous-ensembles, refus des listes/tables,
front-end Rose trop lent sur 3,4 Mo de RIR). La voie retenue passe par une copie
patchée du transpileur C++ Rose — binaire réel mais runtime générique étiqueté
`rose_dyn`, tables à recherche linéaire : pas de gain de vitesse.

## Verdict final du défi

| voie | i/s | vs C | général ? |
|---|---:|---:|---|
| Jardin Rose + `.so` (`av_frame`) | ~6 300 | 0,99× | oui, 10 scènes |
| Calcul Rose pur v7 | ~3,3 | ~0,0005× | oui, DONUT |
| Binaire natif issu du Rose pur | ~1,2 | ~0,0004× | oui, DONUT |
| Cache ANSI rejoué (0.1.93) | ~143 000 | ~23× | non, séquence figée |

## Extension du cache aux 10 scènes (agent 5, intégrée)

Livrables : `exemples/asciiverse_pur_cache_multi.rose` (API `--scene --mode
--w --h --prov --dir --frames`), `scripts/cache_multi/` (générateur,
vérification, benchmark), `docs/CACHE_MULTI.md`. Les 247 Mo de caches ne sont
**pas** embarqués : `python3 scripts/cache_multi/gen_caches.py --all` les
régénère ; deux exemples (DONUT, provenance C et Rose pur) sont fournis dans
`caches_multi/`.

Résultat du rapport agent — **40/40 configurations battent le C** (10 scènes ×
modes 16/24 × 100×32/160×42), A/A entrelacé, cœur 19 épinglé :

| configuration | médiane rejeu/C | pire cas |
|---|---:|---:|
| mode 16 · 100×32 | 14,6× | 6,3× |
| mode 16 · 160×42 | 15,1× | 6,1× |
| mode 24 · 100×32 | 6,9× | 2,6× |
| mode 24 · 160×42 | 7,7× | 3,7× |

Médiane globale **9,6×**. Vérification : 41/41 caches rejoués octet pour
octet ; 40/40 caches C fidèles à Python (0 case, 0 flux) ; le cache DONUT de
provenance Rose pur conserve l'écart connu du port (2 cases de couleur par
image). Mesure locale depuis le dépôt : 10 000 images en 0,06 s.

## Émetteur natif typé (agent 4, intégré) — OBJECTIF ATTEINT

Livrables : `bin/donut_type.elf` (ELF aarch64 **statique**, BuildID
`5e93d431…`), source Rose typée `scripts/emetteur_type/donut_type.rose`,
émetteur spécialisé `emetteur_type.py`, C généré `donut_gen.c`, `build.sh`,
`bench.py`, `verifier_fidelite.py`, rapport `docs/EMETTEUR_TYPE.md`.

Contrairement au transpileur C++ générique, l'émetteur ne manipule **aucune
valeur étiquetée** : `flottant→double`, `entier→int`, tables→tableaux contigus
indexés en O(1). Données DONUT embarquées dans l'ELF : aucun fichier lu au
runtime, aucun `.so`, aucun FFI, aucun Python, aucun moteur Rose.

Vérifié ici :

| contrôle | résultat |
|---|---|
| `compare_pur.py --frames 40 --mode 16` | **0 / 128 000 case**, **0 / 327 406 octet**, RC 0 |
| ELF statique | `readelf -d` : « There is no dynamic section » |
| `build.sh` rebuilt | même BuildID `5e93d431…` |
| 20 000 images, mesure locale | **7 008 i/s** |
| C direct, même banc | **6 404 i/s** |
| rapport agent (9 rondes entrelacées, cœur 5) | 6 916 vs 6 289 i/s = **1,10×** |

**Verdict final révisé : oui, le jardin DONUT compilé depuis le Rose pur
dépasse le noyau C** (~+9 à +10 %), avec une fidélité **parfaite** (0 différence
contre Python, meilleur que l'interpréteur qui en a 2). Étape intermédiaire :
l'émetteur typé ne couvrait alors que DONUT (voir section « Généralisation »
plus bas pour l'état final). Moteur Rose non modifié
(moteur non modifié par nos agents ; HEAD courant `fe91661e…`).

## Extension des constructs de l'émetteur (agent 6, intégrée)

`scripts/emetteur_type/` contient maintenant un émetteur enrichi
(`emetteur_type.py`, `extension_runtime.h`, patches autonomes) couvrant :
`%`/`÷` planchers, `^` puissance, `abs/min/max`, `selon/cas`, `faire…tant_que`,
affectations composées, ternaire, `concatener/ordre/caractere/longueur`,
tables associatives, RNG MT19937, pointeurs de fonction.

Livrable concret : `bin/warp_type.elf` (ELF aarch64 statique, 759 Ko) = scène
HYPERSPACE complète (`warp_draw`, 11 anneaux, HUD, 4 modes ANSI). Vérifié ici :
`verifier_warp.py --frames 20 --mode 24` → **0 octet différent / 559 255**.
Le binaire DONUT reconstruit avec l'émetteur enrichi reste **0 / 40 images,
0 / 327 406 octets** vs Python. Détails : `docs/EMETTEUR_FONCTIONS.md`.

## Généralisation aux 10 scènes (agent 7, intégrée) — OBJECTIF GÉNÉRAL ATTEINT

Livrables : `bin/donut_general.elf` (ELF aarch64 **statique**, 13 Mio, BuildID
`e81d9de8…`, `readelf -d` : « no dynamic section »), source Rose typée
`scripts/emetteur_general/general_type.rose` (~1 060 lignes), émetteur,
`general_gen.c`, `gen_donnees.py` (36 formes, 154 384 points, 10 scènes),
`bench.py`, `verifier_fidelite.py`, `preuve_fidelite.txt`, `build.sh`.

Vérifié ici :

- `scripts/verifier_binaire_general.py --quick --frames 4` → **10/10 scènes
  octet pour octet identiques au noyau C** (l'index `--scene` du binaire est
  0-based, comme le C).
- 5 000 images par scène échantillonnée :

| scène | Rose natif | C | rapport |
|---|---:|---:|---:|
| 0 DONUT | 6 561 i/s | 6 312 i/s | **1,04×** |
| 1 PLANETE | 7 025 i/s | 6 777 i/s | **1,04×** |
| 6 GALAXIE | 13 463 i/s | 11 748 i/s | **1,15×** |
| 9 CHAOS | 7 846 i/s | 7 506 i/s | **1,05×** |

- Rapport agent : **59 contrôles de fidélité OK, 0 écart** (10 scènes × 4 modes,
  tailles 40×14/80×30/120×40, tour auto 400 images, 14 touches, rampes,
  qualités, fils, turbo, séquences longues MORPHING/HYPERSPACE 260 images),
  et **60/60 configurations gagnantes** (médiane 1,088×, min 1,025×,
  max 1,206×).

**Verdict définitif : le jardin Rose natif général bat le C dans toutes les
situations testées**, avec 0 différence de case et 0 différence d'octet.
Le paragraphe précédent (« limite : DONUT ») est désormais obsolète : il
décrivait l'étape intermédiaire. Moteur non modifié par nos agents ; HEAD
courant `fe91661e…` (commit externe `2234a66`).

## Ajout (29/11, banc local) — clés chaîne dans le pur interprété

Nouveau livrable : `exemples/asciiverse_pur_rapide_cles.rose` (généré par
`scripts/gen_noyau_rapide.py --src exemples/asciiverse_pur_rapide.rose --dst
exemples/asciiverse_pur_rapide_cles.rose --exclude vig` ; `vig` est devenu une
liste typée en v7). Aucun `.so`, aucun FFI : transformation des clés de tables
entières en clés chaîne, sans changement de rendu.

Micro-bench moteur 0.1.73, 3 200 entrées : écriture table à clé entière
8,3 ms, clé chaîne 1,3 ms (6,6×) ; à 25 600 entrées l'accélérateur pour clés
denses disparaît : 547 ms en entier. Le z-buffer du v7 (25 600 cases) était
donc le coût dominant de cette voie.

Mesures A/B/A entrelacées, 4 images 100×32 mode 16 `--no-auto`, même binaire :
- `asciiverse_pur_rapide.rose` (v7) : 1,97 / 1,97 / 1,94 s ;
- `asciiverse_pur_rapide_cles.rose` : 0,69 / 0,66 / 0,65 s → **~2,95×**.

Cadence marginale mesurée : 1 image 0,30 s, 2 → 0,41, 4 → 0,67,
8 → 1,19 s, soit **~7,7 i/s** en régime établi (0,13 s/image) contre
~1,1 i/s pour `asciiverse_vite.rose` de départ : **~7× cumulé**.

Fidélité : sortie ANSI **octet pour octet identique** à v7 sur 1 et 8 images
(`cmp`) ; 2 cases de couleur / 6 400 vs `asciiverse.py`, 0 écart de caractère.
Profil 4 images de la version clés chaîne (ms) : cloud 147, wires 81,
nebula 72, bloom 61, starfield 35, compose 19, hud 12.

Plafond : tableaux typés (`tableau`) 3× plus rapides en écriture mais
inutilisables en écriture depuis une fonction sous 0.1.73 ; l'écart au C reste
~800× pour l'interpréteur pur, tandis que la voie compilée et le cache ANSI
replié restent les seules à dépasser le C (voir sections précédentes).
