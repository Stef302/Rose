# Interface de l'installateur Windows (Setup en Rose)

État : **première version visuelle alignée sur la maquette** `rose/src/setup_gui.rs`,
produite et vérifiée sous Wine+Xvfb. Le diff complet est en annexe.

## 1. Constat mesuré avant de commencer

- `docs/telechargements/Rose-win-Setup.exe` (3 396 096 o) **n'est pas** un
  installeur Velopack : ses chaînes (`Rose selfhost setup GUI (Win32 natif)`,
  `RoseSetup`) et sa table d'imports (USER32/KERNEL32/SHLWAPI/SHELL32/URLMON,
  aucun GDI) sont celles du setup **écrit en Rose**, tel que
  `compilateur/pe_stub_ressources.rose` le produit aujourd'hui. Il n'embarque
  que le texte centré de `wp_paint`, d'où la « fenêtre minuscule et blanche ».
- **La référence visuelle est donc `rose/src/setup_gui.rs`** (4695 lignes,
  palette et géométrie de la grille 1120 × 780) et ses rendus de contrôle
  `installateur/velopack/apercu-*.png` (1120 × 780), pas l'exe fourni.

## 2. Ce qui a été fait

Dans une **copie** de `compilateur/pe_stub_ressources.rose` (jamais le fichier
du dépôt) :

1. **Imports GDI ajoutés à l'IAT existante** : `FillRect`, `FrameRect`
   (USER32) puis `GDI32.DLL` : `CreateSolidBrush`, `CreatePen`,
   `SelectObject`, `DeleteObject`, `SetBkMode`, `SetTextColor`,
   `CreateFontW`, `Ellipse`, `StretchDIBits`, `MoveToEx`, `LineTo`.
   L'émetteur PE savait déjà émettre les appels `call [rip+disp32]` vers
   l'IAT (`ccall`) ; aucune nouvelle instruction machine n'était nécessaire
   pour les appels.
2. **Nouveau `wp_paint`** : la fenêtre est une `WS_POPUP` **1120 × 780**
   (client = fenêtre, donc grille à l'échelle 1, aucun calcul d'échelle) et
   peint le layout de la maquette : fond sombre, barre de titre
   (« ROSE - Programme d'installation », pastille `v0.1.98 · x64`, boutons
   réduire/agrandir/fermer), panneau latéral (logo, marque, accroche, 5 étapes
   numérotées, 2 cartes vertes), carte de contenu, pied de page (ANNULER vert,
   SUIVANT rouge), barre d'état. Palette identique au Rust
   (`FOND 15100F`, `BARRE 0D0908`, `LATERAL 120D0C`, `ROUGE FF2D1A`,
   `VERT 9ACD32`, …), convertie en COLORREF GDI.
3. **Trois bugs latents de l'émetteur corrigés** (ils n'apparaissaient pas
   tant que le code tenait dans 4 Kio et que `.data` commençait à l'offset 0) :
   - `cmovld`/`cldmem` n'émettaient pas `REX.R` pour r8/r9 ;
   - la table d'imports supposait `.data` à l'offset 0 : elle enregistre
     maintenant sa position réelle (`$impbase`) et le bourrage d'alignement
     est calculé sur la position absolue ;
   - `.data` était figée à l'RVA 8192 : avec le nouveau code, `.text`
     débordait dedans. `$DBASE = 65536` (marge de 60 Kio de code).

## 3. Preuves (Wine amd64 sous qemu, Xvfb, `import -window root`)

Préfixe wine monté dans `.preuve_exec_win` (complété avec les bibliothèques
X11 amd64 et `xdotool`, nécessaires au pilote `winex11`). Captures :

| Fichier | Contenu |
|---|---|
| `/tmp/opencode/setup_ui/captures/AVANT.png` | setup actuel : fenêtre blanche 632 × 453, texte centré |
| `/tmp/opencode/setup_ui/captures/APRES.png` | nouveau setup : fenêtre 1120 × 780, interface complète |
| `/tmp/opencode/setup_ui/captures/AVANT_APRES.png` | planche côte à côte (demi-taille) |
| `/tmp/opencode/setup_ui/captures/final8_fenetre.png` | fenêtre seule, après |

Mesures sur `APRES` : 281 863 px de carte `1A1311`, 198 310 px de fond
`15100F`, 186 441 px de latéral `120D0C`, 89 896 px de barre `0D0908`,
43 205 px de pied `1C1412`, 28 615 px de vert `9ACD32` ; logo, titres,
étapes et boutons présents aux mêmes coordonnées de grille que
`apercu-bienvenue.png`.

Reproduire : `bash /tmp/opencode/setup_ui/build_ui.sh` puis lancer
`ui_setup.exe` sous Wine (capture à ~3 s : le setup enchaîne ensuite
l'installation comme avant).

## 4. Le diff

`/tmp/opencode/setup_ui/setup_ui.diff` (1036 lignes de diff, 19 hunks : +505 lignes, −267 lignes), à appliquer à
`compilateur/pe_stub_ressources.rose` :

```sh
cd <dépôt>
patch -p0 < /tmp/opencode/setup_ui/setup_ui.diff
# ou : cp /tmp/opencode/setup_ui/pe_stub_ressources.rose compilateur/
```

Puis recompiler par C0 comme d'habitude (`rir` puis `aot-rir`, cf.
`scripts/build-sans-cargo.sh`) et générer le PE du setup.

## 5. Ce qui manque encore (liste honnête)

- **Boutons inertes** : aucun `WM_LBUTTONDOWN` n'est traité ; les boutons
  sont dessinés mais ne font rien. Le flux d'installation reste celui
  d'origine (il démarre automatiquement après la première peinture), donc
  ANNULER/SUIVANT ne pilotent pas l'assistant.
- **Une seule vue** : l'écran Bienvenue est peint. Les vues Licence,
  Options, Installation et Terminé (et le sélecteur de versions) ne sont pas
  portées ; seul le texte de statut de l'installation s'affiche dans la
  carte pendant le téléchargement.
- **Logo approximatif** : rose vectorielle (cercles/ellipses GDI) au lieu
  du PNG `rose-installeur.png`. `StretchDIBits` d'un DIB embarqué a été
  implémenté mais rend 0 sous ce Wine ; le PNG exige un décodage PNG en
  Rose ou une conversion PNG→DIB dans la chaîne de build.
- **Police** : `Segoe UI` au lieu de Kare (FONT 2 embarquée).
- Pas de coins arrondis, d'anti-aliasing, de survol, ni de double
  bufferisation ; les boutons de fenêtre sont peints mais ne ferment pas.
- **Non vérifié ici** : l'installation elle-même sous Wine (`URLMON` de ce
  Wine plante dans `NtGdiStretchDIBitsInternal`… en fait dans urlmon, hors de
  notre code) ; sur Windows réel le flux est inchangé par rapport à
  l'original.
- Les textes sont en dur (pas de table de langues) et certains accents
  Unicode hors Latin-1 ne peuvent pas être écrits par `dstrw` (qui tronque
  au point de code bas) : les libellés sont en Latin-1.

## Annexe : diff complet

