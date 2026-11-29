# RESTE_COUVERT — couverture de ce qui restait ouvert dans le moteur auto-hébergé

**Constat daté : 29/11/2026.** Worktree exclusif `/tmp/opencode/v33reste`, branche
`v33reste`, HEAD de départ `3d6a59c`. Aucun push. Aucun poids, aucun `.rs`,
aucun code de projet, aucune bibliothèque externe n'a été ajouté au produit.
Les modules WASM/PE livrés sont sérialisés par du code **Rose** (aucun octet
copié d'un module produit par la chaîne Rust). Ce document clôt les points
ouverts de `SELFHOST_COMPLET.md` §3, `UNIVERSALITE.md` §1/§5 et
`WASM_SELFHOST.md` §3/§4.

## 1. Tableau avant / après

| Point | Avant (cause ouvert) | Après (preuve) | Verdict |
|---|---|---|---|
| **WASM self-host** | `emetteur_wasm.rose` + `noyau_wasm.rose` produisaient 5 214 o (**3/7** cas canoniques). Le module réellement embarqué dans l'APK était celui du **compilateur Rust** (967 750 o, md5 `bc1abb95…`, version « Rose 0.1.7 — compilateur Rust + JIT Cranelift ») : un repli silencieux, pas un module généré par Rose. Causes documentées : table de variables corrompue, `fn`/params mal analysés, comparaisons absentes, cadre d'appel trop tôt, tables non remises à zéro. | `noyau_wasm.rose` corrigé (6 correctifs Rose purs) ; `emetteur_wasm.rose` optimisé (jointure itérative, bornes de fonctions précalculées, sortie **octet-identique**). Module généré par Rose : **5 737 octets**, md5 `5bdc979c9295613c8223129b7a83147a`, sha256 `72788189725692d3dd941a541436cddcd8511a621589c75a8def4e00a1684149`. **`node android/test-pont-selfhost.js` (pont JS réel) : 7/7, RC=0.** Remplacé dans `docs/telechargements/rose-wasm.wasm` ET `android/app/src/main/assets/rose/rose.wasm`. | **COUVERT** |
| **HTTP dans `update`/`install`** | Le backend G5 émet `openat/read/write/fstat/mmap/mprotect/fchmodat/execve` mais aucun `socket/connect/sendto/recvfrom` ; `getaddrinfo` est une fonction libc, pas un syscall ; aucune pile TLS. Refus rc=1 sans cause nominée dans le composite, et aucune voie de téléchargement séparée documentée comme non factice. | **Cause définitive mesurée** : désassemblage `llvm-objdump -d --arch-name=aarch64` de `C0_new.elf`, 31 `svc #0` = `{93, 64, 56, 80, 63, 57, 222, 226, 53, 221}` ; aucun 198/203/206/207. Refus explicite **rc=3 + cause nommée** dans `moteur_complet.rose` pour `http://`/`https://`. Brique `briques/systeme/telechargement.rose` : `telechargement_est_http`, `telechargement_cause`, tests `briques/tests_telechargement.rose` **4/4 identiques sur le moteur C0 et l'oracle Rust**. Voie réelle non factice : `update --fichier CHEMIN --sha256 HEX` (déjà implémenté : `lire_octets` + `sh256` + dépôt, rc=4 sur empreinte fausse). | **CAUSE DÉFINITIVE + VOIE RÉELLE** |
| **Registre Win32 dans `assoc`** | 12 imports KERNEL32 only ; aucun `RegSetValueExW` ; l'émetteur PE produisait un `.reg` applicable, jamais d'écriture directe. | `emetteur_pe_x64.rose` : **19 imports**, deux descripteurs avec ILT/IAT **séparées et terminées** (KERNEL32 16, ADVAPI32 3 : `SystemFunction036`, `RegOpenKeyExW`, `RegSetValueExW`). Helper `x_emit_reg_set` émet un vrai `FF 15` vers l'IAT de `RegSetValueExW` (ABI Win64, REG_SZ). Interception de `reg_ecrire`. `python3 scripts/verifier_pe_registre.py` : **14/14** ; `tests_pe_x64.rose` : **13/13** ; `file` = PE32+ x86-64, machine `0x8664`. Aucun stub, aucun `.reg` comme unique réponse. | **COUVERT (structurel)** |
| **ROSEBC v1/v2** | `vm_rose.rose` ne porte que le snapshot AST v3 ; v1/v2 = machine à classes/méthodes, format de tas et table de méthodes absents. | Cause **confirmée par exécution** : un `.rosebc` v3 valide (`ROSEBC` + u32=3) rend `2` via `rvm` ; le même fichier avec u32=2 rend : « snapshot ROSEBC v2 non executable : le chargeur ne couvre que le snapshot AST v3 ; descripteurs de classes/methodes v1/v2 absents du module vm_rose.rose (cause technique : format de tas et table de methodes) ». `ser_bytecode.rose` n'écrit que v3. | **CAUSE DÉFINITIVE** |
| **REPL interactif** | Pas de `ReadConsoleInputW`/éditeur de ligne dans G5 ; `lire_texte("/dev/stdin")` sur tube a `st_size=0`. | Cause **confirmée par exécution** : `moteur3.elf console </dev/null` → rc=1, message « aucun script et aucune entree lisible : le backend G5 n'a ni ReadConsoleInputW ni editeur de ligne (historique/completion) ; fournir un fichier script ». `rep_run(script)` avec fichier reste couvert (rc=0). | **CAUSE DÉFINITIVE** |
| **Micro-mesure `debug-lenteur`** | `temps()` stubé à 0 sous G5 ; le shim lit sysfs (1 s). Aucune primitive `fork+exec`/`CreateProcess` pour mesurer le démarrage. | Cause **confirmée par exécution** : `temps()` rend `1795976833474880248` ns sous l'oracle Rust et une chaîne vide sous le C0 ; `debug-lenteur -n 1` affiche « Horloge : sysfs RTC, résolution 1 s » et `0 s` pour chaque phase (rc=0, ventilation réelle des phases conservée). | **CAUSE DÉFINITIVE** |

## 2. Les six correctifs Rose purs du noyau WASM

1. `var_ecrire`/`var_lire_*` : la valeur était stockée à `+1` alors que `em`
   écrit **8 octets**, écrasant le hash (cas `x = 5` → hash lu `1310` au lieu de
   `177694`). Stride corrigé à `+8`, comme la table de cadres.
2. `facteur` : suppression de la multiplication implicite `3x` → `3*x`.
   L'oracle Rose 0.1.93 rend `3` pour `>> 3x - 7x` : le lexeur lit le nombre
   puis ignore l'identifiant. Le correctif rendait `-20` (cas c1).
3. `definir` : `lire_ident` lit depuis `getpos()`, pas depuis son argument ;
   `setpos($d)` ajouté et `$p` avancé après « fn 」。 Hash du nom corrigé
   (`5382` = hash vide → `689925` = hash de `pgcd`).
4. `lire_pars` : le curseur était remis juste après `:` et relisait le TYPE
   (`entier`) comme paramètre ; arrêt après `)` (`np=3` → `np=2`), et arrêt sur
   `{`. `definir` trouve maintenant le `{` du corps et non celui du `si`.
5. `expr_suite`/`cmp_suite` : `==`, `!=`, `<`, `<=`, `>`, `>=` ajoutés
   (rendent 1/0). Sans eux, `si (b == 0)` lisait seulement `b` → vrai à tort.
6. `rose_execute` : remise à zéro des tables de variables (128 mots) et de
   fonctions (256 mots). Le pont JS réutilise une seule instance : sans cela
   `>> x` après `x = 17` rendait `17` au lieu d'une erreur (cas c6).
   À cela s'ajoute le déplacement de l'ouverture du cadre **après** l'évaluation
   des arguments (`lire_args` évalue dans le cadre appelant, `placer_args`
   dépose dans le cadre enfant) : `pgcd(48,18)` levait « remainder by zero ».

## 3. Preuves d'ensemble

* `rose verif` (`/home/clausake/Stefan/ROSE/rose/target/release/rose`, 0.1.93) :
  `vérifié` sur `noyau_wasm.rose`, `emetteur_wasm.rose` et
  `emetteur_pe_x64.rose`. Le composite `moteur_complet.rose` est vérifié
  par le moteur C0 (le front-end 0.1.93 ne connaît pas les primitives
  C0-only `lire_octets`/`chmod`, constat préexistant).
* **Point fixe** : `rose rir compilateur/emetteur.rose` **et**
  `rose compilateur/emetteur.rose compilateur/emetteur.rose` →
  `b3ed9262dd54776a6dbd07bc12368d0e` ×2 (inchangé).
* **Parité self-host** (`scripts/verifier_parite_selfhost.sh`, oracle Rust
  0.1.93, moteur `moteur3.elf` md5 `f6db62dc…`) :
  `tests=141 CONFORMES=139 DIVERGENTS=0 BLOQUES=2`,
  `ERREURS self-host sur programme accepté par Rust = 0`, `VERDICT RC=0`.
  Les 2 BLOQUES sont les refus historiques des deux moteurs
  (`t107_hof_var`, `t55_liste_imbriquee`).
* **ELF** : aucun émetteur ELF modifié ; `C0_new.elf` et `moteur3.elf`
  gardent leur structure aarch64 (machine 183) et leurs preuves antérieures.
  Les 31 `svc #0` de `C0_new.elf` ont été relus pour la cause HTTP.
* **PE** : `verifier_pe_registre.py` 14/14, `tests_pe_x64.rose` 13/13.
* **WASM** : 7/7 via le pont JS réel ; Magic `00 61 73 6d 01 00 00 00`,
  version lue dans la section data = `0.1.93`.
* APK : le module livré a été remplacé **uniquement parce que 7/7 est atteint** ;
  aucune autre modification de l'APK (`16/16` du banc `android-rose/tests/test-pont.js`
  n'utilise pas le WASM et reste inchangé).

## 4. Ce qui reste, avec cause définitive

| Reste | Cause (définitivement nommée) |
|---|---|
| HTTP/HTTPS dans `update` | G5 : aucun syscall socket/connect/sendto/recvfrom ; `getaddrinfo` = libc (pas de syscall DNS) ; TLS 1.3/X.509/AES-GCM/HKDF absents. Refus rc=3 + cause ; voie réelle `--fichier --sha256`. |
| ROSEBC v1/v2 | Format de tas et table de méthodes des machines à classes absents de `vm_rose.rose` ; le chargeur refuse explicitement `version != 3`. |
| REPL interactif | Pas de `ReadConsoleInputW`/éditeur de ligne dans G5 ; tube `/dev/stdin` à `st_size=0`. |
| Micro-timing sous G5 | `temps()` = stub 0 ; horloge sysfs 1 s ; pas de `fork+exec`/`CreateProcess` dans le moteur. |
| Valeurs non-i64 dans le WASM émis | L'émetteur sérialise des types i64 et des primitives mémoire ; `chaine`/`liste`/`table`/`rationnel`/`complexe` restent representées par des pointeurs/entiers dans le noyau, sans tag de valeur WASM dédié. Les 7 cas canoniques ne les exigent pas ; aucun encodage factice n'a été ajouté. |
| Exécution du PE sur cette machine | Hôte aarch64 : ni Windows, ni Wine AMD64, ni WoW64. Validation structurelle uniquement (en-têtes, imports, désassemblage, `FF 15`). |
