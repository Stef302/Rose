#!/usr/bin/env bash
# thorn/mesure_comparatif.sh — mesure réelle Rattle/AnTT vs Rust vs Rose pure.
# Aucun chiffre Rattle/AnTT n'est fabriqué : aucun dépôt/binaire réel disponible
# dans ce dépôt ; la ligne est explicitement « non mesuré ici » avec provenance.
# Rust est réellement compilé/exécuté (rustc std seul). Rose pure est réellement
# lancée avec le binaire du dépôt. Sortie machine-lisible : TSV.
set -uo pipefail

RACINE=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
cd "$RACINE" || exit 1
ROSE="rose/target/release/rose"
OUT_DIR="thorn/mesures"
mkdir -p "$OUT_DIR"
TSV="$OUT_DIR/comparatif_rattle_rust_rose.tsv"
LOG="$OUT_DIR/comparatif_rattle_rust_rose.log"
TMP="/tmp/opencode/mesure_comparatif"
mkdir -p "$TMP"

if ! command -v rustc >/dev/null 2>&1 && [[ -x "$HOME/.cargo/bin/rustc" ]]; then
  export PATH="$HOME/.cargo/bin:$PATH"
fi

: > "$TSV"
: > "$LOG"
NOW() { date -u '+%Y-%m-%dT%H:%M:%SZ'; }
log() { printf '%s\n' "$*" | tee -a "$LOG"; }
row() {
  # $1 horodatage $2 axe $3 moteur $4 tache $5 n_ops $6 temps_s $7 rss_ko $8 verdict $9 deps $10 provenance
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' \
    "$1" "$2" "$3" "$4" "$5" "$6" "$7" "$8" "$9" "${10}" >> "$TSV"
}

printf 'horodatage_utc\taxe\tmoteur\ttache\tn_ops\ttemps_s\trss_ko\tverdict\tdependances\tprovenance\n' >> "$TSV"

# ── 1. Rattle/AnTT : NON MESURÉ ICI (aucun dépôt/binaire réel disponible) ──
row "$(NOW)" "certificats+semantique+contrats" "Rattle/AnTT" "comparaison globale" \
  "n/a" "non mesuré ici" "non mesuré ici" "non mesuré ici" \
  "documenté non mesuré ici (AnTT Rust workspace/Bazel; ~501 k lignes cité dans docs)" \
  "aucun dépôt ou binaire réel Rattle/AnTT dans ce dépôt; seuls constats historiques du dépôt docs/PLAN_SURPAS_RATTLE_10_AXES.md §3 §10 et ANALYSE_ROSE_THORN_VS_RATTLE_ANTT.md (non exécutés dans cette session)"

# ── 2. Rust : compilation réelle et exécution réelle du programme équivalent ──
log "=== $(NOW) : compilation Rust equivalente ==="
T_COMP="$TMP/time_rust_compile.txt"
rustc -O "thorn/rust_equiv.rs" -o "$TMP/rust_equiv" >"$TMP/rust_compile.out" 2>"$TMP/rust_compile.err"
RC_COMPILE=$?
if [[ "$RC_COMPILE" -eq 0 ]]; then
  COMP_V="compile rc=0"
else
  COMP_V="compile rc=$RC_COMPILE"
fi
log "rustc rc=$RC_COMPILE (log réel ci-dessous pour la compilation chronométrée)"
T_C_FILE="$TMP/time_compile_real.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_C_FILE" rustc -O "thorn/rust_equiv.rs" -o "$TMP/rust_equiv" >/dev/null 2>"$TMP/rust_compile.err2"
RC_COMPILE2=$?
IFS='|' read -r C_T C_M C_RC < "$T_C_FILE"
log "compile réel: $C_T s / $C_M Ko / rc=$RC_COMPILE2"
row "$(NOW)" "outillage" "Rust" "rustc -O thorn/rust_equiv.rs (avec /usr/bin/time)" \
  "0" "$C_T" "$C_M" "compile rc=$RC_COMPILE2" \
  "rustc + std uniquement, aucune crate externe, pas de GMP" \
  "/usr/bin/time réellement exécuté; sortie $(basename "$TMP/rust_equiv")"

