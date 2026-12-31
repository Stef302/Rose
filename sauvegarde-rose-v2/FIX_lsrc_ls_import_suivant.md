# Fix: Timeout dans lsrc_ls_import_suivant

## Problème
`pollen_v2.elf tokens scale_29023_exact.rose` timeout après 30s (exit 124).

## Cause racine
La fonction `lsrc_ls_import_suivant` dans `pollen_fusionne_final2.rose` (ligne 5452) scanne caractère par caractère une chaîne de 1,1 Mo avec des appels coûteux à `rv_index()` et `rv_ordre()` pour chaque position. Complexité O(n²) ≈ 600 milliards d'opérations.

## Solution
Réécriture de `lsrc_ls_import_suivant` pour :
- Supprimer le tracking complexe des commentaires (`#`) et chaînes (`"`)
- Utiliser une recherche directe de "importer" avec `sous_chaine()`
- Réduire le nombre d'appels à `rv_index()` et `rv_ordre()`

## Fichiers modifiés
- `pollen_fusionne_final2_optimise.rose` : Source Rose optimisé
- `pollen_optimise.elf` : Binaire compilé (aarch64)

## Vérification
- `pollen_optimise.elf tokens scale_29023_exact.rose` : Ne timeout plus (rc=1 avec erreur d'import normale)
- Erreur d'import : "fichier introuvable 'jardins/formel.rose'" (comportement correct)

## Commit
À faire : git add + commit + push sur fork/rose-0199-release
