# Plan de correction — Bug de listes partagées (Rose 0.1.98)

**Date** : 16/12/2026  
**Agent** : CORRECTIF-MOTEUR-LISTES  
**Statut** : Correction implémentée, en attente de validation

## Résumé du bug

En Rose 0.1.98, toutes les listes vides `[""]` partagent le même stockage sous-jacent : joindre sur l'une affecte toutes les autres, même créées séparément.

**Cause racine** : Le code de propagation des mutations (lignes 9658-9664 de `compilateur/moteur_complet.rose`) compare les listes par **contenu** (via `val_cmp`) au lieu de comparer par **identifiant**. Deux listes vides avec des identifiants différents sont considérées comme des alias et la mutation est propagée à toutes.

## Correction implémentée

### 1. Nouvelle fonction `lst_id()` (ligne 6263)

Extrait l'identifiant unique d'une liste (entre `#` et `|` dans le format `l:<n>#<id>|...`).

```rose
fn lst_id($l: chaine) -> chaine {
  $p = vpay($l)
  $n = longueur($p)
  $i = 0
  # Sauter les chiffres du compte
  tant_que ($i < $n et ordre($p[$i]) >= 48 et ordre($p[$i]) <= 57) { $i = $i + 1 }
  # Si on est sur #, extraire jusqu'à |
  si ($i < $n et ordre($p[$i]) == 35) {
    $i = $i + 1
    $debut = $i
    tant_que ($i < $n et ordre($p[$i]) != 124) { $i = $i + 1 }
    retour sous_chaine($p, $debut, $i)
  }
  retour ""
}
```

### 2. Modification du code de propagation (lignes 9656-9670)

**Avant** : Propageait la mutation à toutes les listes avec le même **contenu**.

```rose
si ($mut) {
  $m = write_var($m, $base, $fi, $mvar, $vv)
  si (vtag($old) == "l") {
    $z = 1
    tant_que ($z < mem_sp($m)) {
      si ($m[$z] == $old) { $m = mem_set($m, $z, $vv) }
      $z = $z + 1
    }
  }
}
```

**Après** : Propage la mutation uniquement aux listes avec le même **identifiant**.

```rose
si ($mut) {
  $m = write_var($m, $base, $fi, $mvar, $vv)
  si (vtag($old) == "l") {
    # Propager la mutation aux ALIAS (même identifiant de liste),
    # PAS aux listes qui ont le même contenu mais un id différent.
    $old_id = lst_id($old)
    $z = 1
    tant_que ($z < mem_sp($m)) {
      si (vtag($m[$z]) == "l" et $old_id != "" et lst_id($m[$z]) == $old_id) {
        $m = mem_set($m, $z, $vv)
      }
      $z = $z + 1
    }
  }
}
```

## Impact

###positif

- **Listes locales indépendantes** : `$a = [""]` et `$b = [""]` créent deux listes indépendantes avec des identifiants différents.
- **Alias préservés** : `$b = $a` crée toujours un alias (même identifiant), donc la mutation est propagée correctement.
- **Listes globales de tracing/cache** : Les listes globales (`$mc_trace_buf`, `$mc_io_reads`, etc.) gardent leur sémantique partagée car elles ont un identifiant unique et sont mutées directement.

### Risques

1. **Rétrocompatibilité** : Le code qui dépendait de la propagation par contenu pourrait casser. Mais ce comportement était bugué (listes indépendantes qui se corrompent mutuellement).

2. **Performance** : `lst_id()` est appelé à chaque propagation. Le coût est linéaire en la longueur de l'identifiant (quelques caractères), donc négligeable.

3. **Listes sans identifiant** : Les listes créées avant l'introduction des identifiants (ou par d'autres chemins) n'ont pas d'id. Le code vérifie `$old_id != ""` pour ne pas propager dans ce cas.

## Tests requis

### Test 1 : Listes indépendantes (doit passer après correction)

```rose
fn teste() {
  $a = [""]
  $b = [""]
  >> "init: a.len=" + chaine(longueur($a)) + " b.len=" + chaine(longueur($b))
  joindre($a, "x")
  >> "apres: a.len=" + chaine(longueur($a)) + " b.len=" + chaine(longueur($b))
}
teste()
```

**Attendu** :
```
init: a.len=1 b.len=1
apres: a.len=2 b.len=1
```

### Test 2 : Alias préservés (doit continuer à passer)

```rose
fn teste() {
  $a = [""]
  $b = $a
  >> "a avant: " + chaine(longueur($a))
  >> "b avant: " + chaine(longueur($b))
  joindre($a, "x")
  >> "a apres: " + chaine(longueur($a))
  >> "b apres: " + chaine(longueur($b))
}
teste()
```

**Attendu** :
```
a avant: 1
b avant: 1
a apres: 2
b apres: 2
```

### Test 3 : tests_syntaxe.rose (doit s'exécuter complet)

Le fichier `thorn/tests_syntaxe.rose` doit s'exécuter sans blocage (P1-P8).

### Test 4 : tests_noyau.rose (doit continuer à passer)

Le fichier `thorn/tests_noyau.rose` doit continuer à passer (REUSSIS=165, ECHOUES=0).

## Prochaines étapes

1. **Rebuilder le moteur** avec la correction (build lourd, à faire hors de cette session).
2. **Tester les 4 tests** ci-dessus avec le moteur rebuildé.
3. **Vérifier `verif`** sur le moteur modifié.
4. **Committer** si tous les tests passent.

## Alternative sans rebuild

Si le rebuild est trop coûteux, une alternative est de **contourner le bug dans Thorn** en utilisant des chaînes au lieu de listes pour les environnements d'alpha-équivalence (déjà fait dans le commit 7bba34c).

Mais la correction moteur est la **seule solution durable** pour que `tests_syntaxe.rose` puisse s'exécuter complet.
