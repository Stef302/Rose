# Émission PE x64 : où partent les ~90 minutes (temps)

**Horodatage** : 2026-12-11, worktree `fork-rose-0198-release` (HEAD `2cfd506` au moment des mesures).
**Constat daté, pas une consigne** : les chiffres ci-dessous sont des mesures de ce
jour ; ils sont à re-mesurer après tout changement de moteur, de RIR ou de machine.
Le worktree est partagé : HEAD a bougé depuis (`319d07b` à 09:17, travail concurrent),
donc re-mesurer sur la source courante avant de réutiliser ces chiffres.

**Résultat principal** : le temps d'émission du PE du moteur n'est pas lié aux
tables de noms ni aux listes de code, mais à **`sous_chaine`/indexation de chaîne,
qui coûtent O(i) au caractère i**. Deux boucles caractère par caractère étaient donc
O(n²) :

| boucle | rôle | coût avant | coût après |
|---|---|---|---|
| `x_lignes` | découpe du RIR en lignes | 31 s sur un RIR de 329 Ko | ~1 s sur 1,65 Mo |
| `pe_raw` | conversion du PE en octets bruts | 210 s sur un PE de 617 Ko | ~5 s sur un PE de 2,77 Mo |

Sur le RIR complet du moteur (1 648 473 o), l'émission passe de **1 h 28 min 03 s**
(mesuré, 5 282 s) à **8,58 s** (md5 du PE identique, cf. §6) : **616×**.

---

## 1. Périmètre et protocole

