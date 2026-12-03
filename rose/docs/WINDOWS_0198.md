# Artefacts Windows x64 — Rose 0.1.98 (sans cargo)

État : EN COURS DE MESURE — ce fichier est complété au fur et à mesure ; toute
valeur ci-dessous est une mesure, jamais une prévision.

Worktree : `fork-rose-0198-release`
Dossier de sortie : `/tmp/opencode/w98-win`
Script : `scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/w98-win`

## 1. Chaîne de production

| Étape | Binaire | Rôle |
|---|---|---|
| C0 | `/tmp/opencode/v25cmd1_build/C0_new.elf` (md5 `c2ffa60ddb0ffca5c060ee5d49e95304`) | compilateur natif auto-hébergé, SEUL C0 qui compile `moteur_complet.rose` |
| Moteur 0.1.98 | `/tmp/opencode/w98/rose-98-new.elf` (md5 `481ecb220a020edb2986fdd4776672a9`, 3 763 500 o) | produit par C0 en ~35 min, affiche `Rose 0.1.98` |
| RIR | `moteur.elf rir compilateur/moteur_complet.rose` | dump RIR du moteur complet |
| PE | `emetteur_pe_x64.elf moteur_complet.rir` | moteur complet en PE32+ |
| Lanceurs | `rose_shell_win.elf`, `rose_tray_win.elf` | `rose-shell.exe`, `rose-tray.exe` |
| Setup | `pe_stub_ressources.elf` | `rose-setup.exe` + `.rsrc` (RCDATA 1/3/5/6/7/8/9, FONT 2, MANIFEST 1, ICON 1..7, GROUP_ICON 1) |

`moteur_complet.rose` : md5 `94518b6b073827ed9162cb04865af028`, 985 210 o.

## 2. Correctif appliqué au script (défaut de C0)

`C0_h.elf` (md5 `2db168b907b4a874712857d3957fd078`) est CASSÉ : `rc=1` ou
timeout sur `moteur_complet.rose`. Il était pourtant le PREMIER candidat du
script. La liste de repli par défaut devient :

```
/tmp/opencode/v25cmd1_build/C0_new.elf   ← en tête (seul C0 qui marche)
/tmp/opencode/C0_f.elf
/tmp/opencode/C0_b.elf
/tmp/opencode/C0_h.elf                   ← cassé, gardé en dernier repli
```

Aucune autre modification : ni les délais, ni l'ordre des passes, ni les
artefacts produits.

## 3. Mesures

### 3.1 Précompilation des 4 petits ELF (étape rapide)

Commande :

```
ROSE_C0=/tmp/opencode/v25cmd1_build/C0_new.elf ROSE_PRECOMP_ONLY=1 \
  bash scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/w98-win --reutiliser
```

Temps mesuré : **25,24 s** (`/usr/bin/time`), 4 compilations C0 en parallèle,
`CACHE MISS` sur les 4.

| ELF | taille | md5 | `file` |
|---|---|---|---|
| `emetteur_pe_x64.elf` | 263 424 o | `7a8ce462479883e4ea5197576d5e237d` | ELF 64-bit LSB executable, ARM aarch64 |
| `pe_stub_ressources.elf` | 123 928 o | `7acda4ed7d58d628f8825cde53b2cde1` | ELF 64-bit LSB executable, ARM aarch64 |
| `rose_shell_win.elf` | 104 520 o | `381cce021a7e905175635d1bae070491` | ELF 64-bit LSB executable, ARM aarch64 |
| `rose_tray_win.elf` | 112 400 o | `62f19874972df8972d9c7d4e4b53b5cc` | ELF 64-bit LSB executable, ARM aarch64 |

Les 4 md5 sont IDENTIQUES à ceux de la campagne 0.1.97 : ces quatre sources
(`emetteur_pe_x64.rose`, `pe_stub_ressources.rose`, `rose_shell_win.rose`,
`rose_tray_win.rose`) n'ont pas changé entre 0.1.97 et 0.1.98 ; seul le
moteur embarqué change de version.

### 3.2 Étape lourde (RIR + PE)

- Compilation du moteur par C0 : **non relancée** ici. Le premier essai sans
  `--reutiliser` a été tué par le délai `--timeout` (900 s) du script
  (`rc=124`, 903,53 s), alors que le même C0 a déjà produit
  `/tmp/opencode/w98/rose-98-new.elf` en ~35 min. Cet ELF (md5
  `481ecb220a020edb2986fdd4776672a9`) a été copié en `moteur.elf` avec son
  `.md5` de source, puis le script relancé avec `--reutiliser` :
  `RÉUTILISATION : /tmp/opencode/w98-win/moteur.elf`.
