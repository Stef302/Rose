# `comp-nu` — vraie compilation machine, binaire NU

## Pourquoi cette commande existe

`rose comp` **n'est pas un compilateur machine**. Il fabrique un *exécutable
autonome* : le moteur Rose au complet plus le texte source sont recollés dans
un seul fichier (≈ 5 Mo), avec une queue `ROSEB1`. Le programme est toujours
**interprété** au lancement. Sa documentation le dit explicitement :

> Ce n'est PAS un binaire natif optimisé (voir « rose aot »).

L'utilisateur a reproché cette ambiguïté : le mot « comp » laissait croire à
une compilation AOT. La correction n'est **pas** de changer `comp` (ce qui
casserait 23 commandes et la parité), mais d'ajouter une commande distincte,
sans équivoque : **`comp-nu`**.

| Commande | Ce qu'elle produit | Runtime embarqué ? | Format de sortie |
|---|---|---|---|
| `rose comp ` | exécutable autonome (moteur + source) | **oui** | ELF/PE complet |
| `rose comp-nu` | **code machine nu**, compilé à l'avance | **non** | octets machine bruts |
| `rose aot` | exécutable natif aarch64 (émetteur ELF intégré) | non | ELF aarch64 |

`comp` reste inchangé, avec sa doc honnête. `comp-nu` est nouveau.

## Usage

```
rose comp-nu SOURCE.rose [-o sortie.bin]
rose comp-nu SOURCE.rose [--sortie sortie.bin]
```

Sans `-o`, la sortie est le nom du source sans extension, suffixé `.nu`.

La commande vit dans le point d'entrée auto-hébergé
`compilateur/moteur_complet.rose`. Deux façons de l'invoquer :

```bash
# par le lanceur auto-hébergé construit par build-sans-cargo.sh :
rose comp-nu /tmp/ex.rose -o /tmp/ex.bin

# directement par le moteur Rose (source du dispatch) :
rose compilateur/moteur_complet.rose comp-nu /tmp/ex.rose -o /tmp/ex.bin
```

`rose help comp-nu` affiche la même explication que `cli_aide_comp_nu()`.

## Ce que fait réellement la compilation

1. **Lecture et vérification** du source par `lsrc_lire_programme` (le même
   front-end que `rose verif` / `rose rir`).
2. **Abaissement** : le RIR est traduit en opérations abstraites `bu_*`
   (`bu_sequence`, `bu_operation`). L'abaisseur externe écrit par l'agent
   v13lower n'étant pas encore intégré ici, un **abaisseur local** est inclus
   dans `moteur_complet.rose` pour le sous-ensemble décrit plus bas. Le
   contrat est identique : RIR → suite d'opérations machine.
3. **Encodage** par le backend universel `bu_traduire` avec le profil
   `bu_cible("x86_64_nu")` (famille 6). Aucun nom d'architecture n'est écrit
   dans la logique de traduction : largeur d'opérande, REX.W et vecteur
   d'appel système sont des *données* du profil.
4. **Édition de liens** par `ln_config` / `ln_ajouter_section` / `ln_ecrire` :
   les octets machine sont déposés dans une seule section `texte`, alignée,
   **sans en-tête, sans table de symboles, sans relocation**.
5. **Écriture** du fichier `-o`. Aucun octet de moteur, aucun `ROSEB1`.

Le fichier produit est donc du code x86-64 brut : il commence par
`48 b8 …` (`movabs rax, imm64`) et **jamais** par `7f 45 4c 46` (ELF) ni
`4d 5a` (PE).

## Formes supportées aujourd'hui

L'abaisseur local couvre le sous-ensemble « expression constante » :

| Source Rose | RIR après repli | Code machine émis |
|---|---|---|
| `42` | `expr (n 42)` | `movabs rax,42 ; mov rdi,rax ; sys_exit` |
| `afficher(42)` | `expr (app afficher (n 42))` | idem |
| `afficher(2 + 3)` | `expr (app afficher (n 5))` (front-end replie) | `movabs rax,5 ; …` |
| `afficher(0 - 7)` | `expr (app afficher (n -7))` | `movabs rax,-7 ; …` |

La valeur du programme devient son **code de retour** : l'entier Rose `N` est
chargé dans `rax`, copié dans `rdi`, puis `sys_exit(60)` est appelé. C'est du
code machine réel, dérivé de la valeur effective du source — pas un gabarit
constant. Deux sources différents donnent deux binaires différents.

## Limites explicites

Tout ce qui n'est pas repliable en une constante est **refusé**, avec un
message et **sans créer de fichier** :

- fonctions et appels définis par l'utilisateur (`fn carre …`) ;
- boucles, slots, opérations binaires non repliées (`bin +`, `bin *`, …) ;
- flottants, rationnels, chaînes, irrationnels, complexes ;
- lecture de fichiers, hasard, E/S structurées.

Le contrôle est fait par `cn_soutenable()` avant toute écriture. Le contrat
est le même que `mc_aot_soutenable()` pour `aot` : sur un programme hors
sous-ensemble, Rose refuse explicitement plutôt que d'écrire un binaire faux.

Le binaire NU n'a pas d'en-tête : il est destiné à un chargeur qui connaît
l'adresse de chargement (`ln_charge`, ici `0x400000`) et le point d'entrée
(`ln_entree`). Il n'est **pas** exécutable directement par un noyau hôte au
format ELF/PE — ce n'est pas son but. Pour un exécutable natif prêt à lancer,
utiliser `rose aot`.

## Fichiers concernés

- `compilateur/moteur_complet.rose`
  - `cli_aide_comp` inchangé (doc honnête : « pas un binaire natif ») ;
  - `cli_aide_comp_nu` nouveau, branché dans `cli_aide_pour` ;
  - modules `backend_universel.rose` et `link_nu.rose` concaténés (l'unique
    définition de `octet_brut` reste celle du moteur) ;
  - module `comp_nu.rose` : `cn_entier_rir`, `cn_soutenable`, `cn_abaisser` ;
  - dispatch `$mc_cmd == "comp-nu"` ajouté **après** les blocs `comp`
    existants, donc sans modifier les 23 commandes en place.
- `rose/docs/COMP_NU.md` — ce document.

## Preuve attendue

```
rose verif compilateur/moteur_complet.rose          -> vérifié
C0(moteur_complet.rose)                             -> ELF64 aarch64
md5(rose rir compilateur/emetteur.rose)             -> b3ed9262dd54776a6dbd07bc12368d0e
parité self-host                                    -> 141/141, 0 divergent
rose comp-nu /tmp/ex.rose -o /tmp/ex.bin            -> 26 octets, premier octet 0x48
```

Le magic du binaire NU (`od -An -tx1 -N4 ex.bin`) ne doit être ni
`7f 45 4c 46` (ELF) ni `4d 5a` (PE).
