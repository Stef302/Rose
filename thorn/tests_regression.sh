#!/usr/bin/env bash
# ═══════════════════════════════════════════════════════════════════════════
# thorn/tests_regression.sh — garde-fou de non-régression de Thorn.
#
# Joue TOUTES les suites Thorn depuis la racine du dépôt et vérifie, pour
# chaque cas, le code de sortie ET les chaînes de sortie (les verdicts
# stables sont comparés à l'octet près). Aucun cas n'est sauté
# silencieusement : la liste PREVUS est comparée à la liste des cas réellement
# exécutés, et un seul échec rend un code non nul.
#
# Compteurs : les suites dont le nombre de cas est stable sont épinglés
# (35 → plancher pour tests_noyau, qui peut grandir ; 8 / 19 / 12 épinglés
# ailleurs). Le nombre OBSERVÉ est toujours affiché dans le bilan.
#
# Usage : bash thorn/tests_regression.sh
#   (le script se place lui-même à la racine du dépôt, quel que soit le
#    répertoire courant ; il réutilise rose/target/release/rose s'il est
#    exécutable, sinon il compile le binaire --bin rose).
# ═══════════════════════════════════════════════════════════════════════════

set -uo pipefail
# Volontairement PAS de `set -e` : on joue tous les cas et on dresse un
# bilan complet, même si l'un d'eux échoue.

RACINE=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
cd "$RACINE" || { echo "impossible d'entrer dans $RACINE" >&2; exit 1; }

# cargo peut vivre dans ~/.cargo/bin sans être dans le PATH de l'appelant.
if ! command -v cargo >/dev/null 2>&1 && [[ -x "$HOME/.cargo/bin/cargo" ]]; then
  export PATH="$HOME/.cargo/bin:$PATH"
fi

ROSE="rose/target/release/rose"

# Profil par défaut = 34 cas rapides. `--complet` ajoute 6 suites plus lourdes.
COMPLET=0
for _arg in "$@"; do
  [[ "$_arg" == "--complet" ]] && COMPLET=1
done

# Garde-fou anti-boucle : aucune commande ne peut bloquer la porte indéfiniment.
# 124 = timeout (rc renvoyé par coreutils timeout), jamais un verdict valide.
TIMEOUT="${THORN_TIMEOUT:-120}"
if ! command -v timeout >/dev/null 2>&1; then
  echo "AVERTISSEMENT: timeout absent — garde-fou désactivé" >&2
  TIMEOUT=""
fi

# Couleurs uniquement sur un terminal, comme dans tester.sh.
rouge=""; vert=""; gras=""; reset=""
if [ -t 1 ]; then
  rouge=$(printf '\033[31m'); vert=$(printf '\033[32m')
  gras=$(printf '\033[1m'); reset=$(printf '\033[0m')
fi

# ── Binaire Rose : réutilisation ou compilation ────────────────────────────
binaire_prêt() { [[ -x "$ROSE" ]] && "$ROSE" version >/dev/null 2>&1; }

if ! binaire_prêt; then
  echo "${gras}── Compilation du binaire Rose (--bin rose) ─────────────────${reset}"
  # RUSTFLAGS vide : sur x86_64 le +crt-static de rose/.cargo/config.toml
  # produit un static-pie que le chargeur du runner CI ne démarre pas.
  if ! (cd rose && RUSTFLAGS="" cargo build --release --bin rose); then
    echo "${rouge}✗ compilation de Rose échouée — bilan impossible${reset}" >&2
    exit 1
  fi
fi
if ! binaire_prêt; then
  echo "${rouge}✗ binaire Rose inutilisable après compilation : $ROSE${reset}" >&2
  exit 1
fi
echo "Binaire Rose : $ROSE ($("$ROSE" version 2>/dev/null || echo 'version ?'))"
echo

# ── Moteur de vérification ─────────────────────────────────────────────────
SORTIE=""
RC=0
TOTAL=0
PASS=0
FAIL=0
FAITS=()
OBSERVES=()

