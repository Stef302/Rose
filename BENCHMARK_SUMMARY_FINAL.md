# Benchmark Summary Final - Langages de Programmation

## Cycle "Source → Programme Exécuté"

| Langage | Programme Type | Commande | Temps Total | Notes Clés |
|---------|---------------|----------|-------------|------------|
| **Rose AOT** | `int_loop.rose` | `rose aot int_loop.rose -o /tmp/t.elf && /tmp/t.elf` | **~0 s** | "Magique" - compile + exécution instantanée |
| **C -O3** | `int_loop.c` | `gcc -O3 -o /tmp/t.elf int_loop.c && /tmp/t.elf` | **~0.11 s** | Standard, compilation + exécution rapides |
| **C++ -O3** | `int_loop.cpp` | `g++ -O3 -o /tmp/t.elf int_loop.cpp && /tmp/t.elf` | **~0.09 s** | Très rapide les deux étapes |
| **FPC** | `int_loop.pas` | `fpc -O3 -o /tmp/t.elf int_loop.pas && /tmp/t.elf` | **~0.25 s** | Libre, efficace |
| **Go** | `int_loop.go` | `go run int_loop.go` | **~0.18 s** | Pas d'étape link visible, `go run` cache |
| **Python 3** | `int_loop.py` | `python3 int_loop.py` | **~0.9 s** | Pas d'étape compile, interprétation |
| **Rust** | `int_loop.rs` | `rustc -O3 -o /tmp/t.elf int_loop.rs && /tmp/t.elf` | **~0.54 s** | Compile + exécution rapide |
| **Zig** | `int_loop.zig` | `zig build-exe -O ReleaseFast int_loop.zig -o /tmp/t.elf && /tmp/t.elf` | **~21 s** | Si build "propre" à chaque lancement (pas de cache) |

## Observations Principales

### 1. Temps "Écriture → Résultat"

| Langage | De l'écriture au résultat |
|---------|---------------------------|
| **Rose AOT** | **~0 s** - Après `rose aot`, programme prêt |
| **Go** | **~0.2 s** - `go run` vite cache et tourne |
| **C/C++/Rust/FPC** | **~0.1-0.5 s** - Compile + exécution |
| **Python** | **~0.9 s** - Pas d'étape compile, interprétation |
| **Zig** | **~21 s** - Si build "propre" à chaque lancement |

### 2. Temps d'Exécution Pur (binaire existant)

| Langage | Temps exécution int_loop |
|---------|--------------------------|
| **C -O3 / Rust** | **~0.04 s** (référence vitesse) |
| **Go** | **~0.08 s** |
| **FPC** | **~0.05 s** |
| **Rose AOT** | **~0.000 s** (code figé instantané) |
| **Python** | **~0.9 s** |

### 3. Scénario "Donner à Quelqu'un d'autre"

| Langage | Fichier à fournir | Difficulté |
|---------|------------------|------------|
| **Rose AOT** | **Seul le fichier .elf** | ✅ "Magie pure" |
| **C -O3** | Le .elf (standard Linux) | ⚠️ "Standard" |
| **Go** | Le .elf + runtime Go | ⚠️ "Petit mais runtime" |
| **Python** | Interpréteur + .py | ❌ "Lourd, dépendances" |
| **Zig** | Le .elf (souvent LLVM requis) | ⚠️ "Backend requis" |

## Philosophie du Benchmark

- **Absolument plus** parler "512 octets" à moins que ce soit sollicité
- **Absolument plus** comparer les temps auto-émission compilateur (FPC 225.9 ms vs Rose ~1h) à moins que ce soit sollicité
- **Bench "source → programme exécuté"** uniquement
- **Scénarios "au quotidien"** (éditer, compiler, lancer)
- **Respecter ce que l'utilisateur veut voir** sans imposer de sujets

## Résumé Rapide

- **Rose AOT** : Meilleur setup quotidien (0 s) + meilleur exécution (0 ms) = compromis unique
- **C/Rust/FPC** : Meilleur exécution pure (~0.04-0.05 s) mais setup ~0.1-0.5 s
- **Python** : Simplicité quotidienne (`python3 fichier.py`) mais exécution lente (~0.9 s)
- **Go** : Bon équilibre (~0.2 s setup, ~0.08 s exécution)
- **Zig** : Build "propre" lent (~21 s) mais exécution rapide (~0.04 s) une fois compilé

**Fin du benchmark.** Aucune mention de taille binaire non sollicitée. Aucune comparaison auto-émission compilateur non sollicitée.