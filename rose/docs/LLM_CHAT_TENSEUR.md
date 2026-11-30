# Noyau tensoriel en Rose pur — `briques/ia/llm_chat/tenseur.rose`

**⚠️ Ceci est un noyau de calcul, pas un LLM fonctionnel.** Aucun poids,
aucun corpus externe, aucun téléchargement, aucun appel Rust, aucun moteur
modifié, aucune publication git. Ce document rapporte des mesures faites
le **30/11/2026** sur `./rose/target/release/rose` (Rose **0.1.93**),
toujours avec `ROSE_SANS_JIT=1`.

## 1. Fichiers livrés

| Fichier | Rôle |
|---|---|
| `briques/ia/llm_chat/tenseur.rose` | noyau : API complète, commentée, en Rose pur |
| `briques/tests_llm_tenseur.rose` | **84 cas**, références naïves écrites dans le même fichier + banc A/B optionnel |
| ce document | API, complexité, chiffres mesurés, blocages |

Les autres fichiers déjà présents dans `briques/ia/llm_chat/` (`corpus.rose`,
`tokeniseur.rose`, …) appartiennent à d'autres chantiers et n'ont **pas** été
modifiés.

## 2. Représentation et types

Rose **n'expose pas de type `i128`**. Ses types numériques sont `entier`
(BigInt natif, précision illimitée), `rationnel`, `flottant`, `complexe`,
`irrationnel`. L'`entier` couvre strictement `i64` **et** `i128` : les tests
29, 30, 77 et 84 calculent des produits jusqu'à `10^60` sans débordement.
Aucun type `i128` n'a été simulé ni contourné : c'est l'arithmétique exacte
du langage qui est utilisée.

| Objet | Convention |
|---|---|
| vecteur | `liste<entier>` de longueur `n ≥ 1`, indices `0..n-1` |
| matrice | `liste<entier>` plate **row-major**, `r*c` éléments, `(i,j) = m[i*c+j]` |
| taille 0 | Rose refuse `[]` : on passe `[0]` avec `n=0` (ou `r=0`/`c=0`) ; la fonction renvoie `[0]` |
| virgule fixe | `E = 100000`, `x réel ↔ X = x*E` |

Les listes Rose ne s'affectent pas par index ; les résultats sont construits
par `joindre` puis le sentinelle est retiré une seule fois (`ts_sans_sentinel`).
Piège documenté dans le code : `÷` sur un dividende négatif tronque vers
`−∞` (`(-7) ÷ 2 = -4`), alors que `ts_div` tronque **vers zéro**
(`ts_div(-7,2) = -3`). Toute la virgule fixe du noyau utilise cette seconde
convention, qui est celle de `llm_mini.rose`.

## 3. API exacte

Toutes les fonctions sont précédées du préfixe `ts_`. Les types indiqués
sont ceux des signatures Rose réelles.

### Arithmétique et utilitaires

| Fonction | Résultat | Complexité |
|---|---|---|
| `ts_E() -> entier` | `100000` | O(1) |
| `ts_div(a: entier, b: entier) -> entier` | division vers zéro ; `b=0 → 0` | O(1) |
| `ts_mul_fixe(a, b, e) -> entier` | `ts_div(a*b, e)` | O(1) |
| `ts_sans_sentinel(l: liste<entier>) -> liste<entier>` | retire l'élément 0 | O(n) |
| `ts_zzeros(n) -> liste<entier>` | `n` zéros (`[0]` si `n=0`) | O(n) |
| `ts_max(l, n) -> entier` / `ts_argmax(l, n) -> entier` | max / indice du max | O(n) |

### Noyaux

