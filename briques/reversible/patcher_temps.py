#!/usr/bin/env python3
"""patcher_temps.py — câble le TEMPS RÉVERSIBLE dans le moteur Rose pur.

Aucun fichier .rs, aucune modification de rose/src/ : ce script n'écrit QUE
compilateur/moteur_complet.rose (source Rose généré puis patché). IDEMPOTENT.

Usage : python3 briques/reversible/patcher_temps.py [racine_du_depot]
"""
import pathlib
import sys

root = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(
    __file__).resolve().parents[2]
comp = root / 'compilateur' / 'moteur_complet.rose'
lib = (root / 'briques' / 'reversible' / 'temps.rose').read_text(encoding='utf-8')
src = comp.read_text(encoding='utf-8')

MARK = '# ── PATCH TEMPS (Rose pur, ZÉRO Rust)'
if MARK in src:
    print('DEJA PATCHE — rien écrit')
    sys.exit(0)


def replace_once(old, new, label):
    global src
    n = src.count(old)
    if n != 1:
        raise SystemExit('ANCRE %s : %d occurrence(s), attendu 1' % (label, n))
    src = src.replace(old, new, 1)


# 1. bibliothèque intégrée (sans ses imports : le moteur est un seul fichier).
lignes = [l for l in lib.splitlines()
          if not l.startswith('importer "briques/reversible/')]
lib_embed = '\n'.join(lignes).rstrip()
ancre_fin = '# ── FIN PATCH INVERSES ───────────────────────────────────────────────────'
replace_once(ancre_fin,
             ancre_fin + '\n\n' + MARK + '\n' + lib_embed
             + '\n# ── FIN PATCH TEMPS ─────────────────────────────────────────────────────\n',
             'embed bibliothèque temps')

# 2. signatures du vérificateur (les fonctions restent définies en source ;
#    ces entrées rendent le moteur autonome si un programme les appelle sans
#    import, exactement comme les primitives rev_* existantes).
sig_ancre = '  si ($nom == "rev_etat_canonique") { retour "chaine|" }'
sig_new = sig_ancre + '''
  # ── TEMPS RÉVERSIBLE : lecture d'état ancien sans rejouer ─────────────
  si ($nom == "inv_etat_a" ou $nom == "rev_etat") { retour "chaine|tout,entier" }
  si ($nom == "inv_historique") { retour "liste|tout" }
  si ($nom == "inv_est_avant") { retour "booleen|tout,entier,tout,tout" }
  si ($nom == "tmp_trace" ou $nom == "tmp_snapshot"
      ou $nom == "tmp_valeur_courante") { retour "chaine|chaine" }
  si ($nom == "tmp_noter" ou $nom == "tmp_journal_pousser"
      ou $nom == "tmp_chrono_depuis_deltas") { retour "chaine|chaine,chaine" }
  si ($nom == "tmp_etat_journal") { retour "chaine|chaine,entier" }
  si ($nom == "tmp_longueur") { retour "entier|chaine" }
  si ($nom == "tmp_accord") { retour "booleen|tout,entier" }
  si ($nom == "tmp_changements") { retour "entier|tout" }
  si ($nom == "tmp_variable") { retour "liste|chaine,chaine" }
  si ($nom == "tmp_changer") { retour "liste|tout,chaine,chaine" }
  si ($nom == "tmp_changer_delta") { retour "liste|tout,entier,chaine" }'''
replace_once(sig_ancre, sig_new, 'lsrc_std_sig temps')

comp.write_text(src, encoding='utf-8')
print('PATCH TEMPS OK : %s (%d octets)' % (comp.name, len(src.encode('utf-8'))))
