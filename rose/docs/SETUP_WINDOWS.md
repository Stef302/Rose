# Installation Windows (`Rose-win-Setup.exe`) — diagnostic et vérification

État au 11/12/2026. Contexte : release `v0.1.98-fix6`, l'utilisateur signale
que `Rose-win-Setup.exe` ne se lance pas / n'ouvre aucune fenêtre sur une
machine Windows réelle ; sur le runner GitHub il sort vite avec le code 0
sans fenêtre ; sous Wine il plante dans une DLL Wine.

Ce document consigne des **mesures**, pas des intentions. Toutes les valeurs
de hash/taille sont datées du 11/12/2026 et changent à la prochaine
reconstruction.

## 1. Diagnostic prouvé

### 1.1 L'exe livré n'est pas un stub Velopack

`docs/telechargements/Rose-win-Setup.exe` (3 396 096 o, sha256
`6513e8648f5449af0863b61b8928ee9a3ba5963cb83488514e7c5b7fae7f0a95`) est
un PE32+ x86-64 GUI **écrit en Rose et produit par la chaîne C0** :

- `strings` : `Rose selfhost setup GUI (Win32 natif)`, `RoseSetup` ;
- imports : `USER32.DLL` (`RegisterClassExW`, `CreateWindowExW`,
  `DefWindowProcW`, `GetMessageW`, `BeginPaint`/`EndPaint`, `DrawTextW`,
  `GetClientRect`, `InvalidateRect`, …), `KERNEL32.DLL`,
  `SHLWAPI.DLL` (`PathRemoveFileSpecW`), `SHELL32.DLL` (`ShellExecuteW`),
  `URLMON.DLL` (`URLDownloadToFileW`) ;
- **aucune** chaîne `Velopack`, `nupkg`, `releases.win.json`, `Update.exe`,
  `sq.version` ; aucun code ZIP/JSON ; pas de CLR.

Il ne lit donc **ni le nupkg ni le manifeste** : les hypothèses « nupkg mal
formé » et « schéma de releases.win.json » ne peuvent pas être la cause de
l'échec de CET exe (elles restent pertinentes pour `rose update`/Velopack,
voir §4).

### 1.2 Cause racine de « aucune fenêtre » : `.data` non aligné → `RegisterClassExW` échoue

Mesuré dans le PE livré (`.data` à RVA `0x2000`) :

| objet | RVA | alignement exigé | résultat |
|---|---:|---|---|
| `WNDCLASSEXW` (`$wc`, 80 o) | `0x24e3` | 4 | **mod 4 = 3** |
| `L"RoseSetup"` (`$cls`) | `0x2533` | 2 | **mod 2 = 1** |
| `L"Rose Setup"` (`$titre`) | `0x2547` | 2 | **mod 2 = 1** |
| `MSG` (`$msg`) | `0x275d` | 8 | **mod 8 = 5** |
| `PAINTSTRUCT` (`$ps`) | `0x278d` | 8 | **mod 8 = 5** |

Windows sonde les pointeurs utilisateur avec une exigence d'alignement
(`ProbeForRead` : `WNDCLASSEXW` sur 4, chaînes UTF-16 et `MSG`/`PAINTSTRUCT`
sur 2/8) et lève `STATUS_DATATYPE_MISALIGNMENT` sinon ; le SEH de
`user32!RegisterClassExW` rend alors 0. Or le code testé fait exactement :

```
140001119: call RegisterClassExW
14000111f: test eax,eax
140001121: jne  0x14000112f     ; OK -> créer la fenêtre
140001123: mov  ecx,1
140001128: call ExitProcess     ; échec -> sortie immédiate, AUCUNE fenêtre
```

C'est le seul `ExitProcess(1)` du PE : le processus meurt **sans fenêtre**,
ce qui correspond exactement au symptôme. Wine, lui, ne pratique pas ce
contrôle (win32u en espace utilisateur) : sous Wine la classe s'enregistre,
donc Wine ne discrimine pas ce défaut. La mesure d'alignement ci-dessus,
elle, est certaine.

