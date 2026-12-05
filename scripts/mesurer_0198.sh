#!/bin/bash
# Mesures front-end + primitives, avant/apres. Un seul moteur par appel.
set -u
E=${1:-/tmp/opencode/rose-0198-fix/patched.elf}
[ -x "$E" ] || { echo "moteur absent: $E"; exit 2; }

ms() { local t0 t1; t0=$(date +%s%N); "$E" run "$1" >/dev/null 2>&1; t1=$(date +%s%N); echo $(( (t1-t0)/1000000 )); }

# generation des sources de bench
python3 - <<'PY'
for n in (1100,2200,4400,8800):
    open(f"bench_{n}.rose","w").write("\n".join(f"$v = {i}" for i in range(n))+"\necrire_bytes(\"/dev/stdout\",\"ok\\n\")\n")
PY

echo "front-end 1100 stmts = $(ms bench_1100.rose) ms"
echo "front-end 2200 stmts = $(ms bench_2200.rose) ms"
echo "front-end 4400 stmts = $(ms bench_4400.rose) ms"
echo "front-end 8800 stmts = $(ms bench_8800.rose) ms"

# primitives : liste seq + lecture
cat > p_list.rose <<'EOF'
$l = [""]
$j = 0
tant_que ($j < 4000) { joindre($l, "v" + chaine($j)); $j = $j + 1 }
$s = 0
$k = 1
tant_que ($k <= longueur($l)) { $s = $s + longueur($l[$k]); $k = $k + 1 }
ecrire_bytes("/dev/stdout", "s=" + chaine($s) + "\n")
EOF
echo "liste N=4000 (append+lecture) = $(ms p_list.rose) ms"

# table
cat > p_tab.rose <<'EOF'
$t = table()
$i = 0
tant_que ($i < 4000) { inserer($t, "k" + chaine($i), $i); $i = $i + 1 }
$s = 0
$i = 0
tant_que ($i < 4000) { $s = $s + $t["k" + chaine($i)]; $i = $i + 1 }
ecrire_bytes("/dev/stdout", "s=" + chaine($s) + "\n")
EOF
echo "table N=4000 (inserer+lecture) = $(ms p_tab.rose) ms"
