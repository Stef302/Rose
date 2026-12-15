# Bug d'émission shardée — Rose 0.1.98

**Constat daté : 15/12/2026.** Build shardé VITESSE+EXACT (K=4, par=2) sur
`compilateur/moteur_complet.rose` (md5 `2b51ec0b…`, 1 140 942 o, 1337 fonctions).

## Cause racine identifiée (15/12, après investigation)

**Le bug est spécifique à la voie courte 18 chiffres de VITESSE.** L'ELF assemblé
(plante) vs l'ELF de référence (fonctionne) :

| Programme | ELF assemblé (VITESSE) | ELF référence (sans VITESSE) |
|---|---|---|
| `2 + 3` | ✓ `5` | ✓ `5` |
| `123456789 + 987654321` (9 chiffres) | ✓ `1111111110` | ✓ `1111111110` |
| `1234567890 + 9876543210` (10 chiffres) | ✓ `11111111100` | ✓ `11111111100` |
| `12345678901234567 + 87654321098765432` (17 chiffres) | ✓ `99999999999999999` | ✓ `99999999999999999` |
| `123456789012345678 + 876543210987654321` (18 chiffres) | ❌ **dumped core** | ✓ `999999999999999999` |

**La voie courte 18 chiffres** (introduite par le cherry-pick VITESSE `19327f5`)
utilise `entier($a) + entier($b)` pour les operandes de 1..18 chiffres. L'émission
de cette voie par `aot-rir` depuis le RIR assemblé produit du code cassé
(dumped core à l'exécution).

**Le RIR assemblé est valide** (`verif` rc=0), donc le problème n'est pas dans
le front-end shardé ni dans le réassemblage. Le problème est dans l'**émission**
(`aot-rir`) de la voie courte 18 chiffres.

## Ce qui a marché

1. **Front-end shardé** : 4 shards compilés en RIR en 1076 s (~18 min).
   - Shard 0 : ok
   - Shard 1 : ok
   - Shard 2 : ok
   - Shard 3 : ok

2. **Assemblage** : RIR réassemblé de 1604 fonctions, 1 972 161 octets
   (`/tmp/opencode/integ_build/travail/assemble.rir`, 40 424 lignes).

3. **`verif` du RIR assemblé** : **rc=0** (valide sémantiquement).

4. **Émission `aot-rir`** : ELF produit de 4 748 141 octets
   (`/tmp/opencode/integ_build/moteur_integ.elf`), rc=0.

## Ce qui ne marche pas

**L'ELF shardé plante à l'exécution** (dumped core, segfault) sur une addition
de **18 chiffres** (la voie courte de VITESSE), mais fonctionne sur les
additions de 1 à 17 chiffres.

```rose
>> "18 chiffres: " + chaine(123456789012345678 + 876543210987654321)
```

- **ELF shardé** (`moteur_integ.elf`) : `timeout: the monitored command dumped core`.
- **ELF de référence** (`/tmp/rose-aarch64-test`, sans VITESSE) : fonctionne,
  rend `18 chiffres: 999999999999999999`.

Les sous-commandes `version` et `rir` de l'ELF shardé fonctionnent (rc=0), et
les additions de 1 à 17 chiffres fonctionnent. Seul l'arithmétique de **18
chiffres** (voie courte VITESSE) plante.

## Analyse

Le RIR assemblé est **valide** (`verif` rc=0), donc le problème n'est pas dans
le front-end shardé ni dans le réassemblage. Le problème est dans l'**émission**
(`aot-rir` depuis un RIR assemblé de shards), **spécifiquement sur la voie
courte 18 chiffres de VITESSE**.

Hypothèses :
1. **Bug dans `aot-rir`** quand il émet la voie courte 18 chiffres (`entier($a) +
   entier($b)` pour 1..18 chiffres) depuis un RIR assemblé.
2. **Incompatibilité** entre la voie courte 18 chiffres et la version de
   `aot-rir` (`fix25.elf`, md5 `3a8ecc40…`).
3. **Problème de réassemblage subtil** sur les fonctions `badd`/`bcmp` (mais
   `verif` passe, donc peu probable).

## Ce qui reste à faire

1. **Comparer l'émission de `badd`/`bcmp`** dans le RIR assemblé vs le RIR
   monolithique (mais le `rir` monolithique du composite timeout, donc cette
   comparaison n'est pas faisable directement).
2. **Tester `aot-rir`** sur un RIR isolé de `badd`/`bcmp` (pour isoler si le bug
   est spécifique à ces fonctions).
3. **Vérifier la voie courte 18 chiffres** dans le RIR assemblé : les étiquettes
   et les sauts sont-ils cohérents ?
4. **Essayer un autre C0** pour l'émission (mais `fix25.elf` est le seul C0
   valide identifié).

## Statut

**BLOQUANT pour l'intégration VITESSE+EXACT via shards.** Le build shardé
produit un RIR valide mais un ELF cassé sur l'arithmétique de 18 chiffres (voie
courte VITESSE). L'intégration ne peut pas être livrée tant que l'émission
shardée ne produit pas un ELF fonctionnel.

**Alternative** : attendre que le bug d'émission soit corrigé, ou trouver une
autre voie d'intégration (mais la voie `rir` direct du composite est non viable
— timeout reproductible à 1200 s).

**Workaround possible** : revenir à la voie courte 9 chiffres (avant VITESSE)
pour l'émission shardée, en attendant que le bug soit corrigé. Mais cela
perdrait le gain de vitesse ×4,38 de VITESSE.

