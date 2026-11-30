# LLM_CHAT_DONNEES — données du modèle conversationnel Rose pur

**État : mesuré le 30/11/2026.** Ce document décrit les DONNÉES réellement
produites et vérifiées pour un futur modèle conversationnel Rose : un corpus
français local et un tokeniseur sous-mots appris dessus. Ce n'est **pas** un
LLM, pas de poids externes, aucun téléchargement, aucun réseau, aucun commit.

Binaire utilisé pour TOUTES les mesures :
`ROSE_SANS_JIT=1 ./rose/target/release/rose`, qui répond `Rose 0.1.93`.

## 1. Fichiers livrés (périmètre strict)

| Fichier | Rôle |
|---|---|
| `briques/ia/llm_chat/corpus.rose` | corpus généré + 3 accesseurs (`dc_corpus_entrainement`, `dc_corpus_validation`, `dc_stats`) |
| `briques/ia/llm_chat/tokeniseur.rose` | BPE simplifié appris sur l'entraînement, encode/decode, UNK et EOS |
| `briques/tests_llm_tokeniseur.rose` | 52 cas, tous verts (`TOUS LES CAS SONT VERTS (52/52)`) |
| `rose/docs/LLM_CHAT_DONNEES.md` | ce document |

Aucun autre fichier du dépôt n'a été créé ni modifié ; en particulier
`llm_mini.rose`, `llm_mots.rose`, `compilateur/`, `rose/src/`, `android/` et
`docs/telechargements/` sont intouchés.

## 2. Provenance EXACTE du corpus

9 fichiers **déjà présents dans le dépôt**, lus en UTF-8, dans cet ordre fixe.
Règle d'extraction (déterministe, aucun aléa) :

1. on ignore une ligne si elle commence par trois backticks ou par `![`,
   ou si elle contient `http` ou `|` ;
2. on retire les marqueurs initiaux `#>*-• `, les backticks et `**`, puis on
   remplace les espaces consécutifs par un seul espace ;
3. on garde la ligne si elle a au moins 20 lettres Unicode et au moins 3
   espaces ;
4. on s'arrête à la limite par fichier ci-dessous ;
5. chaque ligne retenue est découpée en morceaux d'au plus 88 caractères
   Unicode, en coupant sur le dernier espace possible.

| Fichier source | Lignes retenues | Morceaux | Caractères |
|---|---:|---:|---:|
| `README.md` | 30 | 30 | 1875 |
| `rose/docs/LLM_FAISABILITE.md` | 30 | 30 | 1924 |
| `rose/docs/LLM_MOTS.md` | 30 | 30 | 1895 |
| `rose/docs/IA_LEGERE.md` | 25 | 25 | 1592 |
| `rose/docs/IA_ALIGNEMENT.md` | 25 | 25 | 1499 |
| `rose/docs/LIA_CHATBOT.md` | 25 | 25 | 1563 |
| `briques/ia/savoir.bud` | 30 | 58 | 4367 |
| `exemples/exemple_formel.rose` | 9 | 9 | 410 |
| `exemples/ascii_rose.rose` | 7 | 7 | 462 |

**Mesuré : 239 morceaux, 15 587 caractères** (`wc` indirect : somme des
`longueur()` Rose, contrôlée par `dc_stats()[3]`). Taille du fichier généré :
20 735 octets.

Séparation **déterministe par index** : `index % 5 == 4` → validation, sinon
entraînement. Aucun hash aléatoire, aucune graine. Résultat mesuré :

- entraînement : **192 morceaux, 12 585 caractères, 1 956 mots séparés par
  un espace** ;
- validation : **47 morceaux, 3 002 caractères, 464 mots** ;
- total : **239 morceaux, 15 587 caractères, 2 420 mots**.

Accesseurs (dans `corpus.rose`) :