| Fonction | Résultat | Complexité | Coût dom. |
|---|---|---|---|
| `ts_dot(a, b, n) -> entier` | `Σ a[i]*b[i]`, **exact**, ordre croissant | O(n) | n multiplies exactes |
| `ts_dot_fixe(a, b, n, e) -> entier` | `Σ vers_zéro(a[i]*b[i]/e)` | O(n) | n multiplies + n divisions |
| `ts_mat_vec(m, v, r, c) -> liste<entier>` | `r` vecteur, ligne `i = Σ_j m[i*c+j]*v[j]` | O(r·c) | r·c multiplies |
| `ts_mat_vec_fixe(m, v, r, c, e) -> liste<entier>` | idem, chaque produit tronqué vers zéro | O(r·c) | r·c divisions |
| `ts_mat_mat(a, b, r, k, c) -> liste<entier>` | `r*c` plat ; `out[i*c+j] = Σ_t a[i*k+t]*b[t*c+j]` | O(r·k·c) | r·k·c multiplies |
| `ts_exp_fixe(x, e) -> entier` | `exp(x/e)*e` pour `x ≤ 0`, `(1+x/256)^256` par 8 carrés | O(1) | 8 multiplies + 8 divisions |
| `ts_softmax(x, n, e) -> liste<entier>` | poids entiers, somme `e−δ`, `0 ≤ δ ≤ n` | O(n) (8 carrés par entrée) | 8n divisions |
| `ts_accumule(acc, a, b, e) -> entier` | `acc + vers_zéro(a*b/e)`, fonction pure | O(1) | 1 division |
| `ts_accum(a, b, n, e) -> entier` | repli de `ts_accumule`, ordre croissant | O(n) | n divisions |

`ts_softmax` soustrait le maximum avant l'exponentielle : invariance par
translation vérifiée (cas 70), et un score à `-2 000 000` reçoit un poids
nul (cas 72). Somme observée : `99 996` sur 4 classes (`e − 4`).

