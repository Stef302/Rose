# Setup GUI Windows (`Rose-win-Setup.exe`) : cause racine de l'échec `RegisterClassExW`

État au 11/12/2026. Aucun commit : le correctif complet est le diff
`/tmp/opencode/setup_gui/setup_gui_final.diff`, à appliquer à
`compilateur/pe_stub_ressources.rose` (la partie « alignement .data » ciaprès
est déjà appliquée dans l'arbre ; le diff final ne contient que la deuxième
vague, § « Fenêtre sans taille, sans titre, sans contenu »).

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

---

# Fenêtre sans taille, sans titre, sans contenu (suite du 11/12)

Après l'alignement `.data`, le Setup démarre et la classe s'enregistre, mais la
capture du runner montre une petite fenêtre blanche sans barre de titre, vide.
Trois défauts supplémentaires du code émis ont été mesurés, plus un fond
manquant.

## 1. Arguments de pile 64 bits écrits à moitié (`cmovstk32`)

`cmovstk32` émet `mov dword ptr [rsp+off], imm32` : la moitié haute de chaque
emplacement de pile 64 bits garde la valeur précédente de la pile. Mesuré au
relais Wine avant correctif :

```
Call user32.CreateWindowExW(00000000,140002538 L"RoseSetup",14000254c L"Rose Setup",
     00cf0000,00000064,00000064,6fff00000280,000001e0,6fff00000000,00000000,
     140000000,00000000)
```

`hWndParent` reçoit `0x6fff00000000` (poubelle) : c'est un pointeur 64 bits.
`hMenu` et `lpParam` sont dans le même cas. Wine tolère un parent invalide,
Windows non. Correctif : `cmovstk64($off,$v)` / `cmovstkz($off)` =
`mov qword ptr [rsp+off], imm32` (sign-extended), utilisés pour x, y,
largeur, hauteur, parent, menu et lpParam. Après correctif :

```
Call user32.CreateWindowExW(00000000,L"RoseSetup",L"Rose Setup",00cf0000,
     00000064,00000064,00000280,000001e0,00000000,00000000,140000000,00000000)
```

## 2. `cmovld` / `cmovst` : déplacement RIP-relatif faux de 3 octets

Ces deux fonctions font `c8(...) x3` puis
`c32((8192+$off) - (4096 + clen() + 7))`. Au moment du `c32`, `clen()` a déjà
avancé de 3 octets : la base vaut `s+10` au lieu de `s+7`, donc l'adresse
effective est `$off - 3`. Le store et le load sont décalés pareil, donc « ils
se comprennent », mais ils **écrasent les 3 derniers octets du slot voisin** et
en relisent 3 du voisin. Mesuré : `$wh` (hwnd) était suivi dans `.data` par
`$hdc` ; `BeginPaint` écrit le HDC dans `$hdc`, ce qui écrasait les 3 octets
bas de `$wh` ; la relecture de `$wh` rendait 0 :

```
avant : GetClientRect(00000000, ...)  retval=0
après : GetClientRect(0001006c, ...)
```

Correctif : mémoriser `$at = 4096 + clen()` **avant** d'émettre les octets
d'opcode, comme le fait déjà `clea`.

## 3. `WM_PAINT` : `RCX` (hwnd) est volatil

`BeginPaint` puis `DrawTextW` écrasent RCX (registre volatil de l'ABI x64).
`GetClientRect` et `EndPaint` recevaient donc un HWND poubelle. Correctif :
un slot `$wh`, sauvegarde à l'entrée du WndProc (`cmovst($wh,1)`) et relecture
avant chaque appel qui a besoin de hwnd.

## 4. Fond jamais effacé

`hbrBackground` restait NULL : `DefWindowProc` ne gère pas WM_ERASEBKGND et
la zone client n'est jamais peinte (mesuré : noir). Correctif :
`hbrBackground = (HBRUSH)(COLOR_WINDOW+1)` = 6 (blanc système).

## Preuve (Xvfb :98 + Wine amd64 sous box64)

`xwininfo` : `"Rose Setup": 632x453+104+123` (la zone client ; 640x480 demandé
englobe le cadre). Capture de la zone client :

| version | contenu mesuré de la zone client |
|---|---|
| avant | entièrement noir : 0 pixel non noir |
| après | fond blanc 255,255,255 + texte ClearType centré, bbox (224,221)-(404,230) |

Relais Wine après correctif : `DrawTextW(..., L"ROSE - installation complete
en cours...", ..., 0x25)` ; le Setup va jusqu'à `WM_QUIT` et sort **0**.

## Honnêteté sur la capture du runner

Le workflow capture l'écran **8 s après** le lancement, alors que le Setup
(log « Setup terminé, code : 0 ») a déjà quitté : ses fenêtres sont détruites
au moment de la capture. La « petite fenêtre blanche » de la capture n'est donc
pas forcément celle du Setup (le grand terminal sombre au premier plan est le
console du runner). Pour une preuve visuelle sur le runner, capturer vers 2 s
(ou garder la fenêtre ouverte). Le banc X réel ci-dessus, lui, montre
directement la fenêtre du Setup : titre « Rose Setup », 632x453, texte peint.
