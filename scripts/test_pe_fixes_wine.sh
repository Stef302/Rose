#!/usr/bin/env bash
# test_pe_fixes_wine.sh — régression réelle des fixes du émetteur PE x64.
#
# Chaque harness est émis par emetteur_pe_x64.elf puis exécuté sous Wine
# (qemu-x86_64-static + amd64 Wine). Les sorties stdout sont comparées à la
# lettre près aux valeurs attendues de l'oracle ELF. Ce script est une preuve
# d'exécution réelle : il échoue si une sortie ou un code de retour diverge.
#
# Prérequis :
#   - emetteur_pe_x64.elf compilé depuis compilateur/emetteur_pe_x64.rose
#     (ou ROSE_EMIT fourni, ou C0 fix25 pour le recompiler ici) ;
#   - .preuve_exec_win/wine-amd64 (Wine amd64) ;
#   - WINEPREFIX par défaut /tmp/opencode/wine85p (ou fourni par env).
#
# Couvre les défauts mesurés sous Wine :
#   1. lire_texte : ncp réel (13 pour « >> "Bonjour"\n ») au lieu du 1 issue
#      du retour de CloseHandle ;
#   2. idx sur chaîne : sous_chaine(s, i, i+1) rend le caractère et ordre rend
#      son code réel (62 pour '>') au lieu d'une sous-chaine vide ;
#   3. afficher : op compilé terminé par un saut de ligne comme l'ELF ;
#   4. chaine(entier négatif) : -20 et non -18446744073709551596 ;
#   5. abs / pgcd / type_de réellement routés sur les valeurs taguées PE.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WINROOT="$ROOT/.preuve_exec_win/wine-amd64"
WINEPREFIX="${WINEPREFIX:-/tmp/opencode/wine85p}"
C0="${ROSE_C0:-/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf}"
EMIT="${ROSE_EMIT:-}"
WORK="$(mktemp -d /tmp/opencode/pe_fix_test.XXXXXX)"
trap 'rm -rf "$WORK"' EXIT

fail() { echo "ECHEC : $*" >&2; exit 1; }

[[ -x "$WINROOT/usr/lib/wine/wine64" ]] || fail "Wine amd64 absent dans $WINROOT"
[[ -d "$WINEPREFIX/drive_c" ]] || fail "WINEPREFIX invalide : $WINEPREFIX"

if [[ -z "$EMIT" ]]; then
  EMIT="$WORK/emetteur_pe_x64.elf"
  [[ -x "$C0" ]] || fail "C0 fix25 introuvable : $C0"
  "$C0" rir "$ROOT/compilateur/emetteur_pe_x64.rose" > "$WORK/emitter.rir" 2> "$WORK/emitter.rir.err"
  "$C0" aot-rir "$WORK/emitter.rir" -o "$EMIT" 2> "$WORK/emitter.aot.err"
  chmod +x "$EMIT"
fi
[[ -x "$EMIT" ]] || fail "émetteur PE x64 introuvable : $EMIT"

export QEMU_LD_PREFIX="$WINROOT"
export WINEPREFIX
export WINEDEBUG=-all

run_wine() {
  timeout 50 qemu-x86_64-static -L "$QEMU_LD_PREFIX" \
    "$QEMU_LD_PREFIX/usr/lib/wine/wine64" "$@"
}

# Entrée réel du harness : source `>> "Bonjour"\n` = 13 octets, 13 points de code.
printf '>> "Bonjour"\n' > "$WINEPREFIX/drive_c/pe_fix_input.rose"

cat > "$WORK/strprim.rir" <<'EOF'
rir
fonction $principal
  retour vide
  n_slots 10
  noms [0]s [1]i0 [2]o0 [3]i1 [4]o1 [5]n [6]sub2 [7]x [8]y [9]z
  ops
    0000 affect_ast slot 0 = (app lire_texte (app argument (n 1)))
    0001 affect slot 5 = (app longueur slot 0)
    0002 afficher_abstrait slot 5
    0003 affect_ast slot 1 = (idx slot 0 (n 0))
    0004 afficher_abstrait slot 1
    0005 affect_ast slot 2 = (app ordre slot 1)
    0006 afficher_abstrait slot 2
    0007 affect_ast slot 3 = (idx slot 0 (n 1))
    0008 afficher_abstrait slot 3
    0009 affect slot 4 = (app ordre slot 3)
    0010 afficher_abstrait slot 4
    0011 affect_ast slot 6 = (app sous_chaine slot 0 (n 0) (n 2))
    0012 afficher_abstrait slot 6
