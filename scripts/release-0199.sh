#!/usr/bin/env bash
# scripts/release-0199.sh — PRÉPARATION de la release Rose 0.1.99, jamais publication.
#
# Ce script est non destructif : il LIT les sources et les artefacts, CALCULE
# les SHA-256, ÉCRIT une checklist hors du dépôt, puis REFUSE (code 2) dès
# qu'une version source n'est pas alignée, qu'un asset obligatoire manque,
# qu'une empreinte attendue est absente/divergente, ou que le SHA256SUMS du
# site est périmé. Il n'appelle aucune commande de création de release, ne
# fait ni commit, ni push, ni modification de fichier du site ou du code.

set -uo pipefail

VERSION="0.1.99"
RACINE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)"
CHECKLIST="${TMPDIR:-/tmp}/opencode/release-0199-checklist.txt"
EXPECTED=""
declare -a ASSETS_DIRS=("$RACINE/docs/telechargements" "$RACINE/android/dist")

usage() {
  cat <<'EOF'
Usage : bash scripts/release-0199.sh [options]

  --expected FICHIER   Fichier d'empreintes ATTENDUES ("sha256  nom", une
                       ligne par asset). Obligatoire pour passer le gate :
                       sans lui, toutes les empreintes sont « à signer » et
                       la publication est refusée.
  --checklist CHEMIN   Où écrire la checklist (par défaut
                       /tmp/opencode/release-0199-checklist.txt). Refuse un
                       chemin à l'intérieur du dépôt.
  --assets-dir DIR     Dossier d'assets supplémentaire (répétable).
  -h, --help           Afficher cette aide.

Codes de sortie : 0 = préparation OK (aucune publication effectuée),
                  1 = erreur d'usage/environnement,
                  2 = PUBLICATION REFUSÉE (voir la checklist).
EOF
}

die() { printf '%s\n' "$*" >&2; exit 1; }

while [ "$#" -gt 0 ]; do
  case "$1" in
    --expected)   [ "$#" -ge 2 ] || die "--expected exige un chemin"; EXPECTED="$2"; shift 2 ;;
    --checklist)  [ "$#" -ge 2 ] || die "--checklist exige un chemin"; CHECKLIST="$2"; shift 2 ;;
    --assets-dir) [ "$#" -ge 2 ] || die "--assets-dir exige un dossier"
                  # Les dossiers EXPLICITES passent EN TÊTE : ils sont une
                  # source fraîche (ex. PE Windows 0.1.99) et ne doivent pas
                  # être masqués par une copie périmée du site.
                  ASSETS_DIRS=("$2" "${ASSETS_DIRS[@]}"); shift 2 ;;
    -h|--help)    usage; exit 0 ;;
    *)            printf 'Option inconnue : %s\n\n' "$1" >&2; usage >&2; exit 1 ;;
  esac
done

command -v realpath >/dev/null 2>&1 || die "realpath introuvable"
RACINE_ABS="$(realpath -m -- "$RACINE")"
CHECKLIST_ABS="$(realpath -m -- "$CHECKLIST")"
case "$CHECKLIST_ABS" in
  "$RACINE_ABS"|"$RACINE_ABS"/*)
    die "REFUS : la checklist doit être hors du dépôt ($RACINE_ABS), pour ne pas écraser le site" ;;
esac

# ── Empreintes attendues fournies par l'opérateur ──────────────────────────
declare -A EXPECTED_HASHES=()
if [ -n "$EXPECTED" ]; then
  [ -f "$EXPECTED" ] || die "Fichier d'empreintes introuvable : $EXPECTED"
  while IFS= read -r ligne || [ -n "$ligne" ]; do
    ligne="${ligne%$'\r'}"
    case "$ligne" in ''|\#*) continue ;; esac
    h="$(printf '%s\n' "$ligne" | awk 'NF>=2 {print tolower($1)}')"
    n="$(printf '%s\n' "$ligne" | awk 'NF>=2 {gsub(/\*/,"",$2); print $2}')"
    if [[ "$h" =~ ^[0-9a-f]{64}$ && -n "$n" ]]; then
      EXPECTED_HASHES["$n"]="$h"
    fi
  done < "$EXPECTED"
fi

# ── SHA256SUMS actuel du site (recoupé, jamais accepté comme autorité) ────
declare -A SITE_HASHES=()
SITE_SUMS="$RACINE/docs/telechargements/SHA256SUMS"
if [ -f "$SITE_SUMS" ]; then
  while IFS= read -r ligne || [ -n "$ligne" ]; do
    ligne="${ligne%$'\r'}"
    case "$ligne" in ''|\#*) continue ;; esac
    h="$(printf '%s\n' "$ligne" | awk 'NF>=2 {print tolower($1)}')"
    n="$(printf '%s\n' "$ligne" | awk 'NF>=2 {gsub(/\*/,"",$2); print $2}')"
    if [[ "$h" =~ ^[0-9a-f]{64}$ && -n "$n" ]]; then
      SITE_HASHES["$n"]="$h"
    fi
  done < "$SITE_SUMS"
