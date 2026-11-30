#!/usr/bin/env bash
# parler-llm-chat.sh — lanceur CLI de la couche conversationnelle Rose pur.
#
#   scripts/parler-llm-chat.sh "bonjour"
#   LLM_CHAT_MODELE=/chemin/modele.txt scripts/parler-llm-chat.sh "bonjour"
#
# Le modèle est CHARGÉ depuis un fichier texte d'entiers (liste plate écrite
# par md_creer/md_apprendre, un entier par token séparateur quelconque).
# AUCUN modèle par défaut, AUCUN téléchargement, AUCUNE réponse codée en dur :
# sans fichier de modèle, le lanceur REFUSE explicitement (code 3).
# Il reste donc utilisable (refus propre) même avant que modele.rose existe.
#
# ROSE_SANS_JIT=1 est OBLIGATOIRE (isolation d'import et boucles imbriquées).
# Le pilote Rose est généré dans /tmp/opencode puis supprimé à la fin : tout
# le calcul (tokenisation, boucle, température, décodage, métriques) est Rose.
set -uo pipefail
RACINE="$(cd "$(dirname "$0")/.." && pwd)"
cd "$RACINE" || exit 1
ROSE="${ROSE_BIN:-$RACINE/rose/target/release/rose}"
SRC_MODELE="$RACINE/briques/ia/llm_chat/modele.rose"
MODELE="${LLM_CHAT_MODELE:-$RACINE/briques/ia/llm_chat/modele.txt}"

refuser() {
  echo "Aucun modèle entraîné n'est disponible." >&2
  echo "Raison : $1" >&2
  echo "Entraînez un modèle avec briques/ia/llm_chat/modele.rose puis sauvegardez" >&2
  echo "sa liste plate d'entiers dans : $MODELE" >&2
  echo "Aucun fallback, aucune réponse codée en dur : la génération est refusée." >&2
  exit 3
}

if [[ ! -x "$ROSE" ]]; then
  echo "Binaire Rose introuvable ou non exécutable : $ROSE" >&2
  exit 2
fi
if [[ $# -lt 1 || -z "$1" ]]; then
  echo "Usage : $0 <message>" >&2
  echo "  ex.  : $0 \"bonjour rose\"" >&2
  exit 1
fi
if [[ ! -r "$SRC_MODELE" ]]; then
  refuser "le cœur md_* n'est pas présent ($SRC_MODELE)."
fi
if [[ ! -r "$MODELE" ]]; then
  refuser "aucun fichier de modèle sauvegardé ($MODELE)."
fi

TMP_DIR="${TMPDIR:-/tmp/opencode}"
mkdir -p "$TMP_DIR" || { echo "Répertoire temporaire inaccessible : $TMP_DIR" >&2; exit 2; }
PILOTE="$(mktemp "$TMP_DIR/parler-llm-chat.XXXXXX.rose")" || exit 2
trap 'rm -f "$PILOTE"' EXIT

sed -e "s|__RACINE__|$RACINE|g" -e "s|__MODELE__|$MODELE|g" > "$PILOTE" <<'PILOTE_ROSE'
# Pilote généré par scripts/parler-llm-chat.sh — code Rose, pas un fallback.
importer "__RACINE__/briques/ia/llm_chat/conversation.rose"
importer "__RACINE__/briques/ia/llm_chat/modele.rose"

$modele = gen_modele_depuis_texte(lire_texte("__MODELE__"))
si (gen_modele_absent($modele) == vrai) {
  afficher(cv_refus_modele())
  quitter(3)
}
si (md_est_valide($modele) == faux) {
  afficher("Aucun modèle entraîné valide n'est disponible (liste d'entiers incorrecte).")
  quitter(3)
}

$tok = dc_apprendre(160)
$message = argument(0)
$ring = cv_preparer_tour($tok, cv_ring_creer(), $message)
$sortie = [-1]
$etat = 7
$pas = 0
$max_pas = 16
tant_que ($pas < $max_pas) {
  $contexte = cv_ring_tokens($ring)
  $dist = md_sortie($modele, $contexte, $pas)
  $choix = gen_pas($dist, 1, $etat, gen_E())
  $t = $choix[0]
  $etat = $choix[1]
  si ($t == dc_eos()) {
    $pas = $max_pas
  } sinon {
    si ($sortie[0] == -1) { $sortie = [t] } sinon { joindre($sortie, $t) }
    $ring = cv_ring_ajouter($ring, $t)
  }
  $pas = $pas + 1
}

$reponse = gen_texte($sortie, $tok)
afficher(cv_format_reponse($reponse))
afficher("reuse=" + chaine(cv_reuse($message, $reponse))
  + " coherence=" + chaine(cv_coherence($message, $reponse)))
PILOTE_ROSE

env ROSE_SANS_JIT=1 "$ROSE" "$PILOTE" "$1"
rc=$?
rm -f "$PILOTE"
exit "$rc"
