# Brique #7 — File d'événements non bloquante (poll / try-read)

**État : ✅ brique Rose pure livrée.**

## Brique

`briques/evenements/file.rose` : file circulaire abstraite d'événements.
Aucun clavier, aucun contrôleur, aucun OS : un événement est un triplet
d'entiers `(genre, code, valeur)` dont le sens appartient à l'application.

- `eve_creer(capacite)` → file (liste<entier>, capacité >= 1) ;
- `eve_pousser(q, genre, code, valeur)` → nouvelle file (inchangée si pleine) ;
- `eve_essayer(q)` → `[genre, code, valeur, file_mise_a_jour]`, ou
  `[-1,-1,-1]` immédiatement si la file est vide — **jamais de blocage** ;
- `eve_regarder(q)` → sondage sans consommation ;
- `eve_longueur`, `eve_vide`, `eve_pleine`, `eve_file_depuis`, `eve_vider`.

Aucune fonction d'attente n'est fournie : c'est un choix de contrat, pas un
oubli. Les mises à jour sont des copies explicites car Rose interdit
l'affectation par index d'une liste (motif `compilateur/brique_runtime.rose`).

## Preuve

```
$ ROSE_SANS_JIT=1 rose verif briques/tests_file.rose
vérifié
$ ROSE_SANS_JIT=1 rose briques/tests_file.rose
TESTS FILE VERTS : 11 contrôles, lecture non bloquante, file circulaire
```

Contrôles : sonde sur file vide, capacity, débordement refusé, `regarder` sans
consommation, FIFO, rotation circulaire après consommation, charge utile,
vidage, réutilisation.

Validation C0 : `$C0 briques/tests_file.rose > f.elf && ./f.elf` rend
`TESTS FILE VERTS : 11 contrôles, lecture non bloquante, file circulaire`
(rc=0), sortie identique à l'oracle.
