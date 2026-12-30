#!/bin/bash
# Test de l'optimisation O(n) sur Pollen

echo "=== TEST OPTIMISATION POLLEN O(n) ==="
echo ""
echo "1. Compilation petits fichiers (référence rapide) :"
time /home/clausake/Stefan/ROSE/rose/target/release/rose pollen/pollen_complet_v2.rose jardins/listes.rose 2>&1 | grep -E "Tokens:|real"
echo ""
time /home/clausake/Stefan/ROSE/rose/target/release/rose pollen/pollen_complet_v2.rose jardins/math.rose 2>&1 | grep -E "Tokens:|real"
echo ""
echo "2. Compilation moteur_complet.rose (test complet) :"
echo "   (Cela peut prendre plusieurs minutes...)"
echo ""
time /home/clausake/Stefan/ROSE/rose/target/release/rose pollen/pollen_complet_v2.rose compilateur/moteur_complet.rose 2>&1 | tee /tmp/pollen_optim_test.log | grep -E "Tokens:|real"
echo ""
echo "=== FIN TEST ==="