fi

declare -a RAISONS=() LIGNES_VERSION=() LIGNES_ASSETS=()

# ── (a) Version 0.1.99 dans les sources ───────────────────────────────────
VERSION_CHECK=(
  'rose/Cargo.toml|version = "0.1.99"'
  'compilateur/moteur_complet.rose|Rose 0.1.99'
  'compilateur/emetteur_wasm.rose|$version = "0.1.99"'
  'vscode-rose/package.json|"version": "0.1.99"'
  'android/app/src/main/assets/rose/app.js|CLI Rose 0.1.99'
  'android/app/src/main/res/values/strings.xml|raw.githubusercontent.com/Stef302/Rose/v0.1.99/docs/telechargements/SHA256SUMS'
  'android-rose/pont.js|raw.githubusercontent.com/Stef302/Rose/v0.1.99/docs/telechargements/SHA256SUMS'
)
for entree in "${VERSION_CHECK[@]}"; do
  f="${entree%%|*}"
  motif="${entree#*|}"
  if [ -f "$RACINE/$f" ] && grep -Fq -- "$motif" "$RACINE/$f"; then
    etat="OK"
  else
    etat="NON_ALIGNE"
    RAISONS+=("version : $f ne contient pas « $motif »")
  fi
  LIGNES_VERSION+=("| $f | \`$motif\` | $etat |")
done

SITE_VERSION="absent"
if [ -f "$RACINE/docs/telechargements/VERSION" ]; then
  SITE_VERSION="$(tr -d '\r\n' < "$RACINE/docs/telechargements/VERSION")"
fi

# ── (b) Assets attendus et SHA-256 calculés ───────────────────────────────
noms_attendus() {
  case "$1" in
    apk)  printf '%s\n' 'rose-android-*.apk' 'rose-android.apk' ;;
    vsix) printf '%s\n' 'rose-langage-0.1.99.vsix' 'rose-language-0.1.99.vsix' ;;
    *)    printf '%s\n' "$1" ;;
  esac
}

trouver_asset() {
  # Priorité par dossier : le PREMIER dossier fourni (ex. --assets-dir) est
  # balayé en entier pour tous ses motifs avant de passer au suivant, afin
  # qu'un asset neuf hors dépôt ne soit jamais masqué par une ancienne copie
  # du site (mesuré le 03/12 : Rose-win-Setup.exe 0.1.97 dans docs/).
  local cle="$1" motif d f
  for d in "${ASSETS_DIRS[@]}"; do
    while IFS= read -r motif; do
      [ -z "$motif" ] && continue
      for f in "$d"/$motif; do
        if [ -f "$f" ]; then printf '%s\n' "$f"; return 0; fi
      done
    done < <(noms_attendus "$cle")
  done
  return 1
}

verifier_asset() {
  local cle="$1" obligatoire="$2" chemin nom sha taille attendu site etat
  # Un dossier explicite (--assets-dir) est une source FRAÎCHE : il doit
  # passer en premier et son asset prime sur une copie périmée du site.
  chemin="$(trouver_asset "$cle" || true)"
  if [ -z "$chemin" ]; then
    if [ "$obligatoire" = "oui" ]; then
      RAISONS+=("asset obligatoire manquant : $cle")
      LIGNES_ASSETS+=("| $cle | — | — | MANQUANT | ❌ |")
    else
      LIGNES_ASSETS+=("| $cle | — | — | absent (optionnel) | ⚠ |")
    fi
    return 0
  fi
  nom="$(basename "$chemin")"
  sha="$(sha256sum "$chemin" | awk '{print $1}')"
  taille="$(stat -c%s "$chemin" 2>/dev/null || stat -f%z "$chemin" 2>/dev/null || echo '?')"
  attendu="${EXPECTED_HASHES[$nom]:-}"
  site="${SITE_HASHES[$nom]:-}"
  etat="OK"
  if [ -n "$attendu" ] && [ "$sha" != "$attendu" ]; then
    etat="DIVERGENT"
    RAISONS+=("empreinte divergente : $nom (calculé $sha, attendu $attendu)")
  elif [ -z "$attendu" ]; then
    etat="À SIGNER"
    RAISONS+=("empreinte non signée : $nom (aucune entrée dans --expected)")
  fi
  if [ -n "$site" ] && [ "$sha" != "$site" ]; then
    etat="SITE_PERIME"
    RAISONS+=("SHA256SUMS du site périmé : $nom (calculé $sha, site $site)")
  fi
  LIGNES_ASSETS+=("| $nom | \`$sha\` | $taille | $etat | $([ "$etat" = "OK" ] && echo "✅" || echo "❌") |")
}

