#!/usr/bin/env bash
# mesures perf Rose 0.1.98 vs C — reproduction des chiffres de
# rose/docs/PERF_C_NATIVE_0198.md
#
# Usage : scripts/mesure-perf-c-0198.sh [dossier-de-sortie]
#   défaut : $HOME/.local/share/opencode/rose-release-0198-build/perf-c
#
# Prérequis : rose/target/release/moteur.elf (binaire mesuré),
#             gcc, python3, systemd-run --user.
#
# IMPORTANT — pourquoi `temps()` figure dans chaque charge :
#   `moteur.elf run` mémoïse la SORTIE COMPLÈTE du programme, clé = source +
#   arguments (moteur_complet.rose, mc_trace_eligible ligne 19467, usage
#   ligne 26495). Un second lancement identique rend en ~1 ms SANS exécuter
#   la boucle. La présence de `temps()` dans le RIR rend le programme
#   NON éligible au cache, donc chaque lancement mesure la vraie
#   interprétation. Sans ce garde-fou les chiffres Rose sont divisés par ~1000.
set -u

OUT="${1:-$HOME/.local/share/opencode/rose-release-0198-build/perf-c}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
MOTEUR="$ROOT/rose/target/release/moteur.elf"

if [ ! -x "$MOTEUR" ]; then
  echo "moteur.elf introuvable : $MOTEUR" >&2
  exit 1
fi
mkdir -p "$OUT"
cd "$OUT" || exit 1

echo "== binaire mesuré =="
sha256sum "$MOTEUR"
"$MOTEUR" --version
gcc --version | head -1
uname -m
date -u +"date UTC : %Y-%m-%dT%H:%M:%SZ"

# ── Charges Rose (toutes protégées du cache par temps()) ────────────────────
cat > lh.rose <<'EOF'
$seed = temps()
$c = 0
pour $i de 1 vers 400000 { $c = $c + ($i % 3) }
>> $c + 0 * $seed
EOF

cat > sh.rose <<'EOF'
$seed = temps()
$h = 0
$s = "abcdefghij"
pour $i de 1 vers 100000 { $h = $h + ordre(sous_chaine($s, 0, 1)) + longueur($s) + ($i % 7) }
>> $h + 0 * $seed
EOF

# Étape 3 — coût de la représentation taguée (même boucle, 3 types).
# N=50000 : au-delà, la concaténation décimale (O(n²) mémoire) est tuée
# par MemoryMax=2G. Les trois charges terminent ici.
cat > tagi.rose <<'EOF'
$seed = temps()
$c = 0
pour $i de 1 vers 50000 { $c = $c + ($i % 3) }
>> $c + 0 * $seed
EOF

cat > tagr.rose <<'EOF'
$seed = temps()
$c = 0 / 1
pour $i de 1 vers 50000 { $c = $c + ($i % 3) / 1 }
>> $c + 0 * $seed
EOF

cat > tagb.rose <<'EOF'
$seed = temps()
$c = "0"
pour $i de 1 vers 50000 { $c = $c + chaine($i % 3) }
>> longueur($c) + 0 * $seed
EOF

# ── Équivalents C (mêmes algorithmes, mêmes sorties, gcc -O2) ───────────────
cat > lh.c <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void) {
  volatile long seed = (long)time(NULL);
  long c = 0;
  for (long i = 1; i < 400000; i++) c = c + (i % 3);
  printf("%ld\n", c + 0 * seed);
  return 0;
}
EOF

cat > sh.c <<'EOF'
#include <stdio.h>
#include <string.h>
#include <time.h>
int main(void) {
  volatile long seed = (long)time(NULL);
  const char *s = "abcdefghij";
  long slen = (long)strlen(s);
  long h = 0;
  for (long i = 1; i < 100000; i++) h = h + (long)(unsigned char)s[0] + slen + (i % 7);
  printf("%ld\n", h + 0 * seed);
  return 0;
}
EOF

gcc -O2 -o lh.c.bin lh.c
gcc -O2 -o sh.c.bin sh.c

echo "== vérification des sorties =="
echo "Rose lh : $("$MOTEUR" run lh.rose)"
echo "C    lh : $(./lh.c.bin)"
echo "Rose sh : $("$MOTEUR" run sh.rose)"
echo "C    sh : $(./sh.c.bin)"

# ── Protocole : 5 séries entrelacées Rose/C, médianes, sous systemd-run ────
cat > hr.py <<'PY'
import subprocess, sys, time, statistics, os
MOTEUR = os.environ["MOTEUR"]
LIM = ["systemd-run","--user","--scope","-q","-p","MemoryMax=2G",
       "-p","MemorySwapMax=0","-p","CPUQuota=100%"]
def run(cmd):
    t0 = time.perf_counter()
    p = subprocess.run(LIM + cmd, capture_output=True, timeout=600)
    return time.perf_counter() - t0, p.returncode, p.stdout.decode().strip()
def series(name, rc_, cc, k=5):
    rows = []
    for i in range(k):
        for lang, cmd in (("rose", rc_), ("c", cc)):
            dt, rc, out = run(cmd)
            rows.append((lang, dt, rc, out))
            print(f"{name},{lang},{i+1},{dt:.6f},{rc},{out}", flush=True)
    med = {l: statistics.median([r[1] for r in rows if r[0]==l]) for l in ("rose","c")}
    print(f"#MEDIAN {name} rose={med['rose']:.6f} c={med['c']:.6f} factor={med['rose']/med['c']:.2f}")
for name, rr, cc in (
    ("boucle_400000", [MOTEUR,"run","lh.rose"], ["./lh.c.bin"]),
    ("chaines_100000", [MOTEUR,"run","sh.rose"], ["./sh.c.bin"]),
    ("tague_entier_50000", [MOTEUR,"run","tagi.rose"], None),
    ("tague_rationnel_50000", [MOTEUR,"run","tagr.rose"], None),
    ("tague_decimal_50000", [MOTEUR,"run","tagb.rose"], None),
):
    if cc is None:
        vals = []
        for i in range(5):
            dt, rc, out = run(rr)
            vals.append(dt)
            print(f"{name},rose,{i+1},{dt:.6f},{rc},{out}", flush=True)
        print(f"#MEDIAN {name} rose={statistics.median(vals):.6f}")
    else:
        series(name, rr, cc)
PY

MOTEUR="$MOTEUR" python3 hr.py | tee mesures.log
echo "== fin — résultats dans $OUT/mesures.log =="
