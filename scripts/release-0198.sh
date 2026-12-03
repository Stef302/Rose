#!/usr/bin/env bash
# scripts/release-0198.sh — PRÉPARATION de la release Rose 0.1.98, jamais publication.
#
# Ce script est non destructif : il LIT les sources et les artefacts, CALCULE
# les SHA-256, ÉCRIT une checklist hors du dépôt, puis REFUSE (code 2) dès
# qu'une version source n'est pas alignée, qu'un asset obligatoire manque,
# qu'une empreinte attendue est absente/divergente, ou que le SHA256SUMS du
# site est périmé. Il n'appelle aucune commande de création de release, ne
# fait ni commit, ni push, ni modification de fichier du site ou du code.

set -uo pipefail

VERSION="0.1.98"
RACINE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)"
CHECKLIST="${TMPDIR:-/tmp}/opencode/release-0198-checklist.txt"
EXPECTED=""
declare -a ASSETS_DIRS=("$RACINE/docs/telechargements" "$RACINE/android/dist")

usage() {
  cat <<'EOF'
Usage : bash scripts/release-0198.sh [options]

  --expected FICHIER   Fichier d'empreintes ATTENDUES ("sha256  nom", une
                       ligne par asset). Obligatoire pour passer le gate :
                       sans lui, toutes les empreintes sont « à signer » et
                       la publication est refusée.
  --checklist CHEMIN   Où écrire la checklist (par défaut
                       /tmp/opencode/release-0198-checklist.txt). Refuse un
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
                  # source fraîche (ex. PE Windows 0.1.98) et ne doivent pas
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

# ── (a) Version 0.1.98 dans les sources ───────────────────────────────────
VERSION_CHECK=(
  'rose/Cargo.toml|version = "0.1.98"'
  'compilateur/moteur_complet.rose|Rose 0.1.98'
  'compilateur/emetteur_wasm.rose|$version = "0.1.98"'
  'vscode-rose/package.json|"version": "0.1.98"'
  'android/app/src/main/assets/rose/app.js|CLI Rose 0.1.98'
  'android/app/src/main/res/values/strings.xml|raw.githubusercontent.com/Stef302/Rose/v0.1.98/docs/telechargements/SHA256SUMS'
  'android-rose/pont.js|raw.githubusercontent.com/Stef302/Rose/v0.1.98/docs/telechargements/SHA256SUMS'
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
    vsix) printf '%s\n' 'rose-langage-0.1.98.vsix' 'rose-language-0.1.98.vsix' ;;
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
  # gagner sur une copie périmée du même nom dans le site. L'ordre de
  # ASSETS_DIRS est conservé ; les motifs multiples (apk, vsix) restent
  # essayés dans l'ordre par nom.
  if chemin="$(trouver_asset "$cle")"; then
    nom="$(basename -- "$chemin")"
    sha="$(sha256sum -- "$chemin" | awk '{print $1}')"
    taille="$(wc -c < "$chemin" | tr -d '[:space:]')"
    attendu="${EXPECTED_HASHES[$cle]:-${EXPECTED_HASHES[$nom]:-}}"
    site="${SITE_HASHES[$nom]:-${SITE_HASHES[$cle]:-}}"
    etat="OK"

    if [ -z "$attendu" ]; then
      etat="ATTENDU_ABSENT"
      if [ "$obligatoire" = "1" ]; then
        RAISONS+=("$cle : aucune empreinte attendue fournie (--expected)")
      fi
    elif [ "$sha" != "$attendu" ]; then
      etat="HASH_INCORRECT"
      RAISONS+=("$cle : SHA-256 calculé $sha ≠ attendu $attendu")
    fi

    if [ -n "$site" ]; then
      if [ -n "$attendu" ] && [ "$site" != "$attendu" ] ||
         [ -z "$attendu" ] && [ "$site" != "$sha" ]; then
        etat="$etat+SUMS_PERIME"
        if [ "$obligatoire" = "1" ]; then
          RAISONS+=("$cle : SHA256SUMS du site périmé ($site) — Regénérer avant publication")
        fi
      fi
    fi

    if [ "$cle" = "rose-wasm.wasm" ]; then
      local magic
      magic="$(od -An -tx1 -N4 -- "$chemin" | tr -d ' \n')"
      if [ "$magic" != "0061736d" ]; then
        etat="$etat+PAS_WASM"
        RAISONS+=("$cle : en-tête WASM invalide ($magic)")
      fi
    fi
  else
    chemin="ABSENT"
    nom="$cle"
    sha="—"
    taille="—"
    attendu="${EXPECTED_HASHES[$cle]:-}"
    site="${SITE_HASHES[$cle]:-}"
    etat="MANQUANT"
    if [ "$obligatoire" = "1" ]; then
      RAISONS+=("$cle : asset obligatoire absent de ${ASSETS_DIRS[*]}")
    fi
  fi
  LIGNES_ASSETS+=("| \`$cle\` | \`$nom\` | $chemin | $taille | $sha | ${attendu:-À FOURNIR} | ${site:-—} | $etat |")
}

