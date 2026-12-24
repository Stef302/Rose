# Thorn — livré avec Rose 0.1.99

À partir de **Rose 0.1.99**, le vérificateur de preuves **Thorn** fait partie
des livrables officiels. Il permet de **prouver mathématiquement** un programme
Rose avant de l'exécuter, sur le modèle de Rattle/AnTT.

## Contenu

| Élément | Rôle |
|---|---|
| `thorn/src/noyau.rose` | Noyau de typage : β/α-équivalence, ι-réduction, `verifier()` et `convertible()` |
| `thorn/src/certificats.rose` | Certificats exacts (entiers BigInt, rationnels, symbolique) + terme de preuve Thorn re-soumis au noyau |
| `thorn/src/contrats.rose` | Contrats `exige` / `assure` |
| `thorn/preuve_bench.rose` | Preuves des identités fondatrices du banc « qui font trembler » + contrôles négatifs |
| `thorn/tests_preuve_bench.sh` | Garde-fou : **preuve d'abord, benchmark ensuite** |
| `thorn/tests_regression.sh` | Suite complète de non-régression (CI `.github/workflows/thorn.yml`) |

## Utilisation

```bash
# 1. Vérifier les preuves Thorn (identités BigInt exactes + termes du noyau)
rose thorn/preuve_bench.rose

# 2. N'exécuter le banc qu'après preuve réussie
bash thorn/tests_preuve_bench.sh

# 3. Suite complète de non-régression Thorn
bash thorn/tests_regression.sh
```

`thorn/preuve_bench.rose` imprime `RESULTAT: OK` uniquement si :
1. chaque identité est **recalculée en arithmétique exacte** (BigInt Rose, sans débordement) ;
2. chaque terme de preuve est **re-soumis au noyau** `verifier()` + `convertible()` ;
3. les certificats **altérés** (RESULT falsifié, lemme inconnu) sont **rejetés**.

Aucun « ok = vrai » n'est codé en dur. La couverture est explicitement déclarée
dans `thorn/src/certificats.rose` : les certificats prouvent les identités
fondatrices, et la conformité des programmes exécutés est vérifiée séparément
par `bench/competition/run.py` (RESULT identique vérifié avant tout chronométrage).
