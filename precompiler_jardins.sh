#!/bin/bash
# Précompile les fichiers jardins/ et crée un fichier combiné

set -e

echo "=== Précompilation des fichiers jardins/ ==="

# Fichiers à précompiler
FICHIERS=("jardins/formel.rose" "jardins/math.rose" "jardins/hachage.rose")

# Créer un fichier temporaire pour le RIR combiné
RIR_COMBINE="/tmp/jardins_combine.rir"
echo "rir" > "$RIR_COMBINE"

for FICHIER in "${FICHIERS[@]}"; do
    echo "Compilation de $FICHIER..."
    
    # Compiler le fichier avec Pollen
    ./rose/target/release/rose run pollen/pollen_auto_emit.rose "$FICHIER" "/tmp/$(basename "$FICHIER").rir" 2>&1 | grep -E "POLLEN_MESURE|Erreur" || true
    
    # Ajouter le contenu au RIR combiné (en enlevant la première ligne "rir")
    if [ -f "/tmp/$(basename "$FICHIER").rir" ]; then
        tail -n +2 "/tmp/$(basename "$FICHIER").rir" >> "$RIR_COMBINE"
        echo "  → Ajouté au RIR combiné"
    fi
done

echo ""
echo "=== RIR combiné créé : $RIR_COMBINE ==="
wc -l "$RIR_COMBINE"

# Créer un fichier source combiné (sans les imports)
echo ""
echo "=== Création du fichier source combiné ==="

SOURCE_COMBINE="/tmp/moteur_complet_sans_imports.rose"
grep -v "^importer" compilateur/moteur_complet.rose > "$SOURCE_COMBINE"

echo "Fichier source combiné : $SOURCE_COMBINE"
wc -l "$SOURCE_COMBINE"

echo ""
echo "=== Prochaine étape ==="
echo "Compiler $SOURCE_COMBINE avec le RIR combiné"