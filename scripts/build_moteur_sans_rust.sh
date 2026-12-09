#!/usr/bin/env bash
# build_moteur_sans_rust.sh — assemblage J6.7 du moteur complet, SANS outil
#de compilation Rust ni binaire moteur de référence.
#
# Principe
# --------
# Le langage Rose n'a PAS d'instruction `include` : un « module » est un
# fichier source concaténé. Ce script COMPOSE les modules Rose disponibles
# en un seul programme `compilateur/moteur_complet.rose`, puis le confie au
# compilateur natif auto-hébergé C0 (ELF aarch64) qui produit un ELF autonome.
# C0 est un artefact déjà construit : ce script ne le reconstruit PAS.
#
# Usage
# -----
#   scripts/build_moteur_sans_rust.sh --compilateur C0 [--sortie DOSSIER]
#   scripts/build_moteur_sans_rust.sh --source-only
#
# Options :
#   --compilateur C0   ELF du compilateur natif auto-hébergé (obligatoire
#                      sauf avec --source-only).
#   --sortie D         dossier de l'ELF produit (défaut /tmp/opencode/moteur_complet).
#   --source-only      régénorer seulement compilateur/moteur_complet.rose.
#   --shards K         front-end en K shards parallèles (même ELF au bit près,
#                      3 à 5 fois plus rapide ; exige un C0 moteur complet).
#   --par P            shards simultanés (défaut 2).
#   --memoire M        plafond mémoire par shard (défaut 2G).
#   --reference R.rir  RIR monolithique pour le garde-fou (sinon généré et
#                      gardé en cache une seule fois).
#
# Code de sortie : 0 si la composition est vérifiée et l'ELF a le magic
# ELF64 aarch64 attendu, 1 sinon.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
C0=""
OUT="/tmp/opencode/moteur_complet"
SOURCE_ONLY=0
FORCER=0
SHARDS=0
PAR=2
MEMOIRE=2G
REFERENCE=""
while [[ $# -gt 0 ]]; do
  case "$1" in
    --compilateur) C0="${2:-}"; shift 2 ;;
    --sortie) OUT="${2:-}"; shift 2 ;;
    --source-only) SOURCE_ONLY=1; shift ;;
    --force) FORCER=1; shift ;;
    --shards) SHARDS="${2:-2}"; shift 2 ;;
    --par) PAR="${2:-2}"; shift 2 ;;
    --memoire) MEMOIRE="${2:-2G}"; shift 2 ;;
    --reference) REFERENCE="${2:-}"; shift 2 ;;
    -h|--help) sed -n '2,26p' "${BASH_SOURCE[0]}"; exit 0 ;;
    -*) echo "OPTION INCONNUE : $1" >&2; exit 1 ;;
    *) break ;;
  esac
done
if [[ $SOURCE_ONLY -eq 0 && ( -z "$C0" || ! -x "$C0" ) ]]; then
  echo "ERREUR : --compilateur doit désigner un ELF exécutable" >&2
  exit 1
fi

DEST="$ROOT/compilateur/moteur_complet.rose"
# GARDE-FOU (mesuré 07/12/2026) : moteur_complet.rose est la source
# AUTORITATIVE, éditée à la main ; la recomposition depuis les modules produit
# un fichier INVALIDE (14 803 lignes au lieu de 27 531, imports non résolus).
# Sans --force on n'écrase donc jamais un fichier existant : on écrit à côté.
if [[ -f "$DEST" && $FORCER -eq 0 ]]; then
  DEST="$ROOT/compilateur/moteur_complet.genere.rose"
  echo "GARDE-FOU : moteur_complet.rose existe et est autoritatif ; écriture dans $(basename "$DEST") (--force pour écraser)." >&2
fi
mkdir -p "$OUT" || exit 1

# ── Composition déterministe (lecture seule des modules) ──────────────
python3 - "$ROOT" "$DEST" <<'PYEOF'
import pathlib, re, sys
from pathlib import Path

root = pathlib.Path(sys.argv[1])
dest = pathlib.Path(sys.argv[2])
comp = root / 'compilateur'

def trouver(nom):
    """Module Rose : d'abord ici, puis dans les worktrees frères."""
    local = comp / nom
    if local.is_file():
        return local
    base = root.parent
    for d in sorted(base.glob('horde_*')):
        c = d / 'compilateur' / nom
        if c.is_file():
            return c
    return None