Sur le runner, le code observé était 1 (voir `rose/docs/SETUP_GUI.md`, qui
documente aussi la correction `dalign(4/8)` dans l'émetteur). **Un code 0
affiché par le workflow signifie que l'exe testé n'était pas celui-ci** :
ce n'est pas une réussite. D'où l'étape de hash proposée au §5.

### 1.3 Mauvais variant : l'exe restauré est ANTÉRIEUR à l'interface de la capture

| | exe livré (restauré) | source actuelle reconstruite |
|---|---|---|
| titre de fenêtre | `Rose Setup` | `ROSE - Programme d'installation` |
| style / taille | `WS_OVERLAPPEDWINDOW` 640×480 à (100,100) | `WS_POPUP` 1120×780 à (40,40) |
| imports UI | aucun GDI (texte seul) | USER32+GDI32 (fond, panneaux, boutons) |
| moteur embarqué (`RCDATA 3`) | 2 663 936 o | 2 775 040 o (= `docs/telechargements/rose.exe`, 0.1.98) |
| manifeste embarqué | version `0.1.5.0` | `0.1.98.0` |

La capture utilisateur « ROSE - Programme d'installation » correspond à
l'interface dessinée par la source actuelle (`compilateur/pe_stub_ressources.rose`,
`wp_paint` GDI 1120×780) et à la maquette `rose/src/setup_gui.rs`, **pas** à
l'exe restauré. Le blob restauré à HEAD (`dd75dd0`) est d'ailleurs
octet-identique à celui de `4be5999` : c'est un ancien build auto-hébergé,
antérieur aux correctifs d'alignement et d'interface du 11/12.

### 1.4 « Le payload doit être à côté de l'exe » : non

Le payload est **embarqué dans `.rsrc`** (`RT_RCDATA 3/5/9` = rose,
rose-shell, rose-tray). Vérifié sur le PE reconstruit : `RCDATA 3` est
octet-identique (md5 `f26399f1f4833a1857dd2e656b653a2c`) à
`docs/telechargements/rose.exe`, `RCDATA 5` à `rose-shell.exe`
(`63a98aa3…`), `RCDATA 9` à `rose-tray.exe` (`f70a2c43…`). En revanche
l'exe **écrit à côté de lui-même** (dossier du Setup) : il exige un dossier
inscriptible (pas `Program Files` en lecture seule) ; c'est une vraie
contrainte, mais elle ne supprime pas la fenêtre.

## 2. Correction principale : reconstruire depuis la source corrigée

La source de l'arbre contient déjà les correctifs (alignement `dalign`,
interface 1120×780, import GDI, titre de la capture). L'exe publié est
simplement périmé. Reconstruction effectuée dans `/tmp/opencode/setup_win`
(aucun fichier du dépôt modifié) :

```sh
# 1) source -> ELF natif aarch64 (C0 0.1.98 reconstruit)
C0=/home/clausake/.local/share/opencode/rose-release-0198-build/C0-0198-rir-to-elf.elf
$C0 compilateur/pe_stub_ressources.rose > pe_stub.elf      # 7,5 s, RSS 245 Mio

# 2) actifs : PNG splash, Kare.ttf (Kare.woff2), 3 .ico, manifeste,
#    groupe d'icônes découpé de installateur/assets/rose_setup.ico
#    (voir scripts/build-sans-cargo.sh § --windows, même ordre)

# 3) table de ressources et émission
pe_stub.elf rose-setup.exe setup 20 \
  10 1 rose-installeur.png  8 2 kare.ttf  10 3 rose.exe \
  10 5 rose-shell.exe 10 6 rose.ico 10 7 rose_app.ico 10 8 rose_shell.ico \
  10 9 rose-tray.exe 24 1 rose-setup.manifest \
  3 1 icone1.bin … 3 7 icone7.bin 14 1 groupe.bin
```

Le script complet et rejouable est `/tmp/opencode/setup_win/build_setup.sh`.

Résultat mesuré : `Rose-win-Setup.exe` = **3 515 392 o**, sha256
`b9a7d6b00ac97edfe065df11e03d5c9b06673fad28113f7d118c70129c42ae93`,
md5 `cdf85741dbc86419efd8a468c660088c`.

Vérifications sur ce PE :

- `.data` à RVA `0x10000` ; `$cls` à `0x11178` (mod 2 = 0), `$titre` à
  `0x1118c` (mod 2 = 0), donc `$wc` à `0x11128` (mod 8 = 0) ;
