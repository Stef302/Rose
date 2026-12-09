# Émission RIR → ELF : où partent les 3,2 Go (mémoire)

**Horodatage** : 2026-12-09, worktree `fork-rose-0198-release` (HEAD `10444b8`).
**Constat daté, pas une consigne** : les chiffres ci-dessous sont des mesures de ce
jour ; ils sont à re-mesurer après tout changement de moteur, de quantification ou
de machine.

**Résultat principal** : le pic de 3,19 Go de `aot-rir` sur le RIR du moteur n'est
ni la taille du RIR, ni l'assemblage final de l'ELF, ni les concaténations de
`g5_code`. Il vient du **balayage des tables de noms** (`g5_slot_of` et
`g5_global_id`) : pour chaque entrée de la table, le code matérialise tout le
suffixe restant (`g4_pos(g5_sub($t, $i, $n), "|")`), soit O(N²/2) octets copiés
par appel, et ces appels se comptent en centaines de milliers. Preuve A/B sur le
binaire réel : en **allongeant** la table `noms` du `$principal` de 300 entrées
factices jamais référencées, l'ELF est **identique au md5 près** et le pic passe
de **3,17 à 4,10 Go** ; en la **tronquant**, le pic retombe.

Correctif mesuré (micro-banc G5, même table réelle de 281 noms) :

| variante | RSS à 1 000 recherches | facteur |
|---|---:|---:|
| `g5_slot_of` actuelle | 1 220 800 Kio | 1× |
| scan sans copie de suffixe (`mc_scan_pos`) | 208 160 Kio | **5,9× moins** |
| table `nom → slot` construite une fois | 320 Kio | **~3 800× moins** |

Équivalence du correctif prouvée sur les 281 noms réels + 2 noms absents, sous le
runtime G5 réel (contrôle négatif : une attente corrompue fait échouer le test).

---

## 1. Périmètre et protocole

