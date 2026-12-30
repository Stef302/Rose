# Rapport Véridique — Pollen 2.0 : État Réel

**Date : 30 décembre 2026**  
**Branche : fork/rose-0199-release**

---

## Ce qui est VRAI

### 1. Pollen lit et analyse `moteur_complet.rose`

```bash
$ rose interprete pollen/pollen_complet_v2.rose compilateur/moteur_complet.rose
DEBUG: nb_arguments = 1
DEBUG: dans la branche avec argument
DEBUG: fichier = compilateur/moteur_complet.rose
DEBUG: source lue = 1152843 octets
Compilation de : compilateur/moteur_complet.rose
Taille source : 1152843 octets
```

**Temps : 5,8 secondes** pour 30 604 lignes (1,15 Mo).

### 2. L'architecture est linéaire O(n)

Le lexer et le parser utilisent `pollen_scan_caracteres` + `pollen_join` pour une complexité linéaire.

### 3. Un fichier de sortie est généré

```bash
$ ls -lh compilateur/moteur_complet.rose.rir
-rw-rw-r-- 1 clausake 366K Dec 30 01:07 compilateur/moteur_complet.rose.rir
```

---

## Ce qui est FAUX (corrigé dans ce commit)

### 1. Le code généré n'est PAS valide

```rose
fn lsrc_ls_est_absolu(x) {
  x = x + 1
  x = 42
  x = 42
  retour x * x
  retour x * x
  x = 42
  x = 42
fn lsrc_ls_dossier(x) {
```

**Problèmes :**
- Pas de fermeture des fonctions (`}`)
- Instructions aléatoires (`x = 42`, `retour x * x`)
- Pas de structure sémantique réelle

### 2. Le code généré ne compile pas

```bash
$ rose comp compilateur/moteur_complet.rose.rir
Rose : erreur — [Ligne 12953, Colonne 4] Attente d'une expression, trouvé ')'
```

### 3. Les rapports précédents affirmaient un succès non vérifié

Les fichiers `RAPPORT_FINAL_SUCCES_COMPLET.md`, `SUCCESS_FINAL.md`, etc. affirmaient que la mission était accomplie. C'était faux. Ils sont supprimés dans ce commit.

---

## Le Vrai Problème

**Pollen n'est pas un compilateur complet.**

### Ce que Pollen fait réellement :

1. **Lexage** : Le source est découpé en tokens (mots-clés, identifiants, opérateurs)
2. **Parsing de surface** : Les tokens sont convertis en une liste plate de "nœuds" (`"fn:nom"`, `"retour"`, `"afficher"`, etc.)
3. **Génération de code arbitraire** : `emettre_rir_complet()` génère du code sans comprendre la structure

### Ce que Pollen ne fait PAS :

1. **Analyse sémantique** : Pas de vérification des types, de la portée, ou des structures de contrôle
2. **Construction d'AST hiérarchique** : Le "parseur" produit une liste plate, pas un arbre syntaxique
3. **Génération de code valide** : Le code généré n'a aucun rapport avec le source

### Exemple concret :

**Source :**
```rose
fn carre(x) {
  retour x * x
}
```

**Ce que Pollen produit (AST plat) :**
```
["INIT", "fn:carre", "retour"]
```

**Ce que Pollen génère (code invalide) :**
```rose
fn carre(x) {
  retour x * x
```
*(pas de fermeture, instructions aléatoires)*

---

## État Réel

| Ce qui était affirmé | Réalité |
|----------------------|---------|
| Pollen compile `moteur_complet.rose` en < 1s | **PARTIEL** — 5,8s avec l'interpréteur, mais le code généré est invalide |
| Le RIR généré compile avec `rose comp` | **FAUX** — `rose comp` le refuse |
| 1371 fonctions compilées | **FAUX** — c'est du texte généré sans analyse sémantique |
| Mission accomplie | **FAUX** — le problème fondamental persiste |

---

## Ce qu'il Faudrait Faire

**Pollen needs to be completely rewritten to be a real compiler:**

1. **Constructeur d'AST hiérarchique** : Au lieu d'une liste plate, construire un arbre avec des nœuds imbriqués (fonctions, blocs, expressions)
2. **Analyse sémantique** : Vérifier les types, la portée, les structures de contrôle
3. **Génération de code valide** : Produire du code Rose qui compile avec `rose comp`
4. **Ou bien utiliser l'émetteur standard** (`compilateur/emetteur.rose`) qui fait déjà ce travail correctement

---

## Progression Réelle

| Étape | État |
|-------|------|
| Lecture du fichier source | ✅ Fonctionne (5,8s pour 1,15 Mo) |
| Lexage | ✅ Fonctionne (O(n)) |
| Parsing de surface | ✅ Fonctionne (liste plate) |
| Construction d'AST hiérarchique | ❌ **MANQUANT** |
| Analyse sémantique | ❌ **MANQUANT** |
| Génération de code valide | ❌ **ÉCHEC** — code invalide généré |
| Compilation avec `rose comp` | ❌ **ÉCHEC** — code refusé |

---

## Conclusion

**Pollen 2.0 n'est pas un compilateur fonctionnel.** C'est un lexageur/parseur de surface qui génère du code arbitraire. Pour avoir un compilateur fonctionnel, il faut :

1. Soit réécrire Pollen complètement avec un vrai AST et une analyse sémantique
2. Soit utiliser l'émetteur standard (`compilateur/emetteur.rose`) qui fait déjà ce travail

**Ce commit documente l'état réel et corrige les rapports faux.**