MODULES = [
    'lecteur_source.rose',    # source -> RIR (inclut le front-end complet)
    'lecteur_bud.rose',       # manifestes .bud -> paires cle=valeur ( Rose pur )
    'interpreteur_rir.rose',  # RIR -> exécution
    'moteur_valeurs.rose',    # représentation taguée des valeurs
    'moteur_ops.rose',        # 20 opérations + repli bigint décimal
    'bigint_rose.rose',       # bigint base 10^9 + Karatsuba
    'gc_rose.rose',           # allocation / récupération en Rose pur
    'tables_rose.rose',       # tables à hachage persistantes
    'chaine_rose.rose',       # rope AVL immuable
    'unicode_rose.rose',      # UTF-8 1..4 octets + NFC élémentaire
    'ffi_rose.rose',          # table de symboles natives
    'ffi_syscalls.rose',      # appels système (horloge, fichiers)
    'repl_rose.rose',         # console interactive
]
OPTIONNELS = ['cli_rose.rose']  # module encore en cours d'écriture

def lire(nom):
    p = trouver(nom)
    return (p, p.read_text(encoding='utf-8')) if p else (None, None)

def fin_fonction(lignes, debut):
    prof = 0
    for i in range(debut, len(lignes)):
        prof += lignes[i].count('{') - lignes[i].count('}')
        if prof == 0 and i > debut:
            return i
    raise SystemExit('fin de fonction introuvable : ' + lignes[debut])

def extraire_fonctions(txt, prefixe, exclues=()):
    """Ne garde que les blocs `fn <prefixe>...` de niveau supérieur."""
    lignes = txt.splitlines()
    blocs = []
    i = 0
    while i < len(lignes):
        m = re.match(r'^fn\s+(\w+)', lignes[i])
        if m and m.group(1).startswith(prefixe) and m.group(1) not in exclues:
            j = fin_fonction(lignes, i)
            blocs.append('\n'.join(lignes[i:j + 1]))
            i = j + 1
        else:
            i += 1
    if not blocs:
        raise SystemExit('aucune fonction ' + prefixe + ' extraite')
    return '\n\n'.join(blocs)

def prefixer(txt, prefixe):
    """Renomme TOUTES les fonctions définies (définitions et appels)."""
    noms = sorted({m.group(1) for m in re.finditer(r'^fn\s+(\w+)', txt, re.M)},
                  key=len, reverse=True)
    if not noms:
        raise SystemExit('aucune fonction à préfixer')
    pat = re.compile(r'\b(' + '|'.join(re.escape(n) for n in noms) + r')\b(?=\s*\()')
    return pat.sub(lambda m: prefixe + m.group(1), txt)

def sans_main(txt, debut, fin):
    """Retire TOUTES les lignes entre les deux marqueurs (inclus)."""
    lignes = txt.splitlines()
    d = next((i for i, l in enumerate(lignes) if debut in l), None)
    f = next((i for i, l in enumerate(lignes) if i > d and fin in l), None) if d is not None else None
    if d is None or f is None:
        raise SystemExit('marqueurs de main introuvables : ' + debut)
    return '\n'.join(lignes[:d] + lignes[f + 1:])

morceaux = []
entetes = []
present = []
for nom in MODULES + OPTIONNELS:
    p, txt = lire(nom)
    if txt is None:
        if nom in OPTIONNELS:
            continue
        raise SystemExit('MODULE MANQUANT : ' + nom)
    present.append(nom)
    entetes.append('#   ' + nom + '  (' + str(p) + ')')
    if nom == 'lecteur_source.rose':
        # Son point d'entrée autonome est TOUJOURS en fin de fichier.
        lignes = txt.splitlines()
        d = next(i for i, l in enumerate(lignes)
                 if '# Exécution en ligne de commande' in l)
        txt = '\n'.join(lignes[:d])
        txt = prefixer(txt, 'lsrc_')
    elif nom == 'interpreteur_rir.rose':
        m = next(i for i, l in enumerate(txt.splitlines())
                 if "Point d'entrée" in l)
        txt = '\n'.join(txt.splitlines()[:m])
    elif nom == 'repl_rose.rose':
        txt = sans_main(txt, '# ─── BEGIN REP_MAIN', '# ─── END REP_MAIN')
    elif nom == 'cli_rose.rose':
        # Module MONOLITHIQUE généré : 393 fonctions dupliquent le front-end
        # et le backend déjà présents. On n'importe que la couche CLI
        # (15 fn cli_*), en écartant cli_rir_du (double du lecteur_source).
        txt = extraire_fonctions(txt, 'cli_', ('cli_rir_du',))
    morceaux.append('# ── module : ' + nom + ' ──\n' + txt.rstrip() + '\n')

# Pilote : préférer la copie DURABLE dans le dépôt (compilateur/sources/) ;
# /tmp/opencode est volatil (effacé au redémarrage) et sa version peut être
# périmée — c'est ce qui a réintroduit le bug slot_gidx lors d'une
# régénération (mesuré 06/12). Le fallback reste /tmp pour compatibilité.
_pilote_durable = Path(__file__).resolve().parent.parent / 'compilateur' / 'sources' / 'point_entree_complet.txt'
_pilote_tmp = Path('/tmp/opencode/point_entree_complet.txt')
if _pilote_durable.is_file():
    pilote = _pilote_durable.read_text(encoding='utf-8')