| Élément | Valeur |
|---|---|
| Binaire C0 | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix23.elf` (`rir`, `aot-rir`) |
| RIR du moteur | `/tmp/opencode/win_build/moteur_complet.rir` (1 648 473 o, 1 331 fonctions) |
| PE de référence | `/tmp/opencode/win_build/rose_complet.exe` |
| Compilation de l'émetteur | `fix23.elf rir e.rose > e.rir` puis `fix23.elf aot-rir e.rir -o e.elf` (~20 s) |
| Exécution | `e.elf fichier.rir > sortie.exe` |
| Temps | `/usr/bin/time -v` (`Elapsed`, `User time`, `Maximum resident set size`) |
| Garde-fou | `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0` |
| Parallélisme | au plus 2 processus lourds |

**Base de comparaison** : `ctrl.elf` est l'émetteur du dépôt (source intacte,
HEAD `2cfd506`) recompilé par C0. Le `/tmp/opencode/win_build/emetteur_pe_x64.elf`
date du 10/12 21:35, **avant** les deux derniers commits PE : il rend un PE qui
diffère de `ctrl.elf` de 7 octets seulement (même taille), donc ses temps sont
du même ordre, mais l'A/B de md5 qui fait foi est `ctrl` contre correctif.

Aucun fichier du dépôt (`compilateur/emetteur_pe_x64.rose`, `scripts/`) n'a été
modifié : toutes les variantes sont des copies dans `/tmp/opencode/pe_temps/`.

## 2. Exposant : `sous_chaine` et `s[i]` sont O(i)

Son­de `mb_sub2.rose` : chaîne construite par doublement (`s = s + s`, O(N log N)),
puis balayage complet `ordre(sous_chaine($s, $i, $i + 1))`.

| n | 32 768 | 131 072 | 524 288 | 1 048 576 |
|---|---:|---:|---:|---:|
| balayage `sous_chaine` (s) | 0,49 | 7,74 | 123,71 | 494,74 |
| balayage `s[$i]` (s) | 0,42 | 6,62 | 105,94 | 424,17 |

×4 de n ⇒ ×16 de temps entre 131 072 et 524 288 : **exposant 2,0** pour les deux
formes. Ce n'est donc ni la lis­te de code (`$x_code[$i]` est O(1), mesuré : 80 000
`joindre`+lectures = 0,00 s) ni la table de noms qui expliquent le temps du PE,
mais tout accès à une chaîne par position.

## 3. Profil par phases

Copie instrumentée de l'émetteur (horloge `/sys/class/rtc/rtc0/since_epoch`,
impressions sur stderr), PE de sortie identique au md5 à `ctrl.elf`.

Sur `p256.rir` (329 Ko de RIR, `$principal` + 256 fonctions, PE de 617 Ko), avant :

| phase | temps |
|---|---:|
| `x_parse` (dont `x_lignes`) | 31 s |
| compilation des fonctions | 0 s |
| émission des helpers | 0 s |
| `x_patch` | 0 s |
| `x_pe` | 0 s |
| **`pe_raw`** | **210 s** |
| écriture | 0 s |

Sur le RIR complet, après les deux correctifs :

| phase | temps |
|---|---:|
| `x_parse` | 1 s |
| compilation des fonctions | 1 s |
| émission des helpers | 0 s |
| `x_patch` | 1 s |
| `x_pe` | 0 s |
| `pe_raw` | 5 s |
| écriture | 0 s |

## 4. Correctif A (mesuré seul) : `pe_raw` par blocs

`pe_raw` (`emetteur_pe_x64.rose:3172`) convertit chaque point de code du PE en
octet brut avec `sous_chaine($s, $i, $i + 1)` : O(n²) sur les 2,77 Mo du PE.

On lit la chaîne par **blocs de ~sqrt(n)** : un `sous_chaine` de bloc coûte
O(i) + O(B), le balayage interne du bloc O(B²), soit O(n²/B + n·B) au total,
minimum en B = sqrt(n).

Sonde `mb_subbloc.rose` à n = 131 072 (balayage complet) :

| B | 16 | 64 | 256 | 512 | 1024 | 4096 |
|---|---:|---:|---:|---:|---:|---:|
| temps (s) | 0,49 | 0,12 | **0,04** | 0,05 | 0,07 | 0,24 |

soit 190× plus vite que le balayage direct (7,74 s) dès B = 256.

Avec ce seul correctif (`fix1.elf`) sur `p256.rir` : **238 s → 36,3 s**, PE de
md5 identique.

## 5. Correctif B (mesuré seul puis combiné) : `x_lignes` par blocs

Après A, la phase dominante restante est `x_parse` → `x_lignes`, qui compare
chaque caractère du RIR entier (`sous_chaine($s, $i, $i + 1)`), donc O(n²) sur
1,65 Mo. Même lecture par blocs de ~sqrt(n) ; à l'intérieur d'un bloc, la ligne
n'est concaténée qu'aux retours à la ligne (jamais caractère par caractère).

`fix2.elf` = A + B. Sur `p256.rir` : **0,91 s** (contre 238 s), PE de md5
identique. Sur le RIR complet : **8,58 s** (pic RSS 1 088 096 Kio, inchangé par
rapport aux 1,06 Gio de `PE_MEMOIRE.md` : les correctifs ne changent pas la
mémoire, seulement le temps).

## 6. A/B de correction : md5 du PE

Émetteur de base `ctrl.elf` contre `fix2.elf`, mêmes RIR d'entrée :

| entrée | md5 base | md5 fix2 |
|---|---|---|
| `math.rir` (20 Ko) | `ca5160968dba79369a89d81be7bf7f63` | idem |
| `p0.rir` (`$principal` seul) | `8dd73a77b152a8969a2dd4f5b4ade235` | idem |
| `p128.rir` (210 Ko) | `ff8a435429c02afe21b2f6371f0da01f` | idem |
| `p256.rir` (329 Ko) | `2528757cdf9c1aff7d276f4ec6c0d539` | idem |
| `pe_stub_ressources.elf.rir` (65 Ko) | `89d658263f7fcfc37dba676c7a0128b5` | idem |
| `emetteur_pe_x64.elf.rir` (198 Ko) | `7b539b8e99afcbe9a16cd5c97326daee` | idem |
| RIR complet | `fa67abce462a06794bbd55e120b97368` | idem |

Sur le RIR complet, `fix2_full.exe` fait 2 773 504 o et `file` le lit
`PE32+ executable (console) x86-64, for MS Windows`. L'émetteur de référence du
10/12 (`rose_complet.exe`) n'est pas utilisé comme base d'A/B : au 11/12 07:27 il
valait `3ff96146…` et ne différait que de 7 octets de la sortie de HEAD, puis le
fichier a changé en cours de session (md5 `3d56982c…` à 09:57) : `/tmp/opencode`
est partagé et volatile, seul l'A/B `ctrl` contre `fix2` fait foi.

## 7. Avant / après

| entrée | RIR | avant | après (A+B) | gain |
|---|---:|---:|---:|---:|
| `p0.rir` | 110 Ko | 34,0 s | 0,26 s | 131× |
| `p128.rir` | 210 Ko | 82,8 s | 0,48 s | 172× |
| `p256.rir` | 329 Ko | 238,2 s | 0,91 s | 262× |
| RIR complet | 1,65 Mo | **1 h 28 min 03 s** (5 282 s) | **8,58 s** | 616× |

Le « avant » complet est mesuré, pas extrapolé : `ctrl.elf` sur `pref1331.rir` a
rendu `1:28:03` (5 282,3 s de CPU, pic RSS 1 070 880 Kio), et son PE a le même
md5 que celui de `fix2.elf`. L'extrapolation faite avant la fin du run donnait
~84 min (`pe_raw` O(n²) sur le PE : 210 s × (2 773/617)² ≈ 4 240 s, plus
`x_parse` O(n²) sur le RIR : 31 s × (1 647/329)² ≈ 780 s) : cohérente à 5 %.

## 8. Diff prouvé

```diff
--- compilateur/emetteur_pe_x64.rose
+++ /tmp/opencode/pe_temps/fix2.rose
@@ x_lignes @@
-  $i = 0
   $n = longueur($s)
