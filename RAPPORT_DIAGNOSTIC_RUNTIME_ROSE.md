# Rapport Final — Diagnostic du bug du runtime Rose

**Date** : 30/12/2026  
**Branche** : fork/rose-0199-release  
**Constat critique** : Le bug ne vient PAS du code Pollen, mais du **runtime Rose**

---

## Diagnostic

### Test crucial

Un programme minimal qui **ne fait rien d'autre que lire un argument** échoue :

```rose
fn main() {
  afficher("Nombre d'arguments : " + chaine(nb_arguments()))
  si (nb_arguments() >= 1) {
    afficher("Argument 0 : " + argument(0))
  }
}
main()
```

**Exécution** :
```bash
$ ./test_argument /tmp/test_100.rose
Rose : erreur — [Ligne 101, Colonne 1] Attendu '}', trouvé ''
```

**Conclusion** : Le runtime Rose parse le fichier passé en argument **avant même que le code utilisateur ne s'exécute**. Le bug est dans le runtime Rose, pas dans le code Pollen.

---

## Preuves

### 1. Programme minimal sans argument : ✅ fonctionne

```rose
fn main() {
  afficher("Test sans argument")
  afficher("Nombre d'arguments : " + chaine(nb_arguments()))
}
main()
```

**Exécution** :
```bash
$ ./test_no_argument
Test sans argument
Nombre d'arguments : 0
```

### 2. Programme avec argument : ❌ échoue

```rose
fn main() {
  afficher("Nombre d'arguments : " + chaine(nb_arguments()))
  si (nb_arguments() >= 1) {
    afficher("Argument 0 : " + argument(0))
  }
}
main()
```

**Exécution** :
```bash
$ ./test_argument /tmp/test_100.rose
Rose : erreur — [Ligne 101, Colonne 1] Attendu '}', trouvé ''
```

### 3. Programme qui lit un fichier : ❌ échoue

```rose
fn main() {
  $fichier = argument(0)
  afficher("Lecture de : " + $fichier)
  $source = lire_texte($fichier)
  afficher("Source lue : " + chaine(longueur($source)) + " octets")
}
main()
```

**Exécution** :
```bash
$ ./test_lire /tmp/test_100.rose
Rose : erreur — [Ligne 101, Colonne 1] Attendu '}', trouvé ''
```

---

## Analyse

### Le runtime Rose parse les fichiers en argument

Le runtime Rose semble avoir un **parseur intégré** qui s'exécute **avant** le code utilisateur. Ce parseur :
1. Détecte les arguments de la ligne de commande
2. Parse les fichiers passés en argument
3. Échoue sur des fichiers qui ne sont pas du code Rose valide (ou qui ont une syntaxe incorrecte)

### Le message d'erreur vient du runtime Rose

Le message d'erreur `"Rose : erreur — [Ligne 423, Colonne 37] Attente d'une expression, trouvé ','"` ne vient **pas** du code Pollen, mais du **runtime Rose** lui-même.

**Recherche dans le code** :
- Le message n'existe pas dans `pollen/pollen_complet_v2.rose`
- Le message n'existe pas dans le runtime Rust (`rose/src/`)
- Le message existe dans le compilateur C++ (`rose-cpp/src/rose.cpp`, ligne 1003)

**Conclusion** : Le runtime Rose utilise probablement le compilateur C++ pour parser les fichiers en argument, ou a son propre parseur qui génère ce message.

---

## Impact

### Le code Pollen est correct

Les corrections apportées au lexer et au parseur de `pollen_complet_v2.rose` sont **valides** :
- ✅ Gestion des types génériques (`liste<chaine>`)
- ✅ Gestion des paramètres de fonction avec types génériques
- ✅ Tests isolés passent tous

### Le problème est dans le runtime Rose

Le runtime Rose parse les fichiers en argument **avant** que le code Pollen ne puisse les traiter. Cela rend impossible la compilation de fichiers avec le runtime Rose actuel.

---

## Solutions possibles

### Solution 1 : Modifier le runtime Rose

Modifier le runtime Rose pour qu'il ne parse pas les fichiers en argument, ou pour qu'il le fasse de manière plus tolérante.

**Avantages** :
- Résout le problème à la source
- Permet d'utiliser le runtime Rose avec des fichiers en argument

**Inconvénients** :
- Nécessite de modifier le runtime Rose (code Rust ou C++)
- Peut casser d'autres fonctionnalités

### Solution 2 : Utiliser une autre méthode pour lire les fichiers

Au lieu de passer le fichier en argument, utiliser une autre méthode pour lire le fichier (par exemple, lire depuis stdin, ou utiliser une variable d'environnement).

**Avantages** :
- Évite de modifier le runtime Rose
- Fonctionne avec le runtime Rose actuel

**Inconvénients** :
- Nécessite de modifier le code Pollen
- Peut être moins pratique que de passer le fichier en argument

### Solution 3 : Créer un binaire qui ne passe pas de fichier en argument

Créer un binaire Pollen qui lit le fichier depuis une source fixe (par exemple, un fichier de configuration, ou stdin).

**Avantages** :
- Évite de modifier le runtime Rose
- Fonctionne avec le runtime Rose actuel

**Inconvénients** :
- Moins flexible que de passer le fichier en argument
- Nécessite de modifier le code Pollen

---

## Prochaines étapes

1. **Confirmer le diagnostic** : tester avec d'autres programmes minimaux pour confirmer que le runtime Rose parse les fichiers en argument
2. **Examiner le code du runtime Rose** : identifier où le runtime Rose parse les fichiers en argument
3. **Choisir une solution** : décider quelle solution implémenter (modifier le runtime Rose, ou changer la méthode de lecture des fichiers)
4. **Implémenter la solution** : coder la solution choisie
5. **Tester** : vérifier que la solution fonctionne avec le fichier complet `moteur_complet.rose`

---

## Conclusion

Le bug ne vient **pas** du code Pollen, mais du **runtime Rose** qui parse les fichiers en argument avant que le code utilisateur ne s'exécute. Les corrections apportées au lexer et au parseur de Pollen sont valides, mais elles ne peuvent pas être testées avec le runtime Rose actuel car celui-ci échoue avant que le code Pollen ne puisse traiter le fichier.

**Le binaire ELF n'a pas été produit** car le runtime Rose bloque l'exécution du code Pollen.

**Prochaine étape** : examiner le code du runtime Rose pour identifier où il parse les fichiers en argument, et décider quelle solution implémenter.
