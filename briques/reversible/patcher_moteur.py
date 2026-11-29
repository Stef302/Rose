#!/usr/bin/env python3
"""patcher_moteur.py — câble le mécanisme réversible dans le moteur Rose pur.

Aucun fichier .rs, aucune modification de rose/src/ : ce script n'écrit QUE
compilateur/moteur_complet.rose (source Rose généré puis patché, comme le font
les autres jalons du dépôt). Il est IDEMPOTENT : si le marqueur est déjà là,
il ne fait rien.

Usage : python3 briques/reversible/patcher_moteur.py [racine_du_depot]
"""
import pathlib
import sys

root = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(
    __file__).resolve().parents[2]
comp = root / 'compilateur' / 'moteur_complet.rose'
lib = (root / 'briques' / 'reversible' / 'reversible.rose').read_text(encoding='utf-8')
src = comp.read_text(encoding='utf-8')

MARK = '# ── PATCH RÉVERSIBLE (Rose pur, ZÉRO Rust)'
if MARK in src:
    print('DEJA PATCHE — rien écrit')
    sys.exit(0)


def replace_once(old, new, label):
    global src
    n = src.count(old)
    if n != 1:
        raise SystemExit('ANCRE %s : %d occurrence(s), attendu 1' % (label, n))
    src = src.replace(old, new, 1)


# ── 1. bibliothèque + analyse statique + globals ───────────────────────────
anchor = 'fn exec_fn($m0: liste<chaine>, $base: entier, $fi: entier) -> liste<chaine> {'
helpers = r'''
# ── Analyse statique du caractère réversible d'une source ──────────────────
# Le contrôle porte sur les JETONS (commentaires exclus) et sur le RIR
# (chaînes résolues). Aucune décision n'est laissée à une exception runtime.

fn rev_extraire_chaines($txt: chaine, $motif: chaine) -> liste<chaine> {
  $r = [""]
  $p = mc_scan_pos($txt, $motif, 0)
  $garde = 0
  tant_que ($p >= 0 et $garde < 256) {
    $d = $p + longueur($motif)
    tant_que ($d < longueur($txt) et sous_chaine($txt, $d, $d + 1) != "\"") { $d = $d + 1 }
    joindre($r, sous_chaine($txt, $p + longueur($motif), $d))
    $p = mc_scan_pos($txt, $motif, $d + 1)
    $garde = $garde + 1
  }
  retour $r
}

fn rev_token_est($toks: chaine, $nom: chaine) -> booleen {
  $i = 0
  tant_que ($i < 2) {
    $pat = ""
    si ($i == 0) { $pat = " mot " + $nom }
    sinon { $pat = " ident " + $nom }
    $p = mc_scan_pos($toks, $pat, 0)
    tant_que ($p >= 0) {
      $fin = $p + longueur($pat)
      si ($fin < longueur($toks) et sous_chaine($toks, $fin, $fin + 1) == caractere(10)) { retour vrai }
      $p = mc_scan_pos($toks, $pat, $p + 1)
    }
    $i = $i + 1
  }
  retour faux
}

fn rev_liste_est($noms: liste<chaine>, $nom: chaine) -> booleen {
  $i = 1
  tant_que ($i < longueur($noms)) {
    si ($noms[$i] == $nom) { retour vrai }
    $i = $i + 1
  }
  retour faux
}

fn rev_premier_dans_liste($l: liste<chaine>) -> chaine {
  si (longueur($l) > 1) { retour $l[1] }
  retour ""
}

fn rev_cause_statique($src: chaine, $rir: chaine, $fichiers: liste<chaine>) -> chaine {
  $toks = mc_tokens_du($src)
  $horloge = ["", "temps", "millisecondes", "ms", "time", "duree", "horloge", "maintenant"]
  $alea = ["", "graine", "hasard", "prng", "graine_systeme", "remplir_hasard", "remplir_hasard_philox"]
  $reseau = ["", "socket", "http", "http_get", "http_post", "url", "fetch", "curl",
             "telecharger", "envoyer", "recevoir", "connecter", "reseau", "réseau",
             "requete", "requête", "dns", "ping", "ecrire_reseau", "lire_reseau"]
  $io = ["", "lire_texte", "ecrire_texte", "ecrire_bytes", "ecrire_binaire", "lire_octets"]
  $i = 1
  tant_que ($i < longueur($horloge)) {
    si (rev_token_est($toks, $horloge[$i])) {
      retour "horloge : " + $horloge[$i] + "() lit une source extérieure non reproductible"
    }
    $i = $i + 1
  }
  $i = 1
  tant_que ($i < longueur($alea)) {
    si (rev_token_est($toks, $alea[$i])) {
      retour "aléa matériel : " + $alea[$i] + "() utilise une entropie externe non reproductible"
    }
    $i = $i + 1
  }
  $i = 1
  tant_que ($i < longueur($reseau)) {
    si (rev_token_est($toks, $reseau[$i])) {
      retour "réseau : " + $reseau[$i] + "() est une E/S externe non journalisable"
    }
    $i = $i + 1
  }
  si (rev_token_est($toks, "quitter")) { retour "sortie anticipée irréversible : quitter()" }
  si (rev_token_est($toks, "afficher_erreur")) { retour "sortie stderr irréversible : afficher_erreur()" }
  # L'import de la bibliothèque réversible est pur : il n'introduit aucune
  # source externe (les fonctions importées ne font pas d'E/S non journalisée).
  si (rev_token_est($toks, "importer") et mc_scan_pos($src, "reversible.rose", 0) < 0) {
    retour "importer : source externe non journalisée"
  }
  si (mc_scan_pos($toks, " << ", 0) >= 0) { retour "saisie clavier irréversible : << (entrée externe)" }
  $i = 1
  tant_que ($i < longueur($io)) {
    $chemins = rev_extraire_chaines($rir, "(app " + $io[$i] + " (s \"")
    $j = 1
    tant_que ($j < longueur($chemins)) {
      $p = $chemins[$j]
      si (sous_chaine($p, 0, 5) != "/dev/" et non rev_est_suivi($p, $fichiers)) {
        retour "I/O externe non suivie : " + $io[$i] + "(\"" + $p + "\") — déclarez rev_suivre(\"" + $p + "\")"
      }
      $j = $j + 1
    }
    $i = $i + 1
  }
  retour ""
}

# Variables POSÉES par le point d'entrée CLI (lectures seules dans exec_fn).
$rev_actif = 0
$rev_mode = 0
$rev_principal_fi = -1
$rev_base = ""
$rev_fichiers = [""]
# ── FIN PATCH RÉVERSIBLE ─────────────────────────────────────────────
'''
replace_once(anchor,
             MARK + ' (Rose pur, ZÉRO Rust) ──────────────────────────\n'
             '# Bibliothèque briques/reversible/reversible.rose incluse ici telle quelle.\n'
             + lib + '\n' + helpers + '\n' + anchor,
             'insertion bibliothèque')

