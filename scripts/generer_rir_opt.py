#!/usr/bin/env python3
"""Fabrique, SANS toucher au composite livré, une copie générée dont
l'unique commande est : `elf rir source.rose` -> dump RIR sur stdout.

Le composite livré `compilateur/rose_natif.rose` contient déjà le front-end
optimisé (RNAT_FRONT_OPT=1 : rnat_join / rir_patcher) mais son point d'entrée
envoie le RIR directement dans le backend ELF : il n'expose donc aucune
commande `rir`. On insère simplement deux lignes juste après l'appel à
`em_source_rir()` dans une copie écrite dans /tmp (jamais dans le dépôt).

Usage : python3 scripts/generer_rir_opt.py [source_composite.rose] [sortie.rose]

Aucun binaire n'est copié ; aucune source possédée n'est modifiée.
"""
import hashlib
import pathlib
import sys

RACINE = pathlib.Path(__file__).resolve().parent.parent
SOURCE = RACINE / "compilateur/rose_natif.rose"
ANCRE = "$src = em_source_rir()"
INJECTION = ANCRE + '\necrire_bytes("/dev/stdout", $src)\nquitter(0)'


def main() -> int:
    src = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else SOURCE
    dst = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else \
        pathlib.Path("/tmp/opencode/build-opt/rir_opt.rose")
    texte = src.read_text(encoding="utf-8")
    n = texte.count(ANCRE)
    if n != 1:
        print(f"ERREUR : {ANCRE!r} trouvé {n} fois dans {src}", file=sys.stderr)
        return 1
    if "RNAT_FRONT_OPT" not in texte and "rnat_join" not in texte:
        print(f"ERREUR : {src} ne contient pas l'optimisation front-end", file=sys.stderr)
        return 1
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text(texte.replace(ANCRE, INJECTION, 1), encoding="utf-8")
    print(f"généré {dst} ({dst.stat().st_size} octets) ; "
          f"source md5={hashlib.md5(src.read_bytes()).hexdigest()} ; "
          f"injection={INJECTION!r}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