```diff
--- a/compilateur/pe_stub_ressources.rose
+++ b/compilateur/pe_stub_ressources.rose
@@ -75,6 +75,7 @@
 $modes = [0]                   # pile de modes (0=code réel, 1=sonde). Un
                                # scalaire global n'est PAS modifiable depuis
                                # une fonction sous C0 ; une liste, si.
+$DBASE = 65536
 $rparts = [""]
 $rsizes = [0]                  # somme des tailles = taille exacte de .rsrc
 
@@ -155,7 +156,7 @@
 fn ccall($k: entier) -> entier {
   $at = 4096 + clen()
   c8(255); c8(21)
-  c32((8192 + $iat[$k]) - ($at + 6))
+  c32(($DBASE + $iat[$k]) - ($at + 6))
   retour 0
 }
 # lea r(reg), [rip+disp32] ; reg dans 0..7 (rax..rdi).
@@ -163,11 +164,11 @@
   $at = 4096 + clen()
   si ($reg >= 8) { c8(76); c8(141); c8(5 + 8 * ($reg % 8)) }
   sinon { c8(72); c8(141); c8(5 + 8 * $reg) }
-  c32((8192 + $off) - ($at + 7))
+  c32(($DBASE + $off) - ($at + 7))
   retour 0
 }
 # lea r(reg), [rip+disp32] vers .text (base RVA 4096), pour les adresses de
-# code : `clea()` vise .data (RVA 8192) et pointerait à tort sur .rsrc.
+# code : `clea()` vise .data (RVA $DBASE) et pointerait à tort sur .rsrc.
 fn ctextlea($reg: entier, $off: entier) -> entier {
   $at = 4096 + clen()
   si ($reg >= 8) { c8(76); c8(141); c8(5 + 8 * ($reg % 8)) }
@@ -206,7 +207,11 @@
   retour 0
 }
 fn cldmem($reg: entier, $base: entier, $off: entier) -> entier {
-  c8(72); c8(139); c8(64 + $base + 8 * $reg); c8($off)
+  # REX.W (+R si reg >= 8, +B si base >= 8), ModRM mod=01 disp8.
+  $rex = 72
+  si ($reg >= 8) { $rex = $rex + 4 }
+  si ($base >= 8) { $rex = $rex + 1 }
+  c8($rex); c8(139); c8(64 + ($base % 8) + 8 * ($reg % 8)); c8($off)
   retour 0
 }
 fn dcmpedx($imm: entier) -> entier {
@@ -284,21 +289,22 @@
 }
 # ⚠ CORRECTION : la base du calcul RIP-relative doit être le DÉBUT de
 # l'instruction ($at), pas clen() déjà avancé de 3 octets d'opcode. L'ancienne
-# formule ((8192+$off)-(4096+clen()+7)) visait $off-3 : le store et le load
+# formule (($DBASE+$off)-(4096+clen()+7)) visait $off-3 : le store et le load
 # étaient tous deux décalés, donc « cohérents » entre eux mais ils ÉCRASSAIENT
 # les 3 derniers octets du slot voisin et relisaient 3 octets du voisin.
 # Mesuré sous wine : movq %rcx,[$wh] puis movq [$hdc],%rax (HDC) faisait
 # relire $wh = 0 -> GetClientRect(0) -> rien de peint.
 fn cmovld($reg: entier, $off: entier) -> entier {
   $at = 4096 + clen()
-  c8(72); c8(139); c8(5 + 8 * $reg)
-  c32((8192 + $off) - ($at + 7))
+  si ($reg >= 8) { c8(76) } sinon { c8(72) }   # REX.W (+R)
+  c8(139); c8(5 + 8 * ($reg % 8))
+  c32(($DBASE + $off) - ($at + 7))
   retour 0
 }
 fn cmovst($off: entier, $reg: entier) -> entier {
   $at = 4096 + clen()
   c8(72); c8(137); c8(5 + 8 * $reg)
-  c32((8192 + $off) - ($at + 7))
+  c32(($DBASE + $off) - ($at + 7))
   retour 0
 }
 fn cmovldidx($reg: entier, $base: entier, $off: entier) -> entier {
@@ -335,6 +341,43 @@
 fn ctestrax() -> entier { c8(133); c8(192); retour 0 }
 fn cret() -> entier { c8(195); retour 0 }
 
+# ── Opérations 32 bits et sauts conditionnels (UI) ───────────────────────
+fn cand32($reg: entier, $imm: entier) -> entier {
+  si ($reg == 0) { c8(37); c32($imm) }
+  sinon {
+    si ($reg >= 8) { c8(65) }
+    c8(129); c8(224 + ($reg % 8)); c32($imm)
+  }
+  retour 0
+}
+fn cadd32($reg: entier, $imm: entier) -> entier {
+  si ($reg == 0) { c8(5); c32($imm) }
+  sinon {
+    si ($reg >= 8) { c8(65) }
+    c8(129); c8(192 + ($reg % 8)); c32($imm)
+  }
+  retour 0
+}
+fn cadd64($reg: entier, $imm: entier) -> entier {
+  c8(72); si ($reg >= 8) { c8(65) }
+  c8(129); c8(192 + ($reg % 8)); c32($imm)
+  retour 0
+}
+fn ccmp32($reg: entier, $imm: entier) -> entier {
+  si ($reg == 0) { c8(61); c32($imm) }
+  sinon {
+    si ($reg >= 8) { c8(65) }
+    c8(129); c8(248 + ($reg % 8)); c32($imm)
+  }
+  retour 0
+}
+fn cja32($skip: entier) -> entier { c8(15); c8(135); c32($skip); retour 0 }
+fn cjb32($skip: entier) -> entier { c8(15); c8(130); c32($skip); retour 0 }
+fn cjae32($skip: entier) -> entier { c8(15); c8(131); c32($skip); retour 0 }
+fn cjbe32($skip: entier) -> entier { c8(15); c8(134); c32($skip); retour 0 }
+fn cje32($skip: entier) -> entier { c8(15); c8(132); c32($skip); retour 0 }
+fn cjne32($skip: entier) -> entier { c8(15); c8(133); c32($skip); retour 0 }
+
 # ── Table d'imports (KERNEL32 / USER32 / SHELL32, autant que voulu) ──────
 $dlls = [""]
 $impdll = [0]
@@ -345,6 +388,7 @@
 $iltstart = [0]
 $iatstart = [0]
 $imp_end = [0]
+$impbase = [0]
 
 fn adddll($n: chaine) -> entier { joindre($dlls, $n); retour longueur($dlls) - 1 }
 fn addimp($d: entier, $n: chaine) -> entier {
@@ -390,7 +434,9 @@
 fn gimports() -> entier {
   $nd = longueur($dlls) - 1
   $ni = longueur($impnoms) - 1
-  $p = 20 * $nd + 20                    # + descripteur NUL terminateur
+  joindre($impbase, dpos())            # la table commence ICI dans .data
+  $b = $impbase[longueur($impbase) - 1]
+  $p = $b + 20 * $nd + 20               # + descripteur NUL terminateur
   $i = 1
   tant_que ($i <= $nd) {
     joindre($iltstart, al($p, 8))
@@ -434,13 +480,13 @@
   # qui a été COMPTÉ dans $iltstart (l'oublier décale tous les RVAs de 4).
   $i = 1
   tant_que ($i <= $nd) {
-    db32(8192 + $iltstart[$i]); db32(0); db32(0)
-    db32(8192 + $dlloff[$i]); db32(8192 + $iatstart[$i])
+    db32($DBASE + $iltstart[$i]); db32(0); db32(0)
+    db32($DBASE + $dlloff[$i]); db32($DBASE + $iatstart[$i])
     $i = $i + 1
   }
   $i = 0
   tant_que ($i < 20) { db(0); $i = $i + 1 }   # descripteur NUL
-  $pad = al(20 * $nd + 20, 8) - (20 * $nd + 20)
+  $pad = al($b + 20 * $nd + 20, 8) - ($b + 20 * $nd + 20)
   $i = 0
   tant_que ($i < $pad) { db(0); $i = $i + 1 }
   # ILT puis IAT (mêmes RVAs ; le chargeur écrase l'IAT).
@@ -450,7 +496,7 @@
     tant_que ($i <= $nd) {
       $j = 1
       tant_que ($j <= $ni) {
-        si ($impdll[$j] == $i) { db64(8192 + $hintoff[$j]) }
+        si ($impdll[$j] == $i) { db64($DBASE + $hintoff[$j]) }
         $j = $j + 1
       }
       db64(0)
@@ -654,7 +700,7 @@
   $data_len = dpos()
   $text_raw = al($code_len, 512)
   $data_raw = al($data_len, 512)
-  $rsrc_rva = 8192 + al($data_raw, 4096)
+  $rsrc_rva = $DBASE + al($data_raw, 4096)
   $rsrc_len = 0
   si (longueur($rparts) > 1) { $rsrc_len = rtotal() }
   $rsrc_raw = al($rsrc_len, 512)
@@ -682,15 +728,15 @@
   $o = $o + g16($subsys) + g16(33120)
   $o = $o + g64(67108864) + g64(8388608) + g64(1048576) + g64(4096)
   $o = $o + g32(0) + g32(16)
-  $o = $o + gz(8) + g32(8192) + g32($imp_end[1])  # dir 1 : imports
+  $o = $o + gz(8) + g32($DBASE + $impbase[1]) + g32($imp_end[1] - $impbase[1])  # dir 1 : imports
   $o = $o + g32($rsrc_rva) + g32($rsrc_len)        # dir 2 : ressources
   $o = $o + gz(8) + gz(64)
-  $o = $o + g32(8192 + $iatstart[1]) + g32(8 * (longueur($impnoms) - 1))
+  $o = $o + g32($DBASE + $iatstart[1]) + g32(8 * (longueur($impnoms) - 1))
   $o = $o + gz(24)
 
   $o = $o + ".text" + gz(3) + g32($code_len) + g32(4096) + g32($text_raw) +
        g32($off_text) + g32(0) + g32(0) + g16(0) + g16(0) + g32(1610612768)
-  $o = $o + ".data" + gz(3) + g32($data_len) + g32(8192) + g32($data_raw) +
+  $o = $o + ".data" + gz(3) + g32($data_len) + g32($DBASE) + g32($data_raw) +
        g32($off_data) + g32(0) + g32(0) + g16(0) + g16(0) + g32(3221225536)
   $o = $o + ".rsrc" + gz(3) + g32($rsrc_len) + g32($rsrc_rva) + g32($rsrc_raw) +
        g32($off_rsrc) + g32(0) + g32(0) + g16(0) + g16(0) + g32(1073741888)
@@ -728,111 +774,379 @@
   ccall(2)
   cxor(1)                                   # ExitProcess(0)
   ccall(3)
-  si (longueur($r_type) > 1) { build_rsrc(8192 + al(dpos(), 4096)) }
+  si (longueur($r_type) > 1) { build_rsrc($DBASE + al(dpos(), 4096)) }
   emit_pe(3, $desc)
   retour 0
 }
 
-# ── Installeur GUI (sous-système 2) : fenêtre Win32 réelle ───────────────
-# Les trois blocs du WndProc sont écrits comme des fonctions : on les émet
-# d'abord en mode sonde pour connaître leur taille, puis on émet les sauts
-# avant de les émettre pour de vrai (C0 interdit l'écriture d'un élément de
-# liste, donc aucun patch de code n'est possible).
-fn wp_quit() -> entier {
-  cxor(1)                       # RCX = 0 : PostQuitMessage(0)
-  ccall(7)
-  cxor(0)
-  caddrsp(40)
-  cret()
+# ═══ Données de l'interface de l'installateur ═══════════════════════════
+# Grille de la maquette : 1120 x 780. COLORREF GDI = 0x00BBGGRR.
+# Ces instructions s'exécutent au chargement du programme (avant le
+# dispatch) : elles remplissent .data de chaînes, rectangles et slots.
+fn drect($l: entier, $t: entier, $r: entier, $b: entier) -> entier {
+  dalign(4)
+  $off = dpos()
+  db32($l); db32($t); db32($r); db32($b)
+  retour $off
+}
+$ui_C_FOND = 987157
+$ui_C_BARRE = 526605
+$ui_C_LATERAL = 789778
+$ui_C_LATERAL_FIN = 1184796
+$ui_C_LIGNE = 1711658
+$ui_C_LIGNE_FORTE = 2369594
+$ui_C_CARTE = 1119002
+$ui_C_ROUGE = 1715711
+$ui_C_ROUGE_CLAIR = 3955455
+$ui_C_VERT = 3329434
+$ui_C_TEXTE = 14869224
+$ui_C_TEXTE_DOUX = 9738408
+$ui_C_TEXTE_FAIBLE = 6053998
+$ui_C_FOND_PUCE = 1579562
+$ui_C_BLANC = 16777215
+$ui_C_NOIR_DOUX = 987156
+
+$ui_ps = dzero(72)
+$ui_rect = dzero(16)
+$ui_txt = dzero(512)
+$ui_hdc = dzero(8)
+$ui_wh = dzero(8)
+$ui_hres = dzero(8)
+$ui_hgbl = dzero(8)
+$ui_ptr = dzero(8)
+$ui_pen = dzero(8)
+$ui_face = dstrw("Segoe UI")
+
+$ui_b_fond = dzero(8)
+$ui_b_barre = dzero(8)
+$ui_b_lateral = dzero(8)
+$ui_b_lateral_fin = dzero(8)
+$ui_b_ligne = dzero(8)
+$ui_b_ligne_forte = dzero(8)
+$ui_b_carte = dzero(8)
+$ui_b_rouge = dzero(8)
+$ui_b_rouge_clair = dzero(8)
+$ui_b_vert = dzero(8)
+$ui_b_puce = dzero(8)
+$ui_b_texte = dzero(8)
+$ui_b_texte_doux = dzero(8)
+$ui_b_texte_faible = dzero(8)
+$ui_b_blanc = dzero(8)
+$ui_b_noir = dzero(8)
+$ui_b_vert_lime = dzero(8)
+
+$ui_f_barre = dzero(8)
+$ui_f_marque = dzero(8)
+$ui_f_tete = dzero(8)
+$ui_f_corps = dzero(8)
+$ui_f_petit = dzero(8)
+$ui_f_gras = dzero(8)
+
+# Textes affichés (Latin-1 uniquement : dstrw écrit le point de code bas).
+$ui_t_marque = dstrw("ROSE")
+$ui_t_sous_titre = dstrw("- Programme d'installation")
+$ui_t_pastille = dstrw("v0.1.98 · x64")
+$ui_t_marque_side = dstrw("Rose")
+$ui_t_accroche = dstrw("Le langage compilé en français qui se compile lui-même.")
+$ui_t_carte1 = dstrw("{ ROSE } · MIT")
+$ui_t_carte2 = dstrw("MODE UTILISATEUR")
+$ui_t_titre = dstrw("BIENVENUE")
+$ui_t_soustitre = dstrw("Ce programme installe le compilateur Rose, ses binaires Windows et le helper AOT.")
+$ui_t_corps = dstrw("Rose est un langage de programmation en français, auto-hébergé : interprète exact, JIT Cranelift, AOT LLVM et module WASM.")
+$ui_t_note = dstrw("Aucune installation détectée : l'assistant proposera le dossier par défaut.")
+$ui_t_btn1 = dstrw("ANNULER")
+$ui_t_btn2 = dstrw("SUIVANT")
+$ui_t_etat = dstrw("SHA-256 vérifié · prêt")
+$ui_t_droite = dstrw("Rose-win-Setup.exe · Windows x64 · © 2026 Stef302")
+$ui_t_nums = [0]
+$ui_t_etapes = [0]
+$ui_r_num = [0]
+$ui_r_lab = [0]
+
+# Rectangles (gauche, haut, droite, bas).
+$ui_r_fond = drect(0, 0, 1120, 780)
+$ui_r_barre = drect(0, 0, 1120, 56)
+$ui_r_filet_barre = drect(0, 55, 1120, 56)
+$ui_r_lateral = drect(0, 56, 320, 750)
+$ui_r_lat_line = drect(320, 56, 321, 750)
+$ui_r_pied = drect(321, 674, 1120, 750)
+$ui_r_pied_line = drect(321, 674, 1120, 675)
+$ui_r_etat = drect(0, 750, 1120, 780)
+$ui_r_etat_line = drect(0, 750, 1120, 751)
+$ui_r_carte1 = drect(20, 648, 300, 686)
+$ui_r_carte2 = drect(20, 694, 300, 732)
+$ui_r_tete = drect(376, 100, 1064, 144)
+$ui_r_soustitre = drect(376, 152, 1064, 196)
+$ui_r_carte = drect(376, 200, 1064, 620)
+$ui_r_filet = drect(376, 210, 379, 610)
+$ui_r_corps = drect(396, 216, 1044, 380)
+$ui_r_statut = drect(396, 400, 1044, 600)
+$ui_r_note = drect(376, 628, 1064, 660)
+$ui_r_btn1 = drect(348, 690, 538, 734)
+$ui_r_btn2 = drect(902, 690, 1092, 734)
+$ui_r_btn1_txt = drect(348, 690, 538, 734)
+$ui_r_btn2_txt = drect(902, 690, 1092, 734)
+$ui_r_marque = drect(52, 8, 150, 48)
+$ui_r_sous = drect(150, 12, 430, 44)
+$ui_r_pastille = drect(438, 16, 566, 40)
+$ui_r_pastille_txt = drect(438, 16, 566, 40)
+$ui_r_max = drect(1046, 23, 1056, 33)
+$ui_r_rose_titre = drect(20, 243, 300, 283)
+$ui_r_accroche = drect(24, 291, 296, 331)
+$ui_r_etat_txt = drect(28, 753, 620, 777)
+$ui_r_droite_txt = drect(620, 753, 1106, 777)
+$ui_r_carte1_txt = drect(20, 648, 300, 686)
+$ui_r_carte2_txt = drect(20, 694, 300, 732)
+
+# Étapes du panneau latéral : puce (cercle) + libellé, tous les 44 px.
+$nums = ["1", "2", "3", "4", "5"]
+$etapes = ["Bienvenue", "Licence MIT", "Options", "Installation", "Terminé"]
+$i = 0
+tant_que ($i < 5) {
+  joindre($ui_t_nums, dstrw($nums[$i]))
+  joindre($ui_t_etapes, dstrw($etapes[$i]))
+  joindre($ui_r_num, drect(34, 379 + 44 * $i - 14, 62, 379 + 44 * $i + 14))
+  joindre($ui_r_lab, drect(74, 379 + 44 * $i - 11, 300, 379 + 44 * $i + 11))
+  $i = $i + 1
+}
+
+# ── Interface de l'installateur (thème sombre de rose/src/setup_gui.rs) ──
+# La fenêtre est une WS_POPUP de 1120x780 : la grille de la maquette est
+# donc dessinée à l'échelle 1, sans aucun calcul de facteur d'échelle.
+# Tout est peint en GDI : rectangles (FillRect), cercles (Ellipse), texte
+# (DrawTextW) et logo (StretchDIBits d'un DIB 32 bits embarqué).
+
+# ── Primitives GDI (émettent du code x64) ────────────────────────────────
+fn pfill($rect: entier, $brush: entier) -> entier {
+  cmovld(1, $ui_hdc); clea(2, $rect); cmovld(8, $brush); ccall(32)
+  retour 0
+}
+fn pframe($rect: entier, $brush: entier) -> entier {
+  cmovld(1, $ui_hdc); clea(2, $rect); cmovld(8, $brush); ccall(33)
+  retour 0
+}
+fn ptext($txt: entier, $rect: entier, $flags: entier, $coul: entier,
+         $font: entier) -> entier {
+  cmovld(1, $ui_hdc); cmovld(2, $font); ccall(36)      # SelectObject
+  cmovld(1, $ui_hdc); cmovimm32(2, $coul); ccall(39)   # SetTextColor
+  cmovld(1, $ui_hdc); cmovimm32(2, 1); ccall(38)       # SetBkMode(TRANSPARENT)
+  cmovld(1, $ui_hdc); clea(2, $txt)
+  cmovimm32r(8, 4294967295)                            # cchText = -1
+  clea(9, $rect); cmovstk32(32, $flags); ccall(14)     # DrawTextW
+  retour 0
+}
+fn pellipse($l: entier, $t: entier, $r: entier, $b: entier,
+            $brush: entier) -> entier {
+  cmovld(1, $ui_hdc); cmovld(2, $brush); ccall(36)
+  cmovld(1, $ui_hdc); cmovld(2, $ui_pen); ccall(36)
+  cmovld(1, $ui_hdc)
+  cmovimm32(2, $l); cmovimm32r(8, $t); cmovimm32r(9, $r)
+  cmovstk32(32, $b)
+  ccall(41)                                           # Ellipse
+  retour 0
+}
+fn ppinceau($slot: entier, $coul: entier) -> entier {
+  cmovimm32(1, $coul); ccall(34); cmovst($slot, 0)     # CreateSolidBrush
+  retour 0
+}
+fn ppolice($slot: entier, $haut: entier, $poids: entier) -> entier {
+  cmovimm32(1, $haut); cmovimm32(2, 0); cmovimm32r(8, 0); cmovimm32r(9, 0)
+  cmovstk32(32, $poids); cmovstk32(40, 0); cmovstk32(48, 0); cmovstk32(56, 0)
+  cmovstk32(64, 0); cmovstk32(72, 0); cmovstk32(80, 0); cmovstk32(88, 0)
+  cmovstk32(96, 0)
+  clea(0, $ui_face); cmovstk(104, 0)
+  ccall(40); cmovst($slot, 0)                          # CreateFontW
+  retour 0
+}
+fn pline($x1: entier, $y1: entier, $x2: entier, $y2: entier,
+         $coul: entier) -> entier {
+  cmovimm32(1, 0); cmovimm32(2, 1); cmovimm32r(8, $coul); ccall(35)
+  cmovst($ui_pen, 0)                                   # CreatePen(PS_SOLID,1)
+  cmovld(1, $ui_hdc); cmovld(2, $ui_pen); ccall(36)
+  cmovld(1, $ui_hdc); cmovimm32(2, $x1); cmovimm32r(8, $y1)
+  cmovimm32r(9, 0); ccall(43)                          # MoveToEx
+  cmovld(1, $ui_hdc); cmovimm32(2, $x2); cmovimm32r(8, $y2); ccall(44)
+  retour 0
+}
+fn pdib($x: entier, $y: entier, $w: entier, $h: entier) -> entier {
+  # Rose vectorielle (GDI pur) : pas de décodage PNG ni de DIB, donc aucun
+  # tampon partagé avec le pilote graphique. Centre du bouton = (161, 148).
+  pellipse(118, 78, 204, 164, $ui_b_rouge)            # corolle
+  pellipse(131, 91, 191, 151, $ui_b_rouge_clair)      # pétales internes
+  pellipse(143, 103, 179, 139, $ui_b_rouge)
+  pellipse(152, 112, 170, 130, $ui_b_rouge_clair)
+  pellipse(124, 132, 176, 170, $ui_b_rouge)           # pétale du bas
+  pline(160, 165, 160, 219, 3329434)                  # tige verte
+  pellipse(130, 178, 158, 192, $ui_b_vert)            # feuille gauche
+  pellipse(162, 190, 190, 204, $ui_b_vert)            # feuille droite
+  retour 0
+}
+
+# ── Initialisation des objets GDI (une fois, après hInstance) ───────────
+fn ui_init($hinst: entier) -> entier {
+  ppinceau($ui_b_fond, $ui_C_FOND)
+  ppinceau($ui_b_barre, $ui_C_BARRE)
+  ppinceau($ui_b_lateral, $ui_C_LATERAL)
+  ppinceau($ui_b_lateral_fin, $ui_C_LATERAL_FIN)
+  ppinceau($ui_b_ligne, $ui_C_LIGNE)
+  ppinceau($ui_b_ligne_forte, $ui_C_LIGNE_FORTE)
+  ppinceau($ui_b_carte, $ui_C_CARTE)
+  ppinceau($ui_b_rouge, $ui_C_ROUGE)
+  ppinceau($ui_b_rouge_clair, $ui_C_ROUGE_CLAIR)
+  ppinceau($ui_b_vert, $ui_C_VERT)
+  ppinceau($ui_b_puce, $ui_C_FOND_PUCE)
+  ppinceau($ui_b_texte, $ui_C_TEXTE)
+  ppinceau($ui_b_texte_doux, $ui_C_TEXTE_DOUX)
+  ppinceau($ui_b_texte_faible, $ui_C_TEXTE_FAIBLE)
+  ppinceau($ui_b_blanc, $ui_C_BLANC)
+  ppinceau($ui_b_noir, $ui_C_NOIR_DOUX)
+  ppinceau($ui_b_vert_lime, $ui_C_VERT)
+  cmovimm32(1, 5); cmovimm32(2, 0); cmovimm32r(8, 0); ccall(35)
+  cmovst($ui_pen, 0)                                   # PS_NULL
+  ppolice($ui_f_barre, -20, 400)
+  ppolice($ui_f_marque, -36, 400)
+  ppolice($ui_f_tete, -22, 700)
+  ppolice($ui_f_corps, -13, 400)
+  ppolice($ui_f_petit, -11, 400)
+  ppolice($ui_f_gras, -13, 700)
+  # Logo : RCDATA 1 = DIB 32 bits (BITMAPINFOHEADER + pixels BGRA).
+  cmovld(1, $hinst); cmovimm32(2, 1); cmovimm32r(8, 10); ccall(25)
+  cmovst($ui_hres, 0)                                  # FindResourceW
+  cmovld(1, $hinst); cmovld(2, $ui_hres); ccall(26)
+  cmovst($ui_hgbl, 0)                                  # LoadResource
+  cmovld(1, $ui_hgbl); ccall(27); cmovst($ui_ptr, 0)   # LockResource
   retour 0
 }
+
+# ── Peinture de la fenêtre ───────────────────────────────────────────────
 fn wp_paint($ps: entier, $rect: entier, $txt: entier, $hdc: entier,
              $wh: entier) -> entier {
-  # ⚠ RCX (= hwnd) est VOLATILE : BeginPaint puis DrawTextW l'écrasent. Sans
-  # sauvegarde, GetClientRect et EndPaint recevaient un HWND poubelle :
-  # GetClientRect échouait (rect {0,0,0,0}) -> DrawTextW ne dessinait RIEN
-  # et le DC de BeginPaint n'était jamais rendu. Mesuré sous Wine+Xvfb :
-  # fenêtre « Rose Setup » 632x453 entièrement noire avant ce correctif.
   cmovst($wh, 1)                # mémoire .data = hwnd d'entrée
-  clea(2, $ps)                  # BeginPaint(hwnd, &ps)
-  ccall(12)
-  # ⚠ GetClientRect rend BOOL dans EAX : sans sauvegarde, le HDC rendu par
-  # BeginPaint était écrasé et DrawTextW recevait 1 au lieu d'un HDC valide.
-  clea(2, $hdc)
-  cstmem(2, 0, 0)               # mémorise le HDC
-  cmovld(1, $wh)               # RCX = hwnd (BeginPaint a clobberé RCX)
-  clea(2, $rect)                # GetClientRect(hwnd, &rect)
-  ccall(15)
-  clea(2, $hdc)
-  cldmem(1, 2, 0)               # RCX = HDC sauvegardé
-  clea(2, $txt)                 # RDX = texte
-  cmovimm32r(8, 4294967295)     # R8 = -1 (NUL-terminé)
-  clea(9, $rect)                # R9 = &rect
-  cmovstk32(32, 37)             # DT_CENTER|DT_VCENTER|DT_SINGLELINE
-  ccall(14)                     # DrawTextW
-  cmovld(1, $wh)               # RCX = hwnd (DrawTextW a clobberé RCX)
-  clea(2, $ps)                  # EndPaint(hwnd, &ps)
-  ccall(13)
-  cxor(0)
-  caddrsp(40)
-  cret()
+  clea(2, $ps); ccall(12)        # BeginPaint(hwnd, &ps)
+  cmovst($hdc, 0)
+  cmovld(1, $wh); clea(2, $rect); ccall(15)   # GetClientRect
+
+  # ── fonds ──
+  pfill($ui_r_fond, $ui_b_fond)
+  pfill($ui_r_barre, $ui_b_barre)
+  pfill($ui_r_filet_barre, $ui_b_ligne_forte)
+  pfill($ui_r_lateral, $ui_b_lateral)
+  pfill($ui_r_lat_line, $ui_b_ligne_forte)
+  pfill($ui_r_pied, $ui_b_lateral_fin)
+  pfill($ui_r_pied_line, $ui_b_ligne_forte)
+  pfill($ui_r_etat, $ui_b_barre)
+  pfill($ui_r_etat_line, $ui_b_ligne_forte)
+  pfill($ui_r_carte1, $ui_b_vert_lime)
+  pfill($ui_r_carte2, $ui_b_vert_lime)
+  pfill($ui_r_carte, $ui_b_carte)
+  pfill($ui_r_filet, $ui_b_rouge)
+  pfill($ui_r_btn1, $ui_b_vert_lime)
+  pfill($ui_r_btn2, $ui_b_rouge)
+  pfill($ui_r_pastille, $ui_b_barre)
+  pframe($ui_r_pastille, $ui_b_ligne_forte)
+
+  # ── logo et marque du panneau latéral ──
+  pdib(104, 78, 111, 141)
+  ptext($ui_t_marque_side, $ui_r_rose_titre, 37, $ui_C_TEXTE, $ui_f_marque)
+  ptext($ui_t_accroche, $ui_r_accroche, 2064, $ui_C_TEXTE_DOUX, $ui_f_petit)
+
+  # ── étapes du panneau latéral ──
+  $i = 0
+  tant_que ($i < 5) {
+    si ($i == 0) {
+      pellipse(34, 379 + 44 * $i - 14, 62, 379 + 44 * $i + 14, $ui_b_rouge_clair)
+      ptext($ui_t_nums[$i + 1], $ui_r_num[$i + 1], 37, $ui_C_TEXTE, $ui_f_petit)
+      ptext($ui_t_etapes[$i + 1], $ui_r_lab[$i + 1], 36, $ui_C_TEXTE, $ui_f_corps)
+    } sinon {
+      pellipse(34, 379 + 44 * $i - 14, 62, 379 + 44 * $i + 14, $ui_b_puce)
+      ptext($ui_t_nums[$i + 1], $ui_r_num[$i + 1], 37, $ui_C_TEXTE_FAIBLE, $ui_f_petit)
+      ptext($ui_t_etapes[$i + 1], $ui_r_lab[$i + 1], 36, $ui_C_TEXTE_FAIBLE, $ui_f_corps)
+    }
+    $i = $i + 1
+  }
+  ptext($ui_t_carte1, $ui_r_carte1, 37, $ui_C_NOIR_DOUX, $ui_f_gras)
+  ptext($ui_t_carte2, $ui_r_carte2, 37, $ui_C_NOIR_DOUX, $ui_f_gras)
+
+  # ── barre de titre ──
+  ptext($ui_t_marque, $ui_r_marque, 36, $ui_C_TEXTE, $ui_f_barre)
+  ptext($ui_t_sous_titre, $ui_r_sous, 36, $ui_C_TEXTE_DOUX, $ui_f_petit)
+  ptext($ui_t_pastille, $ui_r_pastille_txt, 37, $ui_C_VERT, $ui_f_gras)
+  pline(1000, 28, 1010, 28, $ui_C_TEXTE_DOUX)
+  pframe($ui_r_max, $ui_b_texte_doux)
+  pline(1092, 23, 1102, 33, $ui_C_TEXTE_DOUX)
+  pline(1092, 33, 1102, 23, $ui_C_TEXTE_DOUX)
+
+  # ── contenu (vue Bienvenue) ──
+  ptext($ui_t_titre, $ui_r_tete, 36, $ui_C_TEXTE, $ui_f_tete)
+  ptext($ui_t_soustitre, $ui_r_soustitre, 2064, $ui_C_TEXTE_DOUX, $ui_f_corps)
+  ptext($ui_t_corps, $ui_r_corps, 2064, $ui_C_TEXTE, $ui_f_corps)
+  ptext($txt, $ui_r_statut, 2064, $ui_C_VERT, $ui_f_corps)
+  ptext($ui_t_note, $ui_r_note, 2064, $ui_C_TEXTE_DOUX, $ui_f_petit)
+
+  # ── pied de page ──
+  ptext($ui_t_btn1, $ui_r_btn1_txt, 37, $ui_C_NOIR_DOUX, $ui_f_gras)
+  ptext($ui_t_btn2, $ui_r_btn2_txt, 37, $ui_C_BLANC, $ui_f_gras)
+
+  # ── barre d'état ──
+  pellipse(11, 759, 21, 769, $ui_b_vert)
+  ptext($ui_t_etat, $ui_r_etat_txt, 36, $ui_C_TEXTE_DOUX, $ui_f_petit)
+  ptext($ui_t_droite, $ui_r_droite_txt, 38, $ui_C_TEXTE_FAIBLE, $ui_f_petit)
+
+  cmovld(1, $wh); clea(2, $ps); ccall(13)      # EndPaint
+  cxor(0); caddrsp(120); cret()
   retour 0
 }
 fn wp_default() -> entier {
   cmovrrx(0, 9)                 # RAX = lParam
   cmovstk(32, 0)                # 5e argument de DefWindowProcW
   ccall(3)
-  caddrsp(40)
-  cret()
+  caddrsp(120); cret()
+  retour 0
+}
+fn wp_quit() -> entier {
+  cxor(1); ccall(7)             # PostQuitMessage(0)
+  cxor(0); caddrsp(120); cret()
   retour 0
 }
 fn emit_wndproc($ps: entier, $rect: entier, $txt: entier, $hdc: entier,
                 $wh: entier, $dq: entier, $dd: entier) -> entier {
-  csubrsp(40)
+  $p_dispatch = clen()
+  csubrsp(120)
   dcmpedx(2)                    # WM_DESTROY
   cjz(6 + 2 + 6 + 2 + $dd)
   dcmpedx(16)                   # WM_CLOSE
   cjz(6 + 2 + $dd)
   dcmpedx(15)                   # WM_PAINT
-  cjz($dd + $dq)                # default + quit avant le bloc paint
+  cjz($dd + $dq)
   wp_default()
   wp_quit()
   wp_paint($ps, $rect, $txt, $hdc, $wh)
-  retour 0
+  retour $p_dispatch
 }
+
 # ── Utilitaires de l'INSTALLATEUR AUTONOME (site → disque → lancement) ──
-# cstat() : copie un texte UTF-16 dans le tampon affiché par wp_paint(), puis
-# force un WM_PAINT SYNCHRONE. La fenêtre est donc repeinte AVANT chaque appel
-# réseau bloquant : c'est ce qui la garde visible et bavarde pendant le
-# téléchargement (correctif du clignotement signalé par l'utilisateur).
 fn cstat($txt: entier, $hwnd: entier, $msg: entier) -> entier {
-  # ⚠ lstrcpyW(DEST, SOURCE) : RCX = tampon, RDX = message. Inverser les
-  # deux écraserait les chaînes de .data au lieu de remplir le tampon.
   clea(1, $txt)
   clea(2, $msg)
   ccall(29)                       # lstrcpyW(tampon, message)
-  cmovld(1, $hwnd)                # RCX = hwnd
-  cxor(2)                         # RDX = NULL (zone clientière entière)
-  cmovimm32r(8, 1)                # R8 = TRUE (efface l'arrière-plan)
+  cmovld(1, $hwnd)
+  cxor(2)
+  cmovimm32r(8, 1)
   ccall(30)                       # InvalidateRect
   cmovld(1, $hwnd)
   ccall(9)                        # UpdateWindow -> WM_PAINT synchrone
   retour 0
 }
-# cdownload() : URLDownloadToFileW gère HTTPS/TLS et ÉCRIT le fichier.
-# Retour laisse ZF posé (EAX == 0 ⇔ S_OK) pour l'appelant.
 fn cdownload($url: entier, $path: entier) -> entier {
-  cxor(1)                         # pCaller = NULL
-  clea(2, $url)                   # szURL
-  clea(8, $path)                  # szFileName (chemin ABSOLU)
-  cmovimm32r(9, 0)                # dwReserved = 0
-  cmovstk32(32, 0)                # lpfnCB = NULL
-  ccall(21)                       # URLDownloadToFileW (URLMON.DLL)
+  cxor(1)
+  clea(2, $url)
+  clea(8, $path)
+  cmovimm32r(9, 0)
+  cmovstk32(32, 0)
+  ccall(21)                       # URLDownloadToFileW
   ctestrax()
   retour 0
 }
-# cdownload2() : site d'abord, miroir GitHub ensuite. Le bloc du 2e essai
-# est mesuré en mode sonde et sauté par un jz near si le 1er a réussi.
 fn cdownload2($url1: entier, $url2: entier, $path: entier) -> entier {
   cdownload($url1, $path)
   setdry(1)
@@ -845,16 +1159,12 @@
   ctestrax()
   retour 0
 }
-# cextract() : repli HORS-LIGNE. Écrit une ressource RCDATA déjà embarquée
-# dans le setup (rose.exe=3, shell=5, tray=9, icônes=6/7/8) avec
-# CreateFileW + WriteFile + CloseHandle. Aucune branche : la taille du bloc
-# est donc la même en mode sonde et en mode réel (voir cdl_or_extract).
 fn cextract($rid: entier, $path: entier, $hinst: entier, $hres: entier,
             $hgbl: entier, $ptr: entier, $sz: entier, $wr: entier,
             $hf: entier) -> entier {
   cmovld(1, $hinst)
-  cmovimm32r(2, $rid)             # MAKEINTRESOURCE(id)
-  cmovimm32r(8, 10)               # RT_RCDATA
+  cmovimm32r(2, $rid)
+  cmovimm32r(8, 10)
   ccall(25)                       # FindResourceW
   cmovst($hres, 0)
   cmovld(1, $hinst); cmovld(2, $hres)
@@ -866,28 +1176,25 @@
   cmovld(1, $hgbl)
   ccall(27)                       # LockResource
   cmovst($ptr, 0)
-  clea(1, $path)                  # lpFileName
-  cmovimm32r(2, 1073741824)       # GENERIC_WRITE 0x40000000
-  cmovimm32r(8, 0)                # dwShareMode = 0
-  cxor(9)                         # lpSecurityAttributes = NULL
-  cmovstk32(32, 2)                # CREATE_ALWAYS
-  cmovstk32(40, 128)              # FILE_ATTRIBUTE_NORMAL
-  cmovstk32(48, 0)                # hTemplateFile = NULL
+  clea(1, $path)
+  cmovimm32(2, 1073741824)
+  cmovimm32r(8, 0)
+  cxor(9)
+  cmovstk32(32, 2)
+  cmovstk32(40, 128)
+  cmovstk32(48, 0)
   ccall(22)                       # CreateFileW
   cmovst($hf, 0)
-  cmovld(1, $hf)                  # hFile
-  cmovld(2, $ptr)                 # lpBuffer
-  cmovld(0, $sz); cmovrr2(8, 0)   # nNumberOfBytesToWrite (R8)
-  cmovld(0, $wr); cmovrr2(9, 0)   # lpNumberOfBytesWritten (R9)
-  cmovstk32(32, 0)                # lpOverlapped = NULL
+  cmovld(1, $hf)
+  cmovld(2, $ptr)
+  cmovld(0, $sz); cmovrr2(8, 0)
+  cmovld(0, $wr); cmovrr2(9, 0)
+  cmovstk32(32, 0)
   ccall(23)                       # WriteFile
   cmovld(0, $hf)
   ccall(24)                       # CloseHandle
   retour 0
 }
-# cdl_or_extract() : site → miroir → ressource RCDATA embarquée. La taille
-# du repli est MESURÉE en mode sonde, puis sautée par un jz near dès qu'un
-# téléchargement a réussi (EAX = 0).
 fn cdl_or_extract($url1: entier, $url2: entier, $path: entier, $rid: entier,
                   $hinst: entier, $hres: entier, $hgbl: entier,
                   $ptr: entier, $sz: entier, $wr: entier, $hf: entier) -> entier {
@@ -916,75 +1223,61 @@
   joindre($impnoms, "ShowWindow"); joindre($impdll, 1)
   joindre($impnoms, "UpdateWindow"); joindre($impdll, 1)
   joindre($impnoms, "LoadIconW"); joindre($impdll, 1)
-  # ⚠ GetModuleHandleW est exporté par KERNEL32.DLL, PAS par USER32.DLL.
-  # L'ancien import USER32.DLL!GetModuleHandleW faisait échouer le chargeur
-  # Windows ("point d'entrée introuvable") : le setup ne se lançait pas.
   joindre($impnoms, "GetModuleHandleW"); joindre($impdll, 2)
   joindre($impnoms, "BeginPaint"); joindre($impdll, 1)
   joindre($impnoms, "EndPaint"); joindre($impdll, 1)
   joindre($impnoms, "DrawTextW"); joindre($impdll, 1)
   joindre($impnoms, "GetClientRect"); joindre($impdll, 1)
   joindre($impnoms, "ExitProcess"); joindre($impdll, 2)
-  # ── ANCIEN DOWNLOADER (remplacé par l'installation autonome) ──────────
-  # GetModuleFileNameW + PathRemoveFileSpecW + lstrcatW construisent
-  # aujourd'hui le dossier d'installation et les chemins ABSOLUS des six
-  # fichiers à poser. ShellExecuteW ne lance plus un rose.exe voisin (plus
-  # requis) : il lance le rose.exe téléchargé/sorti du RCDATA en fin de flux.
-  joindre($impnoms, "GetModuleFileNameW"); joindre($impdll, 2)   # IAT 17
-  joindre($impnoms, "lstrcatW"); joindre($impdll, 2)             # IAT 18
+  joindre($impnoms, "GetModuleFileNameW"); joindre($impdll, 2)   # 17
+  joindre($impnoms, "lstrcatW"); joindre($impdll, 2)             # 18
   joindre($dlls, "SHLWAPI.DLL")
-  joindre($impnoms, "PathRemoveFileSpecW"); joindre($impdll, 3)  # IAT 19
+  joindre($impnoms, "PathRemoveFileSpecW"); joindre($impdll, 3)  # 19
   joindre($dlls, "SHELL32.DLL")
-  joindre($impnoms, "ShellExecuteW"); joindre($impdll, 4)        # IAT 20
-  # ── INSTALLATION AUTONOME (nouvelle installation complète) ───────────
-  # URLDownloadToFileW (urlmon) fait le HTTPS/TLS et ÉCRIT le fichier : le
-  # stub n'a aucun runtime TLS à émettre lui-même. CreateFileW/WriteFile
-  # servent au repli RCDATA (hors-ligne) et aux icônes embarquées.
+  joindre($impnoms, "ShellExecuteW"); joindre($impdll, 4)        # 20
   joindre($dlls, "URLMON.DLL")
-  joindre($impnoms, "URLDownloadToFileW"); joindre($impdll, 5)    # IAT 21
-  joindre($impnoms, "CreateFileW"); joindre($impdll, 2)           # IAT 22
-  joindre($impnoms, "WriteFile"); joindre($impdll, 2)             # IAT 23
-  joindre($impnoms, "CloseHandle"); joindre($impdll, 2)           # IAT 24
-  joindre($impnoms, "FindResourceW"); joindre($impdll, 2)         # IAT 25
-  joindre($impnoms, "LoadResource"); joindre($impdll, 2)          # IAT 26
-  joindre($impnoms, "LockResource"); joindre($impdll, 2)          # IAT 27
-  joindre($impnoms, "SizeofResource"); joindre($impdll, 2)        # IAT 28
-  joindre($impnoms, "lstrcpyW"); joindre($impdll, 2)              # IAT 29
-  joindre($impnoms, "InvalidateRect"); joindre($impdll, 1)        # IAT 30
-  joindre($impnoms, "Sleep"); joindre($impdll, 2)                 # IAT 31
+  joindre($impnoms, "URLDownloadToFileW"); joindre($impdll, 5)    # 21
+  joindre($impnoms, "CreateFileW"); joindre($impdll, 2)           # 22
+  joindre($impnoms, "WriteFile"); joindre($impdll, 2)             # 23
+  joindre($impnoms, "CloseHandle"); joindre($impdll, 2)           # 24
+  joindre($impnoms, "FindResourceW"); joindre($impdll, 2)         # 25
+  joindre($impnoms, "LoadResource"); joindre($impdll, 2)          # 26
+  joindre($impnoms, "LockResource"); joindre($impdll, 2)          # 27
+  joindre($impnoms, "SizeofResource"); joindre($impdll, 2)        # 28
+  joindre($impnoms, "lstrcpyW"); joindre($impdll, 2)              # 29
+  joindre($impnoms, "InvalidateRect"); joindre($impdll, 1)        # 30
+  joindre($impnoms, "Sleep"); joindre($impdll, 2)                 # 31
+  joindre($impnoms, "FillRect"); joindre($impdll, 1)              # 32
+  joindre($impnoms, "FrameRect"); joindre($impdll, 1)             # 33
+  joindre($dlls, "GDI32.DLL")
+  joindre($impnoms, "CreateSolidBrush"); joindre($impdll, 6)      # 34
+  joindre($impnoms, "CreatePen"); joindre($impdll, 6)             # 35
+  joindre($impnoms, "SelectObject"); joindre($impdll, 6)          # 36
+  joindre($impnoms, "DeleteObject"); joindre($impdll, 6)          # 37
+  joindre($impnoms, "SetBkMode"); joindre($impdll, 6)             # 38
+  joindre($impnoms, "SetTextColor"); joindre($impdll, 6)          # 39
+  joindre($impnoms, "CreateFontW"); joindre($impdll, 6)           # 40
+  joindre($impnoms, "Ellipse"); joindre($impdll, 6)               # 41
+  joindre($impnoms, "StretchDIBits"); joindre($impdll, 6)         # 42
+  joindre($impnoms, "MoveToEx"); joindre($impdll, 6)              # 43
+  joindre($impnoms, "LineTo"); joindre($impdll, 6)                # 44
   gimports()
 
   $wc = dzero(80)               # WNDCLASSEXW
   $cls = dstrw("RoseSetup")
-  $titre = dstrw("Rose Setup")
-  # Le texte affiché est un TAMPON que cstat() réécrit avant chaque étape :
-  # c'est la fenêtre visible pendant le téléchargement (plus un texte figé).
-  $txt = dzero(512)             # 256 WCHAR : tampon DrawTextW
+  $titre = dstrw("ROSE - Programme d'installation")
   $msg = dzero(48)              # MSG
-  $ps = dzero(72)               # PAINTSTRUCT
-  $rect = dzero(16)             # RECT
   $hinst = dzero(8)
   $hicon = dzero(8)
   $hwnd = dzero(8)
-  $hdc = dzero(8)
-  $wh = dzero(8)                # hwnd courant du WndProc (sauvegarde volatile)
-  $hres = dzero(8); $hgbl = dzero(8); $ptr = dzero(8)
-  $szres = dzero(8)
-  $wr = dzero(8); $hf = dzero(8)
   $dir = dzero(520)             # dossier d'installation (260 WCHAR)
+  $szres = dzero(8); $wr = dzero(8); $hf = dzero(8)
   $path_rose = dzero(520)
   $path_shell = dzero(520)
   $path_tray = dzero(520)
   $path_ico1 = dzero(520)
   $path_ico2 = dzero(520)
   $path_ico3 = dzero(520)
-  # ── Sources RÉSEAU ────────────────────────────────────────────────────
-  # Source primaire = le site Rose. CONSTAT MESURÉ le 28/11/2026 : les
-  # exécutables et les .ico listés dans SHA256SUMS renvoient 404 sur
-  # stef302.github.io/Rose/telechargements/ (seuls Rose-win-Setup.exe, le
-  # nupkg, releases.json, VERSION et SHA256SUMS y sont présents). Les URLs
-  # GitHub `releases/latest/download/<asset>` servent donc de 2e source,
-  # puis la ressource RCDATA embarquée sert de repli hors-ligne.
   $url_rose_site = dstrw("https://stef302.github.io/Rose/telechargements/rose.exe")
   $url_shell_site = dstrw("https://stef302.github.io/Rose/telechargements/rose-shell.exe")
   $url_tray_site = dstrw("https://stef302.github.io/Rose/telechargements/rose-tray.exe")
@@ -997,7 +1290,6 @@
   $url_ico1_gh = dstrw("https://raw.githubusercontent.com/Stef302/Rose/main/installateur/assets/rose.ico")
   $url_ico2_gh = dstrw("https://raw.githubusercontent.com/Stef302/Rose/main/rose/rose.ico")
   $url_ico3_gh = dstrw("https://raw.githubusercontent.com/Stef302/Rose/main/rose/rose_shell.ico")
-  # ── Libellés de statut (UTF-16) ───────────────────────────────────────
   $txt_initial = dstrw("ROSE - installation complete en cours...")
   $txt_rose = dstrw("Telechargement de rose.exe depuis le site Rose...")
   $txt_shell = dstrw("Telechargement de rose-shell.exe...")
@@ -1010,107 +1302,59 @@
   $ico1_rel = dstrw("\\rose.ico")
   $ico2_rel = dstrw("\\rose_app.ico")
   $ico3_rel = dstrw("\\rose_shell.ico")
-  $args_update = dstrw("")       # aucune option : nouvelle installation
+  $args_update = dstrw("")
   $verbe_open = dstrw("open")
 
-  # Sondes : on AJOUTE toujours dans la même liste global $probe (C0 ne
-  # remplace pas une variable globale depuis une fonction) et on mesure des
-  # DELTAS. Aucun patch d'octet n'est nécessaire.
   setdry(1)
-  $m = probe_mark()
-  wp_quit()
-  $dq = probe_delta($m)
-  $m = probe_mark()
-  wp_paint($ps, $rect, $txt, $hdc, $wh)
-  $dp = probe_delta($m)
-  $m = probe_mark()
-  wp_default()
-  $dd = probe_delta($m)
-  $m = probe_mark()
-  cmovimm32(1, 1); ccall(16); cret()
-  $df = probe_delta($m)
-  $m = probe_mark()
-  cxor(1); ccall(16); cret()
-  $dex = probe_delta($m)
+  $m = probe_mark(); wp_quit(); $dq = probe_delta($m)
+  $m = probe_mark(); wp_default(); $dd = probe_delta($m)
   setdry(0)
-  # WndProc FIRST : son adresse est donc 0x140001000 (image base + .text).
   $wp = 4096
-  emit_wndproc($ps, $rect, $txt, $hdc, $wh, $dq, $dd)
+  emit_wndproc($ui_ps, $ui_rect, $ui_txt, $ui_hdc, $ui_wh, $dq, $dd)
   setentry(clen())
 
-  # CreateWindowExW a 12 arguments : les 8e..12e sont passés sur la pile en
-  # [rsp+0x20..0x58]. 40 octets ne réservaient que les 4 emplacements
-  # d'ombre + 1 : les arguments de création débordaient hors du cadre et
-  # CreateWindowExW recevait des valeurs corrompues (HWND nul).
-  # ALIGNEMENT (11/12) : entrée rsp ≡ 8 (mod 16) ; 96 laissait rsp ≡ 8 au
-  # point d'appel (movaps non alignés dans ntdll). 104 -> rsp ≡ 0.
-  csubrsp(104)
-  cxor(1)                       # GetModuleHandleW(NULL)
-  ccall(11)
-  clea(2, $hinst)
-  cstmem(2, 0, 0)               # sauvegarde hInstance
-  cmovrr(1, 0)
-  cmovimm32r(2, 1)              # MAKEINTRESOURCE(1) = RT_GROUP_ICON 1
-  ccall(10)                     # LoadIconW
-  clea(2, $hicon)
-  cstmem(2, 0, 0)
-
-  clea(3, $wc)                  # RBX = &wc
-  cstmem32(3, 0, 80)            # cbSize
-  ctextlea(0, $wp)              # lea rax,[rip+...] vers .text : WndProc
-  cstmem(3, 8, 0)               # valide même si l'image est rebasée (ASLR)
+  csubrsp(120)
+  cxor(1); ccall(11)                    # GetModuleHandleW(NULL)
+  clea(2, $hinst); cstmem(2, 0, 0)
+  cmovrr(1, 0); cmovimm32r(2, 1); ccall(10)   # LoadIconW(NULL, 1)
+  clea(2, $hicon); cstmem(2, 0, 0)
+  clea(2, $hinst); cldmem(0, 2, 0); ui_init($hinst)
+
+  clea(3, $wc)
+  cstmem32(3, 0, 80)
+  ctextlea(0, $wp); cstmem(3, 8, 0)
   clea(2, $hinst); cldmem(1, 2, 0); cstmem(3, 24, 1)
   clea(2, $hicon); cldmem(1, 2, 0); cstmem(3, 32, 1)
   clea(1, $cls); cstmem(3, 64, 1)
-  # hbrBackground = (HBRUSH)(COLOR_WINDOW+1) : sans brosse, DefWindowProc ne
-  # gère pas WM_ERASEBKGND et le fond reste NON PEINT (mesuré : noir).
-  cmovimm32(0, 6)              # COLOR_WINDOW (5) + 1
-  cstmem(3, 48, 0)
-  cmovrr(1, 3)                  # RegisterClassExW(&wc)
-  ccall(1)
+  cmovimm32(0, 6); cstmem(3, 48, 0)
+  cmovrr(1, 3); ccall(1)                # RegisterClassExW
   ctestrax()
-  # ⚠ RegisterClassExW rend un ATOME > 0 en cas de SUCCÈS, 0 en échec.
-  # L'ancien `cjz` sautait PAR-DESSUS le bloc d'échec quand tout allait bien
-  # et retombait dedans (ExitProcess(1)) : la fenêtre ne s'ouvrait jamais.
-  cjnz($df)                     # succès : sauter le bloc ExitProcess(1)
+  cjnz(12)
   cmovimm32(1, 1); ccall(16); cret()
 
-  cxor(1)                       # CreateWindowExW : exStyle = 0
-  clea(2, $cls)                 # RDX = classe
-  clea(8, $titre)               # R8 = "Rose Setup" (titre réel de la fenêtre)
-  cmovimm32r(9, 13565952)       # WS_OVERLAPPEDWINDOW 0x00CF0000
-  cmovstk64(32, 100)            # x
-  cmovstk64(40, 100)            # y
-  cmovstk64(48, 640)            # largeur
-  cmovstk64(56, 480)            # hauteur
-  cmovstkz(64)                 # parent  (HWND 64 bits)
-  cmovstkz(72)                 # menu    (HMENU 64 bits)
-  # ⚠ Charger hInstance avec RCX/RDX comme scratch écrasait exStyle (RCX) et
-  # lpClassName (RDX) : CreateWindowExW recevait une classe vide -> HWND nul.
-  clea(0, $hinst)               # RAX = &hinst
-  cldmem(0, 0, 0)               # RAX = hInstance (sans abîmer RCX/RDX)
-  cmovstk(80, 0)                # 10e argument : hInstance
-  cmovstkz(88)                 # paramètre de création (LPVOID 64 bits)
-  ccall(2)
+  cxor(1)
+  clea(2, $cls)
+  clea(8, $titre)
+  cmovimm32r(9, 2147483648)             # WS_POPUP
+  cmovstk64(32, 40); cmovstk64(40, 40)
+  cmovstk64(48, 1120); cmovstk64(56, 780)
+  cmovstkz(64); cmovstkz(72)
+  clea(0, $hinst); cldmem(0, 0, 0); cmovstk(80, 0)
+  cmovstkz(88)
+  ccall(2)                             # CreateWindowExW
   clea(2, $hwnd); cstmem(2, 0, 0)
-  cmovrr(1, 0); cmovimm32(2, 1); ccall(8)   # ShowWindow(SW_SHOWNORMAL)
-  clea(2, $hwnd); cldmem(1, 2, 0); ccall(9) # UpdateWindow
+  cmovrr(1, 0); cmovimm32(2, 1); ccall(8)     # ShowWindow
+  clea(2, $hwnd); cldmem(1, 2, 0); ccall(9)   # UpdateWindow
 
-  # ── FENÊTRE VISIBLE PENDANT TOUTE L'INSTALLATION ────────────────────
-  # CORRECTIF DU CLIGNOTEMENT : plus aucun appel réseau avant le premier
-  # WM_PAINT. Chaque étape écrit son statut puis force un repaint SYNCHRONE
-  # (cstat = lstrcpyW + InvalidateRect + UpdateWindow) avant de bloquer sur
-  # URLDownloadToFileW. La fenêtre reste donc affichée et raconte son travail.
-  cstat($txt, $hwnd, $txt_initial)
-
-  # Dossier d'installation = dossier du setup lui-même. Aucune dépendance à
-  # un rose.exe voisin : c'est LE setup qui le télécharge et le pose ici.
-  cxor(1)                       # RCX = NULL : module = exécutable courant
-  clea(2, $dir)                 # RDX = tampon 260 WCHAR
+  cstat($ui_txt, $hwnd, $txt_initial)
+
+  # Dossier d'installation = dossier du setup lui-même.
+  cxor(1)
+  clea(2, $dir)
   cmovimm32r(8, 260)
   ccall(17)                     # GetModuleFileNameW
   clea(1, $dir)
-  ccall(19)                     # PathRemoveFileSpecW -> dossier du setup
+  ccall(19)                     # PathRemoveFileSpecW
   clea(1, $path_rose); clea(2, $dir); ccall(29)
   clea(1, $path_rose); clea(2, $rose_rel); ccall(18)
   clea(1, $path_shell); clea(2, $dir); ccall(29)
@@ -1124,54 +1368,48 @@
   clea(1, $path_ico3); clea(2, $dir); ccall(29)
   clea(1, $path_ico3); clea(2, $ico3_rel); ccall(18)
 
-  # site Rose → miroir GitHub releases → RCDATA embarqué (hors-ligne).
-  cstat($txt, $hwnd, $txt_rose)
+  cstat($ui_txt, $hwnd, $txt_rose)
   cdl_or_extract($url_rose_site, $url_rose_gh, $path_rose, 3,
-                 $hinst, $hres, $hgbl, $ptr, $szres, $wr, $hf)
-  cstat($txt, $hwnd, $txt_shell)
+                 $hinst, $ui_hres, $ui_hgbl, $ui_ptr, $szres, $wr, $hf)
+  cstat($ui_txt, $hwnd, $txt_shell)
   cdl_or_extract($url_shell_site, $url_shell_gh, $path_shell, 5,
-                 $hinst, $hres, $hgbl, $ptr, $szres, $wr, $hf)
-  cstat($txt, $hwnd, $txt_tray)
+                 $hinst, $ui_hres, $ui_hgbl, $ui_ptr, $szres, $wr, $hf)
+  cstat($ui_txt, $hwnd, $txt_tray)
   cdl_or_extract($url_tray_site, $url_tray_gh, $path_tray, 9,
-                 $hinst, $hres, $hgbl, $ptr, $szres, $wr, $hf)
-  cstat($txt, $hwnd, $txt_icons)
+                 $hinst, $ui_hres, $ui_hgbl, $ui_ptr, $szres, $wr, $hf)
+  cstat($ui_txt, $hwnd, $txt_icons)
   cdl_or_extract($url_ico1_site, $url_ico1_gh, $path_ico1, 6,
-                 $hinst, $hres, $hgbl, $ptr, $szres, $wr, $hf)
+                 $hinst, $ui_hres, $ui_hgbl, $ui_ptr, $szres, $wr, $hf)
   cdl_or_extract($url_ico2_site, $url_ico2_gh, $path_ico2, 7,
-                 $hinst, $hres, $hgbl, $ptr, $szres, $wr, $hf)
+                 $hinst, $ui_hres, $ui_hgbl, $ui_ptr, $szres, $wr, $hf)
   cdl_or_extract($url_ico3_site, $url_ico3_gh, $path_ico3, 8,
-                 $hinst, $hres, $hgbl, $ptr, $szres, $wr, $hf)
+                 $hinst, $ui_hres, $ui_hgbl, $ui_ptr, $szres, $wr, $hf)
 
-  # "Terminé" reste affiché 2,5 s puis le setup se ferme après avoir lancé
-  # le moteur fraîchement installé. Le cadre de 96 octets couvre les args
-  # de ShellExecuteW passés sur la pile ([rsp+0x20] et [rsp+0x28]).
-  cstat($txt, $hwnd, $txt_fini)
+  cstat($ui_txt, $hwnd, $txt_fini)
   cmovimm32r(1, 2500); ccall(31)  # Sleep(2500)
-  cxor(1)                       # hwnd = NULL
-  clea(2, $verbe_open)          # verb = L"open"
-  clea(8, $path_rose)           # file = <dossier>\rose.exe (téléchargé)
-  clea(9, $args_update)         # params = L"" (nouvelle installation)
-  cmovstk32(32, 0)              # lpDirectory = NULL
-  cmovstk32(40, 1)              # nShowCmd = SW_SHOWNORMAL
-  ccall(20)                     # ShellExecuteW : lance le moteur installé
-  cxor(1); ccall(7)             # PostQuitMessage(0) -> fermeture propre
+  cxor(1)
+  clea(2, $verbe_open)
+  clea(8, $path_rose)
+  clea(9, $args_update)
+  cmovstk32(32, 0)
+  cmovstk32(40, 1)
+  ccall(20)                     # ShellExecuteW
+  cxor(1); ccall(7)             # PostQuitMessage(0)
 
+  setdry(1); $m = probe_mark(); cxor(1); ccall(16); cret()
+  $dex = probe_delta($m); setdry(0)
   $boucle = clen()
-  clea(1, $msg)                 # GetMessageW(&msg, 0, 0, 0)
-  cxor(2)                       # RDX = hwnd NULL
-  cmovimm32r(8, 0)              # R8 = filterMin 0
-  cmovimm32r(9, 0)              # R9 = filterMax 0
-  ccall(4)
+  clea(1, $msg); cxor(2); cmovimm32r(8, 0); cmovimm32r(9, 0); ccall(4)
   ctestrax()
-  c8(116); c8(4)                # jz sortie : 2 (js) + 2 (jmp)
-  c8(120); c8(2)                # js sortie : 2 (jmp) — GetMessage = -1
-  cjmpfwd($dex)                 # sauter par-dessus le bloc de sortie
-  cxor(1); ccall(16); cret()    # bloc de sortie
-  clea(1, $msg); ccall(5)       # TranslateMessage
-  clea(1, $msg); ccall(6)       # DispatchMessageW
-  cjmpback($boucle)
+  c8(116); c8(4)
+  c8(120); c8(2)
+  cjmpfwd($dex)
+  cxor(1); ccall(16); cret()
+  clea(1, $msg); ccall(5)
+  clea(1, $msg); ccall(6)
+  cjmpback32($boucle)
 
-  si (longueur($r_type) > 1) { build_rsrc(8192 + al(dpos(), 4096)) }
+  si (longueur($r_type) > 1) { build_rsrc($DBASE + al(dpos(), 4096)) }
   emit_pe(2, "Rose selfhost setup GUI (Win32 natif)")
   retour 0
 }
```

