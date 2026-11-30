# Goulots de compilation — constats mesurés du 30/11/2026

Toutes les valeurs ci-dessous sont des **mesures rejouées le 30/11/2026** sur
cette machine (20 cœurs, 121 Gio de RAM), pas des specs ni des estimations.
Elles sont à re-mesurer après tout changement de compilateur ou de source.

## 1. Montée en charge de `C0_new.elf` (compilation source → ELF)

Commande : `/usr/bin/time -f 'wall=%e rss=%MKB cpu=%P' C0_new.elf <source> > sortie.elf`

| Source | Taille | Temps | RSS max | Sortie |
|---|---:|---:|---:|---:|
| `compilateur/noyau_wasm.rose` | 19 577 o | **0,97 s** | 31 744 Ko | 74 924 o |
| `compilateur/emetteur_pe_x64.rose` | 95 775 o | **21,26 s** | 226 624 Ko | 263 424 o |
| `compilateur/moteur_complet.rose` | 979 665 o | ~15 min | (bench `time -v` en cours) | 3 749 980 o |

×50 de source → ×22 de temps ; la croissance est superlinéaire, cohérente
avec la concaténation de chaînes en O(n²) décrite dans
`../../C1_FRONT_MEM.md` (allocateur bump sans libération, arena 128 Gio).

Le rapport `../../RAPPORT-C0-LENTEUR.md` avait isolé un autre chemin
pathologique : un appel avec un argument `entier` passé à un paramètre
`chaine` déclenche une récupération d'erreur O(n²). **Ce cas précis n'est plus
présent** : `rose verif` passe sur `moteur_complet.rose`,
`emetteur_pe_x64.rose` et `emetteur_pe_param.rose` en 0,07 / 0,01 / 0,01 s.
La lenteur actuelle n'est donc pas une erreur de type non annotée.

## 2. Le vrai goulot de la chaîne Windows (~50 min)

`scripts/build-sans-cargo.sh --windows` enchaîne :

1. quatre petits ELF (`emetteur_pe_x64`, `pe_stub_ressources`, lanceurs
   `shell` et `tray`) : ~**3 min** au total (00:25 → 00:28) ;
2. **`moteur.elf rir moteur_complet.rose`** : **24 min** (00:29 → 00:53),
   RIR de 1 572 505 octets — c'est l'étape dominante ;
3. émission du PE par `emetteur_pe_x64.elf` à partir du RIR : en cours.

L'étape 2 est une **interprétation Rose du compilateur** : `moteur.elf` est
l'ELF auto-hébergé, sans JIT, qui re-exécute le front-end sur 980 Ko de source
avec le même allocateur bump.

## 3. Voie rapide RIR — testée, pas encore adoptée

| Commande | Temps | RIR | Verdict |
|---|---:|---:|---|
| `moteur.elf rir moteur_complet.rose` | 24 min | 1 572 505 o | référence selfhost |
| `rose rir moteur_complet.rose` (binaire hôte) | **0,08 s** | 1 572 428 o | produit un RIR, mais |
| émetteur PE hôte avec ce RIR | 18 s | — | **échec** : `index sur une valeur qui n'est pas une liste` |
| émetteur PE **C0** avec ce RIR | **900 s (timeout)** | 0 o, RSS 2,2 Gio | **échec** : aucun PE |

Les deux RIR different de 77 octets : les formats ne sont pas
interchangeables. **Je n'adopte pas la voie rapide sans preuve qu'un PE32+
valide en sort** (magic `MZ`, machine `0x8664`, PE32+ `0x20B`, > 1 Mio).

## 4. Correctif déjà appliqué

`scripts/build-sans-cargo.sh` mémorise désormais le md5 de la source à côté
de l'ELF (`$OUT/moteur.elf.md5`) et du RIR (`$OUT/moteur_complet.rir.md5`).
Si la source est inchangée, l'ELF et le RIR sont réutilisés :
un rebuild qui ne touche pas `moteur_complet.rose` évite les ~15 min de
compilation C0 et les ~24 min d'émission RIR. Le mode selfhost reste le defaut
et aucun artefact n'est remplacé par un binaire externe.

## 5. Ce qui reste à faire pour reduire le temps d'un vrai rebuild

1. Voie rapide RIR **écartée** : les deux émetteurs (hôte et C0) échouent avec
   le RIR du binaire hôte. Garder le RIR selfhost et se contenter du cache.
2. Reconstruire un compilateur avec l'optimisation `RNAT_FRONT_OPT=1`
   (`scripts/generer_rose_natif.py`) deja mesuree a -80 % de RSS sur les
   composites, puis verifier qu'il emet un RIR octet-pour-octet compatible.
3. Ne pas toucher aux poids ni aux caches de modeles locaux.
