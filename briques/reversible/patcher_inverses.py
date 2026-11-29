#!/usr/bin/env python3
"""patcher_inverses.py — câble les INVERSES explicites dans le moteur Rose pur.

Aucun fichier .rs, aucune modification de rose/src/ : ce script n'écrit QUE
compilateur/moteur_complet.rose (source Rose généré puis patché). IDEMPOTENT :
si le marqueur est déjà présent, il ne fait rien.

Usage : python3 briques/reversible/patcher_inverses.py [racine_du_depot]
"""
import pathlib
import sys

root = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(
    __file__).resolve().parents[2]
comp = root / 'compilateur' / 'moteur_complet.rose'
lib = (root / 'briques' / 'reversible' / 'inverses.rose').read_text(encoding='utf-8')
src = comp.read_text(encoding='utf-8')

MARK = '# ── PATCH INVERSES (Rose pur, ZÉRO Rust)'
if MARK in src:
    print('DEJA PATCHE — rien écrit')
    sys.exit(0)


def replace_once(old, new, label):
    global src
    n = src.count(old)
    if n != 1:
        raise SystemExit('ANCRE %s : %d occurrence(s), attendu 1' % (label, n))
    src = src.replace(old, new, 1)


# ── 1. bibliothèque + helpers d'adresse absolue ──────────────────────────
anchor_end = '# ── FIN PATCH RÉVERSIBLE ─────────────────────────────────────────────'
embed = anchor_end + '\n\n' + MARK + '\n' + lib + r'''

# ── Adresses absolues des slots (identiques à read_slot / write_slot) ────
fn inv_abs_slot($base: entier, $fi: entier, $ix: entier) -> entier {
  $g = $slot_gidx[$fn_soff[$fi] + $ix]
  si ($g > 0) { retour $g }
  retour $base + $ix
}
fn inv_abs_nom($base: entier, $fi: entier, $nom: chaine) -> entier {
  $g = glob_idx($nom)
  si ($g > 0) { retour $g }
  retour $base + find_slot($fi, $nom)
}
# Trace lisible, une instruction inverse par ligne.
fn inv_trace_texte($t: liste<chaine>) -> chaine {
  $r = "# trace-inverses\n"
  $k = 1
  tant_que ($k <= inv_longueur($t)) {
    $r = $r + chaine($k) + " " + inv_code($t, $k) + "\n"
    $k = $k + 1
  }
  retour $r
}
# ── FIN PATCH INVERSES ───────────────────────────────────────────────────
'''
replace_once(anchor_end, embed, 'embed bibliothèque')

# ── 2. CLI : reconnaissance des deux nouvelles commandes ─────────────────
replace_once(
    '    ou $mc_cmd == "reversible" ou $mc_cmd == "inverser") { $mc_idx = 1 }',
    '    ou $mc_cmd == "reversible" ou $mc_cmd == "inverser"\n'
    '    ou $mc_cmd == "renverser" ou $mc_cmd == "trace-inverses") { $mc_idx = 1 }',
    'CLI liste')

replace_once(
    'si ($mc_cmd == "reversible" ou $mc_cmd == "inverser") {\n'
    '  $rev_mode = 1\n'
    '  si ($mc_cmd == "inverser") { $rev_mode = 2 }\n'
    '  $rev_actif = 1\n'
    '  si ($mc_n < 2) {\n'
    '    ecrire_bytes("/dev/stderr", "rose " + $mc_cmd + " : quel programme ?\\n")\n'
    '    quitter(2)\n'
    '  }\n'
    '}',
    'si ($mc_cmd == "reversible" ou $mc_cmd == "inverser") {\n'
    '  $rev_mode = 1\n'
    '  si ($mc_cmd == "inverser") { $rev_mode = 2 }\n'
    '  $rev_actif = 1\n'
    '  si ($mc_n < 2) {\n'
    '    ecrire_bytes("/dev/stderr", "rose " + $mc_cmd + " : quel programme ?\\n")\n'
    '    quitter(2)\n'
    '  }\n'
    '}\n'
    '# ── INVERSES : modes 4 (renverser) et 5 (trace-inverses) ────────────\n'
    'si ($mc_cmd == "renverser" ou $mc_cmd == "trace-inverses") {\n'
    '  $rev_mode = 4\n'
    '  si ($mc_cmd == "trace-inverses") { $rev_mode = 5 }\n'
    '  $rev_actif = 1\n'
    '  si ($mc_n < 2) {\n'
    '    ecrire_bytes("/dev/stderr", "rose " + $mc_cmd + " : quel programme ?\\n")\n'
    '    quitter(2)\n'
    '  }\n'
    '}',
    'CLI modes')

