#!/bin/bash
# Pollen 2.0 — Mesure de la mémoire utilisée
# Mesure la consommation mémoire de Pollen pendant la compilation

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Pollen 2.0 — Mesure de la mémoire                   ║"
echo "║   Consumption mémoire pendant la compilation          ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"

echo "1. Test avec 1000 fonctions (43,780 octets)..."
echo "   Mesure de la mémoire avec /usr/bin/time..."
/usr/bin/time -v $ROSE pollen/test_moteur_complet.rose > /tmp/mem_test_1000.txt 2>&1
if [ $? -eq 0 ]; then
  echo "   ✓ Test réussi"
  grep "Maximum resident set size" /tmp/mem_test_1000.txt
else
  echo "   ✗ Échec du test"
  cat /tmp/mem_test_1000.txt
  exit 1
fi
echo ""

echo "2. Test avec 30,000 lignes (230,670 octets)..."
echo "   Mesure de la mémoire avec /usr/bin/time..."
/usr/bin/time -v $ROSE pollen/test_reel.rose > /tmp/mem_test_30000.txt 2>&1
if [ $? -eq 0 ]; then
  echo "   ✓ Test réussi"
  grep "Maximum resident set size" /tmp/mem_test_30000.txt
else
  echo "   ✗ Échec du test"
  cat /tmp/mem_test_30000.txt
  exit 1
fi
echo ""

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Mesure de mémoire terminée                          ║"
echo "╚════════════════════════════════════════════════════════╝"