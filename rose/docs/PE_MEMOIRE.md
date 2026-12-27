# Émission PE x64 : où partent les 12 Go (mémoire)

**Horodatage** : 2026-12-09, worktree `fork-rose-0198-release` (HEAD `10444b8`).
**Constat daté, pas une consigne** : les chiffres ci-dessous sont des mesures de ce
jour ; ils sont à re-mesurer après tout changement de moteur, de RIR ou de machine.

**Résultat principal** : le pic de l'émetteur PE (`compilateur/emetteur_pe_x64.rose`)
sur un RIR du moteur est dominé par `x_slot_of` : pour chaque référence `(v nom)`,
la fonction reparcourt la table `noms` de la fonction en matérialisant **tout le
suffixe restant** (`x_pos(x_sub($t, $i, $n), "|")`), donc O(n²/2) octets copiés
par recherche, dans un runtime à allocateur bump qui ne libère rien.

Mesures (mêmes binaires d'entrée, `fix23.elf` pour compiler l'émetteur) :

| entrée | RIR | pic RSS actuel | correctif A (scan en place) | correctif B (table une fois) |
|---|---:|---:|---:|---:|
| `jardins/math.rose` | 20 418 o | 12 416 Kio | 12 360 Kio | 12 000 Kio |
| `$principal` seul | 110 200 o | **1 250 816 Kio** | 199 296 Kio | **82 496 Kio** |
| `$principal` + 50 fn | 147 177 o | 1 279 296 Kio | — | 108 676 Kio |
| `$principal` + 200 fn | 296 241 o | **1 381 536 Kio** | 323 560 Kio | **202 120 Kio** |

PE produit **identique au md5** avant/après sur toutes ces entrées (`805add3a…`,
`dfbbbe24…`, `6c8f6934…`, `b3d044bc…`). Sur `$principal` seul le correctif B fait
**15,2× moins** de mémoire ; sur 201 fonctions, **6,8×**.

---

## 1. Périmètre et protocole

