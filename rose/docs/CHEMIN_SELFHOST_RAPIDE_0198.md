# Self-host 0.1.98 : chemin rapide mesuré et limites (03/12/2026)

> Constat daté, re-mesurable. Ce document complète
> `REBUILD_C0_CORRIGE_0198.md` et `GOULOT_LISTE_SERIALISEE_0198.md`.

## 1. Ce qui a été essayé et mesuré

| Voie | Résultat | Durée |
|---|---|---|
| C0 sur source corrigée complète (26 588 lignes) | **ELF 3 764 900 o**, sha `253a16d5…`, 142/142 parité | **37 min 14 s** |
| C0 sur source compactée (22 387 lignes, commentaires enlevés) | **ELF byte-identique**, sha `253a16d5…` | **28 min 51 s** (−22 %) |
| `rose rir moteur_complet.rose` (front-end du moteur publié sur son propre source) | **aucune sortie**, `rc=124` | > 600 s |
| `rose aot moteur_complet.rose` | refus attendu par `mc_aot_soutenable` (RIR contient `lire_texte`) | > 180 s |
| Commande `aot-rir` ajoutée hors dépôt (RIR précalculé → ELF, sans front-end ni C0) | **`rose aot-rir : emission impossible`**, aucun fichier | **704 s** |
| C0 alimenté directement avec `moteur_complet-host.rir` | aucun octet, `rc=124` | > 900 s |
| `aot-rir` avec diagnostic (commande ajoutée hors dépôt) | `op non couverte : bloc (1 instrs)` | 704 s |
| `aot-rir` sur RIR où la ligne `bloc` est remplacée par `expr (n 0)` (numérotation préservée) | ELF 3 763 305 o émis, **mais `SIGILL` dès `0x4000ac`** | 692 s, RSS 2 883 140 Ko |
| RIR **frais** régénéré par `moteur-fix.elf rir` (1 580 357 o, **0 ligne `bloc`**) → `aot-rir` | ELF 3 764 901 o émis, **même `SIGILL` à `0x4000ac`** | 675 s, RSS 2 879 940 Ko |
| C0 sur source compactée avec `MemoryMax=2G` | **exit 9** (`ExecMainStatus=9`), 0 octet | — |
| idem avec `MemoryMax=3G` | **exit 9**, 0 octet | — |
| idem avec `MemoryMax=4G` | **ELF 3 764 900 o**, sha `253a16d5…` | 28 min 51 s |

Le gain de la source compactée est réel et reproductible par
`scripts/compact-source-0198.sh` : il ne change **aucun octet** de l'ELF produit.
Il ne règle pas le problème de fond : ~29 min restent nécessaires.

**Diagnostic de l'émetteur (03/12, mesuré)** : le seul refus explicite de
`ea_rir_vers_elf` sur le RIR précalculé est `bloc (1 instrs)`. Ce marqueur
n'a aucun handler dans `exec_fn` (vérifié lignes 7375-8100) ; un correctif
no-op a été préparé hors dépôt. Mais substituer la ligne par un `expr` inoffensif
en gardant la numérotation des sauts permet bien d'émettre un ELF (692 s,
2,9 Go) **qui plante en `SIGILL` à l'adresse 0x4000ac** — donc l'émetteur a
aussi un défaut de génération sur un RIR de cette taille, indépendamment du
marqueur `bloc`. La régénération fraîche a tranché : le RIR actuel ne contient
**aucune** ligne `bloc`, et l'ELF émis plante **au même endroit**. En détail :
`SIGILL` à `0x4000ac`, soit **4 octets avant** l'entrée officielle `0x4000b0`
(les 16 premiers octets sont des `udf` de remplissage) — signature d'un saut
décalé d'une instruction dans `g5_patch` (l. 18090 : `$off = $t - $i`) quand
le code dépasse une certaine taille. Les petits programmes émis par `aot`
fonctionnent ; le moteur complet, non.

Aucun ELF issu de cette voie n'est utilisable à ce stade. Le seuil de mémoire
de la compilation C0 est par ailleurs mesuré : **2 Gio et 3 Gio échouent**
(exit 9, 0 octet), **4 Gio réussissent** (28 min 51 s, ELF byte-identique).
Le self-host actuel ne peut donc pas encore être qualifié de « peu de RAM ».