# ── 3. call_prim : tolérer les fichiers de PREUVE du moteur ───────────────
replace_once(
    '      si (sous_chaine($chemin, 0, 5) != "/dev/" et non rev_est_suivi($chemin, $rev_fichiers)) {',
    '      $inv_preuve = (sous_chaine($chemin, 0, 23) == "/tmp/opencode/rev_etat_")\n'
    '      si (sous_chaine($chemin, 0, 5) != "/dev/" et non rev_est_suivi($chemin, $rev_fichiers)\n'
    '          et non $inv_preuve) {',
    'call_prim preuve')

# ── 4. exec_fn : état initial + trace locale ──────────────────────────────
replace_once(
    '  $rev_j = ""\n  $rev_n = 0\n  $rev_dem = 0',
    '  $rev_j = ""\n  $rev_n = 0\n  $rev_dem = 0\n'
    '  # ── INVERSES : trace par opération (journal désactivé en mode >= 4) ──\n'
    '  $inv_trace = [""]\n'
    '  $inv_init = ""\n'
    '  $inv_files_cache = [""]\n'
    '  $inv_boucles = 0\n'
    '  si ($rev_actif == 1 et $rev_mode >= 4 et $fi == $rev_principal_fi) {\n'
    '    $inv_init = rev_encoder($m, rev_lire_fichiers($rev_fichiers))\n'
    '    $inv_files_cache = rev_lire_fichiers($rev_fichiers)\n'
    '  }',
    'exec init')

# ── 5. exec_fn : génération des inverses + garde du journal ───────────────
journal_gate = '    si ($rev_actif == 1 et $fi == $rev_principal_fi) {'
inverse_block = r'''    # ── INVERSES (modes 4/5) : un code par instruction exécutée ──────────
    si ($rev_actif == 1 et $rev_mode >= 4 et $fi == $rev_principal_fi) {
      # (a) fichiers suivis : toute écriture depuis la borne précédente.
      $inv_cur = rev_lire_fichiers($rev_fichiers)
      $inv_ff = 1
      tant_que ($inv_ff < longueur($inv_cur) et $inv_ff < longueur($inv_files_cache)) {
        si ($inv_cur[$inv_ff] != $inv_files_cache[$inv_ff]) {
          joindre($inv_trace, inv_code_fichier($rev_fichiers[$inv_ff], $inv_files_cache[$inv_ff]))
          $inv_files_cache = inv_lset($inv_files_cache, $inv_ff, $inv_cur[$inv_ff])
        }
        $inv_ff = $inv_ff + 1
      }
      # (b) inverse sémantique de l'instruction courante.
      $inv_code = ""
      si ($kw == "affect" ou $kw == "affect_ast") {
        $inv_ix = entier($tok[$st + 2])
        $inv_old = read_slot($m, $base, $fi, $inv_ix)
        $inv_sgn = ""
        $inv_expr = -1
        si ($st + 10 <= $en et $tok[$st + 4] == "(" et $tok[$st + 5] == "bin"
            et ($tok[$st + 6] == "+" ou $tok[$st + 6] == "-")
            et $tok[$st + 7] == "slot" et entier($tok[$st + 8]) == $inv_ix) {
          $inv_sgn = $tok[$st + 6]
          $inv_expr = $st + 9
        }
        si (longueur($inv_sgn) > 0) {
          $inv_rv = eval_expr($inv_expr, $m, $base, $fi)
          $inv_val = $inv_rv[2]
          $inv_k = inv_pay($inv_val)
          si (inv_tag($inv_val) == "i" et inv_est_entier($inv_k)) {
            si ($inv_sgn == "+") { $inv_code = inv_code_add(inv_abs_slot($base, $fi, $inv_ix), $inv_k) }
            sinon { $inv_code = inv_code_sub(inv_abs_slot($base, $fi, $inv_ix), $inv_k) }
          }
        }
        si (longueur($inv_code) == 0) {
          $inv_code = inv_code_affect(inv_abs_slot($base, $fi, $inv_ix), $inv_old)
        }
      } sinon si ($kw == "expr") {
        $inv_app = $st + 1
        si ($inv_app + 5 <= $en et $tok[$inv_app] == "(" et $tok[$inv_app + 1] == "app"
            et $tok[$inv_app + 2] == "joindre" et $tok[$inv_app + 4] == "v") {
          $inv_code = inv_code_joindre(inv_abs_nom($base, $fi, $tok[$inv_app + 5]))
        }
      } sinon si ($kw == "saut_si_faux" ou $kw == "saut_si_faux_abstrait") {
        $inv_code = inv_code_si($tok[$st + 2])
      } sinon si ($kw == "saut") {
        si (entier($tok[$st + 1]) <= $pc) {
          $inv_boucles = $inv_boucles + 1
          $inv_code = inv_code_boucle($inv_boucles)
        }
      }
      si (longueur($inv_code) > 0) { joindre($inv_trace, $inv_code) }
    }
'''
replace_once(journal_gate, inverse_block + '    si ($rev_actif == 1 et $rev_mode < 4 et $fi == $rev_principal_fi) {',
             'journal gate')

