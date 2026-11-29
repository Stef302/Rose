# IA légère — réseau de neurones en Rose pur

Statut : **implémenté et mesuré** (29/11/2026, worktree `v29ia`).

## 1. But

Une brique de réseau de neurones **vraiment légère** :

- aucun poids pré-entraîné, aucun téléchargement, aucun modèle externe ;
- aucune dépendance (ni crate, ni wheel, ni libc, ni GMP) ;
- aucun flottant natif ;
- un seul fichier Rose lisible, `briques/ia/reseau.rose`, ~480 lignes ;
- le même résultat sur l'oracle Rust, l'ELF self-hosté C0 et le PE.

Le réseau est un **perceptron multicouche (MLP)** générique : nombre de
couches et largeurs choisis par l'appelant (`reseau_creer([2,4,1])`).

## 2. Représentation : virgule fixe exacte

Une valeur `x` est stockée comme l'entier `X = x · E`, avec `E = 100000`
(1/100000 près). C'est un rationnel de **dénominateur constant** : toutes les
opérations restent dans ℤ et le résultat est reproductible au bit près.

| Quantité | Formule en entiers |
|---|---|
| addition / soustraction | `a ± b` |
| produit | `partie_entiere((a·b)/E)` |
| sigmoïde | `partie_entiere(E·(E+\|z\|+z) / (2·(E+\|z\|)))` |
| dérivée sigmoïde | `partie_entiere(E³ / (2·(E+\|z\|)²))` |
| pas de gradient | `partie_entiere(pas·gradient/E)` |

La sigmoïde rationnelle `σ(z) = (1 + z/(1+|z|))/2` est croissante, bornée dans
`]0,1[` et dérivable **partout** (contrairement au ReLU, qui peut tuer des
neurones). `E³ = 10^15` tient confortablement dans un entier machine : aucune
explosion de taille.

> **Pourquoi pas des paires numérateur/dénominateur exactes ?** Mesuré dans
> ce worktree : après 3 itérations sur XOR, les dénominateurs non réduits
> dépassaient **150 000 octets** et le PGCD BigInt rendait le calcul prohibitif.
> La virgule fixe garde tout dans `i64` (voir aussi `briques/maths/vecteur.rose`,
> qui documente les troncatures du backend C0 sur les divisions de variables).

### Portabilité des opérations (mesuré)

| Écriture | Rust | ELF self-host C0 | Verdict |
|---|---|---|---|
| `partie_entiere(a/b)` | 3 pour 7/2 | 3 pour 7/2 | ✅ utilisée partout |
| `a ÷ b` **dans un corps de fonction** | 3 | 3.5 | ❌ interdite |
| `abs(grand_entier)` | flottant | — | ❌ remplacée par `ia_abs` |
| `a % b` | conforme | conforme | ✅ (initialisation LCG) |

## 3. Structures

```
réseau    = [L, d0, d1, ..., dL, w..., b...]   # liste plate d'entiers
activation = [a0, a1, ...]                     # valeurs en virgule fixe
exemples  = [nb, d0, dL, x0..., y0..., ...]
```

La couche `l` contient `d[l+1]·d[l]` poids puis `d[l+1]` biais. La trace de
propagation stocke `A0, (Z1,A1), (Z2,A2), …` dans une seule liste plate.

## 4. API

| Fonction | Rôle |
|---|---|
| `reseau_creer(dimensions)` | poids déterministes (LCG entier, pas de hasard) |
| `reseau_avant(r, entrees)` | propagation avant, retourne les sorties |
| `reseau_apprendre(r, exemples, iterations, pas)` | batch + rétropropagation, retourne un **nouveau** réseau |
| `ia_erreur(r, exemples)` | somme des écarts² en virgule fixe |
| `reseau_sauvegarder(r, chemin)` / `reseau_charger(chemin)` | texte, entiers séparés par des espaces |
| `ia_fabriquer_exemples`, `ia_depuis_entiers`, `ia_entier`, `ia_dec` | utilitaires |
| `ia_poids`, `ia_biais`, `ia_sig`, `ia_sig_der`, `ia_relu` | primitives testées |

Les listes Rose sont des valeurs : `reseau_apprendre` **retourne** le réseau
appris, il ne modifie pas son argument.

## 5. Algorithme

1. **Propagation** : `z_j = Σ_i w[j,i]·a_i + b_j`, `a_j = σ(z_j)`.
2. **Sortie** : `δ_j = (a_j − y_j)·σ'(z_j)`.
3. **Couches cachées** (de la dernière à la première) :
   `δ_i = σ'(z_i)·Σ_j w[j,i]·δ_j`.
