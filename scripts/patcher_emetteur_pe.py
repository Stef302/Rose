#!/usr/bin/env python3
"""Génère une copie PATCHÉE de emetteur_pe_x64.rose, sans toucher à l'original.

Correctif A/B : `x_func_lbl` scanne linéairement les 1292 noms de fonctions
pour CHACUN des ~12 689 appels du RIR complet. Le RIR étant trié par nom
(ordre std::map du front-end), une recherche dichotomique sur `$x_fn`
suffit : O(log n), sans introduire de table à clé chaîne (un essai avec
`table()` a rendu la compilation C0 pathologique : 3,7 Gio de RSS).

Usage : python3 scripts/patcher_emetteur_pe.py [sortie.rose]
"""
import pathlib
import sys

RACINE = pathlib.Path(__file__).resolve().parent.parent
SOURCE = RACINE / "compilateur/emetteur_pe_x64.rose"
DEST = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(
    "/home/clausake/.local/share/opencode/rose-release-0198-build/"
    "emetteur_pe_x64-binsearch.rose")

VIEUX = """fn x_func_lbl($nom: chaine) -> entier {
  $i = 0
  tant_que ($i < longueur($x_fn)) {
    si ($x_fn[$i] == $nom) { retour $x_flbl[$i] }
    $i = $i + 1
  }
  retour -1
}"""
NOUVEAU = """fn x_func_lbl($nom: chaine) -> entier {
  # $x_fn est trié par nom (le RIR est émis en ordre std::map).
  # L'indice 0 est la sentinelle : les fonctions réelles vont de 1 à n.
  $d = 1
  $f = longueur($x_fn) - 1
  tant_que ($d <= $f) {
    $m = ($d + $f) div 2
    $c = $x_fn[$m]
    si ($c == $nom) { retour $x_flbl[$m] }
    si ($c < $nom) { $d = $m + 1 } sinon { $f = $m - 1 }
  }
  retour -1
}"""


def main() -> int:
    texte = SOURCE.read_text(encoding="utf-8")
    n = texte.count(VIEUX)
    if n != 1:
        print(f"ERREUR : ancre trouvée {n} fois", file=sys.stderr)
        return 1
    sortie = texte.replace(VIEUX, NOUVEAU, 1)
    DEST.parent.mkdir(parents=True, exist_ok=True)
    DEST.write_text(sortie, encoding="utf-8")
    print(f"généré {DEST} ({DEST.stat().st_size} o, source {SOURCE.stat().st_size} o)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