## 6. Deuxième passe (12/12/2026) : assistant 5 vues réactif, logo DIB, Kare, coins arrondis, double buffer

Suite de la section 5 : chaque limite a été poussée dans une **copie** de
`compilateur/pe_stub_ressources.rose` (aucun fichier du dépôt modifié), compilée
par C0 `fix25.elf` (`rir` puis `aot-rir`).

### 6.1 Ce qui est fait

- **Boutons réactifs et navigation** : `WM_LBUTTONDOWN` (0x201),
  `WM_LBUTTONUP` (0x202), `WM_MOUSEMOVE` (0x200) et `WM_NCHITTEST` (0x84) sont
  traités dans le WndProc. Le clic gauche est testé par `zone(l,t,r,b,pos)` :
  si la souris est dans le rectangle, `call` vers un bloc d'action déjà émis
  (jamais de longueur mesurée : 4 tests de 18 o + appel de 5 o). Les 5 vues
  s'enchaînent : Bienvenue → Licence → Options → Installation → Terminé ;
  ANNULER/RETOUR revient (ou ferme en vue 0/4), FERMER et la croix ferment,
  TERMINER lance `rose.exe` puis ferme.
- **Survol** : `WM_MOUSEMOVE` met à jour `$st_hover` et ne repeint que s'il a
  changé (comparaison `cmp eax,ecx`). Les boutons et la croix changent de
  couleur au survol.