EOF

cat > "$WORK/negarith.rir" <<'EOF'
rir
fonction $principal
  retour vide
  n_slots 4
  noms [0]a [1]b [2]c [3]s
  ops
    0000 affect slot 0 = (bin * (n 3) (n 5))
    0001 afficher_abstrait slot 0
    0002 affect slot 1 = (bin * (n 7) (n 5))
    0003 afficher_abstrait slot 1
    0004 affect slot 2 = (bin - slot 0 slot 1)
    0005 afficher_abstrait slot 2
    0006 affect_ast slot 3 = (app chaine slot 2)
    0007 afficher_abstrait slot 3
    0008 afficher (bin - (bin * (n 3) (n 5)) (bin * (n 7) (n 5)))
EOF

cat > "$WORK/prims.rir" <<'EOF'
rir
fonction $principal
  retour vide
  n_slots 1
  noms [0]x
  ops
    0000 afficher (app abs (n -5))
    0001 afficher (app abs (n 7))
    0002 afficher (app pgcd (n 12) (n 8))
    0003 afficher (app pgcd (n -12) (n 18))
    0004 afficher (app pgcd (n 0) (n 9))
    0005 afficher (app type_de (s "x"))
    0006 afficher (app type_de (n 3))
    0007 afficher (app type_de (lst (s "a")))
    0008 afficher (app type_de (app table))
    0009 afficher (app type_de (b vraie))
EOF

cat > "$WORK/printtest.rir" <<'EOF'
rir
fonction showh
  param v chaine
  retour entier
  n_slots 2
  noms [0]v [1]s
  ops
    0000 afficher_abstrait slot 0
    0001 retour_abstrait entier 0
fonction $principal
  retour vide
  n_slots 3
  noms [0]a [1]r [2]b
  ops
    0000 affect_ast slot 0 = (s "X-AST")
    0001 expr (appel_rir showh (v a))
    0002 afficher (s "X-HEAD")
EOF

run_and_check() {
  local name="$1" rir="$2" expected="$3"
  local exe="$WORK/$name.exe"
  "$EMIT" "$rir" > "$exe" 2> "$WORK/$name.emit.err"
  [[ -s "$exe" ]] || fail "$name : émetteur n'a produit aucun PE ($WORK/$name.emit.err)"

  local out="$WORK/$name.out" err="$WORK/$name.err"
  set +e
  run_wine "$exe" verif 'C:\pe_fix_input.rose' > "$out" 2> "$err"
  local rc=$?
  set -e
  [[ $rc -eq 0 ]] || fail "$name : Wine rc=$rc (stderr : $(tail -3 "$err"))"

  printf '%s' "$expected" > "$WORK/$name.expected"
  if ! cmp -s "$WORK/$name.expected" "$out"; then
    fail "$name : sortie divergente — attendu [$(cat "$WORK/$name.expected" | tr '\n' '|')], obtenu [$(cat "$out" | tr '\n' '|')]"
  fi
  echo "OK $name : $(wc -c < "$out") octets exacts"
}

expected_str=$'13\n>\n62\n>\n62\n>>\n'
run_and_check strprim "$WORK/strprim.rir" "$expected_str"

expected_neg=$'15\n35\n-20\n-20\n-20\n'
run_and_check negarith "$WORK/negarith.rir" "$expected_neg"

expected_prims=$'5\n7\n4\n6\n9\nchaine\nentier\nliste\ntable\nbooleen\n'
run_and_check prims "$WORK/prims.rir" "$expected_prims"

expected_print=$'X-AST\nX-HEAD\n'
run_and_check printtest "$WORK/printtest.rir" "$expected_print"

echo "RESULTAT: OK — tous les fixes PE sont prouvés sous Wine"
