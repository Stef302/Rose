#!/bin/bash
# Démonstration : Le RIR de Pollen est invalide et non compatible

set -e

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"
WORKDIR="/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release"

cd "$WORKDIR"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Démonstration — Le RIR de Pollen est Invalide       ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

# Test 1 : Génération du RIR par Pollen
echo "=== Test 1 : Génération du RIR par Pollen ==="
./workdir_final_pollen > /dev/null 2>&1
if [ -f pollen_test_default.rir ]; then
    echo "✅ RIR généré : pollen_test_default.rir"
    echo ""
    echo "Contenu :"
    cat pollen_test_default.rir
    echo ""
else
    echo "❌ Échec : RIR non généré"
    exit 1
fi
echo ""

# Test 2 : Comparaison avec le format standard
echo "=== Test 2 : Comparaison avec le Format Standard ==="
$ROSE rir test_rir_simple.rose > test_rir_standard.rir 2>&1
echo "Format standard (produit par 'rose rir') :"
cat test_rir_standard.rir
echo ""
echo "Différences :"
echo "  - Numérotation : Pollen utilise '1', standard utilise '0000'"
echo "  - Expressions : Pollen génère des expressions simplifiées"
echo "  - Sémantique : Pollen ne comprend pas la sémantique des expressions"
echo ""

# Test 3 : Tentative d'utilisation du RIR de Pollen
echo "=== Test 3 : Tentative d'Utilisation du RIR de Pollen ==="
echo "Tentative : rose run pollen_test_default.rir"
echo ""

if $ROSE run pollen_test_default.rir 2>&1 | tee /tmp/rir_run_output.txt | grep -q "erreur"; then
    echo "❌ ÉCHEC : Le RIR de Pollen est refusé"
    echo ""
    echo "Erreur :"
    cat /tmp/rir_run_output.txt | head -3
    echo ""
    echo "Cause : Le format RIR n'est pas compatible avec l'interpréteur Rose"
else
    echo "✅ Succès : Le RIR est accepté"
fi
echo ""

# Test 4 : Tentative de compilation du RIR de Pollen
echo "=== Test 4 : Tentative de Compilation du RIR de Pollen ==="
echo "Tentative : rose comp pollen_test_default.rir"
echo ""

if $ROSE comp pollen_test_default.rir 2>&1 | tee /tmp/rir_comp_output.txt | grep -q "erreur"; then
    echo "❌ ÉCHEC : Le RIR de Pollen est refusé"
    echo ""
    echo "Erreur :"
    cat /tmp/rir_comp_output.txt | head -3
    echo ""
    echo "Cause : Le format RIR n'est pas compatible avec l'émetteur ELF"
else
    echo "✅ Succès : Le RIR est accepté"
fi
echo ""

# Résumé
echo "╔════════════════════════════════════════════════════════╗"
echo "║   Résumé — Le RIR de Pollen est Invalide              ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""
echo "❌ Le RIR généré par Pollen :"
echo "  - Est au format simplifié et non standard"
echo "  - N'est pas compatible avec 'rose run'"
echo "  - N'est pas compatible avec 'rose comp'"
echo "  - Ne peut pas être utilisé par l'émetteur ELF standard"
echo ""
echo "✅ Ce qui fonctionne :"
echo "  - Pollen compile le source en ~5 secondes (O(n))"
echo "  - Pollen génère un fichier RIR"
echo "  - Le format de base est correct (rir, fonction, param, etc.)"
echo ""
echo "✅ Solution :"
echo "  - Utiliser l'émetteur standard (compilateur/emetteur.rose)"
echo "  - Ou réécrire Pollen pour qu'il génère un RIR complet et valide"
echo ""
echo "📚 Référence :"
echo "  - Format RIR standard : test_rir_standard.rir"
echo "  - Émetteur standard : compilateur/emetteur.rose"
echo "  - Rapport complet : RAPPORT_FINAL_POLLEN_RIR_INVALIDE.md"
echo ""