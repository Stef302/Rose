#!/bin/bash
# Pollen 2.0 — Script de démonstration
# Compile et teste le compilateur complet

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Pollen 2.0 — Démonstration complète                 ║"
echo "║   Compilateur auto-hébergeable en Rose                ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"

echo "1. Test du lexer standalone..."
$ROSE pollen/lexer.rose
echo ""

echo "2. Test du parseur standalone..."
$ROSE pollen/parseur.rose
echo ""

echo "3. Test de l'émetteur RIR standalone..."
$ROSE pollen/emetteur_rir.rose
echo ""

echo "4. Test du compilateur complet..."
$ROSE pollen/pollen.rose
echo ""

echo "5. Test du compilateur final..."
$ROSE pollen/pollen_final.rose
echo ""

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Démonstration terminée                              ║"
echo "║   Pollen 2.0 est prêt pour l'auto-hébergement         ║"
echo "╚════════════════════════════════════════════════════════╝"