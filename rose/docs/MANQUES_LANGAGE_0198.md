# Manques du langage Rose (référence 0.1.97 → 0.1.98)

**Constat daté : 05/12/2026.** Mesuré sur le binaire de référence
`/home/clausake/Stefan/ROSE/rose/target/release/rose` (`ROSE_SANS_JIT=1`).
Ce document liste ce qui bloque l'écriture d'un vrai programme générique
(ex. un convertisseur de bases), ce qui est désormais couvert **par des
jardins Rose purs**, et ce qui reste **côté moteur** (non implémenté ici).

## 1. Ce qui manque, et son statut

| Manque (référence 0.1.97) | Reproductible ? | Statut 0.1.98 |
|---|---|---|
| `<<` n'accepte que entier/flottant (pas de saisie de chaîne) | Oui : `<< $s` → *conversion chaine → entier impossible* | **Toujours ouvert côté moteur.** Contournement jardin : `argument(i)` (CLI) ou `lire_texte("fichier")`. |
| Pas de liste vide typée `[]` | Oui : `$l = []` → *Liste vide : le type d'élément est introuvable* | **Toujours ouvert.** Contournement : `$l = [0 : entier]` (le `0` donne le type, n'est pas un élément). |
| Pas de `majuscule` / `minuscule` / `supprimer_espaces` natifs | — | **Comblé en jardin** : `jardins/casse.rose` (`majuscule`, `minuscule`, `supprimer_espaces`, `capitaliser`, `remplacer`, `commence_par`, `finit_par`). 26 vérifs, 0 échec. |
| Pas d'exceptions / try-catch | — | **Toujours ouvert.** Contrat jardin : rend une valeur de repli ou un message `"erreur: …"` (voir `conversion.rose`), jamais d'exception. |
| Bases > 36 / nombres à virgule non natifs | — | **Comblé en jardin** : `jardins/base.rose` (`vers_base`, `depuis_base`, `fraction_en_base`, `nombre_en_base`) et `jardins/conversion.rose` (convertisseur générique source→cible). 22 + 10 vérifs, 0 échec. |

## 2. Contournements documentés (prêts à l'emploi)

- **Entrée clavier de chaîne** : passer par `argument(i)` (arguments de la
  ligne de commande) ou `lire_texte("chemin")`. `conversion.rose` fournit
  `lire_nombre_argument(position, defaut)`.
- **Liste vide typée** : `$l = [0 : entier]`, `$s = ["" : chaine]`.
- **Casse / espaces** : `importer "jardins/casse.rose"`.
- **Base quelconque (2..36) + fraction** : `importer "jardins/base.rose"`.
- **Erreurs sans exceptions** : convention `"erreur: …"` en retour, testée.

## 3. Ce qui reste à faire côté moteur (non fait ici)

Ces trois points exigent de toucher le vérificateur de types et le runtime
du moteur (`compilateur/moteur_complet.rose`) et imposent une recompilation
C0 complète (~36 min) + revalidation de parité. Ils sont **identifiés mais
non implémentés** dans cette session pour ne pas risquer la parité :

1. **`saisir_chaine()` / `<<` sur une chaîne** : ajouter une primitive de
   saisie texte (lire une ligne stdin en chaîne). Impact : table STDLIB
   (`front.rs`), runtime (`interp.rs`), et la table de types du moteur.
2. **Littéral `[]` typé par inférence** : quand le type d'élément peut être
   inféré du contexte (paramètre typé, affectation ultérieure), accepter
   `[]` au lieu d'exiger `[0 : entier]`. Impact : `lsrc_check_expr` cas
   `lstvide`.
3. **Exceptions rattrapables** (`essayer` / `rattraper`) : nouvel opcode RIR
   + gestion de pile. Impact : émetteurs ELF/PE/WASM + runtime.

Aucune de ces trois modifications n'est revendiquée faite : elles restent
des chantiers moteur à mener avec revalidation complète.

## 4. Le convertisseur générique (preuve de faisabilité)

`jardins/conversion.rose` démontre qu'un convertisseur source→cible est
possible **malgré** les manques ci-dessus, en composant uniquement des
briques élémentaires (`longueur`, `ordre`, `caractere`, `sous_chaine`,
arithmétique entière exacte BigInt). 10 vérifications passent :

```
255 (base 10) -> 255 (base 10) -> FF (base 16)
FF (base 16) -> 255 (base 10) -> 255 (base 10)
ZZ (base 36) -> 1295 (base 10) -> 1295 (base 10)
```

La conversion fonctionne au-delà de 2^64 (BigInt exact), là où un
convertisseur C tronque — c'est l'avantage du calcul exact de Rose.