# Assets obligatoires
verifier_asset "rose.exe" "oui"
verifier_asset "rose-shell.exe" "oui"
verifier_asset "rose-tray.exe" "oui"
verifier_asset "Rose-win-Setup.exe" "oui"
verifier_asset "rose-wasm.wasm" "oui"
verifier_asset "apk" "oui"
verifier_asset "rose-skill.zip" "oui"
verifier_asset "vsix" "oui"
verifier_asset "rose-aarch64-linux" "oui"
verifier_asset "thorn-preuves-0.1.99.zip" "oui"

# Assets optionnels (avertissement mais non bloquants)
verifier_asset "Rose-0.1.99-full.nupkg" "non"
verifier_asset "releases.win.json" "non"
verifier_asset "releases.json" "non"
verifier_asset "rose-aot-aarch64-linux" "non"
verifier_asset "rose-tray-aarch64-linux" "non"
verifier_asset "rose-wasm-selfhost.wasm" "non"

# ── (c) Version du site ────────────────────────────────────────────────────
if [ "$SITE_VERSION" != "$VERSION" ]; then
  RAISONS+=("version du site : docs/telechargements/VERSION contient « $SITE_VERSION », attendu « $VERSION »")
fi

# ── (d) SHA256SUMS du site ─────────────────────────────────────────────────
if [ ! -f "$SITE_SUMS" ]; then
  RAISONS+=("SHA256SUMS du site absent : $SITE_SUMS")
fi

# ── Écriture de la checklist ───────────────────────────────────────────────
mkdir -p "$(dirname "$CHECKLIST")"
{
  echo "# Checklist de préparation — Rose $VERSION"
  echo "# Générée le $(date -u '+%Y-%m-%d %H:%M:%S UTC')"
  echo "# Worktree : $RACINE"
  echo
  if [ ${#RAISONS[@]} -eq 0 ]; then
    echo "## ✅ PRÊT POUR PUBLICATION MANUELLE"
    echo
    echo "Toutes les versions sources sont alignées, tous les assets obligatoires"
    echo "sont présents et leurs empreintes sont signées. La publication peut être"
    echo "faite manuellement par une personne autorisée (compte Stef302, PAT"
    echo "~/.config/opencode/.gh_token)."
  else
    echo "## ❌ PUBLICATION REFUSÉE"
    echo
    echo "Raisons du refus :"
    echo
    for raison in "${RAISONS[@]}"; do
      echo "- $raison"
    done
  fi
  echo
  echo "## Versions sources"
  echo
  echo "| Fichier | Motif attendu | État |"
  echo "|---|---|---|"
  for ligne in "${LIGNES_VERSION[@]}"; do
    echo "$ligne"
  done
  echo
  echo "## Assets"
  echo
  echo "| Asset | SHA-256 | Taille (o) | État | Verdict |"
  echo "|---|---|---|---|---|"
  for ligne in "${LIGNES_ASSETS[@]}"; do
    echo "$ligne"
  done
  echo
  echo "## Prochaines étapes (si ✅)"
  echo
  echo "1. Vérifier les DEUX identités GitHub :"
  echo "   \`\`\`bash"
  echo "   gh api user -q .login                       # doit être \"clausake\" (CLI local)"
  echo "   curl -sS -H \"Authorization: Bearer \$(cat ~/.config/opencode/.gh_token)\" \\"
  echo "     https://api.github.com/user | python3 -c 'import json,sys; print(json.load(sys.stdin)[\"login\"])'"
  echo "   #                                           # doit être \"Stef302\" (PAT)"
  echo "   \`\`\`"
  echo
  echo "2. Créer la release GitHub v$VERSION avec les assets vérifiés."
  echo
  echo "3. Mettre à jour le site (docs/index.html, SHA256SUMS, releases.json)."
  echo
  echo "4. Publier le skill Rose (Stef302/Rose-skill)."
  echo
  echo "**Règle GitHub** : le projet appartient à **Stef302**. Aucun dépôt, tag,"
  echo "release ni asset Rose ne doit être créé sous clausake."
} > "$CHECKLIST"

echo "Checklist écrite : $CHECKLIST"

if [ ${#RAISONS[@]} -eq 0 ]; then
  exit 0
else
  exit 2
fi