-  $deb = 0
-  tant_que ($i <= $n) {
-    si ($i == $n ou sous_chaine($s, $i, $i + 1) == "\n") {
-      $ligne = sous_chaine($s, $deb, $i)
-      $ln = longueur($ligne)
-      si ($ln > 0 et sous_chaine($ligne, $ln - 1, $ln) == "\r") { $ligne = sous_chaine($ligne, 0, $ln - 1) }
-      joindre($res, $ligne)
-      $deb = $i + 1
+  $B = 64
+  tant_que ($B * $B < $n) { $B = $B * 2 }
+  $i = 0
+  $ligne = ""
+  tant_que ($i < $n) {
+    $fin = $i + $B
+    si ($fin > $n) { $fin = $n }
+    $bloc = sous_chaine($s, $i, $fin)
+    $m = longueur($bloc)
+    $j = 0
+    $seg = 0
+    tant_que ($j < $m) {
+      si (sous_chaine($bloc, $j, $j + 1) == "\n") {
+        $ligne = $ligne + sous_chaine($bloc, $seg, $j)
+        $ln = longueur($ligne)
+        si ($ln > 0 et sous_chaine($ligne, $ln - 1, $ln) == "\r") { $ligne = sous_chaine($ligne, 0, $ln - 1) }
+        joindre($res, $ligne)
+        $ligne = ""
+        $seg = $j + 1
+      }
+      $j = $j + 1
     }
-    $i = $i + 1
+    $ligne = $ligne + sous_chaine($bloc, $seg, $m)
+    $i = $fin
   }
+  $ln = longueur($ligne)
+  si ($ln > 0 et sous_chaine($ligne, $ln - 1, $ln) == "\r") { $ligne = sous_chaine($ligne, 0, $ln - 1) }
+  joindre($res, $ligne)
   retour $res

@@ pe_raw @@
   $parts = [""]
-  $i = 0
   $n = longueur($s)
+  $B = 64
+  tant_que ($B * $B < $n) { $B = $B * 2 }
+  $i = 0
   tant_que ($i < $n) {
-    joindre($parts, octet_brut(ordre(sous_chaine($s, $i, $i + 1))))
-    $i = $i + 1
+    $fin = $i + $B
+    si ($fin > $n) { $fin = $n }
+    $bloc = sous_chaine($s, $i, $fin)
+    $m = longueur($bloc)
+    $j = 0
+    tant_que ($j < $m) {
+      joindre($parts, octet_brut(ordre(sous_chaine($bloc, $j, $j + 1))))
+      $j = $j + 1
+    }
+    $i = $fin
   }
   retour pe_join($parts, 1, longueur($parts))
```

Les deux fichiers complets sont reproductibles dans `/tmp/opencode/pe_temps/`
(`fix1.rose` = A seul, `fix2.rose` = A+B) ; `/tmp/opencode` est volatil.

## 9. Limites

- Le gain est prouvé par md5 identique sur `math`, `p0`, `p128`, `p256`,
  `pe_stub_ressources.elf.rir`, `emetteur_pe_x64.elf.rir` et le RIR complet.
- Le temps restant (8,58 s) se répartit en `pe_raw` 5 s, puis `x_parse`,
  compilation et `x_patch` 1 s chacun : on pourrait encore réduire `pe_raw`
  (découpage récursif à l'intérieur d'un bloc), mais il n'est plus le facteur
  limitant du chantier.
- Le pic mémoire n'est pas amélioré par ces correctifs (1,06 Gio) : voir
  `PE_MEMOIRE.md` pour la partie mémoire. C'est le même compromis mesuré :
  1 070 880 Kio (avant) contre 1 088 096 Kio (après), à ±2 %.
