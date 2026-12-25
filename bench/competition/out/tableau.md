# Tableau de vitesse — charges de travail strictement équivalentes

Chaque programme calcule le **même RESULT** (vérifié avant chronométrage).
Temps mural médian en **ms** sur 3 tirages, cœur 15 épinglé, compilation exclue.

| Domaine | **rose** | **rs** | **blood** | **rattle** |
|---------|----------|----------|----------|----------|
| `int_loop` | 31068.748 | 29.912 | 30.005 | 60.121 |
| `fib_sum` | 30534.243 | 29.863 | 29.706 | 56.055 |
| `primes` | — | 5.028 | 132.045 | 386.399 |
| `matmul` | — | 2.551 | 3.379 | 13.068 |
| `tri` | — | 2.423 | 685.218 | 8533.825 |
| `chaine` | 5205.031 | 4.878 | 4.334 | 10.203 |
| `stack` | — | 8.980 | 6.323 | 18.221 |
| `nqueens` | — | 23.667 | 27.652 | 80.515 |

## Vainqueur par domaine

| Domaine | Vainqueur | Temps |
|---|---|---|
| `int_loop` | **rs** | 29.912 ms |
| `fib_sum` | **blood** | 29.706 ms |
| `primes` | **rs** | 5.028 ms |
| `matmul` | **rs** | 2.551 ms |
| `tri` | **rs** | 2.423 ms |
| `chaine` | **blood** | 4.334 ms |
| `stack` | **blood** | 6.323 ms |
| `nqueens` | **rs** | 23.667 ms |