4. **Gradients** : `∂E/∂w[j,i] = δ_j·a_i`, `∂E/∂b_j = δ_j`, accumulés sur
   tout le batch.
5. **Descente** : `w ← w − pas·gradient` (un seul pas simultané par itération).

## 6. Complexité

Avec `L` couches, `n_l` neurones, `P = Σ_l n_l·n_{l-1}` poids, `N` exemples et
`T` itérations :

- propagation : `O(N·P)` ;
- rétropropagation : `O(N·P)` ;
- mémoire : `O(P + Σ n_l)` entiers, **aucune allocation implicite** ;
- coût total : `O(T·N·P)`.

Mesure réelle ( oracle Rust, `ROSE_SANS_JIT=1` ) : XOR `2-4-1`, `N=4`,
`T=600` → **2,3 s**, erreur `1,212050 → 0,023810`.

## 7. Démonstration

```bash
cd <worktree>
ROSE_SANS_JIT=1 rose briques/ia/demo.rose
ROSE_SANS_JIT=1 rose briques/tests_ia.rose     # 41/41 cas
rose verif briques/ia/reseau.rose
```

Sortie réelle mesurée (extrait) :

```
Erreur AVANT : 1.212050
Erreur a 100 it. : 0.809530
Erreur a 300 it. : 0.038340
Erreur a 600 it. : 0.023810
  XOR(0,0)=0.0811  XOR(0,1)=0.9250  XOR(1,0)=0.9250  XOR(1,1)=0.0774
Sauvegarde/chargement exact : vrai / vrai
```

## 8. Self-host et limites nommées

Le moteur self-hosté (`/tmp/opencode/final_moteur.elf`) n'implémente pas
`importer` : on **concatène** les sources (`reseau.rose` + corps du programme)
avant de l'exécuter, comme pour les autres briques du dépôt.

Limites **mesurées et documentées**, pas des promesses :

1. **JIT Rust** : les appels imbriqués de fonctions typées utilisant
   `partie_entiere`/`%` écrasent une variable locale de l'appelant. Les
   programmes de cette brique doivent donc tourner avec `ROSE_SANS_JIT=1`
   (ou `rose interprete`). C'est aussi le régime utilisé par le harnais de
   parité 141 sources. Aucune modification du moteur Rust n'a été faite.
2. **C0 self-hosté** : une `liste<entier>` d'un **seul** élément nul a une
   longueur corrompue (`longueur([0]) = 1159` mesuré). `ia_zeros(1)` renvoie
   donc deux cases ; l'index 0 reste le seul utilisé.
3. **C0 self-hosté** : après `reseau_apprendre`, une copie du réseau passée
   à `reseau_avant` peut être périmée (mesuré sur un réseau `2-1-1`). Les
   poids affichés sont corrects ; la propagation doit relire le réseau
   fraîchement. Ce chantier n'a pas modifié l'émetteur C0 (point fixe
   `b3ed9262…` intact).
4. **Précision** : `1/E = 10⁻⁵`. Une somme de gradients peut être tronquée ;
   c'est déterministe et identique sur tous les backends, mais ce n'est pas
   une précision arbitraire.
5. **Périmètre** : MLP dense, batch complet, sigmoïde rationnelle. Ni CNN,
   ni attention, ni Adam, ni normalisation par lots — volontairement.

## 9. Conformité mesurée (29/11/2026)

- `rose verif` : 3/3 fichiers vérifiés.
- Banc IA : **41/41 cas verts** (`ROSE_SANS_JIT=1`).
- Démo XOR : erreur `1,212050 → 0,023810` en 600 itérations ; prédictions
  `0,0811 / 0,9250 / 0,9250 / 0,0774`.
- ELF self-hosté (`/tmp/opencode/final_moteur.elf`, md5 `04ba0749…`) :
  création, propagation et une itération d'apprentissage **octet-pour-octet
  identiques** à l'oracle Rust (sources concaténées, `importer` non géré).
- Point fixe émetteur : `b3ed9262dd54776a6dbd07bc12368d0e` × 2.
- PE32+ produit par l'émetteur Rose pur : structure valide (4 096 octets).
- Parité corpus self-host (141 sources) : **141 cas, 0 divergent, 0 erreur** ;
  139 `CONFORME`, 2 `BLOQUE` (t107_hof_var, t55_liste_imbriquee : refus
  identiques des deux moteurs, cas historiques non liés à cette brique).
- Aucun `.rs` modifié, aucun poids HuggingFace touché, aucun téléchargement.

## 10. Fichiers

- `briques/ia/reseau.rose` — brique (zéro dépendance)
- `briques/ia/demo.rose` — démonstration XOR réelle
- `briques/tests_ia.rose` — 41 tests
- `briques/ia/valider.sh` — protocole de validation reproductible
