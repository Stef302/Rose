# Pollen — conception du compilateur Rose le plus rapide

## Objectif

Un compilateur Rose qui **surpasse LLVM/Cranelift en vitesse de compilation**
tout en produisant du code natif aarch64 correct. Cible : le RIR (représentation
intermédiaire) du compilateur actuel, pour réutiliser l'émission G5 existante
(déjà correcte et rapide).

## Constat : pourquoi le compilateur actuel est lent

Le compilateur actuel (`moteur_complet.rose`, 30k lignes) met ~27 min à produire
le RIR. Causes mesurées (`RAPPORT_FRONT_QUADRATIQUE.md`) :

| fonction | complexité | cause |
|---|---|---|
| `fusionner_imports_prof` | O(S²) | rescan depuis 0 pour chaque ligne |
| tri par sélection + « pris » | O(F³) | rescan de `$ordre` à chaque tour |
| `check_appel` | O(C×F) | 2 scans de `$fnoms` par appel |
| `entree` | O(E×K) | scan complet de `$foi` à chaque nœud |
| `env_get`/`env_put` | O(R×V) | pas de déduplication |

**Principe central de Pollen** : chaque opération est O(1) amorti via des
**tables de hachage** (Rose : `table()` + `cle_existe`/`inserer`), jamais de
recherche linéaire dans une liste.

## Architecture : pipeline en 5 passes

```
source.rose
   │
   ▼
[P1] LEXER        → liste de tokens (ligne, col, type, texte)
   │                une passe, O(n), table de classes pré-calculée
   ▼
[P2] PARSER       → AST (arbres en pools plats, indices entiers)
   │                descente récursive, O(n), tables nom→déf pour les appels
   ▼
[P3] RESOLVEUR    → AST annoté (chaque nom résolu en index global)
   │                O(n) via table nom→index (plus de scan linéaire)
   ▼
[P4] VERIFIEUR    → AST typé (plus de vérification de types)
   │                O(n) via table indice→vue (plus de scan de $foi)
   ▼
[P5] EMETTEUR RIR → RIR texte (format du compilateur actuel)
                    O(n), écriture séquentielle
```

Chaque passe est **indépendante** et **testable isolément**. L'équivalence se
vérifie passe par passe contre le compilateur actuel (tokens, AST, RIR).

## Structures de données (le cœur de la vitesse)

### Table de symboles (P2/P3) — remplace les scans linéaires

```
# au lieu de : rechercher $nom dans $fnoms (liste, O(F) par appel)
# on fait :    table nom → index global de la fonction (O(1))
$symboles = table()
inserer($symboles, $nom, $index_global)
# résolution : $idx = $symboles[$nom]   (O(1) via cle_existe)
```

### Table de ports d'entrée (P4) — remplace le scan de $foi

```
# au lieu de : scanner $foi (liste de tous les ports) à chaque nœud
# on fait :    table indice_de_nœud → vue (O(1))
$vue_par_noeud = table()
inserer($vue_par_noeud, $noeud, $vue)
```

### Pools d'AST plats (P2) — évite les listes de listes

```
# AST en pools parallèles (déjà le motif du vérificateur actuel) :
$genre = [0 : chaine]   # lit/ch/bol/v/lst/idx/uni/fac/app/bin
$gauche = [0 : entier]  # index du fils gauche (0 = absent)
$droite = [0 : entier]  # index du fils droit
$texte = [0 : chaine]   # texte brut (littéral, nom)
# un nœud i est à la position i (pool), jamais réécrit → pas de copie
```

### Lexer : table de classes pré-calculée (P1)

```
# au lieu de : ordre(sous_chaine($src,$i,$i+1)) par caractère (lent)
# on fait :    une table classe[256] pré-calculée, accès O(1)
# mais Rose n'a pas de tableau d'octets → on utilise une chaine de 256
# caractères où la position = le code ASCII, valeur = classe.
$classes = "...."  # 256 caractères, index = ASCII, valeur = classe
$cl = sous_chaine($classes, $o, $o + 1)   # O(1) si sous_chaine est O(1)
```

**Limite mesurée** : `sous_chaine` en Rose interprété n'est pas O(1) (alloue).
Le lexer Pollen en Rose interprété sera donc **plus lent** que le lexer natif
compilé. **Solution** : Pollen doit être **compilé** (AOT) pour être rapide,
pas interprété. C'est le rôle du build en deux étages.

## Plan d'implémentation

### Phase 1 — Lexer + Parser (oracle d'équivalence)
- `pollen/lex.rose` : ✅ fait (équivalent au `tokens` actuel, 6/8 domaines).
- `pollen/parse.rose` : parseur → AST en pools. Équivalence : même AST que
  `rose ast` sur les 8 domaines.

### Phase 2 — Résolveur + Vérificateur (tables O(1))
- `pollen/resolve.rose` : table nom→index, annotation de l'AST.
- `pollen/verif.rose` : table indice→vue, vérification de types.
- Équivalence : même « vérifié »/message d'erreur que `rose verif`.

### Phase 3 — Émetteur RIR
- `pollen/rir.rose` : AST typé → RIR texte.
- Équivalence : RIR identique au `rose rir` actuel (octet pour octet).

### Phase 4 — Compilation AOT de Pollen
- Compiler Pollen lui-même avec le moteur (build en deux étages).
- Mesurer : Pollen compilé vs LLVM/Cranelift sur le source complet.

## Critères de réussite

1. **Correction** : RIR identique au compilateur actuel sur les 8 domaines.
2. **Vitesse** : Pollen compilé < 1 min sur le source complet (30k lignes),
   soit > 500 lignes/s (vs < 145 actuellement).
3. **Échelle** : Pollen compile le source complet en monolithique (pas de
   shards), car chaque passe est O(n) et la table de symboles est O(1).

## Ce qui rend Pollen meilleur que LLVM/Cranelift

- **Simplicité** : Rose est plus petit que C++/Rust → moins de cas à gérer.
- **Tables O(1)** : pas de recherche linéaire (contrairement au compilateur
  actuel qui fait des scans).
- **Pools plats** : AST en pools d'indices entiers, pas de pointeurs ni de
  listes de listes → locality of reference, pas de GC.
- **Pipeline séparé** : chaque passe est testable et optimisable isolément.
- **Auto-hébergé** : Pollen est écrit en Rose, donc il compile le compilateur
  Rose (bootstrap), ce qui est une preuve de complétude.

## Prochaine étape immédiate

Implémenter `pollen/parse.rose` (P2) et valider l'équivalence AST sur les
8 domaines. C'est la brique qui débloque P3/P4/P5.