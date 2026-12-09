# Structure du dépôt

Inventaire des dossiers de premier niveau, pour s'y retrouver dans un dépôt
qui porte plusieurs années d'expériences.

## Le cœur du projet

| Dossier | Rôle |
|---|---|
| `rose/` | Le moteur de **référence**, écrit en Rust (l'oracle de comportement), et sa documentation interne (`rose/docs/`, architecture, mesures, plans). |
| `compilateur/` | Le moteur **auto-hébergé**, écrit en Rose. `compilateur/moteur_complet.rose` est LA source autoritative (édition à la main) ; les émetteurs (ELF aarch64, PE x64, WASM, DMG/PKG) sont des fichiers `*.rose` à côté. |
| `scripts/` | Outillage de build et de publication (`build_moteur_sans_rust.sh`, `build_shards.sh`, `build-sans-cargo.sh`, validateurs, parité). |
| `tests_selfhost/` | Tests exécutés sur le moteur auto-hébergé. |
| `jardins/` | Programmes d'exemple et tests de la bibliothèque standard. |
| `bench/` | Benchmarks de performance. |
| `thorn/` | Vérificateur de preuves formelles, écrit en Rose. |
| `briques/` | Modules réutilisables (`abi`, `asm`, réversible, expériences d'IA…). |

## Applications et distributions

| Dossier | Rôle |
|---|---|
| `editors/`, `vscode-rose/` | Extensions d'éditeur (iOS, VS Code). |
| `android/`, `android-rose/` | Application Android. |
| `installateur/` | Installateur Windows (Velopack) et ses assets. |
| `docs/` | Site GitHub Pages (`index.html`), téléchargements publiés (`telechargements/`), application web installable (`app/`), note `UTILISATION_IA.md`. |

## Laboratoires, références et historique

| Dossier | Rôle |
|---|---|
| `self_host/` | Matériel de bootstrap du compilateur. |
| `rose-cpp/`, `rose_labs/`, `reference/`, `wikimiroir/`, `assets-aot/`, `nu_exec/` | Laboratoires, portages et références d'études passées ; pas le chemin actif. |
| `archive/` | Documents et paquets des versions passées, conservés pour l'historique. |

Les fichiers `*.rose` à la racine (`os-rose*.rose`, `boot-*.rose`,
`rose-graph.rose`…) sont des expériences historiques (système d'exploitation
en Rose, outils graphiques).

## Où commencer

- comprendre le langage : `README.md` ;
- contribuer : `CONTRIBUTING.md` ;
- construire le moteur : `scripts/build_moteur_sans_rust.sh` (voir
  `rose/docs/PARALLELISME_SHARDS.md` pour l'option `--shards`) ;
- sécurité et divulgation : `SECURITY.md`.
