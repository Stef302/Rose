# VERSIONS_TELECHARGEES — désinstallation des versions téléchargées (`rose-setup versions`)

Constat **daté : 06/12/2026**. Branche `fork/rose-0198-release`, worktree
`/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release`.

## 1. Ce qui existe (fonctions Rust)

| Fonction | Fichier | Rôle | Réseau |
|---|---|---|---|
| `velopack::versions_telechargees()` | `rose/src/velopack.rs` | liste `app-<version>/` triée, courante marquée | non |
| `velopack::supprimer_version_telechargee(tag)` | `rose/src/velopack.rs` | retire UNE version, **refuse la courante** et un tag vide, échoue si absente | non |
| `velopack::supprimer_anciennes_versions()` | `rose/src/velopack.rs` | retire toutes sauf la courante, rend la liste retirée | non |
| `velopack::versions_a_retirer(liste, courante, demande)` | `rose/src/velopack.rs` | règle PURE partagée CLI/UI : `Some(tag)` = une version, `None` = toutes sauf la courante | non |
| `velopack::versions_a_retirer_dans(racine, demande)` | `rose/src/velopack.rs` | variante DISQUE de la règle, racine explicite (testable sans variable d'environnement) | non |
| `setup_core::launcher_supprimer_version(tag)` | `rose/src/setup_core.rs` | enveloppe UI d'une suppression ciblée | non |
| `setup_core::launcher_nettoyer_anciennes_versions()` | `rose/src/setup_core.rs` | enveloppe UI du bouton « Supprimer anciennes » | non |

La version courante est lue dans `<racine>/current` (`app-<version>`), jamais
supprimée. La racine vient de `ROSE_VELOPACK_ROOT` si posée, sinon
`%LOCALAPPDATA%\Programs\Rose\.velopack` (Windows).

## 2. Exposition CLI et UI

**CLI** (`Rose-win-Setup.exe versions`, `rose/src/bin/rose-setup.rs`) :

```
Rose-win-Setup.exe versions                      liste (courante protégée)
Rose-win-Setup.exe versions --desinstaller v0.1.91 [--dry-run] [--oui]
Rose-win-Setup.exe versions --nettoyer           toutes sauf la courante
```

- `--dry-run` affiche « À retirer : … » sans rien toucher ;
- sans `--oui`, confirmation interactive ; si stdin n'est pas un terminal,
  refus propre avec code 2 ;
- `--desinstaller` et `--nettoyer` sont exclusifs (code 2), `--desinstaller`
  sans valeur → code 2 ;
- version courante demandée → refus (code 1), version absente → refus (code 1).

**UI** (`rose/src/setup_gui.rs`, Windows uniquement) : bouton
« Supprimer anciennes » dans la vue Versions (`Action::NettoyerVersions`) →
`launcher_nettoyer_anciennes_versions`, puis rechargement du catalogue.
⚠ La suppression ciblée (`launcher_supprimer_version`) existe dans le backend
mais n'a PAS de bouton dans la fenêtre : la CLI est le seul chemin ciblé.

## 3. Tests (exécutés ici)

```
cd rose && ROSE_VELOPACK_ROOT=/tmp/opencode/setup_test \
  systemd-run --user --scope -p MemoryMax=1000M ~/.cargo/bin/cargo test --lib --offline
```

Résultat : **101 passed, 0 failed, 4 ignored** (dont
`versions_a_retirer_regle_pure`, `versions_a_retirer_dans_racine_explicite`,
`suppression_ciblee_et_absente`, `suppression_version_telechargee_refuse_courante`).

Essai réel sur `/tmp/opencode/setup_test` (faux répertoire, `app-0.1.5`,
`app-0.1.70`, `app-0.1.91`, `app-0.1.98` + `current` = `app-0.1.98`) :

| Commande | Sortie | Code | Disque après |
|---|---|---:|---|
| `versions` | liste, `app-0.1.98 (courante, protégée)` | 0 | intact |
| `versions --desinstaller v0.1.91 --dry-run` | « À retirer : 0.1.91 » | 0 | intact |
| `versions --desinstaller v0.1.98 --oui` | « Refusé : 0.1.98 est la version courante » | 1 | intact |
| `versions --desinstaller v0.1.91 --oui` | « Supprimée : 0.1.91 » | 0 | 0.1.91 retirée, 0.1.98 intacte |
| `versions --desinstaller v9.9.9 --oui` | « Refusé : 9.9.9 n'est pas téléchargée » | 1 | intact |
| `versions --desinstaller v0.1.5` (stdin non-terminal) | « Confirmation impossible hors terminal » | 2 | intact |
| `versions --desinstaller v0.1.70 --nettoyer --oui` | « exclusifs » | 2 | intact |
| `versions --desinstaller` | « exige une version » | 2 | intact |
| `versions --nettoyer --dry-run` | « À retirer : 0.1.5, 0.1.70 » | 0 | intact |
| `versions --nettoyer --oui` | « Supprimée : 0.1.5 », « Supprimée : 0.1.70 » | 0 | seule 0.1.98 + current |
| `versions --nettoyer --oui` (2e fois) | « Rien à retirer » | 0 | intact |
| `versions` sur racine vide | « Aucune version téléchargée dans … » | 0 | — |

**Jamais** la version active supprimée : prouvé par les lignes 3 et 10.

## 4. Limites

1. La CLI est compilée dans le binaire `rose-setup` (Windows x64 en production) ;
   testée ici via `cargo build --bin rose-setup` + `target/debug/rose-setup`
   sous Linux, avec `ROSE_VELOPACK_ROOT` pointant sur un faux répertoire.
2. Le bouton UI ciblé n'existe pas (voir §2) ; le nettoyage global oui.
3. Aucune suppression hors de `app-<version>/` : `current` et les autres fichiers
   de la racine ne sont jamais touchés.