else:
    pilote = _pilote_tmp.read_text(encoding='utf-8')

head = '\n'.join([
    '# moteur_complet.rose — assemblage J6.7 (GÉNÉRÉ, ne pas éditer à la main).',
    '# Généré par scripts/build_moteur_sans_rust.sh. modules composés :',
] + entetes + [
    '#',
    '# Un seul point d\'entrée : lecture, vérification, compilation RIR,',
    '# exécution du RIR, affichage. Aucun appel à un binaire moteur externe.',
    '',
])
dest.write_text(head + '\n\n'.join(morceaux) + '\n' + pilote, encoding='utf-8')
txt = dest.read_text(encoding='utf-8')
print('MODULES : ' + ', '.join(present))
print('SOURCE  : ' + dest.name + ' — ' + str(len(txt.splitlines())) + ' lignes, ' + str(len(txt.encode())) + ' octets')
PYEOF
rc=$?
[[ $rc -eq 0 ]] || exit $rc

if [[ $SOURCE_ONLY -eq 1 ]]; then
  echo "SOURCE ONLY : $DEST"
  exit 0
fi

C0="$(realpath "$C0")"
ELF="$OUT/moteur_complet.elf"

# ── Cache de build (clé = source composée + binaire C0) ─────────────────────
# Un rebuild sans changement était repayé en entier (mesuré 07/12 : le chemin
# de compilation n'utilise pas le cache RIR du runtime, 150 s sans effet).
# Ici on réutilise l'ELF identique déjà produit. Désactiver : ROSE_BUILD_CACHE=0.
CACHE_DIR="${ROSE_BUILD_CACHE:-$HOME/.cache/rose-build}"
CLE=""
if [[ "${ROSE_BUILD_CACHE:-1}" != "0" ]]; then
  CLE="$(sha256sum "$DEST" "$C0" | sha256sum | cut -d' ' -f1)"
  if [[ -f "$CACHE_DIR/$CLE.elf" ]]; then
    cp "$CACHE_DIR/$CLE.elf" "$ELF" && chmod 755 "$ELF"
    echo "CACHE : $ELF (hit $CLE)"
    exit 0
  fi
fi

: > "$ELF"
if [[ $SHARDS -gt 1 ]]; then
  # Front-end parallèle par shards (scripts/build_shards.sh) : même ELF au
  # bit près (vérifié 09/12), mais 3 à 5 fois plus rapide. Exige un C0
  # exposant `rir` et `aot-rir` (le moteur complet ; le C0 restreint ne les a pas).
  if ! "$C0" aide 2>/dev/null | grep -q 'rir prog.rose'; then
    echo "ECHEC : --shards exige un C0 exposant la commande rir (moteur complet)" >&2
    exit 1
  fi
  REF_ARGS=()
  if [[ -n "$REFERENCE" && -f "$REFERENCE" ]]; then
    REF_ARGS=(--reference "$REFERENCE")
  else
    # Garde-fou sans référence fournie : en générer une et la garder en cache
    # (premier build monolithique payé une fois, réutilisé ensuite).
    REF="$OUT/ref_$(sha256sum "$DEST" | cut -d' ' -f1).rir"
    if [[ ! -s "$REF" ]]; then
      echo "GARDE-FOU : génération du RIR de référence (une seule fois) ..."
      "$C0" rir "$DEST" > "$REF" 2> "$OUT/reference.err" || { echo "ECHEC de la référence" >&2; exit 1; }
    fi
    REF_ARGS=(--reference "$REF")
  fi
  bash "$ROOT/scripts/build_shards.sh" --c0 "$C0" --source "$DEST" --sortie "$ELF" \
    --shards "$SHARDS" --par "$PAR" --memoire "$MEMOIRE" "${REF_ARGS[@]}"
else
  ( cd "$OUT" && "$C0" "$DEST" > "$ELF" 2> "$OUT/moteur_complet.err" )
fi 
rc=$?
magic="$(od -An -tx1 -N4 "$ELF" 2>/dev/null | tr -d ' \n')"
machine="$(od -An -tu2 -j18 -N2 "$ELF" 2>/dev/null | tr -d ' \n')"
if [[ $rc -ne 0 || "$magic" != "7f454c46" || "$machine" != "183" ]]; then
  echo "ECHEC : rc=$rc magic=$magic machine=$machine" >&2
  head -n 5 "$OUT/moteur_complet.err" >&2
  exit 1
fi
chmod 755 "$ELF"
if [[ -n "$CLE" ]]; then
  mkdir -p "$CACHE_DIR" && cp "$ELF" "$CACHE_DIR/$CLE.elf" && echo "CACHE : enregistré $CLE"
fi
echo "ELF : $ELF ($(stat -c%s "$ELF") octets, ELF aarch64 machine=$machine)"
exit 0