## 2. Pourquoi le front-end du moteur reste lent

Scaling mesuré sur `moteur.elf rir` (sources générées) :

| fonctions | corps | durée | RSS |
|---:|---:|---:|---:|
| 800 | 1 stmt | 3,77 s | 610 300 Ko |
| 1 600 | 1 stmt | 19,00 s | 2 405 020 Ko |
| 3 200 | 1 stmt | 118,05 s | 9 535 100 Ko |
| 400 | 20 stmts | 14,34 s | 4 213 820 Ko |
| 969 Ko de commentaires, 1 fonction | — | > 300 s | 35 004 Ko |

La dépendance est superlinéaire en nombre de fonctions **et** en taille des
corps. `debug-lenteur -n 5` sur 400×20 stmts attribue 67 s/5 à l'étape
« analyse » : c'est bien le front-end, pas l'exécution.

À l'inverse, le code **compilé** par C0 est rapide : 100 000 indexations de
liste ou 100 000 `sous_chaine` sur 1 Mio d'octets s'exécutent en < 1 s
(micro-bancs C0 `idx_*.rose`, `subbig.rose`). Le ralentissement est donc
propre au chemin interprété/généré, pas au processeur ni à l'ELF.

## 3. Ce qui manque pour le self-host indépendant et rapide

1. **Émetteur complet** : `ea_rir_vers_elf` refuse le RIR du moteur
   (`aot-rir` → « emission impossible » après 704 s), et `mc_aot_soutenable`
   refuse `lire_texte`. Tant que l'émetteur intégré ne couvre pas tout le RIR,
   le moteur ne peut pas se recompiler sans le compilateur C0 externe.
2. **Front-end algorithmique** : remplacer les concatenations et scans
   quadratiques du front-end généré (`lsrc_*`) par des pools et des jointures
   équilibrées, puis re-mesurer. Le simple fait de retirer les commentaires
   ne suffit pas (`rir` > 600 s sur la source compactée).
3. **Ne pas confondre les deux chemins** : le ELF publié est produit par C0
   (self-host au sens où C0 est issu de Rose) ; le moteur seul ne sait pas
   encore produire un ELF équivalent à partir de sa propre source.

## 4. Chaîne de correctifs de l'émetteur et des flottants (03/12, mesuré)

Trois défauts distincts ont été isolés par comparaison mot-à-mot avec l'ELF
sain produit par C0 (`moteur-compact.elf`, sha `253a16d5…`) :

| # | Défaut | Preuve mesurée | Correctif (hors dépôt) |
|---|---|---|---|
| SH15 | marqueur `bloc` non géré | `aot-rir` → « op non couverte : bloc » | `bloc` = no-op (déjà préparé) |
| SH16 | `g5_mark` rend `$p - 1` (mot **déjà** émis) alors que `g5_emit` rend `longueur-1` (mot **qui vient** d'être émis) | ELF émis : 47 983 mots différents, tous `b`/`bl`, tous vers `0x4000ac` (= base − 4) ; l'ELF sain a 1 104 cibles dont **1 103 précédées d'un `RET`** ; recalcul en convention `$p` → **0 écart** | `g5_mark` rend `$p` |
| SH17 | pli de constante flottante via arithmétique **native** | `>> 0.1 + 0.2`, `0.5+0.5`, `2.0^0.5` → **SIGSEGV à 0x795468** (`ldr x1,[x9,#8]`, `x9=0`) dans `bnorm` ; `$a=0.1; $b=0.2; >> $a+$b` et `>> 1/10 + 2/10` rendent **0.3** | `lsrc_replier_expr` retourne `"0"` (pas de pli) pour tout binaire à flottant |

**SH17 en détail** : CORR12 signalait déjà que « toute arithmétique flottante
native est tronquée (et `-0.5` segfault) » sous l'ELF C0. Le pli de
`lsrc_replier_expr` faisait `$fa = lsrc_val_d($va)` puis `$fa + $fbv` en
flottant **natif** — ce qui corrompt la pile avant l'appel à `bnorm()`
(`ldr x1,[x9,#8]` avec `x9=0`). En **supprimant le pli** (retour `"0"`), le
littéral décimal garde son texte exact et l'interpréteur RIR replie en
rationnel EXACT à l'exécution : `0.1 + 0.2` → `0.3` (et non
`0.30000000000000004`, puisque Rose modélise les flottants comme des
rationnels exacts — CORR3). Aucune arithmétique flottante native n'est alors
exécutée par le moteur C0.

