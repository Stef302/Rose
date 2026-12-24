# Tableau de vitesse — charges de travail strictement équivalentes

Chaque programme calcule le **même RESULT** (vérifié avant chronométrage).
Temps mural médian en **ms** sur 3 tirages, cœur 15 épinglé, compilation exclue.

| Domaine | **rattle** | **rose** | **rs** | **blood** |
|---------|----------|----------|----------|----------|
| `int_loop` | 52.057 | — | 30.168 | 30.421 |
| `fib_sum` | 54.662 | — | 30.372 | 30.639 |
| `primes` | 413.005 | — | 2.913 | 138.805 |
| `matmul` | 12.860 | — | 2.812 | 3.351 |
| `tri` | 8322.029 | — | 2.918 | 691.025 |
| `chaine` | 9.429 | 3467.300 | 5.074 | 4.684 |
| `stack` | 16.615 | — | 7.026 | 6.771 |
| `nqueens` | 81.592 | — | 24.306 | 29.156 |

## Vainqueur par domaine

| Domaine | Vainqueur | Temps |
|---|---|---|
| `int_loop` | **rs** | 30.168 ms |
| `fib_sum` | **rs** | 30.372 ms |
| `primes` | **rs** | 2.913 ms |
| `matmul` | **rs** | 2.812 ms |
| `tri` | **rs** | 2.918 ms |
| `chaine` | **blood** | 4.684 ms |
| `stack` | **blood** | 6.771 ms |
| `nqueens` | **rs** | 24.306 ms |
