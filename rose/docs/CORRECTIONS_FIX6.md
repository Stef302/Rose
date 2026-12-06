# Corrections de la version 0.1.98-fix6

**Constat daté : 06/12/2026** — machine ASUS GX10 (ARM64), moteur auto-hébergé
`moteur_complet.rose` compilé par C0 (`C0-0198-rir-to-elf.elf`).

Ce document regroupe les trois défauts corrigés dans fix6, chacun avec sa
mesure d'avant / après et sa preuve d'exécution réelle.

---

## CORR6 — collision nom global / paramètre de fonction (segfault)

### Symptôme mesuré

Un programme qui déclare une variable au niveau principal ET un paramètre de
fonction portant le MÊME nom provoque un **segfault** (signal 11) sur le
moteur auto-hébergé (fix5 et fix8) alors que l'oracle 0.1.93 rend le bon
résultat.

```rose
$n = 5
fn fib($n: entier) -> entier {
  si ($n < 2) { retour $n }
  retour fib($n - 1) + fib($n - 2)
}
>> fib(15)
```

| Moteur | Résultat |
|---|---|
| Oracle Rust 0.1.93 | `610` |
| Self-host fix5 (`opt2.elf`) | **segfault (139)** |
| Self-host fix8 (`opt.elf`) | **segfault (139)** |

### Cause

Deux chemins de résolution coexistaient :

1. `read_slot`/`write_slot` (accès par INDEX, `slot 0`) utilisaient
   `$slot_gidx` — corrigé par `a27c30d` (seuls les slots de `$principal`
   sont globaux).
2. `read_var`/`write_var` (accès par NOM, `(v n)` dans le RIR) appelaient
   `glob_idx($name)` **sans tenir compte de la fonction courante**. La
   fonction `fib` lisait donc `(v n)` comme le slot GLOBAL `n` (=5) au lieu
   de son paramètre local, et `fib` récursait sur une valeur erronée →
   dépassement de pile.

La ligne `globaux` du RIR n'apparaît QUE dans `$principal` : un nom ne peut
être global que dans `$principal`.

### Correctif

`read_var`/`write_var` (dans `interpreteur_rir.rose` et le moteur assemblé)
ne consultent `glob_idx` que si la fonction courante est `$principal` :

```rose
si ($fi == $mc_fi_principal) {
  $g = glob_idx($name)
  si ($g > 0) { retour $m[$g] }
}
```

`$mc_fi_principal` est posé juste après `parse_rir`, et initialisé à -1 au
démarrage pour qu'aucune lecture précoce ne lève d'erreur.

### Preuve après correctif

Voir `tests_selfhost/t_portee_collision.rose` : le moteur fix6 rend
`fib=610 / carre=25 / somme=3`, identique à l'oracle.

---

## CORR11 — `comp` tronquait la source accentuée (longueur en points de code)

### Symptôme mesuré

`rose comp PROG.rose` (exécutable autonome = moteur + source + queue) écrit
un préfixe de longueur dans la queue. Cette longueur était calculée avec
`longueur($mc_src_txt)`, qui compte les **points de code** Unicode, alors que
le moteur relit la source en **octets**.

| Source | Octets | Points de code |
|---|---:|---:|
| `>> "café — test"` | 20 | 17 |

Le moteur relisait donc une source tronquée de 3 octets → erreur
`Caractère inattendu '.'` (le `.` de `.rose` dans un commentaire devenait du
code).

Mesure :

| Commande | Oracle 0.1.93 | Self-host fix8 (avant CORR11) |
|---|---|---|
| `comp` de `>> "café — test"` puis exécution | `café — test` | **(aucune sortie)** |
| `comp` de `tests_selfhost/t_portee_collision.rose` | `fib=610 carre=25 somme=3` | `Caractère inattendu '.'` |

### Correctif

La queue encode désormais la taille en OCTETS via `lire_octets` :

```rose
$mc_nboct = longueur(lire_octets($mc_src))
$mc_queue = $mc_queue + octet_brut(partie_entiere($mc_nboct / (256 ^ $mc_qi)) % 256)
```

Appliqué aux 15 branches `comp` du point d'entrée (et à la copie durable
`compilateur/sources/point_entree_complet.txt`).

---

## Pilote durable — régénération ne doit plus réintroduire le bug

### Constat

`scripts/build_moteur_sans_rust.sh --source-only` lit le pilote depuis
`/tmp/opencode/point_entree_complet.txt`, qui est **volatile** (effacé au
redémarrage) et peut être périmé. Ce fichier contenait encore la boucle
NAÏVE de `$slot_gidx` (marquant global tout nom existant au niveau
principal) : une régénération réintroduisait le bug de collision.

### Correctif

1. Le pilote est copié en dur dans le dépôt :
   `compilateur/sources/point_entree_complet.txt`.
2. Le script préfère cette copie durable et ne retombe sur `/tmp` que si
   elle est absente.
3. La boucle `$slot_gidx` du pilote durable est la version corrigée (bornée
   aux slots de `$principal`), et `$mc_fi_principal` y est posé.

---

## Note — bit exécutable des ELF produits

Les ELF produits par C0 doivent être `chmod +x` avant d'être lancés via
`qemu-aarch64-static`. Sans le bit exécutable, qemu refuse le fichier
**silencieusement** (aucune sortie, code retour 1) — ce qui ressemble à tort
à un binaire cassé. Vérifier `ls -l` avant tout diagnostic.
