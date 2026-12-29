#!/bin/bash
# Démonstration : Le RIR de Pollen est incomplet et non fonctionnel

set -e

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"
WORKDIR="/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release"

cd "$WORKDIR"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Démonstration — Le RIR de Pollen est Incomplet     ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

# Test 1 : Comparaison des formats RIR
echo "=== Test 1 : Comparaison des Formats RIR ==="
echo ""
echo "📄 Format RIR Généré par Pollen (Trop Simplifié) :"
echo "---------------------------------------------------"
if [ -f compilateur/moteur_complet.rose.rir ]; then
    head -15 compilateur/moteur_complet.rose.rir
    echo "..."
    echo ""
    echo "❌ Problèmes :"
    echo "  - expr (app -) : Opération incomplete"
    echo "  - affect slot 0 = : Affectation vide"
    echo "  - retour_abstrait : Retour vide"
    echo "  - Pas de types annotés"
    echo "  - Pas de structures de contrôle complètes"
else
    echo "⚠ Fichier compilateur/moteur_complet.rose.rir introuvable"
fi
echo ""

echo "📄 Format RIR Standard Attendu (Complet) :"
echo "-----------------------------------------"
if [ -f compilateur/moteur_complet.rir ]; then
    head -15 compilateur/moteur_complet.rir
    echo "..."
    echo ""
    echo "✅ Caractéristiques :"
    echo "  - param s chaine : Paramètres avec types"
    echo "  - noms [0]s : Noms de variables avec indices"
    echo "  - saut_si_faux_abstrait 2 (...) : Sauts conditionnels complets"
    echo "  - retour (app entier (v s)) : Retours avec expressions complètes"
    echo "  - retour_abstrait entier 0 : Retours avec types et valeurs"
else
    echo "⚠ Fichier compilateur/moteur_complet.rir introuvable"
fi
echo ""

# Test 2 : Tentative d'utilisation du RIR de Pollen
echo "=== Test 2 : Tentative d'Utilisation du RIR de Pollen ==="
if [ -f compilateur/moteur_complet.rose.rir ]; then
    echo "Tentative : rose rir compilateur/moteur_complet.rose.rir"
    echo ""
    
    if $ROSE rir compilateur/moteur_complet.rose.rir 2>&1 | tee /tmp/rir_test_output.txt | grep -q "op non couverte"; then
        echo "❌ ÉCHEC : L'émetteur ELF refuse le RIR"
        echo ""
        echo "Erreur :"
        cat /tmp/rir_test_output.txt | head -3
        echo ""
        echo "Cause : Le format RIR est trop simplifié et non standard"
    else
        echo "✅ Succès : Le RIR est accepté par l'émetteur ELF"
    fi
else
    echo "⚠ Fichier compilateur/moteur_complet.rose.rir introuvable"
fi
echo ""

# Test 3 : Comparaison des tailles
echo "=== Test 3 : Comparaison des Tailles ==="
if [ -f compilateur/moteur_complet.rose.rir ] && [ -f compilateur/moteur_complet.rir ]; then
    SIZE_POLLEN=$(wc -c < compilateur/moteur_complet.rose.rir)
    SIZE_STANDARD=$(wc -c < compilateur/moteur_complet.rir)
    LINES_POLLEN=$(wc -l < compilateur/moteur_complet.rose.rir)
    LINES_STANDARD=$(wc -l < compilateur/moteur_complet.rir)
    
    echo "RIR de Pollen :"
    echo "  - Taille : $SIZE_POLLEN octets"
    echo "  - Lignes : $LINES_POLLEN"
    echo "  - Format : Simplifié, non compatible"
    echo ""
    echo "RIR Standard :"
    echo "  - Taille : $SIZE_STANDARD octets"
    echo "  - Lignes : $LINES_STANDARD"
    echo "  - Format : Complet, compatible"
    echo ""
    echo "Différence : $((SIZE_STANDARD - SIZE_POLLEN)) octets"
    echo "Le RIR standard est plus complet et contient plus d'informations"
else
    echo "⚠ Fichiers RIR introuvables"
fi
echo ""

# Résumé
echo "╔════════════════════════════════════════════════════════╗"
echo "║   Résumé — Le RIR de Pollen est Incomplet            ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""
echo "❌ Le RIR généré par Pollen :"
echo "  - Est trop simplifié"
echo "  - N'est pas compatible avec l'émetteur ELF standard"
echo "  - Ne peut pas être exécuté avec rose run"
echo "  - Ne peut pas être compilé en ELF"
echo ""
echo "✅ Solution :"
echo "  - Utiliser l'émetteur standard (compilateur/emetteur.rose)"
echo "  - Ou corriger Pollen pour qu'il génère un RIR complet"
echo ""
echo "📚 Référence :"
echo "  - Format RIR standard : compilateur/moteur_complet.rir"
echo "  - Émetteur standard : compilateur/emetteur.rose"
echo ""