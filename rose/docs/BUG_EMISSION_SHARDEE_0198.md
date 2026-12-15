# Bug d'émission shardée — Rose 0.1.98

**Constat daté : 15/12/2026.** Build shardé VITESSE+EXACT (K=4, par=2) sur
`compilateur/moteur_complet.rose` (md5 `2b51ec0b…`, 1 140 942 o, 1337 fonctions).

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

**L'ELF shardé plante à l'exécution** (dumped core, segfault) sur un programme
simple :

```rose
>> "test badd: " + chaine(123456789012345678 + 876543210987654321)
>> "test bmul: " + chaine(999999999999999999 * 999999999999999999)
```

- **ELF shardé** (`moteur_integ.elf`) : `timeout: the monitored command dumped core`.
- **ELF de référence** (`/tmp/rose-aarch64-test`, release fix6) : fonctionne
  correctement, rend :
  - `test badd: 999999999999999999`
  - `test bmul: 999999999999999998000000000000000001`

Les sous-commandes `version` et `rir` de l'ELF shardé fonctionnent (rc=0), mais
l'**exécution de programmes** plante.

## Analyse

Le RIR assemblé est **valide** (`verif` rc=0), donc le problème n'est pas dans
le front-end shardé ni dans le réassemblage. Le problème est dans l'**émission**
(`aot-rir` depuis un RIR assemblé de shards).

Hypothèses :
1. **Bug dans `aot-rir`** quand il émet depuis un RIR assemblé de shards (au
   lieu d'un RIR monolithique).
2. **Incompatibilité** entre le RIR assemblé et la version de `aot-rir`
   (`fix25.elf`, md5 `3a8ecc40…`).
3. **Problème de réassemblage subtil** : le RIR assemblé n'est pas
   **strictement** identique au monolithique (même si `verif` passe, l'ordre
   des fonctions ou des étiquettes peut différer).

## Ce qui reste à faire

1. **Comparer le RIR assemblé** avec un RIR monolithique (mais le `rir`
   monolithique du composite timeout à 1200 s, donc cette comparaison n'est pas
   faisable directement).
2. **Tester `aot-rir`** sur un RIR monolithique d'un programme plus petit (pour
   isoler si le bug est spécifique aux grands RIR assemblés).
3. **Vérifier les étiquettes** dans le RIR assemblé : les étiquettes fixes
   (`$g5_bigmull=990021`, `$g5_chbigl=990023`) sont-elles présentes et
   cohérentes ?
4. **Essayer un autre C0** pour l'émission (mais `fix25.elf` est le seul C0
   valide identifié).

## Statut

**BLOQUANT pour l'intégration VITESSE+EXACT via shards.** Le build shardé
produit un RIR valide mais un ELF cassé. L'intégration ne peut pas être livrée
tant que l'émission shardée ne produit pas un ELF fonctionnel.

**Alternative** : attendre que le bug d'émission soit corrigé, ou trouver une
autre voie d'intégration (mais la voie `rir` direct du composite est non viable
— timeout reproductible à 1200 s).