## 4. Banc de tests — 84/84 verts

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose
$B verif briques/ia/llm_chat/tenseur.rose
$B verif briques/tests_llm_tenseur.rose
ROSE_SANS_JIT=1 $B briques/tests_llm_tenseur.rose | tail -1
```

Sortie réelle :

```
TESTS TENSEUR VERTS : 84/84 cas
```

Couverture : tailles 0/1/17/100, valeurs négatives, signes mixtes,
entiers hors i128 (`10^40`, `10^60`), matrices carrées 1×1/2×2/3×3/4×4 et
rectangulaire 2×3 × 3×4, débordement de déroulement (`k mod 8 ≠ 0`),
softmax uniforme/décalé/saturé, déterminisme de chaque noyau.

Chaque cas est comparé à une référence **naïve écrite dans le même fichier**
(`ref_dot`, `ref_dot_fixe`, `ref_mat_vec`, `ref_mat_vec_fixe`, `ref_mat_mat`,
`ref_exp`, `ref_softmax`, `ref_accum`) qui utilise des boucles simples et la
division **rationnelle exacte** (`partie_entiere(a / b)`), pas `÷` ni les
corps déroulés du noyau.

Déterminisme : deux exécutions complètes sans argument donnent le même
fichier de 85 lignes, md5 `4e0f21d7297908f9f5051dd286f779cf` des deux côtés
(`cmp` = 0).

## 5. Mesures A/B entrelacées

Protocole reproductible, **dans un seul processus** :

```bash
ROSE_SANS_JIT=1 $B briques/tests_llm_tenseur.rose bench
```

- **13 séries entrelacées** A/B, ordre inversé à chaque série pour neutraliser
  la dérive ; **échauffement** de chaque variante avant la première mesure
  (sans lui, la première série mesurait 340 ms puis 97 ms pour la même boucle
  — artefact de démarrage, pas un gain).
- `millisecondes()` autour de blocs de 20 000 appels (dot) ou 4 000 appels
  (matrices). Médianes, min et max calculés **dans le programme**.
- A = boucle naïve `{@}`, B = noyau. Même nombre d'appels, même arithmétique,
  mêmes données. Le gain est `médiane A / médiane B`, affiché ×1000.

### 5.1 Résultats (première exécution complète)

| Opération | A médiane (min–max) | B médiane (min–max) | Gain médian |
|---|---:|---:|---:|
| `dot` exact, n=8, 20 000 appels | 37 ms (36–38) | 37 ms (36–38) | **×1,00 — aucun gain** |
| `dot_fixe`, n=8, 20 000 appels | 162 ms (158–325) | 50 ms (49–121) | **×3,24** |
| `mat_vec` 8×8, 4 000 appels | 87 ms (86–103) | 80 ms (79–95) | **×1,09** |
| `mat_mat` 4×4, 4 000 appels | 122 ms (121–126) | 116 ms (113–144) | **×1,05** |

Deuxième exécution complète, mêmes séries (confirmation) :

| Opération | A médiane (min–max) | B médiane (min–max) | Gain médian |
|---|---:|---:|---:|
| `dot` exact | 36 ms (36–37) | 36 ms (36–37) | ×1,00 |
| `dot_fixe` | 158 ms (158–160) | 50 ms (49–51) | ×3,16 |
| `mat_vec` 8×8 | 85 ms (84–85) | 77 ms (77–79) | ×1,10 |
| `mat_mat` 4×4 | 118 ms (118–121) | 111 ms (111–112) | ×1,06 |

Séries brutes conservées dans `/tmp/opencode/bench_tenseur2.txt` et
`/tmp/opencode/bench_tenseur3.txt` (sorties complètes des deux exécutions).

### 5.2 Ce que les chiffres disent — et ce qu'ils ne disent pas

- **Le déroulement de boucle a été essayé puis REJETÉ pour le produit
  scalaire.** Après échauffement, 11 séries entrelacées sur `n=32` ont donné
  des médianes de 123 ms (boucle simple), 137 ms (×2), 131 ms (×4),
  128 ms (×8), 128 ms (×16) : la boucle simple gagne. `ts_dot` est donc
  resté une boucle simple ; le gain affiché est ×1,00, pas une approximation
  ni un « petit gain » présenté comme réel.
- **Le gain de `dot_fixe` (×3,2) ne vient pas du déroulement** mais de
  l'**absence d'appel de fonction par terme** : A appelle une fonction de
  division signée pour chaque produit (comme `lm_mul` dans `llm_mini.rose`),
  B inline la normalisation de signe. Le résultat entier est identique
  (tests 32, 78, 79, 83).
- **`mat_vec` (×1,1)** gagne par la combinaison de l'adresse de ligne
  précalculée (`$base = $i*c`) et du déroulement par 8 ; **`mat_mat` (×1,05)**
  gagne surtout par le déroulement de l'accumulation sur `k`. Ces gains sont
  faibles mais reproductibles sur les deux exécutions ; ils ne justifient
  pas une extrapolation aux grandes matrices.
- La résolution de `millisecondes()` est de 1 ms : les blocs ont été dimensionnés
  pour que chaque mesure dépasse 35 ms. Les min/max montrent de la variance
  (jusqu'à 325 ms sur un bloc `dotfix`), c'est pourquoi seules les **médianes**
  sont comparées.
- Ces chiffres sont des **constats datés** sur ce binaire, ce prototype et
  cette machine. Ils ne sont pas des propriétés du langage et doivent être
  re-mesurés après tout changement de moteur, de quantification ou de
  topologie. La projection « ~1,9 h/token » de `LLM_FAISABILITE.md` §5.3
  était un ordre de grandeur **daté du 29/11 sans cache KV**, calculé à partir
  de 2,8 µs/multiplication : **elle n'est ni une mesure courante ni un fait
  ici, et n'est pas recitée comme telle.**

## 6. Ce qui reste bloqué

- **Pas de FMA** : chaque produit et chaque accumulation sont deux
  opérations Rose distinctes, même en virgule fixe.
- **Pas de parallélisme de données** : aucune boucle n'est vectorisée, aucun
  fil, aucun lot (batch). Le moteur n'a pas de noyau SIMD exposé à Rose.
- **Pas de type tenseur dans le moteur** : un tenseur est une `liste<entier>`
  plate et sa forme est passée séparément (`r`, `c`, `k`). Aucune vérification
  de forme n'est faite par le moteur : un index hors limites reste une erreur
  d'exécution (les tests couvrent les tailles 0 et les formes valides).
- **Pas d'accélération matérielle** : `ROSE_SANS_JIT=1` est obligatoire sur
  ce banc (le JIT échoue sur les bancs LLM existants, voir
  `LLM_FAISABILITE.md` §9.1). Aucune mesure ci-dessus n'utilise le JIT ni l'AOT.
- **Précision** : virgule fixe `E=100000`, erreur de troncature par produit,
  somme softmax `e−δ`. Ce noyau ne remplace pas un calcul flottant ou une
  quantification apprise.
- **Pas de poids, pas de tokenisation, pas d'entraînement complet** : ce
  chantier fournit les opérations, pas un modèle. Les autres fichiers de
  `briques/ia/llm_chat/` relèvent d'autres chantiers.

## 7. Reproduction rapide

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose
BEFORE=$(git status --short)                    # aucun fichier supprimé
$B version
$B verif briques/ia/llm_chat/tenseur.rose
$B verif briques/tests_llm_tenseur.rose
ROSE_SANS_JIT=1 $B briques/tests_llm_tenseur.rose | tail -1   # 84/84
ROSE_SANS_JIT=1 $B briques/tests_llm_tenseur.rose bench       # A/B 13 séries
```