| Élément | Valeur |
|---|---|
| Binaire C0 | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix23.elf` (ELF G5 aarch64 ; `rir`, `aot-rir`) |
| RIR du moteur | `/tmp/opencode/fix23/t/assemble.rir` (1 648 413 o, 1 331 fonctions, 24 518 ops) |
| Préfixes | `split_rir.py` : `$principal` + K premières fonctions, dans l'ordre du fichier |
| Compilation de l'émetteur | `fix23.elf rir emetteur.rose` puis `fix23.elf aot-rir e.rir -o e.elf` (20 s, 199 Mio de pic) |
| Exécution | `e.elf fichier.rir > sortie.exe` |
| Mémoire | `/usr/bin/time -v` (`Maximum resident set size`) |
| Garde-fou | `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0` pour chaque exécution lourde |
| Parallélisme | au plus 2 processus lourds |

Aucun fichier du dépôt (`compilateur/moteur_complet.rose`,
`compilateur/emetteur_pe_x64.rose`) n'a été modifié : les variantes sont des
copies dans `/tmp/opencode/ram_pe/` (volatil).

## 2. Localisation : la table `noms` de `$principal`

Preuve A/B directe sur le RIR réel, sans changer une ligne d'émetteur : on
tronque la table `noms` de `$principal` de 281 entrées à 5 (les opérations, elles,
restent identiques).

| Entrée | Pic RSS | PE |
|---|---:|---|
| `$principal` complet (281 noms, 3 751 o) | 1 250 816 Kio | `805add3a…` |
| idem, `noms` tronqués à 5 | **87 776 Kio** | `f8d00361…` (différent, attendu) |

**−93 %** de pic pour −2 960 o de table de noms : c'est bien le balayage des noms,
pas la taille du RIR ni l'assemblage du PE. Contrôle croisé : avec le correctif B,
tronquer ou non les `noms` ne change plus le pic (82 440 vs 82 496 Kio).

## 3. Mécanisme (lecture du code)

`x_slot_of` (`compilateur/emetteur_pe_x64.rose:512`) :

```rose
fn x_slot_of($f: entier, $nom: chaine) -> entier {
  $t = $x_fnam[$f]
  $n = longueur($t)
  $i = 0
  tant_que ($i < $n) {
    $fin = x_pos(x_sub($t, $i, $n), "|")   # ← copie TOUT le suffixe restant
    si ($fin < 0) { $fin = $n - $i }
    $ent = x_sub($t, $i, $i + $fin)
    $sep = x_pos($ent, ":")
    si ($sep >= 0) {
      si (x_sub($ent, $sep + 1, longueur($ent)) == $nom) { retour x_ent(x_sub($ent, 0, $sep)) }
    }
    $i = $i + $fin + 1
  }
  retour -1
}
```

Appelants : `x_eval` à chaque jeton `v` (deux sites, l. 742 et 821) ; `x_eval`
étant lui-même récursif sur chaque expression, chaque op en déclenche plusieurs.
Sur `$principal` : 1 013 références `v` pour une table de 3 751 o → ~1,9 Go de
suffixes copies si tous les scans allaient au bout ; mesuré 1,16 Go de surcoût.

Modèle `Σ v × noms²` par fonction sur `assemble.rir` : `$principal` = 14,25e9
sur 16,04e9 au total (89 %). Les 15 fonctions suivantes pèsent 0,6e9 à 0,14e9.

## 4. Correctif A (minimal, mesuré) : scan en place

```diff
-    $fin = x_pos(x_sub($t, $i, $n), "|")
-    si ($fin < 0) { $fin = $n - $i }
+    $pos = x_pos_depuis($t, "|", $i)
+    $fin = $n - $i
+    si ($pos >= 0) { $fin = $pos - $i }
```

avec

```rose
fn x_pos_depuis($s: chaine, $mot: chaine, $dep: entier) -> entier {
  $p = $dep
  $ln = longueur($s)
  $lm = longueur($mot)
  si ($lm == 0) { retour $dep }
  tant_que ($p + $lm <= $ln et sous_chaine($s, $p, $p + $lm) != $mot) { $p = $p + 1 }
  si ($p + $lm > $ln) { retour -1 }
  retour $p
}
```

Plus aucune copie de suffixe ; il reste les `sous_chaine` d'un caractère du scan.
`$principal` : 1 250 816 → **199 296 Kio** (6,3×), PE identique. 201 fonctions :
1 381 536 → 323 560 Kio (4,3×), PE identique.

## 5. Correctif B (recommandé) : table `nom → slot` construite une fois

`x_noms` parcourt déjà la table entière une fois par fonction ; on y insère
directement `nom → index` dans une table, et `x_slot_of` devient un lookup.

```rose
$x_fnam = [0 : table]                   # f -> table(nom -> index de slot)
...
fn x_noms_tab($s: chaine) -> table {
  # même parcours que x_noms ; à chaque entrée :
  #   si (non cle_existe($res, $nm)) { inserer($res, $nm, $ix) }   # 1re occurrence
}
fn x_slot_of($f: entier, $nom: chaine) -> entier {
  $t = $x_fnam[$f]
  si (cle_existe($t, $nom)) { retour x_ent(chaine($t[$nom])) }
  retour -1
}
```

La table est construite LOCALEMENT puis rangée par `joindre` dans la liste
globale : le runtime G5 ne propage pas les écritures faites à travers un index de
liste (`inserer($liste[0], …)` mesuré sans effet) ; les lectures à travers
l'index, elles, marchent (c'est le motif `g5_lbtabs` du moteur).

`$principal` : 1 250 816 → **82 496 Kio** (15,2×), PE identique. 201 fonctions :
1 381 536 → 202 120 Kio (6,8×), PE identique.

Équivalence au niveau de chaque recherche : sur `$principal`, les 1 013 appels
`x_slot_of` tracés (fonction, nom, résultat) sont identiques ligne pour ligne
entre l'émetteur d'origine et le correctif B (zéro différence).

## 6. Ce qui reste

- Après le correctif B, le pic ne dépend plus des noms (82 440 Kio avec 5 noms
  contre 82 496 avec 281). Le reste est le plancher : parse, jetons, listes
  `x_code`/`x_meta` (un élément par octet de code émis), `x_patch`/`pe_raw` en
  morceaux d'un octet. Chantier séparé, non attribué ici.
- Le temps n'est PAS amélioré par ces correctifs (34,7 s → 34,9 s sur
  `$principal`, 183 s → 191 s sur 201 fonctions) : le coût temps est ailleurs.
- Le « 12 Go » rapporté n'a pas été reproduit ici : avec ce RIR et cet émetteur,
  la série mesurée est quasi linéaire en nombre de fonctions (~0,68 Mio par
  fonction au-delà de `$principal`) et le moteur complet devrait tenir sous 4 Go
  (voir §7). Si un run dépasse réellement 12 Go, c'est une autre révision de
  l'émetteur/du RIR ou un cgroup partagé avec d'autres builds : re-mesurer le
  binaire exact et le RIR exact avant de conclure.

## 7. Run moteur complet

RIR complet `assemble.rir` (1 648 413 o), sous `MemoryMax=4G MemorySwapMax=0`,
émetteur compilé par `fix23.elf` :

| Émetteur | Pic RSS | Temps CPU | PE | md5 du PE |
|---|---:|---:|---:|---|
| actuel | **2 736 000 Kio (2,74 Gio)** | 5 284 s (88 min) | 2 766 848 o | `fa5174f1…` |
| correctif B | **1 063 240 Kio (1,06 Gio)** | 5 467 s (91 min) | 2 766 848 o | `fa5174f1…` |

**2,57× moins de mémoire sur le moteur complet, PE identique OCTET POUR OCTET**
(`cmp` muet, même md5). Le temps ne bouge pas (91 min contre 88 min, bruit de
charge près) : ce correctif est purement mémoire.

Le PE produit est un vrai `PE32+ executable (console) x86-64, 4 sections`.
Le « 12 Go » n'est donc PAS reproduit avec ce RIR et cet émetteur : le run
complet plafonne à 2,74 Gio sous un garde-fou de 4 Gio. La croissance mesurée
est quasi linéaire en nombre de fonctions (~0,6 Mio par fonction au-delà de
`$principal`, §4-5). Un dépassement de 12 Go signalerait une autre révision de
l'émetteur, un autre RIR (tables `noms` bien plus longues) ou un cgroup partagé
avec d'autres builds : re-mesurer le binaire exact et le RIR exact avant de
conclure.

Après le correctif B, le reste du pic (1,06 Gio) est le plancher linéaire par
fonction : listes `x_code`/`x_meta` (un élément par octet émis), jetons
intermédiaires, `x_patch`/`pe_raw` morceau par morceau. C'est un chantier
séparé, non attribué ici.
