# Manques du langage Rose (référence 0.1.97 → 0.1.98)

**Constat daté : 05/12/2026.** Mesuré sur le binaire de référence
`/home/clausake/Stefan/ROSE/rose/target/release/rose` (`ROSE_SANS_JIT=1`).
Ce document liste ce qui bloque l'écriture d'un vrai programme générique
(ex. un convertisseur de bases), ce qui est désormais couvert **par des
jardins Rose purs**, et ce qui reste **côté moteur** (non implémenté ici).

## 1. Ce qui manque, et son statut

| Manque (référence 0.1.97) | Reproductible ? | Statut 0.1.98 |
|---|---|---|
| `<<` n'accepte que entier/flottant (pas de saisie de chaîne) | Oui : `<< $s` → *conversion chaine → entier impossible* | **COMBLÉ 06/12/2026** : `<<` accepte maintenant `chaine` en plus de `entier/flottant/rationnel` (vérificateur + op `lire` du runtime `exec_fn`). Le type est résolu à la déclaration : `n <- 0` (entier), `f <- 0.0` (flottant), `r <- 1/2` (rationnel), `c <- ""` (chaine). |
| Pas de liste vide typée `[]` | Oui : `$l = []` → *Liste vide : le type d'élément est introuvable* | **COMBLÉ 06/12/2026** : le nœud `lst` (liste vide) rend maintenant `liste|vide` au lieu d'une erreur ; le type d'élément se résout à la première `joindre()`. |
| Pas de `majuscule` / `minuscule` / `supprimer_espaces` natifs | — | **Comblé en jardin** : `jardins/casse.rose` (`majuscule`, `minuscule`, `supprimer_espaces`, `capitaliser`, `remplacer`, `commence_par`, `finit_par`). 26 vérifs, 0 échec. |
| Pas d'exceptions / try-catch | — | **Toujours ouvert.** Contrat jardin : rend une valeur de repli ou un message `"erreur: …"` (voir `conversion.rose`), jamais d'exception. |
| Bases > 36 / nombres à virgule non natifs | — | **Comblé en jardin** : `jardins/base.rose` (`vers_base`, `depuis_base`, `fraction_en_base`, `nombre_en_base`) et `jardins/conversion.rose` (convertisseur générique source→cible). 22 + 10 vérifs, 0 échec. |
| `div` sur deux entiers rendait un rationnel dans une fonction typée (self-host) | Oui, mesuré 06/12/2026 sur self-host fix9 : `fn half($x: entier) -> entier { retour $x div 2 }` puis `half(7)` → `7/2` au lieu de `3` | **CORRIGÉ 06/12/2026 (CORR12)** dans `moteur_complet.rose`, `interpreteur_rir.rose` et `vm_rose.rose` : `val_div_ent()` (plancher via `bdiv`) séparé de `val_div()` (rationnel exact). Régression `tests_selfhost/t_div_entier.rose`. |
| `chaine($a / $b)` avec des variables LOCALES dans une fonction typée `chaine` **segfault** | Oui, oracle 0.1.93 : `fn ratio() -> chaine { $a = 5; $b = 4; retour chaine($a / $b) }` → *Segmentation fault* (signal 11) ; la même expression en littéraux `chaine(5 / 4)` rend `5/4`, et au niveau principal `chaine($a / $b)` rend `5/4`. Le `>>` affiche bien `1.25` mais le **retour** segfault ; `"" + $r` est refusé (*Addition chaine + rationnel impossible*) | **Manque de l'oracle, non corrigé ici** (binaire de référence, hors dépôt). Contournement vérifié : construire la chaîne depuis les **entiers** — `"" + chaine($a) + "/" + chaine($b)` rend `5/4`, ou retourner la valeur depuis une fonction **non typée** (`fn ratio() { … }` rend `0` pour `5/4` : perte, donc préférer la construction explicite). |

## 2. Contournements documentés (prêts à l'emploi)

- **Entrée clavier de chaîne** : passer par `argument(i)` (arguments de la
  ligne de commande) ou `lire_texte("chemin")`. `conversion.rose` fournit
  `lire_nombre_argument(position, defaut)`.