# Liste nominative des cas attendus : sert de garde-fou contre un cas
# silencieusement omis (comparée à FAITS en fin de course).
PREVUS=(
  "verif lexeur.rose" "verif analyse.rose" "verif noyau.rose"
  "verif tactiques.rose" "verif bibliotheque.rose" "verif principal.rose"
  "tests_noyau.rose" "tests_noyau.rose : >=35 cas"
  "tests_noyau.rose : REUSSIS ancré" "tests_pilote.rose : REUSSIS ancré"
  "pilote sans argument (rc=2)"
  "tests_syntaxe.rose" "tests_tactiques.rose" "tests_pilote.rose"
  "bibliotheque.rose (10 lemmes)" "pilote --demo (5/5)" "pilote --demo : aucun ÉCHEC"
  "pilote --aide" "contre-exemple 0=1 (doit échouer)"
  "contre-exemple : aucune preuve acceptée"
  "exemple .thn ex10_ok" "exemple .thn ex10_echec"
  "exemple .thn ex12_numeros" "exemple .thn ex13_refus_succ"
  "exemple .thn ex14_existe_intro" "exemple .thn ex15_existe_intro_refus"
  ".thn pnp p_sous_np_jouet" ".thn pnp certificat_jouet"
  ".thn pnp p_eg_np refusé" ".thn pnp np_sous_p refusé"
  ".thn --trace identite (lam)" ".thn --trace p_sous_np (multi-Pi)"
  ".thn --axioms transparence" "--demo --axioms transparence"
)
if [ "$COMPLET" -eq 1 ]; then
  PREVUS+=( "complet algebre" "complet ordres" "complet hierarchie" \
            "complet instances" "complet entiers" "complet anneaux" )
fi

# Exécute une commande et mémorise sa sortie fusionnée et son code dans
# SORTIE et RC (variables globales, volontairement).
executer() {
  if [ -n "$TIMEOUT" ]; then
    SORTIE=$(timeout "$TIMEOUT" "$@" 2>&1)
  else
    SORTIE=$("$@" 2>&1)
  fi
  RC=$?
}

# Vérifie la dernière exécution. $1 = nom du cas, $2 = code attendu,
# $3... = chaînes qui DOIVENT apparaître (recherche littérale).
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
    printf '  %s✓%s %s\n' "$vert" "$reset" "$nom"
  else
    FAIL=$((FAIL + 1))
    printf '  %s✗%s %s\n' "$rouge" "$reset" "$nom"
    printf '      code attendu %s, obtenu %s\n' "$rc_attendu" "$RC"
    for motif in "$@"; do
      if [[ "$SORTIE" != *"$motif"* ]]; then
        printf '      chaîne absente : « %s »\n' "$motif"
      fi
    done
    printf '      sortie : %s\n' "$(printf '%s' "$SORTIE" | tr '\n' '|' | cut -c1-300)"
  fi
}

# Compteur ANCRÉ : exige une ligne entière `CLEF=VALEUR`, pas une sous-chaîne
# (sinon `REUSSIS=19` accepterait `REUSSIS=190`).
verifier_compteur() {
  local nom="$1" clef="$2" valeur="$3" ok=1
  TOTAL=$((TOTAL + 1))
  FAITS+=("$nom")
  [[ "$RC" -eq 0 ]] || ok=0
  printf '%s\n' "$SORTIE" | grep -Fxq "$clef=$valeur" || ok=0
  if [[ "$ok" -eq 1 ]]; then
    PASS=$((PASS + 1))
    printf '  %s✓%s %s (%s=%s)\n' "$vert" "$reset" "$nom" "$clef" "$valeur"
  else
    FAIL=$((FAIL + 1))
    printf '  %s✗%s %s : ligne « %s=%s » absente (rc=%s)\n' \
      "$rouge" "$reset" "$nom" "$clef" "$valeur" "$RC"
  fi
}

