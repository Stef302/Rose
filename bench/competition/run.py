#!/usr/bin/env python3
"""Harnais de compétition équitable : vérifie RESULT, mesure le temps mural
médian (3 tirages, cœur épinglé 15) et produit le tableau Markdown.

Usage :
  python3 bench/competition/run.py                 # tous les domaines/langages
  python3 bench/competition/run.py --verify-only   # vérifier l'équivalence des RESULT
  python3 bench/competition/run.py --langs c,rs,rose
"""
import argparse, json, os, re, shutil, statistics, subprocess, sys, tempfile, time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "src"
OUT = ROOT / "out"
OUT.mkdir(exist_ok=True)
EXPECTED = json.loads((ROOT / "expected.json").read_text())
DOMAINS = list(EXPECTED)
LANGS = ["rose", "rs", "blood", "rattle", "c", "cpp", "py", "js", "java", "pl", "jl", "zig"]

ROSE_BIN = os.environ.get("ROSE_BIN", "/tmp/opencode/release_fix86/moteur.elf")
BLOOD_BIN = os.path.expanduser("~/.blood/bin/blood")
BLOOD_SRC = SRC / "blood"
RATTLE_BIN = "/tmp/opencode/rattle/rattle-x86_64-linux/cargo-rattle"
RATTLE_COMPILER = "/tmp/opencode/rattle/rattle-x86_64-linux"
RATTLE_SRC = SRC / "rattle"
ZIG_BIN = "/tmp/opencode/zig-linux-aarch64-0.13.0/zig"
JULIA_BIN = "/tmp/opencode/julia-1.10.4/bin/julia"
ENV = os.environ.copy()
ENV["PATH"] = os.path.expanduser("~/.cargo/bin") + ":" + ENV["PATH"]
ENV["NO_COLOR"] = "1"

def build(lang, d, tmp):
    """Retourne (commande liste, message erreur ou None). Compilation hors chrono."""
    src = SRC / f"{d}.{lang}"
    if lang == "c":
        b = tmp / f"{d}.c.bin"
        r = subprocess.run(["gcc", "-O2", "-std=c11", "-o", str(b), str(src)], capture_output=True, text=True, env=ENV)
        return ([str(b)], None) if r.returncode == 0 else ([], r.stderr.strip()[:200])
    if lang == "cpp":
        b = tmp / f"{d}.cpp.bin"
        r = subprocess.run(["g++", "-O2", "-std=c++17", "-o", str(b), str(src)], capture_output=True, text=True, env=ENV)
        return ([str(b)], None) if r.returncode == 0 else ([], r.stderr.strip()[:200])
    if lang == "rs":
        b = tmp / f"{d}.rs.bin"
        r = subprocess.run(["rustc", "-O", "-o", str(b), str(src)], capture_output=True, text=True, env=ENV)
        return ([str(b)], None) if r.returncode == 0 else ([], r.stderr.strip()[:200])
    if lang == "zig":
        b = tmp / f"{d}.zig.bin"
        r = subprocess.run([ZIG_BIN, "build-exe", "-O", "ReleaseFast", f"-femit-bin={b}", str(src)],
                           capture_output=True, text=True, env=ENV, cwd=tmp)
        return ([str(b)], None) if r.returncode == 0 else ([], r.stderr.strip()[:200])
    if lang == "java":
        jd = tmp / f"java_{d}"; jd.mkdir(exist_ok=True)
        r = subprocess.run(["javac", "-d", str(jd), str(src)], capture_output=True, text=True, env=ENV)
        return (["java", "-cp", str(jd), "Bench"], None) if r.returncode == 0 else ([], r.stderr.strip()[:200])
    if lang == "py": return (["python3", str(src)], None)
    if lang == "js": return (["node", str(src)], None)
    if lang == "pl": return (["perl", str(src)], None)
    if lang == "jl": return ([JULIA_BIN, str(src)], None)
    if lang == "rose": return ([ROSE_BIN, str(src)], None)
    if lang == "blood":
        # blood compile le PAQUET du domaine (src/blood/<d>/), pas un fichier seul.
        pkg = BLOOD_SRC / d
        b = tmp / f"{d}.blood.bin"
        r = subprocess.run([BLOOD_BIN, "build", "--release", "-o", str(b)],
                           capture_output=True, text=True, env=ENV, cwd=str(pkg))
        return ([str(b)], None) if r.returncode == 0 else ([], r.stderr.strip()[:200])
    if lang == "rattle":
        # rattle compile le PAQUET du domaine (src/rattle/<d>/) via cargo-rattle.
        pkg = RATTLE_SRC / d
        r = subprocess.run([RATTLE_BIN, "build", "--compiler", RATTLE_COMPILER],
                           capture_output=True, text=True, env=ENV, cwd=str(pkg))
        if r.returncode != 0:
            return ([], r.stderr.strip()[:200])
        # Le binaire est target/debug/cmp_<d> (nom du crate dans Rattle.json).
        b = pkg / "target" / "debug" / f"cmp_{d}"
        return ([str(b)], None) if b.is_file() else ([], f"binaire introuvable: {b}")
    return ([], f"langage inconnu: {lang}")

