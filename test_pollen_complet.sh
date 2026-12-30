#!/bin/bash
# Test complet : Pollen compile tous les fichiers .rose du projet
# Usage: ./test_pollen_complet.sh

set -e

ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"
POLLEN="pollen/pollen_complet_v2.rose"
EMETTEUR="pollen/emetteur_elf.rose"

echo "╔════════════════════════════════════════════════════════════════╗"
echo "║  TEST COMPLET : Pollen compile tous les fichiers .rose        ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo ""

# Compteur
TOTAL=0
SUCCESS=0
FAIL=0

# Trouver tous les fichiers .rose dans le projet (exclure tests et temporaires)
echo "🔍 Recherche des fichiers .rose..."
FICHIERS=$(find . -name "*.rose" -type f \
    ! -path "*/test_*" \
    ! -path "*/tmp/*" \
    ! -path "*/.git/*" \
    | sort)

echo "📁 Fichiers trouvés :"
echo "$FICHIERS" | wc -l
echo ""

# Tester chaque fichier
for fichier in $FICHIERS; do
    TOTAL=$((TOTAL + 1))
    NOM=$(basename "$fichier")
    echo -n "[$TOTAL] $NOM ... "
    
    # Compiler vers RIR
    RIR_SORTIE="${fichier}.rir"
    if timeout 10 $ROSE run $POLLEN "$fichier" > /dev/null 2>&1; then
        # Vérifier que le RIR a été généré
        if [ -f "$RIR_SORTIE" ]; then
            # Compiler vers ELF
            ELF_SORTIE="/tmp/pollen_complet_${TOTAL}_elf"
            if timeout 5 $ROSE comp $EMETTEUR "$RIR_SORTIE" -o "$ELF_SORTIE" > /dev/null 2>&1; then
                # Vérifier que l'ELF est valide
                if file "$ELF_SORTIE" | grep -q "ELF"; then
                    echo "✅ OK ($(wc -c < "$ELF_SORTIE") octets)"
                    SUCCESS=$((SUCCESS + 1))
                else
                    echo "❌ ELF invalide"
                    FAIL=$((FAIL + 1))
                fi
            else
                echo "❌ Échec compilation ELF"
                FAIL=$((FAIL + 1))
            fi
        else
            echo "❌ RIR non généré"
            FAIL=$((FAIL + 1))
        fi
    else
        echo "❌ Échec compilation RIR"
        FAIL=$((FAIL + 1))
    fi
done

echo ""
echo "╔════════════════════════════════════════════════════════════════╗"
echo "║  RÉSULTATS FINAUX                                              ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo "Total fichiers testés : $TOTAL"
echo "Succès               : $SUCCESS"
echo "Échecs               : $FAIL"
echo ""

if [ $FAIL -eq 0 ]; then
    echo "✅ TOUS LES FICHIERS COMPILLENT AVEC SUCCÈS !"
    exit 0
else
    echo "❌ Certains fichiers ont échoué"
    exit 1
fi