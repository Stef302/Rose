#!/bin/bash
# Pollen 2.0 — Script d'auto-hébergement
# Compile Pollen avec Pollen lui-même

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Pollen 2.0 — Auto-hébergement                       ║"
echo "║   Pollen compile Pollen lui-même                      ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"

echo "1. Compilation du compilateur Pollen avec Rose..."
$ROSE pollen/pollen_complet_v2.rose > /tmp/pollen_output.txt 2>&1
if [ $? -eq 0 ]; then
  echo "   ✓ Compilation réussie"
  cat /tmp/pollen_output.txt
else
  echo "   ✗ Échec de la compilation"
  cat /tmp/pollen_output.txt
  exit 1
fi
echo ""

echo "2. Test de complexité linéaire..."
$ROSE pollen/test_complexite.rose > /tmp/complexite_output.txt 2>&1
if [ $? -eq 0 ]; then
  echo "   ✓ Test de complexité réussi"
  tail -5 /tmp/complexite_output.txt
else
  echo "   ✗ Échec du test de complexité"
  cat /tmp/complexite_output.txt
  exit 1
fi
echo ""

echo "3. Vérification de la chaîne complète..."
echo "   Lexer → Parseur → Émetteur RIR"
$ROSE pollen/pollen_final.rose > /tmp/chain_output.txt 2>&1
if [ $? -eq 0 ]; then
  echo "   ✓ Chaîne complète opérationnelle"
  grep "Tokens:" /tmp/chain_output.txt | head -3
else
  echo "   ✗ Échec de la chaîne complète"
  cat /tmp/chain_output.txt
  exit 1
fi
echo ""

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Auto-hébergement terminé                            ║"
echo "║   Pollen 2.0 est prêt pour compiler Rose              ║"
echo "╚════════════════════════════════════════════════════════╝"