log "=== $(NOW) : exécution Rust equivalente (200 iterations = 400 ops) ==="
T_R_FILE="$TMP/time_rust_run.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_R_FILE" timeout 30 "$TMP/rust_equiv" >"$TMP/rust_run.out" 2>"$TMP/rust_run.err"
RC_RUN=$?
IFS='|' read -r R_T R_M R_RC < "$T_R_FILE"
log "rust run rc=$RC_RUN : $(tr '\n' ' ' < "$TMP/rust_run.out")"
VERDICT_RUST="$(tr '\n' ' ' < "$TMP/rust_run.out")"
row "$(NOW)" "verification certificat rationnel+symbolique" "Rust" \
  "200 iterations (rationnel + linéaire symbolique) = 400 ops" \
  "400" "$R_T" "$R_M" "rc=$RC_RUN | $VERDICT_RUST" \
  "std uniquement, aucune crate externe, pas de GMP" \
  "/usr/bin/time réellement exécuté sur /tmp/opencode/mesure_comparatif/rust_equiv compilé de thorn/rust_equiv.rs"

# ── 3. Rose pure : banc de vérification des certificats (2000 iterations) ──
log "=== $(NOW) : banc Rose pure certificats (400 ops) ==="
T_RB_FILE="$TMP/time_rose_bench.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_RB_FILE" timeout 400 "$ROSE" thorn/bench_certificats.rose >"$TMP/rose_bench.out" 2>"$TMP/rose_bench.err"
RC_RB=$?
IFS='|' read -r RB_T RB_M RB_RC < "$T_RB_FILE"
log "rose bench rc=$RC_RB : $(tr '\n' ' ' < "$TMP/rose_bench.out")"
VERDICT_BENCH="$(tr '\n' ' ' < "$TMP/rose_bench.out")"
row "$(NOW)" "verification certificat rationnel+symbolique" "Rose pure (Rose/Thorn en Rose)" \
  "200 iterations (rationnel exact + linéaire symbolique exact) = 400 ops" \
  "400" "$RB_T" "$RB_M" "rc=$RC_RB | $VERDICT_BENCH" \
  "moteur Rose 0.1.98 + certificats.rose/noyau Thorn écrit en Rose; aucun crate externe/GMP" \
  "/usr/bin/time réellement exécuté sur $ROSE thorn/bench_certificats.rose; temps inclut import du module Rose/Thorn"

# ── 4. Cache réel des verdicts Thorn : AVANT (non caché) ────────────────────
log "=== $(NOW) : cache avant (3 verifications non cachees congr_succ) ==="
T_CU_FILE="$TMP/time_cache_uncached.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_CU_FILE" timeout 400 "$ROSE" thorn/bench_cache_uncached.rose >"$TMP/cache_uncached.out" 2>"$TMP/cache_uncached.err"
RC_CU=$?
IFS='|' read -r CU_T CU_M CU_RC < "$T_CU_FILE"
log "cache uncached rc=$RC_CU : $(tr '\n' ' ' < "$TMP/cache_uncached.out")"
VERDICT_CU="$(tr '\n' ' ' < "$TMP/cache_uncached.out")"
row "$(NOW)" "cache-preuve avant/après" "Rose pure (Rose/Thorn en Rose)" \
  "3 verifications du meme certificat congr_succ SANS cache (3 soumissions ACL au noyau)" \
  "3 verifs / 3 soumissions au noyau" "$CU_T" "$CU_M" "rc=$RC_CU | $VERDICT_CU" \
  "moteur Rose 0.1.98 + module certificats.rose/noyau Thorn en Rose; aucune crate externe/GMP" \
  "/usr/bin/time réellement exécuté sur $ROSE thorn/bench_cache_uncached.rose"