# ── 2. signatures des primitives pour le vérificateur ─────────────────────
replace_once(
    'fn lsrc_std_sig($nom: chaine) -> chaine {\n',
    '''fn lsrc_std_sig($nom: chaine) -> chaine {
  # ── RÉVERSIBILITÉ (Rose pur) ─────────────────────────────────────────
  # Format : "retour|type_arg1,type_arg2,…". Ces signatures doivent coller
  # EXACTEMENT aux définitions de briques/reversible/reversible.rose, sinon
  # le vérificateur refuse `rev_activer()` (0 argument) avant l'exécution.
  si ($nom == "rev_activer" ou $nom == "rev_desactiver" ou $nom == "inverser"
      ou $nom == "revenir_en_arriere" ou $nom == "rev_inverser") { retour "entier|" }
  si ($nom == "rev_suivre" ou $nom == "rev_refuser") { retour "entier|chaine" }
  si ($nom == "rev_journal_taille") { retour "entier|entier" }
  si ($nom == "rev_etat_canonique") { retour "chaine|" }
''',
    'lsrc_std_sig')

# ── 3. call_prim : refus dynamiques + primitives ───────────────────────────
replace_once(
    'fn call_prim($name: chaine, $a: liste<chaine>) -> chaine {\n',
    '''fn call_prim($name: chaine, $a: liste<chaine>) -> chaine {
  # ── RÉVERSIBILITÉ : refus EXPLICITE (rc=3, cause exacte) ──────────────
  $rev_nb = longueur($a) - 1
  si ($rev_actif == 1) {
    si ($name == "temps" ou $name == "millisecondes" ou $name == "ms" ou $name == "time" ou $name == "duree") {
      rev_refuser("horloge : " + $name + "() lit une source extérieure non reproductible"); retour "v:"
    }
    si ($name == "graine" ou $name == "hasard" ou $name == "prng" ou $name == "remplir_hasard"
        ou $name == "graine_systeme" ou $name == "hasard_systeme") {
      rev_refuser("aléa matériel : " + $name + "() utilise une entropie externe non reproductible"); retour "v:"
    }
    si ($name == "socket" ou $name == "http" ou $name == "http_get" ou $name == "http_post"
        ou $name == "url" ou $name == "fetch" ou $name == "curl" ou $name == "reseau" ou $name == "réseau") {
      rev_refuser("réseau : " + $name + "() est une E/S externe non journalisable"); retour "v:"
    }
    si ($name == "quitter") {
      rev_refuser("sortie anticipée irréversible : quitter()"); retour "v:"
    }
    si ($name == "afficher_erreur") {
      rev_refuser("sortie stderr irréversible : afficher_erreur()"); retour "v:"
    }
    si ($name == "lire_texte" ou $name == "ecrire_texte" ou $name == "ecrire_bytes"
        ou $name == "ecrire_binaire" ou $name == "lire_octets") {
      $chemin = ""
      si ($rev_nb >= 1) { $chemin = vpay($a[1]) }
      si (sous_chaine($chemin, 0, 5) != "/dev/" et non rev_est_suivi($chemin, $rev_fichiers)) {
        rev_refuser("I/O externe non suivie : " + $name + "(\\\"" + $chemin + "\\\") — déclarez rev_suivre(\\\"" + $chemin + "\\\")"); retour "v:"
      }
    }
  }
  si ($name == "inverser" ou $name == "revenir_en_arriere" ou $name == "rev_inverser") { retour vi("1") }
  si ($name == "rev_activer") { retour vi("1") }
  si ($name == "rev_desactiver") { retour "v:" }
  si ($name == "rev_suivre") { retour "v:" }
  si ($name == "rev_journal_taille") { retour vi("0") }
  si ($name == "rev_refuser") {
    si ($rev_nb >= 1) { rev_refuser(vpay($a[1])) }
    retour vi("3")
  }
  si ($name == "rev_etat_canonique") { retour vs("") }
''',
    'call_prim')

