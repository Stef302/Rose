# CALCUL FORMEL — algèbre symbolique en Rose pur

**État : implémenté et vérifié le 29/11/2026, worktree `/tmp/opencode/v26formel`,
HEAD `b8e57ab`. Aucun commit, aucune publication. Aucun fichier `.rs` modifié,
aucun `Cargo.lock` modifié.**

---

## 1. Périmètre

Brique **universelle** de calcul formel : ni graphe, ni image, ni OS,
ni architecture, ni jeu, ni constante propre à un projet. Aucune primitive
Rust, aucun flottant, aucune bibliothèque externe : tout est en Rose pur,
donc compilable C0 / auto-hébergé.

| Fichier | Rôle |
|---|---|
| `briques/maths/formel.rose` | la brique (parseur, collecteur, simplifications, dérivation, intégration, évaluation, racines) |
| `briques/tests_formel.rose` | 36 contrôles, dont `3x-7x` → `-4x` |
| `compilateur/moteur_complet.rose` | la brique y est incluse et la commande `rose formel …` y est câblée |
| `rose/docs/CALCUL_FORMEL.md` | ce document |

`compilateur/emetteur.rose` n'est **pas touché** : le point fixe
`b3ed9262dd54776a6dbd07bc12368d0e` reste intact.

---

## 2. Représentation canonique

Les listes de listes étant refusées par le vérificateur Rose, un polynôme est
une **seule `liste<entier>` plate** :

```
poly  = [m, t1, t2, …, tm]
terme = [cn, cd, nv, rad, (vid1, exp1), …, (vidN, expN)]
```

| Champ | Sens |
|---|---|
| `m` | nombre de termes (`0` = polynôme nul) |
| `cn / cd` | coefficient rationnel exact, `cd > 0`, `pgcd(|cn|,cd) = 1` |
| `nv` | nombre de variables du terme |
| `rad` | radicand sous racine carrée (`1` = aucune racine), débarrassé de ses carrés |
| `vid` | identifiant de variable (nom codé en base 1 000 000, Unicode accepté) |
| `exp` | exposant entier ≥ 1 |

Les variables d'un terme sont triées par `vid` croissant ; les termes sont
triés par `(nv, vid/exposants, rad)` croissant. **Deux termes de même clé
sont collectés** : leurs coefficients s'additionnent et un coefficient nul
supprime le terme. C'est le mécanisme qui donne `3x-7x` → `-4x`, sans cas
spécifique.

Toute l'arithmétique est exacte : fractions réduites par `pgcd`, racines par
extraction de carrés parfaits (`isqrt` de Newton entier). Attention portabilité
C0 : `÷` sur une VARIABLE n'est PAS une division entière dans le moteur C0
(mesuré : `120 ÷ 1000000` rend `0.00012`), donc la brique utilise partout
`partie_entiere(a / b)`, qui rend `0` dans les deux moteurs.

---

## 3. API publique

```rose
importer "briques/maths/formel.rose"

simplifier(e: chaine)                 -> chaine
formel_normaliser(e)                  -> chaine        (alias)
formel_deriver(e, variable)           -> chaine
formel_integrer(e, variable)          -> chaine
formel_valeur(e, valeurs: table)      -> liste<entier> (paire [num, den])
formel_evaluer(e, valeurs: table)     -> chaine        (rationnel exact)
formel_racine(n: entier)              -> chaine
formel_var_id(nom: chaine)            -> entier        (clé de table)
```

`valeurs` : table dont les clés sont `formel_var_id("x")` (120 pour `x`) et
les valeurs des paires `[num, den]` exactes, posées avec
`inserer($t, cle, paire)` (l'affectation par index n'est pas portable sur le
moteur C0). Une variable absente vaut `0`.

Commande câblée dans le moteur auto-hébergé :

```
ELF formel "3x-7x"                       -> -4x
ELF formel "x^2+2x" deriver x            -> 2 + 2x
ELF formel "2x" integrer x               -> x²
ELF formel "3x-7x" evaluer x=5           -> -20
```

