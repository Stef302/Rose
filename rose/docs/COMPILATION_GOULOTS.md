# Goulots de compilation — constats mesurés du 30/11/2026

Toutes les valeurs ci-dessous sont des **mesures rejouées le 30/11/2026** sur
cette machine (20 cœurs, 121 Gio de RAM), pas des specs ni des estimations.
Elles sont à re-mesurer après tout changement de compilateur ou de source.
Les chronomètres sont obtenus avec `/usr/bin/time -f 'wall=%e rss=%MKB cpu=%P'`,
les compilations C0 longues sous `flock -x /tmp/opencode/c0-build.lock` et
`scripts/garde_fou_mem.sh 8000000` (limite 8 Gio).

## 1. Montée en charge de `C0_new.elf` (compilation source → ELF)

Commande : `/usr/bin/time -f 'wall=%e rss=%MKB cpu=%P' C0_new.elf <source> > sortie.elf`

| Source | Taille | Temps | RSS max | Sortie |
|---|---:|---:|---:|---:|
| `compilateur/noyau_wasm.rose` | 19 577 o | **0,97 s** | 31 744 Ko | 74 924 o |
| `compilateur/emetteur_pe_x64.rose` | 95 775 o | **21,26 s** | 226 624 Ko | 263 424 o |
| `compilateur/moteur_complet.rose` | 979 665 o | ~15 min | (bench `time -v` en cours) | 3 749 980 o |

×50 de source → ×22 de temps ; la croissance est superlinéaire, cohérente
avec la concaténation de chaînes en O(n²) décrite dans
`../../C1_FRONT_MEM.md` (allocateur bump sans libération, arena 128 Gio).

Le rapport `../../RAPPORT-C0-LENTEUR.md` avait isolé un autre chemin
pathologique : un appel avec un argument `entier` passé à un paramètre
`chaine` déclenche une récupération d'erreur O(n²). **Ce cas précis n'est plus
présent** : `rose verif` passe sur `moteur_complet.rose`,
`emetteur_pe_x64.rose` et `emetteur_pe_param.rose` en 0,07 / 0,01 / 0,01 s.
La lenteur actuelle n'est donc pas une erreur de type non annotée.

## 2. Le vrai goulot de la chaîne Windows (~50 min)

`scripts/build-sans-cargo.sh --windows` enchaîne :

1. quatre petits ELF (`emetteur_pe_x64`, `pe_stub_ressources`, lanceurs
   `shell` et `tray`) : ~**3 min** au total (00:25 → 00:28) dans cette mesure
   de la matinée ; la mesure rejouée l'après-midi avec les sources alors
   présentes donne 40,32 s en séquentiel (voir §6) — les deux chiffres ne sont
   donc pas comparables, ils ne portent pas sur les mêmes sources ;
2. **`moteur.elf rir moteur_complet.rose`** : **24 min** (00:29 → 00:53),
   RIR de 1 572 505 octets — c'est l'étape dominante ;
3. émission du PE par `emetteur_pe_x64.elf` à partir du RIR.

L'étape 2 est une **interprétation Rose du compilateur** : `moteur.elf` est
l'ELF auto-hébergé, sans JIT, qui re-exécute le front-end sur 980 Ko de source
avec le même allocateur bump.

## 3. Voie rapide RIR — testée, pas adoptée

| Commande | Temps | RIR | Verdict |
|---|---:|---:|---|
| `moteur.elf rir moteur_complet.rose` | 24 min | 1 572 505 o | référence selfhost (à cette date) |
| `rose rir moteur_complet.rose` (binaire hôte) | **0,08 s** | 1 572 428 o | produit un RIR, mais |
| émetteur PE hôte avec ce RIR | 18 s | — | **échec** : `index sur une valeur qui n'est pas une liste` |
| émetteur PE **C0** avec ce RIR | **900 s (timeout)** | 0 o, RSS 2,2 Gio | **échec** : aucun PE |

Les deux RIR diffèrent de 77 octets : les formats ne sont pas
interchangeables. **Je n'adopte pas la voie rapide sans preuve qu'un PE32+
valide en sort** (magic `MZ`, machine `0x8664`, PE32+ `0x20B`, > 1 Mio).

## 4. Correctif déjà appliqué

`scripts/build-sans-cargo.sh` mémorise le md5 de la source à côté
de l'ELF (`$OUT/moteur.elf.md5`) et du RIR (`$OUT/moteur_complet.rir.md5`).
Si la source est inchangée, l'ELF et le RIR sont réutilisés :
un rebuild qui ne touche pas `moteur_complet.rose` évite les ~15 min de
compilation C0 et les ~24 min d'émission RIR. Le mode selfhost reste le defaut
et aucun artefact n'est remplacé par un binaire externe.

