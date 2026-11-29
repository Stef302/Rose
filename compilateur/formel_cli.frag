# ── formel : calcul formel en Rose pur (brique briques/maths/formel.rose) ──
#   rose formel "3x-7x"                    -> -4x
#   rose formel "x^2+2x" deriver x         -> 2 + 2x
#   rose formel "2x" integrer x            -> x²
#   rose formel "3x-7x" evaluer x=5         -> -20
si ($mc_cmd == "formel") {
  si ($mc_n < 3) { cli_err("rose formel : expression attendue"); quitter(1) }
  $fm_expr = argument(1)
  $fm_action = "simplifier"
  si ($mc_n >= 4) { $fm_action = argument(2) }
  $fm_sortie = ""
  si ($fm_action == "deriver") {
    si ($mc_n < 5) { cli_err("rose formel deriver : variable attendue"); quitter(1) }
    $fm_sortie = formel_deriver($fm_expr, argument(3))
  } sinon si ($fm_action == "integrer") {
    si ($mc_n < 5) { cli_err("rose formel integrer : variable attendue"); quitter(1) }
    $fm_sortie = formel_integrer($fm_expr, argument(3))
  } sinon si ($fm_action == "evaluer") {
    $fm_vals = table()
    $fm_k = 3
    tant_que ($fm_k < $mc_n) {
      $fm_a = argument($fm_k)
      $fm_pos = -1
      $fm_i = 0
      tant_que ($fm_i < longueur($fm_a)) {
        si (sous_chaine($fm_a, $fm_i, $fm_i + 1) == "=") { $fm_pos = $fm_i }
        $fm_i = $fm_i + 1
      }
      si ($fm_pos > 0) {
        $fm_nom = sous_chaine($fm_a, 0, $fm_pos)
        $fm_txt = sous_chaine($fm_a, $fm_pos + 1, longueur($fm_a))
        $fm_pair = [entier($fm_txt), 1]
        inserer($fm_vals, formel_var_id($fm_nom), $fm_pair)
      }
      $fm_k = $fm_k + 1
    }
    $fm_sortie = formel_evaluer($fm_expr, $fm_vals)
  } sinon si ($fm_action == "simplifier") {
    $fm_sortie = simplifier($fm_expr)
  } sinon {
    cli_err("rose formel : action inconnue : " + $fm_action)
    quitter(1)
  }
  ecrire_bytes("/dev/stdout", $fm_sortie + "\n")
  quitter(0)
}


