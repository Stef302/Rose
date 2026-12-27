#!/usr/bin/env bash
# Vérifie les cas d'audit Rose 0.1.98 contre des valeurs exactes.
# Usage : scripts/verifier_audit_0199.sh /chemin/vers/moteur.elf
set -u

M="${1:-}"
if [[ -z "$M" || ! -x "$M" ]]; then
  echo "Usage : $0 /chemin/vers/moteur.elf" >&2
  exit 2
fi

tmp=$(mktemp -d /tmp/opencode/audit_0199_XXXXXX)
trap 'rm -rf "$tmp"' EXIT
failures=0
checks=0

run_case() {
  local name="$1" expected="$2" rc_expected="$3"
  shift 3
  local src="$tmp/$name.rose"
  local out="$tmp/$name.out"
  printf '%s\n' "$@" > "$src"
  set +e
  timeout 40 "$M" "$src" > "$out" 2>&1
  local rc=$?
  set -e
  local got
  got=$(tr -d '\r' < "$out")
  checks=$((checks + 1))
  if [[ "$rc" != "$rc_expected" || "$got" != "$expected" ]]; then
    printf 'ECHEC %-24s rc=%s attendu=%s obtenu=%s\n' "$name" "$rc" "$rc_expected" "$got"
    failures=$((failures + 1))
  else
    printf 'OK     %-24s %s\n' "$name" "$got"
  fi
}

run_case int_overflow '1152921504606846976' 0 \
  '$a=576460752303423488' \
  '$c=$a+$a' \
  '>> chaine($c)'

run_case int_sub_overflow '-1152921504606846976' 0 \
  '$a=0-576460752303423488' \
  '$c=$a+$a' \
  '>> chaine($c)'

run_case somme_boucle '1500000000000000000' 0 \
  '$s=0' \
  '$k=0' \
  'tant_que ($k<5){' \
  ' $s=$s+300000000000000000' \
  ' $k=$k+1' \
  '}' \
  '>> chaine($s)'

run_case fraction_overflow '28737777781/1000000000' 0 \
  '$a=826888889/50000000' \
  '$b=0-12200000001/1000000000' \
  '$d=$a-$b' \
  '>> chaine($d)'

run_case int_mul_grand '332306998946228968225951765070086144' 0 \
  '$a=1817407548994745117551' \
  '$b=182847100737463127253' \
  '>> chaine($a*$b)'

run_case div0 'Rose : erreur - division par zero' 1 \
  '>> 1/0'

run_case mod0 'Rose : erreur - division par zero' 1 \
  '>> 5%0'

run_case param_mod '2' 0 \
  'fn f(v){' \
  ' retour v % 3' \
  '}' \
  '>> f(8)'

run_case decimal_long 'vrai' 0 \
  '>> chaine(0.1+0.2==0.3)'

printf '\nAudit : %s vérification(s), %s échec(s)\n' "$checks" "$failures"
[[ "$failures" -eq 0 ]]