# ── 4. exec_fn : journal local, inverse différé ────────────────────────────
replace_once(
    '''  $guard = 0
  tant_que ($pc < $n et $guard < 5000000) {
    $guard = $guard + 1
    $gi = $fo + $pc + 1
    $st = $op_start[$gi]
    $en = $st + $op_len[$gi] - 1
    $kw = $tok[$st]
''',
    '''  $guard = 0
  # ── RÉVERSIBILITÉ : journal LOCAL à l'exécution du principal ─────────
  $rev_j = ""
  $rev_n = 0
  $rev_dem = 0
  tant_que ($pc < $n et $guard < 5000000) {
    $guard = $guard + 1
    $gi = $fo + $pc + 1
    $st = $op_start[$gi]
    $en = $st + $op_len[$gi] - 1
    $kw = $tok[$st]
    si ($rev_actif == 1 et $fi == $rev_principal_fi) {
      # Une inversion demandée s'applique AVANT l'instruction suivante.
      si ($rev_dem == 1) {
        $rr = rev_depile_txt($rev_j)
        $snap = $rr[1]
        $rev_j = $rr[2]
        si (longueur($snap) == 0) {
          rev_refuser("inverser() : journal vide — aucune version à restaurer"); retour $m
        }
        $m = rev_dec_etat($snap)
        rev_restaure_fichiers($snap, $rev_fichiers)
        $rev_n = $rev_n - 1
        $rev_dem = 0
      }
      # L'inverse n'empile PAS sa propre version.
      $rev_est_inv = 0
      $rev_scan_tok = $st
      tant_que ($rev_scan_tok <= $en et $rev_est_inv == 0) {
        si ($tok[$rev_scan_tok] == "inverser" ou $tok[$rev_scan_tok] == "revenir_en_arriere"
            ou $tok[$rev_scan_tok] == "rev_inverser") { $rev_est_inv = 1 }
        $rev_scan_tok = $rev_scan_tok + 1
      }
      si ($rev_est_inv == 1) {
        $rev_dem = 1
      } sinon {
        $snap = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
        $rev_j = rev_pousse_txt($rev_j, $snap)
        $rev_n = $rev_n + 1
      }
    }
''',
    'exec_fn boucle')

# ── 5. fin du principal : preuve aller-retour ──────────────────────────────
replace_once(
    '''  }
  retour pack_ret("v:", $m)
}
# ── Mémoïsation des fonctions pures ────────────────────────────────────''',
    '''  }
  # ── RÉVERSIBILITÉ : preuve aller-retour OCTET POUR OCTET ─────────────
  si ($rev_actif == 1 et $fi == $rev_principal_fi et ($rev_mode == 1 ou $rev_mode == 2)) {
    $snap0 = rev_premiere_txt($rev_j)
    ecrire_texte($rev_base + ".initial.etat", rev_snapshot_canonique($snap0, $rev_fichiers))
    $etat_final = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
    ecrire_texte($rev_base + ".final.etat", rev_snapshot_canonique($etat_final, $rev_fichiers))
    $ninv = 0
    tant_que ($rev_n > 0) {
      $rr = rev_depile_txt($rev_j)
      $snap = $rr[1]
      $rev_j = $rr[2]
      $m = rev_dec_etat($snap)
      rev_restaure_fichiers($snap, $rev_fichiers)
      $rev_n = $rev_n - 1
      $ninv = $ninv + 1
    }
    $etat_restaure = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
    ecrire_texte($rev_base + ".restaure.etat", rev_snapshot_canonique($etat_restaure, $rev_fichiers))
    ecrire_bytes("/dev/stdout", "RÉVERSIBLE modes=" + chaine($rev_mode)
      + " versions=" + chaine($ninv) + " etats=" + $rev_base + ".{initial,final,restaure}.etat\\n")
  }
  retour pack_ret("v:", $m)
}
# ── Mémoïsation des fonctions pures ────────────────────────────────────''',
    'exec_fn fin')

