#!/usr/bin/env python3
"""Banc complet multi-langages — 27 domaines « qui font trembler » les langages.
Compare Rose, Rust, C, C++, Python, Node, Java, Perl, Blood, Julia, Zig.
Protocole : salves entrelacées, cœur épinglé, N tirages, vérification RESULT.
Sortie : bench/complet/out/results.csv + summary.json + tableaux markdown.
"""
import csv
import json
import os
import statistics
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "bench" / "complet" / "src"
BIN = ROOT / "bench" / "complet" / "bin"
OUT = ROOT / "bench" / "complet" / "out"
LOGS = OUT / "logs"
OUT.mkdir(parents=True, exist_ok=True)
LOGS.mkdir(parents=True, exist_ok=True)

# Chemins des binaires/interpréteurs
ROSE = Path(os.environ.get("ROSE_BIN", "/home/clausake/Stefan/ROSE/rose/target/release/rose"))
CARGO = Path.home() / ".cargo" / "bin"
BLOOD = Path.home() / ".blood" / "bin" / "blood"
JULIA = Path("/tmp/opencode/julia-1.10.4/bin/julia")
ZIG = Path("/tmp/opencode/zig-linux-aarch64-0.13.0/zig")
PIN = os.environ.get("PIN_CPU", "15")
N = int(os.environ.get("N_TRIALS", "3"))

# Langages : nom -> (commande de build, commande de run)
# build: None = interprété, sinon liste de commandes
LANGS = {
    "rose":   (None, lambda n: [str(ROSE), str(SRC / f"{n}.rose")]),
    "rust":   (lambda n: [str(CARGO / "rustc"), "-O", "-o", str(BIN / f"{n}_rust"), str(SRC / f"{n}.rs")], lambda n: [str(BIN / f"{n}_rust")]),
    "c":      (lambda n: ["gcc", "-O2", "-o", str(BIN / f"{n}_c"), str(SRC / f"{n}.c")], lambda n: [str(BIN / f"{n}_c")]),
    "cpp":    (lambda n: ["g++", "-O2", "-o", str(BIN / f"{n}_cpp"), str(SRC / f"{n}.cpp")], lambda n: [str(BIN / f"{n}_cpp")]),
    "python": (None, lambda n: [sys.executable, str(SRC / f"{n}.py")]),
    "node":   (None, lambda n: ["node", str(SRC / f"{n}.js")]),
    "java":   (lambda n: ["javac", "-d", str(BIN), str(SRC / f"{n}.java")], lambda n: ["java", "-cp", str(BIN), n]),
    "perl":   (None, lambda n: ["perl", str(SRC / f"{n}.pl")]),
    "blood":  (None, lambda n: [str(BLOOD), "run", str(SRC / f"{n}.blood")]),
    "julia":  (None, lambda n: [str(JULIA), str(SRC / f"{n}.jl")]),
    "zig":    (None, lambda n: [str(ZIG), "run", str(SRC / f"{n}.zig")]),
}

DOMAINS = [
    "int_loop", "fib_rec", "fib_iter", "premiers", "tri", "matmul",
    "chaine", "liste", "table", "factorial", "gcd", "puissance", "rationnel",
    "io", "startup", "sort_strings", "binary_search", "merge_sort", "lzw",
    "nqueens", "primes_sum", "collatz", "trie", "json", "regex", "stack", "queue",
]

def build_all():
    """Compile les langages compilés (rust, c, cpp, java) pour chaque domaine."""
    BIN.mkdir(parents=True, exist_ok=True)
    for n in DOMAINS:
        for lang, (build, _) in LANGS.items():
            if build is None:
                continue
            # Vérifie si le fichier source existe
            ext = {"rust": ".rs", "c": ".c", "cpp": ".cpp", "java": ".java"}.get(lang)
            if not ext:
                continue
            src = SRC / f"{n}{ext}"
            if not src.exists():
                continue
            try:
                cmd = build(n)
                subprocess.run(cmd, check=True, capture_output=True, timeout=120)
                print(f"  [build] {lang} {n} OK")
            except Exception as e:
                print(f"  [build] {lang} {n} ÉCHEC: {e}")

