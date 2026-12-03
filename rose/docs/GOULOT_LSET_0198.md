# `lset` : goulot d'étranglement mesuré (03/12/2026)

> Constat daté, re-mesurable. Binaire `rose/target/release/moteur.elf`
> (Rose 0.1.98, sha256 `080893f4…`). Chaque tirage est lancé sous
> `systemd-run --user --scope -p MemoryMax=2G -p MemorySwapMax=0 -p CPUQuota=100%`,
> sauf indication contraire. Ce document n'extrapole aucun chiffre : les runs
> tués (`rc=137`/`143`) sont signalés comme tels.

## 1. Ce que fait `lset`

`compilateur/moteur_complet.rose:4878` :

```rose
fn lset($l: liste<chaine>, $i: entier, $v: chaine) -> liste<chaine> {
  $r = [""]
  $k = 1
  tant_que ($k < longueur($l)) {
    si ($k == $i) { joindre($r, $v) } sinon { joindre($r, $l[$k]) }
    $k = $k + 1
  }
  retour $r
}
```

Une affectation **recopie la liste entière**. `write_slot` (5830),
`write_var` (5820) et `exec_fn` (7486 : `$m = write_slot(…)`) passent par
cette fonction : chaque écriture de slot du moteur recopie toute la mémoire.

## 2. Mesure : 10 affectations sur une mémoire de N slots

Programme : construction d'une liste de N éléments `"0123456789"`, puis
`$i = 0; tant_que ($i < 10) { $m = lset($m, N/2, "x"); $i = $i+1 }`,
chronométré avec `ms()` (les variables `$t0`/`$t1` sont réservées par le
moteur ; utiliser `$deb`/`$fin`).

| N slots | durée des 10 affectations | RSS max | issue |
|---:|---:|---:|---|
| 200 | 2,14 s (mur, liste incluse) | 123 536 Ko | OK |
| 500 | 32,37 s (mur, liste incluse) | 540 496 Ko | OK |
| 1 000 | 256,43 s (mur, liste incluse) | 1 869 616 Ko | OK |
| 2 000 | — | — | `rc=143` (délai 900 s atteint) |
| 20 000 | — | — | `rc=137` (`MemoryMax=4G`, tué) |

Le facteur est ≈15× quand N double de 500 à 1 000 : le coût par affectation
est au moins quadratique en nombre de slots, avant même le coût de
comparaison `si ($k == $i)` et celui de `joindre($r, …)`.

## 3. Variante sans `si` (élimine la comparaison par élément)

```rose
fn lset3($l: liste<chaine>, $i: entier, $v: chaine) -> liste<chaine> {
  $n = longueur($l)
  $a = [""]
  $k = 1
  tant_que ($k < $i) { joindre($a, $l[$k]); $k = $k + 1 }
  joindre($a, $v)
  $k = $i + 1
  tant_que ($k < $n) { joindre($a, $l[$k]); $k = $k + 1 }
  retour $a
}
```

Vérifié correct sur `["", "a", "b", "c"]` : `lset3($m, 2, "z")[2]` = `z`,
`longueur` = 4, `$m[2]` reste `b` (pas de mutation de l'original).

Mesure comparée, 5 affectations sur 200 slots : les deux rendent `0/1 ms`
(résolution `ms()`), durée totale 2,12 s, RSS 121 712 Ko. À 500 slots,
20 affectations `lset3` : 63,5 s CPU, 938 032 Ko RSS, sortie `longueur($m)`
= 502 — la liste grandit d'un élément à chaque appel (sentinel `[""]` +
longueur N), ce qui confirme que le coût dominant reste la **copie**, pas le
`si`. **Conclusion : supprimer le `si` ne règle pas le goulot.**

## 4. Ce que cela implique

Toute optimisation de `exec_fn` qui garde `$m` comme `liste<chaine>` et
`write_slot` tel quel reste au mieux O(slots) par affectation. Pour atteindre
un coût constant il faut changer la **représentation de la mémoire**
(table indexée par numéro de slot, ou registres 64 bits pour les fonctions
entièrement entières), comme proposé dans `PERF_C_NATIVE_0198.md` §4. Ce
document mesure le problème, il ne prétend pas l'avoir résolu.