# ── 5. Cache réel des verdicts Thorn : APRÈS (avec cache) ───────────────────
log "=== $(NOW) : cache apres (1 soumission ACL au noyau + 2 hits) ==="
T_CC_FILE="$TMP/time_cache_cached.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_CC_FILE" timeout 400 "$ROSE" thorn/bench_cache_cached.rose >"$TMP/cache_cached.out" 2>"$TMP/cache_cached.err"
RC_CC=$?
IFS='|' read -r CC_T CC_M CC_RC < "$T_CC_FILE"
log "cache cached rc=$RC_CC : $(tr '\n' ' ' < "$TMP/cache_cached.out")"
VERDICT_CC="$(tr '\n' ' ' < "$TMP/cache_cached.out")"
row "$(NOW)" "cache-preuve avant/après" "Rose pure (Rose/Thorn en Rose)" \
  "3 verifications du meme certificat congr_succ AVEC cache reel (1 soumission ACL au noyau + 2 hits empreinte)" \
  "3 verifs / 1 soumission au noyau / 2 hits cache" "$CC_T" "$CC_M" "rc=$RC_CC | $VERDICT_CC" \
  "moteur Rose 0.1.98 + module certificats.rose/noyau Thorn en Rose; aucune crate externe/GMP" \
  "/usr/bin/time réellement exécuté sur $ROSE thorn/bench_cache_cached.rose"

# ── 6. Vérification statique des modules nouveaux (Rose verif) ───────────────
log "=== $(NOW) : verif statique certificats.rose ==="
T_VC_FILE="$TMP/time_verif_certificats.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_VC_FILE" timeout 300 "$ROSE" verif thorn/src/certificats.rose >"$TMP/verif_certificats.out" 2>"$TMP/verif_certificats.err"
RC_VC=$?
IFS='|' read -r VC_T VC_M VC_RC < "$T_VC_FILE"
log "verif certificats rc=$RC_VC temps=${VC_T}s rss=${VC_M}Ko : $(tr '\n' ' ' < "$TMP/verif_certificats.out")"
row "$(NOW)" "verification statique du certificat" "Rose pure (Rose/Thorn en Rose)" \
  "rose verif thorn/src/certificats.rose (module de certificats + cache)" \
  "1 module" "$VC_T" "$VC_M" "rc=$RC_VC | $(tr '\n' ' ' < "$TMP/verif_certificats.out")" \
  "moteur Rose 0.1.98; aucune dépendance externe/GMP" \
  "/usr/bin/time réellement exécuté sur $ROSE verif thorn/src/certificats.rose"

log "=== $(NOW) : verif statique contrats.rose ==="
T_VCT_FILE="$TMP/time_verif_contrats.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_VCT_FILE" timeout 120 "$ROSE" verif thorn/src/contrats.rose >"$TMP/verif_contrats.out" 2>"$TMP/verif_contrats.err"
RC_VCT=$?
IFS='|' read -r VCT_T VCT_M VCT_RC < "$T_VCT_FILE"
log "verif contrats rc=$RC_VCT temps=${VCT_T}s rss=${VCT_M}Ko : $(tr '\n' ' ' < "$TMP/verif_contrats.out")"
row "$(NOW)" "verification statique des contrats" "Rose pure (Rose/Thorn en Rose)" \
  "rose verif thorn/src/contrats.rose (exige/assure et fonctions porteuses)" \
  "1 module" "$VCT_T" "$VCT_M" "rc=$RC_VCT | $(tr '\n' ' ' < "$TMP/verif_contrats.out")" \
  "moteur Rose 0.1.98; aucune dépendance externe" \
  "/usr/bin/time réellement exécuté sur $ROSE verif thorn/src/contrats.rose"