- **Liste vide typée** : `$l = [0 : entier]`, `$s = ["" : chaine]`.
- **Casse / espaces** : `importer "jardins/casse.rose"`.
- **Base quelconque (2..36) + fraction** : `importer "jardins/base.rose"`.
- **Erreurs sans exceptions** : convention `"erreur: …"` en retour, testée.

## 3. Ce qui reste à faire côté moteur

0. **Collision de nom global / paramètre** — **CORRIGÉ 06/12/2026.**
   Symptôme mesuré sur le self-host 0.1.98-fix5 : `$n = 5` puis
   `fn fib($n: entier)` → *segfault* (signal 11) ou `fib(15)=0`, alors que
   l'oracle 0.1.93 rend `610`. Cause : `$slot_gidx` (moteur_complet.rose
   l.26820) marquait GLOBAL **tout slot dont le NOM existe aussi au niveau
   principal**, paramètres compris. Le paramètre `$n` de `fib` lisait donc le
   slot global `$n` de `$principal`. Fix : seuls les slots du `$principal`
   (la seule fonction qui porte une ligne `globaux` dans le RIR) peuvent être
   globaux ; tout slot d'une autre fonction est LOCAL (`gidx = 0`).
   Test de non-régression : `tests_selfhost/t_portee_collision.rose`
   (attendu `fib=610 / carre=25 / somme=3`). L'oracle passe, fix5 segfaultait.

1. **Exceptions rattrapables** (`essayer` / `rattraper`) : nouvel opcode RIR
   + gestion de pile dans tous les backends (ELF/PE/WASM/C99/JS/Py).
   Impact large ; non fait dans cette session. Contournement : convention
   `"erreur: …"` en retour (déjà testée dans `conversion.rose`).

Fait dans cette session (06/12/2026, même commit) :

- **`<<` sur chaîne** : `chaine` ajouté à la liste des types acceptés par le
  vérificateur (`lsrc_check_expr`, cas `lire`) ; l'op `lire` de `exec_fn`
  lit une ligne de stdin et la stocke taggée selon le code de type
  (`4` → `vs()`, sinon `vi()`). 1 ligne de moins : 4 lignes d'op.
- **`[]` typé par inférence** : le nœud `lst` (liste vide, 0 élément) rend
  `liste|vide` au lieu de l'erreur « Liste vide : le type d'élément est
  introuvable » ; le type d'élément se résout à la première `joindre()`.
- Parité self-host inchangée : **142 tests = 127 conformes / 13 divergents /
  2 bloqués** (exactement le même bilan que fix4). Les 13 divergents et 2
  bloqués sont les cas historiques (surcharges, listes/table complexes).

## 4. Le convertisseur générique (preuve de faisabilité)

`jardins/conversion.rose` démontre qu'un convertisseur source→cible est
possible **malgré** les manques ci-dessus, en composant uniquement des
briques élémentaires (`longueur`, `ordre`, `caractere`, `sous_chaine`,
arithmétique entière exacte BigInt). 10 vérifications passent :

```
255 (base 10) -> 255 (base 10) -> FF (base 16)
FF (base 16) -> 255 (base 10) -> 255 (base 10)
ZZ (base 36) -> 1295 (base 10) -> 1295 (base 10)
```

La conversion fonctionne au-delà de 2^64 (BigInt exact), là où un
convertisseur C tronque — c'est l'avantage du calcul exact de Rose.

## 4. Tampon (`tampon`/`tampon_case`/`tampon_pose`) : absent du self-host

**Constat daté : 08/12/2026.** Le tampon est déclaré dans la table de types du
moteur (`tampon|entier`, `entier|tampon,entier`, `vide|tampon,entier,entier`)
mais n'est **pas implémenté** dans l'interpréteur auto-hébergé.

Mesure sur `$t = tampon(4) ; tampon_pose($t, 0, 65)` :

| Moteur | `type(tampon_case($t, 0))` | `tampon_case($t, 0)` | `longueur($t)` |
|---|---|---|---|
| Oracle 0.1.93 (Rust) | `entier` | `65` | `4` |
| Self-host 0.1.98 (fix20) | `vide` | *(vide)* | `0` |

