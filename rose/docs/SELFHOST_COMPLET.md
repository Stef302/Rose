# SELFHOST_COMPLET — couverture commande → Rust / C0 / PE

**Constat daté : 29/11/2026.** Worktree exclusif `/tmp/opencode/v26self` (recréé
après nettoyage externe), HEAD `b8e57ab`. Aucun commit, aucun push, aucune
publication. Ce document remplace les constats partiels de
`BINAIRES_ROSE_NATIFS.md` §4, `CMD_TRANSPILE_JIT_AOT_C0.md`,
`CMD_UPDATE_ASSOC_C0.md` et `CMD_VM_CONSOLE_C0.md` : **il n'y a plus aucun
`quitter(3)` dans `compilateur/moteur_complet.rose`**.

## 1. Tableau de couverture

| Commande | Binaire Rust | Moteur Rose/C0 | PE Windows |
|---|---|---|---|
| `transpile --cible wasm` | module binaire | `sw_module(RIR)` (inchangé) | n/a |
| `transpile js` / `py` / `c` | `Emetteur<Js/Py/C>` | **implémenté** : `tx_emettre(RIR, cible)`, noyau `compilateur/emetteur_source.rose`, dérivé en `emetteur_js.rose`, `emetteur_py.rose`, `emetteur_c99.rose` | texte |
| `llvm` | nom historique = C99 | **aligné** : émet le C99 (plus d'alias ELF trompeur) | texte |
| `update --dry-run` / `install --dry-run` | protocole site-first | inchangé, rc=0 | n/a |
| `update` / `install` réels | HTTP(S), SHA-256, Velopack | **implémenté pour un paquet local** : `--fichier CHEMIN [--sha256 HEX] [--racine DIR]`, SHA-256 pur Rose, comparaison, dépôt, `chmod` ; rc=0 / rc=4 (empreinte fausse) / rc=1 (paquet absent). HTTP(S) : §3 | n/a |
| `assoc --dry-run` | 9 lignes `reg add` | inchangé, rc=0 | n/a |
| `assoc` réel | `RegSetValueExW` | **artefact réel** : `rose-assoc.reg` (9 valeurs ou 2 suppressions), rc=0 ; aucun succès simulé | écriture directe : §3 |
| `--veloapp-*` | relance silencieuse | rc=0 silencieux | n/a |
| `rvm` v3 | machine VM | module `vm_rose.rose`, rc=0 | n/a |
| `rvm` v1/v2 | machine à classes | **cause technique précise**, rc=1 : snapshot AST v3 seulement, descripteurs de classes/méthodes absents | n/a |
| `console`/`repl` avec script | REPL | `rep_run(script)`, rc=0 | n/a |
| `console` sans script | éditeur de ligne | **cause technique précise**, rc=1 : `ReadConsoleInputW` absent du backend G5 | n/a |
| `debug-lenteur`/`lenteur` | phases | ventilation Rose, horloge sysfs 1 s, rc=0 | n/a |
| `aot`/`orc`/`link` | LLVM ORC | **vrai code machine aarch64** (`ea_rir_vers_elf`) lancé par `execve` ; §2 | PE par `emetteur_pe_x64.rose` |
| `jit` | Cranelift à chaud | ELF aarch64 + `execve`, repli interprété ; §2 | n/a |
| `comp`, `comp-nu`, `bc`, `verif`, `rir`, `tokens`, `ast`, `latex`, `bud`, `aide`, `--methode` | — | couverts | n/a |

## 2. JIT / AOT : pourquoi `execve` n'est pas un alias trompeur

`jit`, `aot`, `orc`, `link` passent par `js_run()` / `ea_rir_vers_elf()` : un
**générateur de code machine aarch64 écrit en Rose** (`movz`, `movk`, `addi`,
`ldroff`, `stroff`, `svc`, ELF64 complet) puis le syscall `execve` (n°221) du
backend G5. Le résultat est un ELF autonome ; `chmod` et `execve` sont de vraies
routines machine (`g5_emit_chmod`, `g5_emit_execve`). Ni Cranelift ni LLVM ORC :
le mot `orc` est un alias CLI historique, explicitement documenté comme tel.
Le JIT n'est pas « à chaud » au sens Rust et `--target` est ignoré (sortie
toujours ELF aarch64). L'alias `llvm` a été retiré de ce chemin.

## 3. Ce qui reste (cause technique exacte)