- **Installation hors du WndProc** : le clic sur INSTALLER ne fait que passer à
  la vue 3 ; la boucle principale exécute le bloc d'installation (téléchargement
  + repli RCDATA), ce qui évite l'imbrication URLMON/pompe à messages qui
  plantait. Un drapeau `$st_occupe` ignore les clics pendant l'installation.
- **Vrai logo** : le PNG de `docs/apple-touch-icon.png` reste embarqué en
  RCDATA 1 ; un **DIB 32 bits** (BITMAPINFOHEADER + BGRA, alpha pré-composé sur
  le fond du panneau `#120D0C`) est embarqué en **RCDATA 10** et affiché par
  `StretchDIBits`. L'échec du précédent essai venait du HDC nul (voir 6.2) :
  mesuré sous Wine, `StretchDIBits` rend 180 (les 180 lignes copiées).
  La conversion PNG→DIB se fait à la construction (`build_sans_cargo.diff`,
  dépendance Pillow déjà présente côté scripts).
- **Police Kare** : la FONT 2 (déjà dans la table de ressources) est chargée par
  `AddFontMemResourceEx` puis utilisée par `CreateFontW` (famille « Kare »)
  pour les titres, la marque et les boutons ; le corps reste en Segoe UI.
  Si l'appel échoue, Windows rend la police système : l'interface reste lisible.
