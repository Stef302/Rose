#!/bin/bash
# Validation du RIR généré par Pollen 2.0

RIR_FILE="compilateur/moteur_complet.rose.rir"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Validation du RIR généré par Pollen 2.0            ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

if [ ! -f "$RIR_FILE" ]; then
    echo "ERREUR: Fichier RIR introuvable: $RIR_FILE"
    exit 1
fi

echo "Fichier: $RIR_FILE"
echo "Taille: $(wc -c < "$RIR_FILE") octets"
echo ""

# Statistiques
FN_COUNT=$(grep -c "^fonction " "$RIR_FILE")
OP_COUNT=$(grep -E "^\s+[0-9]+ " "$RIR_FILE" | wc -l)
TOTAL_LINES=$(wc -l < "$RIR_FILE")

echo "=== Statistiques ==="
echo "Fonctions: $FN_COUNT"
echo "Opérations: $OP_COUNT"
echo "Lignes totales: $TOTAL_LINES"
echo ""

# Structure de base
echo "=== Structure ==="
if head -1 "$RIR_FILE" | grep -q "^rir$"; then
    echo "En-tête 'rir': ✓ oui"
else
    echo "En-tête 'rir': ✗ non"
fi

if grep -q "^fonction " "$RIR_FILE"; then
    echo "Mot-clé 'fonction': ✓ oui"
else
    echo "Mot-clé 'fonction': ✗ non"
fi

if grep -q "^  ops" "$RIR_FILE"; then
    echo "Section 'ops': ✓ oui"
else
    echo "Section 'ops': ✗ non"
fi
echo ""

# Instructions communes
echo "=== Instructions trouvées ==="
if grep -q "retour_abstrait" "$RIR_FILE"; then
    echo "retour_abstrait: ✓ oui"
else
    echo "retour_abstrait: ✗ non"
fi

if grep -q "affect slot" "$RIR_FILE"; then
    echo "affect slot: ✓ oui"
else
    echo "affect slot: ✗ non"
fi

if grep -q "expr (app" "$RIR_FILE"; then
    echo "expr (app: ✓ oui"
else
    echo "expr (app: ✗ non"
fi
echo ""

# Validation finale
VALID=true
ERRORS=0

if ! head -1 "$RIR_FILE" | grep -q "^rir$"; then
    echo "ERREUR: En-tête 'rir' manquant"
    ERRORS=$((ERRORS + 1))
    VALID=false
fi

if [ "$FN_COUNT" -eq 0 ]; then
    echo "ERREUR: Aucune fonction trouvée"
    ERRORS=$((ERRORS + 1))
    VALID=false
fi

if [ "$OP_COUNT" -eq 0 ]; then
    echo "ERREUR: Aucune opération trouvée"
    ERRORS=$((ERRORS + 1))
    VALID=false
fi

echo ""
if [ "$VALID" = true ]; then
    echo "╔════════════════════════════════════════════════════════╗"
    echo "║   ✓ VALIDATION RÉUSSIE                                 ║"
    echo "║   Le RIR est structurellement valide                   ║"
    echo "╚════════════════════════════════════════════════════════╝"
    exit 0
else
    echo "╔════════════════════════════════════════════════════════╗"
    echo "║   ✗ VALIDATION ÉCHOUÉE                                 ║"
    echo "║   $ERRORS erreur(s) trouvée(s)                        ║"
    echo "╚════════════════════════════════════════════════════════╝"
    exit 1
fi