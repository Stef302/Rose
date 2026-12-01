# Repasse des manques — Rose 0.1.98 (01/12/2026, 22:40 UTC)

État du worktree isolé `fork/rose-0198-release`. Aucun tag ni release GitHub
0.1.98 n'a été publié. Les statuts ci-dessous sont issus de vérifications
locales de ce tour ; ils ne prouvent pas que GitHub Pages a redéployé.

| Domaine | Statut | Preuve | Reste |
|---|---|---|---|
| Version courante | **CORRIGÉE / runtime prouvé** | `rose/target/release/rose --version`, `version`, `info` → 0.1.98 ; ELF sha256 `080893f4…` | refaire après toute reconstruction |
| ELF Linux aarch64 | **PRÉSENT** | `docs/telechargements/rose-aarch64-linux`, 3 763 500 o, ELF64 aarch64, sha256 `080893f4…` | test sur distribution propre/paquet utilisateur |
| Calcul formel | **TESTÉ** | concat `formel.rose + tests_formel.rose` → `TOTAL 36/36` avec ELF 0.1.98 | aucun blocage connu dans ce périmètre |
| Réversibilité | **PARTIELLEMENT TESTÉE** | `journal_noimport.rose` → `RÉVERSIBLE modes=1 versions=5`; refus horloge explicite | batterie complète `tests_reversible.rose` non validée à temps avec ce binaire |
| Vérification gros fichiers | **DÉFAUT MAJEUR OUVERT** | `verif` préfixe 400 Ko médiane 216 s; 611 Ko tué par SIGTERM à 560 s / RSS ~4,5 Gio ; `moteur_complet.rose` dépasse 600 s | optimiser / réduire la complexité quadratique avant de revendiquer compilateur pratique sur gros sources |
| RIR moteur | **LENT, chemin build antérieur abouti** | RIR de 1 579 980 o sur le build précédent ; après redémarrage, temporaire perdu ; tentative `rir` par ELF 0.1.98 timeout 900 s | rejouer et conserver dans un emplacement durable |
| PE Windows x64 | **BLOQUÉ** | le redémarrage a effacé `/tmp/opencode/v25cmd1_build/C0_new.elf` et les sorties PE ; gate de release refuse `rose.exe`, `rose-shell.exe`, `rose-tray.exe`, setup | reconstruire un C0 source→ELF valide, produire puis vérifier les 5 PE et les ressources setup |
| RIR initial `rose_natif.rose` | **RÉUSSI, non suffisant** | Le binaire de référence 0.1.93 a produit `/home/clausake/.local/share/opencode/rose-release-0198-build/rose_natif.rir` sous cgroup `MemoryMax=1G`, `MemoryHigh=768M`, `CPUQuota=50%` : rc=0, 0,06 s, RSS 24 100 Ko, 925 198 o, SHA-256 `871e8b0e…`. C'est du RIR, pas un compilateur ELF. | l'étape suivante RIR→ELF nécessite l'émetteur ELF et un budget séparé |
| C0 survivant / reconstruction | **BLOQUÉE** | `selfhost/C0-rir.elf` produit du RIR, pas un ELF. Le C0 historique `7bb09120…` (1 603 744 o), produit par `C0_initial compilateur/rose_natif.rose` en 436 s, n'a pas été retrouvé : recherche ELF dans `/home/clausake`, `/mnt`, `/media` (hors caches) et scan des objets Git sans blob de taille 1,5–1,7 Mo. Smoke agent avec le moteur 0.1.98 sur `rose_natif.rose` + source 17 o : SIGTERM après 4,65 s, sortie vide, pic RSS 7 295 424 KiB. La garde 2 Gio sonde toutes les 5 s et a raté ce pic. Essai RIR→`emetteur_elf.rose` via moteur 0.1.98 : `rc=143`, ~40 s, sortie vide, cause inconnue. | ne pas réutiliser ces essais ; C0 source→ELF absent. Ne pas reconstruire sans limite cgroup dure et marge mémoire suffisante |
| WASM 0.1.98 | **PRÉSENT, TESTÉ, SELF-HOST PARTIEL** | 8 347 o, sha256 `c6a6f9e0…`; `android/test-pont-selfhost.js` 7/7 ; généré avec le binaire de référence exécutant l'émetteur Rose | démontrer un chemin C0 complet, actuellement non validé |
| Android APK | **RECONSTRUITE ET TESTÉE** | versionName 0.1.98, versionCode 98, 115 767 o, sha256 `53a7a703…`; bancs 16/16, 5/5, 50/50, 7/7, 7/7 | test appareil réel / barres système ; l'URL immuable checksum tag n'existera qu'après publication du tag |
| Sécurité update WASM Android | **CORRIGÉE DANS LA BRANCHE** | URL checksum tag `v0.1.98`; parseur exige le nom exact `rose-wasm.wasm`; checksum manquant/illisible refuse le téléchargement ; tests 50/50 | tester après création du tag et via réseau/appareil réel |
| VS Code | **ARTEFACT PRÉSENT** | VSIX `rose-langage-0.1.98.vsix`, 74 726 o, sha256 `4e76c3e2…`, package version/publisher vérifiés | installation/activation dans VS Code non testée ici |
| Skill | **PUBLIÉ SUR DÉPÔT SKILL, COPIE SITE ALIGNÉE** | `Stef302/Rose-skill@5d5fdb0`, ZIP sha256 `3480d358…`; fichier site aligné et bouton local | Pages non re-mesurée après déploiement |
| Manifestes site | **VALIDATION LOCALE OK** | `sync-site.py --verifier-local` → 29 versions, 41 assets, 27 paquets Velopack | vérifier contenu live Pages après push/deploy |
| Nettoyage `reference/rust-oracle` | **FAIT DANS LE WORKTREE** | suppression et commentaires ajustés dans l'historique de branche | valider build Cargo après suppression (les commentaires `build.rs` indiquent des références historiques déplacées ; `cargo metadata`/tests doivent être rejoués) |
| IA Rose / chat | **EXPLORATIONS, PAS ASSISTANT** | les mesures précédentes documentent attention rejetée et transformeur conversationnel 8/250 | conserver le langage de release honnête, ne pas annoncer un LLM utilisable |
| Release 0.1.98 | **REFUSÉE PAR GATE** | `scripts/release-0198.sh` refuse à juste titre les artefacts PE absents/non empreintés | ne créer ni tag ni release avant validation Windows, tests finaux et identité Stef302 |