| Élément | Valeur |
|---|---|
| Binaire C0 | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix22.elf` (ELF G5 aarch64, expose `rir` et `aot-rir`) |
| RIR du moteur | `/tmp/opencode/visible/moteur_ref.rir` (1 647 327 o, 1 331 fonctions, 24 495 ops) |
| Commandes | `C0 aot-rir fichier.rir -o sortie` ; `C0 rir prog.rose > prog.rir` pour le micro-banc |
| Mémoire | `/usr/bin/time -f "%e %M"` et échantillonnage de `/proc/<pid>/status` (`VmRSS`/`VmHWM`) toutes les 10–50 ms |
| Garde-fou | `systemd-run --user --scope -p MemoryMax=… -p MemorySwapMax=0` ; 1 Gio pour les petits RIR, 2 Gio au-delà ; 4 Gio pour reproduire la ligne de base (déjà connue à 3,19 Go, un plafond à 2 Gio ne ferait que la tuer) |
| Parallélisme | 1 mesure à la fois (2 max autorisées) |
| Oracles de langage | `rose` 0.1.93 (JIT Rust) pour les contrôles de correction |
| Reproduction | tous les fichiers et logs dans `/tmp/opencode/ram_cm/` (volatil) |

Aucun build C0 complet n'a été lancé. Les variantes de code ont été compilées en
micro-programmes par `fix22.elf` lui-même (`rir` + `aot-rir`), donc exécutées par
le **vrai runtime G5** ; c'est plus fidèle que l'oracle JIT pour la mémoire, car
le JIT Rust libère les chaînes intermédiaires (`Rc`) alors que le runtime G5 ne
libère rien sur ce chemin (allocateur bump, pas de GC appelé par l'émetteur).

## 2. Mesure n°1 : RSS contre taille de RIR (l'exposant)

Série `jardins/math.rose` dupliquée N fois (en-tête `rir` retiré des copies) :

| N | RIR | Temps | RSS max | ELF |
|---|---:|---:|---:|---:|
| 1× | 20 418 o | 0,02 s | 11 272 Kio | 40 269 o |
| 2× | 40 832 o | 0,09 s | 18 952 Kio | 70 465 o |
| 4× | 81 660 o | 0,25 s | 33 992 Kio | 130 857 o |
| 8× | 163 316 o | 0,87 s | 64 392 Kio | 251 641 o |
| 16× | 326 628 o | 3,17 s | 126 312 Kio | 493 209 o |
| 32× | 653 252 o | 12,17 s | 249 992 Kio | 976 345 o |
| 64× | 1 306 500 o | 48,76 s | 498 632 Kio | 1 942 617 o |

- **RSS : exposant ≈ 0,91** (`log(498632/11272)/log(64)`), quasi linéaire en
  taille de texte, ~0,38 Go par Mo de RIR.
- **Temps : exposant ≈ 1,87**, toujours quadratique (autre sujet : voir §8).

Le RIR du moteur fait 1,65 Mo : l'extrapolation linéaire donnerait ~630 Mo, mais
il consomme **3 190 792 Kio** (5× plus). La mémoire n'est donc pas une fonction de
la taille du RIR : elle dépend de son **contenu** (densité de longues tables de
noms). Même constat sur les shards du moteur : `shard_0.rir` (635 043 o) →
**1 797 512 Kio** ; `shard_1.rir` (632 999 o) → 1 793 192 Kio.

## 3. Localisation temporelle : 88 Mo pendant 56 s, puis 3,1 Go en 4 s

Échantillonnage du run complet (pic HWM 3 170 144 Kio à 60,94 s) :

| t | 2 s | 10 s | 30 s | 50 s | 56,6 s | 57,8 s | 59,0 s | 60,1 s | 60,9 s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| RSS | 11 Mo | 32 Mo | 62 Mo | 82 Mo | 88 Mo | 831 Mo | 1 702 Mo | 2 540 Mo | 3 170 Mo |

Les ~56 premières secondes sont `g5_parse` : coût **en temps** (chaque ligne paye
`sous_chaine` depuis le début du texte, O(n²) sur 33 913 lignes), mais seulement
88 Mo de RSS. Puis la boucle d'émission (`ea_rir_vers_elf` compile `$principal` en
premier, cf. 19159, puis les 1 330 autres fonctions) remplit le tas en 4 s.

Le préfixe de RIR ne change que le temps de parse : `pref_100.rir` (100 fonctions
+ `$principal`, 190 264 o) atteint déjà **1 614 952 Kio**, et `pref_0.rir` (le
`$principal` seul, 1599 lignes) **1 358 312 Kio**.

## 4. Contre-épreuves : c'est bien la table de noms

Trois A/B indépendants, sur le binaire réel.

### 4.1 Tronquer les `noms`

| Entrée | RSS max | Δ |
|---|---:|---:|
| `$principal` tronqué à 800 ops (baseline) | 614 368 Kio | – |
| idem, table `noms` réduite à 20 entrées | **78 632 Kio** | −535 736 Kio |
| RIR moteur complet | 3 190 792 Kio | – |
| idem, toutes les `noms` réduites à 5 entrées | **978 952 Kio** | −2 211 840 Kio |

Réserve honnête : tronquer les noms change légèrement le code émis (ELF 201 109 →
197 337 o, −2 %). Ce n'est donc pas une preuve à ELF constant, mais −70 % de RSS
pour −0,35 % d'ELF ne peut pas s'expliquer par l'assemblage.

### 4.2 Allonger les `noms` : l'ELF est IDENTIQUE

On ajoute à la table `noms` du `$principal` des entrées factices
` [900]zzzzzzzzzz0 …` jamais référencées par aucune op.

| Entrée | RSS max | ELF md5 |
|---|---:|---|
| `$principal` tronqué à 800 ops | 614 368 Kio | `a93b9c2b…` |
| idem + 300 entrées factices | **1 033 512 Kio** | `a93b9c2b…` **identique** |
| RIR moteur complet | 3 170 144 Kio | `e4da9555…` |
| idem + 300 entrées factices sur `$principal` | **4 101 436 Kio** | `e4da9555…` **identique** |

À travail d'assemblage strictement égal (même ELF octet pour octet), ajouter du
texte dans la table de noms ajoute **+409 Mio** (petit cas) et **+909 Mio** (moteur
complet, plafond 4 Gio non atteint, rc=0). C'est la preuve la plus directe : la
mémoire suit la longueur des tables de noms, pas la taille de l'ELF.

### 4.3 Échelle sur `$principal`

| ops compilées | 0 | 200 | 400 | 500 | 800 | 1 592 |
|---|---:|---:|---:|---:|---:|---:|
| RSS max (Kio) | 16 936 | 54 312 | 224 872 | 343 272 | 614 368 | 1 358 312 |

Les incréments par 100 ops **augmentent** avec le nombre d'ops déjà compilées :
c'est une accumulation par op, pas un pic isolé.

## 5. Mécanisme (lecture du code)

`g5_slot_of` (`compilateur/moteur_complet.rose:18812`) :

```rose
fn g5_slot_of($f: entier, $nom: chaine) -> entier {
  $t = $g5_fnam[$f]
  $n = longueur($t)
  $i = 0
  tant_que ($i < $n) {
    $fin = g4_pos(g5_sub($t, $i, $n), "|")      # ← copie TOUT le suffixe restant
    si ($fin < 0) { $fin = $n - $i }
    $ent = g5_sub($t, $i, $i + $fin)
    $sep = g4_pos($ent, ":")
    si ($sep >= 0) {
      si (g5_sub($ent, $sep + 1, longueur($ent)) == $nom) { retour g4_entier_ou_zero(g5_sub($ent, 0, $sep)) }
    }
    $i = $i + $fin + 1
  }
  retour -1
}
```

À chaque entrée parcourue, `g5_sub($t, $i, $n)` matérialise `n - i` octets : pour
une table de N octets, Σ(n-i) ≈ N²/2 octets **alloués et jamais libérés** par
appel (le runtime G5 de ce chemin n'appelle pas `gc_liberer`). `g5_global_id`
(`18139`) fait exactement le même motif sur `$g5_gnams`.

Appelants (une op moyenne en déclenche plusieurs) : `g5_read_var` (18736),
`g5_write_var` (18943), `g5_hasbig` (18175, un appel par jeton `slot`/`v`),
`g5_eval` (17509, 18057, 18461, 18525). La table `noms` du `$principal` fait
3 758 o pour 281 entrées : ~0,5 Mo par appel, multiplié par des centaines de
milliers d'appels = les gigaoctets mesurés.

## 6. Correctif A (minimal, mesuré)

Remplacer la copie de suffixe par un scan en place, aux **deux** sites :

```diff
   tant_que ($i < $n) {
-    $fin = g4_pos(g5_sub($t, $i, $n), "|")
-    si ($fin < 0) { $fin = $n - $i }
+    $pos = mc_scan_pos($t, "|", $i)
+    $fin = $n - $i
+    si ($pos >= 0) { $fin = $pos - $i }
     $ent = g5_sub($t, $i, $i + $fin)
```

(`mc_scan_pos`, 19882, est déjà le motif documenté du dépôt : `g4_lignes`,
`mc_hashes`.)

Mesure dans le **runtime G5 réel** : micro-programme compilé par `fix22.elf`
(`rir` + `aot-rir`), table réelle du `$principal` (281 noms, 3 470 o), M
recherches de `"mc_rir"` :

| M | `g5_slot_of` actuelle | scan `mc_scan_pos` |
|---:|---:|---:|
| 200 | 244 160 Kio | 41 440 Kio |
| 1 000 | 1 220 800 Kio | 208 160 Kio |

Facteur **5,9×** aux deux points (les deux ELF font 48 081 o, identiques). Le
gain n'est pas davantage parce que `mc_scan_pos` copie encore le texte par blocs
de 64 o : il ne matérialise plus UN suffixe de taille N, mais N/64 petits blocs.

**Équivalence** : programme `equiv_live.rose` (mêmes données lues au runtime par
`lire_texte`, donc pas de repliement de constantes) qui compare, pour les 281
noms réels + `__absent__`, `old_slot_of == new_slot_of == index attendu` :

| Exécution | données saines | données corrompues (contrôle négatif) |
|---|---|---|
| oracle 0.1.93 (JIT) | rc=0 | rc=1 |
| ELF G5 compilé par fix22 | rc=0 | rc=1 |

Le contrôle négatif prouve que le test s'exécute réellement (un test replié
rendrait 0 dans les deux cas).

## 7. Correctif B (recommandé) : table `nom → slot` construite une fois

Puisque `g5_fnam` n'est lu QUE par `g5_slot_of` (et `g5_gnams` que par
`g5_global_id`), remplacer la chaîne par une table par fonction, construite une
seule fois au parse :

- `g5_noms` insère `inserer($tab, $nm, $ix)` au lieu de concaténer `$res` ;
- `g5_slot_of` devient `si (cle_existe($t, $nom)) { retour g4_entier_ou_zero(chaine($t[$nom])) }` ;
- idem pour `g5_set_globaux` / `g5_global_id`.

Chaque recherche coûte alors O(entrées) comparaisons de clés, **zéro octet
alloué**. Mesuré dans le runtime G5 : 1 000 recherches → **320 Kio** de RSS
(programme vide de référence : 192 Kio), contre 1 220 800 Kio pour l'actuel et
208 160 Kio pour le correctif A.

## 8. Ce qui n'est PAS le goulot (vérifié)

- **L'assemblage de l'ELF** (`g5_elf` → `g5_assemble`) : déjà découpé en morceaux
  de 32 mots (commentaire G5-ASM, 15331). Preuve : à ELF identique, le pic varie
  de +909 Mio selon la seule table de noms (§4.2) ; et tronquer les noms avec un
  ELF à −0,35 % fait chuter le pic de 70 %.
- **Les concaténations de `g5_code`/`g5_meta`** : elles passent déjà par
  `joindre` (listes append-only à capacité doublante, descripteur
  `[tag][len][cap][ptr]`), pas par `$g5_code = $g5_code + …`. La variante
  « accumulation en liste + `concatener` final » demandée est donc déjà l'état du
  code, et n'adresserait pas le pic mesuré.
- **La taille du RIR** : exposant RSS 0,91 sur une série contrôlée (§2) ; le
  moteur est 5× plus dense par octet.
- **La phase de parse** : elle consomme 88 Mo (mémoire) mais ~56 s (temps). Son
  O(n²) temporel (`sous_chaine` par ligne) est un autre chantier.

## 9. Prédiction avant/après (ESTIMÉE, pas mesurée de bout en bout)

Impossible de recompiler le moteur ici (build C0 complet interdit dans cette
mission). En combinant les A/B :

| Scénario | Pic estimé | Méthode |
|---|---:|---|
| Actuel | 3,19 Go | mesuré |
| + correctif A | ≈ 1,35 Go | 0,98 Go de plancher (§4.1) + part noms (2,21 Go) / 5,9 |
| + correctif B | ≈ 1,0 Go | plancher §4.1 + coût table négligeable |

Le plancher de 0,98 Go est lui-même mesuré avec les noms tronqués : il reste un
chantier (jetons, littéraux, autres allocations par op) non attribué dans cette
passe. Le gain principal est donc **~3× sur le pic d'émission** avec A, et la
disparition du coût des noms avec B.

## 10. Fichiers et commandes

Dans `/tmp/opencode/ram_cm/` (volatil) :

- `math.rir`, `math_<N>x.rir` : série de taille ; `pref_<N>.rir`, `p0_<K>.rir` :
  préfixes et troncatures de `$principal` ; `moteur_noms5.rir`,
  `moteur_pad300.rir`, `moteur_p0ops.rir` : A/B mémoire ;
- `bench_old_1000.rose`, `bench_new_1000.rose`, `bench_tab_1000.rose` :
  micro-bancs (compilés par `fix22.elf rir` + `aot-rir`) ;
- `equiv_live.rose` / `equiv_data.txt` (+ `equiv_live_bad.rose` / `equiv_data_bad.txt`),
  `noms_table.txt` : équivalence et contrôle négatif ;
- `timeline.json`, `base.time` : traces RSS et sorties `/usr/bin/time`.

Rien n'a été commité.

## Mesure de bout en bout (fix23, 09/12/2026 16:09)

Le correctif n'agit que dans le binaire SUIVANT (comme g4_lignes) : fix22
émettait encore à 3 199 120 Kio. Avec fix23 (moteur reconstruit par
front-end shardé), même RIR de 1 648 413 octets, même sortie :

| Binaire | Pic RSS émission | Temps |
|---|---:|---:|
| fix22 (avant) | 3 199 120 Kio | 1:01,8 |
| **fix23 (après)** | **1 360 812 Kio (−57 %)** | 1:12,7 |

Non-régression prouvée sur le moteur ENTIER : l'ELF produit par fix22 et
par fix23 depuis le même RIR est identique au md5 (`238fffc2…`).
Front-end : pic d'un shard à K=4 passé de 436-585 Mio à **332 Mio**.
fix23 validé : 8 OK / 0 KO, parité 142 conformes / 0 divergents / 2 bloqués.