- `dc_corpus() -> liste<chaine>` : les 239 morceaux ;
- `dc_corpus_entrainement() -> liste<chaine>` : les 192 morceaux ;
- `dc_corpus_validation() -> liste<chaine>` : les 47 morceaux ;
- `dc_est_validation(rang) -> booleen` : la règle de split ;
- `dc_stats() -> liste<entier>` : ordre FIXE
  `[morceaux_total, morceaux_train, morceaux_val, caracteres_total,
  caracteres_train, caracteres_val, mots_espace_total, mots_espace_train,
  mots_espace_val, nb_sources]` = `[239, 192, 47, 15587, 12585, 3002, 2420,
  1956, 464, 9]` ;
- `dc_stats_noms() -> liste<chaine>` : les libellés correspondants.

## 3. Tokeniseur — ce qui est réellement appris

BPE **simplifié** (paires adjacentes fusionnées), appris sur les 12 585
caractères de `dc_corpus_entrainement()` :

1. vocabulaire de base = `UNK=0`, `EOS=1`, puis les **111 points de code
   distincts** du corpus d'entraînement triés par ordre croissant →
   `nb_base = 113` (ids 2..112) ;
2. à chaque tour, on compte les paires adjacentes (hors EOS) dans la
   séquence plate du corpus ; on retient la plus fréquente, à égalité la
   plus petite clé `a*512+b` (déterminisme total) ;
3. on réécrit la séquence de gauche à droite sans chevauchement, puis on
   recommence jusqu'à `vocab_max` ou jusqu'à « aucune paire 2 fois » ;
4. arrêt explicite et immédiat : si `vocab_max < nb_base + 1`, le programme
   affiche une erreur et `quitter(91)` — aucun repli silencieux.

