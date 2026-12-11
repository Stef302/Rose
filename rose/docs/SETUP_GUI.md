# Setup GUI Windows (`Rose-win-Setup.exe`) : cause racine de l'échec `RegisterClassExW`

État au 11/12/2026. Aucun commit : le correctif est le diff
`/tmp/opencode/setup_gui/setup_gui_alignement.diff`, à appliquer à
`compilateur/pe_stub_ressources.rose`.

## Symptôme mesuré

Sur le runner Windows réel (`verify-windows.yml`, runs du 11/12) :
`Rose-win-Setup.exe` démarre sans planter, puis rend le **code de sortie 1**.
Le seul `ExitProcess(1)` du PE suit `RegisterClassExW` : l'ATOM rendu est donc
**0** (échec d'enregistrement de la classe), alors que la structure
`WNDCLASSEXW` est remplie avec des valeurs qui semblent toutes valides
(cbSize=80, lpfnWndProc=0x140001000, hInstance non nul, lpszClassName valide).

## Cause racine : pointeurs `.data` NON ALIGNÉS

L'émetteur écrit `.data` séquentiellement (`dzero`, `dstrw`) sans aucun
bourrage. Après le bloc d'imports (taille impaire), **tous** les objets de
`.data` tombaient à des offsets IMPAIRS. Mesuré sur le PE publié
(`docs/telechargements/Rose-win-Setup.exe`, RVA .data = 0x2000) :

| objet | offset .data | alignement |
|---|---:|---|
| `$wc` (WNDCLASSEXW, 80 o) | 0x4e3 | mod 4 = **3** |
| `$cls` (L"RoseSetup") | 0x533 | mod 2 = **1** |
| `$titre` (L"Rose Setup") | 0x547 | mod 2 = **1** |
| `$msg` (MSG, 48 o) | 0x75d | mod 8 = 5 |
| `$ps` (PAINTSTRUCT) | 0x78d | mod 8 = 5 |
| `$hinst`, `$hicon`, ... | 0x7e5, 0x7ed | mod 8 = 5 |

Or Windows applique un contrôle d'alignement logiciel quand le noyau sonde
les pointeurs utilisateur : `ProbeForRead(Address, Length, Alignment)`
**lève `STATUS_DATATYPE_MISALIGNMENT` (0x80000002)** si l'adresse n'est pas
alignée (documentation Microsoft `nf-wdm-probeforread`). `NtUserRegisterClassExWOW`
sonde :

- `WNDCLASSEXW*` avec un alignement de `sizeof(ULONG)` = **4** ;
- la chaîne `lpszClassName` avec un alignement de `sizeof(WCHAR)` = **2**
  (c'est aussi vrai pour `MSG`, `PAINTSTRUCT`, `RECT`).

L'exception est captée par le SEH de `user32!RegisterClassExW`, qui rend alors
**0** avec un code d'erreur NTSTATUS. Sur x86-64 le matériel tolère le
non-aligné en mode utilisateur, mais le sondage noyau est un test logiciel
explicite : c'est la différence Windows / Wine. Wine (win32u en espace
utilisateur) recopie sans exiger d'alignement, donc il réussit.

## Correctif (diff prêt)

```diff
+# Aligne le flux .data sur $a octets : Windows (win32k) PROBE les pointeurs
+# utilisateur avec une exigence d'alignement (STATUS_DATATYPE_MISALIGNMENT) --
+# WNDCLASSEXW sur 4, chaînes WCHAR sur 2 -- alors que x86 tolère le non-aligné
+# en user mode. Sans cet alignement, $wc et $cls tombaient à des offsets
+# IMPAIRS et RegisterClassExW rendait 0 sur Windows (Wine ne vérifie pas).
+fn dalign($a: entier) -> entier {
+  tant_que (dpos() % $a != 0) { db(0) }
+  retour dpos()
+}
 fn dzero($n: entier) -> entier {
+  dalign(8)
   $off = dpos()
 ...
 fn dstrw($s: chaine) -> entier {
+  dalign(2)
   $off = dpos()
```

`dzero` sert aux structures et tampons (8 o suffit pour WNDCLASSEXW, MSG,
PAINTSTRUCT, RECT, HANDLE), `dstrw` aux chaînes UTF-16 (2 o). Les tailles
allouées sont toutes multiples de 8, donc l'alignement se propage.

Après correctif, les mêmes offsets mesurés sur le PE régénéré :

| objet | offset .data | alignement |
|---|---:|---|
| `$wc` | 0x4e8 | mod 8 = **0** |
| `$cls` | 0x538 | mod 2 = **0** |
| `$titre` | 0x54c | mod 2 = **0** |
| `$msg` | 0x840 | mod 8 = **0** |
| `$ps` | 0x798 | mod 8 = **0** |

Toutes les cibles `lea` vers `.data` du PE corrigé sont `mod 2 = 0`, et tous
les objets 8 o sont `mod 8 = 0`.

## Preuve d'exécution (banc Wine amd64 sous box64)

Wine ne reproduit pas l'échec Windows (il accepte le non-aligné), mais il
prouve que le Setup corrigé ne s'arrête plus au bloc d'échec et va jusqu'à la
boucle de messages. Banc : `.preuve_exec_win/wine-amd64` +
`.preuve_exec_win/wineprefix`, exécuté par `box64` (qemu-x86_64 segfaute dans
urlmon). Les URL du banc sont remplacées par `http://127.0.0.1:1/x` pour
échouer vite (seule différence avec le PE livré, aucune modification du
correctif) :

```sh
W=.../.preuve_exec_win
export WINEPREFIX=$W/wineprefix LD_LIBRARY_PATH=$W/wine-amd64/usr/lib/x86_64-linux-gnu:$W/wine-amd64/lib/x86_64-linux-gnu
WINEDEBUG=+class,+win,+msg box64 $W/wine-amd64/usr/lib/wine/wine64 ./fix_loop.exe
```

Extraits du journal (`/tmp/opencode/setup_gui/run_loop/box_trace2.log`) :

```
trace:class:NtUserRegisterClassExWOW name=L"RoseSetup"->L"RoseSetup" atom=c01f
      wndproc=0x140001000 hinst=0x140000000 ...
trace:win:WIN_CreateWindowEx L"Rose Setup" L"RoseSetup" ex=00000000 style=00cf0000
      100,100 640x480 ... inst=0000000140000000
trace:msg:peek_message got type 6 msg 12 (WM_QUIT) hwnd (nil) wp 0 lp 0
```

Code de sortie du processus : **0** (`ExitProcess(0)` du bloc de sortie de la
boucle, atteint après `PostQuitMessage(0)`).

Honnêteté : le PE **non corrigé** sort aussi avec 0 sur ce banc (`run_orig`) ;
Wine ne discrimine donc pas. La preuve spécifique à Windows est la mesure
d'alignement ci-dessus (le défaut est certain sur Windows, le banc prouve
seulement que le chemin complet est sain).

## Défauts voisins (NON corrigés ici, hors périmètre)

`compilateur/rose_shell_win.rose` et `compilateur/rose_tray_win.rose`
contiennent leur propre copie de `dzero`/`dstrw` (même non-alignement) et leur
`RegisterClassExW` est suivi de `cjz` au lieu de `cjnz` (ligne 775) : sur
succès, l'ATOM non nul tombe dans le bloc `ExitProcess(1)`. À traiter
pareillement.