| Reste | Cause |
|---|---|
| HTTP/HTTPS dans `update`/`install` | Le backend G5 émet `openat/read/write/fstat/mmap/mprotect/fchmodat/execve` mais **aucun** `socket/connect/sendto/recvfrom`, ni `getaddrinfo`. Même en les ajoutant, `https://` exigerait TLS 1.3 + X.509 (courbes, AES-GCM, HKDF), absents du moteur Rose/C0. Le paquet local vérifié par SHA-256 est la voie réelle, sans simulation de téléchargement. |
| Écriture directe du registre (`assoc`) | `RegOpenKeyExW`/`RegSetValueExW` absents de l'émetteur PE actuel (12 imports `KERNEL32.DLL` seulement). Le C0 produit un `.reg` applicable, `--dry-run` donne les lignes `reg add` exactes ; aucun stub ne prétend écrire le registre. |
| ROSEBC v1/v2 | `vm_rose.rose` ne porte que la partie 3 de `rosevm.rs` (snapshot AST v3) ; les versions v1/v2 utilisent une machine à classes/méthodes dont le format de tas et la table de méthodes ne sont pas embarqués. |
| REPL interactif | Pas de `ReadConsoleInputW`/éditeur de ligne dans G5 ; `lire_texte("/dev/stdin")` sur un tube a `st_size = 0` en G5. |
| Micro-mesure `debug-lenteur` | `temps()` est stubé à 0 sous G5 ; le shim lit sysfs (1 s). Aucune primitive `CreateProcess`/`fork+exec` pour mesurer le démarrage du processus. |
| Bug JIT préexistant de l'oracle Rust 0.1.93 | Une liste locale est corrompue après un appel de fonction typée (`longueur($m)` : 130 → 5 après `sh_s1` ; constat identique de l'agent v28self sur des appels imbriqués) ; les tests SHA sous l'oracle utilisent donc `ROSE_SANS_JIT=1`. Le backend G5 n'est pas concerné. |
| Sous-ensemble des émetteurs de texte | Le RIR couvre entiers, chaînes, booléens, comparaisons, appels, `si`/sauts, tables (JS/Python). Les primitives non aliasées dans le préambule (ex. `est_premier`) sont émises sous le nom `v_<primitif>` et exigent que l'utilisateur fournisse cette fonction dans le runtime cible. L'émetteur C99 ne porte pas les rationnels exacts (`f 7/2`) — comme l'émetteur C du moteur Rust, qui refuse les valeurs non int64. |
| Pièges G5 corrigés dans cette mission | (a) `joindre` sur une liste **globale** depuis une fonction laisse un descripteur périmé en C0 ; (b) **surtout**, le backend G5 ne borne pas les index de liste : la boucle de `tx_emettre` lisait `$ls[$j]` après la dernière ligne → segfault reproductible (bisection par `quitter(N)` : le crash se produit à l'évaluation de la condition de boucle, pas dans l'émetteur lui-même). Le noyau `tx_*` est maintenant **fonctionnel** (`tx_expr` rend `[texte, position]`, aucun état global) et utilise `tx_ligne`/`tx_token` pour TOUS les accès indexés. Le préambule JS est un littéral unique (une chaîne unique construite par ~30 concaténations causait aussi un bus error G5). |

## 4. Fichiers

Créés : `compilateur/emetteur_source.rose` (noyau), `emetteur_js.rose`,
`emetteur_py.rose`, `emetteur_c99.rose`, `sha256_rose.rose`,
`rose/docs/SELFHOST_COMPLET.md`.
Modifié : `compilateur/moteur_complet.rose` (cœurs `tx_*`/`sh_*` incorporés,
dispatch réécrit, **aucun `quitter(3)`**).

## 5. Preuves

* `rose verif` vert sur `moteur_complet`, `sha256_rose` et les trois émetteurs
  dérivés ; point fixe `b3ed9262dd54776a6dbd07bc12368d0e` (263 520 octets).
* Émetteurs : `tx_sample3` (récursion, `si`, table) → `node` et `python3`
  rendent `12 / 5 / 8` comme l'oracle Rose ; C99 compile avec `cc` (les tables
  sont également refusées par l'émetteur C de Rust).
* SHA-256 : `abc`, `bonjour`, vide, 55/56/57/64 octets — identique à `sha256sum`.
* `update --fichier pkg.bin --sha256 …` → paquet déposé, `cmp` = 0 ; empreinte
  fausse → rc=4. `assoc` → `rose-assoc.reg` de 766 octets.
* **Build C0 final** (sous `flock` + garde-fou 12 Go, C0 `c2ffa60d…`) :
  `moteur3.elf`, 3 461 212 octets, md5 `f6db62dcef85cd6de1e89c261ca35ccd`,
  magic `7f454c46`, machine 183 (aarch64), rc=0, stderr vide.
* Commandes réelles sur `moteur3.elf` :
  `transpile js` → 2190 o rc=0 ; `py` → 1932 o rc=0 ; `c` → 2790 o rc=0 ;
  `llvm` → C99 2790 o rc=0 ; `node`/`python3` sur les sorties → `30` (même
  valeur que Rose) ; `update`/`install --fichier … --sha256 …` → rc=0 avec
  empreinte correcte, rc=4 avec empreinte fausse ; `assoc` → `rose-assoc.reg`
  766 caractères rc=0, `--remove` rc=0 ; `rvm` v2 → rc=1 avec cause ;
  `console` sans script → rc=1 avec cause ; `debug-lenteur -n 1` → rc=0.
* **Parité self-host finale** (`verifier_parite_selfhost.sh`, jeu épuré) :
  `tests=141 CONFORMES=139 DIVERGENTS=0 BLOQUES=2`, 0 erreur sur programme
  accepté par Rust, `VERDICT RC=0`. Les 2 BLOQUES sont les cas historiques
  refusés par les deux moteurs (`t107_hof_var`, `t55_liste_imbriquee`).
* PE : aucun émetteur PE modifié ; les artefacts PE existants gardent leur
  validation structurelle antérieure (`verifier-res.py`). Aucune commande
  ajoutée ne produit de PE : `assoc` produit un `.reg` (§3).