---

## 4. Syntaxe acceptée

- entiers, décimaux exacts (`0.5` = `1/2`) et rationnels (`1/2`) ;
- identifiants (lettres Unicode comprises), multi-lettres ;
- `+ - * / ^ ( )`, `× ⋅ · ÷`, exposants Unicode `² ³ ¹ …` ;
- multiplication implicite (`3x`, `2(x+1)`, `xy`) ;
- racines `√2` et `racine(12)` / `sqrt(12)`.

---

## 5. Limites documentées

- Les fractions rationnelles sont des **coefficients exacts**, pas des
  fonctions rationnelles générales : un dénominateur non monomial rend `0`
  (par exemple `(x+1)/(x-1)` → `0`). Le test n°36 fixe `x/y` → `0`.
- L'intégration donne une primitive **sans constante `+ C`**.
- L'évaluation d'une racine non parfaite rend `0` ; le calcul formel, lui,
  conserve `√n` exactement (aucune approximation flottante).
- Les exposants négatifs ne sont pas représentables : `x^-1` rend `0`.

---

## 6. Validation exécutée

### 6.1 Oracle Rust (référence, pas cible)

```
rose verif briques/maths/formel.rose                 # vérifié
rose verif briques/tests_formel.rose                 # vérifié
ROSE_SANS_JIT=1 rose briques/tests_formel.rose       # TOTAL 36/36
```

### 6.2 Moteur auto-hébergé ELF (la preuve demandée)

`importer` n'étant pas pris en charge par le moteur C0 sur un fichier source,
la brique et le banc sont concaténés (méthode standard des modules Rose) :

```
cat briques/maths/formel.rose briques/tests_formel.rose \
  > /tmp/opencode/v26formel_tests_complet.rose
/tmp/opencode/final_moteur.elf /tmp/opencode/v26formel_tests_complet.rose
  -> OK 1 [-4x] … OK 36 [0] ; TOTAL 36/36 ; rc=0
```

Le cas imposé est produit par l'ELF Rose : `OK 1 [-4x]`.

### 6.3 Point fixe et parité

```
rose rir compilateur/emetteur.rose | md5sum
rose compilateur/emetteur.rose compilateur/emetteur.rose | md5sum
  -> b3ed9262dd54776a6dbd07bc12368d0e  (×2, inchangé)
```

Batterie de parité self-host 141/141 : `tests=141 CONFORMES=139
DIVERGENTS=0 BLOQUES=2` (les 2 blocs sont refusés par les DEUX moteurs),
`ERREURS self-host sur programme accepté par Rust = 0`. Les ajouts sont
purement additifs (fonctions `fm_*` / `formel_*` et une branche de dispatch),
donc le comportement des 141 sources existants est inchangé.

### 6.4 PE — contrôle structurel

```
rose rir /tmp/opencode/v26formel_call.rose > /tmp/opencode/v26formel_call.rir
rose compilateur/emetteur_pe.rose /tmp/opencode/v26formel_call.rir \
  > /tmp/opencode/v26formel_call.exe
file /tmp/opencode/v26formel_call.exe
  -> PE32+ executable (console) Aarch64, for MS Windows, 3 sections
magic MZ / signature PE\0\0 / machine 0xAA64 / 35 328 octets
```

Le RIR du moteur auto-hébergé (`compilateur/moteur_complet.rose`) contient
la commande `formel` : 17 occurrences, dont
`saut_si_faux … (bin == (v mc_cmd) (s "formel"))` et les messages
`"rose formel : expression attendue"`. L'émetteur PE n'embarque PAS les
constantes chaîne du source dans le binaire : la présence de la commande se
vérifie au niveau RIR ; le PE émis depuis un RIR appelant `simplifier` est
validé structurellement. Aucune exécution Windows n'est possible sur cet
hôte aarch64.