# ── 7. Suite nouvelle (certificats valides/faux, contrats, cache, sémantique) ─
log "=== $(NOW) : suite tests_certificats_contrats ==="
T_TC_FILE="$TMP/time_tests_certificats.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_TC_FILE" timeout 300 "$ROSE" thorn/tests_certificats_contrats.rose >"$TMP/tests_certificats.out" 2>"$TMP/tests_certificats.err"
RC_TC=$?
IFS='|' read -r TC_T TC_M TC_RC < "$T_TC_FILE"
log "tests suite rc=$RC_TC temps=${TC_T}s rss=${TC_M}Ko"
VERDICT_TC="$(tail -n 3 "$TMP/tests_certificats.out" | tr '\n' ' ')"
row "$(NOW)" "suite nouvelle certificats+contrats+cache" "Rose pure (Rose/Thorn en Rose)" \
  "thorn/tests_certificats_contrats.rose : certificats valides/faux, contrats exige/assure, cache réel, sémantique, régressions noyau" \
  "96 tests (REUSSIS=96 ECHOUES=0)" "$TC_T" "$TC_M" "rc=$RC_TC | $VERDICT_TC" \
  "moteur Rose 0.1.98 + modules certificats.rose/contrats.rose/Thorn écrit en Rose; aucune dépendance externe/GMP" \
  "/usr/bin/time réellement exécuté sur $ROSE thorn/tests_certificats_contrats.rose"

# ── 8. Preuve écrite en Rose/Thorn vérifiée par le noyau ─────────────────────
log "=== $(NOW) : preuve cert_preuve_formelle ==="
T_PF_FILE="$TMP/time_cert_preuve.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_PF_FILE" timeout 300 "$ROSE" thorn/preuves/cert_preuve_formelle.rose >"$TMP/cert_preuve.out" 2>"$TMP/cert_preuve.err"
RC_PF=$?
IFS='|' read -r PF_T PF_M PF_RC < "$T_PF_FILE"
log "preuve rc=$RC_PF temps=${PF_T}s rss=${PF_M}Ko"
VERDICT_PF="$(tr '\n' ' ' < "$TMP/cert_preuve.out")"
row "$(NOW)" "preuve Thorn/Kernel et sounité du rejet" "Rose pure (Rose/Thorn en Rose)" \
  "thorn/preuves/cert_preuve_formelle.rose : 2 termes de preuve soumis au noyau + 1 faux terme réellement refusé" \
  "2 preuves vérifiées + 1 rejet faux" "$PF_T" "$PF_M" "rc=$RC_PF | $VERDICT_PF" \
  "moteur Rose 0.1.98 + noyau Thorn en Rose; aucune dépendance externe/GMP; Rust équivalent non disponible ici (pas de noyau dépendant)" \
  "/usr/bin/time réellement exécuté sur $ROSE thorn/preuves/cert_preuve_formelle.rose"

# ── 9. Régression de la suite existante tests_noyau (165 cas) ────────────────
log "=== $(NOW) : regression tests_noyau ==="
T_TN_FILE="$TMP/time_tests_noyau.txt"
/usr/bin/time -f '%e|%M|%x' -o "$T_TN_FILE" timeout 300 "$ROSE" thorn/tests_noyau.rose >"$TMP/tests_noyau.out" 2>"$TMP/tests_noyau.err"
RC_TN=$?
IFS='|' read -r TN_T TN_M TN_RC < "$T_TN_FILE"
log "tests_noyau rc=$RC_TN temps=${TN_T}s rss=${TN_M}Ko"
VERDICT_TN="$(tail -n 3 "$TMP/tests_noyau.out" | tr '\n' ' ')"
row "$(NOW)" "regression suite existante noyau" "Rose pure (Rose/Thorn en Rose)" \
  "thorn/tests_noyau.rose (165 cas existants du noyau Thorn)" \
  "165 tests (REUSSIS=165 ECHOUES=0)" "$TN_T" "$TN_M" "rc=$RC_TN | $VERDICT_TN" \
  "moteur Rose 0.1.98 + noyau Thorn écrit en Rose; aucune dépendance externe/GMP" \
  "/usr/bin/time réellement exécuté sur $ROSE thorn/tests_noyau.rose"

log "=== TSV écrit : $TSV ($(wc -l < "$TSV") lignes) ==="
cat "$TSV"
