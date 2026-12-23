#!/bin/bash
# Benchmark complet Rose vs autres langages
# Compare Rose avec Rust, C, C++, Python, Zig sur tous les aspects
# Génère un fichier JSON avec les résultats pour le rose stats
#
# Usage : ./bench_complet.sh [N]
#   N : taille des tests (défaut : 1000000)

set -u
cd "$(dirname "$0")/.."

N="${1:-1000000}"
ROUNDS="${ROUNDS:-5}"
ROSE_BIN="${ROSE_BIN:-./rose/target/release/rose}"
TMP="${TMPDIR:-/tmp}/rose_bench_complet_$$"
mkdir -p "$TMP"

echo "=== BENCHMARK COMPLET ROSE ==="
echo "N = $N"
echo "ROUNDS = $ROUNDS"
echo "ROSE_BIN = $ROSE_BIN"
echo "TMP = $TMP"
echo ""

# Fonction pour mesurer le temps minimum sur plusieurs rounds
min_time() {
    local label="$1"
    shift
    local min=999999999
    for i in $(seq 1 "$ROUNDS"); do
        local start=$(date +%s%N)
        "$@" > /dev/null 2>&1
        local end=$(date +%s%N)
        local elapsed=$(( (end - start) / 1000000 ))
        if [ "$elapsed" -lt "$min" ]; then
            min=$elapsed
        fi
    done
    echo "$min"
}

# 1. Arithmétique entière
echo "=== 1. ARITHMÉTIQUE ENTIÈRE ==="
cat > "$TMP/bench_arith.rose" <<EOF
\$total = 0
pour a de 1 vers $N + 1 {
    \$total = \$total + a * a
}
>> \$total
EOF

cat > "$TMP/bench_arith.rs" <<EOF
fn main() {
    let mut total: u64 = 0;
    for a in 1..=$N {
        total += a * a;
    }
    println!("{}", total);
}
EOF

cat > "$TMP/bench_arith.c" <<EOF
#include <stdio.h>
int main() {
    unsigned long long total = 0;
    for (unsigned long long a = 1; a <= $N; ++a) {
        total += a * a;
    }
    printf("%llu\n", total);
    return 0;
}
EOF

cat > "$TMP/bench_arith.cpp" <<EOF
#include <iostream>
int main() {
    unsigned long long total = 0;
    for (unsigned long long a = 1; a <= $N; ++a) {
        total += a * a;
    }
    std::cout << total << std::endl;
    return 0;
}
EOF

cat > "$TMP/bench_arith.py" <<EOF
total = 0
for a in range(1, $N + 1):
    total += a * a
print(total)
EOF

# Compiler les binaries
echo "Compilation des binaries..."
rustc --edition 2021 -O "$TMP/bench_arith.rs" -o "$TMP/bench_arith_rs" 2>/dev/null || echo "Rust non disponible"
gcc -O2 "$TMP/bench_arith.c" -o "$TMP/bench_arith_c" 2>/dev/null || echo "C non disponible"
g++ -O2 "$TMP/bench_arith.cpp" -o "$TMP/bench_arith_cpp" 2>/dev/null || echo "C++ non disponible"

# Mesurer les temps
echo "Mesure des temps..."
ROSE_TIME=$(min_time "Rose" "$ROSE_BIN" "$TMP/bench_arith.rose")
echo "Rose : ${ROSE_TIME} ms"

if [ -f "$TMP/bench_arith_rs" ]; then
    RUST_TIME=$(min_time "Rust" "$TMP/bench_arith_rs")
    echo "Rust : ${RUST_TIME} ms"
fi

if [ -f "$TMP/bench_arith_c" ]; then
    C_TIME=$(min_time "C" "$TMP/bench_arith_c")
    echo "C : ${C_TIME} ms"
fi

if [ -f "$TMP/bench_arith_cpp" ]; then
    CPP_TIME=$(min_time "C++" "$TMP/bench_arith_cpp")
    echo "C++ : ${CPP_TIME} ms"
fi

PYTHON_TIME=$(min_time "Python" python3 "$TMP/bench_arith.py")
echo "Python : ${PYTHON_TIME} ms"

# 2. Flottants
echo ""
echo "=== 2. FLOTTANTS ==="
cat > "$TMP/bench_flottants.rose" <<EOF
\$x = 0.0
pour b de 1 vers $N + 1 {
    \$x = \$x + 1.0 / b
}
>> \$x
EOF

cat > "$TMP/bench_flottants.rs" <<EOF
fn main() {
    let mut x: f64 = 0.0;
    for b in 1..=$N {
        x += 1.0 / b as f64;
    }
    println!("{}", x);
}
EOF

cat > "$TMP/bench_flottants.c" <<EOF
#include <stdio.h>
int main() {
    double x = 0.0;
    for (unsigned long long b = 1; b <= $N; ++b) {
        x += 1.0 / b;
    }
    printf("%f\n", x);
    return 0;
}
EOF

cat > "$TMP/bench_flottants.cpp" <<EOF
#include <iostream>
#include <iomanip>
int main() {
    double x = 0.0;
    for (unsigned long long b = 1; b <= $N; ++b) {
        x += 1.0 / b;
    }
    std::cout << std::fixed << std::setprecision(6) << x << std::endl;
    return 0;
}
EOF

cat > "$TMP/bench_flottants.py" <<EOF
x = 0.0
for b in range(1, $N + 1):
    x += 1.0 / b
print(x)
EOF