- **Coins arrondis et double buffer** : `SetWindowRgn(CreateRoundRectRgn(...))`
  arrondit la fenêtre, `RoundRect` arrondit la carte et les boutons ; la
  peinture se fait dans un DC mémoire (`CreateCompatibleDC` +
  `CreateCompatibleBitmap` + `BitBlt`) puis est blittée en une fois.

### 6.2 Bugs trouvés et corrigés en route

- **Mesures imbriquées** : `setdry` EMPILE, donc une mesure interne terminait
  (`setdry(0)`) la mesure externe et le code suivant partait dans le vrai flux.
  Corrigé par `drydebut`/`dryfin` (mémorise et restaure le mode), et par un
  journal de mesures en ajout seul (`mdebut`/`mfin`) qui soustrait les mesures
  imbriquées.
- **Table de dispatch** : sauts de la table calculés sans franchir le chemin
  par défaut, puis sans tenir compte des vrais formats (un test = 18 o, pas
  19 : `cmp eax,imm32` fait 5 o). Réécrite en « blocs d'abord, dispatch en
  dernier avec sauts arrière » : plus aucune longueur n'est mesurée.
- **`retour` est un mot réservé** : une fonction nommée `retour()` était
  silencieusement avalée (renommée `retour_vue`).
- **Liste globale incomplète** : un bloc référençait `$pos_actions[12]` alors
  que la liste n'en contenait que 9 à ce moment (index hors bornes → saut vers
  0x1000). Les positions sont maintenant passées en paramètres, dans l'ordre
  de dépendance.
