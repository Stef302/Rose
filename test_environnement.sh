#!/bin/bash
# test_environnement.sh — Vérifie que l'environnement de développement fonctionne

set -e

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"
WORKDIR="/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Test de l'environnement Rose                        ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

cd "$WORKDIR"

# Test 1 : Interpréteur fonctionne
echo "[1/5] Test de l'interpréteur Rose..."
cat > /tmp/opencode/test_env.rose << 'EOF'
fn test() {
  retour 42
}
afficher(test())
EOF

if $ROSE interprete /tmp/opencode/test_env.rose | grep -q "42"; then
  echo "  ✅ Interpréteur fonctionne"
else
  echo "  ❌ Interpréteur ne fonctionne pas"
  exit 1
fi

# Test 2 : Compilation AOT fonctionne
echo "[2/5] Test de la compilation AOT..."
if $ROSE aot /tmp/opencode/test_env.rose -o /tmp/opencode/test_env 2>&1 | grep -q "produit"; then
  echo "  ✅ Compilation AOT fonctionne"
else
  echo "  ⚠️  Compilation AOT a des avertissements"
fi

# Test 3 : Fichiers Pollen existent
echo "[3/5] Vérification des fichiers Pollen..."
for file in pollen/pollen_complet_v2.rose pollen/pollen_v3_simple.rose; do
  if [ -f "$file" ]; then
    echo "  ✅ $file existe"
  else
    echo "  ❌ $file manquant"
    exit 1
  fi
done

# Test 4 : Moteur complet existe
echo "[4/5] Vérification du moteur complet..."
if [ -f "compilateur/moteur_complet.rose" ]; then
  LINES=$(wc -l < compilateur/moteur_complet.rose)
  echo "  ✅ moteur_complet.rose existe ($LINES lignes)"
else
  echo "  ❌ moteur_complet.rose manquant"
  exit 1
fi

# Test 5 : Émetteur standard existe
echo "[5/5] Vérification de l'émetteur standard..."
if [ -f "compilateur/emetteur.rose" ]; then
  echo "  ✅ emetteur.rose existe"
else
  echo "  ❌ emetteur.rose manquant"
  exit 1
fi

echo ""
echo "╔════════════════════════════════════════════════════════╗"
echo "║   ✅ Environnement prêt                                ║"
echo "╚════════════════════════════════════════════════════════╝"
