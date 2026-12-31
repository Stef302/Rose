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
  void* n = NULL;
  void* j = NULL;
  n = (void*)((Liste*)p)->len;
  j = (void*)((long)(n) - (long)(1));
  while ((long)(((j >= 0) && (0 != 47)))) {
    j = (void*)((long)(j) - (long)(1));
  }
  if ((long)((j < 0))) {
    return (void*)"";
  }
  if ((long)((j == 0))) {
    return (void*)"/";
  }
  return (void*)NULL;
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
  void* i = NULL;
  void* nn = NULL;
  i = (void*)1;
  nn = (void*)((Liste*)noms)->len;
  while ((long)((i < nn))) {
    if ((long)((((Liste*)noms)->data[(long)i] == p))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* lsrc_ls_lire(void* chemin, void* noms, void* srcs) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_import_suivant(void* src, void* debut) {
  return (void*)"";
  return NULL;
}

void* lsrc_ls_champ(void* r, void* k) {
  void* n = NULL;
  void* p = NULL;
  void* debut = NULL;
  void* part = NULL;
  void* fin = NULL;
  n = (void*)((Liste*)r)->len;
  p = (void*)0;
  part = (void*)0;
  debut = (void*)0;
  while ((long)(((p < n) && (part < k)))) {
    if ((long)((0 == 124))) {
      part = (void*)((long)(part) + (long)(1));
      debut = (void*)((long)(p) + (long)(1));
    }
    p = (void*)((long)(p) + (long)(1));
  }
  fin = (void*)debut;
  while ((long)(((fin < n) && (0 != 124)))) {
    fin = (void*)((long)(fin) + (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_ls_charger(void* chemin, void* inclu, void* noms, void* srcs, void* visites, void* prof, void* err) {
  void* src = NULL;
  void* fin = NULL;
  void* cote = NULL;
  void* z = NULL;
  void* registre = NULL;
  void* nom = NULL;
  void* ii = NULL;
  void* r = NULL;
  void* pos = NULL;
  void* blanc = NULL;
  void* enfant = NULL;
  void* cn = NULL;
  void* cand = NULL;
  void* trouve = NULL;
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)"";
  }
  if ((long)((prof > 32))) {
liste_joindre((Liste*)err, (long)"Rose : erreur — importer : profondeur maximale dépassée");
    err;
    return (void*)"";
  }
  cn = (void*)lsrc_ls_norm(chemin);
  if ((long)((lsrc_ls_cherche(cn, visites) > 0))) {
    return (void*)"";
  }
liste_joindre((Liste*)visites, (long)cn);
  visites;
  if ((long)((((prof == 0) && (((Liste*)noms)->len > 1)) && (lsrc_ls_cherche(cn, noms) < 0)))) {
liste_joindre((Liste*)err, (long)((long)(((long)("Rose : erreur — importer : impossible de lire '") + (long)(chemin))) + (long)("' (No such file or directory (os error 2))")));
    err;
    return (void*)"";
  }
  src = (void*)lsrc_ls_lire(chemin, noms, srcs);
  ii = (void*)0;
  while ((long)(((ii < 32) && (((Liste*)err)->len == 1)))) {
    r = (void*)lsrc_ls_import_suivant(src, 0);
    pos = (void*)NULL;
    if ((long)((pos < 0))) {
      ii = (void*)32;
    } else {
      fin = (void*)NULL;
      nom = (void*)lsrc_ls_champ(r, 2);
      cand = (void*)nom;
      registre = (void*)((Liste*)noms)->len;
      if ((long)((lsrc_ls_cherche(lsrc_ls_norm(nom), noms) > 0))) {
        cand = (void*)nom;
      } else {
        if ((long)((lsrc_ls_cherche(lsrc_ls_norm(lsrc_ls_jointure(lsrc_ls_dossier(chemin), nom)), noms) > 0))) {
          cand = (void*)lsrc_ls_jointure(lsrc_ls_dossier(chemin), nom);
        }
      }
      if ((long)((registre > 1))) {
        if ((long)((lsrc_ls_cherche(lsrc_ls_norm(cand), noms) < 0))) {
liste_joindre((Liste*)err, (long)((long)(((long)(((long)(((long)("Rose : erreur — importer : fichier introuvable '") + (long)(nom))) + (long)("' (depuis '"))) + (long)(chemin))) + (long)("')")));
          err;
          return (void*)"";
        }
      } else {
        trouve = (void*)"";
        if ((long)((((Liste*)lsrc_ls_lire(cand, noms, srcs))->len > 0))) {
          trouve = (void*)cand;
        }
        if ((long)(((trouve == "") && (!(lsrc_ls_est_absolu(nom)))))) {
          cote = (void*)lsrc_ls_jointure(lsrc_ls_dossier(chemin), nom);
          if ((long)((((Liste*)lsrc_ls_lire(cote, noms, srcs))->len > 0))) {
            trouve = (void*)cote;
          }
        }
        if ((long)((trouve == ""))) {
liste_joindre((Liste*)err, (long)((long)(((long)(((long)(((long)("Rose : erreur — importer : fichier introuvable '") + (long)(nom))) + (long)("' (depuis '"))) + (long)(chemin))) + (long)("')")));
          err;
          return (void*)"";
        }
        cand = (void*)trouve;
      }
      enfant = (void*)lsrc_ls_charger(cand, chemin, noms, srcs, visites, ((long)(prof) + (long)(1)), err);
      if ((long)((((Liste*)err)->len > 1))) {
        return (void*)"";
      }
      blanc = (void*)"";
      z = (void*)pos;
      while ((long)(((long)((z <= fin)) + (long)(1)))) {
        blanc = (void*)((long)(blanc) + (long)(" "));
        z = (void*)((long)(z) + (long)(1));
      }
      src = (void*)((long)(((long)(0) + (long)(blanc))) + (long)(0));
      src = (void*)((long)(((long)(((long)(src) + (long)("\\n"))) + (long)(enfant))) + (long)("\\n"));
      ii = (void*)((long)(ii) + (long)(1));
    }
  }
  return (void*)src;
  return NULL;
}

void* lsrc_rnat_flat(void* s) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_join(void* p, void* d, void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_join_nl(void* p, void* d, void* f) {
  return (void*)"";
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
  if ((long)(((0 == 60) && (0 == 61)))) {
    return (void*)"<=";
  }
  if ((long)(((0 == 62) && (0 == 61)))) {
    return (void*)">=";
  }
  if ((long)(((0 == 61) && (0 == 61)))) {
    return (void*)"==";
  }
  if ((long)(((0 == 33) && (0 == 61)))) {
    return (void*)"!=";
  }
  if ((long)(((0 == 47) && (0 == 61)))) {
    return (void*)"!=";
  }
  if ((long)(((0 == 63) && (0 == 61)))) {
    return (void*)"≈";
  }
  if ((long)(((0 == 61) && (0 == 126)))) {
    return (void*)"≈";
  }
  if ((long)(((0 == 126) && (0 == 61)))) {
    return (void*)"≈";
  }
  return (void*)"";
  return NULL;
}

void* lsrc_uni(void* c) {
  return (void*)"";
  return NULL;
}

void* lsrc_car(void* c) {
  return (void*)"";
  return NULL;
}

void* lsrc_T0(void* g, void* p) {
  void* n = NULL;
  void* q = NULL;
  n = (void*)((Liste*)g)->len;
  q = (void*)p;
  if ((long)((q < 0))) {
    q = (void*)0;
  }
  if ((long)((q >= n))) {
    q = (void*)((long)(n) - (long)(1));
  }
  return (void*)((Liste*)g)->data[(long)q];
  return NULL;
}

void* lsrc_VX0(void* x, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_T1(void* g, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_VX1(void* x, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_GL0(void* gl, void* p) {
  void* n = NULL;
  void* q = NULL;
  n = (void*)((Liste*)gl)->len;
  q = (void*)p;
  if ((long)((q < 0))) {
    q = (void*)0;
  }
  if ((long)((q >= n))) {
    q = (void*)((long)(n) - (long)(1));
  }
  return (void*)((Liste*)gl)->data[(long)q];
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
  return (void*)"";
  return NULL;
}

void* lsrc_tyb(void* b) {
  return (void*)"";
  return NULL;
}

void* lsrc_estnum(void* t) {
  void* b = NULL;
  b = (void*)lsrc_BASE(t);
  return (void*)((((b == "entier") || (b == "rationnel")) || (b == "flottant")) || (b == "complexe"));
  return NULL;
}

void* lsrc_contient_barre(void* v) {
  return (void*)0;
  return NULL;
}

void* lsrc_rangd(void* b) {
  if ((long)((b == "booleen"))) {
    return (void*)0;
  }
  if ((long)((b == "entier"))) {
    return (void*)1;
  }
  if ((long)((b == "rationnel"))) {
    return (void*)2;
  }
  if ((long)((b == "flottant"))) {
    return (void*)3;
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* lsrc_promote(void* u1, void* u2) {
  return (void*)"";
  return NULL;
}

void* lsrc_gen(void) {
  return (void*)0;
  return NULL;
}

void* lsrc_fn_pos(void* nom) {
  void* lsrc_fngen = NULL;
  void* lsrc_fnmap = NULL;
  void* cle = NULL;
  if ((long)(table_cle_existe((Table*)lsrc_fngen, (const char*)"g"))) {
    cle = (void*)((long)(((long)(nom) + (long)("@"))) + (long)(0));
    if ((long)(table_cle_existe((Table*)lsrc_fnmap, (const char*)cle))) {
      return (void*)NULL;
    }
  }
  return (void*)0;
  return NULL;
}

void* lsrc_fn_cands(void* nom, void* cands) {
  void* lsrc_fngen = NULL;
  void* lsrc_fnmap2 = NULL;
  void* cle = NULL;
  void* clek = NULL;
  void* k = NULL;
  void* lsrc_fnmap = NULL;
  void* g = NULL;
  if ((long)(table_cle_existe((Table*)lsrc_fngen, (const char*)"g"))) {
    g = (void*)lsrc_gen();
    cle = (void*)((long)(((long)(nom) + (long)("@"))) + (long)(0));
    if ((long)(table_cle_existe((Table*)lsrc_fnmap, (const char*)cle))) {
liste_joindre((Liste*)cands, (long)0);
      cands;
      k = (void*)2;
      clek = (void*)((long)(((long)(((long)(((long)(nom) + (long)("#"))) + (long)(0))) + (long)("@"))) + (long)(0));
      while ((long)(table_cle_existe((Table*)lsrc_fnmap2, (const char*)clek))) {
liste_joindre((Liste*)cands, (long)0);
        cands;
        k = (void*)((long)(k) + (long)(1));
        clek = (void*)((long)(((long)(((long)(((long)(nom) + (long)("#"))) + (long)(0))) + (long)("@"))) + (long)(0));
      }
    }
  }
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
  void* j = NULL;
  void* n = NULL;
  void* ent = NULL;
  void* pp = NULL;
  void* ps = NULL;
  if ((long)((ix <= 0))) {
    return (void*)0;
  }
  ps = (void*)((Liste*)fparams)->data[(long)ix];
  n = (void*)lsrc_nb_pieces(ps, 59);
  j = (void*)1;
  while ((long)((j <= n))) {
    ent = (void*)lsrc_piece(ps, 59, j);
    pp = (void*)lsrc_premier_pipe(ent);
    if ((long)((0 == ch))) {
      return (void*)j;
    }
    j = (void*)((long)(j) + (long)(1));
  }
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
  void* j = NULL;
  void* n = NULL;
  void* debut = NULL;
  void* no = NULL;
  n = (void*)((Liste*)s)->len;
  j = (void*)0;
  no = (void*)1;
  debut = (void*)0;
  while ((long)((j < n))) {
    if ((long)((0 == sep))) {
      if ((long)((no == k))) {
        return (void*)NULL;
      }
      no = (void*)((long)(no) + (long)(1));
      debut = (void*)((long)(j) + (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((no == k))) {
    return (void*)NULL;
  }
  return (void*)"";
  return NULL;
}

void* lsrc_nb_pieces(void* s, void* sep) {
  void* j = NULL;
  void* n = NULL;
  void* c = NULL;
  if ((long)((s == ""))) {
    return (void*)0;
  }
  n = (void*)((Liste*)s)->len;
  j = (void*)0;
  c = (void*)0;
  while ((long)((j < n))) {
    if ((long)((0 == sep))) {
      c = (void*)((long)(c) + (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)((long)(c) + (long)(1));
  return NULL;
}

void* lsrc_vabs(void* x) {
  return (void*)0;
  return NULL;
}

void* lsrc_pgcd2(void* a, void* b) {
  void* x = NULL;
  void* r = NULL;
  void* y = NULL;
  x = (void*)lsrc_vabs(a);
  y = (void*)lsrc_vabs(b);
  while ((long)((y > 0))) {
    r = (void*)((long)(x) % (long)(y));
    x = (void*)y;
    y = (void*)r;
  }
  return (void*)x;
  return NULL;
}

void* lsrc_rpui(void* b, void* e) {
  return (void*)bi_texte(bi_pow(bi_depuis_chaine(b), e));
  return NULL;
}

void* lsrc_rpetit(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rpiece(void* t, void* k) {
  void* v = NULL;
  v = (void*)lsrc_piece(t, 47, k);
  if ((long)(((v == "") && (k == 2)))) {
    return (void*)"1";
  }
  return (void*)v;
  return NULL;
}

void* lsrc_rplie(void* n1, void* d1, void* n2, void* d2, void* op, void* e) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnum(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rden(void* t) {
  void* n = NULL;
  void* ok = NULL;
  void* k = NULL;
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
  if ((long)((k >= n))) {
    return (void*)1;
  }
  return (void*)NULL;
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
liste_joindre((Liste*)vn, (long)nom);
  vn;
liste_joindre((Liste*)vt, (long)ty);
  vt;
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
  void* n = NULL;
  void* ok = NULL;
  void* k = NULL;
  n = (void*)((Liste*)t)->len;
  k = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((k >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 59))) {
        ok = (void*)0;
      } else {
        k = (void*)((long)(k) + (long)(1));
      }
    }
  }
  if ((long)((k >= n))) {
    return (void*)"";
  }
  return (void*)NULL;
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
  return (void*)0;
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
  void* sa = NULL;
  void* col = NULL;
  void* n = NULL;
  void* u = NULL;
  void* debut = NULL;
  void* i = NULL;
  void* nc = NULL;
Liste* tmp1 = liste_new(1);
tmp1->data[0] = (long)0;
  col = (void*)tmp1;
  nc = (void*)0;
  debut = (void*)0;
  n = (void*)((Liste*)s)->len;
  i = (void*)0;
  while ((long)((i <= n))) {
    if ((long)(((i == n) || (0 == ",")))) {
liste_joindre((Liste*)col, (long)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "ch", NULL, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l));
      col;
      nc = (void*)((long)(nc) + (long)(1));
      debut = (void*)((long)(i) + (long)(1));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  sa = (void*)((Liste*)al)->len;
  u = (void*)0;
  while ((long)((u < nc))) {
liste_joindre((Liste*)al, (long)((Liste*)col)->data[(long)u]);
    al;
    u = (void*)((long)(u) + (long)(1));
  }
  return (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lst", "", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), sa, nc, l);
  return NULL;
}

void* lsrc_post(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_unai(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* tt = NULL;
  void* nbang = NULL;
  void* lf = NULL;
  void* r = NULL;
  void* sa = NULL;
  void* e = NULL;
  void* q = NULL;
  void* ktx = NULL;
  void* l = NULL;
  void* kdn = NULL;
  void* i = NULL;
  void* t = NULL;
  void* ok = NULL;
  void* d = NULL;
  t = (void*)lsrc_T0(g, p);
  l = (void*)lsrc_GL0(gl, p);
  if ((long)((t == "racine"))) {
    r = (void*)lsrc_unai(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    d = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lit", "0.5", "1", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", "^", "", NULL, d, 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "-"))) {
    r = (void*)lsrc_unai(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "uni", "-", "", NULL, ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "+"))) {
    return (void*)lsrc_unai(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
  }
  if ((long)((t == "absbar"))) {
    r = (void*)lsrc_expr1(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    sa = (void*)((Liste*)al)->len;
liste_joindre((Liste*)al, (long)0);
    al;
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ";abs", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), sa, 1, l);
    if ((long)((lsrc_T0(g, q) == "absbar"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "sfact"))) {
    r = (void*)lsrc_unai(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    lf = (void*)lsrc_GL0(gl, p);
    e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "sfact", "", "", NULL, ((long)(0) - (long)(1)), 0, 0, lf);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "@"))) {
    r = (void*)lsrc_unai(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    lf = (void*)lsrc_GL0(gl, p);
    e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "adr", "", "", NULL, ((long)(0) - (long)(1)), 0, 0, lf);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "*"))) {
    r = (void*)lsrc_unai(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    lf = (void*)lsrc_GL0(gl, p);
    e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "deref", "", "", NULL, ((long)(0) - (long)(1)), 0, 0, lf);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  r = (void*)lsrc_post(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    tt = (void*)lsrc_T0(g, q);
    if ((long)((((((tt == "multifacto") || (tt == "diese")) || (tt == "terminal")) || (tt == "superfacto")) || (tt == "!")))) {
      lf = (void*)lsrc_GL0(gl, q);
      kdn = (void*)"fac";
      ktx = (void*)"";
      if ((long)((tt == "multifacto"))) {
        nbang = (void*)((Liste*)lsrc_VX0(x, q))->len;
        if ((long)((nbang >= 2))) {
          kdn = (void*)"mfact";
          ktx = (void*)NULL;
        }
      }
      if ((long)((tt == "diese"))) {
        kdn = (void*)"prim";
      } else {
        if ((long)((tt == "terminal"))) {
          kdn = (void*)"term";
        } else {
          if ((long)((tt == "superfacto"))) {
            kdn = (void*)"super";
          }
        }
      }
      e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, kdn, ktx, "", e, ((long)(0) - (long)(1)), 0, 0, lf);
      q = (void*)((long)(q) + (long)(1));
    } else {
      ok = (void*)0;
    }
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_puis(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* lsrc_nonx(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_nonx_helper(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* r = NULL;
  void* i = NULL;
  void* l = NULL;
  l = (void*)lsrc_GL0(gl, p);
  r = (void*)lsrc_nonx(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
  i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "uni", "non", "", NULL, ((long)(0) - (long)(1)), 0, 0, l);
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_etx(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_expr1(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* r = NULL;
  void* e = NULL;
  void* q = NULL;
  void* lo = NULL;
  void* d = NULL;
  r = (void*)lsrc_etx(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  while ((long)(lsrc_EMOT(g, x, q, "ou"))) {
    lo = (void*)lsrc_GL0(gl, ((long)(q) + (long)(1)));
    d = (void*)lsrc_etx(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", "ou", "", e, NULL, 0, 0, lo);
    q = (void*)lsrc_SEPR(d);
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_instruction(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg) {
  return (void*)"";
  return NULL;
}

void* lsrc_bloc(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg) {
  return (void*)"";
  return NULL;
}

void* lsrc_corps_chevron(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg) {
  return (void*)"";
  return NULL;
}

void* lsrc_def_fn(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* fnoms, void* fext, void* fparams, void* fret, void* fcorps, void* fligne) {
  return (void*)"";
  return NULL;
}

void* lsrc_def_structure(void* g, void* x, void* gl, void* p, void* fnoms, void* fext, void* fparams, void* fret, void* fcorps, void* fligne) {
  void* fin = NULL;
  void* rn = NULL;
  void* lf = NULL;
  void* rc = NULL;
  void* nom = NULL;
  void* ct = NULL;
  void* q = NULL;
  void* rt = NULL;
  void* champs = NULL;
  void* cn = NULL;
  lf = (void*)lsrc_GL0(gl, p);
  q = (void*)((long)(p) + (long)(1));
  rn = (void*)lsrc_nomid(g, x, q);
  q = (void*)lsrc_SEPR(rn);
  nom = (void*)lsrc_NOD(rn);
  champs = (void*)"";
  if ((long)((lsrc_T0(g, q) == "{"))) {
    q = (void*)((long)(q) + (long)(1));
  }
  fin = (void*)0;
  while ((long)((fin == 0))) {
    if ((long)(((lsrc_T0(g, q) == "}") || (lsrc_T0(g, q) == "eof")))) {
      fin = (void*)1;
    } else {
      rc = (void*)lsrc_nomid(g, x, q);
      q = (void*)lsrc_SEPR(rc);
      cn = (void*)lsrc_NOD(rc);
      if ((long)((lsrc_T0(g, q) == ":"))) {
        q = (void*)((long)(q) + (long)(1));
      }
      rt = (void*)lsrc_typex(g, x, q);
      q = (void*)lsrc_SEPR(rt);
      ct = (void*)lsrc_NOD(rt);
      if ((long)((champs != ""))) {
        champs = (void*)((long)(champs) + (long)(";"));
      }
      champs = (void*)((long)(((long)(((long)(champs) + (long)(cn))) + (long)("|"))) + (long)(ct));
      if ((long)(((lsrc_T0(g, q) == ",") || (lsrc_T0(g, q) == ";")))) {
        q = (void*)((long)(q) + (long)(1));
      }
    }
  }
  if ((long)((lsrc_T0(g, q) == "}"))) {
    q = (void*)((long)(q) + (long)(1));
  }
liste_joindre((Liste*)fnoms, (long)((long)("@structure:") + (long)(nom)));
  fnoms;
liste_joindre((Liste*)fext, (long)"1");
  fext;
liste_joindre((Liste*)fparams, (long)champs);
  fparams;
liste_joindre((Liste*)fret, (long)"vide|vide");
  fret;
liste_joindre((Liste*)fcorps, (long)"");
  fcorps;
liste_joindre((Liste*)fligne, (long)lf);
  fligne;
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(nom));
  return NULL;
}

void* lsrc_entree(void* i, void* foi, void* fot, void* fof) {
  return (void*)"";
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
  void* ga0 = NULL;
  void* ta = NULL;
  void* da = NULL;
  void* db = NULL;
  void* va = NULL;
  void* gb = NULL;
  void* flga = NULL;
  void* rose_var_vb = NULL;
  void* opx = NULL;
  void* r2 = NULL;
  void* nb = NULL;
  void* rs = NULL;
  void* r1 = NULL;
  void* flgb = NULL;
  void* op = NULL;
  void* i1 = NULL;
  void* r = NULL;
  void* sa = NULL;
  void* nvt = NULL;
  void* exptexte = NULL;
  void* e = NULL;
  void* j = NULL;
  void* n = NULL;
  void* tb = NULL;
  void* i2 = NULL;
  void* neg = NULL;
  void* gb0 = NULL;
  void* ni = NULL;
  void* l = NULL;
  void* t = NULL;
  void* acc = NULL;
  void* fl = NULL;
  void* ga = NULL;
  void* kd = NULL;
  void* nr = NULL;
  void* na = NULL;
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)"0";
  }
  kd = (void*)((Liste*)k)->data[(long)i];
  va = (void*)"0";
  // Assignation ignorée (conflit avec fonction): vb
  if ((long)((kd == "bin"))) {
    opx = (void*)((Liste*)tx)->data[(long)i];
    if ((long)((!((((((opx == "+") || (opx == "-")) || (opx == "*")) || (opx == "/")) || (opx == "^")))))) {
      ga0 = (void*)((Liste*)a)->data[(long)i];
      gb0 = (void*)((Liste*)b)->data[(long)i];
      flga = (void*)0;
      flgb = (void*)0;
      if ((long)((((ga0 >= 0) && (((Liste*)k)->data[(long)ga0] == "lit")) && (((Liste*)tf)->data[(long)ga0] == "1")))) {
        flga = (void*)1;
      }
      if ((long)((((gb0 >= 0) && (((Liste*)k)->data[(long)gb0] == "lit")) && (((Liste*)tf)->data[(long)gb0] == "1")))) {
        flgb = (void*)1;
      }
      if ((long)((flga || flgb))) {
        return (void*)"0";
      }
    }
  }
  if ((long)(((kd == "lst") || (kd == "app")))) {
    sa = (void*)((Liste*)as)->data[(long)i];
    n = (void*)((Liste*)ac)->data[(long)i];
    j = (void*)0;
    while ((long)((j < n))) {
      lsrc_replier_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
      j = (void*)((long)(j) + (long)(1));
    }
  } else {
    if ((long)(((kd == "idx") || (kd == "bin")))) {
      ga = (void*)((Liste*)a)->data[(long)i];
      gb = (void*)((Liste*)b)->data[(long)i];
      if ((long)((ga >= 0))) {
        va = (void*)lsrc_replier_expr(ga, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
      }
      if ((long)((gb >= 0))) {
        // Assignation ignorée (conflit avec fonction): vb
      }
      if ((long)((kd != "bin"))) {
        return (void*)"0";
      }
    } else {
      if ((long)((((((kd == "uni") || (kd == "fac")) || (kd == "prim")) || (kd == "term")) || (kd == "super")))) {
        ga = (void*)((Liste*)a)->data[(long)i];
        if ((long)((ga >= 0))) {
          va = (void*)lsrc_replier_expr(ga, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
        }
        if ((long)(((((kd == "fac") || (kd == "prim")) || (kd == "term")) || (kd == "super")))) {
          if ((long)(((va != "0") && (lsrc_vue_flag(va) == "")))) {
            t = (void*)lsrc_vue_texte(va);
            if ((long)((!(lsrc_contient_barre(t))))) {
              n = (void*)NULL;
              if ((long)(((n >= 0) && (n <= ((long)(0) - (long)(1)))))) {
                acc = (void*)1;
                j = (void*)2;
                while ((long)((j <= n))) {
                  acc = (void*)((long)(acc) * (long)(j));
                  j = (void*)((long)(j) + (long)(1));
                }
                r = (void*)NULL;
                lsrc_stocker(i, r, "", foi, fot, fof);
                return (void*)((long)(((long)("1|") + (long)(r))) + (long)("|"));
              }
            }
          }
          return (void*)"0";
        }
      } else {
        if ((long)((kd == "lit"))) {
          return (void*)((long)(((long)(((long)("1|") + (long)(((Liste*)tx)->data[(long)i]))) + (long)("|"))) + (long)(((Liste*)tf)->data[(long)i]));
        } else {
          return (void*)"0";
        }
      }
    }
  }
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)"0";
  }
  l = (void*)((Liste*)lg)->data[(long)i];
  if ((long)(((kd == "uni") && (va != "0")))) {
    if ((long)((((Liste*)tx)->data[(long)i] != "-"))) {
      return (void*)"0";
    }
    if ((long)((lsrc_vue_flag(va) == "1"))) {
      rs = (void*)lsrc_flot_neg_texte(lsrc_vue_texte(va));
      lsrc_stocker(i, rs, "1", foi, fot, fof);
      return (void*)((long)(((long)("1|") + (long)(rs))) + (long)("|1"));
    }
    t = (void*)lsrc_vue_texte(va);
    nvt = (void*)"";
    if ((long)(lsrc_rnul(t))) {
      nvt = (void*)"0";
    } else {
      if ((long)((0 == 45))) {
        nvt = (void*)NULL;
      } else {
        nvt = (void*)((long)("-") + (long)(t));
      }
    }
    lsrc_stocker(i, nvt, "", foi, fot, fof);
    return (void*)((long)(((long)("1|") + (long)(nvt))) + (long)("|"));
  }
  if ((long)(((((kd == "bin") && (((Liste*)tx)->data[(long)i] == "*")) && (((Liste*)a)->data[(long)i] >= 0)) && (((Liste*)b)->data[(long)i] >= 0)))) {
    ga = (void*)((Liste*)a)->data[(long)i];
    gb = (void*)((Liste*)b)->data[(long)i];
    if ((long)(((((Liste*)k)->data[(long)ga] == "c") && (((Liste*)k)->data[(long)gb] == "c")))) {
      r1 = (void*)NULL;
      i1 = (void*)NULL;
      r2 = (void*)NULL;
      i2 = (void*)NULL;
      nr = (void*)((long)(((long)(((long)(r1) * (long)(r2))) - (long)(i1))) * (long)(i2));
      ni = (void*)((long)(((long)(((long)(r1) * (long)(i2))) + (long)(i1))) * (long)(r2));
      if ((long)((ni == 0))) {
        r = (void*)NULL;
        lsrc_stocker(i, r, "", foi, fot, fof);
        return (void*)((long)(((long)("1|") + (long)(r))) + (long)("|"));
      }
      return (void*)"0";
    }
  }
  if ((long)((((kd == "bin") && (va != "0")) && (vb != "0")))) {
    op = (void*)((Liste*)tx)->data[(long)i];
    if ((long)(((lsrc_vue_flag(va) == "1") || (lsrc_vue_flag(vb) == "1")))) {
      return (void*)"0";
    }
    if ((long)(((((((op == "≈") || (op == "?=")) || (op == "=~")) || (op == "==")) || (op == "!=")) || (op == "%")))) {
      return (void*)"0";
    }
    ta = (void*)lsrc_vue_texte(va);
    tb = (void*)lsrc_vue_texte(vb);
    na = (void*)lsrc_rpiece(ta, 1);
    da = (void*)lsrc_rpiece(ta, 2);
    nb = (void*)lsrc_rpiece(tb, 1);
    db = (void*)lsrc_rpiece(tb, 2);
    e = (void*)0;
    if ((long)((op == "^"))) {
      if ((long)((db != "1"))) {
        return (void*)"0";
      }
      neg = (void*)0;
      exptexte = (void*)nb;
      if ((long)(((((Liste*)exptexte)->len > 0) && (0 == 45)))) {
        neg = (void*)1;
        exptexte = (void*)NULL;
      }
      e = (void*)lsrc_rpetit(exptexte);
      if ((long)(neg)) {
        if ((long)(lsrc_rnul(ta))) {
          lsrc_signaler(l, "0^négatif dans une constante", err);
          return (void*)"0";
        }
        return (void*)"0";
      }
      if ((long)(((e < 0) || (e > 64)))) {
        return (void*)"0";
      }
    }
    if ((long)(((op == "/") && lsrc_rnul(tb)))) {
      lsrc_signaler(l, "Division par zéro dans une constante", err);
      return (void*)"0";
    }
    if ((long)(((op == "div") && lsrc_rnul(tb)))) {
      lsrc_signaler(l, "division par zéro dans une constante", err);
      return (void*)"0";
    }
    if ((long)((!(((((((op == "+") || (op == "-")) || (op == "*")) || (op == "/")) || (op == "^")) || (op == "div")))))) {
      return (void*)"0";
    }
    r = (void*)lsrc_rplie(na, da, nb, db, op, e);
    fl = (void*)"";
    if ((long)(lsrc_contient_barre(r))) {
      fl = (void*)"q";
    }
    lsrc_stocker(i, r, fl, foi, fot, fof);
    return (void*)((long)(((long)(((long)("1|") + (long)(r))) + (long)("|"))) + (long)(fl));
  }
  return (void*)"0";
  return NULL;
}

void* lsrc_replier_chaine(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* err) {
  return NULL;
}

void* lsrc_replier_instr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* err) {
  void* e = NULL;
  void* b2 = NULL;
  void* kd = NULL;
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)0;
  }
  kd = (void*)((Liste*)ik)->data[(long)i];
  if ((long)((((kd == "aff") || (kd == "expr")) || (kd == "affi")))) {
    lsrc_replier_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
    return (void*)0;
  }
  if ((long)((kd == "retour"))) {
    e = (void*)((Liste*)ie)->data[(long)i];
    if ((long)((e >= 0))) {
      lsrc_replier_expr(e, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
    }
    return (void*)0;
  }
  if ((long)((kd == "si"))) {
    lsrc_replier_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
    lsrc_replier_chaine(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
    b2 = (void*)((Liste*)ib2)->data[(long)i];
    if ((long)((b2 != ""))) {
      lsrc_replier_chaine(b2, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
    }
    return (void*)0;
  }
  if ((long)((kd == "tq"))) {
    lsrc_replier_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
    lsrc_replier_chaine(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
    return (void*)0;
  }
  if ((long)((kd == "pour"))) {
    lsrc_replier_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
    lsrc_replier_expr(((Liste*)ie2)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, err);
    lsrc_replier_chaine(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
    return (void*)0;
  }
  if ((long)((kd == "bloc"))) {
    lsrc_replier_chaine(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
  }
  return NULL;
}

void* lsrc_ELTT(void* v) {
  return (void*)"";
  return NULL;
}

void* lsrc_t_from_texte(void* t, void* f) {
  if ((long)((f == "1"))) {
    return (void*)"flottant|vide";
  }
  if ((long)(lsrc_contient_barre(t))) {
    return (void*)"rationnel|vide";
  }
  return (void*)"entier|vide";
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
  return (void*)"";
  return NULL;
}

void* lsrc_vargs(void* i, void* codes, void* nom, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return NULL;
}

void* lsrc_check_appel(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* fname = NULL;
  void* cands = NULL;
  void* targ = NULL;
  void* ta = NULL;
  void* tatt = NULL;
  void* t_att = NULL;
  void* ta2 = NULL;
  void* numok = NULL;
  void* ps = NULL;
  void* ent = NULL;
  void* psc = NULL;
  void* jc = NULL;
  void* nom = NULL;
  void* mod = NULL;
  void* sa0 = NULL;
  void* okc = NULL;
  void* candsf = NULL;
  void* npc = NULL;
  void* sa = NULL;
  void* ret = NULL;
  void* ta_types = NULL;
  void* j = NULL;
  void* tc = NULL;
  void* ta1 = NULL;
  void* pc = NULL;
  void* lg0 = NULL;
  void* spec = NULL;
  void* choix = NULL;
  void* pos = NULL;
  void* c = NULL;
  void* bb = NULL;
  void* uc = NULL;
  void* uf = NULL;
  void* np = NULL;
  void* j0 = NULL;
  void* entc = NULL;
  void* cast = NULL;
  void* tx0 = NULL;
  void* t = NULL;
  void* err0 = NULL;
  void* ok = NULL;
  void* bad = NULL;
  void* sel = NULL;
  lg0 = (void*)((Liste*)lg)->data[(long)i];
  tx0 = (void*)((Liste*)tx)->data[(long)i];
  if ((long)((tx0 == "$"))) {
    tc = (void*)lsrc_check_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    sa = (void*)((Liste*)as)->data[(long)i];
    j = (void*)0;
    while ((long)((j < ((Liste*)ac)->data[(long)i]))) {
      lsrc_check_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
      j = (void*)((long)(j) + (long)(1));
    }
    bb = (void*)lsrc_BASE(tc);
    if ((long)((bb == "n"))) {
      fname = (void*)lsrc_fnref_nom(tc);
      sel = (void*)0;
Liste* tmp2 = liste_new(1);
tmp2->data[0] = (long)0;
      candsf = (void*)tmp2;
      lsrc_fn_cands(fname, candsf);
      uf = (void*)1;
      while ((long)(((uf < ((Liste*)candsf)->len) && (sel == 0)))) {
        uc = (void*)((Liste*)candsf)->data[(long)uf];
        if ((long)((lsrc_nb_pieces(((Liste*)fparams)->data[(long)uc], 59) == ((Liste*)ac)->data[(long)i]))) {
          sel = (void*)uc;
        }
        uf = (void*)((long)(uf) + (long)(1));
      }
      if ((long)(((sel == 0) && (((Liste*)candsf)->len > 1)))) {
        sel = (void*)((Liste*)candsf)->data[(long)1];
      }
      if ((long)((sel > 0))) {
        return (void*)((Liste*)fret)->data[(long)sel];
      }
      return (void*)"?|vide";
    }
    if ((long)((bb == "?"))) {
      return (void*)"?|vide";
    }
    lsrc_signaler(lg0, ((long)(((long)("Appel d'une valeur qui n'est pas une fonction (") + (long)(lsrc_nomty(tc)))) + (long)(")")), err);
    return (void*)"vide|vide";
  }
  mod = (void*)lsrc_eclate_mod(tx0);
  nom = (void*)lsrc_eclate_nom(tx0);
  if ((long)((mod == "dynamique"))) {
    spec = (void*)lsrc_dyn_sig(nom);
    if ((long)((spec == ""))) {
      lsrc_signaler(lg0, ((long)(((long)("Fonction dynamique::") + (long)(nom))) + (long)(" inconnue (disponibles: charger, fermer, appeler0, appeler1, appeler2)")), err);
      return (void*)"vide|vide";
    }
    lsrc_vargs(i, lsrc_piece(spec, 124, 2), ((long)("dynamique::") + (long)(nom)), k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    return (void*)lsrc_tyb(lsrc_piece(spec, 124, 1));
  }
  cast = (void*)0;
  if ((long)((nom == "entier"))) {
    cast = (void*)1;
  } else {
    if ((long)((nom == "rationnel"))) {
      cast = (void*)1;
    } else {
      if ((long)((nom == "flottant"))) {
        cast = (void*)1;
      } else {
        if ((long)((nom == "chaine"))) {
          cast = (void*)1;
        }
      }
    }
  }
  if ((long)(((cast == 1) && (((Liste*)ac)->data[(long)i] == 1)))) {
    t = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((Liste*)as)->data[(long)i]], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((nom == "chaine"))) {
      return (void*)"chaine|vide";
    }
    if ((long)((lsrc_BASE(t) == "chaine"))) {
      if ((long)((nom == "entier"))) {
        return (void*)"entier|vide";
      }
      if ((long)((nom == "flottant"))) {
        return (void*)"flottant|vide";
      }
      lsrc_signaler(lg0, "Conversion chaine → rationnel non disponible, passez par flottant", err);
      return (void*)"vide|vide";
    }
    if ((long)((lsrc_BASE(t) == "?"))) {
      t = (void*)"entier|vide";
    }
    if ((long)((!(lsrc_estnum(t))))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)(((long)("Conversion ") + (long)(lsrc_nomty(t)))) + (long)(" → "))) + (long)(lsrc_nomty(lsrc_tyb(nom))))) + (long)(" impossible")), err);
      return (void*)"vide|vide";
    }
    return (void*)lsrc_tyb(nom);
  }
Liste* tmp3 = liste_new(1);
tmp3->data[0] = (long)0;
  cands = (void*)tmp3;
  lsrc_fn_cands(nom, cands);
  choix = (void*)0;
  if ((long)((((Liste*)cands)->len > 1))) {
    sa0 = (void*)((Liste*)as)->data[(long)i];
Liste* tmp4 = liste_new(1);
tmp4->data[0] = (long)"";
    ta_types = (void*)tmp4;
    j0 = (void*)0;
    while ((long)((j0 < ((Liste*)ac)->data[(long)i]))) {
Liste* tmp5 = liste_new(1);
tmp5->data[0] = (long)"";
      err0 = (void*)tmp5;
liste_joindre((Liste*)ta_types, (long)lsrc_check_expr(((Liste*)al)->data[(long)((long)(sa0) + (long)(j0))], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err0, tni, tnt, tri, trt));
      ta_types;
      j0 = (void*)((long)(j0) + (long)(1));
    }
    choix = (void*)0;
    c = (void*)1;
    while ((long)(((c < ((Liste*)cands)->len) && (choix == 0)))) {
      pc = (void*)((Liste*)cands)->data[(long)c];
      psc = (void*)((Liste*)fparams)->data[(long)pc];
      npc = (void*)lsrc_nb_pieces(psc, 59);
      if ((long)((npc == ((Liste*)ac)->data[(long)i]))) {
        okc = (void*)1;
        jc = (void*)1;
        while ((long)(((jc <= npc) && (okc == 1)))) {
          entc = (void*)lsrc_piece(psc, 59, jc);
          tatt = (void*)NULL;
          targ = (void*)((Liste*)ta_types)->data[(long)jc];
          if ((long)((((lsrc_BASE(tatt) != "?") && (targ != tatt)) && (!(sc_compat(targ, tatt, fnoms)))))) {
            numok = (void*)(((lsrc_estnum(targ) && lsrc_estnum(tatt)) && (lsrc_BASE(targ) != "complexe")) && (lsrc_BASE(tatt) != "complexe"));
            if ((long)((!((numok && (lsrc_promote(targ, tatt) == tatt)))))) {
              okc = (void*)0;
            }
          }
          jc = (void*)((long)(jc) + (long)(1));
        }
        if ((long)((okc == 1))) {
          choix = (void*)pc;
        }
      }
      c = (void*)((long)(c) + (long)(1));
    }
    if ((long)((choix > 0))) {
      return (void*)((Liste*)fret)->data[(long)choix];
    }
  }
  pos = (void*)0;
  if ((long)((((Liste*)cands)->len > 1))) {
    pos = (void*)((Liste*)cands)->data[(long)1];
  }
  if ((long)((pos > 0))) {
    ps = (void*)((Liste*)fparams)->data[(long)pos];
    np = (void*)lsrc_nb_pieces(ps, 59);
    if ((long)((((Liste*)ac)->data[(long)i] != np))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(nom) + (long)(" attend "))) + (long)(0))) + (long)(" argument(s), reçu "))) + (long)(0)), err);
      return (void*)"vide|vide";
    }
    sa = (void*)((Liste*)as)->data[(long)i];
    j = (void*)1;
    ok = (void*)1;
    while ((long)((j <= np))) {
      if ((long)((ok == 1))) {
        ta = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((long)(((long)(sa) + (long)(j))) - (long)(1))], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
        ent = (void*)lsrc_piece(ps, 59, j);
        t_att = (void*)NULL;
        bad = (void*)0;
        if ((long)((lsrc_BASE(ta) == "?"))) {
          ta = (void*)t_att;
        }
        if ((long)(((ta != t_att) && (!(sc_compat(ta, t_att, fnoms)))))) {
          if ((long)((lsrc_BASE(t_att) != "?"))) {
            numok = (void*)(((lsrc_estnum(ta) && lsrc_estnum(t_att)) && (lsrc_BASE(ta) != "complexe")) && (lsrc_BASE(t_att) != "complexe"));
            if ((long)((!((numok && (lsrc_promote(ta, t_att) == t_att)))))) {
              bad = (void*)1;
            }
          }
        }
        if ((long)((bad == 1))) {
          lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)(((long)("Argument de ") + (long)(nom))) + (long)(": "))) + (long)(lsrc_nomty(ta)))) + (long)(" reçu, "))) + (long)(lsrc_nomty(t_att)))) + (long)(" attendu")), err);
          ok = (void*)0;
        }
      }
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)((Liste*)fret)->data[(long)pos];
  }
  spec = (void*)lsrc_std_sig(nom);
  if ((long)((spec == ""))) {
    lsrc_signaler(lg0, ((long)(((long)("Fonction '") + (long)(nom))) + (long)("' inconnue")), err);
    return (void*)"vide|vide";
  }
  lsrc_vargs(i, lsrc_piece(spec, 124, 2), nom, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)"vide|vide";
  }
  ret = (void*)lsrc_piece(spec, 124, 1);
  if ((long)((ret == "MIXTE"))) {
    t = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((Liste*)as)->data[(long)i]], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)(((nom == "abs") && (lsrc_BASE(t) == "complexe")))) {
      lsrc_signaler(lg0, "abs: un nombre est attendu, reçu complexe", err);
      return (void*)"vide|vide";
    }
    if ((long)((lsrc_BASE(t) == "booleen"))) {
      return (void*)"entier|vide";
    }
    return (void*)t;
  }
  if ((long)((ret == "NUM_MAX"))) {
    ta1 = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((Liste*)as)->data[(long)i]], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    ta2 = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((long)(((Liste*)as)->data[(long)i]) + (long)(1))], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    return (void*)lsrc_promote(ta1, ta2);
  }
  return (void*)lsrc_tyb(ret);
  return NULL;
}

void* lsrc_premier_pipe(void* v) {
  return (void*)0;
  return NULL;
}

void* lsrc_check_instr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* vn, void* vt, void* gn, void* gt, void* ln, void* lt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* ass, void* ra, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* bad = NULL;
  void* bq_el = NULL;
  void* td = NULL;
  void* bq_bn = NULL;
  void* nom = NULL;
  void* ex = NULL;
  void* bq_tp = NULL;
  void* e = NULL;
  void* nu = NULL;
  void* bq_six = NULL;
  void* lg0 = NULL;
  void* cible = NULL;
  void* domaine_ok = NULL;
  void* kd = NULL;
  void* b2 = NULL;
  void* bb = NULL;
  void* bq_tatt = NULL;
  void* bq_tb = NULL;
  void* tfin = NULL;
  void* t = NULL;
  void* be = NULL;
  void* bt = NULL;
  void* bq_snom = NULL;
  void* bq_tv = NULL;
  void* bq_numok = NULL;
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)0;
  }
  kd = (void*)((Liste*)ik)->data[(long)i];
  lg0 = (void*)((Liste*)ilg)->data[(long)i];
  if ((long)((kd == "aff"))) {
    t = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((lsrc_BASE(t) == "vide"))) {
      lsrc_signaler(lg0, "Rien à afficher ici", err);
    }
    return (void*)0;
  }
  if ((long)((kd == "lire"))) {
    nom = (void*)((Liste*)ino)->data[(long)i];
    t = (void*)lsrc_env_get(nom, vn, vt);
    if ((long)((t == ""))) {
      lsrc_reserver(nom, lg0, err);
      lsrc_env_put(nom, "entier|vide", vn, vt);
      if ((long)((((Liste*)err)->len == 1))) {
liste_joindre((Liste*)tri, (long)i);
        tri;
liste_joindre((Liste*)trt, (long)"1");
        trt;
      }
    } else {
      bb = (void*)lsrc_BASE(t);
      if ((long)(((((bb != "entier") && (bb != "flottant")) && (bb != "rationnel")) && (bb != "chaine")))) {
        lsrc_signaler(lg0, ((long)(((long)("Ne peut pas lire dans une variable ") + (long)(lsrc_nomty(t)))) + (long)(" (entier/flottant/chaine attendus)")), err);
      } else {
        nu = (void*)"1";
        if ((long)((bb == "rationnel"))) {
          nu = (void*)"2";
        } else {
          if ((long)((bb == "flottant"))) {
            nu = (void*)"3";
          }
        }
liste_joindre((Liste*)tri, (long)i);
        tri;
liste_joindre((Liste*)trt, (long)nu);
        trt;
      }
    }
    return (void*)0;
  }
  if ((long)((kd == "affi"))) {
    t = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((lsrc_BASE(t) == "vide"))) {
      lsrc_signaler(lg0, "Impossible d'affecter une valeur sans type", err);
      return (void*)0;
    }
    nom = (void*)((Liste*)ino)->data[(long)i];
    ex = (void*)lsrc_env_get(nom, vn, vt);
    if ((long)(((((nom == "i") || (nom == "pi")) || (nom == "phi")) || (nom == "e")))) {
      ex = (void*)"";
    }
    cible = (void*)t;
    if ((long)((ex != ""))) {
      cible = (void*)ex;
      be = (void*)lsrc_BASE(ex);
      bt = (void*)lsrc_BASE(t);
      domaine_ok = (void*)1;
      if ((long)(((((be == "valeur") || (bt == "valeur")) || (be == "?")) || (bt == "?")))) {
        domaine_ok = (void*)1;
      } else {
        if ((long)(((bt == "entier") && (be == "rationnel")))) {
          domaine_ok = (void*)1;
        } else {
          if ((long)(((t != ex) && (!(sc_compat(t, ex, fnoms)))))) {
            domaine_ok = (void*)0;
            if ((long)((((lsrc_promote(t, ex) == ex) && lsrc_estnum(t)) && lsrc_estnum(ex)))) {
              domaine_ok = (void*)1;
            }
            if ((long)((domaine_ok == 0))) {
              lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)("'") + (long)(nom))) + (long)("' est "))) + (long)(lsrc_nomty(ex)))) + (long)(", on ne peut pas y stocker du "))) + (long)(lsrc_nomty(t))), err);
              return (void*)0;
            }
          }
        }
      }
    }
    lsrc_reserver(nom, lg0, err);
    lsrc_env_put(nom, cible, vn, vt);
    return (void*)0;
  }
  if ((long)((kd == "echamp"))) {
    bq_tb = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    bq_bn = (void*)lsrc_BASE(bq_tb);
    bq_snom = (void*)bq_bn;
    if ((long)((bq_bn == "pointeur"))) {
      bq_snom = (void*)lsrc_ELTT(bq_tb);
    }
    bq_six = (void*)sc_index(bq_snom, fnoms);
    if ((long)((bq_six == 0))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)(((long)("Affectation du champ '") + (long)(((Liste*)ino)->data[(long)i]))) + (long)("' sur un "))) + (long)(lsrc_nomty(bq_tb)))) + (long)(" : structure attendue")), err);
      return (void*)0;
    }
    bq_tatt = (void*)sc_champ_type(((Liste*)ino)->data[(long)i], bq_six, fparams);
    if ((long)((bq_tatt == ""))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)("Champ '") + (long)(((Liste*)ino)->data[(long)i]))) + (long)("' absent de la structure "))) + (long)(bq_snom)), err);
      return (void*)0;
    }
    bq_tv = (void*)lsrc_check_expr(((Liste*)ie2)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((((!(sc_compat(bq_tv, bq_tatt, fnoms))) && (lsrc_BASE(bq_tv) != "?")) && (lsrc_BASE(bq_tatt) != "?")))) {
      bq_numok = (void*)(lsrc_estnum(bq_tv) && lsrc_estnum(bq_tatt));
      if ((long)((!((bq_numok && (lsrc_promote(bq_tv, bq_tatt) == bq_tatt)))))) {
        lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)(((long)("Champ '") + (long)(((Liste*)ino)->data[(long)i]))) + (long)("' : "))) + (long)(lsrc_nomty(bq_tv)))) + (long)(" reçu, "))) + (long)(lsrc_nomty(bq_tatt)))) + (long)(" attendu")), err);
      }
    }
    return (void*)0;
  }
  if ((long)((kd == "ederef"))) {
    bq_tp = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((lsrc_BASE(bq_tp) != "pointeur"))) {
      lsrc_signaler(lg0, ((long)(((long)("Écriture par déréférencement d'un ") + (long)(lsrc_nomty(bq_tp)))) + (long)(", pointeur attendu")), err);
      return (void*)0;
    }
    bq_el = (void*)lsrc_ELTT(bq_tp);
    if ((long)(sc_est(bq_el, fnoms))) {
      lsrc_signaler(lg0, "Écriture par déréférencement d'un pointeur de structure non supportée", err);
      return (void*)0;
    }
    bq_tv = (void*)lsrc_check_expr(((Liste*)ie2)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    bq_tatt = (void*)((long)(bq_el) + (long)("|vide"));
    if ((long)((((!(sc_compat(bq_tv, bq_tatt, fnoms))) && (lsrc_BASE(bq_tv) != "?")) && (lsrc_BASE(bq_tatt) != "?")))) {
      bq_numok = (void*)(lsrc_estnum(bq_tv) && lsrc_estnum(bq_tatt));
      if ((long)((!((bq_numok && (lsrc_promote(bq_tv, bq_tatt) == bq_tatt)))))) {
        lsrc_signaler(lg0, ((long)(((long)(((long)(((long)("Écriture par déréférencement : ") + (long)(lsrc_nomty(bq_tv)))) + (long)(" reçu, "))) + (long)(lsrc_nomty(bq_tatt)))) + (long)(" attendu")), err);
      }
    }
    return (void*)0;
  }
  if ((long)((kd == "si"))) {
    t = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)(((lsrc_BASE(t) != "booleen") && (lsrc_BASE(t) != "?")))) {
      lsrc_signaler(lg0, ((long)("La condition de si doit être booléenne, trouvé ") + (long)(lsrc_nomty(t))), err);
      return (void*)0;
    }
    lsrc_parcourir(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, ln, lt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
    b2 = (void*)((Liste*)ib2)->data[(long)i];
    if ((long)(((b2 != "") && (((Liste*)err)->len == 1)))) {
      lsrc_parcourir(b2, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, ln, lt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
    }
    return (void*)0;
  }
  if ((long)((kd == "tq"))) {
    t = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)(((lsrc_BASE(t) != "booleen") && (lsrc_BASE(t) != "?")))) {
      lsrc_signaler(lg0, ((long)("La condition de tant_que doit être booléenne, trouvé ") + (long)(lsrc_nomty(t))), err);
      return (void*)0;
    }
    lsrc_parcourir(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, ln, lt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
    return (void*)0;
  }
  if ((long)((kd == "pour"))) {
    nom = (void*)((Liste*)ino)->data[(long)i];
    if ((long)(((lsrc_env_get(nom, vn, vt) != "") || (lsrc_env_get(nom, gn, gt) != "")))) {
      lsrc_signaler(lg0, ((long)(((long)("La variable de boucle '") + (long)(nom))) + (long)("' existe déjà")), err);
      return (void*)0;
    }
    td = (void*)lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    tfin = (void*)lsrc_check_expr(((Liste*)ie2)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((((lsrc_BASE(td) != "entier") && (lsrc_BASE(td) != "?")) || ((lsrc_BASE(tfin) != "entier") && (lsrc_BASE(tfin) != "?"))))) {
      lsrc_signaler(lg0, "pour…de…vers exige des bornes entières", err);
      return (void*)0;
    }
    lsrc_reserver(nom, lg0, err);
    lsrc_env_put(nom, "entier|vide", vn, vt);
    lsrc_parcourir(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, ln, lt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
    return (void*)0;
  }
  if ((long)((kd == "retour"))) {
    if ((long)((ass == 0))) {
      lsrc_signaler(lg0, "'retour' hors de fonction", err);
      return (void*)0;
    }
    e = (void*)((Liste*)ie)->data[(long)i];
    if ((long)((e < 0))) {
      if ((long)((ra != "vide|vide"))) {
        lsrc_signaler(lg0, ((long)("La fonction doit retourner un ") + (long)(lsrc_nomty(ra))), err);
      }
    } else {
      t = (void*)lsrc_check_expr(e, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
      bad = (void*)0;
      if ((long)((lsrc_BASE(ra) == "?"))) {
        bad = (void*)0;
      } else {
        if ((long)((lsrc_BASE(t) == "?"))) {
          bad = (void*)0;
        } else {
          if ((long)(((t != ra) && (!(sc_compat(t, ra, fnoms)))))) {
            if ((long)((!(((lsrc_estnum(t) && lsrc_estnum(ra)) && (lsrc_promote(t, ra) == ra)))))) {
              bad = (void*)1;
            }
          }
        }
      }
      if ((long)((bad == 1))) {
        lsrc_signaler(lg0, ((long)(((long)(((long)("La fonction retourne ") + (long)(lsrc_nomty(t)))) + (long)(", attendu "))) + (long)(lsrc_nomty(ra))), err);
      }
    }
    return (void*)0;
  }
  if ((long)((kd == "expr"))) {
    lsrc_check_expr(((Liste*)ie)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    return (void*)0;
  }
  if ((long)((kd == "bloc"))) {
    lsrc_parcourir(((Liste*)ib1)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, vn, vt, gn, gt, ln, lt, fnoms, fparams, fret, foi, fot, fof, ass, ra, err, tni, tnt, tri, trt);
  }
  return NULL;
}

void* lsrc_parcourir(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* vn, void* vt, void* gn, void* gt, void* ln, void* lt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* ass, void* ra, void* err, void* tni, void* tnt, void* tri, void* trt) {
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
  return (void*)0;
  0;
  return NULL;
}

void* lsrc_flot_txt(void* v, void* zneg) {
  void* af = NULL;
  void* e = NULL;
  void* p = NULL;
  void* m = NULL;
  void* rs = NULL;
  void* dg = NULL;
  void* ok = NULL;
  void* nn = NULL;
  rs = (void*)NULL;
  af = (void*)v;
  if ((long)((af < 0))) {
    af = (void*)((long)(0) - (long)(af));
  }
  if ((long)((af < 10000000000000000))) {
    if ((long)((v == 0))) {
      if ((long)((v == 0))) {
        rs = (void*)"0.0";
        if ((long)(zneg)) {
          rs = (void*)"-0.0";
        }
      } else {
        dg = (void*)NULL;
        e = (void*)((long)(((Liste*)dg)->len) - (long)(1));
        m = (void*)dg;
        ok = (void*)1;
        while ((long)((ok == 1))) {
          nn = (void*)((Liste*)m)->len;
          if ((long)((nn <= 1))) {
            ok = (void*)0;
          } else {
            if ((long)((0 == 48))) {
              m = (void*)NULL;
            } else {
              ok = (void*)0;
            }
          }
        }
        p = (void*)((Liste*)m)->len;
        if ((long)((e < p))) {
          rs = (void*)((long)(dg) + (long)(".0"));
        } else {
          rs = (void*)NULL;
          if ((long)((p > 1))) {
            rs = (void*)((long)(((long)(rs) + (long)("."))) + (long)(0));
          }
          rs = (void*)((long)(rs) + (long)("e+"));
          if ((long)((e < 10))) {
            rs = (void*)((long)(rs) + (long)("0"));
          }
          rs = (void*)((long)(rs) + (long)(0));
        }
        if ((long)((v < 0))) {
          rs = (void*)((long)("-") + (long)(rs));
        }
      }
    }
  }
  return (void*)rs;
  return NULL;
}

void* lsrc_texte_neg(void* t) {
  if ((long)((((Liste*)t)->len == 0))) {
    return (void*)0;
  }
  return (void*)(0 == 45);
  return NULL;
}

void* lsrc_rir_of(void* b) {
  return (void*)"";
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
  void* ar_tp = NULL;
  void* ar_base = NULL;
  void* ar_snom = NULL;
  void* ar_jv = NULL;
  void* ar_ea = NULL;
  void* txt = NULL;
  void* ar_vv = NULL;
  void* un = NULL;
  void* ar_tg = NULL;
  void* nomf = NULL;
  void* tf0 = NULL;
  void* nb = NULL;
  void* ar_ep = NULL;
  void* nom = NULL;
  void* ar_tb = NULL;
  void* ar_six = NULL;
  void* mod = NULL;
  void* enf = NULL;
  void* ar_c = NULL;
  void* sa = NULL;
  void* ar_eb = NULL;
  void* e = NULL;
  void* j = NULL;
  void* ed = NULL;
  void* ar_taille = NULL;
  void* ar_acc = NULL;
  void* ar_nb = NULL;
  void* ar_el = NULL;
  void* vue = NULL;
  void* ar_td = NULL;
  void* op0 = NULL;
  void* ar_d = NULL;
  void* ar_jn = NULL;
  void* ar_en = NULL;
  void* fl = NULL;
  void* kd = NULL;
  void* ar_sa = NULL;
  void* ar_off = NULL;
  void* ar_j = NULL;
  vue = (void*)lsrc_entree(i, foi, fot, fof);
  kd = (void*)((Liste*)k)->data[(long)i];
  op0 = (void*)((Liste*)tx)->data[(long)i];
  txt = (void*)((Liste*)tx)->data[(long)i];
  if ((long)(((((vue != "0") && (kd == "uni")) && (op0 == "-")) && (lsrc_vue_flag(vue) == "1")))) {
    un = (void*)lsrc_vue_texte(vue);
    if ((long)(((((Liste*)un)->len > 0) && (0 == 45)))) {
      return (void*)((long)(((long)("(f ") + (long)(un))) + (long)(")"));
    }
    return (void*)((long)(((long)("(f -") + (long)(un))) + (long)(")"));
  }
  if ((long)(((((vue != "0") && (kd == "uni")) && (op0 == "-")) && (lsrc_vue_flag(vue) == "")))) {
    un = (void*)lsrc_vue_texte(vue);
    if ((long)(((((Liste*)un)->len > 0) && (0 == 45)))) {
      return (void*)((long)(((long)("(n -") + (long)(un))) + (long)(")"));
    }
    return (void*)((long)(((long)("(n ") + (long)(un))) + (long)(")"));
  }
  if ((long)((vue != "0"))) {
    txt = (void*)lsrc_vue_texte(vue);
    fl = (void*)lsrc_vue_flag(vue);
    kd = (void*)"lit";
    op0 = (void*)"";
    tf0 = (void*)fl;
    if ((long)((fl == "1"))) {
      return (void*)((long)(((long)("(f ") + (long)(txt))) + (long)(")"));
    }
    if ((long)(lsrc_contient_barre(txt))) {
      return (void*)((long)(((long)("(f ") + (long)(txt))) + (long)(")"));
    }
    return (void*)((long)(((long)("(n ") + (long)(txt))) + (long)(")"));
  }
  if ((long)((kd == "lit"))) {
    if ((long)((((Liste*)tf)->data[(long)i] == "1"))) {
      return (void*)((long)(((long)("(f ") + (long)(txt))) + (long)(")"));
    }
    if ((long)(lsrc_contient_barre(txt))) {
      return (void*)((long)(((long)("(f ") + (long)(txt))) + (long)(")"));
    }
    return (void*)((long)(((long)("(n ") + (long)(txt))) + (long)(")"));
  }
  if ((long)((kd == "ch"))) {
    return (void*)((long)(((long)("(s \\\"") + (long)(lsrc_ast_echapper(txt)))) + (long)("\\\")"));
  }
  if ((long)((kd == "cvto_refus"))) {
    return (void*)((long)(((long)("(s \\\"") + (long)(lsrc_ast_echapper(((long)("ERREUR cvto: ") + (long)(txt)))))) + (long)("\\\")"));
  }
  if ((long)((kd == "cvto"))) {
    enf = (void*)lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    if ((long)(((((txt == "entier") || (txt == "flottant")) || (txt == "chaine")) || (txt == "partie_entiere")))) {
      return (void*)((long)(((long)(((long)(((long)("(app ") + (long)(txt))) + (long)(" "))) + (long)(enf))) + (long)(")"));
    }
    return (void*)enf;
  }
  if ((long)((kd == "c"))) {
    return (void*)((long)(((long)("(c ") + (long)(txt))) + (long)(")"));
  }
  if ((long)((kd == "bol"))) {
    if ((long)((txt == "1"))) {
      return (void*)"(b vraie)";
    }
    return (void*)"(b faux)";
  }
  if ((long)((kd == "v"))) {
    return (void*)((long)(((long)("(v ") + (long)(txt))) + (long)(")"));
  }
  if ((long)((kd == "idx"))) {
    return (void*)((long)(((long)(((long)(((long)("(idx ") + (long)(lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)))) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)))) + (long)(")"));
  }
  if ((long)((kd == "strct"))) {
    ar_sa = (void*)((Liste*)as)->data[(long)i];
    ar_nb = (void*)((Liste*)ac)->data[(long)i];
    ar_six = (void*)sc_index(txt, fnoms);
    ar_acc = (void*)((long)(((long)("(app tas_allouer (n ") + (long)(0))) + (long)("))"));
    ar_j = (void*)0;
    while ((long)((ar_j < ar_nb))) {
      ar_jn = (void*)((Liste*)al)->data[(long)((long)(ar_sa) + (long)(ar_j))];
      ar_jv = (void*)((Liste*)al)->data[(long)((long)(((long)(ar_sa) + (long)(ar_j))) + (long)(1))];
      ar_off = (void*)sc_champ_off(((Liste*)tx)->data[(long)ar_jn], ar_six, fparams);
      if ((long)((ar_off < 0))) {
        ar_off = (void*)0;
      }
      ar_vv = (void*)lsrc_em_ast_expr(ar_jv, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
      ar_acc = (void*)((long)(((long)(((long)(((long)(((long)(((long)("(app tas_case_ecrire ") + (long)(ar_acc))) + (long)(" (n "))) + (long)(0))) + (long)(") "))) + (long)(ar_vv))) + (long)(")"));
      ar_j = (void*)((long)(ar_j) + (long)(2));
    }
    return (void*)ar_acc;
  }
  if ((long)((kd == "champ"))) {
    ar_base = (void*)((Liste*)a)->data[(long)i];
    ar_tb = (void*)lsrc_own(ar_base, k, tx, tf, foi, fot, fof, tni, tnt);
    ar_snom = (void*)lsrc_BASE(ar_tb);
    if ((long)((ar_snom == "pointeur"))) {
      ar_snom = (void*)lsrc_ELTT(ar_tb);
    }
    ar_six = (void*)sc_index(ar_snom, fnoms);
    ar_off = (void*)sc_champ_off(txt, ar_six, fparams);
    if ((long)((ar_off < 0))) {
      ar_off = (void*)0;
    }
    ar_eb = (void*)lsrc_em_ast_expr(ar_base, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    return (void*)((long)(((long)(((long)(((long)("(app tas_case_lire ") + (long)(ar_eb))) + (long)(" (n "))) + (long)(0))) + (long)("))"));
  }
  if ((long)((kd == "deref"))) {
    ar_ep = (void*)lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    return (void*)((long)(((long)("(app tas_lire ") + (long)(ar_ep))) + (long)(")"));
  }
  if ((long)((kd == "adr"))) {
    ar_c = (void*)((Liste*)a)->data[(long)i];
    if ((long)((((Liste*)k)->data[(long)ar_c] == "champ"))) {
      ar_base = (void*)((Liste*)a)->data[(long)ar_c];
      ar_tb = (void*)lsrc_own(ar_base, k, tx, tf, foi, fot, fof, tni, tnt);
      ar_snom = (void*)lsrc_BASE(ar_tb);
      if ((long)((ar_snom == "pointeur"))) {
        ar_snom = (void*)lsrc_ELTT(ar_tb);
      }
      ar_six = (void*)sc_index(ar_snom, fnoms);
      ar_off = (void*)sc_champ_off(((Liste*)tx)->data[(long)ar_c], ar_six, fparams);
      ar_eb = (void*)lsrc_em_ast_expr(ar_base, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
      if ((long)((ar_off <= 0))) {
        return (void*)ar_eb;
      }
      return (void*)((long)(((long)(((long)(((long)("(bin + ") + (long)(ar_eb))) + (long)(" (n "))) + (long)(0))) + (long)("))"));
    }
    return (void*)lsrc_em_ast_expr(ar_c, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
  }
  if ((long)(((kd == "bin") && ((op0 == "+") || (op0 == "-"))))) {
    ar_tg = (void*)lsrc_own(((Liste*)a)->data[(long)i], k, tx, tf, foi, fot, fof, tni, tnt);
    ar_td = (void*)lsrc_own(((Liste*)b)->data[(long)i], k, tx, tf, foi, fot, fof, tni, tnt);
    if ((long)(((lsrc_BASE(ar_tg) == "pointeur") || (lsrc_BASE(ar_td) == "pointeur")))) {
      ar_tp = (void*)ar_tg;
      if ((long)((lsrc_BASE(ar_tg) != "pointeur"))) {
        ar_tp = (void*)ar_td;
      }
      ar_el = (void*)lsrc_ELTT(ar_tp);
      ar_six = (void*)sc_index(ar_el, fnoms);
      ar_taille = (void*)1;
      if ((long)((ar_six > 0))) {
        ar_taille = (void*)sc_taille(ar_six, fparams);
      }
      ar_ea = (void*)lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
      ar_eb = (void*)lsrc_em_ast_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
      if ((long)((((op0 == "-") && (lsrc_BASE(ar_tg) == "pointeur")) && (lsrc_BASE(ar_td) == "pointeur")))) {
        ar_d = (void*)((long)(((long)(((long)(((long)("(bin - ") + (long)(ar_ea))) + (long)(" "))) + (long)(ar_eb))) + (long)(")"));
        if ((long)((ar_taille > 1))) {
          ar_d = (void*)((long)(((long)(((long)(((long)("(bin div ") + (long)(ar_d))) + (long)(" (n "))) + (long)(0))) + (long)("))"));
        }
        return (void*)ar_d;
      }
      ar_ep = (void*)ar_ea;
      ar_en = (void*)ar_eb;
      if ((long)((lsrc_BASE(ar_tg) != "pointeur"))) {
        ar_ep = (void*)ar_eb;
        ar_en = (void*)ar_ea;
      }
      if ((long)((ar_taille > 1))) {
        ar_en = (void*)((long)(((long)(((long)(((long)("(bin * ") + (long)(ar_en))) + (long)(" (n "))) + (long)(0))) + (long)("))"));
      }
      return (void*)((long)(((long)(((long)(((long)(((long)(((long)("(bin ") + (long)(op0))) + (long)(" "))) + (long)(ar_ep))) + (long)(" "))) + (long)(ar_en))) + (long)(")"));
    }
  }
  if ((long)((kd == "bin"))) {
    return (void*)((long)(((long)(((long)(((long)(((long)(((long)("(bin ") + (long)(op0))) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)))) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)))) + (long)(")"));
  }
  if ((long)((kd == "uni"))) {
    return (void*)((long)(((long)(((long)(((long)("(uni ") + (long)(op0))) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)))) + (long)(")"));
  }
  if ((long)(((((((kd == "fac") || (kd == "prim")) || (kd == "term")) || (kd == "super")) || (kd == "sfact")) || (kd == "mfact")))) {
    nomf = (void*)"fact";
    if ((long)((kd == "prim"))) {
      nomf = (void*)"prim";
    }
    if ((long)((kd == "term"))) {
      nomf = (void*)"term";
    }
    if ((long)((kd == "super"))) {
      nomf = (void*)"super";
    }
    if ((long)((kd == "sfact"))) {
      nomf = (void*)"sfact";
    }
    enf = (void*)lsrc_em_ast_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    if ((long)((kd == "mfact"))) {
      return (void*)((long)(((long)(((long)(((long)("(mfact ") + (long)(txt))) + (long)(" "))) + (long)(enf))) + (long)(")"));
    }
    return (void*)((long)(((long)(((long)(((long)("(") + (long)(nomf))) + (long)(" "))) + (long)(enf))) + (long)(")"));
  }
  if ((long)((kd == "lstvide"))) {
    return (void*)((long)(((long)("(lstvide ") + (long)(txt))) + (long)(")"));
  }
  if ((long)((kd == "lst"))) {
    e = (void*)"(lst";
    sa = (void*)((Liste*)as)->data[(long)i];
    nb = (void*)((Liste*)ac)->data[(long)i];
    j = (void*)0;
    while ((long)((j < nb))) {
      e = (void*)((long)(((long)(e) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)));
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)((long)(e) + (long)(")"));
  }
  if ((long)((kd == "app"))) {
    if ((long)((txt == "$"))) {
      ed = (void*)((long)("(app ") + (long)(lsrc_em_ast_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)));
      sa = (void*)((Liste*)as)->data[(long)i];
      nb = (void*)((Liste*)ac)->data[(long)i];
      j = (void*)0;
      while ((long)((j < nb))) {
        ed = (void*)((long)(((long)(ed) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)));
        j = (void*)((long)(j) + (long)(1));
      }
      return (void*)((long)(ed) + (long)(")"));
    }
    mod = (void*)lsrc_eclate_mod(txt);
    nom = (void*)lsrc_eclate_nom(txt);
    e = (void*)"(app ";
    if ((long)((mod != ""))) {
      e = (void*)((long)(((long)(e) + (long)(mod))) + (long)("::"));
    }
    e = (void*)((long)(e) + (long)(nom));
    sa = (void*)((Liste*)as)->data[(long)i];
    nb = (void*)((Liste*)ac)->data[(long)i];
    j = (void*)0;
    while ((long)((j < nb))) {
      e = (void*)((long)(((long)(e) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)));
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)((long)(e) + (long)(")"));
  }
  return (void*)"(v ?)";
  return NULL;
}

void* lsrc_ast_echapper(void* s) {
  void* j = NULL;
  void* n = NULL;
  void* c = NULL;
  void* o = NULL;
  o = (void*)"";
  j = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((j < n))) {
    c = (void*)NULL;
    if ((long)((c == 92))) {
      o = (void*)((long)(o) + (long)("\\\\\\\\"));
    } else {
      if ((long)((c == 34))) {
        o = (void*)((long)(o) + (long)("\\\\\\\""));
      } else {
        if ((long)((c == 10))) {
          o = (void*)((long)(o) + (long)("\\\\n"));
        } else {
          if ((long)((c == 13))) {
            o = (void*)((long)(o) + (long)("\\\\r"));
          } else {
            if ((long)((c == 9))) {
              o = (void*)((long)(o) + (long)("\\\\t"));
            } else {
              o = (void*)((long)(o) + (long)(((Liste*)s)->data[(long)j]));
            }
          }
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)o;
  return NULL;
}

void* lsrc_slot_index(void* slnom, void* sln) {
  void* sixj = NULL;
  void* sixn = NULL;
  sixn = (void*)((Liste*)sln)->len;
  sixj = (void*)1;
  while ((long)((sixj < sixn))) {
    if ((long)((((Liste*)sln)->data[(long)sixj] == slnom))) {
      return (void*)((long)(sixj) - (long)(1));
    }
    sixj = (void*)((long)(sixj) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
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
  return (void*)0;
  return NULL;
}

void* lsrc_flot_neg_texte(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_flot_texte_exact(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_vers_flottant(void* t) {
  void* expo = NULL;
  void* pt = NULL;
  void* nd = NULL;
  void* e = NULL;
  void* j = NULL;
  void* n = NULL;
  void* digits = NULL;
  void* signe = NULL;
  void* i = NULL;
  void* neg = NULL;
  void* dec = NULL;
  void* res = NULL;
  void* lm = NULL;
  void* mant = NULL;
  void* s = NULL;
  void* z = NULL;
  void* u = NULL;
  if ((long)((!(lsrc_contient(t, "/"))))) {
    return (void*)lsrc_flot_texte_exact(t);
  }
  neg = (void*)0;
  if ((long)(((((Liste*)t)->len > 0) && (0 == 45)))) {
    neg = (void*)1;
  }
  s = (void*)NULL;
  u = (void*)s;
  signe = (void*)"";
  if ((long)(((((Liste*)u)->len > 0) && (0 == 45)))) {
    signe = (void*)"-";
    u = (void*)NULL;
  }
  n = (void*)((Liste*)u)->len;
  e = (void*)((long)(0) - (long)(1));
  i = (void*)0;
  while ((long)((i < n))) {
    if ((long)((0 == 101))) {
      e = (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((e < 0))) {
    if ((long)((neg && (u == "0")))) {
      return (void*)"-0";
    }
    return (void*)s;
  }
  mant = (void*)NULL;
  expo = (void*)NULL;
  digits = (void*)"";
  dec = (void*)((long)(0) - (long)(1));
  j = (void*)0;
  lm = (void*)((Liste*)mant)->len;
  while ((long)((j < lm))) {
    if ((long)((0 == 46))) {
      dec = (void*)((Liste*)digits)->len;
    } else {
      digits = (void*)((long)(digits) + (long)(((Liste*)mant)->data[(long)j]));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((dec < 0))) {
    dec = (void*)((Liste*)digits)->len;
  }
  pt = (void*)((long)(dec) + (long)(expo));
  nd = (void*)((Liste*)digits)->len;
  res = (void*)"";
  if ((long)((pt <= 0))) {
    res = (void*)"0.";
    z = (void*)0;
    while ((long)(((long)((z < 0)) - (long)(pt)))) {
      res = (void*)((long)(res) + (long)("0"));
      z = (void*)((long)(z) + (long)(1));
    }
    res = (void*)((long)(res) + (long)(digits));
  } else {
    if ((long)((pt >= nd))) {
      res = (void*)digits;
      z = (void*)0;
      while ((long)(((long)((z < pt)) - (long)(nd)))) {
        res = (void*)((long)(res) + (long)("0"));
        z = (void*)((long)(z) + (long)(1));
      }
    } else {
      res = (void*)((long)(((long)(0) + (long)("."))) + (long)(0));
    }
  }
  return (void*)((long)(signe) + (long)(res));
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
  void* labels = NULL;
  void* out = NULL;
  void* ch = NULL;
  void* cibles = NULL;
  void* res = NULL;
  void* u = NULL;
  void* z = NULL;
  void* tab = NULL;
Liste* tmp6 = liste_new(1);
tmp6->data[0] = (long)"";
  res = (void*)tmp6;
Liste* tmp7 = liste_new(1);
tmp7->data[0] = (long)"";
  labels = (void*)tmp7;
Liste* tmp8 = liste_new(1);
tmp8->data[0] = (long)0;
  cibles = (void*)tmp8;
  u = (void*)1;
  while ((long)((u < ((Liste*)ops)->len))) {
    ch = (void*)((Liste*)ops)->data[(long)u];
    if ((long)(((((Liste*)ch)->len > 0) && (0 == 64)))) {
liste_joindre((Liste*)labels, (long)0);
      labels;
liste_joindre((Liste*)cibles, (long)((long)(((Liste*)res)->len) - (long)(1)));
      cibles;
    } else {
liste_joindre((Liste*)res, (long)ch);
      res;
    }
    u = (void*)((long)(u) + (long)(1));
  }
Liste* tmp9 = liste_new(1);
tmp9->data[0] = (long)"";
  out = (void*)tmp9;
Table* tmp10 = table_new();
  tab = (void*)tmp10;
  z = (void*)1;
  while ((long)((z < ((Liste*)labels)->len))) {
table_inserer((Table*)tab, (const char*)((Liste*)labels)->data[(long)z], (long)((Liste*)cibles)->data[(long)z]);
    tab;
    z = (void*)((long)(z) + (long)(1));
  }
  u = (void*)1;
  while ((long)((u < ((Liste*)res)->len))) {
    ch = (void*)lsrc_rir_patch_op(((Liste*)res)->data[(long)u], u, labels, cibles, tab);
liste_joindre((Liste*)out, (long)ch);
    out;
    u = (void*)((long)(u) + (long)(1));
  }
  return (void*)out;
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
  void* n = NULL;
  void* m = NULL;
  void* i = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)sub)->len;
  i = (void*)0;
  while ((long)((((long)(i) + (long)(m)) <= n))) {
    if ((long)((0 == sub))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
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
  void* topg_p = NULL;
  void* nx = NULL;
  void* ilg = NULL;
  void* sym = NULL;
  void* fret = NULL;
  void* as = NULL;
  void* topg = NULL;
  void* fnoms = NULL;
  void* ps = NULL;
  void* fxw = NULL;
  void* point_ok = NULL;
  void* ent = NULL;
  void* tni = NULL;
  void* gchb = NULL;
  void* fcorps = NULL;
  void* lsrc_marks = NULL;
  void* blocs = NULL;
  void* ie = NULL;
  void* tni2 = NULL;
  void* u = NULL;
  void* lsrc_strmap = NULL;
  void* gix = NULL;
  void* lsrc_sec_lo = NULL;
  void* lsrc_fngen = NULL;
  void* fligne = NULL;
  void* j = NULL;
  void* ordre = NULL;
  void* pp = NULL;
  void* gw = NULL;
  void* N = NULL;
  void* bb = NULL;
  void* apres = NULL;
  void* np = NULL;
  void* fxg = NULL;
  void* p = NULL;
  void* debut = NULL;
  void* ok = NULL;
  void* okq = NULL;
  void* lsrc_fnmap2 = NULL;
  void* trt2 = NULL;
  void* ouvre_si = NULL;
  void* txt = NULL;
  void* k = NULL;
  void* tx = NULL;
  void* al = NULL;
  void* fxk = NULL;
  void* fxnom = NULL;
  void* fxcle = NULL;
  void* lnr = NULL;
  void* mil = NULL;
  void* est_debut = NULL;
  void* nn = NULL;
  void* ac = NULL;
  void* q = NULL;
  void* ik = NULL;
  void* fparams = NULL;
  void* a = NULL;
  void* gl = NULL;
  void* ix = NULL;
  void* dll = NULL;
  void* dernier = NULL;
  void* fxn = NULL;
  void* suiv = NULL;
  void* w = NULL;
  void* t = NULL;
  void* flott = NULL;
  void* ib2 = NULL;
  void* bd = NULL;
  void* pt = NULL;
  void* connus = NULL;
  void* gwl = NULL;
  void* buf = NULL;
  void* glt = NULL;
  void* lct0 = NULL;
  void* gcur = NULL;
  void* lc = NULL;
  void* outl = NULL;
  void* larg = NULL;
  void* est_var = NULL;
  void* suit_paren = NULL;
  void* tnt = NULL;
  void* lsrc_fnmap = NULL;
  void* topb = NULL;
  void* r = NULL;
  void* foi = NULL;
  void* cc = NULL;
  void* nu = NULL;
  void* fot = NULL;
  void* lsrc_sec_hi = NULL;
  void* cles = NULL;
  void* genre = NULL;
  void* err2 = NULL;
  void* topb_p = NULL;
  void* lc0 = NULL;
  void* tri = NULL;
  void* dst_i = NULL;
  void* src_i = NULL;
  void* gq = NULL;
  void* ino = NULL;
  void* err = NULL;
  void* src = NULL;
  void* fin = NULL;
  void* tnt2 = NULL;
  void* son = NULL;
  void* x = NULL;
  void* gn2 = NULL;
  void* tf = NULL;
  void* gen = NULL;
  void* bf = NULL;
  void* fext = NULL;
  void* fof = NULL;
  void* dl = NULL;
  void* ib1 = NULL;
  void* b = NULL;
  void* lct = NULL;
  void* dollar = NULL;
  void* c = NULL;
  void* trt = NULL;
  void* i = NULL;
  void* lg = NULL;
  void* ie2 = NULL;
  void* pchar = NULL;
  void* gp = NULL;
  void* tri2 = NULL;
  void* gln = NULL;
  void* pn = NULL;
Liste* tmp11 = liste_new(1);
tmp11->data[0] = (long)"";
  err = (void*)tmp11;
Liste* tmp12 = liste_new(1);
tmp12->data[0] = (long)"";
  src = (void*)lsrc_ls_charger(chemin, chemin, noms, sources, tmp12, 0, err);
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)((long)("ERR|") + (long)(((Liste*)err)->data[(long)1]));
  }
  N = (void*)((Liste*)src)->len;
  N = (void*)((Liste*)src)->len;
Liste* tmp13 = liste_new(1);
tmp13->data[0] = (long)"";
  gen = (void*)tmp13;
Liste* tmp14 = liste_new(1);
tmp14->data[0] = (long)"";
  x = (void*)tmp14;
Liste* tmp15 = liste_new(1);
tmp15->data[0] = (long)0;
  gl = (void*)tmp15;
  i = (void*)0;
  suiv = (void*)((long)(0) - (long)(1));
  c = (void*)0;
  cc = (void*)0;
  ok = (void*)1;
  t = (void*)"";
  nx = (void*)0;
  q = (void*)0;
  buf = (void*)"";
  txt = (void*)"";
  nu = (void*)"";
  dollar = (void*)0;
  flott = (void*)0;
  point_ok = (void*)0;
  lnr = (void*)1;
Table* tmp16 = table_new();
  cles = (void*)tmp16;
table_inserer((Table*)cles, (const char*)"fn", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"retour", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"si", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"sinon", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"tant_que", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"pour", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"de", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"vers", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"vrai", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"faux", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"et", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"ou", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"non", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"div", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"entier", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"rationnel", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"flottant", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"booleen", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"chaine", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"liste", (long)1);
  cles;
table_inserer((Table*)cles, (const char*)"table", (long)1);
  cles;
Liste* tmp17 = liste_new(1);
tmp17->data[0] = (long)"";
  blocs = (void*)tmp17;
  bd = (void*)0;
  while ((long)((bd < N))) {
    bf = (void*)((long)(bd) + (long)(128));
    if ((long)((bf > N))) {
      bf = (void*)N;
    }
liste_joindre((Liste*)blocs, (long)0);
    blocs;
    bd = (void*)bf;
  }
  dernier = (void*)"debut";
  while ((long)((i < N))) {
    c = (void*)NULL;
    suiv = (void*)((long)(0) - (long)(1));
    if ((long)((((long)(i) + (long)(1)) < N))) {
      suiv = (void*)NULL;
    }
    pchar = (void*)10;
    if ((long)((i > 0))) {
      pchar = (void*)NULL;
    }
    apres = (void*)0;
    if ((long)((((((((((((((dernier == "nombre") || (dernier == "flottant")) || (dernier == "chaine")) || (dernier == "ident")) || (dernier == "mot")) || (dernier == "rparen")) || (dernier == "rbracket")) || (dernier == "multifacto")) || (dernier == "diese")) || (dernier == "terminal")) || (dernier == "superfacto")) || (dernier == "chapeau")) || (dernier == "deuxpts")))) {
      apres = (void*)1;
    }
    if ((long)(((((c == 32) || (c == 9)) || (c == 13)) || (c == 10)))) {
      if ((long)((c == 10))) {
        lnr = (void*)((long)(lnr) + (long)(1));
      }
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)((((c == 37) && (suiv == 37)) && ((i == 0) || (pchar == 10))))) {
        ok = (void*)1;
        while ((long)((ok == 1))) {
          if ((long)((i >= N))) {
            ok = (void*)0;
          } else {
            if ((long)((0 == 10))) {
              ok = (void*)0;
            } else {
              i = (void*)((long)(i) + (long)(1));
            }
          }
        }
      } else {
        if ((long)((c == 35))) {
          if ((long)(((((((apres == 1) && (i > 0)) && (pchar != 32)) && (pchar != 9)) && (pchar != 13)) && (pchar != 10)))) {
liste_joindre((Liste*)gen, (long)"diese");
            gen;
liste_joindre((Liste*)x, (long)"#");
            x;
liste_joindre((Liste*)gl, (long)lnr);
            gl;
            i = (void*)((long)(i) + (long)(1));
            dernier = (void*)"diese";
          } else {
            ok = (void*)1;
            while ((long)((ok == 1))) {
              if ((long)((i >= N))) {
                ok = (void*)0;
              } else {
                if ((long)((0 == 10))) {
                  ok = (void*)0;
                } else {
                  i = (void*)((long)(i) + (long)(1));
                }
              }
            }
          }
        } else {
          if ((long)(((c == 47) && (suiv == 47)))) {
            ok = (void*)1;
            while ((long)((ok == 1))) {
              if ((long)((i >= N))) {
                ok = (void*)0;
              } else {
                if ((long)((0 == 10))) {
                  ok = (void*)0;
                } else {
                  i = (void*)((long)(i) + (long)(1));
                }
              }
            }
          } else {
            if ((long)((c == 33))) {
              if ((long)((apres == 0))) {
liste_joindre((Liste*)gen, (long)"sfact");
                gen;
liste_joindre((Liste*)x, (long)"!");
                x;
liste_joindre((Liste*)gl, (long)lnr);
                gl;
                i = (void*)((long)(i) + (long)(1));
                dernier = (void*)"sfact";
              } else {
                if ((long)((suiv == 61))) {
liste_joindre((Liste*)gen, (long)"!=");
                  gen;
liste_joindre((Liste*)x, (long)"!=");
                  x;
liste_joindre((Liste*)gl, (long)lnr);
                  gl;
                  i = (void*)((long)(i) + (long)(2));
                  dernier = (void*)"autre";
                } else {
                  txt = (void*)"";
                  ok = (void*)1;
                  while ((long)((ok == 1))) {
                    if ((long)((i >= N))) {
                      ok = (void*)0;
                    } else {
                      if ((long)(((0 == 33) && (!(((((long)(i) + (long)(1)) < N) && (0 == 61))))))) {
                        txt = (void*)((long)(txt) + (long)("!"));
                        i = (void*)((long)(i) + (long)(1));
                      } else {
                        ok = (void*)0;
                      }
                    }
                  }
liste_joindre((Liste*)gen, (long)"multifacto");
                  gen;
liste_joindre((Liste*)x, (long)txt);
                  x;
liste_joindre((Liste*)gl, (long)lnr);
                  gl;
                  dernier = (void*)"multifacto";
                }
              }
            } else {
              if ((long)((c == 63))) {
                if ((long)((suiv == 61))) {
liste_joindre((Liste*)gen, (long)"≈");
                  gen;
liste_joindre((Liste*)x, (long)"?=");
                  x;
liste_joindre((Liste*)gl, (long)lnr);
                  gl;
                  i = (void*)((long)(i) + (long)(2));
                  dernier = (void*)"autre";
                } else {
                  est_debut = (void*)0;
                  if ((long)(((((pchar == 10) || (pchar == 59)) || (pchar == 62)) || (i == 0)))) {
                    est_debut = (void*)1;
                  }
                  j = (void*)((long)(i) + (long)(1));
                  okq = (void*)1;
                  while ((long)((okq == 1))) {
                    if ((long)((j >= N))) {
                      okq = (void*)0;
                    } else {
                      if ((long)((((0 == 32) || (0 == 9)) || (0 == 13)))) {
                        j = (void*)((long)(j) + (long)(1));
                      } else {
                        okq = (void*)0;
                      }
                    }
                  }
                  suit_paren = (void*)0;
                  if ((long)(((j < N) && (0 == 40)))) {
                    suit_paren = (void*)1;
                  }
                  ouvre_si = (void*)0;
                  if ((long)(((est_debut == 1) && (suit_paren == 1)))) {
                    ouvre_si = (void*)1;
                  }
                  if ((long)((ouvre_si == 0))) {
liste_joindre((Liste*)gen, (long)"terminal");
                    gen;
liste_joindre((Liste*)x, (long)"?");
                    x;
                  } else {
liste_joindre((Liste*)gen, (long)"?");
                    gen;
liste_joindre((Liste*)x, (long)"?");
                    x;
                  }
liste_joindre((Liste*)gl, (long)lnr);
                  gl;
                  i = (void*)((long)(i) + (long)(1));
                  dernier = (void*)"autre";
                }
              } else {
                if ((long)(((c == 34) || (c == 39)))) {
                  q = (void*)c;
                  dl = (void*)lnr;
                  i = (void*)((long)(i) + (long)(1));
                  buf = (void*)"";
                  ok = (void*)1;
                  while ((long)((ok == 1))) {
                    if ((long)((i >= N))) {
                      ok = (void*)0;
                    } else {
                      cc = (void*)NULL;
                      if ((long)((cc == 92))) {
                        if ((long)((((long)(i) + (long)(1)) >= N))) {
                          ok = (void*)0;
                        } else {
                          nx = (void*)NULL;
                          if ((long)((nx == 110))) {
                            buf = (void*)((long)(buf) + (long)("\\n"));
                          } else {
                            if ((long)((nx == 116))) {
                              buf = (void*)((long)(buf) + (long)("\\t"));
                            } else {
                              if ((long)((((nx == 92) || (nx == 34)) || (nx == 39)))) {
                                buf = (void*)((long)(buf) + (long)(0));
                              } else {
                                buf = (void*)((long)(((long)(buf) + (long)("\\\\"))) + (long)(0));
                              }
                            }
                          }
                          i = (void*)((long)(i) + (long)(2));
                        }
                      } else {
                        if ((long)((cc == q))) {
                          i = (void*)((long)(i) + (long)(1));
                          ok = (void*)0;
                        } else {
                          if ((long)((cc == 10))) {
                            lnr = (void*)((long)(lnr) + (long)(1));
                          }
                          buf = (void*)((long)(buf) + (long)(lsrc_bch(blocs, i)));
                          i = (void*)((long)(i) + (long)(1));
                        }
                      }
                    }
                  }
liste_joindre((Liste*)gen, (long)"chaine");
                  gen;
liste_joindre((Liste*)x, (long)buf);
                  x;
liste_joindre((Liste*)gl, (long)dl);
                  gl;
                  dernier = (void*)"chaine";
                } else {
                  if ((long)(lsrc_est_chiffre(c))) {
                    txt = (void*)"";
                    flott = (void*)0;
                    ok = (void*)1;
                    while ((long)((ok == 1))) {
                      if ((long)((i >= N))) {
                        ok = (void*)0;
                      } else {
                        if ((long)(lsrc_est_chiffre(NULL))) {
                          txt = (void*)((long)(txt) + (long)(lsrc_bch(blocs, i)));
                          i = (void*)((long)(i) + (long)(1));
                        } else {
                          ok = (void*)0;
                        }
                      }
                    }
                    point_ok = (void*)0;
                    if ((long)((i < N))) {
                      if ((long)((((long)(i) + (long)(1)) < N))) {
                        if ((long)(((0 == 46) && lsrc_est_chiffre(NULL)))) {
                          point_ok = (void*)1;
                        }
                      }
                    }
                    if ((long)((point_ok == 1))) {
                      flott = (void*)1;
                      txt = (void*)((long)(txt) + (long)("."));
                      i = (void*)((long)(i) + (long)(1));
                      ok = (void*)1;
                      while ((long)((ok == 1))) {
                        if ((long)((i >= N))) {
                          ok = (void*)0;
                        } else {
                          if ((long)(lsrc_est_chiffre(NULL))) {
                            txt = (void*)((long)(txt) + (long)(lsrc_bch(blocs, i)));
                            i = (void*)((long)(i) + (long)(1));
                          } else {
                            ok = (void*)0;
                          }
                        }
                      }
                    }
                    if ((long)((flott == 1))) {
liste_joindre((Liste*)gen, (long)"flottant");
                      gen;
                      dernier = (void*)"flottant";
                    } else {
liste_joindre((Liste*)gen, (long)"nombre");
                      gen;
                      dernier = (void*)"nombre";
                    }
liste_joindre((Liste*)x, (long)txt);
                    x;
liste_joindre((Liste*)gl, (long)lnr);
                    gl;
                  } else {
                    if ((long)((c == 960))) {
liste_joindre((Liste*)gen, (long)"mot");
                      gen;
liste_joindre((Liste*)x, (long)"π");
                      x;
liste_joindre((Liste*)gl, (long)lnr);
                      gl;
                      i = (void*)((long)(i) + (long)(1));
                      dernier = (void*)"mot";
                    } else {
                      if ((long)((c == 966))) {
liste_joindre((Liste*)gen, (long)"mot");
                        gen;
liste_joindre((Liste*)x, (long)"φ");
                        x;
liste_joindre((Liste*)gl, (long)lnr);
                        gl;
                        i = (void*)((long)(i) + (long)(1));
                        dernier = (void*)"mot";
                      } else {
                        if ((long)((c == 36))) {
                          est_var = (void*)0;
                          if ((long)(((suiv != ((long)(0) - (long)(1))) && lsrc_est_lettre(suiv)))) {
                            est_var = (void*)1;
                          }
                          if ((long)((est_var == 0))) {
liste_joindre((Liste*)gen, (long)"superfacto");
                            gen;
liste_joindre((Liste*)x, (long)"$");
                            x;
liste_joindre((Liste*)gl, (long)lnr);
                            gl;
                            i = (void*)((long)(i) + (long)(1));
                            dernier = (void*)"superfacto";
                          } else {
                            i = (void*)((long)(i) + (long)(1));
                            nu = (void*)"";
                            ok = (void*)1;
                            while ((long)((ok == 1))) {
                              if ((long)((i >= N))) {
                                ok = (void*)0;
                              } else {
                                if ((long)(lsrc_est_suite(NULL))) {
                                  nu = (void*)((long)(nu) + (long)(lsrc_bch(blocs, i)));
                                  i = (void*)((long)(i) + (long)(1));
                                } else {
                                  ok = (void*)0;
                                }
                              }
                            }
liste_joindre((Liste*)gen, (long)"var");
                            gen;
liste_joindre((Liste*)x, (long)nu);
                            x;
liste_joindre((Liste*)gl, (long)lnr);
                            gl;
                            dernier = (void*)"ident";
                          }
                        } else {
                          if ((long)(lsrc_est_lettre(c))) {
                            nu = (void*)"";
                            ok = (void*)1;
                            while ((long)((ok == 1))) {
                              if ((long)((i >= N))) {
                                ok = (void*)0;
                              } else {
                                if ((long)(lsrc_est_suite(NULL))) {
                                  nu = (void*)((long)(nu) + (long)(lsrc_bch(blocs, i)));
                                  i = (void*)((long)(i) + (long)(1));
                                } else {
                                  ok = (void*)0;
                                }
                              }
                            }
                            if ((long)(table_cle_existe((Table*)cles, (const char*)nu))) {
liste_joindre((Liste*)gen, (long)"ident");
                              gen;
                            } else {
liste_joindre((Liste*)gen, (long)"mot");
                              gen;
                            }
liste_joindre((Liste*)x, (long)nu);
                            x;
liste_joindre((Liste*)gl, (long)lnr);
                            gl;
                            dernier = (void*)"mot";
                          } else {
                            if ((long)((lsrc_paire(c, suiv) != ""))) {
liste_joindre((Liste*)gen, (long)lsrc_paire(c, suiv));
                              gen;
liste_joindre((Liste*)x, (long)0);
                              x;
liste_joindre((Liste*)gl, (long)lnr);
                              gl;
                              i = (void*)((long)(i) + (long)(2));
                              dernier = (void*)"autre";
                            } else {
                              if ((long)(((c == 62) && (suiv == 62)))) {
liste_joindre((Liste*)gen, (long)">>");
                                gen;
liste_joindre((Liste*)x, (long)">>");
                                x;
liste_joindre((Liste*)gl, (long)lnr);
                                gl;
                                i = (void*)((long)(i) + (long)(2));
                                dernier = (void*)"autre";
                              } else {
                                if ((long)(((c == 60) && (suiv == 60)))) {
liste_joindre((Liste*)gen, (long)"<<");
                                  gen;
liste_joindre((Liste*)x, (long)"<<");
                                  x;
liste_joindre((Liste*)gl, (long)lnr);
                                  gl;
                                  i = (void*)((long)(i) + (long)(2));
                                  dernier = (void*)"autre";
                                } else {
                                  if ((long)(((c == 45) && (suiv == 62)))) {
liste_joindre((Liste*)gen, (long)"->");
                                    gen;
liste_joindre((Liste*)x, (long)"->");
                                    x;
liste_joindre((Liste*)gl, (long)lnr);
                                    gl;
                                    i = (void*)((long)(i) + (long)(2));
                                    dernier = (void*)"autre";
                                  } else {
                                    if ((long)((c == 61))) {
liste_joindre((Liste*)gen, (long)"=");
                                      gen;
liste_joindre((Liste*)x, (long)"=");
                                      x;
liste_joindre((Liste*)gl, (long)lnr);
                                      gl;
                                      i = (void*)((long)(i) + (long)(1));
                                      dernier = (void*)"autre";
                                    } else {
                                      if ((long)(((c == 58) && (suiv == 58)))) {
liste_joindre((Liste*)gen, (long)"::");
                                        gen;
liste_joindre((Liste*)x, (long)"::");
                                        x;
liste_joindre((Liste*)gl, (long)lnr);
                                        gl;
                                        i = (void*)((long)(i) + (long)(2));
                                        dernier = (void*)"autre";
                                      } else {
                                        if ((long)((c == 178))) {
liste_joindre((Liste*)gen, (long)"^");
                                          gen;
liste_joindre((Liste*)x, (long)"^");
                                          x;
liste_joindre((Liste*)gl, (long)lnr);
                                          gl;
liste_joindre((Liste*)gen, (long)"nombre");
                                          gen;
liste_joindre((Liste*)x, (long)"2");
                                          x;
liste_joindre((Liste*)gl, (long)lnr);
                                          gl;
                                          i = (void*)((long)(i) + (long)(1));
                                          dernier = (void*)"nombre";
                                        } else {
                                          if ((long)((c == 179))) {
liste_joindre((Liste*)gen, (long)"^");
                                            gen;
liste_joindre((Liste*)x, (long)"^");
                                            x;
liste_joindre((Liste*)gl, (long)lnr);
                                            gl;
liste_joindre((Liste*)gen, (long)"nombre");
                                            gen;
liste_joindre((Liste*)x, (long)"3");
                                            x;
liste_joindre((Liste*)gl, (long)lnr);
                                            gl;
                                            i = (void*)((long)(i) + (long)(1));
                                            dernier = (void*)"nombre";
                                          } else {
                                            if ((long)((lsrc_uni(c) != ""))) {
liste_joindre((Liste*)gen, (long)lsrc_uni(c));
                                              gen;
liste_joindre((Liste*)x, (long)lsrc_bch(blocs, i));
                                              x;
liste_joindre((Liste*)gl, (long)lnr);
                                              gl;
                                              i = (void*)((long)(i) + (long)(1));
                                              dernier = (void*)"autre";
                                            } else {
                                              if ((long)((lsrc_car(c) != ""))) {
liste_joindre((Liste*)gen, (long)lsrc_car(c));
                                                gen;
liste_joindre((Liste*)x, (long)lsrc_bch(blocs, i));
                                                x;
liste_joindre((Liste*)gl, (long)lnr);
                                                gl;
                                                i = (void*)((long)(i) + (long)(1));
                                                if ((long)((c == 41))) {
                                                  dernier = (void*)"rparen";
                                                } else {
                                                  if ((long)((c == 93))) {
                                                    dernier = (void*)"rbracket";
                                                  } else {
                                                    if ((long)((c == 94))) {
                                                      dernier = (void*)"chapeau";
                                                    } else {
                                                      if ((long)((c == 58))) {
                                                        dernier = (void*)"deuxpts";
                                                      } else {
                                                        dernier = (void*)"autre";
                                                      }
                                                    }
                                                  }
                                                }
                                              } else {
                                                if ((long)((c == 124))) {
liste_joindre((Liste*)gen, (long)"absbar");
                                                  gen;
liste_joindre((Liste*)x, (long)"|");
                                                  x;
liste_joindre((Liste*)gl, (long)lnr);
                                                  gl;
                                                  i = (void*)((long)(i) + (long)(1));
                                                  dernier = (void*)"autre";
                                                } else {
                                                  i = (void*)((long)(i) + (long)(1));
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
liste_joindre((Liste*)gen, (long)"eof");
  gen;
liste_joindre((Liste*)x, (long)"");
  x;
liste_joindre((Liste*)gl, (long)lnr);
  gl;
Liste* tmp18 = liste_new(1);
tmp18->data[0] = (long)"";
  k = (void*)tmp18;
Liste* tmp19 = liste_new(1);
tmp19->data[0] = (long)"";
  tx = (void*)tmp19;
Liste* tmp20 = liste_new(1);
tmp20->data[0] = (long)"";
  tf = (void*)tmp20;
Liste* tmp21 = liste_new(1);
tmp21->data[0] = (long)((long)(0) - (long)(1));
  a = (void*)tmp21;
Liste* tmp22 = liste_new(1);
tmp22->data[0] = (long)((long)(0) - (long)(1));
  b = (void*)tmp22;
Liste* tmp23 = liste_new(1);
tmp23->data[0] = (long)0;
  as = (void*)tmp23;
Liste* tmp24 = liste_new(1);
tmp24->data[0] = (long)0;
  ac = (void*)tmp24;
Liste* tmp25 = liste_new(1);
tmp25->data[0] = (long)0;
  lg = (void*)tmp25;
Liste* tmp26 = liste_new(1);
tmp26->data[0] = (long)((long)(0) - (long)(1));
  al = (void*)tmp26;
Liste* tmp27 = liste_new(1);
tmp27->data[0] = (long)"";
  ik = (void*)tmp27;
Liste* tmp28 = liste_new(1);
tmp28->data[0] = (long)"";
  ino = (void*)tmp28;
Liste* tmp29 = liste_new(1);
tmp29->data[0] = (long)((long)(0) - (long)(1));
  ie = (void*)tmp29;
Liste* tmp30 = liste_new(1);
tmp30->data[0] = (long)((long)(0) - (long)(1));
  ie2 = (void*)tmp30;
Liste* tmp31 = liste_new(1);
tmp31->data[0] = (long)"";
  ib1 = (void*)tmp31;
Liste* tmp32 = liste_new(1);
tmp32->data[0] = (long)"";
  ib2 = (void*)tmp32;
Liste* tmp33 = liste_new(1);
tmp33->data[0] = (long)0;
  ilg = (void*)tmp33;
Liste* tmp34 = liste_new(1);
tmp34->data[0] = (long)"";
  fnoms = (void*)tmp34;
Liste* tmp35 = liste_new(1);
tmp35->data[0] = (long)"";
  fext = (void*)tmp35;
Liste* tmp36 = liste_new(1);
tmp36->data[0] = (long)"";
  fparams = (void*)tmp36;
Liste* tmp37 = liste_new(1);
tmp37->data[0] = (long)"";
  fret = (void*)tmp37;
Liste* tmp38 = liste_new(1);
tmp38->data[0] = (long)"";
  fcorps = (void*)tmp38;
Liste* tmp39 = liste_new(1);
tmp39->data[0] = (long)0;
  fligne = (void*)tmp39;
Liste* tmp40 = liste_new(1);
tmp40->data[0] = (long)((long)(0) - (long)(1));
  foi = (void*)tmp40;
Liste* tmp41 = liste_new(1);
tmp41->data[0] = (long)"";
  fot = (void*)tmp41;
Liste* tmp42 = liste_new(1);
tmp42->data[0] = (long)"";
  fof = (void*)tmp42;
Liste* tmp43 = liste_new(1);
tmp43->data[0] = (long)"";
  err = (void*)tmp43;
Liste* tmp44 = liste_new(1);
tmp44->data[0] = (long)0;
  tni = (void*)tmp44;
Liste* tmp45 = liste_new(1);
tmp45->data[0] = (long)"";
  tnt = (void*)tmp45;
Liste* tmp46 = liste_new(1);
tmp46->data[0] = (long)0;
  tri = (void*)tmp46;
Liste* tmp47 = liste_new(1);
tmp47->data[0] = (long)"";
  trt = (void*)tmp47;
Liste* tmp48 = liste_new(1);
tmp48->data[0] = (long)"";
  topb_p = (void*)tmp48;
  p = (void*)1;
  dll = (void*)"";
  son = (void*)"";
  sym = (void*)"";
  while ((long)((lsrc_T0(gen, p) != "eof"))) {
    t = (void*)lsrc_T0(gen, p);
    if ((long)((t == ";"))) {
      p = (void*)((long)(p) + (long)(1));
    } else {
      if ((long)(((t == "@") && (lsrc_EMOT(gen, x, ((long)(p) + (long)(1)), "dll") || lsrc_EMOT(gen, x, ((long)(p) + (long)(1)), "sym"))))) {
        genre = (void*)lsrc_VX0(x, ((long)(p) + (long)(1)));
        q = (void*)((long)(p) + (long)(2));
        if ((long)((lsrc_T0(gen, q) == "("))) {
          q = (void*)((long)(q) + (long)(1));
        }
        if ((long)((lsrc_T0(gen, q) == "chaine"))) {
          if ((long)((genre == "dll"))) {
            dll = (void*)lsrc_VX0(x, q);
          } else {
            sym = (void*)lsrc_VX0(x, q);
          }
          q = (void*)((long)(q) + (long)(1));
          if ((long)((lsrc_T0(gen, q) == ","))) {
            q = (void*)((long)(q) + (long)(1));
            son = (void*)lsrc_VX0(x, q);
            q = (void*)((long)(q) + (long)(1));
          }
        }
        if ((long)((lsrc_T0(gen, q) == ")"))) {
          q = (void*)((long)(q) + (long)(1));
        }
        p = (void*)q;
      } else {
        if ((long)(lsrc_EMOT(gen, x, p, "fn"))) {
          r = (void*)lsrc_def_fn(gen, x, gl, p, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, fnoms, fext, fparams, fret, fcorps, fligne);
          p = (void*)lsrc_SEPR(r);
        } else {
          if ((long)((lsrc_EMOT(gen, x, p, "structure") && (lsrc_T0(gen, ((long)(p) + (long)(2))) == "{")))) {
            r = (void*)lsrc_def_structure(gen, x, gl, p, fnoms, fext, fparams, fret, fcorps, fligne);
            p = (void*)lsrc_SEPR(r);
          } else {
            r = (void*)lsrc_instruction(gen, x, gl, p, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
            p = (void*)lsrc_SEPR(r);
            if ((long)((((Liste*)topb_p)->len > 1))) {
liste_joindre((Liste*)topb_p, (long)",");
              topb_p;
            }
liste_joindre((Liste*)topb_p, (long)lsrc_NOD(r));
            topb_p;
          }
        }
      }
    }
  }
  topb = (void*)lsrc_rnat_join(topb_p, 1, ((Liste*)topb_p)->len);
  if ((long)((((Liste*)topb_p)->len <= 1))) {
    topb = (void*)"";
  }
  topb = (void*)lsrc_rnat_flat(topb);
  fxg = (void*)0;
  if ((long)(table_cle_existe((Table*)lsrc_fngen, (const char*)"g"))) {
    fxg = (void*)NULL;
  }
  NULL;
  fxg = (void*)((long)(fxg) + (long)(1));
table_inserer((Table*)lsrc_fngen, (const char*)"g", (long)fxg);
  lsrc_fngen;
  fxn = (void*)((Liste*)fnoms)->len;
  fxw = (void*)1;
  while ((long)((fxw < fxn))) {
    fxnom = (void*)((Liste*)fnoms)->data[(long)fxw];
    if ((long)((0 == "@structure:"))) {
      fxcle = (void*)((long)(((long)(fxnom) + (long)("@"))) + (long)(0));
      if ((long)((!(table_cle_existe((Table*)lsrc_strmap, (const char*)fxcle))))) {
table_inserer((Table*)lsrc_strmap, (const char*)fxcle, (long)fxw);
        lsrc_strmap;
      }
    } else {
      fxcle = (void*)((long)(((long)(fxnom) + (long)("@"))) + (long)(0));
      if ((long)((!(table_cle_existe((Table*)lsrc_fnmap, (const char*)fxcle))))) {
table_inserer((Table*)lsrc_fnmap, (const char*)fxcle, (long)fxw);
        lsrc_fnmap;
      } else {
        fxk = (void*)2;
        fxcle = (void*)((long)(((long)(((long)(((long)(fxnom) + (long)("#"))) + (long)(0))) + (long)("@"))) + (long)(0));
        while ((long)(table_cle_existe((Table*)lsrc_fnmap2, (const char*)fxcle))) {
          fxk = (void*)((long)(fxk) + (long)(1));
          fxcle = (void*)((long)(((long)(((long)(((long)(fxnom) + (long)("#"))) + (long)(0))) + (long)("@"))) + (long)(0));
        }
table_inserer((Table*)lsrc_fnmap2, (const char*)fxcle, (long)fxw);
        lsrc_fnmap2;
      }
    }
    fxw = (void*)((long)(fxw) + (long)(1));
  }
Liste* tmp49 = liste_new(1);
tmp49->data[0] = (long)0;
  ordre = (void*)tmp49;
  nn = (void*)((Liste*)fnoms)->len;
Liste* tmp50 = liste_new(1);
tmp50->data[0] = (long)0;
  src_i = (void*)tmp50;
  w = (void*)1;
  while ((long)((w < nn))) {
liste_joindre((Liste*)src_i, (long)w);
    src_i;
    w = (void*)((long)(w) + (long)(1));
  }
  larg = (void*)1;
  while ((long)(((long)((larg < nn)) - (long)(1)))) {
Liste* tmp51 = liste_new(1);
tmp51->data[0] = (long)0;
    dst_i = (void*)tmp51;
    debut = (void*)1;
    while ((long)((debut < nn))) {
      mil = (void*)((long)(debut) + (long)(larg));
      if ((long)((mil > nn))) {
        mil = (void*)nn;
      }
      fin = (void*)((long)(((long)(debut) + (long)(2))) * (long)(larg));
      if ((long)((fin > nn))) {
        fin = (void*)nn;
      }
      i = (void*)debut;
      j = (void*)mil;
      while ((long)(((i < mil) || (j < fin)))) {
        if ((long)(((j >= fin) || ((i < mil) && (lsrc_cmp_str(((Liste*)fnoms)->data[(long)((Liste*)src_i)->data[(long)i]], ((Liste*)fnoms)->data[(long)((Liste*)src_i)->data[(long)j]]) <= 0))))) {
liste_joindre((Liste*)dst_i, (long)((Liste*)src_i)->data[(long)i]);
          dst_i;
          i = (void*)((long)(i) + (long)(1));
        } else {
liste_joindre((Liste*)dst_i, (long)((Liste*)src_i)->data[(long)j]);
          dst_i;
          j = (void*)((long)(j) + (long)(1));
        }
      }
      debut = (void*)fin;
    }
    src_i = (void*)dst_i;
    larg = (void*)((long)(larg) * (long)(2));
  }
  u = (void*)1;
  while ((long)((u < ((Liste*)src_i)->len))) {
liste_joindre((Liste*)ordre, (long)((Liste*)src_i)->data[(long)u]);
    ordre;
    u = (void*)((long)(u) + (long)(1));
  }
  w = (void*)1;
  while ((long)((w < ((Liste*)ordre)->len))) {
    ix = (void*)((Liste*)ordre)->data[(long)w];
    if ((long)(((((Liste*)fext)->data[(long)ix] == "") && (((Liste*)err)->len == 1)))) {
      lsrc_replier_chaine(((Liste*)fcorps)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
    }
    w = (void*)((long)(w) + (long)(1));
  }
  if ((long)((((Liste*)err)->len == 1))) {
    lsrc_replier_chaine(topb, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, err);
  }
Liste* tmp52 = liste_new(1);
tmp52->data[0] = (long)"";
  gln = (void*)tmp52;
Liste* tmp53 = liste_new(1);
tmp53->data[0] = (long)"";
  glt = (void*)tmp53;
Liste* tmp54 = liste_new(1);
tmp54->data[0] = (long)"";
  topg_p = (void*)tmp54;
  gp = (void*)0;
  gn2 = (void*)((Liste*)topb)->len;
  gcur = (void*)"";
  while ((long)((gp < gn2))) {
    gchb = (void*)((long)(gp) + (long)(64));
    if ((long)((gchb > gn2))) {
      gchb = (void*)gn2;
    }
    gw = (void*)NULL;
    gwl = (void*)((Liste*)gw)->len;
    gq = (void*)0;
    while ((long)((gq < gwl))) {
      if ((long)((0 == 44))) {
        if ((long)((gcur != ""))) {
          gix = (void*)NULL;
          if ((long)(((((Liste*)ik)->data[(long)gix] == "affi") || (((Liste*)ik)->data[(long)gix] == "lire")))) {
            if ((long)((((Liste*)topg_p)->len > 1))) {
liste_joindre((Liste*)topg_p, (long)",");
              topg_p;
            }
liste_joindre((Liste*)topg_p, (long)gcur);
            topg_p;
          }
          gcur = (void*)"";
        }
      } else {
        gcur = (void*)((long)(gcur) + (long)(((Liste*)gw)->data[(long)gq]));
      }
      gq = (void*)((long)(gq) + (long)(1));
    }
    gp = (void*)gchb;
  }
  if ((long)((gcur != ""))) {
    gix = (void*)NULL;
    if ((long)(((((Liste*)ik)->data[(long)gix] == "affi") || (((Liste*)ik)->data[(long)gix] == "lire")))) {
      if ((long)((((Liste*)topg_p)->len > 1))) {
liste_joindre((Liste*)topg_p, (long)",");
        topg_p;
      }
liste_joindre((Liste*)topg_p, (long)gcur);
      topg_p;
    }
  }
  topg = (void*)lsrc_rnat_join(topg_p, 1, ((Liste*)topg_p)->len);
  if ((long)((((Liste*)topg_p)->len <= 1))) {
    topg = (void*)"";
  }
  topg = (void*)lsrc_rnat_flat(topg);
Liste* tmp55 = liste_new(1);
tmp55->data[0] = (long)"";
  err2 = (void*)tmp55;
Liste* tmp56 = liste_new(1);
tmp56->data[0] = (long)0;
  tni2 = (void*)tmp56;
Liste* tmp57 = liste_new(1);
tmp57->data[0] = (long)"";
  tnt2 = (void*)tmp57;
Liste* tmp58 = liste_new(1);
tmp58->data[0] = (long)0;
  tri2 = (void*)tmp58;
Liste* tmp59 = liste_new(1);
tmp59->data[0] = (long)"";
  trt2 = (void*)tmp59;
Liste* tmp60 = liste_new(1);
tmp60->data[0] = (long)"";
  lc0 = (void*)tmp60;
Liste* tmp61 = liste_new(1);
tmp61->data[0] = (long)"";
  lct0 = (void*)tmp61;
  if ((long)((((Liste*)err)->len == 1))) {
    lsrc_parcourir(topg, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, gln, glt, gln, glt, lc0, lct0, fnoms, fparams, fret, foi, fot, fof, 0, "vide|vide", err2, tni2, tnt2, tri2, trt2);
  }
  w = (void*)1;
  while ((long)((w < ((Liste*)ordre)->len))) {
    if ((long)((((Liste*)err)->len == 1))) {
      ix = (void*)((Liste*)ordre)->data[(long)w];
      if ((long)((0 == "@structure:"))) {
      } else {
        if ((long)((((Liste*)fext)->data[(long)ix] != ""))) {
          ps = (void*)((Liste*)fparams)->data[(long)ix];
          np = (void*)lsrc_nb_pieces(ps, 59);
          u = (void*)1;
          while ((long)((u <= np))) {
            ent = (void*)lsrc_piece(ps, 59, u);
            pp = (void*)lsrc_premier_pipe(ent);
            pt = (void*)NULL;
            bb = (void*)lsrc_BASE(pt);
            if ((long)(((((bb != "entier") && (bb != "flottant")) && (bb != "booleen")) && (bb != "chaine")))) {
              lsrc_signaler(((Liste*)fligne)->data[(long)ix], ((long)(((long)("Type ") + (long)(lsrc_nomty(pt)))) + (long)(" non supporté aux frontières d'une fonction externe (utilisez entier/flottant/booleen/chaine)")), err);
            }
            u = (void*)((long)(u) + (long)(1));
          }
          bb = (void*)lsrc_BASE(((Liste*)fret)->data[(long)ix]);
          if ((long)((((Liste*)err)->len == 1))) {
            if ((long)(((((bb != "entier") && (bb != "flottant")) && (bb != "booleen")) && (bb != "chaine")))) {
              lsrc_signaler(((Liste*)fligne)->data[(long)ix], ((long)(((long)("Type ") + (long)(lsrc_nomty(((Liste*)fret)->data[(long)ix])))) + (long)(" non supporté aux frontières d'une fonction externe (utilisez entier/flottant/booleen/chaine)")), err);
            }
          }
        } else {
Liste* tmp62 = liste_new(1);
tmp62->data[0] = (long)"";
          lc = (void*)tmp62;
Liste* tmp63 = liste_new(1);
tmp63->data[0] = (long)"";
          lct = (void*)tmp63;
          ps = (void*)((Liste*)fparams)->data[(long)ix];
          np = (void*)lsrc_nb_pieces(ps, 59);
          u = (void*)1;
          while ((long)((u <= np))) {
            ent = (void*)lsrc_piece(ps, 59, u);
            pp = (void*)lsrc_premier_pipe(ent);
            pn = (void*)NULL;
            pt = (void*)NULL;
            lsrc_reserver(pn, 0, err);
            lsrc_env_put(pn, pt, lc, lct);
            u = (void*)((long)(u) + (long)(1));
          }
          lsrc_parcourir(((Liste*)fcorps)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, lc, lct, gln, glt, lc, lct, fnoms, fparams, fret, foi, fot, fof, 1, ((Liste*)fret)->data[(long)ix], err, tni, tnt, tri, trt);
        }
      }
    }
liste_joindre((Liste*)lsrc_marks, (long)((Liste*)tni)->len);
    lsrc_marks;
    w = (void*)((long)(w) + (long)(1));
  }
Liste* tmp64 = liste_new(1);
tmp64->data[0] = (long)"";
  lc = (void*)tmp64;
Liste* tmp65 = liste_new(1);
tmp65->data[0] = (long)"";
  lct = (void*)tmp65;
  if ((long)((((Liste*)err)->len == 1))) {
    lsrc_parcourir(topb, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, gln, glt, gln, glt, lc, lct, fnoms, fparams, fret, foi, fot, fof, 0, "vide|vide", err, tni, tnt, tri, trt);
  }
Liste* tmp66 = liste_new(1);
tmp66->data[0] = (long)"";
  outl = (void*)tmp66;
liste_joindre((Liste*)outl, (long)"rir");
  outl;
Liste* tmp67 = liste_new(1);
tmp67->data[0] = (long)"";
  connus = (void*)tmp67;
  w = (void*)1;
  while ((long)((w < ((Liste*)ordre)->len))) {
    ix = (void*)((Liste*)ordre)->data[(long)w];
    if ((long)((((Liste*)fext)->data[(long)ix] == ""))) {
liste_joindre((Liste*)connus, (long)((Liste*)fnoms)->data[(long)ix]);
      connus;
    }
    w = (void*)((long)(w) + (long)(1));
  }
  if ((long)((((Liste*)err)->len == 1))) {
    w = (void*)1;
    while ((long)((w < ((Liste*)ordre)->len))) {
      ix = (void*)((Liste*)ordre)->data[(long)w];
      if ((long)((0 != "@structure:"))) {
        if ((long)((((Liste*)fext)->data[(long)ix] == ""))) {
          lsrc_sec_lo = (void*)((long)(((Liste*)lsrc_marks)->data[(long)((long)(w) - (long)(1))]) + (long)(1));
          lsrc_sec_hi = (void*)((Liste*)lsrc_marks)->data[(long)w];
          lsrc_em_fonction_rir(((Liste*)fnoms)->data[(long)ix], ((Liste*)fparams)->data[(long)ix], ((Liste*)fret)->data[(long)ix], ((Liste*)fcorps)->data[(long)ix], 0, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, connus, outl, fnoms, fparams, tni, tnt);
        } else {
liste_joindre((Liste*)outl, (long)((long)(((long)("fonction ") + (long)(((Liste*)fnoms)->data[(long)ix]))) + (long)(" (sans RIR)")));
          outl;
        }
      }
      w = (void*)((long)(w) + (long)(1));
    }
    lsrc_sec_lo = (void*)((long)(((Liste*)lsrc_marks)->data[(long)((long)(((Liste*)ordre)->len) - (long)(1))]) + (long)(1));
    lsrc_sec_hi = (void*)((Liste*)tni)->len;
    lsrc_em_fonction_rir("$principal", "", "vide|vide", topb, 1, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, connus, outl, fnoms, fparams, tni, tnt);
  }
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)((long)("ERR|") + (long)(((Liste*)err)->data[(long)1]));
  }
  return (void*)((long)("OK|") + (long)(lsrc_rnat_join_nl(outl, 1, ((Liste*)outl)->len)));
  return NULL;
}

void* lsrc_lire_programme(void* chemin) {
  return (void*)"";
  return NULL;
}

void* lsrc_lire_programme_deja_lu(void* chemin, void* src) {
  return (void*)"";
  return NULL;
}

void* io_wr_trouver(void* p) {
  return (void*)0;
  return NULL;
}

void* io_wr_ecrire(void* p, void* d) {
  void* io_wr_cache = NULL;
liste_joindre((Liste*)io_wr_cache, (long)p);
  io_wr_cache;
liste_joindre((Liste*)io_wr_cache, (long)d);
  io_wr_cache;
  return (void*)1;
  return NULL;
}

void* vtag(void* v) {
  return (void*)"";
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
  if ((long)(b)) {
    return (void*)"b:1";
  }
  return (void*)"b:0";
  return NULL;
}

void* vv(void) {
  return (void*)"";
  return NULL;
}

void* digit_at(void* s, void* i) {
  if ((long)(((i < 0) || (i >= ((Liste*)s)->len)))) {
    return (void*)0;
  }
  return (void*)NULL;
  return NULL;
}

void* digits_only(void* s) {
  return (void*)0;
  return NULL;
}

void* lit_nombre(void* t) {
  return (void*)0;
  return NULL;
}

void* lset(void* l, void* i, void* v) {
Liste* tmp68 = liste_new(1);
tmp68->data[0] = (long)"";
  return (void*)tmp68;
  return NULL;
}

void* iset(void* l, void* i, void* v) {
Liste* tmp69 = liste_new(1);
tmp69->data[0] = (long)0;
  return (void*)tmp69;
  return NULL;
}

void* bnorm(void* a) {
  return (void*)"";
  return NULL;
}

void* babs(void* a) {
  return (void*)"";
  return NULL;
}

void* bneg(void* a) {
  return (void*)"";
  return NULL;
}

void* rose_bcmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* brib_huit(void* x) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* bsub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bmul_small(void* a, void* k) {
  return (void*)"";
  return NULL;
}

void* bmul_small_fen(void* a, void* k) {
  void* x = NULL;
  void* rev = NULL;
  void* mor = NULL;
  void* bloc = NULL;
  void* r = NULL;
  void* e = NULL;
  void* j = NULL;
  void* p = NULL;
  void* carry = NULL;
  void* neg = NULL;
  void* ia = NULL;
  void* s = NULL;
  void* d = NULL;
  void* aa = NULL;
  if ((long)(((k == 0) || (a == "0")))) {
    return (void*)"0";
  }
  neg = (void*)0;
  aa = (void*)a;
  if ((long)(((((Liste*)aa)->len > 0) && (0 == "-")))) {
    neg = (void*)1;
    aa = (void*)NULL;
  }
  ia = (void*)((Liste*)aa)->len;
  carry = (void*)0;
Liste* tmp70 = liste_new(1);
tmp70->data[0] = (long)"";
  mor = (void*)tmp70;
  while ((long)((ia > 0))) {
    d = (void*)((long)(ia) - (long)(128));
    if ((long)((d < 0))) {
      d = (void*)0;
    }
    x = (void*)NULL;
    e = (void*)((Liste*)x)->len;
    while ((long)((e > 0))) {
      s = (void*)((long)(e) - (long)(8));
      if ((long)((s < 0))) {
        s = (void*)0;
      }
      bloc = (void*)NULL;
      p = (void*)((long)(((long)(bloc) * (long)(k))) + (long)(carry));
      carry = (void*)((long)(p) / (long)(100000000));
liste_joindre((Liste*)mor, (long)brib_huit(((long)(p) % (long)(100000000))));
      mor;
      e = (void*)s;
    }
    ia = (void*)d;
  }
  while ((long)((carry > 0))) {
liste_joindre((Liste*)mor, (long)brib_huit(((long)(carry) % (long)(100000000))));
    mor;
    carry = (void*)((long)(carry) / (long)(100000000));
  }
Liste* tmp71 = liste_new(1);
tmp71->data[0] = (long)"";
  rev = (void*)tmp71;
  j = (void*)((long)(((Liste*)mor)->len) - (long)(1));
  while ((long)((j >= 1))) {
liste_joindre((Liste*)rev, (long)((Liste*)mor)->data[(long)j]);
    rev;
    j = (void*)((long)(j) - (long)(1));
  }
  r = (void*)bnorm(tv_join(rev));
  if ((long)((neg && (r != "0")))) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)r;
  return NULL;
}

void* bmul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bdivmod(void* a, void* b) {
Liste* tmp72 = liste_new(1);
tmp72->data[0] = (long)"";
  return (void*)tmp72;
  return NULL;
}

void* bdiv(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bmod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bgcd(void* a, void* b) {
  return (void*)NULL;
  return NULL;
}

void* bdouble_dec(void* s) {
  return (void*)"";
  return NULL;
}

void* bpow(void* a, void* n) {
  return (void*)"";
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
  void* r = NULL;
  void* p = NULL;
  void* i = NULL;
  void* r0 = NULL;
  if ((long)((vtag(v) == "i"))) {
Liste* tmp73 = liste_new(1);
tmp73->data[0] = (long)"";
    r0 = (void*)tmp73;
liste_joindre((Liste*)r0, (long)vpay(v));
    r0;
liste_joindre((Liste*)r0, (long)"1");
    r0;
    return (void*)r0;
  }
  p = (void*)rat_pay(v);
  i = (void*)0;
  while ((long)(((i < ((Liste*)p)->len) && (0 != "/")))) {
    i = (void*)((long)(i) + (long)(1));
  }
Liste* tmp74 = liste_new(1);
tmp74->data[0] = (long)"";
  r = (void*)tmp74;
liste_joindre((Liste*)r, (long)0);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
  return NULL;
}

void* rat_num(void* v) {
  return (void*)"";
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
  return (void*)"";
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
  void* n = NULL;
  void* i = NULL;
  i = (void*)2;
  n = (void*)((Liste*)v)->len;
  while ((long)((((i < n) && (0 >= 48)) && (0 <= 57)))) {
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(((i < n) && (0 == 35)))) {
    while ((long)(((i < n) && (0 != 124)))) {
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)((long)(i) + (long)(1));
  return NULL;
}

void* lst_len(void* l) {
  void* n = NULL;
  void* i = NULL;
  i = (void*)2;
  n = (void*)((Liste*)l)->len;
  while ((long)((((i < n) && (0 >= 48)) && (0 <= 57)))) {
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* lst_body(void* l) {
  return (void*)"";
  return NULL;
}

void* lst_append(void* l, void* v) {
  return (void*)"";
  return NULL;
}

void* lst_get(void* l, void* ix) {
  return (void*)"";
  return NULL;
}

void* tab_empty(void) {
  return (void*)"t:0|";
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
  return (void*)0;
  return NULL;
}

void* tab_cle_at(void* t, void* ix) {
  void* n = NULL;
  void* q = NULL;
  void* p = NULL;
  void* lk = NULL;
  void* N = NULL;
  void* k = NULL;
  void* lv = NULL;
  N = (void*)((Liste*)t)->len;
  n = (void*)num_at(t, 2);
  if ((long)((((n < 0) || (ix < 0)) || (ix >= n)))) {
    return (void*)"v:";
  }
  p = (void*)lst_items(t);
  k = (void*)0;
  while ((long)((k < ix))) {
    lk = (void*)num_at(t, p);
    if ((long)((lk < 0))) {
      return (void*)"v:";
    }
    p = (void*)((long)(((long)(((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lk))) + (long)(1));
    lv = (void*)num_at(t, p);
    if ((long)((lv < 0))) {
      return (void*)"v:";
    }
    p = (void*)((long)(((long)(((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lv))) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  lk = (void*)num_at(t, p);
  if ((long)((lk < 0))) {
    return (void*)"v:";
  }
  q = (void*)((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1));
  return (void*)NULL;
  return NULL;
}

void* tab_val_at(void* t, void* ix) {
  return (void*)"";
  return NULL;
}

void* tab_set(void* t, void* k, void* v) {
  void* f = NULL;
  void* avance = NULL;
  void* cnt = NULL;
  void* qv = NULL;
  void* lk2 = NULL;
  void* fin = NULL;
  void* abs_fin = NULL;
  void* x = NULL;
  void* stop = NULL;
  void* lk = NULL;
  void* m = NULL;
  void* r = NULL;
  void* lkk = NULL;
  void* e = NULL;
  void* n = NULL;
  void* q = NULL;
  void* d = NULL;
  void* N = NULL;
  void* qk = NULL;
  void* lv = NULL;
  void* run = NULL;
  void* mor = NULL;
  void* abs_deb = NULL;
  void* e2 = NULL;
  void* d0 = NULL;
  N = (void*)((Liste*)t)->len;
  n = (void*)num_at(t, 2);
  if ((long)((n < 0))) {
    return (void*)t;
  }
  q = (void*)lst_items(t);
Liste* tmp75 = liste_new(1);
tmp75->data[0] = (long)"";
  mor = (void*)tmp75;
  cnt = (void*)n;
  lk = (void*)((Liste*)k)->len;
  run = (void*)q;
  while ((long)((q < N))) {
    fin = (void*)((long)(q) + (long)(64));
    if ((long)((fin > N))) {
      fin = (void*)N;
    }
    x = (void*)NULL;
    m = (void*)((Liste*)x)->len;
    d = (void*)0;
    avance = (void*)0;
    stop = (void*)0;
    while ((long)(((d < m) && (stop == 0)))) {
      d0 = (void*)d;
      e = (void*)d;
      while ((long)((((e < m) && (0 >= 48)) && (0 <= 57)))) {
        e = (void*)((long)(e) + (long)(1));
      }
      if ((long)(((e >= m) || (e == d)))) {
        stop = (void*)1;
      } else {
        lkk = (void*)NULL;
        qk = (void*)((long)(e) + (long)(1));
        if ((long)((((long)(qk) + (long)(lkk)) >= m))) {
          stop = (void*)1;
        } else {
          r = (void*)((long)(((long)(qk) + (long)(lkk))) + (long)(1));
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
              if ((long)(((lkk == lk) && (0 == k)))) {
                abs_deb = (void*)((long)(q) + (long)(d0));
                abs_fin = (void*)((long)(q) + (long)(f));
                if ((long)((abs_deb > run))) {
liste_joindre((Liste*)mor, (long)0);
                  mor;
                }
                run = (void*)abs_fin;
                cnt = (void*)((long)(cnt) - (long)(1));
              }
            }
          }
        }
      }
    }
    if ((long)((avance == 0))) {
      lk2 = (void*)num_at(t, q);
      if ((long)((lk2 < 0))) {
        q = (void*)N;
      } else {
        qk = (void*)((long)(((long)(q) + (long)(((Liste*)NULL)->len))) + (long)(1));
        qv = (void*)((long)(((long)(qk) + (long)(lk2))) + (long)(1));
        lv = (void*)num_at(t, qv);
        f = (void*)((long)(((long)(((long)(((long)(qv) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lv))) + (long)(1));
        if ((long)(((lk2 == lk) && (0 == k)))) {
          if ((long)((q > run))) {
liste_joindre((Liste*)mor, (long)0);
            mor;
          }
          run = (void*)f;
          cnt = (void*)((long)(cnt) - (long)(1));
        }
        q = (void*)f;
      }
    } else {
      q = (void*)((long)(q) + (long)(avance));
    }
  }
  if ((long)((N > run))) {
liste_joindre((Liste*)mor, (long)0);
    mor;
  }
liste_joindre((Liste*)mor, (long)item_enc(k));
  mor;
liste_joindre((Liste*)mor, (long)item_enc(v));
  mor;
  return (void*)((long)(((long)(((long)("t:") + (long)(0))) + (long)("|"))) + (long)(tv_join(mor)));
  return NULL;
}

void* tab_del(void* t, void* k) {
  void* f = NULL;
  void* avance = NULL;
  void* cnt = NULL;
  void* qv = NULL;
  void* lk2 = NULL;
  void* fin = NULL;
  void* abs_fin = NULL;
  void* x = NULL;
  void* stop = NULL;
  void* lk = NULL;
  void* m = NULL;
  void* r = NULL;
  void* lkk = NULL;
  void* e = NULL;
  void* n = NULL;
  void* q = NULL;
  void* d = NULL;
  void* N = NULL;
  void* qk = NULL;
  void* lv = NULL;
  void* run = NULL;
  void* mor = NULL;
  void* abs_deb = NULL;
  void* e2 = NULL;
  void* d0 = NULL;
  N = (void*)((Liste*)t)->len;
  n = (void*)num_at(t, 2);
  if ((long)((n < 0))) {
    return (void*)t;
  }
  q = (void*)lst_items(t);
Liste* tmp76 = liste_new(1);
tmp76->data[0] = (long)"";
  mor = (void*)tmp76;
  cnt = (void*)n;
  lk = (void*)((Liste*)k)->len;
  run = (void*)q;
  while ((long)((q < N))) {
    fin = (void*)((long)(q) + (long)(64));
    if ((long)((fin > N))) {
      fin = (void*)N;
    }
    x = (void*)NULL;
    m = (void*)((Liste*)x)->len;
    d = (void*)0;
    avance = (void*)0;
    stop = (void*)0;
    while ((long)(((d < m) && (stop == 0)))) {
      d0 = (void*)d;
      e = (void*)d;
      while ((long)((((e < m) && (0 >= 48)) && (0 <= 57)))) {
        e = (void*)((long)(e) + (long)(1));
      }
      if ((long)(((e >= m) || (e == d)))) {
        stop = (void*)1;
      } else {
        lkk = (void*)NULL;
        qk = (void*)((long)(e) + (long)(1));
        if ((long)((((long)(qk) + (long)(lkk)) >= m))) {
          stop = (void*)1;
        } else {
          r = (void*)((long)(((long)(qk) + (long)(lkk))) + (long)(1));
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
              if ((long)(((lkk == lk) && (0 == k)))) {
                abs_deb = (void*)((long)(q) + (long)(d0));
                abs_fin = (void*)((long)(q) + (long)(f));
                if ((long)((abs_deb > run))) {
liste_joindre((Liste*)mor, (long)0);
                  mor;
                }
                run = (void*)abs_fin;
                cnt = (void*)((long)(cnt) - (long)(1));
              }
            }
          }
        }
      }
    }
    if ((long)((avance == 0))) {
      lk2 = (void*)num_at(t, q);
      if ((long)((lk2 < 0))) {
        q = (void*)N;
      } else {
        qk = (void*)((long)(((long)(q) + (long)(((Liste*)NULL)->len))) + (long)(1));
        qv = (void*)((long)(((long)(qk) + (long)(lk2))) + (long)(1));
        lv = (void*)num_at(t, qv);
        f = (void*)((long)(((long)(((long)(((long)(qv) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lv))) + (long)(1));
        if ((long)(((lk2 == lk) && (0 == k)))) {
          if ((long)((q > run))) {
liste_joindre((Liste*)mor, (long)0);
            mor;
          }
          run = (void*)f;
          cnt = (void*)((long)(cnt) - (long)(1));
        }
        q = (void*)f;
      }
    } else {
      q = (void*)((long)(q) + (long)(avance));
    }
  }
  if ((long)((N > run))) {
liste_joindre((Liste*)mor, (long)0);
    mor;
  }
  return (void*)((long)(((long)(((long)("t:") + (long)(0))) + (long)("|"))) + (long)(tv_join(mor)));
  return NULL;
}

void* val_type(void* v) {
  return (void*)"";
  return NULL;
}

void* val_truth(void* v) {
  return (void*)0;
  return NULL;
}

void* val_str(void* v) {
  return (void*)"";
  return NULL;
}

void* val_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* val_eq(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* val_garde_f(void* res, void* ta, void* tb) {
  return (void*)"";
  return NULL;
}

void* val_rang(void* v) {
  return (void*)0;
  return NULL;
}

void* val_promouvoir(void* v, void* rang) {
  return (void*)"";
  return NULL;
}

void* val_add(void* a, void* b) {
  void* tb = NULL;
  void* ta = NULL;
  void* rb = NULL;
  void* ra = NULL;
  ta = (void*)vtag(a);
  tb = (void*)vtag(b);
  if ((long)(((ta == "c") || (tb == "c")))) {
    return (void*)cx_add(a, b);
  }
  if ((long)(((ta == "q") && (tb == "q")))) {
    return (void*)irr_add(a, b);
  }
  if ((long)(((ta == "q") || (tb == "q")))) {
    return (void*)"i:0";
  }
  if ((long)(((ta == "s") && (tb == "s")))) {
    return (void*)((long)(a) + (long)(vpay(b)));
  }
  if ((long)(((ta == "i") && (tb == "i")))) {
    return (void*)vi(badd(vpay(a), vpay(b)));
  }
  ra = (void*)a;
  rb = (void*)b;
  if ((long)((ta == "i"))) {
    ra = (void*)rat_make(vpay(a), "1");
  }
  if ((long)((tb == "i"))) {
    rb = (void*)rat_make(vpay(b), "1");
  }
  return (void*)val_garde_f(rat_add(ra, rb), ta, tb);
  return NULL;
}

void* val_sub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_mul(void* a, void* b) {
  void* ra = NULL;
  void* rb = NULL;
  if ((long)(((vtag(a) == "c") || (vtag(b) == "c")))) {
    return (void*)cx_mul(a, b);
  }
  if ((long)(((vtag(a) == "q") && (vtag(b) == "q")))) {
    return (void*)irr_mul(a, b);
  }
  if ((long)(((vtag(a) == "q") && (vtag(b) == "i")))) {
    return (void*)irr_mul_int(a, vpay(b));
  }
  if ((long)(((vtag(a) == "i") && (vtag(b) == "q")))) {
    return (void*)irr_mul_int(b, vpay(a));
  }
  if ((long)(((vtag(a) == "q") || (vtag(b) == "q")))) {
    return (void*)"i:0";
  }
  if ((long)(((vtag(a) == "i") && (vtag(b) == "i")))) {
    return (void*)vi(bmul(vpay(a), vpay(b)));
  }
  ra = (void*)a;
  rb = (void*)b;
  if ((long)((vtag(a) == "i"))) {
    ra = (void*)rat_make(vpay(a), "1");
  }
  if ((long)((vtag(b) == "i"))) {
    rb = (void*)rat_make(vpay(b), "1");
  }
  return (void*)val_garde_f(rat_mul(ra, rb), vtag(a), vtag(b));
  return NULL;
}

void* val_div(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_div_ent(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_mod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* racine_q_exacte(void* x, void* q) {
  return (void*)0;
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
  return (void*)"";
  return NULL;
}

void* cx_sep(void* s) {
  return (void*)0;
  return NULL;
}

void* cx_re(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_im(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_zero(void* v) {
  void* t = NULL;
  t = (void*)vtag(v);
  if ((long)((t == "i"))) {
    return (void*)(vpay(v) == "0");
  }
  if ((long)(((t == "r") || (t == "f")))) {
    return (void*)(rat_num(v) == "0");
  }
  if ((long)((t == "c"))) {
    return (void*)(cx_zero(cx_re(v)) && cx_zero(cx_im(v)));
  }
  return (void*)0;
  return NULL;
}

void* vc(void* re, void* im) {
  return (void*)"";
  return NULL;
}

void* cx_parts(void* v) {
Liste* tmp77 = liste_new(1);
tmp77->data[0] = (long)"";
  return (void*)tmp77;
  return NULL;
}

void* cx_texte(void* v) {
  void* re = NULL;
  void* sg = NULL;
  void* rt = NULL;
  void* im = NULL;
  void* it = NULL;
  re = (void*)cx_re(v);
  im = (void*)cx_im(v);
  rt = (void*)val_str(re);
  it = (void*)val_str(im);
  if ((long)(cx_zero(im))) {
    return (void*)rt;
  }
  if ((long)(cx_zero(re))) {
    if ((long)((it == "1"))) {
      return (void*)"i";
    }
    if ((long)((it == "-1"))) {
      return (void*)"-i";
    }
    return (void*)((long)(it) + (long)("i"));
  }
  if ((long)((it == "1"))) {
    return (void*)((long)(rt) + (long)("+i"));
  }
  if ((long)((it == "-1"))) {
    return (void*)((long)(rt) + (long)("-i"));
  }
  sg = (void*)"+";
  if ((long)((0 == "-"))) {
    sg = (void*)"";
  }
  return (void*)((long)(((long)(((long)(rt) + (long)(sg))) + (long)(it))) + (long)("i"));
  return NULL;
}

void* cx_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* cx_sub(void* a, void* b) {
  void* pa = NULL;
  void* pb = NULL;
  pa = (void*)cx_parts(a);
  pb = (void*)cx_parts(b);
  return (void*)vc(rat_sub(((Liste*)pa)->data[(long)1], ((Liste*)pb)->data[(long)1]), rat_sub(((Liste*)pa)->data[(long)2], ((Liste*)pb)->data[(long)2]));
  return NULL;
}

void* cx_mul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* cx_div(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* cx_neg(void* a) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* cx_isqrt(void* n) {
  void* x = NULL;
  void* y = NULL;
  void* x1 = NULL;
  void* nn = NULL;
  void* g = NULL;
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
  return (void*)bdiv(bmul(rat_num(v), S), rat_den(v));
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
  return (void*)"";
  return NULL;
}

void* parse_noms(void* p, void* tend) {
  void* j = NULL;
  void* q = NULL;
  void* slot_nom = NULL;
  void* t = NULL;
  void* done = NULL;
  void* tok = NULL;
  q = (void*)((long)(p) + (long)(1));
  done = (void*)0;
  while ((long)(((q <= tend) && (!(done))))) {
    t = (void*)((Liste*)tok)->data[(long)q];
    if ((long)((0 != "["))) {
      done = (void*)1;
    }
    if ((long)((!(done)))) {
      j = (void*)1;
      while ((long)(((j < ((Liste*)t)->len) && (0 != "]")))) {
        j = (void*)((long)(j) + (long)(1));
      }
liste_joindre((Liste*)slot_nom, (long)0);
      slot_nom;
      q = (void*)((long)(q) + (long)(1));
    }
  }
  return (void*)q;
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
  if ((long)(((((pt == "?") || (pt == "")) || (pt == "dynamique")) || (pt == "valeur")))) {
    return (void*)0;
  }
  if ((long)((pt == "entier"))) {
    if ((long)(((tag == "i") || (tag == "g")))) {
      return (void*)2;
    }
  }
  if ((long)((pt == "rationnel"))) {
    if ((long)((tag == "r"))) {
      return (void*)2;
    }
    if ((long)(((tag == "i") || (tag == "g")))) {
      return (void*)1;
    }
  }
  if ((long)((pt == "flottant"))) {
    if ((long)((tag == "f"))) {
      return (void*)2;
    }
    if ((long)((((tag == "r") || (tag == "i")) || (tag == "g")))) {
      return (void*)1;
    }
  }
  if ((long)((pt == "chaine"))) {
    if ((long)((tag == "s"))) {
      return (void*)2;
    }
  }
  if ((long)((pt == "booleen"))) {
    if ((long)((tag == "b"))) {
      return (void*)2;
    }
  }
  if ((long)(((pt == "liste") || (0 == "liste<")))) {
    if ((long)((tag == "l"))) {
      return (void*)2;
    }
  }
  if ((long)((pt == "table"))) {
    if ((long)((tag == "t"))) {
      return (void*)2;
    }
  }
  if ((long)((pt == "complexe"))) {
    if ((long)((tag == "c"))) {
      return (void*)2;
    }
  }
  if ((long)((pt == "irrationnel"))) {
    if ((long)((tag == "q"))) {
      return (void*)2;
    }
  }
  if ((long)((pt == "fonction"))) {
    if ((long)((tag == "n"))) {
      return (void*)2;
    }
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* find_fn_sig(void* name, void* args) {
  return (void*)0;
  return NULL;
}

void* glob_idx(void* name) {
  void* i = NULL;
  void* glob_nom = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)glob_nom)->len))) {
    if ((long)((((Liste*)glob_nom)->data[(long)i] == name))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* find_slot(void* fi, void* name) {
  void* n = NULL;
  void* slot_nom = NULL;
  void* i = NULL;
  void* off = NULL;
  void* fn_soff = NULL;
  void* fn_nslots = NULL;
  off = (void*)((Liste*)fn_soff)->data[(long)fi];
  n = (void*)((Liste*)fn_nslots)->data[(long)fi];
  i = (void*)0;
  while ((long)((i < n))) {
    if ((long)((((Liste*)slot_nom)->data[(long)((long)(off) + (long)(i))] == name))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* mem_set(void* m, void* i, void* v) {
Table* tmp78 = table_new();
  return (void*)tmp78;
  return NULL;
}

void* mem_get(void* m, void* i) {
  return (void*)NULL;
  return NULL;
}

void* mem_sp(void* m) {
  return (void*)0;
  return NULL;
}

void* mem_liste(void* m) {
Liste* tmp79 = liste_new(1);
tmp79->data[0] = (long)"";
  return (void*)tmp79;
  return NULL;
}

void* mem_table(void* l) {
Table* tmp80 = table_new();
  return (void*)tmp80;
  return NULL;
}

void* read_var(void* m, void* base, void* fi, void* name) {
  return (void*)"";
  return NULL;
}

void* write_var(void* m, void* base, void* fi, void* name, void* v) {
Table* tmp81 = table_new();
  return (void*)tmp81;
  return NULL;
}

void* read_slot(void* m, void* base, void* fi, void* ix) {
  return (void*)"";
  return NULL;
}

void* write_slot(void* m, void* base, void* fi, void* ix, void* v) {
Table* tmp82 = table_new();
  return (void*)tmp82;
  return NULL;
}

void* big_sci(void* s) {
  return (void*)"";
  return NULL;
}

void* prim_math_extra(void* name, void* a) {
  void* xz_dpart = NULL;
  void* xz_kul = NULL;
  void* xz_sd = NULL;
  void* xz_du = NULL;
  void* xz_dfs = NULL;
  void* xz_xb = NULL;
  void* xz_ddiv = NULL;
  void* xz_mfm = NULL;
  void* xz_mfn = NULL;
  void* xz_sfl = NULL;
  void* xz_cpl = NULL;
  void* xz_sdsg = NULL;
  void* xz_tes = NULL;
  void* xz_sdl = NULL;
  void* xz_sf = NULL;
  void* xz_dns = NULL;
  void* xz_dj = NULL;
  void* xz_kus = NULL;
  void* xz_prl = NULL;
  void* xz_pr = NULL;
  void* xz_mf = NULL;
  void* xz_xa = NULL;
  void* xz_dech = NULL;
  void* xz_dreste = NULL;
  void* n = NULL;
  void* xz_cp = NULL;
  void* xz_kuf = NULL;
  void* c = NULL;
  void* xz_sfk = NULL;
  void* xz_cpk = NULL;
  void* xz_prk = NULL;
  void* xz_sdk = NULL;
  void* xz_di = NULL;
  void* xz_mfp = NULL;
  void* xz_duni = NULL;
  void* xz_dt = NULL;
  void* xz_kuk = NULL;
  void* xz_rang = NULL;
  void* xz_sff = NULL;
  void* xz_dfrac = NULL;
  n = (void*)((long)(((Liste*)a)->len) - (long)(1));
  if ((long)(((name == "min") || (name == "max")))) {
    if ((long)((n < 2))) {
      return (void*)((long)("@@") + (long)(vi("0")));
    }
    xz_rang = (void*)val_rang(((Liste*)a)->data[(long)1]);
    if ((long)((val_rang(((Liste*)a)->data[(long)2]) > xz_rang))) {
      xz_rang = (void*)val_rang(((Liste*)a)->data[(long)2]);
    }
    xz_xa = (void*)((Liste*)a)->data[(long)1];
    xz_xb = (void*)((Liste*)a)->data[(long)2];
    if ((long)((xz_rang >= 3))) {
      xz_xa = (void*)val_promouvoir(((Liste*)a)->data[(long)1], xz_rang);
      xz_xb = (void*)val_promouvoir(((Liste*)a)->data[(long)2], xz_rang);
    }
    c = (void*)val_cmp(xz_xa, xz_xb);
    if ((long)((name == "min"))) {
      if ((long)((c <= 0))) {
        return (void*)((long)("@@") + (long)(xz_xa));
      }
      return (void*)((long)("@@") + (long)(xz_xb));
    }
    if ((long)((c >= 0))) {
      return (void*)((long)("@@") + (long)(xz_xa));
    }
    return (void*)((long)("@@") + (long)(xz_xb));
  }
  if ((long)((((name == "factorielle_rapide") || (name == "factorial_rapide")) || (name == "rapide")))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    return (void*)((long)("@@") + (long)(vi(fact_big(NULL))));
  }
  if ((long)((name == "primorielle"))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    xz_prl = (void*)NULL;
    xz_pr = (void*)"1";
    xz_prk = (void*)2;
    while ((long)((xz_prk <= xz_prl))) {
      if ((long)(NULL)) {
        xz_pr = (void*)bmul(xz_pr, NULL);
      }
      xz_prk = (void*)((long)(xz_prk) + (long)(1));
    }
    return (void*)((long)("@@") + (long)(vi(xz_pr)));
  }
  if ((long)((((name == "termial") || (name == "triangulaire")) || (name == "termial_classique")))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("0")));
    }
    xz_tes = (void*)bnorm(val_str(((Liste*)a)->data[(long)1]));
    return (void*)((long)("@@") + (long)(vi(bdiv(bmul(xz_tes, badd(xz_tes, "1")), "2"))));
  }
  if ((long)((((name == "terminal") || (name == "termial_kurepa")) || (name == "kurepa")))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    xz_kul = (void*)NULL;
    xz_kus = (void*)"1";
    xz_kuf = (void*)"1";
    xz_kuk = (void*)1;
    while ((long)((xz_kuk <= xz_kul))) {
      xz_kuf = (void*)bmul(xz_kuf, NULL);
      xz_kus = (void*)badd(xz_kus, xz_kuf);
      xz_kuk = (void*)((long)(xz_kuk) + (long)(1));
    }
    return (void*)((long)("@@") + (long)(vi(xz_kus)));
  }
  if ((long)((name == "super_factorielle"))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    xz_sfl = (void*)NULL;
    xz_sf = (void*)"1";
    xz_sff = (void*)"1";
    xz_sfk = (void*)1;
    while ((long)((xz_sfk <= xz_sfl))) {
      xz_sff = (void*)bmul(xz_sff, NULL);
      xz_sf = (void*)bmul(xz_sf, xz_sff);
      xz_sfk = (void*)((long)(xz_sfk) + (long)(1));
    }
    return (void*)((long)("@@") + (long)(vi(xz_sf)));
  }
  if ((long)((((name == "sous_factorielle") || (name == "derangement")) || (name == "sous_factorial")))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    xz_sdl = (void*)NULL;
    xz_sd = (void*)"1";
    xz_sdsg = (void*)((long)(0) - (long)(1));
    xz_sdk = (void*)1;
    while ((long)((xz_sdk <= xz_sdl))) {
      xz_sd = (void*)badd(bmul(NULL, xz_sd), NULL);
      xz_sdsg = (void*)((long)(0) - (long)(xz_sdsg));
      xz_sdk = (void*)((long)(xz_sdk) + (long)(1));
    }
    return (void*)((long)("@@") + (long)(vi(xz_sd)));
  }
  if ((long)(((name == "multifactorielle") || (name == "multifactoriel")))) {
    if ((long)((n < 2))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    xz_mfp = (void*)NULL;
    if ((long)((xz_mfp < 1))) {
      xz_mfp = (void*)1;
    }
    if ((long)((xz_mfp > 255))) {
      xz_mfp = (void*)255;
    }
    xz_mfn = (void*)NULL;
    if ((long)((xz_mfn <= 0))) {
      return (void*)((long)("@@") + (long)(vi("1")));
    }
    xz_mf = (void*)"1";
    xz_mfm = (void*)xz_mfn;
    while ((long)((xz_mfm > 0))) {
      xz_mf = (void*)bmul(xz_mf, NULL);
      xz_mfm = (void*)((long)(xz_mfm) - (long)(xz_mfp));
    }
    return (void*)((long)("@@") + (long)(vi(xz_mf)));
  }
  if ((long)((name == "compter_premiers"))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vi("0")));
    }
    xz_cpl = (void*)NULL;
    xz_cp = (void*)0;
    xz_cpk = (void*)2;
    while ((long)((xz_cpk <= xz_cpl))) {
      if ((long)(NULL)) {
        xz_cp = (void*)((long)(xz_cp) + (long)(1));
      }
      xz_cpk = (void*)((long)(xz_cpk) + (long)(1));
    }
    return (void*)((long)("@@") + (long)(vi(NULL)));
  }
  if ((long)((name == "duree"))) {
    if ((long)((n < 1))) {
      return (void*)((long)("@@") + (long)(vs("0 ns")));
    }
    xz_dns = (void*)NULL;
Liste* tmp83 = liste_new(6);
tmp83->data[0] = (long)1;
tmp83->data[1] = (long)1000;
tmp83->data[2] = (long)1000000;
tmp83->data[3] = (long)1000000000;
tmp83->data[4] = (long)60000000000;
tmp83->data[5] = (long)3600000000000;
    xz_dech = (void*)tmp83;
Liste* tmp84 = liste_new(6);
tmp84->data[0] = (long)" ns";
tmp84->data[1] = (long)" µs";
tmp84->data[2] = (long)" ms";
tmp84->data[3] = (long)" s";
tmp84->data[4] = (long)" min";
tmp84->data[5] = (long)" h";
    xz_duni = (void*)tmp84;
    xz_du = (void*)0;
    xz_di = (void*)1;
    while ((long)((xz_di <= 5))) {
      if ((long)((xz_dns >= ((Liste*)xz_dech)->data[(long)xz_di]))) {
        xz_du = (void*)xz_di;
      }
      xz_di = (void*)((long)(xz_di) + (long)(1));
    }
    xz_ddiv = (void*)((Liste*)xz_dech)->data[(long)xz_du];
    xz_dpart = (void*)((long)(xz_dns) / (long)(xz_ddiv));
    xz_dreste = (void*)((long)(xz_dns) % (long)(xz_ddiv));
    if ((long)(((xz_du == 0) || (xz_dreste == 0)))) {
      return (void*)((long)("@@") + (long)(vs(((long)(0) + (long)(((Liste*)xz_duni)->data[(long)xz_du])))));
    }
    xz_dfrac = (void*)((long)(((long)(xz_dreste) * (long)(1000))) / (long)(xz_ddiv));
    xz_dfs = (void*)"";
    xz_dt = (void*)xz_dfrac;
    xz_dj = (void*)0;
    while ((long)((xz_dj < 3))) {
      xz_dfs = (void*)((long)(0) + (long)(xz_dfs));
      xz_dt = (void*)((long)(xz_dt) / (long)(10));
      xz_dj = (void*)((long)(xz_dj) + (long)(1));
    }
    while ((long)(((((Liste*)xz_dfs)->len > 1) && (0 == "0")))) {
      xz_dfs = (void*)NULL;
    }
    return (void*)((long)("@@") + (long)(vs(((long)(((long)(((long)(0) + (long)("."))) + (long)(xz_dfs))) + (long)(((Liste*)xz_duni)->data[(long)xz_du])))));
  }
  if ((long)((name == "fraction"))) {
    if ((long)((n < 2))) {
      return (void*)((long)("@@") + (long)(vi("0")));
    }
    return (void*)((long)("@@") + (long)(rat_make(val_str(((Liste*)a)->data[(long)1]), val_str(((Liste*)a)->data[(long)2]))));
  }
  return (void*)"@@";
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
  return NULL;
}

void* rc_rend(void* pos, void* v) {
  rc_pose(1, v);
  return (void*)pos;
  return NULL;
}

void* rc_val(void) {
  return (void*)"";
  return NULL;
}

void* val_bin(void* op, void* x, void* y) {
  if ((long)((op == "+"))) {
    return (void*)val_add(x, y);
  }
  if ((long)((op == "-"))) {
    return (void*)val_sub(x, y);
  }
  if ((long)((op == "*"))) {
    return (void*)val_mul(x, y);
  }
  if ((long)((op == "/"))) {
    return (void*)val_div(x, y);
  }
  if ((long)(((op == "div") || (op == "//")))) {
    return (void*)val_div_ent(x, y);
  }
  if ((long)(((op == "%") || (op == "mod")))) {
    return (void*)val_mod(x, y);
  }
  if ((long)((op == "^"))) {
    return (void*)val_pow(x, y);
  }
  if ((long)((op == "<"))) {
    return (void*)vb((val_cmp(x, y) < 0));
  }
  if ((long)((op == "<="))) {
    return (void*)vb((val_cmp(x, y) <= 0));
  }
  if ((long)((op == ">"))) {
    return (void*)vb((val_cmp(x, y) > 0));
  }
  if ((long)((op == ">="))) {
    return (void*)vb((val_cmp(x, y) >= 0));
  }
  if ((long)((op == "=="))) {
    return (void*)vb(val_eq(x, y));
  }
  if ((long)((op == "!="))) {
    return (void*)vb((!(val_eq(x, y))));
  }
  if ((long)((op == "et"))) {
    return (void*)vb((val_truth(x) && val_truth(y)));
  }
  if ((long)((op == "ou"))) {
    return (void*)vb((val_truth(x) || val_truth(y)));
  }
  return (void*)vi("0");
  return NULL;
}

void* eval_expr(void* p, void* m, void* base, void* fi) {
  return (void*)0;
  return NULL;
}

void* pack_ret(void* v, void* m) {
Liste* tmp85 = liste_new(1);
tmp85->data[0] = (long)"";
  return (void*)tmp85;
  return NULL;
}

void* unpack_mem(void* p) {
  void* m = NULL;
  void* k = NULL;
Liste* tmp86 = liste_new(1);
tmp86->data[0] = (long)"";
  m = (void*)tmp86;
  k = (void*)2;
  while ((long)((k < ((Liste*)p)->len))) {
liste_joindre((Liste*)m, (long)((Liste*)p)->data[(long)k]);
    m;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)m;
  return NULL;
}

void* rev_enc(void* l) {
  return (void*)"";
  return NULL;
}

void* rev_dec(void* s) {
Liste* tmp87 = liste_new(1);
tmp87->data[0] = (long)"";
  return (void*)tmp87;
  return NULL;
}

void* rev_pousse_txt(void* pile, void* v) {
  return (void*)"";
  return NULL;
}

void* rev_depile_txt(void* pile) {
Liste* tmp88 = liste_new(1);
tmp88->data[0] = (long)"";
  return (void*)tmp88;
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
  void* r = NULL;
  void* n = NULL;
  void* b = NULL;
  void* a = NULL;
  void* fin_f = NULL;
  void* debut_f = NULL;
Liste* tmp89 = liste_new(1);
tmp89->data[0] = (long)"";
  r = (void*)tmp89;
  a = (void*)5;
  b = (void*)a;
  n = (void*)((Liste*)s)->len;
  while ((long)(((b < n) && (0 != "|")))) {
    b = (void*)((long)(b) + (long)(1));
  }
liste_joindre((Liste*)r, (long)0);
  r;
  debut_f = (void*)((long)(b) + (long)(1));
  fin_f = (void*)debut_f;
  while ((long)(((fin_f < n) && (0 != "|")))) {
    fin_f = (void*)((long)(fin_f) + (long)(1));
  }
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
  return NULL;
}

void* rev_dec_etat(void* s) {
  void* p = NULL;
  p = (void*)rev_parties(s);
  return (void*)rev_dec(((Liste*)p)->data[(long)1]);
  return NULL;
}

void* rev_fichiers_du_snap(void* s) {
  void* p = NULL;
  p = (void*)rev_parties(s);
  return (void*)rev_dec(((Liste*)p)->data[(long)2]);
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
Liste* tmp90 = liste_new(1);
tmp90->data[0] = (long)"";
  return (void*)tmp90;
  return NULL;
}

void* rev_restaure_fichiers(void* s, void* noms) {
  void* fs = NULL;
  void* i = NULL;
  fs = (void*)rev_fichiers_du_snap(s);
  i = (void*)1;
  while ((long)(((i < ((Liste*)fs)->len) && (i < ((Liste*)noms)->len)))) {
    NULL;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(i) - (long)(1));
  return NULL;
}

void* rev_est_suivi(void* chemin, void* noms) {
  return (void*)0;
  return NULL;
}

void* rev_refuser(void* cause) {
  return (void*)0;
  return NULL;
}

void* rev_activer(void) {
  return (void*)0;
  return NULL;
}

void* rev_desactiver(void) {
  return (void*)0;
  return NULL;
}

void* rev_suivre(void* chemin) {
  return (void*)0;
  return NULL;
}

void* inverser(void) {
  return (void*)1;
  return NULL;
}

void* revenir_en_arriere(void) {
  return (void*)inverser();
  return NULL;
}

void* rev_journal_taille(void* n) {
  return (void*)n;
  return NULL;
}

void* rev_extraire_chaines(void* txt, void* motif) {
Liste* tmp91 = liste_new(1);
tmp91->data[0] = (long)"";
  return (void*)tmp91;
  return NULL;
}

void* rev_token_est(void* toks, void* nom) {
  return (void*)0;
  return NULL;
}

void* rev_liste_est(void* noms, void* nom) {
  void* i = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)noms)->len))) {
    if ((long)((((Liste*)noms)->data[(long)i] == nom))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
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
  return (void*)"";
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
  return (void*)((long)("s:") + (long)(s));
  return NULL;
}

void* inv_est_entier(void* s) {
  return (void*)0;
  return NULL;
}

void* inv_soustraire(void* v, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_additionner(void* v, void* k) {
  if ((long)(((inv_tag(v) == "i") && inv_est_entier(k)))) {
    return (void*)inv_ent(((long)(0) + (long)(0)));
  }
  return (void*)v;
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
Liste* tmp92 = liste_new(1);
tmp92->data[0] = (long)"";
  return (void*)tmp92;
  return NULL;
}

void* inv_liste_depuis(void* items) {
  return (void*)"";
  return NULL;
}

void* inv_liste_ajouter(void* l, void* v) {
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)("l:") + (long)(0))) + (long)("|"))) + (long)(inv_liste_corps(l)))) + (long)(0))) + (long)(":"))) + (long)(v))) + (long)("|"));
  return NULL;
}

void* inv_liste_dernier(void* l) {
  void* n = NULL;
  void* items = NULL;
  items = (void*)inv_liste_items(l);
  n = (void*)((long)(((Liste*)items)->len) - (long)(1));
  if ((long)((n < 1))) {
    return (void*)"";
  }
  return (void*)((Liste*)items)->data[(long)n];
  return NULL;
}

void* inv_liste_retirer_dernier(void* l) {
  return (void*)"";
  return NULL;
}

void* inv_liste_supprimer(void* l, void* ix) {
  return (void*)"";
  return NULL;
}

void* inv_liste_inserer(void* l, void* ix, void* v) {
  return (void*)"";
  return NULL;
}

void* inv_champ(void* v) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* inv_code_fichier(void* chemin, void* ancien) {
  return (void*)"";
  return NULL;
}

void* inv_code_si(void* cond) {
  return (void*)"";
  return NULL;
}

void* inv_code_boucle(void* n) {
  return (void*)"";
  return NULL;
}

void* inv_lire_champ(void* s) {
  return (void*)"";
  return NULL;
}

void* inv_decode(void* c) {
Liste* tmp93 = liste_new(1);
tmp93->data[0] = (long)"";
  return (void*)tmp93;
  return NULL;
}

void* inv_lire_champ_prefixe(void* s, void* p) {
Liste* tmp94 = liste_new(1);
tmp94->data[0] = (long)"";
  return (void*)tmp94;
  return NULL;
}

void* inv_trace(void) {
Liste* tmp95 = liste_new(1);
tmp95->data[0] = (long)"";
  return (void*)tmp95;
  return NULL;
}

void* inv_ajouter(void* t, void* c) {
liste_joindre((Liste*)t, (long)c);
  t;
  return (void*)t;
  return NULL;
}

void* inv_longueur(void* t) {
  return (void*)0;
  return NULL;
}

void* inv_code(void* t, void* i) {
  return (void*)"";
  return NULL;
}

void* inv_inverser_ordre(void* t) {
Liste* tmp96 = liste_new(1);
tmp96->data[0] = (long)"";
  return (void*)tmp96;
  return NULL;
}

void* inv_boucle(void* corps, void* n) {
Liste* tmp97 = liste_new(1);
tmp97->data[0] = (long)"";
  return (void*)tmp97;
  return NULL;
}

void* inv_si(void* cond, void* etat) {
  return (void*)"";
  return NULL;
}

void* inv_lset(void* m, void* i, void* v) {
Liste* tmp98 = liste_new(1);
tmp98->data[0] = (long)"";
  return (void*)tmp98;
  return NULL;
}

void* inv_est_dans(void* l, void* v) {
  return (void*)0;
  return NULL;
}

void* inv_appliquer_code(void* m, void* c) {
Liste* tmp99 = liste_new(1);
tmp99->data[0] = (long)"";
  return (void*)tmp99;
  return NULL;
}

void* a0(void* s) {
  return (void*)0;
  return NULL;
}

void* inv_position_valeur(void* s) {
Liste* tmp100 = liste_new(1);
tmp100->data[0] = (long)"";
  return (void*)tmp100;
  return NULL;
}

void* inv_executer(void* m, void* t) {
  void* r = NULL;
  void* k = NULL;
  r = (void*)inv_inverser_ordre(t);
  k = (void*)1;
  while ((long)((k <= inv_longueur(r)))) {
    m = (void*)inv_appliquer_code(m, ((Liste*)r)->data[(long)k]);
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)m;
  return NULL;
}

void* inv_canonique(void* m, void* fs, void* noms) {
  void* i = NULL;
  void* parts = NULL;
Liste* tmp101 = liste_new(1);
tmp101->data[0] = (long)"REV-ETAT-1\\n";
  parts = (void*)tmp101;
  i = (void*)1;
  while ((long)((i < ((Liste*)m)->len))) {
liste_joindre((Liste*)parts, (long)((long)(((long)(((long)(0) + (long)(":"))) + (long)(((Liste*)m)->data[(long)i]))) + (long)("\\n")));
    parts;
    i = (void*)((long)(i) + (long)(1));
  }
liste_joindre((Liste*)parts, (long)"FICHIERS\\n");
  parts;
  i = (void*)1;
  while ((long)(((i < ((Liste*)fs)->len) && (i < ((Liste*)noms)->len)))) {
liste_joindre((Liste*)parts, (long)((long)(((long)(((long)(((long)(((long)(((Liste*)noms)->data[(long)i]) + (long)(":"))) + (long)(0))) + (long)(":"))) + (long)(((Liste*)fs)->data[(long)i]))) + (long)("\\n")));
    parts;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)lsrc_rnat_join(parts, 1, ((Liste*)parts)->len);
  return NULL;
}

void* inv_refuser(void* cause) {
  return (void*)0;
  return NULL;
}

void* inv_abs_slot(void* base, void* fi, void* ix) {
  return (void*)0;
  return NULL;
}

void* inv_abs_nom(void* base, void* fi, void* nom) {
  return (void*)0;
  return NULL;
}

void* inv_trace_texte(void* t) {
  void* r = NULL;
  void* k = NULL;
  r = (void*)"# trace-inverses\\n";
  k = (void*)1;
  while ((long)((k <= inv_longueur(t)))) {
    r = (void*)((long)(((long)(((long)(((long)(r) + (long)(0))) + (long)(" "))) + (long)(inv_code(t, k)))) + (long)("\\n"));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  return (void*)"";
  return NULL;
}

void* tmp_journal_pousser(void* pile, void* v) {
  return (void*)"";
  return NULL;
}

void* tmp_etat_journal(void* pile, void* pas) {
  return (void*)"";
  return NULL;
}

void* tmp_variable(void* nom, void* v0) {
Liste* tmp102 = liste_new(1);
tmp102->data[0] = (long)"";
  return (void*)tmp102;
  return NULL;
}

void* tmp_changements(void* variable) {
  return (void*)0;
  return NULL;
}

void* tmp_valeur_courante(void* variable) {
  return (void*)"";
  return NULL;
}

void* tmp_changer(void* variable, void* nv, void* code) {
  void* r = NULL;
  void* it = NULL;
  r = (void*)variable;
  r = (void*)inv_lset(r, 2, tmp_journal_pousser(((Liste*)r)->data[(long)2], tmp_valeur_courante(r)));
  r = (void*)inv_lset(r, 3, tmp_noter(((Liste*)r)->data[(long)3], nv));
  it = (void*)rev_dec(((Liste*)r)->data[(long)4]);
  it = (void*)inv_ajouter(it, code);
  r = (void*)inv_lset(r, 4, rev_enc(it));
  return (void*)r;
  return NULL;
}

void* tmp_changer_delta(void* variable, void* slot, void* delta) {
  void* nv = NULL;
  nv = (void*)inv_additionner(tmp_valeur_courante(variable), delta);
  return (void*)tmp_changer(variable, nv, inv_code_add(slot, delta));
  return NULL;
}

void* tmp_chrono_depuis_deltas(void* inv, void* ancre) {
  void* tag = NULL;
  void* b = NULL;
  void* ct = NULL;
  void* v = NULL;
  void* l = NULL;
  void* d = NULL;
Liste* tmp103 = liste_new(1);
tmp103->data[0] = (long)"";
  l = (void*)tmp103;
liste_joindre((Liste*)l, (long)ancre);
  l;
  v = (void*)ancre;
  ct = (void*)1;
  while ((long)((ct < ((Liste*)inv)->len))) {
    d = (void*)inv_decode(((Liste*)inv)->data[(long)ct]);
    tag = (void*)((Liste*)d)->data[(long)1];
    b = (void*)((Liste*)d)->data[(long)3];
    if ((long)(((tag != "P") && (tag != "M")))) {
      return (void*)"";
    }
    if ((long)((tag == "P"))) {
      v = (void*)inv_additionner(v, b);
    } else {
      v = (void*)inv_soustraire(v, b);
    }
liste_joindre((Liste*)l, (long)v);
    l;
    ct = (void*)((long)(ct) + (long)(1));
  }
  return (void*)rev_enc(l);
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
Liste* tmp104 = liste_new(1);
tmp104->data[0] = (long)"";
  return (void*)tmp104;
  return NULL;
}

void* inv_est_avant(void* chrono, void* index, void* variable, void* valeur) {
  void* attendu = NULL;
  attendu = (void*)valeur;
  if ((long)(inv_est_entier(valeur))) {
    attendu = (void*)inv_ent(NULL);
  }
  return (void*)(inv_etat_a(chrono, index) == attendu);
  return NULL;
}

void* exec_fn(void* m0, void* base, void* fi) {
Liste* tmp105 = liste_new(1);
tmp105->data[0] = (long)"";
  return (void*)tmp105;
  return NULL;
}

void* calculer_purete(void) {
  void* en = NULL;
  void* fin = NULL;
  void* pure = NULL;
  void* st = NULL;
  void* nm = NULL;
  void* tour = NULL;
  void* fn_nops = NULL;
  void* fn_first = NULL;
  void* imp = NULL;
  void* op_len = NULL;
  void* ff = NULL;
  void* ff2 = NULL;
  void* j = NULL;
  void* slot_nom = NULL;
  void* change = NULL;
  void* nf = NULL;
  void* gi = NULL;
  void* fn_soff = NULL;
  void* i = NULL;
  void* t = NULL;
  void* op_start = NULL;
  void* tok = NULL;
  void* fn_nom = NULL;
  nf = (void*)((long)(((Liste*)fn_nom)->len) - (long)(1));
Liste* tmp106 = liste_new(1);
tmp106->data[0] = (long)0;
  pure = (void*)tmp106;
  i = (void*)1;
  while ((long)((i <= nf))) {
liste_joindre((Liste*)pure, (long)1);
    pure;
    i = (void*)((long)(i) + (long)(1));
  }
  tour = (void*)0;
  change = (void*)1;
  while ((long)((change && (tour < 16)))) {
    change = (void*)0;
    tour = (void*)((long)(tour) + (long)(1));
    i = (void*)1;
    while ((long)((i <= nf))) {
      if ((long)((((Liste*)pure)->data[(long)i] == 1))) {
        imp = (void*)0;
        gi = (void*)((long)(((Liste*)fn_first)->data[(long)i]) + (long)(1));
        fin = (void*)((long)(((Liste*)fn_first)->data[(long)i]) + (long)(((Liste*)fn_nops)->data[(long)i]));
        while ((long)(((gi <= fin) && (imp == 0)))) {
          st = (void*)((Liste*)op_start)->data[(long)gi];
          en = (void*)((long)(((long)(st) + (long)(((Liste*)op_len)->data[(long)gi]))) - (long)(1));
          j = (void*)st;
          while ((long)(((j <= en) && (imp == 0)))) {
            t = (void*)((Liste*)tok)->data[(long)j];
            if ((long)((((((((t == "affect") || (t == "affect_ast")) || (t == "afficher")) || (t == "afficher_abstrait")) || (t == "expr")) || (t == "surcharge")) || (t == "appel_surcharge")))) {
              imp = (void*)1;
            }
            if ((long)(((((t == "app") || (t == "appel")) || (t == "appel_rir")) && (j < en)))) {
              ff = (void*)find_fn(((Liste*)tok)->data[(long)((long)(j) + (long)(1))]);
              if ((long)((ff < 1))) {
                imp = (void*)1;
              } else {
                ff2 = (void*)1;
                while ((long)((ff2 < ((Liste*)fn_nom)->len))) {
                  if ((long)(((((Liste*)fn_nom)->data[(long)ff2] == ((Liste*)tok)->data[(long)((long)(j) + (long)(1))]) && (((Liste*)pure)->data[(long)ff2] == 0)))) {
                    imp = (void*)1;
                  }
                  ff2 = (void*)((long)(ff2) + (long)(1));
                }
              }
            }
            if ((long)(((t == "v") && (j < en)))) {
              if ((long)((glob_idx(((Liste*)tok)->data[(long)((long)(j) + (long)(1))]) > 0))) {
                imp = (void*)1;
              }
            }
            if ((long)(((t == "slot") && (j < en)))) {
              nm = (void*)((Liste*)slot_nom)->data[(long)((long)(((Liste*)fn_soff)->data[(long)i]) + (long)(0))];
              if ((long)((glob_idx(nm) > 0))) {
                imp = (void*)1;
              }
            }
            j = (void*)((long)(j) + (long)(1));
          }
          gi = (void*)((long)(gi) + (long)(1));
        }
        if ((long)((imp == 1))) {
          pure = (void*)iset(pure, i, 0);
          change = (void*)1;
        }
      }
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)pure;
  return NULL;
}

void* tok_eg(void* p, void* s) {
  void* tok = NULL;
  if ((long)((((Liste*)tok)->data[(long)p] != s))) {
    return (void*)0;
  }
  return (void*)1;
  return NULL;
}

void* detecter_fib(void* fi) {
  return (void*)0;
  return NULL;
}

void* calculer_fib(void) {
Liste* tmp107 = liste_new(1);
tmp107->data[0] = (long)0;
  return (void*)tmp107;
  return NULL;
}

void* cache_key_of(void* name, void* args) {
  return (void*)"";
  return NULL;
}

void* cache_get(void* key) {
  void* r = NULL;
  void* cache_t = NULL;
  r = (void*)"";
  if ((long)(table_cle_existe((Table*)cache_t, (const char*)key))) {
    r = (void*)((Liste*)cache_t)->data[(long)key];
  }
  return (void*)r;
  return NULL;
}

void* cache_put(void* key, void* v) {
  void* cache_t = NULL;
  void* cache_cap = NULL;
  if ((long)((((Liste*)cache_t)->len < cache_cap))) {
table_inserer((Table*)cache_t, (const char*)key, (long)v);
    cache_t;
  }
  return (void*)0;
  return NULL;
}

void* call_fn_direct(void* m, void* fi, void* args) {
Liste* tmp108 = liste_new(1);
tmp108->data[0] = (long)"";
  return (void*)tmp108;
  return NULL;
}

void* detecter_acc(void* fi) {
  return (void*)0;
  return NULL;
}

void* calculer_acc(void) {
Liste* tmp109 = liste_new(1);
tmp109->data[0] = (long)0;
  return (void*)tmp109;
  return NULL;
}

void* call_fn(void* m, void* name, void* args) {
Liste* tmp110 = liste_new(1);
tmp110->data[0] = (long)"";
  return (void*)tmp110;
  return NULL;
}

void* vt_vide(void) {
  return (void*)0;
  return NULL;
}

void* vt_entier(void) {
  return (void*)0;
  return NULL;
}

void* vt_bool(void) {
  return (void*)0;
  return NULL;
}

void* vt_chaine(void) {
  return (void*)0;
  return NULL;
}

void* vt_liste(void) {
  return (void*)0;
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
Liste* tmp111 = liste_new(1);
tmp111->data[0] = (long)0;
  return (void*)tmp111;
  return NULL;
}

void* v_ent(void* n) {
  void* r = NULL;
Liste* tmp112 = liste_new(2);
tmp112->data[0] = (long)1;
tmp112->data[1] = (long)NULL;
  r = (void*)tmp112;
  return (void*)r;
  return NULL;
}

void* v_boo(void* b) {
Liste* tmp113 = liste_new(1);
tmp113->data[0] = (long)0;
  return (void*)tmp113;
  return NULL;
}

void* v_ch(void* s) {
Liste* tmp114 = liste_new(1);
tmp114->data[0] = (long)0;
  return (void*)tmp114;
  return NULL;
}

void* v_liste(void) {
Liste* tmp115 = liste_new(1);
tmp115->data[0] = (long)0;
  return (void*)tmp115;
  return NULL;
}

void* v_table(void) {
Liste* tmp116 = liste_new(1);
tmp116->data[0] = (long)0;
  return (void*)tmp116;
  return NULL;
}

void* v_bigz(void* signe, void* cnt, void* digits) {
Liste* tmp117 = liste_new(1);
tmp117->data[0] = (long)0;
  return (void*)tmp117;
  return NULL;
}

void* v_err(void* code) {
Liste* tmp118 = liste_new(1);
tmp118->data[0] = (long)0;
  return (void*)tmp118;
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
  return (void*)0;
  return NULL;
}

void* v_ch_code(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(1) + (long)(0))];
  return NULL;
}

void* v_ch_car(void* v, void* k) {
  return (void*)NULL;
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
  return (void*)((Liste*)v)->data[(long)((long)(3) + (long)(0))];
  return NULL;
}

void* v_tab_cle(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* v_tab_val(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* bz_depuis_entier(void* n) {
  void* x = NULL;
  void* r = NULL;
  void* y = NULL;
  void* cnt = NULL;
  void* i = NULL;
  void* s = NULL;
  s = (void*)0;
  x = (void*)NULL;
  if ((long)((x < 0))) {
    s = (void*)((long)(0) - (long)(1));
    x = (void*)((long)(0) - (long)(x));
  }
  cnt = (void*)0;
  y = (void*)x;
  while ((long)((y > 0))) {
    cnt = (void*)((long)(cnt) + (long)(1));
    y = (void*)((long)(y) / (long)(10));
  }
  if ((long)((cnt == 0))) {
    cnt = (void*)1;
  }
Liste* tmp119 = liste_new(3);
tmp119->data[0] = (long)6;
tmp119->data[1] = (long)s;
tmp119->data[2] = (long)cnt;
  r = (void*)tmp119;
  i = (void*)0;
  y = (void*)x;
  while ((long)((i < cnt))) {
liste_joindre((Liste*)r, (long)((long)(y) % (long)(10)));
    r;
    y = (void*)((long)(y) / (long)(10));
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bz_vers_entier(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_texte(void* v) {
  return (void*)"";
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
  return (void*)0;
  return NULL;
}

void* vt_tabav(void) {
  return (void*)12;
  return NULL;
}

void* vt_rope(void) {
  return (void*)0;
  return NULL;
}

void* vt_lstav(void) {
  return (void*)0;
  return NULL;
}

void* tv_copier(void* v, void* debut, void* cnt) {
  void* r = NULL;
  void* k = NULL;
Liste* tmp120 = liste_new(1);
tmp120->data[0] = (long)((Liste*)v)->data[(long)0];
  r = (void*)tmp120;
  k = (void*)1;
  while ((long)((k < 0))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(0) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  void* r = NULL;
  void* k = NULL;
Liste* tmp121 = liste_new(4);
tmp121->data[0] = (long)8;
tmp121->data[1] = (long)NULL;
tmp121->data[2] = (long)NULL;
tmp121->data[3] = (long)NULL;
  r = (void*)tmp121;
  k = (void*)0;
  while ((long)((k < 0))) {
liste_joindre((Liste*)r, (long)((Liste*)digits)->data[(long)((long)(1) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* v_flt_ch(void* s) {
Liste* tmp122 = liste_new(1);
tmp122->data[0] = (long)0;
  return (void*)tmp122;
  return NULL;
}

void* tv_flt_depuis_entier(void* n) {
Liste* tmp123 = liste_new(1);
tmp123->data[0] = (long)0;
  return (void*)tmp123;
  return NULL;
}

void* v_flt_ent(void* n) {
Liste* tmp124 = liste_new(1);
tmp124->data[0] = (long)0;
  return (void*)tmp124;
  return NULL;
}

void* tv_flt_signe(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* tv_flt_exp(void* v) {
  return (void*)0;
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
  return (void*)0;
  return NULL;
}

void* tv_flt_egale_ent(void* v, void* n) {
  void* x = NULL;
  void* r = NULL;
  void* e = NULL;
  void* p = NULL;
  void* k = NULL;
  void* c = NULL;
  c = (void*)tv_flt_coef(NULL);
  e = (void*)((Liste*)v)->data[(long)2];
  x = (void*)0;
  if ((long)((e < 0))) {
    p = (void*)((long)(0) - (long)(e));
    k = (void*)0;
    while ((long)((k < p))) {
      if ((long)((((long)(c) % (long)(10)) != 0))) {
        return (void*)0;
      }
      c = (void*)((long)(c) / (long)(10));
      k = (void*)((long)(k) + (long)(1));
    }
    x = (void*)c;
  } else {
    x = (void*)c;
    k = (void*)0;
    while ((long)((k < e))) {
      x = (void*)((long)(x) * (long)(10));
      k = (void*)((long)(k) + (long)(1));
    }
  }
  if ((long)((((Liste*)v)->data[(long)1] < 0))) {
    x = (void*)((long)(0) - (long)(x));
  }
  r = (void*)0;
  if ((long)((x == 0))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* tv_flt_neg(void* v) {
Liste* tmp125 = liste_new(1);
tmp125->data[0] = (long)0;
  return (void*)tmp125;
  return NULL;
}

void* tv_flt_inverser(void* d, void* cnt) {
Liste* tmp126 = liste_new(1);
tmp126->data[0] = (long)0;
  return (void*)tmp126;
  return NULL;
}

void* tv_flt_add(void* a, void* b) {
  void* sg = NULL;
  void* e = NULL;
  void* y = NULL;
  void* eb = NULL;
  void* cb = NULL;
  void* ca = NULL;
  void* p = NULL;
  void* digits = NULL;
  void* cnt = NULL;
  void* h = NULL;
  void* ea = NULL;
  void* k = NULL;
  void* s = NULL;
  ea = (void*)((Liste*)a)->data[(long)2];
  eb = (void*)((Liste*)b)->data[(long)2];
  e = (void*)ea;
  if ((long)((eb < e))) {
    e = (void*)eb;
  }
  p = (void*)1;
  k = (void*)0;
  while ((long)(((long)((k < ea)) - (long)(e)))) {
    p = (void*)((long)(p) * (long)(10));
    k = (void*)((long)(k) + (long)(1));
  }
  ca = (void*)((long)(tv_flt_coef(NULL)) * (long)(p));
  k = (void*)0;
  p = (void*)1;
  while ((long)(((long)((k < eb)) - (long)(e)))) {
    p = (void*)((long)(p) * (long)(10));
    k = (void*)((long)(k) + (long)(1));
  }
  cb = (void*)((long)(tv_flt_coef(NULL)) * (long)(p));
  if ((long)((((Liste*)a)->data[(long)1] < 0))) {
    ca = (void*)((long)(0) - (long)(ca));
  }
  if ((long)((((Liste*)b)->data[(long)1] < 0))) {
    cb = (void*)((long)(0) - (long)(cb));
  }
  s = (void*)((long)(ca) + (long)(cb));
  sg = (void*)1;
  if ((long)((s < 0))) {
    sg = (void*)((long)(0) - (long)(1));
    s = (void*)((long)(0) - (long)(s));
  }
Liste* tmp127 = liste_new(1);
tmp127->data[0] = (long)0;
  digits = (void*)tmp127;
  cnt = (void*)0;
  y = (void*)s;
  while ((long)((y > 0))) {
liste_joindre((Liste*)digits, (long)((long)(y) % (long)(10)));
    digits;
    y = (void*)((long)(y) / (long)(10));
    cnt = (void*)((long)(cnt) + (long)(1));
  }
  if ((long)((cnt == 0))) {
liste_joindre((Liste*)digits, (long)0);
    digits;
    cnt = (void*)1;
  }
  h = (void*)tv_flt_inverser(digits, cnt);
  return (void*)v_flt(sg, e, cnt, h);
  return NULL;
}

void* tv_flt_mul(void* a, void* b) {
Liste* tmp128 = liste_new(1);
tmp128->data[0] = (long)0;
  return (void*)tmp128;
  return NULL;
}

void* tv_flt_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* v_rat(void* n, void* d) {
Liste* tmp129 = liste_new(1);
tmp129->data[0] = (long)0;
  return (void*)tmp129;
  return NULL;
}

void* tv_rat_num(void* v) {
  void* r = NULL;
  void* k = NULL;
  void* nc = NULL;
  nc = (void*)((Liste*)v)->data[(long)2];
Liste* tmp130 = liste_new(3);
tmp130->data[0] = (long)6;
tmp130->data[1] = (long)((Liste*)v)->data[(long)1];
tmp130->data[2] = (long)nc;
  r = (void*)tmp130;
  k = (void*)0;
  while ((long)((k < nc))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(3) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_rat_den(void* v) {
Liste* tmp131 = liste_new(1);
tmp131->data[0] = (long)0;
  return (void*)tmp131;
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
Liste* tmp132 = liste_new(1);
tmp132->data[0] = (long)0;
  return (void*)tmp132;
  return NULL;
}

void* tv_rat_mul(void* a, void* b) {
  void* x = NULL;
  void* y = NULL;
  x = (void*)((long)(bz_vers_entier(tv_rat_num(NULL))) * (long)(bz_vers_entier(tv_rat_num(NULL))));
  y = (void*)((long)(bz_vers_entier(tv_rat_den(NULL))) * (long)(bz_vers_entier(tv_rat_den(NULL))));
  return (void*)v_rat(x, y);
  return NULL;
}

void* v_cpl(void* re, void* im) {
Liste* tmp133 = liste_new(1);
tmp133->data[0] = (long)0;
  return (void*)tmp133;
  return NULL;
}

void* tv_cpl_re(void* v) {
Liste* tmp134 = liste_new(1);
tmp134->data[0] = (long)0;
  return (void*)tmp134;
  return NULL;
}

void* tv_cpl_im(void* v) {
Liste* tmp135 = liste_new(1);
tmp135->data[0] = (long)0;
  return (void*)tmp135;
  return NULL;
}

void* tv_cpl_conj(void* v) {
Liste* tmp136 = liste_new(1);
tmp136->data[0] = (long)0;
  return (void*)tmp136;
  return NULL;
}

void* tv_cpl_mul(void* a, void* b) {
Liste* tmp137 = liste_new(1);
tmp137->data[0] = (long)0;
  return (void*)tmp137;
  return NULL;
}

void* tv_cpl_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_racine_exacte(void* n) {
  return (void*)0;
  return NULL;
}

void* v_irr(void* n) {
  void* r = NULL;
  void* b = NULL;
  void* out = NULL;
  void* k = NULL;
  r = (void*)tv_racine_exacte(NULL);
  if ((long)((r >= 0))) {
    return (void*)v_ent(r);
  }
  b = (void*)bz_depuis_entier(NULL);
Liste* tmp138 = liste_new(3);
tmp138->data[0] = (long)11;
tmp138->data[1] = (long)((Liste*)b)->data[(long)1];
tmp138->data[2] = (long)((Liste*)b)->data[(long)2];
  out = (void*)tmp138;
  k = (void*)0;
  while ((long)((k < ((Liste*)b)->data[(long)2]))) {
liste_joindre((Liste*)out, (long)((Liste*)b)->data[(long)((long)(3) + (long)(k))]);
    out;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)out;
  return NULL;
}

void* tv_irr_signe(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_irr_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_irr_chiffre(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(3) + (long)(0))];
  return NULL;
}

void* tv_irr_radicande(void* v) {
Liste* tmp139 = liste_new(1);
tmp139->data[0] = (long)0;
  return (void*)tmp139;
  return NULL;
}

void* tv_irr_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* irr_isqrt(void* n) {
  return (void*)"";
  return NULL;
}

void* irr_carre(void* n) {
  void* r = NULL;
  r = (void*)irr_isqrt(n);
  if ((long)((bmul(r, r) == bnorm(n)))) {
    return (void*)1;
  }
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
  void* x = NULL;
  void* y = NULL;
  void* p = NULL;
  x = (void*)irr_rad(a);
  y = (void*)irr_rad(b);
  p = (void*)bmul(x, y);
  if ((long)((irr_carre(p) == 0))) {
    return (void*)"i:0";
  }
  return (void*)irr_norm(badd(badd(x, y), bmul_small(irr_isqrt(p), 2)));
  return NULL;
}

void* irr_sub(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* irr_mul(void* a, void* b) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* v_tabav(void) {
Liste* tmp140 = liste_new(1);
tmp140->data[0] = (long)0;
  return (void*)tmp140;
  return NULL;
}

void* tv_tabav_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_tabav_off(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_tabav_cle(void* v, void* k) {
Liste* tmp141 = liste_new(1);
tmp141->data[0] = (long)0;
  return (void*)tmp141;
  return NULL;
}

void* tv_tabav_val(void* v, void* k) {
Liste* tmp142 = liste_new(1);
tmp142->data[0] = (long)0;
  return (void*)tmp142;
  return NULL;
}

void* tv_tabav_ajouter(void* t, void* cle, void* val) {
Liste* tmp143 = liste_new(1);
tmp143->data[0] = (long)0;
  return (void*)tmp143;
  return NULL;
}

void* tv_tabav_inserer(void* t, void* cle, void* val) {
Liste* tmp144 = liste_new(1);
tmp144->data[0] = (long)0;
  return (void*)tmp144;
  return NULL;
}

void* tv_tabav_idx(void* t, void* cle) {
Liste* tmp145 = liste_new(1);
tmp145->data[0] = (long)0;
  return (void*)tmp145;
  return NULL;
}

void* tv_tabav_cle_existe(void* t, void* cle) {
  return (void*)0;
  return NULL;
}

void* tv_tabav_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* v_rope(void) {
  void* r = NULL;
Liste* tmp146 = liste_new(2);
tmp146->data[0] = (long)13;
tmp146->data[1] = (long)0;
  r = (void*)tmp146;
  return (void*)r;
  return NULL;
}

void* tv_rope_longueur(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* tv_rope_ajouter(void* v, void* s) {
  void* n = NULL;
  void* r = NULL;
  void* k = NULL;
  n = (void*)((Liste*)NULL)->len;
Liste* tmp147 = liste_new(2);
tmp147->data[0] = (long)13;
tmp147->data[1] = (long)((long)(((Liste*)v)->data[(long)1]) + (long)(n));
  r = (void*)tmp147;
  k = (void*)0;
  while ((long)(((long)((k < ((Liste*)NULL)->len)) - (long)(2)))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(2) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)r, (long)n);
  r;
  k = (void*)0;
  while ((long)((k < n))) {
liste_joindre((Liste*)r, (long)0);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  void* s = NULL;
  void* k = NULL;
  s = (void*)"";
  k = (void*)NULL;
  while ((long)((k < 0))) {
    s = (void*)((long)(s) + (long)(0));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)s;
  return NULL;
}

void* v_lstav(void) {
  void* r = NULL;
Liste* tmp148 = liste_new(2);
tmp148->data[0] = (long)14;
tmp148->data[1] = (long)0;
  r = (void*)tmp148;
  return (void*)r;
  return NULL;
}

void* tv_lstav_cnt(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_lstav_off(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_lstav_idx(void* v, void* k) {
  void* o = NULL;
  o = (void*)tv_lstav_off(NULL, NULL);
  return (void*)tv_copier(NULL, ((long)(o) + (long)(1)), ((Liste*)v)->data[(long)o]);
  return NULL;
}

void* tv_lstav_ajouter(void* v, void* e) {
  void* r = NULL;
  void* k = NULL;
Liste* tmp149 = liste_new(2);
tmp149->data[0] = (long)14;
tmp149->data[1] = (long)((long)(((Liste*)v)->data[(long)1]) + (long)(1));
  r = (void*)tmp149;
  k = (void*)0;
  while ((long)(((long)((k < ((Liste*)NULL)->len)) - (long)(2)))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(2) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)r, (long)((Liste*)NULL)->len);
  r;
  k = (void*)0;
  while ((long)((k < ((Liste*)NULL)->len))) {
liste_joindre((Liste*)r, (long)((Liste*)e)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_lstav_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_valeur_texte_brut(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_valeur_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* o_ent(void* n) {
Liste* tmp150 = liste_new(1);
tmp150->data[0] = (long)0;
  return (void*)tmp150;
  return NULL;
}

void* o_boo(void* b) {
Liste* tmp151 = liste_new(1);
tmp151->data[0] = (long)0;
  return (void*)tmp151;
  return NULL;
}

void* o_ch(void* s) {
Liste* tmp152 = liste_new(1);
tmp152->data[0] = (long)0;
  return (void*)tmp152;
  return NULL;
}

void* o_err(void* code) {
Liste* tmp153 = liste_new(1);
tmp153->data[0] = (long)0;
  return (void*)tmp153;
  return NULL;
}

void* o_long(void* v) {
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

void* o_chcode(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_chcar(void* v, void* k) {
  return (void*)NULL;
  return NULL;
}

void* o_lstidx(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(1) + (long)(0))];
  return NULL;
}

void* o_tabcle(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_tabval(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_bzdep(void* n) {
Liste* tmp154 = liste_new(1);
tmp154->data[0] = (long)0;
  return (void*)tmp154;
  return NULL;
}

void* o_bzvers(void* v) {
  return (void*)0;
  return NULL;
}

void* o_bztexte(void* v) {
  return (void*)"";
  return NULL;
}

void* bz_zero(void) {
  void* r = NULL;
Liste* tmp155 = liste_new(4);
tmp155->data[0] = (long)6;
tmp155->data[1] = (long)0;
tmp155->data[2] = (long)1;
tmp155->data[3] = (long)0;
  r = (void*)tmp155;
  return (void*)r;
  return NULL;
}

void* bz_sig(void* v) {
  void* k = NULL;
  k = (void*)((long)(((Liste*)v)->data[(long)2]) - (long)(1));
  while ((long)(((k > 0) && (((Liste*)v)->data[(long)((long)(3) + (long)(k))] == 0)))) {
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)((long)(k) + (long)(1));
  return NULL;
}

void* bz_abs(void* v) {
Liste* tmp156 = liste_new(1);
tmp156->data[0] = (long)0;
  return (void*)tmp156;
  return NULL;
}

void* bz_avec_signe(void* v, void* s) {
Liste* tmp157 = liste_new(1);
tmp157->data[0] = (long)0;
  return (void*)tmp157;
  return NULL;
}

void* bz_cmp_pos(void* a, void* b) {
  void* r = NULL;
  void* x = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* n = NULL;
  void* k = NULL;
  void* na = NULL;
  na = (void*)bz_sig(NULL);
  nb = (void*)bz_sig(NULL);
  n = (void*)na;
  if ((long)((nb < n))) {
    n = (void*)nb;
  }
  r = (void*)0;
  k = (void*)((long)(n) - (long)(1));
  while ((long)(((k >= 0) && (r == 0)))) {
    x = (void*)((Liste*)a)->data[(long)((long)(3) + (long)(k))];
    y = (void*)((Liste*)b)->data[(long)((long)(3) + (long)(k))];
    if ((long)((x > y))) {
      r = (void*)1;
    }
    if ((long)((x < y))) {
      r = (void*)((long)(0) - (long)(1));
    }
    k = (void*)((long)(k) - (long)(1));
  }
  if ((long)((r == 0))) {
    if ((long)((na > nb))) {
      r = (void*)1;
    }
    if ((long)((na < nb))) {
      r = (void*)((long)(0) - (long)(1));
    }
  }
  return (void*)r;
  return NULL;
}

void* bz_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* bz_add_pos(void* a, void* b) {
Liste* tmp158 = liste_new(1);
tmp158->data[0] = (long)0;
  return (void*)tmp158;
  return NULL;
}

void* bz_sub_pos(void* a, void* b) {
Liste* tmp159 = liste_new(1);
tmp159->data[0] = (long)0;
  return (void*)tmp159;
  return NULL;
}

void* bz_add(void* a, void* b) {
Liste* tmp160 = liste_new(1);
tmp160->data[0] = (long)0;
  return (void*)tmp160;
  return NULL;
}

void* bz_neg(void* a) {
  void* r = NULL;
  void* ns = NULL;
  ns = (void*)((long)(0) - (long)(1));
  if ((long)((((Liste*)a)->data[(long)1] < 0))) {
    ns = (void*)0;
  }
  r = (void*)bz_avec_signe(NULL, ns);
  return (void*)r;
  return NULL;
}

void* bz_zeroq(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_odd(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_div2(void* v) {
Liste* tmp161 = liste_new(1);
tmp161->data[0] = (long)0;
  return (void*)tmp161;
  return NULL;
}

void* bz_mul(void* a, void* b) {
Liste* tmp162 = liste_new(1);
tmp162->data[0] = (long)0;
  return (void*)tmp162;
  return NULL;
}

void* bz_div_small(void* v, void* d) {
Liste* tmp163 = liste_new(1);
tmp163->data[0] = (long)0;
  return (void*)tmp163;
  return NULL;
}

void* bz_rest_small(void* v, void* d) {
  return (void*)0;
  return NULL;
}

void* op_add(void* a, void* b) {
  void* r = NULL;
  void* x = NULL;
  void* e = NULL;
  void* y = NULL;
  void* tb = NULL;
  void* ta = NULL;
  ta = (void*)((Liste*)a)->data[(long)0];
  tb = (void*)((Liste*)b)->data[(long)0];
  if ((long)(((ta == 1) && (tb == 1)))) {
    x = (void*)((Liste*)a)->data[(long)1];
    y = (void*)((Liste*)b)->data[(long)1];
    if ((long)(((((x >= ((long)(0) - (long)(1000000000))) && (x <= 1000000000)) && (y >= ((long)(0) - (long)(1000000000)))) && (y <= 1000000000)))) {
      r = (void*)o_ent(((long)(x) + (long)(y)));
      return (void*)r;
    }
    r = (void*)bz_add(o_bzdep(x), o_bzdep(y));
    return (void*)r;
  }
  if ((long)(((ta == 6) && (tb == 6)))) {
    r = (void*)bz_add(NULL, NULL);
    return (void*)r;
  }
  if ((long)(((ta == 1) && (tb == 6)))) {
    r = (void*)bz_add(o_bzdep(((Liste*)a)->data[(long)1]), NULL);
    return (void*)r;
  }
  if ((long)(((ta == 6) && (tb == 1)))) {
    r = (void*)bz_add(NULL, o_bzdep(((Liste*)b)->data[(long)1]));
    return (void*)r;
  }
  e = (void*)o_err(1);
  return (void*)e;
  return NULL;
}

void* op_sub(void* a, void* b) {
Liste* tmp164 = liste_new(1);
tmp164->data[0] = (long)0;
  return (void*)tmp164;
  return NULL;
}

void* bz_neg_si_besoin(void* v) {
Liste* tmp165 = liste_new(1);
tmp165->data[0] = (long)0;
  return (void*)tmp165;
  return NULL;
}

void* op_mul(void* a, void* b) {
Liste* tmp166 = liste_new(1);
tmp166->data[0] = (long)0;
  return (void*)tmp166;
  return NULL;
}

void* op_div(void* a, void* b) {
Liste* tmp167 = liste_new(1);
tmp167->data[0] = (long)0;
  return (void*)tmp167;
  return NULL;
}

void* op_mod(void* a, void* b) {
Liste* tmp168 = liste_new(1);
tmp168->data[0] = (long)0;
  return (void*)tmp168;
  return NULL;
}

void* op_neg(void* a) {
Liste* tmp169 = liste_new(1);
tmp169->data[0] = (long)0;
  return (void*)tmp169;
  return NULL;
}

void* op_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* op_eq(void* a, void* b) {
Liste* tmp170 = liste_new(1);
tmp170->data[0] = (long)0;
  return (void*)tmp170;
  return NULL;
}

void* op_pow(void* a, void* e) {
Liste* tmp171 = liste_new(1);
tmp171->data[0] = (long)0;
  return (void*)tmp171;
  return NULL;
}

void* op_ch_longueur(void* s) {
  void* r = NULL;
  r = (void*)o_ent(o_long(NULL));
  return (void*)r;
  return NULL;
}

void* op_ch_joint(void* a, void* b) {
Liste* tmp172 = liste_new(1);
tmp172->data[0] = (long)0;
  return (void*)tmp172;
  return NULL;
}

void* op_ch_idx(void* s, void* k) {
Liste* tmp173 = liste_new(1);
tmp173->data[0] = (long)0;
  return (void*)tmp173;
  return NULL;
}

void* op_ch_contient(void* s, void* ch) {
Liste* tmp174 = liste_new(1);
tmp174->data[0] = (long)0;
  return (void*)tmp174;
  return NULL;
}

void* op_lst_longueur(void* l) {
Liste* tmp175 = liste_new(1);
tmp175->data[0] = (long)0;
  return (void*)tmp175;
  return NULL;
}

void* op_lst_joindre(void* l, void* x) {
  void* r = NULL;
  void* k = NULL;
  void* val = NULL;
Liste* tmp176 = liste_new(1);
tmp176->data[0] = (long)4;
  r = (void*)tmp176;
  k = (void*)0;
  while ((long)((k < o_long(NULL)))) {
liste_joindre((Liste*)r, (long)o_lstidx(NULL, k));
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  val = (void*)0;
  if ((long)((((Liste*)x)->data[(long)0] == 1))) {
    val = (void*)((Liste*)x)->data[(long)1];
  }
liste_joindre((Liste*)r, (long)val);
  r;
  return (void*)r;
  return NULL;
}

void* op_lst_idx(void* l, void* k) {
  void* r = NULL;
  r = (void*)o_err(7);
  if ((long)(((0 >= 0) && (0 < o_long(NULL))))) {
    r = (void*)o_ent(o_lstidx(NULL, NULL));
  }
  return (void*)r;
  return NULL;
}

void* op_tab_inserer(void* t, void* cle, void* val) {
Liste* tmp177 = liste_new(1);
tmp177->data[0] = (long)0;
  return (void*)tmp177;
  return NULL;
}

void* op_tab_cle_existe(void* t, void* cle) {
Liste* tmp178 = liste_new(1);
tmp178->data[0] = (long)0;
  return (void*)tmp178;
  return NULL;
}

void* op_tab_idx(void* t, void* cle) {
Liste* tmp179 = liste_new(1);
tmp179->data[0] = (long)0;
  return (void*)tmp179;
  return NULL;
}

void* op_afficher(void* v) {
  return (void*)"";
  return NULL;
}

void* bi_base(void) {
  return (void*)0;
  return NULL;
}

void* bi_seuil_karatsuba(void) {
  return (void*)999999;
  return NULL;
}

void* bi_lim_coef(void) {
  return (void*)100000000;
  return NULL;
}

void* bi_normalise(void* signe, void* tmp) {
  void* r = NULL;
  void* sg = NULL;
  void* j = NULL;
  void* n = NULL;
  void* cnt = NULL;
  void* m = NULL;
  void* src = NULL;
  void* k = NULL;
Liste* tmp180 = liste_new(1);
tmp180->data[0] = (long)0;
  src = (void*)tmp180;
  m = (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  j = (void*)0;
  while ((long)((j < m))) {
liste_joindre((Liste*)src, (long)((Liste*)tmp)->data[(long)((long)(1) + (long)(j))]);
    src;
    j = (void*)((long)(j) + (long)(1));
  }
  n = (void*)((long)(((Liste*)src)->len) - (long)(1));
  if ((long)((n < 1))) {
liste_joindre((Liste*)src, (long)0);
    src;
    n = (void*)1;
  }
  k = (void*)((long)(n) - (long)(1));
  while ((long)(((k > 0) && (((Liste*)src)->data[(long)((long)(1) + (long)(k))] == 0)))) {
    k = (void*)((long)(k) - (long)(1));
  }
  cnt = (void*)((long)(k) + (long)(1));
  sg = (void*)NULL;
  if ((long)(((cnt == 1) && (((Liste*)src)->data[(long)1] == 0)))) {
    sg = (void*)0;
  }
Liste* tmp181 = liste_new(2);
tmp181->data[0] = (long)sg;
tmp181->data[1] = (long)cnt;
  r = (void*)tmp181;
  j = (void*)0;
  while ((long)((j < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)src)->data[(long)((long)(1) + (long)(j))]);
    r;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_zero(void) {
Liste* tmp182 = liste_new(1);
tmp182->data[0] = (long)0;
  return (void*)tmp182;
  return NULL;
}

void* bi_un(void) {
Liste* tmp183 = liste_new(1);
tmp183->data[0] = (long)0;
  return (void*)tmp183;
  return NULL;
}

void* bi_depuis_entier(void* n) {
Liste* tmp184 = liste_new(1);
tmp184->data[0] = (long)0;
  return (void*)tmp184;
  return NULL;
}

void* bi_vers_entier(void* v) {
  return (void*)0;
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
  return (void*)((long)(0) - (long)(48));
  return NULL;
}

void* bi_parse_bloc(void* s) {
  return (void*)0;
  return NULL;
}

void* bi_depuis_chaine(void* s) {
Liste* tmp185 = liste_new(1);
tmp185->data[0] = (long)0;
  return (void*)tmp185;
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
Liste* tmp186 = liste_new(1);
tmp186->data[0] = (long)0;
  return (void*)tmp186;
  return NULL;
}

void* bi_avec_signe(void* v, void* s) {
Liste* tmp187 = liste_new(1);
tmp187->data[0] = (long)0;
  return (void*)tmp187;
  return NULL;
}

void* bi_neg(void* v) {
Liste* tmp188 = liste_new(1);
tmp188->data[0] = (long)0;
  return (void*)tmp188;
  return NULL;
}

void* bi_add_pos(void* a, void* b) {
Liste* tmp189 = liste_new(1);
tmp189->data[0] = (long)0;
  return (void*)tmp189;
  return NULL;
}

void* bi_sub_pos(void* a, void* b) {
Liste* tmp190 = liste_new(1);
tmp190->data[0] = (long)0;
  return (void*)tmp190;
  return NULL;
}

void* bi_add(void* a, void* b) {
Liste* tmp191 = liste_new(1);
tmp191->data[0] = (long)0;
  return (void*)tmp191;
  return NULL;
}

void* bi_sub(void* a, void* b) {
Liste* tmp192 = liste_new(1);
tmp192->data[0] = (long)0;
  return (void*)tmp192;
  return NULL;
}

void* bi_add_shift(void* a, void* b, void* decal) {
  void* x = NULL;
  void* r = NULL;
  void* y = NULL;
  void* nb = NULL;
  void* n = NULL;
  void* carry = NULL;
  void* tmp = NULL;
  void* k = NULL;
  void* s = NULL;
  void* na = NULL;
  na = (void*)((Liste*)a)->data[(long)1];
  nb = (void*)((Liste*)b)->data[(long)1];
  n = (void*)na;
  if ((long)((((long)(decal) + (long)(nb)) > n))) {
    n = (void*)((long)(decal) + (long)(nb));
  }
Liste* tmp193 = liste_new(1);
tmp193->data[0] = (long)0;
  tmp = (void*)tmp193;
  carry = (void*)0;
  k = (void*)0;
  while ((long)(((k < n) || (carry > 0)))) {
    x = (void*)0;
    y = (void*)0;
    if ((long)((k < na))) {
      x = (void*)((Liste*)a)->data[(long)((long)(2) + (long)(k))];
    }
    if ((long)((k >= decal))) {
      if ((long)(((long)((k < decal)) + (long)(nb)))) {
        y = (void*)((Liste*)b)->data[(long)((long)(((long)(2) + (long)(k))) - (long)(decal))];
      }
    }
    s = (void*)((long)(((long)(x) + (long)(y))) + (long)(carry));
liste_joindre((Liste*)tmp, (long)((long)(s) % (long)(100000000)));
    tmp;
    carry = (void*)((long)(s) / (long)(100000000));
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_decale(void* a, void* decal) {
Liste* tmp194 = liste_new(1);
tmp194->data[0] = (long)0;
  return (void*)tmp194;
  return NULL;
}

void* bi_mul_small(void* a, void* q) {
  void* x = NULL;
  void* r = NULL;
  void* p = NULL;
  void* carry = NULL;
  void* tmp = NULL;
  void* k = NULL;
  if ((long)((0 == 0))) {
    return (void*)bi_zero();
  }
Liste* tmp195 = liste_new(1);
tmp195->data[0] = (long)0;
  tmp = (void*)tmp195;
  carry = (void*)0;
  k = (void*)0;
  while ((long)(((k < ((Liste*)a)->data[(long)1]) || (carry > 0)))) {
    x = (void*)0;
    if ((long)((k < ((Liste*)a)->data[(long)1]))) {
      x = (void*)((Liste*)a)->data[(long)((long)(2) + (long)(k))];
    }
    p = (void*)((long)(((long)(x) * (long)(0))) + (long)(carry));
liste_joindre((Liste*)tmp, (long)((long)(p) % (long)(100000000)));
    tmp;
    carry = (void*)((long)(p) / (long)(100000000));
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_mul_ecole(void* a, void* b) {
Liste* tmp196 = liste_new(1);
tmp196->data[0] = (long)0;
  return (void*)tmp196;
  return NULL;
}

void* bi_bas(void* a, void* m) {
  void* r = NULL;
  void* tmp = NULL;
  void* k = NULL;
Liste* tmp197 = liste_new(1);
tmp197->data[0] = (long)0;
  tmp = (void*)tmp197;
  k = (void*)0;
  while ((long)(((k < 0) && (k < ((Liste*)a)->data[(long)1])))) {
liste_joindre((Liste*)tmp, (long)((Liste*)a)->data[(long)((long)(2) + (long)(k))]);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_haut(void* a, void* m) {
Liste* tmp198 = liste_new(1);
tmp198->data[0] = (long)0;
  return (void*)tmp198;
  return NULL;
}

void* bi_mul_karatsuba(void* a, void* b) {
Liste* tmp199 = liste_new(1);
tmp199->data[0] = (long)0;
  return (void*)tmp199;
  return NULL;
}

void* bi_mul(void* a, void* b) {
Liste* tmp200 = liste_new(1);
tmp200->data[0] = (long)0;
  return (void*)tmp200;
  return NULL;
}

void* bi_tmp_rev(void* tmp) {
Liste* tmp201 = liste_new(1);
tmp201->data[0] = (long)0;
  return (void*)tmp201;
  return NULL;
}

void* bi_div_small_pos(void* a, void* d) {
Liste* tmp202 = liste_new(1);
tmp202->data[0] = (long)0;
  return (void*)tmp202;
  return NULL;
}

void* bi_rest_small(void* a, void* d) {
  return (void*)0;
  return NULL;
}

void* bi_flat(void* q, void* r) {
  void* f = NULL;
  void* k = NULL;
Liste* tmp203 = liste_new(1);
tmp203->data[0] = (long)((Liste*)q)->data[(long)1];
  f = (void*)tmp203;
  k = (void*)0;
  while ((long)((k < ((Liste*)q)->data[(long)1]))) {
liste_joindre((Liste*)f, (long)((Liste*)q)->data[(long)((long)(2) + (long)(k))]);
    f;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)f, (long)((Liste*)r)->data[(long)1]);
  f;
  k = (void*)0;
  while ((long)((k < ((Liste*)r)->data[(long)1]))) {
liste_joindre((Liste*)f, (long)((Liste*)r)->data[(long)((long)(2) + (long)(k))]);
    f;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)f;
  return NULL;
}

void* bi_flat_q(void* f) {
Liste* tmp204 = liste_new(1);
tmp204->data[0] = (long)0;
  return (void*)tmp204;
  return NULL;
}

void* bi_flat_r(void* f) {
  void* r = NULL;
  void* n = NULL;
  void* cnt = NULL;
  void* pos = NULL;
  void* k = NULL;
  n = (void*)((Liste*)f)->data[(long)0];
  pos = (void*)((long)(1) + (long)(n));
  cnt = (void*)((Liste*)f)->data[(long)pos];
Liste* tmp205 = liste_new(2);
tmp205->data[0] = (long)0;
tmp205->data[1] = (long)cnt;
  r = (void*)tmp205;
  k = (void*)0;
  while ((long)((k < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)f)->data[(long)((long)(((long)(pos) + (long)(1))) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_divmod_pos(void* a, void* b) {
Liste* tmp206 = liste_new(1);
tmp206->data[0] = (long)0;
  return (void*)tmp206;
  return NULL;
}

void* bi_div_pos(void* a, void* b) {
  void* r = NULL;
  void* d = NULL;
  d = (void*)bi_divmod_pos(NULL, NULL);
  r = (void*)bi_flat_q(d);
  return (void*)r;
  return NULL;
}

void* bi_mod_pos(void* a, void* b) {
Liste* tmp207 = liste_new(1);
tmp207->data[0] = (long)0;
  return (void*)tmp207;
  return NULL;
}

void* bi_div(void* a, void* b) {
  void* r = NULL;
  void* sg = NULL;
  void* dm = NULL;
  void* q = NULL;
  void* res = NULL;
  dm = (void*)bi_divmod_pos(bi_abs(NULL), bi_abs(NULL));
  q = (void*)bi_flat_q(dm);
  r = (void*)bi_flat_r(dm);
  sg = (void*)0;
  if ((long)((((Liste*)a)->data[(long)0] != ((Liste*)b)->data[(long)0]))) {
    sg = (void*)((long)(0) - (long)(1));
  }
  if ((long)(((sg < 0) && (bi_zeroq(r) == 0)))) {
    q = (void*)bi_add_pos(q, bi_un());
  }
  res = (void*)bi_avec_signe(q, sg);
  return (void*)res;
  return NULL;
}

void* bi_mod(void* a, void* b) {
Liste* tmp208 = liste_new(1);
tmp208->data[0] = (long)0;
  return (void*)tmp208;
  return NULL;
}

void* bi_pow_binaire(void* a, void* e) {
Liste* tmp209 = liste_new(1);
tmp209->data[0] = (long)0;
  return (void*)tmp209;
  return NULL;
}

void* bi_tab_get(void* tab, void* d) {
Liste* tmp210 = liste_new(1);
tmp210->data[0] = (long)0;
  return (void*)tmp210;
  return NULL;
}

void* bi_tab_ajoute(void* tab, void* v) {
  void* r = NULL;
  void* k = NULL;
Liste* tmp211 = liste_new(1);
tmp211->data[0] = (long)0;
  r = (void*)tmp211;
  k = (void*)1;
  while ((long)((k < ((Liste*)NULL)->len))) {
liste_joindre((Liste*)r, (long)((Liste*)tab)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)0]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)1]);
  r;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)1]))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(2) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_pow(void* a, void* e) {
  void* r = NULL;
  void* car = NULL;
  void* taille = NULL;
  void* j = NULL;
  void* w = NULL;
  void* p = NULL;
  void* pw = NULL;
  void* reste = NULL;
  void* un = NULL;
  void* k = NULL;
  void* fct = NULL;
  void* val = NULL;
  void* d = NULL;
  void* tab = NULL;
  if ((long)((e == 0))) {
    return (void*)bi_un();
  }
  w = (void*)1;
  if ((long)((e >= 256))) {
    w = (void*)2;
  }
  if ((long)((e >= 65536))) {
    w = (void*)4;
  }
  taille = (void*)1;
  k = (void*)0;
  while ((long)((k < w))) {
    taille = (void*)((long)(taille) * (long)(2));
    k = (void*)((long)(k) + (long)(1));
  }
Liste* tmp212 = liste_new(1);
tmp212->data[0] = (long)0;
  tab = (void*)tmp212;
  un = (void*)bi_un();
  tab = (void*)bi_tab_ajoute(tab, un);
  k = (void*)1;
  while ((long)((k < taille))) {
    j = (void*)((long)(k) / (long)(2));
    p = (void*)bi_tab_get(tab, j);
    car = (void*)bi_mul(p, p);
    val = (void*)car;
    if ((long)((((long)(k) % (long)(2)) == 1))) {
      val = (void*)bi_mul(car, NULL);
    }
    tab = (void*)bi_tab_ajoute(tab, val);
    k = (void*)((long)(k) + (long)(1));
  }
  pw = (void*)1;
  while ((long)((((long)(pw) * (long)(taille)) <= 0))) {
    pw = (void*)((long)(pw) * (long)(taille));
  }
  r = (void*)bi_un();
  reste = (void*)NULL;
  while ((long)((pw > 0))) {
    d = (void*)((long)(reste) / (long)(pw));
    reste = (void*)((long)(reste) % (long)(pw));
    j = (void*)0;
    while ((long)((j < w))) {
      r = (void*)bi_mul(r, r);
      j = (void*)((long)(j) + (long)(1));
    }
    fct = (void*)bi_tab_get(tab, d);
    r = (void*)bi_mul(r, fct);
    pw = (void*)((long)(pw) / (long)(taille));
  }
  return (void*)r;
  return NULL;
}

void* bi_gcd_euclide(void* a, void* b) {
Liste* tmp213 = liste_new(1);
tmp213->data[0] = (long)0;
  return (void*)tmp213;
  return NULL;
}

void* bi_top(void* a, void* k) {
Liste* tmp214 = liste_new(1);
tmp214->data[0] = (long)0;
  return (void*)tmp214;
  return NULL;
}

void* bi_comb_big(void* ca, void* a, void* cb, void* b) {
Liste* tmp215 = liste_new(1);
tmp215->data[0] = (long)0;
  return (void*)tmp215;
  return NULL;
}

void* bi_gcd(void* a, void* b) {
  void* sans_progres = NULL;
  void* nB = NULL;
  void* c2 = NULL;
  void* pas = NULL;
  void* nv = NULL;
  void* dm = NULL;
  void* nC = NULL;
  void* A = NULL;
  void* rh = NULL;
  void* B = NULL;
  void* cmp = NULL;
  void* u = NULL;
  void* nD = NULL;
  void* D = NULL;
  void* nu = NULL;
  void* C = NULL;
  void* q = NULL;
  void* v = NULL;
  void* apres = NULL;
  void* g = NULL;
  void* avant = NULL;
  void* t = NULL;
  void* dmh = NULL;
  void* vh = NULL;
  void* ok = NULL;
  void* uh = NULL;
  void* nA = NULL;
  u = (void*)bi_abs(NULL);
  v = (void*)bi_abs(NULL);
  if ((long)((bi_zeroq(u) == 1))) {
    return (void*)v;
  }
  if ((long)((bi_zeroq(v) == 1))) {
    return (void*)u;
  }
  sans_progres = (void*)0;
  while ((long)((1 == 1))) {
    if ((long)((bi_zeroq(v) == 1))) {
      return (void*)u;
    }
    cmp = (void*)bi_cmp_pos(u, v);
    if ((long)((cmp < 0))) {
      t = (void*)u;
      u = (void*)v;
      v = (void*)t;
    }
    if ((long)((((Liste*)u)->data[(long)1] <= 100000))) {
      return (void*)bi_gcd_euclide(u, v);
    }
    uh = (void*)bi_top(u, 4);
    vh = (void*)bi_top(v, 4);
    A = (void*)bi_un();
    B = (void*)bi_zero();
    C = (void*)bi_zero();
    D = (void*)bi_un();
    pas = (void*)0;
    ok = (void*)1;
    while ((long)(((ok == 1) && (pas < 24)))) {
      if ((long)((bi_zeroq(vh) == 1))) {
        ok = (void*)0;
      } else {
        dmh = (void*)bi_divmod_pos(uh, vh);
        q = (void*)bi_flat_q(dmh);
        rh = (void*)bi_flat_r(dmh);
        if ((long)((((Liste*)q)->data[(long)1] > 2))) {
          ok = (void*)0;
        } else {
          nA = (void*)C;
          nB = (void*)D;
          nC = (void*)bi_sub(A, bi_mul(q, C));
          nD = (void*)bi_sub(B, bi_mul(q, D));
          if ((long)(((cnt_limite(nC) == 1) || (cnt_limite(nD) == 1)))) {
            ok = (void*)0;
          } else {
            A = (void*)nA;
            B = (void*)nB;
            C = (void*)nC;
            D = (void*)nD;
            uh = (void*)vh;
            vh = (void*)rh;
            pas = (void*)((long)(pas) + (long)(1));
          }
        }
      }
    }
    if ((long)((pas > 0))) {
      nu = (void*)bi_comb_big(A, u, B, v);
      nv = (void*)bi_comb_big(C, u, D, v);
      u = (void*)nu;
      v = (void*)nv;
      if ((long)((bi_zeroq(v) == 1))) {
        return (void*)u;
      }
      c2 = (void*)bi_cmp_pos(u, v);
      if ((long)((c2 < 0))) {
        t = (void*)u;
        u = (void*)v;
        v = (void*)t;
      }
    }
    avant = (void*)((long)(((Liste*)u)->data[(long)1]) + (long)(((Liste*)v)->data[(long)1]));
    dm = (void*)bi_divmod_pos(u, v);
    u = (void*)v;
    v = (void*)bi_flat_r(dm);
    apres = (void*)((long)(((Liste*)u)->data[(long)1]) + (long)(((Liste*)v)->data[(long)1]));
    if ((long)((apres >= avant))) {
      sans_progres = (void*)((long)(sans_progres) + (long)(1));
    } else {
      sans_progres = (void*)0;
    }
    if ((long)((sans_progres >= 6))) {
      g = (void*)bi_gcd_euclide(u, v);
      return (void*)g;
    }
  }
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
  return (void*)5;
  return NULL;
}

void* gc_c_libere(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_reuse(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_pic(void) {
  return (void*)8;
  return NULL;
}

void* gc_c_vivants(void) {
  return (void*)0;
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
  return (void*)12;
  return NULL;
}

void* gc_nouveau(void) {
Table* tmp216 = table_new();
  return (void*)tmp216;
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
  return (void*)((Liste*)m)->data[(long)gc_c_tete()];
  return NULL;
}

void* gc_queue(void* m) {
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
  return (void*)((Liste*)m)->data[(long)gc_c_reuse()];
  return NULL;
}

void* gc_pic_vivants(void* m) {
  return NULL;
}

void* gc_nb_vivants(void* m) {
  return NULL;
}

void* gc_saves(void* m) {
  return NULL;
}

void* gc_restores(void* m) {
  return NULL;
}

void* gc_frais(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_fresh()];
  return NULL;
}

void* gc_compteurs(void* m) {
  return NULL;
}

void* t_xor32(void* a, void* b) {
  void* r = NULL;
  void* bit = NULL;
  void* k = NULL;
  r = (void*)0;
  bit = (void*)1;
  k = (void*)0;
  while ((long)((k < 32))) {
    if ((long)((((long)(((long)(0) / (long)(bit))) % (long)(2)) != ((long)(((long)(0) / (long)(bit))) % (long)(2))))) {
      r = (void*)((long)(r) + (long)(bit));
    }
    bit = (void*)((long)(bit) * (long)(2));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* t_melange(void* hh, void* hl, void* out) {
  return (void*)0;
  return NULL;
}

void* t_bit(void* hh, void* hl, void* prof) {
  void* x = NULL;
  void* s = NULL;
  void* k = NULL;
  x = (void*)NULL;
  s = (void*)((long)(31) - (long)(0));
  if ((long)((0 >= 32))) {
    x = (void*)NULL;
    s = (void*)((long)(63) - (long)(0));
  }
  k = (void*)0;
  while ((long)((k < s))) {
    x = (void*)((long)(x) / (long)(2));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(x) % (long)(2));
  return NULL;
}

void* t_pgcd(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* t_hash(void* cle, void* out) {
  return (void*)0;
  return NULL;
}

void* t_cle_egale(void* fl, void* cl, void* kid, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_encode_cle(void* cl, void* fl, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_stock_valeur(void* vl, void* val) {
liste_joindre((Liste*)vl, (long)0);
  vl;
  return (void*)((long)(((Liste*)vl)->len) - (long)(1));
  return NULL;
}

void* t_nd_lire(void* nd, void* id, void* champ) {
  return (void*)0;
  return NULL;
}

void* t_nd_neuf(void* nd, void* l, void* r, void* hl, void* vr, void* hh, void* kid) {
  return (void*)0;
  return NULL;
}

void* t_ins_chaine(void* nd, void* cl, void* fl, void* id, void* hh, void* hl, void* kid, void* vr, void* cle, void* sup) {
  void* eg = NULL;
  void* fvr = NULL;
  void* nk = NULL;
  void* nv = NULL;
  void* ch = NULL;
  void* fk = NULL;
  void* fhl = NULL;
  void* nch = NULL;
  void* fhh = NULL;
  if ((long)((id == 0))) {
    return (void*)t_nd_neuf(nd, 0, 0, hl, vr, hh, kid);
  }
  fhh = (void*)t_nd_lire(nd, id, 4);
  fhl = (void*)t_nd_lire(nd, id, 2);
  fk = (void*)t_nd_lire(nd, id, 5);
  fvr = (void*)t_nd_lire(nd, id, 3);
  ch = (void*)t_nd_lire(nd, id, 1);
  eg = (void*)0;
  if ((long)((fk >= 0))) {
    if ((long)(((fhh == hh) && (fhl == hl)))) {
      eg = (void*)t_cle_egale(fl, cl, fk, cle);
    }
  }
  if ((long)((eg == 1))) {
    nk = (void*)fk;
    nv = (void*)vr;
    if ((long)((sup == 1))) {
      nk = (void*)((long)(0) - (long)(1));
      nv = (void*)0;
    }
    return (void*)t_nd_neuf(nd, 0, ch, fhl, nv, fhh, nk);
  }
  nch = (void*)t_ins_chaine(nd, cl, fl, ch, hh, hl, kid, vr, cle, sup);
  return (void*)t_nd_neuf(nd, 0, nch, fhl, fvr, fhh, fk);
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
  void* kid = NULL;
  void* h = NULL;
  void* vr = NULL;
  void* nv = NULL;
  void* z = NULL;
  void* hl = NULL;
  void* hh = NULL;
Liste* tmp217 = liste_new(1);
tmp217->data[0] = (long)0;
  h = (void*)tmp217;
  t_hash(cle, h);
  hh = (void*)((Liste*)h)->data[(long)1];
  hl = (void*)((Liste*)h)->data[(long)2];
Liste* tmp218 = liste_new(1);
tmp218->data[0] = (long)0;
  z = (void*)tmp218;
  vr = (void*)t_idx_rec(nd, cl, fl, 0, racine, hh, hl, cle, z);
  kid = (void*)((long)(0) - (long)(1));
  if ((long)((vr < 0))) {
    kid = (void*)t_encode_cle(cl, fl, cle);
  }
  nv = (void*)t_stock_valeur(vl, val);
  return (void*)t_ins_rec(nd, cl, fl, 0, racine, hh, hl, kid, nv, cle, 0);
  return NULL;
}

void* t_cle_existe(void* nd, void* cl, void* fl, void* racine, void* cle) {
  void* r = NULL;
  void* h = NULL;
  void* vr = NULL;
  void* z = NULL;
Liste* tmp219 = liste_new(1);
tmp219->data[0] = (long)0;
  h = (void*)tmp219;
  t_hash(cle, h);
Liste* tmp220 = liste_new(1);
tmp220->data[0] = (long)0;
  z = (void*)tmp220;
  vr = (void*)t_idx_rec(nd, cl, fl, 0, racine, ((Liste*)h)->data[(long)1], ((Liste*)h)->data[(long)2], cle, z);
  r = (void*)0;
  if ((long)((vr >= 0))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* t_idx(void* nd, void* cl, void* vl, void* fl, void* racine, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_supprimer(void* nd, void* cl, void* vl, void* fl, void* racine, void* cle) {
  return (void*)0;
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
  void* kid = NULL;
  void* n = NULL;
  void* cnt = NULL;
  void* p = NULL;
  void* t = NULL;
  void* k = NULL;
Liste* tmp221 = liste_new(1);
tmp221->data[0] = (long)0;
  p = (void*)tmp221;
  t_collecter(nd, racine, p);
Liste* tmp222 = liste_new(1);
tmp222->data[0] = (long)0;
  t = (void*)tmp222;
  n = (void*)t_trier(p, t);
  k = (void*)0;
  cnt = (void*)0;
  while ((long)((k < n))) {
    kid = (void*)((Liste*)t)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(k))];
    if ((long)((kid >= 0))) {
liste_joindre((Liste*)sortie, (long)((Liste*)vl)->data[(long)((Liste*)t)->data[(long)((long)(((long)(2) + (long)(2))) * (long)(k))]]);
      sortie;
      cnt = (void*)((long)(cnt) + (long)(1));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)cnt;
  return NULL;
}

void* cr_etat(void) {
  return (void*)0;
  return NULL;
}

void* cr_feuille_kind(void) {
  return (void*)1;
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
  return (void*)((Liste*)a)->data[(long)((long)(cr_idx_etat(NULL)) + (long)(2))];
  return NULL;
}

void* cr_cache_long(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_longueur(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_hauteur_racine(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_dernier_noeud(void* a) {
  return (void*)0;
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
  return (void*)0;
  return NULL;
}

void* cr_h(void* a, void* k) {
  return (void*)((Liste*)a)->data[(long)((long)(0) + (long)(4))];
  return NULL;
}

void* cr_maj(void* a, void* rac, void* cache, void* clong, void* lng, void* haut, void* dernier) {
Liste* tmp223 = liste_new(1);
tmp223->data[0] = (long)0;
  return (void*)tmp223;
  return NULL;
}

void* cr_creer(void) {
Liste* tmp224 = liste_new(1);
tmp224->data[0] = (long)0;
  return (void*)tmp224;
  return NULL;
}

void* cr_noeud(void* a, void* g, void* d) {
  void* ng = NULL;
  void* nd = NULL;
  void* hd = NULL;
  void* idx = NULL;
  void* hg = NULL;
  void* h = NULL;
  ng = (void*)0;
  nd = (void*)0;
  hg = (void*)0;
  hd = (void*)0;
  h = (void*)1;
  if ((long)((0 != 0))) {
    ng = (void*)cr_n(NULL, NULL);
    hg = (void*)cr_h(NULL, NULL);
    h = (void*)hg;
  }
  if ((long)((0 != 0))) {
    nd = (void*)cr_n(NULL, NULL);
    hd = (void*)cr_h(NULL, NULL);
    if ((long)((hd > h))) {
      h = (void*)hd;
    }
  }
  h = (void*)((long)(h) + (long)(1));
  idx = (void*)((Liste*)NULL)->len;
liste_joindre((Liste*)NULL, (long)cr_concat_kind());
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)((long)(ng) + (long)(nd)));
  NULL;
liste_joindre((Liste*)NULL, (long)h);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
  return (void*)cr_maj(NULL, idx, 0, 0, ((long)(ng) + (long)(nd)), h, idx);
  return NULL;
}

void* cr_feuille(void* a, void* s) {
Liste* tmp225 = liste_new(1);
tmp225->data[0] = (long)0;
  return (void*)tmp225;
  return NULL;
}

void* cr_equilibrer(void* a, void* r) {
  void* hdd = NULL;
  void* dg = NULL;
  void* hgg = NULL;
  void* gg = NULL;
  void* dd = NULL;
  void* hd = NULL;
  void* dgr = NULL;
  void* dgl = NULL;
  void* hdg = NULL;
  void* nd = NULL;
  void* nl = NULL;
  void* ar = NULL;
  void* gr = NULL;
  void* hgd = NULL;
  void* gl = NULL;
  void* g = NULL;
  void* gd = NULL;
  void* hg = NULL;
  void* d = NULL;
  g = (void*)cr_g(NULL, NULL);
  d = (void*)cr_d(NULL, NULL);
  hg = (void*)0;
  hd = (void*)0;
  if ((long)((g != 0))) {
    hg = (void*)cr_h(NULL, g);
  }
  if ((long)((d != 0))) {
    hd = (void*)cr_h(NULL, d);
  }
  if ((long)((((long)(hg) - (long)(hd)) > 1))) {
    gg = (void*)cr_g(NULL, g);
    gd = (void*)cr_d(NULL, g);
    hgg = (void*)0;
    hgd = (void*)0;
    if ((long)((gg != 0))) {
      hgg = (void*)cr_h(NULL, gg);
    }
    if ((long)((gd != 0))) {
      hgd = (void*)cr_h(NULL, gd);
    }
    if ((long)((hgg >= hgd))) {
      ar = (void*)cr_noeud(NULL, gd, d);
      return (void*)cr_noeud(ar, gg, cr_racine(ar));
    }
    gl = (void*)cr_g(NULL, gd);
    gr = (void*)cr_d(NULL, gd);
    ar = (void*)cr_noeud(NULL, gg, gl);
    nl = (void*)cr_racine(ar);
    ar = (void*)cr_noeud(ar, gr, d);
    return (void*)cr_noeud(ar, nl, cr_racine(ar));
  }
  if ((long)((((long)(hd) - (long)(hg)) > 1))) {
    dg = (void*)cr_g(NULL, d);
    dd = (void*)cr_d(NULL, d);
    hdg = (void*)0;
    hdd = (void*)0;
    if ((long)((dg != 0))) {
      hdg = (void*)cr_h(NULL, dg);
    }
    if ((long)((dd != 0))) {
      hdd = (void*)cr_h(NULL, dd);
    }
    if ((long)((hdd >= hdg))) {
      ar = (void*)cr_noeud(NULL, g, dg);
      return (void*)cr_noeud(ar, cr_racine(ar), dd);
    }
    dgl = (void*)cr_g(NULL, dg);
    dgr = (void*)cr_d(NULL, dg);
    ar = (void*)cr_noeud(NULL, dgr, dd);
    nd = (void*)cr_racine(ar);
    ar = (void*)cr_noeud(ar, g, dgl);
    return (void*)cr_noeud(ar, cr_racine(ar), nd);
  }
  return (void*)NULL;
  return NULL;
}

void* cr_join(void* a, void* x, void* y) {
Liste* tmp226 = liste_new(1);
tmp226->data[0] = (long)0;
  return (void*)tmp226;
  return NULL;
}

void* cr_concat(void* a, void* x, void* y) {
Liste* tmp227 = liste_new(1);
tmp227->data[0] = (long)0;
  return (void*)tmp227;
  return NULL;
}

void* cr_aplatir_rec(void* a, void* k) {
Liste* tmp228 = liste_new(1);
tmp228->data[0] = (long)0;
  return (void*)tmp228;
  return NULL;
}

void* cr_aplatir(void* a) {
  void* lng = NULL;
  void* cnt = NULL;
  void* haut = NULL;
  void* debut = NULL;
  void* rac = NULL;
  void* dern = NULL;
  void* ar = NULL;
  if ((long)((cr_cache_debut(NULL) != 0))) {
    return (void*)NULL;
  }
  rac = (void*)cr_racine(NULL);
  if ((long)((rac == 0))) {
    return (void*)cr_maj(NULL, 0, 0, 0, 0, 0, 0);
  }
  lng = (void*)cr_longueur(NULL);
  haut = (void*)cr_hauteur_racine(NULL);
  dern = (void*)cr_dernier_noeud(NULL);
  debut = (void*)((Liste*)NULL)->len;
  ar = (void*)cr_aplatir_rec(NULL, rac);
  cnt = (void*)((long)(((Liste*)ar)->len) - (long)(debut));
  return (void*)cr_maj(ar, rac, debut, cnt, lng, haut, dern);
  return NULL;
}

void* cr_codes(void* a) {
Liste* tmp229 = liste_new(1);
tmp229->data[0] = (long)0;
  return (void*)tmp229;
  return NULL;
}

void* cr_collecter(void* a, void* k, void* debut, void* fin, void* pos, void* acc) {
Liste* tmp230 = liste_new(1);
tmp230->data[0] = (long)0;
  return (void*)tmp230;
  return NULL;
}

void* cr_codes_chaine(void* c, void* debut, void* fin) {
  return (void*)"";
  return NULL;
}

void* cr_tranche(void* a, void* debut, void* fin) {
  void* lng = NULL;
  void* j = NULL;
  void* cl = NULL;
  void* codes = NULL;
  void* cd = NULL;
  lng = (void*)cr_longueur(NULL);
  if ((long)((0 > lng))) {
    fin = (void*)lng;
  }
  if ((long)((0 >= 0))) {
    return (void*)"";
  }
Liste* tmp231 = liste_new(1);
tmp231->data[0] = (long)0;
  codes = (void*)tmp231;
  cd = (void*)cr_cache_debut(NULL);
  cl = (void*)cr_cache_long(NULL);
  if ((long)(((cd != 0) && (0 <= cl)))) {
    j = (void*)NULL;
    while ((long)((j < 0))) {
liste_joindre((Liste*)codes, (long)((Liste*)a)->data[(long)((long)(cd) + (long)(j))]);
      codes;
      j = (void*)((long)(j) + (long)(1));
    }
  } else {
    codes = (void*)cr_collecter(NULL, cr_racine(NULL), NULL, NULL, 0, codes);
  }
  return (void*)cr_codes_chaine(codes, 0, ((long)(((Liste*)codes)->len) - (long)(1)));
  return NULL;
}

void* cr_comparer(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* cr_egal(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* rose_u_long(void* l) {
  return (void*)0;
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
Liste* tmp232 = liste_new(1);
tmp232->data[0] = (long)0;
  return (void*)tmp232;
  return NULL;
}

void* u_cps(void* s) {
Liste* tmp233 = liste_new(1);
tmp233->data[0] = (long)0;
  return (void*)tmp233;
  return NULL;
}

void* u_bytes(void* s) {
  void* r = NULL;
  void* e = NULL;
  void* j = NULL;
  void* cps = NULL;
  void* k = NULL;
  cps = (void*)u_cps(NULL);
Liste* tmp234 = liste_new(1);
tmp234->data[0] = (long)0;
  r = (void*)tmp234;
  k = (void*)0;
  while ((long)((k < 0))) {
    e = (void*)u_encode(u_get(cps, k));
    j = (void*)0;
    while ((long)((j < 0))) {
liste_joindre((Liste*)r, (long)u_get(e, j));
      r;
      j = (void*)((long)(j) + (long)(1));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* u_points(void* bytes) {
Liste* tmp235 = liste_new(1);
tmp235->data[0] = (long)0;
  return (void*)tmp235;
  return NULL;
}

void* u_texte(void* cps) {
  void* r = NULL;
  void* k = NULL;
  r = (void*)"";
  k = (void*)0;
  while ((long)((k < 0))) {
    r = (void*)((long)(r) + (long)(0));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* u_brut(void* bytes) {
  void* r = NULL;
  void* k = NULL;
  r = (void*)"";
  k = (void*)0;
  while ((long)((k < 0))) {
    r = (void*)((long)(r) + (long)(octet_brut(u_get(NULL, k))));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* u_longueur(void* s) {
  return (void*)0;
  return NULL;
}

void* u_idx(void* s, void* pos) {
  void* p = NULL;
  p = (void*)u_points(u_bytes(NULL));
  if ((long)(((0 < 0) || (0 >= 0)))) {
    return (void*)((long)(0) - (long)(1));
  }
  return (void*)u_get(p, NULL);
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
  return (void*)0;
  return NULL;
}

void* u_caractere(void* cp) {
  return (void*)"";
  return NULL;
}

void* u_tab(void) {
Liste* tmp236 = liste_new(1);
tmp236->data[0] = (long)0;
  return (void*)tmp236;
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
  return (void*)2;
  return NULL;
}

void* fx_tag_ch(void) {
  return (void*)3;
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
  return (void*)0;
  return NULL;
}

void* fx_err_exec(void) {
  return (void*)0;
  return NULL;
}

void* fx_err_indispo(void) {
  return (void*)6;
  return NULL;
}

void* fx_erreur_texte(void* c) {
  if ((long)((0 == 1))) {
    return (void*)"symbole inconnu";
  }
  if ((long)((0 == 2))) {
    return (void*)"arite incorrecte";
  }
  if ((long)((0 == 3))) {
    return (void*)"type incorrect";
  }
  if ((long)((0 == 4))) {
    return (void*)"execution impossible";
  }
  if ((long)((0 == 6))) {
    return (void*)"primitive non disponible sous G5";
  }
  return (void*)"erreur inconnue";
  return NULL;
}

void* fx_vide(void) {
  void* r = NULL;
Liste* tmp237 = liste_new(1);
tmp237->data[0] = (long)0;
  r = (void*)tmp237;
  return (void*)r;
  return NULL;
}

void* fx_ent(void* n) {
Liste* tmp238 = liste_new(1);
tmp238->data[0] = (long)0;
  return (void*)tmp238;
  return NULL;
}

void* fx_boo(void* b) {
Liste* tmp239 = liste_new(1);
tmp239->data[0] = (long)0;
  return (void*)tmp239;
  return NULL;
}

void* fx_boo2(void* b) {
Liste* tmp240 = liste_new(1);
tmp240->data[0] = (long)0;
  return (void*)tmp240;
  return NULL;
}

void* fx_err(void* c) {
Liste* tmp241 = liste_new(1);
tmp241->data[0] = (long)0;
  return (void*)tmp241;
  return NULL;
}

void* fx_ch(void* s) {
Liste* tmp242 = liste_new(1);
tmp242->data[0] = (long)0;
  return (void*)tmp242;
  return NULL;
}

void* fx_tag(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_ent_val(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* fx_boo_val(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_est_vide(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_est_err(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_err_code(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* fx_ch_long(void* v) {
  return (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  return NULL;
}

void* fx_ch_code(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(1) + (long)(0))];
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
  return (void*)0;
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
  if ((long)((0 == 0))) {
    return (void*)"cc";
  }
  if ((long)((0 == 1))) {
    return (void*)"c";
  }
  if ((long)((0 == 2))) {
    return (void*)"";
  }
  if ((long)((0 == 3))) {
    return (void*)"e";
  }
  if ((long)((0 == 4))) {
    return (void*)"x";
  }
  if ((long)((0 == 5))) {
    return (void*)"e";
  }
  if ((long)((0 == 6))) {
    return (void*)"c";
  }
  if ((long)((0 == 7))) {
    return (void*)"c";
  }
  if ((long)((0 == 8))) {
    return (void*)"ec";
  }
  if ((long)((0 == 9))) {
    return (void*)"ecc";
  }
  if ((long)((0 == 10))) {
    return (void*)"eccc";
  }
  return (void*)"";
  return NULL;
}

void* fx_sym_ret(void* k) {
  return (void*)"";
  return NULL;
}

void* fx_trouver(void* nom) {
  return (void*)0;
  return NULL;
}

void* fx_type_ok(void* v, void* code) {
  return (void*)0;
  return NULL;
}

void* fx_sysfs_secondes(void) {
  void* n = NULL;
  void* s = NULL;
  s = (void*)NULL;
  n = (void*)NULL;
  if ((long)((n <= 0))) {
    return (void*)0;
  }
  return (void*)n;
  return NULL;
}

void* fx_temps_secondes(void) {
  return (void*)0;
  return NULL;
}

void* fx_nat_ecrire_bytes(void* a0, void* a1) {
  void* p = NULL;
  void* d = NULL;
  p = (void*)fx_ch_de(a0);
  d = (void*)fx_ch_de(a1);
  NULL;
  return (void*)fx_ent(0);
  return NULL;
}

void* fx_nat_lire_texte(void* a0) {
  void* s = NULL;
  void* p = NULL;
  p = (void*)fx_ch_de(a0);
  s = (void*)NULL;
  if ((long)((((Liste*)s)->len == 0))) {
    return (void*)fx_err(fx_err_exec());
  }
  return (void*)fx_ch(s);
  return NULL;
}

void* fx_nat_temps(void) {
  return (void*)fx_ent(fx_temps_secondes());
  return NULL;
}

void* fx_nat_hasard(void* a0) {
Liste* tmp243 = liste_new(1);
tmp243->data[0] = (long)0;
  return (void*)tmp243;
  return NULL;
}

void* fx_nat_chaine(void* a0) {
Liste* tmp244 = liste_new(1);
tmp244->data[0] = (long)0;
  return (void*)tmp244;
  return NULL;
}

void* fx_nat_graine(void* a0) {
  NULL;
  return (void*)fx_vide();
  return NULL;
}

void* fx_eval_simple(void* e) {
  void* j = NULL;
  void* n = NULL;
  void* g = NULL;
  void* p = NULL;
  void* b = NULL;
  void* a = NULL;
  void* c = NULL;
  void* k = NULL;
  void* op = NULL;
  n = (void*)((Liste*)NULL)->len;
  k = (void*)1;
  op = (void*)"";
  while ((long)((k < n))) {
    c = (void*)NULL;
    if ((long)(((c == "+") || (c == "-")))) {
      op = (void*)c;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((op == ""))) {
    return (void*)NULL;
  }
  p = (void*)1;
  g = (void*)0;
  j = (void*)1;
  while ((long)((j < n))) {
    c = (void*)NULL;
    if ((long)((c == op))) {
      g = (void*)j;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  a = (void*)NULL;
  b = (void*)NULL;
  if ((long)((op == "+"))) {
    return (void*)NULL;
  }
  return (void*)NULL;
  return NULL;
}

void* fx_nat_eval_expr(void* a0) {
  return (void*)fx_ch(fx_eval_simple(fx_ch_de(a0)));
  return NULL;
}

void* ffi_appeler(void* nom, void* nb, void* a0, void* a1) {
Liste* tmp245 = liste_new(1);
tmp245->data[0] = (long)0;
  return (void*)tmp245;
  return NULL;
}

void* ffi_ecrire_bytes(void* chemin, void* octets) {
Liste* tmp246 = liste_new(1);
tmp246->data[0] = (long)0;
  return (void*)tmp246;
  return NULL;
}

void* ffi_lire_texte(void* chemin) {
Liste* tmp247 = liste_new(1);
tmp247->data[0] = (long)0;
  return (void*)tmp247;
  return NULL;
}

void* ffi_temps(void) {
  return (void*)ffi_appeler("temps", 0, fx_vide(), fx_vide());
  return NULL;
}

void* ffi_hasard(void* n) {
Liste* tmp248 = liste_new(1);
tmp248->data[0] = (long)0;
  return (void*)tmp248;
  return NULL;
}

void* ffi_chaine(void* v) {
  return (void*)ffi_appeler("chaine", 1, NULL, fx_vide());
  return NULL;
}

void* ffi_graine(void* n) {
Liste* tmp249 = liste_new(1);
tmp249->data[0] = (long)0;
  return (void*)tmp249;
  return NULL;
}

void* ffi_eval_expr(void* expr) {
  return (void*)ffi_appeler("eval_expr", 1, fx_ch(NULL), fx_vide());
  return NULL;
}

void* sc_chemin_horloge(void) {
  return (void*)"";
  return NULL;
}

void* sc_temps_natif_actif(void) {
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
  return (void*)0;
  return NULL;
}

void* sc_ecrire_octets(void* chemin, void* donnees) {
  return (void*)0;
  return NULL;
}

void* sc_lire_fichier(void* chemin) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* sc_syscall_emis(void* k) {
  return (void*)0;
  return NULL;
}

void* sc_syscall_trouver(void* nom) {
  void* k = NULL;
  k = (void*)0;
  while ((long)((k < sc_nb_syscalls()))) {
    if ((long)((sc_syscall_nom(k) == 0))) {
      return (void*)k;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* rep_vtag(void* v) {
  return (void*)"";
  return NULL;
}

void* rep_vpay(void* v) {
  if ((long)((((Liste*)v)->len < 2))) {
    return (void*)"";
  }
  return (void*)NULL;
  return NULL;
}

void* rep_digit_at(void* s, void* i) {
  return (void*)0;
  return NULL;
}

void* rep_bnorm(void* a) {
  return (void*)"";
  return NULL;
}

void* rep_babs(void* a) {
  return (void*)"";
  return NULL;
}

void* rep_bneg(void* a) {
  if ((long)((a == "0"))) {
    return (void*)"0";
  }
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    return (void*)NULL;
  }
  return (void*)((long)("-") + (long)(a));
  return NULL;
}

void* rep_bcmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* rep_badd_pos(void* a, void* b) {
  void* r = NULL;
  void* j = NULL;
  void* carry = NULL;
  void* i = NULL;
  void* s = NULL;
  i = (void*)((long)(((Liste*)a)->len) - (long)(1));
  j = (void*)((long)(((Liste*)b)->len) - (long)(1));
  carry = (void*)0;
  r = (void*)"";
  while ((long)((((i >= 0) || (j >= 0)) || (carry > 0)))) {
    s = (void*)carry;
    if ((long)((i >= 0))) {
      s = (void*)((long)(s) + (long)(rep_digit_at(a, i)));
    }
    if ((long)((j >= 0))) {
      s = (void*)((long)(s) + (long)(rep_digit_at(b, j)));
    }
    r = (void*)((long)(0) + (long)(r));
    carry = (void*)s;
    10;
    i = (void*)((long)(i) - (long)(1));
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rep_bsub_pos(void* a, void* b) {
  return (void*)"";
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
Liste* tmp250 = liste_new(1);
tmp250->data[0] = (long)"";
  return (void*)tmp250;
  return NULL;
}

void* rep_bdiv(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bmod(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bpow(void* a, void* n) {
  void* r = NULL;
  void* e = NULL;
  void* b = NULL;
  if ((long)((n < 0))) {
    return (void*)"0";
  }
  r = (void*)"1";
  b = (void*)a;
  e = (void*)n;
  while ((long)((e > 0))) {
    if ((long)((((long)(e) % (long)(2)) == 1))) {
      r = (void*)rep_bmul(r, b);
    }
    b = (void*)rep_bmul(b, b);
    e = (void*)e;
    2;
  }
  return (void*)r;
  return NULL;
}

void* rep_fact_big(void* n) {
  void* r = NULL;
  void* k = NULL;
  r = (void*)"1";
  k = (void*)2;
  while ((long)((k <= n))) {
    r = (void*)rep_bmul(r, NULL);
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  return (void*)((long)("s:") + (long)(s));
  return NULL;
}

void* rep_vb(void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_type(void* v) {
  return (void*)"";
  return NULL;
}

void* rep_val_truth(void* v) {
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
  return (void*)(rep_val_cmp(a, b) == 0);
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
  return (void*)rep_vi(rep_bmul(rep_vpay(a), rep_vpay(b)));
  return NULL;
}

void* rep_val_div(void* a, void* b) {
  return (void*)"";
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
  void* x = NULL;
  void* r = NULL;
  void* y = NULL;
  void* n = NULL;
  void* c = NULL;
  n = (void*)((long)(((Liste*)a)->len) - (long)(1));
  if ((long)(((nom == "fact") || (nom == "factorielle")))) {
    if ((long)((n < 1))) {
      return (void*)rep_vi("1");
    }
    return (void*)rep_vi(rep_fact_big(NULL));
  }
  if ((long)(((nom == "fib") || (nom == "fibonacci")))) {
    if ((long)((n < 1))) {
      return (void*)rep_vi("0");
    }
    return (void*)rep_vi(rep_fib_big(NULL));
  }
  if ((long)((nom == "abs"))) {
    if ((long)((n < 1))) {
      return (void*)rep_vi("0");
    }
    return (void*)rep_vi(rep_babs(rep_vpay(((Liste*)a)->data[(long)1])));
  }
  if ((long)(((nom == "longueur") || (nom == "len")))) {
    if ((long)((n < 1))) {
      return (void*)rep_vi("0");
    }
    return (void*)rep_vi(NULL);
  }
  if ((long)(((nom == "type") || (nom == "type_de")))) {
    if ((long)((n < 1))) {
      return (void*)rep_vs("vide");
    }
    return (void*)rep_vs(rep_val_type(((Liste*)a)->data[(long)1]));
  }
  if ((long)(((nom == "pgcd") || (nom == "gcd")))) {
    if ((long)((n < 2))) {
      return (void*)rep_vi("0");
    }
    x = (void*)rep_vpay(((Liste*)a)->data[(long)1]);
    y = (void*)rep_vpay(((Liste*)a)->data[(long)2]);
    while ((long)((y != "0"))) {
      r = (void*)rep_bdivmod(x, y);
      x = (void*)y;
      y = (void*)rep_babs(((Liste*)r)->data[(long)2]);
    }
    return (void*)rep_vi(x);
  }
  if ((long)(((nom == "min") || (nom == "max")))) {
    if ((long)((n < 2))) {
      return (void*)rep_vi("0");
    }
    c = (void*)rep_val_cmp(((Liste*)a)->data[(long)1], ((Liste*)a)->data[(long)2]);
    if ((long)((nom == "min"))) {
      if ((long)((c <= 0))) {
        return (void*)((Liste*)a)->data[(long)1];
      }
      return (void*)((Liste*)a)->data[(long)2];
    }
    if ((long)((c >= 0))) {
      return (void*)((Liste*)a)->data[(long)1];
    }
    return (void*)((Liste*)a)->data[(long)2];
  }
  return (void*)rep_vi("0");
  return NULL;
}

void* rep_tokens(void* s) {
  void* r = NULL;
  void* j = NULL;
  void* n = NULL;
  void* buf = NULL;
  void* i = NULL;
  void* fin = NULL;
  void* c = NULL;
  void* d = NULL;
Liste* tmp251 = liste_new(1);
tmp251->data[0] = (long)"";
  r = (void*)tmp251;
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)((Liste*)s)->data[(long)i];
    if ((long)(((((c == " ") || (c == "\\t")) || (c == "\\n")) || (c == "\\r")))) {
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)((c == "\\\""))) {
        j = (void*)((long)(i) + (long)(1));
        buf = (void*)"";
        while ((long)(((j < n) && (0 != "\\\"")))) {
          buf = (void*)((long)(buf) + (long)(0));
          j = (void*)((long)(j) + (long)(1));
        }
liste_joindre((Liste*)r, (long)((long)("S:") + (long)(buf)));
        r;
        i = (void*)((long)(j) + (long)(1));
      } else {
        if ((long)((((((((((((c == "(") || (c == ")")) || (c == "[")) || (c == "]")) || (c == "+")) || (c == "-")) || (c == "*")) || (c == "/")) || (c == "%")) || (c == "^")) || (c == ",")))) {
liste_joindre((Liste*)r, (long)((long)("O:") + (long)(c)));
          r;
          i = (void*)((long)(i) + (long)(1));
        } else {
          if ((long)(((((c == "=") || (c == "!")) || (c == "<")) || (c == ">")))) {
            if ((long)(((((long)(i) + (long)(1)) < n) && (0 == "=")))) {
liste_joindre((Liste*)r, (long)((long)(((long)("O:") + (long)(c))) + (long)("=")));
              r;
              i = (void*)((long)(i) + (long)(2));
            } else {
liste_joindre((Liste*)r, (long)((long)("O:") + (long)(c)));
              r;
              i = (void*)((long)(i) + (long)(1));
            }
          } else {
            if ((long)(((c >= "0") && (c <= "9")))) {
              j = (void*)i;
              buf = (void*)"";
              fin = (void*)0;
              while ((long)(((j < n) && (fin == 0)))) {
                d = (void*)NULL;
                if ((long)((((d >= "0") && (d <= "9")) || (d == ".")))) {
                  buf = (void*)((long)(buf) + (long)(d));
                  j = (void*)((long)(j) + (long)(1));
                } else {
                  fin = (void*)1;
                }
              }
liste_joindre((Liste*)r, (long)((long)("N:") + (long)(buf)));
              r;
              i = (void*)j;
            } else {
              if ((long)((((((c >= "a") && (c <= "z")) || ((c >= "A") && (c <= "Z"))) || (c == "_")) || (c == "$")))) {
                j = (void*)i;
                buf = (void*)"";
                fin = (void*)0;
                while ((long)(((j < n) && (fin == 0)))) {
                  d = (void*)NULL;
                  if ((long)(((((((d >= "a") && (d <= "z")) || ((d >= "A") && (d <= "Z"))) || ((d >= "0") && (d <= "9"))) || (d == "_")) || (d == "$")))) {
                    buf = (void*)((long)(buf) + (long)(d));
                    j = (void*)((long)(j) + (long)(1));
                  } else {
                    fin = (void*)1;
                  }
                }
liste_joindre((Liste*)r, (long)((long)("W:") + (long)(buf)));
                r;
                i = (void*)j;
              } else {
liste_joindre((Liste*)r, (long)((long)("O:") + (long)(c)));
                r;
                i = (void*)((long)(i) + (long)(1));
              }
            }
          }
        }
      }
    }
  }
  return (void*)r;
  return NULL;
}

void* rep_op(void* tok) {
  void* v = NULL;
  void* p = NULL;
  p = (void*)rep_find(tok, ":");
  if ((long)((p < 0))) {
    return (void*)"";
  }
  v = (void*)NULL;
  if ((long)(((((Liste*)tok)->len > 0) && (0 == "O")))) {
    return (void*)v;
  }
  if ((long)(((((Liste*)tok)->len > 0) && (0 == "W")))) {
    if ((long)(((v == "et") || (v == "ou")))) {
      return (void*)v;
    }
  }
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
  void* r = NULL;
  void* eq = NULL;
  void* e = NULL;
  void* i = NULL;
  void* nom2 = NULL;
  void* k = NULL;
Liste* tmp252 = liste_new(1);
tmp252->data[0] = (long)"";
  r = (void*)tmp252;
  i = (void*)1;
  while ((long)((i < ((Liste*)vars)->len))) {
    e = (void*)((Liste*)vars)->data[(long)i];
    eq = (void*)((long)(0) - (long)(1));
    k = (void*)0;
    while ((long)((k < ((Liste*)e)->len))) {
      if ((long)(((0 == "=") && (eq < 0)))) {
        eq = (void*)k;
      }
      k = (void*)((long)(k) + (long)(1));
    }
    nom2 = (void*)"";
    if ((long)((eq > 0))) {
      nom2 = (void*)NULL;
    }
    if ((long)((nom2 != nom))) {
liste_joindre((Liste*)r, (long)e);
      r;
    }
    i = (void*)((long)(i) + (long)(1));
  }
liste_joindre((Liste*)r, (long)((long)(((long)(nom) + (long)("="))) + (long)(val)));
  r;
  return (void*)r;
  return NULL;
}

void* rep_parse_atom(void* t, void* p, void* vars) {
Liste* tmp253 = liste_new(1);
tmp253->data[0] = (long)"";
  return (void*)tmp253;
  return NULL;
}

void* rep_parse_postfix(void* t, void* p, void* vars) {
Liste* tmp254 = liste_new(1);
tmp254->data[0] = (long)"";
  return (void*)tmp254;
  return NULL;
}

void* rep_parse_pow(void* t, void* p, void* vars) {
  void* r = NULL;
  void* q = NULL;
  void* rr = NULL;
  void* op = NULL;
  void* d = NULL;
  r = (void*)rep_parse_postfix(t, p, vars);
  q = (void*)NULL;
  op = (void*)rep_op_at(t, q);
  if ((long)(((op == "^") && (((Liste*)r)->data[(long)1] != "u")))) {
    d = (void*)rep_parse_pow(t, ((long)(q) + (long)(1)), vars);
Liste* tmp255 = liste_new(4);
tmp255->data[0] = (long)"";
tmp255->data[1] = (long)((Liste*)d)->data[(long)1];
tmp255->data[2] = (long)rep_val_pow(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
tmp255->data[3] = (long)((Liste*)d)->data[(long)3];
    rr = (void*)tmp255;
    return (void*)rr;
  }
  return (void*)r;
  return NULL;
}

void* rep_parse_mul(void* t, void* p, void* vars) {
Liste* tmp256 = liste_new(1);
tmp256->data[0] = (long)"";
  return (void*)tmp256;
  return NULL;
}

void* rep_parse_add(void* t, void* p, void* vars) {
Liste* tmp257 = liste_new(1);
tmp257->data[0] = (long)"";
  return (void*)tmp257;
  return NULL;
}

void* rep_parse_cmp(void* t, void* p, void* vars) {
Liste* tmp258 = liste_new(1);
tmp258->data[0] = (long)"";
  return (void*)tmp258;
  return NULL;
}

void* rep_parse_and(void* t, void* p, void* vars) {
Liste* tmp259 = liste_new(1);
tmp259->data[0] = (long)"";
  return (void*)tmp259;
  return NULL;
}

void* rep_parse_or(void* t, void* p, void* vars) {
Liste* tmp260 = liste_new(1);
tmp260->data[0] = (long)"";
  return (void*)tmp260;
  return NULL;
}

void* rep_eval(void* expr, void* vars) {
  return (void*)"";
  return NULL;
}

void* rep_trim(void* s) {
  return (void*)"";
  return NULL;
}

void* rep_find(void* s, void* pat) {
  return (void*)0;
  return NULL;
}

void* rep_split_lines(void* s) {
  void* r = NULL;
  void* cur = NULL;
  void* n = NULL;
  void* i = NULL;
  void* c = NULL;
Liste* tmp261 = liste_new(1);
tmp261->data[0] = (long)"";
  r = (void*)tmp261;
  cur = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)((Liste*)s)->data[(long)i];
    if ((long)((c == "\\n"))) {
liste_joindre((Liste*)r, (long)cur);
      r;
      cur = (void*)"";
    } else {
      if ((long)((c != "\\r"))) {
        cur = (void*)((long)(cur) + (long)(c));
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(((((Liste*)cur)->len > 0) || (n == 0)))) {
liste_joindre((Liste*)r, (long)cur);
    r;
  }
  return (void*)r;
  return NULL;
}

void* rep_def_name(void* ligne) {
  return (void*)"";
  return NULL;
}

void* rep_cmd(void* ligne) {
Liste* tmp262 = liste_new(1);
tmp262->data[0] = (long)"";
  return (void*)tmp262;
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
  return (void*)"";
  return NULL;
}

void* cli_aide_comp_nu(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_methode(void) {
  return (void*)"rose methode [prog.rose]\\n\\nCe que ça fait : ouvre un menu en français avec les six façons d'exécuter\\nvotre programme. Vous tapez un numéro de 1 à 6. Si vous n'avez pas déjà\\ndonné le fichier, le menu vous le demande ensuite. Rose lance alors la\\nméthode choisie.\\n\\nLimite : c'est un choix pour CETTE exécution. Pour changer dans la console,\\nutilisez la commande :methode jit|aot|interprete.\\n\\nExemple :\\n  rose methode prog.rose\\n  (puis tapez 2 et Entrée pour choisir le mode JIT)";
  return NULL;
}

void* cli_aide_run(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_jit(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_interprete(void) {
  return (void*)"rose interprete prog.rose [args…]\\n\\nCe que ça fait : exécute votre programme sans accélération. Le démarrage\\nest immédiat, et la forme interne du programme (le RIR) est gardée en\\nmémoire pour les exécutions suivantes.\\n\\nLimite : sur un long calcul répétitif, c'est plus lent que « rose jit ».\\nAucun fichier n'est produit.\\n\\nExemple :\\n  rose interprete exemples/bonjour.rose";
  return NULL;
}

void* cli_aide_transpile(void) {
  return (void*)"rose transpile prog.rose --cible js|py|c|wasm [-o sortie]\\n\\nCe que ça fait : traduit votre programme en JavaScript, Python, C lisible\\nou en module WebAssembly binaire.\\n\\njs / py / c : le résultat est du TEXTE que vous pouvez lire, modifier ou\\nintégrer ailleurs. Sans -o, le texte s'affiche à l'écran.\\n\\nwasm : le résultat est un MODULE BINAIRE .wasm exportant rose_main() -> i64\\n(sous-ensemble entiers i64 : voir rose/docs/TRANSPILE_WASM.md). Sans -o, le\\nfichier .wasm est tout de même écrit à côté du programme.\\n\\nLimite : ça ne lance PAS votre programme.\\n\\nExemple :\\n  rose transpile exemples/bonjour.rose --cible js -o bonjour.js\\n  rose transpile prog.rose --cible wasm -o prog.wasm";
  return NULL;
}

void* cli_cible_transpile(void* nom) {
  if ((long)((((nom == "js") || (nom == "javascript")) || (nom == "node")))) {
    return (void*)"js";
  }
  if ((long)((((nom == "py") || (nom == "python")) || (nom == "python3")))) {
    return (void*)"py";
  }
  if ((long)(((nom == "c") || (nom == "c99")))) {
    return (void*)"c";
  }
  if ((long)((((nom == "wasm") || (nom == "wasm32")) || (nom == "webassembly")))) {
    return (void*)"wasm";
  }
  return (void*)"";
  return NULL;
}

void* cli_refus_cible_transpile(void* cible) {
  if ((long)((cible == "js"))) {
    return (void*)"rose transpile : cible js refusee (rc=3) : aucun emetteur JavaScript source en Rose/C0 - les fonctions js_* du moteur emettent du code machine aarch64 (JIT), pas du texte JavaScript";
  }
  if ((long)((cible == "py"))) {
    return (void*)"rose transpile : cible py refusee (rc=3) : aucun emetteur Python source en Rose/C0 - aucun compilateur/emetteur_py.rose";
  }
  if ((long)((cible == "c"))) {
    return (void*)"rose transpile : cible c refusee (rc=3) : aucun emetteur C99 en Rose/C0 - compilateur/emetteur_cpp.rose emet du C++ depuis le RIR (rose_runtime.h), pas le C99 de rose/src/transpile.rs";
  }
  return (void*)"";
  return NULL;
}

void* cli_aide_bc(void) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* cli_aide_pour(void* cmd) {
  return (void*)"";
  return NULL;
}

void* cli_err(void* msg) {
  NULL;
  return NULL;
}

void* mc_hex_val(void* c) {
  return (void*)0;
  return NULL;
}

void* mc_elf_gabarit(void* imm) {
  void* out = NULL;
  void* n = NULL;
  void* h = NULL;
  void* k = NULL;
  void* v = NULL;
  void* patch = NULL;
  void* ci = NULL;
  void* chunks = NULL;
  chunks = (void*)mc_elf_hex();
  h = (void*)"";
  ci = (void*)0;
  while ((long)((ci < ((Liste*)chunks)->len))) {
    h = (void*)((long)(h) + (long)(((Liste*)chunks)->data[(long)ci]));
    ci = (void*)((long)(ci) + (long)(1));
  }
  n = (void*)((long)(((Liste*)h)->len) / (long)(2));
  out = (void*)"";
  k = (void*)0;
  while ((long)((k < n))) {
    v = (void*)((long)(((long)(mc_hex_val(NULL)) * (long)(16))) + (long)(mc_hex_val(NULL)));
    patch = (void*)((long)(imm) * (long)(32));
    if ((long)((k == 236))) {
      v = (void*)((long)(patch) % (long)(256));
    }
    if ((long)((k == 237))) {
      v = (void*)((long)(0) % (long)(256));
    }
    out = (void*)((long)(out) + (long)(octet_brut(v)));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)out;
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
  void* out_p = NULL;
  void* lbf = NULL;
  void* a_p = NULL;
  void* txt = NULL;
  void* lblocs = NULL;
  void* fin = NULL;
  void* txt_p = NULL;
  void* ligne = NULL;
  void* m = NULL;
  void* b_p = NULL;
  void* bf = NULL;
  void* blocs = NULL;
  void* lbd = NULL;
  void* op = NULL;
  void* out = NULL;
  void* n = NULL;
  void* q = NULL;
  void* b = NULL;
  void* a = NULL;
  void* l = NULL;
  void* p = NULL;
  void* bd = NULL;
Liste* tmp263 = liste_new(1);
tmp263->data[0] = (long)"programme";
  out_p = (void*)tmp263;
  n = (void*)((Liste*)src)->len;
Liste* tmp264 = liste_new(1);
tmp264->data[0] = (long)"";
  blocs = (void*)tmp264;
  bd = (void*)0;
  while ((long)((bd < n))) {
    bf = (void*)((long)(bd) + (long)(128));
    if ((long)((bf > n))) {
      bf = (void*)n;
    }
liste_joindre((Liste*)blocs, (long)0);
    blocs;
    bd = (void*)bf;
  }
  l = (void*)0;
  while ((long)((l < n))) {
    fin = (void*)l;
    while ((long)(((fin < n) && (0 != 10)))) {
      fin = (void*)((long)(fin) + (long)(1));
    }
    ligne = (void*)NULL;
    l = (void*)((long)(fin) + (long)(1));
    p = (void*)0;
    m = (void*)((Liste*)ligne)->len;
Liste* tmp265 = liste_new(1);
tmp265->data[0] = (long)"";
    lblocs = (void*)tmp265;
    lbd = (void*)0;
    while ((long)((lbd < m))) {
      lbf = (void*)((long)(lbd) + (long)(128));
      if ((long)((lbf > m))) {
        lbf = (void*)m;
      }
liste_joindre((Liste*)lblocs, (long)0);
      lblocs;
      lbd = (void*)lbf;
    }
    while ((long)(((p < m) && ((0 == 32) || (0 == 9))))) {
      p = (void*)((long)(p) + (long)(1));
    }
    if ((long)(((((long)(p) + (long)(1)) < m) && (0 == ">>")))) {
      p = (void*)((long)(p) + (long)(2));
      while ((long)(((p < m) && ((0 == 32) || (0 == 9))))) {
        p = (void*)((long)(p) + (long)(1));
      }
      if ((long)(((p < m) && (0 == 34)))) {
        q = (void*)((long)(p) + (long)(1));
Liste* tmp266 = liste_new(1);
tmp266->data[0] = (long)"";
        txt_p = (void*)tmp266;
        while ((long)(((q < m) && (0 != 34)))) {
liste_joindre((Liste*)txt_p, (long)lsrc_bch(lblocs, q));
          txt_p;
          q = (void*)((long)(q) + (long)(1));
        }
        txt = (void*)lsrc_rnat_join(txt_p, 1, ((Liste*)txt_p)->len);
liste_joindre((Liste*)out_p, (long)((long)(((long)("afficher (s \\\"") + (long)(txt))) + (long)("\\\")\\n")));
        out_p;
      } else {
Liste* tmp267 = liste_new(1);
tmp267->data[0] = (long)"";
        a_p = (void*)tmp267;
        while ((long)((((p < m) && (0 >= 48)) && (0 <= 57)))) {
liste_joindre((Liste*)a_p, (long)lsrc_bch(lblocs, p));
          a_p;
          p = (void*)((long)(p) + (long)(1));
        }
        a = (void*)lsrc_rnat_join(a_p, 1, ((Liste*)a_p)->len);
        while ((long)(((p < m) && ((0 == 32) || (0 == 9))))) {
          p = (void*)((long)(p) + (long)(1));
        }
        if ((long)(((p < m) && (((Liste*)a)->len > 0)))) {
          op = (void*)lsrc_bch(lblocs, p);
          p = (void*)((long)(p) + (long)(1));
          while ((long)(((p < m) && ((0 == 32) || (0 == 9))))) {
            p = (void*)((long)(p) + (long)(1));
          }
Liste* tmp268 = liste_new(1);
tmp268->data[0] = (long)"";
          b_p = (void*)tmp268;
          while ((long)((((p < m) && (0 >= 48)) && (0 <= 57)))) {
liste_joindre((Liste*)b_p, (long)lsrc_bch(lblocs, p));
            b_p;
            p = (void*)((long)(p) + (long)(1));
          }
          b = (void*)lsrc_rnat_join(b_p, 1, ((Liste*)b_p)->len);
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(((long)("afficher (bin ") + (long)(op))) + (long)(" (n "))) + (long)(a))) + (long)(") (n "))) + (long)(b))) + (long)("))\\n")));
          out_p;
        } else {
liste_joindre((Liste*)out_p, (long)((long)(((long)("afficher (n ") + (long)(a))) + (long)(")\\n")));
          out_p;
        }
      }
    }
  }
  out = (void*)lsrc_rnat_join(out_p, 1, ((Liste*)out_p)->len);
  return (void*)out;
  return NULL;
}

void* mc_latex_du(void* rir, void* apercu) {
  return (void*)"";
  return NULL;
}

void* mc_trouve(void* s, void* mot) {
  void* n = NULL;
  void* m = NULL;
  void* i = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)mot)->len;
  if ((long)((m == 0))) {
    return (void*)0;
  }
  i = (void*)0;
  while ((long)((((long)(i) + (long)(m)) <= n))) {
    if ((long)((0 == mot))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* mc_base(void* p) {
  void* n = NULL;
  void* j = NULL;
  n = (void*)((Liste*)p)->len;
  j = (void*)((long)(n) - (long)(1));
  while ((long)(((j >= 0) && (0 != 47)))) {
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)NULL;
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
  return (void*)((long)(((long)(((long)(sw_octet(((long)(v) % (long)(256)))) + (long)(sw_octet(((long)(0) % (long)(256)))))) + (long)(sw_octet(((long)(0) % (long)(256)))))) + (long)(sw_octet(((long)(0) % (long)(256)))));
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
  void* n = NULL;
  void* x = NULL;
  n = (void*)1;
  x = (void*)v;
  while ((long)((x > 127))) {
    x = (void*)NULL;
    n = (void*)((long)(n) + (long)(1));
  }
  return (void*)n;
  return NULL;
}

void* sw_sleb_len(void* v) {
  return (void*)0;
  return NULL;
}

void* sw_chaine(void* s) {
  return (void*)((long)(sw_uleb(((Liste*)s)->len)) + (long)(s));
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
  return (void*)"";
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
  return (void*)"";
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
  return (void*)((long)(((long)(sw_octet(55)) + (long)(sw_uleb(3)))) + (long)(sw_uleb(off)));
  return NULL;
}

void* sw_wrap(void) {
  return (void*)"";
  return NULL;
}

void* sw_fi_alloc(void) {
  return (void*)1;
  return NULL;
}

void* sw_fi_lst_new(void) {
  return (void*)0;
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
  return (void*)0;
  return NULL;
}

void* sw_verif_liste(void) {
  return (void*)"";
  return NULL;
}

void* sw_tokens(void* s) {
Liste* tmp269 = liste_new(1);
tmp269->data[0] = (long)"";
  return (void*)tmp269;
  return NULL;
}

void* sw_opbin(void* op) {
  if ((long)((op == "+"))) {
    return (void*)124;
  }
  if ((long)((op == "-"))) {
    return (void*)125;
  }
  if ((long)((op == "*"))) {
    return (void*)126;
  }
  if ((long)(((op == "div") || (op == "÷")))) {
    return (void*)127;
  }
  return (void*)((long)(0) - (long)(1));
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
Liste* tmp270 = liste_new(1);
tmp270->data[0] = (long)"";
  return (void*)tmp270;
  return NULL;
}

void* sw_reste(void* ligne, void* mot) {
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
  return (void*)((long)(((long)(sw_octet(1)) + (long)(sw_octet(1)))) + (long)(sw_octet(126)));
  return NULL;
}

void* sw_lst_new_code(void) {
  void* c = NULL;
  c = (void*)((long)(((long)(sw_lget(0)) + (long)(sw_i64c(8)))) + (long)(sw_octet(124)));
  c = (void*)((long)(((long)(c) + (long)(sw_i64c(8)))) + (long)(sw_octet(126)));
  c = (void*)((long)(((long)(c) + (long)(sw_i64c(32)))) + (long)(sw_octet(124)));
  c = (void*)((long)(((long)(c) + (long)(sw_call(sw_fi_alloc())))) + (long)(sw_lset(1)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_wrap()))) + (long)(sw_i64c(2)))) + (long)(sw_st64(0)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_wrap()))) + (long)(sw_i64c(0)))) + (long)(sw_st64(8)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_wrap()))) + (long)(sw_lget(0)))) + (long)(sw_i64c(8)))) + (long)(sw_octet(124)))) + (long)(sw_st64(16)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_wrap()))) + (long)(sw_lget(1)))) + (long)(sw_i64c(32)))) + (long)(sw_octet(124)))) + (long)(sw_st64(24)));
  c = (void*)((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_i64c(((long)(0) - (long)(4611686018427387904)))))) + (long)(sw_octet(124)));
  return (void*)c;
  return NULL;
}

void* sw_lst_len_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_len_code(void) {
  return (void*)"";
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
  void* c = NULL;
  c = (void*)sw_uleb(3);
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_octet(96)))) + (long)(sw_uleb(0)))) + (long)(sw_uleb(1)))) + (long)(sw_octet(126)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_octet(96)))) + (long)(sw_uleb(1)))) + (long)(sw_octet(126)))) + (long)(sw_uleb(1)))) + (long)(sw_octet(126)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_octet(96)))) + (long)(sw_uleb(2)))) + (long)(sw_octet(126)))) + (long)(sw_octet(126)))) + (long)(sw_uleb(1)))) + (long)(sw_octet(126)));
  return (void*)c;
  return NULL;
}

void* sw_fonctions_etendu(void) {
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(sw_uleb(6)) + (long)(sw_uleb(0)))) + (long)(sw_uleb(1)))) + (long)(sw_uleb(1)))) + (long)(sw_uleb(1)))) + (long)(sw_uleb(2)))) + (long)(sw_uleb(2)));
  return NULL;
}

void* sw_memoire_section(void) {
  return (void*)"";
  return NULL;
}

void* sw_code_auxiliaires(void* corps, void* ncorps) {
  void* ca = NULL;
  void* cg = NULL;
  void* cl = NULL;
  void* cn = NULL;
  void* cj = NULL;
  void* s = NULL;
  ca = (void*)((long)(((long)(sw_alloc_locaux()) + (long)(sw_alloc_code()))) + (long)(sw_octet(11)));
  cn = (void*)((long)(((long)(sw_lst_new_locaux()) + (long)(sw_lst_new_code()))) + (long)(sw_octet(11)));
  cl = (void*)((long)(((long)(sw_lst_len_locaux()) + (long)(sw_lst_len_code()))) + (long)(sw_octet(11)));
  cg = (void*)((long)(((long)(sw_lst_get_locaux()) + (long)(sw_lst_get_code()))) + (long)(sw_octet(11)));
  cj = (void*)((long)(((long)(sw_lst_append_locaux()) + (long)(sw_lst_append_code()))) + (long)(sw_octet(11)));
  s = (void*)((long)(((long)(sw_uleb(6)) + (long)(sw_uleb(ncorps)))) + (long)(corps));
  s = (void*)((long)(((long)(s) + (long)(sw_uleb(((Liste*)ca)->len)))) + (long)(ca));
  s = (void*)((long)(((long)(s) + (long)(sw_uleb(((Liste*)cn)->len)))) + (long)(cn));
  s = (void*)((long)(((long)(s) + (long)(sw_uleb(((Liste*)cl)->len)))) + (long)(cl));
  s = (void*)((long)(((long)(s) + (long)(sw_uleb(((Liste*)cg)->len)))) + (long)(cg));
  s = (void*)((long)(((long)(s) + (long)(sw_uleb(((Liste*)cj)->len)))) + (long)(cj));
  return (void*)s;
  return NULL;
}

void* sw_module(void* rir) {
  void* cur = NULL;
  void* noms = NULL;
  void* slot = NULL;
  void* br = NULL;
  void* types = NULL;
  void* ncorps = NULL;
  void* nslots = NULL;
  void* k = NULL;
  void* corps = NULL;
  void* tk = NULL;
  void* tt = NULL;
  void* code_section = NULL;
  void* fonctions = NULL;
  void* mem = NULL;
  void* tp = NULL;
  void* base = NULL;
  void* nom = NULL;
  void* res = NULL;
  void* pro = NULL;
  void* r = NULL;
  void* nlocaux = NULL;
  void* j = NULL;
  void* n = NULL;
  void* lignes = NULL;
  void* exports = NULL;
  void* kind = NULL;
  void* c = NULL;
  void* ncs = NULL;
  void* ncode = NULL;
  void* debut = NULL;
  void* affiche = NULL;
  void* code = NULL;
Liste* tmp271 = liste_new(1);
tmp271->data[0] = (long)"";
  lignes = (void*)tmp271;
  cur = (void*)"";
  j = (void*)0;
  n = (void*)((Liste*)rir)->len;
  while ((long)((j < n))) {
    c = (void*)((Liste*)rir)->data[(long)j];
    if ((long)((0 == 10))) {
liste_joindre((Liste*)lignes, (long)cur);
      lignes;
      cur = (void*)"";
    } else {
      cur = (void*)((long)(cur) + (long)(c));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)lignes, (long)cur);
    lignes;
  }
  debut = (void*)1;
  j = (void*)1;
  while ((long)((j < ((Liste*)lignes)->len))) {
    tk = (void*)sw_tokens(((Liste*)lignes)->data[(long)j]);
    if ((long)((((Liste*)tk)->len > 2))) {
      if ((long)(((((Liste*)tk)->data[(long)1] == "fonction") && (((Liste*)tk)->data[(long)2] == "$principal")))) {
        k = (void*)((long)(j) + (long)(1));
        while ((long)((k < ((Liste*)lignes)->len))) {
          tp = (void*)sw_tokens(((Liste*)lignes)->data[(long)k]);
          if ((long)((((Liste*)tp)->len > 1))) {
            if ((long)((((Liste*)tp)->data[(long)1] == "ops"))) {
              debut = (void*)((long)(k) + (long)(1));
              k = (void*)100000;
            }
          }
          k = (void*)((long)(k) + (long)(1));
        }
        j = (void*)100000;
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  nslots = (void*)0;
Liste* tmp272 = liste_new(1);
tmp272->data[0] = (long)"";
  noms = (void*)tmp272;
  j = (void*)1;
  while ((long)((j < debut))) {
    tk = (void*)sw_tokens(((Liste*)lignes)->data[(long)j]);
    if ((long)((((Liste*)tk)->len > 1))) {
      if ((long)((((Liste*)tk)->data[(long)1] == "n_slots"))) {
        nslots = (void*)NULL;
      }
      if ((long)((((Liste*)tk)->data[(long)1] == "noms"))) {
        k = (void*)2;
        while ((long)((k < ((Liste*)tk)->len))) {
          nom = (void*)((Liste*)tk)->data[(long)k];
          br = (void*)0;
          while ((long)(((br < ((Liste*)nom)->len) && (((Liste*)nom)->data[(long)br] != "]")))) {
            br = (void*)((long)(br) + (long)(1));
          }
liste_joindre((Liste*)noms, (long)0);
          noms;
          k = (void*)((long)(k) + (long)(1));
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  base = (void*)1;
  res = (void*)0;
  nlocaux = (void*)((long)(nslots) + (long)(1));
  code = (void*)"";
  ncode = (void*)0;
  mem = (void*)0;
  j = (void*)debut;
  while ((long)((j < ((Liste*)lignes)->len))) {
    tt = (void*)sw_tokens(((Liste*)lignes)->data[(long)j]);
    kind = (void*)"";
    if ((long)((((Liste*)tt)->len > 2))) {
      kind = (void*)((Liste*)tt)->data[(long)2];
    }
    if ((long)((((Liste*)tt)->len == 2))) {
      sw_refus(((long)("op sans nom : ") + (long)(((Liste*)lignes)->data[(long)j])));
    }
    affiche = (void*)0;
    if ((long)(((((kind == "afficher_abstrait") || (kind == "afficher")) || (kind == "retour_abstrait")) || (kind == "retour")))) {
      affiche = (void*)1;
    }
    if ((long)((affiche == 1))) {
      if ((long)((((Liste*)tt)->len <= 3))) {
        sw_refus(((long)(((long)("op ") + (long)(kind))) + (long)(" sans valeur")));
      }
      r = (void*)sw_expr(tt, 3, base, res, noms);
      code = (void*)((long)(code) + (long)(((Liste*)r)->data[(long)1]));
      ncode = (void*)((long)(ncode) + (long)(0));
      mem = (void*)((long)(mem) + (long)(0));
      code = (void*)((long)(((long)(code) + (long)(sw_octet(33)))) + (long)(sw_uleb(res)));
      ncode = (void*)((long)(((long)(ncode) + (long)(1))) + (long)(sw_uleb_len(res)));
    }
    if ((long)(((kind == "affect") || (kind == "affect_ast")))) {
      if ((long)((((Liste*)tt)->len <= 6))) {
        sw_refus(((long)(((long)("op ") + (long)(kind))) + (long)(" sans valeur")));
      }
      slot = (void*)NULL;
      r = (void*)sw_expr(tt, 6, base, res, noms);
      code = (void*)((long)(code) + (long)(((Liste*)r)->data[(long)1]));
      ncode = (void*)((long)(ncode) + (long)(0));
      mem = (void*)((long)(mem) + (long)(0));
      code = (void*)((long)(((long)(code) + (long)(sw_octet(33)))) + (long)(sw_uleb(((long)(slot) + (long)(base)))));
      ncode = (void*)((long)(((long)(ncode) + (long)(1))) + (long)(sw_uleb_len(((long)(slot) + (long)(base)))));
    }
    if ((long)((kind == "expr"))) {
      if ((long)((((Liste*)tt)->len <= 3))) {
        sw_refus("op expr sans valeur");
      }
      r = (void*)sw_expr(tt, 3, base, res, noms);
      code = (void*)((long)(((long)(code) + (long)(((Liste*)r)->data[(long)1]))) + (long)(sw_octet(26)));
      ncode = (void*)((long)(((long)(ncode) + (long)(0))) + (long)(1));
      mem = (void*)((long)(mem) + (long)(0));
    }
    if ((long)((((((((Liste*)tt)->len > 2) && (affiche == 0)) && (kind != "affect")) && (kind != "affect_ast")) && (kind != "expr")))) {
      sw_refus(((long)("op ") + (long)(kind)));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((mem > 0))) {
    pro = (void*)((long)(((long)(sw_i32c(0)) + (long)(sw_i64c(8)))) + (long)(sw_st64(0)));
    code = (void*)((long)(pro) + (long)(code));
    ncode = (void*)((long)(ncode) + (long)(((Liste*)pro)->len));
  }
  corps = (void*)((long)(((long)(((long)(((long)(((long)(((long)(sw_uleb(1)) + (long)(sw_uleb(nlocaux)))) + (long)(sw_octet(126)))) + (long)(code))) + (long)(sw_octet(32)))) + (long)(sw_uleb(res)))) + (long)(sw_octet(11)));
  ncorps = (void*)((long)(((long)(((long)(((long)(((long)(((long)(sw_uleb_len(1)) + (long)(sw_uleb_len(nlocaux)))) + (long)(1))) + (long)(ncode))) + (long)(1))) + (long)(sw_uleb_len(res)))) + (long)(1));
  if ((long)((mem == 0))) {
    code_section = (void*)((long)(((long)(sw_uleb(1)) + (long)(sw_uleb(ncorps)))) + (long)(corps));
    ncs = (void*)((long)(((long)(1) + (long)(sw_uleb_len(ncorps)))) + (long)(ncorps));
    types = (void*)((long)(((long)(((long)(((long)(sw_uleb(1)) + (long)(sw_octet(96)))) + (long)(sw_uleb(0)))) + (long)(sw_uleb(1)))) + (long)(sw_octet(126)));
    fonctions = (void*)((long)(sw_uleb(1)) + (long)(sw_uleb(0)));
    exports = (void*)((long)(((long)(((long)(sw_uleb(1)) + (long)(sw_chaine("rose_main")))) + (long)(sw_octet(0)))) + (long)(sw_uleb(0)));
    return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(sw_octet(0)) + (long)("asm"))) + (long)(sw_u32le(1)))) + (long)(sw_section(1, types)))) + (long)(sw_section(3, fonctions)))) + (long)(sw_section(7, exports)))) + (long)(sw_octet(10)))) + (long)(sw_uleb(ncs)))) + (long)(code_section));
  }
  code_section = (void*)sw_code_auxiliaires(corps, ncorps);
  exports = (void*)((long)(((long)(((long)(sw_uleb(1)) + (long)(sw_chaine("rose_main")))) + (long)(sw_octet(0)))) + (long)(sw_uleb(0)));
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(sw_octet(0)) + (long)("asm"))) + (long)(sw_u32le(1)))) + (long)(sw_section(1, sw_types_etendu())))) + (long)(sw_section(3, sw_fonctions_etendu())))) + (long)(sw_memoire_section()))) + (long)(sw_section(7, exports)))) + (long)(sw_section(10, code_section)));
  return NULL;
}

void* sb_octet(void* v) {
  return (void*)"";
  return NULL;
}

void* sb_u32le(void* v) {
  return (void*)"";
  return NULL;
}

void* sb_chaine(void* s) {
  void* n = NULL;
  void* out = NULL;
  n = (void*)((Liste*)s)->len;
  out = (void*)sb_u32le(n);
  out = (void*)((long)(out) + (long)(s));
  return (void*)out;
  return NULL;
}

void* sb_bool(void* b) {
  return (void*)"";
  return NULL;
}

void* sb_tokens(void* s) {
  void* brut = NULL;
  void* out = NULL;
  void* j = NULL;
  void* n = NULL;
  void* cur = NULL;
  void* c = NULL;
  void* k = NULL;
Liste* tmp273 = liste_new(1);
tmp273->data[0] = (long)"";
  brut = (void*)tmp273;
  cur = (void*)"";
  j = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((j < n))) {
    c = (void*)((Liste*)s)->data[(long)j];
    if ((long)(((c == "(") || (c == ")")))) {
      if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)brut, (long)cur);
        brut;
        cur = (void*)"";
      }
liste_joindre((Liste*)brut, (long)c);
      brut;
    } else {
      if ((long)((c == " "))) {
        if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)brut, (long)cur);
          brut;
          cur = (void*)"";
        }
      } else {
        cur = (void*)((long)(cur) + (long)(c));
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)brut, (long)cur);
    brut;
  }
Liste* tmp274 = liste_new(1);
tmp274->data[0] = (long)"";
  out = (void*)tmp274;
  k = (void*)1;
  while ((long)((k < ((Liste*)brut)->len))) {
liste_joindre((Liste*)out, (long)((Liste*)brut)->data[(long)k]);
    out;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)out;
  return NULL;
}

void* sb_lignes(void* s) {
Liste* tmp275 = liste_new(1);
tmp275->data[0] = (long)"";
  return (void*)tmp275;
  return NULL;
}

void* sb_nom_slot(void* ll, void* slot) {
  return (void*)"";
  return NULL;
}

void* sb_est_lit(void* e) {
  void* n = NULL;
  void* i = NULL;
  void* o = NULL;
  n = (void*)((Liste*)e)->len;
  if ((long)((n == 0))) {
    return (void*)0;
  }
  i = (void*)0;
  if ((long)((0 == "-"))) {
    i = (void*)1;
  }
  if ((long)((i >= n))) {
    return (void*)0;
  }
  while ((long)((i < n))) {
    o = (void*)NULL;
    if ((long)(((o < 48) || (o > 57)))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
  return NULL;
}

void* sb_lit_chaine(void* tok) {
  return (void*)"";
  return NULL;
}

void* sb_desc(void* src) {
  void* ll = NULL;
  void* out = NULL;
  void* e = NULL;
  void* j = NULL;
  void* n = NULL;
  void* neg = NULL;
  void* pos = NULL;
  void* k = NULL;
  void* ty = NULL;
  void* l = NULL;
  ll = (void*)sb_lignes(src);
Liste* tmp276 = liste_new(1);
tmp276->data[0] = (long)"";
  out = (void*)tmp276;
  j = (void*)1;
  while ((long)((j < ((Liste*)ll)->len))) {
    l = (void*)((Liste*)ll)->data[(long)j];
    n = (void*)((Liste*)l)->len;
    pos = (void*)((long)(0) - (long)(1));
    k = (void*)0;
    while ((long)((((long)(k) + (long)(1)) < n))) {
      if ((long)((0 == ">>"))) {
        pos = (void*)k;
        k = (void*)n;
      }
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)((pos >= 0))) {
      e = (void*)NULL;
      while ((long)(((((Liste*)e)->len > 0) && (0 == " ")))) {
        e = (void*)NULL;
      }
      ty = (void*)1;
      neg = (void*)0;
      if ((long)(sb_est_lit(e))) {
        ty = (void*)12;
        if ((long)((0 == "-"))) {
          neg = (void*)1;
        }
      }
liste_joindre((Liste*)out, (long)((long)(((long)(((long)(((long)(0) + (long)("|"))) + (long)(0))) + (long)("|"))) + (long)(0)));
      out;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)out;
  return NULL;
}

void* sb_expr(void* t, void* p, void* ll, void* ligne, void* ty, void* neg) {
  void* head = NULL;
  void* args = NULL;
  void* r2 = NULL;
  void* nm = NULL;
  void* r1 = NULL;
  void* op = NULL;
  void* r = NULL;
  void* q = NULL;
  void* b = NULL;
  void* nargs = NULL;
  void* pos = NULL;
  void* fn = NULL;
  void* v = NULL;
  void* s = NULL;
  void* tok = NULL;
  tok = (void*)((Liste*)t)->data[(long)p];
  q = (void*)((long)(p) + (long)(1));
  b = (void*)"";
  if ((long)((tok == "("))) {
    head = (void*)((Liste*)t)->data[(long)q];
    q = (void*)((long)(q) + (long)(1));
    if ((long)((head == "bin"))) {
      op = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      r1 = (void*)sb_expr(t, q, ll, ligne, ty, neg);
      q = (void*)NULL;
      b = (void*)((long)(b) + (long)(0));
      r2 = (void*)sb_expr(t, q, ll, ligne, ty, neg);
      q = (void*)NULL;
      b = (void*)((long)(b) + (long)(0));
      b = (void*)((long)(((long)(((long)(((long)(sb_octet(7)) + (long)(sb_u32le(((Liste*)op)->len)))) + (long)(op))) + (long)(b))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((head == "n"))) {
      v = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      b = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(sb_octet(1)) + (long)(sb_u32le(((Liste*)v)->len)))) + (long)(v))) + (long)(sb_octet(0)))) + (long)(sb_octet(0)))) + (long)(sb_octet(neg)))) + (long)(sb_octet(ty)))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((head == "s"))) {
      v = (void*)sb_lit_chaine(((Liste*)t)->data[(long)q]);
      q = (void*)((long)(q) + (long)(1));
      b = (void*)((long)(((long)(((long)(sb_octet(3)) + (long)(sb_u32le(((Liste*)v)->len)))) + (long)(v))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((head == "v"))) {
      v = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      b = (void*)((long)(((long)(((long)(sb_octet(5)) + (long)(sb_u32le(((Liste*)v)->len)))) + (long)(v))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((head == "app"))) {
      fn = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      nargs = (void*)0;
      args = (void*)"";
      while ((long)(((q < ((Liste*)t)->len) && (((Liste*)t)->data[(long)q] != ")")))) {
        r = (void*)sb_expr(t, q, ll, ligne, ty, neg);
        q = (void*)NULL;
        args = (void*)((long)(args) + (long)(0));
        nargs = (void*)((long)(nargs) + (long)(1));
      }
      b = (void*)((long)(((long)(((long)(((long)(((long)(((long)(sb_octet(6)) + (long)(sb_u32le(((Liste*)fn)->len)))) + (long)(fn))) + (long)(sb_u32le(0)))) + (long)(sb_u32le(nargs)))) + (long)(args))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((q < ((Liste*)t)->len))) {
      if ((long)((((Liste*)t)->data[(long)q] == ")"))) {
        q = (void*)((long)(q) + (long)(1));
      }
    }
  } else {
    if ((long)((((tok == "entier") || (tok == "f")) || (tok == "n")))) {
      v = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      b = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(sb_octet(1)) + (long)(sb_u32le(((Liste*)v)->len)))) + (long)(v))) + (long)(sb_octet(0)))) + (long)(sb_octet(0)))) + (long)(sb_octet(neg)))) + (long)(sb_octet(ty)))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((tok == "slot"))) {
      s = (void*)NULL;
      q = (void*)((long)(q) + (long)(1));
      nm = (void*)sb_nom_slot(ll, s);
      b = (void*)((long)(((long)(((long)(sb_octet(5)) + (long)(sb_u32le(((Liste*)nm)->len)))) + (long)(nm))) + (long)(sb_u32le(ligne)));
    }
    if ((long)(((tok == "vrai") || (tok == "booleen")))) {
      b = (void*)((long)(((long)(sb_octet(4)) + (long)(sb_octet(1)))) + (long)(sb_u32le(ligne)));
    }
    if ((long)((tok == "faux"))) {
      b = (void*)((long)(((long)(sb_octet(4)) + (long)(sb_octet(0)))) + (long)(sb_u32le(ligne)));
    }
  }
  pos = (void*)NULL;
  while ((long)((((Liste*)pos)->len < 6))) {
    pos = (void*)((long)("0") + (long)(pos));
  }
  return (void*)((long)(pos) + (long)(b));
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
  void* tt = NULL;
  tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
  if ((long)(((((Liste*)tt)->len > 1) && sb_est_lit(((Liste*)tt)->data[(long)1])))) {
    return (void*)NULL;
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* sb_cherche_retour(void* ll, void* ops0, void* deb, void* fin, void* cible_l) {
  return (void*)0;
  return NULL;
}

void* sb_compte(void* ll, void* ops0, void* debut, void* fin) {
  return (void*)0;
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
  void* t = NULL;
  t = (void*)sb_tokens(l);
  if ((long)((((Liste*)t)->len > i))) {
    return (void*)((Liste*)t)->data[(long)i];
  }
  return (void*)"";
  return NULL;
}

void* sb_module_avec(void* rir, void* src) {
  void* ll = NULL;
  void* out = NULL;
  void* j = NULL;
  void* noms = NULL;
  void* principal = NULL;
  void* nsig = NULL;
  void* k = NULL;
  void* opo = NULL;
  void* desc = NULL;
  void* sigs = NULL;
  void* tt = NULL;
  void* tk = NULL;
  ll = (void*)sb_lignes(rir);
Liste* tmp277 = liste_new(1);
tmp277->data[0] = (long)"";
  noms = (void*)tmp277;
  desc = (void*)sb_desc(src);
  j = (void*)1;
  while ((long)((j < ((Liste*)ll)->len))) {
    tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
    if ((long)((((Liste*)tt)->len > 1))) {
      if ((long)((((Liste*)tt)->data[(long)1] == "noms"))) {
        k = (void*)2;
        while ((long)((k < ((Liste*)tt)->len))) {
liste_joindre((Liste*)noms, (long)((Liste*)tt)->data[(long)k]);
          noms;
          k = (void*)((long)(k) + (long)(1));
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  nsig = (void*)0;
  sigs = (void*)"";
  opo = (void*)((Liste*)ll)->len;
  j = (void*)1;
  while ((long)((j < ((Liste*)ll)->len))) {
    tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
    if ((long)((((Liste*)tt)->len > 2))) {
      if ((long)(((((Liste*)tt)->data[(long)1] == "fonction") && (((Liste*)tt)->data[(long)2] == "$principal")))) {
        k = (void*)((long)(j) + (long)(1));
        while ((long)((k < ((Liste*)ll)->len))) {
          tk = (void*)sb_tokens(((Liste*)ll)->data[(long)k]);
          if ((long)((((Liste*)tk)->len > 1))) {
            if ((long)((((Liste*)tk)->data[(long)1] == "ops"))) {
              opo = (void*)((long)(k) + (long)(1));
              k = (void*)100000;
            }
          }
          k = (void*)((long)(k) + (long)(1));
        }
        j = (void*)100000;
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  principal = (void*)sb_instrs(ll, opo, opo, ((Liste*)ll)->len, noms, desc, 0);
  out = (void*)"ROSEBC";
  out = (void*)((long)(out) + (long)(sb_u32le(3)));
  out = (void*)((long)(out) + (long)(sb_u32le(0)));
  out = (void*)((long)(out) + (long)(sb_u32le(nsig)));
  out = (void*)((long)(out) + (long)(sigs));
  out = (void*)((long)(out) + (long)(sb_u32le(sb_compte(ll, opo, opo, ((Liste*)ll)->len))));
  out = (void*)((long)(out) + (long)(principal));
  return (void*)out;
  return NULL;
}

void* sb_module(void* rir) {
  return (void*)"";
  return NULL;
}

void* mc_elf_hex(void) {
Liste* tmp278 = liste_new(1);
tmp278->data[0] = (long)"";
  return (void*)tmp278;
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
  return (void*)3556769793;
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
  return (void*)0;
  return NULL;
}

void* cset(void* rd, void* cond) {
  return (void*)0;
  return NULL;
}

void* eorr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(3388997632) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g4_entier_ou_zero(void* s) {
  void* n = NULL;
  void* i = NULL;
  void* deb = NULL;
  void* t = NULL;
  void* neg = NULL;
  void* ok = NULL;
  void* c = NULL;
  void* v = NULL;
  t = (void*)g4_trim(s);
  n = (void*)((Liste*)t)->len;
  if ((long)((n == 0))) {
    return (void*)0;
  }
  neg = (void*)0;
  i = (void*)0;
  if ((long)((0 == "-"))) {
    neg = (void*)1;
    i = (void*)1;
    if ((long)(((n >= 2) && (0 == "-")))) {
      i = (void*)2;
    }
  }
  deb = (void*)i;
  ok = (void*)1;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)(((0 < 48) || (0 > 57)))) {
      ok = (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((ok == 0))) {
    return (void*)0;
  }
  v = (void*)NULL;
  if ((long)((neg == 1))) {
    return (void*)((long)(0) - (long)(v));
  }
  return (void*)v;
  return NULL;
}

void* g4_lignes(void* s) {
Liste* tmp279 = liste_new(1);
tmp279->data[0] = (long)"";
  return (void*)tmp279;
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
  return (void*)0;
  return NULL;
}

void* g5_assemble(void* parts, void* attendu) {
  return (void*)"";
  return NULL;
}

void* g5_atom_len(void* t, void* p) {
  return (void*)0;
  return NULL;
}

void* g5_branch(void* kind, void* l) {
  return (void*)0;
  return NULL;
}

void* g5_branch_off(void* kind, void* off) {
  if ((long)((kind == 0))) {
    g5_emit(((long)(335544320) + (long)(g5_wrap(off, 67108864))));
    return (void*)0;
  }
  if ((long)((kind == 1))) {
    g5_emit(((long)(2483027968) + (long)(g5_wrap(off, 67108864))));
    return (void*)0;
  }
  g5_emit(((long)(((long)(((long)(1409286144) + (long)(g5_wrap(off, 524288)))) * (long)(32))) + (long)(((long)(kind) - (long)(100)))));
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
  return (void*)0;
  return NULL;
}

void* g5_essai_boucle(void* f, void* i, void* principal, void* printl, void* exitl) {
  return (void*)0;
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
  if ((long)((op == "=="))) {
    return (void*)0;
  }
  if ((long)((op == "!="))) {
    return (void*)1;
  }
  if ((long)((op == "<"))) {
    return (void*)11;
  }
  if ((long)((op == ">="))) {
    return (void*)10;
  }
  if ((long)((op == ">"))) {
    return (void*)12;
  }
  if ((long)((op == "<="))) {
    return (void*)13;
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* g5_const_clear(void* f) {
  return (void*)0;
  return NULL;
}

void* g5_cps(void* s) {
Liste* tmp280 = liste_new(1);
tmp280->data[0] = (long)0;
  return (void*)tmp280;
  return NULL;
}

void* g5_elf(void* g5_code_patche) {
  return (void*)"";
  return NULL;
}

void* g5_emit(void* w) {
  return (void*)0;
  return NULL;
}

void* g5_emit_abs(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_addsp(void* sz) {
  return (void*)0;
  return NULL;
}

void* g5_emit_alloc(void* lbl) {
  g5_mark(lbl);
  g5_load(9, 1610612736);
  g5_emit(ldroff(2, 9, 0));
  g5_emit(orrr(1, 31, 0));
  g5_emit(orrr(0, 31, 2));
  g5_emit(addr(2, 2, 1));
  g5_emit(stroff(2, 9, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_argument(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(2, 0));
  g5_load(9, 1610612752);
  g5_emit(ldroff(3, 9, 0));
  g5_emit(subi(3, 3, 1));
  g5_emit(cmpi(2, 0));
  g5_branch(111, ((long)(lbl) + (long)(5)));
  g5_emit(cmpr(2, 3));
  g5_branch(110, ((long)(lbl) + (long)(5)));
  g5_emit(g5_asr3(0, 0));
  g5_emit(addi(0, 0, 1));
  g5_load(9, 1610612760);
  g5_emit(ldroff(9, 9, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(addr(6, 9, 0));
  g5_emit(ldroff(6, 6, 0));
  g5_emit(movz(7, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(ldrbr(2, 6, 7));
  g5_emit(cmpi(2, 0));
  g5_branch(100, ((long)(lbl) + (long)(2)));
  g5_emit(addi(7, 7, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(addi(0, 7, 7));
  g5_emit(g5_lsr3(0, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(addi(0, 0, 16));
  g5_alloc_inline();
  g5_emit(orrr(10, 31, 0));
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 10, 0));
  g5_emit(orrr(1, 31, 7));
  g5_emit(stroff(1, 10, 8));
  g5_emit(movz(2, 0));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(2, 7));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(ldrbr(4, 6, 2));
  g5_emit(addi(3, 2, 16));
  g5_emit(strbr(4, 10, 3));
  g5_emit(addi(2, 2, 1));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(g5_tag1(0, 10));
  g5_branch(0, ((long)(lbl) + (long)(6)));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_puts2("Rose : erreur ");
  g5_emit(movz(1, 226));
  g5_emit(strbio(1, 31, 64));
  g5_emit(movz(1, 128));
  g5_emit(strbio(1, 31, 65));
  g5_emit(movz(1, 148));
  g5_emit(strbio(1, 31, 66));
  g5_emit(movz(0, 2));
  g5_emit(addi(1, 31, 64));
  g5_emit(movz(2, 3));
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  g5_puts2(" index hors des limites des arguments\\n");
  g5_emit(movz(0, 1));
  g5_emit(movz(8, 93));
  g5_emit(SVC_I());
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_bigadd(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_bigcmp(void* lbl) {
  void* g5_RL = NULL;
  g5_mark(lbl);
  g5_emit(subi(31, 31, 16));
  g5_emit(stroff(30, 31, 0));
  g5_emit(orrr(4, 31, 1));
  g5_emit(orrr(5, 31, 0));
  g5_emit(orrr(0, 31, 5));
  g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
  g5_emit(orrr(5, 31, 0));
  g5_emit(orrr(0, 31, 4));
  g5_branch(1, ((Liste*)g5_RL)->data[(long)39]);
  g5_emit(orrr(4, 31, 0));
  g5_emit(g5_masktag(6, 4));
  g5_emit(g5_masktag(7, 5));
  g5_emit(ldroff(8, 6, 8));
  g5_emit(ldroff(9, 7, 8));
  g5_emit(ldroff(10, 6, 16));
  g5_emit(ldroff(11, 7, 16));
  g5_emit(cmpr(8, 9));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_branch(111, ((long)(lbl) + (long)(2)));
  g5_load(0, ((long)(0) - (long)(1)));
  g5_emit(ldroff(30, 31, 0));
  g5_emit(addi(31, 31, 16));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(movz(0, 1));
  g5_emit(ldroff(30, 31, 0));
  g5_emit(addi(31, 31, 16));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(orrr(12, 31, 10));
  g5_emit(cmpr(10, 11));
  g5_branch(110, ((long)(lbl) + (long)(3)));
  g5_emit(orrr(12, 31, 11));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(subi(15, 12, 1));
  g5_emit(movz(2, 8));
  g5_emit(mulr(2, 15, 2));
  g5_emit(addi(13, 6, 24));
  g5_emit(addr(13, 13, 2));
  g5_emit(addi(14, 7, 24));
  g5_emit(addr(14, 14, 2));
  g5_emit(movz(0, 0));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(cmpi(15, 0));
  g5_branch(111, ((long)(lbl) + (long)(11)));
  g5_emit(cmpr(15, 10));
  g5_branch(110, ((long)(lbl) + (long)(5)));
  g5_emit(ldroff(2, 13, 0));
  g5_branch(0, ((long)(lbl) + (long)(6)));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(movz(2, 0));
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(cmpr(15, 11));
  g5_branch(110, ((long)(lbl) + (long)(7)));
  g5_emit(ldroff(3, 14, 0));
  g5_branch(0, ((long)(lbl) + (long)(8)));
  g5_mark(((long)(lbl) + (long)(7)));
  g5_emit(movz(3, 0));
  g5_mark(((long)(lbl) + (long)(8)));
  g5_emit(cmpr(2, 3));
  g5_branch(100, ((long)(lbl) + (long)(9)));
  g5_branch(111, ((long)(lbl) + (long)(10)));
  g5_emit(movz(0, 1));
  g5_branch(0, ((long)(lbl) + (long)(11)));
  g5_mark(((long)(lbl) + (long)(10)));
  g5_load(0, ((long)(0) - (long)(1)));
  g5_branch(0, ((long)(lbl) + (long)(11)));
  g5_mark(((long)(lbl) + (long)(9)));
  g5_emit(subi(13, 13, 8));
  g5_emit(subi(14, 14, 8));
  g5_emit(subi(15, 15, 1));
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(11)));
  g5_emit(cmpi(8, 0));
  g5_branch(101, ((long)(lbl) + (long)(12)));
  g5_emit(ldroff(30, 31, 0));
  g5_emit(addi(31, 31, 16));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(12)));
  g5_emit(subr(0, 31, 0));
  g5_emit(ldroff(30, 31, 0));
  g5_emit(addi(31, 31, 16));
  g5_emit(RET_I());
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
  return (void*)0;
  return NULL;
}

void* g5_emit_chbig(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_car(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_cat(void* lbl) {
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
  return (void*)0;
  return NULL;
}

void* g5_emit_cmp_value(void* c) {
  return (void*)0;
  return NULL;
}

void* g5_emit_ecrire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_entier(void* lbl) {
  void* g5_run_aot = NULL;
  void* g5_replil = NULL;
  g5_mark(lbl);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldroff(1, 9, 8));
  g5_emit(movz(2, 0));
  g5_emit(movz(3, 0));
  g5_emit(movz(4, 1));
  g5_emit(cmpi(1, 0));
  g5_branch(100, ((long)(lbl) + (long)(4)));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(ldrbio(5, 9, 16));
  g5_emit(cmpi(5, 45));
  g5_branch(101, ((long)(lbl) + (long)(1)));
  g5_load(4, ((long)(0) - (long)(1)));
  g5_emit(movz(2, 1));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(cmpr(2, 1));
  g5_branch(110, ((long)(lbl) + (long)(3)));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(cmpi(2, 18));
    g5_branch(110, g5_replil);
  }
  g5_emit(addi(6, 2, 16));
  g5_emit(ldrbr(5, 9, 6));
  g5_emit(cmpi(5, 48));
  g5_branch(111, ((long)(lbl) + (long)(3)));
  g5_emit(cmpi(5, 57));
  g5_branch(112, ((long)(lbl) + (long)(3)));
  g5_emit(subi(5, 5, 48));
  g5_emit(movz(6, 10));
  g5_emit(mulr(3, 3, 6));
  g5_emit(addr(3, 3, 5));
  g5_emit(addi(2, 2, 1));
  g5_branch(0, ((long)(lbl) + (long)(2)));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpi(4, 0));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(subr(3, 31, 3));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(g5_lsl3(0, 3));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_execve(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_alloue(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_liberer(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_lsr3(0, 0));
  g5_load(9, gc_meta(0));
  g5_emit(ldroff(1, 9, 8));
  g5_emit(stroff(1, 0, 0));
  g5_emit(stroff(0, 9, 8));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_restore(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_lsr3(0, 0));
  g5_load(9, 1610612736);
  g5_emit(stroff(0, 9, 0));
  g5_load(10, gc_meta(0));
  g5_emit(movz(1, 0));
  g5_emit(stroff(1, 10, 8));
  g5_emit(ldroff(1, 10, 40));
  g5_emit(addi(1, 1, 1));
  g5_emit(stroff(1, 10, 40));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_save(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_stats(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tasall(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(10, 0));
  g5_emit(cmpi(10, 0));
  g5_branch(113, ((long)(lbl) + (long)(1)));
  g5_emit(g5_lsl3(0, 10));
  g5_alloc_inline();
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_taslire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tasecrire(void* lbl) {
  g5_mark(lbl);
  g5_emit(cmpi(0, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(stroff(1, 0, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(orrr(0, 31, 1));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_tascaselire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tascaseecrire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_graine(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_hasard(void* lbl) {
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
  return (void*)0;
  return NULL;
}

void* g5_emit_lire_octets(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_lire(void* lbl) {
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
  g5_load(0, ((long)(0) - (long)(100)));
  g5_load(1, 1610612768);
  g5_emit(movz(2, 0));
  g5_emit(movz(3, 0));
  g5_emit(movz(8, 56));
  g5_emit(SVC_I());
  g5_emit(orrr(10, 31, 0));
  g5_emit(cmpi(0, 0));
  g5_branch(111, ((long)(lbl) + (long)(9)));
  g5_emit(orrr(0, 31, 10));
  g5_load(1, 1610613248);
  g5_emit(movz(8, 80));
  g5_emit(SVC_I());
  g5_emit(cmpi(0, 0));
  g5_branch(111, ((long)(lbl) + (long)(9)));
  g5_load(11, ((long)(1610613248) + (long)(48)));
  g5_emit(ldroff(7, 11, 0));
  g5_emit(addi(0, 7, 7));
  g5_emit(g5_lsr3(0, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(addi(0, 0, 16));
  g5_alloc_inline();
  g5_emit(orrr(11, 31, 0));
  g5_emit(movz(6, 0));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(6, 7));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(addi(1, 11, 16));
  g5_emit(addr(1, 1, 6));
  g5_emit(orrr(0, 31, 10));
  g5_emit(movz(8, 63));
  g5_emit(SVC_I());
  g5_emit(cmpi(0, 0));
  g5_branch(100, ((long)(lbl) + (long)(4)));
  g5_branch(111, ((long)(lbl) + (long)(4)));
  g5_emit(addr(6, 6, 0));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(orrr(0, 31, 10));
  g5_emit(movz(8, 57));
  g5_emit(SVC_I());
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 11, 0));
  g5_emit(orrr(1, 31, 6));
  g5_emit(stroff(1, 11, 8));
  g5_emit(g5_tag1(0, 11));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(9)));
  g5_load(0, 16);
  g5_alloc_inline();
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 0, 0));
  g5_emit(movz(1, 0));
  g5_emit(stroff(1, 0, 8));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_max(void* lbl) {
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
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  g5_emit(g5_asr3(1, 1));
  g5_emit(g5_asr3(2, 2));
  g5_emit(movz(8, 226));
  g5_emit(SVC_I());
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_nbargs(void* lbl) {
  g5_mark(lbl);
  g5_load(9, 1610612752);
  g5_emit(ldroff(0, 9, 0));
  g5_emit(subi(0, 0, 1));
  g5_emit(cmpi(0, 0));
  g5_branch(111, ((long)(lbl) + (long)(1)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_octetl(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(10, 0));
  g5_load(0, 24);
  g5_alloc_inline();
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 0, 0));
  g5_emit(stroff(1, 0, 8));
  g5_emit(orrr(1, 31, 10));
  g5_emit(strbio(1, 0, 16));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_ordre(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldrbio(0, 9, 16));
  g5_emit(cmpi(0, 128));
  g5_branch(111, ((long)(lbl) + (long)(3)));
  g5_emit(cmpi(0, 224));
  g5_branch(111, ((long)(lbl) + (long)(1)));
  g5_emit(cmpi(0, 240));
  g5_branch(111, ((long)(lbl) + (long)(2)));
  g5_emit(ldrbio(1, 9, 17));
  g5_emit(subi(1, 1, 128));
  g5_emit(ldrbio(2, 9, 18));
  g5_emit(subi(2, 2, 128));
  g5_emit(ldrbio(3, 9, 19));
  g5_emit(subi(3, 3, 128));
  g5_load(4, 240);
  g5_emit(subr(0, 0, 4));
  g5_load(4, 262144);
  g5_emit(mulr(0, 0, 4));
  g5_load(4, 4096);
  g5_emit(mulr(1, 1, 4));
  g5_emit(addr(0, 0, 1));
  g5_emit(movz(4, 64));
  g5_emit(mulr(2, 2, 4));
  g5_emit(addr(0, 0, 2));
  g5_emit(addr(0, 0, 3));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(ldrbio(1, 9, 17));
  g5_emit(subi(1, 1, 128));
  g5_emit(movz(4, 192));
  g5_emit(subr(0, 0, 4));
  g5_emit(movz(4, 64));
  g5_emit(mulr(0, 0, 4));
  g5_emit(addr(0, 0, 1));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(ldrbio(1, 9, 17));
  g5_emit(subi(1, 1, 128));
  g5_emit(ldrbio(2, 9, 18));
  g5_emit(subi(2, 2, 128));
  g5_emit(movz(4, 224));
  g5_emit(subr(0, 0, 4));
  g5_emit(movz(4, 4096));
  g5_emit(mulr(0, 0, 4));
  g5_emit(movz(4, 64));
  g5_emit(mulr(1, 1, 4));
  g5_emit(addr(0, 0, 1));
  g5_emit(addr(0, 0, 2));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_par(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_plist(void* lbl) {
  void* lfaux = NULL;
  void* lnocomma = NULL;
  void* ldig = NULL;
  void* lint = NULL;
  void* lcomma = NULL;
  void* lscpy = NULL;
  void* lbool = NULL;
  void* g5_run_aot = NULL;
  void* lloop = NULL;
  void* lrevloop = NULL;
  void* g5_replil = NULL;
  void* ldloop = NULL;
  void* lpos = NULL;
  void* lelem = NULL;
  void* lstrw = NULL;
  void* lnd = NULL;
  void* lrev = NULL;
  void* llwrt = NULL;
  void* lnext = NULL;
  void* ldone = NULL;
  g5_mark(lbl);
  if ((long)((g5_run_aot == 1))) {
    g5_branch(1, g5_replil);
  }
  lloop = (void*)g5_next(1);
  lnd = (void*)g5_next(2);
  lcomma = (void*)g5_next(3);
  lnocomma = (void*)g5_next(4);
  lelem = (void*)g5_next(5);
  lbool = (void*)g5_next(6);
  lfaux = (void*)g5_next(7);
  lstrw = (void*)g5_next(8);
  lscpy = (void*)g5_next(9);
  lint = (void*)g5_next(10);
  lpos = (void*)g5_next(11);
  ldig = (void*)g5_next(12);
  ldloop = (void*)g5_next(13);
  lrev = (void*)g5_next(14);
  lrevloop = (void*)g5_next(15);
  llwrt = (void*)g5_next(16);
  lnext = (void*)g5_next(17);
  ldone = (void*)g5_next(18);
  g5_emit(orrr(11, 31, 30));
  g5_emit(g5_masktag(23, 0));
  g5_emit(ldroff(24, 23, 8));
  g5_emit(ldroff(25, 23, 24));
  g5_emit(movz(26, 0));
  g5_puts("[");
  g5_mark(lloop);
  g5_emit(cmpr(26, 24));
  g5_branch(110, ldone);
  g5_emit(cmpi(26, 0));
  g5_branch(100, lnocomma);
  g5_puts(", ");
  g5_mark(lnocomma);
  g5_emit(addr(2, 26, 26));
  g5_emit(addr(2, 2, 2));
  g5_emit(addr(2, 2, 2));
  g5_emit(addr(2, 25, 2));
  g5_emit(ldroff(0, 2, 0));
  g5_emit(cmpi(22, 2));
  g5_branch(100, lbool);
  g5_emit(cmpi(22, 1));
  g5_branch(100, lstrw);
  g5_branch(0, lint);
  g5_mark(lbool);
  g5_emit(cmpi(0, 0));
  g5_branch(100, lfaux);
  g5_make_str("vrai");
  g5_branch(0, lstrw);
  g5_mark(lfaux);
  g5_make_str("faux");
  g5_mark(lstrw);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldroff(10, 9, 8));
  g5_emit(addi(1, 9, 16));
  g5_emit(movz(5, 0));
  g5_mark(lscpy);
  g5_emit(cmpr(5, 10));
  g5_branch(110, lnext);
  g5_emit(movz(0, 1));
  g5_emit(subr(2, 10, 5));
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  g5_emit(orrr(4, 31, 0));
  g5_emit(addr(1, 1, 4));
  g5_emit(addr(5, 5, 4));
  g5_branch(0, lscpy);
  g5_mark(lint);
  g5_emit(g5_asr3(0, 0));
  g5_emit(addi(6, 31, 64));
  g5_emit(orrr(7, 31, 6));
  g5_emit(cmpi(0, 0));
  g5_branch(110, lpos);
  g5_emit(movz(1, 45));
  g5_emit(strbio(1, 7, 0));
  g5_emit(addi(7, 7, 1));
  g5_emit(subr(0, 31, 0));
  g5_mark(lpos);
  g5_emit(cmpi(0, 0));
  g5_branch(101, ldig);
  g5_emit(movz(1, 48));
  g5_emit(strbio(1, 7, 0));
  g5_emit(addi(7, 7, 1));
  g5_branch(0, llwrt);
  g5_mark(ldig);
  g5_emit(addi(3, 31, 128));
  g5_emit(movz(2, 0));
  g5_mark(ldloop);
  g5_emit(cmpi(0, 0));
  g5_branch(100, lrev);
  g5_emit(movz(1, 10));
  g5_emit(udivr(4, 0, 1));
  g5_emit(msubr(5, 4, 1, 0));
  g5_emit(addi(5, 5, 48));
  g5_emit(strbio(5, 3, 0));
  g5_emit(addi(3, 3, 1));
  g5_emit(addi(2, 2, 1));
  g5_emit(orrr(0, 31, 4));
  g5_branch(0, ldloop);
  g5_mark(lrev);
  g5_emit(subi(4, 3, 1));
  g5_emit(movz(5, 0));
  g5_mark(lrevloop);
  g5_emit(cmpr(5, 2));
  g5_branch(110, llwrt);
  g5_emit(ldrbio(1, 4, 0));
  g5_emit(strbio(1, 7, 0));
  g5_emit(addi(7, 7, 1));
  g5_emit(subi(4, 4, 1));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, lrevloop);
  g5_mark(llwrt);
  g5_emit(subr(2, 7, 6));
  g5_emit(movz(0, 1));
  g5_emit(addi(1, 31, 64));
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  g5_mark(lnext);
  g5_emit(addi(26, 26, 1));
  g5_branch(0, lloop);
  g5_mark(ldone);
  g5_puts("]");
  g5_emit(movz(1, 10));
  g5_emit(strbio(1, 31, 64));
  g5_emit(movz(0, 1));
  g5_emit(addi(1, 31, 64));
  g5_emit(movz(2, 1));
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  g5_emit(orrr(30, 31, 11));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_print(void* lbl) {
  void* lbppadbody = NULL;
  void* lbpfirstloop = NULL;
  void* ldig = NULL;
  void* lbpsign = NULL;
  void* lbigp = NULL;
  void* lfin = NULL;
  void* lbpfirstdone = NULL;
  void* lbpsign2 = NULL;
  void* lwrtint = NULL;
  void* g5_run_aot = NULL;
  void* lwrtstr = NULL;
  void* lbpdigits = NULL;
  void* g5_tamponl = NULL;
  void* lstr = NULL;
  void* lrevloop = NULL;
  void* ldloop = NULL;
  void* g5_replil = NULL;
  void* lpos = NULL;
  void* lbpwrite = NULL;
  void* lbpzero = NULL;
  void* lbpcopy = NULL;
  void* lrev = NULL;
  void* lbpcopyend = NULL;
  void* lbppadloop = NULL;
  void* lcpy = NULL;
  g5_mark(lbl);
  if ((long)((g5_run_aot == 1))) {
    g5_emit(orrr(17, 31, 30));
  }
  lstr = (void*)g5_next(1);
  lcpy = (void*)g5_next(2);
  lwrtstr = (void*)g5_next(3);
  lpos = (void*)g5_next(4);
  ldig = (void*)g5_next(5);
  ldloop = (void*)g5_next(6);
  lrev = (void*)g5_next(7);
  lrevloop = (void*)g5_next(8);
  lwrtint = (void*)g5_next(9);
  lfin = (void*)g5_next(10);
  lbigp = (void*)g5_next(11);
  lbpcopy = (void*)g5_next(12);
  lbpcopyend = (void*)g5_next(13);
  lbpdigits = (void*)g5_next(14);
  lbpfirstloop = (void*)g5_next(15);
  lbpfirstdone = (void*)g5_next(16);
  lbppadloop = (void*)g5_next(17);
  lbppadbody = (void*)g5_next(18);
  lbpsign = (void*)g5_next(19);
  lbpzero = (void*)g5_next(20);
  lbpsign2 = (void*)g5_next(21);
  lbpwrite = (void*)g5_next(22);
  g5_emit(stroff(0, 31, 8));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(g5_tagbits(2, 0));
    g5_emit(cmpi(2, 2));
    g5_branch(100, g5_replil);
  }
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 3));
  g5_branch(100, lbigp);
  g5_emit(cmpi(2, 1));
  g5_branch(100, lstr);
  g5_emit(g5_asr3(0, 0));
  g5_emit(addi(6, 31, 64));
  g5_emit(orrr(7, 31, 6));
  g5_emit(cmpi(0, 0));
  g5_branch(110, lpos);
  g5_emit(movz(1, 45));
  g5_emit(strbio(1, 7, 0));
  g5_emit(addi(7, 7, 1));
  g5_emit(subr(0, 31, 0));
  g5_mark(lpos);
  g5_emit(cmpi(0, 0));
  g5_branch(101, ldig);
  g5_emit(movz(1, 48));
  g5_emit(strbio(1, 7, 0));
  g5_emit(addi(7, 7, 1));
  g5_branch(0, lwrtint);
  g5_mark(ldig);
  g5_emit(addi(3, 31, 128));
  g5_emit(movz(2, 0));
  g5_mark(ldloop);
  g5_emit(cmpi(0, 0));
  g5_branch(100, lrev);
  g5_emit(movz(1, 10));
  g5_emit(udivr(4, 0, 1));
  g5_emit(msubr(5, 4, 1, 0));
  g5_emit(addi(5, 5, 48));
  g5_emit(strbio(5, 3, 0));
  g5_emit(addi(3, 3, 1));
  g5_emit(addi(2, 2, 1));
  g5_emit(orrr(0, 31, 4));
  g5_branch(0, ldloop);
  g5_mark(lrev);
  g5_emit(subi(4, 3, 1));
  g5_emit(movz(5, 0));
  g5_mark(lrevloop);
  g5_emit(cmpr(5, 2));
  g5_branch(110, lwrtint);
  g5_emit(ldrbio(1, 4, 0));
  g5_emit(strbio(1, 7, 0));
  g5_emit(addi(7, 7, 1));
  g5_emit(subi(4, 4, 1));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, lrevloop);
  g5_mark(lwrtint);
  g5_emit(subr(2, 7, 6));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(orrr(1, 31, 2));
    g5_emit(addi(0, 31, 64));
    g5_branch(1, g5_tamponl);
  } else {
    g5_emit(movz(0, 1));
    g5_emit(addi(1, 31, 64));
    g5_emit(movz(8, 64));
    g5_emit(SVC_I());
  }
  g5_branch(0, lfin);
  g5_mark(lstr);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldroff(10, 9, 8));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(addi(0, 9, 16));
    g5_emit(orrr(1, 31, 10));
    g5_branch(1, g5_tamponl);
    g5_branch(0, lfin);
  } else {
    g5_emit(addi(1, 9, 16));
    g5_emit(movz(5, 0));
    g5_mark(lcpy);
    g5_emit(cmpr(5, 10));
    g5_branch(110, lwrtstr);
    g5_emit(movz(0, 1));
    g5_emit(subr(2, 10, 5));
    g5_emit(movz(8, 64));
    g5_emit(SVC_I());
    g5_emit(cmpi(0, 0));
    g5_branch(111, lwrtstr);
    g5_emit(orrr(4, 31, 0));
    g5_emit(addr(1, 1, 4));
    g5_emit(addr(5, 5, 4));
    g5_branch(0, lcpy);
    g5_mark(lwrtstr);
    g5_branch(0, lfin);
  }
  g5_mark(lbigp);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldroff(10, 9, 8));
  g5_emit(ldroff(11, 9, 16));
  g5_emit(addi(0, 9, 24));
  g5_load(1, 1610633216);
  g5_mark(lbpcopy);
  g5_emit(cmpi(11, 0));
  g5_branch(100, lbpcopyend);
  g5_emit(ldroff(2, 0, 0));
  g5_emit(stroff(2, 1, 0));
  g5_emit(addi(0, 0, 8));
  g5_emit(addi(1, 1, 8));
  g5_emit(subi(11, 11, 1));
  g5_branch(0, lbpcopy);
  g5_mark(lbpcopyend);
  g5_emit(ldroff(10, 9, 8));
  g5_emit(ldroff(11, 9, 16));
  g5_load(13, 1610633216);
  g5_load(14, 1610637312);
  g5_emit(orrr(12, 31, 11));
  g5_mark(lbpdigits);
  g5_emit(cmpi(12, 0));
  g5_branch(100, lbpsign);
  g5_emit(ldroff(2, 13, 0));
  g5_emit(addi(13, 13, 8));
  g5_mark(lbppadloop);
  g5_emit(movz(6, 9));
  g5_mark(lbppadbody);
  g5_emit(movz(3, 10));
  g5_emit(udivr(4, 2, 3));
  g5_emit(msubr(5, 3, 4, 2));
  g5_emit(addi(5, 5, 48));
  g5_emit(subi(14, 14, 1));
  g5_emit(strbio(5, 14, 0));
  g5_emit(orrr(2, 31, 4));
  g5_emit(subi(6, 6, 1));
  g5_emit(cmpi(6, 0));
  g5_branch(101, lbppadbody);
  g5_emit(subi(12, 12, 1));
  g5_branch(0, lbpdigits);
  g5_mark(lbpsign);
  g5_mark(lbpzero);
  g5_load(2, 1610637312);
  g5_emit(subi(2, 2, 1));
  g5_emit(cmpr(14, 2));
  g5_branch(110, lbpsign2);
  g5_emit(ldrbio(3, 14, 0));
  g5_emit(cmpi(3, 48));
  g5_branch(101, lbpsign2);
  g5_emit(addi(14, 14, 1));
  g5_branch(0, lbpzero);
  g5_mark(lbpsign2);
  g5_emit(cmpi(10, 0));
  g5_branch(100, lbpwrite);
  g5_emit(movz(2, 45));
  g5_emit(subi(14, 14, 1));
  g5_emit(strbio(2, 14, 0));
  g5_mark(lbpwrite);
  g5_load(2, 1610637312);
  g5_emit(subr(2, 2, 14));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(orrr(1, 31, 2));
    g5_emit(orrr(0, 31, 14));
    g5_branch(1, g5_tamponl);
  } else {
    g5_emit(movz(0, 1));
    g5_emit(orrr(1, 31, 14));
    g5_emit(movz(8, 64));
    g5_emit(SVC_I());
  }
  g5_branch(0, lfin);
  g5_mark(lfin);
  g5_emit(movz(1, 10));
  g5_emit(strbio(1, 31, 64));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(addi(0, 31, 64));
    g5_emit(movz(1, 1));
    g5_branch(1, g5_tamponl);
    g5_emit(orrr(30, 31, 17));
  } else {
    g5_emit(movz(0, 1));
    g5_emit(addi(1, 31, 64));
    g5_emit(movz(2, 1));
    g5_emit(movz(8, 64));
    g5_emit(SVC_I());
  }
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_quit(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_tampon(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_vider(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_repli(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_chemin_moteur(void* lbl) {
  void* lfin = NULL;
  void* lcopie = NULL;
  void* lcd = NULL;
  void* lstr = NULL;
  lstr = (void*)g5_next(1);
  lfin = (void*)g5_next(2);
  lcopie = (void*)g5_next(3);
  lcd = (void*)g5_next(4);
  g5_mark(lbl);
  g5_load(9, 1610612752);
  g5_emit(ldroff(6, 9, 8));
  g5_emit(ldroff(6, 6, 0));
  g5_emit(movz(7, 0));
  g5_mark(lstr);
  g5_emit(ldrbr(2, 6, 7));
  g5_emit(cmpi(2, 0));
  g5_branch(100, lfin);
  g5_emit(addi(7, 7, 1));
  g5_branch(0, lstr);
  g5_mark(lfin);
  g5_emit(addi(0, 7, 7));
  g5_emit(g5_lsr3(0, 0));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(addi(0, 0, 16));
  g5_alloc_inline();
  g5_emit(orrr(10, 31, 0));
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 10, 0));
  g5_emit(orrr(1, 31, 7));
  g5_emit(stroff(1, 10, 8));
  g5_emit(movz(2, 0));
  g5_mark(lcopie);
  g5_emit(cmpr(2, 7));
  g5_branch(110, lcd);
  g5_emit(ldrbr(4, 6, 2));
  g5_emit(addi(3, 2, 16));
  g5_emit(strbr(4, 10, 3));
  g5_emit(addi(2, 2, 1));
  g5_branch(0, lcopie);
  g5_mark(lcd);
  g5_emit(g5_tag1(0, 10));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_rng_core(void* z, void* a) {
  g5_emit(lsri(a, z, 30));
  g5_emit(eorr(z, z, a));
  g5_emit(movz(a, 58809));
  g5_emit(movk(a, 7396, 1));
  g5_emit(movk(a, 18285, 2));
  g5_emit(movk(a, 48984, 3));
  g5_emit(mulr(z, z, a));
  g5_emit(lsri(a, z, 27));
  g5_emit(eorr(z, z, a));
  g5_emit(movz(a, 4587));
  g5_emit(movk(a, 4913, 1));
  g5_emit(movk(a, 18875, 2));
  g5_emit(movk(a, 38096, 3));
  g5_emit(mulr(z, z, a));
  g5_emit(lsri(a, z, 31));
  g5_emit(eorr(z, z, a));
  return (void*)0;
  return NULL;
}

void* g5_emit_rng_step(void) {
  return (void*)0;
  return NULL;
}

void* g5_emit_sous(void* lbl) {
  void* lok = NULL;
  void* lrap = NULL;
  void* lneg = NULL;
  void* lc8 = NULL;
  lneg = (void*)g5_next(1);
  lok = (void*)g5_next(2);
  g5_mark(lbl);
  g5_emit(g5_asr3(1, 1));
  g5_emit(g5_asr3(2, 2));
  g5_emit(subr(3, 2, 1));
  g5_emit(cmpi(3, 0));
  g5_branch(111, lneg);
  g5_branch(0, lok);
  g5_emit(movz(3, 0));
  g5_branch(0, ((long)(lbl) + (long)(10)));
  g5_mark(lneg);
  g5_emit(movz(3, 0));
  g5_branch(0, ((long)(lbl) + (long)(10)));
  g5_mark(lok);
  g5_emit(g5_masktag(10, 0));
  g5_emit(ldroff(11, 10, 8));
  g5_emit(orrr(12, 31, 1));
  g5_emit(orrr(13, 31, 2));
  g5_emit(movz(14, 0));
  g5_emit(movz(15, 0));
  g5_emit(movz(16, 0));
  g5_emit(movz(20, 0));
  lrap = (void*)g5_next(1);
  g5_emit(movz(9, 32896));
  g5_emit(movk(9, 32896, 1));
  g5_emit(movk(9, 32896, 2));
  g5_emit(movk(9, 32896, 3));
  g5_mark(lrap);
  g5_emit(addi(17, 14, 8));
  g5_emit(cmpr(17, 12));
  g5_branch(112, ((long)(lbl) + (long)(1)));
  g5_emit(addi(17, 15, 8));
  g5_emit(cmpr(17, 11));
  g5_branch(112, ((long)(lbl) + (long)(1)));
  g5_emit(addr(17, 10, 15));
  g5_emit(ldroff(18, 17, 16));
  g5_emit(andr(18, 18, 9));
  g5_emit(cmpi(18, 0));
  g5_branch(101, ((long)(lbl) + (long)(1)));
  g5_emit(addi(15, 15, 8));
  g5_emit(addi(14, 14, 8));
  g5_branch(0, lrap);
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(cmpr(14, 13));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(cmpr(15, 11));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(cmpr(14, 12));
  g5_branch(101, ((long)(lbl) + (long)(3)));
  g5_emit(orrr(16, 31, 15));
  g5_emit(movz(20, 1));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(addi(19, 15, 16));
  g5_emit(ldrbr(17, 10, 19));
  g5_emit(cmpi(17, 128));
  g5_branch(111, ((long)(lbl) + (long)(4)));
  g5_emit(cmpi(17, 224));
  g5_branch(111, ((long)(lbl) + (long)(5)));
  g5_emit(cmpi(17, 240));
  g5_branch(111, ((long)(lbl) + (long)(6)));
  g5_emit(movz(18, 4));
  g5_branch(0, ((long)(lbl) + (long)(7)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(movz(18, 1));
  g5_branch(0, ((long)(lbl) + (long)(7)));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(movz(18, 2));
  g5_branch(0, ((long)(lbl) + (long)(7)));
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(movz(18, 3));
  g5_mark(((long)(lbl) + (long)(7)));
  g5_emit(addr(15, 15, 18));
  g5_emit(addi(14, 14, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(cmpi(20, 0));
  g5_branch(100, lneg);
  g5_emit(subr(3, 15, 16));
  g5_emit(cmpi(3, 0));
  g5_branch(111, lneg);
  g5_mark(((long)(lbl) + (long)(10)));
  g5_emit(addr(4, 3, 3));
  g5_emit(addr(4, 4, 4));
  g5_emit(addr(4, 4, 4));
  g5_emit(addi(4, 4, 24));
  g5_emit(orrr(0, 31, 4));
  g5_alloc_inline();
  g5_emit(orrr(5, 31, 0));
  g5_emit(movz(1, 1));
  g5_emit(stroff(1, 5, 0));
  g5_emit(orrr(1, 31, 3));
  g5_emit(stroff(1, 5, 8));
  g5_emit(movz(6, 0));
  g5_mark(((long)(lbl) + (long)(8)));
  g5_emit(cmpr(6, 3));
  g5_branch(110, ((long)(lbl) + (long)(9)));
  lc8 = (void*)g5_next(1);
  g5_emit(addi(17, 6, 8));
  g5_emit(cmpr(17, 3));
  g5_branch(113, lc8);
  g5_emit(addr(7, 16, 6));
  g5_emit(addi(7, 7, 16));
  g5_emit(ldrbr(7, 10, 7));
  g5_emit(addi(4, 6, 16));
  g5_emit(strbr(7, 5, 4));
  g5_emit(addi(6, 6, 1));
  g5_branch(0, ((long)(lbl) + (long)(8)));
  g5_mark(lc8);
  g5_emit(addr(7, 16, 6));
  g5_emit(addr(7, 10, 7));
  g5_emit(ldroff(17, 7, 16));
  g5_emit(addi(4, 6, 16));
  g5_emit(addr(4, 5, 4));
  g5_emit(stroff(17, 4, 0));
  g5_emit(addi(6, 6, 8));
  g5_branch(0, ((long)(lbl) + (long)(8)));
  g5_mark(((long)(lbl) + (long)(9)));
  g5_emit(g5_tag1(0, 5));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_strcmp(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_streq(void* lbl) {
  void* lt = NULL;
  void* ll = NULL;
  void* lf = NULL;
  g5_mark(lbl);
  lf = (void*)g5_next(1);
  lt = (void*)g5_next(2);
  ll = (void*)g5_next(3);
  g5_emit(g5_masktag(6, 0));
  g5_emit(g5_masktag(7, 1));
  g5_emit(ldroff(2, 6, 8));
  g5_emit(ldroff(3, 7, 8));
  g5_emit(cmpr(2, 3));
  g5_branch(101, lf);
  g5_emit(orrr(10, 31, 2));
  g5_emit(movz(2, 0));
  g5_mark(ll);
  g5_emit(cmpr(2, 10));
  g5_branch(110, lt);
  g5_emit(addi(3, 2, 16));
  g5_emit(ldrbr(4, 6, 3));
  g5_emit(ldrbr(5, 7, 3));
  g5_emit(cmpr(4, 5));
  g5_branch(101, lf);
  g5_emit(addi(2, 2, 1));
  g5_branch(0, ll);
  g5_mark(lf);
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  g5_mark(lt);
  g5_load(0, 8);
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_stub0(void* lbl) {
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
  void* g5_RL = NULL;
  g5_mark(lbl);
  g5_emit(orrr(11, 31, 30));
  g5_emit(g5_masktag(12, 0));
  g5_emit(orrr(13, 31, 1));
  g5_emit(ldroff(16, 12, 8));
  g5_emit(ldroff(14, 12, 24));
  g5_emit(ldroff(15, 12, 32));
  g5_emit(movz(9, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(cmpr(9, 16));
  g5_branch(110, ((long)(lbl) + (long)(6)));
  g5_emit(addr(8, 9, 9));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(17, 14, 8));
  g5_emit(ldroff(0, 17, 0));
  g5_emit(g5_tagbits(2, 13));
  g5_emit(cmpi(2, 1));
  g5_branch(101, ((long)(lbl) + (long)(3)));
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 1));
  g5_branch(101, ((long)(lbl) + (long)(3)));
  g5_emit(orrr(1, 31, 13));
  g5_branch(1, ((Liste*)g5_RL)->data[(long)13]);
  g5_emit(cmpi(0, 0));
  g5_branch(101, ((long)(lbl) + (long)(2)));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(addr(17, 14, 8));
  g5_emit(ldroff(0, 17, 0));
  g5_emit(cmpr(0, 13));
  g5_branch(100, ((long)(lbl) + (long)(2)));
  g5_emit(addi(9, 9, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(addi(10, 9, 1));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(cmpr(10, 16));
  g5_branch(110, ((long)(lbl) + (long)(5)));
  g5_emit(addr(8, 10, 10));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(8, 8, 8));
  g5_emit(subi(18, 8, 8));
  g5_emit(addr(17, 14, 8));
  g5_emit(ldroff(17, 17, 0));
  g5_emit(addr(19, 14, 18));
  g5_emit(stroff(17, 19, 0));
  g5_emit(addr(17, 15, 8));
  g5_emit(ldroff(17, 17, 0));
  g5_emit(addr(19, 15, 18));
  g5_emit(stroff(17, 19, 0));
  g5_emit(addi(10, 10, 1));
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(subi(16, 16, 1));
  g5_emit(stroff(16, 12, 8));
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(g5_tag2(0, 12));
  g5_emit(orrr(30, 31, 11));
  g5_emit(RET_I());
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
  void* g5_fret = NULL;
  void* sl = NULL;
  void* h = NULL;
  void* i = NULL;
  void* clef = NULL;
  void* nom = NULL;
  void* g5_fn = NULL;
  void* op = NULL;
  void* g5_sbool = NULL;
  if ((long)(((p < 0) || (((long)(p) + (long)(1)) >= ((Liste*)t)->len)))) {
    return (void*)0;
  }
  clef = (void*)((long)(0) + (long)("|"));
  if ((long)((((Liste*)t)->data[(long)p] == "slot"))) {
    if ((long)(table_cle_existe((Table*)g5_sbool, (const char*)((long)(clef) + (long)(((Liste*)t)->data[(long)((long)(p) + (long)(1))]))))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((((Liste*)t)->data[(long)p] != "("))) {
    return (void*)0;
  }
  if ((long)((((long)(p) + (long)(2)) >= ((Liste*)t)->len))) {
    return (void*)0;
  }
  h = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(1))];
  if ((long)((h == "v"))) {
    sl = (void*)g5_slot_of(f, ((Liste*)t)->data[(long)((long)(p) + (long)(2))]);
    if ((long)(((sl >= 0) && table_cle_existe((Table*)g5_sbool, (const char*)((long)(clef) + (long)(0)))))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((h == "b"))) {
    return (void*)1;
  }
  if ((long)(((h == "non") || (h == "uni")))) {
    return (void*)1;
  }
  if ((long)((h == "bin"))) {
    op = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(2))];
    if ((long)(((((((((op == "<") || (op == "<=")) || (op == ">")) || (op == ">=")) || (op == "==")) || (op == "!=")) || (op == "et")) || (op == "ou")))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)((h == "app"))) {
    nom = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(2))];
    if ((long)((nom == "cle_existe"))) {
      return (void*)1;
    }
    i = (void*)0;
    while ((long)((i < ((Liste*)g5_fn)->len))) {
      if ((long)(((((Liste*)g5_fn)->data[(long)i] == nom) && (((Liste*)g5_fret)->data[(long)i] == "booleen")))) {
        return (void*)1;
      }
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)0;
  return NULL;
}

void* g5_eval(void* t, void* pos, void* d, void* f) {
  return (void*)0;
  return NULL;
}

void* g5_fail(void* msg) {
  return (void*)0;
  return NULL;
}

void* g5_fold(void* t, void* p, void* f) {
  void* sl = NULL;
  void* an = NULL;
  void* g5_snostore = NULL;
  void* h = NULL;
  void* nom = NULL;
  void* g5_sconst = NULL;
  void* cmp = NULL;
  void* u = NULL;
  void* av = NULL;
  void* op = NULL;
  void* lim = NULL;
  void* q = NULL;
  void* b = NULL;
  void* a = NULL;
  void* bn = NULL;
  void* choix = NULL;
  void* v = NULL;
  void* cle = NULL;
  void* ad = NULL;
  void* tok = NULL;
  void* bd = NULL;
  if ((long)(table_cle_existe((Table*)g5_snostore, (const char*)""))) {
    return (void*)"";
  }
  if ((long)(((p < 0) || (p >= ((Liste*)t)->len)))) {
    return (void*)"";
  }
  tok = (void*)((Liste*)t)->data[(long)p];
  if ((long)(((tok == "entier") || (tok == "n")))) {
    if ((long)((((long)(p) + (long)(1)) >= ((Liste*)t)->len))) {
      return (void*)"";
    }
    return (void*)((long)(0) + (long)("/1"));
  }
  if ((long)((tok == "slot"))) {
    if ((long)((((long)(p) + (long)(1)) >= ((Liste*)t)->len))) {
      return (void*)"";
    }
    cle = (void*)((long)(((long)(0) + (long)("|"))) + (long)(((Liste*)t)->data[(long)((long)(p) + (long)(1))]));
    if ((long)(table_cle_existe((Table*)g5_sconst, (const char*)cle))) {
      return (void*)NULL;
    }
    return (void*)"";
  }
  if ((long)(((tok != "(") || (((long)(p) + (long)(2)) >= ((Liste*)t)->len)))) {
    return (void*)"";
  }
  h = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(1))];
  if ((long)(((h == "n") || (h == "entier")))) {
    if ((long)((((long)(p) + (long)(2)) >= ((Liste*)t)->len))) {
      return (void*)"";
    }
    return (void*)((long)(0) + (long)("/1"));
  }
  if ((long)((h == "v"))) {
    sl = (void*)g5_slot_of(f, ((Liste*)t)->data[(long)((long)(p) + (long)(2))]);
    if ((long)((sl < 0))) {
      return (void*)"";
    }
    cle = (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
    if ((long)(table_cle_existe((Table*)g5_sconst, (const char*)cle))) {
      return (void*)NULL;
    }
    return (void*)"";
  }
  if ((long)(((h == "f") || (h == "flottant")))) {
    v = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(2))];
    if ((long)((g4_pos(v, "/") >= 0))) {
      return (void*)v;
    }
    return (void*)"";
  }
  if ((long)((((h == "uni") && (((long)(p) + (long)(2)) < ((Liste*)t)->len)) && (((Liste*)t)->data[(long)((long)(p) + (long)(2))] == "-")))) {
    u = (void*)g5_fold(t, ((long)(p) + (long)(3)), f);
    if ((long)((((Liste*)u)->len == 0))) {
      return (void*)"";
    }
    return (void*)g5_rnorm(((long)(0) - (long)(g5_rnum(u))), g5_rden(u));
  }
  if ((long)((h == "app"))) {
    nom = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(2))];
    q = (void*)((long)(p) + (long)(3));
    a = (void*)g5_fold(t, q, f);
    if ((long)((((Liste*)a)->len == 0))) {
      return (void*)"";
    }
    q = (void*)((long)(q) + (long)(g5_atom_len(t, q)));
    b = (void*)g5_fold(t, q, f);
    an = (void*)g5_rnum(a);
    ad = (void*)g5_rden(a);
    bn = (void*)g5_rnum(b);
    bd = (void*)g5_rden(b);
    if ((long)(((nom == "abs") && (((Liste*)b)->len == 0)))) {
      lim = (void*)576460752303423488;
      av = (void*)an;
      if ((long)((av < 0))) {
        av = (void*)((long)(0) - (long)(av));
      }
      if ((long)(((ad == 1) && ((av > lim) || (av < ((long)(0) - (long)(lim))))))) {
        return (void*)((long)("@F|") + (long)(0));
      }
      return (void*)g5_rnorm(av, ad);
    }
    if ((long)((((nom == "min") || (nom == "max")) && (((Liste*)b)->len > 0)))) {
      cmp = (void*)((long)(((long)(((long)(an) * (long)(bd))) - (long)(bn))) * (long)(ad));
      choix = (void*)a;
      if ((long)((((nom == "min") && (cmp > 0)) || ((nom == "max") && (cmp < 0))))) {
        choix = (void*)b;
      }
      return (void*)choix;
    }
    return (void*)"";
  }
  if ((long)(((h == "bin") && (((long)(p) + (long)(3)) < ((Liste*)t)->len)))) {
    op = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(2))];
    q = (void*)((long)(p) + (long)(3));
    a = (void*)g5_fold(t, q, f);
    if ((long)((((Liste*)a)->len == 0))) {
      return (void*)"";
    }
    q = (void*)((long)(q) + (long)(g5_atom_len(t, q)));
    b = (void*)g5_fold(t, q, f);
    if ((long)((((Liste*)b)->len == 0))) {
      return (void*)"";
    }
    an = (void*)g5_rnum(a);
    ad = (void*)g5_rden(a);
    bn = (void*)g5_rnum(b);
    bd = (void*)g5_rden(b);
    if ((long)((op == "+"))) {
      return (void*)g5_rnorm(((long)(((long)(((long)(an) * (long)(bd))) + (long)(bn))) * (long)(ad)), ((long)(ad) * (long)(bd)));
    }
    if ((long)((op == "-"))) {
      return (void*)g5_rnorm(((long)(((long)(((long)(an) * (long)(bd))) - (long)(bn))) * (long)(ad)), ((long)(ad) * (long)(bd)));
    }
    if ((long)((op == "*"))) {
      return (void*)g5_rnorm(((long)(an) * (long)(bn)), ((long)(ad) * (long)(bd)));
    }
    if ((long)((op == "/"))) {
      if ((long)((bn == 0))) {
        return (void*)"";
      }
      return (void*)g5_rnorm(((long)(an) * (long)(bd)), ((long)(ad) * (long)(bn)));
    }
    if ((long)((op == "%"))) {
      if ((long)((((ad != 1) || (bd != 1)) || (bn == 0)))) {
        return (void*)"";
      }
      return (void*)g5_rnorm(((long)(an) % (long)(bn)), 1);
    }
    if ((long)((op == "^"))) {
      if ((long)(((((ad != 1) || (bd != 1)) || (bn < 0)) || (bn > 512)))) {
        return (void*)"";
      }
      return (void*)g5_rnorm(((long)(an) ^ (long)(bn)), 1);
    }
  }
  return (void*)"";
  return NULL;
}

void* g5_framesize(void* f) {
  void* n = NULL;
  n = (void*)((long)(((long)(g5_lay_v(0)) + (long)(g5_lay_v(2)))) * (long)(((long)(g5_lay_v(3)) + (long)(1))));
  if ((long)((((long)(n) % (long)(2)) == 1))) {
    n = (void*)((long)(n) + (long)(1));
  }
  return (void*)((long)(((long)(16) + (long)(8))) * (long)(n));
  return NULL;
}

void* g5_gaddr(void* ix, void* rd) {
  if ((long)(((ix < 0) || (ix >= 512)))) {
    return (void*)g5_fail(((long)("globale G5 hors borne : ") + (long)(0)));
  }
  g5_load(rd, ((long)(((long)(1610629120) + (long)(8))) * (long)(ix)));
  return (void*)0;
  return NULL;
}

void* g5_global_id(void* nom) {
  return (void*)0;
  return NULL;
}

void* g5_hasbig(void* t, void* p, void* f) {
  void* lim = NULL;
  void* sl = NULL;
  void* cn = NULL;
  void* i = NULL;
  void* cle = NULL;
  void* fin = NULL;
  void* cd = NULL;
  void* g5_sconst = NULL;
  void* v = NULL;
  void* cv = NULL;
  void* tk = NULL;
  if ((long)(((p < 0) || (p >= ((Liste*)t)->len)))) {
    return (void*)0;
  }
  fin = (void*)g5_skip_expr(t, p);
  if ((long)((((Liste*)t)->data[(long)p] != "("))) {
    fin = (void*)((long)(p) + (long)(g5_atom_len(t, p)));
  }
  lim = (void*)576460752303423488;
  i = (void*)p;
  while ((long)(((i < fin) && (i < ((Liste*)t)->len)))) {
    tk = (void*)((Liste*)t)->data[(long)i];
    if ((long)((((tk == "entier") || (tk == "n")) && (((long)(i) + (long)(1)) < ((Liste*)t)->len)))) {
      v = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(i) + (long)(1))]);
      if ((long)(((v > lim) || (v < ((long)(0) - (long)(lim)))))) {
        return (void*)1;
      }
    }
    if ((long)((((tk == "slot") || (tk == "v")) && (((long)(i) + (long)(1)) < ((Liste*)t)->len)))) {
      sl = (void*)((long)(0) - (long)(1));
      if ((long)((tk == "slot"))) {
        sl = (void*)g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(i) + (long)(1))]);
      } else {
        sl = (void*)g5_slot_of(f, ((Liste*)t)->data[(long)((long)(i) + (long)(1))]);
      }
      if ((long)((sl >= 0))) {
        cle = (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
        if ((long)(table_cle_existe((Table*)g5_sconst, (const char*)cle))) {
          cv = (void*)NULL;
          cn = (void*)g5_rnum(cv);
          cd = (void*)g5_rden(cv);
          if ((long)((((cn > lim) || (cn < ((long)(0) - (long)(lim)))) || (cd > lim)))) {
            return (void*)1;
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* g5_hasdiv(void* t, void* p) {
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
  return (void*)((long)(((long)(16) + (long)(8))) * (long)(((long)(((long)(((long)(((long)(((long)(((long)(g5_lay_v(0)) + (long)(g5_lay_v(2)))) * (long)(d))) + (long)(8))) + (long)(g5_lay_v(1)))) + (long)(12))) + (long)(i))));
  return NULL;
}

void* g5_load(void* rd, void* v) {
  return (void*)0;
  return NULL;
}

void* g5_load_val(void* rd, void* v) {
  void* i = NULL;
  void* neg = NULL;
  void* nl = NULL;
  void* limbs = NULL;
  void* u = NULL;
  if ((long)(((v >= ((long)(0) - (long)(576460752303423488))) && (v <= 576460752303423487)))) {
    g5_load(rd, v);
    g5_emit(g5_lsl3(rd, rd));
    return (void*)0;
  }
  neg = (void*)0;
  u = (void*)v;
  if ((long)((u < 0))) {
    neg = (void*)1;
    u = (void*)((long)(0) - (long)(u));
  }
Liste* tmp281 = liste_new(1);
tmp281->data[0] = (long)0;
  limbs = (void*)tmp281;
  while ((long)((u > 0))) {
liste_joindre((Liste*)limbs, (long)((long)(u) % (long)(1000000000)));
    limbs;
    u = (void*)NULL;
  }
  nl = (void*)((Liste*)limbs)->len;
  g5_load(0, ((long)(((long)(24) + (long)(8))) * (long)(nl)));
  g5_alloc_inline();
  g5_load(1, 3);
  g5_emit(stroff(1, 0, 0));
  g5_load(1, neg);
  g5_emit(stroff(1, 0, 8));
  g5_load(1, nl);
  g5_emit(stroff(1, 0, 16));
  i = (void*)0;
  while ((long)((i < nl))) {
    g5_load(1, ((Liste*)limbs)->data[(long)i]);
    g5_emit(stroff(1, 0, ((long)(((long)(24) + (long)(8))) * (long)(i))));
    i = (void*)((long)(i) + (long)(1));
  }
  g5_emit(g5_tag1(0, 0));
  g5_emit(g5_tag2(0, 0));
  if ((long)((rd != 0))) {
    g5_emit(orrr(rd, 31, 0));
  }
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
  return (void*)0;
  return NULL;
}

void* g5_reciproke(void* c) {
Liste* tmp282 = liste_new(1);
tmp282->data[0] = (long)"";
  return (void*)tmp282;
  return NULL;
}

void* g5_make_str(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_mark(void* l) {
  return (void*)0;
  return NULL;
}

void* g5_masktag(void* rd, void* rn) {
  return (void*)((long)(((long)(((long)(2457726976) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_next(void* k) {
  void* ctr = NULL;
  void* g5_next_tab = NULL;
  ctr = (void*)0;
  if ((long)(table_cle_existe((Table*)g5_next_tab, (const char*)"ctr"))) {
    ctr = (void*)((Liste*)g5_next_tab)->data[(long)"ctr"];
    NULL;
  }
  ctr = (void*)((long)(ctr) + (long)(1));
table_inserer((Table*)g5_next_tab, (const char*)"ctr", (long)ctr);
  g5_next_tab;
  return (void*)((long)(((long)(((long)(1000000000) + (long)(ctr))) * (long)(64))) + (long)(k));
  return NULL;
}

void* g5_noms(void* s) {
  return (void*)"";
  return NULL;
}

void* g5_nu_op(void* ligne) {
  return (void*)"";
  return NULL;
}

void* g5_op(void* op, void* f, void* principal, void* printl, void* exitl) {
  return (void*)0;
  return NULL;
}

void* g5_parse(void* src) {
  return (void*)0;
  return NULL;
}

void* g5_patch(void) {
Liste* tmp283 = liste_new(1);
tmp283->data[0] = (long)0;
  return (void*)tmp283;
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
  return (void*)0;
  return NULL;
}

void* g5_read_var(void* f, void* nom) {
  return (void*)0;
  return NULL;
}

void* g5_rnorm(void* a0, void* b0) {
  return (void*)"";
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
Table* tmp284 = table_new();
  return (void*)tmp284;
  return NULL;
}

void* g5_slot_of(void* f, void* nom) {
  void* g5_fsl = NULL;
  void* t = NULL;
  if ((long)(((f < 0) || (!(table_cle_existe((Table*)g5_fsl, (const char*)f)))))) {
    return (void*)((long)(0) - (long)(1));
  }
  t = (void*)((Liste*)g5_fsl)->data[(long)f];
  if ((long)(table_cle_existe((Table*)t, (const char*)nom))) {
    return (void*)g4_entier_ou_zero(NULL);
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* g5_slotoff(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_sub(void* s, void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* g5_tag1(void* rd, void* rn) {
  return (void*)((long)(((long)(((long)(2990538752) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_tag2(void* rd, void* rn) {
  return (void*)0;
  return NULL;
}

void* g5_tagbits(void* rd, void* rn) {
  return (void*)0;
  return NULL;
}

void* g5_tmpoff(void* d) {
  return (void*)((long)(((long)(16) + (long)(8))) * (long)(((long)(((long)(g5_lay_v(0)) + (long)(g5_lay_v(2)))) * (long)(d))));
  return NULL;
}

void* g5_tokens(void* s) {
Liste* tmp285 = liste_new(1);
tmp285->data[0] = (long)"";
  return (void*)tmp285;
  return NULL;
}

void* g5_unescape(void* tok) {
  return (void*)"";
  return NULL;
}

void* g5_utf8(void* cp) {
Liste* tmp286 = liste_new(1);
tmp286->data[0] = (long)0;
  return (void*)tmp286;
  return NULL;
}

void* g5_wrap(void* v, void* m) {
  return (void*)0;
  return NULL;
}

void* g5_write_slot(void* f, void* sl) {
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
  return (void*)0;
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
  return (void*)((long)(((long)(((long)(((long)(((long)(4068474880) + (long)(sh))) * (long)(2097152))) + (long)(im))) * (long)(32))) + (long)(rd));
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
  return (void*)((long)(((long)(((long)(((long)(((long)(2852126720) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* sdivr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2596277248) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* strbio(void* rt, void* rn, void* off) {
  return (void*)0;
  return NULL;
}

void* strbr(void* rt, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* stroff(void* rt, void* rn, void* off) {
  return (void*)0;
  return NULL;
}

void* subi(void* rd, void* rn, void* im) {
  return (void*)((long)(((long)(((long)(((long)(((long)(3506438144) + (long)(im))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* subr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* u16le(void* v) {
  void* b1 = NULL;
  void* b0 = NULL;
  b0 = (void*)((long)(v) % (long)(256));
  b1 = (void*)((long)(0) % (long)(256));
  return (void*)((long)(octet_brut(b0)) + (long)(octet_brut(b1)));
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
  return (void*)0;
  return NULL;
}

void* subsr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(3942645760) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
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
  return (void*)((long)(((long)(((long)(((long)(((long)(4162873344) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rt));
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
  void* r = NULL;
  void* n = NULL;
  void* buf = NULL;
  void* i = NULL;
  void* c = NULL;
Liste* tmp287 = liste_new(1);
tmp287->data[0] = (long)"";
  r = (void*)tmp287;
  buf = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)((Liste*)s)->data[(long)i];
    if ((long)((c == "\\n"))) {
liste_joindre((Liste*)r, (long)buf);
      r;
      buf = (void*)"";
    } else {
      if ((long)((c != "\\r"))) {
        buf = (void*)((long)(buf) + (long)(c));
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
liste_joindre((Liste*)r, (long)buf);
  r;
  return (void*)r;
  return NULL;
}

void* js_tokens(void* s) {
Liste* tmp288 = liste_new(1);
tmp288->data[0] = (long)"";
  return (void*)tmp288;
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
  void* js_count = NULL;
  void* js_noms = NULL;
  void* js_start = NULL;
  void* cur = NULL;
  void* nops = NULL;
  void* js_par = NULL;
  void* lig = NULL;
  void* js_ops = NULL;
  void* npar = NULL;
  void* noms_txt = NULL;
  void* k = NULL;
  void* l = NULL;
  void* js_fn = NULL;
  l = (void*)js_lignes(rir);
  cur = (void*)0;
  k = (void*)1;
  npar = (void*)0;
  nops = (void*)0;
  while ((long)((k < ((Liste*)l)->len))) {
    lig = (void*)js_trim(((Liste*)l)->data[(long)k]);
    if ((long)((js_debut(lig, "fonction ") == 1))) {
      if ((long)((cur > 0))) {
liste_joindre((Liste*)js_par, (long)npar);
        js_par;
liste_joindre((Liste*)js_count, (long)nops);
        js_count;
      }
      cur = (void*)((long)(cur) + (long)(1));
      npar = (void*)0;
      nops = (void*)0;
liste_joindre((Liste*)js_fn, (long)0);
      js_fn;
liste_joindre((Liste*)js_noms, (long)"");
      js_noms;
liste_joindre((Liste*)js_start, (long)((Liste*)js_ops)->len);
      js_start;
    } else {
      if ((long)(((cur > 0) && (js_debut(lig, "param ") == 1)))) {
        npar = (void*)((long)(npar) + (long)(1));
      } else {
        if ((long)(((cur > 0) && ((js_debut(lig, "noms ") == 1) || (lig == "noms"))))) {
          noms_txt = (void*)"";
          if ((long)((js_debut(lig, "noms ") == 1))) {
            noms_txt = (void*)NULL;
          }
liste_joindre((Liste*)js_ops, (long)((long)("NOMS|") + (long)(noms_txt)));
          js_ops;
        } else {
          if ((long)(((cur > 0) && (js_est_op(lig) == 1)))) {
liste_joindre((Liste*)js_ops, (long)lig);
            js_ops;
            nops = (void*)((long)(nops) + (long)(1));
          }
        }
      }
    }
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((cur > 0))) {
liste_joindre((Liste*)js_par, (long)npar);
    js_par;
liste_joindre((Liste*)js_count, (long)nops);
    js_count;
  }
  return (void*)cur;
  return NULL;
}

void* js_fn_id(void* nom) {
  void* i = NULL;
  void* js_fn = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)js_fn)->len))) {
    if ((long)((((Liste*)js_fn)->data[(long)i] == nom))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* js_slot_of(void* fi, void* nom) {
  void* js_count = NULL;
  void* f = NULL;
  void* j = NULL;
  void* n = NULL;
  void* p = NULL;
  void* start = NULL;
  void* count = NULL;
  void* lig = NULL;
  void* js_ops = NULL;
  void* i = NULL;
  void* ix = NULL;
  void* js_start = NULL;
  void* s = NULL;
  void* d = NULL;
  start = (void*)((Liste*)js_start)->data[(long)fi];
  count = (void*)((Liste*)js_count)->data[(long)fi];
  j = (void*)1;
  while ((long)(((long)((j <= count)) + (long)(1)))) {
    lig = (void*)((Liste*)js_ops)->data[(long)((long)(((long)(start) + (long)(j))) - (long)(1))];
    if ((long)((js_debut(lig, "NOMS|") == 1))) {
      s = (void*)NULL;
      i = (void*)0;
      n = (void*)((Liste*)s)->len;
      while ((long)((i < n))) {
        if ((long)((0 == "["))) {
          p = (void*)((long)(i) + (long)(1));
          while ((long)(((p < n) && (0 != "]")))) {
            p = (void*)((long)(p) + (long)(1));
          }
          ix = (void*)NULL;
          d = (void*)((long)(p) + (long)(1));
          f = (void*)d;
          while ((long)((((f < n) && (0 != " ")) && (0 != "[")))) {
            f = (void*)((long)(f) + (long)(1));
          }
          if ((long)((0 == nom))) {
            return (void*)ix;
          }
          i = (void*)f;
        } else {
          i = (void*)((long)(i) + (long)(1));
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* js_emit(void* w) {
  void* js_rel = NULL;
  void* js_code = NULL;
liste_joindre((Liste*)js_code, (long)js_wrap(w, 4294967296));
  js_code;
liste_joindre((Liste*)js_rel, (long)"");
  js_rel;
  return (void*)((long)(((Liste*)js_code)->len) - (long)(1));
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
  return (void*)0;
  return NULL;
}

void* js_patch(void) {
Liste* tmp289 = liste_new(1);
tmp289->data[0] = (long)0;
  return (void*)tmp289;
  return NULL;
}

void* js_mov(void* rd, void* v0) {
  return (void*)0;
  return NULL;
}

void* js_newtmp(void) {
  void* js_ctr = NULL;
liste_joindre((Liste*)js_ctr, (long)"t");
  js_ctr;
  return (void*)((Liste*)js_ctr)->len;
  return NULL;
}

void* js_slotoff(void* i) {
  return (void*)0;
  return NULL;
}

void* js_frame(void) {
  return (void*)4080;
  return NULL;
}

void* js_cond(void* op) {
  return (void*)0;
  return NULL;
}

void* js_expr(void* t, void* p, void* fi) {
  return (void*)0;
  return NULL;
}

void* js_emit_print(void) {
  return (void*)0;
  return NULL;
}

void* js_emit_fn(void* fi) {
  return (void*)0;
  return NULL;
}

void* js_assemble(void* parts) {
  void* out = NULL;
  void* i = NULL;
Liste* tmp290 = liste_new(1);
tmp290->data[0] = (long)"";
  out = (void*)tmp290;
  i = (void*)1;
  while ((long)((i < ((Liste*)parts)->len))) {
    if ((long)((((long)(i) + (long)(1)) < ((Liste*)parts)->len))) {
liste_joindre((Liste*)out, (long)((long)(((Liste*)parts)->data[(long)i]) + (long)(((Liste*)parts)->data[(long)((long)(i) + (long)(1))])));
      out;
      i = (void*)((long)(i) + (long)(2));
    } else {
liste_joindre((Liste*)out, (long)((Liste*)parts)->data[(long)i]);
      out;
      i = (void*)((long)(i) + (long)(1));
    }
  }
  if ((long)((((Liste*)out)->len == 2))) {
    return (void*)((Liste*)out)->data[(long)1];
  }
  if ((long)((((Liste*)out)->len == 1))) {
    return (void*)"";
  }
  return (void*)js_assemble(out);
  return NULL;
}

void* js_elf(void* code) {
  return (void*)"";
  return NULL;
}

void* js_eligible(void* rir) {
  return (void*)0;
  return NULL;
}

void* or_dummy2(void* w) {
  if ((long)((or_dummy(w) != 1))) {
    return (void*)1;
  }
  if ((long)((((((((((((((w == "flottant") || (w == "surcharge")) || (w == "appel_dynamique")) || (w == "affect")) || (w == "affect_ast")) || (w == "expr_stmt")) || (w == "liste")) || (w == "div")) || (w == "mod")) || (w == "et")) || (w == "ou")) || (w == "^")) || (w == "%")))) {
    return (void*)1;
  }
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
  void* elf = NULL;
  void* chemin = NULL;
  elf = (void*)js_compiler(rir);
  if ((long)(((((Liste*)elf)->len < 4) || (0 != "OK|")))) {
    return (void*)0;
  }
  chemin = (void*)((long)(dossier_temp()) + (long)("/rose_jit_self.elf"));
  NULL;
  chmod(chemin, 493);
  execve(chemin);
  return (void*)0;
  return NULL;
}

void* mc_scan_pos(void* s, void* mot, void* dep) {
  void* bloc = NULL;
  void* pas = NULL;
  void* n = NULL;
  void* j = NULL;
  void* m = NULL;
  void* i = NULL;
  void* bn = NULL;
  void* fin = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)mot)->len;
  if ((long)((((m < 1) || (dep < 0)) || (((long)(dep) + (long)(m)) > n)))) {
    return (void*)((long)(0) - (long)(1));
  }
  pas = (void*)64;
  i = (void*)dep;
  while ((long)((((long)(i) + (long)(m)) <= n))) {
    fin = (void*)((long)(((long)(((long)(i) + (long)(pas))) + (long)(m))) - (long)(1));
    if ((long)((fin > n))) {
      fin = (void*)n;
    }
    bloc = (void*)NULL;
    bn = (void*)((Liste*)bloc)->len;
    j = (void*)0;
    while ((long)((((long)(j) + (long)(m)) <= bn))) {
      if ((long)((0 == mot))) {
        return (void*)((long)(i) + (long)(j));
      }
      j = (void*)((long)(j) + (long)(1));
    }
    i = (void*)((long)(i) + (long)(pas));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* mc_scan_lignes(void* s) {
Liste* tmp291 = liste_new(1);
tmp291->data[0] = (long)"";
  return (void*)tmp291;
  return NULL;
}

void* mc_scan_caracteres(void* s) {
Liste* tmp292 = liste_new(1);
tmp292->data[0] = (long)"";
  return (void*)tmp292;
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
  return (void*)"";
  return NULL;
}

void* mc_enc(void* s) {
  return (void*)"";
  return NULL;
}

void* mc_dec(void* s, void* p) {
  void* r = NULL;
  void* n = NULL;
  void* i = NULL;
  void* k = NULL;
  void* d = NULL;
  n = (void*)((Liste*)s)->len;
  i = (void*)p;
  while ((long)(((i < n) && (0 != ":")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  k = (void*)NULL;
  d = (void*)((long)(i) + (long)(1));
Liste* tmp293 = liste_new(1);
tmp293->data[0] = (long)"";
  r = (void*)tmp293;
liste_joindre((Liste*)r, (long)0);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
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
  void* refus = NULL;
  void* i = NULL;
  void* interdits = NULL;
Liste* tmp294 = liste_new(9);
tmp294->data[0] = (long)"hasard";
tmp294->data[1] = (long)"prng";
tmp294->data[2] = (long)"temps";
tmp294->data[3] = (long)"graine";
tmp294->data[4] = (long)"chmod";
tmp294->data[5] = (long)"execve";
tmp294->data[6] = (long)"quitter";
tmp294->data[7] = (long)"afficher_erreur";
tmp294->data[8] = (long)"lire_bytes";
  interdits = (void*)tmp294;
  i = (void*)0;
  while ((long)((i < ((Liste*)interdits)->len))) {
    if ((long)((mc_scan_pos(rir, ((Liste*)interdits)->data[(long)i], 0) >= 0))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
Liste* tmp295 = liste_new(7);
tmp295->data[0] = (long)"(app lire_texte (s \\\"/dev/";
tmp295->data[1] = (long)"(app ecrire_bytes (s \\\"/dev/stdin";
tmp295->data[2] = (long)"(app ecrire_bytes (s \\\"/dev/stderr";
tmp295->data[3] = (long)"(app ecrire_binaire (s \\\"/dev/stdin";
tmp295->data[4] = (long)"(app ecrire_binaire (s \\\"/dev/stderr";
tmp295->data[5] = (long)"(app ecrire_texte (s \\\"/dev/stdin";
tmp295->data[6] = (long)"(app ecrire_texte (s \\\"/dev/stderr";
  refus = (void*)tmp295;
  i = (void*)0;
  while ((long)((i < ((Liste*)refus)->len))) {
    if ((long)((mc_scan_pos(rir, ((Liste*)refus)->data[(long)i], 0) >= 0))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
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
Liste* tmp296 = liste_new(1);
tmp296->data[0] = (long)"";
  return (void*)tmp296;
  return NULL;
}

void* mcce_unescape(void* tok) {
  return (void*)"";
  return NULL;
}

void* mcce_normdec(void* tok) {
  void* n = NULL;
  void* i = NULL;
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
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((((long)((i < n)) - (long)(1)) && (0 == "0")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  s = (void*)NULL;
  if ((long)(((((Liste*)s)->len == 1) && (s == "0")))) {
    return (void*)"0";
  }
  if ((long)((neg == 1))) {
    return (void*)((long)("-") + (long)(s));
  }
  return (void*)s;
  return NULL;
}

void* mcce_digits(void* s) {
  return (void*)0;
  return NULL;
}

void* mcce_int(void* tok) {
  return (void*)0;
  return NULL;
}

void* mcce_var(void* vars, void* nom) {
  void* i = NULL;
  i = (void*)1;
  while ((long)((((long)(i) + (long)(1)) < ((Liste*)vars)->len))) {
    if ((long)((((Liste*)vars)->data[(long)i] == nom))) {
      return (void*)((Liste*)vars)->data[(long)((long)(i) + (long)(1))];
    }
    i = (void*)((long)(i) + (long)(2));
  }
  return (void*)"";
  return NULL;
}

void* mcce_eval(void* t, void* p, void* vars) {
Liste* tmp297 = liste_new(1);
tmp297->data[0] = (long)"";
  return (void*)tmp297;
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
  void* i = NULL;
  i = (void*)1;
  while ((long)((((long)(i) + (long)(1)) < ((Liste*)noms)->len))) {
    if ((long)((((Liste*)noms)->data[(long)i] == slot))) {
      return (void*)((Liste*)noms)->data[(long)((long)(i) + (long)(1))];
    }
    i = (void*)((long)(i) + (long)(2));
  }
  return (void*)slot;
  return NULL;
}

void* mcce_src_lines(void* src) {
Liste* tmp298 = liste_new(1);
tmp298->data[0] = (long)"";
  return (void*)tmp298;
  return NULL;
}

void* mcce_src_arg(void* a, void* long_ok) {
  return (void*)"";
  return NULL;
}

void* mcce_src_args(void* s) {
Liste* tmp299 = liste_new(1);
tmp299->data[0] = (long)"";
  return (void*)tmp299;
  return NULL;
}

void* mcce_src_pos(void* s, void* mot) {
  void* n = NULL;
  void* m = NULL;
  void* prof = NULL;
  void* i = NULL;
  void* egc = NULL;
  void* fin = NULL;
  void* c = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)mot)->len;
  prof = (void*)0;
  egc = (void*)0;
  i = (void*)0;
  c = (void*)"";
  fin = (void*)0;
  while ((long)(((((long)(i) + (long)(m)) <= n) && (fin == 0)))) {
    c = (void*)NULL;
    if ((long)((egc == 1))) {
      if ((long)((c == "\\\\"))) {
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((c == "\\\""))) {
          egc = (void*)0;
        }
      }
    } else {
      if ((long)(((prof == 0) && (0 == mot)))) {
        return (void*)i;
      } else {
        if ((long)((c == "\\\""))) {
          egc = (void*)1;
        } else {
          if ((long)((c == "("))) {
            prof = (void*)((long)(prof) + (long)(1));
          } else {
            if ((long)((c == ")"))) {
              prof = (void*)((long)(prof) - (long)(1));
            }
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* mcce_src_expr(void* e) {
  return (void*)"";
  return NULL;
}

void* mcce_fold_source(void* src) {
  return (void*)"";
  return NULL;
}

void* mcce_fold(void* rir) {
  return (void*)"";
  return NULL;
}

void* mc_const_programme(void* rir) {
  void* lb = NULL;
  void* out = NULL;
  void* lignes = NULL;
  void* i = NULL;
  void* base = NULL;
  void* v = NULL;
  void* pay = NULL;
  void* nv = NULL;
  void* l = NULL;
  void* lc = NULL;
  out = (void*)"";
  nv = (void*)0;
  base = (void*)"afficher_abstrait entier ";
  lb = (void*)((Liste*)base)->len;
  lignes = (void*)mc_scan_lignes(rir);
  i = (void*)1;
  while ((long)((i < ((Liste*)lignes)->len))) {
    l = (void*)((Liste*)lignes)->data[(long)i];
    i = (void*)((long)(i) + (long)(1));
    if ((long)(((((((l != "rir") && (l != "fonction $principal")) && (l != "  retour vide")) && (l != "  n_slots 0")) && (l != "  noms")) && (l != "  ops")))) {
      lc = (void*)trim(l);
      if ((long)(((long)((((Liste*)lc)->len < 5)) + (long)(lb)))) {
        return (void*)"";
      }
      if ((long)((!(digits_only(NULL))))) {
        return (void*)"";
      }
      if ((long)((0 != " "))) {
        return (void*)"";
      }
      pay = (void*)NULL;
      if ((long)((0 != base))) {
        return (void*)"";
      }
      v = (void*)bnorm(NULL);
      if ((long)((nv > 0))) {
        out = (void*)((long)(out) + (long)("\\n"));
      }
      out = (void*)((long)(out) + (long)(v));
      nv = (void*)((long)(nv) + (long)(1));
    }
  }
  if ((long)((nv == 0))) {
    return (void*)"";
  }
  return (void*)out;
  return NULL;
}

void* mcf_ok(void* v) {
  return (void*)0;
  return NULL;
}

void* mcf_eval(void* t, void* p, void* sv) {
Liste* tmp300 = liste_new(1);
tmp300->data[0] = (long)"";
  return (void*)tmp300;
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
  void* n = NULL;
  void* i = NULL;
  void* neg = NULL;
  void* c = NULL;
  void* v = NULL;
  n = (void*)((Liste*)s)->len;
  v = (void*)0;
  i = (void*)0;
  neg = (void*)0;
  if ((long)((n > 0))) {
    if ((long)((0 == 45))) {
      neg = (void*)1;
      i = (void*)1;
    }
  }
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)(((c >= 48) && (c <= 57)))) {
      v = (void*)((long)(((long)(v) * (long)(10))) + (long)(((long)(c) - (long)(48))));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(neg)) {
    return (void*)((long)(0) - (long)(v));
  }
  return (void*)v;
  return NULL;
}

void* bud_tokens(void* txt) {
Liste* tmp301 = liste_new(1);
tmp301->data[0] = (long)"";
  return (void*)tmp301;
  return NULL;
}

void* bud_idx(void* r) {
  return (void*)0;
  return NULL;
}

void* bud_acc(void* r) {
  void* n = NULL;
  void* out = NULL;
  void* i = NULL;
Liste* tmp302 = liste_new(1);
tmp302->data[0] = (long)"";
  out = (void*)tmp302;
  i = (void*)1;
  n = (void*)((Liste*)r)->len;
  while ((long)((i < n))) {
liste_joindre((Liste*)out, (long)((Liste*)r)->data[(long)i]);
    out;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)out;
  return NULL;
}

void* bud_sceller(void* j, void* p) {
Liste* tmp303 = liste_new(1);
tmp303->data[0] = (long)"";
  return (void*)tmp303;
  return NULL;
}

void* bud_objet(void* t, void* i, void* prefix, void* acc) {
Liste* tmp304 = liste_new(1);
tmp304->data[0] = (long)"";
  return (void*)tmp304;
  return NULL;
}

void* bud_valeur(void* t, void* i, void* cle, void* acc) {
  void* r = NULL;
  void* j = NULL;
  void* p = NULL;
  void* k = NULL;
  void* nt = NULL;
  void* tk = NULL;
  nt = (void*)((Liste*)t)->len;
  j = (void*)i;
  p = (void*)acc;
  if ((long)((j < nt))) {
    tk = (void*)((Liste*)t)->data[(long)j];
    if ((long)((tk == "{"))) {
      r = (void*)bud_objet(t, ((long)(j) + (long)(1)), ((long)(cle) + (long)(".")), p);
      j = (void*)bud_idx(r);
      p = (void*)bud_acc(r);
    } else {
      if ((long)((tk == "["))) {
        j = (void*)((long)(j) + (long)(1));
        k = (void*)0;
        while ((long)(((j < nt) && (((Liste*)t)->data[(long)j] != "]")))) {
          if ((long)((((Liste*)t)->data[(long)j] == ","))) {
            j = (void*)((long)(j) + (long)(1));
          } else {
            r = (void*)bud_valeur(t, j, ((long)(((long)(cle) + (long)("."))) + (long)(0)), p);
            j = (void*)bud_idx(r);
            p = (void*)bud_acc(r);
            k = (void*)((long)(k) + (long)(1));
          }
        }
        if ((long)(((j < nt) && (((Liste*)t)->data[(long)j] == "]")))) {
          j = (void*)((long)(j) + (long)(1));
        }
      } else {
liste_joindre((Liste*)p, (long)((long)(((long)(cle) + (long)("="))) + (long)(tk)));
        p;
        j = (void*)((long)(j) + (long)(1));
      }
    }
  }
  return (void*)bud_sceller(j, p);
  return NULL;
}

void* bud_parse(void* txt) {
Liste* tmp305 = liste_new(1);
tmp305->data[0] = (long)"";
  return (void*)tmp305;
  return NULL;
}

void* bud_champ(void* paires, void* cle) {
  return (void*)"";
  return NULL;
}

void* bud_entier(void* paires, void* cle) {
  return (void*)0;
  return NULL;
}

void* bud_booleen(void* paires, void* cle) {
  return (void*)0;
  return NULL;
}

void* bud_pos_egale(void* p) {
  void* n = NULL;
  void* i = NULL;
  n = (void*)((Liste*)p)->len;
  i = (void*)0;
  while ((long)((i < n))) {
    if ((long)((0 == 61))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* bud_valider(void* paires) {
  return (void*)0;
  return NULL;
}

void* tx_ligne(void* ls, void* i) {
  if ((long)(((i < 0) || (i >= ((Liste*)ls)->len)))) {
    return (void*)"";
  }
  return (void*)((Liste*)ls)->data[(long)i];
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
Liste* tmp306 = liste_new(1);
tmp306->data[0] = (long)"";
  return (void*)tmp306;
  return NULL;
}

void* tx_mot(void* s, void* i) {
  return (void*)"";
  return NULL;
}

void* tx_mot_suiv(void* s, void* i) {
  while ((long)(((i < ((Liste*)s)->len) && ((0 == 0) == 0)))) {
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)i;
  return NULL;
}

void* tx_tokens(void* s) {
  void* r = NULL;
  void* guil = NULL;
  void* cur = NULL;
  void* n = NULL;
  void* i = NULL;
  void* txt = NULL;
  void* pos = NULL;
  void* c = NULL;
Liste* tmp307 = liste_new(1);
tmp307->data[0] = (long)"";
  r = (void*)tmp307;
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  cur = (void*)"";
  guil = (void*)0;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((guil == 1))) {
      cur = (void*)((long)(cur) + (long)(c));
      if ((long)(((c == "\\\\") && (((long)(i) + (long)(1)) < n)))) {
        cur = (void*)((long)(cur) + (long)(0));
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((c == "') { $guil = 0; joindre($r, $cur); $cur = "))) {
          guil = (void*)1;
          cur = (void*)((long)(cur) + (long)(c));
        } else {
          if ((long)((c == 0))) {
            if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)r, (long)cur);
              r;
              cur = (void*)"";
            }
liste_joindre((Liste*)r, (long)c);
            r;
          } else {
            if ((long)((c == 0))) {
              if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)r, (long)cur);
                r;
                cur = (void*)"";
              }
            } else {
              cur = (void*)((long)(cur) + (long)(c));
            }
          }
        }
      }
      i = (void*)((long)(i) + (long)(1));
    }
    if ((long)((((Liste*)cur)->len > 0))) {
liste_joindre((Liste*)r, (long)cur);
      r;
    }
    return (void*)r;
  }
  NULL;
  NULL;
  0;
  ((0 < 0) > 0);
Liste* tmp308 = liste_new(1);
tmp308->data[0] = (long)"";
  return (void*)tmp308;
  return NULL;
}

void* tx_nom(void* nom) {
  return (void*)"";
  return NULL;
}

void* tx_lit(void* tok, void* c) {
  void* t = NULL;
  t = (void*)tok;
  if ((long)((((Liste*)t)->len > 1))) {
    if ((long)((((Liste*)t)->data[(long)0] == ((long)(0) - (long)(0))))) {
      t = (void*)NULL;
    }
  }
  if ((long)((c == "js"))) {
    return (void*)((long)(t) + (long)("n"));
  }
  if ((long)((c == "c"))) {
    return (void*)((long)(((long)("rvInt(") + (long)(t))) + (long)(")"));
  }
  return (void*)t;
  return NULL;
}

void* tx_chaine(void* tok, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_op_bin(void* op, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_token(void* tk, void* i) {
  return (void*)"";
  return NULL;
}

void* tx_suit(void* tk, void* q) {
  return (void*)0;
  return NULL;
}

void* tx_expr(void* tk, void* p, void* c) {
Liste* tmp309 = liste_new(1);
tmp309->data[0] = (long)"";
  return (void*)tmp309;
  return NULL;
}

void* tx_rend_expr(void* s, void* c) {
  void* r = NULL;
  void* tk = NULL;
  tk = (void*)tx_tokens(s);
  r = (void*)tx_expr(tk, 1, c);
  return (void*)((Liste*)r)->data[(long)1];
  return NULL;
}

void* tx_pre_js(void) {
  return (void*)"// Rose -> JavaScript ES2020 - emetteur Rose pur (emetteur_js.rose).\\n\\\"use strict\\\";\\nfunction rTruth(a) { return !!a; }\\nfunction rNeg(a) { return -BigInt(a); }\\nfunction rNot(a) { return !rTruth(a); }\\nfunction rAdd(a,b) { if (typeof a==='string'&&typeof b==='string') return a+b; return BigInt(a)+BigInt(b); }\\nfunction rSub(a,b) { return BigInt(a)-BigInt(b); }\\nfunction rMul(a,b) { return BigInt(a)*BigInt(b); }\\nfunction rDiv(a,b) { return BigInt(a)/BigInt(b); }\\nfunction rMod(a,b) { return BigInt(a)%BigInt(b); }\\nfunction rPow(a,b) { return BigInt(a)**BigInt(b); }\\nfunction rLt(a,b) { return BigInt(a)<BigInt(b); }\\nfunction rLe(a,b) { return BigInt(a)<=BigInt(b); }\\nfunction rGt(a,b) { return BigInt(a)>BigInt(b); }\\nfunction rGe(a,b) { return BigInt(a)>=BigInt(b); }\\nfunction rAnd(a,b) { return rTruth(a)&&rTruth(b); }\\nfunction rOr(a,b) { return rTruth(a)||rTruth(b); }\\nfunction rEq(a,b) { return BigInt(a)===BigInt(b); }\\nfunction rNe(a,b) { return BigInt(a)!==BigInt(b); }\\nfunction rGet(a,k) { return a.get ? a.get(k) : a[Number(BigInt(k))]; }\\nfunction rSet(a,k,v) { if (a.set) a.set(k,v); else a[Number(BigInt(k))]=v; }\\nfunction rStr(x) { return String(x); }\\nfunction rChaine(x) { return String(x); }\\nfunction rPrint(x) { console.log(String(x)); }\\nfunction vAfficher(x) { rPrint(x); }\\nfunction v_afficher(x) { rPrint(x); }\\nfunction rTable() { return new Map(); }\\nfunction rCleExiste(t,k) { return t.has(k); }\\nfunction v_table() { return rTable(); }\\nfunction v_cle_existe(t,k) { return rCleExiste(t,k); }\\n// Fonctions definies en Rose\\n";
  return NULL;
}

void* tx_pre_py(void) {
  return (void*)"";
  return NULL;
}

void* tx_pre_c(void) {
  return (void*)"/* Rose -> C99 \\u0014 emetteur Rose pur (emetteur_c99.rose). */\\n#include <stdio.h>\\n#include <stdint.h>\\n#include <string.h>\\n\\ntypedef struct { int64_t i; char *s; int t; } RV;\\nstatic RV rvInt(int64_t x) { RV r; r.i=x; r.s=0; r.t=0; return r; }\\nstatic RV rvStr(const char *s) { RV r; r.i=0; r.s=strdup(s); r.t=1; return r; }\\nstatic int rTruth(RV a) { return a.s ? a.s[0]!=0 : a.i!=0; }\\nstatic RV rNeg(RV a) { return rvInt(-a.i); }\\nstatic RV rNot(RV a) { return rvInt(!rTruth(a)); }\\nstatic RV rAdd(RV a,RV b) { if(a.t||b.t){printf(\\\"%s%s\\\\n\\\",a.s?a.s:\\\"\\\",b.s?b.s:\\\"\\\");return rvInt(0);} return rvInt(a.i+b.i); }\\nstatic RV rSub(RV a,RV b) { return rvInt(a.i-b.i); }\\nstatic RV rMul(RV a,RV b) { return rvInt(a.i*b.i); }\\nstatic RV rDiv(RV a,RV b) { return rvInt(b.i?a.i/b.i:0); }\\nstatic RV rMod(RV a,RV b) { return rvInt(b.i?a.i%b.i:0); }\\nstatic RV rPow(RV a,RV b) { RV r=rvInt(1); for(int64_t k=0;k<b.i;k++) r=rvInt(r.i*a.i); return r; }\\nstatic RV rLt(RV a,RV b) { return rvInt( a.i<b.i); }\\nstatic RV rLe(RV a,RV b) { return rvInt( a.i<=b.i); }\\nstatic RV rGt(RV a,RV b) { return rvInt( a.i>b.i); }\\nstatic RV rGe(RV a,RV b) { return rvInt( a.i>=b.i); }\\nstatic RV rEq(RV a,RV b) { return rvInt( a.i==b.i); }\\nstatic RV rNe(RV a,RV b) { return rvInt( a.i!=b.i); }\\nstatic RV rAnd(RV a,RV b) { return rvInt( rTruth(a)&&rTruth(b)); }\\nstatic RV rOr(RV a,RV b) { return rvInt( rTruth(a)||rTruth(b)); }\\nstatic RV rGet(RV a,RV k) { (void)a; (void)k; return rvInt(0); }\\nstatic void rSet(RV a,RV k,RV v) { (void)a; (void)k; (void)v; }\\nstatic char *rStr(RV a) { static char b[64]; if(a.t) return a.s; snprintf(b,sizeof b,\\\"%lld\\\",(long long)a.i); return b; }\\nstatic char *rChaine(RV a) { return rStr(a); }\\nstatic void rPrint(RV a) { puts(rStr(a)); }\\nstatic void vAfficher(RV a) { rPrint(a); }\\nstatic void v_afficher(RV a) { rPrint(a); }\\nstatic RV rTable(void) { return rvInt(0); }\\nstatic RV rCleExiste(RV t,RV k) { (void)t; (void)k; return rvInt(0); }\\nstatic RV v_table(void) { return rTable(); }\\nstatic RV v_cle_existe(RV t,RV k) { return rCleExiste(t,k); }\\n\\n/* Fonctions definies en Rose */\\n";
  return NULL;
}

void* tx_preamble(void* c) {
  if ((long)((c == "py"))) {
    return (void*)tx_pre_py();
  }
  if ((long)((c == "c"))) {
    return (void*)tx_pre_c();
  }
  return (void*)tx_pre_js();
  return NULL;
}

void* tx_indent(void* c, void* n) {
  return (void*)"";
  return NULL;
}

void* tx_instr(void* l, void* c, void* indent, void* noms) {
  return (void*)"";
  return NULL;
}

void* tx_table_noms(void* l) {
  void* r = NULL;
  void* j = NULL;
  void* n = NULL;
  void* ch = NULL;
  void* i = NULL;
  void* nom = NULL;
  void* k = NULL;
Liste* tmp310 = liste_new(1);
tmp310->data[0] = (long)"";
  r = (void*)tmp310;
  i = (void*)0;
  n = (void*)((Liste*)l)->len;
  while ((long)((i < n))) {
    if ((long)((0 == "["))) {
      j = (void*)((long)(i) + (long)(1));
      ch = (void*)"";
      while ((long)(((j < n) && (0 != "]")))) {
        ch = (void*)((long)(ch) + (long)(0));
        j = (void*)((long)(j) + (long)(1));
      }
      k = (void*)((long)(j) + (long)(1));
      nom = (void*)"";
      while ((long)((((k < n) && (0 != "[")) && (0 != " ")))) {
        nom = (void*)((long)(nom) + (long)(0));
        k = (void*)((long)(k) + (long)(1));
      }
      if ((long)((((Liste*)nom)->len > 0))) {
liste_joindre((Liste*)r, (long)((long)(((long)(nom) + (long)("|"))) + (long)(ch)));
        r;
      }
      i = (void*)k;
    } else {
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)r;
  return NULL;
}

void* tx_slot_nom(void* nom, void* tab) {
  void* p = NULL;
  void* i = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)tab)->len))) {
    p = (void*)0;
    while ((long)(((p < ((Liste*)((Liste*)tab)->data[(long)i])->len) && (0 != "|")))) {
      p = (void*)((long)(p) + (long)(1));
    }
    if ((long)((0 == nom))) {
      return (void*)NULL;
    }
    i = (void*)((long)(i) + (long)(1));
  }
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
  void* premier = NULL;
  void* est_num = NULL;
  void* corps = NULL;
  void* args = NULL;
  void* maxlabel = NULL;
  void* argn = NULL;
  void* ins = NULL;
  void* niv = NULL;
  void* out = NULL;
  void* j = NULL;
  void* saut = NULL;
  void* fn = NULL;
  void* l = NULL;
  void* i = NULL;
  void* num = NULL;
  fn = (void*)tx_nom(nom);
  args = (void*)"";
  i = (void*)1;
  premier = (void*)1;
  while ((long)((i < ((Liste*)params)->len))) {
    if ((long)((premier == 0))) {
      args = (void*)((long)(args) + (long)(", "));
    }
    premier = (void*)0;
    argn = (void*)tx_nom(((Liste*)params)->data[(long)i]);
    if ((long)((c == "c"))) {
      argn = (void*)((long)("RV ") + (long)(argn));
    }
    args = (void*)((long)(args) + (long)(argn));
    i = (void*)((long)(i) + (long)(1));
  }
  out = (void*)"";
  if ((long)((c == "py"))) {
    out = (void*)((long)(((long)(((long)(((long)("def ") + (long)(fn))) + (long)("("))) + (long)(args))) + (long)("):\\n"));
    out = (void*)((long)(out) + (long)("  pc = 0\\n"));
    i = (void*)1;
    while ((long)((i <= slots))) {
      out = (void*)((long)(((long)(((long)(out) + (long)("  s"))) + (long)(0))) + (long)(" = 0\\n"));
      i = (void*)((long)(i) + (long)(1));
    }
    out = (void*)((long)(out) + (long)(tx_init_params(params, noms, c)));
    out = (void*)((long)(out) + (long)("  while True:\\n"));
  } else {
    if ((long)((c == "c"))) {
      out = (void*)((long)(((long)(((long)(((long)("RV ") + (long)(fn))) + (long)("("))) + (long)(args))) + (long)(") {\\n"));
      out = (void*)((long)(out) + (long)("  int pc = 0;\\n"));
      i = (void*)1;
      while ((long)((i <= slots))) {
        out = (void*)((long)(((long)(((long)(out) + (long)("  RV s"))) + (long)(0))) + (long)(" = rvInt(0);\\n"));
        i = (void*)((long)(i) + (long)(1));
      }
      out = (void*)((long)(out) + (long)(tx_init_params(params, noms, c)));
      out = (void*)((long)(out) + (long)("  while (1) { switch (pc) {\\n"));
    } else {
      out = (void*)((long)(((long)(((long)(((long)("function ") + (long)(fn))) + (long)("("))) + (long)(args))) + (long)(") {\\n"));
      out = (void*)((long)(out) + (long)("  let pc = 0;\\n"));
      i = (void*)1;
      while ((long)((i <= slots))) {
        out = (void*)((long)(((long)(((long)(out) + (long)("  let s"))) + (long)(0))) + (long)(" = 0n;\\n"));
        i = (void*)((long)(i) + (long)(1));
      }
      out = (void*)((long)(out) + (long)(tx_init_params(params, noms, c)));
      out = (void*)((long)(out) + (long)("  while (true) { switch (pc) {\\n"));
    }
  }
  maxlabel = (void*)0;
  i = (void*)1;
  while ((long)((i < ((Liste*)ops)->len))) {
    l = (void*)tx_trim(((Liste*)ops)->data[(long)i]);
    num = (void*)tx_mot(l, 0);
    est_num = (void*)1;
    if ((long)((((Liste*)num)->len == 0))) {
      est_num = (void*)0;
    }
    j = (void*)0;
    while ((long)((j < ((Liste*)num)->len))) {
      if ((long)(((((Liste*)num)->data[(long)j] < 0) || (((Liste*)num)->data[(long)j] > 9)))) {
        est_num = (void*)0;
      }
      j = (void*)((long)(j) + (long)(1));
    }
    if ((long)((est_num == 1))) {
      if ((long)((0 > maxlabel))) {
        maxlabel = (void*)NULL;
      }
      niv = (void*)0;
      if ((long)((c == "py"))) {
        niv = (void*)3;
      }
      corps = (void*)tx_remplace_noms(NULL, noms);
      ins = (void*)tx_instr(corps, c, niv, noms);
      saut = (void*)0;
      if ((long)(tx_commence(ins, "pc = "))) {
        saut = (void*)1;
      }
      if ((long)(tx_commence(ins, "return "))) {
        saut = (void*)1;
      }
      if ((long)(((c == "py") && tx_commence(ins, "      pc = ")))) {
        saut = (void*)1;
      }
      if ((long)(((c == "py") && tx_commence(ins, "      return ")))) {
        saut = (void*)1;
      }
      if ((long)((saut == 0))) {
        if ((long)((c == "py"))) {
          ins = (void*)((long)(((long)(((long)(ins) + (long)("      pc = "))) + (long)(0))) + (long)("\\n"));
        } else {
          ins = (void*)((long)(((long)(((long)(((long)(ins) + (long)(tx_indent(c, 1)))) + (long)("pc = "))) + (long)(0))) + (long)("; continue;\\n"));
        }
      }
      if ((long)((c == "py"))) {
        out = (void*)((long)(((long)(((long)(out) + (long)("    if pc == "))) + (long)(0))) + (long)(":\\n"));
        out = (void*)((long)(out) + (long)(ins));
      } else {
        out = (void*)((long)(((long)(((long)(((long)(out) + (long)("  case "))) + (long)(0))) + (long)(": "))) + (long)(ins));
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((c == "py"))) {
    out = (void*)((long)(((long)(((long)(out) + (long)("    if pc > "))) + (long)(0))) + (long)(": break\\n"));
    out = (void*)((long)(out) + (long)("  # fin\\n"));
  } else {
    out = (void*)((long)(out) + (long)("  default: break;\\n  }\\n  break;\\n }\\n}\\n"));
  }
  return (void*)((long)(out) + (long)("\\n"));
  return NULL;
}

void* tx_emettre(void* rir, void* c) {
  return (void*)"";
  return NULL;
}

void* c0_present(void* n, void* nom) {
  void* i = NULL;
  i = (void*)0;
  while ((long)((i < n))) {
    if ((long)((0 == nom))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* c0_valeur(void* n, void* nom) {
  return (void*)"";
  return NULL;
}

void* c0_jeton(void* s) {
  void* r = NULL;
  void* n = NULL;
  void* q = NULL;
  void* i = NULL;
  void* c = NULL;
  void* besoin = NULL;
  q = (void*)NULL;
  besoin = (void*)0;
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((((c == 32) || (c == 9)) || (c == 34)))) {
      besoin = (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((besoin == 0))) {
    return (void*)s;
  }
  r = (void*)q;
  i = (void*)0;
  while ((long)((i < n))) {
    if ((long)((0 == 34))) {
      r = (void*)((long)(((long)(r) + (long)(q))) + (long)(q));
    } else {
      r = (void*)((long)(r) + (long)(((Liste*)s)->data[(long)i]));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(r) + (long)(q));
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
  return (void*)"";
  return NULL;
}

void* c0_assoc_aide(void) {
  return (void*)((long)(((long)(((long)("  rose assoc [--user|--system] [--lang fr|en] [--exe chemin] [--dry-run]     associer .rose à rose.exe (Windows)\\n") + (long)("  rose assoc --remove [--user|--system] [--dry-run]                       retirer l'association .rose\\n"))) + (long)("  rose assoc --dry-run : afficher les commandes reg add, sans écrire.\\n"))) + (long)("  C0 : --dry-run affiche les lignes reg ; sans --dry-run, ecrit un fichier .reg complet.\\n"));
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
  return (void*)"";
  return NULL;
}

void* c0_reg_file(void* hklm, void* exe, void* en, void* remove) {
  return (void*)"";
  return NULL;
}

void* c0_refus(void* cmd) {
  return (void*)"";
  return NULL;
}

void* rvm_parts(void* s) {
Liste* tmp311 = liste_new(1);
tmp311->data[0] = (long)"";
  return (void*)tmp311;
  return NULL;
}

void* rvm_vstr_i(void* v) {
  return (void*)0;
  return NULL;
}

void* rvm_octet_c(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_p10(void* n) {
  void* s = NULL;
  void* m = NULL;
  s = (void*)NULL;
  m = (void*)((Liste*)s)->len;
  if ((long)((m >= 10))) {
    return (void*)s;
  }
  return (void*)((long)(0) + (long)(s));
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
  return (void*)0;
  return NULL;
}

void* rvm_i2(void* s) {
  return (void*)0;
  return NULL;
}

void* rvm_v2(void* s) {
  return (void*)NULL;
  return NULL;
}

void* rvm_pack(void* s) {
  return (void*)((long)(((long)(0) + (long)(":"))) + (long)(s));
  return NULL;
}

void* rvm_take(void* s, void* p) {
  void* j = NULL;
  void* n = NULL;
  void* d = NULL;
  void* len = NULL;
  n = (void*)((Liste*)s)->len;
  j = (void*)p;
  while ((long)(((j < n) && (0 != ":")))) {
    j = (void*)((long)(j) + (long)(1));
  }
  len = (void*)NULL;
  d = (void*)((long)(j) + (long)(1));
  return (void*)((long)(rvm_p10(((long)(d) + (long)(len)))) + (long)(0));
  return NULL;
}

void* rvm_octet(void* p) {
  return (void*)0;
  return NULL;
}

void* rvm_u8(void* p) {
  return (void*)((long)(rvm_p10(((long)(p) + (long)(1)))) + (long)(rvm_octet_c(p)));
  return NULL;
}

void* rvm_u32(void* p) {
  void* v = NULL;
  v = (void*)((long)(((long)(((long)(((long)(((long)(((long)(rvm_octet(p)) + (long)(256))) * (long)(rvm_octet(((long)(p) + (long)(1)))))) + (long)(65536))) * (long)(rvm_octet(((long)(p) + (long)(2)))))) + (long)(16777216))) * (long)(rvm_octet(((long)(p) + (long)(3)))));
  return (void*)((long)(rvm_p10(((long)(p) + (long)(4)))) + (long)(0));
  return NULL;
}

void* rvm_str(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_bool(void* p) {
  return (void*)"";
  return NULL;
}

void* rvm_skip_expr(void* p) {
  return (void*)0;
  return NULL;
}

void* rvm_skip_instrs(void* p, void* n) {
  void* q = NULL;
  void* i = NULL;
  q = (void*)p;
  i = (void*)0;
  while ((long)((i < n))) {
    q = (void*)rvm_skip_instr(q);
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)q;
  return NULL;
}

void* rvm_skip_instr(void* p) {
  return (void*)0;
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
  return (void*)"";
  return NULL;
}

void* rvm_sousfact(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_est_premier_str(void* n) {
  void* d = NULL;
  if ((long)((0 < 0))) {
    return (void*)0;
  }
  d = (void*)"2";
  while ((long)((0 <= 0))) {
    if ((long)((bmod(n, d) == "0"))) {
      return (void*)0;
    }
    d = (void*)badd(d, "1");
  }
  return (void*)1;
  return NULL;
}

void* rvm_primorielle(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_terminal(void* n) {
  void* r = NULL;
  r = (void*)bdiv(bmul(NULL, NULL), "2");
  return (void*)r;
  return NULL;
}

void* rvm_superfact(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_exec(void* p, void* fin, void* base, void* prof) {
  return (void*)"";
  return NULL;
}

void* rvm_call_fn(void* fi, void* args, void* prof) {
  void* pval = NULL;
  void* r = NULL;
  void* ancien = NULL;
  void* rvm_fn_fin = NULL;
  void* st = NULL;
  void* pnam = NULL;
  void* q = NULL;
  void* rvm_env = NULL;
  void* t = NULL;
  void* base = NULL;
  void* params = NULL;
  void* rvm_fn_deb = NULL;
  void* rvm_fn_par = NULL;
  void* np = NULL;
  ancien = (void*)((long)(((Liste*)rvm_env)->len) - (long)(1));
  params = (void*)((Liste*)rvm_fn_par)->data[(long)fi];
  q = (void*)0;
  np = (void*)0;
  while ((long)((q < ((Liste*)params)->len))) {
    t = (void*)rvm_take(params, q);
    np = (void*)((long)(np) + (long)(1));
    pnam = (void*)rvm_iv(t);
    pval = (void*)((Liste*)args)->data[(long)np];
    rvm_lier(pnam, pval);
    q = (void*)rvm_ip(t);
  }
  base = (void*)((long)(((Liste*)rvm_env)->len) - (long)(1));
  r = (void*)rvm_exec(((Liste*)rvm_fn_deb)->data[(long)fi], ((Liste*)rvm_fn_fin)->data[(long)fi], base, prof);
  st = (void*)rvm_i2(r);
liste_joindre((Liste*)rvm_env, (long)((long)("@") + (long)(0)));
  rvm_env;
  if ((long)((st == 1))) {
    return (void*)rvm_v2(r);
  }
  return (void*)"v:";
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
Liste* tmp312 = liste_new(1);
tmp312->data[0] = (long)"";
  return (void*)tmp312;
  return NULL;
}

void* bu_nom_op(void* code) {
  return (void*)"";
  return NULL;
}

void* bu_ajouter(void* seq, void* op) {
  return (void*)0;
  return NULL;
}

void* bu_cible(void* nom) {
Liste* tmp313 = liste_new(1);
tmp313->data[0] = (long)"";
  return (void*)tmp313;
  return NULL;
}

void* bu_sequence(void) {
  void* s = NULL;
Liste* tmp314 = liste_new(1);
tmp314->data[0] = (long)0;
  s = (void*)tmp314;
  return (void*)s;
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
  void* r = NULL;
  void* id = NULL;
  void* cn_ops_flat = NULL;
  void* cn_ops_idx = NULL;
  void* b = NULL;
  void* a = NULL;
  void* base = NULL;
  void* k = NULL;
  void* c = NULL;
  void* code = NULL;
Liste* tmp315 = liste_new(1);
tmp315->data[0] = (long)0;
  r = (void*)tmp315;
  k = (void*)1;
  while ((long)((k < ((Liste*)seq)->len))) {
    id = (void*)((Liste*)seq)->data[(long)k];
    if ((long)(((id >= 1) && (id < ((Liste*)cn_ops_idx)->len)))) {
      base = (void*)((Liste*)cn_ops_idx)->data[(long)id];
      code = (void*)((Liste*)cn_ops_flat)->data[(long)base];
      a = (void*)((Liste*)cn_ops_flat)->data[(long)((long)(base) + (long)(1))];
      b = (void*)((Liste*)cn_ops_flat)->data[(long)((long)(base) + (long)(2))];
      c = (void*)((Liste*)cn_ops_flat)->data[(long)((long)(base) + (long)(3))];
      if ((long)((code == 1))) {
liste_joindre((Liste*)r, (long)72);
        r;
liste_joindre((Liste*)r, (long)((long)(184) + (long)(((long)(a) % (long)(8)))));
        r;
        cn_le(b, 8, r);
      }
      if ((long)((code == 2))) {
liste_joindre((Liste*)r, (long)72);
        r;
liste_joindre((Liste*)r, (long)139);
        r;
liste_joindre((Liste*)r, (long)((long)(((long)(192) + (long)(((long)(((long)(a) % (long)(8))) * (long)(8))))) + (long)(((long)(b) % (long)(8)))));
        r;
      }
      if ((long)((code == 14))) {
liste_joindre((Liste*)r, (long)72);
        r;
liste_joindre((Liste*)r, (long)184);
        r;
        cn_le(a, 8, r);
liste_joindre((Liste*)r, (long)15);
        r;
liste_joindre((Liste*)r, (long)5);
        r;
      }
      if ((long)((code == 13))) {
liste_joindre((Liste*)r, (long)195);
        r;
      }
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bu_octets(void* octets) {
  return (void*)"";
  return NULL;
}

void* bu_emettre(void* seq, void* cible, void* chemin) {
  return (void*)0;
  return NULL;
}

void* ln_config(void* adresse_charge, void* alignement, void* entre) {
Liste* tmp316 = liste_new(1);
tmp316->data[0] = (long)0;
  return (void*)tmp316;
  return NULL;
}

void* ln_ajouter_section(void* nom, void* octets) {
  void* cn_sec_idx = NULL;
  void* cn_sec_oct = NULL;
  void* k = NULL;
liste_joindre((Liste*)cn_sec_idx, (long)((long)(((Liste*)cn_sec_oct)->len) - (long)(1)));
  cn_sec_idx;
  k = (void*)1;
  while ((long)((k < ((Liste*)octets)->len))) {
liste_joindre((Liste*)cn_sec_oct, (long)((long)(((Liste*)octets)->data[(long)k]) % (long)(256)));
    cn_sec_oct;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(((Liste*)cn_sec_idx)->len) - (long)(1));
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
  return (void*)0;
  return NULL;
}

void* an_gi(void* l, void* k) {
  return (void*)((Liste*)l)->data[(long)((long)(an_si(NULL)) + (long)(0))];
  return NULL;
}

void* an_ni(void* l) {
  return (void*)0;
  return NULL;
}

void* an_ai(void* l, void* v) {
  return (void*)0;
  return NULL;
}

void* an_dernier(void* l) {
  return (void*)((Liste*)l)->data[(long)((long)(((Liste*)NULL)->len) - (long)(1))];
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
  void* an_diag = NULL;
liste_joindre((Liste*)an_diag, (long)msg);
  an_diag;
  return (void*)0;
  return NULL;
}

void* an_diagnostics(void) {
  return (void*)"";
  return NULL;
}

void* an_base(void) {
  return (void*)0;
  return NULL;
}

void* an_fixe_base(void* adresse) {
  return (void*)0;
  return NULL;
}

void* an_init(void) {
  return (void*)0;
  return NULL;
}

void* an_trim(void* s) {
  return (void*)"";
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
  return (void*)"";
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
  return (void*)0;
  return NULL;
}

void* an_fin_fn(void* fi, void* nops_avant, void* nsl, void* pn, void* soff) {
  return (void*)0;
  return NULL;
}

void* an_parse(void* rir) {
  return (void*)0;
  return NULL;
}

void* an_nfn(void) {
  return (void*)0;
  return NULL;
}

void* an_find_fn(void* nom) {
  return (void*)0;
  return NULL;
}

void* an_find_slot(void* fi, void* nom) {
  return (void*)0;
  return NULL;
}

void* an_nslots(void* fi) {
  return (void*)0;
  return NULL;
}

void* an_scratch(void* fi) {
  return (void*)0;
  return NULL;
}

void* an_emit(void* code, void* a, void* b, void* c) {
  return (void*)0;
  return NULL;
}

void* an_dget(void* d, void* k) {
  void* an_desc = NULL;
  return (void*)an_gi(an_desc, ((long)(((long)(4) * (long)(((long)(d) - (long)(1))))) + (long)(k)));
  return NULL;
}

void* an_label_new(void) {
  void* v = NULL;
  void* an_labcount = NULL;
  v = (void*)((long)(an_dernier(an_labcount)) + (long)(1));
liste_joindre((Liste*)an_labcount, (long)v);
  an_labcount;
  return (void*)v;
  return NULL;
}

void* an_label_set(void* id) {
  return (void*)0;
  return NULL;
}

void* an_label_find(void* id) {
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
  void* taille = NULL;
  void* uop = NULL;
  void* an_tok = NULL;
  void* lf = NULL;
  void* h = NULL;
  void* nom = NULL;
  void* op = NULL;
  void* scr = NULL;
  void* q = NULL;
  void* ix = NULL;
  void* pp = NULL;
  void* est_cmp = NULL;
  void* v = NULL;
  void* q2 = NULL;
  void* f2 = NULL;
  void* iarg = NULL;
  void* t = NULL;
  void* le = NULL;
  void* na = NULL;
  t = (void*)an_tk(p);
  scr = (void*)an_scratch(NULL);
  if ((long)((t == "slot"))) {
    an_load_slot(NULL, NULL);
    return (void*)((long)(p) + (long)(3));
  }
  if ((long)((t == "entier"))) {
    an_emit(1, 0, an_int(an_tk(((long)(p) + (long)(1)))), 0);
    return (void*)((long)(p) + (long)(3));
  }
  if ((long)((t != "("))) {
    an_emit(1, 0, an_int(t), 0);
    return (void*)((long)(p) + (long)(1));
  }
  h = (void*)an_tk(((long)(p) + (long)(1)));
  if ((long)((h == "n"))) {
    an_emit(1, 0, an_int(an_tk(((long)(p) + (long)(2)))), 0);
    return (void*)((long)(p) + (long)(4));
  }
  if ((long)(((h == "f") || (h == "s")))) {
    an_dit("type_non_entier->0");
    an_emit(1, 0, 0, 0);
    return (void*)((long)(p) + (long)(4));
  }
  if ((long)((h == "b"))) {
    v = (void*)0;
    if ((long)((an_tk(((long)(p) + (long)(2))) == "vraie"))) {
      v = (void*)1;
    }
    an_emit(1, 0, v, 0);
    return (void*)((long)(p) + (long)(4));
  }
  if ((long)((h == "v"))) {
    ix = (void*)an_find_slot(NULL, an_tk(((long)(p) + (long)(2))));
    if ((long)((ix >= 0))) {
      an_load_slot(NULL, ix);
    } else {
      an_dit("globale_non_entiere->0");
      an_emit(1, 0, 0, 0);
    }
    return (void*)((long)(p) + (long)(4));
  }
  if ((long)((((h == "app") || (h == "surcharge")) || (h == "appel_surcharge")))) {
    nom = (void*)an_tk(((long)(p) + (long)(2)));
    f2 = (void*)an_find_fn(nom);
    if ((long)((f2 == 0))) {
      an_dit(((long)("appel_non_resolu:") + (long)(nom)));
      q = (void*)((long)(p) + (long)(3));
      while ((long)(((q <= an_nc(an_tok)) && (an_tk(q) != ")")))) {
        q = (void*)an_skip(q);
      }
      an_emit(1, 0, 0, 0);
      return (void*)((long)(q) + (long)(1));
    }
    na = (void*)0;
    q = (void*)((long)(p) + (long)(3));
    while ((long)(((q <= an_nc(an_tok)) && (an_tk(q) != ")")))) {
      na = (void*)((long)(na) + (long)(1));
      q = (void*)an_skip(q);
    }
    taille = (void*)((long)(4) * (long)(na));
    an_emit(1, 2, taille, 0);
    an_emit(4, 1, 2, 4);
    q = (void*)((long)(p) + (long)(3));
    iarg = (void*)0;
    while ((long)(((q <= an_nc(an_tok)) && (an_tk(q) != ")")))) {
      q = (void*)an_expr(q, NULL);
      an_emit(10, 0, 4, ((long)(4) * (long)(iarg)));
      iarg = (void*)((long)(iarg) + (long)(1));
    }
    an_emit(12, f2, 0, 0);
    an_emit(1, 2, taille, 0);
    an_emit(3, 1, 2, 4);
    return (void*)((long)(q) + (long)(1));
  }
  if ((long)((((h == "neg") || (h == "non")) || (h == "uni")))) {
    pp = (void*)((long)(p) + (long)(2));
    uop = (void*)"";
    if ((long)((h == "uni"))) {
      uop = (void*)an_tk(((long)(p) + (long)(2)));
      pp = (void*)((long)(p) + (long)(3));
    }
    q = (void*)an_expr(pp, NULL);
    if ((long)((((h == "neg") || (uop == "-")) || (uop == "neg")))) {
      an_emit(1, 1, 0, 0);
      an_emit(4, 3, 0, 1);
      an_emit(2, 0, 1, 0);
    }
    if ((long)(((h == "non") || (uop == "non")))) {
      an_emit(1, 1, 1, 0);
      an_emit(8, 3, 1, 0);
    }
    return (void*)((long)(q) + (long)(1));
  }
  if ((long)(((h == "bin") || (h == "binaire")))) {
    op = (void*)an_tk(((long)(p) + (long)(2)));
    est_cmp = (void*)0;
    if ((long)(((((((op == "<") || (op == "<=")) || (op == ">")) || (op == ">=")) || (op == "==")) || (op == "!=")))) {
      est_cmp = (void*)1;
    }
    if ((long)((est_cmp == 1))) {
      lf = (void*)an_label_new();
      le = (void*)an_label_new();
      an_jmp_faux_bin(op, p, NULL, 1, lf);
      an_emit(1, 0, 1, 0);
      an_emit(16, le, 1, 0);
      an_label_set(lf);
      an_emit(1, 0, 0, 0);
      an_label_set(le);
      return (void*)an_skip(p);
    }
    q = (void*)an_expr(((long)(p) + (long)(3)), NULL);
    an_emit(10, 0, 5, ((long)(scr) + (long)(8)));
    q2 = (void*)an_expr(q, NULL);
    an_emit(2, 1, 0, 0);
    an_emit(9, 0, 5, ((long)(scr) + (long)(8)));
    if ((long)((op == "+"))) {
      an_emit(3, 3, 1, 0);
    }
    if ((long)((op == "-"))) {
      an_emit(4, 3, 1, 0);
    }
    if ((long)((op == "*"))) {
      an_emit(5, 0, 0, 1);
    }
    if ((long)(((op == "and") || (op == "et")))) {
      an_emit(6, 3, 1, 0);
    }
    if ((long)(((op == "or") || (op == "ou")))) {
      an_emit(7, 3, 1, 0);
    }
    if ((long)((op == "xor"))) {
      an_emit(8, 3, 1, 0);
    }
    if ((long)(((((((((op != "+") && (op != "-")) && (op != "*")) && (op != "and")) && (op != "et")) && (op != "or")) && (op != "ou")) && (op != "xor")))) {
      an_dit(((long)(((long)("bin_non_couvert:") + (long)(op))) + (long)("->0")));
      an_emit(1, 0, 0, 0);
    }
    return (void*)an_skip(p);
  }
  an_dit("expr_non_couverte->0");
  an_emit(1, 0, 0, 0);
  return (void*)an_skip(p);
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
  return (void*)0;
  return NULL;
}

void* an_jmp_faux_bin(void* op, void* p, void* fi, void* kind, void* target) {
  return (void*)0;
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
  void* n = NULL;
  void* an_long = NULL;
  void* i = NULL;
  n = (void*)an_ni(an_long);
  i = (void*)1;
  while ((long)((i <= n))) {
    if ((long)((an_gi(an_long, i) == m))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* an_raz_calc(void) {
  return (void*)0;
  return NULL;
}

void* an_taille(void* m, void* cible) {
  void* id = NULL;
  void* id0 = NULL;
  void* id1 = NULL;
  void* seq = NULL;
  void* args = NULL;
  void* code = NULL;
  void* id2 = NULL;
  code = (void*)an_mget(m, 1);
  if ((long)(((an_est_long(m) == 1) && (an_mget(m, 5) == 2)))) {
    seq = (void*)bu_sequence();
Liste* tmp317 = liste_new(3);
tmp317->data[0] = (long)2;
tmp317->data[1] = (long)0;
tmp317->data[2] = (long)0;
    id1 = (void*)bu_operation("imm", tmp317);
Liste* tmp318 = liste_new(3);
tmp318->data[0] = (long)2;
tmp318->data[1] = (long)0;
tmp318->data[2] = (long)0;
    id2 = (void*)bu_operation("jmp", tmp318);
    bu_ajouter(seq, id1);
    bu_ajouter(seq, id2);
    if ((long)((code == 19))) {
Liste* tmp319 = liste_new(3);
tmp319->data[0] = (long)7;
tmp319->data[1] = (long)0;
tmp319->data[2] = (long)0;
      id0 = (void*)bu_operation("jz_rel8", tmp319);
      bu_ajouter(seq, id0);
    }
    return (void*)((long)(((Liste*)bu_traduire(seq, cible))->len) - (long)(1));
  }
  seq = (void*)bu_sequence();
Liste* tmp320 = liste_new(3);
tmp320->data[0] = (long)an_mget(m, 2);
tmp320->data[1] = (long)an_mget(m, 3);
tmp320->data[2] = (long)an_mget(m, 4);
  args = (void*)tmp320;
  id = (void*)bu_operation(bu_nom_op(code), args);
  bu_ajouter(seq, id);
  return (void*)((long)(((Liste*)bu_traduire(seq, cible))->len) - (long)(1));
  return NULL;
}

void* an_calcul_offsets(void* cible) {
  return (void*)0;
  return NULL;
}

void* an_marque_longs(void) {
  return (void*)0;
  return NULL;
}

void* an_resous_target(void* m) {
  void* an_fnopbase = NULL;
  void* base = NULL;
  void* kind = NULL;
  void* an_opmap = NULL;
  void* target = NULL;
  void* fi = NULL;
  target = (void*)an_mget(m, 2);
  kind = (void*)an_mget(m, 3);
  fi = (void*)an_mget(m, 4);
  if ((long)((kind == 1))) {
    return (void*)an_label_find(target);
  }
  base = (void*)an_gi(an_fnopbase, fi);
  return (void*)an_gi(an_opmap, ((long)(((long)(base) + (long)(target))) + (long)(1)));
  return NULL;
}

void* an_octet_cible(void* m) {
  return (void*)0;
  return NULL;
}

void* an_emit_final(void* cible) {
Liste* tmp321 = liste_new(1);
tmp321->data[0] = (long)0;
  return (void*)tmp321;
  return NULL;
}

void* an_abaisse_rir(void* rir, void* cible) {
Liste* tmp322 = liste_new(1);
tmp322->data[0] = (long)0;
  return (void*)tmp322;
  return NULL;
}

void* cn_entier_rir(void* rir) {
  void* x = NULL;
  void* n = NULL;
  void* q = NULL;
  void* p = NULL;
  void* trouve = NULL;
  void* neg = NULL;
  void* fin = NULL;
  void* v = NULL;
  n = (void*)((Liste*)rir)->len;
  p = (void*)0;
  v = (void*)0;
  trouve = (void*)0;
  while ((long)((((long)(p) + (long)(3)) <= n))) {
    if ((long)((0 == "(n "))) {
      q = (void*)((long)(p) + (long)(3));
      neg = (void*)0;
      if ((long)(((q < n) && (0 == "-")))) {
        neg = (void*)1;
        q = (void*)((long)(q) + (long)(1));
      }
      fin = (void*)q;
      while ((long)((((fin < n) && (0 >= 48)) && (0 <= 57)))) {
        fin = (void*)((long)(fin) + (long)(1));
      }
      if ((long)((fin > q))) {
        x = (void*)NULL;
        if ((long)((neg == 1))) {
          x = (void*)((long)(0) - (long)(x));
        }
        v = (void*)x;
        trouve = (void*)1;
      }
    }
    p = (void*)((long)(p) + (long)(1));
  }
  if ((long)((trouve == 0))) {
    return (void*)0;
  }
  return (void*)v;
  return NULL;
}

void* cn_soutenable(void* rir) {
  return (void*)0;
  return NULL;
}

void* cn_abaisser(void* rir) {
  void* v = NULL;
  void* ops = NULL;
  ops = (void*)bu_sequence();
  v = (void*)cn_entier_rir(rir);
Liste* tmp323 = liste_new(2);
tmp323->data[0] = (long)0;
tmp323->data[1] = (long)v;
liste_joindre((Liste*)ops, (long)bu_operation("imm", tmp323));
  ops;
Liste* tmp324 = liste_new(2);
tmp324->data[0] = (long)7;
tmp324->data[1] = (long)0;
liste_joindre((Liste*)ops, (long)bu_operation("mov", tmp324));
  ops;
Liste* tmp325 = liste_new(1);
tmp325->data[0] = (long)60;
liste_joindre((Liste*)ops, (long)bu_operation("syscall", tmp325));
  ops;
Liste* tmp326 = liste_new(1);
tmp326->data[0] = (long)0;
liste_joindre((Liste*)ops, (long)bu_operation("ret", tmp326));
  ops;
  return (void*)ops;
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