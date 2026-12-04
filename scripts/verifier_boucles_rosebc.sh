#!/bin/bash
# Vérifie que le moteur patché sérialise et exécute correctement les boucles.
set -u
cd "$(mktemp -d /tmp/opencode/boucles.XXXXXX)"
E=${1:-./moteur_complet.elf}
if [ ! -x "$E" ]; then echo "usage: $0 CHEMIN_DU_MOTEUR_ELF"; exit 2; fi
E="$(realpath "$E")"
fail=0
ok=0

check() {
  local nom="$1" attendu="$2" obtenu="$3"
  if [ "$attendu" = "$obtenu" ]; then
    ok=$((ok+1)); echo "  OK   $nom"
  else
    fail=$((fail+1)); echo "  FAIL $nom : attendu [$attendu] obtenu [$obtenu]"
  fi
}

# 1. boucle simple 3 tours
cat > t_loop.rose <<'EOF'
$i = 0
tant_que ($i < 3) {
  ecrire_bytes("/dev/stdout", "i=" + chaine($i) + "\n")
  $i = $i + 1
}
EOF
"$E" bc t_loop.rose -o t_loop.bc >/dev/null 2>&1
r=$("$E" rvm t_loop.bc 2>&1 | tr '\n' ' ')
check "boucle 3 tours" "i=0 i=1 i=2 " "$r"

# 2. boucle 0 tour
cat > t_zero.rose <<'EOF'
$i = 10
tant_que ($i < 3) {
  ecrire_bytes("/dev/stdout", "JAMAIS\n")
  $i = $i + 1
}
ecrire_bytes("/dev/stdout", "fin\n")
EOF
"$E" bc t_zero.rose -o t_zero.bc >/dev/null 2>&1
r=$("$E" rvm t_zero.bc 2>&1 | tr '\n' ' ')
check "boucle 0 tour" "fin " "$r"

# 3. accumulation dans la boucle
cat > t_sum.rose <<'EOF'
$i = 1
$s = 0
tant_que ($i <= 5) {
  $s = $s + $i
  $i = $i + 1
}
ecrire_bytes("/dev/stdout", "s=" + chaine($s) + "\n")
EOF
"$E" bc t_sum.rose -o t_sum.bc >/dev/null 2>&1
r=$("$E" rvm t_sum.bc 2>&1 | tr '\n' ' ')
check "somme 1..5" "s=15 " "$r"

# 4. boucles imbriquees
cat > t_nest.rose <<'EOF'
$i = 0
$n = 0
tant_que ($i < 3) {
  $j = 0
  tant_que ($j < 2) {
    $n = $n + 1
    $j = $j + 1
  }
  $i = $i + 1
}
ecrire_bytes("/dev/stdout", "n=" + chaine($n) + "\n")
EOF
"$E" bc t_nest.rose -o t_nest.bc >/dev/null 2>&1
r=$("$E" rvm t_nest.bc 2>&1 | tr '\n' ' ')
check "imbriquees 3x2" "n=6 " "$r"

# 5. si sans boucle
cat > t_si.rose <<'EOF'
$x = 5
si ($x > 3) {
  ecrire_bytes("/dev/stdout", "grand\n")
}
ecrire_bytes("/dev/stdout", "apres\n")
EOF
"$E" bc t_si.rose -o t_si.bc >/dev/null 2>&1
r=$("$E" rvm t_si.bc 2>&1 | tr '\n' ' ')
check "si vrai" "grand apres " "$r"

# 6. programme sans boucle (non-regression)
cat > t_flat.rose <<'EOF'
ecrire_bytes("/dev/stdout", "A\n")
ecrire_bytes("/dev/stdout", "B\n")
ecrire_bytes("/dev/stdout", "C\n")
EOF
"$E" bc t_flat.rose -o t_flat.bc >/dev/null 2>&1
r=$("$E" rvm t_flat.bc 2>&1 | tr '\n' ' ')
check "sans boucle" "A B C " "$r"

echo
echo "RESULTAT ok=$ok fail=$fail"
[ "$fail" -eq 0 ] && exit 0 || exit 1