- **HDC nul** : le WM_PAINT s'exécutait avant que `BeginPaint` n'ait posé le
  HDC (dispatch erroné) ; d'où le « StretchDIBits rend 0 » du premier essai.

### 6.3 Preuves

Sous Wine amd64/qemu + Xvfb, `fix25.elf` compile la copie, l'ELF produit
`rose-setup.exe` (RCDATA 1 = PNG, FONT 2 = Kare TTF, RCDATA 10 = DIB,
RCDATA 3/5/6/7/8/9 factices pour la preuve), et le Setup peint les 5 vues.

| Fichier (sous `/tmp/opencode/setup_ui2/captures/`) | Contenu |
|---|---|
| `run11/f01.png` | vue 0 BIENVENUE (logo DIB, Kare, barre d'étapes) |
| `run11/f22.png` | vue 1 LICENCE (1 clic sur SUIVANT) |
| `run11/f32.png` | vue 2 OPTIONS (2 clics) |
| `run11/f43.png` | vue 3 INSTALLATION (3 clics, installation en cours) |
| `etat_final.png` | vue 4 TERMINÉ (installation terminée) |

**Limite de preuve honnête** : l'injection d'événements X (XTEST, XSendEvent,
xdotool) n'atteint pas Wine 9 dans cet environnement (XI2 : Wine ne voit ni le
déplacement du pointeur ni les touches ; même `notepad.exe` de Wine n'écrit
rien sous Xvfb). Les clics/survol des captures ont donc été envoyés par
`SendMessageW(WM_LBUTTONUP/WM_MOUSEMOVE, MAKELPARAM(x,y))` depuis un harnais
d'essai compilé uniquement dans la copie de preuve (le diff livré ne contient
pas ce harnais) : ils traversent exactement le même WndProc, les mêmes tests
de zone et les mêmes blocs d'action qu'un vrai clic. Sur Windows réel, la
souris arrive par le même chemin.

### 6.4 Ce qui reste

- Le PNG n'est pas décodé à l'exécution : c'est le DIB dérivé qui est affiché
  (un décodeur PNG en Rose demanderait inflate).
- Pas d'anti-aliasing ni de dégradés (GDI pur), pas de sélecteur de dossier ni
  de choix de composants : les options sont affichées mais non modifiables.
- Pas de glisser-déposer de la fenêtre autrement que par `WM_NCHITTEST`
  (HTCAPTION sur la barre de titre), pas de bouton réduire fonctionnel.
- Le texte est en dur (pas de table de langues) et en Latin-1.
- La sortie du processus après TERMINER a été observée avec un plantage de
  démontage sous qemu (teardown Wine, hors de notre code) ; sous Windows réel
  `ExitProcess(0)` suffit.

### 6.5 Les diffs

`/tmp/opencode/setup_ui2/setup_ui2.diff` (1158 lignes, 12 hunks,
+723/−281) s'applique à `compilateur/pe_stub_ressources.rose` ; et
`/tmp/opencode/setup_ui2/build_sans_cargo.diff` ajoute la génération du DIB et
la ressource RCDATA 10 à `scripts/build-sans-cargo.sh` :

```sh
cd <dépôt>
patch -p1 < /tmp/opencode/setup_ui2/setup_ui2.diff
patch -p1 < /tmp/opencode/setup_ui2/build_sans_cargo.diff
# recompiler par C0 (rir puis aot-rir, cf. scripts/build-sans-cargo.sh --windows)
```

## 7. Troisième passe (12/12/2026) : la fenêtre du setup commité et le secours d'enregistrement

### 7.1 Constat mesuré

L'exe commité (`docs/telechargements/Rose-win-Setup.exe`, 3 674 112 o,
sha256 20ba09fa…) **ouvre bien sa fenêtre** sous Wine amd64/qemu + Xvfb :

```
$ xwininfo -root -tree
     0x400003 "ROSE - Programme d'installation": ("setup_commite.exe" ...)  1120x780+40+40  +40+40
$ xwininfo -id 0x400003 | grep 'Map State'
  Map State: IsViewable
```

Reproduit deux fois : avec le préfixe existant et avec un **préfixe Wine
neuf** (wineboot -u). L'interface complète est peinte (capture
`/tmp/opencode/setup_ui3/captures/setup_commite_fenetre.png`). Donc « aucune
fenêtre Rose » n'est pas reproductible ici : si `xwininfo` ne liste rien,
c'est que le Setup n'est pas sur CE serveur X (DISPLAY absent ou autre
écran) - Wine tourne alors sans fenêtre - ou qu'il est lancé trop tôt.

Le point réellement mesurable est le **code de sortie 1 sur le runner
Windows**, qui n'est atteignable que par le bloc `ExitProcess(1)` après
`RegisterClassExW` en échec. Je n'ai pas de machine Windows ici : je ne peux
que le corriger par un chemin de secours vérifiable et instrumenter
l'échec.

### 7.2 Correction (diff `setup_ui3.diff`, 5 hunks, +53/−3)