- `WS_POPUP` (`0x80000000`), 1120×780, titre `ROSE - Programme d'installation` ;
- `.rsrc` complet : `RT_ICON` 1..7, `RT_GROUP_ICON` 1, `RT_FONT` 2,
  `RT_RCDATA` 1/3/5/6/7/8/9, `RT_MANIFEST` 1 (0.1.98.0).

### 2.1 Preuve d'exécution sous Wine (amd64 sous qemu-x86_64)

Trace `WINEDEBUG=+class,+win` :

```
NtUserRegisterClassExWOW name=L"RoseSetup"->L"RoseSetup" atom=c02a
    wndproc=0x140001000 hinst=0x140000000
WIN_CreateWindowEx L"ROSE - Programme d'installation" L"RoseSetup"
    ex=00000000 style=80000000 40,40 1120x780
NtUserBeginPaint hdc = 0xb010066 box = ((0,0)-(1120,780))
peek_message got type 6 msg 12 (WM_QUIT)
```

Capture d'écran pendant l'exécution :
`/tmp/opencode/setup_win/setup_ui_1120x780.png` (fenêtre sombre complète
1120×780, barre de titre « ROSE - Programme d'installation », panneau
latéral, étapes, carte de contenu).

Sous Wine/qemu le processus atteint le lancement de Rose puis qemu
segfault à la création du **second** processus x86-64 (`CreateProcessInternalW`
de `rose.exe`) : c'est une limite Wine+qemu (déjà `urlmon`/`CreateProcess`),
pas un défaut du Setup. La fenêtre et son dessin, eux, sont prouvés.

## 3. Correctifs de source recommandés (non appliqués au dépôt)