Structure `tok` (liste plate d'entiers) :
`[vocab_max, nb_base, points de code triés, (gauche,droite) des fusions…]`.
L'id d'une fusion `k` est `nb_base + k`.

Mesures avec le binaire 0.1.93 :

| Configuration | Base | Fusions | Vocab effectif | Temps d'apprentissage |
|---|---:|---:|---:|---:|
| `dc_apprendre(256)` | 113 | 143 | **256** | 2,32 s |
| `dc_apprendre(128)` | 113 | 15 | **128** | non mesuré séparément |

`dc_apprendre(256) == dc_apprendre(256)` est vérifié (cas 30).

Encodage : caractères → ids de base (recherche dichotomique), puis
application des fusions **dans l'ordre appris**, puis un seul EOS final.
Décodage : concaténation des textes de jetons, arrêt au premier EOS.
`UNK=0` se décode en `?` : marqueur explicite, pas une promesse de
réversibilité pour un caractère jamais vu.

### Taux de compression réellement mesuré (EOS exclu du décompte)

| Jeu | Caractères | Jetons | Caractères / jeton |
|---|---:|---:|---:|
| Entraînement (192 morceaux) | 12 585 | 6 904 | **1,822** (`1822/1000`) |
| Validation (47 morceaux) | 3 002 | 1 669 | **1,798** (`1798/1000`) |
| Total | 15 587 | 8 573 | 1,818 |

Réversibilité : **192/192 morceaux d'entraînement** encode→decode exacts ;
**43/47 morceaux de validation** exacts, les **4 autres** contenant des
caractères absents de l'entraînement (ex. `π`, `φ`) deviennent `?`. C'est le
comportement documenté de l'UNK, vérifié par les cas 35, 37 et 42.

## 4. Limites HONNÊTES

- Ce n'est **pas un BPE complet** : pas de file de priorité, pas de
  recalcul incrémental des fréquences, pas de `min_frequency`, pas de
  droppage de tokens rares. Chaque tour recalcule tout, mais le corpus est
  petit (2,3 s à 256 jetons).
- Le corpus vient de documentation et de commentaires : le bruit Markdown
  résiduel (`[`, `]`, `:`, `/`, chiffres) est conservé, seules les règles
  ci-dessus sont appliquées. Ce n'est pas un corpus littéraire propre.
- Accents : traités comme des points de code distincts ; **un caractère
  absent de l'entraînement n'est pas réversible** (UNK → `?`).
- Ponctuation : chaque signe est un caractère de base ; aucune normalisation
  Unicode (NFC/NFD), aucun découpage en mots, aucun espacement spécial.
- `vocab_max` ne peut pas descendre sous `nb_base + 1` (ici 114).
- Le tokeniseur ne produit PAS de texte : c'est uniquement la couche de
  données d'un futur modèle. Aucune inférence, aucun poids, aucun réseau.
- Le binaire `0.1.93` imposait des formes Rose précises, documentées dans
  l'en-tête du tokeniseur : `inserer($t, cle, v)` au lieu de `$t[cle] = v`
  dans une fonction, `retour ([...])` pour un littéral de liste, et pas
  d'affectation par index de liste. `i` minuscule = imaginaire ; ne pas
  l'utiliser comme compteur hors `pour`.

## 5. Commandes reproductibles

```bash
cd /home/clausake/Stefan/ROSE
ROSE_SANS_JIT=1 ./rose/target/release/rose version
# Rose 0.1.93 — langage de programmation en français

# Reconstruire corpus.rose (écrit CE seul fichier, aucun réseau) :
python3 /tmp/opencode/gen_corpus_llm_chat.py

# Vérifier puis exécuter :
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/ia/llm_chat/corpus.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/ia/llm_chat/tokeniseur.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/tests_llm_tokeniseur.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_tokeniseur.rose
# → 52 lignes OK puis « TOUS LES CAS SONT VERTS (52/52) »
```

Le générateur ci-dessous est celui qui a réellement tourné ; le recopier
dans `/tmp/opencode/gen_corpus_llm_chat.py` si `/tmp` a été nettoyé.

```python
#!/usr/bin/env python3
# Générateur DÉTERMINISTIQUE du corpus llm_chat (aucun réseau, aucune dépendance).
# Écrit UNIQUEMENT /home/clausake/Stefan/ROSE/briques/ia/llm_chat/corpus.rose
# Les statistiques sont affichées et sauvegardées dans /tmp/opencode/corpus_llm_chat_stats.json.
import json
import re
import unicodedata
from pathlib import Path

RACINE = Path("/home/clausake/Stefan/ROSE")

# Choix FIXE et fermé : 9 fichiers déjà présents dans le dépôt.
SOURCES = [
    ("README.md", 30),
    ("rose/docs/LLM_FAISABILITE.md", 30),
    ("rose/docs/LLM_MOTS.md", 30),
    ("rose/docs/IA_LEGERE.md", 25),
    ("rose/docs/IA_ALIGNEMENT.md", 25),
    ("rose/docs/LIA_CHATBOT.md", 25),
    ("briques/ia/savoir.bud", 30),
    ("exemples/exemple_formel.rose", 10),
    ("exemples/ascii_rose.rose", 10),
]

LONGUEUR_MAX = 88  # caractères Unicode par morceau


def ligne_propre(brute: str) -> str:
    """Normalise une ligne : markdown minimal, une seule ligne, pas de tab."""
    s = brute.strip()
    if s.startswith("```") or s.startswith("![") or "http" in s or "|" in s:
        return ""
    s = s.lstrip("#>*-• ")
    s = s.replace("`", "").replace("**", "").replace("\t", " ")
    s = re.sub(r"\s+", " ", s).strip()
    return s


def est_francais(s: str) -> bool:
    lettres = sum(1 for c in s if unicodedata.category(c).startswith("L"))
    return lettres >= 20 and s.count(" ") >= 3


def decouper(s: str):
    """Découpe en morceaux de <= LONGUEUR_MAX caractères, sur les espaces."""
    if len(s) <= LONGUEUR_MAX:
        return [s]
    morceaux = []
    reste = s
    while len(reste) > LONGUEUR_MAX:
        coupe = reste.rfind(" ", 0, LONGUEUR_MAX + 1)
        if coupe < LONGUEUR_MAX // 2:
            coupe = LONGUEUR_MAX
        morceaux.append(reste[:coupe].strip())
        reste = reste[coupe:].strip()
    if reste:
        morceaux.append(reste)
    return morceaux


def echapper(s: str) -> str:
    return s.replace("\\", "\\\\").replace('"', '\\"')


def main():
    morceaux = []
    par_source = []
    for chemin, limite in SOURCES:
        texte = (RACINE / chemin).read_text(encoding="utf-8")
        gardees = 0
        avant = len(morceaux)
        for brute in texte.splitlines():
            propre = ligne_propre(brute)
            if not est_francais(propre):
                continue
            morceaux.extend(decouper(propre))
            gardees += 1
            if gardees >= limite:
                break
        par_source.append(
            {
                "fichier": chemin,
                "lignes_retenues": gardees,
                "morceaux": len(morceaux) - avant,
                "caracteres": sum(len(m) for m in morceaux[avant:]),
            }
        )

    # Split déterministe par index : 1 morceau sur 5 (index % 5 == 4) en validation.
    train = [m for i, m in enumerate(morceaux) if i % 5 != 4]
    val = [m for i, m in enumerate(morceaux) if i % 5 == 4]

    stats = {
        "regle_split": "index % 5 == 4 => validation, sinon entraînement",
        "longueur_max_morceau": LONGUEUR_MAX,
        "sources": par_source,
        "morceaux_total": len(morceaux),
        "morceaux_train": len(train),
        "morceaux_val": len(val),
        "caracteres_total": sum(len(m) for m in morceaux),
        "caracteres_train": sum(len(m) for m in train),
        "caracteres_val": sum(len(m) for m in val),
        "mots_espace_total": sum(len(m.split(" ")) for m in morceaux),
        "mots_espace_train": sum(len(m.split(" ")) for m in train),
        "mots_espace_val": sum(len(m.split(" ")) for m in val),
    }

    entetes = []
    entetes.append("# corpus.rose — corpus FRANÇAIS LOCAL pour llm_chat (Rose pur).")
    entetes.append("# Généré par /tmp/opencode/gen_corpus_llm_chat.py (reproductible, voir")
    entetes.append("# rose/docs/LLM_CHAT_DONNEES.md). AUCUN téléchargement, aucun poids externe.")
    entetes.append("#")
    entetes.append("# Provenance exacte (9 fichiers déjà dans le dépôt) :")
    for p in par_source:
        entetes.append(
            "#   %-36s %3d lignes, %3d morceaux, %5d caractères"
            % (p["fichier"], p["lignes_retenues"], p["morceaux"], p["caracteres"])
        )
    entetes.append("#")
    entetes.append(
        "# Mesuré : %d morceaux, %d caractères ; train %d morceaux/%d caractères,"
        % (stats["morceaux_total"], stats["caracteres_total"],
           stats["morceaux_train"], stats["caracteres_train"])
    )
    entetes.append(
        "# validation %d morceaux/%d caractères (split déterministe %s)."
        % (stats["morceaux_val"], stats["caracteres_val"], stats["regle_split"])
    )
    entetes.append("# Chaque morceau fait au plus %d caractères Unicode ; une seule ligne."
                   % LONGUEUR_MAX)
    entetes.append("")

    corps = []
    corps.extend(entetes)
    corps.append("fn dc_corpus() -> liste<chaine> {")
    corps.append("  retour ([")
    for i, m in enumerate(morceaux):
        virgule = "," if i != len(morceaux) - 1 else ""
        corps.append('    "%s"%s' % (echapper(m), virgule))
    corps.append("  ])")
    corps.append("}")
    corps.append("")
    corps.append("# Split DÉTERMINISTIQUE : index % 5 == 4 -> validation, sinon entraînement.")
    corps.append("fn dc_est_validation(rang: entier) -> booleen {")
    corps.append("  si (rang % 5 == 4) { retour vrai }")
    corps.append("  retour faux")
    corps.append("}")
    corps.append("")
    corps.append("fn dc_corpus_entrainement() -> liste<chaine> {")
    corps.append("  $tout = dc_corpus()")
    corps.append("  $l = [$tout[0]]")
    corps.append("  $i = 1")
    corps.append("  tant_que ($i < longueur($tout)) {")
    corps.append("    si (dc_est_validation($i) == faux) { joindre($l, $tout[$i]) }")
    corps.append("    $i = $i + 1")
    corps.append("  }")
    corps.append("  retour $l")
    corps.append("}")
    corps.append("")
    corps.append("fn dc_corpus_validation() -> liste<chaine> {")
    corps.append("  $tout = dc_corpus()")
    corps.append("  $l = [$tout[4]]")
    corps.append("  $i = 5")
    corps.append("  tant_que ($i < longueur($tout)) {")
    corps.append("    si (dc_est_validation($i) == vrai) { joindre($l, $tout[$i]) }")
    corps.append("    $i = $i + 1")
    corps.append("  }")
    corps.append("  retour $l")
    corps.append("}")
    corps.append("")
    corps.append("# Statistiques MESURÉES à la génération (liste d'entiers, ordre FIXE).")
    corps.append("# 0 morceaux_total, 1 morceaux_train, 2 morceaux_val,")
    corps.append("# 3 caracteres_total, 4 caracteres_train, 5 caracteres_val,")
    corps.append("# 6 mots_espace_total, 7 mots_espace_train, 8 mots_espace_val, 9 nb_sources.")
    corps.append("fn dc_stats_noms() -> liste<chaine> {")
    corps.append('  retour (["morceaux_total", "morceaux_train", "morceaux_val",')
    corps.append('    "caracteres_total", "caracteres_train", "caracteres_val",')
    corps.append('    "mots_espace_total", "mots_espace_train", "mots_espace_val", "nb_sources"])')
    corps.append("}")
    corps.append("")
    corps.append("fn dc_stats() -> liste<entier> {")
    valeurs = [
        stats["morceaux_total"], stats["morceaux_train"], stats["morceaux_val"],
        stats["caracteres_total"], stats["caracteres_train"], stats["caracteres_val"],
        stats["mots_espace_total"], stats["mots_espace_train"],
        stats["mots_espace_val"], len(SOURCES),
    ]
    corps.append("  retour ([%s])" % ", ".join(str(v) for v in valeurs))
    corps.append("}")

    sortie = RACINE / "briques/ia/llm_chat/corpus.rose"
    sortie.parent.mkdir(parents=True, exist_ok=True)
    sortie.write_text("\n".join(corps) + "\n", encoding="utf-8")
    Path("/tmp/opencode/corpus_llm_chat_stats.json").write_text(
        json.dumps(stats, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    print(json.dumps(stats, ensure_ascii=False, indent=2))
    print("ECRIT", sortie, sortie.stat().st_size, "octets")


if __name__ == "__main__":
    main()
```

## 6. Traçabilité des mesures annexes

- `dc_apprendre(256)` : 2,32 s (chrono `time` sur un appel isolé).
- Compression mesurée par `dc_nb_tokens()` sur **tous** les morceaux, en
  additionnant `longueur()` et en divisant en virgule fixe ×1000 dans Rose,
  puis recopiée dans les cas 46..51 du banc.
- Inconnus en validation : 4 morceaux sur 47 contiennent au moins un `UNK`
  (mesuré par balayage des ids, cas 43 et observation dédiée).
- Aucun chiffre de ce document n'est estimé : chaque valeur est soit issue du
  générateur Python, soit d'une exécution Rose réelle, soit d'un `time`.