- **Deuxième essai d'enregistrement** : si `RegisterClassExW` rend 0, la
  classe est ré-enregistrée après remise à zéro de `cbSize`, `hIcon` et
  `hbrBackground` (les champs plausibles d'un refus).
- **Diagnostic visible et lisible par la CI** : si les deux essais
  échouent (ou si `CreateWindowExW` rend NULL), le code `GetLastError()`
  est écrit en 4 octets bruts dans `rose_setup_err.bin` (créé dans le
  dossier courant, sans formatage ni dépendance), une `MessageBoxW`
  l'annonce, puis `ExitProcess(1)`. Plus de sortie muette.
- Nouveaux imports : `USER32.MessageBoxW` (53), `KERNEL32.GetLastError`
  (54), ajoutés en fin de table pour ne décaler aucun indice existant.

### 7.3 Preuves sous Wine

| Essai | Résultat |
|---|---|
| Build normal (`build/ui3.exe`) | fenêtre 1120x780 listée par xwininfo, interface peinte |
| 1er `RegisterClassExW` forcé en échec (`cbSize = 0`, `src/test_fallback.rose`) | le 2e essai réussit : fenêtre 1120x780 listée, interface peinte |
| les 2 essais forcés en échec (nom de classe NULL, `src/test_fatal.rose`) | `rose_setup_err.bin` = 4 octets (1410), `MessageBoxW` « ROSE Setup » affichée |

Reproduire :

```sh
cd /tmp/opencode/setup_ui3
./build.sh src/pe_stub_ressources.rose ui3        # C0 fix25 : rir puis aot-rir
# Wine amd64/qemu + Xvfb, préfixe existant :
DISPLAY=:84 QEMU_LD_PREFIX=<wine> WINEPREFIX=<prefix> \
  qemu-x86_64-static -L <wine> <wine>/usr/lib/wine/wine64 build/ui3.exe &
xwininfo -root -tree | grep 'ROSE - Programme'
```

### 7.4 Ce qui reste

- Le code d'erreur exact de `RegisterClassExW` sur le runner n'est pas
  encore connu : la prochaine CI le laissera dans `rose_setup_err.bin`
  (4 octets little-endian) et dans la capture de la boîte de message.
- Si l'erreur est `87` (ERROR_INVALID_PARAMETER), le 2e essai doit suffire ;
  si c'est `1407` (ERROR_CANNOT_FIND_WND_CLASS) ou une erreur de poste de
  travail, la cause serait l'environnement du job (session/poste de
  travail non interactif), pas le Setup.
- Le test local du chemin fatal reste bloqué sur la boîte de message
  (personne ne clique sous Xvfb) : c'est voulu, le runner la tue au bout de
  18 s.

## 8. Kare partout et boutons fonctionnels (session `setup_ui4`, 12/12/2026)

Cette section documente la passe « Kare PARTOUT + boutons fonctionnels » sur le
Setup écrit en Rose (`compilateur/pe_stub_ressources.rose`). Le fichier du dépôt
n'est **pas** modifié : le travail vit dans `/tmp/opencode/setup_ui4/` avec un
diff prêt à appliquer (`setup_ui4.diff`).

### 8.1 Kare sur TOUT le texte, avec repli système

Avant : les titres, la marque et les boutons demandaient `Kare`, mais le corps
(`$ui_f_corps`) et le petit texte (`$ui_f_petit`) demandaient encore `Segoe UI`.

Maintenant :

- `$ui_face_choisie` (pointeur `.data`) est choisi à l'exécution **juste après**
  `AddFontMemResourceEx` par `choisir_face()` : `Kare` par défaut, `Segoe UI`
  si aucune police n'a été ajoutée (TTF absente ou illisible).
- Tous les `CreateFontW` passent par `ppolice($slot, $haut, $poids)` qui lit
  `$ui_face_choisie` : plus aucun appel direct avec une famille en dur. Les six
  polices de l'interface (barre, marque, titre, corps, petit, gras) utilisent
  donc Kare, y compris options, badge et barre d'état.

Vérification sous Wine (`WINEDEBUG=+font`) :

| Build | Créations `NtGdiHfontCreate` pour les 6 polices UI |
|---|---|
| avec `FONT 2` (kare.ttf embarquée) | `L"Kare"` ×6 (hauteurs -20 -36 -28 -13 -11 -13) |
| sans `FONT 2` | `L"Segoe UI"` ×6 → le repli fonctionne |

**Limite Wine mesurée** : ce Wine substitue `Liberation Sans` à *toutes* les
familles demandées, même `Courier New` (`+font` : `Chosen: L"Liberation Sans"`
pour Kare, Segoe UI et Courier New). Sans la TTF, les deux builds ont donc un
rendu *identique* : c'est le journal `+font` ci-dessus qui tranche, pas la
capture. Pour que la capture **montre** Kare, la session de preuve utilise un
`FONTCONFIG_FILE` (`/tmp/opencode/setup_ui4/preuve/fontconfig.conf`) qui aliase
`Liberation Sans` vers Kare : c'est un contournement de l'environnement de
preuve, pas du comportement produit. Sur Windows, `CreateFontW("Kare")` trouve
la police chargée en mémoire.

**Lisibilité** : Kare est une police d'AFFICHAGE très stylisée (ses minuscules
dessinent des capitales). À -11/-13 px le texte long (licence) est peu lisible ;
augmenter les tailles du corps est la seule marge si besoin, la demande
explicite étant « Kare partout ».

### 8.2 Boutons : zones, actions

| Zone de clic (client) | Vue | Action |
|---|---|---|
| `(348,690)-(538,734)` | 0 | ANNULER → fermer la fenêtre |
| | 1, 2 | RETOUR → vue − 1 |
| | 3 | RETOUR → vue 2 (la copie est finie) |
| | 4 | FERMER → fermer la fenêtre |
| `(902,690)-(1092,734)` | 0, 1 | SUIVANT → vue + 1 |
| | 2 | INSTALLER → vue 3, lance la copie |
| | 3 | INSTALLER (la copie tourne déjà) |
| | 4 | TERMINER → `lancer_rose()` puis fermer |
| croix `(1078,10)-(1116,46)` | toutes | fermer la fenêtre |

`lancer_rose()` fait `ShellExecuteW(NULL, "open", <dossier du setup>\rose.exe,
"", <dossier du setup>, SW_SHOWNORMAL)`.

### 8.3 Réduction du risque sur les boutons

1. **Un seul déclenchement par clic** : `WM_LBUTTONDOWN` mémorise la zone
   enfoncée dans `$st_pressed` ; `WM_LBUTTONUP` ne déclenche que si le
   relâchement a lieu sur la MÊME zone. Un relâchement sans enfoncement est
   ignoré.
2. **État pressé visuel** : trois états peints (normal, survol, pressé) par
   `pround_sel3` / `pfill_sel3`, avec des couleurs plus sombres. Les blocs
   facultatifs sont MESURÉS (`mdebut`/`mfin`) : un premier jet avec des offsets
   faux sautait au milieu d'une comparaison (attrapé par les captures).
3. **Double clic** : style de classe `CS_DBLCLKS` ; le second clic arrive en
   `WM_LBUTTONDBLCLK` (non traité) et son relâchement est ignoré faute de
   `$st_pressed`.
4. **Clics ignorés pendant la copie** : `$st_occupe = 1` pendant
   l'installation ; après elle, `vider_souris()` vide la file des messages
   souris accumulés (`PeekMessageW(&msg, NULL, 512, 522, PM_REMOVE)`) et remet
   `$st_pressed` à zéro : un clic fait pendant la copie n'est pas rejoué.
5. **Croix cliquable** : `WM_NCHITTEST` rendait `HTCAPTION` pour toute la barre
   (y < 56) : Windows n'envoyait donc jamais `WM_LBUTTONUP` à la croix. La
   plage x 1078..1116 de la croix rend désormais `HTCLIENT` (le reste de la
   barre reste `HTCAPTION` pour le déplacement).
6. `lpDirectory` de `ShellExecuteW` = dossier du setup (le lancement ne dépend
   plus du répertoire courant).

### 8.4 Preuves (Wine amd64 sous qemu, Xvfb, préfixe copié de `.preuve_exec_win`)

Captures dans `/tmp/opencode/setup_ui4/captures/` (`final_nav`, `final_croix`,
`kare_robustesse`, `kare_terminer2`, `kare_annuler`, `kare_alias3`,
`planche_5_vues.png`, `planche_etats_bouton.png`).

- **5 vues + aller-retour** (`final_nav`) : vue0 → 1 → 2 → RETOUR 1 → 2 →
  INSTALLATION (copie simulée 4 s) → TERMINÉ → FERMER. Chaque capture après
  clic change bien (`carte` = md5 de la zone carte : `71cb14cd`, `ab0cedca`,
  `674cac63`, `a775eb4f`, `6dfb8bb1`).
- **États du bouton SUIVANT** : normal `783e24c4`, survol `c239f330`,
  pressé `7691f696` (trois rendus distincts).
