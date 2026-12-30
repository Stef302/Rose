#!/bin/bash
# integrer_pollen_v4.sh — Intègre les composants des agents dans pollen_v4.rose

set -e

WORKDIR="/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release"
ROSE="/home/clausake/Stefan/ROSE/rose/target/release/rose"

echo "╔════════════════════════════════════════════════════════╗"
echo "║   Intégration Pollen v4                               ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

cd "$WORKDIR"

# Vérifier que les composants existent
echo "[1/6] Vérification des composants..."

if [ ! -f "pollen/pollen_lexer_parser.rose" ]; then
  echo "  ❌ pollen_lexer_parser.rose manquant"
  exit 1
fi
echo "  ✅ pollen_lexer_parser.rose existe"

if [ ! -f "pollen/pollen_emetteur.rose" ]; then
  echo "  ❌ pollen_emetteur.rose manquant"
  exit 1
fi
echo "  ✅ pollen_emetteur.rose existe"

# Tester chaque composant isolément
echo ""
echo "[2/6] Test du lexer/parser..."
if $ROSE interprete pollen/pollen_lexer_parser.rose > /tmp/opencode/test_lexer_parser.log 2>&1; then
  echo "  ✅ Lexer/Parser fonctionne"
else
  echo "  ❌ Lexer/Parser a des erreurs"
  cat /tmp/opencode/test_lexer_parser.log
  exit 1
fi

echo ""
echo "[3/6] Test de l'émetteur..."
if $ROSE interprete pollen/pollen_emetteur.rose > /tmp/opencode/test_emetteur.log 2>&1; then
  echo "  ✅ Émetteur fonctionne"
else
  echo "  ❌ Émetteur a des erreurs"
  cat /tmp/opencode/test_emetteur.log
  exit 1
fi

# Créer une version intégrée
echo ""
echo "[4/6] Création de la version intégrée..."

cat > pollen/pollen_v4_integre.rose << 'EOF_INTEGRATION'
# pollen_v4_integre.rose — Version intégrée du compilateur Pollen v4
#
# Composants intégrés :
#   - Lexer/Parser (depuis pollen_lexer_parser.rose)
#   - Émetteur (depuis pollen_emetteur.rose)

EOF_INTEGRATION

# Ajouter le code du lexer/parser
echo "# ══════════════════ LEXER/PARSER ══════════════════" >> pollen/pollen_v4_integre.rose
cat pollen/pollen_lexer_parser.rose >> pollen/pollen_v4_integre.rose

# Ajouter le code de l'émetteur
echo "" >> pollen/pollen_v4_integre.rose
echo "# ══════════════════ ÉMETTEUR ══════════════════" >> pollen/pollen_v4_integre.rose
cat pollen/pollen_emetteur.rose >> pollen/pollen_v4_integre.rose

# Ajouter le main
cat >> pollen/pollen_v4_integre.rose << 'EOF_MAIN'

# ══════════════════ COMPILATEUR COMPLET ══════════════════

fn compiler_fichier($source: chaine) -> chaine {
  afficher("╔════════════════════════════════════════════════════════╗")
  afficher("║   Pollen v4 — Compilateur Rose                        ║")
  afficher("║   Lexer → Parser → AST → Émetteur → Code valide      ║")
  afficher("╚════════════════════════════════════════════════════════╝")
  afficher("")
  
  # Étape 1 : Lexer
  afficher("[1/3] Lexage...")
  $tokens = pollen_scan($source)
  afficher("  → " + chaine(longueur($tokens)) + " tokens")
  
  # Étape 2 : Parser
  afficher("[2/3] Parsing...")
  $ast = parser_prog($tokens)
  afficher("  → " + chaine(longueur($ast)) + " nœuds AST")
  
  # Étape 3 : Émetteur
  afficher("[3/3] Émission...")
  $code = emettre_prog($ast)
  afficher("  → " + chaine(longueur($code)) + " octets de code généré")
  
  retour $code
}

fn main() {
  si (nb_arguments() >= 1) {
    $fichier = argument(0)
    afficher("Compilation de : " + $fichier)
    
    $source = lire_texte($fichier)
    si (longueur($source) == 0) {
      afficher("Erreur : impossible de lire " + $fichier)
      retour 1
    }
    
    $code = compiler_fichier($source)
    
    $output_file = $fichier + ".compiled.rose"
    ecrire_texte($output_file, $code)
    afficher("Code exporté : " + $output_file)
    
    afficher("")
    afficher("═════════════════ CODE GÉNÉRÉ ═════════════════")
    afficher($code)
    afficher("═══════════════════════════════════════════════")
  } sinon {
    afficher("Test avec un programme simple...")
    
    $source_test = "fn carre(x) { retour x * x }"
    $code = compiler_fichier($source_test)
    
    afficher("")
    afficher("═════════════════ CODE GÉNÉRÉ ═════════════════")
    afficher($code)
    afficher("═══════════════════════════════════════════════")
  }
}

main()
EOF_MAIN

echo "  ✅ Version intégrée créée : pollen/pollen_v4_integre.rose"

# Tester la version intégrée
echo ""
echo "[5/6] Test de la version intégrée..."
if $ROSE interprete pollen/pollen_v4_integre.rose > /tmp/opencode/test_integre.log 2>&1; then
  echo "  ✅ Version intégrée fonctionne"
else
  echo "  ❌ Version intégrée a des erreurs"
  cat /tmp/opencode/test_integre.log
  exit 1
fi

# Tester avec un programme complet
echo ""
echo "[6/6] Test avec programme complet..."
if [ -f "test_complet_pollen.rose" ]; then
  $ROSE interprete pollen/pollen_v4_integre.rose test_complet_pollen.rose > /tmp/opencode/test_complet.log 2>&1
  if [ $? -eq 0 ]; then
    echo "  ✅ Programme complet compilé"
    
    # Compiler le code généré
    if [ -f "test_complet_pollen.rose.compiled.rose" ]; then
      $ROSE comp test_complet_pollen.rose.compiled.rose -o /tmp/opencode/test_complet_bin > /tmp/opencode/test_comp.log 2>&1
      if [ $? -eq 0 ]; then
        echo "  ✅ Code généré compile avec rose comp"
        
        # Exécuter
        /tmp/opencode/test_complet_bin > /tmp/opencode/test_exec.log 2>&1
        if [ $? -eq 0 ]; then
          echo "  ✅ Binaire s'exécute"
          echo ""
          echo "Sortie :"
          cat /tmp/opencode/test_exec.log
        else
          echo "  ⚠️  Binaire a des erreurs d'exécution"
        fi
      else
        echo "  ⚠️  Code généré ne compile pas avec rose comp"
        cat /tmp/opencode/test_comp.log
      fi
    fi
  else
    echo "  ⚠️  Programme complet n'a pas compilé"
    cat /tmp/opencode/test_complet.log
  fi
else
  echo "  ⚠️  test_complet_pollen.rose manquant"
fi

echo ""
echo "╔════════════════════════════════════════════════════════╗"
echo "║   ✅ Intégration terminée                             ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""
echo "Fichiers créés :"
echo "  - pollen/pollen_v4_integre.rose"
echo ""
echo "Prochaines étapes :"
echo "  1. Tester sur moteur_complet.rose"
echo "  2. Valider le temps de compilation (O(n))"
echo "  3. Pousser les changements"