## Mesures récentes du vérificateur 0.1.98

`ROSE_SANS_JIT=1 /tmp/opencode/w98/rose-98-new.elf verif` sur préfixes
produits par `head -c` depuis `cli_rose.rose`, 3 séries, médianes :
5 Ko 37 ms, 20 Ko 475 ms, 50 Ko 3,17 s, 100 Ko 14,27 s, 200 Ko 57,15 s,
400 Ko 216,13 s. Le doublement de taille multiplie le temps par ~4 : croissance
quadratique observée. La source complète `cli_rose.rose` (611 Ko) a reçu SIGTERM
à 560 s avec 4,5 Gio RSS. La cause exacte du signal (OOM/garde-fou/kill externe)
n'a pas été prouvée, donc aucun diagnostic de cause système n'est affirmé.

## Décision bootstrap C0 — analyse en lecture seule du 01/12/2026

Un agent a examiné les scripts, le backend G4 minimal et les mesures historiques
sans lancer de code. Décision : **NO-GO pour une émission C0 sous 2 Gio**. Le G4
minimal ne couvre que constantes entières, affectation/retour et affichage ; il
ne peut pas compiler `rose_natif.rose`. Le chemin général passe par
`emetteur_elf.rose`, dont le RSS actuel n'a pas été mesuré ; l'ancien smoke a
atteint 7,3 Gio. Les historiques d'émission 15–17 min ne donnent pas de pic RSS
utilisable. Un cgroup 2 Gio empêcherait un pic hors limite, mais pourrait tuer
le travail : ce n'est pas une preuve de réussite.

Étape sûre effectivement réussie : le RIR de `rose_natif.rose` a été produit
par le binaire de référence sous cgroup 1 Gio (925 198 o, sha256
`871e8b0e…`, 0,06 s, 24 100 Ko RSS). L'étape suivante RIR→ELF n'a pas été
lancée : le service DeepSeek était actif et la mémoire disponible mesurée
était 5,1 Gio. Aucun C0, ELF ou PE n'a été produit par cette étape.

## État du dernier essai Windows après reboot

Le job lancé avec `C0-rir.elf` a été arrêté après inspection prouvant que ce
binaire est un émetteur RIR, incompatible avec le contrat sortie ELF du script.
Il n'a pas produit de résultat à conserver. Il n'y a pas de build Windows actif
au moment de la rédaction. Ne pas annoncer qu'une précompilation ou un PE 0.1.98
est en cours.