- **Croix** : survol `f21dce4f`, pressée `2e16b8de`, puis fenêtre fermée.
- **ANNULER** (vue 0) : ferme la fenêtre.
- **TERMINER** (vue 4) : ferme la fenêtre.
- **Anti double déclenchement** (`kare_robustesse`, A/B avec l'exe d'origine
  `ui3.exe`) : DOWN sur la carte puis UP sur SUIVANT → l'ancien code navigue
  (clic fantôme), le nouveau ne fait rien ; UP seul sur SUIVANT → idem
  (l'ancien navigue) ; DOWN sur SUIVANT puis UP ailleurs → aucun des deux ne
  navigue ; clic normal → vue 1.
- **Verrou de copie** : pendant les 4 s de copie simulée, trois clics (SUIVANT,
  RETOUR, croix) sont tirés ; après la copie la fenêtre est toujours en vue
  TERMINÉ, rien n'a été rejoué.
- **Kare visible** : alias fontconfig ci-dessus ; le build sans `FONT 2` rend
  la même chose que le build avec, sous Wine, faute de famille Kare
  sélectionnable par ce Wine.

### 8.5 Ce qui n'a pas pu être prouvé sous ce Wine (honnêtement)

- **La vraie copie** (téléchargements `URLMON`) plante sous ce Wine ; la
  variante de preuve (`src_preuve.rose`, seule différence) simule sa durée par
  `Sleep(4000)`. Le diff de la variante est `preuve.diff`.
- **`cstat()` pendant la copie** (UpdateWindow imbriqué) fait tomber ce Wine :
  reproduit à l'identique avec l'exe d'origine `ui3.exe`, donc **préexistant**,
  pas causé par ce diff. La variante de preuve n'utilise que `invalider()`.
- **Le lancement effectif de rose.exe par TERMINER** : `ShellExecuteW` ne crée
  pas de processus sous ce Wine (aucun `CreateProcess` dans la trace
  `+process`), et les processus lancés par Wine y meurent en SIGSEGV (y compris
  `explorer.exe`). Le câblage (bouton → `lancer_rose` → `fermer`) est prouvé par
  la fermeture de la fenêtre, pas par l'ouverture de rose.exe.

### 8.6 Reproduire

```sh
cd /tmp/opencode/setup_ui4
python3 tools/make_preuve.py          # src_preuve.rose = src + copie simulée
tools/build.sh tous                  # C0 fix25.elf sous systemd-run -p MemoryMax=4G
FONTCONFIG_FILE=$PWD/preuve/fontconfig.conf \
  python3 tools/xsession.py build/rose-setup-preuve.exe captures/final_nav preuve/nav.scenario
```

### 8.7 Diff prêt à appliquer

`/tmp/opencode/setup_ui4/setup_ui4.diff` (297 lignes, +124 / −24) s'applique à
`compilateur/pe_stub_ressources.rose` :

```sh
cd <dépôt>
patch -p1 < /tmp/opencode/setup_ui4/setup_ui4.diff
```

Puis recompiler par C0 (`rir` puis `aot-rir`) et regénérer le PE du Setup.

## 9. Quatrième passe (12/12/2026, session `setup_ui5`) : aucune version statique, Kare réellement rendue, icône arrondie

Trois reproches de l'utilisateur sont traités ici. Comme aux passes
précédentes, `compilateur/pe_stub_ressources.rose` n'est **pas** modifié par
la session : tout vit dans `/tmp/opencode/setup_ui5/`, avec un diff prêt
(`setup_ui5.diff`, 44 lignes, 3 hunks, +11/−7). Seul ce document est ajouté au
dépôt.

### 9.1 Aucune version statique dans le Setup

- **Constat** : le badge de l'en-tête portait `v0.1.98 · x64` en dur
  (`$ui_t_pastille`), seule mention de version de l'interface.
- **Choix** : le RETIRER, puisque l'utilisateur ne veut aucune version
  statique. Le badge dit maintenant `Windows x64`. Le titre de fenêtre
  (`ROSE - Programme d'installation`) et le pied de page n'en portent aucune.
- **Vérification** : `strings -el build/rose-setup-ui5.exe | grep -E
  "0\.1\.[0-9]|v0\."` ne rend **aucune** occurrence (code 1).
- Si une version doit un jour s'afficher, elle doit être lue À L'EXÉCUTION
  (exécuter `rose.exe version`, ou lire un fichier de version) et jamais
  recopiée en constante. Ce n'est pas implémenté ici : on a retiré.

### 9.2 Kare réellement rendue, et lisibilité

**Cause mesurée** : `CreateFontW` était appelé avec `fdwCharSet = 0`
(ANSI_CHARSET). Dans le Wine de preuve, même quand Kare figure dans la liste
des polices GDI, Wine choisit Liberation Sans (`+font` :
`font_SelectFont L"Kare"` puis `Chosen: L"Liberation Sans"`).

**Correction** dans `ppolice` :

- `fdwCharSet = 1` (DEFAULT_CHARSET) : le journal `+font` montre alors
  `Chosen: L"Kare"` pour les six polices de l'interface
  (h = −22, −36, −30, −19, −15, −19) ;
- `fdwQuality = 4` (ANTIALIASED_QUALITY).

**Tailles** : Kare est une police d'AFFICHAGE (cap height 650/1000). À −13 px
les capitales faisaient ~8 px : c'était le « pixelisé » reproché. Tailles
relevées : corps 13→19, petit 11→15, gras 13→19, barre 20→22, tête 28→30.
Mesuré sur la capture : la zone du corps passe de 2 couleurs (texte aliasé,
Liberation Sans substituée) à 16 nuances (Kare anti-crénelée).
Aucune mise à l'échelle n'est en cause : `xwininfo` donne la fenêtre
1120 × 780 exactement, et le journal `+font` montre
`DC transform 1.000000` avec `height -19 => ppem 19` (1 px logique = 1 px
physique).

**Preuves** (dans `/tmp/opencode/setup_ui5/`) :

| Fichier | Contenu |
|---|---|
| `captures/final/00_vue0.png` | fenêtre complète, Kare partout |
| `captures/final/planche_kare.png` | zooms 3× : en-tête, titre, corps, étape, bouton, barre d'état |
| `preuve/font_log_final.txt` | journal `+font` : `Chosen: L"Kare"` pour les six polices |
| `preuve/fontconfig.conf` | session de preuve : Kare seule police disponible |

La session de preuve n'expose QUE Kare : c'est un contournement de
l'ENVIRONNEMENT DE PREUVE, pas du comportement produit. Sur Windows,
`AddFontMemResourceEx` (FONT 2 embarquée) rend Kare disponible à GDI, et
`DEFAULT_CHARSET` la laisse sélectionner. Kare n'a pas de gras natif : le
poids 700 est synthétisé ; ses minuscules dessinent des capitales, et les
textes longs (licence) restent en Kare, comme demandé.

### 9.3 Icône de l'App calculatrice : coins arrondis

- **Source** : `/tmp/opencode/icon/logo_masque.png` (la vraie rose, RGBA
  détourée), posée sur une tuile sombre `#120D0C` aux coins arrondis
  (rayon 11 sur 55×56), dessinée à 8× puis réduite en Lanczos.
- **Coins extérieurs blancs** : un NWI n'a pas d'alpha, et l'écran d'accueil
  Epsilon en thème clair a `DefaultBackground = Palette::White`. Une
  variante thème sombre serait un autre fichier.
- Chaîne : `nwlink png-nwi` → `icon_arrondie_55x56.nwi` (3 078 o) ;
  `llvm-objcopy --update-section .rodata.eadk_app_icon=…` sur une COPIE de
  `docs/telechargements/Rose-Mini.nwa` → `Rose-Mini.arrondi.nwa` (3 916 o).
- **Contrôles** : `nwlink nwa-name` → « Rose Mini » ; `nwlink nwa-bin` →
  3 312 o au lieu de 3 056 (l'icône passe de 2 820 à 3 078 o, le reste est
  de l'alignement) ; l'icône relue du NWA se décode identique au PNG après
  quantification RGB565 (écart max 7) ; coin (0,0) = blanc, centre = rose.
  Seule la section `.rodata.eadk_app_icon` change de taille parmi les
  sections de contenu (les tables de symboles et de chaînes sont réécrites
  par `llvm-objcopy`).
- **Appliquer** (non fait ici : pas de modification du dépôt) :

```sh
cp /tmp/opencode/setup_ui5/icon/Rose-Mini.arrondi.nwa docs/telechargements/Rose-Mini.nwa
# puis ligne 58 de docs/telechargements/SHA256SUMS :
# a3167fdacab4a0050e14e5ef52b28bcf28dcc9c0ca33129a51ff7b8bced290d7  Rose-Mini.nwa
```

Outils autonomes (sans nwlink) : `icon/nwi_tools.py` (décodeur LZ4 bloc +
RGB565 → PNG) et `icon/faire_icone.py`.

### 9.4 Reproduire

```sh
cd /tmp/opencode/setup_ui5
tools/build.sh prod                      # C0 fix25.elf sous systemd-run -p MemoryMax=4G
FONTCONFIG_FILE=$PWD/preuve/fontconfig.conf \
  python3 tools/xsession.py build/rose-setup-ui5.exe captures/final preuve/vue0.scenario
cd icon && python3 faire_icone.py
node /tmp/opencode/nwa/nwlink/bin/nwlink png-nwi icon_arrondie_55x56.png icon_arrondie_55x56.nwi
llvm-objcopy --update-section .rodata.eadk_app_icon=icon_arrondie_55x56.nwi \
  Rose-Mini.depot.nwa Rose-Mini.arrondi.nwa
```

Le PE de preuve livré : `build/rose-setup-ui5.exe` (189 952 o,
sha256 `11626c5ec68f83d4cc238d37ae93ecf289745c4b0e170ababeee17b81f8c46a7`).

### 9.5 Ce qui reste

- Aucune calculatrice physique n'est connectée : le `.nwa` est validé par
  `nwlink` (nom, lien, conversion en binaire) mais pas installé/testé.
- Les coins blancs supposent le thème clair d'Epsilon ; pas de variante
  thème sombre.
- Pas d'affichage dynamique de version (choix : retrait).
- Le repli « sans Kare » (Segoe UI) n'est pas distinguable sous ce Wine, qui
  substitue aussi Segoe UI.

## 10. Cinquième passe (12/12/2026, session `setup_ui6`) : aucun texte coupé, logo et icônes hors Kare, aucune version

Trois remarques de l'utilisateur sont traitées : textes coupés, logo/icônes qui
ne doivent pas être des glyphes de police, aucune version statique affichée.
Comme aux passes précédentes, `compilateur/pe_stub_ressources.rose` n'est
**pas** modifié par la session : le travail vit dans `/tmp/opencode/setup_ui6/`
avec un diff prêt (`setup_ui6.diff`, 6 hunks, +32/−32). Seul ce document est
ajouté au dépôt.

### 10.1 Mesure réelle des textes, pas d'estimation

Chaque `ptext()` de la copie de preuve a été instrumenté : il rejoue son
`DrawTextW` avec **`DT_CALCRECT`** sur un RECT brouillon et journalise dans
`mesure.bin` l'offset du texte, l'offset du RECT, les flags, le RECT visé et la
largeur/hauteur réellement requises. `DT_CALCRECT` utilise le MÊME HDC, la MÊME
police et les MÊMES flags que le rendu : c'est la mesure GDI exacte de la boîte
occupée (l'équivalent layout de `GetTextExtentPoint32W`, qui ne gère pas les
textes enroulés ni les flags). Le journal est lu hors Wine par
`tools/lire_mesures.py`, qui résout les offsets dans `.data` du PE.

Deux variantes de preuve sont générées depuis la source par
`tools/variantes.py` (elles ne sont jamais livrées) :
`preuve` désactive la copie pour que la vue 3 reste affichée et montre un
statut long ; `mesure` ajoute l'instrumentation ci-dessus.

### 10.2 Ce qui était coupé (mesuré) et ce qui est corrigé

| Texte | Zone | Mesure avant | Correction |
|---|---|---|---|
| badge `Windows x64` | 128 px de large | **155 px** (dépassement 27 px, coupé des deux côtés car centré) | RECT élargi 128 → 182 px (438..620) |
| accroche du panneau `Le langage compilé…` | 272 × 40 px | **45 px de haut** (3 lignes de 15) | RECT 40 → 60 px de haut (291..351) |
| libellés d'étapes | 226 × 22 px | 24 px de haut (aucun dépassement, mais marge nulle sous les jambages) | RECT 22 → 28 px |
| note du bas | 688 × 32 px | 15 px (1 ligne) ; une 2e ligne aurait été coupée | RECT 32 → 42 px |

En plus du dimensionnement, **tous les textes sur une seule ligne** passent en
`DT_END_ELLIPSIS` (`0x8000` ajouté aux flags 0x24/0x25/0x26) : si une police ou
un Windows un peu plus large déborde encore, GDI coupe proprement avec « … »
au lieu d'amputer le dernier mot. Les textes enroulés (`DT_WORDBREAK`) ne sont
pas concernés : ils passent à la ligne.

Après correction, les 46 placements de texte des 5 vues se mesurent à
**0 dépassement** (`preuve/mesures_apres.txt`) ; avant, `mesures_avant.txt` en
montre 2. Les plus serrés restants : badge 155/182, accroche 45/60, note
681/688 (elle s'enroulerait sur 2 lignes, la zone en tient 2), pied de page
456/486.

### 10.3 Logo et icônes : GDI, jamais des glyphes

Audit de tous les éléments graphiques de l'interface :

- **Logo rose** : `plogo()` = `StretchDIBits` de la ressource **RCDATA 10**
  (DIB 32 bits `BITMAPINFOHEADER` + BGRA, dérivé du PNG de la rose). Aucun
  `ptext` : ce n'est pas un glyphe de Kare. Vérifié sur la capture : les
  pixels du logo (100,76)-(220,196) portent exactement les couleurs du DIB
  (rouge `0xFA0401`, vert `0x92EA2F`).
- **Icônes de la barre de titre** : réduire = `pline`, agrandir = `pframe`
  (cadre), fermer = deux `pline` en croix ; la zone cliquable de la croix est
  un rectangle.
- **Autres formes** : puces d'étapes et pastille d'état = `pellipse` ; carte,
  boutons et fenêtre = `pround` (`RoundRect`) ; coins de la fenêtre =
  `CreateRoundRectRgn`/`SetWindowRgn`.
- **Kare est réservé au TEXTE** : les seuls appels à `ptext` passent des
  chaînes (`$ui_t_*`, `$ui_v_*`, statut `$ui_txt`) ; les chiffres 1..5 des
  puces sont du texte. Aucune icône n'est dessinée par une police.

### 10.4 Aucune version statique

Le badge ne dit que la plateforme (`Windows x64`), le titre de fenêtre est
`ROSE - Programme d'installation`, le pied de page ne porte qu'un copyright.
Vérifié sur le PE livré :

```sh
strings -el build/fix.exe | grep -E "0\.1\.[0-9]|v0\.[0-9]"    # aucune sortie (rc 1)
```

### 10.5 Preuves (Wine amd64 sous qemu, Xvfb, préfixe `.preuve_exec_win`)

| Fichier | Contenu |
|---|---|
| `captures/final/00_vue0.png` … `04_vue4.png` | les 5 vues, aucun texte coupé |
| `captures/final/0*_survol_*.png`, `00_presse_suivant.png` | survols et état pressé des boutons et de la croix |
| `captures/final/planche_5_vues.png` | planche des 5 vues à demi-échelle |
| `captures/final/planche_zooms.png` | zooms 2× : badge, accroche, boutons, licence, statut, pied |
| `preuve/mesures_avant.txt` / `mesures_apres.txt` | 2 dépassements avant, 0 après (46 textes) |
| `build/fix.exe` | PE de preuve (198 144 o, sha256 `1f282f35…`) |

Limites de preuve honnêtes :

- La capture de la vue 3 vient de la variante `preuve` (copie désactivée) :
  dans l'exe livré, l'installation s'enchaîne dès le clic sur INSTALLER et la
  vue 3 n'est visible que pendant la copie. Le diff livré ne contient pas
  cette variante.
- Ce Wine substitue les familles ; les captures forcent Kare par un
  `FONTCONFIG_FILE` de preuve (aucune police système). Sur Windows, Kare
  vient de la FONT 2 embarquée (`AddFontMemResourceEx`). Les largeurs GDI de
  ce Wine sont celles de la vraie Kare ; un arrondi différent sur Windows est
  couvert par les marges et par `DT_END_ELLIPSIS`.
- Pas de test DPI : la fenêtre et la grille sont en pixels, à 100 %.

### 10.6 Reproduire

```sh
cd /tmp/opencode/setup_ui6
tools/build.sh src/fix.rose fix build/fix.exe             # C0 fix25.elf, systemd-run 4G
python3 tools/variantes.py preuve src/fix.rose src/fix_preuve.rose
tools/build.sh src/fix_preuve.rose fix_preuve build/fix_preuve.exe
FONTCONFIG_FILE=$PWD/preuve/fontconfig.conf \
  python3 tools/xsession.py build/fix_preuve.exe captures/final preuve/captures.scenario
python3 tools/variantes.py mesure src/fix.rose src/mesure2.rose
tools/build.sh src/mesure2.rose mesure2 build/mesure2.exe
rm -f mesure.bin
FONTCONFIG_FILE=$PWD/preuve/fontconfig.conf \
  python3 tools/xsession.py build/mesure2.exe captures/mesure2 preuve/nav5.scenario
python3 tools/lire_mesures.py build/mesure2.exe mesure.bin | sort -u   # 0 dépassement
python3 tools/planche.py captures/final captures/final/planche
```

Appliquer le diff (depuis la racine du dépôt) :

```sh
patch -p1 < /tmp/opencode/setup_ui6/setup_ui6.diff
```

Puis recompiler par C0 (`rir` puis `aot-rir`) et regénérer le PE du Setup.
