#!/bin/bash
# Script pour compiler moteur_complet.rose avec Pollen

set -e

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"
WORKDIR="/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release"

cd "$WORKDIR"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Compilation de moteur_complet.rose avec Pollen 2.0  ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

# Vérifier que le fichier source existe
if [ ! -f compilateur/moteur_complet.rose ]; then
    echo "❌ Erreur : compilateur/moteur_complet.rose introuvable"
    exit 1
fi

echo "📄 Source : compilateur/moteur_complet.rose"
echo "   Taille : $(wc -c < compilateur/moteur_complet.rose) octets"
echo "   Lignes : $(wc -l < compilateur/moteur_complet.rose)"
echo ""

# Compiler avec Pollen
echo "🔨 Compilation avec Pollen 2.0..."
time ./workdir_final_pollen compilateur/moteur_complet.rose 2>&1 | tee /tmp/pollen_compile.log

echo ""
echo "✅ Compilation terminée"
echo ""

# Vérifier que le RIR a été généré
if [ -f compilateur/moteur_complet.rose.rir ]; then
    echo "📦 RIR généré : compilateur/moteur_complet.rose.rir"
    echo "   Taille : $(wc -c < compilateur/moteur_complet.rose.rir) octets"
    echo "   Lignes : $(wc -l < compilateur/moteur_complet.rose.rir)"
    echo ""
    
    # Afficher les premières lignes du RIR
    echo "📋 Aperçu du RIR :"
    head -20 compilateur/moteur_complet.rose.rir
    echo "..."
else
    echo "❌ Erreur : le RIR n'a pas été généré"
    exit 1
fi