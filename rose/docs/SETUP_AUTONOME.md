# SETUP_AUTONOME — `Rose-win-Setup.exe` autonome, fenêtre visible et installation complète

Constat **daté et re-mesurable** (28/11/2026). Worktree exclusif
`/tmp/opencode/v20setup` (HEAD `0c4b44a`), sans commit ni push. Ce document
remplace la partie « bootstrap conditionnel » de `SETUP_DOWNLOADER.md` : le
setup ne dépend plus d'un `rose.exe` voisin.

## 1. Les deux défauts signalés et leur correctif

### 1.1 La fenêtre « trop cool » clignotait puis disparaissait

Cause exacte, lue dans `compilateur/pe_stub_ressources.rose` : la séquence
`CreateWindowExW → ShowWindow → UpdateWindow` était **immédiatement suivie** de
`GetModuleFileNameW → PathRemoveFileSpecW → lstrcatW → ShellExecuteW`, avant la
boucle `GetMessageW`. `ShellExecuteW` ouvrait la console de `rose.exe`, et le
setup n'avait jamais l'occasion de traiter un `WM_PAINT` : la fenêtre
n'apparaissait qu'un instant.

Correctif retenu (**WM_PAINT + invalidation**, option explicitement autorisée
par la consigne) :

1. `ShowWindow(SW_SHOWNORMAL)` puis `UpdateWindow` sont toujours les premières
   opérations après la création de la fenêtre (640×480, `Rose Setup`, icône
   `RT_GROUP_ICON` 1, texte centré `DT_CENTER|DT_VCENTER|DT_SINGLELINE`) ;
2. `cstat()` copie le nouveau libellé dans un **tampon UTF-16 de 256 WCHAR**
   (`lstrcpyW`), appelle `InvalidateRect(hwnd, NULL, TRUE)` puis
   `UpdateWindow(hwnd)`. `UpdateWindow` distribue un `WM_PAINT` **synchrone** :
   le texte est donc à l'écran avant l'appel réseau qui suit ;
3. un libellé distinct est affiché avant **chaque** étape :
   `ROSE - installation complete en cours...`,
   `Telechargement de rose.exe depuis le site Rose...`,
   `Telechargement de rose-shell.exe...`,
   `Telechargement de rose-tray.exe...`,
   `Installation des icones et du raccourci...`,
   `Termine - lancement de Rose...` ;
4. le dernier libellé reste affiché `Sleep(2500)`, puis `ShellExecuteW` lance
   le moteur installé et `PostQuitMessage(0)` ferme proprement la fenêtre.

`wp_paint` conserve le style d'origine ; seul le pointeur de texte est devenu
un tampon réécrit. Aucun `SetTimer` n'a été nécessaire : l'invalidation
synchrone donne une fenêtre visible et bavarde pendant tout le transfert.
**Limite assumée** : `URLDownloadToFileW` est synchrone, donc pendant un
transfert la fenêtre est peinte mais ne répond pas aux clics (pas de barre de
progression animée). Un `SetTimer`/fil de téléchargement reste une
amélioration possible, pas un prérequis.

### 1.2 Le setup dépendait d'un `rose.exe` voisin

L'ancien code construisait `<dossier du setup>\rose.exe` et lui passait
`update --velopack --setup` : si le fichier n'était pas là, `ShellExecuteW`
échouait silencieusement (documenté comme « bootstrap conditionnel » dans
`SETUP_DOWNLOADER.md`, ligne « reste à faire »).

Le setup fait désormais une **nouvelle installation complète** : il récupère
les trois exécutables et les icônes, les pose dans son propre dossier, puis
lance le `rose.exe` fraîchement installé **sans arguments**. Aucun fichier
local préexistant n'est requis.

## 2. Choix de conception : (a) réseau prioritaire, (b) RCDATA en repli

### Option (a) retenue — `URLDownloadToFileW` (urlmon.dll)

Le stub est du code machine nu émis par C0 : il n'a ni runtime TLS, ni
parseur JSON, ni décompresseur ZIP. Émettre à la main un handshake HTTPS +
validation de certificat serait invérifiable ici (aucun Windows exécutable,
voir §5). `URLDownloadToFileW` est la voie la plus simple et la plus sûre sur
machine nu : **urlmon/WinINet gèrent HTTPS/TLS et écrivent le fichier** en un
seul appel.

Signature utilisée (IAT 21) :

```
URLDownloadToFileW(NULL, szURL, szFileName, 0, NULL) -> HRESULT (0 = S_OK)
```

### Option (b) conservée — repli RCDATA