# ── 6. CLI : commandes + mode manuel ───────────────────────────────────────
replace_once(
    '''# Les commandes d'exécution explicites consomment le mot-clé en tête.
$mc_idx = 0
si ($mc_cmd == "run" ou $mc_cmd == "jit" ou $mc_cmd == "interprete"
    ou $mc_cmd == "methode" ou $mc_cmd == "--methode"
    ou $mc_cmd == "interprété" ou $mc_cmd == "interpreté") { $mc_idx = 1 }''',
    '''# Les commandes d'exécution explicites consomment le mot-clé en tête.
$mc_idx = 0
si ($mc_cmd == "run" ou $mc_cmd == "jit" ou $mc_cmd == "interprete"
    ou $mc_cmd == "methode" ou $mc_cmd == "--methode"
    ou $mc_cmd == "interprété" ou $mc_cmd == "interpreté"
    ou $mc_cmd == "reversible" ou $mc_cmd == "inverser") { $mc_idx = 1 }
# ── RÉVERSIBILITÉ (Rose pur) ────────────────────────────────────────────
si ($mc_cmd == "reversible" ou $mc_cmd == "inverser") {
  $rev_mode = 1
  si ($mc_cmd == "inverser") { $rev_mode = 2 }
  $rev_actif = 1
  si ($mc_n < 2) {
    ecrire_bytes("/dev/stderr", "rose " + $mc_cmd + " : quel programme ?\\n")
    quitter(2)
  }
}
# Mode manuel : le programme appelle rev_activer() lui-même.
si ($rev_mode == 0 et $mc_n >= 2) {
  $rev_srcm = lire_texte(argument($mc_idx))
  $rev_tokm = mc_tokens_du($rev_srcm)
  si (rev_token_est($rev_tokm, "rev_activer")) {
    $rev_mode = 3
    $rev_actif = 1
  }
}''',
    'CLI commandes')

# ── 7. préparation : fichiers suivis, refus statique, principal ───────────
replace_once(
    '''parse_rir($mc_rir)
$gi = 1''',
    '''parse_rir($mc_rir)
# ── RÉVERSIBILITÉ : empreinte de preuve + fichiers suivis + refus ───────
si ($rev_actif == 1) {
  $rev_principal_fi = find_fn("$principal")
  $rev_base = "/tmp/opencode/rev_etat_" + mc_hashes($mc_src_txt)
  # Extraction statique des rev_suivre("chemin") : la primitive ne peut pas
  # écrire un global depuis un appel de fonction dans le moteur G5.
  $rev_fichiers = rev_extraire_chaines($mc_src_txt, "rev_suivre(\\\"")
  $rev_cause = rev_cause_statique($mc_src_txt, $mc_rir, $rev_fichiers)
  si (longueur($rev_cause) > 0) { rev_refuser($rev_cause) }
}
$gi = 1''',
    'CLI prepare')

# ── 8. court-circuit des caches (un journal ne doit pas être mémoïsé) ──────
for old, new in [
    ('$mc_trace = lire_texte($mc_tpath)',
     '$mc_trace = ""\nsi ($rev_actif == 0) { $mc_trace = lire_texte($mc_tpath) }'),
    ('$mc_cached = lire_texte($mc_sfc)',
     '$mc_cached = ""\nsi ($rev_actif == 0) { $mc_cached = lire_texte($mc_sfc) }'),
    ('$mc_cached = lire_texte($mc_cfp)',
     '$mc_cached = ""\nsi ($rev_actif == 0) { $mc_cached = lire_texte($mc_cfp) }'),
    ('$mc_fold_out = mcf_programme($mc_rir)',
     '$mc_fold_out = ""\nsi ($rev_actif == 0) { $mc_fold_out = mcf_programme($mc_rir) }'),
    ('$mc_const = mc_const_programme($mc_rir)',
     '$mc_const = ""\nsi ($rev_actif == 0) { $mc_const = mc_const_programme($mc_rir) }'),
]:
    replace_once(old, new, 'cache ' + old[:24])

comp.write_text(src, encoding='utf-8')
print('PATCH OK : %s (%d octets)' % (comp.name, len(src.encode('utf-8'))))
