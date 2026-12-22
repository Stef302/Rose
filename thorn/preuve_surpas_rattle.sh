#!/usr/bin/env bash
# thorn/preuve_surpas_rattle.sh — preuve de sortie autonome des livrables.
# Lance réellement les vérifications et suites suivantes avec le binaire du dépôt,
# chronomètre chaque cas avec /usr/bin/time, journalise les compteurs observés et
# refuse tout cas non exécuté (liste PREVUS comparée à FAITS). Aucun cas sauté.
set -uo pipefail

RACINE=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
cd "$RACINE" || exit 1
ROSE="rose/target/release/rose"
OUT_DIR="thorn/mesures"
mkdir -p "$OUT_DIR"
LOG="$OUT_DIR/preuve_surpas_rattle.log"
TMP="/tmp/opencode/preuve_surpas_rattle"
mkdir -p "$TMP"
: > "$LOG"

NOW() { date -u '+%Y-%m-%dT%H:%M:%SZ'; }
log() { printf '%s\n' "$*" | tee -a "$LOG"; }

TOTAL=0
PASS=0
FAIL=0
FAITS=()
OBSERVES=()
SORTIE=""
RC=0
LAST_T="?"
LAST_M="?"
LAST_RC="?"

PREVUS=(
  "verif certificats.rose"
  "verif contrats.rose"
  "tests_certificats_contrats.rose (REUSSIS=96 ECHOUES=0 RESULTAT OK)"
  "cert_preuve_formelle.rose (2 preuves + 1 rejet faux OK)"
  "tests_noyau.rose regression (REUSSIS>=165 ECHOUES=0 RESULTAT OK)"
  "tests_noyau.rose : >=165 cas"
  "tests_regression.sh : nouveaux cas déclarés et syntaxe valide"
)

executer() {
  local t="$1"; shift
  local tf="$TMP/time.txt"
  local of="$TMP/out.txt"
  log ""
  log "=== $(NOW) : $* ==="
  /usr/bin/time -f '%e|%M|%x' -o "$tf" timeout "$t" "$@" >"$of" 2>&1
  RC=$?
  SORTIE=$(cat "$of" 2>/dev/null || true)
  LAST_LINE=$(tail -n 1 "$tf" 2>/dev/null || echo "?|?|$RC")
  IFS='|' read -r LAST_T LAST_M LAST_RC <<< "$LAST_LINE"
  log "temps=${LAST_T}s rss=${LAST_M}Ko rc=$RC"
  log "sortie : $(printf '%s' "$SORTIE" | tr '\n' '|' | cut -c1-400)"
}

verifier() {
  local nom="$1" rc_attendu="$2"; shift 2
  local ok=1 motif
  TOTAL=$((TOTAL + 1))
  FAITS+=("$nom")
  [[ "$RC" -eq "$rc_attendu" ]] || ok=0
  for motif in "$@"; do
    [[ "$SORTIE" == *"$motif"* ]] || ok=0
  done
  if [[ "$ok" -eq 1 ]]; then
    PASS=$((PASS + 1))
    printf '  ✓ %s (temps=%ss rss=%sKo)\n' "$nom" "$LAST_T" "$LAST_M" | tee -a "$LOG"
  else
    FAIL=$((FAIL + 1))
    printf '  ✗ %s (rc attendu=%s obtenu=%s ; temps=%ss rss=%sKo)\n' \
      "$nom" "$rc_attendu" "$RC" "$LAST_T" "$LAST_M" | tee -a "$LOG"
    for motif in "$@"; do
      if [[ "$SORTIE" != *"$motif"* ]]; then
        printf '      chaîne absente : « %s »\n' "$motif" | tee -a "$LOG"
      fi
    done
    printf '      sortie : %s\n' "$(printf '%s' "$SORTIE" | tr '\n' '|' | cut -c1-500)" | tee -a "$LOG"
  fi
}

verifier_plancher() {
  local nom="$1" clef="$2" plancher="$3"
  TOTAL=$((TOTAL + 1))
  FAITS+=("$nom")
  local ligne valeur ok=1
  ligne=$(printf '%s\n' "$SORTIE" | grep -F -- "$clef" | tail -n 1)
  valeur=$(printf '%s' "$ligne" | grep -oE '[0-9]+' | head -n 1)
  if [[ -z "$valeur" || "$valeur" -lt "$plancher" ]]; then ok=0; fi
  if [[ "$ok" -eq 1 ]]; then
    PASS=$((PASS + 1))
    OBSERVES+=("$clef=$valeur")
    printf '  ✓ %s (observé %s)\n' "$nom" "$valeur" | tee -a "$LOG"
  else
    FAIL=$((FAIL + 1))
    printf '  ✗ %s (observé « %s », plancher %s)\n' "$nom" "${valeur:-absent}" "$plancher" | tee -a "$LOG"
  fi
}

