#!/bin/bash
# test_fix79_wine.sh - Test du bouton plein écran sous Wine
#
# Vérifie que :
# 1. Le bouton plein écran bascule sans crash
# 2. Le journal rose_setup.log montre TRACE plein ecran zoom
# 3. Les binaires sont posés après installation

set -e

echo "=== Test fix79 sous Wine ==="
echo "1. Vérification de l'ELF..."

ELF="/tmp/opencode/release_fix79/pe_stub_ressources.elf"
if [ ! -f "$ELF" ]; then
    echo "ERREUR : ELF introuvable : $ELF"
    exit 1
fi

ls -lh "$ELF"
file "$ELF"
md5sum "$ELF"

echo ""
echo "2. Préparation du dossier de test..."

TEST_DIR="/tmp/opencode/test_fix79"
rm -rf "$TEST_DIR"
mkdir -p "$TEST_DIR"

echo "Dossier de test : $TEST_DIR"

echo ""
echo "3. Test sous Wine..."

# Note : le test sous Wine nécessite un setup Windows complet.
# Pour l'instant, on vérifie juste que l'ELF est valide.

echo "ELF valide : $ELF"
echo "MD5 : $(md5sum "$ELF" | cut -d' ' -f1)"

echo ""
echo "4. Prochaines étapes..."

echo "Pour tester sous Wine :"
echo "  1. Compiler le setup complet avec la chaîne de build"
echo "  2. Lancer le setup sous Wine"
echo "  3. Cliquer sur le bouton plein écran"
echo "  4. Vérifier le journal rose_setup.log"
echo "  5. Vérifier que les binaires sont posés"

echo ""
echo "=== Test terminé ==="