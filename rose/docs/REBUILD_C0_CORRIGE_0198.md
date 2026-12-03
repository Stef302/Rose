# Reconstruit C0 depuis la source corrigée (03/12/2026) — artifact vérifié, non publié

> **Constat daté**, re-mesurable. Ce document ne remplace PAS le binaire
> publié dans `v0.1.98`. Le source versionné
> `compilateur/moteur_complet.rose` n'est **pas** modifié : le patch est
> `rose/docs/moteur-complet-join-0198.patch`, appliqué hors dépôt.

## 1. Commande exacte et intrants

```bash
C0=/home/clausake/.local/share/opencode/rose-release-0198-build/C0-0198-rir-to-elf.elf
SRC=/tmp/opencode/rose-0198-fix/moteur_complet.rose
systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0 -p CPUQuota=100% -- \
  /usr/bin/timeout 3600 "$C0" "$SRC" > moteur-fix.elf 2> compile.log
```

| Élément | Valeur |
|---|---|
| Source corrigée | sha256 `e3501df2…` (2 correctifs : `div`, jointure avec séparateur) |
| Source publiée | sha256 `2f847a59…` |
| Compilateur C0 | `C0-0198-rir-to-elf.elf`, sha256 `b4ff6199…` (relevé précédent) |
| ELF obtenu | `moteur-0198-c0-corrige.elf`, **3 764 900 octets**, sha256 **`253a16d5…d97`** |
| ELF publié | `moteur.elf`, 3 763 500 octets, sha256 `080893f4…` |
| Durée | ≈ 31 min (sortie nulle jusqu'à la fin, puis ELF complet en une écriture) |
| RC / stderr | 0 / `compile.log` vide |

C'est la **première compilation C0 réussie** d'une source corrigée du moteur
complet. Les cinq tentatives précédentes (1 G/50 %, 1 G/75 %, 2 G/50 %,
2 G/100 %, 4 G/100 %) avaient toutes rendu `rc=124`, 0 octet, ≈ 1 263 s CPU.
La réussite est donc liée au patch, pas seulement à la limite mémoire.

## 2. Vérifications fonctionnelles (toutes exécutées)

| Contrôle | Résultat |
|---|---|
| `file` | ELF 64-bit LSB executable, ARM aarch64, statically linked |
| `--version` | `Rose 0.1.98 — langage de programmation en français…`, rc=0 |
| Exécution `deux.rose` | `6`, rc=0 |
| RIR octet pour octet (`md5`) sur 8 sources (`deux`, `jt`, `arithmetique`, `factorielle`, `fibonacci`, `flottants`, `math`, `premiers`) | **8/8 identiques** au moteur publié |
| Batterie `tests_selfhost/*.rose` | **142/142** : même rc **et** mêmes octets stdout, 0 divergence de sortie, 0 divergence de rc |

## 3. Mesure de performance A/B (3 séries, même charge protégée du cache)

Charge : `$seed = temps()` puis 400 000 itérations de
`$c = $c + ($i % 3)`, sous `MemoryMax=2G CPUQuota=100%`.

| Moteur | Séries (s) | Médiane | Sortie |
|---|---:|---:|---|
| publié `080893f4…` | 1,295 / 1,265 / 1,271 | **1,271 s** | `399999` |
| corrigé `253a16d5…` | 1,240 / 1,254 / 1,218 | **1,240 s** | `399999` |

Écart ≈ 2,4 %, dans le bruit de mesure (±5 % documenté dans
`PERF_C_NATIVE_0198.md`). **Le correctif n'apporte aucun gain de vitesse
mesurable** : il corrige la justesse du format RIR, pas la représentation
sérialisée des listes (`GOULOT_LISTE_SERIALISEE_0198.md`).

## 4. Décision de publication

**Non publié.** Raisons :

1. le ELF publié est celui dont les 9 assets, le site et les hachages ont été
   vérifiés le 01/12 ; le remplacer imposerait de refaire toute la chaîne ;
2. le patch n'est pas dans le source versionné : publier un binaire qui ne
   correspond pas au dépôt casserait la reproductibilité ;
3. aucun gain de performance n'est mesuré.

L'ELF est conservé sous
`/home/clausake/.local/share/opencode/rose-release-0198-build/moteur-0198-c0-corrige.elf`
pour re-jeu et revue. Pour le publier, il faut d'abord appliquer le patch au
source, re-mesurer A/B sur ≥5 séries entrelacées, refaire la preuve de parité
et republier l'ensemble des assets.
