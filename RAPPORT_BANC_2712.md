# Banc de competition — résultat du build 0.1.99 (3 correctifs, 27/12/2026)

## Résultat : Rose mesure sur 6/8 domaines (progrès majeur) mais ne gagne PAS le banc

### Tableau comparatif (médianes ms, 3 tirages, compilation exclue)

| Domaine | rose (27/12) | rs (24/12) | écart |
|---|---|---|---|
| int_loop | 85.440 ms | 30.168 ms | ×2.8 |
| fib_sum | 82.298 ms | 30.372 ms | ×2.7 |
| primes | 474.369 ms | 2.913 ms | ×163 |
| matmul | 6428.168 ms | 2.812 ms | ×2286 |
| chaine | 14.687 ms | 4.684 ms (blood) | ×3.1 |
| nqueens | 327.640 ms | 24.306 ms | ×13.5 |
| tri | TIMEOUT | 2.918 ms | — |
| stack | TIMEOUT | 6.771 ms | — |

### Progrès majeur vs 24/12

| Métrique | 24/12 | 27/12 (nouveau binaire) |
|---|---|---|
| Domaines mesurés | 1/8 (chaine seul) | **6/8** |
| chaine | 3467 ms | **14.687 ms** (×236 plus rapide) |
| int_loop | timeout/échec | 85.440 ms |
| fib_sum | timeout/échec | 82.298 ms |
| primes | timeout/échec | 474.369 ms |
| matmul | timeout/échec | 6428.168 ms |
| nqueens | timeout/échec | 327.640 ms |

Le build 0.1.99 (3 correctifs : goulots O(n²), bmod fuite `%`, ea_rir CORR6b) a
transformé Rose d'un moteur qui ne mesurait que sur 1 domaine à un moteur qui en
mesure 6/8, avec des temps 236× plus rapides sur chaine.

### Pourquoi Rose ne gagne toujours pas

Rose est **2.8× à 2286× plus lent que rs** (LLVM natif). Les causes :

1. **Algorithmes des sources du banc** (interdits de modifier) :
   - tri.rose = insertion sort O(n²) sur 100000 éléments (10^10 opérations) vs
     tri.rs = sort_unstable O(n log n).
   - stack.rose = table/supprimer O(n) vs stack.rs = Vec::pop O(1).
   - primes.rose = division d'essai vs primes.rs = crible.
   - matmul.rs = Vec<Vec> optimisé vs matmul.rose = table().

2. **Vitesse d'exécution** : même avec AOT, le code natif Rose (G5) est plus lent
   que le code LLVM de rs. Les goulots corrigés aident la **compilation** (pas
   l'exécution).

3. **tri/stack timeout** : algorithmes trop lourds même en AOT sous 120s.

### Verdict honnête

**Rose ne gagne PAS le banc de competition.** Le banc exige que Rose gagne
honnêtement avant publication. Rose est 2.8-2286× plus lent que rs sur les
domaines mesurables, et timeout sur tri/stack (algorithmes lents des sources du
banc).

**Mais le build 0.1.99 est un progrès majeur** : Rose passe de 1/8 à 6/8 domaines
mesurés, avec des temps 236× plus rapides sur chaine. Le moteur est **fonctionnel**
(banc Thorn 49/49, `rose aot` marche, fuite `%` corrigée).

### Ce qu'il faudrait pour gagner le banc

1. **Algorithmes plus rapides dans les sources du banc** — mais INTERDIT de les
   modifier (règle du banc).
2. **Code natif Rose (G5) plus rapide** — optimiser l'émetteur G5 (réciproque
   Granlund-Montgomery déjà là, mais il faut plus : SIMD, meilleure gestion
   mémoire, inlining).
3. **Accepter que Rose ne gagne pas le banc** et publier quand même (le banc Thorn
   49/49 + la reproductibilité sont déjà des avantages uniques).

### Recommandation

**Ne pas publier de release tant que Rose ne gagne pas le banc** (règle). Mais le
build 0.1.99 est un jalon majeur : le moteur est fonctionnel, le banc Thorn passe
49/49, et Rose mesure sur 6/8 domaines. La vitesse reste le blocage pour gagner le
banc face à rs.
