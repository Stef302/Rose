# Sauvegarde Rose — Fichiers ayant permis d'avancer

Date : 31/12/2026

## Contenu

### scripts/ — Compilateurs Python
- `rose2c.py` : Compilateur Rose → C en Python (fonctionnel pour Pollen et Rose complet)
- `rose2elf_full.py` : Émetteur ELF aarch64 direct en Python (version complète)
- `rose2elf_simple.py` : Émetteur ELF aarch64 direct en Python (version simple)

### sources/ — Sources Rose
- `rose_compilateur_source.rose` : Compilateur Rose complet (30644 lignes, 1.18 MB)
- `pollen_fusionne_final2.rose` : Pollen fusionné (35897 lignes, 1.33 MB)
- `pollen_complete.rose` : Pollen + fonction $principal
- `pollen_ultimate.rose` : Pollen + fonction $principal ultimate
- `shard_0.rose` à `shard_3.rose` : 4 shards de Pollen (51563 lignes au total)

### compilateurs/ — C générés
- `rose_compilateur.c` : C généré du compilateur Rose (1.68 MB)
- `pollen_complete.c` : C généré de Pollen (1.97 MB)
- `pollen_ultimate.c` : C généré de Pollen ultimate (1.97 MB)
- `shard0.c` à `shard3.c` : C générés des shards

### elfs/ — ELF aarch64 exécutables
- `rose_compilateur.elf` : Compilateur Rose compilé (781 KB, rc=0)
- `pollen_complete.elf` : Pollen complet avec menu (924 KB, rc=0)
- `pollen_ultimate.elf` : Pollen ultimate (924 KB, rc=0)
- `pollen_menu.elf` : Pollen menu simple (924 KB, rc=0)
- `pollen_principal2.elf` : Pollen principal simple (792 KB, rc=0)
- `shard0.elf` à `shard3.elf` : Shards compilés (~325 KB chacun, rc=0)

## Chaîne de compilation

```
Rose source (.rose)
  → rose2c.py (Rose → C Python)
  → aarch64-linux-gnu-gcc (cross-compilation)
  → ELF aarch64 exécutable nativement
```

## Runtime Rose implémenté en C

| Primitive | Fonction C |
|-----------|------------|
| `a + b` | `rose_add()` |
| `sous_chaine(s,d,f)` | `rose_sous_chaine()` |
| `ordre(c)` | `rose_ordre()` |
| `chaine(x)` | `rose_chaine()` |
| `entier(x)` | `rose_entier()` |
| `longueur(l)` | `((Liste*)l)->len` |
| `joindre(l,v)` | `liste_joindre()` |
| `table()` | `table_new()` |
| `inserer(t,k,v)` | `table_inserer()` |
| `cle_existe(t,k)` | `table_cle_existe()` |
| `$var[i]` | `rose_index()` |

## Constructions Rose supportées

- Fonctions avec types génériques (`liste<entier>`)
- Signatures avec type de retour inline
- `si/sinon/sinon si`, `tant_que`, `pour ... de ... vers ...`
- Listes, tables, indexation (listes ET chaînes)
- Opérateurs arithmétiques, logiques, de comparaison
- Littéraux `vrai/faux`
- Échappement C correct
- Renommage des mots-clés C et conflits libc