def run_once(cmd, timeout=180):
    t0 = time.perf_counter_ns()
    r = subprocess.run(["taskset", "-c", "15"] + cmd, capture_output=True, text=True,
                       timeout=timeout, env=ENV)
    ns = time.perf_counter_ns() - t0
    m = re.search(r"RESULT:(\d+)", r.stdout + "\n" + r.stderr)
    result = m.group(1) if m else None
    return result, ns, r.returncode, (r.stdout + r.stderr)[:300]

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--verify-only", action="store_true")
    ap.add_argument("--langs", default=",".join(LANGS))
    ap.add_argument("--trials", type=int, default=3)
    args = ap.parse_args()
    langs = [x for x in args.langs.split(",") if x in LANGS]
    results = {}
    with tempfile.TemporaryDirectory(prefix="rose_comp_", dir="/tmp/opencode") as td:
        tmp = Path(td)
        for lang in langs:
            results[lang] = {}
            for d in DOMAINS:
                cmd, err = build(lang, d, tmp)
                if err:
                    results[lang][d] = {"error": err}
                    print(f"[BUILD FAIL] {lang:5s} {d:10s} {err[:120]}", flush=True)
                    continue
                times = []
                ok = True
                info = ""
                for t in range(1 if args.verify_only else args.trials):
                    try:
                        res, ns, rc, out = run_once(cmd)
                    except subprocess.TimeoutExpired:
                        results[lang][d] = {"error": "TIMEOUT"}
                        print(f"[TIMEOUT]    {lang:5s} {d:10s}", flush=True)
                        ok = False; break
                    if res != EXPECTED[d]:
                        results[lang][d] = {"error": f"RESULT={res} attendu={EXPECTED[d]}", "rc": rc, "out": out}
                        print(f"[RESULT BAD] {lang:5s} {d:10s} obtenu={res} attendu={EXPECTED[d]}", flush=True)
                        ok = False; break
                    times.append(ns)
                if ok:
                    med = int(statistics.median(times))
                    results[lang][d] = {"median_ns": med, "median_ms": round(med/1e6, 3),
                                        "result": EXPECTED[d], "times_ns": times}
                    print(f"[OK]         {lang:5s} {d:10s} {med/1e6:10.3f} ms", flush=True)
    (OUT / "results.json").write_text(json.dumps(results, indent=2) + "\n")

    # Tableau Markdown
    lines = ["# Tableau de vitesse — charges de travail strictement équivalentes", "",
             "Chaque programme calcule le **même RESULT** (vérifié avant chronométrage).",
             "Temps mural médian en **ms** sur 3 tirages, cœur 15 épinglé, compilation exclue.", "",
             "| Domaine | " + " | ".join(f"**{l}**" for l in langs) + " |",
             "|---------|" + "|".join("----------" for _ in langs) + "|"]
    for d in DOMAINS:
        row = [f"`{d}`"]
        for l in langs:
            v = results.get(l, {}).get(d)
            row.append(f"{v['median_ms']:.3f}" if v and "median_ms" in v else "—")
        lines.append("| " + " | ".join(row) + " |")
    lines += ["", "## Vainqueur par domaine", "", "| Domaine | Vainqueur | Temps |", "|---|---|---|"]
    for d in DOMAINS:
        vals = [(results[l][d]["median_ns"], l) for l in langs
                if "median_ns" in results.get(l, {}).get(d, {})]
        if vals:
            ns, l = min(vals)
            lines.append(f"| `{d}` | **{l}** | {ns/1e6:.3f} ms |")
    (OUT / "tableau.md").write_text("\n".join(lines) + "\n")
    print("\n" + "\n".join(lines))

if __name__ == "__main__":
    main()