REQUIS=(
  "rose.exe" "rose-shell.exe" "rose-tray.exe" "Rose-win-Setup.exe"
  "rose-wasm.wasm" "apk" "rose-skill.zip" "vsix" "rose-aarch64-linux"
)
OPTIONNELS=(
  "Rose-0.1.98-full.nupkg" "releases.win.json" "releases.json"
  "rose-aot-aarch64-linux" "rose-tray-aarch64-linux" "rose-wasm-selfhost.wasm"
)
for cle in "${REQUIS[@]}"; do verifier_asset "$cle" 1; done
for cle in "${OPTIONNELS[@]}"; do verifier_asset "$cle" 0; done

# ── (c) Checklist (hors dépôt) ────────────────────────────────────────────
mkdir -p -- "$(dirname -- "$CHECKLIST_ABS")" || die "Impossible de créer le dossier de la checklist"
{
  echo "# Checklist de préparation — Rose $VERSION"
  echo
  echo "- Générée le : $(date -u '+%Y-%m-%dT%H:%M:%SZ')"
  echo "- Worktree lu : $RACINE_ABS"
  echo "- Fichier d'attendus : ${EXPECTED:-AUCUN (gate refusé)}"
  echo "- Version site \`docs/telechargements/VERSION\` (information) : $SITE_VERSION"
  echo "- Ce script ne publie RIEN : aucun appel de création de release, aucun commit, aucun push."
  echo
  echo "## Versions sources"
  echo
  echo "| Fichier | Motif exigé | État |"
  echo "|---|---|---|"
  printf '%s\n' "${LIGNES_VERSION[@]}"
  echo
  echo "## Assets (obligatoires puis optionnels)"
  echo
  echo "| Attendu | Nom trouvé | Chemin | Octets | SHA-256 calculé | Attendu | SHA256SUMS site | État |"
  echo "|---|---|---|---:|---|---|---|---|"
  printf '%s\n' "${LIGNES_ASSETS[@]}"
  echo
  echo "## Règle de publication"
  echo
  echo '- Projet : **Stef302/Rose** (et **Stef302/Rose-skill**). `clausake` héberge la machine, il n'\''est pas propriétaire.'
  echo '- Identités GitHub à vérifier avant toute publication manuelle : CLI = clausake, PAT = Stef302 (jamais l'\''inverse).'
  echo "- Ne jamais installer un WASM dont l'empreinte ne correspond pas au checksum du tag ; ne jamais utiliser \`rose.wasm\` à la racine du site."
  echo
  if [ "${#RAISONS[@]}" -gt 0 ]; then
    echo "## PUBLICATION REFUSÉE"
    echo
    printf -- '- %s\n' "${RAISONS[@]}"
  else
    echo "## PRÉPUBLICATION OK"
    echo
    echo "Tous les contrôles sont verts. La publication reste une décision humaine séparée."
  fi
} > "$CHECKLIST_ABS" || die "Écriture de la checklist impossible : $CHECKLIST_ABS"

# ── (d) Verdict ───────────────────────────────────────────────────────────
printf 'Checklist écrite : %s\n' "$CHECKLIST_ABS"
if [ "${#RAISONS[@]}" -gt 0 ]; then
  printf 'PUBLICATION REFUSÉE — %d blocage(s) :\n' "${#RAISONS[@]}" >&2
  printf -- '- %s\n' "${RAISONS[@]}" >&2
  exit 2
fi
printf 'PRÉPUBLICATION OK — aucune publication effectuée.\n'
exit 0