- **RIR complet : SUCCÈS** — `moteur_complet.rir` = 1 579 980 o, `rc=0`,
  stderr vide, md5 de source mémorisé (`94518b6b…`). Début 19:17 UTC,
  fin 19:39 UTC ⇒ **~22 min**. (La campagne 0.1.97 avait produit
  1 572 505 o ; l'écart de ~7,5 Ko est normal, la source 0.1.98 a changé.)
- PE complet : lancé à 19:39 UTC, plafond `PE_TIMEOUT` 4800 s.

Contexte machine pendant l'étape lourde : `free -h` = 116 Gi de 121 Gi utilisés,
~5 Gi disponibles, swap 4,1 Gi utilisé (charge des autres agents). Le RIR a
tourné avec un RSS de pointe bien inférieur au garde-fou de 12 000 000 Ko
(observation à mi-parcours : 78 Mo).

## 4. Redémarrage machine — reprise du 01/12/2026, 22:36 UTC

Le redémarrage a effacé `/tmp/opencode/w98-win`, le RIR et le C0 temporaire
`/tmp/opencode/v25cmd1_build/C0_new.elf`. Le PE lancé à 19:39 UTC n'a pas
survécu ; aucun `rose_complet.exe` final ni checksum à valider après reboot.
L'ELF moteur 0.1.98 persiste dans le worktree et reste vérifiable :
`rose/target/release/moteur.elf`, sha256 `080893f4…`.

Un essai de reprise a utilisé `/home/clausake/Stefan/ROSE/selfhost/C0-rir.elf`
(md5 `3aa254940c58f0959d433679c8d26a8f`). Vérification directe sur un petit
programme : cette commande produit du texte commençant par `rir\n`, pas un ELF.
Elle n'est donc **pas** le C0 source→ELF exigé par `build-sans-cargo.sh`.
`C0_new.elf` est absent de `/tmp` et de la recherche dans `/home/clausake`
(hors caches modèle, non touchés). Un essai alternatif a fait produire au C0
un RIR de 103 octets pour un petit programme puis a lancé le moteur 0.1.98 sur
`emetteur_elf.rose` et ce RIR : il s'est terminé en `rc=143` après ~40 s,
avec un ELF vide et stderr vide. La cause du SIGTERM n'est pas établie ; aucun
artefact issu de cet essai n'a été accepté. Sans C0 source→ELF valide, la
reconstruction Windows reste bloquée.

Le lancement tenté avec `ROSE_PRECOMP_ONLY=1` a quand même commencé par
compiler `moteur_complet.rose` (le script fait cette étape avant la section
Windows). La compilation a été arrêtée car le C0 fourni était le générateur
RIR et le résultat aurait échoué au contrôle ELF. Il ne faut pas compter cette
tentative comme une précompilation des quatre ELF Windows.

Un smoke séparé de reconstruction a utilisé le moteur 0.1.98 pour exécuter
`compilateur/rose_natif.rose` sur un source de 17 octets, sous `timeout 120` et
garde 2 000 000 Ko : **SIGTERM à 4,65 s**, sortie ELF vide, pic RSS reporté
7 295 424 KiB. Le garde-fou échantillonne la mémoire toutes les 5 s et n'a pas
bloqué le pic. Ne pas répéter cette commande ni relancer une reconstruction C0
sous ce garde-fou ; aucun compilateur C0 n'a été récupéré par cette recherche.

## 5. Non testable ici

- GUI/tray de Windows : aucun Windows natif / Wine dans l'environnement.
- Build Windows 0.1.98 : en attente d'un compilateur C0 source→ELF valide
  (`C0_new.elf`, md5 antérieur `c2ffa60d…`, temporaire perdu au reboot) ou
  d'une reconstruction équivalente, puis validation PE32+ et ressources.

## 6. Bootstrap borné — état machine au 01/12/2026, 22:01 UTC

Première étape réussie sans compilation lourde : le binaire de référence 0.1.93
a émis le RIR de `compilateur/rose_natif.rose` sous cgroup
`MemoryHigh=768M`, `MemoryMax=1G`, `CPUQuota=50%` : rc=0, 0,06 s,
24 100 Ko RSS, RIR 925 198 o, sha256 `871e8b0e…`. Fichier conservé hors `/tmp`
à `/home/clausake/.local/share/opencode/rose-release-0198-build/rose_natif.rir`.
L'émission RIR→ELF a maintenant réussi sous cgroup `MemoryHigh=1536M`,
`MemoryMax=2G`, `MemorySwapMax=0`, `CPUQuota=50%` : sortie
`C0-0198-rir-to-elf.elf`, 2 191 192 o, ELF64 AArch64 statique, SHA-256
`b4ff6199a7a13c51033136c4ec3844101ea052b7d544c21a6221499ba72f3ffe`, `rc=0`,
wall 48,73 s, RSS maximal 586 152 Ko, swap 0. Le producteur était le binaire
référence 0.1.93 exécutant `emetteur_elf.rose` sur le RIR Rose ; c'est un
bootstrap par oracle, pas une preuve de bootstrap autonome.

Le C0 reconstruit a ensuite compilé deux sources témoins sous cgroup
`MemoryHigh=512M`, `MemoryMax=1G`, `MemorySwapMax=0`, `CPUQuota=25%` :
`afficher("C0 0198 OK")` a produit un ELF AArch64 valide mais son exécution
n'a pas affiché de texte ; le témoin minimal `>> 7` a produit un ELF AArch64 de
10 120 o qui a affiché `7`, `rc=0`, RSS maximal 3 356 Ko.

Quatre tentatives du moteur complet 0.1.98 par le C0 reconstruit ont expiré
sans sortie, stderr vide :
- CPUQuota 25%, 90 min : `rc=124`, RSS max 245 088 Ko, 1 349,59 s CPU ;
- CPUQuota 50%, 90 min : `rc=124`, RSS max 1 146 848 Ko, 2 118,27 s CPU ;
- CPUQuota 75%, 90 min : `rc=124`, RSS max 1 720 652 Ko, 2 111,88 s CPU ;
- CPUQuota 100%, 60 min : `rc=124`, RSS max 2 032 204 Ko, ELF vide.
Aucun n'a dépassé le plafond dur 2 Gio ; cette voie est trop lente dans ces
budgets. Le moteur 0.1.98 déjà validé (sha256 `080893f4…`) est réutilisé
pour continuer Windows sans refaire ce moteur.

La précompilation séquentielle des quatre petits ELF par le C0 reconstruit
est **validée** : `rc=0`, 2 min 22 s, RSS maximal 226 048 Ko, MemoryMax 2G,
CPUQuota 25%. Fichiers dans `w98-win/` :

| ELF | octets | md5 |
|---|---:|---|
| `emetteur_pe_x64.elf` | 263 424 | `627ab44201fd08059d871a6b62668a57` |
| `pe_stub_ressources.elf` | 123 928 | `c38a4755fab5f25c4f45fdf4fc4eb436` |
| `rose_shell_win.elf` | 104 520 | `889a6b071b30735de2bc44ab01243336` |
| `rose_tray_win.elf` | 112 400 | `0c8a0543d5bc502405da8c0eeb26387c` |

Les hashes diffèrent de l’ancien C0_new : pas de parité byte-à-byte revendiquée.
Deux essais RIR ont échoué sous cgroup 1 Gio :
- MemoryHigh=768M, CPUQuota=50%, timeout 60 min : `rc=124`, RIR vide, stderr
  vide, RSS max 893 660 Ko, CPU 1 266,70 s ; pas d’OOM rapporté.
- MemoryHigh=950M, CPUQuota=75%, timeout 75 min : SIGTERM `rc=143` après
  28:59, RIR vide. `systemd` a confirmé `Result=oom-kill`; le kernel a tué
  `moteur.elf` à RSS anonyme 1 045 760 Ko dans ce cgroup. Le quota dur 1 Gio
  était insuffisant pour le RIR complet.

Troisième essai RIR sous MemoryHigh=1536M, MemoryMax=2G, CPUQuota=50%,
timeout 90 min : `rc=124`, RIR 0 o, stderr 0 o, RSS max 1 794 620 Ko,
1 269,27 s CPU, 23 % CPU réel. Aucun OOM ; la lenteur reste le facteur limitant.

Voie RIR hôte testée dans l’état courant, sans l’adopter par avance : le binaire
de référence 0.1.93 a produit un RIR complet du moteur en **0,07 s**, 36 896 Ko
RSS, 1 579 903 o, sha256 `9707c94d43fe200750585388e5387e2282c378e447d571f205202e1ce4fea99c`.
Émission PE C0 depuis le RIR hôte (`emetteur_pe_x64.elf`) : **échec confirmé**
après 80 min, `rc=124`, sortie 0 o, RSS max 1 669 248 Ko, 672,84 s CPU, 14 %
CPU réel. Aucun `MZ` : la voie RIR hôte est rejetée dans cet état, comme dans
les mesures historiques.

Quatrième et dernier essai RIR par l’ELF 0.1.98 : un cœur entier,
MemoryHigh=1800M, MemoryMax=2G, swap interdit, nice=5, timeout 60 min →
`rc=124`, RIR 0 o, stderr 0 o, RSS max 2 090 316 Ko, 1 262,18 s CPU,
35 % CPU réel. Aucun des quatre budgets testés ne produit de RIR complet.

**Blocage précis** : la génération du RIR complet du moteur par le moteur
auto-hébergé 0.1.98 ne termine dans aucun budget sûr testé. Quatre essais
bornés (1 Gio / 50 %, 1 Gio / 75 % → OOM cgroup, 2 Gio / 50 %, 2 Gio / 100 %)
ont rendu rc=124 ou rc=143 avec une sortie vide ; le RIR hôte est disponible
en 0,07 s mais l’émetteur PE C0 échoue à en produire un PE valide (timeout
80 min, 0 octet). Le chemin Windows 0.1.98 reste donc bloqué sur cette étape.
Les artefacts Linux arm64, WASM, APK, VSIX et skill 0.1.98 sont déjà validés.
La release ne doit pas être publiée avec des artefacts Windows périmés.