1. `RegisterClassExW` : tolérer `ERROR_CLASS_ALREADY_EXISTS` au lieu de
   `ExitProcess(1)` (robustesse ; sous Wine la classe peut survivre d'une
   instance à l'autre).
2. Ne pas écraser le moteur embarqué par un téléchargement non vérifié :
   ne remplacer `rose.exe` que si le téléchargement a réussi **et** que le
   fichier obtenu est un PE valide (taille/`MZ`), sinon garder `RCDATA 3`.
   Aujourd'hui `URLDownloadToFileW` écrase le fichier dès qu'il réussit,
   même si le site sert une vieille version.
3. Faire le travail hors du fil d'interface (ou pomper les messages) : les
   téléchargements et écritures bloquent la boucle de messages entre
   `CreateWindowExW` et `GetMessageW` → fenêtre figée pendant l'installation.
4. Installer dans `%LOCALAPPDATA%\Programs\Rose` plutôt qu'à côté du Setup
   (dossier inscriptible garanti), et créer réellement le raccourci annoncé
   par le texte (« Installation des icônes et du raccourci… » : aucun
   `IShellLink` n'est importé, le raccourci n'existe pas).
5. Signer l'exe : non signé + Mark-of-the-Web = SmartScreen peut bloquer
   avant tout code (aucune fenêtre, aucun code de sortie de notre exe).

## 4. Réponse aux quatre hypothèses

| # | Hypothèse | Verdict |
|---|---|---|
| 1 | nupkg mal formé (`sq.version`, `lib/net45`) | **Non pour ce Setup** (il ne lit pas le nupkg). Le paquet est un ZIP valide avec `sq.version` (nuspec `Rose` 0.1.98) et `lib/net45/{rose,rose-shell,rose-tray}.exe` ; son entrée `0.1.98` dans le manifeste est exacte (taille 567 488, SHA1 `b5b5fbd1…`, SHA256 `cc2a98d3…`). Il est plus pauvre que le 0.1.76 (pas de `payload/rose.exe`, ni `Rose-win-Setup.exe`, ni icônes, ni LICENSE) : à compléter si un vrai launcher Velopack est livré un jour. |
| 2 | schéma de `releases.win.json` | **Non pour ce Setup**. C'est un tableau plat (comme tous les manifestes Rose précédents) ; le lecteur de Rose (`rose/src/velopack.rs`) scanne les objets `PackageId` et retient la version max > installée : compatible. Le format officiel Velopack enveloppe la liste (`Assets`) : à vérifier si on passe à la CLI `vpk`. |
| 3 | mauvais variant d'exe | **Oui.** L'exe restauré est un ancien build auto-hébergé (`Rose Setup`, 640×480, sans GDI, manifeste 0.1.5.0), pas l'interface de la capture. |
| 4 | payload à côté de l'exe | **Non** : embarqué en `RCDATA` (vérifié octet-identique). Contrainte réelle : écrire dans le dossier du Setup (inscriptible) ; c'est là que sont déposés les binaires et que Rose est lancé. |

## 5. Étapes à ajouter au workflow Windows

Dans `.github/workflows/verify-windows.yml`, remplacer l'étape
« Rose-win-Setup.exe démarre et ses URL répondent » par :

1. **Télécharger et REFUSER un asset périmé** :
   ```powershell
   Invoke-WebRequest 'https://github.com/Stef302/Rose/releases/latest/download/Rose-win-Setup.exe' -OutFile Rose-win-Setup.exe
   $a = (Get-FileHash Rose-win-Setup.exe -Algorithm SHA256).Hash
   $b = (Get-FileHash docs/telechargements/Rose-win-Setup.exe -Algorithm SHA256).Hash
   if ($a -ne $b) { throw "ASSET PERIME : $a != $b" }
   ```
2. **Lancer le script de vérification** (à ajouter au dépôt, copié de
   `verifier_setup_windows.ps1`) :
   ```powershell
   .\verifier_setup_windows.ps1 -Setup .\Rose-win-Setup.exe -Reference .\docs\telechargements\Rose-win-Setup.exe
   ```
   Il vérifie, dans l'ordre :
   - hash de l'asset = celui du dépôt (sinon on teste un autre exe) ;
   - une fenêtre **visible** apparaît sous 60 s, titre contenant `ROSE`,
     `GetWindowRect` ≥ 600×400 ;
   - capture `setup_screen.png` pendant que la fenêtre est affichée ;
   - code de sortie = **0** (1 = `RegisterClassExW` en échec, `0xC0000005`/
     `0xC000001D` = plantage) ;
   - les 6 binaires (`rose.exe`, `rose-shell.exe`, `rose-tray.exe`,
     `rose.ico`, `rose_app.ico`, `rose_shell.ico`) existent après coup ;
   - `rose.exe version` rend une version 0.1.9x.
3. **Publier la capture** (artifact) même en cas d'échec (`if: always()`).
4. (Optionnel, test hors-ligne du payload embarqué) bloquer les 3 hôtes dans
   `C:\Windows\System32\drivers\etc\hosts` (le runner est administrateur),
   relancer le script, puis restaurer le fichier : prouve que
   l'installation fonctionne sans réseau grâce aux `RCDATA`.

## 6. Limites honnêtes

- La preuve « fenêtre visible » de ce document est sous Wine (Xvfb), pas sur
  Windows natif : l'alignement `.data` est mesuré dans le PE, mais la
  validation finale doit être le run du workflow sur `windows-latest`.
- Wine/qemu est instable ici (plantages dans kernelbase/urlmon/CreateProcess
  selon les runs) : un plantage Wine ne prouve rien contre l'exe, et une
  réussite Wine ne prouve pas Windows.
- L'exe reste non signé : SmartScreen peut le bloquer côté utilisateur avant
  l'ouverture de la fenêtre.

## 7. 12/12/2026 : `CreateProcess` rend `ERROR_BAD_EXE_FORMAT` — sections non contiguës

Symptôme : `CreateProcess` (donc `Start-Process`) refuse **tout** Setup émis
par `compilateur/pe_stub_ressources.rose` avec `ERROR_BAD_EXE_FORMAT`
(« %1 is not a valid Win32 application »), alors que `rose.exe` et
`rose-tray.exe` sont acceptés, et que Wine ouvre le Setup sans problème.

### 7.1 Mesure : le seul invariant qui sépare acceptés et rejetés

Comparaison champ par champ des PE (12/12/2026) :

| exe | sections | trou avant `.data` | section de taille 0 | verdict Windows |
|---|---|---:|---|---|
| `rose.exe` 0.1.98 (diag_engine) | `.text .data .pdata .rsrc` **contiguës** | non | non | **ACCEPTÉ** |
| `rose-tray.exe` | `.text .data .rsrc` **contiguës** | non | non | **ACCEPTÉ** |
| `Rose-win-Setup.exe` livré | `.data` à `0x10000`, fin alignée de `.text` = `0x5000` | **oui (0xB000)** | non | **REJETÉ** |
| Setup minimal `setup 0` | idem | **oui** | **oui (`.rsrc`)** | **REJETÉ** |
| variantes vA/vB/vC/w1..w8 | idem (jamais modifié) | **oui** | **oui** | **REJETÉ** |

Les variantes déjà testées (sous-système, entrée, SizeOfCode/SizeOfInitData,
SizeOfImage, version de lien, table d'exceptions, import directory) ne
changeaient jamais ces deux propriétés : c'est pourquoi elles étaient toutes
rejetées.

### 7.2 Règle du chargeur Windows (ntoskrnl)

`MiParseImageSectionHeaders` (ntoskrnl 10.0.10240, pseudocode Hex-Rays
public) rejette une image avec `STATUS_INVALID_IMAGE_FORMAT` (`0xC000007B`)
quand, pour une section :

- `VirtualAddress != fin alignée de la section précédente` (trou), ou
- `VirtualSize == 0 && SizeOfRawData == 0` (section nulle).

`.data` vit à `$DBASE = 0x10000` fixé pour les références RIP-relatives du
code ; `.text` finissait à `align(0x1000 + 0x3A4F) = 0x5000`. Les 0xB000
octets intermédiaires formaient un trou que Windows refuse (Wine ne vérifie
pas cette contiguïté).

### 7.3 Correctif (`compilateur/pe_stub_ressources.rose`, `emit_pe`)

1. `.text` déclare `VirtualSize = max(code_len, $DBASE - 4096)` (zone zéro
   remplie par le chargeur ; `SizeOfRawData` inchangé) ;
2. `.rsrc` vide garde `VirtualSize = 512` et 512 octets bruts à zéro (plus
   de section nulle) ; la data directory 2 vaut `0/0` quand il n'y a pas de
   ressources ;
3. `SizeOfImage = align(rsrc_rva + rsrc_raw, 4096)`.

Après correctif, le Setup a exactement les invariants des PE acceptés :
`.text(0x1000) → .data(0x10000) → .rsrc(0x14000)` contiguës, `SizeOfImage =
0x38E000` = fin alignée, aucune section nulle.

### 7.4 Preuve locale

- `setup_orig.exe` régénéré = octet-identique au `Rose-win-Setup.exe` livré
  (md5 `b4c0be1b4381fa11cb2903d504b0f3a9`) : l'environnement reproduit exactement l'exe testé.
- `setup_fix.exe` ne diffère de l'original que par **3 octets** : offset
  `0xD1` (SizeOfImage) et `0x190-0x191` (VirtualSize de `.text`). Code,
  données et ressources sont octet-identiques ; `pefile` ne signale rien et
  l'arbre de ressources/imports est identique.
- Sous Wine amd64 (qemu), `setup_fix.exe` ouvre toujours la fenêtre
  1120×780 complète : la correction ne change rien à l'exécution.

### 7.5 Variantes pour la CI Windows (une seule exécution)

| fichier | trou corrigé | `.rsrc` non vide | SizeOfImage aligné | prédiction |
|---|---|---|---|---|
| `diag_v1_gap.exe` | oui | non | oui | ? (teste la section nulle seule) |
| `diag_v2_rsrc.exe` | non | oui | oui | ? (teste le trou seul) |
| `min0_fix.exe` | oui | oui | oui | **ACCEPTÉ attendu** |
| `diag_v1_gap_full.exe` | oui | oui | non | ? (teste SizeOfImage) |
| `setup_fix.exe` | oui | oui | oui | **ACCEPTÉ attendu** |
| `diag_v4_compact.exe` | oui (`$DBASE=0x5000`) | oui | oui | **ACCEPTÉ attendu** |

Fichiers dans `/tmp/opencode/setup_pe/`, patch prêt à appliquer :
`/tmp/opencode/setup_pe/fix_sections_contigues.patch`.
