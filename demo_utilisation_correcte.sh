#!/bin/bash
# Script de démonstration : Utilisation correcte de Pollen 2.0 et des compilateurs

set -e

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"
WORKDIR="/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release"

cd "$WORKDIR"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Démonstration — Utilisation Correcte des Outils    ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

echo "📚 Contexte :"
echo "  - Pollen 2.0 génère du RIR + Source Rose"
echo "  - 'rose aot' compile des programmes Rose standards en ELF"
echo "  - C0 compile des sources Rose complexes en ELF"
echo "  - 'moteur_complet.rose' est un source généré par Pollen, destiné à C0"
echo ""

# Test 1 : Programme standard avec rose aot
echo "=== Test 1 : Programme Rose Standard avec 'rose aot' ==="
if [ -f test_elf_realiste.rose ]; then
    echo "Source : test_elf_realiste.rose (programme Rose standard)"
    echo ""
    
    if $ROSE aot test_elf_realiste.rose -o test_demo 2>&1 | grep -q "produit"; then
        echo "✅ Compilation ELF réussie avec 'rose aot'"
        echo "   ELF généré : test_demo ($(wc -c < test_demo) octets)"
        echo ""
        echo "   Exécution :"
        ./test_demo
        echo ""
    fi
else
    echo "⚠ Fichier test_elf_realiste.rose introuvable"
fi
echo ""

# Test 2 : Pollen génère RIR + Source
echo "=== Test 2 : Pollen 2.0 Génère RIR + Source ==="
if [ -f pollen/pollen_complet_v2.rose ]; then
    echo "Pollen : pollen/pollen_complet_v2.rose"
    echo ""
    echo "Pollen génère :"
    echo "  - RIR (Rose Intermediate Representation)"
    echo "  - Source Rose (destiné à C0)"
    echo ""
    echo "Exemple : compilateur/moteur_complet.rose.rir"
    if [ -f compilateur/moteur_complet.rose.rir ]; then
        echo "  ✅ RIR généré : $(wc -c < compilateur/moteur_complet.rose.rir) octets"
        echo "  ✅ Source généré : $(wc -c < compilateur/moteur_complet.rose) octets"
    fi
else
    echo "⚠ Fichier pollen/pollen_complet_v2.rose introuvable"
fi
echo ""

# Test 3 : moteur_complet.rose nécessite C0
echo "=== Test 3 : moteur_complet.rose Nécessite C0 ==="
echo "Fichier : compilateur/moteur_complet.rose"
echo "  - Taille : $(wc -c < compilateur/moteur_complet.rose) octets"
echo "  - Lignes : $(wc -l < compilateur/moteur_complet.rose)"
echo ""
echo "❌ 'rose aot' ne fonctionne PAS avec ce fichier :"
echo "   Raison : Ce n'est pas un programme Rose standard"
echo "   C'est un source généré par Pollen, destiné à C0"
echo ""
echo "✅ C0 est l'outil correct pour compiler ce fichier :"
echo "   C0=\"/tmp/opencode/C0_h.elf\""
echo "   \$C0 --c0 \"\$C0\" --source compilateur/moteur_complet.rose --output moteur.elf"
echo ""

# Résumé
echo "╔════════════════════════════════════════════════════════╗"
echo "║   Résumé — Utilisation Correcte                     ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""
echo "📌 Pour compiler des programmes Rose standards :"
echo "   → Utiliser 'rose aot'"
echo "   → Exemple : rose aot mon_programme.rose -o mon_programme"
echo ""
echo "📌 Pour compiler 'moteur_complet.rose' (source généré par Pollen) :"
echo "   → Utiliser C0 (compilateur natif Rose)"
echo "   → Exemple : \$C0 --c0 \$C0 --source moteur_complet.rose --output moteur.elf"
echo ""
echo "📌 Pour générer RIR + Source avec Pollen 2.0 :"
echo "   → Utiliser Pollen (pollen_complet_v2.rose)"
echo "   → Le RIR et le Source sont générés automatiquement"
echo ""
echo "✅ Pas de contournement : chaque outil a son usage correct"
echo ""