# Vérifie l'ABSENCE de chaînes dans la dernière exécution.
verifier_sans() {
  local nom="$1" rc_attendu="$2"; shift 2
  local ok=1 motif
  TOTAL=$((TOTAL + 1))
  FAITS+=("$nom")
  [[ "$RC" -eq "$rc_attendu" ]] || ok=0
  for motif in "$@"; do
    [[ "$SORTIE" != *"$motif"* ]] || ok=0
  done
  if [[ "$ok" -eq 1 ]]; then
    PASS=$((PASS + 1))
    printf '  %s✓%s %s\n' "$vert" "$reset" "$nom"
  else
    FAIL=$((FAIL + 1))
    printf '  %s✗%s %s\n' "$rouge" "$reset" "$nom"
    printf '      code attendu %s, obtenu %s\n' "$rc_attendu" "$RC"
    for motif in "$@"; do
      if [[ "$SORTIE" == *"$motif"* ]]; then
        printf '      chaîne interdite présente : « %s »\n' "$motif"
      fi
    done
  fi
}

# Vérifie que le compteur d'une suite (ligne « CLEF=N ») est >= plancher.
# Sert de garde-fou si des cas sont retirés d'une suite ; la suite peut en
# revanche grandir sans casser la CI (le nombre observé est affiché).
verifier_plancher() {
  local nom="$1" clef="$2" plancher="$3"
  local ligne valeur ok=1
  TOTAL=$((TOTAL + 1))
  FAITS+=("$nom")
  ligne=$(printf '%s\n' "$SORTIE" | grep -F -- "$clef" | tail -n 1)
  valeur=$(printf '%s' "$ligne" | grep -oE '[0-9]+' | head -n 1)
  if [[ -z "$valeur" || "$valeur" -lt "$plancher" ]]; then ok=0; fi
  OBSERVES+=("$clef=$valeur")
  if [[ "$ok" -eq 1 ]]; then
    PASS=$((PASS + 1))
    printf '  %s✓%s %s (observé %s)\n' "$vert" "$reset" "$nom" "$valeur"
  else
    FAIL=$((FAIL + 1))
    printf '  %s✗%s %s (observé « %s », plancher %s)\n' "$rouge" "$reset" "$nom" "${valeur:-absent}" "$plancher"
  fi
}

echo "${gras}── 1. Vérification statique des 6 modules ───────────────────────${reset}"
for module in lexeur analyse noyau tactiques bibliotheque principal; do
  executer "$ROSE" verif "thorn/src/$module.rose"
  verifier "verif $module.rose" 0 "vérifié"
done
echo

echo "${gras}── 2. Suites de tests Thorn ──────────────────────────────────────${reset}"
executer "$ROSE" thorn/tests_noyau.rose
verifier "tests_noyau.rose" 0 "ECHOUES=0" "RESULTAT: OK"
verifier_plancher "tests_noyau.rose : >=35 cas" "REUSSIS" 35
verifier_compteur "tests_noyau.rose : REUSSIS ancré" "REUSSIS" 173

executer "$ROSE" thorn/tests_syntaxe.rose
verifier "tests_syntaxe.rose" 0 "OK = 8   ECHEC = 0"

executer "$ROSE" thorn/tests_tactiques.rose
verifier "tests_tactiques.rose" 0 "REUSSIS=19" "ECHOUES=0" "RESULTAT: OK"

executer "$ROSE" thorn/tests_pilote.rose
verifier "tests_pilote.rose" 0 "REUSSIS=40" "ECHOUES=0" "RESULTAT: OK"
verifier_compteur "tests_pilote.rose : REUSSIS ancré" "REUSSIS" 40
echo

echo "${gras}── 3. Bibliothèque de lemmes, pilote et contre-exemple ───────────${reset}"
executer "$ROSE" thorn/src/bibliotheque.rose
verifier "bibliotheque.rose (10 lemmes)" 0 \
  "Thorn — bibliothèque de lemmes (vérification par le noyau)" \
  "10 lemme(s) vérifié(s), 0 échec(s)" "RESULTAT: OK"

executer "$ROSE" thorn/src/principal.rose --demo
verifier "pilote --demo (5/5)" 0 \
  "=== thorn/preuves/identite.thn ===" "OK identite" \
  "=== thorn/preuves/reflexivite.thn ===" "OK reflexivite" \
  "=== thorn/preuves/symetrie.thn ===" "OK symetrie" \
  "=== thorn/preuves/associativite.thn ===" "OK associativite_plus" \
  "=== thorn/preuves/commutativite.thn ===" "OK commutativite_plus" \
  "5 théorème(s), 5 réussi(s)"
verifier_sans "pilote --demo : aucun ÉCHEC" 0 "ÉCHEC"