Conséquences mesurées :
- `octets($tampon)` échoue sur les deux (« une chaine est attendue ») : la
  primitive est incohérente avec sa signature même sur l'oracle.
- La refonte « cadre en tampon » (`REFONTE_MEMOIRE_DESIGN.md`) est bloquée
  par cette lacune : le prototype (`jardins/tests/proto_cadre_tampon.rose`)
  montre un tampon O(1) en temps et mémoire, mais ses octets ne peuvent pas
  être relus sur le self-host.
- L'émission WASM self-host reste invalide en partie pour la même raison
  (pas de type « octets » brut, `X86_64_TOOLCHAIN_ROSE.md` § 7).

Implémenter le tampon sur le self-host est donc un point-clé : il débloque à
la fois la refonte des cadres, l'émission binaire fiable et la parité avec
l'oracle.

### 4b. Pourquoi les structures existantes ne peuvent pas servir de tampon (mesuré 08/12)

Le runtime Rust implémente le tampon comme `Rc<RefCell<Vec<u8>>>` : mutable
en O(1), partagé par référence (`rose_ref/src/run.rs:61`). Le self-host n'a
aucune valeur mutable de ce genre : les valeurs sont des chaînes immutables.

Mesure sur le self-host fix21, un simple remplissage de table
(`inserer($t,$i,$i)` puis lecture, 5 000 cases) :

| Moteur | Temps | Pic RSS |
|---|---|---|
| Oracle Rust | 0,00 s | 4 544 Kio |
| Self-host fix21 | **120 s (tué au timeout)** | **13,8 Gio** |

`tab_set` reconstruit toute la chaîne du corps (`moteur_complet.rose:tab_set`)
et `lst_get` est linéaire : toute structure immutable coûte O(N²). Un tampon
d'un million d'octets serait donc inutilisable.

### 4c. La voie viable : `mmap` (déjà émis par G5)

Le backend G5 émet déjà `mmap=222` et `mprotect=226`
(`moteur_complet.rose`, en-tête `ffi_syscalls`, « J4 »). Un tampon natif est
donc possible sans changer d'architecture : `mmap` d'un bloc d'octets, puis
`ldrb`/`strb` par index — O(1) en temps et mémoire, comme `Vec<u8>` de Rust.

Reste à faire :
1. Ajouter une étiquette de valeur `b` portant l'adresse native + la taille.
2. Émettre dans G5 les routines `tampon(n)`, `tampon_case(t,i)`,
   `tampon_pose(t,i,v)` en `mmap`/`ldrb`/`strb`.
3. Brancher `octets(chaine)` (code par octet), `remplir_hasard` et `==` sur
   cette étiquette.
4. Vérifier la parité sur `bench/dores/t_tampon.rose` et `bench/suite/sieve.rose`
   (1 million d'octets).

C'est la même brique qui débloque l'émission WASM fiable (type « octets » brut,
`X86_64_TOOLCHAIN_ROSE.md` § 7) : un tampon natif est le type octets manquant.

## 5. Chaînes longues : lecture au-delà de ~4080 caractères (mesuré 11/12)

**Constat daté.** Sur le moteur auto-hébergé (fix25), une chaîne littérale de
6 000 caractères a bien `longueur` = 6 000, mais `sous_chaine($s, 4080, 4096)`
et au-delà rendent du vide (ou des zéros), et `$s[4080]` rend 0. En deçà de
~4080 tout est correct. Seuil de l'ordre de 0x1000 : probablement un champ
d'offset ou de décalage borné à 12 bits dans le chemin d'accès aux chaînes.

**Contournement employé** (émetteur `.nwa`, commit du 11/12) : découper les
gros littéraux en morceaux de moins de 4 096 caractères et les traiter
séparément. C'est ce qui a permis d'intégrer l'icône NWI officielle (5 640
caractères hexadécimaux, découpée en 4 morceaux de 1 410).

**Non corrigé** : le correctif de fond est dans le chemin d'accès aux chaînes
du moteur (à localiser dans `g5_emit_sous` / l'helper d'indexation).
