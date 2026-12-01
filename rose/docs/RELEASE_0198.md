# Préparation de la release Rose v0.1.98 — NOTE, CHECKSUMS, VÉRIFICATIONS

**Statut : préparation uniquement. Aucune publication, aucun commit, aucun push,
aucune modification du site (`docs/index.html`, `telechargements/VERSION`,
`telechargements/SHA256SUMS`), du code source, de l'Android ou des briques
n'a été faite dans ce chantier.** Constat mesuré le 01/12/2026 (UTC).

Voir aussi `WASM_ANDROID_SYNC.md` dans le même dossier : c'est la source de
vérité pour l'alignement WASM Android / site / `SHA256SUMS`.

## 1. État mesuré avant préparation

- Release GitHub publique : **v0.1.96**, non draft, non prerelease, 6 assets
  (`releases.win.json`, `Rose-0.1.96-full.nupkg`, `rose-shell.exe`,
  `rose-tray.exe`, `Rose-win-Setup.exe`, `rose.exe`) — relevé avec
  `gh api repos/Stef302/Rose/releases/tags/v0.1.96`.
- Comptes : `gh api user -q .login` → **`clausake`** ; la requête authentifiée
  avec le PAT `~/.config/opencode/.gh_token` → **`Stef302`**. Le CLI `gh` par
  défaut n'est donc **pas** le propriétaire du projet.
- Versions dans le worktree au moment de la mesure (bump en cours par l'agent
  dédié) : `rose/Cargo.toml` = `0.1.98`, `compilateur/moteur_complet.rose`
  = `Rose 0.1.98`, `vscode-rose/package.json` = `0.1.98`,
  `docs/telechargements/VERSION` = `0.1.98` ; en revanche
  `compilateur/emetteur_wasm.rose` et `android/app/src/main/assets/rose/app.js`
  affichent encore `0.1.97`. Le script `scripts/release-0198.sh` refuse tant
  que ces deux derniers n'ont pas été alignés.
- Décalage Pages confirmé en fin de chantier : `curl
  https://stef302.github.io/Rose/telechargements/VERSION` rend encore `0.1.7`
  alors que le fichier local est à `0.1.98`. Les empreintes WASM et
  `SHA256SUMS` servies restent, elles, inchangées (`96c16e29…`, `edc5a6f7…`).
- Aucun asset `0.1.98` n'existe encore : les exes Windows, le `.vsix`
  `rose-langage-0.1.98.vsix` et le `.nupkg` `Rose-0.1.98-full.nupkg` sont
  absents de `docs/telechargements/`. Le WASM présent (`96c16e29…`) et
  l'APK (`fee4fb79…`) sont les artefacts `0.1.97` déjà livrés ; ils ne
  doivent **pas** être recopiés dans la release `0.1.98` sans reconstruction.

## 2. Note de release — contenu exact

Le bloc ci-dessous est le texte à coller dans la note de release GitHub
**après** remplacement de toutes les empreintes `À CALCULER` et suppression
des lignes d'assets réellement absents. Il est volontairement honnête sur les
limites : aucune fonctionnalité n'est présentée comme validée au-delà des
preuves disponibles.

````markdown
# Rose v0.1.98 — langage en français, maths exactes, calcul formel, WASM et Android

Rose est un langage de programmation **en français** à arithmétique **exacte**
(entiers illimités, rationnels, irrationnels et complexes ; zéro dépendance
GMP). Cette version poursuit le travail commencé en 0.1.97 et 0.1.96.

## Ce qui est livré

- **Calcul formel multi-variables** : `>>~ 3x + 2y - x` rend `2x + 2y`,
  `>>~ y 3y - 7y` rend `-4y`. Chaque lettre garde son identité ; `>>~*`
  demander une variable (`>>~* y …`) ou interdit le repli (`>>~* EXPR`)
  quand aucune variable n'est présente.
- **Réversibilité** : inverses explicites, journal de versions, et interrogation
  d'un état passé à un index quelconque **sans rejouer le programme**. Portée
  réelle : affectations, accumulations exactes, listes taguées, fichiers suivis,
  marqueurs de `si` et de boucle. Limites documentées : trace locale à un cadre
  d'appel, opérations non injectives non couvertes sauf inverse portant
  l'ancienne valeur, E/S non déclarées refusées.
- **Moteur et compilation** : interprète exact, JIT à chaud, AOT, exécutables
  autonomes (`rose comp`), binaires machine NU (`rose comp-nu`), chaîne
  tokens → AST → RIR → émetteurs ELF/PE/WASM/JS/C/C++. Le JIT Cranelift a sa
  propre IR côté Rust ; il n'y a pas de HIR/MIR « Rose » nommés comme tels.
