#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    long len;
    long* data;
} Liste;

typedef struct {
    long len;
    char** keys;
    long* values;
} Table;

Liste* liste_new(long n) {
    Liste* l = malloc(sizeof(Liste));
    l->len = n;
    l->data = calloc(n > 0 ? n : 1, sizeof(long));
    return l;
}

void liste_joindre(Liste* l, long val) {
    l->data = realloc(l->data, (l->len + 1) * sizeof(long));
    l->data[l->len] = val;
    l->len++;
}

long liste_longueur(Liste* l) { return l->len; }

Table* table_new() {
    Table* t = malloc(sizeof(Table));
    t->len = 0;
    t->keys = NULL;
    t->values = NULL;
    return t;
}

void table_inserer(Table* t, const char* cle, long val) {
    t->keys = realloc(t->keys, (t->len + 1) * sizeof(char*));
    t->values = realloc(t->values, (t->len + 1) * sizeof(long));
    t->keys[t->len] = strdup(cle);
    t->values[t->len] = val;
    t->len++;
}

int table_cle_existe(Table* t, const char* cle) {
    for (long i = 0; i < t->len; i++) {
        if (strcmp(t->keys[i], cle) == 0) return 1;
    }
    return 0;
}

void* lsrc_ls_est_absolu(void*);
void* lsrc_ls_dossier(void*);
void* lsrc_ls_jointure(void*, void*);
void* lsrc_ls_norm(void*);
void* lsrc_ls_cherche(void*, void*);
void* lsrc_ls_lire(void*, void*, void*);
void* lsrc_ls_import_suivant(void*, void*);
void* lsrc_ls_champ(void*, void*);
void* lsrc_ls_charger(void*, void*, void*, void*, void*, void*, void*);
void* lsrc_rnat_flat(void*);
void* lsrc_rnat_join(void*, void*, void*);
void* lsrc_rnat_join_nl(void*, void*, void*);
void* lsrc_est_chiffre(void*);
void* lsrc_est_lettre(void*);
void* lsrc_est_suite(void*);
void* lsrc_paire(void*, void*);
void* lsrc_uni(void*);
void* lsrc_car(void*);
void* lsrc_T0(void*, void*);
void* lsrc_VX0(void*, void*);
void* lsrc_T1(void*, void*);
void* lsrc_VX1(void*, void*);
void* lsrc_GL0(void*, void*);
void* lsrc_EMOT(void*, void*, void*, void*);
void* lsrc_SEPR(void*);
void* lsrc_NOD(void*);
void* lsrc_nomty(void*);
void* lsrc_BASE(void*);
void* lsrc_tyb(void*);
void* lsrc_estnum(void*);
void* lsrc_contient_barre(void*);
void* lsrc_rangd(void*);
void* lsrc_promote(void*, void*);
void* lsrc_gen(void);
void* lsrc_fn_pos(void*);
void* lsrc_fn_cands(void*, void*);
void* lsrc_str_pos(void*);
void* sc_index(void*, void*);
void* sc_est(void*, void*);
void* sc_taille(void*, void*);
void* sc_champ_pos(void*, void*, void*);
void* sc_champ_type(void*, void*, void*);
void* sc_champ_off(void*, void*, void*);
void* sc_compat(void*, void*, void*);
void* lsrc_piece(void*, void*, void*);
void* lsrc_nb_pieces(void*, void*);
void* lsrc_vabs(void*);
void* lsrc_pgcd2(void*, void*);
void* lsrc_rpui(void*, void*);
void* lsrc_rpetit(void*);
void* lsrc_rpiece(void*, void*);
void* lsrc_rplie(void*, void*, void*, void*, void*, void*);
void* lsrc_rnum(void*);
void* lsrc_rden(void*);
void* lsrc_rnul(void*);
void* lsrc_rnorm(void*, void*);
void* lsrc_signaler(void*, void*, void*);
void* lsrc_reserver(void*, void*, void*);
void* lsrc_env_get(void*, void*, void*);
void* lsrc_env_put(void*, void*, void*, void*);
void* lsrc_noeud8(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_inoeud7(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_eclate_mod(void*);
void* lsrc_eclate_nom(void*);
void* lsrc_fnref_nom(void*);
void* lsrc_nomid(void*, void*, void*);
void* lsrc_typex(void*, void*, void*);
void* lsrc_i_est_compteur(void*, void*);
void* lsrc_atom(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_can_nud(void*, void*, void*);
void* lsrc_ouvre_structure(void*, void*);
void* lsrc_cvto_est_type(void*);
void* lsrc_cvto_mot_en_chaine(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_cvto_rat_lit(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_cvto_lst_lit(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_post(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_unai(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_puis(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_prod(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_somme(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_compa(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_nonx(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_nonx_helper(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_etx(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_expr1(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_instruction(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_bloc(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_corps_chevron(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_def_fn(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_def_structure(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_entree(void*, void*, void*, void*);
void* lsrc_stocker(void*, void*, void*, void*, void*, void*);
void* lsrc_vue_texte(void*);
void* lsrc_vue_flag(void*);
void* lsrc_replier_expr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_replier_chaine(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_replier_instr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_ELTT(void*);
void* lsrc_t_from_texte(void*, void*);
void* lsrc_ce_raw(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_check_bin(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_std_sig(void*);
void* lsrc_dyn_sig(void*);
void* lsrc_vargs(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_check_appel(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_premier_pipe(void*);
void* lsrc_check_instr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_parcourir(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_cmp_str(void*, void*);
void* lsrc_check_expr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_t_entree(void*);
void* lsrc_rden1(void*, void*);
void* lsrc_contient(void*, void*);
void* lsrc_val_d(void*);
void* lsrc_flot_txt(void*, void*);
void* lsrc_texte_neg(void*);
void* lsrc_rir_of(void*);
void* lsrc_tick_t(void*);
void* lsrc_tick_b(void*);
void* lsrc_own(void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_e_bloc(void*, void*, void*);
void* lsrc_e_ligne(void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_em_ast_expr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_ast_echapper(void*);
void* lsrc_slot_index(void*, void*);
void* lsrc_slot_de(void*, void*);
void* lsrc_marquer_global(void*, void*);
void* lsrc_em_abstrait(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_contient_ops(void*, void*);
void* lsrc_flot_neg_texte(void*);
void* lsrc_flot_texte_exact(void*);
void* lsrc_vers_flottant(void*);
void* lsrc_em_expr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_em_instr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_em_corps(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_rir_op(void*, void*, void*);
void* lsrc_rir_instr(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_rir_corps(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_rir_patcher(void*);
void* lsrc_rir_patch_op(void*, void*, void*, void*, void*);
void* lsrc_cibles_distance(void*, void*);
void* lsrc_position_sous(void*, void*);
void* lsrc_remplacer_tout(void*, void*, void*);
void* lsrc_em_fonction_rir(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_em_fonction(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* lsrc_bch(void*, void*);
void* lsrc_lire_programme_reg(void*, void*, void*);
void* lsrc_lire_programme(void*);
void* lsrc_lire_programme_deja_lu(void*, void*);
void* io_wr_trouver(void*);
void* io_wr_ecrire(void*, void*);
void* vtag(void*);
void* vpay(void*);
void* vi(void*);
void* vs(void*);
void* vb(void*);
void* vv(void);
void* digit_at(void*, void*);
void* digits_only(void*);
void* lit_nombre(void*);
void* lset(void*, void*, void*);
void* iset(void*, void*, void*);
void* bnorm(void*);
void* babs(void*);
void* bneg(void*);
void* rose_bcmp(void*, void*);
void* brib_huit(void*);
void* badd_pos(void*, void*);
void* bsub_pos(void*, void*);
void* badd(void*, void*);
void* bsub(void*, void*);
void* bmul_small(void*, void*);
void* bmul_small_fen(void*, void*);
void* bmul(void*, void*);
void* bdivmod(void*, void*);
void* bdiv(void*, void*);
void* bmod(void*, void*);
void* bgcd(void*, void*);
void* bdouble_dec(void*);
void* bpow(void*, void*);
void* rat_make(void*, void*);
void* rat_pay(void*);
void* rat_split(void*);
void* rat_num(void*);
void* rat_den(void*);
void* rat_add(void*, void*);
void* rat_sub(void*, void*);
void* rat_mul(void*, void*);
void* rat_div(void*, void*);
void* rat_cmp(void*, void*);
void* rat_dec(void*);
void* num_at(void*, void*);
void* tv_join(void*);
void* item_enc(void*);
void* lst_new_id(void);
void* lst_empty(void);
void* body_off(void*);
void* lst_items(void*);
void* lst_len(void*);
void* lst_body(void*);
void* lst_append(void*, void*);
void* lst_get(void*, void*);
void* tab_empty(void);
void* tab_len(void*);
void* tab_body(void*);
void* tab_get(void*, void*);
void* tab_has(void*, void*);
void* tab_cle_at(void*, void*);
void* tab_val_at(void*, void*);
void* tab_set(void*, void*, void*);
void* tab_del(void*, void*);
void* val_type(void*);
void* val_truth(void*);
void* val_str(void*);
void* val_cmp(void*, void*);
void* val_eq(void*, void*);
void* val_garde_f(void*, void*, void*);
void* val_rang(void*);
void* val_promouvoir(void*, void*);
void* val_add(void*, void*);
void* val_sub(void*, void*);
void* val_mul(void*, void*);
void* val_div(void*, void*);
void* val_div_ent(void*, void*);
void* val_mod(void*, void*);
void* racine_q_exacte(void*, void*);
void* val_pow(void*, void*);
void* val_neg(void*);
void* val_abs(void*);
void* cx_sep(void*);
void* cx_re(void*);
void* cx_im(void*);
void* cx_zero(void*);
void* vc(void*, void*);
void* cx_parts(void*);
void* cx_texte(void*);
void* cx_add(void*, void*);
void* cx_sub(void*, void*);
void* cx_mul(void*, void*);
void* cx_div(void*, void*);
void* cx_neg(void*);
void* cx_conj(void*);
void* cx_pow(void*, void*);
void* cx_p10(void*);
void* cx_isqrt(void*);
void* cx_flottant(void*);
void* cx_module(void*);
void* cx_pi_long(void);
void* cx_scaled(void*, void*);
void* cx_atan_brut(void*, void*);
void* cx_arg(void*);
void* vf(void*);
void* fib_big(void*);
void* est_nombre_decimal(void*);
void* ent_tronc(void*);
void* fact_big(void*);
void* tok_line(void*);
void* trim(void*);
void* parse_noms(void*, void*);
void* parse_rir(void*);
void* nfn_index(void*);
void* find_fn(void*);
void* fn_arg_score(void*, void*);
void* find_fn_sig(void*, void*);
void* glob_idx(void*);
void* find_slot(void*, void*);
void* mem_set(void*, void*, void*);
void* mem_get(void*, void*);
void* mem_sp(void*);
void* mem_liste(void*);
void* mem_table(void*);
void* read_var(void*, void*, void*, void*);
void* write_var(void*, void*, void*, void*, void*);
void* read_slot(void*, void*, void*, void*);
void* write_slot(void*, void*, void*, void*, void*);
void* big_sci(void*);
void* prim_math_extra(void*, void*);
void* call_prim(void*, void*);
void* show(void*);
void* rc_pose(void*, void*);
void* rc_rend(void*, void*);
void* rc_val(void);
void* val_bin(void*, void*, void*);
void* eval_expr(void*, void*, void*, void*);
void* pack_ret(void*, void*);
void* unpack_mem(void*);
void* rev_enc(void*);
void* rev_dec(void*);
void* rev_pousse_txt(void*, void*);
void* rev_depile_txt(void*);
void* rev_premiere_txt(void*);
void* rev_taille_txt(void*);
void* rev_encoder(void*, void*);
void* rev_parties(void*);
void* rev_dec_etat(void*);
void* rev_fichiers_du_snap(void*);
void* rev_canonique_listes(void*, void*, void*);
void* rev_snapshot_canonique(void*, void*);
void* rev_lire_fichiers(void*);
void* rev_restaure_fichiers(void*, void*);
void* rev_est_suivi(void*, void*);
void* rev_refuser(void*);
void* rev_activer(void);
void* rev_desactiver(void);
void* rev_suivre(void*);
void* inverser(void);
void* revenir_en_arriere(void);
void* rev_journal_taille(void*);
void* rev_extraire_chaines(void*, void*);
void* rev_token_est(void*, void*);
void* rev_liste_est(void*, void*);
void* rev_premier_dans_liste(void*);
void* rev_cause_statique(void*, void*, void*);
void* inv_tag(void*);
void* inv_pay(void*);
void* inv_ent(void*);
void* inv_chaine(void*);
void* inv_est_entier(void*);
void* inv_soustraire(void*, void*);
void* inv_additionner(void*, void*);
void* inv_liste_vide(void);
void* inv_liste_longueur(void*);
void* inv_liste_corps(void*);
void* inv_liste_items(void*);
void* inv_liste_depuis(void*);
void* inv_liste_ajouter(void*, void*);
void* inv_liste_dernier(void*);
void* inv_liste_retirer_dernier(void*);
void* inv_liste_supprimer(void*, void*);
void* inv_liste_inserer(void*, void*, void*);
void* inv_champ(void*);
void* inv_code_affect(void*, void*);
void* inv_code_add(void*, void*);
void* inv_code_sub(void*, void*);
void* inv_code_joindre(void*);
void* inv_code_inserer(void*, void*);
void* inv_code_supprimer(void*, void*, void*);
void* inv_code_fichier(void*, void*);
void* inv_code_si(void*);
void* inv_code_boucle(void*);
void* inv_lire_champ(void*);
void* inv_decode(void*);
void* inv_lire_champ_prefixe(void*, void*);
void* inv_trace(void);
void* inv_ajouter(void*, void*);
void* inv_longueur(void*);
void* inv_code(void*, void*);
void* inv_inverser_ordre(void*);
void* inv_boucle(void*, void*);
void* inv_si(void*, void*);
void* inv_lset(void*, void*, void*);
void* inv_est_dans(void*, void*);
void* inv_appliquer_code(void*, void*);
void* a0(void*);
void* inv_position_valeur(void*);
void* inv_executer(void*, void*);
void* inv_canonique(void*, void*, void*);
void* inv_refuser(void*);
void* inv_abs_slot(void*, void*, void*);
void* inv_abs_nom(void*, void*, void*);
void* inv_trace_texte(void*);
void* tmp_trace(void*);
void* tmp_noter(void*, void*);
void* tmp_longueur(void*);
void* inv_etat_a(void*, void*);
void* tmp_snapshot(void*);
void* tmp_journal_pousser(void*, void*);
void* tmp_etat_journal(void*, void*);
void* tmp_variable(void*, void*);
void* tmp_changements(void*);
void* tmp_valeur_courante(void*);
void* tmp_changer(void*, void*, void*);
void* tmp_changer_delta(void*, void*, void*);
void* tmp_chrono_depuis_deltas(void*, void*);
void* tmp_accord(void*, void*);
void* rev_etat(void*, void*);
void* inv_historique(void*);
void* inv_est_avant(void*, void*, void*, void*);
void* exec_fn(void*, void*, void*);
void* calculer_purete(void);
void* tok_eg(void*, void*);
void* detecter_fib(void*);
void* calculer_fib(void);
void* cache_key_of(void*, void*);
void* cache_get(void*);
void* cache_put(void*, void*);
void* call_fn_direct(void*, void*, void*);
void* detecter_acc(void*);
void* calculer_acc(void);
void* call_fn(void*, void*, void*);
void* vt_vide(void);
void* vt_entier(void);
void* vt_bool(void);
void* vt_chaine(void);
void* vt_liste(void);
void* vt_table(void);
void* vt_bigz(void);
void* vt_erreur(void);
void* v_vide(void);
void* v_ent(void*);
void* v_boo(void*);
void* v_ch(void*);
void* v_liste(void);
void* v_table(void);
void* v_bigz(void*, void*, void*);
void* v_err(void*);
void* v_tag(void*);
void* v_est(void*, void*);
void* v_ent_val(void*);
void* v_boo_val(void*);
void* v_longueur(void*);
void* v_ch_code(void*, void*);
void* v_ch_car(void*, void*);
void* v_liste_idx(void*, void*);
void* v_big_signe(void*);
void* v_big_cnt(void*);
void* v_big_chiffre(void*, void*);
void* v_tab_cle(void*, void*);
void* v_tab_val(void*, void*);
void* bz_depuis_entier(void*);
void* bz_vers_entier(void*);
void* bz_texte(void*);
void* vt_flt(void);
void* vt_rat(void);
void* vt_cpl(void);
void* vt_irr(void);
void* vt_tabav(void);
void* vt_rope(void);
void* vt_lstav(void);
void* tv_copier(void*, void*, void*);
void* tv_listes_egales(void*, void*);
void* tv_pgcd(void*, void*);
void* v_flt(void*, void*, void*, void*);
void* v_flt_ch(void*);
void* tv_flt_depuis_entier(void*);
void* v_flt_ent(void*);
void* tv_flt_signe(void*);
void* tv_flt_exp(void*);
void* tv_flt_cnt(void*);
void* tv_flt_chiffre(void*, void*);
void* tv_flt_coef(void*);
void* tv_flt_est_zero(void*);
void* tv_flt_egale_ent(void*, void*);
void* tv_flt_neg(void*);
void* tv_flt_inverser(void*, void*);
void* tv_flt_add(void*, void*);
void* tv_flt_mul(void*, void*);
void* tv_flt_texte(void*);
void* v_rat(void*, void*);
void* tv_rat_num(void*);
void* tv_rat_den(void*);
void* tv_rat_texte(void*);
void* tv_rat_brut(void*);
void* tv_rat_add(void*, void*);
void* tv_rat_mul(void*, void*);
void* v_cpl(void*, void*);
void* tv_cpl_re(void*);
void* tv_cpl_im(void*);
void* tv_cpl_conj(void*);
void* tv_cpl_mul(void*, void*);
void* tv_cpl_texte(void*);
void* tv_racine_exacte(void*);
void* v_irr(void*);
void* tv_irr_signe(void*);
void* tv_irr_cnt(void*);
void* tv_irr_chiffre(void*, void*);
void* tv_irr_radicande(void*);
void* tv_irr_texte(void*);
void* irr_isqrt(void*);
void* irr_carre(void*);
void* irr_rad(void*);
void* irr_norm(void*);
void* irr_add(void*, void*);
void* irr_sub(void*, void*);
void* irr_mul(void*, void*);
void* irr_div(void*, void*);
void* irr_mul_int(void*, void*);
void* irr_div_int(void*, void*);
void* v_tabav(void);
void* tv_tabav_cnt(void*);
void* tv_tabav_off(void*, void*);
void* tv_tabav_cle(void*, void*);
void* tv_tabav_val(void*, void*);
void* tv_tabav_ajouter(void*, void*, void*);
void* tv_tabav_inserer(void*, void*, void*);
void* tv_tabav_idx(void*, void*);
void* tv_tabav_cle_existe(void*, void*);
void* tv_tabav_texte(void*);
void* v_rope(void);
void* tv_rope_longueur(void*);
void* tv_rope_ajouter(void*, void*);
void* tv_rope_texte(void*);
void* tv_rope_code(void*, void*);
void* tv_rope_sous(void*, void*, void*);
void* v_lstav(void);
void* tv_lstav_cnt(void*);
void* tv_lstav_off(void*, void*);
void* tv_lstav_idx(void*, void*);
void* tv_lstav_ajouter(void*, void*);
void* tv_lstav_texte(void*);
void* tv_valeur_texte_brut(void*);
void* tv_valeur_texte(void*);
void* o_ent(void*);
void* o_boo(void*);
void* o_ch(void*);
void* o_err(void*);
void* o_long(void*);
void* o_chcode(void*, void*);
void* o_chcar(void*, void*);
void* o_lstidx(void*, void*);
void* o_tabcle(void*, void*);
void* o_tabval(void*, void*);
void* o_bzdep(void*);
void* o_bzvers(void*);
void* o_bztexte(void*);
void* bz_zero(void);
void* bz_sig(void*);
void* bz_abs(void*);
void* bz_avec_signe(void*, void*);
void* bz_cmp_pos(void*, void*);
void* bz_cmp(void*, void*);
void* bz_add_pos(void*, void*);
void* bz_sub_pos(void*, void*);
void* bz_add(void*, void*);
void* bz_neg(void*);
void* bz_zeroq(void*);
void* bz_odd(void*);
void* bz_div2(void*);
void* bz_mul(void*, void*);
void* bz_div_small(void*, void*);
void* bz_rest_small(void*, void*);
void* op_add(void*, void*);
void* op_sub(void*, void*);
void* bz_neg_si_besoin(void*);
void* op_mul(void*, void*);
void* op_div(void*, void*);
void* op_mod(void*, void*);
void* op_neg(void*);
void* op_cmp(void*, void*);
void* op_eq(void*, void*);
void* op_pow(void*, void*);
void* op_ch_longueur(void*);
void* op_ch_joint(void*, void*);
void* op_ch_idx(void*, void*);
void* op_ch_contient(void*, void*);
void* op_lst_longueur(void*);
void* op_lst_joindre(void*, void*);
void* op_lst_idx(void*, void*);
void* op_tab_inserer(void*, void*, void*);
void* op_tab_cle_existe(void*, void*);
void* op_tab_idx(void*, void*);
void* op_afficher(void*);
void* bi_base(void);
void* bi_seuil_karatsuba(void);
void* bi_lim_coef(void);
void* bi_normalise(void*, void*);
void* bi_zero(void);
void* bi_un(void);
void* bi_depuis_entier(void*);
void* bi_vers_entier(void*);
void* bi_huit_chiffres(void*);
void* bi_texte(void*);
void* bi_chiffre(void*);
void* bi_parse_bloc(void*);
void* bi_depuis_chaine(void*);
void* bi_zeroq(void*);
void* bi_cmp_pos(void*, void*);
void* bi_cmp(void*, void*);
void* bi_abs(void*);
void* bi_avec_signe(void*, void*);
void* bi_neg(void*);
void* bi_add_pos(void*, void*);
void* bi_sub_pos(void*, void*);
void* bi_add(void*, void*);
void* bi_sub(void*, void*);
void* bi_add_shift(void*, void*, void*);
void* bi_decale(void*, void*);
void* bi_mul_small(void*, void*);
void* bi_mul_ecole(void*, void*);
void* bi_bas(void*, void*);
void* bi_haut(void*, void*);
void* bi_mul_karatsuba(void*, void*);
void* bi_mul(void*, void*);
void* bi_tmp_rev(void*);
void* bi_div_small_pos(void*, void*);
void* bi_rest_small(void*, void*);
void* bi_flat(void*, void*);
void* bi_flat_q(void*);
void* bi_flat_r(void*);
void* bi_divmod_pos(void*, void*);
void* bi_div_pos(void*, void*);
void* bi_mod_pos(void*, void*);
void* bi_div(void*, void*);
void* bi_mod(void*, void*);
void* bi_pow_binaire(void*, void*);
void* bi_tab_get(void*, void*);
void* bi_tab_ajoute(void*, void*);
void* bi_pow(void*, void*);
void* bi_gcd_euclide(void*, void*);
void* bi_top(void*, void*);
void* bi_comb_big(void*, void*, void*, void*);
void* bi_gcd(void*, void*);
void* cnt_limite(void*);
void* gc_c_arena(void);
void* gc_c_libre(void);
void* gc_c_pool(void);
void* gc_c_tete(void);
void* gc_c_queue(void);
void* gc_c_alloc(void);
void* gc_c_libere(void);
void* gc_c_reuse(void);
void* gc_c_pic(void);
void* gc_c_vivants(void);
void* gc_c_save(void);
void* gc_c_restore(void);
void* gc_c_fresh(void);
void* gc_nouveau(void);
void* gc_arena(void*);
void* gc_pool(void*);
void* gc_libre(void*);
void* gc_tete(void*);
void* gc_queue(void*);
void* gc_set(void*, void*, void*);
void* gc_allouer(void*, void*);
void* gc_liberer(void*, void*);
void* gc_save(void*);
void* gc_restore(void*, void*);
void* gc_lire(void*, void*);
void* gc_ecrire(void*, void*, void*);
void* gc_allocs(void*);
void* gc_liberes(void*);
void* gc_reutilises(void*);
void* gc_pic_vivants(void*);
void* gc_nb_vivants(void*);
void* gc_saves(void*);
void* gc_restores(void*);
void* gc_frais(void*);
void* gc_compteurs(void*);
void* t_xor32(void*, void*);
void* t_melange(void*, void*, void*);
void* t_bit(void*, void*, void*);
void* t_pgcd(void*, void*);
void* t_hash(void*, void*);
void* t_cle_egale(void*, void*, void*, void*);
void* t_encode_cle(void*, void*, void*);
void* t_stock_valeur(void*, void*);
void* t_nd_lire(void*, void*, void*);
void* t_nd_neuf(void*, void*, void*, void*, void*, void*, void*);
void* t_ins_chaine(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* t_ins_rec(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* t_idx_chaine(void*, void*, void*, void*, void*, void*, void*, void*);
void* t_idx_rec(void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* t_inserer(void*, void*, void*, void*, void*, void*, void*);
void* t_cle_existe(void*, void*, void*, void*, void*);
void* t_idx(void*, void*, void*, void*, void*, void*);
void* t_supprimer(void*, void*, void*, void*, void*, void*);
void* t_collecter(void*, void*, void*);
void* t_trier(void*, void*);
void* t_cles(void*, void*, void*, void*, void*);
void* t_valeurs(void*, void*, void*, void*);
void* cr_etat(void);
void* cr_feuille_kind(void);
void* cr_concat_kind(void);
void* cr_cell(void);
void* cr_idx_etat(void*);
void* cr_racine(void*);
void* cr_cache_debut(void*);
void* cr_cache_long(void*);
void* cr_longueur(void*);
void* cr_hauteur_racine(void*);
void* cr_dernier_noeud(void*);
void* cr_kind(void*, void*);
void* cr_g(void*, void*);
void* cr_d(void*, void*);
void* cr_n(void*, void*);
void* cr_h(void*, void*);
void* cr_maj(void*, void*, void*, void*, void*, void*, void*);
void* cr_creer(void);
void* cr_noeud(void*, void*, void*);
void* cr_feuille(void*, void*);
void* cr_equilibrer(void*, void*);
void* cr_join(void*, void*, void*);
void* cr_concat(void*, void*, void*);
void* cr_aplatir_rec(void*, void*);
void* cr_aplatir(void*);
void* cr_codes(void*);
void* cr_collecter(void*, void*, void*, void*, void*, void*);
void* cr_codes_chaine(void*, void*, void*);
void* cr_tranche(void*, void*, void*);
void* cr_comparer(void*, void*);
void* cr_egal(void*, void*);
void* rose_u_long(void*);
void* u_get(void*, void*);
void* octet_brut(void*);
void* u_cont(void*);
void* u_tete(void*);
void* u_decode(void*, void*);
void* u_encode(void*);
void* u_cps(void*);
void* u_bytes(void*);
void* u_points(void*);
void* u_texte(void*);
void* u_brut(void*);
void* u_longueur(void*);
void* u_idx(void*, void*);
void* u_sous(void*, void*, void*);
void* u_compare(void*, void*);
void* u_ordre(void*);
void* u_caractere(void*);
void* u_tab(void);
void* u_dec_base(void*);
void* u_dec_mark(void*);
void* u_compose(void*, void*);
void* u_normalise(void*);
void* fx_tag_vide(void);
void* fx_tag_ent(void);
void* fx_tag_boo(void);
void* fx_tag_ch(void);
void* fx_tag_err(void);
void* fx_err_inconnu(void);
void* fx_err_arite(void);
void* fx_err_type(void);
void* fx_err_exec(void);
void* fx_err_indispo(void);
void* fx_erreur_texte(void*);
void* fx_vide(void);
void* fx_ent(void*);
void* fx_boo(void*);
void* fx_boo2(void*);
void* fx_err(void*);
void* fx_ch(void*);
void* fx_tag(void*);
void* fx_ent_val(void*);
void* fx_boo_val(void*);
void* fx_est_vide(void*);
void* fx_est_err(void*);
void* fx_err_code(void*);
void* fx_ch_long(void*);
void* fx_ch_code(void*, void*);
void* fx_ch_de(void*);
void* fx_vers_chaine(void*);
void* fx_nb_symbols(void);
void* fx_sym_nom(void*);
void* fx_sym_arite(void*);
void* fx_sym_params(void*);
void* fx_sym_ret(void*);
void* fx_trouver(void*);
void* fx_type_ok(void*, void*);
void* fx_sysfs_secondes(void);
void* fx_temps_secondes(void);
void* fx_nat_ecrire_bytes(void*, void*);
void* fx_nat_lire_texte(void*);
void* fx_nat_temps(void);
void* fx_nat_hasard(void*);
void* fx_nat_chaine(void*);
void* fx_nat_graine(void*);
void* fx_eval_simple(void*);
void* fx_nat_eval_expr(void*);
void* ffi_appeler(void*, void*, void*, void*);
void* ffi_ecrire_bytes(void*, void*);
void* ffi_lire_texte(void*);
void* ffi_temps(void);
void* ffi_hasard(void*);
void* ffi_chaine(void*);
void* ffi_graine(void*);
void* ffi_eval_expr(void*);
void* sc_chemin_horloge(void);
void* sc_temps_natif_actif(void);
void* sc_lire_horloge_brut(void);
void* sc_horloge_secondes(void);
void* sc_uptime_centiemes(void);
void* sc_ecrire_octets(void*, void*);
void* sc_lire_fichier(void*);
void* sc_fichier_non_vide(void*);
void* sc_nb_syscalls(void);
void* sc_syscall_nom(void*);
void* sc_syscall_emis(void*);
void* sc_syscall_trouver(void*);
void* rep_vtag(void*);
void* rep_vpay(void*);
void* rep_digit_at(void*, void*);
void* rep_bnorm(void*);
void* rep_babs(void*);
void* rep_bneg(void*);
void* rep_bcmp(void*, void*);
void* rep_badd_pos(void*, void*);
void* rep_bsub_pos(void*, void*);
void* rep_badd(void*, void*);
void* rep_bsub(void*, void*);
void* rep_bmul_small(void*, void*);
void* rep_bmul(void*, void*);
void* rep_bdivmod(void*, void*);
void* rep_bdiv(void*, void*);
void* rep_bmod(void*, void*);
void* rep_bpow(void*, void*);
void* rep_fact_big(void*);
void* rep_fib_big(void*);
void* rep_vi(void*);
void* rep_vs(void*);
void* rep_vb(void*);
void* rep_val_type(void*);
void* rep_val_truth(void*);
void* rep_val_str(void*);
void* rep_val_cmp(void*, void*);
void* rep_val_eq(void*, void*);
void* rep_val_add(void*, void*);
void* rep_val_sub(void*, void*);
void* rep_val_mul(void*, void*);
void* rep_val_div(void*, void*);
void* rep_val_mod(void*, void*);
void* rep_val_pow(void*, void*);
void* rep_val_neg(void*);
void* rep_call_prim(void*, void*);
void* rep_tokens(void*);
void* rep_op(void*);
void* rep_op_at(void*, void*);
void* rep_prec(void*);
void* rep_var_get(void*, void*);
void* rep_var_set(void*, void*, void*);
void* rep_parse_atom(void*, void*, void*);
void* rep_parse_postfix(void*, void*, void*);
void* rep_parse_pow(void*, void*, void*);
void* rep_parse_mul(void*, void*, void*);
void* rep_parse_add(void*, void*, void*);
void* rep_parse_cmp(void*, void*, void*);
void* rep_parse_and(void*, void*, void*);
void* rep_parse_or(void*, void*, void*);
void* rep_eval(void*, void*);
void* rep_trim(void*);
void* rep_find(void*, void*);
void* rep_split_lines(void*);
void* rep_def_name(void*);
void* rep_cmd(void*);
void* rep_run(void*);
void* cli_banniere(void);
void* cli_aide(void);
void* cli_info(void);
void* cli_aide_comp(void);
void* cli_aide_comp_nu(void);
void* cli_aide_methode(void);
void* cli_aide_run(void);
void* cli_aide_jit(void);
void* cli_aide_interprete(void);
void* cli_aide_transpile(void);
void* cli_cible_transpile(void*);
void* cli_refus_cible_transpile(void*);
void* cli_aide_bc(void);
void* cli_aide_rvm(void);
void* cli_aide_aot(void);
void* cli_aide_console(void);
void* cli_aide_lenteur(void);
void* cli_aide_pour(void*);
void* cli_err(void*);
void* mc_hex_val(void*);
void* mc_elf_gabarit(void*);
void* mc_menu_texte(void);
void* mc_tokens_du(void*);
void* mc_ast_du(void*);
void* mc_latex_du(void*, void*);
void* mc_trouve(void*, void*);
void* mc_base(void*);
void* mc_sans_ext(void*);
void* mc_dossier(void*);
void* mc_const_rir(void*);
void* sw_octet(void*);
void* sw_u16le(void*);
void* sw_u32le(void*);
void* sw_uleb(void*);
void* sw_sleb(void*);
void* sw_uleb_len(void*);
void* sw_sleb_len(void*);
void* sw_chaine(void*);
void* sw_section(void*, void*);
void* sw_refus(void*);
void* sw_i64c(void*);
void* sw_i32c(void*);
void* sw_lget(void*);
void* sw_lset(void*);
void* sw_call(void*);
void* sw_ld64(void*);
void* sw_st64(void*);
void* sw_wrap(void);
void* sw_fi_alloc(void);
void* sw_fi_lst_new(void);
void* sw_fi_lst_len(void);
void* sw_fi_lst_get(void);
void* sw_fi_lst_append(void);
void* sw_verif_liste(void);
void* sw_tokens(void*);
void* sw_opbin(void*);
void* sw_entier(void*);
void* sw_slot_de(void*, void*);
void* sw_expr(void*, void*, void*, void*, void*);
void* sw_reste(void*, void*);
void* sw_alloc_locaux(void);
void* sw_alloc_code(void);
void* sw_lst_new_locaux(void);
void* sw_lst_new_code(void);
void* sw_lst_len_locaux(void);
void* sw_lst_len_code(void);
void* sw_lst_get_locaux(void);
void* sw_lst_get_code(void);
void* sw_lst_append_locaux(void);
void* sw_lst_append_code(void);
void* sw_types_etendu(void);
void* sw_fonctions_etendu(void);
void* sw_memoire_section(void);
void* sw_code_auxiliaires(void*, void*);
void* sw_module(void*);
void* sb_octet(void*);
void* sb_u32le(void*);
void* sb_chaine(void*);
void* sb_bool(void*);
void* sb_tokens(void*);
void* sb_lignes(void*);
void* sb_nom_slot(void*, void*);
void* sb_est_lit(void*);
void* sb_lit_chaine(void*);
void* sb_desc(void*);
void* sb_expr(void*, void*, void*, void*, void*, void*);
void* sb_prend_desc(void*, void*, void*);
void* sb_ligne_de_instr(void*, void*, void*, void*);
void* sb_est_op(void*);
void* sb_num_instr(void*, void*);
void* sb_cherche_retour(void*, void*, void*, void*, void*);
void* sb_compte(void*, void*, void*, void*);
void* sb_instrs(void*, void*, void*, void*, void*, void*, void*);
void* sb_kind(void*);
void* sb_tok(void*, void*);
void* sb_module_avec(void*, void*);
void* sb_module(void*);
void* mc_elf_hex(void);
void* g5_lay_v(void*);
void* RET_I(void);
void* SVC_I(void);
void* addi(void*, void*, void*);
void* addr(void*, void*, void*);
void* andr(void*, void*, void*);
void* cmpi(void*, void*);
void* cmpr(void*, void*);
void* cset(void*, void*);
void* eorr(void*, void*, void*);
void* g4_entier_ou_zero(void*);
void* g4_lignes(void*);
void* g4_pos(void*, void*);
void* g4_ratio_texte(void*);
void* g4_trim(void*);
void* g5_alloc_inline(void);
void* g5_argoff(void*, void*);
void* g5_asr3(void*, void*);
void* g5_assemble(void*, void*);
void* g5_atom_len(void*, void*);
void* g5_branch(void*, void*);
void* g5_branch_off(void*, void*);
void* g5_cible(void*, void*);
void* g5_op_slot(void*, void*, void*);
void* g5_op_ecrit(void*, void*, void*);
void* g5_op_app(void*);
void* g5_est_incr(void*, void*);
void* g5_essai_boucle(void*, void*, void*, void*, void*);
void* g5_layout(void*);
void* g5_compile_fonction(void*, void*, void*, void*);
void* g5_cond(void*);
void* g5_const_clear(void*);
void* g5_cps(void*);
void* g5_elf(void*);
void* g5_emit(void*);
void* g5_emit_abs(void*);
void* g5_emit_addsp(void*);
void* g5_emit_alloc(void*);
void* g5_emit_argument(void*);
void* g5_emit_bigadd(void*);
void* g5_emit_bigcmp(void*);
void* g5_emit_bigneg(void*);
void* g5_emit_bigpromote(void*);
void* g5_emit_bigmul(void*);
void* g5_emit_chbig(void*);
void* g5_emit_car(void*);
void* g5_emit_cat(void*);
void* g5_emit_ch(void*);
void* g5_emit_chbool(void*);
void* g5_emit_chmod(void*);
void* g5_emit_clex(void*);
void* g5_emit_cmp_value(void*);
void* g5_emit_ecrire(void*);
void* g5_emit_entier(void*);
void* g5_emit_execve(void*);
void* g5_emit_gc_alloue(void*);
void* g5_emit_gc_liberer(void*);
void* g5_emit_gc_restore(void*);
void* g5_emit_gc_save(void*);
void* g5_emit_gc_stats(void*);
void* g5_emit_tasall(void*);
void* g5_emit_taslire(void*);
void* g5_emit_tasecrire(void*);
void* g5_emit_tascaselire(void*);
void* g5_emit_tascaseecrire(void*);
void* g5_emit_graine(void*);
void* g5_emit_hasard(void*);
void* g5_emit_idx(void*);
void* g5_emit_inser(void*);
void* g5_emit_join(void*);
void* g5_emit_len(void*);
void* g5_emit_lire_octets(void*);
void* g5_emit_lire(void*);
void* g5_emit_max(void*);
void* g5_emit_min(void*);
void* g5_emit_mmap(void*);
void* g5_emit_mprotect(void*);
void* g5_emit_nbargs(void*);
void* g5_emit_octetl(void*);
void* g5_emit_ordre(void*);
void* g5_emit_par(void*);
void* g5_emit_plist(void*);
void* g5_emit_print(void*);
void* g5_emit_quit(void*);
void* g5_emit_tampon(void*);
void* g5_emit_vider(void*);
void* g5_emit_repli(void*);
void* g5_emit_chemin_moteur(void*);
void* g5_emit_rng_core(void*, void*);
void* g5_emit_rng_step(void);
void* g5_emit_sous(void*);
void* g5_emit_strcmp(void*);
void* g5_emit_streq(void*);
void* g5_emit_stub0(void*);
void* g5_emit_stubs(void*);
void* g5_emit_subsp(void*);
void* g5_emit_suppr(void*);
void* g5_emit_table(void*);
void* g5_emit_type(void*);
void* g5_est_bool(void*, void*, void*);
void* g5_eval(void*, void*, void*, void*);
void* g5_fail(void*);
void* g5_fold(void*, void*, void*);
void* g5_framesize(void*);
void* g5_gaddr(void*, void*);
void* g5_global_id(void*);
void* g5_hasbig(void*, void*, void*);
void* g5_hasdiv(void*, void*);
void* g5_is_principal(void*);
void* g5_labelidx(void*);
void* g5_list_kind(void*, void*);
void* g5_listoff(void*, void*);
void* g5_load(void*, void*);
void* g5_load_val(void*, void*);
void* g5_lsl3(void*, void*);
void* g5_lsr3(void*, void*);
void* g5_lsrk(void*, void*, void*);
void* g5_reciproke(void*);
void* g5_make_str(void*);
void* g5_mark(void*);
void* g5_masktag(void*, void*);
void* g5_next(void*);
void* g5_noms(void*);
void* g5_nu_op(void*);
void* g5_op(void*, void*, void*, void*, void*);
void* g5_parse(void*);
void* g5_patch(void);
void* g5_puts(void*);
void* g5_puts2(void*);
void* g5_rden(void*);
void* g5_read_slot(void*, void*);
void* g5_read_var(void*, void*);
void* g5_rnorm(void*, void*);
void* g5_rnum(void*);
void* g5_set_globaux(void*, void*);
void* g5_skip_expr(void*, void*);
void* g5_table_noms(void*);
void* g5_slot_of(void*, void*);
void* g5_slotoff(void*);
void* g5_sub(void*, void*, void*);
void* g5_tag1(void*, void*);
void* g5_tag2(void*, void*);
void* g5_tagbits(void*, void*);
void* g5_tmpoff(void*);
void* g5_tokens(void*);
void* g5_unescape(void*);
void* g5_utf8(void*);
void* g5_wrap(void*, void*);
void* g5_write_slot(void*, void*);
void* g5_write_var(void*, void*);
void* gc_meta(void*);
void* ldrbio(void*, void*, void*);
void* ldrbr(void*, void*, void*);
void* ldroff(void*, void*, void*);
void* lsri(void*, void*, void*);
void* movk(void*, void*, void*);
void* movz(void*, void*);
void* msubr(void*, void*, void*, void*);
void* mulr(void*, void*, void*);
void* orrr(void*, void*, void*);
void* sdivr(void*, void*, void*);
void* strbio(void*, void*, void*);
void* strbr(void*, void*, void*);
void* stroff(void*, void*, void*);
void* subi(void*, void*, void*);
void* subr(void*, void*, void*);
void* u16le(void*);
void* u32le(void*);
void* u64le(void*);
void* udivr(void*, void*, void*);
void* umulh(void*, void*, void*);
void* addsr(void*, void*, void*);
void* subsr(void*, void*, void*);
void* smulh(void*, void*, void*);
void* ldrxr(void*, void*, void*);
void* strxr(void*, void*, void*);
void* ea_rir_vers_elf(void*);
void* chmod(void*, void*);
void* execve(void*);
void* js_lignes(void*);
void* js_tokens(void*);
void* js_debut(void*, void*);
void* js_trim(void*);
void* js_wrap(void*, void*);
void* js_erreur(void*);
void* js_derniere_erreur(void);
void* js_est_op(void*);
void* js_parse_rir(void*);
void* js_fn_id(void*);
void* js_slot_of(void*, void*);
void* js_emit(void*);
void* js_emit_rel(void*, void*);
void* js_mark(void*);
void* js_find(void*);
void* js_patch(void);
void* js_mov(void*, void*);
void* js_newtmp(void);
void* js_slotoff(void*);
void* js_frame(void);
void* js_cond(void*);
void* js_expr(void*, void*, void*);
void* js_emit_print(void);
void* js_emit_fn(void*);
void* js_assemble(void*);
void* js_elf(void*);
void* js_eligible(void*);
void* or_dummy2(void*);
void* or_dummy(void*);
void* js_compiler(void*);
void* js_run(void*);
void* mc_scan_pos(void*, void*, void*);
void* mc_scan_lignes(void*);
void* mc_scan_caracteres(void*);
void* mc_hashes(void*);
void* dossier_temp(void);
void* mc_cache_chemin(void*);
void* mc_cache_chemin_sh(void*, void*);
void* mc_enc(void*);
void* mc_dec(void*, void*);
void* mc_io_verifier_rejouer(void*);
void* mc_count_mot(void*, void*);
void* mc_trace_eligible(void*);
void* mc_fold_ligne_puissance(void*);
void* mc_fold_rir_powers(void*);
void* mcce_tokens(void*);
void* mcce_unescape(void*);
void* mcce_normdec(void*);
void* mcce_digits(void*);
void* mcce_int(void*);
void* mcce_var(void*, void*);
void* mcce_eval(void*, void*, void*);
void* mcce_affiche(void*);
void* mcce_trim(void*);
void* mcce_slotname(void*, void*);
void* mcce_src_lines(void*);
void* mcce_src_arg(void*, void*);
void* mcce_src_args(void*);
void* mcce_src_pos(void*, void*);
void* mcce_src_expr(void*);
void* mcce_fold_source(void*);
void* mcce_fold(void*);
void* mc_const_programme(void*);
void* mcf_ok(void*);
void* mcf_eval(void*, void*, void*);
void* mcf_programme(void*);
void* bud_lire(void*);
void* bud_entier_chaine(void*);
void* bud_tokens(void*);
void* bud_idx(void*);
void* bud_acc(void*);
void* bud_sceller(void*, void*);
void* bud_objet(void*, void*, void*, void*);
void* bud_valeur(void*, void*, void*, void*);
void* bud_parse(void*);
void* bud_champ(void*, void*);
void* bud_entier(void*, void*);
void* bud_booleen(void*, void*);
void* bud_pos_egale(void*);
void* bud_valider(void*);
void* tx_ligne(void*, void*);
void* tx_trim(void*);
void* tx_commence(void*, void*);
void* tx_lignes(void*);
void* tx_mot(void*, void*);
void* tx_mot_suiv(void*, void*);
void* tx_tokens(void*);
void* tx_res(void*, void*);
void* tx_nom(void*);
void* tx_lit(void*, void*);
void* tx_chaine(void*, void*);
void* tx_op_bin(void*, void*);
void* tx_token(void*, void*);
void* tx_suit(void*, void*);
void* tx_expr(void*, void*, void*);
void* tx_rend_expr(void*, void*);
void* tx_pre_js(void);
void* tx_pre_py(void);
void* tx_pre_c(void);
void* tx_preamble(void*);
void* tx_indent(void*, void*);
void* tx_instr(void*, void*, void*, void*);
void* tx_table_noms(void*);
void* tx_slot_nom(void*, void*);
void* tx_remplace_noms(void*, void*);
void* tx_init_params(void*, void*, void*);
void* tx_fonction(void*, void*, void*, void*, void*, void*);
void* tx_emettre(void*, void*);
void* c0_present(void*, void*);
void* c0_valeur(void*, void*);
void* c0_jeton(void*);
void* c0_reg_add(void*, void*, void*);
void* c0_reg_lignes(void*, void*, void*, void*);
void* c0_assoc_dry(void*, void*, void*, void*);
void* c0_assoc_aide(void);
void* c0_update_aide(void*);
void* c0_update_dry(void*);
void* c0_octets_bruts(void*);
void* c0_reg_file(void*, void*, void*, void*);
void* c0_refus(void*);
void* rvm_parts(void*);
void* rvm_vstr_i(void*);
void* rvm_octet_c(void*);
void* rvm_p10(void*);
void* rvm_ip(void*);
void* rvm_iv(void*);
void* rvm_ival(void*);
void* rvm_i2(void*);
void* rvm_v2(void*);
void* rvm_pack(void*);
void* rvm_take(void*, void*);
void* rvm_octet(void*);
void* rvm_u8(void*);
void* rvm_u32(void*);
void* rvm_str(void*);
void* rvm_bool(void*);
void* rvm_skip_expr(void*);
void* rvm_skip_instrs(void*, void*);
void* rvm_skip_instr(void*);
void* rvm_lier(void*, void*);
void* rvm_lookup(void*, void*);
void* rvm_find_fn(void*);
void* rvm_eval(void*, void*, void*);
void* rvm_binaire(void*, void*, void*);
void* rvm_sousfact(void*);
void* rvm_est_premier_str(void*);
void* rvm_primorielle(void*);
void* rvm_terminal(void*);
void* rvm_superfact(void*);
void* rvm_exec(void*, void*, void*, void*);
void* rvm_call_fn(void*, void*, void*);
void* rvm_instr(void*, void*, void*);
void* rvm_charger(void*);
void* rvm_run(void*);
void* cn_code_op(void*);
void* bu_noms_ops(void);
void* bu_nom_op(void*);
void* bu_ajouter(void*, void*);
void* bu_cible(void*);
void* bu_sequence(void);
void* bu_operation(void*, void*);
void* cn_le(void*, void*, void*);
void* bu_traduire(void*, void*);
void* bu_octets(void*);
void* bu_emettre(void*, void*, void*);
void* ln_config(void*, void*, void*);
void* ln_ajouter_section(void*, void*);
void* ln_ecrire(void*, void*);
void* emettre_elf_print(void*, void*, void*, void*, void*);
void* an_si(void*);
void* an_gi(void*, void*);
void* an_ni(void*);
void* an_ai(void*, void*);
void* an_dernier(void*);
void* an_ss(void*);
void* an_gc(void*, void*);
void* an_nc(void*);
void* an_ac(void*, void*);
void* an_dit(void*);
void* an_diagnostics(void);
void* an_base(void);
void* an_fixe_base(void*);
void* an_init(void);
void* an_trim(void*);
void* an_digits(void*);
void* an_int(void*);
void* an_tk(void*);
void* an_tokenize(void*);
void* an_ligne(void*);
void* an_split(void*);
void* an_fin_fn(void*, void*, void*, void*, void*);
void* an_parse(void*);
void* an_nfn(void);
void* an_find_fn(void*);
void* an_find_slot(void*, void*);
void* an_nslots(void*);
void* an_scratch(void*);
void* an_emit(void*, void*, void*, void*);
void* an_dget(void*, void*);
void* an_label_new(void);
void* an_label_set(void*);
void* an_label_find(void*);
void* an_skip(void*);
void* an_load_slot(void*, void*);
void* an_store_slot(void*, void*);
void* an_expr(void*, void*);
void* an_zero_jz(void*, void*, void*);
void* an_sign_jz(void*, void*, void*);
void* an_diff(void*, void*);
void* an_jmp_faux_bin(void*, void*, void*, void*, void*);
void* an_jmp_faux(void*, void*, void*, void*);
void* an_prologue(void*);
void* an_epilogue(void*);
void* an_lower_op(void*, void*);
void* an_lower_fn(void*);
void* an_mop(void*, void*, void*, void*, void*);
void* an_mget(void*, void*);
void* an_expand(void);
void* an_est_long(void*);
void* an_raz_calc(void);
void* an_taille(void*, void*);
void* an_calcul_offsets(void*);
void* an_marque_longs(void);
void* an_resous_target(void*);
void* an_octet_cible(void*);
void* an_emit_final(void*);
void* an_abaisse_rir(void*, void*);
void* cn_entier_rir(void*);
void* cn_soutenable(void*);
void* cn_abaisser(void*);
void* mc_aot_soutenable(void*);
void* mc_aot_auto_possible(void*);
void* chemin_moteur(void*);
void* mc_argv0(void);
void* mc_shq(void*);

long lsrc_fnmap;
long lsrc_fnmap2;
long lsrc_strmap;
long lsrc_fngen;
long lsrc_sec_lo;
long lsrc_sec_hi;
void* lsrc_marks;
void* tok;
void* op_start;
long mc_trace_on;
long mc_fi_principal;
void* mc_trace_buf;
void* mc_io_reads;
void* mc_io_writes;
void* mc_io_unsafe;
void* io_wr_cache;
void* op_len;
void* fn_nom;
void* fn_first;
void* fn_nops;
void* fn_nslots;
void* fn_pn;
void* fn_pt;
void* fn_soff;
void* slot_nom;
void* glob_nom;
void* slot_gidx;
long fn_pure;
long fn_fib;
long fn_acc;
long cache_t;
long cache_cap;
void* lst_seq;
long rc;
long tas_ctl;
long tas;
long rev_actif;
long rev_mode;
long rev_principal_fi;
long rev_base;
long rev_fichiers;
long rep_banniere;
long rep_aide;
void* g5_code;
void* g5_meta;
long g5_next_tab;
void* g5_lbtabs;
long g5_lbti;
void* g5_ctr;
void* g5_fn;
void* g5_fnslot;
void* g5_fnam;
long g5_fsl;
long g5_fnmap;
long g5_gtab;
void* g5_fop;
void* g5_fnop;
void* g5_flbl;
void* g5_fparam;
void* g5_fret;
void* g5_ops;
void* g5_lay;
void* g5_RL;
void* g5_oplbl;
void* g5_endlbl;
void* g5_err;
long g5_run_aot;
long g5_aot_script;
long g5_aot_cap;
long g5_sbool;
long g5_slist;
long g5_sconst;
long g5_snostore;
void* g5_gnams;
long g5_allocl;
long g5_lenl;
long g5_ordl;
long g5_sousl;
long g5_idxl;
long g5_chl;
long g5_joindrel;
long g5_inserrel;
long g5_supprl;
long g5_entierl;
long g5_catl;
long g5_streql;
long g5_strcmpl;
long g5_stub0l;
long g5_stubsl;
long g5_tablel;
long g5_clexl;
long g5_quitl;
long g5_carl;
long g5_octetll;
long g5_parl;
long g5_absl;
long g5_minl;
long g5_maxl;
long g5_typel;
long g5_chbooll;
long g5_hasardl;
long g5_grainel;
long g5_bigprol;
long g5_bigaddl;
long g5_bignegl;
long g5_bigcmpl;
long g5_gcalloue_l;
long g5_gcliber_l;
long g5_gcsave_l;
long g5_gcrest_l;
long g5_gcstats_l;
long g5_nbargs_l;
long g5_argument_l;
long g5_plist_l;
long g5_lire_l;
long g5_lireoct_l;
long g5_ecrire_l;
long g5_mmap_l;
long g5_mprotect_l;
long g5_chmod_l;
long g5_execve_l;
long g5_tamponl;
long g5_viderl;
long g5_replil;
long g5_cheminl;
long g5_tasall_l;
long g5_taslire_l;
long g5_tasecrire_l;
long g5_tascaselire_l;
long g5_tascaseecrire_l;
long g5_bigmull;
long g5_chbigl;
void* js_code;
void* js_rel;
void* js_lbl;
void* js_fn;
void* js_par;
void* js_noms;
void* js_ops;
void* js_start;
void* js_count;
void* js_ctr;
void* js_errs;
void* rvm_b;
void* rvm_env;
void* rvm_fn_nom;
void* rvm_fn_deb;
void* rvm_fn_fin;
void* rvm_fn_par;
void* rvm_principal;
long mc_n;
long mc_cmd;
long mc_t0;
long mc_men0;
long mc_men0_t;
long mc_men0_c;
long mc_ed0;
long mc_sy0;
long mc_sy_code;
long mc_men;
long mc_men_t;
long mc_hc;
long mc_a;
long mc_men1;
long mc_men1_t;
long mc_men1_c;
long mc_ed1;
long mc_sy1;
long et_expr;
long et_i;
long fm_expr;
long fm_action;
long fm_sortie;
long fm_vals;
long fm_k;
long fm_a;
long fm_pos;
long fm_i;
long fm_nom;
long fm_txt;
void* fm_pair;
long mc_hklm;
long mc_en;
long mc_remove;
long mc_dry;
const char* mc_exe;
long mc_bad;
long mc_j;
long mc_lv;
long mc_reg;
const char* mc_sortie;
long mc_pkg;
long mc_url;
long mc_oct;
long mc_digest;
long mc_attendu;
long mc_rac;
long rose_var_mc_base;
long mc_cible;
long bp;
long mc_res;
long mc_errmsg;
long mc_rir;
long mc_src;
long mc_ap;
long mc_elf;
long mc_detail;
long mc_bin;
long mc_out;
long mc_arg;
long mc_est_rose;
long mc_ns;
long mc_debut;
long mc_magic;
long mc_wasm;
long mc_nb;
long mc_canon;
long mc_txt;
const char* mc_ext;
long mc_src_txt;
long mc_bc;
long rv_chemin;
long rv_txt;
long rv_ver;
long rp_src;
long db_n;
long db_prog;
long db_i;
long db_a;
long db_tmp;
long db_depart;
long db_t;
long db_k;
long db_min;
long db_analyse;
long db_rir;
long db_exec;
long db_util;
long db_ur;
long db_out;
void* cn_ops_idx;
void* cn_ops_flat;
void* cn_sec_idx;
void* cn_sec_oct;
long mc_val;
long mc_imm;
long mc_modele;
long mc_nboct;
long mc_queue;
long mc_qi;
long AN_S;
const char* AN_C;
void* an_tok;
void* an_fn_nom;
void* an_slot_nom;
void* an_glob_nom;
void* an_lstart;
void* an_llen;
void* an_lop;
void* an_opstart;
void* an_oplen;
void* an_opfn;
void* an_fnfirst;
void* an_fnnops;
void* an_fnnslots;
void* an_fnpn;
void* an_fnsoff;
void* an_desc;
void* an_opmap;
void* an_fnopbase;
void* an_fnentrydesc;
void* an_labcount;
void* an_labpairs;
void* an_curfn;
void* an_mops;
void* an_dmap;
void* an_moff;
void* an_fnentrymop;
void* an_adresse;
void* an_diag;
void* an_long;
long mc_ops;
long mc_profil;
long mc_octets;
long mc_cfg;
long mc_sec;
long mc_ok;
long ar_rir;
long ar_out;
long ar_j;
long ar_elf;
long ar_detail;
const char* mc_msg;
long mc_idx;
long rev_srcm;
long rev_tokm;
long mc_rm;
const char* mc_choix;
long mc_chemin;
long mc_sh;
long mc_argsig;
long mc_ak;
long mc_av;
long mc_tpath;
long mc_mpath;
long mc_trace;
long mc_meta;
long mc_sfc;
long mc_cached;
long mc_cfp;
long mc_srcfold;
long mc_cache;
long mc_aot_cle;
long mc_aot_elf_p;
long mc_aot_ok;
long mc_aot_elf;
long mc_aot_bail;
long mc_aot_eng;
long mc_aot_cmd;
long mc_aot_ai;
long mc_fold_out;
long mc_const;
long rev_cause;
long gi;
long pfi;
long p_off;
long p_n;
long mc_nf;
long mc_tout_fib;
long mc_i;
long mc_memo;
long mc_mem;
void* mc_args;
long mc_final;
long mc_trace_txt;
long mc_ti;
long mc_meta_txt;

void* lsrc_ls_est_absolu(void* p) {
  return (void*)0;
  return NULL;
}

void* lsrc_ls_dossier(void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_jointure(void* d, void* r) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_norm(void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_cherche(void* p, void* noms) {
  return (void*)0;
  return NULL;
}

void* lsrc_ls_lire(void* chemin, void* noms, void* srcs) {
  void* i = NULL;
  i = (void*)lsrc_ls_cherche(lsrc_ls_norm(chemin), noms);
  if ((long)((i > 0))) {
    return (void*)((Liste*)srcs)->data[(long)i];
  }
  i = (void*)lsrc_ls_cherche(chemin, noms);
  if ((long)((i > 0))) {
    return (void*)((Liste*)srcs)->data[(long)i];
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_ls_import_suivant(void* src, void* debut) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_champ(void* r, void* k) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_charger(void* chemin, void* inclu, void* noms, void* srcs, void* visites, void* prof, void* err) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_flat(void* s) {
  return (void*)NULL;
  return NULL;
}

void* lsrc_rnat_join(void* p, void* d, void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_join_nl(void* p, void* d, void* f) {
  void* m = NULL;
  if ((long)((((long)(f) - (long)(d)) <= 1))) {
    if ((long)((((long)(f) - (long)(d)) == 1))) {
      return (void*)((Liste*)p)->data[(long)d];
    }
    return (void*)"";
  }
  m = (void*)((long)(((long)(d) + (long)(((long)(((long)(f) - (long)(d))) - (long)(((long)(((long)(f) - (long)(d))) % (long)(2))))))) / (long)(2));
  return (void*)((long)(((long)(lsrc_rnat_join_nl(p, d, m)) + (long)("\\n"))) + (long)(lsrc_rnat_join_nl(p, m, f)));
  return NULL;
}

void* lsrc_est_chiffre(void* c) {
  return (void*)0;
  return NULL;
}

void* lsrc_est_lettre(void* c) {
  return (void*)0;
  return NULL;
}

void* lsrc_est_suite(void* c) {
  return (void*)0;
  return NULL;
}

void* lsrc_paire(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* lsrc_uni(void* c) {
  if ((long)((0 == 8776))) {
    return (void*)"≈";
  }
  if ((long)((0 == 8804))) {
    return (void*)"<=";
  }
  if ((long)((0 == 8805))) {
    return (void*)">=";
  }
  if ((long)((0 == 8800))) {
    return (void*)"!=";
  }
  if ((long)((0 == 215))) {
    return (void*)"*";
  }
  if ((long)((0 == 8901))) {
    return (void*)"*";
  }
  if ((long)((0 == 183))) {
    return (void*)"*";
  }
  if ((long)((0 == 247))) {
    return (void*)"div";
  }
  if ((long)((0 == 8592))) {
    return (void*)"=";
  }
  if ((long)((0 == 8594))) {
    return (void*)"->";
  }
  if ((long)((0 == 8730))) {
    return (void*)"racine";
  }
  return (void*)"";
  return NULL;
}

void* lsrc_car(void* c) {
  if ((long)((0 == 43))) {
    return (void*)"+";
  }
  if ((long)((0 == 45))) {
    return (void*)"-";
  }
  if ((long)((0 == 42))) {
    return (void*)"*";
  }
  if ((long)((0 == 47))) {
    return (void*)"/";
  }
  if ((long)((0 == 58))) {
    return (void*)":";
  }
  if ((long)((0 == 37))) {
    return (void*)"%";
  }
  if ((long)((0 == 94))) {
    return (void*)"^";
  }
  if ((long)((0 == 33))) {
    return (void*)"!";
  }
  if ((long)((0 == 46))) {
    return (void*)".";
  }
  if ((long)((0 == 44))) {
    return (void*)",";
  }
  if ((long)((0 == 63))) {
    return (void*)"?";
  }
  if ((long)((0 == 40))) {
    return (void*)"(";
  }
  if ((long)((0 == 41))) {
    return (void*)")";
  }
  if ((long)((0 == 123))) {
    return (void*)"{";
  }
  if ((long)((0 == 125))) {
    return (void*)"}";
  }
  if ((long)((0 == 91))) {
    return (void*)"[";
  }
  if ((long)((0 == 93))) {
    return (void*)"]";
  }
  if ((long)((0 == 59))) {
    return (void*)";";
  }
  if ((long)((0 == 60))) {
    return (void*)"<";
  }
  if ((long)((0 == 62))) {
    return (void*)">";
  }
  if ((long)((0 == 126))) {
    return (void*)"~";
  }
  if ((long)((0 == 64))) {
    return (void*)"@";
  }
  return (void*)"";
  return NULL;
}

void* lsrc_T0(void* g, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_VX0(void* x, void* p) {
  void* q = NULL;
  void* n = NULL;
  n = (void*)((Liste*)x)->len;
  q = (void*)p;
  if ((long)((q < 0))) {
    q = (void*)0;
  }
  if ((long)((q >= n))) {
    q = (void*)((long)(n) - (long)(1));
  }
  return (void*)((Liste*)x)->data[(long)q];
  return NULL;
}

void* lsrc_T1(void* g, void* p) {
  void* q = NULL;
  void* n = NULL;
  n = (void*)((Liste*)g)->len;
  q = (void*)((long)(p) + (long)(1));
  if ((long)((q < 0))) {
    q = (void*)0;
  }
  if ((long)((q >= n))) {
    q = (void*)((long)(n) - (long)(1));
  }
  return (void*)((Liste*)g)->data[(long)q];
  return NULL;
}

void* lsrc_VX1(void* x, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_GL0(void* gl, void* p) {
  return (void*)0;
  return NULL;
}

void* lsrc_EMOT(void* g, void* x, void* p, void* m) {
  return (void*)0;
  return NULL;
}

void* lsrc_SEPR(void* r) {
  return (void*)0;
  return NULL;
}

void* lsrc_NOD(void* r) {
  return (void*)"";
  return NULL;
}

void* lsrc_nomty(void* v) {
  return (void*)"";
  return NULL;
}

void* lsrc_BASE(void* v) {
  void* n = NULL;
  void* k = NULL;
  n = (void*)((Liste*)v)->len;
  k = (void*)0;
  while ((long)((k < n))) {
    if ((long)((0 == 124))) {
      return (void*)NULL;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)v;
  return NULL;
}

void* lsrc_tyb(void* b) {
  if ((long)((b == "liste_entier"))) {
    return (void*)"liste|entier";
  }
  return (void*)((long)(b) + (long)("|vide"));
  return NULL;
}

void* lsrc_estnum(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_contient_barre(void* v) {
  void* trouve = NULL;
  void* n = NULL;
  void* k = NULL;
  n = (void*)((Liste*)v)->len;
  k = (void*)0;
  trouve = (void*)0;
  while ((long)((k < n))) {
    if ((long)((0 == 47))) {
      trouve = (void*)1;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)(trouve == 1);
  return NULL;
}

void* lsrc_rangd(void* b) {
  return (void*)0;
  return NULL;
}

void* lsrc_promote(void* u1, void* u2) {
  return (void*)"";
  return NULL;
}

void* lsrc_gen(void) {
  void* lsrc_fngen = NULL;
  if ((long)(table_cle_existe((Table*)lsrc_fngen, (const char*)"g"))) {
    return (void*)NULL;
  }
  return (void*)0;
  return NULL;
}

void* lsrc_fn_pos(void* nom) {
  return (void*)0;
  return NULL;
}

void* lsrc_fn_cands(void* nom, void* cands) {
  return NULL;
}

void* lsrc_str_pos(void* nom) {
  return (void*)0;
  return NULL;
}

void* sc_index(void* nom, void* fnoms) {
  return (void*)0;
  return NULL;
}

void* sc_est(void* nom, void* fnoms) {
  return (void*)0;
  return NULL;
}

void* sc_taille(void* ix, void* fparams) {
  return (void*)0;
  return NULL;
}

void* sc_champ_pos(void* ch, void* ix, void* fparams) {
  return (void*)0;
  return NULL;
}

void* sc_champ_type(void* ch, void* ix, void* fparams) {
  return (void*)"";
  return NULL;
}

void* sc_champ_off(void* ch, void* ix, void* fparams) {
  return (void*)0;
  return NULL;
}

void* sc_compat(void* ta, void* tb, void* fnoms) {
  return (void*)0;
  return NULL;
}

void* lsrc_piece(void* s, void* sep, void* k) {
  return (void*)"";
  return NULL;
}

void* lsrc_nb_pieces(void* s, void* sep) {
  return (void*)0;
  return NULL;
}

void* lsrc_vabs(void* x) {
  return (void*)0;
  return NULL;
}

void* lsrc_pgcd2(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* lsrc_rpui(void* b, void* e) {
  return (void*)"";
  return NULL;
}

void* lsrc_rpetit(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rpiece(void* t, void* k) {
  return (void*)"";
  return NULL;
}

void* lsrc_rplie(void* n1, void* d1, void* n2, void* d2, void* op, void* e) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnum(void* t) {
  void* ok = NULL;
  void* k = NULL;
  void* n = NULL;
  n = (void*)((Liste*)t)->len;
  k = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((k >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 47))) {
        ok = (void*)0;
      } else {
        k = (void*)((long)(k) + (long)(1));
      }
    }
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_rden(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rnul(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rnorm(void* p, void* q) {
  return (void*)"";
  return NULL;
}

void* lsrc_signaler(void* lg, void* msg, void* err) {
  return NULL;
}

void* lsrc_reserver(void* nom, void* lg, void* err) {
  return NULL;
}

void* lsrc_env_get(void* nom, void* vn, void* vt) {
  return (void*)"";
  return NULL;
}

void* lsrc_env_put(void* nom, void* ty, void* vn, void* vt) {
  return NULL;
}

void* lsrc_noeud8(void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* kd, void* t, void* f, void* ga, void* gb, void* sa, void* ca, void* l) {
  return (void*)0;
  return NULL;
}

void* lsrc_inoeud7(void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* kd, void* no, void* e1, void* e2, void* b1, void* b2, void* l) {
  return (void*)0;
  return NULL;
}

void* lsrc_eclate_mod(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_eclate_nom(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_fnref_nom(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_nomid(void* g, void* x, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_typex(void* g, void* x, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_i_est_compteur(void* g, void* x) {
  return (void*)0;
  return NULL;
}

void* lsrc_atom(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_can_nud(void* k, void* ac, void* e) {
  return (void*)0;
  return NULL;
}

void* lsrc_ouvre_structure(void* g, void* p) {
  return (void*)0;
  return NULL;
}

void* lsrc_cvto_est_type(void* s) {
  return (void*)((((((s == "entier") || (s == "flottant")) || (s == "rationnel")) || (s == "chaine")) || (s == "liste")) || (s == "table"));
  return NULL;
}

void* lsrc_cvto_mot_en_chaine(void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* e, void* l) {
  return (void*)0;
  return NULL;
}

void* lsrc_cvto_rat_lit(void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* s, void* l) {
  return (void*)0;
  return NULL;
}

void* lsrc_cvto_lst_lit(void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* s, void* l) {
  return (void*)0;
  return NULL;
}

void* lsrc_post(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* qarg = NULL;
  void* z = NULL;
  void* lp = NULL;
  void* t = NULL;
  void* snom = NULL;
  void* sa = NULL;
  void* r = NULL;
  void* v2 = NULL;
  void* u = NULL;
  void* prim = NULL;
  void* cn = NULL;
  void* argn = NULL;
  void* r3 = NULL;
  void* cause = NULL;
  void* lf = NULL;
  void* rcn = NULL;
  void* nc = NULL;
  void* rv = NULL;
  void* q = NULL;
  void* jn = NULL;
  void* rr = NULL;
  void* dest = NULL;
  void* lb = NULL;
  void* enc = NULL;
  void* refus = NULL;
  void* rn = NULL;
  void* fin = NULL;
  void* ix = NULL;
  void* mod = NULL;
  void* u2 = NULL;
  void* cnn = NULL;
  void* tx0 = NULL;
  void* nom = NULL;
  void* ok = NULL;
  void* valeur = NULL;
  void* col = NULL;
  void* e = NULL;
  r = (void*)lsrc_atom(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    t = (void*)lsrc_T0(g, q);
    if ((long)(((t == "(") && lsrc_can_nud(k, ac, e)))) {
      lp = (void*)lsrc_GL0(gl, q);
      tx0 = (void*)((Liste*)tx)->data[(long)e];
      mod = (void*)lsrc_eclate_mod(tx0);
      nom = (void*)lsrc_eclate_nom(tx0);
      q = (void*)((long)(q) + (long)(1));
Liste* tmp1 = liste_new(1);
tmp1->data[0] = (long)((long)(0) - (long)(1));
      col = (void*)tmp1;
      nc = (void*)0;
      if ((long)((lsrc_T0(g, q) != ")"))) {
        v2 = (void*)1;
        while ((long)((v2 == 1))) {
          rr = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
          qarg = (void*)lsrc_SEPR(rr);
          argn = (void*)NULL;
          if ((long)(((nom == "cvto") && (mod == "")))) {
            argn = (void*)lsrc_cvto_mot_en_chaine(k, tx, tf, a, b, as, ac, lg, argn, lp);
          }
          rr = (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
liste_joindre((Liste*)col, (long)0);
          col;
          nc = (void*)((long)(nc) + (long)(1));
          q = (void*)lsrc_SEPR(rr);
          if ((long)((lsrc_T0(g, q) == ","))) {
            q = (void*)((long)(q) + (long)(1));
          } else {
            v2 = (void*)0;
          }
        }
      }
      if ((long)((lsrc_T0(g, q) == ")"))) {
        q = (void*)((long)(q) + (long)(1));
      }
      sa = (void*)((Liste*)al)->len;
      u = (void*)1;
      while ((long)((u <= nc))) {
liste_joindre((Liste*)al, (long)((Liste*)col)->data[(long)u]);
        al;
        u = (void*)((long)(u) + (long)(1));
      }
      if ((long)((((mod == "") && (((Liste*)k)->data[(long)e] == "v")) && (((Liste*)tf)->data[(long)e] == "i")))) {
        e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", "$", "", ((long)(0) - (long)(1)), e, sa, nc, lp);
      } else {
        e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ((long)(((long)(mod) + (long)(";"))) + (long)(nom)), "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), sa, nc, lp);
      }
    } else {
      if ((long)((t == "["))) {
        lb = (void*)lsrc_GL0(gl, q);
        q = (void*)((long)(q) + (long)(1));
        if ((long)((lsrc_T0(g, q) == ":"))) {
          q = (void*)((long)(q) + (long)(1));
          fin = (void*)((long)(0) - (long)(1));
          if ((long)((lsrc_T0(g, q) == "]"))) {
liste_joindre((Liste*)al, (long)e);
            al;
            fin = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ";longueur", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), ((long)(((Liste*)al)->len) - (long)(1)), 1, lb);
          } else {
            rr = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
            fin = (void*)NULL;
            q = (void*)lsrc_SEPR(rr);
          }
liste_joindre((Liste*)al, (long)e);
          al;
          z = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lit", "0", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, lb);
liste_joindre((Liste*)al, (long)z);
          al;
liste_joindre((Liste*)al, (long)fin);
          al;
          e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ";sous_chaine", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), ((long)(((Liste*)al)->len) - (long)(3)), 3, lb);
          if ((long)((lsrc_T0(g, q) == "]"))) {
            q = (void*)((long)(q) + (long)(1));
          }
        } else {
          rr = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
          ix = (void*)NULL;
          q = (void*)lsrc_SEPR(rr);
          if ((long)((lsrc_T0(g, q) == ":"))) {
            q = (void*)((long)(q) + (long)(1));
            fin = (void*)((long)(0) - (long)(1));
            if ((long)((lsrc_T0(g, q) == "]"))) {
liste_joindre((Liste*)al, (long)e);
              al;
              fin = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ";longueur", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), ((long)(((Liste*)al)->len) - (long)(1)), 1, lb);
            } else {
              r3 = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
              fin = (void*)NULL;
              q = (void*)lsrc_SEPR(r3);
            }
liste_joindre((Liste*)al, (long)e);
            al;
liste_joindre((Liste*)al, (long)ix);
            al;
liste_joindre((Liste*)al, (long)fin);
            al;
            e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ";sous_chaine", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), ((long)(((Liste*)al)->len) - (long)(3)), 3, lb);
            if ((long)((lsrc_T0(g, q) == "]"))) {
              q = (void*)((long)(q) + (long)(1));
            }
          } else {
            e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "idx", "", "", e, ix, 0, 0, lb);
            if ((long)((lsrc_T0(g, q) == "]"))) {
              q = (void*)((long)(q) + (long)(1));
            }
          }
        }
      } else {
        if ((long)((t == "."))) {
          lb = (void*)lsrc_GL0(gl, q);
          rn = (void*)lsrc_nomid(g, x, ((long)(q) + (long)(1)));
          q = (void*)lsrc_SEPR(rn);
          cn = (void*)lsrc_NOD(rn);
          e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "champ", cn, "", e, ((long)(0) - (long)(1)), 0, 0, lb);
        } else {
          if ((long)((((t == "{") && (((Liste*)k)->data[(long)e] == "v")) && lsrc_ouvre_structure(g, ((long)(q) + (long)(1)))))) {
            lb = (void*)lsrc_GL0(gl, q);
            snom = (void*)((Liste*)tx)->data[(long)e];
            q = (void*)((long)(q) + (long)(1));
Liste* tmp2 = liste_new(1);
tmp2->data[0] = (long)((long)(0) - (long)(1));
            col = (void*)tmp2;
            nc = (void*)0;
            enc = (void*)1;
            while ((long)((enc == 1))) {
              if ((long)(((lsrc_T0(g, q) == "}") || (lsrc_T0(g, q) == "eof")))) {
                enc = (void*)0;
              } else {
                rcn = (void*)lsrc_nomid(g, x, q);
                q = (void*)lsrc_SEPR(rcn);
                cnn = (void*)lsrc_NOD(rcn);
                jn = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "cnom", cnn, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, lb);
liste_joindre((Liste*)col, (long)jn);
                col;
                if ((long)((lsrc_T0(g, q) == ":"))) {
                  q = (void*)((long)(q) + (long)(1));
                }
                rv = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
                q = (void*)lsrc_SEPR(rv);
liste_joindre((Liste*)col, (long)0);
                col;
                nc = (void*)((long)(nc) + (long)(2));
                if ((long)(((lsrc_T0(g, q) == ",") || (lsrc_T0(g, q) == ";")))) {
                  q = (void*)((long)(q) + (long)(1));
                } else {
                  enc = (void*)0;
                }
              }
            }
            if ((long)((lsrc_T0(g, q) == "}"))) {
              q = (void*)((long)(q) + (long)(1));
            }
            sa = (void*)((Liste*)al)->len;
            u2 = (void*)1;
            while ((long)((u2 <= nc))) {
liste_joindre((Liste*)al, (long)((Liste*)col)->data[(long)u2]);
              al;
              u2 = (void*)((long)(u2) + (long)(1));
            }
            e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "strct", snom, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), sa, nc, lb);
          } else {
            ok = (void*)0;
          }
        }
      }
    }
  }
  if ((long)((lsrc_T0(g, q) == "->"))) {
    dest = (void*)lsrc_VX0(x, ((long)(q) + (long)(1)));
    lf = (void*)lsrc_GL0(gl, q);
    valeur = (void*)((long)(0) - (long)(1));
    refus = (void*)0;
    cause = (void*)"";
    prim = (void*)dest;
    if ((long)((dest == "entier"))) {
      prim = (void*)"entier";
      if ((long)(((((Liste*)k)->data[(long)e] == "lit") && ((((Liste*)tf)->data[(long)e] == "1") || lsrc_contient_barre(((Liste*)tx)->data[(long)e]))))) {
        prim = (void*)"partie_entiere";
      } else {
        if ((long)(((((Liste*)k)->data[(long)e] == "bin") && (((Liste*)tx)->data[(long)e] == "/")))) {
          prim = (void*)"partie_entiere";
        }
      }
      valeur = (void*)e;
    } else {
      if ((long)(((dest == "flottant") || (dest == "chaine")))) {
        valeur = (void*)e;
      } else {
        if ((long)(((dest == "rationnel") && (((Liste*)k)->data[(long)e] == "ch")))) {
          valeur = (void*)lsrc_cvto_rat_lit(k, tx, tf, a, b, as, ac, lg, ((Liste*)tx)->data[(long)e], lf);
        } else {
          if ((long)(((dest == "liste") && (((Liste*)k)->data[(long)e] == "ch")))) {
            valeur = (void*)lsrc_cvto_lst_lit(k, tx, tf, a, b, as, ac, lg, al, ((Liste*)tx)->data[(long)e], lf);
          } else {
            refus = (void*)1;
            cause = (void*)((long)(((long)("transformation -> non supportée pour la cible '") + (long)(dest))) + (long)("'"));
            if ((long)((!(lsrc_cvto_est_type(dest))))) {
              cause = (void*)((long)(((long)("type cible inconnu '") + (long)(dest))) + (long)("'"));
            }
          }
        }
      }
    }
    if ((long)((refus == 1))) {
      e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "cvto_refus", cause, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, lf);
    } else {
      e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "cvto", prim, "", valeur, ((long)(0) - (long)(1)), 0, 0, lf);
    }
    q = (void*)((long)(q) + (long)(2));
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_unai(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_puis(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* r = NULL;
  void* lo = NULL;
  void* d = NULL;
  void* q = NULL;
  void* e = NULL;
  void* i = NULL;
  r = (void*)lsrc_unai(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  if ((long)((lsrc_T0(g, q) == "^"))) {
    lo = (void*)lsrc_GL0(gl, q);
    d = (void*)lsrc_puis(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", "^", "", e, NULL, 0, 0, lo);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_prod(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_somme(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_compa(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* t = NULL;
  void* r = NULL;
  void* lo = NULL;
  void* d = NULL;
  void* op = NULL;
  void* q = NULL;
  void* ok = NULL;
  void* e = NULL;
  r = (void*)lsrc_somme(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    t = (void*)lsrc_T0(g, q);
    op = (void*)"";
    if ((long)((((((((((t == "<") || (t == "<=")) || (t == ">")) || (t == ">=")) || (t == "==")) || (t == "!=")) || (t == "≈")) || (t == "?=")) || (t == "=~")))) {
      op = (void*)t;
    }
    if ((long)((op == ""))) {
      ok = (void*)0;
    } else {
      lo = (void*)lsrc_GL0(gl, q);
      d = (void*)lsrc_somme(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
      e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", op, "", e, NULL, 0, 0, lo);
      q = (void*)lsrc_SEPR(d);
    }
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_nonx(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_nonx_helper(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_etx(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* q = NULL;
  void* lo = NULL;
  void* d = NULL;
  void* e = NULL;
  void* r = NULL;
  r = (void*)lsrc_nonx(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  while ((long)(lsrc_EMOT(g, x, q, "et"))) {
    lo = (void*)lsrc_GL0(gl, ((long)(q) + (long)(1)));
    d = (void*)lsrc_nonx(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", "et", "", e, NULL, 0, 0, lo);
    q = (void*)lsrc_SEPR(d);
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_expr1(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_instruction(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg) {
  void* nd = NULL;
  void* t = NULL;
  void* corps2 = NULL;
  void* r = NULL;
  void* l = NULL;
  void* c = NULL;
  void* corps1 = NULL;
  void* d = NULL;
  void* iv = NULL;
  void* rv = NULL;
  void* rf = NULL;
  void* q = NULL;
  void* rd = NULL;
  void* rn = NULL;
  void* suiv = NULL;
  void* nom = NULL;
  void* i = NULL;
  t = (void*)lsrc_T0(g, p);
  l = (void*)lsrc_GL0(gl, p);
  if ((long)((t == "{"))) {
    c = (void*)lsrc_bloc(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "bloc", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), lsrc_NOD(c), "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == ">>"))) {
    r = (void*)lsrc_expr1(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "aff", "", NULL, ((long)(0) - (long)(1)), "", "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "<<"))) {
    rn = (void*)lsrc_nomid(g, x, ((long)(p) + (long)(1)));
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "lire", lsrc_NOD(rn), ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), "", "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "?"))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((lsrc_T0(g, q) == "("))) {
      q = (void*)((long)(q) + (long)(1));
    }
    r = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    if ((long)((lsrc_T0(g, q) == ")"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    c = (void*)lsrc_corps_chevron(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "si", "", NULL, ((long)(0) - (long)(1)), lsrc_NOD(c), "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "@"))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((lsrc_T0(g, q) == "("))) {
      q = (void*)((long)(q) + (long)(1));
    }
    r = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    if ((long)((lsrc_T0(g, q) == ")"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    c = (void*)lsrc_corps_chevron(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "tq", "", NULL, ((long)(0) - (long)(1)), lsrc_NOD(c), "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)(((t == "ident") && (lsrc_VX0(x, p) == "si")))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((lsrc_T0(g, q) == "("))) {
      q = (void*)((long)(q) + (long)(1));
    }
    r = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    if ((long)((lsrc_T0(g, q) == ")"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    c = (void*)lsrc_bloc(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    q = (void*)lsrc_SEPR(c);
    corps1 = (void*)lsrc_NOD(c);
    corps2 = (void*)"";
    if ((long)(lsrc_EMOT(g, x, q, "sinon"))) {
      if ((long)((lsrc_T0(g, ((long)(q) + (long)(1))) == "{"))) {
        d = (void*)lsrc_bloc(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
        q = (void*)lsrc_SEPR(d);
        corps2 = (void*)lsrc_NOD(d);
      } else {
        d = (void*)lsrc_instruction(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
        q = (void*)lsrc_SEPR(d);
        corps2 = (void*)lsrc_NOD(d);
      }
    }
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "si", "", NULL, ((long)(0) - (long)(1)), corps1, corps2, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)(((t == "ident") && (lsrc_VX0(x, p) == "tant_que")))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((lsrc_T0(g, q) == "("))) {
      q = (void*)((long)(q) + (long)(1));
    }
    r = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    if ((long)((lsrc_T0(g, q) == ")"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    c = (void*)lsrc_bloc(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "tq", "", NULL, ((long)(0) - (long)(1)), lsrc_NOD(c), "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)(((t == "ident") && (lsrc_VX0(x, p) == "pour")))) {
    q = (void*)((long)(p) + (long)(1));
    rn = (void*)lsrc_nomid(g, x, q);
    q = (void*)lsrc_SEPR(rn);
    nom = (void*)lsrc_NOD(rn);
    if ((long)(lsrc_EMOT(g, x, q, "de"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    rd = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(rd);
    if ((long)(lsrc_EMOT(g, x, q, "vers"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    rf = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(rf);
    c = (void*)lsrc_bloc(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "pour", nom, NULL, NULL, lsrc_NOD(c), "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)(((t == "ident") && (lsrc_VX0(x, p) == "retour")))) {
    suiv = (void*)lsrc_T1(g, p);
    if ((long)((((suiv == ";") || (suiv == "}")) || (suiv == "eof")))) {
      i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "retour", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), "", "", l);
      return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
    }
    r = (void*)lsrc_expr1(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "retour", "", NULL, ((long)(0) - (long)(1)), "", "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)(((((t == "ident") || (t == "mot")) || (t == "var")) && (lsrc_T1(g, p) == "=")))) {
    rn = (void*)lsrc_nomid(g, x, p);
    q = (void*)lsrc_SEPR(rn);
    if ((long)((lsrc_T0(g, q) == "="))) {
      q = (void*)((long)(q) + (long)(1));
    }
    r = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
    i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "affi", lsrc_NOD(rn), NULL, ((long)(0) - (long)(1)), "", "", l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  r = (void*)lsrc_expr1(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  nd = (void*)NULL;
  if ((long)(((lsrc_T0(g, q) == "=") && ((((Liste*)k)->data[(long)nd] == "champ") || (((Liste*)k)->data[(long)nd] == "deref"))))) {
    rv = (void*)lsrc_expr1(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(rv);
    iv = (void*)NULL;
    if ((long)((((Liste*)k)->data[(long)nd] == "champ"))) {
      i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "echamp", ((Liste*)tx)->data[(long)nd], ((Liste*)a)->data[(long)nd], iv, "", "", l);
    } else {
      i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "ederef", "", ((Liste*)a)->data[(long)nd], iv, "", "", l);
    }
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  i = (void*)lsrc_inoeud7(ik, ino, ie, ie2, ib1, ib2, ilg, "expr", "", nd, ((long)(0) - (long)(1)), "", "", l);
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_bloc(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg) {
  return (void*)"";
  return NULL;
}

void* lsrc_corps_chevron(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg) {
  void* ch = NULL;
  void* t = NULL;
  void* r = NULL;
  void* q = NULL;
  void* ok = NULL;
  q = (void*)p;
  if ((long)((lsrc_T0(g, q) == "["))) {
    q = (void*)((long)(q) + (long)(1));
  }
  ch = (void*)"";
  ok = (void*)1;
  while ((long)((ok == 1))) {
    t = (void*)lsrc_T0(g, q);
    if ((long)(((t == "]") || (t == "eof")))) {
      ok = (void*)0;
    } else {
      r = (void*)lsrc_instruction(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
      q = (void*)lsrc_SEPR(r);
      if ((long)((ch != ""))) {
        ch = (void*)((long)(ch) + (long)(","));
      }
      ch = (void*)((long)(ch) + (long)(lsrc_NOD(r)));
      if ((long)((lsrc_T0(g, q) == ";"))) {
        q = (void*)((long)(q) + (long)(1));
      } else {
        ok = (void*)0;
      }
    }
  }
  if ((long)((lsrc_T0(g, q) == "]"))) {
    q = (void*)((long)(q) + (long)(1));
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(ch));
  return NULL;
}

void* lsrc_def_fn(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* fnoms, void* fext, void* fparams, void* fret, void* fcorps, void* fligne) {
  void* tp = NULL;
  void* rp = NULL;
  void* nom = NULL;
  void* c = NULL;
  void* params = NULL;
  void* rt = NULL;
  void* lf = NULL;
  void* corps = NULL;
  void* q = NULL;
  void* ret = NULL;
  void* pn = NULL;
  void* un = NULL;
  void* rn = NULL;
  void* ext = NULL;
  lf = (void*)lsrc_GL0(gl, p);
  q = (void*)((long)(p) + (long)(1));
  rn = (void*)lsrc_nomid(g, x, q);
  q = (void*)lsrc_SEPR(rn);
  nom = (void*)lsrc_NOD(rn);
  if ((long)((lsrc_T0(g, q) == "("))) {
    q = (void*)((long)(q) + (long)(1));
  }
  params = (void*)"";
  un = (void*)1;
  while ((long)((un == 1))) {
    if ((long)(((lsrc_T0(g, q) == ")") || (lsrc_T0(g, q) == "eof")))) {
      un = (void*)0;
    } else {
      rp = (void*)lsrc_nomid(g, x, q);
      q = (void*)lsrc_SEPR(rp);
      pn = (void*)lsrc_NOD(rp);
      if ((long)((lsrc_T0(g, q) == ":"))) {
        q = (void*)((long)(q) + (long)(1));
        rt = (void*)lsrc_typex(g, x, q);
        q = (void*)lsrc_SEPR(rt);
        tp = (void*)lsrc_NOD(rt);
      } else {
        tp = (void*)"?|vide";
      }
      if ((long)((params != ""))) {
        params = (void*)((long)(params) + (long)(";"));
      }
      params = (void*)((long)(((long)(((long)(params) + (long)(pn))) + (long)("|"))) + (long)(tp));
      if ((long)((lsrc_T0(g, q) == ","))) {
        q = (void*)((long)(q) + (long)(1));
      } else {
        un = (void*)0;
      }
    }
  }
  if ((long)((lsrc_T0(g, q) == ")"))) {
    q = (void*)((long)(q) + (long)(1));
  }
  ret = (void*)"?|vide";
  if ((long)((lsrc_T0(g, q) == "->"))) {
    rt = (void*)lsrc_typex(g, x, ((long)(q) + (long)(1)));
    ret = (void*)lsrc_NOD(rt);
    q = (void*)lsrc_SEPR(rt);
  }
  ext = (void*)"1";
  corps = (void*)"";
  if ((long)((lsrc_T0(g, q) == "{"))) {
    ext = (void*)"";
    c = (void*)lsrc_bloc(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
    corps = (void*)lsrc_NOD(c);
    q = (void*)lsrc_SEPR(c);
  }
liste_joindre((Liste*)fnoms, (long)nom);
  fnoms;
liste_joindre((Liste*)fext, (long)ext);
  fext;
liste_joindre((Liste*)fparams, (long)params);
  fparams;
liste_joindre((Liste*)fret, (long)ret);
  fret;
  corps = (void*)lsrc_rnat_flat(corps);
liste_joindre((Liste*)fcorps, (long)corps);
  fcorps;
liste_joindre((Liste*)fligne, (long)lf);
  fligne;
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(nom));
  return NULL;
}

void* lsrc_def_structure(void* g, void* x, void* gl, void* p, void* fnoms, void* fext, void* fparams, void* fret, void* fcorps, void* fligne) {
  return (void*)"";
  return NULL;
}

void* lsrc_entree(void* i, void* foi, void* fot, void* fof) {
  void* n = NULL;
  void* j = NULL;
  n = (void*)((Liste*)foi)->len;
  j = (void*)1;
  while ((long)((j < n))) {
    if ((long)((((Liste*)foi)->data[(long)j] == i))) {
      return (void*)((long)(((long)(((long)("1|") + (long)(((Liste*)fot)->data[(long)j]))) + (long)("|"))) + (long)(((Liste*)fof)->data[(long)j]));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)"0";
  return NULL;
}

void* lsrc_stocker(void* i, void* t, void* f, void* foi, void* fot, void* fof) {
  return NULL;
}

void* lsrc_vue_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* lsrc_vue_flag(void* v) {
  return (void*)"";
  return NULL;
}

void* lsrc_replier_expr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* foi, void* fot, void* fof, void* err) {
  return (void*)"";
  return NULL;
}

void* lsrc_replier_chaine(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* err) {
  void* j = NULL;
  void* c = NULL;
  void* wl = NULL;
  void* chb = NULL;
  void* w = NULL;
  void* n = NULL;
  void* cur = NULL;
  void* p = NULL;
  j = (void*)0;
  n = (void*)((Liste*)cs)->len;
  cur = (void*)"";
  while ((long)((j < n))) {
    if ((long)((((Liste*)err)->len > 1))) {
      j = (void*)n;
    } else {
      chb = (void*)((long)(j) + (long)(64));
      if ((long)((chb > n))) {
        chb = (void*)n;
      }
      w = (void*)NULL;
      wl = (void*)((Liste*)w)->len;
      p = (void*)0;
      while ((long)(((p < wl) && (((Liste*)err)->len == 1)))) {
        c = (void*)NULL;
        if ((long)((c == 44))) {
          if ((long)((cur != ""))) {
            lsrc_replier_instr(NULL, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
            cur = (void*)"";
          }
        } else {
          cur = (void*)((long)(cur) + (long)(((Liste*)w)->data[(long)p]));
        }
        p = (void*)((long)(p) + (long)(1));
      }
      j = (void*)chb;
    }
  }
  if ((long)(((((Liste*)err)->len == 1) && (cur != "")))) {
    lsrc_replier_instr(NULL, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
  }
  return NULL;
}

void* lsrc_replier_instr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* err) {
  return NULL;
}

void* lsrc_ELTT(void* v) {
  return (void*)"";
  return NULL;
}

void* lsrc_t_from_texte(void* t, void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_ce_raw(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return (void*)"";
  return NULL;
}

void* lsrc_check_bin(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return (void*)"";
  return NULL;
}

void* lsrc_std_sig(void* nom) {
  return (void*)"";
  return NULL;
}

void* lsrc_dyn_sig(void* nom) {
  if ((long)((nom == "charger"))) {
    return (void*)"entier|chaine";
  }
  if ((long)((nom == "fermer"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "appeler0"))) {
    return (void*)"flottant|entier,chaine";
  }
  if ((long)((nom == "appeler1"))) {
    return (void*)"flottant|entier,chaine,num";
  }
  if ((long)((nom == "appeler2"))) {
    return (void*)"flottant|entier,chaine,num,num";
  }
  return (void*)"";
  return NULL;
}

void* lsrc_vargs(void* i, void* codes, void* nom, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return NULL;
}

void* lsrc_check_appel(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return (void*)"";
  return NULL;
}

void* lsrc_premier_pipe(void* v) {
  return (void*)0;
  return NULL;
}

void* lsrc_check_instr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* vn, void* vt, void* gn, void* gt, void* ln, void* lt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* ass, void* ra, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return NULL;
}

void* lsrc_parcourir(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* vn, void* vt, void* gn, void* gt, void* ln, void* lt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* ass, void* ra, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* j = NULL;
  void* c = NULL;
  void* wl = NULL;
  void* chb = NULL;
  void* w = NULL;
  void* n = NULL;
  void* cur = NULL;
  void* p = NULL;
  j = (void*)0;
  n = (void*)((Liste*)cs)->len;
  cur = (void*)"";
  while ((long)((j < n))) {
    if ((long)((((Liste*)err)->len > 1))) {
      j = (void*)n;
    } else {
      chb = (void*)((long)(j) + (long)(64));
      if ((long)((chb > n))) {
        chb = (void*)n;
      }
      w = (void*)NULL;
      wl = (void*)((Liste*)w)->len;
      p = (void*)0;
      while ((long)(((p < wl) && (((Liste*)err)->len == 1)))) {
        c = (void*)NULL;
        if ((long)((c == 44))) {
          if ((long)((cur != ""))) {
            lsrc_check_instr(NULL, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, vn, vt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
            cur = (void*)"";
          }
        } else {
          cur = (void*)((long)(cur) + (long)(((Liste*)w)->data[(long)p]));
        }
        p = (void*)((long)(p) + (long)(1));
      }
      j = (void*)chb;
    }
  }
  if ((long)(((((Liste*)err)->len == 1) && (cur != "")))) {
    lsrc_check_instr(NULL, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, vn, vt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
  }
  return NULL;
}

void* lsrc_cmp_str(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* lsrc_check_expr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return (void*)"";
  return NULL;
}

void* lsrc_t_entree(void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_rden1(void* p, void* q) {
  return (void*)0;
  return NULL;
}

void* lsrc_contient(void* s, void* d) {
  return (void*)0;
  return NULL;
}

void* lsrc_val_d(void* v) {
  void* n = NULL;
  void* j = NULL;
  void* t = NULL;
  void* ok = NULL;
  t = (void*)lsrc_vue_texte(v);
  n = (void*)((Liste*)t)->len;
  j = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((j >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 47))) {
        ok = (void*)0;
      } else {
        j = (void*)((long)(j) + (long)(1));
      }
    }
  }
  if ((long)((j >= n))) {
    return (void*)NULL;
  }
  return (void*)((long)(0) / (long)(0));
  return NULL;
}

void* lsrc_flot_txt(void* v, void* zneg) {
  return (void*)"";
  return NULL;
}

void* lsrc_texte_neg(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rir_of(void* b) {
  if ((long)((b == "entier"))) {
    return (void*)"z";
  }
  if ((long)((b == "rationnel"))) {
    return (void*)"q";
  }
  if ((long)((b == "flottant"))) {
    return (void*)"f";
  }
  if ((long)((b == "booleen"))) {
    return (void*)"b";
  }
  if ((long)((b == "chaine"))) {
    return (void*)"s";
  }
  if ((long)((b == "liste"))) {
    return (void*)"l";
  }
  if ((long)((b == "table"))) {
    return (void*)"tbl";
  }
  return (void*)"u";
  return NULL;
}

void* lsrc_tick_t(void* tc) {
  return (void*)"";
  return NULL;
}

void* lsrc_tick_b(void* bc) {
  return (void*)"";
  return NULL;
}

void* lsrc_own(void* i, void* k, void* tx, void* tf, void* foi, void* fot, void* fof, void* tni, void* tnt) {
  return (void*)"";
  return NULL;
}

void* lsrc_e_bloc(void* fb, void* cc, void* nom) {
  return NULL;
}

void* lsrc_e_ligne(void* fl, void* flb, void* fp, void* cc, void* dest, void* op, void* argstr, void* msg, void* na) {
  return NULL;
}

void* lsrc_em_ast_expr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* foi, void* fot, void* fof, void* fnoms, void* fparams, void* tni, void* tnt) {
  return (void*)"";
  return NULL;
}

void* lsrc_ast_echapper(void* s) {
  return (void*)"";
  return NULL;
}

void* lsrc_slot_index(void* slnom, void* sln) {
  return (void*)0;
  return NULL;
}

void* lsrc_slot_de(void* slnom, void* sln) {
  return (void*)0;
  return NULL;
}

void* lsrc_marquer_global(void* k, void* sg) {
  return NULL;
}

void* lsrc_em_abstrait(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* foi, void* fot, void* fof, void* sn, void* connus, void* fnoms, void* fparams, void* tni, void* tnt) {
  return (void*)"";
  return NULL;
}

void* lsrc_contient_ops(void* s, void* sub) {
  void* n = NULL;
  void* m = NULL;
  void* i = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)sub)->len;
  i = (void*)0;
  while ((long)((((long)(i) + (long)(m)) <= n))) {
    if ((long)((0 == sub))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* lsrc_flot_neg_texte(void* t) {
  if ((long)((((Liste*)t)->len == 0))) {
    return (void*)t;
  }
  if ((long)((0 == "-"))) {
    return (void*)NULL;
  }
  if ((long)((0 == "+"))) {
    return (void*)((long)("-") + (long)(0));
  }
  return (void*)((long)("-") + (long)(t));
  return NULL;
}

void* lsrc_flot_texte_exact(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_vers_flottant(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_em_expr(void* i, void* ta, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tc, void* bc, void* fb, void* fl, void* flb, void* fp, void* cc) {
  return (void*)"";
  return NULL;
}

void* lsrc_em_instr(void* ix, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tri, void* trt, void* tc, void* bc, void* fb, void* fl, void* flb, void* fp, void* cc) {
  return NULL;
}

void* lsrc_em_corps(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tri, void* trt, void* tc, void* bc, void* fb, void* fl, void* flb, void* fp, void* cc) {
  return NULL;
}

void* lsrc_rir_op(void* opch, void* ipc, void* ops) {
  void* z = NULL;
  void* s = NULL;
  void* pad = NULL;
  s = (void*)NULL;
  pad = (void*)"";
  z = (void*)((Liste*)s)->len;
  while ((long)((z < 4))) {
    pad = (void*)((long)(pad) + (long)("0"));
    z = (void*)((long)(z) + (long)(1));
  }
liste_joindre((Liste*)ops, (long)((long)(((long)(((long)(((long)("    ") + (long)(pad))) + (long)(s))) + (long)(" "))) + (long)(opch)));
  ops;
  return NULL;
}

void* lsrc_rir_instr(void* ix, void* ipc, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* sn, void* glst, void* connus, void* ops, void* estprincipal, void* dans_pour, void* fnoms, void* fparams, void* tni, void* tnt) {
  return (void*)0;
  return NULL;
}

void* lsrc_rir_corps(void* cs, void* ipc, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* sn, void* glst, void* connus, void* ops, void* estprincipal, void* dans_pour, void* fnoms, void* fparams, void* tni, void* tnt) {
  return (void*)0;
  return NULL;
}

void* lsrc_rir_patcher(void* ops) {
Liste* tmp3 = liste_new(1);
tmp3->data[0] = (long)"";
  return (void*)tmp3;
  return NULL;
}

void* lsrc_rir_patch_op(void* ch, void* pos, void* labels, void* cibles, void* tab) {
  return (void*)"";
  return NULL;
}

void* lsrc_cibles_distance(void* c, void* p) {
  return (void*)0;
  return NULL;
}

void* lsrc_position_sous(void* s, void* sub) {
  return (void*)0;
  return NULL;
}

void* lsrc_remplacer_tout(void* s, void* de, void* vers) {
  return (void*)"";
  return NULL;
}

void* lsrc_em_fonction_rir(void* nom, void* ps, void* ra, void* corps, void* estprincipal, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* connus, void* outl, void* fnoms, void* fparams, void* tni, void* tnt) {
  return NULL;
}

void* lsrc_em_fonction(void* nom, void* ps, void* ra, void* corps, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tri, void* trt, void* tc, void* bc, void* outl) {
  return NULL;
}

void* lsrc_bch(void* blocs, void* i) {
  return (void*)"";
  return NULL;
}

void* lsrc_lire_programme_reg(void* chemin, void* noms, void* sources) {
  return (void*)"";
  return NULL;
}

void* lsrc_lire_programme(void* chemin) {
  void* n = NULL;
  void* s = NULL;
Liste* tmp4 = liste_new(1);
tmp4->data[0] = (long)"";
  n = (void*)tmp4;
Liste* tmp5 = liste_new(1);
tmp5->data[0] = (long)"";
  s = (void*)tmp5;
  return (void*)lsrc_lire_programme_reg(chemin, n, s);
  return NULL;
}

void* lsrc_lire_programme_deja_lu(void* chemin, void* src) {
  return (void*)"";
  return NULL;
}

void* io_wr_trouver(void* p) {
  void* io_wr_cache = NULL;
  void* k = NULL;
  k = (void*)((long)(((Liste*)io_wr_cache)->len) - (long)(2));
  while ((long)((k >= 1))) {
    if ((long)((((Liste*)io_wr_cache)->data[(long)k] == p))) {
      return (void*)k;
    }
    k = (void*)((long)(k) - (long)(2));
  }
  return (void*)0;
  return NULL;
}

void* io_wr_ecrire(void* p, void* d) {
  return (void*)0;
  return NULL;
}

void* vtag(void* v) {
  return (void*)NULL;
  return NULL;
}

void* vpay(void* v) {
  return (void*)"";
  return NULL;
}

void* vi(void* n) {
  return (void*)"";
  return NULL;
}

void* vs(void* s) {
  return (void*)"";
  return NULL;
}

void* vb(void* b) {
  return (void*)"";
  return NULL;
}

void* vv(void) {
  return (void*)"v:";
  return NULL;
}

void* digit_at(void* s, void* i) {
  return (void*)0;
  return NULL;
}

void* digits_only(void* s) {
  return (void*)0;
  return NULL;
}

void* lit_nombre(void* t) {
  void* c = NULL;
  void* s = NULL;
  void* ok = NULL;
  void* chiffre = NULL;
  void* i = NULL;
  s = (void*)t;
  if ((long)(((((Liste*)s)->len > 0) && ((0 == "-") || (0 == "+"))))) {
    s = (void*)NULL;
  }
  if ((long)(digits_only(s))) {
    return (void*)1;
  }
  i = (void*)0;
  ok = (void*)1;
  chiffre = (void*)0;
  while ((long)((i < ((Liste*)s)->len))) {
    c = (void*)NULL;
    if ((long)((!(((((((c >= "0") && (c <= "9")) || (c == ".")) || (c == "/")) || (c == "e")) || (c == "E")))))) {
      ok = (void*)0;
    }
    if ((long)(((c >= "0") && (c <= "9")))) {
      chiffre = (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((((ok == 1) && (chiffre == 1)) && (((Liste*)s)->len > 0)))) {
    return (void*)2;
  }
  return (void*)0;
  return NULL;
}

void* lset(void* l, void* i, void* v) {
Liste* tmp6 = liste_new(1);
tmp6->data[0] = (long)"";
  return (void*)tmp6;
  return NULL;
}

void* iset(void* l, void* i, void* v) {
Liste* tmp7 = liste_new(1);
tmp7->data[0] = (long)0;
  return (void*)tmp7;
  return NULL;
}

void* bnorm(void* a) {
  return (void*)"";
  return NULL;
}

void* babs(void* a) {
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    return (void*)NULL;
  }
  return (void*)a;
  return NULL;
}

void* bneg(void* a) {
  return (void*)"";
  return NULL;
}

void* rose_bcmp(void* a, void* b) {
  void* xb = NULL;
  void* va = NULL;
  void* ia = NULL;
  void* t = NULL;
  void* qla = NULL;
  void* sa = NULL;
  void* rose_var_vb = NULL;
  void* c = NULL;
  void* qlb = NULL;
  void* d = NULL;
  void* n = NULL;
  void* ib = NULL;
  void* qy = NULL;
  void* xa = NULL;
  void* lb = NULL;
  void* qx = NULL;
  void* la = NULL;
  void* k = NULL;
  void* fin = NULL;
  void* sb = NULL;
  qla = (void*)((Liste*)a)->len;
  qlb = (void*)((Liste*)b)->len;
  if ((long)(((((qla >= 1) && (qla <= 18)) && (qlb >= 1)) && (qlb <= 18)))) {
    qx = (void*)NULL;
    qy = (void*)NULL;
    if ((long)((qx < qy))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((qx > qy))) {
      return (void*)1;
    }
    return (void*)0;
  }
  la = (void*)((Liste*)a)->len;
  lb = (void*)((Liste*)b)->len;
  ia = (void*)0;
  ib = (void*)0;
  sa = (void*)0;
  sb = (void*)0;
  if ((long)(((la > 0) && (0 == "-")))) {
    sa = (void*)1;
    ia = (void*)1;
    la = (void*)((long)(la) - (long)(1));
  }
  if ((long)(((lb > 0) && (0 == "-")))) {
    sb = (void*)1;
    ib = (void*)1;
    lb = (void*)((long)(lb) - (long)(1));
  }
  if ((long)((sa != sb))) {
    if ((long)((sa == 1))) {
      return (void*)((long)(0) - (long)(1));
    }
    return (void*)1;
  }
  c = (void*)0;
  if ((long)((la > lb))) {
    c = (void*)1;
  }
  if ((long)((la < lb))) {
    c = (void*)((long)(0) - (long)(1));
  }
  if ((long)((c == 0))) {
    k = (void*)0;
    while ((long)(((k < la) && (c == 0)))) {
      fin = (void*)((long)(k) + (long)(64));
      if ((long)((fin > la))) {
        fin = (void*)la;
      }
      xa = (void*)NULL;
      xb = (void*)NULL;
      n = (void*)((long)(fin) - (long)(k));
      d = (void*)0;
      while ((long)(((d < n) && (c == 0)))) {
        t = (void*)8;
        if ((long)((((long)(n) - (long)(d)) < 8))) {
          t = (void*)((long)(n) - (long)(d));
        }
        va = (void*)NULL;
        // Assignation ignorée (conflit avec fonction): vb
        if ((long)((va > vb))) {
          c = (void*)1;
        }
        if ((long)((va < vb))) {
          c = (void*)((long)(0) - (long)(1));
        }
        d = (void*)((long)(d) + (long)(t));
      }
      k = (void*)fin;
    }
  }
  if ((long)((sa == 1))) {
    c = (void*)((long)(0) - (long)(c));
  }
  return (void*)c;
  return NULL;
}

void* brib_huit(void* x) {
  void* s = NULL;
  s = (void*)NULL;
  return (void*)((long)(0) + (long)(s));
  return NULL;
}

void* badd_pos(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bsub_pos(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* badd(void* a, void* b) {
  void* bb = NULL;
  void* na = NULL;
  void* la = NULL;
  void* nb = NULL;
  void* c = NULL;
  void* aa = NULL;
  void* lb = NULL;
  void* r = NULL;
  la = (void*)((Liste*)a)->len;
  if ((long)(((la >= 1) && (la <= 18)))) {
    lb = (void*)((Liste*)b)->len;
    if ((long)(((lb >= 1) && (lb <= 18)))) {
      return (void*)NULL;
    }
  }
  na = (void*)0;
  nb = (void*)0;
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    na = (void*)1;
  }
  if ((long)(((((Liste*)b)->len > 0) && (0 == "-")))) {
    nb = (void*)1;
  }
  aa = (void*)babs(a);
  bb = (void*)babs(b);
  if ((long)((na == nb))) {
    r = (void*)badd_pos(aa, bb);
    if ((long)(na)) {
      r = (void*)((long)("-") + (long)(r));
    }
    return (void*)bnorm(r);
  }
  c = (void*)NULL;
  if ((long)((c >= 0))) {
    r = (void*)bsub_pos(aa, bb);
    if ((long)(na)) {
      r = (void*)((long)("-") + (long)(r));
    }
    return (void*)bnorm(r);
  }
  r = (void*)bsub_pos(bb, aa);
  if ((long)(nb)) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)bnorm(r);
  return NULL;
}

void* bsub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bmul_small(void* a, void* k) {
  void* r = NULL;
  void* p = NULL;
  void* neg = NULL;
  void* aa = NULL;
  void* carry = NULL;
  void* i = NULL;
  if ((long)(((k == 0) || (a == "0")))) {
    return (void*)"0";
  }
  neg = (void*)0;
  aa = (void*)a;
  if ((long)((0 == "-"))) {
    neg = (void*)1;
    aa = (void*)NULL;
  }
  i = (void*)((long)(((Liste*)aa)->len) - (long)(1));
  carry = (void*)0;
  r = (void*)"";
  while ((long)(((i >= 0) || (carry > 0)))) {
    p = (void*)((long)(((long)(digit_at(aa, i)) * (long)(k))) + (long)(carry));
    r = (void*)((long)(0) + (long)(r));
    carry = (void*)p;
    10;
    i = (void*)((long)(i) - (long)(1));
  }
  if ((long)(neg)) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)bnorm(r);
  return NULL;
}

void* bmul_small_fen(void* a, void* k) {
  return (void*)"";
  return NULL;
}

void* bmul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bdivmod(void* a, void* b) {
Liste* tmp8 = liste_new(1);
tmp8->data[0] = (long)"";
  return (void*)tmp8;
  return NULL;
}

void* bdiv(void* a, void* b) {
  void* r = NULL;
  r = (void*)bdivmod(a, b);
  return (void*)((Liste*)r)->data[(long)1];
  return NULL;
}

void* bmod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bgcd(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bdouble_dec(void* s) {
  return (void*)"";
  return NULL;
}

void* bpow(void* a, void* n) {
  void* r10 = NULL;
  void* k10 = NULL;
  void* r = NULL;
  void* b = NULL;
  void* ab = NULL;
  void* negb = NULL;
  void* e = NULL;
  void* r2 = NULL;
  if ((long)((n < 0))) {
    return (void*)"0";
  }
  negb = (void*)0;
  ab = (void*)a;
  if ((long)(((((Liste*)ab)->len > 0) && (0 == "-")))) {
    negb = (void*)1;
    ab = (void*)NULL;
  }
  if ((long)((ab == "2"))) {
    r2 = (void*)bi_texte(bi_pow(bi_depuis_chaine("2"), n));
    if ((long)((negb && (((long)(n) % (long)(2)) == 1)))) {
      r2 = (void*)((long)("-") + (long)(r2));
    }
    return (void*)r2;
  }
  if ((long)((ab == "10"))) {
    r10 = (void*)"1";
    k10 = (void*)0;
    while ((long)((k10 < n))) {
      r10 = (void*)((long)(r10) + (long)("0"));
      k10 = (void*)((long)(k10) + (long)(1));
    }
    if ((long)((negb && (((long)(n) % (long)(2)) == 1)))) {
      r10 = (void*)((long)("-") + (long)(r10));
    }
    return (void*)r10;
  }
  r = (void*)"1";
  b = (void*)a;
  e = (void*)n;
  while ((long)((e > 0))) {
    if ((long)((((long)(e) % (long)(2)) == 1))) {
      r = (void*)bmul(r, b);
    }
    b = (void*)bmul(b, b);
    e = (void*)e;
    2;
  }
  return (void*)r;
  return NULL;
}

void* rat_make(void* n, void* d) {
  return (void*)"";
  return NULL;
}

void* rat_pay(void* v) {
  return (void*)"";
  return NULL;
}

void* rat_split(void* v) {
Liste* tmp9 = liste_new(1);
tmp9->data[0] = (long)"";
  return (void*)tmp9;
  return NULL;
}

void* rat_num(void* v) {
  void* r = NULL;
  r = (void*)rat_split(v);
  return (void*)((Liste*)r)->data[(long)1];
  return NULL;
}

void* rat_den(void* v) {
  return (void*)"";
  return NULL;
}

void* rat_add(void* x, void* y) {
  return (void*)"";
  return NULL;
}

void* rat_sub(void* x, void* y) {
  return (void*)"";
  return NULL;
}

void* rat_mul(void* x, void* y) {
  return (void*)"";
  return NULL;
}

void* rat_div(void* x, void* y) {
  return (void*)"";
  return NULL;
}

void* rat_cmp(void* x, void* y) {
  return (void*)0;
  return NULL;
}

void* rat_dec(void* v) {
  return (void*)"";
  return NULL;
}

void* num_at(void* s, void* q) {
  return (void*)0;
  return NULL;
}

void* tv_join(void* mor) {
  return (void*)"";
  return NULL;
}

void* item_enc(void* v) {
  return (void*)((long)(((long)(((long)(0) + (long)(":"))) + (long)(v))) + (long)("|"));
  return NULL;
}

void* lst_new_id(void) {
  return (void*)"";
  return NULL;
}

void* lst_empty(void) {
  return (void*)"";
  return NULL;
}

void* body_off(void* p) {
  return (void*)0;
  return NULL;
}

void* lst_items(void* v) {
  return (void*)0;
  return NULL;
}

void* lst_len(void* l) {
  return (void*)0;
  return NULL;
}

void* lst_body(void* l) {
  return (void*)"";
  return NULL;
}

void* lst_append(void* l, void* v) {
  void* p = NULL;
  void* i = NULL;
  p = (void*)vpay(l);
  i = (void*)0;
  while ((long)((((i < ((Liste*)p)->len) && (0 >= 48)) && (0 <= 57)))) {
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(((long)(((long)("l:") + (long)(0))) + (long)(0))) + (long)(item_enc(v)));
  return NULL;
}

void* lst_get(void* l, void* ix) {
  return (void*)"";
  return NULL;
}

void* tab_empty(void) {
  return (void*)"";
  return NULL;
}

void* tab_len(void* t) {
  return (void*)0;
  return NULL;
}

void* tab_body(void* t) {
  return (void*)"";
  return NULL;
}

void* tab_get(void* t, void* k) {
  return (void*)"";
  return NULL;
}

void* tab_has(void* t, void* k) {
  void* lk2 = NULL;
  void* lv = NULL;
  void* stop = NULL;
  void* r = NULL;
  void* e2 = NULL;
  void* d = NULL;
  void* f = NULL;
  void* n = NULL;
  void* q = NULL;
  void* lk = NULL;
  void* x = NULL;
  void* p = NULL;
  void* lkk = NULL;
  void* m = NULL;
  void* N = NULL;
  void* fin = NULL;
  void* avance = NULL;
  void* e = NULL;
  N = (void*)((Liste*)t)->len;
  n = (void*)num_at(t, 2);
  if ((long)((n < 0))) {
    return (void*)0;
  }
  p = (void*)lst_items(t);
  lk = (void*)((Liste*)k)->len;
  while ((long)((p < N))) {
    fin = (void*)((long)(p) + (long)(64));
    if ((long)((fin > N))) {
      fin = (void*)N;
    }
    x = (void*)NULL;
    m = (void*)((Liste*)x)->len;
    d = (void*)0;
    avance = (void*)0;
    stop = (void*)0;
    while ((long)(((d < m) && (stop == 0)))) {
      e = (void*)d;
      while ((long)((((e < m) && (0 >= 48)) && (0 <= 57)))) {
        e = (void*)((long)(e) + (long)(1));
      }
      if ((long)(((e >= m) || (e == d)))) {
        stop = (void*)1;
      } else {
        lkk = (void*)NULL;
        q = (void*)((long)(e) + (long)(1));
        if ((long)(((lkk == lk) && (0 == k)))) {
          return (void*)1;
        }
        r = (void*)((long)(((long)(q) + (long)(lkk))) + (long)(1));
        if ((long)((r > m))) {
          stop = (void*)1;
        } else {
          e2 = (void*)r;
          while ((long)((((e2 < m) && (0 >= 48)) && (0 <= 57)))) {
            e2 = (void*)((long)(e2) + (long)(1));
          }
          if ((long)(((e2 >= m) || (e2 == r)))) {
            stop = (void*)1;
          } else {
            lv = (void*)NULL;
            f = (void*)((long)(((long)(((long)(e2) + (long)(1))) + (long)(lv))) + (long)(1));
            if ((long)((f > m))) {
              stop = (void*)1;
            } else {
              d = (void*)f;
              avance = (void*)d;
            }
          }
        }
      }
    }
    if ((long)((avance == 0))) {
      lk2 = (void*)num_at(t, p);
      if ((long)((lk2 < 0))) {
        return (void*)0;
      }
      q = (void*)((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1));
      r = (void*)((long)(((long)(q) + (long)(lk2))) + (long)(1));
      if ((long)(((lk2 == lk) && (0 == k)))) {
        return (void*)1;
      }
      lv = (void*)num_at(t, r);
      if ((long)((lv < 0))) {
        return (void*)0;
      }
      p = (void*)((long)(((long)(((long)(((long)(r) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lv))) + (long)(1));
    } else {
      p = (void*)((long)(p) + (long)(avance));
    }
  }
  return (void*)0;
  return NULL;
}

void* tab_cle_at(void* t, void* ix) {
  return (void*)"";
  return NULL;
}

void* tab_val_at(void* t, void* ix) {
  return (void*)"";
  return NULL;
}

void* tab_set(void* t, void* k, void* v) {
  return (void*)"";
  return NULL;
}

void* tab_del(void* t, void* k) {
  return (void*)"";
  return NULL;
}

void* val_type(void* v) {
  void* t = NULL;
  t = (void*)vtag(v);
  if ((long)((t == "i"))) {
    return (void*)"entier";
  }
  if ((long)((t == "r"))) {
    return (void*)"rationnel";
  }
  if ((long)((t == "f"))) {
    return (void*)"flottant";
  }
  if ((long)((t == "s"))) {
    return (void*)"chaine";
  }
  if ((long)((t == "b"))) {
    return (void*)"booleen";
  }
  if ((long)((t == "l"))) {
    return (void*)"liste";
  }
  if ((long)((t == "t"))) {
    return (void*)"table";
  }
  if ((long)((t == "c"))) {
    return (void*)"complexe";
  }
  if ((long)((t == "q"))) {
    return (void*)"irrationnel";
  }
  return (void*)"vide";
  return NULL;
}

void* val_truth(void* v) {
  return (void*)0;
  return NULL;
}

void* val_str(void* v) {
  void* dg = NULL;
  void* guard = NULL;
  void* rem = NULL;
  void* t = NULL;
  void* r = NULL;
  void* num0 = NULL;
  void* ixs = NULL;
  void* sig = NULL;
  void* frac = NULL;
  void* sg = NULL;
  void* pt = NULL;
  void* zeros = NULL;
  void* n = NULL;
  void* ip = NULL;
  void* ea = NULL;
  void* den = NULL;
  void* mant = NULL;
  void* num = NULL;
  void* expo = NULL;
  void* p = NULL;
  void* lz = NULL;
  void* fin = NULL;
  void* digits = NULL;
  void* payi = NULL;
  void* i = NULL;
  t = (void*)vtag(v);
  if ((long)((t == "i"))) {
    payi = (void*)vpay(v);
    ixs = (void*)0;
    while ((long)(((ixs < ((Liste*)payi)->len) && (0 != "/")))) {
      ixs = (void*)((long)(ixs) + (long)(1));
    }
    if ((long)((ixs < ((Liste*)payi)->len))) {
      return (void*)rat_dec(rat_make(NULL, NULL));
    }
    return (void*)payi;
  }
  if ((long)((t == "s"))) {
    return (void*)vpay(v);
  }
  if ((long)((t == "g"))) {
    return (void*)vpay(v);
  }
  if ((long)((t == "b"))) {
    if ((long)((vpay(v) == "1"))) {
      return (void*)"vrai";
    }
    return (void*)"faux";
  }
  if ((long)((t == "f"))) {
    num0 = (void*)rat_num(v);
    den = (void*)rat_den(v);
    sg = (void*)"";
    num = (void*)num0;
    if ((long)(((((Liste*)num)->len > 0) && (0 == "-")))) {
      sg = (void*)"-";
      num = (void*)NULL;
    }
    ip = (void*)bdiv(num, den);
    rem = (void*)bmod(num, den);
    if ((long)(((rem == "0") && (0 < 0)))) {
      return (void*)((long)(sg) + (long)(ip));
    }
    frac = (void*)"";
    r = (void*)rem;
    guard = (void*)0;
    zeros = (void*)"0000000000000000000000000000000000000000000000000000000000000000";
    while ((long)(((r != "0") && (guard < 60)))) {
      r = (void*)bmul_small(r, 10);
      dg = (void*)bdiv(r, den);
      r = (void*)bmod(r, den);
      frac = (void*)((long)(frac) + (long)(dg));
      guard = (void*)((long)(guard) + (long)(1));
    }
    if ((long)((r != "0"))) {
      return (void*)rat_dec(v);
    }
    digits = (void*)((long)(ip) + (long)(frac));
    lz = (void*)0;
    while ((long)((((long)((lz < ((Liste*)digits)->len)) - (long)(1)) && (0 == "0")))) {
      lz = (void*)((long)(lz) + (long)(1));
    }
    expo = (void*)((long)(((long)(((Liste*)ip)->len) - (long)(lz))) - (long)(1));
    fin = (void*)((Liste*)digits)->len;
    while ((long)((((long)((fin > lz)) + (long)(1)) && (0 == "0")))) {
      fin = (void*)((long)(fin) - (long)(1));
    }
    sig = (void*)NULL;
    p = (void*)((Liste*)sig)->len;
    if ((long)(((expo < ((long)(0) - (long)(4))) || (expo >= p)))) {
      mant = (void*)NULL;
      if ((long)((p > 1))) {
        mant = (void*)((long)(((long)(mant) + (long)("."))) + (long)(0));
      }
      ea = (void*)babs(NULL);
      if ((long)((expo < 0))) {
        return (void*)((long)(((long)(((long)(sg) + (long)(mant))) + (long)("e-"))) + (long)(ea));
      }
      return (void*)((long)(((long)(((long)(sg) + (long)(mant))) + (long)("e+"))) + (long)(ea));
    }
    pt = (void*)((long)(((Liste*)ip)->len) - (long)(lz));
    if ((long)((pt <= 0))) {
      return (void*)((long)(((long)(((long)(sg) + (long)("0."))) + (long)(0))) + (long)(sig));
    }
    if ((long)((pt >= p))) {
      return (void*)((long)(((long)(sg) + (long)(sig))) + (long)(0));
    }
    return (void*)((long)(((long)(((long)(sg) + (long)(0))) + (long)("."))) + (long)(0));
  }
  if ((long)((t == "r"))) {
    return (void*)rat_dec(v);
  }
  if ((long)((t == "l"))) {
    r = (void*)"[";
    n = (void*)lst_len(v);
    i = (void*)0;
    while ((long)((i < n))) {
      if ((long)((i > 0))) {
        r = (void*)((long)(r) + (long)(", "));
      }
      r = (void*)((long)(r) + (long)(val_str(lst_get(v, i))));
      i = (void*)((long)(i) + (long)(1));
    }
    return (void*)((long)(r) + (long)("]"));
  }
  if ((long)((t == "t"))) {
    return (void*)"table";
  }
  if ((long)((t == "c"))) {
    return (void*)cx_texte(v);
  }
  if ((long)((t == "q"))) {
    return (void*)((long)("√") + (long)(irr_rad(v)));
  }
  return (void*)"";
  return NULL;
}

void* val_cmp(void* a, void* b) {
  void* nu2 = NULL;
  void* ta = NULL;
  void* num = NULL;
  void* na = NULL;
  void* x = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* c = NULL;
  void* rb = NULL;
  void* ix = NULL;
  void* k = NULL;
  void* ra = NULL;
  void* tb0 = NULL;
  void* tb = NULL;
  ta = (void*)vtag(a);
  tb0 = (void*)vtag(b);
  if ((long)(((ta == "i") && (tb0 == "i")))) {
    return (void*)NULL;
  }
  if ((long)(((ta == "q") && (tb0 == "q")))) {
    return (void*)NULL;
  }
  if ((long)(((ta == "q") && (tb0 == "i")))) {
    k = (void*)vpay(b);
    if ((long)((0 == "-"))) {
      return (void*)1;
    }
    return (void*)NULL;
  }
  if ((long)(((ta == "i") && (tb0 == "q")))) {
    return (void*)((long)(0) - (long)(val_cmp(b, a)));
  }
  tb = (void*)vtag(b);
  if ((long)(((ta == "s") && (tb == "s")))) {
    if ((long)((vpay(a) < vpay(b)))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((vpay(a) > vpay(b)))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)(((ta == "b") && (tb == "b")))) {
    x = (void*)0;
    if ((long)((vpay(a) == "1"))) {
      x = (void*)1;
    }
    y = (void*)0;
    if ((long)((vpay(b) == "1"))) {
      y = (void*)1;
    }
    return (void*)((long)(x) - (long)(y));
  }
  num = (void*)0;
  if ((long)((((ta == "i") || (ta == "r")) || (ta == "f")))) {
    num = (void*)1;
  }
  nu2 = (void*)0;
  if ((long)((((tb == "i") || (tb == "r")) || (tb == "f")))) {
    nu2 = (void*)1;
  }
  if ((long)((num && nu2))) {
    ra = (void*)a;
    rb = (void*)b;
    if ((long)((ta == "i"))) {
      ra = (void*)rat_make(vpay(a), "1");
    }
    if ((long)((tb == "i"))) {
      rb = (void*)rat_make(vpay(b), "1");
    }
    return (void*)rat_cmp(ra, rb);
  }
  if ((long)(((ta == "l") && (tb == "l")))) {
    na = (void*)lst_len(a);
    nb = (void*)lst_len(b);
    if ((long)((na < nb))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((na > nb))) {
      return (void*)1;
    }
    ix = (void*)0;
    while ((long)((ix < na))) {
      c = (void*)val_cmp(lst_get(a, ix), lst_get(b, ix));
      if ((long)((c != 0))) {
        return (void*)c;
      }
      ix = (void*)((long)(ix) + (long)(1));
    }
    return (void*)0;
  }
  if ((long)(((ta == "t") && (tb == "t")))) {
    na = (void*)tab_len(a);
    nb = (void*)tab_len(b);
    if ((long)((na < nb))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((na > nb))) {
      return (void*)1;
    }
    ix = (void*)0;
    while ((long)((ix < na))) {
      k = (void*)tab_cle_at(a, ix);
      if ((long)((!(tab_has(b, k))))) {
        return (void*)1;
      }
      c = (void*)val_cmp(tab_get(a, k), tab_get(b, k));
      if ((long)((c != 0))) {
        return (void*)c;
      }
      ix = (void*)((long)(ix) + (long)(1));
    }
    return (void*)0;
  }
  if ((long)((ta != tb))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* val_eq(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* val_garde_f(void* res, void* ta, void* tb) {
  if ((long)(((ta == "f") || (tb == "f")))) {
    if ((long)((vtag(res) == "r"))) {
      return (void*)((long)(((long)(((long)("f:") + (long)(rat_num(res)))) + (long)("/"))) + (long)(rat_den(res)));
    }
    if ((long)((vtag(res) == "i"))) {
      return (void*)((long)(((long)("f:") + (long)(vpay(res)))) + (long)("/1"));
    }
  }
  return (void*)res;
  return NULL;
}

void* val_rang(void* v) {
  return (void*)0;
  return NULL;
}

void* val_promouvoir(void* v, void* rang) {
  void* t = NULL;
  t = (void*)vtag(v);
  if ((long)(((rang >= 3) && (t != "f")))) {
    if ((long)(((t == "i") || (t == "g")))) {
      return (void*)((long)(((long)("f:") + (long)(vpay(v)))) + (long)("/1"));
    }
    if ((long)((t == "r"))) {
      return (void*)((long)(((long)(((long)("f:") + (long)(rat_num(v)))) + (long)("/"))) + (long)(rat_den(v)));
    }
  }
  if ((long)(((rang == 2) && (t != "r")))) {
    if ((long)(((t == "i") || (t == "g")))) {
      return (void*)((long)(((long)("r:") + (long)(vpay(v)))) + (long)("/1"));
    }
  }
  return (void*)v;
  return NULL;
}

void* val_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_sub(void* a, void* b) {
  void* ra = NULL;
  void* rb = NULL;
  if ((long)(((vtag(a) == "c") || (vtag(b) == "c")))) {
    return (void*)cx_sub(a, b);
  }
  if ((long)(((vtag(a) == "q") && (vtag(b) == "q")))) {
    return (void*)irr_sub(a, b);
  }
  if ((long)(((vtag(a) == "q") || (vtag(b) == "q")))) {
    return (void*)"i:0";
  }
  if ((long)(((vtag(a) == "i") && (vtag(b) == "i")))) {
    return (void*)vi(bsub(vpay(a), vpay(b)));
  }
  ra = (void*)a;
  rb = (void*)b;
  if ((long)((vtag(a) == "i"))) {
    ra = (void*)rat_make(vpay(a), "1");
  }
  if ((long)((vtag(b) == "i"))) {
    rb = (void*)rat_make(vpay(b), "1");
  }
  return (void*)val_garde_f(rat_sub(ra, rb), vtag(a), vtag(b));
  return NULL;
}

void* val_mul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_div(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_div_ent(void* a, void* b) {
  void* y = NULL;
  if ((long)(((vtag(a) == "i") && (vtag(b) == "i")))) {
    y = (void*)vpay(b);
    if ((long)((y == "0"))) {
      return (void*)vi("0");
    }
    return (void*)vi(bdiv(vpay(a), y));
  }
  return (void*)val_div(a, b);
  return NULL;
}

void* val_mod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* racine_q_exacte(void* x, void* q) {
  void* pw = NULL;
  void* lo = NULL;
  void* k = NULL;
  void* res = NULL;
  void* mid = NULL;
  void* hi = NULL;
  if ((long)((((x < 0) || (q < 1)) || (x > 1000000000000)))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)((x < 2))) {
    return (void*)x;
  }
  lo = (void*)0;
  hi = (void*)x;
  if ((long)((hi > 1000000))) {
    hi = (void*)1000000;
  }
  res = (void*)((long)(0) - (long)(1));
  while ((long)((lo <= hi))) {
    mid = (void*)((long)(((long)(lo) + (long)(hi))) / (long)(2));
    pw = (void*)1;
    k = (void*)0;
    while ((long)(((k < q) && (pw <= x)))) {
      pw = (void*)((long)(pw) * (long)(mid));
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)(((pw == x) && (k == q)))) {
      res = (void*)mid;
      lo = (void*)((long)(hi) + (long)(1));
    } else {
      if ((long)((pw < x))) {
        lo = (void*)((long)(mid) + (long)(1));
      } else {
        hi = (void*)((long)(mid) - (long)(1));
      }
    }
  }
  return (void*)res;
  return NULL;
}

void* val_pow(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_neg(void* a) {
  return (void*)"";
  return NULL;
}

void* val_abs(void* a) {
  if ((long)((vtag(a) == "i"))) {
    return (void*)vi(babs(vpay(a)));
  }
  if ((long)((vtag(a) == "r"))) {
    return (void*)((long)(((long)(((long)("f:") + (long)(babs(rat_num(a))))) + (long)("/"))) + (long)(rat_den(a)));
  }
  if ((long)((vtag(a) == "f"))) {
    return (void*)((long)(((long)(((long)("f:") + (long)(babs(rat_num(a))))) + (long)("/"))) + (long)(rat_den(a)));
  }
  return (void*)a;
  return NULL;
}

void* cx_sep(void* s) {
  void* i = NULL;
  i = (void*)0;
  while ((long)(((i < ((Liste*)s)->len) && (0 != "|")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)i;
  return NULL;
}

void* cx_re(void* v) {
  void* p = NULL;
  p = (void*)vpay(v);
  return (void*)NULL;
  return NULL;
}

void* cx_im(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_zero(void* v) {
  return (void*)0;
  return NULL;
}

void* vc(void* re, void* im) {
  return (void*)"";
  return NULL;
}

void* cx_parts(void* v) {
Liste* tmp10 = liste_new(1);
tmp10->data[0] = (long)"";
  return (void*)tmp10;
  return NULL;
}

void* cx_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* cx_sub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* cx_mul(void* a, void* b) {
  void* pb = NULL;
  void* re = NULL;
  void* im = NULL;
  void* pa = NULL;
  pa = (void*)cx_parts(a);
  pb = (void*)cx_parts(b);
  re = (void*)rat_sub(rat_mul(((Liste*)pa)->data[(long)1], ((Liste*)pb)->data[(long)1]), rat_mul(((Liste*)pa)->data[(long)2], ((Liste*)pb)->data[(long)2]));
  im = (void*)rat_add(rat_mul(((Liste*)pa)->data[(long)1], ((Liste*)pb)->data[(long)2]), rat_mul(((Liste*)pa)->data[(long)2], ((Liste*)pb)->data[(long)1]));
  return (void*)vc(re, im);
  return NULL;
}

void* cx_div(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* cx_neg(void* a) {
  void* pa = NULL;
  pa = (void*)cx_parts(a);
  return (void*)vc(rat_sub(vi("0"), ((Liste*)pa)->data[(long)1]), rat_sub(vi("0"), ((Liste*)pa)->data[(long)2]));
  return NULL;
}

void* cx_conj(void* a) {
  return (void*)"";
  return NULL;
}

void* cx_pow(void* a, void* e) {
  return (void*)"";
  return NULL;
}

void* cx_p10(void* k) {
  void* j = NULL;
  void* r = NULL;
  r = (void*)"1";
  j = (void*)0;
  while ((long)((j < k))) {
    r = (void*)((long)(r) + (long)("0"));
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* cx_isqrt(void* n) {
  return (void*)"";
  return NULL;
}

void* cx_flottant(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_module(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_pi_long(void) {
  return (void*)"";
  return NULL;
}

void* cx_scaled(void* v, void* S) {
  return (void*)"";
  return NULL;
}

void* cx_atan_brut(void* t, void* S) {
  return (void*)"";
  return NULL;
}

void* cx_arg(void* v) {
  return (void*)"";
  return NULL;
}

void* vf(void* s) {
  return (void*)"";
  return NULL;
}

void* fib_big(void* n) {
  return (void*)"";
  return NULL;
}

void* est_nombre_decimal(void* s) {
  void* c = NULL;
  void* i = NULL;
  i = (void*)0;
  while ((long)((i < ((Liste*)s)->len))) {
    c = (void*)NULL;
    if ((long)((((c == ".") || (c == "e")) || (c == "E")))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* ent_tronc(void* v) {
  return (void*)"";
  return NULL;
}

void* fact_big(void* n) {
  return (void*)"";
  return NULL;
}

void* tok_line(void* s) {
  return (void*)0;
  return NULL;
}

void* trim(void* s) {
  void* j = NULL;
  void* i = NULL;
  i = (void*)0;
  while ((long)(((i < ((Liste*)s)->len) && (((Liste*)s)->data[(long)i] == " ")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  j = (void*)((Liste*)s)->len;
  while ((long)(((j > i) && (((Liste*)s)->data[(long)((long)(j) - (long)(1))] == " ")))) {
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* parse_noms(void* p, void* tend) {
  return (void*)0;
  return NULL;
}

void* parse_rir(void* txt) {
  return (void*)0;
  return NULL;
}

void* nfn_index(void* l) {
  return (void*)0;
  return NULL;
}

void* find_fn(void* name) {
  return (void*)0;
  return NULL;
}

void* fn_arg_score(void* tag, void* pt) {
  return (void*)0;
  return NULL;
}

void* find_fn_sig(void* name, void* args) {
  return (void*)0;
  return NULL;
}

void* glob_idx(void* name) {
  return (void*)0;
  return NULL;
}

void* find_slot(void* fi, void* name) {
  return (void*)0;
  return NULL;
}

void* mem_set(void* m, void* i, void* v) {
Table* tmp11 = table_new();
  return (void*)tmp11;
  return NULL;
}

void* mem_get(void* m, void* i) {
  return (void*)"";
  return NULL;
}

void* mem_sp(void* m) {
  return (void*)0;
  return NULL;
}

void* mem_liste(void* m) {
Liste* tmp12 = liste_new(1);
tmp12->data[0] = (long)"";
  return (void*)tmp12;
  return NULL;
}

void* mem_table(void* l) {
  void* t = NULL;
  void* i = NULL;
Table* tmp13 = table_new();
  t = (void*)tmp13;
  i = (void*)1;
  while ((long)((i < ((Liste*)l)->len))) {
table_inserer((Table*)t, (const char*)i, (long)((Liste*)l)->data[(long)i]);
    t;
    i = (void*)((long)(i) + (long)(1));
  }
table_inserer((Table*)t, (const char*)0, (long)((Liste*)l)->len);
  t;
  return (void*)t;
  return NULL;
}

void* read_var(void* m, void* base, void* fi, void* name) {
  void* mc_fi_principal = NULL;
  void* g = NULL;
  void* s = NULL;
  if ((long)((fi == mc_fi_principal))) {
    g = (void*)glob_idx(name);
    if ((long)((g > 0))) {
      return (void*)mem_get(m, g);
    }
  }
  s = (void*)find_slot(fi, name);
  if ((long)((s >= 0))) {
    return (void*)mem_get(m, ((long)(base) + (long)(s)));
  }
  if ((long)((fi != mc_fi_principal))) {
    g = (void*)glob_idx(name);
    if ((long)((g > 0))) {
      return (void*)mem_get(m, g);
    }
  }
  return (void*)"v:";
  return NULL;
}

void* write_var(void* m, void* base, void* fi, void* name, void* v) {
Table* tmp14 = table_new();
  return (void*)tmp14;
  return NULL;
}

void* read_slot(void* m, void* base, void* fi, void* ix) {
  return (void*)"";
  return NULL;
}

void* write_slot(void* m, void* base, void* fi, void* ix, void* v) {
Table* tmp15 = table_new();
  return (void*)tmp15;
  return NULL;
}

void* big_sci(void* s) {
  return (void*)"";
  return NULL;
}

void* prim_math_extra(void* name, void* a) {
  return (void*)"";
  return NULL;
}

void* call_prim(void* name, void* a) {
  return (void*)"";
  return NULL;
}

void* show(void* v) {
  return (void*)0;
  return NULL;
}

void* rc_pose(void* i, void* v) {
  void* rc = NULL;
  if ((long)(table_cle_existe((Table*)rc, (const char*)i))) {
    NULL;
  }
table_inserer((Table*)rc, (const char*)i, (long)v);
  rc;
  return NULL;
}

void* rc_rend(void* pos, void* v) {
  return (void*)0;
  return NULL;
}

void* rc_val(void) {
  return (void*)"";
  return NULL;
}

void* val_bin(void* op, void* x, void* y) {
  return (void*)"";
  return NULL;
}

void* eval_expr(void* p, void* m, void* base, void* fi) {
  return (void*)0;
  return NULL;
}

void* pack_ret(void* v, void* m) {
  void* r = NULL;
Liste* tmp16 = liste_new(1);
tmp16->data[0] = (long)"";
  r = (void*)tmp16;
liste_joindre((Liste*)r, (long)v);
  r;
  return (void*)r;
  return NULL;
}

void* unpack_mem(void* p) {
Liste* tmp17 = liste_new(1);
tmp17->data[0] = (long)"";
  return (void*)tmp17;
  return NULL;
}

void* rev_enc(void* l) {
  return (void*)"";
  return NULL;
}

void* rev_dec(void* s) {
Liste* tmp18 = liste_new(1);
tmp18->data[0] = (long)"";
  return (void*)tmp18;
  return NULL;
}

void* rev_pousse_txt(void* pile, void* v) {
  void* reste = NULL;
  void* n = NULL;
  void* rose_var_vc = NULL;
  void* p = NULL;
  n = (void*)0;
  reste = (void*)"";
  if ((long)((((Liste*)pile)->len > 0))) {
    p = (void*)0;
    while ((long)(((p < ((Liste*)pile)->len) && (0 != "|")))) {
      p = (void*)((long)(p) + (long)(1));
    }
    n = (void*)NULL;
    reste = (void*)NULL;
  }
  // Assignation ignorée (conflit avec fonction): vc
  return (void*)((long)(((long)(((long)(((long)(((long)(0) + (long)("|"))) + (long)(reste))) + (long)(0))) + (long)(":"))) + (long)(vc));
  return NULL;
}

void* rev_depile_txt(void* pile) {
Liste* tmp19 = liste_new(1);
tmp19->data[0] = (long)"";
  return (void*)tmp19;
  return NULL;
}

void* rev_premiere_txt(void* pile) {
  return (void*)"";
  return NULL;
}

void* rev_taille_txt(void* pile) {
  return (void*)0;
  return NULL;
}

void* rev_encoder(void* m, void* fs) {
  return (void*)"";
  return NULL;
}

void* rev_parties(void* s) {
Liste* tmp20 = liste_new(1);
tmp20->data[0] = (long)"";
  return (void*)tmp20;
  return NULL;
}

void* rev_dec_etat(void* s) {
Liste* tmp21 = liste_new(1);
tmp21->data[0] = (long)"";
  return (void*)tmp21;
  return NULL;
}

void* rev_fichiers_du_snap(void* s) {
Liste* tmp22 = liste_new(1);
tmp22->data[0] = (long)"";
  return (void*)tmp22;
  return NULL;
}

void* rev_canonique_listes(void* m, void* fs, void* noms) {
  return (void*)"";
  return NULL;
}

void* rev_snapshot_canonique(void* s, void* noms) {
  return (void*)"";
  return NULL;
}

void* rev_lire_fichiers(void* noms) {
  void* i = NULL;
  void* t = NULL;
  void* r = NULL;
Liste* tmp23 = liste_new(1);
tmp23->data[0] = (long)"";
  r = (void*)tmp23;
  i = (void*)1;
  while ((long)((i < ((Liste*)noms)->len))) {
    t = (void*)NULL;
liste_joindre((Liste*)r, (long)0);
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rev_restaure_fichiers(void* s, void* noms) {
  return (void*)0;
  return NULL;
}

void* rev_est_suivi(void* chemin, void* noms) {
  void* i = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)noms)->len))) {
    if ((long)((((Liste*)noms)->data[(long)i] == chemin))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* rev_refuser(void* cause) {
  NULL;
  NULL;
  return (void*)3;
  return NULL;
}

void* rev_activer(void) {
  return (void*)1;
  return NULL;
}

void* rev_desactiver(void) {
  return (void*)0;
  return NULL;
}

void* rev_suivre(void* chemin) {
  return (void*)1;
  return NULL;
}

void* inverser(void) {
  return (void*)0;
  return NULL;
}

void* revenir_en_arriere(void) {
  return (void*)0;
  return NULL;
}

void* rev_journal_taille(void* n) {
  return (void*)0;
  return NULL;
}

void* rev_extraire_chaines(void* txt, void* motif) {
Liste* tmp24 = liste_new(1);
tmp24->data[0] = (long)"";
  return (void*)tmp24;
  return NULL;
}

void* rev_token_est(void* toks, void* nom) {
  void* pat = NULL;
  void* p = NULL;
  void* fin = NULL;
  void* i = NULL;
  i = (void*)0;
  while ((long)((i < 2))) {
    pat = (void*)"";
    if ((long)((i == 0))) {
      pat = (void*)((long)(" mot ") + (long)(nom));
    } else {
      pat = (void*)((long)(" ident ") + (long)(nom));
    }
    p = (void*)mc_scan_pos(toks, pat, 0);
    while ((long)((p >= 0))) {
      fin = (void*)((long)(p) + (long)(((Liste*)pat)->len));
      if ((long)(((fin < ((Liste*)toks)->len) && (0 == 0)))) {
        return (void*)1;
      }
      p = (void*)mc_scan_pos(toks, pat, ((long)(p) + (long)(1)));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* rev_liste_est(void* noms, void* nom) {
  return (void*)0;
  return NULL;
}

void* rev_premier_dans_liste(void* l) {
  return (void*)"";
  return NULL;
}

void* rev_cause_statique(void* src, void* rir, void* fichiers) {
  return (void*)"";
  return NULL;
}

void* inv_tag(void* v) {
  void* p = NULL;
  p = (void*)0;
  while ((long)(((p < ((Liste*)v)->len) && (0 != ":")))) {
    p = (void*)((long)(p) + (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* inv_pay(void* v) {
  return (void*)"";
  return NULL;
}

void* inv_ent(void* n) {
  return (void*)"";
  return NULL;
}

void* inv_chaine(void* s) {
  return (void*)"";
  return NULL;
}

void* inv_est_entier(void* s) {
  void* i = NULL;
  void* n = NULL;
  void* c = NULL;
  n = (void*)((Liste*)s)->len;
  if ((long)((n == 0))) {
    return (void*)0;
  }
  i = (void*)0;
  if ((long)(((0 == "-") || (0 == "+")))) {
    i = (void*)1;
  }
  if ((long)((i >= n))) {
    return (void*)0;
  }
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)(((c < "0") || (c > "9")))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
  return NULL;
}

void* inv_soustraire(void* v, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_additionner(void* v, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_liste_vide(void) {
  return (void*)"";
  return NULL;
}

void* inv_liste_longueur(void* l) {
  return (void*)0;
  return NULL;
}

void* inv_liste_corps(void* l) {
  return (void*)"";
  return NULL;
}

void* inv_liste_items(void* l) {
Liste* tmp25 = liste_new(1);
tmp25->data[0] = (long)"";
  return (void*)tmp25;
  return NULL;
}

void* inv_liste_depuis(void* items) {
  return (void*)"";
  return NULL;
}

void* inv_liste_ajouter(void* l, void* v) {
  return (void*)"";
  return NULL;
}

void* inv_liste_dernier(void* l) {
  return (void*)"";
  return NULL;
}

void* inv_liste_retirer_dernier(void* l) {
  void* n = NULL;
  void* items = NULL;
  void* k = NULL;
  void* r = NULL;
  items = (void*)inv_liste_items(l);
  n = (void*)((long)(((Liste*)items)->len) - (long)(1));
  if ((long)((n < 1))) {
    return (void*)inv_liste_vide();
  }
Liste* tmp26 = liste_new(1);
tmp26->data[0] = (long)"";
  r = (void*)tmp26;
  k = (void*)1;
  while ((long)((k < n))) {
liste_joindre((Liste*)r, (long)((Liste*)items)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)inv_liste_depuis(r);
  return NULL;
}

void* inv_liste_supprimer(void* l, void* ix) {
  void* n = NULL;
  void* items = NULL;
  void* k = NULL;
  void* r = NULL;
  items = (void*)inv_liste_items(l);
  n = (void*)((long)(((Liste*)items)->len) - (long)(1));
  if ((long)(((ix < 1) || (ix > n)))) {
    return (void*)l;
  }
Liste* tmp27 = liste_new(1);
tmp27->data[0] = (long)"";
  r = (void*)tmp27;
  k = (void*)1;
  while ((long)((k <= n))) {
    if ((long)((k != ix))) {
liste_joindre((Liste*)r, (long)((Liste*)items)->data[(long)k]);
      r;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)inv_liste_depuis(r);
  return NULL;
}

void* inv_liste_inserer(void* l, void* ix, void* v) {
  void* n = NULL;
  void* items = NULL;
  void* k = NULL;
  void* r = NULL;
  items = (void*)inv_liste_items(l);
  n = (void*)((long)(((Liste*)items)->len) - (long)(1));
Liste* tmp28 = liste_new(1);
tmp28->data[0] = (long)"";
  r = (void*)tmp28;
  k = (void*)1;
  while ((long)(((long)((k <= n)) + (long)(1)))) {
    if ((long)((k == ix))) {
liste_joindre((Liste*)r, (long)v);
      r;
    }
    if ((long)((k <= n))) {
liste_joindre((Liste*)r, (long)((Liste*)items)->data[(long)k]);
      r;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)inv_liste_depuis(r);
  return NULL;
}

void* inv_champ(void* v) {
  return (void*)((long)(((long)(0) + (long)(":"))) + (long)(v));
  return NULL;
}

void* inv_code_affect(void* ix, void* ancien) {
  return (void*)"";
  return NULL;
}

void* inv_code_add(void* ix, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_code_sub(void* ix, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_code_joindre(void* ix) {
  return (void*)"";
  return NULL;
}

void* inv_code_inserer(void* ix, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_code_supprimer(void* ix, void* pos, void* v) {
  return (void*)((long)(((long)(((long)("D|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ(((long)(((long)(0) + (long)("|"))) + (long)(v)))));
  return NULL;
}

void* inv_code_fichier(void* chemin, void* ancien) {
  return (void*)((long)(((long)(((long)("F|") + (long)(inv_champ(chemin)))) + (long)("|"))) + (long)(inv_champ(ancien)));
  return NULL;
}

void* inv_code_si(void* cond) {
  return (void*)"";
  return NULL;
}

void* inv_code_boucle(void* n) {
  return (void*)((long)(((long)(((long)("L|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ("")));
  return NULL;
}

void* inv_lire_champ(void* s) {
  return (void*)"";
  return NULL;
}

void* inv_decode(void* c) {
Liste* tmp29 = liste_new(1);
tmp29->data[0] = (long)"";
  return (void*)tmp29;
  return NULL;
}

void* inv_lire_champ_prefixe(void* s, void* p) {
Liste* tmp30 = liste_new(1);
tmp30->data[0] = (long)"";
  return (void*)tmp30;
  return NULL;
}

void* inv_trace(void) {
Liste* tmp31 = liste_new(1);
tmp31->data[0] = (long)"";
  return (void*)tmp31;
  return NULL;
}

void* inv_ajouter(void* t, void* c) {
Liste* tmp32 = liste_new(1);
tmp32->data[0] = (long)"";
  return (void*)tmp32;
  return NULL;
}

void* inv_longueur(void* t) {
  return (void*)((long)(((Liste*)t)->len) - (long)(1));
  return NULL;
}

void* inv_code(void* t, void* i) {
  return (void*)"";
  return NULL;
}

void* inv_inverser_ordre(void* t) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp33 = liste_new(1);
tmp33->data[0] = (long)"";
  r = (void*)tmp33;
  k = (void*)inv_longueur(t);
  while ((long)((k >= 1))) {
liste_joindre((Liste*)r, (long)((Liste*)t)->data[(long)k]);
    r;
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* inv_boucle(void* corps, void* n) {
  void* j = NULL;
  void* k = NULL;
  void* r = NULL;
Liste* tmp34 = liste_new(1);
tmp34->data[0] = (long)"";
  r = (void*)tmp34;
  j = (void*)n;
  while ((long)((j >= 1))) {
    k = (void*)inv_longueur(corps);
    while ((long)((k >= 1))) {
liste_joindre((Liste*)r, (long)((Liste*)corps)->data[(long)k]);
      r;
      k = (void*)((long)(k) - (long)(1));
    }
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* inv_si(void* cond, void* etat) {
  return (void*)etat;
  return NULL;
}

void* inv_lset(void* m, void* i, void* v) {
Liste* tmp35 = liste_new(1);
tmp35->data[0] = (long)"";
  return (void*)tmp35;
  return NULL;
}

void* inv_est_dans(void* l, void* v) {
  void* i = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)l)->len))) {
    if ((long)((((Liste*)l)->data[(long)i] == v))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* inv_appliquer_code(void* m, void* c) {
Liste* tmp36 = liste_new(1);
tmp36->data[0] = (long)"";
  return (void*)tmp36;
  return NULL;
}

void* a0(void* s) {
  return (void*)0;
  return NULL;
}

void* inv_position_valeur(void* s) {
Liste* tmp37 = liste_new(1);
tmp37->data[0] = (long)"";
  return (void*)tmp37;
  return NULL;
}

void* inv_executer(void* m, void* t) {
Liste* tmp38 = liste_new(1);
tmp38->data[0] = (long)"";
  return (void*)tmp38;
  return NULL;
}

void* inv_canonique(void* m, void* fs, void* noms) {
  return (void*)"";
  return NULL;
}

void* inv_refuser(void* cause) {
  return (void*)0;
  return NULL;
}

void* inv_abs_slot(void* base, void* fi, void* ix) {
  void* g = NULL;
  void* slot_gidx = NULL;
  void* fn_soff = NULL;
  g = (void*)((Liste*)slot_gidx)->data[(long)((long)(((Liste*)fn_soff)->data[(long)fi]) + (long)(ix))];
  if ((long)((g > 0))) {
    return (void*)g;
  }
  return (void*)((long)(base) + (long)(ix));
  return NULL;
}

void* inv_abs_nom(void* base, void* fi, void* nom) {
  return (void*)0;
  return NULL;
}

void* inv_trace_texte(void* t) {
  return (void*)"";
  return NULL;
}

void* tmp_trace(void* v0) {
  return (void*)"";
  return NULL;
}

void* tmp_noter(void* chrono, void* v) {
  return (void*)"";
  return NULL;
}

void* tmp_longueur(void* chrono) {
  return (void*)0;
  return NULL;
}

void* inv_etat_a(void* chrono, void* index) {
  return (void*)"";
  return NULL;
}

void* tmp_snapshot(void* v) {
  void* fs = NULL;
  void* m = NULL;
Liste* tmp39 = liste_new(1);
tmp39->data[0] = (long)"";
  m = (void*)tmp39;
liste_joindre((Liste*)m, (long)0);
  m;
Liste* tmp40 = liste_new(1);
tmp40->data[0] = (long)"";
  fs = (void*)tmp40;
  return (void*)rev_encoder(m, fs);
  return NULL;
}

void* tmp_journal_pousser(void* pile, void* v) {
  return (void*)"";
  return NULL;
}

void* tmp_etat_journal(void* pile, void* pas) {
  void* d = NULL;
  void* cur = NULL;
  void* d2 = NULL;
  void* k = NULL;
  void* etat = NULL;
  if ((long)(((pas < 1) || (rev_taille_txt(pile) < pas)))) {
    return (void*)"";
  }
  cur = (void*)pile;
  k = (void*)1;
  while ((long)((k < pas))) {
    d = (void*)rev_depile_txt(cur);
    cur = (void*)((Liste*)d)->data[(long)2];
    k = (void*)((long)(k) + (long)(1));
  }
  d2 = (void*)rev_depile_txt(cur);
  etat = (void*)rev_dec_etat(((Liste*)d2)->data[(long)1]);
  return (void*)((Liste*)etat)->data[(long)1];
  return NULL;
}

void* tmp_variable(void* nom, void* v0) {
  void* r = NULL;
Liste* tmp41 = liste_new(1);
tmp41->data[0] = (long)"";
  r = (void*)tmp41;
liste_joindre((Liste*)r, (long)nom);
  r;
liste_joindre((Liste*)r, (long)tmp_journal_pousser("", v0));
  r;
liste_joindre((Liste*)r, (long)tmp_trace(v0));
  r;
liste_joindre((Liste*)r, (long)rev_enc(inv_trace()));
  r;
  return (void*)r;
  return NULL;
}

void* tmp_changements(void* variable) {
  return (void*)0;
  return NULL;
}

void* tmp_valeur_courante(void* variable) {
  return (void*)inv_etat_a(((Liste*)variable)->data[(long)3], tmp_changements(variable));
  return NULL;
}

void* tmp_changer(void* variable, void* nv, void* code) {
Liste* tmp42 = liste_new(1);
tmp42->data[0] = (long)"";
  return (void*)tmp42;
  return NULL;
}

void* tmp_changer_delta(void* variable, void* slot, void* delta) {
Liste* tmp43 = liste_new(1);
tmp43->data[0] = (long)"";
  return (void*)tmp43;
  return NULL;
}

void* tmp_chrono_depuis_deltas(void* inv, void* ancre) {
  return (void*)"";
  return NULL;
}

void* tmp_accord(void* variable, void* pas) {
  return (void*)0;
  return NULL;
}

void* rev_etat(void* variable, void* pas) {
  return (void*)"";
  return NULL;
}

void* inv_historique(void* variable) {
  return (void*)rev_dec(((Liste*)variable)->data[(long)3]);
  return NULL;
}

void* inv_est_avant(void* chrono, void* index, void* variable, void* valeur) {
  return (void*)0;
  return NULL;
}

void* exec_fn(void* m0, void* base, void* fi) {
  void* inv_expr = NULL;
  void* ls = NULL;
  void* inv_old = NULL;
  void* guard = NULL;
  void* inv_ff = NULL;
  void* snap = NULL;
  void* z = NULL;
  void* ninv = NULL;
  void* en = NULL;
  void* rev_actif = NULL;
  void* rev_est_inv = NULL;
  void* rev_n = NULL;
  void* rev_principal_fi = NULL;
  void* inv_sgn = NULL;
  void* fn_nops = NULL;
  void* snap0 = NULL;
  void* inv_restaure = NULL;
  void* old = NULL;
  void* op_len = NULL;
  void* mprim = NULL;
  void* inv_boucles = NULL;
  void* inv_init = NULL;
  void* inv_files_cache = NULL;
  void* inv_ix = NULL;
  void* mut = NULL;
  void* kw = NULL;
  void* pc = NULL;
  void* n = NULL;
  void* lt = NULL;
  void* etat_final = NULL;
  void* rev_fichiers = NULL;
  void* mvar = NULL;
  void* rev_mode = NULL;
  void* cur = NULL;
  void* rose_var_inv_code = NULL;
  void* fn_first = NULL;
  void* q = NULL;
  void* inv_val = NULL;
  void* cle_s = NULL;
  void* etat_restaure = NULL;
  void* tok = NULL;
  void* rr = NULL;
  void* cible = NULL;
  void* inv_k = NULL;
  void* gi = NULL;
  void* g2 = NULL;
  void* app = NULL;
  void* inv_cur = NULL;
  void* rose_var_vv = NULL;
  void* rev_base = NULL;
  void* rose_var_inv_trace = NULL;
  void* rev_j = NULL;
  void* fo = NULL;
  void* inv_dernier = NULL;
  void* st = NULL;
  void* m = NULL;
  void* ix = NULL;
  void* rev_dem = NULL;
  void* inv_ligne = NULL;
  void* rev_scan_tok = NULL;
  void* inv_df = NULL;
  void* op_start = NULL;
  void* inv_app = NULL;
  void* inv_final = NULL;
  m = (void*)m0;
  pc = (void*)0;
  n = (void*)((Liste*)fn_nops)->data[(long)fi];
  fo = (void*)((Liste*)fn_first)->data[(long)fi];
  guard = (void*)0;
  rev_j = (void*)"";
  rev_n = (void*)0;
  rev_dem = (void*)0;
Liste* tmp44 = liste_new(1);
tmp44->data[0] = (long)"";
  // Assignation ignorée (conflit avec fonction): inv_trace
  inv_init = (void*)"";
Liste* tmp45 = liste_new(1);
tmp45->data[0] = (long)"";
  inv_files_cache = (void*)tmp45;
  inv_boucles = (void*)0;
  if ((long)((((rev_actif == 1) && (rev_mode >= 4)) && (fi == rev_principal_fi)))) {
    inv_init = (void*)rev_encoder(mem_liste(m), rev_lire_fichiers(rev_fichiers));
    inv_files_cache = (void*)rev_lire_fichiers(rev_fichiers);
  }
  while ((long)(((pc < n) && (guard < 10000000000)))) {
    guard = (void*)((long)(guard) + (long)(1));
    gi = (void*)((long)(((long)(fo) + (long)(pc))) + (long)(1));
    st = (void*)((Liste*)op_start)->data[(long)gi];
    en = (void*)((long)(((long)(st) + (long)(((Liste*)op_len)->data[(long)gi]))) - (long)(1));
    kw = (void*)((Liste*)tok)->data[(long)st];
    if ((long)((((rev_actif == 1) && (rev_mode >= 4)) && (fi == rev_principal_fi)))) {
      inv_cur = (void*)rev_lire_fichiers(rev_fichiers);
      inv_ff = (void*)1;
      while ((long)(((inv_ff < ((Liste*)inv_cur)->len) && (inv_ff < ((Liste*)inv_files_cache)->len)))) {
        if ((long)((((Liste*)inv_cur)->data[(long)inv_ff] != ((Liste*)inv_files_cache)->data[(long)inv_ff]))) {
liste_joindre((Liste*)inv_trace, (long)inv_code_fichier(((Liste*)rev_fichiers)->data[(long)inv_ff], ((Liste*)inv_files_cache)->data[(long)inv_ff]));
          inv_trace;
          inv_files_cache = (void*)inv_lset(inv_files_cache, inv_ff, ((Liste*)inv_cur)->data[(long)inv_ff]);
        }
        inv_ff = (void*)((long)(inv_ff) + (long)(1));
      }
      // Assignation ignorée (conflit avec fonction): inv_code
      if ((long)(((kw == "affect") || (kw == "affect_ast")))) {
        inv_ix = (void*)NULL;
        inv_old = (void*)read_slot(m, base, fi, inv_ix);
        inv_sgn = (void*)"";
        inv_expr = (void*)((long)(0) - (long)(1));
        if ((long)(((((((((long)(st) + (long)(10)) <= en) && (((Liste*)tok)->data[(long)((long)(st) + (long)(4))] == "(")) && (((Liste*)tok)->data[(long)((long)(st) + (long)(5))] == "bin")) && ((((Liste*)tok)->data[(long)((long)(st) + (long)(6))] == "+") || (((Liste*)tok)->data[(long)((long)(st) + (long)(6))] == "-"))) && (((Liste*)tok)->data[(long)((long)(st) + (long)(7))] == "slot")) && (0 == inv_ix)))) {
          inv_sgn = (void*)((Liste*)tok)->data[(long)((long)(st) + (long)(6))];
          inv_expr = (void*)((long)(st) + (long)(9));
        }
        if ((long)((((Liste*)inv_sgn)->len > 0))) {
          eval_expr(inv_expr, m, base, fi);
          inv_val = (void*)rc_val();
          inv_k = (void*)inv_pay(inv_val);
          if ((long)(((inv_tag(inv_val) == "i") && inv_est_entier(inv_k)))) {
            if ((long)((inv_sgn == "+"))) {
              // Assignation ignorée (conflit avec fonction): inv_code
            } else {
              // Assignation ignorée (conflit avec fonction): inv_code
            }
          }
        }
        if ((long)((((Liste*)inv_code)->len == 0))) {
          // Assignation ignorée (conflit avec fonction): inv_code
        }
      } else {
        if ((long)((kw == "expr"))) {
          inv_app = (void*)((long)(st) + (long)(1));
          if ((long)((((((((long)(inv_app) + (long)(5)) <= en) && (((Liste*)tok)->data[(long)inv_app] == "(")) && (((Liste*)tok)->data[(long)((long)(inv_app) + (long)(1))] == "app")) && (((Liste*)tok)->data[(long)((long)(inv_app) + (long)(2))] == "joindre")) && (((Liste*)tok)->data[(long)((long)(inv_app) + (long)(4))] == "v")))) {
            // Assignation ignorée (conflit avec fonction): inv_code
          }
        } else {
          if ((long)(((kw == "saut_si_faux") || (kw == "saut_si_faux_abstrait")))) {
            // Assignation ignorée (conflit avec fonction): inv_code
          } else {
            if ((long)((kw == "saut"))) {
              if ((long)((0 <= pc))) {
                inv_boucles = (void*)((long)(inv_boucles) + (long)(1));
                // Assignation ignorée (conflit avec fonction): inv_code
              }
            }
          }
        }
      }
      if ((long)((((Liste*)inv_code)->len > 0))) {
liste_joindre((Liste*)inv_trace, (long)inv_code);
        inv_trace;
      }
    }
    if ((long)((((rev_actif == 1) && (rev_mode < 4)) && (fi == rev_principal_fi)))) {
      if ((long)((rev_dem == 1))) {
        rr = (void*)rev_depile_txt(rev_j);
        snap = (void*)((Liste*)rr)->data[(long)1];
        rev_j = (void*)((Liste*)rr)->data[(long)2];
        if ((long)((((Liste*)snap)->len == 0))) {
          rev_refuser("inverser() : journal vide — aucune version à restaurer");
          return (void*)pack_ret("v:", m);
        }
        m = (void*)mem_table(rev_dec_etat(snap));
        rev_restaure_fichiers(snap, rev_fichiers);
        rev_n = (void*)((long)(rev_n) - (long)(1));
        rev_dem = (void*)0;
      }
      rev_est_inv = (void*)0;
      rev_scan_tok = (void*)st;
      while ((long)(((rev_scan_tok <= en) && (rev_est_inv == 0)))) {
        if ((long)((((((Liste*)tok)->data[(long)rev_scan_tok] == "inverser") || (((Liste*)tok)->data[(long)rev_scan_tok] == "revenir_en_arriere")) || (((Liste*)tok)->data[(long)rev_scan_tok] == "rev_inverser")))) {
          rev_est_inv = (void*)1;
        }
        rev_scan_tok = (void*)((long)(rev_scan_tok) + (long)(1));
      }
      if ((long)((rev_est_inv == 1))) {
        rev_dem = (void*)1;
      } else {
        snap = (void*)rev_encoder(mem_liste(m), rev_lire_fichiers(rev_fichiers));
        rev_j = (void*)rev_pousse_txt(rev_j, snap);
        rev_n = (void*)((long)(rev_n) + (long)(1));
      }
    }
    if ((long)(((kw == "affect") || (kw == "affect_ast")))) {
      ix = (void*)NULL;
      eval_expr(((long)(st) + (long)(4)), m, base, fi);
      m = (void*)write_slot(m, base, fi, ix, rc_val());
      pc = (void*)((long)(pc) + (long)(1));
    } else {
      if ((long)(((kw == "afficher") || (kw == "afficher_abstrait")))) {
        q = (void*)((long)(st) + (long)(1));
        g2 = (void*)0;
        while ((long)(((q <= en) && (g2 < 100000)))) {
          q = (void*)eval_expr(q, m, base, fi);
          show(rc_val());
          g2 = (void*)((long)(g2) + (long)(1));
        }
        pc = (void*)((long)(pc) + (long)(1));
      } else {
        if ((long)((kw == "saut"))) {
          pc = (void*)NULL;
        } else {
          if ((long)((kw == "lire"))) {
            ls = (void*)NULL;
            lt = (void*)0;
            if ((long)((((long)(st) + (long)(3)) <= en))) {
              lt = (void*)NULL;
            }
            if ((long)((lt == 4))) {
              m = (void*)write_slot(m, base, fi, ls, vs(NULL));
            } else {
              m = (void*)write_slot(m, base, fi, ls, vi(NULL));
            }
            pc = (void*)((long)(pc) + (long)(1));
          } else {
            if ((long)(((kw == "saut_si_faux") || (kw == "saut_si_faux_abstrait")))) {
              cible = (void*)NULL;
              eval_expr(((long)(st) + (long)(2)), m, base, fi);
              if ((long)((!(val_truth(rc_val()))))) {
                pc = (void*)cible;
              } else {
                pc = (void*)((long)(pc) + (long)(1));
              }
            } else {
              if ((long)(((kw == "retour") || (kw == "retour_abstrait")))) {
                if ((long)((((long)(st) + (long)(1)) <= en))) {
                  eval_expr(((long)(st) + (long)(1)), m, base, fi);
                  return (void*)pack_ret(rc_val(), m);
                }
                return (void*)pack_ret("v:", m);
              } else {
                if ((long)((kw == "expr"))) {
                  mut = (void*)0;
                  mvar = (void*)"";
                  mprim = (void*)"";
                  app = (void*)((long)(st) + (long)(1));
                  if ((long)(((((((Liste*)tok)->data[(long)app] == "(") && (((Liste*)tok)->data[(long)((long)(app) + (long)(1))] == "app")) && (((((Liste*)tok)->data[(long)((long)(app) + (long)(2))] == "joindre") || (((Liste*)tok)->data[(long)((long)(app) + (long)(2))] == "inserer")) || (((Liste*)tok)->data[(long)((long)(app) + (long)(2))] == "supprimer"))) && (((Liste*)tok)->data[(long)((long)(app) + (long)(4))] == "v")))) {
                    mut = (void*)1;
                    mprim = (void*)((Liste*)tok)->data[(long)((long)(app) + (long)(2))];
                    mvar = (void*)((Liste*)tok)->data[(long)((long)(app) + (long)(5))];
                  }
                  old = (void*)"";
                  if ((long)(mut)) {
                    old = (void*)read_var(m, base, fi, mvar);
                  }
                  if ((long)((mut && (mprim == "supprimer")))) {
                    eval_expr(((long)(app) + (long)(7)), m, base, fi);
                    cle_s = (void*)val_str(rc_val());
                    cur = (void*)read_var(m, base, fi, mvar);
                    if ((long)((vtag(cur) == "t"))) {
                      m = (void*)write_var(m, base, fi, mvar, tab_del(cur, cle_s));
                    }
                  } else {
                    eval_expr(app, m, base, fi);
                    // Assignation ignorée (conflit avec fonction): vv
                    if ((long)(mut)) {
                      m = (void*)write_var(m, base, fi, mvar, vv);
                      if ((long)((vtag(old) == "l"))) {
                        z = (void*)1;
                        while ((long)((z < mem_sp(m)))) {
                          if ((long)((((Liste*)m)->data[(long)z] == old))) {
                            m = (void*)mem_set(m, z, vv);
                          }
                          z = (void*)((long)(z) + (long)(1));
                        }
                      }
                    }
                  }
                  pc = (void*)((long)(pc) + (long)(1));
                } else {
                  pc = (void*)((long)(pc) + (long)(1));
                }
              }
            }
          }
        }
      }
    }
  }
  if ((long)((((rev_actif == 1) && (fi == rev_principal_fi)) && (rev_mode >= 4)))) {
    inv_dernier = (void*)rev_lire_fichiers(rev_fichiers);
    inv_df = (void*)1;
    while ((long)(((inv_df < ((Liste*)inv_dernier)->len) && (inv_df < ((Liste*)inv_files_cache)->len)))) {
      if ((long)((((Liste*)inv_dernier)->data[(long)inv_df] != ((Liste*)inv_files_cache)->data[(long)inv_df]))) {
liste_joindre((Liste*)inv_trace, (long)inv_code_fichier(((Liste*)rev_fichiers)->data[(long)inv_df], ((Liste*)inv_files_cache)->data[(long)inv_df]));
        inv_trace;
      }
      inv_df = (void*)((long)(inv_df) + (long)(1));
    }
    inv_final = (void*)rev_encoder(mem_liste(m), rev_lire_fichiers(rev_fichiers));
    NULL;
    NULL;
    NULL;
    m = (void*)mem_table(inv_executer(mem_liste(m), inv_trace));
    inv_restaure = (void*)rev_encoder(mem_liste(m), rev_lire_fichiers(rev_fichiers));
    NULL;
    NULL;
    if ((long)((rev_mode == 5))) {
      inv_ligne = (void*)1;
      while ((long)((inv_ligne <= inv_longueur(inv_trace)))) {
        NULL;
        inv_ligne = (void*)((long)(inv_ligne) + (long)(1));
      }
    }
  }
  if ((long)((((rev_actif == 1) && (fi == rev_principal_fi)) && ((rev_mode == 1) || (rev_mode == 2))))) {
    snap0 = (void*)rev_premiere_txt(rev_j);
    NULL;
    etat_final = (void*)rev_encoder(mem_liste(m), rev_lire_fichiers(rev_fichiers));
    NULL;
    ninv = (void*)0;
    while ((long)((rev_n > 0))) {
      rr = (void*)rev_depile_txt(rev_j);
      snap = (void*)((Liste*)rr)->data[(long)1];
      rev_j = (void*)((Liste*)rr)->data[(long)2];
      m = (void*)mem_table(rev_dec_etat(snap));
      rev_restaure_fichiers(snap, rev_fichiers);
      rev_n = (void*)((long)(rev_n) - (long)(1));
      ninv = (void*)((long)(ninv) + (long)(1));
    }
    etat_restaure = (void*)rev_encoder(mem_liste(m), rev_lire_fichiers(rev_fichiers));
    NULL;
    NULL;
  }
  return (void*)pack_ret("v:", m);
  return NULL;
}

void* calculer_purete(void) {
Liste* tmp46 = liste_new(1);
tmp46->data[0] = (long)0;
  return (void*)tmp46;
  return NULL;
}

void* tok_eg(void* p, void* s) {
  return (void*)0;
  return NULL;
}

void* detecter_fib(void* fi) {
  return (void*)0;
  return NULL;
}

void* calculer_fib(void) {
  void* i = NULL;
  void* fn_nom = NULL;
  void* r = NULL;
Liste* tmp47 = liste_new(1);
tmp47->data[0] = (long)0;
  r = (void*)tmp47;
  i = (void*)1;
  while ((long)((i < ((Liste*)fn_nom)->len))) {
liste_joindre((Liste*)r, (long)detecter_fib(i));
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* cache_key_of(void* name, void* args) {
  void* j = NULL;
  void* v = NULL;
  void* key = NULL;
  key = (void*)name;
  j = (void*)1;
  while ((long)((j < ((Liste*)args)->len))) {
    v = (void*)((Liste*)args)->data[(long)j];
    key = (void*)((long)(((long)(((long)(((long)(key) + (long)("|"))) + (long)(0))) + (long)(":"))) + (long)(v));
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)key;
  return NULL;
}

void* cache_get(void* key) {
  return (void*)"";
  return NULL;
}

void* cache_put(void* key, void* v) {
  return (void*)0;
  return NULL;
}

void* call_fn_direct(void* m, void* fi, void* args) {
Liste* tmp48 = liste_new(1);
tmp48->data[0] = (long)"";
  return (void*)tmp48;
  return NULL;
}

void* detecter_acc(void* fi) {
  void* fn_nops = NULL;
  void* slot_nom = NULL;
  void* op_len = NULL;
  void* param = NULL;
  void* b = NULL;
  void* fn_first = NULL;
  void* q = NULL;
  void* fn_pn = NULL;
  void* fn_nslots = NULL;
  void* tok = NULL;
  void* first = NULL;
  void* fn_soff = NULL;
  void* fn_nom = NULL;
  void* p = NULL;
  void* h = NULL;
  void* code = NULL;
  void* nom = NULL;
  void* op_start = NULL;
  if ((long)(((fi < 1) || (fi >= ((Liste*)fn_nom)->len)))) {
    return (void*)0;
  }
  if ((long)((((((Liste*)fn_pn)->data[(long)fi] != 1) || (((Liste*)fn_nslots)->data[(long)fi] != 1)) || (((Liste*)fn_nops)->data[(long)fi] != 3)))) {
    return (void*)0;
  }
  first = (void*)((long)(((Liste*)fn_first)->data[(long)fi]) + (long)(1));
  if ((long)((((long)(first) + (long)(2)) >= ((Liste*)op_start)->len))) {
    return (void*)0;
  }
  if ((long)((((Liste*)op_len)->data[(long)first] != 10))) {
    return (void*)0;
  }
  if ((long)((((Liste*)op_len)->data[(long)((long)(first) + (long)(1))] != 3))) {
    return (void*)0;
  }
  if ((long)((((Liste*)op_len)->data[(long)((long)(first) + (long)(2))] != 25))) {
    return (void*)0;
  }
  p = (void*)((Liste*)op_start)->data[(long)first];
  if ((long)(((long)((((Liste*)op_start)->data[(long)((long)(first) + (long)(1))] != p)) + (long)(10)))) {
    return (void*)0;
  }
  if ((long)(((long)((((Liste*)op_start)->data[(long)((long)(first) + (long)(2))] != p)) + (long)(13)))) {
    return (void*)0;
  }
  h = (void*)((long)(p) - (long)(12));
  if ((long)((h < 1))) {
    return (void*)0;
  }
  nom = (void*)((Liste*)fn_nom)->data[(long)fi];
  param = (void*)((Liste*)slot_nom)->data[(long)((Liste*)fn_soff)->data[(long)fi]];
  if ((long)((((Liste*)tok)->data[(long)h] != "fonction"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(1))] != nom))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(2))] != "param"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(3))] != param))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(4))] != "entier"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(5))] != "retour"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(6))] != "entier"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(7))] != "n_slots"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(8))] != "1"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(9))] != "noms"))) {
    return (void*)0;
  }
  if ((long)(((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(10))] != "[0]")) + (long)(param)))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(h) + (long)(11))] != "ops"))) {
    return (void*)0;
  }
  q = (void*)p;
  if ((long)((((Liste*)tok)->data[(long)q] != "saut_si_faux_abstrait"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(1))] != "2"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(2))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(3))] != "bin"))) {
    return (void*)0;
  }
  if ((long)(((((Liste*)tok)->data[(long)((long)(q) + (long)(4))] != "==") && (((Liste*)tok)->data[(long)((long)(q) + (long)(4))] != "<=")))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(5))] != "slot"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(6))] != "0"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(7))] != "entier"))) {
    return (void*)0;
  }
  if ((long)((!(digits_only(((Liste*)tok)->data[(long)((long)(q) + (long)(8))]))))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(9))] != ")"))) {
    return (void*)0;
  }
  b = (void*)((long)(p) + (long)(10));
  if ((long)((((Liste*)tok)->data[(long)b] != "retour_abstrait"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(b) + (long)(1))] != "entier"))) {
    return (void*)0;
  }
  if ((long)((!(digits_only(((Liste*)tok)->data[(long)((long)(b) + (long)(2))]))))) {
    return (void*)0;
  }
  q = (void*)((long)(p) + (long)(13));
  if ((long)((((Liste*)tok)->data[(long)q] != "retour"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(1))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(2))] != "bin"))) {
    return (void*)0;
  }
  if ((long)(((((Liste*)tok)->data[(long)((long)(q) + (long)(3))] != "+") && (((Liste*)tok)->data[(long)((long)(q) + (long)(3))] != "*")))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(4))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(5))] != "v"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(6))] != param))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(7))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(8))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(9))] != "app"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(10))] != nom))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(11))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(12))] != "bin"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(13))] != "-"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(14))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(15))] != "v"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(16))] != param))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(17))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(18))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(19))] != "n"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(20))] != "1"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(21))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(22))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(23))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(24))] != ")"))) {
    return (void*)0;
  }
  code = (void*)0;
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(3))] == "+"))) {
    code = (void*)1;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(3))] == "*"))) {
    code = (void*)3;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(4))] == "<="))) {
    code = (void*)((long)(code) + (long)(1));
  }
  return (void*)code;
  return NULL;
}

void* calculer_acc(void) {
Liste* tmp49 = liste_new(1);
tmp49->data[0] = (long)0;
  return (void*)tmp49;
  return NULL;
}

void* call_fn(void* m, void* name, void* args) {
  void* ns = NULL;
  void* seuil = NULL;
  void* fk = NULL;
  void* pr = NULL;
  void* fi = NULL;
  void* fn_fib = NULL;
  void* acc = NULL;
  void* fn_acc = NULL;
  void* ac = NULL;
  void* n = NULL;
  void* hit = NULL;
  void* fn_first = NULL;
  void* base = NULL;
  void* tok = NULL;
  void* fb = NULL;
  void* fn_pure = NULL;
  void* fc = NULL;
  void* fv = NULL;
  void* fa = NULL;
  void* k = NULL;
  void* ok = NULL;
  void* ff = NULL;
  void* op_start = NULL;
  void* key = NULL;
  void* fn = NULL;
  fi = (void*)find_fn_sig(name, args);
  if ((long)((fi < 1))) {
    return (void*)pack_ret("v:", m);
  }
  if ((long)((((fi < ((Liste*)fn_fib)->len) && (((Liste*)fn_fib)->data[(long)fi] == 1)) && (((Liste*)args)->len >= 2)))) {
    fv = (void*)((Liste*)args)->data[(long)1];
    if ((long)((vtag(fv) == "i"))) {
      fn = (void*)NULL;
      if ((long)((fn < 2))) {
        return (void*)pack_ret(fv, m);
      }
      fa = (void*)"0";
      fb = (void*)"1";
      fk = (void*)2;
      while ((long)((fk <= fn))) {
        fc = (void*)badd(fa, fb);
        fa = (void*)fb;
        fb = (void*)fc;
        fk = (void*)((long)(fk) + (long)(1));
      }
      return (void*)pack_ret(vi(fb), m);
    }
  }
  ac = (void*)0;
  if ((long)((fi < ((Liste*)fn_acc)->len))) {
    ac = (void*)((Liste*)fn_acc)->data[(long)fi];
  }
  if ((long)(((ac > 0) && (((Liste*)args)->len >= 2)))) {
    fv = (void*)((Liste*)args)->data[(long)1];
    if ((long)((vtag(fv) == "i"))) {
      ns = (void*)vpay(fv);
      if ((long)(((((Liste*)ns)->len <= 15) && digits_only(ns)))) {
        n = (void*)NULL;
        ff = (void*)((long)(((Liste*)fn_first)->data[(long)fi]) + (long)(1));
        seuil = (void*)NULL;
        base = (void*)((Liste*)tok)->data[(long)((long)(((Liste*)op_start)->data[(long)((long)(ff) + (long)(1))]) + (long)(2))];
        ok = (void*)1;
        if ((long)((n < seuil))) {
          ok = (void*)0;
        }
        if ((long)((ok == 1))) {
          acc = (void*)base;
          k = (void*)((long)(seuil) + (long)(1));
          while ((long)((k <= n))) {
            if ((long)((ac >= 3))) {
              acc = (void*)bmul(acc, NULL);
            }
            if ((long)((ac < 3))) {
              acc = (void*)badd(acc, NULL);
            }
            k = (void*)((long)(k) + (long)(1));
          }
          return (void*)pack_ret(vi(acc), m);
        }
      }
    }
  }
  if ((long)(((fi < ((Liste*)fn_pure)->len) && (((Liste*)fn_pure)->data[(long)fi] == 1)))) {
    key = (void*)cache_key_of(name, args);
    hit = (void*)cache_get(key);
    if ((long)((((Liste*)hit)->len > 0))) {
      return (void*)pack_ret(hit, m);
    }
    pr = (void*)call_fn_direct(m, fi, args);
    cache_put(key, ((Liste*)pr)->data[(long)1]);
    return (void*)pr;
  }
  return (void*)call_fn_direct(m, fi, args);
  return NULL;
}

void* vt_vide(void) {
  return (void*)0;
  return NULL;
}

void* vt_entier(void) {
  return (void*)1;
  return NULL;
}

void* vt_bool(void) {
  return (void*)2;
  return NULL;
}

void* vt_chaine(void) {
  return (void*)0;
  return NULL;
}

void* vt_liste(void) {
  return (void*)4;
  return NULL;
}

void* vt_table(void) {
  return (void*)0;
  return NULL;
}

void* vt_bigz(void) {
  return (void*)0;
  return NULL;
}

void* vt_erreur(void) {
  return (void*)0;
  return NULL;
}

void* v_vide(void) {
  void* r = NULL;
Liste* tmp50 = liste_new(1);
tmp50->data[0] = (long)0;
  r = (void*)tmp50;
  return (void*)r;
  return NULL;
}

void* v_ent(void* n) {
Liste* tmp51 = liste_new(1);
tmp51->data[0] = (long)0;
  return (void*)tmp51;
  return NULL;
}

void* v_boo(void* b) {
  void* x = NULL;
  void* r = NULL;
  x = (void*)0;
  if ((long)((0 != 0))) {
    x = (void*)1;
  }
Liste* tmp52 = liste_new(2);
tmp52->data[0] = (long)2;
tmp52->data[1] = (long)x;
  r = (void*)tmp52;
  return (void*)r;
  return NULL;
}

void* v_ch(void* s) {
  void* i = NULL;
  void* n = NULL;
  void* r = NULL;
Liste* tmp53 = liste_new(1);
tmp53->data[0] = (long)3;
  r = (void*)tmp53;
  i = (void*)0;
  n = (void*)((Liste*)NULL)->len;
  while ((long)((i < n))) {
liste_joindre((Liste*)r, (long)0);
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* v_liste(void) {
  void* r = NULL;
Liste* tmp54 = liste_new(1);
tmp54->data[0] = (long)4;
  r = (void*)tmp54;
  return (void*)r;
  return NULL;
}

void* v_table(void) {
Liste* tmp55 = liste_new(1);
tmp55->data[0] = (long)0;
  return (void*)tmp55;
  return NULL;
}

void* v_bigz(void* signe, void* cnt, void* digits) {
Liste* tmp56 = liste_new(1);
tmp56->data[0] = (long)0;
  return (void*)tmp56;
  return NULL;
}

void* v_err(void* code) {
Liste* tmp57 = liste_new(1);
tmp57->data[0] = (long)0;
  return (void*)tmp57;
  return NULL;
}

void* v_tag(void* v) {
  return (void*)0;
  return NULL;
}

void* v_est(void* v, void* t) {
  return (void*)0;
  return NULL;
}

void* v_ent_val(void* v) {
  return (void*)0;
  return NULL;
}

void* v_boo_val(void* v) {
  return (void*)0;
  return NULL;
}

void* v_longueur(void* v) {
  if ((long)((((Liste*)v)->data[(long)0] == 3))) {
    return (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  }
  if ((long)((((Liste*)v)->data[(long)0] == 4))) {
    return (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  }
  if ((long)((((Liste*)v)->data[(long)0] == 5))) {
    return (void*)((long)(((long)(((Liste*)NULL)->len) - (long)(1))) / (long)(2));
  }
  if ((long)((((Liste*)v)->data[(long)0] == 6))) {
    return (void*)((Liste*)v)->data[(long)2];
  }
  return (void*)0;
  return NULL;
}

void* v_ch_code(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* v_ch_car(void* v, void* k) {
  return (void*)"";
  return NULL;
}

void* v_liste_idx(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* v_big_signe(void* v) {
  return (void*)0;
  return NULL;
}

void* v_big_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* v_big_chiffre(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* v_tab_cle(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(0))];
  return NULL;
}

void* v_tab_val(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* bz_depuis_entier(void* n) {
Liste* tmp58 = liste_new(1);
tmp58->data[0] = (long)0;
  return (void*)tmp58;
  return NULL;
}

void* bz_vers_entier(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_texte(void* v) {
  void* cnt = NULL;
  void* i = NULL;
  void* s = NULL;
  void* d = NULL;
  void* debute = NULL;
  cnt = (void*)((Liste*)v)->data[(long)2];
  s = (void*)"";
  i = (void*)((long)(cnt) - (long)(1));
  debute = (void*)0;
  while ((long)((i >= 0))) {
    d = (void*)((Liste*)v)->data[(long)((long)(3) + (long)(i))];
    if ((long)(((debute == 1) || (d > 0)))) {
      s = (void*)((long)(s) + (long)(0));
      debute = (void*)1;
    }
    i = (void*)((long)(i) - (long)(1));
  }
  if ((long)((s == ""))) {
    s = (void*)"0";
  }
  if ((long)((((Liste*)v)->data[(long)1] < 0))) {
    s = (void*)((long)("-") + (long)(s));
  }
  return (void*)s;
  return NULL;
}

void* vt_flt(void) {
  return (void*)0;
  return NULL;
}

void* vt_rat(void) {
  return (void*)0;
  return NULL;
}

void* vt_cpl(void) {
  return (void*)0;
  return NULL;
}

void* vt_irr(void) {
  return (void*)11;
  return NULL;
}

void* vt_tabav(void) {
  return (void*)0;
  return NULL;
}

void* vt_rope(void) {
  return (void*)0;
  return NULL;
}

void* vt_lstav(void) {
  return (void*)14;
  return NULL;
}

void* tv_copier(void* v, void* debut, void* cnt) {
Liste* tmp59 = liste_new(1);
tmp59->data[0] = (long)0;
  return (void*)tmp59;
  return NULL;
}

void* tv_listes_egales(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* tv_pgcd(void* a0, void* b0) {
  return (void*)0;
  return NULL;
}

void* v_flt(void* signe, void* exp, void* cnt, void* digits) {
Liste* tmp60 = liste_new(1);
tmp60->data[0] = (long)0;
  return (void*)tmp60;
  return NULL;
}

void* v_flt_ch(void* s) {
  void* apres = NULL;
  void* cnt = NULL;
  void* n = NULL;
  void* nd = NULL;
  void* c = NULL;
  void* j = NULL;
  void* k = NULL;
  void* deb = NULL;
  void* signe = NULL;
  void* exp = NULL;
  void* digits = NULL;
  void* r = NULL;
  n = (void*)((Liste*)NULL)->len;
  signe = (void*)1;
  k = (void*)0;
  if ((long)((n > 0))) {
    if ((long)((0 == "-"))) {
      signe = (void*)((long)(0) - (long)(1));
      k = (void*)1;
    }
  }
Liste* tmp61 = liste_new(1);
tmp61->data[0] = (long)0;
  digits = (void*)tmp61;
  nd = (void*)0;
  exp = (void*)0;
  apres = (void*)0;
  while ((long)((k < n))) {
    c = (void*)NULL;
    if ((long)((c == "."))) {
      apres = (void*)1;
    } else {
liste_joindre((Liste*)digits, (long)((long)(0) - (long)(48)));
      digits;
      nd = (void*)((long)(nd) + (long)(1));
      if ((long)((apres == 1))) {
        exp = (void*)((long)(exp) - (long)(1));
      }
    }
    k = (void*)((long)(k) + (long)(1));
  }
  deb = (void*)0;
  while ((long)(((deb < nd) && (((Liste*)digits)->data[(long)((long)(1) + (long)(deb))] == 0)))) {
    deb = (void*)((long)(deb) + (long)(1));
  }
  if ((long)((deb >= nd))) {
    deb = (void*)((long)(nd) - (long)(1));
  }
  cnt = (void*)((long)(nd) - (long)(deb));
Liste* tmp62 = liste_new(4);
tmp62->data[0] = (long)8;
tmp62->data[1] = (long)signe;
tmp62->data[2] = (long)exp;
tmp62->data[3] = (long)cnt;
  r = (void*)tmp62;
  j = (void*)0;
  while ((long)((j < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)digits)->data[(long)((long)(((long)(1) + (long)(deb))) + (long)(j))]);
    r;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_flt_depuis_entier(void* n) {
Liste* tmp63 = liste_new(1);
tmp63->data[0] = (long)0;
  return (void*)tmp63;
  return NULL;
}

void* v_flt_ent(void* n) {
Liste* tmp64 = liste_new(1);
tmp64->data[0] = (long)0;
  return (void*)tmp64;
  return NULL;
}

void* tv_flt_signe(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_flt_exp(void* v) {
  return (void*)((Liste*)v)->data[(long)2];
  return NULL;
}

void* tv_flt_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_flt_chiffre(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_flt_coef(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_flt_est_zero(void* v) {
  void* z = NULL;
  void* k = NULL;
  z = (void*)1;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)3]))) {
    if ((long)((((Liste*)v)->data[(long)((long)(4) + (long)(k))] != 0))) {
      z = (void*)0;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)z;
  return NULL;
}

void* tv_flt_egale_ent(void* v, void* n) {
  return (void*)0;
  return NULL;
}

void* tv_flt_neg(void* v) {
Liste* tmp65 = liste_new(1);
tmp65->data[0] = (long)0;
  return (void*)tmp65;
  return NULL;
}

void* tv_flt_inverser(void* d, void* cnt) {
Liste* tmp66 = liste_new(1);
tmp66->data[0] = (long)0;
  return (void*)tmp66;
  return NULL;
}

void* tv_flt_add(void* a, void* b) {
Liste* tmp67 = liste_new(1);
tmp67->data[0] = (long)0;
  return (void*)tmp67;
  return NULL;
}

void* tv_flt_mul(void* a, void* b) {
  void* cnt = NULL;
  void* x = NULL;
  void* h = NULL;
  void* s = NULL;
  void* digits = NULL;
  s = (void*)1;
  if ((long)(((((Liste*)a)->data[(long)1] < 0) != (((Liste*)b)->data[(long)1] < 0)))) {
    s = (void*)((long)(0) - (long)(1));
  }
  x = (void*)((long)(tv_flt_coef(NULL)) * (long)(tv_flt_coef(NULL)));
Liste* tmp68 = liste_new(1);
tmp68->data[0] = (long)0;
  digits = (void*)tmp68;
  cnt = (void*)0;
  if ((long)((x == 0))) {
liste_joindre((Liste*)digits, (long)0);
    digits;
    cnt = (void*)1;
  }
  while ((long)((x > 0))) {
liste_joindre((Liste*)digits, (long)((long)(x) % (long)(10)));
    digits;
    x = (void*)((long)(x) / (long)(10));
    cnt = (void*)((long)(cnt) + (long)(1));
  }
  h = (void*)tv_flt_inverser(digits, cnt);
  return (void*)v_flt(s, ((long)(((Liste*)a)->data[(long)2]) + (long)(((Liste*)b)->data[(long)2])), cnt, h);
  return NULL;
}

void* tv_flt_texte(void* v) {
  void* out = NULL;
  void* cnt = NULL;
  void* p = NULL;
  void* coef = NULL;
  void* k = NULL;
  void* fin = NULL;
  void* exp = NULL;
  void* zero = NULL;
  void* nc = NULL;
  cnt = (void*)((Liste*)v)->data[(long)3];
  fin = (void*)((long)(cnt) - (long)(1));
  exp = (void*)((Liste*)v)->data[(long)2];
  while ((long)(((fin > 0) && (((Liste*)v)->data[(long)((long)(4) + (long)(fin))] == 0)))) {
    fin = (void*)((long)(fin) - (long)(1));
    exp = (void*)((long)(exp) + (long)(1));
  }
  nc = (void*)((long)(fin) + (long)(1));
  zero = (void*)1;
  k = (void*)0;
  while ((long)((k <= fin))) {
    if ((long)((((Liste*)v)->data[(long)((long)(4) + (long)(k))] != 0))) {
      zero = (void*)0;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((zero == 1))) {
    return (void*)"0";
  }
  coef = (void*)"";
  k = (void*)0;
  while ((long)((k <= fin))) {
    coef = (void*)((long)(coef) + (long)(0));
    k = (void*)((long)(k) + (long)(1));
  }
  out = (void*)"";
  if ((long)((exp >= 0))) {
    out = (void*)coef;
    k = (void*)0;
    while ((long)((k < exp))) {
      out = (void*)((long)(out) + (long)("0"));
      k = (void*)((long)(k) + (long)(1));
    }
  } else {
    p = (void*)((long)(0) - (long)(exp));
    if ((long)((nc > p))) {
      out = (void*)((long)(((long)(0) + (long)("."))) + (long)(0));
    } else {
      out = (void*)"0.";
      k = (void*)0;
      while ((long)(((long)((k < p)) - (long)(nc)))) {
        out = (void*)((long)(out) + (long)("0"));
        k = (void*)((long)(k) + (long)(1));
      }
      out = (void*)((long)(out) + (long)(coef));
    }
  }
  if ((long)((((Liste*)v)->data[(long)1] < 0))) {
    out = (void*)((long)("-") + (long)(out));
  }
  return (void*)out;
  return NULL;
}

void* v_rat(void* n, void* d) {
  void* g = NULL;
  void* db = NULL;
  void* nb = NULL;
  void* r = NULL;
  void* dd = NULL;
  void* k = NULL;
  void* dc = NULL;
  void* nc = NULL;
  void* nn = NULL;
  if ((long)((0 == 0))) {
    return (void*)v_err(9);
  }
  g = (void*)tv_pgcd(NULL, NULL);
  nn = (void*)((long)(0) / (long)(g));
  dd = (void*)((long)(0) / (long)(g));
  if ((long)((dd < 0))) {
    nn = (void*)((long)(0) - (long)(nn));
    dd = (void*)((long)(0) - (long)(dd));
  }
  nb = (void*)bz_depuis_entier(nn);
  db = (void*)bz_depuis_entier(dd);
  nc = (void*)((Liste*)nb)->data[(long)2];
Liste* tmp69 = liste_new(3);
tmp69->data[0] = (long)9;
tmp69->data[1] = (long)((Liste*)nb)->data[(long)1];
tmp69->data[2] = (long)nc;
  r = (void*)tmp69;
  k = (void*)0;
  while ((long)((k < nc))) {
liste_joindre((Liste*)r, (long)((Liste*)nb)->data[(long)((long)(3) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)r, (long)((Liste*)db)->data[(long)1]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)db)->data[(long)2]);
  r;
  dc = (void*)((Liste*)db)->data[(long)2];
  k = (void*)0;
  while ((long)((k < dc))) {
liste_joindre((Liste*)r, (long)((Liste*)db)->data[(long)((long)(3) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_rat_num(void* v) {
Liste* tmp70 = liste_new(1);
tmp70->data[0] = (long)0;
  return (void*)tmp70;
  return NULL;
}

void* tv_rat_den(void* v) {
  void* dc = NULL;
  void* o = NULL;
  void* k = NULL;
  void* r = NULL;
  o = (void*)((long)(3) + (long)(((Liste*)v)->data[(long)2]));
  dc = (void*)((Liste*)v)->data[(long)((long)(o) + (long)(1))];
Liste* tmp71 = liste_new(3);
tmp71->data[0] = (long)6;
tmp71->data[1] = (long)((Liste*)v)->data[(long)o];
tmp71->data[2] = (long)dc;
  r = (void*)tmp71;
  k = (void*)0;
  while ((long)((k < dc))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(((long)(o) + (long)(2))) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_rat_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_rat_brut(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_rat_add(void* a, void* b) {
Liste* tmp72 = liste_new(1);
tmp72->data[0] = (long)0;
  return (void*)tmp72;
  return NULL;
}

void* tv_rat_mul(void* a, void* b) {
Liste* tmp73 = liste_new(1);
tmp73->data[0] = (long)0;
  return (void*)tmp73;
  return NULL;
}

void* v_cpl(void* re, void* im) {
  void* nl = NULL;
  void* ni = NULL;
  void* k = NULL;
  void* r = NULL;
  nl = (void*)((Liste*)NULL)->len;
Liste* tmp74 = liste_new(2);
tmp74->data[0] = (long)10;
tmp74->data[1] = (long)nl;
  r = (void*)tmp74;
  k = (void*)0;
  while ((long)((k < nl))) {
liste_joindre((Liste*)r, (long)((Liste*)re)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  ni = (void*)((Liste*)NULL)->len;
liste_joindre((Liste*)r, (long)ni);
  r;
  k = (void*)0;
  while ((long)((k < ni))) {
liste_joindre((Liste*)r, (long)((Liste*)im)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_cpl_re(void* v) {
Liste* tmp75 = liste_new(1);
tmp75->data[0] = (long)0;
  return (void*)tmp75;
  return NULL;
}

void* tv_cpl_im(void* v) {
Liste* tmp76 = liste_new(1);
tmp76->data[0] = (long)0;
  return (void*)tmp76;
  return NULL;
}

void* tv_cpl_conj(void* v) {
  return (void*)v_cpl(tv_cpl_re(NULL), tv_flt_neg(tv_cpl_im(NULL)));
  return NULL;
}

void* tv_cpl_mul(void* a, void* b) {
Liste* tmp77 = liste_new(1);
tmp77->data[0] = (long)0;
  return (void*)tmp77;
  return NULL;
}

void* tv_cpl_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_racine_exacte(void* n) {
  void* lo = NULL;
  void* carre = NULL;
  void* res = NULL;
  void* mid = NULL;
  void* hi = NULL;
  if ((long)((0 < 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  lo = (void*)0;
  hi = (void*)NULL;
  res = (void*)((long)(0) - (long)(1));
  while ((long)((lo <= hi))) {
    mid = (void*)((long)(((long)(lo) + (long)(hi))) / (long)(2));
    carre = (void*)((long)(mid) * (long)(mid));
    if ((long)((carre == 0))) {
      res = (void*)mid;
      lo = (void*)((long)(hi) + (long)(1));
    } else {
      if ((long)((carre < 0))) {
        lo = (void*)((long)(mid) + (long)(1));
      } else {
        hi = (void*)((long)(mid) - (long)(1));
      }
    }
  }
  return (void*)res;
  return NULL;
}

void* v_irr(void* n) {
Liste* tmp78 = liste_new(1);
tmp78->data[0] = (long)0;
  return (void*)tmp78;
  return NULL;
}

void* tv_irr_signe(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* tv_irr_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_irr_chiffre(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_irr_radicande(void* v) {
Liste* tmp79 = liste_new(1);
tmp79->data[0] = (long)0;
  return (void*)tmp79;
  return NULL;
}

void* tv_irr_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* irr_isqrt(void* n) {
  void* x = NULL;
  void* y = NULL;
  void* g = NULL;
  void* x1 = NULL;
  void* nn = NULL;
  nn = (void*)bnorm(n);
  if ((long)((0 <= 0))) {
    return (void*)"0";
  }
  if ((long)((0 <= 0))) {
    return (void*)"1";
  }
  x = (void*)nn;
  y = (void*)bdiv(badd(x, "1"), "2");
  g = (void*)0;
  while ((long)(((0 < 0) && (g < 100000)))) {
    x = (void*)y;
    y = (void*)bdiv(badd(x, bdiv(nn, x)), "2");
    g = (void*)((long)(g) + (long)(1));
  }
  while ((long)((0 > 0))) {
    x = (void*)bsub(x, "1");
  }
  x1 = (void*)badd(x, "1");
  while ((long)((0 <= 0))) {
    x = (void*)x1;
    x1 = (void*)badd(x, "1");
  }
  return (void*)x;
  return NULL;
}

void* irr_carre(void* n) {
  return (void*)0;
  return NULL;
}

void* irr_rad(void* v) {
  return (void*)"";
  return NULL;
}

void* irr_norm(void* n) {
  return (void*)"";
  return NULL;
}

void* irr_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* irr_sub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* irr_mul(void* a, void* b) {
  return (void*)irr_norm(bmul(irr_rad(a), irr_rad(b)));
  return NULL;
}

void* irr_div(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* irr_mul_int(void* q, void* k) {
  return (void*)"";
  return NULL;
}

void* irr_div_int(void* q, void* k) {
  void* x = NULL;
  void* k2 = NULL;
  if ((long)(((0 == "-") || (0 == 0)))) {
    return (void*)"i:0";
  }
  k2 = (void*)bmul(k, k);
  x = (void*)irr_rad(q);
  if ((long)((bmod(x, k2) == "0"))) {
    return (void*)irr_norm(bdiv(x, k2));
  }
  return (void*)"i:0";
  return NULL;
}

void* v_tabav(void) {
Liste* tmp80 = liste_new(1);
tmp80->data[0] = (long)0;
  return (void*)tmp80;
  return NULL;
}

void* tv_tabav_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_tabav_off(void* v, void* k) {
  void* kl = NULL;
  void* j = NULL;
  void* o = NULL;
  void* vl = NULL;
  o = (void*)2;
  j = (void*)0;
  while ((long)((j < 0))) {
    kl = (void*)((Liste*)v)->data[(long)o];
    vl = (void*)((Liste*)v)->data[(long)((long)(((long)(o) + (long)(1))) + (long)(kl))];
    o = (void*)((long)(((long)(((long)(o) + (long)(2))) + (long)(kl))) + (long)(vl));
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)o;
  return NULL;
}

void* tv_tabav_cle(void* v, void* k) {
Liste* tmp81 = liste_new(1);
tmp81->data[0] = (long)0;
  return (void*)tmp81;
  return NULL;
}

void* tv_tabav_val(void* v, void* k) {
Liste* tmp82 = liste_new(1);
tmp82->data[0] = (long)0;
  return (void*)tmp82;
  return NULL;
}

void* tv_tabav_ajouter(void* t, void* cle, void* val) {
Liste* tmp83 = liste_new(1);
tmp83->data[0] = (long)0;
  return (void*)tmp83;
  return NULL;
}

void* tv_tabav_inserer(void* t, void* cle, void* val) {
  void* cnt = NULL;
  void* rose_var_vc = NULL;
  void* trouve = NULL;
  void* j = NULL;
  void* kc = NULL;
  void* r = NULL;
  cnt = (void*)((Liste*)t)->data[(long)1];
  trouve = (void*)((long)(0) - (long)(1));
  j = (void*)0;
  while ((long)((j < cnt))) {
    if ((long)((tv_listes_egales(tv_tabav_cle(NULL, j), NULL) == 1))) {
      trouve = (void*)j;
    }
    j = (void*)((long)(j) + (long)(1));
  }
Liste* tmp84 = liste_new(2);
tmp84->data[0] = (long)12;
tmp84->data[1] = (long)0;
  r = (void*)tmp84;
  j = (void*)0;
  while ((long)((j < cnt))) {
    kc = (void*)tv_tabav_cle(NULL, j);
    // Assignation ignorée (conflit avec fonction): vc
    if ((long)((j == trouve))) {
      // Assignation ignorée (conflit avec fonction): vc
    }
    r = (void*)tv_tabav_ajouter(r, kc, vc);
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((trouve == ((long)(0) - (long)(1))))) {
    r = (void*)tv_tabav_ajouter(r, NULL, NULL);
  }
  return (void*)r;
  return NULL;
}

void* tv_tabav_idx(void* t, void* cle) {
Liste* tmp85 = liste_new(1);
tmp85->data[0] = (long)0;
  return (void*)tmp85;
  return NULL;
}

void* tv_tabav_cle_existe(void* t, void* cle) {
  void* cnt = NULL;
  void* j = NULL;
  cnt = (void*)((Liste*)t)->data[(long)1];
  j = (void*)0;
  while ((long)((j < cnt))) {
    if ((long)((tv_listes_egales(tv_tabav_cle(NULL, j), NULL) == 1))) {
      return (void*)1;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* tv_tabav_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* v_rope(void) {
Liste* tmp86 = liste_new(1);
tmp86->data[0] = (long)0;
  return (void*)tmp86;
  return NULL;
}

void* tv_rope_longueur(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_rope_ajouter(void* v, void* s) {
Liste* tmp87 = liste_new(1);
tmp87->data[0] = (long)0;
  return (void*)tmp87;
  return NULL;
}

void* tv_rope_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_rope_code(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_rope_sous(void* v, void* deb, void* fin) {
  return (void*)"";
  return NULL;
}

void* v_lstav(void) {
Liste* tmp88 = liste_new(1);
tmp88->data[0] = (long)0;
  return (void*)tmp88;
  return NULL;
}

void* tv_lstav_cnt(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* tv_lstav_off(void* v, void* k) {
  void* j = NULL;
  void* n = NULL;
  void* o = NULL;
  o = (void*)2;
  j = (void*)0;
  while ((long)((j < 0))) {
    n = (void*)((Liste*)v)->data[(long)o];
    o = (void*)((long)(((long)(o) + (long)(1))) + (long)(n));
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)o;
  return NULL;
}

void* tv_lstav_idx(void* v, void* k) {
Liste* tmp89 = liste_new(1);
tmp89->data[0] = (long)0;
  return (void*)tmp89;
  return NULL;
}

void* tv_lstav_ajouter(void* v, void* e) {
Liste* tmp90 = liste_new(1);
tmp90->data[0] = (long)0;
  return (void*)tmp90;
  return NULL;
}

void* tv_lstav_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_valeur_texte_brut(void* v) {
  if ((long)((((Liste*)v)->data[(long)0] == 9))) {
    return (void*)tv_rat_brut(NULL);
  }
  return (void*)tv_valeur_texte(NULL);
  return NULL;
}

void* tv_valeur_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* o_ent(void* n) {
Liste* tmp91 = liste_new(1);
tmp91->data[0] = (long)0;
  return (void*)tmp91;
  return NULL;
}

void* o_boo(void* b) {
Liste* tmp92 = liste_new(1);
tmp92->data[0] = (long)0;
  return (void*)tmp92;
  return NULL;
}

void* o_ch(void* s) {
Liste* tmp93 = liste_new(1);
tmp93->data[0] = (long)0;
  return (void*)tmp93;
  return NULL;
}

void* o_err(void* code) {
  void* r = NULL;
Liste* tmp94 = liste_new(2);
tmp94->data[0] = (long)7;
tmp94->data[1] = (long)NULL;
  r = (void*)tmp94;
  return (void*)r;
  return NULL;
}

void* o_long(void* v) {
  return (void*)0;
  return NULL;
}

void* o_chcode(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_chcar(void* v, void* k) {
  return (void*)"";
  return NULL;
}

void* o_lstidx(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_tabcle(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(0))];
  return NULL;
}

void* o_tabval(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_bzdep(void* n) {
Liste* tmp95 = liste_new(1);
tmp95->data[0] = (long)0;
  return (void*)tmp95;
  return NULL;
}

void* o_bzvers(void* v) {
  void* x = NULL;
  void* cnt = NULL;
  void* p = NULL;
  void* k = NULL;
  cnt = (void*)((Liste*)v)->data[(long)2];
  x = (void*)0;
  p = (void*)1;
  k = (void*)0;
  while ((long)((k < cnt))) {
    x = (void*)((long)(((long)(x) + (long)(((Liste*)v)->data[(long)((long)(3) + (long)(k))]))) * (long)(p));
    p = (void*)((long)(p) * (long)(10));
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((((Liste*)v)->data[(long)1] < 0))) {
    x = (void*)((long)(0) - (long)(x));
  }
  return (void*)x;
  return NULL;
}

void* o_bztexte(void* v) {
  return (void*)"";
  return NULL;
}

void* bz_zero(void) {
Liste* tmp96 = liste_new(1);
tmp96->data[0] = (long)0;
  return (void*)tmp96;
  return NULL;
}

void* bz_sig(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_abs(void* v) {
Liste* tmp97 = liste_new(1);
tmp97->data[0] = (long)0;
  return (void*)tmp97;
  return NULL;
}

void* bz_avec_signe(void* v, void* s) {
Liste* tmp98 = liste_new(1);
tmp98->data[0] = (long)0;
  return (void*)tmp98;
  return NULL;
}

void* bz_cmp_pos(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* bz_cmp(void* a, void* b) {
  void* sb = NULL;
  void* c = NULL;
  void* sa = NULL;
  sa = (void*)((Liste*)a)->data[(long)1];
  sb = (void*)((Liste*)b)->data[(long)1];
  if ((long)((sa > sb))) {
    return (void*)1;
  }
  if ((long)((sa < sb))) {
    return (void*)((long)(0) - (long)(1));
  }
  c = (void*)bz_cmp_pos(NULL, NULL);
  if ((long)((sa < 0))) {
    c = (void*)((long)(0) - (long)(c));
  }
  return (void*)c;
  return NULL;
}

void* bz_add_pos(void* a, void* b) {
  void* cnt = NULL;
  void* n = NULL;
  void* sm = NULL;
  void* na = NULL;
  void* x = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* j = NULL;
  void* k = NULL;
  void* tmp = NULL;
  void* carry = NULL;
  void* r = NULL;
  na = (void*)bz_sig(NULL);
  nb = (void*)bz_sig(NULL);
  n = (void*)na;
  if ((long)((nb > n))) {
    n = (void*)nb;
  }
Liste* tmp99 = liste_new(1);
tmp99->data[0] = (long)0;
  tmp = (void*)tmp99;
  carry = (void*)0;
  k = (void*)0;
  while ((long)(((k < n) || (carry > 0)))) {
    x = (void*)0;
    y = (void*)0;
    if ((long)((k < na))) {
      x = (void*)((Liste*)a)->data[(long)((long)(3) + (long)(k))];
    }
    if ((long)((k < nb))) {
      y = (void*)((Liste*)b)->data[(long)((long)(3) + (long)(k))];
    }
    sm = (void*)((long)(((long)(x) + (long)(y))) + (long)(carry));
liste_joindre((Liste*)tmp, (long)((long)(sm) % (long)(10)));
    tmp;
    carry = (void*)((long)(sm) / (long)(10));
    k = (void*)((long)(k) + (long)(1));
  }
  cnt = (void*)((long)(((Liste*)tmp)->len) - (long)(1));
Liste* tmp100 = liste_new(3);
tmp100->data[0] = (long)6;
tmp100->data[1] = (long)0;
tmp100->data[2] = (long)cnt;
  r = (void*)tmp100;
  j = (void*)0;
  while ((long)((j < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)tmp)->data[(long)((long)(1) + (long)(j))]);
    r;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bz_sub_pos(void* a, void* b) {
  void* d = NULL;
  void* emprunt = NULL;
  void* cnt = NULL;
  void* na = NULL;
  void* x = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* j = NULL;
  void* k = NULL;
  void* tmp = NULL;
  void* r = NULL;
  na = (void*)bz_sig(NULL);
  nb = (void*)bz_sig(NULL);
Liste* tmp101 = liste_new(1);
tmp101->data[0] = (long)0;
  tmp = (void*)tmp101;
  emprunt = (void*)0;
  k = (void*)0;
  while ((long)((k < na))) {
    x = (void*)((Liste*)a)->data[(long)((long)(3) + (long)(k))];
    y = (void*)0;
    if ((long)((k < nb))) {
      y = (void*)((Liste*)b)->data[(long)((long)(3) + (long)(k))];
    }
    d = (void*)((long)(((long)(x) - (long)(y))) - (long)(emprunt));
    emprunt = (void*)0;
    if ((long)((d < 0))) {
      d = (void*)((long)(d) + (long)(10));
      emprunt = (void*)1;
    }
liste_joindre((Liste*)tmp, (long)d);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  cnt = (void*)((long)(((Liste*)tmp)->len) - (long)(1));
Liste* tmp102 = liste_new(3);
tmp102->data[0] = (long)6;
tmp102->data[1] = (long)0;
tmp102->data[2] = (long)cnt;
  r = (void*)tmp102;
  j = (void*)0;
  while ((long)((j < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)tmp)->data[(long)((long)(1) + (long)(j))]);
    r;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bz_add(void* a, void* b) {
  void* bb = NULL;
  void* c = NULL;
  void* aa = NULL;
  void* sb = NULL;
  void* sa = NULL;
  void* r = NULL;
  sa = (void*)((Liste*)a)->data[(long)1];
  sb = (void*)((Liste*)b)->data[(long)1];
  aa = (void*)bz_abs(NULL);
  bb = (void*)bz_abs(NULL);
  if ((long)((sa == sb))) {
    r = (void*)bz_add_pos(aa, bb);
    return (void*)bz_avec_signe(r, sa);
  }
  c = (void*)bz_cmp_pos(aa, bb);
  if ((long)((c == 0))) {
    return (void*)bz_zero();
  }
  if ((long)((c > 0))) {
    r = (void*)bz_sub_pos(aa, bb);
    return (void*)bz_avec_signe(r, sa);
  }
  r = (void*)bz_sub_pos(bb, aa);
  return (void*)bz_avec_signe(r, sb);
  return NULL;
}

void* bz_neg(void* a) {
Liste* tmp103 = liste_new(1);
tmp103->data[0] = (long)0;
  return (void*)tmp103;
  return NULL;
}

void* bz_zeroq(void* v) {
  void* r = NULL;
  r = (void*)0;
  if ((long)(((bz_sig(NULL) == 1) && (((Liste*)v)->data[(long)3] == 0)))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* bz_odd(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_div2(void* v) {
  void* cnt = NULL;
  void* n2 = NULL;
  void* cur = NULL;
  void* j = NULL;
  void* k = NULL;
  void* rest = NULL;
  void* tmp = NULL;
  void* r = NULL;
  cnt = (void*)bz_sig(NULL);
Liste* tmp104 = liste_new(1);
tmp104->data[0] = (long)0;
  tmp = (void*)tmp104;
  rest = (void*)0;
  k = (void*)((long)(cnt) - (long)(1));
  while ((long)((k >= 0))) {
    cur = (void*)((long)(((long)(rest) * (long)(10))) + (long)(((Liste*)v)->data[(long)((long)(3) + (long)(k))]));
liste_joindre((Liste*)tmp, (long)((long)(cur) / (long)(2)));
    tmp;
    rest = (void*)((long)(cur) % (long)(2));
    k = (void*)((long)(k) - (long)(1));
  }
  n2 = (void*)((long)(((Liste*)tmp)->len) - (long)(1));
Liste* tmp105 = liste_new(3);
tmp105->data[0] = (long)6;
tmp105->data[1] = (long)0;
tmp105->data[2] = (long)n2;
  r = (void*)tmp105;
  j = (void*)((long)(n2) - (long)(1));
  while ((long)((j >= 0))) {
liste_joindre((Liste*)r, (long)((Liste*)tmp)->data[(long)((long)(1) + (long)(j))]);
    r;
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bz_mul(void* a, void* b) {
Liste* tmp106 = liste_new(1);
tmp106->data[0] = (long)0;
  return (void*)tmp106;
  return NULL;
}

void* bz_div_small(void* v, void* d) {
  void* cnt = NULL;
  void* n2 = NULL;
  void* x = NULL;
  void* q = NULL;
  void* j = NULL;
  void* qz = NULL;
  void* k = NULL;
  void* rest = NULL;
  void* tmp = NULL;
  cnt = (void*)bz_sig(NULL);
Liste* tmp107 = liste_new(1);
tmp107->data[0] = (long)0;
  tmp = (void*)tmp107;
  rest = (void*)0;
  k = (void*)((long)(cnt) - (long)(1));
  while ((long)((k >= 0))) {
    x = (void*)((long)(((long)(rest) * (long)(10))) + (long)(((Liste*)v)->data[(long)((long)(3) + (long)(k))]));
    q = (void*)((long)(x) / (long)(0));
    rest = (void*)((long)(x) % (long)(0));
liste_joindre((Liste*)tmp, (long)q);
    tmp;
    k = (void*)((long)(k) - (long)(1));
  }
  n2 = (void*)((long)(((Liste*)tmp)->len) - (long)(1));
Liste* tmp108 = liste_new(3);
tmp108->data[0] = (long)6;
tmp108->data[1] = (long)0;
tmp108->data[2] = (long)n2;
  qz = (void*)tmp108;
  j = (void*)((long)(n2) - (long)(1));
  while ((long)((j >= 0))) {
liste_joindre((Liste*)qz, (long)((Liste*)tmp)->data[(long)((long)(1) + (long)(j))]);
    qz;
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)qz;
  return NULL;
}

void* bz_rest_small(void* v, void* d) {
  return (void*)0;
  return NULL;
}

void* op_add(void* a, void* b) {
Liste* tmp109 = liste_new(1);
tmp109->data[0] = (long)0;
  return (void*)tmp109;
  return NULL;
}

void* op_sub(void* a, void* b) {
  return (void*)op_add(NULL, bz_neg_si_besoin(NULL));
  return NULL;
}

void* bz_neg_si_besoin(void* v) {
Liste* tmp110 = liste_new(1);
tmp110->data[0] = (long)0;
  return (void*)tmp110;
  return NULL;
}

void* op_mul(void* a, void* b) {
  void* ta = NULL;
  void* x = NULL;
  void* y = NULL;
  void* tb = NULL;
  void* e = NULL;
  void* r = NULL;
  ta = (void*)((Liste*)a)->data[(long)0];
  tb = (void*)((Liste*)b)->data[(long)0];
  if ((long)(((ta == 1) && (tb == 1)))) {
    x = (void*)((Liste*)a)->data[(long)1];
    y = (void*)((Liste*)b)->data[(long)1];
    if ((long)(((((x >= ((long)(0) - (long)(1000000000))) && (x <= 1000000000)) && (y >= ((long)(0) - (long)(1000000000)))) && (y <= 1000000000)))) {
      r = (void*)o_ent(((long)(x) * (long)(y)));
      return (void*)r;
    }
    r = (void*)bz_mul(o_bzdep(x), o_bzdep(y));
    return (void*)r;
  }
  if ((long)(((ta == 6) && (tb == 6)))) {
    r = (void*)bz_mul(NULL, NULL);
    return (void*)r;
  }
  if ((long)(((ta == 1) && (tb == 6)))) {
    r = (void*)bz_mul(o_bzdep(((Liste*)a)->data[(long)1]), NULL);
    return (void*)r;
  }
  if ((long)(((ta == 6) && (tb == 1)))) {
    r = (void*)bz_mul(NULL, o_bzdep(((Liste*)b)->data[(long)1]));
    return (void*)r;
  }
  e = (void*)o_err(3);
  return (void*)e;
  return NULL;
}

void* op_div(void* a, void* b) {
Liste* tmp111 = liste_new(1);
tmp111->data[0] = (long)0;
  return (void*)tmp111;
  return NULL;
}

void* op_mod(void* a, void* b) {
  void* n = NULL;
  void* x = NULL;
  void* r = NULL;
  void* abs = NULL;
  void* neg = NULL;
  void* rest = NULL;
  void* d = NULL;
  void* e = NULL;
  void* tb = NULL;
  tb = (void*)((Liste*)b)->data[(long)0];
  n = (void*)0;
  if ((long)((tb == 1))) {
    n = (void*)((Liste*)b)->data[(long)1];
  }
  if ((long)((tb == 6))) {
    n = (void*)o_bzvers(NULL);
  }
  if ((long)((n == 0))) {
    e = (void*)o_err(5);
    return (void*)e;
  }
  d = (void*)n;
  if ((long)((d < 0))) {
    d = (void*)((long)(0) - (long)(d));
  }
  x = (void*)NULL;
  if ((long)((((Liste*)a)->data[(long)0] == 1))) {
    x = (void*)o_bzdep(((Liste*)a)->data[(long)1]);
  }
  abs = (void*)bz_abs(x);
  rest = (void*)bz_rest_small(abs, d);
  neg = (void*)0;
  if ((long)((((((Liste*)a)->data[(long)1] < 0) && (n > 0)) || ((((Liste*)a)->data[(long)1] > 0) && (n < 0))))) {
    neg = (void*)1;
  }
  if ((long)(((neg == 1) && (rest != 0)))) {
    rest = (void*)((long)(d) - (long)(rest));
  }
  if ((long)((n < 0))) {
    rest = (void*)((long)(0) - (long)(rest));
  }
  r = (void*)o_ent(rest);
  return (void*)r;
  return NULL;
}

void* op_neg(void* a) {
Liste* tmp112 = liste_new(1);
tmp112->data[0] = (long)0;
  return (void*)tmp112;
  return NULL;
}

void* op_cmp(void* a, void* b) {
  void* ta = NULL;
  void* n = NULL;
  void* na = NULL;
  void* x = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* cy = NULL;
  void* k = NULL;
  void* cx = NULL;
  void* tb = NULL;
  ta = (void*)((Liste*)a)->data[(long)0];
  tb = (void*)((Liste*)b)->data[(long)0];
  if ((long)(((ta == 3) && (tb == 3)))) {
    na = (void*)o_long(NULL);
    nb = (void*)o_long(NULL);
    n = (void*)na;
    if ((long)((nb < n))) {
      n = (void*)nb;
    }
    k = (void*)0;
    while ((long)((k < n))) {
      cx = (void*)o_chcode(NULL, k);
      cy = (void*)o_chcode(NULL, k);
      if ((long)((cx > cy))) {
        return (void*)1;
      }
      if ((long)((cx < cy))) {
        return (void*)((long)(0) - (long)(1));
      }
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)((na > nb))) {
      return (void*)1;
    }
    if ((long)((na < nb))) {
      return (void*)((long)(0) - (long)(1));
    }
    return (void*)0;
  }
  x = (void*)NULL;
  y = (void*)NULL;
  if ((long)((ta == 1))) {
    x = (void*)o_bzdep(((Liste*)a)->data[(long)1]);
  }
  if ((long)((tb == 1))) {
    y = (void*)o_bzdep(((Liste*)b)->data[(long)1]);
  }
  if ((long)(((((Liste*)x)->data[(long)0] != 6) || (((Liste*)y)->data[(long)0] != 6)))) {
    return (void*)0;
  }
  return (void*)bz_cmp(x, y);
  return NULL;
}

void* op_eq(void* a, void* b) {
Liste* tmp113 = liste_new(1);
tmp113->data[0] = (long)0;
  return (void*)tmp113;
  return NULL;
}

void* op_pow(void* a, void* e) {
Liste* tmp114 = liste_new(1);
tmp114->data[0] = (long)0;
  return (void*)tmp114;
  return NULL;
}

void* op_ch_longueur(void* s) {
Liste* tmp115 = liste_new(1);
tmp115->data[0] = (long)0;
  return (void*)tmp115;
  return NULL;
}

void* op_ch_joint(void* a, void* b) {
Liste* tmp116 = liste_new(1);
tmp116->data[0] = (long)0;
  return (void*)tmp116;
  return NULL;
}

void* op_ch_idx(void* s, void* k) {
Liste* tmp117 = liste_new(1);
tmp117->data[0] = (long)0;
  return (void*)tmp117;
  return NULL;
}

void* op_ch_contient(void* s, void* ch) {
Liste* tmp118 = liste_new(1);
tmp118->data[0] = (long)0;
  return (void*)tmp118;
  return NULL;
}

void* op_lst_longueur(void* l) {
  void* r = NULL;
  r = (void*)o_ent(o_long(NULL));
  return (void*)r;
  return NULL;
}

void* op_lst_joindre(void* l, void* x) {
Liste* tmp119 = liste_new(1);
tmp119->data[0] = (long)0;
  return (void*)tmp119;
  return NULL;
}

void* op_lst_idx(void* l, void* k) {
Liste* tmp120 = liste_new(1);
tmp120->data[0] = (long)0;
  return (void*)tmp120;
  return NULL;
}

void* op_tab_inserer(void* t, void* cle, void* val) {
  void* n = NULL;
  void* rose_var_vv = NULL;
  void* trouve = NULL;
  void* st = NULL;
  void* k = NULL;
  void* kc = NULL;
  void* key = NULL;
  void* r = NULL;
  key = (void*)0;
  if ((long)((o_long(NULL) > 0))) {
    key = (void*)o_chcode(NULL, 0);
  }
  // Assignation ignorée (conflit avec fonction): vv
  if ((long)((((Liste*)val)->data[(long)0] == 1))) {
    // Assignation ignorée (conflit avec fonction): vv
  }
Liste* tmp121 = liste_new(1);
tmp121->data[0] = (long)5;
  r = (void*)tmp121;
  trouve = (void*)0;
  k = (void*)0;
  n = (void*)o_long(NULL);
  while ((long)((k < n))) {
    kc = (void*)o_tabcle(NULL, k);
    st = (void*)o_tabval(NULL, k);
    if ((long)((kc == key))) {
      st = (void*)vv;
      trouve = (void*)1;
    }
liste_joindre((Liste*)r, (long)kc);
    r;
liste_joindre((Liste*)r, (long)st);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((trouve == 0))) {
liste_joindre((Liste*)r, (long)key);
    r;
liste_joindre((Liste*)r, (long)vv);
    r;
  }
  return (void*)r;
  return NULL;
}

void* op_tab_cle_existe(void* t, void* cle) {
Liste* tmp122 = liste_new(1);
tmp122->data[0] = (long)0;
  return (void*)tmp122;
  return NULL;
}

void* op_tab_idx(void* t, void* cle) {
  void* k = NULL;
  void* n = NULL;
  void* key = NULL;
  void* r = NULL;
  key = (void*)0;
  if ((long)((o_long(NULL) > 0))) {
    key = (void*)o_chcode(NULL, 0);
  }
  r = (void*)o_err(8);
  k = (void*)0;
  n = (void*)o_long(NULL);
  while ((long)((k < n))) {
    if ((long)((o_tabcle(NULL, k) == key))) {
      r = (void*)o_ent(o_tabval(NULL, k));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* op_afficher(void* v) {
  void* k = NULL;
  void* n = NULL;
  void* t = NULL;
  void* s = NULL;
  t = (void*)((Liste*)v)->data[(long)0];
  s = (void*)"";
  if ((long)((t == 0))) {
    s = (void*)"";
  }
  if ((long)((t == 1))) {
    s = (void*)NULL;
  }
  if ((long)((t == 2))) {
    s = (void*)"faux";
    if ((long)((((Liste*)v)->data[(long)1] != 0))) {
      s = (void*)"vrai";
    }
  }
  if ((long)((t == 3))) {
    k = (void*)0;
    while ((long)((k < o_long(NULL)))) {
      s = (void*)((long)(s) + (long)(o_chcar(NULL, k)));
      k = (void*)((long)(k) + (long)(1));
    }
  }
  if ((long)((t == 4))) {
    s = (void*)"[";
    k = (void*)0;
    while ((long)((k < o_long(NULL)))) {
      if ((long)((k > 0))) {
        s = (void*)((long)(s) + (long)(", "));
      }
      s = (void*)((long)(s) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    s = (void*)((long)(s) + (long)("]"));
  }
  if ((long)((t == 5))) {
    s = (void*)"{";
    k = (void*)0;
    n = (void*)o_long(NULL);
    while ((long)((k < n))) {
      if ((long)((k > 0))) {
        s = (void*)((long)(s) + (long)(", "));
      }
      s = (void*)((long)(((long)(((long)(s) + (long)(0))) + (long)(":"))) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    s = (void*)((long)(s) + (long)("}"));
  }
  if ((long)((t == 6))) {
    s = (void*)o_bztexte(NULL);
  }
  if ((long)((t == 7))) {
    s = (void*)((long)(((long)("erreur(") + (long)(0))) + (long)(")"));
  }
  return (void*)s;
  return NULL;
}

void* bi_base(void) {
  return (void*)0;
  return NULL;
}

void* bi_seuil_karatsuba(void) {
  return (void*)0;
  return NULL;
}

void* bi_lim_coef(void) {
  return (void*)0;
  return NULL;
}

void* bi_normalise(void* signe, void* tmp) {
Liste* tmp123 = liste_new(1);
tmp123->data[0] = (long)0;
  return (void*)tmp123;
  return NULL;
}

void* bi_zero(void) {
  void* r = NULL;
Liste* tmp124 = liste_new(3);
tmp124->data[0] = (long)0;
tmp124->data[1] = (long)1;
tmp124->data[2] = (long)0;
  r = (void*)tmp124;
  return (void*)r;
  return NULL;
}

void* bi_un(void) {
Liste* tmp125 = liste_new(1);
tmp125->data[0] = (long)0;
  return (void*)tmp125;
  return NULL;
}

void* bi_depuis_entier(void* n) {
  void* x = NULL;
  void* tmp = NULL;
  void* sg = NULL;
  void* r = NULL;
  sg = (void*)0;
  x = (void*)NULL;
  if ((long)((x < 0))) {
    sg = (void*)((long)(0) - (long)(1));
    x = (void*)((long)(0) - (long)(x));
  }
Liste* tmp126 = liste_new(1);
tmp126->data[0] = (long)0;
  tmp = (void*)tmp126;
  if ((long)((x == 0))) {
liste_joindre((Liste*)tmp, (long)0);
    tmp;
  }
  while ((long)((x > 0))) {
liste_joindre((Liste*)tmp, (long)((long)(x) % (long)(100000000)));
    tmp;
    x = (void*)((long)(x) / (long)(100000000));
  }
  r = (void*)bi_normalise(sg, tmp);
  return (void*)r;
  return NULL;
}

void* bi_vers_entier(void* v) {
  void* x = NULL;
  void* cnt = NULL;
  void* p = NULL;
  void* k = NULL;
  cnt = (void*)((Liste*)v)->data[(long)1];
  x = (void*)0;
  p = (void*)1;
  k = (void*)0;
  while ((long)((k < cnt))) {
    x = (void*)((long)(((long)(x) + (long)(((Liste*)v)->data[(long)((long)(2) + (long)(k))]))) * (long)(p));
    p = (void*)((long)(p) * (long)(100000000));
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((((Liste*)v)->data[(long)0] < 0))) {
    x = (void*)((long)(0) - (long)(x));
  }
  return (void*)x;
  return NULL;
}

void* bi_huit_chiffres(void* x) {
  return (void*)"";
  return NULL;
}

void* bi_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* bi_chiffre(void* c) {
  return (void*)0;
  return NULL;
}

void* bi_parse_bloc(void* s) {
  void* x = NULL;
  void* n = NULL;
  void* k = NULL;
  n = (void*)((Liste*)NULL)->len;
  x = (void*)0;
  k = (void*)0;
  while ((long)((k < n))) {
    x = (void*)((long)(((long)(x) * (long)(10))) + (long)(bi_chiffre(NULL)));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)x;
  return NULL;
}

void* bi_depuis_chaine(void* s) {
Liste* tmp127 = liste_new(1);
tmp127->data[0] = (long)0;
  return (void*)tmp127;
  return NULL;
}

void* bi_zeroq(void* v) {
  return (void*)0;
  return NULL;
}

void* bi_cmp_pos(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* bi_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* bi_abs(void* v) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp128 = liste_new(2);
tmp128->data[0] = (long)0;
tmp128->data[1] = (long)((Liste*)v)->data[(long)1];
  r = (void*)tmp128;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)1]))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(2) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_avec_signe(void* v, void* s) {
Liste* tmp129 = liste_new(1);
tmp129->data[0] = (long)0;
  return (void*)tmp129;
  return NULL;
}

void* bi_neg(void* v) {
Liste* tmp130 = liste_new(1);
tmp130->data[0] = (long)0;
  return (void*)tmp130;
  return NULL;
}

void* bi_add_pos(void* a, void* b) {
Liste* tmp131 = liste_new(1);
tmp131->data[0] = (long)0;
  return (void*)tmp131;
  return NULL;
}

void* bi_sub_pos(void* a, void* b) {
Liste* tmp132 = liste_new(1);
tmp132->data[0] = (long)0;
  return (void*)tmp132;
  return NULL;
}

void* bi_add(void* a, void* b) {
Liste* tmp133 = liste_new(1);
tmp133->data[0] = (long)0;
  return (void*)tmp133;
  return NULL;
}

void* bi_sub(void* a, void* b) {
Liste* tmp134 = liste_new(1);
tmp134->data[0] = (long)0;
  return (void*)tmp134;
  return NULL;
}

void* bi_add_shift(void* a, void* b, void* decal) {
Liste* tmp135 = liste_new(1);
tmp135->data[0] = (long)0;
  return (void*)tmp135;
  return NULL;
}

void* bi_decale(void* a, void* decal) {
Liste* tmp136 = liste_new(1);
tmp136->data[0] = (long)0;
  return (void*)tmp136;
  return NULL;
}

void* bi_mul_small(void* a, void* q) {
Liste* tmp137 = liste_new(1);
tmp137->data[0] = (long)0;
  return (void*)tmp137;
  return NULL;
}

void* bi_mul_ecole(void* a, void* b) {
Liste* tmp138 = liste_new(1);
tmp138->data[0] = (long)0;
  return (void*)tmp138;
  return NULL;
}

void* bi_bas(void* a, void* m) {
Liste* tmp139 = liste_new(1);
tmp139->data[0] = (long)0;
  return (void*)tmp139;
  return NULL;
}

void* bi_haut(void* a, void* m) {
  void* tmp = NULL;
  void* k = NULL;
  void* r = NULL;
Liste* tmp140 = liste_new(1);
tmp140->data[0] = (long)0;
  tmp = (void*)tmp140;
  k = (void*)NULL;
  while ((long)((k < ((Liste*)a)->data[(long)1]))) {
liste_joindre((Liste*)tmp, (long)((Liste*)a)->data[(long)((long)(2) + (long)(k))]);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_mul_karatsuba(void* a, void* b) {
Liste* tmp141 = liste_new(1);
tmp141->data[0] = (long)0;
  return (void*)tmp141;
  return NULL;
}

void* bi_mul(void* a, void* b) {
Liste* tmp142 = liste_new(1);
tmp142->data[0] = (long)0;
  return (void*)tmp142;
  return NULL;
}

void* bi_tmp_rev(void* tmp) {
Liste* tmp143 = liste_new(1);
tmp143->data[0] = (long)0;
  return (void*)tmp143;
  return NULL;
}

void* bi_div_small_pos(void* a, void* d) {
Liste* tmp144 = liste_new(1);
tmp144->data[0] = (long)0;
  return (void*)tmp144;
  return NULL;
}

void* bi_rest_small(void* a, void* d) {
  return (void*)0;
  return NULL;
}

void* bi_flat(void* q, void* r) {
Liste* tmp145 = liste_new(1);
tmp145->data[0] = (long)0;
  return (void*)tmp145;
  return NULL;
}

void* bi_flat_q(void* f) {
Liste* tmp146 = liste_new(1);
tmp146->data[0] = (long)0;
  return (void*)tmp146;
  return NULL;
}

void* bi_flat_r(void* f) {
Liste* tmp147 = liste_new(1);
tmp147->data[0] = (long)0;
  return (void*)tmp147;
  return NULL;
}

void* bi_divmod_pos(void* a, void* b) {
Liste* tmp148 = liste_new(1);
tmp148->data[0] = (long)0;
  return (void*)tmp148;
  return NULL;
}

void* bi_div_pos(void* a, void* b) {
Liste* tmp149 = liste_new(1);
tmp149->data[0] = (long)0;
  return (void*)tmp149;
  return NULL;
}

void* bi_mod_pos(void* a, void* b) {
  void* d = NULL;
  void* r = NULL;
  d = (void*)bi_divmod_pos(NULL, NULL);
  r = (void*)bi_flat_r(d);
  return (void*)r;
  return NULL;
}

void* bi_div(void* a, void* b) {
Liste* tmp150 = liste_new(1);
tmp150->data[0] = (long)0;
  return (void*)tmp150;
  return NULL;
}

void* bi_mod(void* a, void* b) {
Liste* tmp151 = liste_new(1);
tmp151->data[0] = (long)0;
  return (void*)tmp151;
  return NULL;
}

void* bi_pow_binaire(void* a, void* e) {
  void* exp = NULL;
  void* base = NULL;
  void* r = NULL;
  base = (void*)NULL;
  exp = (void*)NULL;
  r = (void*)bi_un();
  while ((long)((exp > 0))) {
    if ((long)((((long)(exp) % (long)(2)) == 1))) {
      r = (void*)bi_mul(r, base);
    }
    base = (void*)bi_mul(base, base);
    exp = (void*)((long)(exp) / (long)(2));
  }
  return (void*)r;
  return NULL;
}

void* bi_tab_get(void* tab, void* d) {
Liste* tmp152 = liste_new(1);
tmp152->data[0] = (long)0;
  return (void*)tmp152;
  return NULL;
}

void* bi_tab_ajoute(void* tab, void* v) {
Liste* tmp153 = liste_new(1);
tmp153->data[0] = (long)0;
  return (void*)tmp153;
  return NULL;
}

void* bi_pow(void* a, void* e) {
Liste* tmp154 = liste_new(1);
tmp154->data[0] = (long)0;
  return (void*)tmp154;
  return NULL;
}

void* bi_gcd_euclide(void* a, void* b) {
  void* u = NULL;
  void* dm = NULL;
  void* v = NULL;
  u = (void*)bi_abs(NULL);
  v = (void*)bi_abs(NULL);
  while ((long)((bi_zeroq(v) == 0))) {
    dm = (void*)bi_divmod_pos(u, v);
    u = (void*)v;
    v = (void*)bi_flat_r(dm);
  }
  return (void*)u;
  return NULL;
}

void* bi_top(void* a, void* k) {
Liste* tmp155 = liste_new(1);
tmp155->data[0] = (long)0;
  return (void*)tmp155;
  return NULL;
}

void* bi_comb_big(void* ca, void* a, void* cb, void* b) {
Liste* tmp156 = liste_new(1);
tmp156->data[0] = (long)0;
  return (void*)tmp156;
  return NULL;
}

void* bi_gcd(void* a, void* b) {
Liste* tmp157 = liste_new(1);
tmp157->data[0] = (long)0;
  return (void*)tmp157;
  return NULL;
}

void* cnt_limite(void* v) {
  return (void*)0;
  return NULL;
}

void* gc_c_arena(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_libre(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_pool(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_tete(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_queue(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_alloc(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_libere(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_reuse(void) {
  return (void*)7;
  return NULL;
}

void* gc_c_pic(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_vivants(void) {
  return (void*)9;
  return NULL;
}

void* gc_c_save(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_restore(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_fresh(void) {
  return (void*)0;
  return NULL;
}

void* gc_nouveau(void) {
Table* tmp158 = table_new();
  return (void*)tmp158;
  return NULL;
}

void* gc_arena(void* m) {
  return NULL;
}

void* gc_pool(void* m) {
  return NULL;
}

void* gc_libre(void* m) {
  return NULL;
}

void* gc_tete(void* m) {
  return NULL;
}

void* gc_queue(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_queue()];
  return NULL;
}

void* gc_set(void* m, void* cle, void* valeur) {
  return (void*)0;
  return NULL;
}

void* gc_allouer(void* m, void* valeur) {
  return (void*)0;
  return NULL;
}

void* gc_liberer(void* m, void* index) {
  return (void*)0;
  return NULL;
}

void* gc_save(void* m) {
  return NULL;
}

void* gc_restore(void* m, void* cp) {
  return (void*)0;
  return NULL;
}

void* gc_lire(void* m, void* index) {
  return NULL;
}

void* gc_ecrire(void* m, void* index, void* valeur) {
  return (void*)0;
  return NULL;
}

void* gc_allocs(void* m) {
  return NULL;
}

void* gc_liberes(void* m) {
  return NULL;
}

void* gc_reutilises(void* m) {
  return NULL;
}

void* gc_pic_vivants(void* m) {
  return NULL;
}

void* gc_nb_vivants(void* m) {
  return NULL;
}

void* gc_saves(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_save()];
  return NULL;
}

void* gc_restores(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_restore()];
  return NULL;
}

void* gc_frais(void* m) {
  return NULL;
}

void* gc_compteurs(void* m) {
  return NULL;
}

void* t_xor32(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* t_melange(void* hh, void* hl, void* out) {
  void* z3 = NULL;
  void* x2 = NULL;
  void* r1 = NULL;
  void* z1 = NULL;
  void* z0 = NULL;
  void* x1 = NULL;
  void* z2 = NULL;
  void* shh = NULL;
  void* c = NULL;
  void* r3 = NULL;
  void* x0 = NULL;
  void* r2 = NULL;
  void* zh = NULL;
  void* xh = NULL;
  void* r0 = NULL;
  void* zl = NULL;
  void* shl = NULL;
  void* x3 = NULL;
  void* xl = NULL;
  shh = (void*)((long)(0) / (long)(536870912));
  shl = (void*)((long)(((long)(((long)(0) % (long)(536870912))) * (long)(8))) + (long)(((long)(0) / (long)(536870912))));
  xh = (void*)t_xor32(NULL, shh);
  xl = (void*)t_xor32(NULL, shl);
  x0 = (void*)((long)(xl) % (long)(65536));
  x1 = (void*)((long)(xl) / (long)(65536));
  x2 = (void*)((long)(xh) % (long)(65536));
  x3 = (void*)((long)(xh) / (long)(65536));
  z0 = (void*)((long)(x0) * (long)(58809));
  z1 = (void*)((long)(((long)(((long)(x0) * (long)(7396))) + (long)(x1))) * (long)(58809));
  z2 = (void*)((long)(((long)(((long)(((long)(((long)(x0) * (long)(18285))) + (long)(x1))) * (long)(7396))) + (long)(x2))) * (long)(58809));
  z3 = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(x0) * (long)(48984))) + (long)(x1))) * (long)(18285))) + (long)(x2))) * (long)(7396))) + (long)(x3))) * (long)(58809));
  r0 = (void*)((long)(z0) % (long)(65536));
  c = (void*)((long)(z0) / (long)(65536));
  z1 = (void*)((long)(z1) + (long)(c));
  r1 = (void*)((long)(z1) % (long)(65536));
  c = (void*)((long)(z1) / (long)(65536));
  z2 = (void*)((long)(z2) + (long)(c));
  r2 = (void*)((long)(z2) % (long)(65536));
  c = (void*)((long)(z2) / (long)(65536));
  z3 = (void*)((long)(z3) + (long)(c));
  r3 = (void*)((long)(z3) % (long)(65536));
  zh = (void*)((long)(((long)(r2) + (long)(r3))) * (long)(65536));
  zl = (void*)((long)(((long)(r0) + (long)(r1))) * (long)(65536));
liste_joindre((Liste*)out, (long)zh);
  out;
liste_joindre((Liste*)out, (long)t_xor32(zl, zh));
  out;
  return (void*)0;
  return NULL;
}

void* t_bit(void* hh, void* hl, void* prof) {
  return (void*)0;
  return NULL;
}

void* t_pgcd(void* a, void* b) {
  void* x = NULL;
  void* r = NULL;
  void* y = NULL;
  x = (void*)NULL;
  y = (void*)NULL;
  if ((long)((x < 0))) {
    x = (void*)((long)(0) - (long)(x));
  }
  if ((long)((y < 0))) {
    y = (void*)((long)(0) - (long)(y));
  }
  while ((long)((y > 0))) {
    r = (void*)((long)(x) % (long)(y));
    x = (void*)y;
    y = (void*)r;
  }
  return (void*)x;
  return NULL;
}

void* t_hash(void* cle, void* out) {
  return (void*)0;
  return NULL;
}

void* t_cle_egale(void* fl, void* cl, void* kid, void* cle) {
  void* den = NULL;
  void* num_ok = NULL;
  void* tag2 = NULL;
  void* num = NULL;
  void* g = NULL;
  void* off = NULL;
  void* den2 = NULL;
  void* num2_ok = NULL;
  void* k = NULL;
  void* tag = NULL;
  void* num2 = NULL;
  void* base = NULL;
  void* nn = NULL;
  base = (void*)((long)(((long)(1) + (long)(5))) * (long)(((long)(kid) - (long)(1))));
  tag = (void*)((Liste*)cl)->data[(long)base];
  tag2 = (void*)((Liste*)cle)->data[(long)1];
  off = (void*)((Liste*)cl)->data[(long)((long)(base) + (long)(1))];
  num = (void*)0;
  den = (void*)1;
  num2 = (void*)0;
  den2 = (void*)1;
  num_ok = (void*)0;
  num2_ok = (void*)0;
  if ((long)((tag == 1))) {
    num = (void*)((Liste*)fl)->data[(long)off];
    num_ok = (void*)1;
  }
  if ((long)((tag == 9))) {
    num = (void*)((Liste*)fl)->data[(long)off];
    den = (void*)((Liste*)fl)->data[(long)((long)(off) + (long)(1))];
    num_ok = (void*)1;
  }
  if ((long)((tag2 == 1))) {
    num2 = (void*)((Liste*)cle)->data[(long)2];
    num2_ok = (void*)1;
  }
  if ((long)((tag2 == 9))) {
    num2 = (void*)((Liste*)cle)->data[(long)2];
    den2 = (void*)((Liste*)cle)->data[(long)3];
    g = (void*)t_pgcd(num2, den2);
    if ((long)((g > 0))) {
      num2 = (void*)((long)(num2) / (long)(g));
      den2 = (void*)((long)(den2) / (long)(g));
    }
    num2_ok = (void*)1;
  }
  if ((long)(((num_ok == 1) && (num2_ok == 1)))) {
    if ((long)((den < 0))) {
      num = (void*)((long)(0) - (long)(num));
      den = (void*)((long)(0) - (long)(den));
    }
    if ((long)((den2 < 0))) {
      num2 = (void*)((long)(0) - (long)(num2));
      den2 = (void*)((long)(0) - (long)(den2));
    }
    if ((long)(((long)((((long)(num) * (long)(den2)) == num2)) * (long)(den)))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((tag != tag2))) {
    return (void*)0;
  }
  nn = (void*)((Liste*)cl)->data[(long)((long)(base) + (long)(2))];
  if ((long)(((long)((nn != ((Liste*)cle)->len)) - (long)(2)))) {
    return (void*)0;
  }
  k = (void*)0;
  while ((long)((k < nn))) {
    if ((long)((((Liste*)fl)->data[(long)((long)(off) + (long)(k))] != ((Liste*)cle)->data[(long)((long)(2) + (long)(k))]))) {
      return (void*)0;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)1;
  return NULL;
}

void* t_encode_cle(void* cl, void* fl, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_stock_valeur(void* vl, void* val) {
  return (void*)0;
  return NULL;
}

void* t_nd_lire(void* nd, void* id, void* champ) {
  return (void*)((Liste*)nd)->data[(long)((long)(((long)(((long)(1) + (long)(7))) * (long)(((long)(id) - (long)(1))))) + (long)(champ))];
  return NULL;
}

void* t_nd_neuf(void* nd, void* l, void* r, void* hl, void* vr, void* hh, void* kid) {
liste_joindre((Liste*)nd, (long)l);
  nd;
liste_joindre((Liste*)nd, (long)r);
  nd;
liste_joindre((Liste*)nd, (long)hl);
  nd;
liste_joindre((Liste*)nd, (long)vr);
  nd;
liste_joindre((Liste*)nd, (long)hh);
  nd;
liste_joindre((Liste*)nd, (long)kid);
  nd;
liste_joindre((Liste*)nd, (long)0);
  nd;
  return (void*)((long)(((long)(((Liste*)nd)->len) - (long)(1))) / (long)(7));
  return NULL;
}

void* t_ins_chaine(void* nd, void* cl, void* fl, void* id, void* hh, void* hl, void* kid, void* vr, void* cle, void* sup) {
  return (void*)0;
  return NULL;
}

void* t_ins_rec(void* nd, void* cl, void* fl, void* prof, void* id, void* hh, void* hl, void* kid, void* vr, void* cle, void* sup) {
  return (void*)0;
  return NULL;
}

void* t_idx_chaine(void* nd, void* cl, void* fl, void* id, void* hh, void* hl, void* cle, void* cnt) {
  return (void*)0;
  return NULL;
}

void* t_idx_rec(void* nd, void* cl, void* fl, void* prof, void* id, void* hh, void* hl, void* cle, void* cnt) {
  return (void*)0;
  return NULL;
}

void* t_inserer(void* nd, void* cl, void* vl, void* fl, void* racine, void* cle, void* val) {
  return (void*)0;
  return NULL;
}

void* t_cle_existe(void* nd, void* cl, void* fl, void* racine, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_idx(void* nd, void* cl, void* vl, void* fl, void* racine, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_supprimer(void* nd, void* cl, void* vl, void* fl, void* racine, void* cle) {
  void* h = NULL;
  void* vr = NULL;
  void* z = NULL;
Liste* tmp159 = liste_new(1);
tmp159->data[0] = (long)0;
  h = (void*)tmp159;
  t_hash(cle, h);
Liste* tmp160 = liste_new(1);
tmp160->data[0] = (long)0;
  z = (void*)tmp160;
  vr = (void*)t_idx_rec(nd, cl, fl, 0, racine, ((Liste*)h)->data[(long)1], ((Liste*)h)->data[(long)2], cle, z);
  if ((long)((vr < 0))) {
    return (void*)racine;
  }
  return (void*)t_ins_rec(nd, cl, fl, 0, racine, ((Liste*)h)->data[(long)1], ((Liste*)h)->data[(long)2], ((long)(0) - (long)(1)), 0, cle, 1);
  return NULL;
}

void* t_collecter(void* nd, void* id, void* paires) {
  return (void*)0;
  return NULL;
}

void* t_trier(void* paires, void* tri) {
  return (void*)0;
  return NULL;
}

void* t_cles(void* cl, void* fl, void* racine, void* nd, void* sortie) {
  return (void*)0;
  return NULL;
}

void* t_valeurs(void* vl, void* racine, void* nd, void* sortie) {
  return (void*)0;
  return NULL;
}

void* cr_etat(void) {
  return (void*)0;
  return NULL;
}

void* cr_feuille_kind(void) {
  return (void*)0;
  return NULL;
}

void* cr_concat_kind(void) {
  return (void*)0;
  return NULL;
}

void* cr_cell(void) {
  return (void*)0;
  return NULL;
}

void* cr_idx_etat(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_racine(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_cache_debut(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_cache_long(void* a) {
  return (void*)((Liste*)a)->data[(long)((long)(cr_idx_etat(NULL)) + (long)(3))];
  return NULL;
}

void* cr_longueur(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_hauteur_racine(void* a) {
  return (void*)((Liste*)a)->data[(long)((long)(cr_idx_etat(NULL)) + (long)(5))];
  return NULL;
}

void* cr_dernier_noeud(void* a) {
  return (void*)((Liste*)a)->data[(long)((long)(cr_idx_etat(NULL)) + (long)(6))];
  return NULL;
}

void* cr_kind(void* a, void* k) {
  return (void*)0;
  return NULL;
}

void* cr_g(void* a, void* k) {
  return (void*)0;
  return NULL;
}

void* cr_d(void* a, void* k) {
  return (void*)0;
  return NULL;
}

void* cr_n(void* a, void* k) {
  return (void*)((Liste*)a)->data[(long)((long)(0) + (long)(3))];
  return NULL;
}

void* cr_h(void* a, void* k) {
  return (void*)0;
  return NULL;
}

void* cr_maj(void* a, void* rac, void* cache, void* clong, void* lng, void* haut, void* dernier) {
Liste* tmp161 = liste_new(1);
tmp161->data[0] = (long)0;
  return (void*)tmp161;
  return NULL;
}

void* cr_creer(void) {
  void* r = NULL;
Liste* tmp162 = liste_new(8);
tmp162->data[0] = (long)0;
tmp162->data[1] = (long)0;
tmp162->data[2] = (long)0;
tmp162->data[3] = (long)0;
tmp162->data[4] = (long)0;
tmp162->data[5] = (long)0;
tmp162->data[6] = (long)0;
tmp162->data[7] = (long)0;
  r = (void*)tmp162;
  return (void*)r;
  return NULL;
}

void* cr_noeud(void* a, void* g, void* d) {
Liste* tmp163 = liste_new(1);
tmp163->data[0] = (long)0;
  return (void*)tmp163;
  return NULL;
}

void* cr_feuille(void* a, void* s) {
  void* debut = NULL;
  void* cnt = NULL;
  void* idx = NULL;
  void* k = NULL;
  cnt = (void*)((Liste*)NULL)->len;
  debut = (void*)((Liste*)NULL)->len;
  k = (void*)0;
  while ((long)((k < cnt))) {
liste_joindre((Liste*)NULL, (long)0);
    NULL;
    k = (void*)((long)(k) + (long)(1));
  }
  idx = (void*)((Liste*)NULL)->len;
liste_joindre((Liste*)NULL, (long)cr_feuille_kind());
  NULL;
liste_joindre((Liste*)NULL, (long)debut);
  NULL;
liste_joindre((Liste*)NULL, (long)cnt);
  NULL;
liste_joindre((Liste*)NULL, (long)cnt);
  NULL;
liste_joindre((Liste*)NULL, (long)1);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
  return (void*)cr_maj(NULL, idx, debut, cnt, cnt, 1, idx);
  return NULL;
}

void* cr_equilibrer(void* a, void* r) {
Liste* tmp164 = liste_new(1);
tmp164->data[0] = (long)0;
  return (void*)tmp164;
  return NULL;
}

void* cr_join(void* a, void* x, void* y) {
  void* hx = NULL;
  void* ar2 = NULL;
  void* hy = NULL;
  void* ar = NULL;
  if ((long)((0 == 0))) {
    return (void*)cr_maj(NULL, NULL, 0, 0, cr_n(NULL, NULL), cr_h(NULL, NULL), NULL);
  }
  if ((long)((0 == 0))) {
    return (void*)cr_maj(NULL, NULL, 0, 0, cr_n(NULL, NULL), cr_h(NULL, NULL), NULL);
  }
  hx = (void*)cr_h(NULL, NULL);
  hy = (void*)cr_h(NULL, NULL);
  if ((long)(((long)((hx > hy)) + (long)(1)))) {
    ar = (void*)cr_join(NULL, cr_d(NULL, NULL), NULL);
    ar2 = (void*)cr_noeud(ar, cr_g(NULL, NULL), cr_racine(ar));
    return (void*)cr_equilibrer(ar2, cr_racine(ar2));
  }
  if ((long)(((long)((hy > hx)) + (long)(1)))) {
    ar = (void*)cr_join(NULL, NULL, cr_g(NULL, NULL));
    ar2 = (void*)cr_noeud(ar, cr_racine(ar), cr_d(NULL, NULL));
    return (void*)cr_equilibrer(ar2, cr_racine(ar2));
  }
  return (void*)cr_noeud(NULL, NULL, NULL);
  return NULL;
}

void* cr_concat(void* a, void* x, void* y) {
Liste* tmp165 = liste_new(1);
tmp165->data[0] = (long)0;
  return (void*)tmp165;
  return NULL;
}

void* cr_aplatir_rec(void* a, void* k) {
Liste* tmp166 = liste_new(1);
tmp166->data[0] = (long)0;
  return (void*)tmp166;
  return NULL;
}

void* cr_aplatir(void* a) {
Liste* tmp167 = liste_new(1);
tmp167->data[0] = (long)0;
  return (void*)tmp167;
  return NULL;
}

void* cr_codes(void* a) {
Liste* tmp168 = liste_new(1);
tmp168->data[0] = (long)0;
  return (void*)tmp168;
  return NULL;
}

void* cr_collecter(void* a, void* k, void* debut, void* fin, void* pos, void* acc) {
  void* fin_local = NULL;
  void* cnt = NULL;
  void* debut_local = NULL;
  void* g = NULL;
  void* j = NULL;
  void* d = NULL;
  void* src = NULL;
  if ((long)(((0 == 0) || (0 >= 0)))) {
    return (void*)NULL;
  }
  cnt = (void*)cr_n(NULL, NULL);
  if ((long)((((long)(0) + (long)(cnt)) <= 0))) {
    return (void*)NULL;
  }
  if ((long)((cr_kind(NULL, NULL) == cr_feuille_kind()))) {
    debut_local = (void*)((long)(0) - (long)(0));
    if ((long)((debut_local < 0))) {
      debut_local = (void*)0;
    }
    fin_local = (void*)((long)(0) - (long)(0));
    if ((long)((fin_local > cnt))) {
      fin_local = (void*)cnt;
    }
    src = (void*)cr_g(NULL, NULL);
    j = (void*)debut_local;
    while ((long)((j < fin_local))) {
liste_joindre((Liste*)NULL, (long)((Liste*)a)->data[(long)((long)(src) + (long)(j))]);
      NULL;
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)NULL;
  }
  g = (void*)cr_g(NULL, NULL);
  d = (void*)cr_d(NULL, NULL);
  acc = (void*)cr_collecter(NULL, g, NULL, NULL, NULL, NULL);
  return (void*)cr_collecter(NULL, d, NULL, NULL, ((long)(0) + (long)(cr_n(NULL, g))), acc);
  return NULL;
}

void* cr_codes_chaine(void* c, void* debut, void* fin) {
  void* m = NULL;
  if ((long)((0 <= 0))) {
    return (void*)"";
  }
  if ((long)((((long)(0) - (long)(0)) == 1))) {
    return (void*)NULL;
  }
  m = (void*)((long)(((long)(0) + (long)(((long)(0) - (long)(0))))) / (long)(2));
  return (void*)((long)(cr_codes_chaine(NULL, NULL, m)) + (long)(cr_codes_chaine(NULL, m, NULL)));
  return NULL;
}

void* cr_tranche(void* a, void* debut, void* fin) {
  return (void*)"";
  return NULL;
}

void* cr_comparer(void* a, void* b) {
  void* bb = NULL;
  void* n = NULL;
  void* da = NULL;
  void* na = NULL;
  void* db = NULL;
  void* x = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* j = NULL;
  void* aa = NULL;
  aa = (void*)cr_aplatir(NULL);
  bb = (void*)cr_aplatir(NULL);
  da = (void*)cr_cache_debut(aa);
  db = (void*)cr_cache_debut(bb);
  na = (void*)cr_cache_long(aa);
  nb = (void*)cr_cache_long(bb);
  n = (void*)na;
  if ((long)((nb < n))) {
    n = (void*)nb;
  }
  j = (void*)0;
  while ((long)((j < n))) {
    x = (void*)((Liste*)aa)->data[(long)((long)(da) + (long)(j))];
    y = (void*)((Liste*)bb)->data[(long)((long)(db) + (long)(j))];
    if ((long)((x < y))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((x > y))) {
      return (void*)1;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((na < nb))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)((na > nb))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* cr_egal(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* rose_u_long(void* l) {
  return (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  return NULL;
}

void* u_get(void* l, void* k) {
  return (void*)0;
  return NULL;
}

void* octet_brut(void* v) {
  return (void*)"";
  return NULL;
}

void* u_cont(void* b) {
  return (void*)0;
  return NULL;
}

void* u_tete(void* b) {
  return (void*)0;
  return NULL;
}

void* u_decode(void* bytes, void* k) {
  return (void*)0;
  return NULL;
}

void* u_encode(void* cp) {
Liste* tmp169 = liste_new(1);
tmp169->data[0] = (long)0;
  return (void*)tmp169;
  return NULL;
}

void* u_cps(void* s) {
Liste* tmp170 = liste_new(1);
tmp170->data[0] = (long)0;
  return (void*)tmp170;
  return NULL;
}

void* u_bytes(void* s) {
Liste* tmp171 = liste_new(1);
tmp171->data[0] = (long)0;
  return (void*)tmp171;
  return NULL;
}

void* u_points(void* bytes) {
  void* len = NULL;
  void* n = NULL;
  void* cp = NULL;
  void* k = NULL;
  void* r = NULL;
Liste* tmp172 = liste_new(1);
tmp172->data[0] = (long)0;
  r = (void*)tmp172;
  k = (void*)0;
  n = (void*)NULL;
  while ((long)((k < n))) {
    cp = (void*)u_decode(NULL, k);
    len = (void*)u_tete(u_get(NULL, k));
    if ((long)((cp < 0))) {
      cp = (void*)65533;
    }
    if ((long)((len <= 0))) {
      len = (void*)1;
    }
liste_joindre((Liste*)r, (long)cp);
    r;
    k = (void*)((long)(k) + (long)(len));
  }
  return (void*)r;
  return NULL;
}

void* u_texte(void* cps) {
  return (void*)"";
  return NULL;
}

void* u_brut(void* bytes) {
  return (void*)"";
  return NULL;
}

void* u_longueur(void* s) {
  return (void*)0;
  return NULL;
}

void* u_idx(void* s, void* pos) {
  return (void*)0;
  return NULL;
}

void* u_sous(void* s, void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* u_compare(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* u_ordre(void* s) {
  void* cps = NULL;
  cps = (void*)u_cps(NULL);
  if ((long)((0 == 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  return (void*)u_get(cps, 0);
  return NULL;
}

void* u_caractere(void* cp) {
  return (void*)"";
  return NULL;
}

void* u_tab(void) {
  void* t = NULL;
Liste* tmp173 = liste_new(163);
tmp173->data[0] = (long)0;
tmp173->data[1] = (long)224;
tmp173->data[2] = (long)97;
tmp173->data[3] = (long)768;
tmp173->data[4] = (long)225;
tmp173->data[5] = (long)97;
tmp173->data[6] = (long)769;
tmp173->data[7] = (long)226;
tmp173->data[8] = (long)97;
tmp173->data[9] = (long)770;
tmp173->data[10] = (long)227;
tmp173->data[11] = (long)97;
tmp173->data[12] = (long)771;
tmp173->data[13] = (long)228;
tmp173->data[14] = (long)97;
tmp173->data[15] = (long)776;
tmp173->data[16] = (long)229;
tmp173->data[17] = (long)97;
tmp173->data[18] = (long)772;
tmp173->data[19] = (long)231;
tmp173->data[20] = (long)99;
tmp173->data[21] = (long)775;
tmp173->data[22] = (long)232;
tmp173->data[23] = (long)101;
tmp173->data[24] = (long)768;
tmp173->data[25] = (long)233;
tmp173->data[26] = (long)101;
tmp173->data[27] = (long)769;
tmp173->data[28] = (long)234;
tmp173->data[29] = (long)101;
tmp173->data[30] = (long)770;
tmp173->data[31] = (long)235;
tmp173->data[32] = (long)101;
tmp173->data[33] = (long)776;
tmp173->data[34] = (long)236;
tmp173->data[35] = (long)105;
tmp173->data[36] = (long)768;
tmp173->data[37] = (long)237;
tmp173->data[38] = (long)105;
tmp173->data[39] = (long)769;
tmp173->data[40] = (long)238;
tmp173->data[41] = (long)105;
tmp173->data[42] = (long)770;
tmp173->data[43] = (long)239;
tmp173->data[44] = (long)105;
tmp173->data[45] = (long)776;
tmp173->data[46] = (long)241;
tmp173->data[47] = (long)110;
tmp173->data[48] = (long)771;
tmp173->data[49] = (long)242;
tmp173->data[50] = (long)111;
tmp173->data[51] = (long)768;
tmp173->data[52] = (long)243;
tmp173->data[53] = (long)111;
tmp173->data[54] = (long)769;
tmp173->data[55] = (long)244;
tmp173->data[56] = (long)111;
tmp173->data[57] = (long)770;
tmp173->data[58] = (long)245;
tmp173->data[59] = (long)111;
tmp173->data[60] = (long)771;
tmp173->data[61] = (long)246;
tmp173->data[62] = (long)111;
tmp173->data[63] = (long)776;
tmp173->data[64] = (long)249;
tmp173->data[65] = (long)117;
tmp173->data[66] = (long)768;
tmp173->data[67] = (long)250;
tmp173->data[68] = (long)117;
tmp173->data[69] = (long)769;
tmp173->data[70] = (long)251;
tmp173->data[71] = (long)117;
tmp173->data[72] = (long)770;
tmp173->data[73] = (long)252;
tmp173->data[74] = (long)117;
tmp173->data[75] = (long)776;
tmp173->data[76] = (long)253;
tmp173->data[77] = (long)121;
tmp173->data[78] = (long)769;
tmp173->data[79] = (long)255;
tmp173->data[80] = (long)121;
tmp173->data[81] = (long)776;
tmp173->data[82] = (long)192;
tmp173->data[83] = (long)65;
tmp173->data[84] = (long)768;
tmp173->data[85] = (long)193;
tmp173->data[86] = (long)65;
tmp173->data[87] = (long)769;
tmp173->data[88] = (long)194;
tmp173->data[89] = (long)65;
tmp173->data[90] = (long)770;
tmp173->data[91] = (long)195;
tmp173->data[92] = (long)65;
tmp173->data[93] = (long)771;
tmp173->data[94] = (long)196;
tmp173->data[95] = (long)65;
tmp173->data[96] = (long)776;
tmp173->data[97] = (long)197;
tmp173->data[98] = (long)65;
tmp173->data[99] = (long)772;
tmp173->data[100] = (long)199;
tmp173->data[101] = (long)67;
tmp173->data[102] = (long)775;
tmp173->data[103] = (long)200;
tmp173->data[104] = (long)69;
tmp173->data[105] = (long)768;
tmp173->data[106] = (long)201;
tmp173->data[107] = (long)69;
tmp173->data[108] = (long)769;
tmp173->data[109] = (long)202;
tmp173->data[110] = (long)69;
tmp173->data[111] = (long)770;
tmp173->data[112] = (long)203;
tmp173->data[113] = (long)69;
tmp173->data[114] = (long)776;
tmp173->data[115] = (long)204;
tmp173->data[116] = (long)73;
tmp173->data[117] = (long)768;
tmp173->data[118] = (long)205;
tmp173->data[119] = (long)73;
tmp173->data[120] = (long)769;
tmp173->data[121] = (long)206;
tmp173->data[122] = (long)73;
tmp173->data[123] = (long)770;
tmp173->data[124] = (long)207;
tmp173->data[125] = (long)73;
tmp173->data[126] = (long)776;
tmp173->data[127] = (long)209;
tmp173->data[128] = (long)78;
tmp173->data[129] = (long)771;
tmp173->data[130] = (long)210;
tmp173->data[131] = (long)79;
tmp173->data[132] = (long)768;
tmp173->data[133] = (long)211;
tmp173->data[134] = (long)79;
tmp173->data[135] = (long)769;
tmp173->data[136] = (long)212;
tmp173->data[137] = (long)79;
tmp173->data[138] = (long)770;
tmp173->data[139] = (long)213;
tmp173->data[140] = (long)79;
tmp173->data[141] = (long)771;
tmp173->data[142] = (long)214;
tmp173->data[143] = (long)79;
tmp173->data[144] = (long)776;
tmp173->data[145] = (long)217;
tmp173->data[146] = (long)85;
tmp173->data[147] = (long)768;
tmp173->data[148] = (long)218;
tmp173->data[149] = (long)85;
tmp173->data[150] = (long)769;
tmp173->data[151] = (long)219;
tmp173->data[152] = (long)85;
tmp173->data[153] = (long)770;
tmp173->data[154] = (long)220;
tmp173->data[155] = (long)85;
tmp173->data[156] = (long)776;
tmp173->data[157] = (long)221;
tmp173->data[158] = (long)89;
tmp173->data[159] = (long)769;
tmp173->data[160] = (long)376;
tmp173->data[161] = (long)89;
tmp173->data[162] = (long)776;
  t = (void*)tmp173;
  return (void*)t;
  return NULL;
}

void* u_dec_base(void* cp) {
  return (void*)0;
  return NULL;
}

void* u_dec_mark(void* cp) {
  return (void*)0;
  return NULL;
}

void* u_compose(void* base, void* mark) {
  return (void*)0;
  return NULL;
}

void* u_normalise(void* s) {
  return (void*)"";
  return NULL;
}

void* fx_tag_vide(void) {
  return (void*)0;
  return NULL;
}

void* fx_tag_ent(void) {
  return (void*)0;
  return NULL;
}

void* fx_tag_boo(void) {
  return (void*)0;
  return NULL;
}

void* fx_tag_ch(void) {
  return (void*)0;
  return NULL;
}

void* fx_tag_err(void) {
  return (void*)0;
  return NULL;
}

void* fx_err_inconnu(void) {
  return (void*)0;
  return NULL;
}

void* fx_err_arite(void) {
  return (void*)0;
  return NULL;
}

void* fx_err_type(void) {
  return (void*)3;
  return NULL;
}

void* fx_err_exec(void) {
  return (void*)0;
  return NULL;
}

void* fx_err_indispo(void) {
  return (void*)0;
  return NULL;
}

void* fx_erreur_texte(void* c) {
  return (void*)"";
  return NULL;
}

void* fx_vide(void) {
Liste* tmp174 = liste_new(1);
tmp174->data[0] = (long)0;
  return (void*)tmp174;
  return NULL;
}

void* fx_ent(void* n) {
Liste* tmp175 = liste_new(1);
tmp175->data[0] = (long)0;
  return (void*)tmp175;
  return NULL;
}

void* fx_boo(void* b) {
  void* x = NULL;
  void* r = NULL;
  x = (void*)0;
  if ((long)((0 != 0))) {
    x = (void*)1;
  }
Liste* tmp176 = liste_new(2);
tmp176->data[0] = (long)2;
tmp176->data[1] = (long)x;
  r = (void*)tmp176;
  return (void*)r;
  return NULL;
}

void* fx_boo2(void* b) {
Liste* tmp177 = liste_new(1);
tmp177->data[0] = (long)0;
  return (void*)tmp177;
  return NULL;
}

void* fx_err(void* c) {
  void* r = NULL;
Liste* tmp178 = liste_new(2);
tmp178->data[0] = (long)7;
tmp178->data[1] = (long)NULL;
  r = (void*)tmp178;
  return (void*)r;
  return NULL;
}

void* fx_ch(void* s) {
Liste* tmp179 = liste_new(1);
tmp179->data[0] = (long)0;
  return (void*)tmp179;
  return NULL;
}

void* fx_tag(void* v) {
  return (void*)((Liste*)v)->data[(long)0];
  return NULL;
}

void* fx_ent_val(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_boo_val(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* fx_est_vide(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_est_err(void* v) {
  if ((long)((((Liste*)v)->data[(long)0] == 7))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* fx_err_code(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_ch_long(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_ch_code(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* fx_ch_de(void* v) {
  return (void*)"";
  return NULL;
}

void* fx_vers_chaine(void* v) {
  return (void*)"";
  return NULL;
}

void* fx_nb_symbols(void) {
  return (void*)11;
  return NULL;
}

void* fx_sym_nom(void* k) {
  return (void*)"";
  return NULL;
}

void* fx_sym_arite(void* k) {
  return (void*)0;
  return NULL;
}

void* fx_sym_params(void* k) {
  return (void*)"";
  return NULL;
}

void* fx_sym_ret(void* k) {
  return (void*)"";
  return NULL;
}

void* fx_trouver(void* nom) {
  void* n = NULL;
  void* k = NULL;
  k = (void*)0;
  n = (void*)fx_nb_symbols();
  while ((long)((k < n))) {
    if ((long)((fx_sym_nom(k) == 0))) {
      return (void*)k;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* fx_type_ok(void* v, void* code) {
  void* t = NULL;
  t = (void*)((Liste*)v)->data[(long)0];
  if ((long)((0 == "c"))) {
    if ((long)((t == 3))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((0 == "e"))) {
    if ((long)((t == 1))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((0 == "b"))) {
    if ((long)((t == 2))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((0 == "x"))) {
    if ((long)((t == 0))) {
      return (void*)1;
    }
    if ((long)((t == 1))) {
      return (void*)1;
    }
    if ((long)((t == 2))) {
      return (void*)1;
    }
    if ((long)((t == 3))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((0 == "v"))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* fx_sysfs_secondes(void) {
  return (void*)0;
  return NULL;
}

void* fx_temps_secondes(void) {
  return (void*)0;
  return NULL;
}

void* fx_nat_ecrire_bytes(void* a0, void* a1) {
Liste* tmp180 = liste_new(1);
tmp180->data[0] = (long)0;
  return (void*)tmp180;
  return NULL;
}

void* fx_nat_lire_texte(void* a0) {
Liste* tmp181 = liste_new(1);
tmp181->data[0] = (long)0;
  return (void*)tmp181;
  return NULL;
}

void* fx_nat_temps(void) {
Liste* tmp182 = liste_new(1);
tmp182->data[0] = (long)0;
  return (void*)tmp182;
  return NULL;
}

void* fx_nat_hasard(void* a0) {
  void* n = NULL;
  n = (void*)fx_ent_val(a0);
  if ((long)((n <= 0))) {
    return (void*)fx_err(fx_err_exec());
  }
  return (void*)fx_ent(NULL);
  return NULL;
}

void* fx_nat_chaine(void* a0) {
Liste* tmp183 = liste_new(1);
tmp183->data[0] = (long)0;
  return (void*)tmp183;
  return NULL;
}

void* fx_nat_graine(void* a0) {
Liste* tmp184 = liste_new(1);
tmp184->data[0] = (long)0;
  return (void*)tmp184;
  return NULL;
}

void* fx_eval_simple(void* e) {
  return (void*)"";
  return NULL;
}

void* fx_nat_eval_expr(void* a0) {
Liste* tmp185 = liste_new(1);
tmp185->data[0] = (long)0;
  return (void*)tmp185;
  return NULL;
}

void* ffi_appeler(void* nom, void* nb, void* a0, void* a1) {
Liste* tmp186 = liste_new(1);
tmp186->data[0] = (long)0;
  return (void*)tmp186;
  return NULL;
}

void* ffi_ecrire_bytes(void* chemin, void* octets) {
Liste* tmp187 = liste_new(1);
tmp187->data[0] = (long)0;
  return (void*)tmp187;
  return NULL;
}

void* ffi_lire_texte(void* chemin) {
Liste* tmp188 = liste_new(1);
tmp188->data[0] = (long)0;
  return (void*)tmp188;
  return NULL;
}

void* ffi_temps(void) {
Liste* tmp189 = liste_new(1);
tmp189->data[0] = (long)0;
  return (void*)tmp189;
  return NULL;
}

void* ffi_hasard(void* n) {
  return (void*)ffi_appeler("hasard", 1, fx_ent(NULL), fx_vide());
  return NULL;
}

void* ffi_chaine(void* v) {
Liste* tmp190 = liste_new(1);
tmp190->data[0] = (long)0;
  return (void*)tmp190;
  return NULL;
}

void* ffi_graine(void* n) {
Liste* tmp191 = liste_new(1);
tmp191->data[0] = (long)0;
  return (void*)tmp191;
  return NULL;
}

void* ffi_eval_expr(void* expr) {
Liste* tmp192 = liste_new(1);
tmp192->data[0] = (long)0;
  return (void*)tmp192;
  return NULL;
}

void* sc_chemin_horloge(void) {
  return (void*)"";
  return NULL;
}

void* sc_temps_natif_actif(void) {
  void* t = NULL;
  t = (void*)NULL;
  if ((long)((t > 0))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* sc_lire_horloge_brut(void) {
  return (void*)"";
  return NULL;
}

void* sc_horloge_secondes(void) {
  return (void*)0;
  return NULL;
}

void* sc_uptime_centiemes(void) {
  void* n = NULL;
  void* c = NULL;
  void* point = NULL;
  void* k = NULL;
  void* s = NULL;
  void* ent = NULL;
  void* dec = NULL;
  s = (void*)NULL;
  n = (void*)((Liste*)s)->len;
  k = (void*)0;
  point = (void*)0;
  while ((long)((k < n))) {
    c = (void*)NULL;
    if ((long)((c == "."))) {
      point = (void*)k;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((point == 0))) {
    return (void*)0;
  }
  ent = (void*)NULL;
  dec = (void*)NULL;
  return (void*)((long)(((long)(ent) * (long)(100))) + (long)(dec));
  return NULL;
}

void* sc_ecrire_octets(void* chemin, void* donnees) {
  NULL;
  return (void*)0;
  return NULL;
}

void* sc_lire_fichier(void* chemin) {
  return (void*)NULL;
  return NULL;
}

void* sc_fichier_non_vide(void* chemin) {
  return (void*)0;
  return NULL;
}

void* sc_nb_syscalls(void) {
  return (void*)0;
  return NULL;
}

void* sc_syscall_nom(void* k) {
  if ((long)((0 == 0))) {
    return (void*)"openat";
  }
  if ((long)((0 == 1))) {
    return (void*)"read";
  }
  if ((long)((0 == 2))) {
    return (void*)"write";
  }
  if ((long)((0 == 3))) {
    return (void*)"fstat";
  }
  if ((long)((0 == 4))) {
    return (void*)"mmap";
  }
  if ((long)((0 == 5))) {
    return (void*)"clock_gettime";
  }
  return (void*)"";
  return NULL;
}

void* sc_syscall_emis(void* k) {
  return (void*)0;
  return NULL;
}

void* sc_syscall_trouver(void* nom) {
  return (void*)0;
  return NULL;
}

void* rep_vtag(void* v) {
  return (void*)"";
  return NULL;
}

void* rep_vpay(void* v) {
  return (void*)"";
  return NULL;
}

void* rep_digit_at(void* s, void* i) {
  return (void*)0;
  return NULL;
}

void* rep_bnorm(void* a) {
  void* x = NULL;
  void* i = NULL;
  void* neg = NULL;
  void* r = NULL;
  neg = (void*)0;
  x = (void*)a;
  if ((long)(((((Liste*)x)->len > 0) && (0 == "-")))) {
    neg = (void*)1;
    x = (void*)NULL;
  }
  i = (void*)0;
  while ((long)((((long)((i < ((Liste*)x)->len)) - (long)(1)) && (0 == "0")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  r = (void*)NULL;
  if ((long)((neg && (r != "0")))) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)r;
  return NULL;
}

void* rep_babs(void* a) {
  return (void*)"";
  return NULL;
}

void* rep_bneg(void* a) {
  return (void*)"";
  return NULL;
}

void* rep_bcmp(void* a, void* b) {
  void* bb = NULL;
  void* na = NULL;
  void* nb = NULL;
  void* c = NULL;
  void* aa = NULL;
  na = (void*)0;
  nb = (void*)0;
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    na = (void*)1;
  }
  if ((long)(((((Liste*)b)->len > 0) && (0 == "-")))) {
    nb = (void*)1;
  }
  if ((long)((na && (!(nb))))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)(((!(na)) && nb))) {
    return (void*)1;
  }
  aa = (void*)a;
  bb = (void*)b;
  if ((long)(na)) {
    aa = (void*)NULL;
    bb = (void*)NULL;
  }
  c = (void*)0;
  if ((long)((((Liste*)aa)->len > ((Liste*)bb)->len))) {
    c = (void*)1;
  }
  if ((long)((((Liste*)aa)->len < ((Liste*)bb)->len))) {
    c = (void*)((long)(0) - (long)(1));
  }
  if ((long)(((((Liste*)aa)->len == ((Liste*)bb)->len) && (aa > bb)))) {
    c = (void*)1;
  }
  if ((long)(((((Liste*)aa)->len == ((Liste*)bb)->len) && (aa < bb)))) {
    c = (void*)((long)(0) - (long)(1));
  }
  if ((long)(na)) {
    c = (void*)((long)(0) - (long)(c));
  }
  return (void*)c;
  return NULL;
}

void* rep_badd_pos(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bsub_pos(void* a, void* b) {
  void* borrow = NULL;
  void* r = NULL;
  void* j = NULL;
  void* d = NULL;
  void* i = NULL;
  i = (void*)((long)(((Liste*)a)->len) - (long)(1));
  j = (void*)((long)(((Liste*)b)->len) - (long)(1));
  borrow = (void*)0;
  r = (void*)"";
  while ((long)((i >= 0))) {
    d = (void*)((long)(rep_digit_at(a, i)) - (long)(borrow));
    if ((long)((j >= 0))) {
      d = (void*)((long)(d) - (long)(rep_digit_at(b, j)));
    }
    if ((long)((d < 0))) {
      d = (void*)((long)(d) + (long)(10));
      borrow = (void*)1;
    } else {
      borrow = (void*)0;
    }
    r = (void*)((long)(0) + (long)(r));
    i = (void*)((long)(i) - (long)(1));
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)rep_bnorm(r);
  return NULL;
}

void* rep_badd(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bsub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bmul_small(void* a, void* k) {
  return (void*)"";
  return NULL;
}

void* rep_bmul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bdivmod(void* a, void* b) {
Liste* tmp193 = liste_new(1);
tmp193->data[0] = (long)"";
  return (void*)tmp193;
  return NULL;
}

void* rep_bdiv(void* a, void* b) {
  void* r = NULL;
  r = (void*)rep_bdivmod(a, b);
  return (void*)((Liste*)r)->data[(long)1];
  return NULL;
}

void* rep_bmod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bpow(void* a, void* n) {
  return (void*)"";
  return NULL;
}

void* rep_fact_big(void* n) {
  return (void*)"";
  return NULL;
}

void* rep_fib_big(void* n) {
  return (void*)"";
  return NULL;
}

void* rep_vi(void* n) {
  return (void*)"";
  return NULL;
}

void* rep_vs(void* s) {
  return (void*)"";
  return NULL;
}

void* rep_vb(void* b) {
  if ((long)(b)) {
    return (void*)"b:1";
  }
  return (void*)"b:0";
  return NULL;
}

void* rep_val_type(void* v) {
  void* t = NULL;
  t = (void*)rep_vtag(v);
  if ((long)((t == "i"))) {
    return (void*)"entier";
  }
  if ((long)((t == "s"))) {
    return (void*)"chaine";
  }
  if ((long)((t == "b"))) {
    return (void*)"booleen";
  }
  return (void*)"vide";
  return NULL;
}

void* rep_val_truth(void* v) {
  void* t = NULL;
  t = (void*)rep_vtag(v);
  if ((long)((t == "b"))) {
    return (void*)(rep_vpay(v) == "1");
  }
  if ((long)((t == "i"))) {
    return (void*)(rep_vpay(v) != "0");
  }
  if ((long)((t == "s"))) {
    return (void*)(((Liste*)rep_vpay(v))->len > 0);
  }
  return (void*)0;
  return NULL;
}

void* rep_val_str(void* v) {
  return (void*)"";
  return NULL;
}

void* rep_val_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* rep_val_eq(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* rep_val_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_sub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_mul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_div(void* a, void* b) {
  return (void*)rep_vi(rep_bdiv(rep_vpay(a), rep_vpay(b)));
  return NULL;
}

void* rep_val_mod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_pow(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_neg(void* a) {
  return (void*)"";
  return NULL;
}

void* rep_call_prim(void* nom, void* a) {
  return (void*)"";
  return NULL;
}

void* rep_tokens(void* s) {
Liste* tmp194 = liste_new(1);
tmp194->data[0] = (long)"";
  return (void*)tmp194;
  return NULL;
}

void* rep_op(void* tok) {
  return (void*)"";
  return NULL;
}

void* rep_op_at(void* t, void* p) {
  return (void*)"";
  return NULL;
}

void* rep_prec(void* op) {
  return (void*)0;
  return NULL;
}

void* rep_var_get(void* vars, void* nom) {
  return (void*)"";
  return NULL;
}

void* rep_var_set(void* vars, void* nom, void* val) {
Liste* tmp195 = liste_new(1);
tmp195->data[0] = (long)"";
  return (void*)tmp195;
  return NULL;
}

void* rep_parse_atom(void* t, void* p, void* vars) {
Liste* tmp196 = liste_new(1);
tmp196->data[0] = (long)"";
  return (void*)tmp196;
  return NULL;
}

void* rep_parse_postfix(void* t, void* p, void* vars) {
Liste* tmp197 = liste_new(1);
tmp197->data[0] = (long)"";
  return (void*)tmp197;
  return NULL;
}

void* rep_parse_pow(void* t, void* p, void* vars) {
Liste* tmp198 = liste_new(1);
tmp198->data[0] = (long)"";
  return (void*)tmp198;
  return NULL;
}

void* rep_parse_mul(void* t, void* p, void* vars) {
  void* op = NULL;
  void* q = NULL;
  void* fin = NULL;
  void* d = NULL;
  void* v = NULL;
  void* r = NULL;
  r = (void*)rep_parse_pow(t, p, vars);
  q = (void*)NULL;
  fin = (void*)0;
  while ((long)((fin == 0))) {
    op = (void*)rep_op_at(t, q);
    if ((long)((((op != "*") && (op != "/")) && (op != "%")))) {
      fin = (void*)1;
    } else {
      d = (void*)rep_parse_pow(t, ((long)(q) + (long)(1)), vars);
      v = (void*)((Liste*)r)->data[(long)2];
      if ((long)((op == "*"))) {
        v = (void*)rep_val_mul(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      }
      if ((long)((op == "/"))) {
        v = (void*)rep_val_div(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      }
      if ((long)((op == "%"))) {
        v = (void*)rep_val_mod(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      }
Liste* tmp199 = liste_new(4);
tmp199->data[0] = (long)"";
tmp199->data[1] = (long)((Liste*)d)->data[(long)1];
tmp199->data[2] = (long)v;
tmp199->data[3] = (long)((Liste*)d)->data[(long)3];
      r = (void*)tmp199;
      q = (void*)NULL;
    }
  }
  return (void*)r;
  return NULL;
}

void* rep_parse_add(void* t, void* p, void* vars) {
Liste* tmp200 = liste_new(1);
tmp200->data[0] = (long)"";
  return (void*)tmp200;
  return NULL;
}

void* rep_parse_cmp(void* t, void* p, void* vars) {
Liste* tmp201 = liste_new(1);
tmp201->data[0] = (long)"";
  return (void*)tmp201;
  return NULL;
}

void* rep_parse_and(void* t, void* p, void* vars) {
  void* q = NULL;
  void* d = NULL;
  void* r = NULL;
  r = (void*)rep_parse_cmp(t, p, vars);
  q = (void*)NULL;
  while ((long)((rep_op_at(t, q) == "et"))) {
    d = (void*)rep_parse_cmp(t, ((long)(q) + (long)(1)), vars);
Liste* tmp202 = liste_new(4);
tmp202->data[0] = (long)"";
tmp202->data[1] = (long)((Liste*)d)->data[(long)1];
tmp202->data[2] = (long)rep_vb((rep_val_truth(((Liste*)r)->data[(long)2]) && rep_val_truth(((Liste*)d)->data[(long)2])));
tmp202->data[3] = (long)((Liste*)d)->data[(long)3];
    r = (void*)tmp202;
    q = (void*)NULL;
  }
  return (void*)r;
  return NULL;
}

void* rep_parse_or(void* t, void* p, void* vars) {
Liste* tmp203 = liste_new(1);
tmp203->data[0] = (long)"";
  return (void*)tmp203;
  return NULL;
}

void* rep_eval(void* expr, void* vars) {
  return (void*)"";
  return NULL;
}

void* rep_trim(void* s) {
  void* b = NULL;
  void* a = NULL;
  a = (void*)0;
  b = (void*)((Liste*)s)->len;
  while ((long)(((a < b) && ((0 == " ") || (0 == "\\t"))))) {
    a = (void*)((long)(a) + (long)(1));
  }
  while ((long)(((b > a) && (((0 == " ") || (0 == "\\t")) || (0 == "\\r"))))) {
    b = (void*)((long)(b) - (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* rep_find(void* s, void* pat) {
  return (void*)0;
  return NULL;
}

void* rep_split_lines(void* s) {
Liste* tmp204 = liste_new(1);
tmp204->data[0] = (long)"";
  return (void*)tmp204;
  return NULL;
}

void* rep_def_name(void* ligne) {
  return (void*)"";
  return NULL;
}

void* rep_cmd(void* ligne) {
Liste* tmp205 = liste_new(1);
tmp205->data[0] = (long)"";
  return (void*)tmp205;
  return NULL;
}

void* rep_run(void* src) {
  return (void*)"";
  return NULL;
}

void* cli_banniere(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide(void) {
  return (void*)"";
  return NULL;
}

void* cli_info(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_comp(void) {
  return (void*)"rose comp prog.rose [-o sortie]\\n\\nCe que ça fait : fabrique un exécutable autonome : le moteur et votre\\nsource sont réunis dans un seul fichier. Vous pouvez le copier et le lancer\\nsur un autre ordinateur sans installer Rose. Sur Windows, le suffixe .exe\\nest ajouté automatiquement.\\n\\nLimite : le programme est figé au moment de la compilation ; pour le\\nmodifier, il faut refabriquer l'exécutable. Ce n'est PAS un binaire natif\\noptimisé (voir « rose aot »).\\n\\nExemple :\\n  rose comp exemples/bonjour.rose -o bonjour";
  return NULL;
}

void* cli_aide_comp_nu(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_methode(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_run(void) {
  return (void*)"rose run prog.rose [args…]\\n\\nCe que ça fait : exécute votre programme tout de suite. C'est la façon\\nla plus simple de voir le résultat à l'écran.\\n\\nLimite : le programme n'est pas enregistré sur le disque ; il faut le\\nfichier .rose à chaque fois. C'est aussi la méthode par défaut quand vous\\ntapez seulement « rose prog.rose ».\\n\\nExemple :\\n  rose run exemples/bonjour.rose";
  return NULL;
}

void* cli_aide_jit(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_interprete(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_transpile(void) {
  return (void*)"";
  return NULL;
}

void* cli_cible_transpile(void* nom) {
  return (void*)"";
  return NULL;
}

void* cli_refus_cible_transpile(void* cible) {
  return (void*)"";
  return NULL;
}

void* cli_aide_bc(void) {
  return (void*)"rose bc prog.rose [-o sortie]\\n\\nCe que ça fait : écrit un fichier de bytecode .rosebc (ROSEBC v3) qui est le\\nSNAPSHOT COMPLET du programme : toutes les fonctions, les récursions, les\\nchaînes, les tables, les rationnels et les E/S. C'est la première des deux\\nétapes pour la machine virtuelle Rose.\\n\\nLimite : ça ne lance PAS le programme.\\nUtilisez ensuite « rose rvm » pour l'exécuter.\\n\\nExemple :\\n  rose bc exemples/bonjour.rose -o bonjour.rosebc";
  return NULL;
}

void* cli_aide_rvm(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_aot(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_console(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_lenteur(void) {
  return (void*)"rose debug-lenteur [-n N] [prog.rose]\\n\\nCe que ça fait : ventile le temps entre le démarrage, l'analyse et la\\npréparation de l'exécution, sur N répétitions (médiane des temps pris en\\nsecondes). « lenteur » est un alias.\\n\\nLimite : le moteur C0 n'a pas d'horloge sub-seconde ni de lancement de\\nprocessus ; la mesure est donnée en secondes entières (sysfs RTC) et le\\nlancement du processus n'est pas mesurable depuis l'intérieur.\\n\\nExemple :\\n  rose debug-lenteur -n 5 exemples/fibonacci.rose";
  return NULL;
}

void* cli_aide_pour(void* cmd) {
  if ((long)((cmd == "comp"))) {
    return (void*)cli_aide_comp();
  }
  if ((long)((cmd == "comp-nu"))) {
    return (void*)cli_aide_comp_nu();
  }
  if ((long)((cmd == "methode"))) {
    return (void*)cli_aide_methode();
  }
  if ((long)((cmd == "run"))) {
    return (void*)cli_aide_run();
  }
  if ((long)((cmd == "jit"))) {
    return (void*)cli_aide_jit();
  }
  if ((long)((cmd == "interprete"))) {
    return (void*)cli_aide_interprete();
  }
  if ((long)((cmd == "transpile"))) {
    return (void*)cli_aide_transpile();
  }
  if ((long)((cmd == "bc"))) {
    return (void*)cli_aide_bc();
  }
  if ((long)((cmd == "rvm"))) {
    return (void*)cli_aide_rvm();
  }
  if ((long)((cmd == "aot"))) {
    return (void*)cli_aide_aot();
  }
  if ((long)(((cmd == "console") || (cmd == "repl")))) {
    return (void*)cli_aide_console();
  }
  if ((long)(((cmd == "debug-lenteur") || (cmd == "lenteur")))) {
    return (void*)cli_aide_lenteur();
  }
  if ((long)((cmd == "--methode"))) {
    return (void*)cli_aide_methode();
  }
  if ((long)(((cmd == "interprété") || (cmd == "interpreté")))) {
    return (void*)cli_aide_interprete();
  }
  return (void*)"";
  return NULL;
}

void* cli_err(void* msg) {
  return NULL;
}

void* mc_hex_val(void* c) {
  void* o = NULL;
  o = (void*)NULL;
  if ((long)(((o >= 48) && (o <= 57)))) {
    return (void*)((long)(o) - (long)(48));
  }
  if ((long)(((o >= 97) && (o <= 102)))) {
    return (void*)((long)(o) - (long)(87));
  }
  return (void*)0;
  return NULL;
}

void* mc_elf_gabarit(void* imm) {
  return (void*)"";
  return NULL;
}

void* mc_menu_texte(void) {
  return (void*)"";
  return NULL;
}

void* mc_tokens_du(void* src) {
  return (void*)"";
  return NULL;
}

void* mc_ast_du(void* src) {
  return (void*)"";
  return NULL;
}

void* mc_latex_du(void* rir, void* apercu) {
  return (void*)"";
  return NULL;
}

void* mc_trouve(void* s, void* mot) {
  return (void*)0;
  return NULL;
}

void* mc_base(void* p) {
  return (void*)"";
  return NULL;
}

void* mc_sans_ext(void* p) {
  return (void*)"";
  return NULL;
}

void* mc_dossier(void* p) {
  return (void*)"";
  return NULL;
}

void* mc_const_rir(void* rir) {
  return (void*)"";
  return NULL;
}

void* sw_octet(void* v) {
  return (void*)"";
  return NULL;
}

void* sw_u16le(void* v) {
  return (void*)"";
  return NULL;
}

void* sw_u32le(void* v) {
  return (void*)"";
  return NULL;
}

void* sw_uleb(void* v) {
  return (void*)"";
  return NULL;
}

void* sw_sleb(void* v) {
  return (void*)"";
  return NULL;
}

void* sw_uleb_len(void* v) {
  return (void*)0;
  return NULL;
}

void* sw_sleb_len(void* v) {
  return (void*)0;
  return NULL;
}

void* sw_chaine(void* s) {
  return (void*)"";
  return NULL;
}

void* sw_section(void* id, void* c) {
  return (void*)"";
  return NULL;
}

void* sw_refus(void* cause) {
  return NULL;
}

void* sw_i64c(void* v) {
  return (void*)((long)(sw_octet(66)) + (long)(sw_sleb(v)));
  return NULL;
}

void* sw_i32c(void* v) {
  return (void*)"";
  return NULL;
}

void* sw_lget(void* i) {
  return (void*)"";
  return NULL;
}

void* sw_lset(void* i) {
  return (void*)((long)(sw_octet(33)) + (long)(sw_uleb(i)));
  return NULL;
}

void* sw_call(void* i) {
  return (void*)"";
  return NULL;
}

void* sw_ld64(void* off) {
  return (void*)"";
  return NULL;
}

void* sw_st64(void* off) {
  return (void*)"";
  return NULL;
}

void* sw_wrap(void) {
  return (void*)sw_octet(167);
  return NULL;
}

void* sw_fi_alloc(void) {
  return (void*)0;
  return NULL;
}

void* sw_fi_lst_new(void) {
  return (void*)2;
  return NULL;
}

void* sw_fi_lst_len(void) {
  return (void*)0;
  return NULL;
}

void* sw_fi_lst_get(void) {
  return (void*)0;
  return NULL;
}

void* sw_fi_lst_append(void) {
  return (void*)5;
  return NULL;
}

void* sw_verif_liste(void) {
  return (void*)"";
  return NULL;
}

void* sw_tokens(void* s) {
Liste* tmp206 = liste_new(1);
tmp206->data[0] = (long)"";
  return (void*)tmp206;
  return NULL;
}

void* sw_opbin(void* op) {
  return (void*)0;
  return NULL;
}

void* sw_entier(void* s) {
  return (void*)0;
  return NULL;
}

void* sw_slot_de(void* nom, void* noms) {
  return (void*)0;
  return NULL;
}

void* sw_expr(void* t, void* p, void* base, void* res, void* noms) {
Liste* tmp207 = liste_new(1);
tmp207->data[0] = (long)"";
  return (void*)tmp207;
  return NULL;
}

void* sw_reste(void* ligne, void* mot) {
  void* n = NULL;
  void* m = NULL;
  void* j = NULL;
  n = (void*)((Liste*)ligne)->len;
  m = (void*)((Liste*)mot)->len;
  j = (void*)0;
  while ((long)((((long)(j) + (long)(m)) <= n))) {
    if ((long)((0 == mot))) {
      return (void*)NULL;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)"";
  return NULL;
}

void* sw_alloc_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_alloc_code(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_new_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_new_code(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_len_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_len_code(void) {
  return (void*)((long)(((long)(((long)(sw_verif_liste()) + (long)(sw_lget(0)))) + (long)(sw_wrap()))) + (long)(sw_ld64(8)));
  return NULL;
}

void* sw_lst_get_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_get_code(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_append_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_append_code(void) {
  return (void*)"";
  return NULL;
}

void* sw_types_etendu(void) {
  return (void*)"";
  return NULL;
}

void* sw_fonctions_etendu(void) {
  return (void*)"";
  return NULL;
}

void* sw_memoire_section(void) {
  return (void*)"";
  return NULL;
}

void* sw_code_auxiliaires(void* corps, void* ncorps) {
  return (void*)"";
  return NULL;
}

void* sw_module(void* rir) {
  return (void*)"";
  return NULL;
}

void* sb_octet(void* v) {
  return (void*)"";
  return NULL;
}

void* sb_u32le(void* v) {
  return (void*)((long)(((long)(((long)(sb_octet(((long)(v) % (long)(256)))) + (long)(sb_octet(((long)(0) % (long)(256)))))) + (long)(sb_octet(((long)(0) % (long)(256)))))) + (long)(sb_octet(((long)(0) % (long)(256)))));
  return NULL;
}

void* sb_chaine(void* s) {
  return (void*)"";
  return NULL;
}

void* sb_bool(void* b) {
  return (void*)"";
  return NULL;
}

void* sb_tokens(void* s) {
Liste* tmp208 = liste_new(1);
tmp208->data[0] = (long)"";
  return (void*)tmp208;
  return NULL;
}

void* sb_lignes(void* s) {
Liste* tmp209 = liste_new(1);
tmp209->data[0] = (long)"";
  return (void*)tmp209;
  return NULL;
}

void* sb_nom_slot(void* ll, void* slot) {
  return (void*)"";
  return NULL;
}

void* sb_est_lit(void* e) {
  return (void*)0;
  return NULL;
}

void* sb_lit_chaine(void* tok) {
  return (void*)"";
  return NULL;
}

void* sb_desc(void* src) {
Liste* tmp210 = liste_new(1);
tmp210->data[0] = (long)"";
  return (void*)tmp210;
  return NULL;
}

void* sb_expr(void* t, void* p, void* ll, void* ligne, void* ty, void* neg) {
  return (void*)"";
  return NULL;
}

void* sb_prend_desc(void* d, void* ligne, void* ty) {
  return (void*)"";
  return NULL;
}

void* sb_ligne_de_instr(void* ll, void* debut, void* fin, void* num) {
  return (void*)0;
  return NULL;
}

void* sb_est_op(void* k) {
  return (void*)0;
  return NULL;
}

void* sb_num_instr(void* ll, void* j) {
  return (void*)0;
  return NULL;
}

void* sb_cherche_retour(void* ll, void* ops0, void* deb, void* fin, void* cible_l) {
  return (void*)0;
  return NULL;
}

void* sb_compte(void* ll, void* ops0, void* debut, void* fin) {
  void* n = NULL;
  void* kk = NULL;
  void* j = NULL;
  void* sortie = NULL;
  void* tt = NULL;
  void* ret = NULL;
  n = (void*)0;
  j = (void*)debut;
  while ((long)((j < fin))) {
    tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
    kk = (void*)"";
    if ((long)((((Liste*)tt)->len > 2))) {
      kk = (void*)((Liste*)tt)->data[(long)2];
    }
    if ((long)(((((((kk == "afficher") || (kk == "afficher_abstrait")) || (kk == "retour")) || (kk == "retour_abstrait")) || (kk == "affect")) || (kk == "expr")))) {
      n = (void*)((long)(n) + (long)(1));
    }
    if ((long)(((kk == "saut_si_faux") || (kk == "saut_si_faux_abstrait")))) {
      ret = (void*)sb_cherche_retour(ll, ops0, ((long)(j) + (long)(1)), fin, j);
      if ((long)((ret >= 0))) {
        n = (void*)((long)(n) + (long)(1));
        j = (void*)ret;
      } else {
        sortie = (void*)sb_ligne_de_instr(ll, ops0, fin, NULL);
        n = (void*)((long)(n) + (long)(1));
        if ((long)(((long)((sortie > j)) + (long)(1)))) {
          j = (void*)((long)(sortie) - (long)(1));
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)n;
  return NULL;
}

void* sb_instrs(void* ll, void* ops0, void* debut, void* fin, void* noms, void* desc, void* base) {
  return (void*)"";
  return NULL;
}

void* sb_kind(void* l) {
  return (void*)"";
  return NULL;
}

void* sb_tok(void* l, void* i) {
  return (void*)"";
  return NULL;
}

void* sb_module_avec(void* rir, void* src) {
  return (void*)"";
  return NULL;
}

void* sb_module(void* rir) {
  return (void*)sb_module_avec(rir, "");
  return NULL;
}

void* mc_elf_hex(void) {
Liste* tmp211 = liste_new(1);
tmp211->data[0] = (long)"";
  return (void*)tmp211;
  return NULL;
}

void* g5_lay_v(void* k) {
  return (void*)0;
  return NULL;
}

void* RET_I(void) {
  return (void*)0;
  return NULL;
}

void* SVC_I(void) {
  return (void*)0;
  return NULL;
}

void* addi(void* rd, void* rn, void* im) {
  return (void*)0;
  return NULL;
}

void* addr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* andr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* cmpi(void* rn, void* im) {
  return (void*)0;
  return NULL;
}

void* cmpr(void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(3942645791) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32));
  return NULL;
}

void* cset(void* rd, void* cond) {
  void* inv = NULL;
  inv = (void*)((long)(cond) + (long)(1));
  if ((long)((((long)(cond) % (long)(2)) == 1))) {
    inv = (void*)((long)(cond) - (long)(1));
  }
  return (void*)((long)(((long)(((long)(2594113504) + (long)(inv))) * (long)(4096))) + (long)(rd));
  return NULL;
}

void* eorr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* g4_entier_ou_zero(void* s) {
  return (void*)0;
  return NULL;
}

void* g4_lignes(void* s) {
  void* n = NULL;
  void* ln = NULL;
  void* p = NULL;
  void* deb = NULL;
  void* res = NULL;
  void* ligne = NULL;
Liste* tmp212 = liste_new(1);
tmp212->data[0] = (long)"";
  res = (void*)tmp212;
  n = (void*)((Liste*)s)->len;
  deb = (void*)0;
  p = (void*)mc_scan_pos(s, "\\n", 0);
  while ((long)((p >= 0))) {
    ligne = (void*)NULL;
    ln = (void*)((Liste*)ligne)->len;
    if ((long)(((ln > 0) && (0 == "\\r")))) {
      ligne = (void*)NULL;
    }
liste_joindre((Liste*)res, (long)ligne);
    res;
    deb = (void*)((long)(p) + (long)(1));
    p = (void*)mc_scan_pos(s, "\\n", deb);
  }
  ligne = (void*)NULL;
  ln = (void*)((Liste*)ligne)->len;
  if ((long)(((ln > 0) && (0 == "\\r")))) {
    ligne = (void*)NULL;
  }
liste_joindre((Liste*)res, (long)ligne);
  res;
  return (void*)res;
  return NULL;
}

void* g4_pos(void* s, void* mot) {
  return (void*)0;
  return NULL;
}

void* g4_ratio_texte(void* tok) {
  return (void*)"";
  return NULL;
}

void* g4_trim(void* s) {
  return (void*)"";
  return NULL;
}

void* g5_alloc_inline(void) {
  return (void*)0;
  return NULL;
}

void* g5_argoff(void* i, void* d) {
  return (void*)0;
  return NULL;
}

void* g5_asr3(void* rd, void* rn) {
  return (void*)((long)(((long)(((long)(2470706176) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_assemble(void* parts, void* attendu) {
  return (void*)"";
  return NULL;
}

void* g5_atom_len(void* t, void* p) {
  if ((long)(((p < 0) || (p >= ((Liste*)t)->len)))) {
    return (void*)0;
  }
  if ((long)((((Liste*)t)->data[(long)p] == "("))) {
    return (void*)((long)(g5_skip_expr(t, p)) - (long)(p));
  }
  if ((long)((((((((((Liste*)t)->data[(long)p] == "slot") || (((Liste*)t)->data[(long)p] == "entier")) || (((Liste*)t)->data[(long)p] == "n")) || (((Liste*)t)->data[(long)p] == "flottant")) || (((Liste*)t)->data[(long)p] == "chaine")) || (((Liste*)t)->data[(long)p] == "s")) || (((Liste*)t)->data[(long)p] == "b")))) {
    return (void*)2;
  }
  return (void*)1;
  return NULL;
}

void* g5_branch(void* kind, void* l) {
  return (void*)0;
  return NULL;
}

void* g5_branch_off(void* kind, void* off) {
  return (void*)0;
  return NULL;
}

void* g5_cible(void* f, void* tok) {
  return (void*)0;
  return NULL;
}

void* g5_op_slot(void* op, void* f, void* sl) {
  return (void*)0;
  return NULL;
}

void* g5_op_ecrit(void* op, void* f, void* sl) {
  return (void*)0;
  return NULL;
}

void* g5_op_app(void* op) {
  return (void*)0;
  return NULL;
}

void* g5_est_incr(void* op, void* sl) {
  void* t = NULL;
  t = (void*)g5_tokens(op);
  if ((long)((((Liste*)t)->len != 12))) {
    return (void*)0;
  }
  if ((long)(((((Liste*)t)->data[(long)0] != "affect") || (((Liste*)t)->data[(long)1] != "slot")))) {
    return (void*)0;
  }
  if ((long)((g4_entier_ou_zero(((Liste*)t)->data[(long)2]) != sl))) {
    return (void*)0;
  }
  if ((long)(((((((Liste*)t)->data[(long)3] != "=") || (((Liste*)t)->data[(long)4] != "(")) || (((Liste*)t)->data[(long)5] != "bin")) || (((Liste*)t)->data[(long)6] != "+")))) {
    return (void*)0;
  }
  if ((long)(((((Liste*)t)->data[(long)7] != "slot") || (g4_entier_ou_zero(((Liste*)t)->data[(long)8]) != sl)))) {
    return (void*)0;
  }
  if ((long)((((((Liste*)t)->data[(long)9] != "entier") || (((Liste*)t)->data[(long)10] != "1")) || (((Liste*)t)->data[(long)11] != ")")))) {
    return (void*)0;
  }
  return (void*)1;
  return NULL;
}

void* g5_essai_boucle(void* f, void* i, void* principal, void* printl, void* exitl) {
  void* opc = NULL;
  void* g5_ops = NULL;
  void* j = NULL;
  void* lfast = NULL;
  void* t = NULL;
  void* jt = NULL;
  void* so = NULL;
  void* c = NULL;
  void* g5_fnop = NULL;
  void* bo = NULL;
  void* T = NULL;
  void* lgen = NULL;
  void* ninc = NULL;
  void* K = NULL;
  void* op = NULL;
  void* incpos = NULL;
  void* bt = NULL;
  void* X = NULL;
  void* lexit = NULL;
  void* g5_oplbl = NULL;
  void* st = NULL;
  void* g5_fop = NULL;
  void* g5_err = NULL;
  op = (void*)((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(i))];
  if ((long)((g5_sub(op, 0, 12) != "saut_si_faux"))) {
    return (void*)((long)(0) - (long)(1));
  }
  t = (void*)g5_tokens(op);
  if ((long)((((Liste*)t)->len < 10))) {
    return (void*)((long)(0) - (long)(1));
  }
  T = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)1]);
  if ((long)((((long)((T <= i)) + (long)(2)) || (T > ((Liste*)g5_fnop)->data[(long)f])))) {
    return (void*)((long)(0) - (long)(1));
  }
  jt = (void*)g5_tokens(((Liste*)g5_ops)->data[(long)((long)(((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(T))) - (long)(1))]);
  if ((long)((((Liste*)jt)->len < 2))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)(((((Liste*)jt)->data[(long)0] != "saut") || (g4_entier_ou_zero(((Liste*)jt)->data[(long)1]) != i)))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)(((((Liste*)t)->data[(long)2] != "(") || (((Liste*)t)->data[(long)3] != "bin")))) {
    return (void*)((long)(0) - (long)(1));
  }
  opc = (void*)((Liste*)t)->data[(long)4];
  if ((long)(((opc != "<") && (opc != "<=")))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)(((((Liste*)t)->data[(long)5] != "slot") || (((Liste*)t)->data[(long)7] != "slot")))) {
    return (void*)((long)(0) - (long)(1));
  }
  K = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)6]);
  X = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)8]);
  if ((long)((K == X))) {
    return (void*)((long)(0) - (long)(1));
  }
  ninc = (void*)0;
  incpos = (void*)((long)(0) - (long)(1));
  j = (void*)((long)(i) + (long)(1));
  while ((long)(((long)((j < T)) - (long)(1)))) {
    bo = (void*)((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(j))];
    bt = (void*)g5_tokens(bo);
    if ((long)((((Liste*)bt)->len == 0))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)(((((Liste*)bt)->data[(long)0] == "retour") || (((Liste*)bt)->data[(long)0] == "retour_abstrait")))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)(((((Liste*)bt)->data[(long)0] == "saut") || (g5_sub(((Liste*)bt)->data[(long)0], 0, 12) == "saut_si_faux")))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)(((((Liste*)bt)->data[(long)0] == "afficher") || (((Liste*)bt)->data[(long)0] == "afficher_abstrait")))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((g5_est_incr(bo, K) == 1))) {
      ninc = (void*)((long)(ninc) + (long)(1));
      incpos = (void*)j;
    } else {
      if ((long)((g5_op_ecrit(bo, f, K) == 1))) {
        return (void*)((long)(0) - (long)(1));
      }
      if ((long)((g5_op_slot(bo, f, X) == 1))) {
        return (void*)((long)(0) - (long)(1));
      }
      if ((long)(((f == principal) && (g5_op_app(bo) == 1)))) {
        return (void*)((long)(0) - (long)(1));
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)(((ninc != 1) || ((long)((incpos != T)) - (long)(2))))) {
    return (void*)((long)(0) - (long)(1));
  }
  j = (void*)0;
  while ((long)((j < ((Liste*)g5_fnop)->data[(long)f]))) {
    so = (void*)((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(j))];
    if ((long)((g5_sub(so, 0, 4) == "saut"))) {
      st = (void*)g5_tokens(so);
      c = (void*)g4_entier_ou_zero(((Liste*)st)->data[(long)1]);
      if ((long)(((c > i) && ((long)((c <= T)) - (long)(1))))) {
        return (void*)((long)(0) - (long)(1));
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  g5_mark(((Liste*)g5_oplbl)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(i))]);
  g5_read_slot(f, X);
  g5_emit(orrr(1, 31, 0));
  g5_read_slot(f, K);
  lfast = (void*)g5_next(1);
  lexit = (void*)g5_next(2);
  lgen = (void*)g5_next(3);
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 0));
  g5_branch(101, lgen);
  g5_emit(g5_tagbits(2, 1));
  g5_emit(cmpi(2, 0));
  g5_branch(101, lgen);
  g5_mark(lfast);
  g5_read_slot(f, X);
  g5_emit(orrr(1, 31, 0));
  g5_read_slot(f, K);
  g5_emit(cmpr(0, 1));
  if ((long)((opc == "<"))) {
    g5_branch(110, lexit);
  } else {
    g5_branch(112, lexit);
  }
  j = (void*)((long)(i) + (long)(1));
  while ((long)(((long)((j < T)) - (long)(1)))) {
    bo = (void*)((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(j))];
    g5_mark(((Liste*)g5_oplbl)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(j))]);
    if ((long)((g5_est_incr(bo, K) == 0))) {
      g5_op(bo, f, principal, printl, exitl);
      if ((long)((((Liste*)g5_err)->len > 0))) {
        return (void*)((long)(0) - (long)(1));
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  g5_read_slot(f, K);
  g5_emit(addi(0, 0, 8));
  g5_write_slot(f, K);
  g5_branch(0, lfast);
  g5_mark(lexit);
  g5_branch(0, g5_cible(f, ((Liste*)t)->data[(long)1]));
  g5_mark(lgen);
  j = (void*)i;
  while ((long)((j < T))) {
    if ((long)(((long)((j == T)) - (long)(1)))) {
      g5_mark(((Liste*)g5_oplbl)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(j))]);
    }
    g5_op(((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(j))], f, principal, printl, exitl);
    if ((long)((((Liste*)g5_err)->len > 0))) {
      return (void*)((long)(0) - (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)T;
  return NULL;
}

void* g5_layout(void* f) {
  return (void*)0;
  return NULL;
}

void* g5_compile_fonction(void* f, void* principal, void* printl, void* exitl) {
  return (void*)0;
  return NULL;
}

void* g5_cond(void* op) {
  return (void*)0;
  return NULL;
}

void* g5_const_clear(void* f) {
  return (void*)0;
  return NULL;
}

void* g5_cps(void* s) {
  void* n = NULL;
  void* bj = NULL;
  void* r = NULL;
  void* ok = NULL;
  void* j = NULL;
  void* k = NULL;
  void* b0 = NULL;
  void* i = NULL;
Liste* tmp213 = liste_new(1);
tmp213->data[0] = (long)0;
  r = (void*)tmp213;
  n = (void*)((Liste*)s)->len;
  i = (void*)0;
  while ((long)((i < n))) {
    b0 = (void*)NULL;
    k = (void*)1;
    if ((long)(((b0 >= 194) && (b0 <= 223)))) {
      k = (void*)2;
    }
    if ((long)(((b0 >= 224) && (b0 <= 239)))) {
      k = (void*)3;
    }
    if ((long)(((b0 >= 240) && (b0 <= 244)))) {
      k = (void*)4;
    }
    ok = (void*)1;
    j = (void*)1;
    while ((long)((j < k))) {
      if ((long)((((long)(i) + (long)(j)) >= n))) {
        ok = (void*)0;
      } else {
        bj = (void*)NULL;
        if ((long)(((bj < 128) || (bj > 191)))) {
          ok = (void*)0;
        }
      }
      j = (void*)((long)(j) + (long)(1));
    }
    if ((long)(((ok == 1) && (k == 2)))) {
liste_joindre((Liste*)r, (long)((long)(((long)(((long)(((long)(b0) - (long)(192))) * (long)(64))) + (long)(0))) - (long)(128)));
      r;
      i = (void*)((long)(i) + (long)(2));
    } else {
      if ((long)(((ok == 1) && (k == 3)))) {
liste_joindre((Liste*)r, (long)((long)(((long)(((long)(((long)(((long)(((long)(b0) - (long)(224))) * (long)(4096))) + (long)(((long)(0) - (long)(128))))) * (long)(64))) + (long)(0))) - (long)(128)));
        r;
        i = (void*)((long)(i) + (long)(3));
      } else {
        if ((long)(((ok == 1) && (k == 4)))) {
liste_joindre((Liste*)r, (long)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(b0) - (long)(240))) * (long)(262144))) + (long)(((long)(0) - (long)(128))))) * (long)(4096))) + (long)(((long)(0) - (long)(128))))) * (long)(64))) + (long)(0))) - (long)(128)));
          r;
          i = (void*)((long)(i) + (long)(4));
        } else {
liste_joindre((Liste*)r, (long)b0);
          r;
          i = (void*)((long)(i) + (long)(1));
        }
      }
    }
  }
  return (void*)r;
  return NULL;
}

void* g5_elf(void* g5_code_patche) {
  void* nchunks = NULL;
  void* heap = NULL;
  void* fsz = NULL;
  void* z = NULL;
  void* parts = NULL;
  void* j = NULL;
  void* code_off = NULL;
  void* chunk = NULL;
  void* base = NULL;
  void* i = NULL;
  base = (void*)4194304;
  heap = (void*)1610612736;
  code_off = (void*)176;
  fsz = (void*)((long)(((long)(code_off) + (long)(4))) * (long)(((long)(((Liste*)g5_code_patche)->len) - (long)(1))));
Liste* tmp214 = liste_new(1);
tmp214->data[0] = (long)"";
  parts = (void*)tmp214;
liste_joindre((Liste*)parts, (long)((long)(((long)(((long)(((long)(((long)(0) + (long)("ELF"))) + (long)(0))) + (long)(0))) + (long)(0))) + (long)(0)));
  parts;
  z = (void*)0;
  while ((long)((z < 8))) {
liste_joindre((Liste*)parts, (long)0);
    parts;
    z = (void*)((long)(z) + (long)(1));
  }
liste_joindre((Liste*)parts, (long)((long)(((long)(u16le(2)) + (long)(u16le(183)))) + (long)(u32le(1))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(((long)(((long)(u64le(((long)(base) + (long)(code_off)))) + (long)(u64le(64)))) + (long)(u64le(0)))) + (long)(u32le(0))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(((long)(((long)(((long)(((long)(u16le(64)) + (long)(u16le(56)))) + (long)(u16le(2)))) + (long)(u16le(0)))) + (long)(u16le(0)))) + (long)(u16le(0))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(u32le(1)) + (long)(u32le(5))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(((long)(u64le(0)) + (long)(u64le(base)))) + (long)(u64le(base))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(((long)(u64le(fsz)) + (long)(u64le(fsz)))) + (long)(u64le(4096))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(u32le(1)) + (long)(u32le(6))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(((long)(u64le(0)) + (long)(u64le(heap)))) + (long)(u64le(heap))));
  parts;
liste_joindre((Liste*)parts, (long)((long)(((long)(u64le(0)) + (long)(u64le(137438953472)))) + (long)(u64le(4096))));
  parts;
  nchunks = (void*)0;
  i = (void*)1;
  while ((long)((i < ((Liste*)g5_code_patche)->len))) {
    chunk = (void*)"";
    j = (void*)0;
    while ((long)(((j < 32) && (((long)(i) + (long)(j)) < ((Liste*)g5_code_patche)->len)))) {
      chunk = (void*)((long)(chunk) + (long)(u32le(((Liste*)g5_code_patche)->data[(long)((long)(i) + (long)(j))])));
      j = (void*)((long)(j) + (long)(1));
    }
liste_joindre((Liste*)parts, (long)chunk);
    parts;
    nchunks = (void*)((long)(nchunks) + (long)(1));
    i = (void*)((long)(i) + (long)(32));
  }
  return (void*)g5_assemble(parts, ((long)(18) + (long)(nchunks)));
  return NULL;
}

void* g5_emit(void* w) {
  void* g5_meta = NULL;
  void* g5_code = NULL;
liste_joindre((Liste*)g5_code, (long)g5_wrap(w, 4294967296));
  g5_code;
liste_joindre((Liste*)g5_meta, (long)"");
  g5_meta;
  return (void*)((long)(((Liste*)g5_code)->len) - (long)(1));
  return NULL;
}

void* g5_emit_abs(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  g5_emit(cmpi(0, 0));
  g5_branch(110, ((long)(lbl) + (long)(1)));
  g5_emit(subr(0, 31, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_addsp(void* sz) {
  return (void*)0;
  return NULL;
}

void* g5_emit_alloc(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_argument(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_bigadd(void* lbl) {
  g5_mark(lbl);
  g5_emit(orrr(4, 31, 1));
  g5_emit(orrr(5, 31, 0));
  g5_emit(g5_masktag(6, 4));
  g5_emit(g5_masktag(7, 5));
  g5_emit(ldroff(8, 6, 8));
  g5_emit(ldroff(10, 7, 8));
  g5_emit(ldroff(11, 6, 16));
  g5_emit(ldroff(12, 7, 16));
  g5_emit(cmpr(8, 10));
  g5_branch(101, ((long)(lbl) + (long)(12)));
  g5_emit(orrr(13, 31, 11));
  g5_emit(cmpr(11, 12));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(orrr(13, 31, 12));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(addi(3, 13, 1));
  g5_emit(movz(0, 8));
  g5_emit(mulr(3, 3, 0));
  g5_emit(addi(0, 3, 24));
  g5_alloc_inline();
  g5_emit(orrr(14, 31, 0));
  g5_emit(movz(0, 3));
  g5_emit(stroff(0, 14, 0));
  g5_emit(stroff(8, 14, 8));
  g5_emit(addi(0, 6, 24));
  g5_emit(addi(1, 7, 24));
  g5_emit(addi(2, 14, 24));
  g5_emit(movz(3, 0));
  g5_emit(movz(15, 0));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(3, 13));
  g5_branch(110, ((long)(lbl) + (long)(10)));
  g5_emit(cmpr(3, 11));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(ldroff(9, 0, 0));
  g5_branch(0, ((long)(lbl) + (long)(5)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(movz(9, 0));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(cmpr(3, 12));
  g5_branch(110, ((long)(lbl) + (long)(6)));
  g5_emit(ldroff(10, 1, 0));
  g5_branch(0, ((long)(lbl) + (long)(7)));
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(movz(10, 0));
  g5_mark(((long)(lbl) + (long)(7)));
  g5_emit(addr(9, 9, 10));
  g5_emit(addr(9, 9, 15));
  g5_load(10, 1000000000);
  g5_emit(cmpr(9, 10));
  g5_branch(111, ((long)(lbl) + (long)(8)));
  g5_emit(subr(9, 9, 10));
  g5_emit(movz(15, 1));
  g5_branch(0, ((long)(lbl) + (long)(9)));
  g5_mark(((long)(lbl) + (long)(8)));
  g5_emit(movz(15, 0));
  g5_mark(((long)(lbl) + (long)(9)));
  g5_emit(stroff(9, 2, 0));
  g5_emit(addi(0, 0, 8));
  g5_emit(addi(1, 1, 8));
  g5_emit(addi(2, 2, 8));
  g5_emit(addi(3, 3, 1));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(10)));
  g5_emit(cmpi(15, 0));
  g5_branch(100, ((long)(lbl) + (long)(11)));
  g5_emit(movz(0, 1));
  g5_emit(stroff(0, 2, 0));
  g5_emit(addi(13, 13, 1));
  g5_mark(((long)(lbl) + (long)(11)));
  g5_emit(stroff(13, 14, 16));
  g5_emit(g5_tag1(0, 14));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(12)));
  g5_emit(cmpr(11, 12));
  g5_branch(100, ((long)(lbl) + (long)(15)));
  g5_branch(110, ((long)(lbl) + (long)(14)));
  g5_mark(((long)(lbl) + (long)(13)));
  g5_emit(orrr(0, 31, 5));
  g5_emit(orrr(1, 31, 4));
  g5_emit(orrr(8, 31, 10));
  g5_emit(orrr(11, 31, 12));
  g5_branch(0, ((long)(lbl) + (long)(21)));
  g5_mark(((long)(lbl) + (long)(14)));
  g5_emit(orrr(0, 31, 4));
  g5_emit(orrr(1, 31, 5));
  g5_branch(0, ((long)(lbl) + (long)(21)));
  g5_mark(((long)(lbl) + (long)(15)));
  g5_emit(addi(0, 6, 24));
  g5_emit(addi(1, 7, 24));
  g5_emit(movz(6, 1));
  g5_mark(((long)(lbl) + (long)(33)));
  g5_emit(cmpr(6, 11));
  g5_branch(110, ((long)(lbl) + (long)(34)));
  g5_emit(addi(0, 0, 8));
  g5_emit(addi(1, 1, 8));
  g5_emit(addi(6, 6, 1));
  g5_branch(0, ((long)(lbl) + (long)(33)));
  g5_mark(((long)(lbl) + (long)(34)));
  g5_emit(orrr(3, 31, 11));
  g5_mark(((long)(lbl) + (long)(16)));
  g5_emit(cmpi(3, 0));
  g5_branch(100, ((long)(lbl) + (long)(20)));
  g5_emit(ldroff(9, 0, 0));
  g5_emit(ldroff(7, 1, 0));
  g5_emit(cmpr(9, 7));
  g5_branch(100, ((long)(lbl) + (long)(17)));
  g5_branch(111, ((long)(lbl) + (long)(18)));
  g5_branch(0, ((long)(lbl) + (long)(19)));
  g5_mark(((long)(lbl) + (long)(17)));
  g5_emit(subi(0, 0, 8));
  g5_emit(subi(1, 1, 8));
  g5_emit(subi(3, 3, 1));
  g5_branch(0, ((long)(lbl) + (long)(16)));
  g5_mark(((long)(lbl) + (long)(18)));
  g5_branch(0, ((long)(lbl) + (long)(13)));
  g5_mark(((long)(lbl) + (long)(19)));
  g5_branch(0, ((long)(lbl) + (long)(14)));
  g5_mark(((long)(lbl) + (long)(20)));
  g5_branch(0, ((long)(lbl) + (long)(14)));
  g5_mark(((long)(lbl) + (long)(21)));
  g5_emit(g5_masktag(6, 0));
  g5_emit(g5_masktag(7, 1));
  g5_emit(ldroff(12, 7, 16));
  g5_emit(movz(0, 8));
  g5_emit(mulr(0, 11, 0));
  g5_emit(addi(0, 0, 24));
  g5_alloc_inline();
  g5_emit(orrr(14, 31, 0));
  g5_emit(movz(0, 3));
  g5_emit(stroff(0, 14, 0));
  g5_emit(stroff(8, 14, 8));
  g5_emit(addi(0, 6, 24));
  g5_emit(addi(1, 7, 24));
  g5_emit(addi(2, 14, 24));
  g5_emit(movz(3, 0));
  g5_emit(movz(15, 0));
  g5_mark(((long)(lbl) + (long)(22)));
  g5_emit(cmpr(3, 11));
  g5_branch(110, ((long)(lbl) + (long)(23)));
  g5_emit(ldroff(9, 0, 0));
  g5_emit(cmpr(3, 12));
  g5_branch(110, ((long)(lbl) + (long)(24)));
  g5_emit(ldroff(10, 1, 0));
  g5_branch(0, ((long)(lbl) + (long)(25)));
  g5_mark(((long)(lbl) + (long)(24)));
  g5_emit(movz(10, 0));
  g5_mark(((long)(lbl) + (long)(25)));
  g5_emit(subr(9, 9, 10));
  g5_emit(subr(9, 9, 15));
  g5_emit(cmpi(9, 0));
  g5_branch(110, ((long)(lbl) + (long)(26)));
  g5_load(10, 1000000000);
  g5_emit(addr(9, 9, 10));
  g5_emit(movz(15, 1));
  g5_branch(0, ((long)(lbl) + (long)(27)));
  g5_mark(((long)(lbl) + (long)(26)));
  g5_emit(movz(15, 0));
  g5_mark(((long)(lbl) + (long)(27)));
  g5_emit(stroff(9, 2, 0));
  g5_emit(addi(0, 0, 8));
  g5_emit(addi(1, 1, 8));
  g5_emit(addi(2, 2, 8));
  g5_emit(addi(3, 3, 1));
  g5_branch(0, ((long)(lbl) + (long)(22)));
  g5_mark(((long)(lbl) + (long)(23)));
  g5_emit(orrr(13, 31, 11));
  g5_emit(addi(2, 14, 24));
  g5_emit(movz(10, 1));
  g5_mark(((long)(lbl) + (long)(28)));
  g5_emit(cmpr(10, 13));
  g5_branch(110, ((long)(lbl) + (long)(29)));
  g5_emit(addi(2, 2, 8));
  g5_emit(addi(10, 10, 1));
  g5_branch(0, ((long)(lbl) + (long)(28)));
  g5_mark(((long)(lbl) + (long)(29)));
  g5_mark(((long)(lbl) + (long)(30)));
  g5_emit(cmpi(13, 1));
  g5_branch(113, ((long)(lbl) + (long)(31)));
  g5_emit(ldroff(9, 2, 0));
  g5_emit(cmpi(9, 0));
  g5_branch(101, ((long)(lbl) + (long)(31)));
  g5_emit(subi(2, 2, 8));
  g5_emit(subi(13, 13, 1));
  g5_branch(0, ((long)(lbl) + (long)(30)));
  g5_mark(((long)(lbl) + (long)(31)));
  g5_emit(ldroff(9, 2, 0));
  g5_emit(cmpi(9, 0));
  g5_branch(101, ((long)(lbl) + (long)(32)));
  g5_emit(movz(0, 0));
  g5_emit(stroff(0, 14, 8));
  g5_mark(((long)(lbl) + (long)(32)));
  g5_emit(stroff(13, 14, 16));
  g5_emit(g5_tag1(0, 14));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_bigcmp(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_bigneg(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_bigpromote(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_bigmul(void* lbl) {
  void* lzerores = NULL;
  void* ltrim = NULL;
  void* lfin = NULL;
  void* lcarry = NULL;
  void* louter = NULL;
  void* lzeroend = NULL;
  void* louterend = NULL;
  void* lzero = NULL;
  void* linner = NULL;
  void* lcarryend = NULL;
  void* ltrimend = NULL;
  void* g5_next_tab = NULL;
  void* linnerend = NULL;
Table* tmp215 = table_new();
  g5_next_tab = (void*)tmp215;
  g5_mark(lbl);
  lzero = (void*)g5_next(1);
  lzeroend = (void*)g5_next(2);
  louter = (void*)g5_next(3);
  louterend = (void*)g5_next(4);
  linner = (void*)g5_next(5);
  linnerend = (void*)g5_next(6);
  lcarry = (void*)g5_next(7);
  lcarryend = (void*)g5_next(8);
  ltrim = (void*)g5_next(9);
  ltrimend = (void*)g5_next(10);
  lzerores = (void*)g5_next(11);
  lfin = (void*)g5_next(12);
  g5_emit(g5_masktag(6, 1));
  g5_emit(g5_masktag(7, 0));
  g5_emit(ldroff(8, 6, 8));
  g5_emit(ldroff(9, 7, 8));
  g5_emit(eorr(10, 8, 9));
  g5_emit(ldroff(11, 6, 16));
  g5_emit(ldroff(12, 7, 16));
  g5_emit(addr(13, 11, 12));
  g5_emit(addi(13, 13, 1));
  g5_emit(movz(2, 8));
  g5_emit(mulr(0, 13, 2));
  g5_emit(addi(0, 0, 24));
  g5_alloc_inline();
  g5_emit(orrr(14, 31, 0));
  g5_emit(movz(2, 3));
  g5_emit(stroff(2, 14, 0));
  g5_emit(stroff(10, 14, 8));
  g5_emit(stroff(13, 14, 16));
  g5_emit(addi(3, 14, 24));
  g5_emit(movz(4, 0));
  g5_emit(movz(5, 0));
  g5_mark(lzero);
  g5_emit(cmpr(5, 13));
  g5_branch(110, lzeroend);
  g5_emit(stroff(4, 3, 0));
  g5_emit(addi(3, 3, 8));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, lzero);
  g5_mark(lzeroend);
  g5_load(8, 1000000000);
  g5_emit(addi(1, 6, 24));
  g5_emit(movz(5, 0));
  g5_mark(louter);
  g5_emit(cmpr(5, 11));
  g5_branch(110, louterend);
  g5_emit(movz(15, 0));
  g5_emit(ldroff(4, 1, 0));
  g5_emit(addi(3, 14, 24));
  g5_emit(movz(2, 8));
  g5_emit(mulr(2, 2, 5));
  g5_emit(addr(3, 3, 2));
  g5_emit(addi(2, 7, 24));
  g5_emit(movz(16, 0));
  g5_mark(linner);
  g5_emit(cmpr(16, 12));
  g5_branch(110, linnerend);
  g5_emit(ldroff(17, 2, 0));
  g5_emit(ldroff(0, 3, 0));
  g5_emit(mulr(13, 4, 17));
  g5_emit(addr(13, 13, 15));
  g5_emit(addr(0, 0, 13));
  g5_emit(udivr(17, 0, 8));
  g5_emit(msubr(13, 17, 8, 0));
  g5_emit(stroff(13, 3, 0));
  g5_emit(orrr(15, 31, 17));
  g5_emit(addi(2, 2, 8));
  g5_emit(addi(3, 3, 8));
  g5_emit(addi(16, 16, 1));
  g5_branch(0, linner);
  g5_mark(linnerend);
  g5_mark(lcarry);
  g5_emit(cmpi(15, 0));
  g5_branch(100, lcarryend);
  g5_emit(ldroff(13, 3, 0));
  g5_emit(addr(0, 13, 15));
  g5_emit(udivr(17, 0, 8));
  g5_emit(msubr(13, 17, 8, 0));
  g5_emit(stroff(13, 3, 0));
  g5_emit(orrr(15, 31, 17));
  g5_emit(addi(3, 3, 8));
  g5_branch(0, lcarry);
  g5_mark(lcarryend);
  g5_emit(addi(1, 1, 8));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, louter);
  g5_mark(louterend);
  g5_emit(ldroff(13, 14, 16));
  g5_mark(ltrim);
  g5_emit(cmpi(13, 1));
  g5_branch(100, ltrimend);
  g5_emit(movz(2, 8));
  g5_emit(mulr(2, 13, 2));
  g5_emit(subi(2, 2, 8));
  g5_emit(addr(2, 14, 2));
  g5_emit(addi(2, 2, 24));
  g5_emit(ldroff(3, 2, 0));
  g5_emit(cmpi(3, 0));
  g5_branch(101, ltrimend);
  g5_emit(subi(13, 13, 1));
  g5_branch(0, ltrim);
  g5_mark(ltrimend);
  g5_emit(stroff(13, 14, 16));
  g5_mark(lzerores);
  g5_emit(cmpi(13, 1));
  g5_branch(110, lfin);
  g5_emit(ldroff(3, 14, 24));
  g5_emit(cmpi(3, 0));
  g5_branch(100, lfin);
  g5_emit(movz(2, 0));
  g5_emit(stroff(2, 14, 8));
  g5_mark(lfin);
  g5_emit(orrr(0, 31, 14));
  g5_emit(g5_tag1(0, 0));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_chbig(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_car(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(10, 0));
  g5_emit(movz(11, 1));
  g5_emit(cmpi(10, 128));
  g5_branch(111, ((long)(lbl) + (long)(4)));
  g5_emit(movz(11, 2));
  g5_emit(cmpi(10, 2048));
  g5_branch(111, ((long)(lbl) + (long)(4)));
  g5_emit(movz(11, 3));
  g5_load(12, 65536);
  g5_emit(cmpr(10, 12));
  g5_branch(111, ((long)(lbl) + (long)(4)));
  g5_emit(movz(11, 4));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_load(0, 24);
  g5_alloc_inline();
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 0, 0));
  g5_emit(orrr(1, 31, 11));
  g5_emit(stroff(1, 0, 8));
  g5_emit(cmpi(11, 2));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(cmpi(11, 3));
  g5_branch(100, ((long)(lbl) + (long)(2)));
  g5_emit(cmpi(11, 4));
  g5_branch(100, ((long)(lbl) + (long)(3)));
  g5_emit(orrr(1, 31, 10));
  g5_emit(strbio(1, 0, 16));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(movz(2, 64));
  g5_emit(udivr(3, 10, 2));
  g5_emit(msubr(4, 3, 2, 10));
  g5_emit(addi(3, 3, 192));
  g5_emit(addi(4, 4, 128));
  g5_emit(strbio(3, 0, 16));
  g5_emit(strbio(4, 0, 17));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(movz(2, 4096));
  g5_emit(udivr(3, 10, 2));
  g5_emit(movz(2, 64));
  g5_emit(udivr(4, 10, 2));
  g5_emit(msubr(5, 4, 2, 10));
  g5_emit(msubr(6, 3, 2, 4));
  g5_emit(addi(3, 3, 224));
  g5_emit(addi(5, 5, 128));
  g5_emit(addi(6, 6, 128));
  g5_emit(strbio(3, 0, 16));
  g5_emit(strbio(6, 0, 17));
  g5_emit(strbio(5, 0, 18));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(3)));
  g5_load(2, 262144);
  g5_emit(udivr(3, 10, 2));
  g5_load(2, 4096);
  g5_emit(udivr(4, 10, 2));
  g5_emit(movz(2, 64));
  g5_emit(udivr(5, 10, 2));
  g5_emit(msubr(6, 5, 2, 10));
  g5_emit(msubr(7, 4, 2, 5));
  g5_load(2, 64);
  g5_emit(msubr(8, 3, 2, 4));
  g5_emit(addi(3, 3, 240));
  g5_emit(addi(6, 6, 128));
  g5_emit(addi(7, 7, 128));
  g5_emit(addi(8, 8, 128));
  g5_emit(strbio(3, 0, 16));
  g5_emit(strbio(8, 0, 17));
  g5_emit(strbio(7, 0, 18));
  g5_emit(strbio(6, 0, 19));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_cat(void* lbl) {
  void* lla = NULL;
  void* ldn = NULL;
  void* lnb = NULL;
  void* lwa = NULL;
  void* llb = NULL;
  void* lga = NULL;
  void* lgb = NULL;
  void* lwb = NULL;
  void* lna = NULL;
  void* laa = NULL;
  g5_mark(lbl);
  lna = (void*)g5_next(1);
  lga = (void*)g5_next(2);
  lnb = (void*)g5_next(3);
  lgb = (void*)g5_next(4);
  lla = (void*)g5_next(5);
  laa = (void*)g5_next(6);
  llb = (void*)g5_next(7);
  ldn = (void*)g5_next(8);
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 1));
  g5_branch(101, lna);
  g5_emit(g5_masktag(6, 0));
  g5_emit(ldroff(8, 6, 8));
  g5_branch(0, lga);
  g5_mark(lna);
  g5_emit(movz(6, 0));
  g5_emit(movz(8, 0));
  g5_mark(lga);
  g5_emit(g5_tagbits(2, 1));
  g5_emit(cmpi(2, 1));
  g5_branch(101, lnb);
  g5_emit(g5_masktag(7, 1));
  g5_emit(ldroff(11, 7, 8));
  g5_branch(0, lgb);
  g5_mark(lnb);
  g5_emit(movz(7, 0));
  g5_emit(movz(11, 0));
  g5_mark(lgb);
  g5_emit(addr(10, 8, 11));
  g5_emit(addi(2, 10, 7));
  g5_emit(g5_lsr3(2, 2));
  g5_emit(g5_lsl3(2, 2));
  g5_emit(addi(2, 2, 16));
  g5_emit(orrr(0, 31, 2));
  g5_alloc_inline();
  g5_emit(orrr(5, 31, 0));
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 5, 0));
  g5_emit(orrr(1, 31, 10));
  g5_emit(stroff(1, 5, 8));
  g5_emit(movz(2, 0));
  lwa = (void*)g5_next(9);
  g5_mark(lwa);
  g5_emit(addi(3, 2, 8));
  g5_emit(cmpr(3, 8));
  g5_branch(112, lla);
  g5_emit(addi(9, 6, 16));
  g5_emit(ldrxr(4, 9, 2));
  g5_emit(addi(10, 5, 16));
  g5_emit(strxr(4, 10, 2));
  g5_emit(addi(2, 2, 8));
  g5_branch(0, lwa);
  g5_mark(lla);
  g5_emit(cmpr(2, 8));
  g5_branch(110, laa);
  g5_emit(addi(3, 2, 16));
  g5_emit(ldrbr(4, 6, 3));
  g5_emit(strbr(4, 5, 3));
  g5_emit(addi(2, 2, 1));
  g5_branch(0, lla);
  g5_mark(laa);
  g5_emit(addi(6, 8, 16));
  g5_emit(movz(2, 0));
  lwb = (void*)g5_next(10);
  g5_mark(lwb);
  g5_emit(addi(3, 2, 8));
  g5_emit(cmpr(3, 11));
  g5_branch(112, llb);
  g5_emit(addi(9, 7, 16));
  g5_emit(ldrxr(4, 9, 2));
  g5_emit(addr(9, 6, 2));
  g5_emit(strxr(4, 5, 9));
  g5_emit(addi(2, 2, 8));
  g5_branch(0, lwb);
  g5_mark(llb);
  g5_emit(cmpr(2, 11));
  g5_branch(110, ldn);
  g5_emit(addi(3, 2, 16));
  g5_emit(ldrbr(4, 7, 3));
  g5_emit(addr(3, 6, 2));
  g5_emit(strbr(4, 5, 3));
  g5_emit(addi(2, 2, 1));
  g5_branch(0, llb);
  g5_mark(ldn);
  g5_emit(g5_tag1(0, 5));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_ch(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_chbool(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_chmod(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_clex(void* lbl) {
  void* g5_RL = NULL;
  g5_mark(lbl);
  g5_emit(orrr(11, 31, 30));
  g5_emit(g5_tagbits(2, 1));
  g5_emit(cmpi(2, 1));
  g5_branch(101, ((long)(lbl) + (long)(4)));
  g5_emit(g5_masktag(12, 0));
  g5_emit(g5_masktag(13, 1));
  g5_emit(ldroff(14, 12, 8));
  g5_emit(ldroff(8, 12, 24));
  g5_emit(movz(15, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(cmpr(15, 14));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(addr(9, 15, 15));
  g5_emit(addr(9, 9, 9));
  g5_emit(addr(9, 9, 9));
  g5_emit(addr(1, 8, 9));
  g5_emit(ldroff(0, 1, 0));
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 1));
  g5_branch(101, ((long)(lbl) + (long)(8)));
  g5_emit(orrr(1, 31, 13));
  g5_branch(1, ((Liste*)g5_RL)->data[(long)13]);
  g5_emit(cmpi(0, 8));
  g5_branch(100, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(8)));
  g5_emit(addi(15, 15, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_load(0, 8);
  g5_emit(orrr(30, 31, 11));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(orrr(3, 31, 1));
  g5_emit(g5_masktag(12, 0));
  g5_emit(ldroff(14, 12, 8));
  g5_emit(ldroff(8, 12, 24));
  g5_emit(movz(15, 0));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(cmpr(15, 14));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(addr(9, 15, 15));
  g5_emit(addr(9, 9, 9));
  g5_emit(addr(9, 9, 9));
  g5_emit(addr(1, 8, 9));
  g5_emit(ldroff(0, 1, 0));
  g5_emit(cmpr(0, 3));
  g5_branch(100, ((long)(lbl) + (long)(3)));
  g5_emit(addi(15, 15, 1));
  g5_branch(0, ((long)(lbl) + (long)(5)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(movz(0, 0));
  g5_emit(orrr(30, 31, 11));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_cmp_value(void* c) {
  void* g5_run_aot = NULL;
  void* g5_replil = NULL;
  void* g5_RL = NULL;
  if ((long)((g5_run_aot == 1))) {
    g5_emit(g5_tagbits(2, 1));
    g5_emit(cmpi(2, 2));
    g5_branch(100, g5_replil);
    g5_emit(g5_tagbits(2, 0));
    g5_emit(cmpi(2, 2));
    g5_branch(100, g5_replil);
  }
  g5_emit(g5_tagbits(2, 1));
  g5_emit(cmpi(2, 1));
  g5_branch_off(100, 2);
  g5_branch_off(0, 8);
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 1));
  g5_branch_off(101, 5);
  g5_branch(1, ((Liste*)g5_RL)->data[(long)43]);
  g5_emit(cmpi(0, 0));
  g5_emit(cset(0, c));
  g5_branch_off(0, 13);
  g5_emit(g5_tagbits(2, 1));
  g5_emit(cmpi(2, 3));
  g5_branch_off(100, 7);
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 3));
  g5_branch_off(100, 4);
  g5_emit(cmpr(1, 0));
  g5_emit(cset(0, c));
  g5_branch_off(0, 4);
  g5_branch(1, ((Liste*)g5_RL)->data[(long)42]);
  g5_emit(cmpi(0, 0));
  g5_emit(cset(0, c));
  g5_emit(g5_lsl3(0, 0));
  return (void*)0;
  return NULL;
}

void* g5_emit_ecrire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_entier(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_execve(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldroff(7, 9, 8));
  g5_load(6, 1610612768);
  g5_emit(movz(2, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(cmpr(2, 7));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(addi(3, 2, 16));
  g5_emit(ldrbr(4, 9, 3));
  g5_emit(strbr(4, 6, 2));
  g5_emit(addi(2, 2, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(movz(5, 0));
  g5_emit(strbr(5, 6, 2));
  g5_load(3, 1610633216);
  g5_emit(stroff(6, 3, 0));
  g5_emit(stroff(5, 3, 8));
  g5_emit(stroff(5, 3, 16));
  g5_emit(orrr(0, 31, 6));
  g5_emit(orrr(1, 31, 3));
  g5_emit(addi(2, 3, 16));
  g5_emit(movz(8, 221));
  g5_emit(SVC_I());
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_alloue(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_lsr3(0, 0));
  g5_emit(addi(0, 0, 7));
  g5_emit(g5_masktag(0, 0));
  g5_emit(orrr(2, 31, 0));
  g5_load(9, gc_meta(0));
  g5_emit(ldroff(1, 9, 8));
  g5_emit(cmpi(1, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(ldroff(3, 1, 0));
  g5_emit(stroff(3, 9, 8));
  g5_emit(orrr(0, 31, 1));
  g5_emit(ldroff(3, 9, 24));
  g5_emit(addi(3, 3, 1));
  g5_emit(stroff(3, 9, 24));
  g5_emit(stroff(2, 0, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(orrr(0, 31, 2));
  g5_alloc_inline();
  g5_load(9, gc_meta(0));
  g5_emit(ldroff(3, 9, 16));
  g5_emit(addi(3, 3, 1));
  g5_emit(stroff(3, 9, 16));
  g5_load(2, 1);
  g5_emit(stroff(2, 0, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_liberer(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_restore(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_save(void* lbl) {
  g5_mark(lbl);
  g5_load(9, 1610612736);
  g5_emit(ldroff(0, 9, 0));
  g5_load(10, gc_meta(0));
  g5_emit(stroff(0, 10, 0));
  g5_emit(ldroff(1, 10, 32));
  g5_emit(addi(1, 1, 1));
  g5_emit(stroff(1, 10, 32));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_stats(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tasall(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_taslire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tasecrire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tascaselire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tascaseecrire(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(10, 1));
  g5_emit(g5_lsl3(10, 10));
  g5_emit(addr(10, 0, 10));
  g5_emit(cmpi(0, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(stroff(2, 10, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_graine(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_hasard(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(12, 0));
  g5_emit_rng_step();
  g5_emit(subi(9, 12, 1));
  g5_emit(andr(10, 12, 9));
  g5_emit(cmpi(10, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(umulh(0, 0, 12));
  g5_branch(0, ((long)(lbl) + (long)(2)));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(subi(10, 12, 1));
  g5_emit(andr(0, 0, 10));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_idx(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_inser(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_join(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_len(void* lbl) {
  void* lrap = NULL;
  g5_mark(lbl);
  g5_emit(g5_masktag(1, 0));
  g5_emit(ldroff(2, 1, 0));
  g5_emit(cmpi(2, 1));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(cmpi(2, 2));
  g5_branch(101, ((long)(lbl) + (long)(2)));
  g5_emit(ldroff(0, 1, 8));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(g5_masktag(9, 1));
  g5_emit(ldroff(10, 9, 8));
  g5_emit(movz(0, 0));
  g5_emit(movz(11, 0));
  lrap = (void*)g5_next(1);
  g5_emit(movz(14, 32896));
  g5_emit(movk(14, 32896, 1));
  g5_emit(movk(14, 32896, 2));
  g5_emit(movk(14, 32896, 3));
  g5_mark(lrap);
  g5_emit(addi(7, 11, 8));
  g5_emit(cmpr(7, 10));
  g5_branch(112, ((long)(lbl) + (long)(3)));
  g5_emit(addi(7, 11, 16));
  g5_emit(addr(7, 9, 7));
  g5_emit(ldroff(12, 7, 0));
  g5_emit(andr(12, 12, 14));
  g5_emit(cmpi(12, 0));
  g5_branch(101, ((long)(lbl) + (long)(3)));
  g5_emit(addi(0, 0, 8));
  g5_emit(addi(11, 11, 8));
  g5_branch(0, lrap);
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(11, 10));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(addi(7, 11, 16));
  g5_emit(ldrbr(12, 9, 7));
  g5_emit(cmpi(12, 128));
  g5_branch(111, ((long)(lbl) + (long)(6)));
  g5_emit(movz(13, 128));
  g5_emit(subr(13, 12, 13));
  g5_emit(cmpi(13, 64));
  g5_branch(111, ((long)(lbl) + (long)(5)));
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(addi(0, 0, 1));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(addi(11, 11, 1));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_lire_octets(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_lire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_max(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  g5_emit(g5_asr3(1, 1));
  g5_emit(cmpr(0, 1));
  g5_branch(110, ((long)(lbl) + (long)(1)));
  g5_emit(orrr(0, 31, 1));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_min(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_mmap(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_mprotect(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_nbargs(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_octetl(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_ordre(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_par(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_plist(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_print(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_quit(void* lbl) {
  void* g5_viderl = NULL;
  void* g5_run_aot = NULL;
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(orrr(19, 31, 0));
    g5_branch(1, g5_viderl);
    g5_emit(orrr(0, 31, 19));
  }
  g5_emit(movz(8, 93));
  g5_emit(SVC_I());
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_tampon(void* lbl) {
  void* lfin = NULL;
  void* g5_aot_cap = NULL;
  void* g5_replil = NULL;
  void* lcp = NULL;
  lcp = (void*)g5_next(1);
  lfin = (void*)g5_next(2);
  g5_mark(lbl);
  g5_load(2, 1610645504);
  g5_emit(ldroff(3, 2, 0));
  g5_emit(addr(4, 3, 1));
  g5_load(5, g5_aot_cap);
  g5_emit(cmpr(4, 5));
  g5_branch(108, g5_replil);
  g5_emit(addi(5, 3, 8));
  g5_emit(addr(5, 2, 5));
  g5_emit(movz(6, 0));
  g5_mark(lcp);
  g5_emit(cmpr(6, 1));
  g5_branch(110, lfin);
  g5_emit(ldrbr(7, 0, 6));
  g5_emit(strbr(7, 5, 6));
  g5_emit(addi(6, 6, 1));
  g5_branch(0, lcp);
  g5_mark(lfin);
  g5_emit(stroff(4, 2, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_vider(void* lbl) {
  void* lfin = NULL;
  lfin = (void*)g5_next(1);
  g5_mark(lbl);
  g5_load(9, 1610645504);
  g5_emit(ldroff(2, 9, 0));
  g5_emit(cmpi(2, 0));
  g5_branch(100, lfin);
  g5_emit(movz(0, 1));
  g5_emit(addi(1, 9, 8));
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  g5_mark(lfin);
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_repli(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_chemin_moteur(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_rng_core(void* z, void* a) {
  return (void*)0;
  return NULL;
}

void* g5_emit_rng_step(void) {
  return (void*)0;
  return NULL;
}

void* g5_emit_sous(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_strcmp(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_masktag(6, 1));
  g5_emit(g5_masktag(7, 0));
  g5_emit(ldroff(2, 6, 8));
  g5_emit(ldroff(3, 7, 8));
  g5_emit(movz(4, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(cmpr(4, 2));
  g5_branch(110, ((long)(lbl) + (long)(3)));
  g5_emit(cmpr(4, 3));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(addi(9, 4, 16));
  g5_emit(ldrbr(5, 6, 9));
  g5_emit(ldrbr(8, 7, 9));
  g5_emit(cmpr(5, 8));
  g5_branch(100, ((long)(lbl) + (long)(2)));
  g5_emit(cmpr(5, 8));
  g5_branch(111, ((long)(lbl) + (long)(5)));
  g5_emit(movz(0, 1));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(movz(0, 1));
  g5_emit(subr(0, 31, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(addi(4, 4, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(4, 3));
  g5_branch(110, ((long)(lbl) + (long)(7)));
  g5_emit(movz(0, 1));
  g5_emit(subr(0, 31, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(movz(0, 1));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(7)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_streq(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_stub0(void* lbl) {
  g5_mark(lbl);
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_stubs(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_subsp(void* sz) {
  return (void*)0;
  return NULL;
}

void* g5_emit_suppr(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_table(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_type(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_est_bool(void* t, void* p, void* f) {
  return (void*)0;
  return NULL;
}

void* g5_eval(void* t, void* pos, void* d, void* f) {
  void* rose_var_a0 = NULL;
  void* g5_fnmap = NULL;
  void* a2 = NULL;
  void* g5_run_aot = NULL;
  void* g5_flbl = NULL;
  void* a1 = NULL;
  void* lfinA = NULL;
  void* j = NULL;
  void* rec = NULL;
  void* pr = NULL;
  void* lit = NULL;
  void* li = NULL;
  void* nom = NULL;
  void* l2 = NULL;
  void* lsdiv = NULL;
  void* rat = NULL;
  void* lfinS = NULL;
  void* ld3 = NULL;
  void* c = NULL;
  void* lbl = NULL;
  void* mrec = NULL;
  void* kj = NULL;
  void* lstA = NULL;
  void* ll = NULL;
  void* npost = NULL;
  void* g5_replil = NULL;
  void* tk = NULL;
  void* lfound = NULL;
  void* bar = NULL;
  void* cap = NULL;
  void* lok = NULL;
  void* n = NULL;
  void* cpslit = NULL;
  void* lhz = NULL;
  void* ba = NULL;
  void* g5_bigmull = NULL;
  void* nb = NULL;
  void* ki = NULL;
  void* op = NULL;
  void* srec = NULL;
  void* l1 = NULL;
  void* boct = NULL;
  void* part = NULL;
  void* ld2 = NULL;
  void* lfaux = NULL;
  void* lbigA = NULL;
  void* ra = NULL;
  void* dc = NULL;
  void* v = NULL;
  void* lscan = NULL;
  void* g5_cheminl = NULL;
  void* lbig2 = NULL;
  void* lfin = NULL;
  void* lbigS = NULL;
  void* p = NULL;
  void* g5_RL = NULL;
  void* ldone = NULL;
  void* rb = NULL;
  void* head = NULL;
  void* k = NULL;
  void* lmodok = NULL;
  void* a3 = NULL;
  void* g5_err = NULL;
  void* ld1 = NULL;
  void* be = NULL;
  void* i = NULL;
  if ((long)((((Liste*)g5_err)->len > 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  n = (void*)((Liste*)t)->len;
  if ((long)((pos >= n))) {
    return (void*)g5_fail("expression vide");
  }
  tk = (void*)((Liste*)t)->data[(long)pos];
  if ((long)((tk == "("))) {
    head = (void*)((Liste*)t)->data[(long)((long)(pos) + (long)(1))];
    if ((long)(((head == "n") || (head == "entier")))) {
      g5_load_val(0, g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(2))]));
      return (void*)((long)(pos) + (long)(4));
    }
    if ((long)((head == "v"))) {
      g5_read_var(f, ((Liste*)t)->data[(long)((long)(pos) + (long)(2))]);
      return (void*)((long)(pos) + (long)(4));
    }
    if ((long)((head == "s"))) {
      g5_make_str(g5_unescape(((Liste*)t)->data[(long)((long)(pos) + (long)(2))]));
      g5_emit(g5_tag1(0, 0));
      return (void*)((long)(pos) + (long)(4));
    }
    if ((long)((head == "f"))) {
      g5_load_val(0, g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(2))]));
      return (void*)((long)(pos) + (long)(4));
    }
    if ((long)((head == "lstvide"))) {
      g5_load(0, ((long)(((long)(32) + (long)(8))) * (long)(8)));
      g5_alloc_inline();
      g5_load(1, 2);
      g5_emit(stroff(1, 0, 0));
      g5_emit(movz(1, 0));
      g5_emit(stroff(1, 0, 8));
      g5_load(1, 8);
      g5_emit(stroff(1, 0, 16));
      g5_emit(addi(1, 0, 32));
      g5_emit(stroff(1, 0, 24));
      g5_emit(g5_tag2(0, 0));
      return (void*)((long)(pos) + (long)(4));
    }
    if ((long)((head == "lst"))) {
      p = (void*)((long)(pos) + (long)(2));
      k = (void*)0;
      while ((long)(((p < n) && (((Liste*)t)->data[(long)p] != ")")))) {
        p = (void*)g5_eval(t, p, ((long)(d) + (long)(1)), f);
        if ((long)((p < 0))) {
          return (void*)((long)(0) - (long)(1));
        }
        g5_emit(stroff(0, 31, g5_listoff(k, d)));
        k = (void*)((long)(k) + (long)(1));
      }
      cap = (void*)k;
      if ((long)((cap < 8))) {
        cap = (void*)8;
      }
      g5_load(0, ((long)(((long)(32) + (long)(8))) * (long)(cap)));
      g5_alloc_inline();
      g5_load(1, 2);
      g5_emit(stroff(1, 0, 0));
      g5_load(1, k);
      g5_emit(stroff(1, 0, 8));
      g5_load(1, cap);
      g5_emit(stroff(1, 0, 16));
      g5_emit(addi(1, 0, 32));
      g5_emit(stroff(1, 0, 24));
      j = (void*)0;
      while ((long)((j < k))) {
        g5_emit(ldroff(1, 31, g5_listoff(j, d)));
        g5_load(2, ((long)(((long)(32) + (long)(8))) * (long)(j)));
        g5_emit(addr(2, 0, 2));
        g5_emit(stroff(1, 2, 0));
        j = (void*)((long)(j) + (long)(1));
      }
      g5_emit(g5_tag2(0, 0));
      return (void*)((long)(p) + (long)(1));
    }
    if ((long)((head == "idx"))) {
      p = (void*)g5_eval(t, ((long)(pos) + (long)(2)), ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      g5_emit(stroff(0, 31, g5_tmpoff(d)));
      p = (void*)g5_eval(t, p, ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      g5_emit(orrr(1, 31, 0));
      g5_emit(ldroff(0, 31, g5_tmpoff(d)));
      g5_branch(1, ((Liste*)g5_RL)->data[(long)6]);
      return (void*)((long)(p) + (long)(1));
    }
    if ((long)((head == "bin"))) {
      op = (void*)((Liste*)t)->data[(long)((long)(pos) + (long)(2))];
      if ((long)(((((((op == "==") || (op == "!=")) && (((long)(pos) + (long)(5)) < n)) && (((Liste*)t)->data[(long)((long)(pos) + (long)(3))] == "(")) && (((Liste*)t)->data[(long)((long)(pos) + (long)(4))] == "app")) && (((Liste*)t)->data[(long)((long)(pos) + (long)(5))] == "sous_chaine")))) {
        // Assignation ignorée (conflit avec fonction): a0
        a1 = (void*)g5_skip_expr(t, a0);
        a2 = (void*)g5_skip_expr(t, a1);
        a3 = (void*)g5_skip_expr(t, a2);
        pr = (void*)((long)(a3) + (long)(1));
        if ((long)((((((long)(pr) + (long)(2)) < n) && (((Liste*)t)->data[(long)pr] == "(")) && (((Liste*)t)->data[(long)((long)(pr) + (long)(1))] == "s")))) {
          lit = (void*)g5_unescape(((Liste*)t)->data[(long)((long)(pr) + (long)(2))]);
          ll = (void*)((Liste*)lit)->len;
          cpslit = (void*)g5_cps(lit);
Liste* tmp216 = liste_new(1);
tmp216->data[0] = (long)0;
          boct = (void*)tmp216;
          kj = (void*)0;
          while ((long)((kj < ((Liste*)cpslit)->len))) {
            part = (void*)g5_utf8(((Liste*)cpslit)->data[(long)kj]);
            ki = (void*)0;
            while ((long)((ki < ((Liste*)part)->len))) {
liste_joindre((Liste*)boct, (long)((Liste*)part)->data[(long)ki]);
              boct;
              ki = (void*)((long)(ki) + (long)(1));
            }
            kj = (void*)((long)(kj) + (long)(1));
          }
          nb = (void*)((Liste*)boct)->len;
          p = (void*)g5_eval(t, a0, ((long)(d) + (long)(1)), f);
          if ((long)((p < 0))) {
            return (void*)((long)(0) - (long)(1));
          }
          g5_emit(stroff(0, 31, g5_tmpoff(d)));
          p = (void*)g5_eval(t, a1, ((long)(d) + (long)(1)), f);
          if ((long)((p < 0))) {
            return (void*)((long)(0) - (long)(1));
          }
          g5_emit(orrr(1, 31, 0));
          p = (void*)g5_eval(t, a2, ((long)(d) + (long)(1)), f);
          if ((long)((p < 0))) {
            return (void*)((long)(0) - (long)(1));
          }
          g5_emit(orrr(2, 31, 0));
          lfaux = (void*)g5_next(1);
          lfin = (void*)g5_next(2);
          lscan = (void*)g5_next(3);
          lfound = (void*)g5_next(4);
          ld1 = (void*)g5_next(5);
          ld2 = (void*)g5_next(6);
          ld3 = (void*)g5_next(7);
          ldone = (void*)g5_next(8);
          g5_emit(ldroff(0, 31, g5_tmpoff(d)));
          g5_emit(g5_asr3(1, 1));
          g5_emit(g5_asr3(2, 2));
          g5_emit(subr(3, 2, 1));
          g5_load(4, ll);
          g5_emit(cmpr(3, 4));
          g5_branch(101, lfaux);
          g5_emit(g5_masktag(6, 0));
          g5_emit(movz(14, 0));
          g5_emit(movz(15, 0));
          g5_mark(lscan);
          g5_emit(cmpr(14, 1));
          g5_branch(100, lfound);
          g5_emit(ldroff(11, 6, 8));
          g5_emit(cmpr(15, 11));
          g5_branch(110, lfound);
          g5_emit(addi(19, 15, 16));
          g5_emit(ldrbr(17, 6, 19));
          g5_emit(cmpi(17, 128));
          g5_branch(111, ld1);
          g5_emit(cmpi(17, 224));
          g5_branch(111, ld2);
          g5_emit(cmpi(17, 240));
          g5_branch(111, ld3);
          g5_emit(movz(18, 4));
          g5_branch(0, ldone);
          g5_mark(ld1);
          g5_emit(movz(18, 1));
          g5_branch(0, ldone);
          g5_mark(ld2);
          g5_emit(movz(18, 2));
          g5_branch(0, ldone);
          g5_mark(ld3);
          g5_emit(movz(18, 3));
          g5_mark(ldone);
          g5_emit(addr(15, 15, 18));
          g5_emit(addi(14, 14, 1));
          g5_branch(0, lscan);
          g5_mark(lfound);
          g5_emit(addr(7, 6, 15));
          g5_emit(addi(7, 7, 16));
          g5_emit(orrr(19, 31, 7));
          li = (void*)0;
          while ((long)((li < nb))) {
            g5_emit(ldrbio(8, 19, 0));
            g5_load(9, ((Liste*)boct)->data[(long)li]);
            g5_emit(cmpr(8, 9));
            g5_branch(101, lfaux);
            g5_emit(addi(19, 19, 1));
            li = (void*)((long)(li) + (long)(1));
          }
          g5_load(0, 8);
          g5_branch(0, lfin);
          g5_mark(lfaux);
          g5_emit(movz(0, 0));
          g5_mark(lfin);
          if ((long)((op == "!="))) {
            g5_load(5, 8);
            g5_emit(eorr(0, 0, 5));
          }
          return (void*)((long)(g5_skip_expr(t, pr)) + (long)(1));
        }
      }
      p = (void*)g5_eval(t, ((long)(pos) + (long)(3)), ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      g5_emit(stroff(0, 31, g5_tmpoff(d)));
      p = (void*)g5_eval(t, p, ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      g5_emit(ldroff(1, 31, g5_tmpoff(d)));
      c = (void*)g5_cond(op);
      if ((long)(((op == "==") || (op == "!=")))) {
        npost = (void*)0;
        if ((long)((op == "!="))) {
          npost = (void*)2;
        }
        g5_emit(g5_tagbits(2, 1));
        g5_emit(g5_tagbits(3, 0));
        g5_emit(cmpi(2, 1));
        g5_branch_off(101, ((long)(8) + (long)(npost)));
        g5_emit(cmpi(3, 1));
        g5_branch_off(101, ((long)(6) + (long)(npost)));
        g5_emit(orrr(2, 31, 0));
        g5_emit(orrr(0, 31, 1));
        g5_emit(orrr(1, 31, 2));
        g5_branch(1, ((Liste*)g5_RL)->data[(long)13]);
        if ((long)((op == "!="))) {
          g5_load(2, 8);
          g5_emit(eorr(0, 0, 2));
        }
        g5_branch_off(0, 25);
        g5_emit_cmp_value(c);
      } else {
        if ((long)((op == "+"))) {
          if ((long)((g5_run_aot == 1))) {
            lstA = (void*)g5_next(21);
            lbigA = (void*)g5_next(22);
            lfinA = (void*)g5_next(23);
            g5_emit(g5_tagbits(2, 1));
            g5_emit(cmpi(2, 3));
            g5_branch(100, lbigA);
            g5_emit(g5_tagbits(2, 0));
            g5_emit(cmpi(2, 3));
            g5_branch(100, lbigA);
            g5_emit(g5_tagbits(2, 1));
            g5_emit(cmpi(2, 0));
            g5_branch(101, lstA);
            g5_emit(g5_tagbits(2, 0));
            g5_emit(cmpi(2, 0));
            g5_branch(101, lstA);
            g5_emit(orrr(4, 31, 1));
            g5_emit(orrr(5, 31, 0));
            g5_emit(addsr(0, 1, 0));
            g5_branch(106, lbigA);
            g5_branch(0, lfinA);
            g5_mark(lstA);
            g5_emit(orrr(2, 31, 0));
            g5_emit(orrr(0, 31, 1));
            g5_emit(orrr(1, 31, 2));
            g5_branch(1, ((Liste*)g5_RL)->data[(long)12]);
            g5_branch(0, lfinA);
            g5_mark(lbigA);
            g5_emit(orrr(1, 31, 4));
            g5_emit(orrr(0, 31, 5));
            g5_branch(1, ((Liste*)g5_RL)->data[(long)40]);
            g5_mark(lfinA);
          } else {
            g5_emit(g5_tagbits(2, 1));
            g5_emit(cmpi(2, 3));
            g5_branch_off(100, 17);
            g5_emit(g5_tagbits(2, 0));
            g5_emit(cmpi(2, 3));
            g5_branch_off(100, 14);
            g5_emit(g5_tagbits(2, 1));
            g5_emit(cmpi(2, 0));
            g5_branch_off(101, 6);
            g5_emit(g5_tagbits(2, 0));
            g5_emit(cmpi(2, 0));
            g5_branch_off(101, 3);
            g5_emit(addr(0, 1, 0));
            g5_branch_off(0, 17);
            g5_emit(orrr(2, 31, 0));
            g5_emit(orrr(0, 31, 1));
            g5_emit(orrr(1, 31, 2));
            g5_branch(1, ((Liste*)g5_RL)->data[(long)12]);
            g5_branch_off(0, 12);
            g5_emit(orrr(4, 31, 1));
            g5_emit(orrr(5, 31, 0));
            g5_emit(orrr(0, 31, 5));
            g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
            g5_emit(orrr(5, 31, 0));
            g5_emit(orrr(0, 31, 4));
            g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
            g5_emit(orrr(4, 31, 0));
            g5_emit(orrr(1, 31, 4));
            g5_emit(orrr(0, 31, 5));
            g5_branch(1, ((Liste*)g5_RL)->data[(long)40]);
          }
        } else {
          if ((long)((c >= 0))) {
            g5_emit_cmp_value(c);
          } else {
            if ((long)((op == "-"))) {
              if ((long)((g5_run_aot == 1))) {
                lbigS = (void*)g5_next(24);
                lfinS = (void*)g5_next(25);
                g5_emit(g5_tagbits(2, 1));
                g5_emit(cmpi(2, 3));
                g5_branch(100, lbigS);
                g5_emit(g5_tagbits(2, 0));
                g5_emit(cmpi(2, 3));
                g5_branch(100, lbigS);
                g5_emit(orrr(4, 31, 1));
                g5_emit(orrr(5, 31, 0));
                g5_emit(subsr(0, 1, 0));
                g5_branch(106, lbigS);
                g5_branch(0, lfinS);
                g5_mark(lbigS);
                g5_emit(orrr(1, 31, 4));
                g5_emit(orrr(0, 31, 5));
                g5_emit(orrr(12, 31, 1));
                g5_emit(orrr(13, 31, 0));
                g5_emit(orrr(0, 31, 13));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
                g5_emit(orrr(13, 31, 0));
                g5_emit(orrr(0, 31, 12));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
                g5_emit(orrr(12, 31, 0));
                g5_emit(orrr(0, 31, 13));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)41]);
                g5_emit(orrr(13, 31, 0));
                g5_emit(orrr(1, 31, 12));
                g5_emit(orrr(0, 31, 13));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)40]);
                g5_mark(lfinS);
              } else {
                g5_emit(g5_tagbits(2, 1));
                g5_emit(cmpi(2, 3));
                g5_branch_off(100, 4);
                g5_emit(g5_tagbits(2, 0));
                g5_emit(cmpi(2, 3));
                g5_branch_off(101, 16);
                g5_emit(orrr(12, 31, 1));
                g5_emit(orrr(13, 31, 0));
                g5_emit(orrr(0, 31, 13));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
                g5_emit(orrr(13, 31, 0));
                g5_emit(orrr(0, 31, 12));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
                g5_emit(orrr(12, 31, 0));
                g5_emit(orrr(0, 31, 13));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)41]);
                g5_emit(orrr(13, 31, 0));
                g5_emit(orrr(1, 31, 12));
                g5_emit(orrr(0, 31, 13));
                g5_branch(1, ((Liste*)g5_RL)->data[(long)40]);
                g5_branch_off(0, 2);
                g5_emit(subr(0, 1, 0));
              }
            } else {
              if ((long)((op == "*"))) {
                if ((long)((g5_run_aot == 1))) {
                  g5_emit(orrr(12, 31, 1));
                  g5_emit(orrr(13, 31, 0));
                  lok = (void*)g5_next(1);
                  lhz = (void*)g5_next(2);
                  lfin = (void*)g5_next(3);
                  lbig2 = (void*)g5_next(4);
                  g5_emit(g5_tagbits(2, 1));
                  g5_emit(cmpi(2, 3));
                  g5_branch(100, lbig2);
                  g5_emit(g5_tagbits(2, 0));
                  g5_emit(cmpi(2, 3));
                  g5_branch(100, lbig2);
                  g5_emit(g5_asr3(1, 1));
                  g5_emit(g5_asr3(0, 0));
                  g5_emit(mulr(2, 1, 0));
                  g5_emit(smulh(3, 1, 0));
                  g5_emit(movz(4, 1));
                  g5_emit(subr(4, 31, 4));
                  g5_emit(cmpr(3, 4));
                  g5_branch(100, lhz);
                  g5_emit(cmpi(3, 0));
                  g5_branch(101, lbig2);
                  g5_emit(cmpi(2, 0));
                  g5_branch(110, lok);
                  g5_branch(0, lbig2);
                  g5_mark(lhz);
                  g5_emit(cmpi(2, 0));
                  g5_branch(111, lok);
                  g5_branch(0, lbig2);
                  g5_mark(lok);
                  g5_load(5, 1152921504606846975);
                  g5_emit(cmpr(2, 5));
                  g5_branch(112, lbig2);
                  g5_emit(subr(5, 31, 5));
                  g5_emit(cmpr(2, 5));
                  g5_branch(111, lbig2);
                  g5_emit(g5_lsl3(0, 2));
                  g5_branch(0, lfin);
                  g5_mark(lbig2);
                  g5_emit(orrr(0, 31, 13));
                  g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
                  g5_emit(orrr(13, 31, 0));
                  g5_emit(orrr(0, 31, 12));
                  g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
                  g5_emit(orrr(12, 31, 0));
                  g5_emit(orrr(0, 31, 13));
                  g5_emit(orrr(1, 31, 12));
                  g5_branch(1, g5_bigmull);
                  g5_mark(lfin);
                } else {
                  g5_emit(mulr(0, 1, 0));
                  g5_emit(g5_asr3(0, 0));
                }
              } else {
                if ((long)((((op == "/") || (op == "//")) || (op == "div")))) {
                  g5_emit(g5_asr3(1, 1));
                  g5_emit(g5_asr3(0, 0));
                  g5_emit(sdivr(0, 1, 0));
                  g5_emit(g5_lsl3(0, 0));
                } else {
                  if ((long)((op == "%"))) {
                    lmodok = (void*)g5_next(10);
                    if ((long)((g5_run_aot == 1))) {
                      g5_emit(g5_tagbits(2, 1));
                      g5_emit(cmpi(2, 3));
                      g5_branch(100, g5_replil);
                      g5_emit(g5_tagbits(2, 0));
                      g5_emit(cmpi(2, 3));
                      g5_branch(100, g5_replil);
                    }
                    g5_emit(g5_asr3(1, 1));
                    g5_emit(g5_asr3(0, 0));
                    if ((long)((g5_run_aot == 1))) {
                      g5_emit(cmpi(0, 0));
                      g5_branch(100, g5_replil);
                    }
                    dc = (void*)((long)(0) - (long)(1));
                    if ((long)((((p >= 4) && (((Liste*)t)->data[(long)((long)(p) - (long)(4))] == "(")) && (((((Liste*)t)->data[(long)((long)(p) - (long)(3))] == "entier") || (((Liste*)t)->data[(long)((long)(p) - (long)(3))] == "n")) || (((Liste*)t)->data[(long)((long)(p) - (long)(3))] == "f"))))) {
                      dc = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(p) - (long)(2))]);
                    } else {
                      if ((long)(((p >= 2) && (((((Liste*)t)->data[(long)((long)(p) - (long)(2))] == "entier") || (((Liste*)t)->data[(long)((long)(p) - (long)(2))] == "n")) || (((Liste*)t)->data[(long)((long)(p) - (long)(2))] == "flottant"))))) {
                        dc = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(p) - (long)(1))]);
                      }
                    }
Liste* tmp217 = liste_new(1);
tmp217->data[0] = (long)0;
                    rec = (void*)tmp217;
                    if ((long)(((dc >= 2) && (dc <= 1152921504606846975)))) {
                      rec = (void*)g5_reciproke(dc);
                    }
                    if ((long)((((Liste*)rec)->len == 2))) {
                      mrec = (void*)g4_entier_ou_zero(((Liste*)rec)->data[(long)0]);
                      srec = (void*)g4_entier_ou_zero(((Liste*)rec)->data[(long)1]);
                      lsdiv = (void*)g5_next(11);
                      g5_emit(cmpi(0, 0));
                      g5_branch(112, lsdiv);
                      g5_load(2, mrec);
                      g5_emit(smulh(3, 0, 2));
                      g5_emit(g5_lsrk(3, 3, srec));
                      g5_load(4, dc);
                      g5_emit(msubr(3, 4, 3, 0));
                      g5_branch(0, lmodok);
                      g5_mark(lsdiv);
                      g5_emit(sdivr(2, 1, 0));
                      g5_emit(msubr(3, 2, 0, 1));
                      g5_emit(cmpi(3, 0));
                      g5_branch(100, lmodok);
                      g5_emit(eorr(4, 3, 0));
                      g5_emit(cmpi(4, 0));
                      g5_branch(110, lmodok);
                      g5_emit(addr(3, 3, 0));
                      g5_mark(lmodok);
                      g5_emit(orrr(0, 31, 3));
                      g5_emit(g5_lsl3(0, 0));
                    } else {
                      g5_emit(sdivr(2, 1, 0));
                      g5_emit(msubr(3, 2, 0, 1));
                      g5_emit(cmpi(3, 0));
                      g5_branch(100, lmodok);
                      g5_emit(eorr(4, 3, 0));
                      g5_emit(cmpi(4, 0));
                      g5_branch(110, lmodok);
                      g5_emit(addr(3, 3, 0));
                      g5_mark(lmodok);
                      g5_emit(orrr(0, 31, 3));
                      g5_emit(g5_lsl3(0, 0));
                    }
                  } else {
                    if ((long)((op == "^"))) {
                      if ((long)((((((long)(pos) + (long)(7)) < n) && (((Liste*)t)->data[(long)((long)(pos) + (long)(3))] == "entier")) && (((Liste*)t)->data[(long)((long)(pos) + (long)(5))] == "entier")))) {
                        ba = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(4))]);
                        be = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(6))]);
                        if ((long)(((be >= 0) && (be <= 512)))) {
                          g5_load_val(0, ((long)(ba) ^ (long)(be)));
                          return (void*)((long)(pos) + (long)(8));
                        }
                      }
                      l1 = (void*)g5_next(11);
                      l2 = (void*)g5_next(12);
                      g5_emit(g5_asr3(2, 1));
                      g5_emit(g5_asr3(3, 0));
                      g5_emit(movz(0, 1));
                      g5_mark(l1);
                      g5_emit(cmpi(3, 0));
                      g5_branch(100, l2);
                      g5_emit(mulr(0, 0, 2));
                      g5_emit(subi(3, 3, 1));
                      g5_branch(0, l1);
                      g5_mark(l2);
                      g5_emit(g5_lsl3(0, 0));
                    } else {
                      if ((long)((op == "et"))) {
                        g5_emit(andr(0, 1, 0));
                      } else {
                        if ((long)((op == "ou"))) {
                          g5_emit(orrr(0, 1, 0));
                        } else {
                          return (void*)g5_fail(((long)("op bin non couverte : ") + (long)(op)));
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      return (void*)((long)(p) + (long)(1));
    }
    if ((long)((((head == "app") || (head == "appel_rir")) || (head == "appel")))) {
      nom = (void*)((Liste*)t)->data[(long)((long)(pos) + (long)(2))];
      if ((long)(((((nom == "partie_entiere") && (((long)(pos) + (long)(6)) < n)) && (((Liste*)t)->data[(long)((long)(pos) + (long)(3))] == "(")) && (((Liste*)t)->data[(long)((long)(pos) + (long)(4))] == "f")))) {
        rat = (void*)((Liste*)t)->data[(long)((long)(pos) + (long)(5))];
        bar = (void*)g4_pos(rat, "/");
        if ((long)((bar >= 0))) {
          ra = (void*)g4_entier_ou_zero(g5_sub(rat, 0, bar));
          rb = (void*)g4_entier_ou_zero(g5_sub(rat, ((long)(bar) + (long)(1)), ((Liste*)rat)->len));
          if ((long)((rb != 0))) {
            g5_load_val(0, NULL);
            return (void*)((long)(pos) + (long)(7));
          }
        }
      }
      p = (void*)((long)(pos) + (long)(3));
      k = (void*)0;
      while ((long)(((p < n) && (((Liste*)t)->data[(long)p] != ")")))) {
        p = (void*)g5_eval(t, p, ((long)(d) + (long)(1)), f);
        if ((long)((p < 0))) {
          return (void*)((long)(0) - (long)(1));
        }
        g5_emit(stroff(0, 31, g5_argoff(k, d)));
        k = (void*)((long)(k) + (long)(1));
      }
      i = (void*)30;
      while ((long)((i < k))) {
        g5_emit(ldroff(14, 31, g5_argoff(i, d)));
        g5_load(15, ((long)(((long)(1610621952) + (long)(8))) * (long)(((long)(i) - (long)(30)))));
        g5_emit(stroff(14, 15, 0));
        i = (void*)((long)(i) + (long)(1));
      }
      i = (void*)0;
      while ((long)(((i < k) && (i < 30)))) {
        g5_emit(ldroff(i, 31, g5_argoff(i, d)));
        i = (void*)((long)(i) + (long)(1));
      }
      lbl = (void*)((long)(0) - (long)(1));
      if ((long)((nom == "afficher"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)0];
      }
      if ((long)((nom == "longueur"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)3];
      }
      if ((long)((nom == "ordre"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)4];
      }
      if ((long)((nom == "sous_chaine"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)5];
      }
      if ((long)((nom == "chaine"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)7];
      }
      if ((long)((nom == "joindre"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)8];
      }
      if ((long)((nom == "inserer"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)9];
      }
      if ((long)((nom == "entier"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)11];
      }
      if ((long)((nom == "nb_arguments"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)18];
      }
      if ((long)((nom == "argument"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)19];
      }
      if ((long)((nom == "lire_texte"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)20];
      }
      if ((long)((nom == "lire_octets"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)21];
      }
      if ((long)(((nom == "ecrire_bytes") || (nom == "ecrire_texte")))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)22];
      }
      if ((long)((nom == "mmap"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)23];
      }
      if ((long)((nom == "mprotect"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)24];
      }
      if ((long)((nom == "chmod"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)25];
      }
      if ((long)((nom == "execve"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)26];
      }
      if ((long)((nom == "chemin_moteur"))) {
        lbl = (void*)g5_cheminl;
      }
      if ((long)((nom == "gc_allouer"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)44];
      }
      if ((long)((nom == "gc_liberer"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)45];
      }
      if ((long)((nom == "gc_sauvegarde"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)46];
      }
      if ((long)((nom == "gc_restauration"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)47];
      }
      if ((long)((nom == "gc_compteur"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)48];
      }
      if ((long)((nom == "flottant"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)11];
      }
      if ((long)((nom == "cle_existe"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)17];
      }
      if ((long)((nom == "quitter"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)28];
      }
      if ((long)((nom == "caractere"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)29];
      }
      if ((long)((nom == "octet_brut"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)30];
      }
      if ((long)((nom == "partie_entiere"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)31];
      }
      if ((long)((nom == "abs"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)32];
      }
      if ((long)((nom == "min"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)33];
      }
      if ((long)((nom == "max"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)34];
      }
      if ((long)((nom == "type"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)35];
      }
      if ((long)((((nom == "hasard") || (nom == "prng")) || (nom == "hasard_systeme")))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)37];
      }
      if ((long)(((nom == "graine") || (nom == "graine_systeme")))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)38];
      }
      if ((long)((nom == "table"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)16];
      }
      if ((long)((nom == "supprimer"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)10];
      }
      if ((long)((nom == "tas_allouer"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)49];
      }
      if ((long)((nom == "tas_lire"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)50];
      }
      if ((long)((nom == "tas_ecrire"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)51];
      }
      if ((long)((nom == "tas_case_lire"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)52];
      }
      if ((long)((nom == "tas_case_ecrire"))) {
        lbl = (void*)((Liste*)g5_RL)->data[(long)53];
      }
      if ((long)((lbl < 0))) {
        if ((long)(table_cle_existe((Table*)g5_fnmap, (const char*)nom))) {
          lbl = (void*)((Liste*)g5_flbl)->data[(long)g4_entier_ou_zero(NULL)];
        } else {
          lbl = (void*)((Liste*)g5_RL)->data[(long)14];
        }
      }
      g5_branch(1, lbl);
      if ((long)(((((nom == "joindre") && (((long)(pos) + (long)(5)) < n)) && (((Liste*)t)->data[(long)((long)(pos) + (long)(3))] == "(")) && (((Liste*)t)->data[(long)((long)(pos) + (long)(4))] == "v")))) {
        g5_write_var(f, ((Liste*)t)->data[(long)((long)(pos) + (long)(5))]);
      }
      return (void*)((long)(p) + (long)(1));
    }
    if ((long)((head == "neg"))) {
      p = (void*)g5_eval(t, ((long)(pos) + (long)(2)), ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      g5_branch(1, ((Liste*)g5_RL)->data[(long)41]);
      return (void*)((long)(p) + (long)(1));
    }
    if ((long)((head == "b"))) {
      v = (void*)0;
      if ((long)((((Liste*)t)->data[(long)((long)(pos) + (long)(2))] == "vraie"))) {
        v = (void*)1;
      }
      g5_load_val(0, v);
      return (void*)((long)(pos) + (long)(4));
    }
    if ((long)((head == "non"))) {
      p = (void*)g5_eval(t, ((long)(pos) + (long)(2)), ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      g5_emit(cmpi(0, 0));
      g5_emit(cset(0, 0));
      g5_emit(g5_lsl3(0, 0));
      return (void*)((long)(p) + (long)(1));
    }
    if ((long)((head == "uni"))) {
      p = (void*)g5_eval(t, ((long)(pos) + (long)(3)), ((long)(d) + (long)(1)), f);
      if ((long)((p < 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      if ((long)((((Liste*)t)->data[(long)((long)(pos) + (long)(2))] == "non"))) {
        g5_emit(cmpi(0, 0));
        g5_emit(cset(0, 0));
        g5_emit(g5_lsl3(0, 0));
      } else {
        if ((long)(((((Liste*)t)->data[(long)((long)(pos) + (long)(2))] == "neg") || (((Liste*)t)->data[(long)((long)(pos) + (long)(2))] == "-")))) {
          g5_branch(1, ((Liste*)g5_RL)->data[(long)41]);
        } else {
          return (void*)g5_fail(((long)("unaire non couvert : ") + (long)(((Liste*)t)->data[(long)((long)(pos) + (long)(2))])));
        }
      }
      return (void*)((long)(p) + (long)(1));
    }
    return (void*)g5_fail(((long)("forme parenthésée non couverte : ") + (long)(head)));
  }
  if ((long)((tk == "slot"))) {
    g5_read_slot(f, g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(1))]));
    return (void*)((long)(pos) + (long)(2));
  }
  if ((long)(((tk == "entier") || (tk == "n")))) {
    g5_load_val(0, g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(1))]));
    return (void*)((long)(pos) + (long)(2));
  }
  if ((long)((tk == "flottant"))) {
    g5_load_val(0, g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(pos) + (long)(1))]));
    return (void*)((long)(pos) + (long)(2));
  }
  if ((long)((tk == "v"))) {
    g5_read_var(f, ((Liste*)t)->data[(long)((long)(pos) + (long)(1))]);
    return (void*)((long)(pos) + (long)(2));
  }
  g5_load_val(0, g4_entier_ou_zero(tk));
  return (void*)((long)(pos) + (long)(1));
  return NULL;
}

void* g5_fail(void* msg) {
  void* g5_err = NULL;
liste_joindre((Liste*)g5_err, (long)msg);
  g5_err;
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* g5_fold(void* t, void* p, void* f) {
  return (void*)"";
  return NULL;
}

void* g5_framesize(void* f) {
  return (void*)0;
  return NULL;
}

void* g5_gaddr(void* ix, void* rd) {
  return (void*)0;
  return NULL;
}

void* g5_global_id(void* nom) {
  void* g5_gtab = NULL;
  void* t = NULL;
  void* k = NULL;
  k = (void*)1;
  while ((long)((k <= ((Liste*)g5_gtab)->len))) {
    t = (void*)((Liste*)g5_gtab)->data[(long)k];
    if ((long)(table_cle_existe((Table*)t, (const char*)nom))) {
      return (void*)g4_entier_ou_zero(NULL);
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* g5_hasbig(void* t, void* p, void* f) {
  return (void*)0;
  return NULL;
}

void* g5_hasdiv(void* t, void* p) {
  void* i = NULL;
  void* fin = NULL;
  if ((long)(((p < 0) || (p >= ((Liste*)t)->len)))) {
    return (void*)0;
  }
  fin = (void*)g5_skip_expr(t, p);
  if ((long)((((Liste*)t)->data[(long)p] != "("))) {
    fin = (void*)((long)(p) + (long)(g5_atom_len(t, p)));
  }
  i = (void*)p;
  while ((long)(((i < fin) && (i < ((Liste*)t)->len)))) {
    if ((long)(((((Liste*)t)->data[(long)i] == "/") || (((Liste*)t)->data[(long)i] == "%")))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* g5_is_principal(void* f) {
  return (void*)0;
  return NULL;
}

void* g5_labelidx(void* l) {
  return (void*)0;
  return NULL;
}

void* g5_list_kind(void* t, void* p) {
  return (void*)0;
  return NULL;
}

void* g5_listoff(void* i, void* d) {
  return (void*)0;
  return NULL;
}

void* g5_load(void* rd, void* v) {
  return (void*)0;
  return NULL;
}

void* g5_load_val(void* rd, void* v) {
  return (void*)0;
  return NULL;
}

void* g5_lsl3(void* rd, void* rn) {
  return (void*)0;
  return NULL;
}

void* g5_lsr3(void* rd, void* rn) {
  return (void*)0;
  return NULL;
}

void* g5_lsrk(void* rd, void* rn, void* k) {
  return (void*)((long)(((long)(((long)(((long)(((long)(3544251392) + (long)(k))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_reciproke(void* c) {
Liste* tmp218 = liste_new(1);
tmp218->data[0] = (long)"";
  return (void*)tmp218;
  return NULL;
}

void* g5_make_str(void* s) {
  void* cps = NULL;
  void* n = NULL;
  void* bj = NULL;
  void* nb = NULL;
  void* h = NULL;
  void* j = NULL;
  void* lbl_miss = NULL;
  void* k = NULL;
  void* sz = NULL;
  void* lbl_done = NULL;
  void* oct = NULL;
  void* hi = NULL;
  void* i = NULL;
  cps = (void*)g5_cps(s);
  n = (void*)((Liste*)cps)->len;
Liste* tmp219 = liste_new(1);
tmp219->data[0] = (long)0;
  oct = (void*)tmp219;
  j = (void*)0;
  while ((long)((j < n))) {
    bj = (void*)g5_utf8(((Liste*)cps)->data[(long)j]);
    k = (void*)0;
    while ((long)((k < ((Liste*)bj)->len))) {
liste_joindre((Liste*)oct, (long)((Liste*)bj)->data[(long)k]);
      oct;
      k = (void*)((long)(k) + (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  nb = (void*)((Liste*)oct)->len;
  h = (void*)0;
  hi = (void*)0;
  while ((long)((hi < n))) {
    h = (void*)((long)(((long)(((long)(h) * (long)(131))) + (long)(((Liste*)cps)->data[(long)hi]))) % (long)(4294967296));
    hi = (void*)((long)(hi) + (long)(1));
  }
  lbl_miss = (void*)g5_next(1);
  lbl_done = (void*)g5_next(2);
  g5_load(12, ((long)(((long)(1610613504) + (long)(16))) * (long)(((long)(h) % (long)(512)))));
  g5_emit(ldroff(13, 12, 0));
  g5_load(14, h);
  g5_emit(cmpr(13, 14));
  g5_branch(101, lbl_miss);
  g5_emit(ldroff(0, 12, 8));
  g5_emit(cmpi(0, 0));
  g5_branch(101, lbl_done);
  g5_mark(lbl_miss);
  sz = (void*)((long)(((long)(16) + (long)(8))) * (long)(0));
  g5_load(0, sz);
  g5_alloc_inline();
  g5_load(1, 1);
  g5_emit(stroff(1, 0, 0));
  g5_load(1, nb);
  g5_emit(stroff(1, 0, 8));
  g5_emit(addi(2, 0, 16));
  i = (void*)0;
  while ((long)((i < nb))) {
    g5_load(1, ((Liste*)oct)->data[(long)i]);
    g5_emit(strbio(1, 2, 0));
    g5_emit(addi(2, 2, 1));
    i = (void*)((long)(i) + (long)(1));
  }
  g5_emit(stroff(14, 12, 0));
  g5_emit(stroff(0, 12, 8));
  g5_mark(lbl_done);
  g5_emit(g5_tag1(0, 0));
  return (void*)0;
  return NULL;
}

void* g5_mark(void* l) {
  return (void*)0;
  return NULL;
}

void* g5_masktag(void* rd, void* rn) {
  return (void*)0;
  return NULL;
}

void* g5_next(void* k) {
  return (void*)0;
  return NULL;
}

void* g5_noms(void* s) {
  void* n = NULL;
  void* p = NULL;
  void* q = NULL;
  void* ix = NULL;
  void* nm = NULL;
  void* res = NULL;
  n = (void*)((Liste*)s)->len;
  p = (void*)0;
  res = (void*)"";
  while ((long)((p < n))) {
    if ((long)((g5_sub(s, p, ((long)(p) + (long)(1))) == "["))) {
      q = (void*)((long)(p) + (long)(1));
      while ((long)(((q < n) && (g5_sub(s, q, ((long)(q) + (long)(1))) != "]")))) {
        q = (void*)((long)(q) + (long)(1));
      }
      ix = (void*)g5_sub(s, ((long)(p) + (long)(1)), q);
      p = (void*)((long)(q) + (long)(1));
      while ((long)(((p < n) && (g5_sub(s, p, ((long)(p) + (long)(1))) == " ")))) {
        p = (void*)((long)(p) + (long)(1));
      }
      q = (void*)p;
      while ((long)(((q < n) && (g5_sub(s, q, ((long)(q) + (long)(1))) != " ")))) {
        q = (void*)((long)(q) + (long)(1));
      }
      nm = (void*)g5_sub(s, p, q);
      if ((long)((((Liste*)res)->len > 0))) {
        res = (void*)((long)(res) + (long)("|"));
      }
      res = (void*)((long)(((long)(((long)(res) + (long)(ix))) + (long)(":"))) + (long)(nm));
      p = (void*)q;
    } else {
      p = (void*)((long)(p) + (long)(1));
    }
  }
  return (void*)res;
  return NULL;
}

void* g5_nu_op(void* ligne) {
  return (void*)"";
  return NULL;
}

void* g5_op(void* op, void* f, void* principal, void* printl, void* exitl) {
  void* sl = NULL;
  void* lv = NULL;
  void* rhs = NULL;
  void* lkl = NULL;
  void* t = NULL;
  void* g5fr = NULL;
  void* csl = NULL;
  void* g5fdiv = NULL;
  void* lfaux2 = NULL;
  void* lvrai = NULL;
  void* ty = NULL;
  void* g5_plist_l = NULL;
  void* litt = NULL;
  void* g5ftxt = NULL;
  void* g5_chbooll = NULL;
  void* eq = NULL;
  void* g5_sbool = NULL;
  void* g5_slist = NULL;
  void* lfaux = NULL;
  void* g5_sconst = NULL;
  void* a = NULL;
  void* fl = NULL;
  void* lfin = NULL;
  void* lkind = NULL;
  void* h = NULL;
  void* g5fbig = NULL;
  void* trhs = NULL;
  void* lkk = NULL;
  void* head = NULL;
  if ((long)((g5_sub(op, 0, 5) == "bloc "))) {
    return (void*)0;
  }
  a = (void*)"";
  if ((long)((g5_sub(op, 0, 12) == "affect slot "))) {
    a = (void*)g4_trim(g5_sub(op, 12, ((Liste*)op)->len));
  }
  if ((long)((g5_sub(op, 0, 16) == "affect_ast slot "))) {
    a = (void*)g4_trim(g5_sub(op, 16, ((Liste*)op)->len));
  }
  if ((long)((((Liste*)a)->len > 0))) {
    eq = (void*)g4_pos(a, "=");
    sl = (void*)g4_entier_ou_zero(g5_sub(a, 0, eq));
    rhs = (void*)g4_trim(g5_sub(a, ((long)(eq) + (long)(1)), ((Liste*)a)->len));
    trhs = (void*)g5_tokens(rhs);
table_inserer((Table*)g5_sconst, (const char*)((long)(((long)(0) + (long)("|"))) + (long)(0)), (long)g5_fold(trhs, 0, f));
    g5_sconst;
    g5_eval(trhs, 0, 0, f);
    if ((long)((g5_est_bool(trhs, 0, f) == 1))) {
table_inserer((Table*)g5_sbool, (const char*)((long)(((long)(0) + (long)("|"))) + (long)(0)), (long)1);
      g5_sbool;
    }
    if ((long)((((((Liste*)trhs)->len > 1) && (((Liste*)trhs)->data[(long)0] == "(")) && (((Liste*)trhs)->data[(long)1] == "lst")))) {
table_inserer((Table*)g5_slist, (const char*)((long)(((long)(0) + (long)("|"))) + (long)(0)), (long)g5_list_kind(trhs, 0));
      g5_slist;
    }
    g5_write_slot(f, sl);
    return (void*)0;
  }
  t = (void*)g5_tokens(op);
  head = (void*)((Liste*)t)->data[(long)0];
  if ((long)((head == "expr"))) {
    g5_eval(t, 1, 0, f);
    return (void*)0;
  }
  if ((long)((head == "saut"))) {
    g5_const_clear(f);
    g5_branch(0, g5_cible(f, ((Liste*)t)->data[(long)1]));
    return (void*)0;
  }
  if ((long)(((head == "saut_si_faux") || (head == "saut_si_faux_abstrait")))) {
    g5_const_clear(f);
    g5_eval(t, 2, 0, f);
    g5_emit(cmpi(0, 0));
    g5_branch(100, g5_cible(f, ((Liste*)t)->data[(long)1]));
    return (void*)0;
  }
  if ((long)(((head == "retour") || (head == "retour_abstrait")))) {
    g5_eval(t, 1, 0, f);
    if ((long)((f == principal))) {
      g5_branch(1, printl);
    } else {
      g5_emit(ldroff(30, 31, 0));
      g5_emit_addsp(g5_framesize(f));
      g5_emit(RET_I());
    }
    return (void*)0;
  }
  if ((long)(((head == "afficher") || (head == "afficher_abstrait")))) {
    lkind = (void*)((long)(0) - (long)(1));
    if ((long)(((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "lst")))) {
      lkind = (void*)g5_list_kind(t, 1);
    }
    if ((long)((((Liste*)t)->data[(long)1] == "slot"))) {
      lkl = (void*)table_cle_existe((Table*)g5_slist, (const char*)((long)(((long)(0) + (long)("|"))) + (long)(((Liste*)t)->data[(long)2])));
      if ((long)(lkl)) {
        lkind = (void*)((Liste*)g5_slist)->data[(long)((long)(((long)(0) + (long)("|"))) + (long)(((Liste*)t)->data[(long)2]))];
      }
    }
    if ((long)((((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "v")) && (((Liste*)t)->data[(long)3] != ")")))) {
      lv = (void*)g5_slot_of(f, ((Liste*)t)->data[(long)3]);
      lkk = (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
      if ((long)(((lv >= 0) && table_cle_existe((Table*)g5_slist, (const char*)lkk)))) {
        lkind = (void*)((Liste*)g5_slist)->data[(long)lkk];
      }
    }
    if ((long)((lkind >= 0))) {
      g5_eval(t, 1, 0, f);
      g5_load(22, lkind);
      g5_branch(1, g5_plist_l);
      return (void*)0;
    }
    if ((long)(((((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "app")) && (((Liste*)t)->data[(long)3] == "type")) && (((Liste*)t)->data[(long)4] == "(")))) {
      h = (void*)((Liste*)t)->data[(long)5];
      ty = (void*)"";
      if ((long)((h == "b"))) {
        ty = (void*)"booleen";
      }
      if ((long)((h == "f"))) {
        ty = (void*)"flottant";
        if ((long)(((((Liste*)t)->data[(long)6] != ")") && (g4_pos(((Liste*)t)->data[(long)6], "/") >= 0)))) {
          ty = (void*)"rationnel";
        }
      }
      if ((long)((h == "flottant"))) {
        ty = (void*)"flottant";
      }
      if ((long)((h == "s"))) {
        ty = (void*)"chaine";
      }
      if ((long)((h == "lst"))) {
        ty = (void*)"liste";
      }
      if ((long)(((h == "app") && (((Liste*)t)->data[(long)6] == "table")))) {
        ty = (void*)"table";
      }
      if ((long)(((h == "v") || (h == "slot")))) {
        if ((long)((g5_est_bool(t, 4, f) == 1))) {
          ty = (void*)"booleen";
        }
      }
      if ((long)((ty != ""))) {
        g5_make_str(ty);
        g5_branch(1, printl);
        return (void*)0;
      }
    }
    if ((long)((((((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "app")) && (((Liste*)t)->data[(long)3] == "chaine")) && (((Liste*)t)->data[(long)4] == "(")) && (g5_est_bool(t, 4, f) == 1)))) {
      g5_eval(t, 4, 0, f);
      g5_branch(1, g5_chbooll);
      g5_branch(1, printl);
      return (void*)0;
    }
    if ((long)(((((((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "app")) && (((Liste*)t)->data[(long)3] == "chaine")) && (((Liste*)t)->data[(long)4] == "(")) && (((Liste*)t)->data[(long)5] == "b")) && (((Liste*)t)->data[(long)6] == "vraie")))) {
      g5_make_str("vrai");
      g5_branch(1, printl);
      return (void*)0;
    }
    if ((long)(((((((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "app")) && (((Liste*)t)->data[(long)3] == "chaine")) && (((Liste*)t)->data[(long)4] == "(")) && (((Liste*)t)->data[(long)5] == "b")) && (((Liste*)t)->data[(long)6] == "faux")))) {
      g5_make_str("faux");
      g5_branch(1, printl);
      return (void*)0;
    }
    if ((long)((((((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "app")) && (((Liste*)t)->data[(long)3] == "chaine")) && (((Liste*)t)->data[(long)4] == "(")) && ((((Liste*)t)->data[(long)5] == "v") || (((Liste*)t)->data[(long)5] == "slot"))))) {
      csl = (void*)((long)(0) - (long)(1));
      if ((long)((((Liste*)t)->data[(long)5] == "slot"))) {
        csl = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)6]);
      } else {
        csl = (void*)g5_slot_of(f, ((Liste*)t)->data[(long)6]);
      }
      if ((long)(((csl >= 0) && table_cle_existe((Table*)g5_sbool, (const char*)((long)(((long)(0) + (long)("|"))) + (long)(0)))))) {
        lvrai = (void*)g5_next(1);
        lfaux2 = (void*)g5_next(2);
        g5_emit(ldroff(0, 31, g5_slotoff(csl)));
        g5_emit(cmpi(0, 0));
        g5_branch(100, lfaux2);
        g5_make_str("vrai");
        g5_branch(0, lvrai);
        g5_mark(lfaux2);
        g5_make_str("faux");
        g5_mark(lvrai);
        g5_branch(1, printl);
        return (void*)0;
      }
    }
    litt = (void*)"";
    if ((long)((((Liste*)t)->data[(long)1] == "flottant"))) {
      litt = (void*)((Liste*)t)->data[(long)2];
    }
    if ((long)(((((Liste*)t)->data[(long)1] == "(") && (((Liste*)t)->data[(long)2] == "f")))) {
      litt = (void*)((Liste*)t)->data[(long)3];
    }
    if ((long)(((((Liste*)litt)->len > 0) && ((g4_pos(litt, ".") >= 0) || (g4_pos(litt, "/") >= 0))))) {
      g5_make_str(g4_ratio_texte(litt));
      g5_branch(1, printl);
      return (void*)0;
    }
    if ((long)(((((Liste*)t)->data[(long)1] == "flottant") && (((Liste*)t)->len > 2)))) {
      fl = (void*)((Liste*)t)->data[(long)2];
      if ((long)((((((Liste*)fl)->len >= 17) && (g4_pos(fl, ".") < 0)) && (g4_pos(fl, "/") < 0)))) {
        g5_make_str(NULL);
        g5_branch(1, printl);
        return (void*)0;
      }
    }
    g5fr = (void*)g5_fold(t, 1, f);
    g5fbig = (void*)g5_hasbig(t, 1, f);
    g5fdiv = (void*)g5_hasdiv(t, 1);
    if ((long)(((((Liste*)g5fr)->len > 0) && (((g5fbig == 1) || (g5fdiv == 1)) || (g5_sub(g5fr, 0, 3) == "@F|"))))) {
      g5ftxt = (void*)"";
      if ((long)((g5_sub(g5fr, 0, 3) == "@F|"))) {
        g5ftxt = (void*)g5_sub(g5fr, 3, ((Liste*)g5fr)->len);
      } else {
        g5ftxt = (void*)g4_ratio_texte(g5fr);
      }
      if ((long)((((Liste*)g5ftxt)->len > 0))) {
        g5_make_str(g5ftxt);
        g5_branch(1, printl);
        return (void*)0;
      }
    }
    g5_eval(t, 1, 0, f);
    if ((long)((g5_est_bool(t, 1, f) == 1))) {
      lfaux = (void*)g5_next(3);
      lfin = (void*)g5_next(4);
      g5_emit(cmpi(0, 0));
      g5_branch(100, lfaux);
      g5_make_str("vrai");
      g5_branch(0, lfin);
      g5_mark(lfaux);
      g5_make_str("faux");
      g5_mark(lfin);
    }
    g5_branch(1, printl);
    return (void*)0;
  }
  return (void*)g5_fail(((long)("op non couverte : ") + (long)(op)));
  return NULL;
}

void* g5_parse(void* src) {
  return (void*)0;
  return NULL;
}

void* g5_patch(void) {
Liste* tmp220 = liste_new(1);
tmp220->data[0] = (long)0;
  return (void*)tmp220;
  return NULL;
}

void* g5_puts(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_puts2(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_rden(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_read_slot(void* f, void* sl) {
  if ((long)((g5_is_principal(f) == 1))) {
    g5_gaddr(sl, 9);
    g5_emit(ldroff(0, 9, 0));
    return (void*)0;
  }
  g5_emit(ldroff(0, 31, g5_slotoff(sl)));
  return (void*)0;
  return NULL;
}

void* g5_read_var(void* f, void* nom) {
  void* gi = NULL;
  void* sl = NULL;
  sl = (void*)g5_slot_of(f, nom);
  if ((long)((sl >= 0))) {
    if ((long)((g5_is_principal(f) == 1))) {
      g5_gaddr(sl, 9);
      g5_emit(ldroff(0, 9, 0));
    } else {
      g5_emit(ldroff(0, 31, g5_slotoff(sl)));
    }
    return (void*)0;
  }
  gi = (void*)g5_global_id(nom);
  if ((long)((gi >= 0))) {
    g5_gaddr(gi, 9);
    g5_emit(ldroff(0, 9, 0));
    return (void*)0;
  }
  g5_load(0, 0);
  return (void*)0;
  return NULL;
}

void* g5_rnorm(void* a0, void* b0) {
  void* a = NULL;
  void* x = NULL;
  void* y = NULL;
  void* b = NULL;
  void* r = NULL;
  a = (void*)a0;
  b = (void*)b0;
  if ((long)((b == 0))) {
    return (void*)"";
  }
  if ((long)((b < 0))) {
    a = (void*)((long)(0) - (long)(a));
    b = (void*)((long)(0) - (long)(b));
  }
  x = (void*)a;
  y = (void*)b;
  if ((long)((x < 0))) {
    x = (void*)((long)(0) - (long)(x));
  }
  while ((long)((y != 0))) {
    r = (void*)((long)(x) % (long)(y));
    x = (void*)y;
    y = (void*)r;
  }
  if ((long)((x > 1))) {
    a = (void*)NULL;
    b = (void*)NULL;
  }
  return (void*)((long)(((long)(0) + (long)("/"))) + (long)(0));
  return NULL;
}

void* g5_rnum(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_set_globaux(void* noms, void* gl) {
  return (void*)0;
  return NULL;
}

void* g5_skip_expr(void* t, void* p0) {
  return (void*)0;
  return NULL;
}

void* g5_table_noms(void* s) {
Table* tmp221 = table_new();
  return (void*)tmp221;
  return NULL;
}

void* g5_slot_of(void* f, void* nom) {
  return (void*)0;
  return NULL;
}

void* g5_slotoff(void* s) {
  return (void*)((long)(((long)(16) + (long)(8))) * (long)(s));
  return NULL;
}

void* g5_sub(void* s, void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* g5_tag1(void* rd, void* rn) {
  return (void*)0;
  return NULL;
}

void* g5_tag2(void* rd, void* rn) {
  return (void*)((long)(((long)(((long)(2994667520) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_tagbits(void* rd, void* rn) {
  return (void*)((long)(((long)(((long)(2453669888) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_tmpoff(void* d) {
  return (void*)0;
  return NULL;
}

void* g5_tokens(void* s) {
Liste* tmp222 = liste_new(1);
tmp222->data[0] = (long)"";
  return (void*)tmp222;
  return NULL;
}

void* g5_unescape(void* tok) {
  return (void*)"";
  return NULL;
}

void* g5_utf8(void* cp) {
Liste* tmp223 = liste_new(1);
tmp223->data[0] = (long)0;
  return (void*)tmp223;
  return NULL;
}

void* g5_wrap(void* v, void* m) {
  void* r = NULL;
  r = (void*)((long)(v) % (long)(m));
  if ((long)((r < 0))) {
    r = (void*)((long)(r) + (long)(m));
  }
  return (void*)r;
  return NULL;
}

void* g5_write_slot(void* f, void* sl) {
  if ((long)((g5_is_principal(f) == 1))) {
    g5_gaddr(sl, 9);
    g5_emit(stroff(0, 9, 0));
    return (void*)0;
  }
  g5_emit(stroff(0, 31, g5_slotoff(sl)));
  return (void*)0;
  return NULL;
}

void* g5_write_var(void* f, void* nom) {
  return (void*)0;
  return NULL;
}

void* gc_meta(void* d) {
  return (void*)0;
  return NULL;
}

void* ldrbio(void* rt, void* rn, void* off) {
  return (void*)0;
  return NULL;
}

void* ldrbr(void* rt, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(945842176) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rt));
  return NULL;
}

void* ldroff(void* rt, void* rn, void* off) {
  return (void*)0;
  return NULL;
}

void* lsri(void* rd, void* rn, void* im) {
  return (void*)0;
  return NULL;
}

void* movk(void* rd, void* im, void* sh) {
  return (void*)0;
  return NULL;
}

void* movz(void* rd, void* im) {
  return (void*)0;
  return NULL;
}

void* msubr(void* rd, void* rn, void* rm, void* ra) {
  return (void*)0;
  return NULL;
}

void* mulr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* orrr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* sdivr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* strbio(void* rt, void* rn, void* off) {
  return (void*)((long)(((long)(((long)(((long)(((long)(956301312) + (long)(off))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rt));
  return NULL;
}

void* strbr(void* rt, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* stroff(void* rt, void* rn, void* off) {
  return (void*)((long)(((long)(((long)(((long)(((long)(4177526784) + (long)(0))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rt));
  return NULL;
}

void* subi(void* rd, void* rn, void* im) {
  return (void*)0;
  return NULL;
}

void* subr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* u16le(void* v) {
  return (void*)"";
  return NULL;
}

void* u32le(void* v) {
  return (void*)"";
  return NULL;
}

void* u64le(void* v) {
  return (void*)"";
  return NULL;
}

void* udivr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* umulh(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* addsr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2868903936) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* subsr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* smulh(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* ldrxr(void* rt, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* strxr(void* rt, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* ea_rir_vers_elf(void* rir) {
  return (void*)"";
  return NULL;
}

void* chmod(void* chemin, void* mode) {
  return (void*)0;
  return NULL;
}

void* execve(void* chemin) {
  return (void*)0;
  return NULL;
}

void* js_lignes(void* s) {
Liste* tmp224 = liste_new(1);
tmp224->data[0] = (long)"";
  return (void*)tmp224;
  return NULL;
}

void* js_tokens(void* s) {
  void* n = NULL;
  void* buf = NULL;
  void* r = NULL;
  void* c = NULL;
  void* i = NULL;
Liste* tmp225 = liste_new(1);
tmp225->data[0] = (long)"";
  r = (void*)tmp225;
  buf = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)((Liste*)s)->data[(long)i];
    if ((long)(((((c == "(") || (c == ")")) || (c == " ")) || (c == "\\t")))) {
      if ((long)((((Liste*)buf)->len > 0))) {
liste_joindre((Liste*)r, (long)buf);
        r;
        buf = (void*)"";
      }
      if ((long)(((c == "(") || (c == ")")))) {
liste_joindre((Liste*)r, (long)c);
        r;
      }
      i = (void*)((long)(i) + (long)(1));
    } else {
      buf = (void*)((long)(buf) + (long)(c));
      i = (void*)((long)(i) + (long)(1));
    }
  }
  if ((long)((((Liste*)buf)->len > 0))) {
liste_joindre((Liste*)r, (long)buf);
    r;
  }
  return (void*)r;
  return NULL;
}

void* js_debut(void* s, void* pre) {
  return (void*)0;
  return NULL;
}

void* js_trim(void* s) {
  return (void*)"";
  return NULL;
}

void* js_wrap(void* v, void* m) {
  return (void*)0;
  return NULL;
}

void* js_erreur(void* msg) {
  return (void*)0;
  return NULL;
}

void* js_derniere_erreur(void) {
  return (void*)"";
  return NULL;
}

void* js_est_op(void* lig) {
  return (void*)0;
  return NULL;
}

void* js_parse_rir(void* rir) {
  return (void*)0;
  return NULL;
}

void* js_fn_id(void* nom) {
  return (void*)0;
  return NULL;
}

void* js_slot_of(void* fi, void* nom) {
  return (void*)0;
  return NULL;
}

void* js_emit(void* w) {
  return (void*)0;
  return NULL;
}

void* js_emit_rel(void* kind, void* cible) {
  return (void*)0;
  return NULL;
}

void* js_mark(void* nom) {
  return (void*)0;
  return NULL;
}

void* js_find(void* nom) {
  void* bar = NULL;
  void* js_lbl = NULL;
  void* i = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)js_lbl)->len))) {
    bar = (void*)g4_pos(((Liste*)js_lbl)->data[(long)i], "|");
    if ((long)(((bar > 0) && (0 == nom)))) {
      return (void*)NULL;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* js_patch(void) {
  void* out = NULL;
  void* pos = NULL;
  void* js_code = NULL;
  void* r = NULL;
  void* off = NULL;
  void* kind = NULL;
  void* js_rel = NULL;
  void* w = NULL;
  void* bar = NULL;
  void* ok = NULL;
  void* cible = NULL;
  void* i = NULL;
Liste* tmp226 = liste_new(1);
tmp226->data[0] = (long)0;
  out = (void*)tmp226;
  i = (void*)1;
  ok = (void*)1;
  while ((long)((i < ((Liste*)js_code)->len))) {
    w = (void*)((Liste*)js_code)->data[(long)i];
    r = (void*)((Liste*)js_rel)->data[(long)i];
    bar = (void*)g4_pos(r, "|");
    if ((long)((bar > 0))) {
      kind = (void*)NULL;
      cible = (void*)NULL;
      pos = (void*)js_find(cible);
      if ((long)((pos < 0))) {
        ok = (void*)0;
        w = (void*)0;
      } else {
        off = (void*)((long)(pos) - (long)(i));
        if ((long)((kind == "B"))) {
          w = (void*)((long)(335544320) + (long)(js_wrap(off, 67108864)));
        } else {
          if ((long)((kind == "BL"))) {
            w = (void*)((long)(2483027968) + (long)(js_wrap(off, 67108864)));
          } else {
            if ((long)((kind == "CBZ"))) {
              w = (void*)((long)(((long)(3019898880) + (long)(js_wrap(off, 524288)))) * (long)(32));
            } else {
              if ((long)((kind == "CBZ6"))) {
                w = (void*)((long)(((long)(((long)(3019898880) + (long)(js_wrap(off, 524288)))) * (long)(32))) + (long)(6));
              } else {
                if ((long)((kind == "BMI"))) {
                  w = (void*)((long)(((long)(((long)(1409286144) + (long)(js_wrap(off, 524288)))) * (long)(32))) + (long)(4));
                } else {
                  if ((long)((kind == "BEQ"))) {
                    w = (void*)((long)(((long)(1409286144) + (long)(js_wrap(off, 524288)))) * (long)(32));
                  } else {
                    ok = (void*)0;
                  }
                }
              }
            }
          }
        }
      }
    }
liste_joindre((Liste*)out, (long)w);
    out;
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((ok == 0))) {
    js_erreur("relocation non résolue");
liste_joindre((Liste*)out, (long)0);
    out;
  }
  return (void*)out;
  return NULL;
}

void* js_mov(void* rd, void* v0) {
  return (void*)0;
  return NULL;
}

void* js_newtmp(void) {
  return (void*)0;
  return NULL;
}

void* js_slotoff(void* i) {
  return (void*)0;
  return NULL;
}

void* js_frame(void) {
  return (void*)0;
  return NULL;
}

void* js_cond(void* op) {
  if ((long)((op == "<"))) {
    return (void*)11;
  }
  if ((long)((op == "<="))) {
    return (void*)13;
  }
  if ((long)((op == ">"))) {
    return (void*)12;
  }
  if ((long)((op == ">="))) {
    return (void*)10;
  }
  if ((long)((op == "=="))) {
    return (void*)0;
  }
  if ((long)((op == "!="))) {
    return (void*)1;
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* js_expr(void* t, void* p, void* fi) {
  return (void*)0;
  return NULL;
}

void* js_emit_print(void) {
  js_mark("PRINT");
  js_emit(subi(31, 31, 64));
  js_emit(stroff(30, 31, 0));
  js_emit(stroff(0, 31, 8));
  js_emit(cmpi(0, 0));
  js_emit_rel("BMI", "PRINT_NEG");
  js_emit(movz(6, 0));
  js_emit(movz(5, 47));
  js_emit(cmpi(0, 0));
  js_emit(cset(9, 0));
  js_emit(movz(1, 48));
  js_emit(strbr(1, 31, 5));
  js_emit_rel("B", "PRINT_CONV");
  js_mark("PRINT_NEG");
  js_emit(subr(0, 31, 0));
  js_emit(stroff(0, 31, 8));
  js_emit(movz(6, 1));
  js_emit(movz(5, 47));
  js_emit(movz(9, 0));
  js_mark("PRINT_CONV");
  js_emit(ldroff(0, 31, 8));
  js_emit(cmpi(0, 0));
  js_emit_rel("BEQ", "PRINT_DONE");
  js_emit(movz(2, 10));
  js_emit(udivr(1, 0, 2));
  js_emit(msubr(3, 2, 1, 0));
  js_emit(stroff(1, 31, 8));
  js_emit(addi(3, 3, 48));
  js_emit(strbr(3, 31, 5));
  js_emit(subi(5, 5, 1));
  js_emit_rel("B", "PRINT_CONV");
  js_mark("PRINT_DONE");
  js_emit_rel("CBZ6", "PRINT_WRAP");
  js_emit(movz(1, 45));
  js_emit(strbr(1, 31, 5));
  js_mark("PRINT_WRAP");
  js_emit(movz(1, 10));
  js_emit(strbio(1, 31, 48));
  js_emit(movz(7, 1));
  js_emit(subr(7, 7, 6));
  js_emit(subr(7, 7, 9));
  js_emit(addi(1, 31, 0));
  js_emit(addr(1, 1, 5));
  js_emit(addr(1, 1, 7));
  js_emit(movz(2, 49));
  js_emit(subr(2, 2, 5));
  js_emit(subr(2, 2, 7));
  js_emit(movz(0, 1));
  js_emit(movz(8, 64));
  js_emit(SVC_I());
  js_emit(ldroff(30, 31, 0));
  js_emit(addi(31, 31, 64));
  js_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* js_emit_fn(void* fi) {
  return (void*)0;
  return NULL;
}

void* js_assemble(void* parts) {
  return (void*)"";
  return NULL;
}

void* js_elf(void* code) {
  void* codeoff = NULL;
  void* taille = NULL;
  void* entree = NULL;
  void* p = NULL;
  void* z = NULL;
  void* j = NULL;
  void* chunk = NULL;
  void* base = NULL;
  void* i = NULL;
  base = (void*)4194304;
  codeoff = (void*)120;
  entree = (void*)((long)(base) + (long)(codeoff));
  taille = (void*)((long)(((long)(codeoff) + (long)(4))) * (long)(((long)(((Liste*)code)->len) - (long)(1))));
Liste* tmp227 = liste_new(1);
tmp227->data[0] = (long)"";
  p = (void*)tmp227;
liste_joindre((Liste*)p, (long)((long)(((long)(((long)(((long)(((long)(octet_brut(127)) + (long)("ELF"))) + (long)(octet_brut(2)))) + (long)(octet_brut(1)))) + (long)(octet_brut(1)))) + (long)(octet_brut(0))));
  p;
  z = (void*)0;
  while ((long)((z < 8))) {
liste_joindre((Liste*)p, (long)octet_brut(0));
    p;
    z = (void*)((long)(z) + (long)(1));
  }
liste_joindre((Liste*)p, (long)((long)(((long)(u16le(2)) + (long)(u16le(183)))) + (long)(u32le(1))));
  p;
liste_joindre((Liste*)p, (long)((long)(((long)(((long)(u64le(entree)) + (long)(u64le(64)))) + (long)(u64le(0)))) + (long)(u32le(0))));
  p;
liste_joindre((Liste*)p, (long)((long)(((long)(((long)(((long)(((long)(u16le(64)) + (long)(u16le(56)))) + (long)(u16le(1)))) + (long)(u16le(0)))) + (long)(u16le(0)))) + (long)(u16le(0))));
  p;
liste_joindre((Liste*)p, (long)((long)(((long)(((long)(((long)(u32le(1)) + (long)(u32le(5)))) + (long)(u64le(0)))) + (long)(u64le(base)))) + (long)(u64le(base))));
  p;
liste_joindre((Liste*)p, (long)((long)(((long)(u64le(taille)) + (long)(u64le(taille)))) + (long)(u64le(4096))));
  p;
  i = (void*)0;
  while ((long)(((long)(((long)((i < codeoff)) - (long)(64))) - (long)(56)))) {
liste_joindre((Liste*)p, (long)octet_brut(0));
    p;
    i = (void*)((long)(i) + (long)(1));
  }
  i = (void*)1;
  while ((long)((i < ((Liste*)code)->len))) {
    chunk = (void*)"";
    j = (void*)0;
    while ((long)(((j < 8) && (((long)(i) + (long)(j)) < ((Liste*)code)->len)))) {
      chunk = (void*)((long)(chunk) + (long)(u32le(((Liste*)code)->data[(long)((long)(i) + (long)(j))])));
      j = (void*)((long)(j) + (long)(1));
    }
liste_joindre((Liste*)p, (long)chunk);
    p;
    i = (void*)((long)(i) + (long)(8));
  }
  return (void*)js_assemble(p);
  return NULL;
}

void* js_eligible(void* rir) {
  return (void*)0;
  return NULL;
}

void* or_dummy2(void* w) {
  return (void*)0;
  return NULL;
}

void* or_dummy(void* w) {
  return (void*)0;
  return NULL;
}

void* js_compiler(void* rir) {
  return (void*)"";
  return NULL;
}

void* js_run(void* rir) {
  return (void*)0;
  return NULL;
}

void* mc_scan_pos(void* s, void* mot, void* dep) {
  return (void*)0;
  return NULL;
}

void* mc_scan_lignes(void* s) {
Liste* tmp228 = liste_new(1);
tmp228->data[0] = (long)"";
  return (void*)tmp228;
  return NULL;
}

void* mc_scan_caracteres(void* s) {
Liste* tmp229 = liste_new(1);
tmp229->data[0] = (long)"";
  return (void*)tmp229;
  return NULL;
}

void* mc_hashes(void* src) {
  return (void*)"";
  return NULL;
}

void* dossier_temp(void) {
  return (void*)"";
  return NULL;
}

void* mc_cache_chemin(void* src) {
  return (void*)"";
  return NULL;
}

void* mc_cache_chemin_sh(void* src, void* sh) {
  void* r = NULL;
  r = (void*)lsrc_ls_import_suivant(src, 0);
  if ((long)((0 >= 0))) {
    return (void*)"";
  }
  return (void*)((long)(((long)(((long)(dossier_temp()) + (long)("/rircache_v2front2_"))) + (long)(sh))) + (long)(".rir"));
  return NULL;
}

void* mc_enc(void* s) {
  return (void*)"";
  return NULL;
}

void* mc_dec(void* s, void* p) {
Liste* tmp230 = liste_new(1);
tmp230->data[0] = (long)"";
  return (void*)tmp230;
  return NULL;
}

void* mc_io_verifier_rejouer(void* meta) {
  return (void*)0;
  return NULL;
}

void* mc_count_mot(void* s, void* mot) {
  return (void*)0;
  return NULL;
}

void* mc_trace_eligible(void* rir) {
  return (void*)0;
  return NULL;
}

void* mc_fold_ligne_puissance(void* l) {
  return (void*)"";
  return NULL;
}

void* mc_fold_rir_powers(void* rir) {
  return (void*)"";
  return NULL;
}

void* mcce_tokens(void* s) {
Liste* tmp231 = liste_new(1);
tmp231->data[0] = (long)"";
  return (void*)tmp231;
  return NULL;
}

void* mcce_unescape(void* tok) {
  void* deb = NULL;
  void* n = NULL;
  void* c = NULL;
  void* i = NULL;
  void* fin = NULL;
  void* d = NULL;
  void* r = NULL;
  n = (void*)((Liste*)tok)->len;
  deb = (void*)0;
  fin = (void*)n;
  if ((long)(((n > 1) && (0 == "\\\"")))) {
    deb = (void*)1;
  }
  if ((long)(((fin > deb) && (0 == "\\\"")))) {
    fin = (void*)((long)(fin) - (long)(1));
  }
  r = (void*)"";
  i = (void*)deb;
  c = (void*)"";
  d = (void*)"";
  while ((long)((i < fin))) {
    c = (void*)NULL;
    if ((long)(((c == "\\\\") && (((long)(i) + (long)(1)) < fin)))) {
      d = (void*)NULL;
      if ((long)((d == "n"))) {
        r = (void*)((long)(r) + (long)(0));
        i = (void*)((long)(i) + (long)(2));
      } else {
        if ((long)((d == "r"))) {
          r = (void*)((long)(r) + (long)(0));
          i = (void*)((long)(i) + (long)(2));
        } else {
          if ((long)((d == "t"))) {
            r = (void*)((long)(r) + (long)(0));
            i = (void*)((long)(i) + (long)(2));
          } else {
            if ((long)((d == "\\\""))) {
              r = (void*)((long)(r) + (long)(0));
              i = (void*)((long)(i) + (long)(2));
            } else {
              if ((long)((d == "\\\\"))) {
                r = (void*)((long)(r) + (long)(0));
                i = (void*)((long)(i) + (long)(2));
              } else {
                r = (void*)((long)(r) + (long)(c));
                i = (void*)((long)(i) + (long)(1));
              }
            }
          }
        }
      }
    } else {
      r = (void*)((long)(r) + (long)(c));
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)r;
  return NULL;
}

void* mcce_normdec(void* tok) {
  return (void*)"";
  return NULL;
}

void* mcce_digits(void* s) {
  void* i = NULL;
  void* n = NULL;
  void* c = NULL;
  n = (void*)((Liste*)s)->len;
  if ((long)((n < 1))) {
    return (void*)0;
  }
  i = (void*)0;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)(((c < "0") || (c > "9")))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
  return NULL;
}

void* mcce_int(void* tok) {
  void* v = NULL;
  void* neg = NULL;
  void* s = NULL;
  s = (void*)tok;
  neg = (void*)0;
  while ((long)(((((Liste*)s)->len > 0) && (0 == "-")))) {
    if ((long)((neg == 0))) {
      neg = (void*)1;
    } else {
      neg = (void*)0;
    }
    s = (void*)NULL;
  }
  s = (void*)mcce_normdec(tok);
  neg = (void*)0;
  if ((long)(((((Liste*)s)->len > 0) && (0 == "-")))) {
    neg = (void*)1;
    s = (void*)NULL;
  }
  if ((long)(((((Liste*)s)->len > 12) || (mcce_digits(s) == 0)))) {
    return (void*)999999999999999999;
  }
  v = (void*)NULL;
  if ((long)((neg == 1))) {
    return (void*)((long)(0) - (long)(v));
  }
  return (void*)v;
  return NULL;
}

void* mcce_var(void* vars, void* nom) {
  return (void*)"";
  return NULL;
}

void* mcce_eval(void* t, void* p, void* vars) {
Liste* tmp232 = liste_new(1);
tmp232->data[0] = (long)"";
  return (void*)tmp232;
  return NULL;
}

void* mcce_affiche(void* v) {
  return (void*)"";
  return NULL;
}

void* mcce_trim(void* s) {
  return (void*)"";
  return NULL;
}

void* mcce_slotname(void* noms, void* slot) {
  return (void*)"";
  return NULL;
}

void* mcce_src_lines(void* src) {
Liste* tmp233 = liste_new(1);
tmp233->data[0] = (long)"";
  return (void*)tmp233;
  return NULL;
}

void* mcce_src_arg(void* a, void* long_ok) {
  return (void*)"";
  return NULL;
}

void* mcce_src_args(void* s) {
  void* n = NULL;
  void* egc = NULL;
  void* cur = NULL;
  void* r = NULL;
  void* c = NULL;
  void* prof = NULL;
  void* i = NULL;
Liste* tmp234 = liste_new(1);
tmp234->data[0] = (long)"";
  r = (void*)tmp234;
  cur = (void*)"";
  prof = (void*)0;
  egc = (void*)0;
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  c = (void*)"";
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((egc == 1))) {
      cur = (void*)((long)(cur) + (long)(c));
      if ((long)((c == "\\\\"))) {
        i = (void*)((long)(i) + (long)(1));
        if ((long)((i < n))) {
          cur = (void*)((long)(cur) + (long)(0));
        }
      } else {
        if ((long)((c == "\\\""))) {
          egc = (void*)0;
        }
      }
    } else {
      if ((long)((c == "\\\""))) {
        cur = (void*)((long)(cur) + (long)(c));
        egc = (void*)1;
      } else {
        if ((long)((c == "("))) {
          prof = (void*)((long)(prof) + (long)(1));
          cur = (void*)((long)(cur) + (long)(c));
        } else {
          if ((long)((c == ")"))) {
            prof = (void*)((long)(prof) - (long)(1));
            cur = (void*)((long)(cur) + (long)(c));
          } else {
            if ((long)(((c == ",") && (prof == 0)))) {
liste_joindre((Liste*)r, (long)cur);
              r;
              cur = (void*)"";
            } else {
              cur = (void*)((long)(cur) + (long)(c));
            }
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
liste_joindre((Liste*)r, (long)cur);
  r;
  return (void*)r;
  return NULL;
}

void* mcce_src_pos(void* s, void* mot) {
  return (void*)0;
  return NULL;
}

void* mcce_src_expr(void* e) {
  return (void*)"";
  return NULL;
}

void* mcce_fold_source(void* src) {
  void* nv = NULL;
  void* rir = NULL;
  void* l = NULL;
  void* num = NULL;
  void* lignes = NULL;
  void* arg = NULL;
  void* rose_var_vc = NULL;
  void* rose_var_vi = NULL;
  void* ops = NULL;
  void* p = NULL;
  void* nomv = NULL;
  void* noms = NULL;
  void* t = NULL;
  void* ex = NULL;
  void* i = NULL;
  lignes = (void*)mcce_src_lines(src);
  rir = (void*)"rir\\nfonction $principal\\n  retour vide\\n  n_slots 0\\n  noms\\n  globaux 0\\n  ops\\n";
  ops = (void*)"";
  noms = (void*)"";
  nv = (void*)0;
  i = (void*)1;
  l = (void*)"";
  t = (void*)"";
  p = (void*)0;
  ex = (void*)"";
  num = (void*)"";
  nomv = (void*)"";
  arg = (void*)"";
  // Assignation ignorée (conflit avec fonction): vi
  // Assignation ignorée (conflit avec fonction): vc
  while ((long)((i < ((Liste*)lignes)->len))) {
    l = (void*)mcce_trim(((Liste*)lignes)->data[(long)i]);
    if ((long)((((((Liste*)l)->len > 0) && (0 != "#")) && (0 != "%%")))) {
      if ((long)((0 == ">>"))) {
        ex = (void*)mcce_src_expr(NULL);
        if ((long)((((Liste*)ex)->len == 0))) {
          return (void*)"";
        }
        ex = (void*)((long)("afficher ") + (long)(ex));
      } else {
        p = (void*)mcce_src_pos(l, "=");
        if ((long)(((p < 2) || (0 != "$")))) {
          return (void*)"";
        }
        nomv = (void*)NULL;
        arg = (void*)mcce_src_arg(NULL, 1);
        if ((long)((((Liste*)arg)->len == 0))) {
          return (void*)"";
        }
        ex = (void*)((long)(((long)(((long)("affect_ast slot ") + (long)(0))) + (long)(" = "))) + (long)(arg));
        noms = (void*)((long)(((long)(((long)(((long)(noms) + (long)(" ["))) + (long)(0))) + (long)("]"))) + (long)(nomv));
        nv = (void*)((long)(nv) + (long)(1));
      }
      num = (void*)((long)("000") + (long)(0));
      num = (void*)NULL;
      ops = (void*)((long)(((long)(((long)(((long)(((long)(ops) + (long)("    "))) + (long)(num))) + (long)(" "))) + (long)(ex))) + (long)("\\n"));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((nv > 0))) {
    rir = (void*)((long)(((long)(((long)(((long)("rir\\nfonction $principal\\n  retour vide\\n  n_slots ") + (long)(0))) + (long)("\\n  noms"))) + (long)(noms))) + (long)("\\n  globaux 0\\n  ops\\n"));
  }
  if ((long)((((Liste*)ops)->len == 0))) {
    return (void*)"";
  }
  return (void*)mcce_fold(((long)(rir) + (long)(ops)));
  return NULL;
}

void* mcce_fold(void* rir) {
  void* bi = NULL;
  void* emit = NULL;
  void* e = NULL;
  void* j = NULL;
  void* t = NULL;
  void* nv = NULL;
  void* l = NULL;
  void* pay = NULL;
  void* nomvar = NULL;
  void* bar = NULL;
  void* lc = NULL;
  void* out = NULL;
  void* lignes = NULL;
  void* ki = NULL;
  void* lc2 = NULL;
  void* part = NULL;
  void* vars = NULL;
  void* nt = NULL;
  void* noms = NULL;
  void* estop = NULL;
  lignes = (void*)mc_scan_lignes(rir);
  out = (void*)"";
  nv = (void*)0;
Liste* tmp235 = liste_new(1);
tmp235->data[0] = (long)"";
  vars = (void*)tmp235;
Liste* tmp236 = liste_new(1);
tmp236->data[0] = (long)"";
  noms = (void*)tmp236;
Liste* tmp237 = liste_new(1);
tmp237->data[0] = (long)"";
  t = (void*)tmp237;
Liste* tmp238 = liste_new(1);
tmp238->data[0] = (long)"";
  e = (void*)tmp238;
  l = (void*)"";
  lc = (void*)"";
  pay = (void*)"";
  lc2 = (void*)"";
  nomvar = (void*)"";
  part = (void*)"";
  bar = (void*)0;
  bi = (void*)0;
Liste* tmp239 = liste_new(1);
tmp239->data[0] = (long)"";
  nt = (void*)tmp239;
  estop = (void*)0;
  emit = (void*)0;
  j = (void*)1;
  while ((long)((j < ((Liste*)lignes)->len))) {
    l = (void*)((Liste*)lignes)->data[(long)j];
    lc = (void*)mcce_trim(l);
    estop = (void*)0;
    if ((long)((((((Liste*)lc)->len >= 5) && (mcce_digits(NULL) == 1)) && (0 == " ")))) {
      estop = (void*)1;
    }
    if ((long)((estop == 0))) {
      if ((long)((((Liste*)lc)->len == 0))) {
      } else {
        if ((long)(((((((((lc == "rir") || (lc == "fonction $principal")) || (lc == "retour vide")) || (0 == "n_slots ")) || (lc == "noms")) || (0 == "noms ")) || (0 == "globaux ")) || (lc == "ops")))) {
          if ((long)((0 == "noms "))) {
            nt = (void*)mcce_tokens(lc);
            ki = (void*)2;
            while ((long)((ki < ((Liste*)nt)->len))) {
              part = (void*)((Liste*)nt)->data[(long)ki];
              bar = (void*)((long)(0) - (long)(1));
              bi = (void*)0;
              while ((long)((bi < ((Liste*)part)->len))) {
                if ((long)((0 == "]"))) {
                  bar = (void*)bi;
                }
                bi = (void*)((long)(bi) + (long)(1));
              }
              if ((long)((bar > 1))) {
liste_joindre((Liste*)noms, (long)0);
                noms;
liste_joindre((Liste*)noms, (long)0);
                noms;
              }
              ki = (void*)((long)(ki) + (long)(1));
            }
          }
        } else {
          return (void*)"";
        }
      }
    } else {
      pay = (void*)NULL;
      t = (void*)mcce_tokens(pay);
Liste* tmp240 = liste_new(1);
tmp240->data[0] = (long)"";
      e = (void*)tmp240;
      emit = (void*)0;
      if ((long)(((((((Liste*)t)->len > 5) && ((((Liste*)t)->data[(long)1] == "affect_ast") || (((Liste*)t)->data[(long)1] == "affect"))) && (((Liste*)t)->data[(long)2] == "slot")) && (((Liste*)t)->data[(long)4] == "=")))) {
        e = (void*)mcce_eval(t, 5, vars);
        if ((long)((0 == "!"))) {
          return (void*)"";
        }
        nomvar = (void*)mcce_slotname(noms, ((Liste*)t)->data[(long)3]);
liste_joindre((Liste*)vars, (long)((Liste*)t)->data[(long)3]);
        vars;
liste_joindre((Liste*)vars, (long)((Liste*)e)->data[(long)1]);
        vars;
        if ((long)((nomvar != ((Liste*)t)->data[(long)3]))) {
liste_joindre((Liste*)vars, (long)nomvar);
          vars;
liste_joindre((Liste*)vars, (long)((Liste*)e)->data[(long)1]);
          vars;
        }
      } else {
        if ((long)(((((Liste*)t)->len > 1) && (((Liste*)t)->data[(long)1] == "afficher_abstrait")))) {
          emit = (void*)1;
          if ((long)((((Liste*)t)->data[(long)2] == "slot"))) {
            lc2 = (void*)mcce_var(vars, ((Liste*)t)->data[(long)3]);
            if ((long)((((Liste*)lc2)->len < 2))) {
              return (void*)"";
            }
            pay = (void*)mcce_affiche(lc2);
          } else {
            if ((long)((((Liste*)t)->data[(long)2] == "s"))) {
              pay = (void*)mcce_unescape(((Liste*)t)->data[(long)3]);
            } else {
              if ((long)((((Liste*)t)->data[(long)2] == "entier"))) {
                pay = (void*)mcce_normdec(((Liste*)t)->data[(long)3]);
              } else {
                return (void*)"";
              }
            }
          }
          if ((long)((((Liste*)pay)->len == 0))) {
            return (void*)"";
          }
        } else {
          if ((long)(((((Liste*)t)->len > 1) && (((Liste*)t)->data[(long)1] == "afficher")))) {
            emit = (void*)1;
            e = (void*)mcce_eval(t, 2, vars);
            if ((long)((0 == "!"))) {
              return (void*)"";
            }
            pay = (void*)mcce_affiche(((Liste*)e)->data[(long)1]);
          } else {
            return (void*)"";
          }
        }
      }
      if ((long)((emit == 1))) {
        if ((long)((nv > 0))) {
          out = (void*)((long)(out) + (long)("\\n"));
        }
        out = (void*)((long)(out) + (long)(pay));
        nv = (void*)((long)(nv) + (long)(1));
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((nv == 0))) {
    return (void*)"";
  }
  return (void*)out;
  return NULL;
}

void* mc_const_programme(void* rir) {
  return (void*)"";
  return NULL;
}

void* mcf_ok(void* v) {
  return (void*)0;
  return NULL;
}

void* mcf_eval(void* t, void* p, void* sv) {
  void* nx = NULL;
  void* va = NULL;
  void* uop = NULL;
  void* r = NULL;
  void* y = NULL;
  void* rose_var_vb = NULL;
  void* c = NULL;
  void* s = NULL;
  void* d = NULL;
  void* tb = NULL;
  void* ah = NULL;
  void* b = NULL;
  void* op = NULL;
  void* q = NULL;
  void* res = NULL;
  void* o = NULL;
  void* v = NULL;
  void* ta = NULL;
  void* a = NULL;
  void* x = NULL;
  void* es = NULL;
  void* nt = NULL;
  void* h = NULL;
  void* ix = NULL;
  void* neg = NULL;
  void* e = NULL;
Liste* tmp241 = liste_new(1);
tmp241->data[0] = (long)"";
  r = (void*)tmp241;
  nt = (void*)((Liste*)t)->len;
  if ((long)(((p < 1) || (p >= nt)))) {
    return (void*)r;
  }
  h = (void*)((Liste*)t)->data[(long)p];
  if ((long)((h == "entier"))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    s = (void*)((Liste*)t)->data[(long)q];
    d = (void*)s;
    if ((long)(((((Liste*)d)->len > 0) && (0 == "-")))) {
      d = (void*)NULL;
    }
    if ((long)(((((Liste*)d)->len > 4000) || (!(digits_only(d)))))) {
      return (void*)r;
    }
liste_joindre((Liste*)r, (long)vi(bnorm(s)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((h == "s"))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((q >= nt))) {
      return (void*)r;
    }
liste_joindre((Liste*)r, (long)vs(mcce_unescape(((Liste*)t)->data[(long)q])));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((h == "b"))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    if ((long)(((((Liste*)t)->data[(long)q] == "vraie") || (((Liste*)t)->data[(long)q] == "vrai")))) {
liste_joindre((Liste*)r, (long)"b:1");
      r;
    } else {
      if ((long)((((Liste*)t)->data[(long)q] == "faux"))) {
liste_joindre((Liste*)r, (long)"b:0");
        r;
      } else {
        return (void*)r;
      }
    }
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((h == "slot"))) {
    q = (void*)((long)(p) + (long)(1));
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    if ((long)((!(digits_only(((Liste*)t)->data[(long)q]))))) {
      return (void*)r;
    }
    ix = (void*)((long)(0) + (long)(1));
    if ((long)(((ix < 1) || (ix >= ((Liste*)sv)->len)))) {
      return (void*)r;
    }
    v = (void*)((Liste*)sv)->data[(long)ix];
    if ((long)((((Liste*)v)->len < 2))) {
      return (void*)r;
    }
liste_joindre((Liste*)r, (long)v);
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((h != "("))) {
    return (void*)r;
  }
  if ((long)((((long)(p) + (long)(1)) >= nt))) {
    return (void*)r;
  }
  ah = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(1))];
  if ((long)(((((ah == "entier") || (ah == "s")) || (ah == "b")) || (ah == "slot")))) {
    a = (void*)mcf_eval(t, ((long)(p) + (long)(1)), sv);
    if ((long)((!(mcf_ok(a))))) {
      return (void*)r;
    }
    q = (void*)NULL;
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    if ((long)((((Liste*)t)->data[(long)q] != ")"))) {
      return (void*)r;
    }
liste_joindre((Liste*)r, (long)((Liste*)a)->data[(long)1]);
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  op = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(1))];
Liste* tmp242 = liste_new(1);
tmp242->data[0] = (long)"";
  a = (void*)tmp242;
Liste* tmp243 = liste_new(1);
tmp243->data[0] = (long)"";
  b = (void*)tmp243;
  q = (void*)0;
  nx = (void*)0;
  va = (void*)"";
  // Assignation ignorée (conflit avec fonction): vb
  if ((long)(((op == "bin") || (op == "binaire")))) {
    if ((long)((((long)(p) + (long)(2)) >= nt))) {
      return (void*)r;
    }
    o = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(2))];
    a = (void*)mcf_eval(t, ((long)(p) + (long)(3)), sv);
    if ((long)((!(mcf_ok(a))))) {
      return (void*)r;
    }
    q = (void*)NULL;
    b = (void*)mcf_eval(t, q, sv);
    if ((long)((!(mcf_ok(b))))) {
      return (void*)r;
    }
    q = (void*)NULL;
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    if ((long)((((Liste*)t)->data[(long)q] != ")"))) {
      return (void*)r;
    }
    nx = (void*)((long)(q) + (long)(1));
    va = (void*)((Liste*)a)->data[(long)1];
    // Assignation ignorée (conflit avec fonction): vb
    ta = (void*)vtag(va);
    tb = (void*)vtag(vb);
    if ((long)(((((((o == "<") || (o == "<=")) || (o == ">")) || (o == ">=")) || (o == "==")) || (o == "!=")))) {
      if ((long)((!(((((ta == "i") && (tb == "i")) || ((ta == "s") && (tb == "s"))) || ((ta == "b") && (tb == "b"))))))) {
        return (void*)r;
      }
      c = (void*)val_cmp(va, vb);
      res = (void*)0;
      if ((long)((o == "<"))) {
        res = (void*)(c < 0);
      }
      if ((long)((o == "<="))) {
        res = (void*)(c <= 0);
      }
      if ((long)((o == ">"))) {
        res = (void*)(c > 0);
      }
      if ((long)((o == ">="))) {
        res = (void*)(c >= 0);
      }
      if ((long)((o == "=="))) {
        res = (void*)(c == 0);
      }
      if ((long)((o == "!="))) {
        res = (void*)(c != 0);
      }
liste_joindre((Liste*)r, (long)vb(res));
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    if ((long)(((o == "et") || (o == "ou")))) {
      x = (void*)val_truth(va);
      y = (void*)val_truth(vb);
      if ((long)((o == "et"))) {
liste_joindre((Liste*)r, (long)vb((x && y)));
        r;
      } else {
liste_joindre((Liste*)r, (long)vb((x || y)));
        r;
      }
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    if ((long)((((((o == "+") || (o == "-")) || (o == "*")) || (o == "/")) || (o == "%")))) {
      if ((long)((!((((ta == "i") && (tb == "i")) || (((ta == "s") && (tb == "s")) && (o == "+"))))))) {
        return (void*)r;
      }
      if ((long)((((o == "/") || (o == "%")) && (vpay(vb) == "0")))) {
        return (void*)r;
      }
      if ((long)(((o == "*") && ((((Liste*)vpay(va))->len > 2000) || (((Liste*)vpay(vb))->len > 2000))))) {
        return (void*)r;
      }
      v = (void*)vi("0");
      if ((long)((o == "+"))) {
        v = (void*)val_add(va, vb);
      }
      if ((long)((o == "-"))) {
        v = (void*)val_sub(va, vb);
      }
      if ((long)((o == "*"))) {
        v = (void*)val_mul(va, vb);
      }
      if ((long)((o == "/"))) {
        v = (void*)val_div(va, vb);
      }
      if ((long)((o == "%"))) {
        v = (void*)val_mod(va, vb);
      }
liste_joindre((Liste*)r, (long)v);
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    if ((long)((o == "^"))) {
      if ((long)(((ta != "i") || (tb != "i")))) {
        return (void*)r;
      }
      es = (void*)vpay(vb);
      neg = (void*)0;
      if ((long)(((((Liste*)es)->len > 0) && (0 == "-")))) {
        neg = (void*)1;
        es = (void*)NULL;
      }
      if ((long)(((((Liste*)es)->len > 4) || (!(digits_only(es)))))) {
        return (void*)r;
      }
      e = (void*)NULL;
      if ((long)((e > 4096))) {
        return (void*)r;
      }
      v = (void*)vi(bpow(vpay(va), e));
      if ((long)(((neg == 1) && (v != vi("1"))))) {
        v = (void*)val_div(vi("1"), v);
      }
liste_joindre((Liste*)r, (long)v);
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    return (void*)r;
  }
  if ((long)((((op == "non") || (op == "neg")) || (op == "uni")))) {
    q = (void*)((long)(p) + (long)(2));
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    uop = (void*)"";
    if ((long)((op == "uni"))) {
      uop = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
    }
    a = (void*)mcf_eval(t, q, sv);
    if ((long)((!(mcf_ok(a))))) {
      return (void*)r;
    }
    q = (void*)NULL;
    if ((long)((q >= nt))) {
      return (void*)r;
    }
    if ((long)((((Liste*)t)->data[(long)q] != ")"))) {
      return (void*)r;
    }
    v = (void*)((Liste*)a)->data[(long)1];
    if ((long)(((op == "non") || (uop == "non")))) {
      v = (void*)vb((!(val_truth(v))));
    }
    if ((long)(((op == "neg") || (uop == "-")))) {
      v = (void*)val_neg(v);
    }
liste_joindre((Liste*)r, (long)v);
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  return (void*)r;
  return NULL;
}

void* mcf_programme(void* rir) {
  return (void*)"";
  return NULL;
}

void* bud_lire(void* chemin) {
  return (void*)"";
  return NULL;
}

void* bud_entier_chaine(void* s) {
  return (void*)0;
  return NULL;
}

void* bud_tokens(void* txt) {
  void* out = NULL;
  void* n = NULL;
  void* cur = NULL;
  void* c = NULL;
  void* quote = NULL;
  void* comment = NULL;
  void* i = NULL;
Liste* tmp244 = liste_new(1);
tmp244->data[0] = (long)"";
  out = (void*)tmp244;
  n = (void*)((Liste*)txt)->len;
  i = (void*)0;
  cur = (void*)"";
  quote = (void*)0;
  comment = (void*)0;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)(comment)) {
      if ((long)((c == 10))) {
        comment = (void*)0;
      }
    } else {
      if ((long)(quote)) {
        if ((long)(((c == 92) && (((long)(i) + (long)(1)) < n)))) {
          i = (void*)((long)(i) + (long)(1));
          cur = (void*)((long)(cur) + (long)(((Liste*)txt)->data[(long)i]));
        } else {
          if ((long)((c == 34))) {
liste_joindre((Liste*)out, (long)cur);
            out;
            cur = (void*)"";
            quote = (void*)0;
          } else {
            cur = (void*)((long)(cur) + (long)(((Liste*)txt)->data[(long)i]));
          }
        }
      } else {
        if ((long)((c == 35))) {
          comment = (void*)1;
        } else {
          if ((long)((c == 34))) {
            quote = (void*)1;
            cur = (void*)"";
          } else {
            if ((long)(((((c == 32) || (c == 9)) || (c == 10)) || (c == 13)))) {
              if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)out, (long)cur);
                out;
                cur = (void*)"";
              }
            } else {
              if ((long)(((((((c == 123) || (c == 125)) || (c == 91)) || (c == 93)) || (c == 44)) || (c == 58)))) {
                if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)out, (long)cur);
                  out;
                  cur = (void*)"";
                }
liste_joindre((Liste*)out, (long)((Liste*)txt)->data[(long)i]);
                out;
              } else {
                cur = (void*)((long)(cur) + (long)(((Liste*)txt)->data[(long)i]));
              }
            }
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)out, (long)cur);
    out;
  }
  return (void*)out;
  return NULL;
}

void* bud_idx(void* r) {
  return (void*)0;
  return NULL;
}

void* bud_acc(void* r) {
Liste* tmp245 = liste_new(1);
tmp245->data[0] = (long)"";
  return (void*)tmp245;
  return NULL;
}

void* bud_sceller(void* j, void* p) {
Liste* tmp246 = liste_new(1);
tmp246->data[0] = (long)"";
  return (void*)tmp246;
  return NULL;
}

void* bud_objet(void* t, void* i, void* prefix, void* acc) {
Liste* tmp247 = liste_new(1);
tmp247->data[0] = (long)"";
  return (void*)tmp247;
  return NULL;
}

void* bud_valeur(void* t, void* i, void* cle, void* acc) {
Liste* tmp248 = liste_new(1);
tmp248->data[0] = (long)"";
  return (void*)tmp248;
  return NULL;
}

void* bud_parse(void* txt) {
  void* cle = NULL;
  void* nt = NULL;
  void* r = NULL;
  void* acc = NULL;
  void* t = NULL;
  void* i = NULL;
  t = (void*)bud_tokens(txt);
  nt = (void*)((Liste*)t)->len;
Liste* tmp249 = liste_new(1);
tmp249->data[0] = (long)"";
  acc = (void*)tmp249;
  i = (void*)1;
  while ((long)((i < nt))) {
    if ((long)((((Liste*)t)->data[(long)i] == ","))) {
      i = (void*)((long)(i) + (long)(1));
    } else {
      cle = (void*)((Liste*)t)->data[(long)i];
      i = (void*)((long)(i) + (long)(1));
      if ((long)(((i < nt) && (((Liste*)t)->data[(long)i] == ":")))) {
        i = (void*)((long)(i) + (long)(1));
      }
      r = (void*)bud_valeur(t, i, cle, acc);
      i = (void*)bud_idx(r);
      acc = (void*)bud_acc(r);
    }
  }
  return (void*)acc;
  return NULL;
}

void* bud_champ(void* paires, void* cle) {
  void* n = NULL;
  void* p = NULL;
  void* lp = NULL;
  void* cible = NULL;
  void* i = NULL;
  cible = (void*)((long)(cle) + (long)("="));
  lp = (void*)((Liste*)cible)->len;
  n = (void*)((Liste*)paires)->len;
  i = (void*)1;
  while ((long)((i < n))) {
    p = (void*)((Liste*)paires)->data[(long)i];
    if ((long)(((((Liste*)p)->len >= lp) && (0 == cible)))) {
      return (void*)NULL;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)"";
  return NULL;
}

void* bud_entier(void* paires, void* cle) {
  void* v = NULL;
  v = (void*)bud_champ(paires, cle);
  if ((long)((((Liste*)v)->len == 0))) {
    return (void*)0;
  }
  return (void*)bud_entier_chaine(v);
  return NULL;
}

void* bud_booleen(void* paires, void* cle) {
  void* v = NULL;
  v = (void*)bud_champ(paires, cle);
  if ((long)((((v == "vrai") || (v == "oui")) || (v == "1")))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* bud_pos_egale(void* p) {
  return (void*)0;
  return NULL;
}

void* bud_valider(void* paires) {
  return (void*)0;
  return NULL;
}

void* tx_ligne(void* ls, void* i) {
  return (void*)"";
  return NULL;
}

void* tx_trim(void* s) {
  return (void*)"";
  return NULL;
}

void* tx_commence(void* s, void* p) {
  return (void*)0;
  return NULL;
}

void* tx_lignes(void* s) {
Liste* tmp250 = liste_new(1);
tmp250->data[0] = (long)"";
  return (void*)tmp250;
  return NULL;
}

void* tx_mot(void* s, void* i) {
  return (void*)"";
  return NULL;
}

void* tx_mot_suiv(void* s, void* i) {
  return (void*)0;
  return NULL;
}

void* tx_tokens(void* s) {
Liste* tmp251 = liste_new(1);
tmp251->data[0] = (long)"";
  return (void*)tmp251;
  return NULL;
}

void* tx_res(void* txt, void* pos) {
  void* r = NULL;
Liste* tmp252 = liste_new(1);
tmp252->data[0] = (long)"";
  r = (void*)tmp252;
liste_joindre((Liste*)r, (long)txt);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
  return NULL;
}

void* tx_nom(void* nom) {
  void* n = NULL;
  n = (void*)nom;
  if ((long)((((Liste*)n)->len > 0))) {
    if ((long)((((Liste*)n)->data[(long)0] == 0))) {
      n = (void*)NULL;
    }
  }
  return (void*)((long)("v_") + (long)(n));
  return NULL;
}

void* tx_lit(void* tok, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_chaine(void* tok, void* c) {
  if ((long)((c == "c"))) {
    return (void*)((long)(((long)("rvStr(") + (long)(tok))) + (long)(")"));
  }
  return (void*)tok;
  return NULL;
}

void* tx_op_bin(void* op, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_token(void* tk, void* i) {
  if ((long)(((i < 0) || (i >= ((Liste*)tk)->len)))) {
    return (void*)"";
  }
  return (void*)((Liste*)tk)->data[(long)i];
  return NULL;
}

void* tx_suit(void* tk, void* q) {
  return (void*)0;
  return NULL;
}

void* tx_expr(void* tk, void* p, void* c) {
  void* r1 = NULL;
  void* args = NULL;
  void* t = NULL;
  void* ra2 = NULL;
  void* args2 = NULL;
  void* i = NULL;
  void* cc = NULL;
  void* r2 = NULL;
  void* n = NULL;
  void* est_nb = NULL;
  void* op = NULL;
  void* premier = NULL;
  void* q = NULL;
  void* premier2 = NULL;
  void* v = NULL;
  void* o = NULL;
  void* h = NULL;
  void* ra = NULL;
  void* txt = NULL;
  void* fn = NULL;
  n = (void*)((Liste*)tk)->len;
  if ((long)((p >= n))) {
    return (void*)tx_res("", p);
  }
  t = (void*)((Liste*)tk)->data[(long)p];
  if ((long)((t == "("))) {
    op = (void*)"";
    if ((long)((((long)(p) + (long)(1)) < n))) {
      op = (void*)((Liste*)tk)->data[(long)((long)(p) + (long)(1))];
    }
    q = (void*)((long)(p) + (long)(2));
    if ((long)(((((op == "bin") || (op == "bin.z")) || (op == "bin.q")) || (op == "bin.f")))) {
      o = (void*)"";
      if ((long)((q < n))) {
        o = (void*)((Liste*)tk)->data[(long)q];
        q = (void*)((long)(q) + (long)(1));
      }
      h = (void*)tx_op_bin(o, c);
      r1 = (void*)tx_expr(tk, q, c);
      q = (void*)NULL;
      r2 = (void*)tx_expr(tk, q, c);
      q = (void*)NULL;
      txt = (void*)((long)(((long)(((long)(((long)("(") + (long)(((Liste*)r1)->data[(long)1]))) + (long)(h))) + (long)(((Liste*)r2)->data[(long)1]))) + (long)(")"));
      if ((long)((((Liste*)h)->len >= 2))) {
        txt = (void*)((long)(((long)(((long)(((long)(((long)(h) + (long)("("))) + (long)(((Liste*)r1)->data[(long)1]))) + (long)(", "))) + (long)(((Liste*)r2)->data[(long)1]))) + (long)(")"));
      }
      return (void*)tx_res(txt, tx_suit(tk, q));
    }
    if ((long)(((op == "neg") || (op == "not")))) {
      r1 = (void*)tx_expr(tk, q, c);
      h = (void*)"rNeg(";
      if ((long)((op == "not"))) {
        h = (void*)"rNot(";
      }
      return (void*)tx_res(((long)(((long)(h) + (long)(((Liste*)r1)->data[(long)1]))) + (long)(")")), tx_suit(tk, NULL));
    }
    if ((long)((((((op == "s") || (op == "chaine")) || (op == "f")) || (op == "q")) || (op == "b")))) {
      v = (void*)"";
      if ((long)((q < n))) {
        v = (void*)((Liste*)tk)->data[(long)q];
      }
      return (void*)tx_res(tx_chaine(v, c), tx_suit(tk, ((long)(q) + (long)(1))));
    }
    if ((long)((((op == "n") || (op == "entier")) || (op == "z")))) {
      v = (void*)"0";
      if ((long)((q < n))) {
        v = (void*)((Liste*)tk)->data[(long)q];
      }
      return (void*)tx_res(tx_lit(v, c), tx_suit(tk, ((long)(q) + (long)(1))));
    }
    if ((long)((op == "slot"))) {
      v = (void*)"0";
      if ((long)((q < n))) {
        v = (void*)((Liste*)tk)->data[(long)q];
      }
      return (void*)tx_res(((long)("s") + (long)(v)), tx_suit(tk, ((long)(q) + (long)(1))));
    }
    if ((long)(((op == "v") || (op == "var")))) {
      v = (void*)"0";
      if ((long)((q < n))) {
        v = (void*)((Liste*)tk)->data[(long)q];
      }
      return (void*)tx_res(tx_nom(v), tx_suit(tk, ((long)(q) + (long)(1))));
    }
    if ((long)(((op == "idx") || (op == "index")))) {
      r1 = (void*)tx_expr(tk, q, c);
      q = (void*)NULL;
      r2 = (void*)tx_expr(tk, q, c);
      return (void*)tx_res(((long)(((long)(((long)(((long)("rGet(") + (long)(((Liste*)r1)->data[(long)1]))) + (long)(", "))) + (long)(((Liste*)r2)->data[(long)1]))) + (long)(")")), tx_suit(tk, NULL));
    }
    if ((long)(((((op == "app") || (op == "appel_rir")) || (op == "appel")) || (op == "call")))) {
      fn = (void*)"";
      if ((long)((q < n))) {
        fn = (void*)((Liste*)tk)->data[(long)q];
        q = (void*)((long)(q) + (long)(1));
      }
      args = (void*)"";
      premier = (void*)1;
      while ((long)(((q < n) && (tx_token(tk, q) != ")")))) {
        ra = (void*)tx_expr(tk, q, c);
        q = (void*)NULL;
        if ((long)((premier == 0))) {
          args = (void*)((long)(args) + (long)(", "));
        }
        premier = (void*)0;
        args = (void*)((long)(args) + (long)(((Liste*)ra)->data[(long)1]));
      }
      return (void*)tx_res(((long)(((long)(((long)(tx_nom(fn)) + (long)("("))) + (long)(args))) + (long)(")")), tx_suit(tk, q));
    }
    args2 = (void*)"";
    premier2 = (void*)1;
    while ((long)(((q < n) && (tx_token(tk, q) != ")")))) {
      ra2 = (void*)tx_expr(tk, q, c);
      q = (void*)NULL;
      if ((long)((premier2 == 0))) {
        args2 = (void*)((long)(args2) + (long)(", "));
      }
      premier2 = (void*)0;
      args2 = (void*)((long)(args2) + (long)(((Liste*)ra2)->data[(long)1]));
    }
    return (void*)tx_res(((long)(((long)(((long)(((long)("r_") + (long)(op))) + (long)("("))) + (long)(args2))) + (long)(")")), tx_suit(tk, q));
  }
  if ((long)((t == "slot"))) {
    v = (void*)"0";
    if ((long)((((long)(p) + (long)(1)) < n))) {
      v = (void*)((Liste*)tk)->data[(long)((long)(p) + (long)(1))];
    }
    return (void*)tx_res(((long)("s") + (long)(v)), ((long)(p) + (long)(2)));
  }
  if ((long)((t == "entier"))) {
    v = (void*)"0";
    if ((long)((((long)(p) + (long)(1)) < n))) {
      v = (void*)((Liste*)tk)->data[(long)((long)(p) + (long)(1))];
    }
    return (void*)tx_res(tx_lit(v, c), ((long)(p) + (long)(2)));
  }
  if ((long)((t == "vrai"))) {
    return (void*)tx_res("true", ((long)(p) + (long)(1)));
  }
  if ((long)((t == "faux"))) {
    return (void*)tx_res("false", ((long)(p) + (long)(1)));
  }
  est_nb = (void*)1;
  if ((long)((((Liste*)t)->len > 0))) {
    i = (void*)0;
    while ((long)((i < ((Liste*)t)->len))) {
      cc = (void*)((Liste*)t)->data[(long)i];
      if ((long)((((cc < 0) || (cc > 9)) && (cc != ((long)(0) - (long)(0)))))) {
        est_nb = (void*)0;
      }
      i = (void*)((long)(i) + (long)(1));
    }
  }
  if ((long)((est_nb == 1))) {
    return (void*)tx_res(tx_lit(t, c), ((long)(p) + (long)(1)));
  }
  return (void*)tx_res(tx_nom(t), ((long)(p) + (long)(1)));
  return NULL;
}

void* tx_rend_expr(void* s, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_pre_js(void) {
  return (void*)"";
  return NULL;
}

void* tx_pre_py(void) {
  return (void*)"# Rose -> Python 3 \\u0014 emetteur Rose pur (emetteur_py.rose).\\nfrom fractions import Fraction\\n\\n\\ndef rTruth(a): return bool(a)\\n\\n\\ndef rNeg(a): return -int(a)\\n\\n\\ndef rNot(a): return not rTruth(a)\\n\\n\\ndef rAdd(a, b):\\n  if isinstance(a, str) and isinstance(b, str): return a + b\\n  return int(a) + int(b)\\n\\n\\ndef rSub(a, b): return int(a) - int(b)\\n\\n\\ndef rMul(a, b): return int(a) * int(b)\\n\\n\\ndef rDiv(a, b): return Fraction(int(a), int(b))\\n\\n\\ndef rMod(a, b): return int(a) % int(b)\\n\\n\\ndef rPow(a, b): return int(a) ** int(b)\\n\\n\\ndef rLt(a, b): return int(a) < int(b)\\n\\n\\ndef rLe(a, b): return int(a) <= int(b)\\n\\n\\ndef rGt(a, b): return int(a) > int(b)\\n\\n\\ndef rGe(a, b): return int(a) >= int(b)\\n\\n\\ndef rAnd(a, b): return rTruth(a) and rTruth(b)\\n\\n\\ndef rOr(a, b): return rTruth(a) or rTruth(b)\\n\\n\\ndef rEq(a, b): return int(a) == int(b)\\n\\n\\ndef rNe(a, b): return int(a) != int(b)\\n\\n\\ndef rGet(a, k): return a[k if isinstance(k, str) else int(k)]\\n\\n\\ndef rSet(a, k, v): a[k if isinstance(k, str) else int(k)] = v\\n\\n\\ndef rStr(x): return str(x)\\n\\n\\ndef rChaine(x): return str(x)\\n\\n\\ndef rPrint(x): print(x)\\n\\n\\ndef vAfficher(x): rPrint(x)\\n\\n\\ndef v_afficher(x): rPrint(x)\\n\\n\\ndef rTable(): return {}\\n\\n\\ndef rCleExiste(t, k): return k in t\\n\\n\\ndef v_table(): return rTable()\\n\\n\\ndef v_cle_existe(t, k): return rCleExiste(t, k)\\n\\n\\n# Fonctions definies en Rose\\n";
  return NULL;
}

void* tx_pre_c(void) {
  return (void*)"";
  return NULL;
}

void* tx_preamble(void* c) {
  return (void*)"";
  return NULL;
}

void* tx_indent(void* c, void* n) {
  return (void*)"";
  return NULL;
}

void* tx_instr(void* l, void* c, void* indent, void* noms) {
  void* nl = NULL;
  void* brut = NULL;
  void* numslot = NULL;
  void* pref = NULL;
  void* droite = NULL;
  void* cond = NULL;
  void* cro = NULL;
  void* s = NULL;
  void* tk = NULL;
  void* expr = NULL;
  void* eq = NULL;
  void* gauche = NULL;
  void* ind = NULL;
  void* lab = NULL;
  void* cible = NULL;
  void* reste = NULL;
  void* p = NULL;
  void* idx = NULL;
  void* fin = NULL;
  void* nom = NULL;
  void* ex = NULL;
  void* i = NULL;
  s = (void*)tx_trim(l);
  ind = (void*)tx_indent(c, indent);
  fin = (void*)";";
  nl = (void*)"\\n";
  if ((long)((c == "py"))) {
    fin = (void*)"";
  }
  if ((long)((tx_commence(s, "saut_si_faux") || tx_commence(s, "saut_si_faux_abstrait")))) {
    tk = (void*)tx_tokens(s);
    lab = (void*)"0";
    if ((long)((((Liste*)tk)->len > 2))) {
      lab = (void*)((Liste*)tk)->data[(long)2];
    }
    expr = (void*)"";
    i = (void*)0;
    while ((long)(((i < ((Liste*)s)->len) && (0 != "(")))) {
      i = (void*)((long)(i) + (long)(1));
    }
    cond = (void*)tx_rend_expr(NULL, c);
    if ((long)((c == "py"))) {
      return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(ind) + (long)("if not rTruth("))) + (long)(cond))) + (long)("):"))) + (long)("\\n"))) + (long)(ind))) + (long)("  pc = "))) + (long)(lab))) + (long)("\\n"))) + (long)(ind))) + (long)("  continue\\n"));
    }
    return (void*)((long)(((long)(((long)(((long)(((long)(((long)(ind) + (long)("if (!rTruth("))) + (long)(cond))) + (long)(")) { pc = "))) + (long)(lab))) + (long)("; continue; }"))) + (long)(nl));
  }
  if ((long)(tx_commence(s, "saut "))) {
    tk = (void*)tx_tokens(s);
    lab = (void*)"0";
    if ((long)((((Liste*)tk)->len > 2))) {
      lab = (void*)((Liste*)tk)->data[(long)2];
    }
    if ((long)((c == "py"))) {
      return (void*)((long)(((long)(((long)(((long)(((long)(ind) + (long)("pc = "))) + (long)(lab))) + (long)("\\n"))) + (long)(ind))) + (long)("continue\\n"));
    }
    return (void*)((long)(((long)(((long)(((long)(ind) + (long)("pc = "))) + (long)(lab))) + (long)("; continue;"))) + (long)(nl));
  }
  if ((long)((tx_commence(s, "retour_abstrait") || tx_commence(s, "retour")))) {
    tk = (void*)tx_tokens(s);
    p = (void*)1;
    reste = (void*)"";
    i = (void*)tx_mot_suiv(s, 6);
    if ((long)(tx_commence(s, "retour_abstrait"))) {
      p = (void*)1;
      i = (void*)tx_mot_suiv(s, ((Liste*)"retour_abstrait")->len);
    } else {
      i = (void*)tx_mot_suiv(s, ((Liste*)"retour")->len);
    }
    expr = (void*)tx_rend_expr(NULL, c);
    if ((long)((((Liste*)expr)->len == 0))) {
      expr = (void*)"0n";
    }
    if ((long)((c == "py"))) {
      return (void*)((long)(((long)(((long)(ind) + (long)("return "))) + (long)(expr))) + (long)("\\n"));
    }
    if ((long)((c == "c"))) {
      return (void*)((long)(((long)(((long)(((long)(ind) + (long)("return "))) + (long)(expr))) + (long)(";"))) + (long)(nl));
    }
    return (void*)((long)(((long)(((long)(((long)(ind) + (long)("return "))) + (long)(expr))) + (long)(";"))) + (long)(nl));
  }
  if ((long)(tx_commence(s, "affect_index"))) {
    eq = (void*)0;
    i = (void*)0;
    while ((long)((i < ((Liste*)s)->len))) {
      if ((long)((0 == " = "))) {
        eq = (void*)i;
      }
      i = (void*)((long)(i) + (long)(1));
    }
    gauche = (void*)tx_trim(NULL);
    droite = (void*)tx_rend_expr(NULL, c);
    cro = (void*)0;
    while ((long)(((cro < ((Liste*)gauche)->len) && (0 != "[")))) {
      cro = (void*)((long)(cro) + (long)(1));
    }
    brut = (void*)tx_trim(NULL);
    numslot = (void*)tx_slot_nom(brut, noms);
    nom = (void*)tx_nom(brut);
    if ((long)((((Liste*)numslot)->len > 0))) {
      nom = (void*)((long)("s") + (long)(numslot));
    }
    idx = (void*)tx_rend_expr(NULL, c);
    if ((long)((c == "py"))) {
      return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(ind) + (long)("rSet("))) + (long)(nom))) + (long)(", "))) + (long)(idx))) + (long)(", "))) + (long)(droite))) + (long)(")\\n"));
    }
    return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(ind) + (long)("rSet("))) + (long)(nom))) + (long)(", "))) + (long)(idx))) + (long)(", "))) + (long)(droite))) + (long)(");"))) + (long)(nl));
  }
  if ((long)((tx_commence(s, "affect ") || tx_commence(s, "affect_ast ")))) {
    eq = (void*)0;
    i = (void*)0;
    while ((long)((i < ((Liste*)s)->len))) {
      if ((long)((0 == " = "))) {
        eq = (void*)i;
      }
      i = (void*)((long)(i) + (long)(1));
    }
    pref = (void*)((Liste*)"affect")->len;
    if ((long)(tx_commence(s, "affect_ast "))) {
      pref = (void*)((Liste*)"affect_ast")->len;
    }
    gauche = (void*)tx_trim(NULL);
    tk = (void*)tx_tokens(gauche);
    cible = (void*)"s0";
    if ((long)(((((Liste*)tk)->len > 1) && (((Liste*)tk)->data[(long)1] == "slot")))) {
      cible = (void*)((long)("s") + (long)(((Liste*)tk)->data[(long)2]));
    } else {
      if ((long)((((Liste*)tk)->len > 0))) {
        cible = (void*)tx_nom(((Liste*)tk)->data[(long)1]);
      }
    }
    droite = (void*)tx_rend_expr(NULL, c);
    if ((long)((c == "py"))) {
      return (void*)((long)(((long)(((long)(((long)(ind) + (long)(cible))) + (long)(" = "))) + (long)(droite))) + (long)("\\n"));
    }
    return (void*)((long)(((long)(((long)(((long)(((long)(ind) + (long)(cible))) + (long)(" = "))) + (long)(droite))) + (long)(";"))) + (long)(nl));
  }
  if ((long)((tx_commence(s, "afficher_abstrait") || tx_commence(s, "afficher")))) {
    pref = (void*)((Liste*)"afficher")->len;
    if ((long)(tx_commence(s, "afficher_abstrait"))) {
      pref = (void*)((Liste*)"afficher_abstrait")->len;
    }
    i = (void*)tx_mot_suiv(s, pref);
    ex = (void*)tx_rend_expr(NULL, c);
    if ((long)((c == "py"))) {
      return (void*)((long)(((long)(((long)(ind) + (long)("rPrint("))) + (long)(ex))) + (long)(")\\n"));
    }
    return (void*)((long)(((long)(((long)(((long)(ind) + (long)("rPrint("))) + (long)(ex))) + (long)(");"))) + (long)(nl));
  }
  ex = (void*)tx_rend_expr(NULL, c);
  if ((long)((c == "py"))) {
    return (void*)((long)(((long)(ind) + (long)(ex))) + (long)("\\n"));
  }
  return (void*)((long)(((long)(((long)(ind) + (long)(ex))) + (long)(";"))) + (long)(nl));
  return NULL;
}

void* tx_table_noms(void* l) {
Liste* tmp253 = liste_new(1);
tmp253->data[0] = (long)"";
  return (void*)tmp253;
  return NULL;
}

void* tx_slot_nom(void* nom, void* tab) {
  return (void*)"";
  return NULL;
}

void* tx_remplace_noms(void* s, void* tab) {
  return (void*)"";
  return NULL;
}

void* tx_init_params(void* params, void* noms, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_fonction(void* nom, void* params, void* slots, void* ops, void* c, void* noms) {
  return (void*)"";
  return NULL;
}

void* tx_emettre(void* rir, void* c) {
  return (void*)"";
  return NULL;
}

void* c0_present(void* n, void* nom) {
  return (void*)0;
  return NULL;
}

void* c0_valeur(void* n, void* nom) {
  return (void*)"";
  return NULL;
}

void* c0_jeton(void* s) {
  return (void*)"";
  return NULL;
}

void* c0_reg_add(void* cle, void* nom, void* donnees) {
  return (void*)"";
  return NULL;
}

void* c0_reg_lignes(void* hklm, void* exe, void* en, void* remove) {
  return (void*)"";
  return NULL;
}

void* c0_assoc_dry(void* hklm, void* exe, void* en, void* remove) {
  void* n = NULL;
  void* lignes = NULL;
  void* portee = NULL;
  void* cur = NULL;
  void* nb = NULL;
  void* t = NULL;
  void* i = NULL;
  portee = (void*)"HKCU";
  if ((long)((hklm == 1))) {
    portee = (void*)"HKLM";
  }
  t = (void*)((long)(((long)("rose assoc — dry-run (aucune écriture), moteur : ") + (long)(exe))) + (long)(0));
  lignes = (void*)c0_reg_lignes(hklm, exe, en, remove);
  nb = (void*)0;
  cur = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)lignes)->len;
  while ((long)((i < n))) {
    if ((long)((0 == 10))) {
      t = (void*)((long)(((long)(((long)(t) + (long)("[dry-run] "))) + (long)(cur))) + (long)(0));
      nb = (void*)((long)(nb) + (long)(1));
      cur = (void*)"";
    } else {
      cur = (void*)((long)(cur) + (long)(((Liste*)lignes)->data[(long)i]));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)("rose assoc — "))) + (long)(0))) + (long)(" commande(s), portée "))) + (long)(portee))) + (long)(" — rien n'a été modifié."))) + (long)(0));
  return (void*)t;
  return NULL;
}

void* c0_assoc_aide(void) {
  return (void*)"";
  return NULL;
}

void* c0_update_aide(void* cmd) {
  return (void*)"";
  return NULL;
}

void* c0_update_dry(void* cmd) {
  return (void*)"";
  return NULL;
}

void* c0_octets_bruts(void* l) {
  void* i = NULL;
  void* s = NULL;
  s = (void*)"";
  i = (void*)0;
  while ((long)((i < ((Liste*)l)->len))) {
    s = (void*)((long)(s) + (long)(octet_brut(((Liste*)l)->data[(long)i])));
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)s;
  return NULL;
}

void* c0_reg_file(void* hklm, void* exe, void* en, void* remove) {
  return (void*)"";
  return NULL;
}

void* c0_refus(void* cmd) {
  void* t = NULL;
  t = (void*)((long)(((long)(((long)("rose ") + (long)(cmd))) + (long)(" : refus C0 (rc=3) — opération impossible dans le moteur Rose/C0."))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("Raisons : aucun client HTTP (ni socket ni lancement de curl), execve est un stub,"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("aucune primitive SHA-256, aucun accès au registre Windows ni au PATH utilisateur."))) + (long)(0));
  t = (void*)((long)(((long)(((long)(((long)(t) + (long)("Utilisez « rose "))) + (long)(cmd))) + (long)(" --dry-run » pour le protocole, ou le binaire Rose installé"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("(Windows/Linux) pour appliquer réellement l'opération."))) + (long)(0));
  return (void*)t;
  return NULL;
}

void* rvm_parts(void* s) {
Liste* tmp254 = liste_new(1);
tmp254->data[0] = (long)"";
  return (void*)tmp254;
  return NULL;
}

void* rvm_vstr_i(void* v) {
  void* s = NULL;
  s = (void*)val_str(v);
  return (void*)NULL;
  return NULL;
}

void* rvm_octet_c(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_p10(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_ip(void* s) {
  return (void*)0;
  return NULL;
}

void* rvm_iv(void* s) {
  return (void*)"";
  return NULL;
}

void* rvm_ival(void* s) {
  void* v = NULL;
  v = (void*)rvm_iv(s);
  return (void*)NULL;
  return NULL;
}

void* rvm_i2(void* s) {
  return (void*)0;
  return NULL;
}

void* rvm_v2(void* s) {
  return (void*)"";
  return NULL;
}

void* rvm_pack(void* s) {
  return (void*)"";
  return NULL;
}

void* rvm_take(void* s, void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_octet(void* p) {
  return (void*)0;
  return NULL;
}

void* rvm_u8(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_u32(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_str(void* p) {
  void* n = NULL;
  void* i = NULL;
  void* q = NULL;
  void* bytes = NULL;
  void* txt = NULL;
  void* r = NULL;
  r = (void*)rvm_u32(p);
  q = (void*)rvm_ip(r);
  n = (void*)rvm_ival(r);
Liste* tmp255 = liste_new(1);
tmp255->data[0] = (long)0;
  bytes = (void*)tmp255;
  i = (void*)0;
  while ((long)((i < n))) {
liste_joindre((Liste*)bytes, (long)rvm_octet(((long)(q) + (long)(i))));
    bytes;
    i = (void*)((long)(i) + (long)(1));
  }
  txt = (void*)u_texte(u_points(bytes));
  return (void*)((long)(rvm_p10(((long)(q) + (long)(n)))) + (long)(txt));
  return NULL;
}

void* rvm_bool(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_skip_expr(void* p) {
  void* n = NULL;
  void* i = NULL;
  void* q = NULL;
  void* tag = NULL;
  void* r = NULL;
  tag = (void*)rvm_octet(p);
  q = (void*)((long)(p) + (long)(1));
  r = (void*)"";
  n = (void*)0;
  i = (void*)0;
  if ((long)((tag == 1))) {
    r = (void*)rvm_str(q);
    q = (void*)rvm_ip(r);
    q = (void*)((long)(((long)(((long)(q) + (long)(3))) + (long)(1))) + (long)(4));
  } else {
    if ((long)((tag == 2))) {
      q = (void*)((long)(((long)(q) + (long)(16))) + (long)(4));
    } else {
      if ((long)((tag == 3))) {
        r = (void*)rvm_str(q);
        q = (void*)((long)(rvm_ip(r)) + (long)(4));
      } else {
        if ((long)((tag == 4))) {
          q = (void*)((long)(((long)(q) + (long)(1))) + (long)(4));
        } else {
          if ((long)((tag == 5))) {
            r = (void*)rvm_str(q);
            q = (void*)((long)(rvm_ip(r)) + (long)(4));
          } else {
            if ((long)((tag == 6))) {
              r = (void*)rvm_str(q);
              q = (void*)rvm_ip(r);
              r = (void*)rvm_str(q);
              q = (void*)rvm_ip(r);
              r = (void*)rvm_u32(q);
              n = (void*)rvm_ival(r);
              q = (void*)rvm_ip(r);
              i = (void*)0;
              while ((long)((i < n))) {
                q = (void*)rvm_skip_expr(q);
                i = (void*)((long)(i) + (long)(1));
              }
              q = (void*)((long)(q) + (long)(4));
            } else {
              if ((long)((tag == 7))) {
                r = (void*)rvm_str(q);
                q = (void*)rvm_ip(r);
                q = (void*)rvm_skip_expr(q);
                q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
              } else {
                if ((long)((tag == 8))) {
                  r = (void*)rvm_str(q);
                  q = (void*)rvm_ip(r);
                  q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
                } else {
                  if ((long)((((((tag == 9) || (tag == 11)) || (tag == 12)) || (tag == 13)) || (tag == 14)))) {
                    q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
                  } else {
                    if ((long)((tag == 10))) {
                      q = (void*)((long)(((long)(rvm_skip_expr(q)) + (long)(1))) + (long)(4));
                    } else {
                      if ((long)((tag == 15))) {
                        q = (void*)rvm_skip_expr(q);
                        q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
                      } else {
                        if ((long)((tag == 16))) {
                          r = (void*)rvm_u32(q);
                          n = (void*)rvm_ival(r);
                          q = (void*)rvm_ip(r);
                          i = (void*)0;
                          while ((long)((i < n))) {
                            q = (void*)rvm_skip_expr(q);
                            i = (void*)((long)(i) + (long)(1));
                          }
                          q = (void*)((long)(q) + (long)(4));
                        } else {
                          if ((long)((tag == 17))) {
                            q = (void*)((long)(((long)(q) + (long)(1))) + (long)(4));
                          } else {
                            if ((long)((tag == 18))) {
                              r = (void*)rvm_u32(q);
                              n = (void*)rvm_ival(r);
                              q = (void*)rvm_ip(r);
                              i = (void*)0;
                              while ((long)((i < n))) {
                                r = (void*)rvm_str(q);
                                q = (void*)rvm_ip(r);
                                q = (void*)rvm_skip_expr(q);
                                i = (void*)((long)(i) + (long)(1));
                              }
                              q = (void*)((long)(q) + (long)(4));
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return (void*)q;
  return NULL;
}

void* rvm_skip_instrs(void* p, void* n) {
  return (void*)0;
  return NULL;
}

void* rvm_skip_instr(void* p) {
  void* n = NULL;
  void* b = NULL;
  void* i = NULL;
  void* q = NULL;
  void* tag = NULL;
  void* r = NULL;
  tag = (void*)rvm_octet(p);
  q = (void*)((long)(p) + (long)(1));
  r = (void*)"";
  n = (void*)0;
  b = (void*)0;
  if ((long)((tag == 1))) {
    r = (void*)rvm_u32(q);
    n = (void*)rvm_ival(r);
    q = (void*)rvm_ip(r);
    i = (void*)0;
    while ((long)((i < n))) {
      q = (void*)rvm_skip_expr(q);
      i = (void*)((long)(i) + (long)(1));
    }
    q = (void*)((long)(q) + (long)(4));
  } else {
    if ((long)((tag == 2))) {
      r = (void*)rvm_str(q);
      q = (void*)((long)(((long)(rvm_ip(r)) + (long)(1))) + (long)(4));
    } else {
      if ((long)((tag == 3))) {
        r = (void*)rvm_str(q);
        q = (void*)rvm_ip(r);
        q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
      } else {
        if ((long)((tag == 4))) {
          r = (void*)rvm_str(q);
          q = (void*)rvm_ip(r);
          q = (void*)rvm_skip_expr(q);
          q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
        } else {
          if ((long)((tag == 5))) {
            q = (void*)rvm_skip_expr(q);
            r = (void*)rvm_u32(q);
            n = (void*)rvm_ival(r);
            q = (void*)rvm_ip(r);
            q = (void*)rvm_skip_instrs(q, n);
            r = (void*)rvm_bool(q);
            b = (void*)rvm_ival(r);
            q = (void*)rvm_ip(r);
            if ((long)((b == 1))) {
              r = (void*)rvm_u32(q);
              n = (void*)rvm_ival(r);
              q = (void*)rvm_ip(r);
              q = (void*)rvm_skip_instrs(q, n);
            }
            q = (void*)((long)(q) + (long)(4));
          } else {
            if ((long)((tag == 6))) {
              q = (void*)rvm_skip_expr(q);
              r = (void*)rvm_u32(q);
              n = (void*)rvm_ival(r);
              q = (void*)rvm_ip(r);
              q = (void*)((long)(rvm_skip_instrs(q, n)) + (long)(4));
            } else {
              if ((long)((tag == 7))) {
                r = (void*)rvm_str(q);
                q = (void*)rvm_ip(r);
                q = (void*)rvm_skip_expr(q);
                q = (void*)rvm_skip_expr(q);
                r = (void*)rvm_u32(q);
                n = (void*)rvm_ival(r);
                q = (void*)rvm_ip(r);
                q = (void*)((long)(rvm_skip_instrs(q, n)) + (long)(4));
              } else {
                if ((long)((tag == 8))) {
                  r = (void*)rvm_bool(q);
                  b = (void*)rvm_ival(r);
                  q = (void*)rvm_ip(r);
                  if ((long)((b == 1))) {
                    q = (void*)rvm_skip_expr(q);
                  }
                  q = (void*)((long)(q) + (long)(4));
                } else {
                  if ((long)((tag == 9))) {
                    q = (void*)rvm_skip_expr(q);
                  } else {
                    if ((long)((tag == 10))) {
                      r = (void*)rvm_u32(q);
                      n = (void*)rvm_ival(r);
                      q = (void*)rvm_ip(r);
                      q = (void*)rvm_skip_instrs(q, n);
                    } else {
                      if ((long)((tag == 11))) {
                        r = (void*)rvm_u32(q);
                        n = (void*)rvm_ival(r);
                        q = (void*)rvm_ip(r);
                        q = (void*)((long)(rvm_skip_instrs(q, n)) + (long)(4));
                      } else {
                        if ((long)((tag == 12))) {
                          r = (void*)rvm_u32(q);
                          n = (void*)rvm_ival(r);
                          q = (void*)rvm_ip(r);
                          q = (void*)rvm_skip_instrs(q, n);
                          r = (void*)rvm_bool(q);
                          b = (void*)rvm_ival(r);
                          q = (void*)rvm_ip(r);
                          if ((long)((b == 1))) {
                            r = (void*)rvm_str(q);
                            q = (void*)rvm_ip(r);
                            r = (void*)rvm_u32(q);
                            n = (void*)rvm_ival(r);
                            q = (void*)rvm_ip(r);
                            q = (void*)rvm_skip_instrs(q, n);
                          }
                          r = (void*)rvm_bool(q);
                          b = (void*)rvm_ival(r);
                          q = (void*)rvm_ip(r);
                          if ((long)((b == 1))) {
                            r = (void*)rvm_u32(q);
                            n = (void*)rvm_ival(r);
                            q = (void*)rvm_ip(r);
                            q = (void*)rvm_skip_instrs(q, n);
                          }
                          q = (void*)((long)(q) + (long)(4));
                        } else {
                          if ((long)((tag == 13))) {
                            q = (void*)((long)(rvm_skip_expr(q)) + (long)(4));
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return (void*)q;
  return NULL;
}

void* rvm_lier(void* nom, void* val) {
  return NULL;
}

void* rvm_lookup(void* nom, void* base) {
  return (void*)"";
  return NULL;
}

void* rvm_find_fn(void* nom) {
  return (void*)0;
  return NULL;
}

void* rvm_eval(void* p, void* base, void* prof) {
  return (void*)"";
  return NULL;
}

void* rvm_binaire(void* op, void* x, void* y) {
  void* v = NULL;
  v = (void*)vi("0");
  if ((long)(((((op == "+") || (op == "⋅")) || (op == "·")) || (op == "×")))) {
    v = (void*)val_add(x, y);
  }
  if ((long)(((op == "-") || (op == "−")))) {
    v = (void*)val_sub(x, y);
  }
  if ((long)(((op == "*") || (op == "∗")))) {
    v = (void*)val_mul(x, y);
  }
  if ((long)(((op == "/") || (op == "÷")))) {
    v = (void*)val_div(x, y);
  }
  if ((long)(((op == "div") || (op == "//")))) {
    v = (void*)val_div_ent(x, y);
  }
  if ((long)(((op == "%") || (op == "mod")))) {
    v = (void*)val_mod(x, y);
  }
  if ((long)(((op == "^") || (op == "puissance")))) {
    v = (void*)val_pow(x, y);
  }
  if ((long)((op == "<"))) {
    v = (void*)vb((val_cmp(x, y) < 0));
  }
  if ((long)(((op == "<=") || (op == "≤")))) {
    v = (void*)vb((val_cmp(x, y) <= 0));
  }
  if ((long)((op == ">"))) {
    v = (void*)vb((val_cmp(x, y) > 0));
  }
  if ((long)(((op == ">=") || (op == "≥")))) {
    v = (void*)vb((val_cmp(x, y) >= 0));
  }
  if ((long)(((op == "==") || (op == "=")))) {
    v = (void*)vb(val_eq(x, y));
  }
  if ((long)(((op == "!=") || (op == "≠")))) {
    v = (void*)vb((!(val_eq(x, y))));
  }
  if ((long)(((op == "et") || (op == "&&")))) {
    v = (void*)vb((val_truth(x) && val_truth(y)));
  }
  if ((long)(((op == "ou") || (op == "||")))) {
    v = (void*)vb((val_truth(x) || val_truth(y)));
  }
  return (void*)v;
  return NULL;
}

void* rvm_sousfact(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_est_premier_str(void* n) {
  return (void*)0;
  return NULL;
}

void* rvm_primorielle(void* n) {
  void* i = NULL;
  void* r = NULL;
  r = (void*)"1";
  i = (void*)2;
  while ((long)((i <= n))) {
    if ((long)(rvm_est_premier_str(NULL))) {
      r = (void*)bmul(r, NULL);
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rvm_terminal(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_superfact(void* n) {
  void* f = NULL;
  void* i = NULL;
  void* r = NULL;
  r = (void*)"1";
  f = (void*)"1";
  i = (void*)1;
  while ((long)((i <= n))) {
    f = (void*)bmul(f, NULL);
    r = (void*)bmul(r, f);
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rvm_exec(void* p, void* fin, void* base, void* prof) {
  return (void*)"";
  return NULL;
}

void* rvm_call_fn(void* fi, void* args, void* prof) {
  return (void*)"";
  return NULL;
}

void* rvm_instr(void* p, void* base, void* prof) {
  return (void*)"";
  return NULL;
}

void* rvm_charger(void* chemin) {
  return (void*)"";
  return NULL;
}

void* rvm_run(void* chemin) {
  return (void*)0;
  return NULL;
}

void* cn_code_op(void* nom) {
  return (void*)0;
  return NULL;
}

void* bu_noms_ops(void) {
Liste* tmp256 = liste_new(1);
tmp256->data[0] = (long)"";
  return (void*)tmp256;
  return NULL;
}

void* bu_nom_op(void* code) {
  void* n = NULL;
  n = (void*)bu_noms_ops();
  if ((long)(((0 < 0) || (((long)(0) + (long)(1)) >= ((Liste*)n)->len)))) {
    return (void*)"?";
  }
  return (void*)((Liste*)n)->data[(long)((long)(0) + (long)(1))];
  return NULL;
}

void* bu_ajouter(void* seq, void* op) {
  if ((long)((0 < 1))) {
    return (void*)((long)(0) - (long)(1));
  }
liste_joindre((Liste*)seq, (long)op);
  seq;
  return (void*)((long)(((Liste*)seq)->len) - (long)(1));
  return NULL;
}

void* bu_cible(void* nom) {
Liste* tmp257 = liste_new(1);
tmp257->data[0] = (long)"";
  return (void*)tmp257;
  return NULL;
}

void* bu_sequence(void) {
Liste* tmp258 = liste_new(1);
tmp258->data[0] = (long)0;
  return (void*)tmp258;
  return NULL;
}

void* bu_operation(void* nom, void* args) {
  return (void*)0;
  return NULL;
}

void* cn_le(void* v, void* nb, void* r) {
  return (void*)0;
  return NULL;
}

void* bu_traduire(void* seq, void* cible) {
Liste* tmp259 = liste_new(1);
tmp259->data[0] = (long)0;
  return (void*)tmp259;
  return NULL;
}

void* bu_octets(void* octets) {
  void* k = NULL;
  void* s = NULL;
  s = (void*)"";
  k = (void*)1;
  while ((long)((k < ((Liste*)octets)->len))) {
    s = (void*)((long)(s) + (long)(octet_brut(((Liste*)octets)->data[(long)k])));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)s;
  return NULL;
}

void* bu_emettre(void* seq, void* cible, void* chemin) {
  return (void*)0;
  return NULL;
}

void* ln_config(void* adresse_charge, void* alignement, void* entre) {
Liste* tmp260 = liste_new(1);
tmp260->data[0] = (long)0;
  return (void*)tmp260;
  return NULL;
}

void* ln_ajouter_section(void* nom, void* octets) {
  return (void*)0;
  return NULL;
}

void* ln_ecrire(void* config, void* chemin) {
  return (void*)0;
  return NULL;
}

void* emettre_elf_print(void* sortie, void* texte, void* code_sortie, void* expr_texte, void* cible) {
  return (void*)0;
  return NULL;
}

void* an_si(void* l) {
  void* i = NULL;
  i = (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  while ((long)(((i >= 0) && (((Liste*)l)->data[(long)i] != ((long)(0) - (long)(777777777)))))) {
    i = (void*)((long)(i) - (long)(1));
  }
  return (void*)i;
  return NULL;
}

void* an_gi(void* l, void* k) {
  return (void*)0;
  return NULL;
}

void* an_ni(void* l) {
  return (void*)((long)(((long)(((Liste*)NULL)->len) - (long)(1))) - (long)(an_si(NULL)));
  return NULL;
}

void* an_ai(void* l, void* v) {
  return (void*)0;
  return NULL;
}

void* an_dernier(void* l) {
  return (void*)0;
  return NULL;
}

void* an_ss(void* l) {
  return (void*)0;
  return NULL;
}

void* an_gc(void* l, void* k) {
  return (void*)"";
  return NULL;
}

void* an_nc(void* l) {
  return (void*)0;
  return NULL;
}

void* an_ac(void* l, void* v) {
  return (void*)0;
  return NULL;
}

void* an_dit(void* msg) {
  return (void*)0;
  return NULL;
}

void* an_diagnostics(void) {
  void* an_diag = NULL;
  void* k = NULL;
  void* r = NULL;
  r = (void*)"";
  k = (void*)1;
  while ((long)((k < ((Liste*)an_diag)->len))) {
    r = (void*)((long)(((long)(r) + (long)(((Liste*)an_diag)->data[(long)k]))) + (long)(" | "));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* an_base(void) {
  void* an_adresse = NULL;
  return (void*)an_dernier(an_adresse);
  return NULL;
}

void* an_fixe_base(void* adresse) {
  void* an_adresse = NULL;
liste_joindre((Liste*)an_adresse, (long)adresse);
  an_adresse;
  return (void*)adresse;
  return NULL;
}

void* an_init(void) {
  return (void*)0;
  return NULL;
}

void* an_trim(void* s) {
  void* j = NULL;
  void* n = NULL;
  void* i = NULL;
  i = (void*)0;
  n = (void*)((Liste*)NULL)->len;
  while ((long)(((i < n) && ((0 == " ") || (0 == "\\t"))))) {
    i = (void*)((long)(i) + (long)(1));
  }
  j = (void*)n;
  while ((long)(((j > i) && (((0 == " ") || (0 == "\\t")) || (0 == "\\r"))))) {
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* an_digits(void* s) {
  return (void*)0;
  return NULL;
}

void* an_int(void* t) {
  return (void*)0;
  return NULL;
}

void* an_tk(void* p) {
  void* an_tok = NULL;
  return (void*)an_gc(an_tok, p);
  return NULL;
}

void* an_tokenize(void* s) {
  return (void*)0;
  return NULL;
}

void* an_ligne(void* l) {
  return (void*)0;
  return NULL;
}

void* an_split(void* rir) {
  void* n = NULL;
  void* cur = NULL;
  void* nb = NULL;
  void* c = NULL;
  void* i = NULL;
  cur = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)NULL)->len;
  nb = (void*)0;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((c == "\\n"))) {
      an_ligne(cur);
      cur = (void*)"";
      nb = (void*)((long)(nb) + (long)(1));
    } else {
      cur = (void*)((long)(cur) + (long)(c));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((((Liste*)cur)->len > 0))) {
    an_ligne(cur);
    nb = (void*)((long)(nb) + (long)(1));
  }
  return (void*)nb;
  return NULL;
}

void* an_fin_fn(void* fi, void* nops_avant, void* nsl, void* pn, void* soff) {
  return (void*)0;
  return NULL;
}

void* an_parse(void* rir) {
  void* nl = NULL;
  void* nops_avant = NULL;
  void* an_oplen = NULL;
  void* soff = NULL;
  void* an_lop = NULL;
  void* j = NULL;
  void* t = NULL;
  void* an_opfn = NULL;
  void* len = NULL;
  void* isop = NULL;
  void* an_opstart = NULL;
  void* an_fn_nom = NULL;
  void* an_lstart = NULL;
  void* an_slot_nom = NULL;
  void* nsl = NULL;
  void* q = NULL;
  void* an_glob_nom = NULL;
  void* pn = NULL;
  void* curfn = NULL;
  void* an_llen = NULL;
  void* h = NULL;
  void* st = NULL;
  void* ix = NULL;
  void* an_fnfirst = NULL;
  void* i = NULL;
  an_split(NULL);
  nl = (void*)an_ni(an_lstart);
  i = (void*)1;
  curfn = (void*)0;
  pn = (void*)0;
  nsl = (void*)0;
  soff = (void*)0;
  nops_avant = (void*)0;
  while ((long)((i <= nl))) {
    st = (void*)an_gi(an_lstart, i);
    len = (void*)an_gi(an_llen, i);
    isop = (void*)an_gi(an_lop, i);
    if ((long)((isop == 1))) {
      an_ai(an_opstart, st);
      an_ai(an_oplen, len);
      an_ai(an_opfn, curfn);
    } else {
      if ((long)((len > 0))) {
        h = (void*)an_tk(st);
        if ((long)((h == "fonction"))) {
          if ((long)((curfn > 0))) {
            an_fin_fn(curfn, nops_avant, nsl, pn, soff);
          }
          curfn = (void*)((long)(curfn) + (long)(1));
          an_ac(an_fn_nom, an_tk(((long)(st) + (long)(1))));
          an_ai(an_fnfirst, an_ni(an_opstart));
          pn = (void*)0;
          nsl = (void*)0;
          soff = (void*)an_nc(an_slot_nom);
          nops_avant = (void*)an_ni(an_opstart);
        }
        if ((long)((h == "param"))) {
          pn = (void*)((long)(pn) + (long)(1));
        }
        if ((long)((h == "n_slots"))) {
          nsl = (void*)NULL;
        }
        if ((long)((h == "noms"))) {
          q = (void*)((long)(st) + (long)(1));
          while ((long)(((long)(((long)((q <= st)) + (long)(len))) - (long)(1)))) {
            t = (void*)an_tk(q);
            if ((long)(((((Liste*)t)->len > 0) && (0 == "[")))) {
              j = (void*)1;
              while ((long)(((j < ((Liste*)t)->len) && (0 != "]")))) {
                j = (void*)((long)(j) + (long)(1));
              }
              an_ac(an_slot_nom, NULL);
            }
            q = (void*)((long)(q) + (long)(1));
          }
        }
        if ((long)((h == "globaux"))) {
          q = (void*)((long)(st) + (long)(1));
          while ((long)(((long)(((long)((q <= st)) + (long)(len))) - (long)(1)))) {
            ix = (void*)NULL;
            an_ac(an_glob_nom, an_gc(an_slot_nom, ((long)(soff) + (long)(ix))));
            q = (void*)((long)(q) + (long)(1));
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((curfn > 0))) {
    an_fin_fn(curfn, nops_avant, nsl, pn, soff);
  }
  return (void*)curfn;
  return NULL;
}

void* an_nfn(void) {
  return (void*)0;
  return NULL;
}

void* an_find_fn(void* nom) {
  void* n = NULL;
  void* an_fn_nom = NULL;
  void* i = NULL;
  n = (void*)an_nfn();
  i = (void*)1;
  while ((long)((i <= n))) {
    if ((long)((an_gc(an_fn_nom, i) == nom))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* an_find_slot(void* fi, void* nom) {
  void* an_fnsoff = NULL;
  void* soff = NULL;
  void* nsl = NULL;
  void* an_slot_nom = NULL;
  void* an_fnnslots = NULL;
  void* i = NULL;
  soff = (void*)an_gi(an_fnsoff, fi);
  nsl = (void*)an_gi(an_fnnslots, fi);
  i = (void*)0;
  while ((long)((i < nsl))) {
    if ((long)((an_gc(an_slot_nom, ((long)(((long)(soff) + (long)(i))) + (long)(1))) == nom))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* an_nslots(void* fi) {
  void* an_fnnslots = NULL;
  return (void*)an_gi(an_fnnslots, fi);
  return NULL;
}

void* an_scratch(void* fi) {
  return (void*)0;
  return NULL;
}

void* an_emit(void* code, void* a, void* b, void* c) {
  void* an_desc = NULL;
  an_ai(an_desc, code);
  an_ai(an_desc, a);
  an_ai(an_desc, b);
  an_ai(an_desc, c);
  return (void*)NULL;
  return NULL;
}

void* an_dget(void* d, void* k) {
  return (void*)0;
  return NULL;
}

void* an_label_new(void) {
  return (void*)0;
  return NULL;
}

void* an_label_set(void* id) {
  void* d = NULL;
  void* an_labpairs = NULL;
  d = (void*)an_emit(0, 0, 0, 0);
  an_ai(an_labpairs, id);
  an_ai(an_labpairs, d);
  return (void*)d;
  return NULL;
}

void* an_label_find(void* id) {
  void* i = NULL;
  void* n = NULL;
  void* an_labpairs = NULL;
  n = (void*)an_ni(an_labpairs);
  i = (void*)1;
  while ((long)((((long)(i) + (long)(1)) <= n))) {
    if ((long)((an_gi(an_labpairs, i) == id))) {
      return (void*)an_gi(an_labpairs, ((long)(i) + (long)(1)));
    }
    i = (void*)((long)(i) + (long)(2));
  }
  return (void*)0;
  return NULL;
}

void* an_skip(void* p) {
  return (void*)0;
  return NULL;
}

void* an_load_slot(void* fi, void* ix) {
  return (void*)0;
  return NULL;
}

void* an_store_slot(void* fi, void* ix) {
  return (void*)0;
  return NULL;
}

void* an_expr(void* p, void* fi) {
  return (void*)0;
  return NULL;
}

void* an_zero_jz(void* target, void* kind, void* cf) {
  return (void*)0;
  return NULL;
}

void* an_sign_jz(void* target, void* kind, void* cf) {
  return (void*)0;
  return NULL;
}

void* an_diff(void* fi, void* swap) {
  void* scr = NULL;
  scr = (void*)an_scratch(NULL);
  if ((long)((swap == 0))) {
    an_emit(4, 3, 1, 0);
    an_emit(10, 0, 5, scr);
  } else {
    an_emit(4, 3, 0, 1);
    an_emit(10, 1, 5, scr);
    an_emit(9, 0, 5, scr);
  }
  return (void*)0;
  return NULL;
}

void* an_jmp_faux_bin(void* op, void* p, void* fi, void* kind, void* target) {
  void* lend = NULL;
  void* an_curfn = NULL;
  void* cf = NULL;
  void* q = NULL;
  void* q2 = NULL;
  void* swap = NULL;
  cf = (void*)an_dernier(an_curfn);
  q = (void*)an_expr(((long)(p) + (long)(3)), NULL);
  an_emit(10, 0, 5, ((long)(an_scratch(NULL)) + (long)(8)));
  q2 = (void*)an_expr(q, NULL);
  an_emit(2, 1, 0, 0);
  an_emit(9, 0, 5, ((long)(an_scratch(NULL)) + (long)(8)));
  swap = (void*)0;
  if ((long)(((0 == ">") || (0 == ">=")))) {
    swap = (void*)1;
  }
  an_diff(NULL, swap);
  if ((long)(((0 == "<") || (0 == ">")))) {
    an_sign_jz(NULL, NULL, cf);
  }
  if ((long)(((0 == "<=") || (0 == ">=")))) {
    lend = (void*)an_label_new();
    an_zero_jz(lend, 1, cf);
    an_sign_jz(NULL, NULL, cf);
    an_label_set(lend);
  }
  if ((long)((0 == "=="))) {
    lend = (void*)an_label_new();
    an_zero_jz(lend, 1, cf);
    an_emit(16, NULL, NULL, cf);
    an_label_set(lend);
  }
  if ((long)((0 == "!="))) {
    an_zero_jz(NULL, NULL, cf);
  }
  return (void*)an_skip(p);
  return NULL;
}

void* an_jmp_faux(void* p, void* fi, void* kind, void* target) {
  return (void*)0;
  return NULL;
}

void* an_prologue(void* fi) {
  return (void*)0;
  return NULL;
}

void* an_epilogue(void* fi) {
  an_emit(2, 4, 5, 0);
  an_emit(9, 5, 4, ((long)(0) - (long)(8)));
  an_emit(9, 3, 4, ((long)(0) - (long)(4)));
  an_emit(13, 0, 0, 0);
  return (void*)0;
  return NULL;
}

void* an_lower_op(void* fi, void* oi) {
  return (void*)0;
  return NULL;
}

void* an_lower_fn(void* fi) {
  return (void*)0;
  return NULL;
}

void* an_mop(void* code, void* a, void* b, void* c, void* tag) {
  return (void*)0;
  return NULL;
}

void* an_mget(void* m, void* k) {
  return (void*)0;
  return NULL;
}

void* an_expand(void) {
  return (void*)0;
  return NULL;
}

void* an_est_long(void* m) {
  return (void*)0;
  return NULL;
}

void* an_raz_calc(void) {
  return (void*)0;
  return NULL;
}

void* an_taille(void* m, void* cible) {
  return (void*)0;
  return NULL;
}

void* an_calcul_offsets(void* cible) {
  void* an_moff = NULL;
  void* off = NULL;
  void* m = NULL;
  void* nm = NULL;
  void* an_mops = NULL;
  nm = (void*)NULL;
  off = (void*)0;
  m = (void*)1;
  while ((long)((m <= nm))) {
    an_ai(an_moff, off);
    off = (void*)((long)(off) + (long)(an_taille(m, cible)));
    m = (void*)((long)(m) + (long)(1));
  }
  return (void*)off;
  return NULL;
}

void* an_marque_longs(void) {
  return (void*)0;
  return NULL;
}

void* an_resous_target(void* m) {
  return (void*)0;
  return NULL;
}

void* an_octet_cible(void* m) {
  void* an_dmap = NULL;
  void* d = NULL;
  void* an_moff = NULL;
  d = (void*)an_resous_target(NULL);
  if ((long)((d < 1))) {
    return (void*)0;
  }
  return (void*)an_gi(an_moff, an_gi(an_dmap, d));
  return NULL;
}

void* an_emit_final(void* cible) {
Liste* tmp261 = liste_new(1);
tmp261->data[0] = (long)0;
  return (void*)tmp261;
  return NULL;
}

void* an_abaisse_rir(void* rir, void* cible) {
Liste* tmp262 = liste_new(1);
tmp262->data[0] = (long)0;
  return (void*)tmp262;
  return NULL;
}

void* cn_entier_rir(void* rir) {
  return (void*)0;
  return NULL;
}

void* cn_soutenable(void* rir) {
  return (void*)0;
  return NULL;
}

void* cn_abaisser(void* rir) {
Liste* tmp263 = liste_new(1);
tmp263->data[0] = (long)0;
  return (void*)tmp263;
  return NULL;
}

void* mc_aot_soutenable(void* rir) {
  return (void*)0;
  return NULL;
}

void* mc_aot_auto_possible(void* rir) {
  return (void*)0;
  return NULL;
}

void* chemin_moteur(void* temoin) {
  return (void*)"";
  return NULL;
}

void* mc_argv0(void) {
  return (void*)"";
  return NULL;
}

void* mc_shq(void* s) {
  return (void*)"";
  return NULL;
}

int main(void) {
  printf("Pollen shard compilé (pas de $principal)\n");
  return 0;
}