# ── 1. Vérification statique des deux modules nouveaux ───────────────────────
executer 300 "$ROSE" verif thorn/src/certificats.rose
verifier "verif certificats.rose" 0 "vérifié"

executer 120 "$ROSE" verif thorn/src/contrats.rose
verifier "verif contrats.rose" 0 "vérifié"

# ── 2. Suite nouvelle de certificats/contrats ───────────────────────────────
executer 600 "$ROSE" thorn/tests_certificats_contrats.rose
verifier "tests_certificats_contrats.rose (REUSSIS=96 ECHOUES=0 RESULTAT OK)" 0 \
  "REUSSIS=96" "ECHOUES=0" "RESULTAT: OK"

# ── 3. Preuve écrite en Rose/Thorn vérifiée par le noyau ────────────────────
executer 400 "$ROSE" thorn/preuves/cert_preuve_formelle.rose
verifier "cert_preuve_formelle.rose (2 preuves + 1 rejet faux OK)" 0 \
  "OK preuve_reflexivite_nat" \
  "OK preuve_congr_succ" \
  "OK rejet_faux" \
  "RESULTAT: OK"

# ── 4. Régression de la suite existante tests_noyau (165 cas) ───────────────
executer 400 "$ROSE" thorn/tests_noyau.rose
verifier "tests_noyau.rose regression (REUSSIS>=165 ECHOUES=0 RESULTAT OK)" 0 \
  "ECHOUES=0" "RESULTAT: OK"
verifier_plancher "tests_noyau.rose : >=165 cas" "REUSSIS" 165

# ── 5. tests_regression.sh : nouveaux cas réellement déclarés + syntaxe bash ─
executer 30 bash -n thorn/tests_regression.sh
verifier_syntaxe=0
if [[ "$RC" -ne 0 ]]; then verifier_syntaxe=1; fi
# Vérifie que les deux nouveaux cas de la suite sont dans PREVUS / le corps.
grep -F 'tests_certificats_contrats.rose' thorn/tests_regression.sh >/dev/null || verifier_syntaxe=1
grep -F 'verif certificats.rose' thorn/tests_regression.sh >/dev/null || verifier_syntaxe=1
grep -F 'verif contrats.rose' thorn/tests_regression.sh >/dev/null || verifier_syntaxe=1
TOTAL=$((TOTAL + 1))
FAITS+=("tests_regression.sh : nouveaux cas déclarés et syntaxe valide")
if [[ "$verifier_syntaxe" -eq 0 ]]; then
  PASS=$((PASS + 1))
  log "  ✓ tests_regression.sh : syntaxe bash OK et 3 nouveaux cas présents"
else
  FAIL=$((FAIL + 1))
  log "  ✗ tests_regression.sh : syntaxe ou cas nouveaux absents (rc=$RC)"
fi

# ── Garde-fou : aucun cas attendu ne doit manquer ───────────────────────────
manquants=0
for nom in "${PREVUS[@]}"; do
  trouve=0
  for fait in "${FAITS[@]}"; do
    [[ "$fait" == "$nom" ]] && { trouve=1; break; }
  done
  if [[ "$trouve" -eq 0 ]]; then
    log "  ✗ CAS NON EXÉCUTÉ : $nom"
    manquants=$((manquants + 1))
  fi
done
if [[ "$manquants" -gt 0 ]]; then FAIL=$((FAIL + manquants)); fi

log ""
log "════════════════════════ BILAN PREUVE SURPAS RATTLE ═════════════════════════════"
log "  horodatage fin : $(NOW)"
log "  cas exécutés : $TOTAL / ${#PREVUS[@]} attendus"
log "  réussis : $PASS"
log "  échoués : $FAIL"
log "  compteurs observés : ${OBSERVES[*]}"

if [[ "$FAIL" -eq 0 && "$TOTAL" -eq "${#PREVUS[@]}" ]]; then
  log "  BILAN: OK — aucune régression, aucun cas sauté"
  exit 0
else
  log "  BILAN: ECHEC — $FAIL échec(s)/cas manquant(s)"
  exit 1
fi