- **WebAssembly** : module Rose exposant l'ABI `rose_execute`, utilisable dans
  le navigateur et embarqué dans l'application Android. Pour cette livraison,
  le RIR et l'émission ont été pilotés par le binaire de référence ; l'émetteur
  est du code Rose, mais le chemin C0 complet de cet émetteur n'est pas validé.
- **Android** : application WebView légère, éditeur, console, exemples,
  multifichier et `input()`. La mise à jour WASM vérifie le SHA-256 et conserve
  l'asset embarqué en cas d'échec. À noter : l'URL de checksum actuelle vise
  `main`, pas un tag immuable ; épingler la source au tag reste requis avant
  une publication officielle (voir `WASM_ANDROID_SYNC.md`).
- **Extension VS Code** : coloration `>>~` / `>>~*`, commandes Rose, `.vsix`
  fourni en asset de release.
- **Skill** : `rose-skill.zip` (agent Rose).
- **IA — explorations, pas un LLM utilisable** : briques en Rose pur
  (tokeniseur BPE, tenseur, attention causale, transformeur minimal, banc
  d'acceptation conversationnel). Les bancs d'acceptation et d'évaluation
  tournent avec un **modèle factice** ; aucun poids externe n'est chargé.
  Le transformeur minimal a des gradients réels mais **échoue à la validation
  (8/250)** : ce n'est pas un modèle conversationnel fonctionnel et aucun
  seuil de qualité n'est présenté comme mesuré.
- **Self-host : partiel, annoncé comme tel** : les binaires ELF/PE et les
  exécutables Windows sont produits par Rose/C0 **sans cargo**. Le WASM livré
  est encore sérialisé par le binaire de référence, la transpilation JS de
  l'app Android également, et le bootstrap de C0 a nécessité un oracle.
  Le rejeu complet C0 de l'émetteur WASM reste un chantier ouvert.

## Assets de la release

Vérifier chaque empreinte avec `sha256sum -c` avant d'installer. Le fichier
`SHA256SUMS` du tag est l'autorité ; le manifeste du site n'en est pas une.

| Asset | SHA-256 |
|---|---|
| `rose.exe` | En attente du build Windows |
| `rose-shell.exe` | En attente du build Windows |
| `rose-tray.exe` | En attente du build Windows |
| `Rose-win-Setup.exe` | En attente du build Windows |
| `rose-wasm.wasm` | `c6a6f9e00036b8ebbbf14d496fbf29619546f217f60fe93ab0dcfcb5046502fe` |
| `rose-android-0.1.98.apk` | `53a7a7033435694847fc78c78a1277749a5f6cc65a49106f86069766f3017318` |
| `rose-skill.zip` | `3480d3585dfefad5e7a29a4b623113a18b7e47c1f02e00ce0e5dec2bc54a4d5e` |
| `rose-langage-0.1.98.vsix` | `4e76c3e2fdfc457a85942e6d8b22026e70d9ce725fbbd49fdb5928ef579773e5` |
| `rose-aarch64-linux` | `080893f4e20ce70ddc111a4e7d336b3cac9f90fcd72358fe4d9e3ecddb06700a` |
| `releases.win.json` | À recalculer au build Windows |
| `Rose-0.1.98-full.nupkg` (si disponible) | À calculer si produit |

## Installer en toute sécurité

Télécharger l'asset depuis le tag `v0.1.98`, puis comparer son empreinte à la
ligne correspondante du `SHA256SUMS` **du même tag**. Sur Android, le moteur
n'est remplacé que si l'empreinte des octets téléchargés correspond au
checksum du tag ; en cas de doute, le moteur embarqué est conservé et la
raison est affichée. Ne jamais utiliser `rose.wasm` à la racine du site comme
source de mise à jour : ce fichier n'est pas checksummé.
````

## 3. Assets attendus et empreintes

**Obligatoires** (le script refuse la publication s'il en manque un) :

| Nom attendu | Emplacement recherché | Présent le 01/12 | Empreinte attendue |
|---|---|---|---|
| `rose.exe` | `docs/telechargements/` | non | à calculer au build |
| `rose-shell.exe` | `docs/telechargements/` | non | à calculer au build |
| `rose-tray.exe` | `docs/telechargements/` | non | à calculer au build |
| `Rose-win-Setup.exe` | `docs/telechargements/` | oui (`fc623cc27b5d…`) mais version antérieure | à recalculer après rebuild |
| `rose-wasm.wasm` | `docs/telechargements/` | oui (`96c16e29…`) mais `0.1.97` | à recalculer après rebuild |
| APK Android (`rose-android-*.apk`) | `android/dist/` | oui (`fee4fb79…`, `rose-android-0.1.0.apk`) | à recalculer après rebuild |
| `rose-skill.zip` | `docs/telechargements/` | oui (`d98bd7e4…`) | à recalculer |
| `rose-langage-0.1.98.vsix` (ou `rose-language-0.1.98.vsix`) | `docs/telechargements/` | non | à calculer au build |
| `rose-aarch64-linux` | `docs/telechargements/` | oui (`53f93447…`) | à recalculer |

**Optionnels** (« si disponibles », avertissement mais non bloquants) :
`Rose-0.1.98-full.nupkg`, `releases.win.json`, `releases.json`,
`rose-aot-aarch64-linux`, `rose-tray-aarch64-linux`,
`rose-wasm-selfhost.wasm`.

Règle d'or : **une empreinte n'est valable que si elle a été calculée sur
l'artefact final de la release**, pas recopiée de l'ancien `SHA256SUMS`, du
manifeste `releases.json` (déjà incohérent pour `rose-wasm.wasm`) ou d'une
note. Le fichier d'attendus est fourni au script avec `--expected` ; le
`SHA256SUMS` du site est recoupé et toute divergence bloque.

## 4. Procédure de vérification avant publication (sans publier)

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# 1) État réel du worktree et des versions
git status --short
bash scripts/release-0198.sh --help

# 2) Empreintes des artefacts finaux, dans un fichier d'attendus hors dépôt
#    (un ligne "sha256  nom" par asset, calculée sur le binaire FINAL)
sha256sum docs/telechargements/rose.exe > /tmp/opencode/expected-0198.sha256
#    … recommencer pour chaque asset, puis relire :
cat /tmp/opencode/expected-0198.sha256

# 3) Gate de préparation : écrit la checklist dans /tmp/opencode, ne publie rien
bash scripts/release-0198.sh \
  --expected /tmp/opencode/expected-0198.sha256 \
  --checklist /tmp/opencode/release-0198-checklist.txt
#    code 0  = prêt pour une publication MANUELLE par une personne autorisée
#    code 2 = PUBLICATION REFUSÉE (version / asset manquant / empreinte divergente)
cat /tmp/opencode/release-0198-checklist.txt

# 4) Contrôle WASM (détail dans WASM_ANDROID_SYNC.md)
sha256sum docs/telechargements/rose-wasm.wasm
grep -E '^[0-9a-f]{64}  rose-wasm\.wasm$' docs/telechargements/SHA256SUMS

# 5) Identité GitHub — lecture seule, AVANT toute publication
gh api user -q .login                       # doit être "clausake" (CLI local)
curl -sS -H "Authorization: Bearer $(cat ~/.config/opencode/.gh_token)" \
  https://api.github.com/user | python3 -c 'import json,sys; print(json.load(sys.stdin)["login"])'
#                                           # doit être "Stef302" (PAT)
```

**Règle GitHub (à ne jamais interchanger)** : le projet appartient à
**`Stef302`** (`Stef302/Rose`, `Stef302/Rose-skill`). `clausake` héberge la
machine mais **n'est pas propriétaire** : aucun dépôt, tag, release ni asset
Rose ne doit être créé sous `clausake`. Vérifier les DEUX identités ci-dessus
avant toute publication ; utiliser le PAT `Stef302` et jamais le token par
défaut du CLI. Détail : `~/.config/opencode/regle-rose-stef302.md`.

Ce chantier s'arrête à la checklist : **aucune publication n'a été faite**, et
aucune commande de création de release n'est fournie ici. La publication
éventuelle est une décision séparée, prise par une personne autorisée, après
re-mesure de l'état des assets et des comptes.

## 5. Addendum vérifié — 01/12/2026, 21:40 UTC

Les constats de la section 1 sont historiques. État courant du worktree :
- le WASM, APK 0.1.98 (versionCode 98), VSIX, skill ZIP et ELF aarch64 sont
  présents ; leurs empreintes finales figurent dans le tableau de la section 2
  et dans `docs/telechargements/SHA256SUMS` ;
- l'APK a été reconstruite après le correctif de mise à jour : son checksum
  pointe maintenant vers le fichier `SHA256SUMS` immuable du tag
  `v0.1.98`, le parseur n'accepte que l'entrée exacte `rose-wasm.wasm`, et
  une réponse illisible provoque un refus visible (pas de remplacement) ;
- les tests Android rejoués : 16/16, 5/5, 50/50, 7/7 et 7/7 ;
- le build PE n'est **pas prêt** : le redémarrage de la machine a effacé les
  binaires C0 temporaires et l'émission en cours. `C0-rir.elf` survivant émet
  du texte RIR, pas un ELF (test direct : sortie commence par `rir\\n`) ; il ne
  peut donc pas remplacer `C0_new.elf` dans le build Windows ;
- `scripts/sync-site.py --verifier-local` : OK, 29 versions, 41 assets,
  27 paquets Velopack. Cela ne signifie pas que GitHub Pages a été redéployé.

Blocage publication inchangé : artefacts PE Windows 0.1.98 manquants et
release publique `v0.1.98` non créée. Ne pas publier tant qu'ils ne sont pas
produits et contrôlés.