## 5. Ce qui reste à faire pour reduire le temps d'un vrai rebuild

1. Voie rapide RIR **écartée** : les deux émetteurs (hôte et C0) échouent avec
   le RIR du binaire hôte. Garder le RIR selfhost et se contenter du cache.
2. ~~Reconstruire un compilateur avec `RNAT_FRONT_OPT=1`~~ : **fait et rejeté**
   (§7) — le compilateur optimisé émet bien un RIR, mais l'émetteur PE C0
   existant n'en sort aucun PE, même en 80 min.
3. Paralléliser les 4 petites compilations C0 indépendantes : **fait et adopté**
   (§6).
4. **Bloquant hors périmètre** : sur la source actuelle de
   `moteur_complet.rose` (md5 `ddc03bb0a8e1bcb1c1c35d778b82b551`),
   `moteur.elf rir moteur_complet.rose` ne produit plus aucun RIR (§7).
   Le cache masque ce blocage tant que la source ne change pas.

## 6. Parallélisation des 4 petits ELF Windows — ADOPTÉ

`scripts/build-sans-cargo.sh` lance désormais les 4 compilations C0
indépendantes (`emetteur_pe_x64`, `pe_stub_ressources`, `rose_shell_win`,
`rose_tray_win`) en parallèle. Chaque tâche écrit son propre journal
`<elf>.tent` ; les journaux sont concaténés dans l'ordre fixe dans
`WINDOWS_TENTATIVES.txt`, donc le rapport reste déterministe. Deux variables
explicites servent à l'A/B : `ROSE_SEQ_PRECOMP=1` (ancien ordre séquentiel) et
`ROSE_PRECOMP_ONLY=1` (arrêt après ces 4 ELF, sans RIR ni PE). Aucun repli
silencieux.

A/B réel, harnais `/tmp/opencode/build-opt/bench_precomp.sh`, même C0
(`/tmp/opencode/v25cmd1_build/C0_new.elf`), mêmes sources, sous la charge
d'une émission PE concurrente (les deux modes dans les mêmes conditions) :
`ROSE_PRECOMP_ONLY=1` + `--reutiliser --sans-tests --windows`. Le mode
séquentiel rejoue les mêmes 4 commandes dans le même ordre que l'ancien corps
du script ; la seule différence est le journal écrit par artefact avant
recopie identique dans `WINDOWS_TENTATIVES.txt`.

| Mode | wall | cpu | Verdict |
|---|---:|---:|---|
| séquentiel (`ROSE_SEQ_PRECOMP=1`) | **40,32 s** | 87 % | avant |
| parallèle (défaut) | **30,21 s** | 116 % | **adopté**, −10,11 s (−25,1 %) |

A/B d'artefacts (md5 identiques dans les deux modes) :

| ELF | md5 séquentiel = md5 parallèle |
|---|---|
| `emetteur_pe_x64.elf` | `7a8ce462479883e4ea5197576d5e237d` |
| `pe_stub_ressources.elf` | `7acda4ed7d58d628f8825cde53b2cde1` |
| `rose_shell_win.elf` | `381cce021a7e905175635d1bae070491` |
| `rose_tray_win.elf` | `62f19874972df8972d9c7d4e4b53b5cc` |

`WINDOWS_TENTATIVES.txt` est octet-pour-octet identique entre les deux modes.
`bash -n scripts/build-sans-cargo.sh` passe.

## 7. Composite optimisé `RNAT_FRONT_OPT=1` — compilation OK, voie RIR rejetée

### 7.1 Contenu du composite livré (vérifié)

`compilateur/rose_natif.rose` : 588 493 o, md5 `17a539efe68598edc4f365412737764d`.
Il contient bien 7 occurrences de `rnat_join`/`rir_patcher` :
`rnat_flat` (l.7), `rnat_join` (l.16 et son appel récursif l.22),
`rir_patcher` (l.3315, appel l.3441), `rnat_join` du dump RIR (l.3377, 3415,
4147), plus les aplats de `$topb`/`$topg` (l.3962, 4035). Le composite PE
`compilateur/rose_natif_pe.rose` (320 386 o) contient les mêmes 7 occurrences.

