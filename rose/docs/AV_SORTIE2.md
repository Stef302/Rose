# AV restante du rose.exe PE : analyse et correctifs

**Date** : 2026-12-11. **Dépôt** : worktree `fork-rose-0198-release`, exe de
référence `docs/telechargements/rose.exe`, md5 `69733e451726daf9ddd0de12c7c29b15`
= l'asset `rose.exe` de la release latest (téléchargé et comparé : même md5).

## TL;DR

L'AV restante n'est plus dans le démontage de `ExitProcess` : c'est un
**déréférencement de descripteur nul** dans `sous_chaine`, atteint quand
`lire_texte` échoue. Deux défauts se cumulent dans l'émetteur PE :

- **R1** (`x_emit_read_file`, chemin d'erreur, `emetteur_pe_x64.rose:2315`) :
  sur `CreateFileA` = `INVALID_HANDLE_VALUE`, le code rend `x_movimm(0, 0)`
  avec le commentaire « chaîne vide ». `0` n'est PAS une chaîne vide : c'est
  l'entier étiqueté 0. `sous_chaine` le masque (`& -8`) et lit `[0+8]` →
  AV `0xC0000005` à l'adresse 8.
- **R2** (`x_emit_sous`, `:1622-1640`) : les trois bornes `a = min(a, ncp)`,
  `b = max(b, a)`, `b = min(b, ncp)` chargent la borne dans R10 puis
  réécrivent **RAX** au lieu de R10 : la borne ne s'applique jamais. Dès que
  `b > ncp`, la boucle de scan lit au-delà du descripteur (lecture hors bloc ;
  sous page heap = page de garde = AV).

Correctif : deux hunks dans `compilateur/emetteur_pe_x64.rose`
(`/tmp/opencode/av_sortie2/patch_av_sortie2.diff`), 15 octets de code émis en
plus. Moteur complet réémis avec l'émetteur corrigé : md5
`72dedcc56368e09a24a2f2abdeb04638`, **même taille 2 773 504 o** que la release,
`version`/`aide`/`info` sous Wine rc=0.

## 1. D'où vient la preuve

Le workflow `verify-windows.yml` (run GitHub 48752605004, 09:17, exe release
courant, page heap complet) a produit un dump **postérieur au correctif
d'alignement** : artefact `dump-rose`, `rose.exe_261211_091712.dmp` (46,8 Mo),
récupéré avec `gh` (compte Stef302 vérifié). C'est le seul AV capturé par ce
run : `version` et `info` sous page heap (procdump) sortent rc=0, et `aide`
sort rc=0 à l'étape normale (log du run).

Le dump est celui de la 3e invocation `procdump … -x dumps .\rose.exe
essai2.rose` (`essai2.rose` = `>> 2 + 2`) : l'AV se produit donc quand on
**exécute un programme**, pas à la sortie d'une commande simple.

## 2. Chaîne de faute (dump 091712)

Déroulée à la main (le `.pdata` de rose.exe ne décrit qu'une seule
RUNTIME_FUNCTION générique, cf. AV_SORTIE §6b ; les trames rose.exe sont
retrouvées par la chaîne rbp, les noms par RVA d'exe) :

```
#00 rose.exe+0x2a265c   mov r10, [rax+8]      rax=0  ← FAUTE (lecture à 0x8)
#01 rose.exe+0x2a4cb1   wrapper sous_chaine : call 0x2a2627
#02 rose.exe+0x36b00    $principal, retour du call 0x2a4ca1
#03 kernel32!BaseThreadInitThunk
```

- `ExceptionInformation = [0, 8]` : lecture de 8 octets à l'adresse 8.
- RCX = 0 à la faute (après `and rcx, -8`), donc le 1er argument de
  `sous_chaine` était l'entier étiqueté 0.
- Au site d'appel `0x140036afb` : `rcx=[rbp-0x118]`, `rdx=[rbp-0x120]=0`,
  `r8=[rbp-0x128]=0x20`. Ces offsets sont `x_arg_off(2, i)` : (0, 0, 4).
- Juste après le retour, le code construit le littéral `"rir\n"`
  (`mov [rax+0x18], 0x72 … 0x0a`) et compare : c'est exactement l'op
  **1485** du `$principal` du RIR (`moteur_complet.rir:32343+`) :
  `(bin == (app sous_chaine (v mc_cached) (n 0) (n 4)) (s "rir\n"))`,
  précédée de l'op 1484 `affect_ast slot 260 = (app lire_texte (v mc_cache))`.
  `mc_cached` valait donc `lire_texte(cache)` = entier 0.

Note : le `et` du RIR n'est PAS court-circuitant dans l'émetteur (`x_eval`
évalue les deux opérandes), donc `sous_chaine` est appelée même quand
`longueur(mc_cached) > 4` est faux.

## 3. R1 : le chemin d'erreur de `lire_texte` rend l'entier 0

`x_emit_read_file` (`:2315`) :

```
  x_mark($Lerr)
  si ($comme_chaine == 1) {
    x_movimm(0, 0)                   # chaîne vide   ← FAUX
  } sinon { … }
```

`0` = entier étiqueté 0, pas un descripteur. Le moteur ELF, lui, rend une
erreur propre ; mais le cache du moteur est optionnel (il teste
`longueur($mc_cached) > 4` avant de s'en servir) : la sémantique voulue est
bien « chaîne vide ». Correctif : construire une vraie chaîne vide étiquetée
(`make_str` avec ncp=0, noct=0 : RCX n'est pas lu quand noct=0).

## 4. R2 : les bornes de `sous_chaine` ne sont jamais appliquées

`:1622-1640`, exemple (les trois sont identiques) :

```
  # a = min(a, ncp)
  x_mem(139, 0, -56); x_mem(139, 10, -40); x_cmp(0, 10)
  x_branch(142, $Lca2)                       # jle
  x_mem(139, 10, -40); x_mem(137, 0, -56)   # ← écrit RAX (= a), pas R10 (= ncp)
```

Désassemblé sur le PE (prog5) : `mov r10,[rbp-0x28]; mov [rbp-0x38],rax` où
RAX = a inchangé. Conséquence mesurée : `sous_chaine("", 0, 4)` rend 4 octets
lus APRÈS le descripteur de 24 octets (« INAL » = le bloc voisin). Sous page
heap, un bloc de 24 o est collé à la page de garde : cette lecture = AV.
Correctif : écrire R10 (`x_mem(137, 10, …)`), aux trois endroits.

## 5. Banc réduit sous Wine (A/B)

Préfixe `.preuve_exec_win` (Wine amd64 sous qemu-x86_64), émetteurs
reconstruits avec `fix23.elf` (`rir` + `aot-rir`) :

| émetteur | programme | résultat Wine |
|---|---|---|
| `base` = source actuelle | `$s=lire_texte(abs); >> sous_chaine($s,0,4); >> 42` | **rc=124** (blocage, descripteur nul) |
| `fix` R1 seulement | idem | rc=0, sortie `65 00 78 00 34 32` = `e\0x\0` puis `42` (lecture hors bloc) |
| `fix` R1+R2 | idem | **rc=0, sortie `42`** |
| `base` | `>> sous_chaine("abcdef",1,4); …; >> sous_chaine("",0,4); …; >> 42` | `bcd\|INAL\|42` |
| `fix` R1+R2 | idem | `bcd\|\|42` |
| `base` | bornes : `sous_chaine("abcdef",0,100)`, `("abc",5,2)`, `("abcdef",3,3)` | `abcdefXDG_RUNTIM…` (mémoire lue APRÈS le bloc !), `abcdef` pour `("abcdef",3,3)` |
| `fix` R1+R2 | idem | `abcdef\|…\|…\|42` : bornes appliquées, résultats vides corrects |

Cohérence : l'émetteur `base` reconstruit est **octet pour octet** celui qui a
produit la release (`md5 ea08cc62…` identique à
`/tmp/opencode/win_build/emetteur_pe_x64.elf`, RIR `584a530d…` identique).

Reproduction (C0 = `.../rose-release-0198-build/fix23.elf`) :

```
fix23.elf rir fix.rose > fix.rir && fix23.elf aot-rir fix.rir   # produit ./fix
./fix prog.rir > prog_fix.exe
qemu-x86_64-static -L .preuve_exec_win/wine-amd64 \
  .preuve_exec_win/wine-amd64/usr/lib/wine/wine64 prog_fix.exe
```

## 6. Moteur complet réémis avec l'émetteur corrigé

`./fix /tmp/opencode/win_build/moteur_complet.rir` →

- `rose_fixed.exe`, 2 773 504 o (même taille que la release), md5
  `72dedcc56368e09a24a2f2abdeb04638` ;
- `.text` 0x2a44df (+15 o), 1407 prologues, **0 non aligné 16**, entrée
  `0x900` comme la release ;
- sous Wine : `version` rc=0, `aide` rc=0, `info` rc=0 (sorties identiques
  à la release) ;
- exécution d'un programme (`>> 2+2`) : sous Wine/qemu le moteur rend rc=1
  sans sortie, **avant comme après correctif** (limite de l'environnement
  Wine, pas une régression) ; la preuve de l'AV éliminée est le banc réduit
  (§5) et le dump Windows (§2).

## 7. Diff prêt à appliquer

`/tmp/opencode/av_sortie2/patch_av_sortie2.diff` :

```diff
--- a/compilateur/emetteur_pe_x64.rose
+++ b/compilateur/emetteur_pe_x64.rose
@@ -1622,20 +1622,22 @@
   x_branch(137, $Lca)                        # jns
   x_movimm(0, 0); x_mem(137, 0, -56)
   x_mark($Lca)
-  # a = min(a, ncp)
+  # a = min(a, ncp) : la borne chargée est dans R10 -> c'est R10 qu'il faut
+  # réécrire (l'ancien code stockait RAX = a inchangé : la borne ne s'appliquait
+  # jamais, d'où lecture hors du descripteur quand b > ncp).
   x_mem(139, 0, -56); x_mem(139, 10, -40); x_cmp(0, 10)
   x_branch(142, $Lca2)                       # jle
-  x_mem(139, 10, -40); x_mem(137, 0, -56)
+  x_mem(139, 10, -40); x_mem(137, 10, -56)
   x_mark($Lca2)
   # b = max(b, a)
   x_mem(139, 0, -64); x_mem(139, 10, -56); x_cmp(0, 10)
   x_branch(141, $Lcb)                        # jge
-  x_mem(139, 10, -56); x_mem(137, 0, -64)
+  x_mem(139, 10, -56); x_mem(137, 10, -64)
   x_mark($Lcb)
   # b = min(b, ncp)
   x_mem(139, 0, -64); x_mem(139, 10, -40); x_cmp(0, 10)
   x_branch(142, $Lcb2)                       # jle
-  x_mem(139, 10, -40); x_mem(137, 0, -64)
+  x_mem(139, 10, -40); x_mem(137, 10, -64)
   x_mark($Lcb2)
   # data = desc + 24
   x_mem(139, 0, -32); x_addi(0, 24); x_mem(137, 0, -88)
@@ -2312,7 +2314,13 @@
   x_epilogue()
   x_mark($Lerr)
   si ($comme_chaine == 1) {
-    x_movimm(0, 0)                   # chaîne vide
+    # Chaîne VIDE étiquetée (tag 1, ncp=0, noct=0) : PAS l'entier 0, qui n'est
+    # pas un descripteur. sous_chaine(0, …) masque 0 et déréférence le
+    # descripteur nul -> AV 0xC0000005 (mesuré : dump page heap 091712, op 1485
+    # du $principal du moteur, sous_chaine(lire_texte(cache), 0, 4)).
+    x_movimm(2, 0)                   # RDX = ncp
+    x_movimm(8, 0)                   # R8  = noct (RCX n'est pas lu si noct = 0)
+    x_call_lbl($mkstr)
   } sinon {
     x_movimm(1, 32 + 8 * 8)
     x_call_lbl($alloc)
```

## 8. Limites honnêtes

- L'AV du dump 091712 est éliminée par construction sur le banc réduit ; pour
  le moteur complet, seules `version`/`aide`/`info` sont prouvées rc=0 sous
  Wine. L'exécution complète d'un programme sous Wine/qemu rend rc=1 sans
  sortie avant comme après correctif : Wine ne peut pas conclure ce point,
  le runner Windows reste la seule preuve rapide.
- Si une AV de **démontage** subsiste APRÈS un programme exécuté (ex. sur une
  machine où le cache existe déjà), elle n'est pas couverte par ce dump : il
  faudra un nouveau dump page heap d'un run qui dépasse l'op 1485 pour la
  localiser. Les deux correctifs ci-dessus sont nécessaires pour l'atteindre.
- Le `.pdata` du PE reste une seule RUNTIME_FUNCTION générique (AV_SORTIE §6b) :
  le déroulement Windows des trames rose.exe est faux, mais ce défaut ne cause
  pas l'AV (elle a lieu avant toute activité d'exception côté rose).