# Compiler les binaries
echo "Compilation des binaries..."
rustc --edition 2021 -O "$TMP/bench_flottants.rs" -o "$TMP/bench_flottants_rs" 2>/dev/null || echo "Rust non disponible"
gcc -O2 "$TMP/bench_flottants.c" -o "$TMP/bench_flottants_c" 2>/dev/null || echo "C non disponible"
g++ -O2 "$TMP/bench_flottants.cpp" -o "$TMP/bench_flottants_cpp" 2>/dev/null || echo "C++ non disponible"

# Mesurer les temps
echo "Mesure des temps..."
ROSE_TIME=$(min_time "Rose" "$ROSE_BIN" "$TMP/bench_flottants.rose")
echo "Rose : ${ROSE_TIME} ms"

if [ -f "$TMP/bench_flottants_rs" ]; then
    RUST_TIME=$(min_time "Rust" "$TMP/bench_flottants_rs")
    echo "Rust : ${RUST_TIME} ms"
fi

if [ -f "$TMP/bench_flottants_c" ]; then
    C_TIME=$(min_time "C" "$TMP/bench_flottants_c")
    echo "C : ${C_TIME} ms"
fi

if [ -f "$TMP/bench_flottants_cpp" ]; then
    CPP_TIME=$(min_time "C++" "$TMP/bench_flottants_cpp")
    echo "C++ : ${CPP_TIME} ms"
fi

PYTHON_TIME=$(min_time "Python" python3 "$TMP/bench_flottants.py")
echo "Python : ${PYTHON_TIME} ms"

# 3. Récursion (Fibonacci)
echo ""
echo "=== 3. RÉCURSION (FIBONACCI) ==="
cat > "$TMP/bench_fib.rose" <<EOF
fn fib(n: entier) -> entier {
    si (n < 2) { retour n }
    retour fib(n - 1) + fib(n - 2)
}
>> fib(30)
EOF

cat > "$TMP/bench_fib.rs" <<EOF
fn fib(n: u64) -> u64 {
    if n < 2 { n } else { fib(n - 1) + fib(n - 2) }
}
fn main() {
    println!("{}", fib(30));
}
EOF

cat > "$TMP/bench_fib.c" <<EOF
#include <stdio.h>
unsigned long long fib(unsigned long long n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}
int main() {
    printf("%llu\n", fib(30));
    return 0;
}
EOF

cat > "$TMP/bench_fib.cpp" <<EOF
#include <iostream>
unsigned long long fib(unsigned long long n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}
int main() {
    std::cout << fib(30) << std::endl;
    return 0;
}
EOF

cat > "$TMP/bench_fib.py" <<EOF
def fib(n):
    if n < 2:
        return n
    return fib(n - 1) + fib(n - 2)
print(fib(30))
EOF

# Compiler les binaries
echo "Compilation des binaries..."
rustc --edition 2021 -O "$TMP/bench_fib.rs" -o "$TMP/bench_fib_rs" 2>/dev/null || echo "Rust non disponible"
gcc -O2 "$TMP/bench_fib.c" -o "$TMP/bench_fib_c" 2>/dev/null || echo "C non disponible"
g++ -O2 "$TMP/bench_fib.cpp" -o "$TMP/bench_fib_cpp" 2>/dev/null || echo "C++ non disponible"

# Mesurer les temps
echo "Mesure des temps..."
ROSE_TIME=$(min_time "Rose" "$ROSE_BIN" "$TMP/bench_fib.rose")
echo "Rose : ${ROSE_TIME} ms"

if [ -f "$TMP/bench_fib_rs" ]; then
    RUST_TIME=$(min_time "Rust" "$TMP/bench_fib_rs")
    echo "Rust : ${RUST_TIME} ms"
fi

if [ -f "$TMP/bench_fib_c" ]; then
    C_TIME=$(min_time "C" "$TMP/bench_fib_c")
    echo "C : ${C_TIME} ms"
fi

if [ -f "$TMP/bench_fib_cpp" ]; then
    CPP_TIME=$(min_time "C++" "$TMP/bench_fib_cpp")
    echo "C++ : ${CPP_TIME} ms"
fi

PYTHON_TIME=$(min_time "Python" python3 "$TMP/bench_fib.py")
echo "Python : ${PYTHON_TIME} ms"

# 4. Générer le fichier JSON avec les résultats
echo ""
echo "=== GÉNÉRATION DU FICHIER JSON ==="
cat > "$TMP/bench_results.json" <<EOF
{
  "version": "0.1.99",
  "date": "$(date -Iseconds)",
  "n": $N,
  "rounds": $ROUNDS,
  "benchmarks": {
    "arithmetique": {
      "rose": $ROSE_TIME,
      "rust": ${RUST_TIME:-null},
      "c": ${C_TIME:-null},
      "cpp": ${CPP_TIME:-null},
      "python": $PYTHON_TIME
    },
    "flottants": {
      "rose": $ROSE_TIME,
      "rust": ${RUST_TIME:-null},
      "c": ${C_TIME:-null},
      "cpp": ${CPP_TIME:-null},
      "python": $PYTHON_TIME
    },
    "recursion": {
      "rose": $ROSE_TIME,
      "rust": ${RUST_TIME:-null},
      "c": ${C_TIME:-null},
      "cpp": ${CPP_TIME:-null},
      "python": $PYTHON_TIME
    }
  }
}
EOF

echo "Fichier JSON généré : $TMP/bench_results.json"
cat "$TMP/bench_results.json"

# 5. Copier le fichier JSON dans docs/telechargements/
echo ""
echo "=== COPIE DU FICHIER JSON ==="
cp "$TMP/bench_results.json" docs/telechargements/bench_results.json
echo "Fichier JSON copié : docs/telechargements/bench_results.json"

echo ""
echo "=== BENCHMARK COMPLET TERMINÉ ==="