# Variantes d'icône de Rose Studio et Rose V3+

L'icône « C » (NWI md5 `66cd603080f3ddc0bef89147eb0177ca`, restaurée du blob
historique `4baa217`) n'est pas le logo Rose : c'est un « C » blanc-bleu sur
fond clair. Les variantes ci-dessous la remplacent par la **rose officielle**
(`docs/assets/img/logorose.svg`, rendue par `rsvg-convert`) ou par les icônes
historiques de la rose, chacune dans une application au **nom distinct** pour
pouvoir les comparer sur la machine.

## Variantes livrées

| Application (nom affiché) | Icône | Fichiers | `.nwa` |
|---|---|---|---|
| **Rose Rouge** (icône par défaut de `rose_studio7.nwa`) | tuile rouge vif + rose officielle | `rose_rouge.png/.nwi/_x8.png/.nwa` | 92 088 o, sha256 `5a3e2845…8fee9e` |
| **Rose Noire** | tuile noire + rose officielle | `rose_noire.png/.nwi/_x8.png/.nwa` | 91 988 o, sha256 `038176db…0726819` |
| **Rose Rouge B** | tuile rouge vif + rose blanche (silhouette) | `rose_rouge_blanche.png/.nwi/_x8.png/.nwa` | 91 980 o, sha256 `b2d53a75…736bd49` |
| **Rose Ancienne** | icône historique `642d6907…` (tuile rouge, rose verte) | `rose_ancienne.png/_x8.png`, `historique_642d6907.nwi`, `.nwa` | 92 288 o, sha256 `a9e70603…7f2f23a` |
| **Rose Mini** | icône historique `b13a85a5…` (tuile noire, rose rouge) | `rose_mini.png/_x8.png`, `historique_b13a85a5.nwi`, `.nwa` | 92 464 o, sha256 `36077e80…ccf717d` |
| **V3+ Rouge** | tuile rouge vif + rose officielle | `v3plus_rouge.nwa` | 83 460 o, sha256 `db7535ae…6f172c1` |
| **Rose Studio** (nom choisi par l'utilisateur ; base V3+, fichier `v3plus_noire.nwa`) | tuile noire + rose officielle | `v3plus_noire.nwa` | 83 364 o, sha256 `a6032764…68585ce` |

`rose_studio7.nwa` (branche) : **92 224 o**, sha256
`9cf5d349b9038322a6eec3892b676e22a85913b95051433568edeee02de20910`.
`rose_studio.nwi` : **2 484 o**, sha256
`bfc0de03c76db9b9c06f4aa6673fe83b66d431f3c2a1d661824332db31eb2024`
(= `rose_rouge.nwi`, l'icône embarquée par défaut).

## Choisir sur la machine

Chaque variante est une application complète :

```
nwlink install-nwa rose_rouge.nwa rose_noire.nwa rose_rouge_blanche.nwa \
                    rose_ancienne.nwa rose_mini.nwa v3plus_rouge.nwa v3plus_noire.nwa
```

(ou déposer les `.nwa` sur <https://my.numworks.com>). Sur l'écran d'accueil
elles apparaissent sous leurs noms ; l'utilisateur choisit celle dont l'icône
lui plaît. `Rose Rouge` est déjà l'icône de `rose_studio7.nwa`.

## Comment elles sont faites

`generer_icones.py` : rendu du SVG officiel, recadrage sur l'alpha, réduction
Lanczos dans une tuile 55×56 à coins arrondis (rayon 10, coins peints en blanc =
fond de l'écran d'accueil, le RGB565 n'ayant pas de transparence), puis
`nwlink png-nwi` (LZ4 de RGB565 little-endian) et capture agrandie ×8.

`construire_variantes.sh` : recompile `calculatrice/ui6.c` et le lie aux objets
de l'application courante (`OBJETS=/tmp/opencode/studio_final` par défaut) avec
l'icône de chaque variante ; le nom d'application est écrit dans
`.rodata.eadk_app_name` par `llvm-objcopy`. Les variantes V3+ sont des **copies**
de `calculatrice/echelle/rose_v3plus.nwa` dont seules les sections
`.rodata.eadk_app_icon` et `.rodata.eadk_app_name` sont remplacées : aucun octet
de code ne change (V3+ reste la référence qui ne réinitialise pas).

`v3plus_noire.nwa` garde son nom de fichier (référence de la variante) mais
s'affiche **« Rose Studio »** : c'est la variante choisie par l'utilisateur
(tuile noire + rose officielle, base V3+ donc AUCUN correctif de
redessin/repaint/ON_OFF). Vérifié : `.text` identique à `rose_v3plus.nwa`
(md5 `61b6d6c9…`, 40 748 o), icône = `rose_noire.nwi` (md5 `d672d7cd…`).

```sh
cd calculatrice/icones
python3 generer_icones.py        # PNG -> NWI (+ captures x8)
./construire_variantes.sh       # .nwa de chaque variante
```

## Icônes historiques retrouvées (git)

| NWI | md5 | Auteur historique | Apparence |
|---|---|---|---|
| `historique_642d6907.nwi` | `642d69070b39d0b0b45c753ebef977e1` | Rose V0, V1, V1a, V2, V3, Rose Studio | tuile rouge, rose verte |
| `historique_b13a85a5.nwi` | `b13a85a5476de894ecc29ef75889d249` | Mini Rose | tuile noire, rose rouge, coins blancs |

## Constat mesuré : la rose officielle se lit mal sur la tuile rouge

Rouge de la tuile `#E80000`, pétales officiels ≈ `#E00000` : **19 %** des
pixels de la rose sont à moins de 30 de distance du rouge de la tuile (mesuré
par `generer_icones.py`). Sur la tuile rouge, seuls la tige et les feuilles
vertes ressortent ; d'où la variante **Rose Rouge B** (rose blanche en
silhouette) pour qui veut du contraste sur rouge. La tuile noire n'a pas ce
problème.
