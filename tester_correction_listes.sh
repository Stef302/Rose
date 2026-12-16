#!/usr/bin/env bash
# Script de test de la correction de listes partagées
# À exécuter après rebuild du moteur

set -e

ROSE="${1:-/tmp/rose-aarch64-test}"

echo "=== Test 1 : Listes indépendantes ==="
cat > /tmp/test1_listes_independantes.rose << 'EOF'
fn teste() {
  $a = [""]
  $b = [""]
  >> "init: a.len=" + chaine(longueur($a)) + " b.len=" + chaine(longueur($b))
  joindre($a, "x")
  >> "apres: a.len=" + chaine(longueur($a)) + " b.len=" + chaine(longueur($b))
}
teste()
EOF

$ROSE /tmp/test1_listes_independantes.rose

echo ""
echo "=== Test 2 : Alias préservés ==="
cat > /tmp/test2_alias.rose << 'EOF'
fn teste() {
  $a = [""]
  $b = $a
  >> "a avant: " + chaine(longueur($a))
  >> "b avant: " + chaine(longueur($b))
  joindre($a, "x")
  >> "a apres: " + chaine(longueur($a))
  >> "b apres: " + chaine(longueur($b))
}
teste()
EOF

$ROSE /tmp/test2_alias.rose

echo ""
echo "=== Test 3 : tests_syntaxe.rose ==="
if [ -f thorn/tests_syntaxe.rose ]; then
  timeout 60 $ROSE thorn/tests_syntaxe.rose || echo "ÉCHEC : tests_syntaxe.rose a échoué ou timeout"
else
  echo "SKIP : thorn/tests_syntaxe.rose introuvable"
fi

echo ""
echo "=== Test 4 : tests_noyau.rose ==="
if [ -f thorn/tests_noyau.rose ]; then
  timeout 60 $ROSE thorn/tests_noyau.rose || echo "ÉCHEC : tests_noyau.rose a échoué ou timeout"
else
  echo "SKIP : thorn/tests_noyau.rose introuvable"
fi

echo ""
echo "=== Fin des tests ==="