executer "$ROSE" thorn/src/principal.rose --aide
verifier "pilote --aide" 0 \
  "Thorn — pilote de démonstration (en Rose)" "Usage :" "--demo" "--aide"

# Code rc=2 : aucun fichier fourni au pilote (doit afficher l'usage, sans panic).
executer "$ROSE" thorn/src/principal.rose
verifier "pilote sans argument (rc=2)" 2 "Usage :" "--demo"

# Contre-exemple : 0 = 1 est FAUX. Le pilote DOIT refuser la preuve.
# Le libellé exact de la raison dépend du noyau (il a déjà changé) : on
# n'épingle que le verdict « ÉCHEC faux » et le bilan « 0 réussi(s) ».
# Le fichier est écrit dans un répertoire temporaire et nettoyé en sortie.
TMP_TEST=$(mktemp -d)
trap 'rm -rf "$TMP_TEST"' EXIT
CE="$TMP_TEST/contre_exemple_0_egal_1.thn"
cat > "$CE" <<'EOF'
théorème faux : 0 = 1
preuve reflexivite
fin
EOF
executer "$ROSE" thorn/src/principal.rose "$CE"
verifier "contre-exemple 0=1 (doit échouer)" 1 \
  "ÉCHEC faux" "1 théorème(s), 0 réussi(s)"
verifier_sans "contre-exemple : aucune preuve acceptée" 1 "OK faux"

echo
echo "${gras}── 4. Fichiers .thn : exemples, prototype, --trace ───────────────${reset}"

# Exemples historiques du pilote.
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex10_ok.thn
verifier "exemple .thn ex10_ok" 0 "OK ex10_refl_zero" "1 théorème(s), 1 réussi(s)"
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex10_echec.thn
verifier "exemple .thn ex10_echec" 1 "ÉCHEC ex10_faux" "1 théorème(s), 0 réussi(s)"

# Numéraux et succ : l'exemple positif passe, le négatif est refusé.
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex12_numeros.thn
verifier "exemple .thn ex12_numeros" 0 "OK un_egal_un" "OK succ_egal_succ" \
  "OK un_egal_succ_zero" "3 théorème(s), 3 réussi(s)"
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex13_refus_succ.thn
verifier "exemple .thn ex13_refus_succ" 1 \
  "ÉCHEC zero_different_de_un : réflexivité : les deux membres diffèrent" \
  "1 théorème(s), 0 réussi(s)"
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex14_existe_intro.thn
verifier "exemple .thn ex14_existe_intro" 0 "OK temoin_add" "OK temoin_zero" \
  "2 théorème(s), 2 réussi(s)"
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex15_existe_intro_refus.thn
verifier "exemple .thn ex15_existe_intro_refus" 1 \
  "ÉCHEC sans_temoin : existe_intro : aucun témoin entre 0 et 15" \
  "1 théorème(s), 0 réussi(s)"

# Preuves du prototype jouet : deux acceptées, deux refusées attendues.
executer "$ROSE" thorn/src/principal.rose thorn/pnp/preuves/p_sous_np_jouet.thn
verifier ".thn pnp p_sous_np_jouet" 0 "OK p_sous_np_jouet" "1 théorème(s), 1 réussi(s)"
executer "$ROSE" thorn/src/principal.rose thorn/pnp/preuves/certificat_jouet.thn
verifier ".thn pnp certificat_jouet" 0 "OK certificat_zero" "OK certificat_general" \
  "2 théorème(s), 2 réussi(s)"
executer "$ROSE" thorn/src/principal.rose thorn/pnp/preuves/p_eg_np_sans_preuve.thn
verifier ".thn pnp p_eg_np refusé" 1 \
  "ÉCHEC p_eg_np_sans_preuve : réflexivité : les deux membres diffèrent"
executer "$ROSE" thorn/src/principal.rose thorn/pnp/preuves/np_sous_p_sans_preuve.thn
verifier ".thn pnp np_sous_p refusé" 1 \
  "ÉCHEC np_sous_p_sans_preuve : réflexivité : les deux membres diffèrent"