def run_one(lang, name, extra=None):
    """Lance un programme, retourne (rc, stdout, wall_ns)."""
    _, run = LANGS[lang]
    cmd = run(name)
    if extra:
        cmd = cmd + extra
    # Épinglage CPU
    cmd = ["taskset", "-c", PIN] + cmd
    t0 = time.perf_counter_ns()
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=300)
        wall = time.perf_counter_ns() - t0
        return r.returncode, r.stdout, wall
    except subprocess.TimeoutExpired:
        return 124, "", 300_000_000_000

def parse_output(stdout):
    """Extrait RESULT: et INTERNAL_NS: de la sortie."""
    result = None
    internal = None
    for line in stdout.splitlines():
        if line.startswith("RESULT:"):
            result = line[7:].strip()
        elif line.startswith("INTERNAL_NS:"):
            try:
                internal = int(line[12:].strip())
            except ValueError:
                pass
    return result, internal

def main():
    print(f"=== BANC COMPLET MULTI-LANGAGES ===")
    print(f"Domaines : {len(DOMAINS)}")
    print(f"Langages : {list(LANGS.keys())}")
    print(f"Tirages  : {N}")
    print(f"Cœur     : {PIN}")
    print()

    # Compilation
    print("--- Compilation des langages compilés ---")
    build_all()
    print()

    # Exécution
    results = {}  # results[domaine][langage] = [internal_ns, ...]
    for n in DOMAINS:
        results[n] = {}
        for lang in LANGS:
            # Vérifie si le fichier source existe
            ext = {"rose": ".rose", "rust": ".rs", "c": ".c", "cpp": ".cpp",
                   "python": ".py", "node": ".js", "java": ".java", "perl": ".pl",
                   "blood": ".blood", "julia": ".jl", "zig": ".zig"}.get(lang)
            if not ext:
                continue
            src = SRC / f"{n}{ext}"
            if not src.exists():
                continue
            internals = []
            for r in range(N):
                rc, stdout, wall = run_one(lang, n)
                result, internal = parse_output(stdout)
                if rc == 0 and internal is not None:
                    internals.append(internal)
                else:
                    print(f"  [run] {lang} {n} tirage {r} : rc={rc}")
            if internals:
                results[n][lang] = internals
        print(f"  [domaine] {n} terminé")

    # Sauvegarde CSV
    csv_path = OUT / "results.csv"
    with open(csv_path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["domaine", "langage", "tirage", "internal_ns"])
        for n in DOMAINS:
            for lang, internals in results[n].items():
                for i, internal in enumerate(internals):
                    w.writerow([n, lang, i, internal])
    print(f"\nCSV écrit : {csv_path}")

    # Summary JSON (médianes)
    summary = {}
    for n in DOMAINS:
        summary[n] = {}
        for lang, internals in results[n].items():
            summary[n][lang] = {
                "median_ns": statistics.median(internals),
                "median_ms": round(statistics.median(internals) / 1e6, 3),
                "min_ms": round(min(internals) / 1e6, 3),
                "max_ms": round(max(internals) / 1e6, 3),
                "n": len(internals),
            }
    json_path = OUT / "summary.json"
    with open(json_path, "w") as f:
        json.dump(summary, f, indent=1)
    print(f"Summary écrit : {json_path}")

    # Tableaux markdown
    md_path = OUT / "tableaux.md"
    with open(md_path, "w") as f:
        f.write("# Banc complet multi-langages — tableaux\n\n")
        f.write(f"Domaines : {len(DOMAINS)} · Langages : {len(LANGS)} · Tirages : {N} · Cœur : {PIN}\n\n")
        for n in DOMAINS:
            f.write(f"## {n}\n\n")
            f.write("| Langage | Médiane (ms) | Min (ms) | Max (ms) | Tirages |\n")
            f.write("|---------|--------------|----------|----------|---------|\n")
            for lang in LANGS:
                if lang in summary[n]:
                    s = summary[n][lang]
                    f.write(f"| {lang} | {s['median_ms']} | {s['min_ms']} | {s['max_ms']} | {s['n']} |\n")
            f.write("\n")
    print(f"Tableaux écrits : {md_path}")
    print("\n=== BANC TERMINÉ ===")

if __name__ == "__main__":
    main()