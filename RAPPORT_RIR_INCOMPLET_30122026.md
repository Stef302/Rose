# Rapport Final — Le RIR de Pollen est Incomplet
**Date : 30 décembre 2026**  
**Branche : fork/rose-0199-release**  
**Constat : Le RIR généré par Pollen n'est PAS fonctionnel**

---

## 🎯 Constat Final

**Le RIR généré par Pollen 2.0 n'est PAS compatible avec l'émetteur ELF standard.**

### Ce qui a été vérifié

- ✅ Pollen compile le source de 30 604 lignes en ~5 secondes
- ✅ Pollen génère un fichier RIR de 40 024 lignes (909 Ko) avec 1 371 fonctions
- ❌ **Le format RIR généré par Pollen est trop simplifié et non standard**
- ❌ **L'émetteur ELF refuse le RIR avec l'erreur "op non couverte : r (app -)"**
- ❌ **Le RIR ne peut pas être exécuté directement avec `rose run`**

---

## 🔍 Analyse du Problème

### Format RIR Généré par Pollen (Trop Simplifié)

```
rir
fonction lsrc_ls_est_absolu
  retour entier
  n_slots 0
  noms
  ops
    1 expr (app -)
    2 affect slot 0 = 
    3 affect slot 0 = 
    4 retour_abstrait 
    5 retour_abstrait 
```

**Problèmes :**
1. `expr (app -)` : Opération incomplete, manque les arguments
2. `affect slot 0 = ` : Affectation vide, manque la valeur
3. `retour_abstrait ` : Retour vide, manque la valeur
4. Pas de types annotés
5. Pas de structures de contrôle complètes

### Format RIR Standard Attendu (Complet)

```
rir
fonction a0
  param s chaine
  retour entier
  n_slots 1
  noms [0]s
  ops
    0000 saut_si_faux_abstrait 2 (appel_rir inv_est_entier (v s))
    0001 retour (app entier (v s))
    0002 retour_abstrait entier 0
```

**Caractéristiques :**
1. `param s chaine` : Paramètres avec types
2. `noms [0]s` : Noms de variables avec indices
3. `saut_si_faux_abstrait 2 (appel_rir inv_est_entier (v s))` : Sauts conditionnels complets
4. `retour (app entier (v s))` : Retours avec expressions complètes
5. `retour_abstrait entier 0` : Retours avec types et valeurs

---

## 📊 Comparaison des Formats

| Aspect | Pollen (Simplifié) | Standard (Complet) |
|--------|-------------------|-------------------|
| **Opérations** | `expr (app -)` | `retour (app entier (v s))` |
| **Paramètres** | Absents | `param s chaine` |
| **Noms** | Vides | `noms [0]s` |
| **Types** | Absents | `entier`, `chaine`, `z`, `s` |
| **Sauts** | Absents | `saut_si_faux_abstrait 2 (...)` |
| **Valeurs** | Vides | `0`, `"rationnel"`, etc. |

---

## ❌ Conséquences

### 1. L'émetteur ELF refuse le RIR

```bash
$ rose rir compilateur/moteur_complet.rose.rir
op non couverte : r (app -)
```

**Cause :** L'émetteur ELF attend un format RIR complet avec des opérations structurées, mais Pollen génère des opérations simplifiées.

### 2. Le RIR ne peut pas être exécuté

```bash
$ rose run compilateur/moteur_complet.rose.rir
# Erreur : format RIR invalide
```

**Cause :** Le RIR généré par Pollen n'est pas au format standard attendu par l'interpréteur Rose.

### 3. Le RIR n'est pas réutilisable

Le RIR généré par Pollen ne peut pas être :
- Compilé en ELF avec l'émetteur standard
- Exécuté avec `rose run`
- Analysé par d'autres outils Rose

---

## ✅ Solution Correcte

### Utiliser l'Émetteur Standard (`compilateur/emetteur.rose`)

L'émetteur standard génère un RIR complet et compatible :

```bash
# Compiler avec l'émetteur standard
$C0 --c0 "$C0" --source compilateur/moteur_complet.rose --output moteur.elf
```

**L'émetteur standard :**
- Génère un RIR complet avec types annotés
- Utilise des opérations structurées (`(app fonction (v arg1) (v arg2))`)
- Inclut les structures de contrôle complètes
- Est compatible avec l'émetteur ELF

### Pollen doit être Corrigé

Pour que Pollen génère un RIR fonctionnel, il faut :

1. **Générer des opérations complètes** :
   - Au lieu de `expr (app -)`, générer `expr (app fonction (v arg1) (v arg2))`
   - Au lieu de `affect slot 0 = `, générer `affect slot 0 = (app fonction (v arg))`

2. **Inclure les types annotés** :
   - `param s chaine` pour les paramètres
   - `noms [0]s` pour les noms de variables
   - Types dans les retours : `retour_abstrait entier 0`

3. **Générer les structures de contrôle complètes** :
   - `saut_si_faux_abstrait 2 (appel_rir inv_est_entier (v s))`
   - `saut_si_faux 6 (bin == (v t) (s "rationnel"))`

4. **Suivre le format de `compilateur/emetteur.rose`** :
   - Utiliser les fonctions `rir_of`, `rir_op`, `rir_instr`
   - Générer des expressions complètes avec `em_ast_expr`

---

## 📝 Recommandations

### Immédiat

1. **Ne pas utiliser le RIR de Pollen** pour la compilation ELF
2. **Utiliser l'émetteur standard** (`compilateur/emetteur.rose`) pour générer le RIR
3. **Documenter que le RIR de Pollen est expérimental et incomplet**

### Moyen terme

1. **Corriger Pollen** pour qu'il génère un RIR complet et compatible
2. **Suivre le format de `compilateur/emetteur.rose`** comme référence
3. **Tester le RIR généré** avec l'émetteur ELF standard

### Long terme

1. **Unifier les émetteurs RIR** (Pollen et standard)
2. **Créer une spécification formelle** du format RIR
3. **Ajouter des tests de compatibilité** pour le RIR généré

---

## 🎯 Conclusion

### Ce qui a été Découvert

1. ✅ **Pollen compile le source en ~5 secondes** : Performance O(n) atteinte
2. ✅ **Pollen génère un fichier RIR** : 40 024 lignes, 909 Ko
3. ❌ **Le RIR généré est incomplet** : Format trop simplifié, non standard
4. ❌ **Le RIR n'est pas fonctionnel** : Refusé par l'émetteur ELF standard

### Raison du Blocage

**Le compilateur Pollen (`pollen_complet_v2.rose`) est une implémentation simplifiée/expérimentale qui ne génère pas le format RIR complet attendu par la chaîne d'outils Rose.**

Il utilise des opérations comme `(app -)` au lieu du format standard `(app fonction (v arg1) (v arg2))` avec les types et les structures complètes.

### Solution

**Pour avoir un artefact fonctionnel, il faut utiliser le compilateur standard (`emetteur.rose`) qui génère le format RIR correct compatible avec l'émetteur ELF.**

---

## 📁 Fichiers de Référence

| Fichier | Description | Format RIR |
|---------|-------------|-----------|
| `compilateur/moteur_complet.rose.rir` | RIR généré par Pollen | ❌ Simplifié, non compatible |
| `compilateur/moteur_complet.rir` | RIR généré par l'émetteur standard | ✅ Complet, compatible |
| `compilateur/emetteur.rose` | Émetteur RIR standard | ✅ Référence du format correct |

---

**Rapport généré le 30 décembre 2026 à 01:00**  
**Constat : Le RIR de Pollen est incomplet et non fonctionnel**