# --trace : régression du crash sur lam (p_montrer) et sur but à plusieurs Π.
executer "$ROSE" thorn/src/principal.rose thorn/preuves/identite.thn --trace
verifier ".thn --trace identite (lam)" 0 "OK identite" "[trace]" "lam(" "regle ="
executer "$ROSE" thorn/src/principal.rose thorn/pnp/preuves/p_sous_np_jouet.thn --trace
verifier ".thn --trace p_sous_np (multi-Pi)" 0 "OK p_sous_np_jouet" \
  "[trace] p_sous_np_jouet but =" "lam(" \
  "[trace] p_sous_np_jouet regle = introduction/pi" "buts-restants ="

# Transparence des axiomes : option --axioms, absente sans l'option.
executer "$ROSE" thorn/src/principal.rose thorn/exemples/ex10_ok.thn --axioms
verifier ".thn --axioms transparence" 0 "OK ex10_refl_zero" \
  "[axioms] ex10_refl_zero :" "refl" "zero"
executer "$ROSE" thorn/src/principal.rose --demo --axioms
verifier "--demo --axioms transparence" 0 "5 théorème(s), 5 réussi(s)" \
  "[axioms] reflexivite : refl" "[axioms] associativite_plus : nat_rec"

if [ "$COMPLET" -eq 1 ]; then
  echo
  echo "${gras}── 5. Profil --complet : 6 suites supplémentaires ─────────────${reset}"
  executer_long() {
    local old="$TIMEOUT"
    TIMEOUT=240
    executer "$@"
    TIMEOUT="$old"
  }
  executer_long "$ROSE" thorn/tests_algebre.rose
  verifier "complet algebre" 0 "RESULTAT: OK" "34 lemme(s) vérifié(s), 0 échec(s)"
  executer_long "$ROSE" thorn/tests_ordres.rose
  verifier "complet ordres" 0 "RESULTAT: OK" "50 contrôle(s) réussi(s), 0 échec(s)"
  executer_long "$ROSE" thorn/tests_hierarchie.rose
  verifier "complet hierarchie" 0 "RESULTAT: OK" "19 contrôle(s) réussi(s), 0 échec(s)"
  executer_long "$ROSE" thorn/tests_instances.rose
  verifier "complet instances" 0 "RESULTAT: OK" "10 contrôle(s) réussi(s), 0 échec(s)"
  executer_long "$ROSE" thorn/tests_entiers.rose
  verifier "complet entiers" 0 "RESULTAT: OK" "5 contrôle(s) réussi(s), 0 échec(s)"
  executer_long "$ROSE" thorn/tests_anneaux.rose
  verifier "complet anneaux" 0 "RESULTAT: OK" "80 contrôle(s) réussi(s), 0 échec(s)"
fi

# ── Bilan ───────────────────────────────────────────────────────────────────
echo
echo "${gras}════════════════════════ BILAN ════════════════════════════════════${reset}"
printf '  cas exécutés : %s / %s attendus\n' "$TOTAL" "${#PREVUS[@]}"
printf '  %s✓%s réussis  : %s\n' "$vert" "$reset" "$PASS"
printf '  %s✗%s échoués  : %s\n' "$rouge" "$reset" "$FAIL"
printf '  compteurs observés : %s\n' "${OBSERVES[*]}"

# Garde-fou : aucun cas attendu ne doit manquer (pas de saut silencieux).
manquants=0
for nom in "${PREVUS[@]}"; do
  trouve=0
  for fait in "${FAITS[@]}"; do
    [[ "$fait" == "$nom" ]] && { trouve=1; break; }
  done
  if [[ "$trouve" -eq 0 ]]; then
    printf '  %s✗%s CAS NON EXÉCUTÉ : %s\n' "$rouge" "$reset" "$nom"
    manquants=$((manquants + 1))
  fi
done
if [[ "$manquants" -gt 0 ]]; then
  FAIL=$((FAIL + manquants))
fi

if [[ "$FAIL" -eq 0 && "$TOTAL" -eq "${#PREVUS[@]}" ]]; then
  echo "  ${vert}${gras}BILAN: OK${reset} — aucune régression"
  exit 0
else
  echo "  ${rouge}${gras}BILAN: ECHEC${reset} — $FAIL régression(s)"
  exit 1
fi
