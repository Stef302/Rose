# Tableau de vitesse — charges de travail strictement équivalentes

Chaque programme calcule le **même RESULT** (vérifié avant chronométrage).
Temps mural médian en **ms** sur 3 tirages, cœur 15 épinglé, compilation exclue.

| Domaine | **rose** |
|---------|----------|
| `int_loop` | 85.440 |
| `fib_sum` | 82.298 |
| `primes` | 474.369 |
| `matmul` | 6428.168 |
| `tri` | — |
| `chaine` | 14.687 |
| `stack` | — |
| `nqueens` | 327.640 |

## Vainqueur par domaine

| Domaine | Vainqueur | Temps |
|---|---|---|
| `int_loop` | **rose** | 85.440 ms |
| `fib_sum` | **rose** | 82.298 ms |
| `primes` | **rose** | 474.369 ms |
| `matmul` | **rose** | 6428.168 ms |
| `chaine` | **rose** | 14.687 ms |
| `nqueens` | **rose** | 327.640 ms |