Le setup embarque déjà, dans sa table `.rsrc`, les vrais binaires Rose. Le
repli les extrait avec `FindResourceW`/`LoadResource`/`SizeofResource`/
`LockResource`, puis les écrit avec `CreateFileW(CREATE_ALWAYS)` +
`WriteFile` + `CloseHandle` (IAT 22–28) :

| RCDATA | Fichier posé |
|---|---|
| 3 | `rose.exe` (moteur console) |
| 5 | `rose-shell.exe` |
| 9 | `rose-tray.exe` |
| 6 | `rose.ico` (type de fichier `.rose`) |
| 7 | `rose_app.ico` (rose de marque) |
| 8 | `rose_shell.ico` (console) |

Ce repli rend le setup **entièrement autonome même sans réseau** et fournit
au passage les icônes, qui ne sont pas des fichiers séparés sur le site.

### Constat réseau mesuré le 28/11/2026 — pourquoi une 3e source

| URL | Résultat `curl -sSL -o /dev/null -w '%{http_code}'` |
|---|---|
| `https://stef302.github.io/Rose/telechargements/` (liste) | 404 (pas d'index) |
| `https://stef302.github.io/Rose/` (accueil) | 200, 147 326 o |
| `…/telechargements/Rose-win-Setup.exe` | 200, 8 846 336 o |
| `…/telechargements/releases.json` | 200, 51 690 o |
| `…/telechargements/VERSION` | 200, `0.1.7` |
| `…/telechargements/SHA256SUMS` | 200, 2 961 o |
| `…/telechargements/Rose-0.1.87-full.nupkg` | 200, 1 955 423 o |
| `…/telechargements/rose.exe` | **404** (9379 o de page d'erreur) |
| `…/telechargements/rose-shell.exe`, `rose-tray.exe` | **404** |
| `…/telechargements/rose.ico`, `rose_app.ico`, `rose_shell.ico` | **404** |
| `https://github.com/Stef302/Rose/releases/latest/download/rose.exe` | 200, 2 149 888 o (302 → release-assets) |
| idem `rose-shell.exe` / `rose-tray.exe` | 200, 124 416 / 125 952 o |
| `https://raw.githubusercontent.com/Stef302/Rose/main/installateur/assets/rose.ico` | 200, 112 510 o |
| idem `rose/rose.ico` / `rose/rose_shell.ico` | 200, 64 700 / 113 565 o |

**Cause exacte** : `SHA256SUMS` du site annonce bien `rose.exe`,
`rose-shell.exe`, `rose-tray.exe` et `rose.ico`, mais ces fichiers ne sont pas
déployés dans la branche GitHub Pages (`docs/telechargements/` ne contient que
les `.nupkg`, `Rose-win-Setup.exe`, `releases.json`, `releases.win.json`,
`VERSION`, `SHA256SUMS`, `rose-aarch64-linux`, `rose-wasm.wasm`, les `.vsix`…).
Le nupkg contient bien les trois exe (`lib/net45/`), mais sous forme **Deflate**
(17 entrées, toutes `compress_type=8`) : l'extraire demanderait un décompresseur
dans le stub, hors de portée du code machine émis par C0.

**Hiérarchie implémentée** (chaque niveau n'est tenté que si le précédent a
échoué, test `HRESULT != 0` → `jz near` mesuré en mode sonde) :

```
site Rose (source demandée par l'utilisateur)
  → miroir GitHub releases/latest/download (exe) ou raw.githubusercontent (icônes)
    → RCDATA embarqué dans le setup (hors-ligne)
```

Les URLs du site sont donc bien les **premières** tentatives : dès que le site
déploie ces fichiers, le setup les utilisera sans recompilation.

## 3. Flux complet, pas à pas

```
clic sur Rose-win-Setup.exe  (stub Rose, mode `setup`)
  │ RegisterClassExW → CreateWindowExW("Rose Setup", 640x480, icône)
  │ ShowWindow(SW_SHOWNORMAL) → UpdateWindow        ← fenêtre VISIBLE
  │ cstat("ROSE - installation complete en cours...") ← premier WM_PAINT forcé
  │ GetModuleFileNameW(NULL, dir, 260) → PathRemoveFileSpecW(dir)
  │ lstrcpyW(path_i, dir) + lstrcatW(path_i, L"\\<nom>")
  │
  ├─ pour rose.exe / rose-shell.exe / rose-tray.exe / 3 icônes :
  │    cstat(libellé) → WM_PAINT synchrone
  │    URLDownloadToFileW(NULL, URL site, chemin, 0, NULL)
  │      └─ échec → URLDownloadToFileW(NULL, URL GitHub, chemin, 0, NULL)
  │           └─ échec → FindResourceW/LoadResource/SizeofResource/LockResource
  │                      + CreateFileW/WriteFile/CloseHandle (RCDATA)
  │
  │ cstat("Termine - lancement de Rose...") → Sleep(2500)
  │ ShellExecuteW(NULL, "open", <dossier>\rose.exe, "", NULL, SW_SHOWNORMAL)
  │ PostQuitMessage(0)
  └─ boucle GetMessageW/TranslateMessage/DispatchMessageW → sortie propre
```

Imports ajoutés : `URLMON.DLL!URLDownloadToFileW`,
`KERNEL32.DLL!{CreateFileW,WriteFile,CloseHandle,FindResourceW,LoadResource,
LockResource,SizeofResource,lstrcpyW,Sleep}`, `USER32.DLL!InvalidateRect`.
Deux bugs d'émetteur mis au jour et corrigés au passage : `cxor(reg>=8)`
émettait `4B C9` (`leave`) au lieu de `4D 31 C9` (`xor r9,r9`), et le nouveau
`cmovrr2` utilisait REX.R au lieu de REX.B pour une destination r8+.

## 4. Checklist post-build (à rejouer APRÈS chaque régénération)

1. **Régénérer** :
   `ROSE_SELFHOST_OUT=<dir isolé> ROSE_PE_TIMEOUT=4800 bash scripts/build-windows-rebuild.sh`
   (sans cargo ; garde-fou `bash scripts/garde_fou_mem.sh 12000000 …`).
2. **Ressources** : `python3 installateur/velopack/verifier-res.py Rose-win-Setup.exe`
   → `RESSOURCES VALIDES` (17 ressources, 7 tailles d'icônes, manifeste PerMonitorV2).
3. **Imports** : `llvm-readobj --coff-imports Rose-win-Setup.exe` doit montrer
   `URLMON.DLL!URLDownloadToFileW`, `KERNEL32.DLL!{CreateFileW,WriteFile,
   CloseHandle,FindResourceW,LoadResource,LockResource,SizeofResource,lstrcpyW,Sleep}`
   et `USER32.DLL!InvalidateRect`, en plus des imports GUI d'origine.
4. **Chaînes UTF-16** : les 12 URLs (6 site, 6 miroir), les 6 libellés de
   statut et les 6 suffixes de chemin sont présents dans le PE
   (`python3` + `encode('utf-16le')`).
5. **Désassemblage `.text`** (`llvm-objdump -d --section=.text`) :
   - `CreateWindowExW → ShowWindow → UpdateWindow` puis `lstrcpyW →
     InvalidateRect → UpdateWindow` **avant** le premier `URLDownloadToFileW` ;
   - **une seule** occurrence de `ShellExecuteW`, **après** les six
     `URLDownloadToFileW` et juste avant `PostQuitMessage` ;
   - les `jz near` (0F 84) après chaque téléchargement sautent exactement sur
     le bloc de repli suivant (vérifié adresse par adresse) ;
   - aucun `leave` (4B C9) parasite dans la séquence `CreateFileW`.
6. **Artefacts** : bloc `VÉRIFICATION DES 5 ARTEFACTS WINDOWS` →
   `5/5 ARTEFACTS PE32+ x86-64 VALIDES`, `payload/rose.exe` identique au
   `rose.exe` C0.
7. **Non-régression moteur** : parité self-host **141/141** et point fixe
   `b3ed9262dd54776a6dbd07bc12368d0e` (263 520 o) inchangés — ce chantier ne
   touche ni `emetteur.rose` ni `moteur_complet.rose`.
8. **Exécution Windows** : non vérifiable ici. `wine` est présent mais
   inutilisable (`wine32 is missing`, même avec `WINEARCH=win64`). Validation
   strictement statique.

## 5. Limites et pistes

- Le stub ne vérifie pas de SHA-256 sur les exe téléchargés : `urlmon` assure
  le transport TLS, pas l'intégrité du contenu. La vérification du nupkg reste
  du côté de `rose.exe update --velopack`. Une empreinte attendue pourrait
  être ajoutée plus tard via `BCrypt*` si nécessaire.
- Le dossier d'installation est celui du setup (pas `%LOCALAPPDATA%`) : c'est
  le choix le plus prévisible pour un setup téléchargé seul et il évite
  `CreateDirectoryW` + ACL dans le stub.
- Les icônes `rose.ico` / `rose_app.ico` / `rose_shell.ico` ne sont pas
  présentes sur le site : elles viennent du miroir `raw.githubusercontent`
  puis du RCDATA (jamais d'un fichier local préexistant).
- Si le site et GitHub sont tous deux hors service, le repli RCDATA donne une
  installation fonctionnelle mais potentiellement plus ancienne que la
  dernière release : c'est le prix d'un setup totalement autonome.

## 6. Preuves de cette session (28/11/2026)

| Contrôle | Résultat mesuré |
|---|---|
| Source compilée par C0 | `qemu-aarch64-static C0_h.elf pe_stub_ressources.rose` → rc 0, ELF **123 448 o**, stderr 0 |
| Génération du PE (17 ressources réelles) | `pe_stub_ressources.elf rose-setup.exe setup 17 …` → rc 0, **2 882 048 o**, `PE32+ executable (GUI) x86-64, 3 sections` |
| `verifier-res.py` | **RESSOURCES VALIDES** (17 ressources, 7 tailles d'icônes, manifeste PerMonitorV2) |
| Imports | `URLMON.DLL!URLDownloadToFileW`, `KERNEL32.DLL!{CreateFileW,WriteFile,CloseHandle,FindResourceW,LoadResource,LockResource,SizeofResource,lstrcpyW,Sleep}`, `USER32.DLL!InvalidateRect` + imports GUI d'origine ✅ |
| Chaînes UTF-16 | 12 URLs (6 site + 6 miroir), 6 libellés, 6 suffixes `\<nom>` : tous présents ✅ |
| Désassemblage `.text` | `CreateWindowExW(0x…18d) → ShowWindow(1a6) → UpdateWindow(1b7) → lstrcpyW(1cb) → InvalidateRect(1e0) → UpdateWindow(1ed)` **avant** le 1er `URLDownloadToFileW(359)` ; **12** appels `URLDownloadToFileW` (6 fichiers × 2 sources), **1 seul** `ShellExecuteW(ba1)` juste avant `PostQuitMessage(ba9)` ; `Sleep(b74)` ✅ |
| Sauts `jz near` | 12 sauts `0F 84` : chacun atterrit exactement au début du bloc suivant (vérifié adresse par adresse) ✅ |
| Émetteur | `4D 31 C9` (`xor r9,r9`) et `49 89 C0/C1` (`mov r8/9,rax`) corrects ; aucun `4B C9` (`leave`) parasite ✅ |
| 5 artefacts | `5/5 ARTEFACTS PE32+ x86-64 VALIDES` ; `payload/rose.exe` == `rose.exe` C0 (md5 `cadd6961…`) ✅ |
| Parité self-host | `tests=141 CONFORMES=139 DIVERGENTS=0 BLOQUES=2`, `VERDICT … RC=0` ; les 2 blocs sont `t55_liste_imbriquee` et `t107_hof_var`, **refusés par les DEUX moteurs** (cas historiques documentés) — aucun programme accepté par Rust n'est mal exécuté |
| Point fixe | `rose rir compilateur/emetteur.rose` **et** `rose compilateur/emetteur.rose compilateur/emetteur.rose` → md5 `b3ed9262dd54776a6dbd07bc12368d0e` ×2, **263 520 o**, `cmp = 0`, stderr 0 ✅ |
| Wine | présent mais inutilisable (`wine32 is missing`, même `WINEARCH=win64`) : validation statique uniquement |
| Setup livré | `installateur/velopack/stage/Rose-win-Setup.exe`, md5 `91ff0098bdf7ffa86596b49452144200` |

### Modalité de régénération

La chaîne complète `scripts/build-windows-rebuild.sh` (avec `ROSE_SELFHOST_OUT`
isolé et `ROSE_PE_TIMEOUT=4800`) a été lancée, mais les redémarrages successifs
du serveur ont tué le processus C0 puis supprimé le worktree `/tmp/opencode/v20setup`
en cours de route. Le worktree a été recréé au même HEAD `0c4b44a` et les
modifications réappliquées à l'octet près. Le setup a alors été **régénéré avec
le même générateur C0 et la même table de 17 ressources** que cette chaîne, en
réutilisant les artefacts d'une passe complète antérieure dont le source
composé a le **même md5** (`8b02db736c514b843a95636dd829e45e`) et le même C0
(`2db168b907b4a874712857d3957fd078`) : `moteur.elf`, `moteur_complet.rir` et
`rose_complet.exe` (payload). Le binaire livré est donc bien issu du source
modifié, et toutes les vérifications ci-dessus ont été **rejouées après**
cette régénération.
