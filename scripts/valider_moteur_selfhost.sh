#!/usr/bin/env bash
# valider_fix6.sh — validation complète du moteur fix6 (CORR6 + CORR11)
# Usage : bash valider_fix6.sh MOTEUR.elf
set -u
MOTEUR="${1:?moteur requis}"
OUT="$(mktemp -d /tmp/opencode/valfix6.XXXXXX)"
PASS=0; FAIL=0
ok(){ echo "✓ $1"; PASS=$((PASS+1)); }
ko(){ echo "✗ $1"; FAIL=$((FAIL+1)); }
run(){ qemu-aarch64-static "$MOTEUR" "$@" 2>&1; }

file "$MOTEUR" | grep -q 'ELF 64-bit LSB executable, ARM aarch64' \
  && ok "ELF64 aarch64 valide" || ko "ELF invalide : $(file "$MOTEUR")"

# 1. base
printf '>> 42\n' > "$OUT/t_base.rose"
[ "$(run run "$OUT/t_base.rose")" = "42" ] && ok "t_base → 42" || ko "t_base"

# 2. fib simple
printf 'fn fib($n: entier) -> entier {\n  si ($n < 2) { retour $n }\n  retour fib($n - 1) + fib($n - 2)\n}\n>> fib(15)\n' > "$OUT/t_fib.rose"
[ "$(run run "$OUT/t_fib.rose")" = "610" ] && ok "t_fib → 610" || ko "t_fib"

# 3. CORR6 : collision global/paramètre
cat > "$OUT/t_coll.rose" <<'ROSE'
$n = 5
fn fib($n: entier) -> entier {
  si ($n < 2) { retour $n }
  retour fib($n - 1) + fib($n - 2)
}
fn carre($n: entier) -> entier { retour $n * $n }
fn somme($a: entier, $b: entier) -> entier { retour $a + $b }
>> "fib=" + chaine(fib(15))
>> "carre=" + chaine(carre(5))
>> "somme=" + chaine(somme($n - 4, 2))
ROSE
got="$(run run "$OUT/t_coll.rose")"
if [ "$got" = "fib=610
carre=25
somme=3" ]; then ok "CORR6 collision → fib=610 carre=25 somme=3"; else ko "CORR6 collision : [$got]"; fi

# 4. CORR11 : comp d'une source accentuée
printf '>> "café — test"\n' > "$OUT/t_acc.rose"
( cd "$OUT" && qemu-aarch64-static "$MOTEUR" comp t_acc.rose -o t_acc.elf >/dev/null 2>&1 )
chmod +x "$OUT/t_acc.elf" 2>/dev/null
[ "$(qemu-aarch64-static "$OUT/t_acc.elf" 2>&1)" = "café — test" ] \
  && ok "CORR11 comp accentuée → café — test" || ko "CORR11 comp accentuée : [$(qemu-aarch64-static "$OUT/t_acc.elf" 2>&1)]"

# 5. CORR11 : comp de la collision (source accentuée)
( cd "$OUT" && qemu-aarch64-static "$MOTEUR" comp t_coll.rose -o t_coll.elf >/dev/null 2>&1 )
chmod +x "$OUT/t_coll.elf" 2>/dev/null
got2="$(qemu-aarch64-static "$OUT/t_coll.elf" 2>&1)"
if [ "$got2" = "fib=610
carre=25
somme=3" ]; then ok "CORR11 comp collision → fib=610 carre=25 somme=3"; else ko "CORR11 comp collision : [$got2]"; fi

# 6. type/liste (gaps comblés)
printf '>> type(3)\n>> longueur([1, 2])\n' > "$OUT/t_liste.rose"
got3="$(run run "$OUT/t_liste.rose")"
if [ "$got3" = "entier
2" ]; then ok "gaps : type(3)=entier, longueur([1,2])=2"; else ko "gaps : [$got3]"; fi

# 7. CORR12 : `div` entier dans une fonction typée (plancher, pas rationnel)
cat > "$OUT/t_div.rose" <<'ROSE'
fn half($x: entier) -> entier { retour $x div 2 }
fn quotient($a: entier, $b: entier) -> entier { retour $a div $b }
>> "half(7)=" + chaine(half(7))
>> "half(-5)=" + chaine(half(0 - 5))
>> "quotient(7,2)=" + chaine(quotient(7, 2))
>> "quotient(7,0-2)=" + chaine(quotient(7, 0 - 2))
>> "const_div=" + chaine(7 div 2)
ROSE
got4="$(run run "$OUT/t_div.rose")"
if [ "$got4" = "half(7)=3
half(-5)=-3
quotient(7,2)=3
quotient(7,0-2)=-4
const_div=3" ]; then ok "CORR12 div entier → half(7)=3, half(-5)=-3, quotients planchés"; else ko "CORR12 div entier : [$got4]"; fi

echo "── RÉSULTAT fix6 : $PASS OK, $FAIL KO ──"
rm -rf "$OUT"
exit $((FAIL>0))