Compilation C0 du composite livré, sous verrou + garde-fou :
`wall=737,18 s`, `rss=4 382 912 Ko`, `cpu=99 %`, sortie
`/tmp/opencode/build-opt/rose_natif.elf` de 2 191 192 o, md5
`4b6e4f7efbf368a838728ba550015a2c`, ELF64 aarch64 valide. Preuve
fonctionnelle : ce compilateur transforme `fib28.rose` en ELF de 10 708 o
qui Affiche `317811` (wall < 1 s). **Aucun composite livré n'a été modifié.**

### 7.2 RIR par le front-end optimisé

`scripts/generer_rir_opt.py` insère seulement deux lignes dans une **copie
générée dans /tmp** du composite (`ecrire_bytes("/dev/stdout", $src)` puis
`quitter(0)` juste après `$src = em_source_rir()`), car le composite livré
n'expose pas de commande `rir`.

- copie générée : 588 538 o ; compilation C0 `wall=747,31 s`,
  `rss=4 384 384 Ko`, ELF 2 191 436 o, md5
  `b1a70d5e08c2017ff65f3fd52d8d03eb` ;
- `rir_opt.elf rir moteur_complet.rose` : **1329,65 s**, `rss=1 108 448 Ko`,
  **`rc=0`**, RIR de **1 579 980 o**, md5 `23934eefba37efa750eeef33fccf5f83`.

### 7.3 Comparaison aux autres RIR

| Origine | Temps | Taille | md5 |
|---|---:|---:|---|
| `moteur.elf rir` (selfhost, source actuelle) | 1685,42 s | **0 o, `rc=1`** | — |
| `rose/target/release/rose rir` (hôte) | 0,11 s | 1 579 903 o | `14a6a6b172d3d7eb184d5e99d684bd03` |
| `rir_opt.elf rir` (optimisé) | 1329,65 s | 1 579 980 o | `23934eefba37efa750eeef33fccf5f83` |
| cache du 26/11 (source périmée) | — | 1 189 737 o | `3a184355e7ae8e61db2ddf054b8c0537` |

Le RIR selfhost de référence **n'a pas pu être produit** : 1685,42 s,
`rss=569 744 Ko`, `rc=1`, une seule lettre `e` sur stderr, 0 octet écrit.
Le même `moteur.elf` réussit sur `fib28.rose` (RIR 347 o) et sur
`emetteur_pe_x64.rose` (95 775 o → RIR 171 167 o en < 120 s) : l'échec est
spécifique à la source actuelle, pas une panne du binaire.

Le RIR optimisé et le RIR hôte diffèrent de **77 octets**, comme dans la
mesure de la matinée. Ce n'est **pas** un simple écart de mise en forme :
au premier diff (octet 260 059), le RIR optimisé porte
`affect_ast slot 24 = (app vs …)` là où le RIR hôte porte
`bloc (1 instrs)`. Aucune tentative de « patcher » le RIR hôte n'a été faite.

### 7.4 Validation PE — échec, adoption refusée

`emetteur_pe_x64.elf` (C0 existant, 226 940 o) appliqué au RIR optimisé,
sous garde-fou 8 Gio : **4801,83 s**, `rc=124` (timeout 4800), **0 octet**
produit, `rss=2 418 240 Ko`. Aucun `MZ`, aucune signature `PE\0\0`, aucune
machine `0x8664` à contrôler : l'artefact n'existe pas.

Conformément à la consigne, **la voie RIR optimisée n'est pas adoptée** dans
`build-sans-cargo.sh` : ni binaire externe copié dans le produit, ni remplacement
du RIR selfhost par un RIR dont l'émetteur C0 ne sait rien faire. Le script
`scripts/generer_rir_opt.py` est conservé comme outil de rejeu de l'expérience,
pas comme chemin de build.

## 8. Synthèse des décisions

| Piste | Mesure | Décision |
|---|---|---|
| RIR hôte (0,08–0,11 s) | PE hôte échoue, PE C0 timeout | **rejetée** (déjà) |
| Compilateur `RNAT_FRONT_OPT` compilé par C0 | 737 s, ELF valide, fib OK | validé comme compilateur |
| RIR par ce compilateur optimisé | 1330 s, RIR 1 579 980 o | produit, mais |
| PE C0 depuis ce RIR | 4801 s, 0 o | **rejetée** (§7.4) |
| 4 précompilations Windows en parallèle | 40,32 → 30,21 s, md5 égaux | **adoptée** (§6) |
| RIR selfhost sur la source actuelle | 1685 s puis `rc=1`, 0 o | **blocage ouvert** (§7.3) |