La source corrigée `moteur-fix3.rose` réunit SH15 + SH16 + SH17. Elle est
compilée par C0 sous `MemoryMax=4G` ; la validation (ELF, `--version`,
142/142, puis `rir` + `aot-rir` auto-émis) est consignée à la suite dès que
la compilation est terminée. Tant que ces trois correctifs ne sont pas dans
`compilateur/moteur_complet.rose` et dans une release reconstruite, le
moteur publié garde les trois défauts : `bloc` (via `aot-rir`), branches
décalées de 4 o (ELF auto-émis), et `SIGSEGV` sur toute somme de flottants
décimaux.

## 5. SH18 — le compteur d'étiquettes ne persiste pas (04/12, mesuré)

Une fois SH15/SH16/SH17 corrigés, `fix3c.elf` (C0, 142/142) restait
incapable d'émettre un ELF auto-exécutable : `aot` sur un programme trivial
produisait un ELF dont les `BL` (appels) visaient tous `0x4000ac` (= base − 4).

**Cause racine, prouvée :**

```rose
fn g5_next() -> entier { joindre($g5_ctr, 0); retour longueur($g5_ctr) - 1 }
```

Rose 0.1.98 **ne persiste pas la mutation d'une globale faite depuis une
fonction** : le descripteur de liste est copié localement, `joindre` agit sur
la copie, `longueur($g5_ctr)` reste à 1. Donc `g5_next()` rend **1 à chaque
appel**. Mesures reproductibles sur les trois moteurs (fix3c C0, oracle Rust,
moteur de référence) :

| Test | Résultat |
|---|---|
| `$ctr=[0]; fn nx()->entier { joindre($ctr,0); retour longueur($ctr)-1 }` ; 3 appels | `a=1 b=1 c=1`, `longueur($ctr)=1` |
| idem, scalaire `$n=0; fn nx(){ $n=$n+1; retour $n }` | `a=0 b=0 c=0` |
| `joindre` sur globale **au niveau supérieur** | persiste (`len=3`) |
| liste passée en paramètre et mutée dans la fonction | **ne persiste pas** (`l1=l2=l3=1`, `len=1`) |
| scalaire passé en paramètre + retour explicite `$x = f($x)` | **fonctionne** |

Conséquence en chaîne : les ~263 étiquettes de `ea_rir_vers_elf` valent
toutes 1 ; chaque `g5_mark(1)` écrase le précédent ; seul le dernier
(`g5_mark($exitl)`, l'épilogue `movz x0,#0; movz x8,#93; svc`) survit. Les
étiquettes `$lbl + k` ne sont jamais marquées, `g5_labelidx` rend −1,
`g5_patch` calcule `$off = −1 − $i`, et le `BL` vise `0x4000ac`.

Preuves : sur `g4.elf`, les 17 `BL` cassées satisfont toutes
`$i + imm = −1` ; la seule `BL` correcte vise `0x402a58`, l'épilogue.
**L'oracle Rust de référence produit les mêmes 17 `BL` cassées** → défaut
de la source Rose, indépendant de SH15/16/17 et de l'auto-hébergement. Tout
ELF AOT est donc cassé en v0.1.98, même un programme sans appel utilisateur.

**Correctif** : `g5_next` doit réellement incrémenter un compteur
persistant. Les options mesurées comme viables : compteur scalaire passé en
paramètre et retourné (`$c = g5_next($c)`), ou étiquettes déterministes
`$lbl + k` pour les helpers d'émission (convention déjà suivie par
`g5_emit_car`, qui n'appelle pas `g5_next` et fonctionne). La réservation de
plage `tant_que ($k < N) { g5_next(); … }` ne peut pas fonctionner tant que
le compteur rend 1.

Vérification attendue : `./m4.elf aot g4.rose -o g4.elf` puis
`python3 blcheck.py g4.elf` → `broken=0`, et `./g4.elf` → `l=0`.
