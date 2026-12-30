# 🌹 Rose 0.1.99

> Langage de programmation en français, calcul exact et calcul formel multi-variables.

![Rose banner](docs/assets/img/og-rose.png)

![Version](https://img.shields.io/badge/version-0.1.99-E6202A?style=for-the-badge)
![Self-host](https://img.shields.io/badge/self--host-en-cours-E6202A?style=for-the-badge)
![Licence](https://img.shields.io/badge/licence-MIT-8CE026?style=for-the-badge)

> **Statut : en développement actif.** Le compilateur auto-hébergé C0 fonctionne
> (build shardé ~21 min). Le compilateur Pollen (Rose pur) est en développement —
> voir [`pollen/README.md`](pollen/README.md).

## Rose, en bref

Rose est un langage de programmation en français avec entiers arbitraires,
ratios exacts, nombres flottants et calcul formel. Les expressions gardent leur
identité symbolique :

```rose
>>~ 3x + 2y - x
# 2x + 2y

>>~ y 3y - 7y
# -4y
```

La réversibilité permet de journaliser des états et de revenir en arrière sur
les opérations prises en charge. Les entrées-sorties non reproductibles sont
refusées explicitement.

## Auto-hébergement

### C0 (fonctionnel)

Le compilateur C0 est un ELF aarch64 auto-hébergé écrit en Rose pur. Il lit un
source Rose et produit un ELF aarch64.

- **Build monolithique** : trop lent (quadratique O(n²))
- **Build shardé** : ~21 min pour le moteur complet (4 shards, 2 parallèle) — mesure du 17/11/2026 sur ASUS GX10 (aarch64)
- **Méthode** : `scripts/build_shards.sh` avec un binaire compilateur C0 de référence

### Pollen (en développement)

Pollen est un compilateur Rose pur en cours de développement dans `pollen/`.
Objectif : remplacer C0 comme compilateur principal.

- Commande `elf` : émet l'ELF aarch64 sur stdout (contrat C0)
- Option `--pollen` dans `scripts/build-sans-cargo.sh`
- Émetteur AOT : sous-ensemble limité (pas de flottants, aléa, etc.)
- JIT : couverture limitée, extensions en cours

## Plateformes

| Plateforme | État |
|------------|------|
| Linux arm64 | ✅ ELF auto-hébergé produit par C0 |
| Windows x64 | ⚠️ Émetteurs Rose, installateur en reconstruction |
| Android | ⚠️ APK 0.1.99 en préparation |
| WASM | ⚠️ Émetteur Rose, piloté par binaire de référence |

## Documentation

- [`pollen/README.md`](pollen/README.md) — compilateur Pollen (en développement)
- [`docs/STRUCTURE.md`](docs/STRUCTURE.md) — inventaire des dossiers
- [`rose/docs/MESURES_0198.md`](rose/docs/MESURES_0198.md) — mesures 0.1.98 (dernières mesures disponibles)
- [`rose/docs/RELEASE_0198.md`](rose/docs/RELEASE_0198.md) — note de release 0.1.98
- [`docs/telechargements/releases.json`](docs/telechargements/releases.json) — manifeste des releases (0.1.99)

## Licence

MIT — voir [`LICENSE`](LICENSE).
