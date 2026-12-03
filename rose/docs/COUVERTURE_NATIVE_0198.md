# Couverture réelle des chemins natifs du moteur 0.1.98 (03/12/2026)

> Constat daté, re-mesurable. Binaire `moteur.elf` sha256 `080893f4…`.
> Corpus : les 6 fichiers de `examples/`, timeout 20 s par commande.
> Les codes `rc` affichés par le harnais shell sont ceux de `head` (pipeline) :
> c'est le **texte de sortie** qui tranche, pas le rc, comme le veut la règle
> « le code seul ne prouve rien ».

## 1. Résultats

| Commande | Couverture mesurée | Détail |
|---|---|---|
| `run` (défaut) | 6/6 programmes exécutés | chemin interprété + mémoïsation |
| `jit` | 5/6 affichent une valeur ; `flottants` **dump core** | `js_eligible` (l. 19182) refuse `affect`, `liste`, `f`, `s`, `b`, `/`, `div`, `mod`, `et`, `ou`, `^`, `%`, comparaison affichée |
| `aot` | **2/6** (`fibonacci`, `premiers`) | 4 refus : « hors sous-ensemble natif (RIR non émettable) » ou « forme parenthésée non couverte : fact/math » |
| `llvm` | 5/6 écrivent un fichier | **C99 lisible, pas du LLVM** (le nom est un alias historique) |
| `comp` | 5/6 écrivent un fichier | « exécutable autonome » = moteur + source, pas un binaire compilé du programme |
| `flottants.rose` | **dump core sur `jit`, `aot`, `llvm`, `comp`** | défaut distinct à corriger avant toute annonce de couverture |

`mc_aot_soutenable` (l. 26200) refuse explicitement : `flottant`, `hasard`,
`lire_texte`, et `bin ^` à exposant ≥ 60. `ea_rir_vers_elf` peut refuser en plus
les formes parenthésées non couvertes.

## 2. Ce que cela implique pour « self-host couvre tout »

- Le moteur publié **ne sait pas se recompiler lui-même** : `aot` refuse son
  propre RIR (`lire_texte`), et la commande `aot-rir` ajoutée hors dépôt a
  échoué après 704 s avec « emission impossible » (voir
  `CHEMIN_SELFHOST_RAPIDE_0198.md`).
- `jit` n'est pas un compilateur général : c'est un sous-ensemble étroit
  (boucles et expressions simples), et il plante sur les flottants.
- `llvm` est un émetteur C99 ; le publier comme « LLVM » serait faux.
- Le seul chemin réellement complet aujourd'hui est **C0 → ELF/PE**, avec un
  compilateur externe (C0) : 37 min 14 s pour la source complète, 28 min 51 s
  pour la source compactée, ELF byte-identique.

## 3. Ordre de travail pour couvrir tout

1. Corriger le dump core de `flottants.rose` sur les 4 chemins natifs.
2. Étendre `ea_rir_vers_elf` aux formes parenthésées refusées, puis à
   `lire_texte`/`hasard`/`flottant` (ou documenter un repli interprété explicite).
3. Réunir les correctifs de jointure et d'émission dans une seule source,
   compiler avec C0 (source compactée), rejouer 142/142 et mesurer A/B.
4. Ne publier aucune affirmation de couverture avant d'avoir replays ces
   mesures sur le corpus complet, pas seulement sur 6 exemples.