# ── 6. exec_fn : preuve aller/retour PAR LES INVERSES SEULS ───────────────
proof_anchor = '  # ── RÉVERSIBILITÉ : preuve aller-retour OCTET POUR OCTET ─────────────'
proof = r'''  # ── INVERSES : exécution à l'envers, journal DÉSACTIVÉ ───────────────
  si ($rev_actif == 1 et $fi == $rev_principal_fi et $rev_mode >= 4) {
    # Dernière borne : une écriture faite par la toute dernière instruction
    # n'a pas de borne suivante dans la boucle — on la journalise ici.
    $inv_dernier = rev_lire_fichiers($rev_fichiers)
    $inv_df = 1
    tant_que ($inv_df < longueur($inv_dernier) et $inv_df < longueur($inv_files_cache)) {
      si ($inv_dernier[$inv_df] != $inv_files_cache[$inv_df]) {
        joindre($inv_trace, inv_code_fichier($rev_fichiers[$inv_df], $inv_files_cache[$inv_df]))
      }
      $inv_df = $inv_df + 1
    }
    $inv_final = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
    ecrire_texte($rev_base + ".initial.etat", rev_snapshot_canonique($inv_init, $rev_fichiers))
    ecrire_texte($rev_base + ".final.etat", rev_snapshot_canonique($inv_final, $rev_fichiers))
    ecrire_texte($rev_base + ".trace.txt", inv_trace_texte($inv_trace))
    $m = inv_executer($m, $inv_trace)
    $inv_restaure = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
    ecrire_texte($rev_base + ".restaure.etat", rev_snapshot_canonique($inv_restaure, $rev_fichiers))
    ecrire_bytes("/dev/stdout", "INVERSES modes=" + chaine($rev_mode)
      + " instructions-inverses=" + chaine(inv_longueur($inv_trace))
      + " etats=" + $rev_base + ".{initial,final,restaure}.etat\n")
    si ($rev_mode == 5) {
      $inv_ligne = 1
      tant_que ($inv_ligne <= inv_longueur($inv_trace)) {
        ecrire_bytes("/dev/stdout", chaine($inv_ligne) + " " + inv_code($inv_trace, $inv_ligne) + "\n")
        $inv_ligne = $inv_ligne + 1
      }
    }
  }
'''
replace_once(proof_anchor, proof + proof_anchor, 'preuve inverses')

comp.write_text(src, encoding='utf-8')
print('PATCH INVERSES OK : %s (%d octets)' % (comp.name, len(src.encode('utf-8'))))
