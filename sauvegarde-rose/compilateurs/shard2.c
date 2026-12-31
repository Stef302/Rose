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
long r;
long q;
long guard;
const char* name;
long cv;
void* args;
const char* an;
const char* SC;
const char* LN2;
const char* LN10;
const char* LN2PI;
long lxnum;
long lxden;
long k2;
long tn;
long td;
long tfp;
long tcarre;
long term;
long sum;
long kk;
long lnn;
long lnf;
long demi;
long l10;
long expo;
long fr;
long x;
long kexp;
long eterm;
long esum;
long tmp;
long m6;
long lm;
long approx_txt;
long ff;
long pr;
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
  if ((long)(lsrc_ls_est_absolu(r))) {
    return (void*)r;
  }
  if ((long)((d == ""))) {
    return (void*)r;
  }
  if ((long)((d == "/"))) {
    return (void*)((long)("/") + (long)(r));
  }
  return (void*)((long)(((long)(d) + (long)("/"))) + (long)(r));
  return NULL;
}

void* lsrc_ls_norm(void* p) {
  void* k = NULL;
  void* cur = NULL;
  void* n = NULL;
  void* i = NULL;
  void* abs = NULL;
  void* r = NULL;
  void* c = NULL;
  n = (void*)((Liste*)p)->len;
  abs = (void*)0;
  if ((long)((n > 0))) {
    if ((long)((0 == 47))) {
      abs = (void*)1;
    }
  }
  r = (void*)"";
  if ((long)((abs == 1))) {
    r = (void*)"/";
  }
  cur = (void*)"";
  i = (void*)0;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((c == 47))) {
      if ((long)((cur == "."))) {
        cur = (void*)"";
      } else {
        if ((long)((cur == ".."))) {
          cur = (void*)"";
          k = (void*)((long)(((Liste*)r)->len) - (long)(1));
          while ((long)(((k > 0) && (0 != 47)))) {
            k = (void*)((long)(k) - (long)(1));
          }
          r = (void*)"";
          if ((long)((abs == 1))) {
            r = (void*)"/";
          }
          if ((long)((k > 0))) {
            r = (void*)NULL;
            if ((long)((abs == 1))) {
              r = (void*)((long)("/") + (long)(0));
            }
          }
        } else {
          if ((long)((cur != ""))) {
            if ((long)((r == ""))) {
              r = (void*)cur;
            } else {
              if ((long)((r == "/"))) {
                r = (void*)((long)("/") + (long)(cur));
              } else {
                r = (void*)((long)(((long)(r) + (long)("/"))) + (long)(cur));
              }
            }
          }
          cur = (void*)"";
        }
      }
    } else {
      cur = (void*)((long)(cur) + (long)(((Liste*)p)->data[(long)i]));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((cur == ".."))) {
    k = (void*)((long)(((Liste*)r)->len) - (long)(1));
    while ((long)(((k > 0) && (0 != 47)))) {
      k = (void*)((long)(k) - (long)(1));
    }
    r = (void*)"";
    if ((long)((abs == 1))) {
      r = (void*)"/";
    }
    if ((long)((k > 0))) {
      r = (void*)NULL;
      if ((long)((abs == 1))) {
        r = (void*)((long)("/") + (long)(0));
      }
    }
  } else {
    if ((long)(((cur != "") && (cur != ".")))) {
      if ((long)((r == ""))) {
        r = (void*)cur;
      } else {
        if ((long)((r == "/"))) {
          r = (void*)((long)("/") + (long)(cur));
        } else {
          r = (void*)((long)(((long)(r) + (long)("/"))) + (long)(cur));
        }
      }
    }
  }
  if ((long)((r == ""))) {
    r = (void*)".";
  }
  return (void*)r;
  return NULL;
}

void* lsrc_ls_cherche(void* p, void* noms) {
  return (void*)0;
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
  return (void*)"";
  return NULL;
}

void* lsrc_ls_charger(void* chemin, void* inclu, void* noms, void* srcs, void* visites, void* prof, void* err) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_flat(void* s) {
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_join(void* p, void* d, void* f) {
  void* m = NULL;
  if ((long)((((long)(f) - (long)(d)) <= 1))) {
    if ((long)((((long)(f) - (long)(d)) == 1))) {
      return (void*)((Liste*)p)->data[(long)d];
    }
    return (void*)"";
  }
  m = (void*)((long)(((long)(d) + (long)(((long)(((long)(f) - (long)(d))) - (long)(((long)(((long)(f) - (long)(d))) % (long)(2))))))) / (long)(2));
  return (void*)((long)(lsrc_rnat_join(p, d, m)) + (long)(lsrc_rnat_join(p, m, f)));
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
  if ((long)((0 < 128))) {
    return (void*)(lsrc_est_lettre(NULL) || lsrc_est_chiffre(NULL));
  }
  return (void*)lsrc_est_lettre(NULL);
  return NULL;
}

void* lsrc_paire(void* a, void* b) {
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
  return (void*)"";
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
  return (void*)0;
  return NULL;
}

void* lsrc_EMOT(void* g, void* x, void* p, void* m) {
  void* t = NULL;
  t = (void*)lsrc_T0(g, p);
  return (void*)(((t == "ident") || (t == "mot")) && (lsrc_VX0(x, p) == m));
  return NULL;
}

void* lsrc_SEPR(void* r) {
  void* ok = NULL;
  void* q = NULL;
  void* n = NULL;
  n = (void*)((Liste*)r)->len;
  q = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((q >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 124))) {
        ok = (void*)0;
      } else {
        q = (void*)((long)(q) + (long)(1));
      }
    }
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_NOD(void* r) {
  void* ok = NULL;
  void* q = NULL;
  void* n = NULL;
  n = (void*)((Liste*)r)->len;
  q = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((q >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 124))) {
        ok = (void*)0;
      } else {
        q = (void*)((long)(q) + (long)(1));
      }
    }
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_nomty(void* v) {
  void* k = NULL;
  void* ok = NULL;
  void* base = NULL;
  void* n = NULL;
  void* elt = NULL;
  n = (void*)((Liste*)v)->len;
  k = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((k >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 124))) {
        ok = (void*)0;
      } else {
        k = (void*)((long)(k) + (long)(1));
      }
    }
  }
  base = (void*)NULL;
  elt = (void*)NULL;
  if ((long)((base == "pointeur"))) {
    if ((long)(((elt == "") || (elt == "vide")))) {
      return (void*)"pointeur";
    }
    return (void*)((long)(((long)("pointeur<") + (long)(elt))) + (long)(">"));
  }
  if ((long)((base != "liste"))) {
    return (void*)base;
  }
  if ((long)((elt == "liste"))) {
    return (void*)"liste<liste<vide>>";
  }
  return (void*)((long)(((long)("liste<") + (long)(elt))) + (long)(">"));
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
  return (void*)0;
  return NULL;
}

void* lsrc_contient_barre(void* v) {
  return (void*)0;
  return NULL;
}

void* lsrc_rangd(void* b) {
  return (void*)0;
  return NULL;
}

void* lsrc_promote(void* u1, void* u2) {
  void* r1 = NULL;
  void* r2 = NULL;
  void* r = NULL;
  if ((long)(((lsrc_BASE(u1) == "complexe") || (lsrc_BASE(u2) == "complexe")))) {
    return (void*)"complexe|vide";
  }
  r1 = (void*)lsrc_rangd(lsrc_BASE(u1));
  r2 = (void*)lsrc_rangd(lsrc_BASE(u2));
  r = (void*)r1;
  if ((long)((r2 > r))) {
    r = (void*)r2;
  }
  if ((long)((r <= 1))) {
    return (void*)"entier|vide";
  }
  if ((long)((r == 2))) {
    return (void*)"rationnel|vide";
  }
  return (void*)"flottant|vide";
  return NULL;
}

void* lsrc_gen(void) {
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
  void* cle = NULL;
  void* lsrc_strmap = NULL;
  void* lsrc_fngen = NULL;
  if ((long)(table_cle_existe((Table*)lsrc_fngen, (const char*)"g"))) {
    cle = (void*)((long)(((long)(((long)("@structure:") + (long)(nom))) + (long)("@"))) + (long)(0));
    if ((long)(table_cle_existe((Table*)lsrc_strmap, (const char*)cle))) {
      return (void*)NULL;
    }
  }
  return (void*)0;
  return NULL;
}

void* sc_index(void* nom, void* fnoms) {
  void* j = NULL;
  void* n = NULL;
  void* lsrc_fngen = NULL;
  void* cib = NULL;
  if ((long)(table_cle_existe((Table*)lsrc_fngen, (const char*)"g"))) {
    return (void*)lsrc_str_pos(nom);
  }
  cib = (void*)((long)("@structure:") + (long)(nom));
  j = (void*)1;
  n = (void*)((Liste*)fnoms)->len;
  while ((long)((j < n))) {
    if ((long)((((Liste*)fnoms)->data[(long)j] == cib))) {
      return (void*)j;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* sc_est(void* nom, void* fnoms) {
  return (void*)(sc_index(nom, fnoms) > 0);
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
  void* ba = NULL;
  void* bb = NULL;
  if ((long)((ta == tb))) {
    return (void*)1;
  }
  ba = (void*)lsrc_BASE(ta);
  bb = (void*)lsrc_BASE(tb);
  if ((long)(((ba == "pointeur") && (bb == "entier")))) {
    return (void*)1;
  }
  if ((long)(((bb == "pointeur") && (ba == "entier")))) {
    return (void*)1;
  }
  if ((long)(((ba != "pointeur") && (bb != "pointeur")))) {
    return (void*)0;
  }
  if ((long)((((ba == "pointeur") && (lsrc_ELTT(ta) == bb)) && sc_est(bb, fnoms)))) {
    return (void*)1;
  }
  if ((long)((((bb == "pointeur") && (lsrc_ELTT(tb) == ba)) && sc_est(ba, fnoms)))) {
    return (void*)1;
  }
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
  if ((long)((x < 0))) {
    return (void*)((long)(0) - (long)(x));
  }
  return (void*)x;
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
  void* Q = NULL;
  void* r = NULL;
  void* D = NULL;
  void* A = NULL;
  void* C = NULL;
  void* g = NULL;
  void* B = NULL;
  void* N = NULL;
  A = (void*)bi_depuis_chaine(n1);
  B = (void*)bi_depuis_chaine(d1);
  C = (void*)bi_depuis_chaine(n2);
  D = (void*)bi_depuis_chaine(d2);
  N = (void*)bi_un();
  Q = (void*)bi_un();
  if ((long)((op == "+"))) {
    N = (void*)bi_add(bi_mul(A, D), bi_mul(C, B));
    Q = (void*)bi_mul(B, D);
  } else {
    if ((long)((op == "-"))) {
      N = (void*)bi_sub(bi_mul(A, D), bi_mul(C, B));
      Q = (void*)bi_mul(B, D);
    } else {
      if ((long)((op == "*"))) {
        N = (void*)bi_mul(A, C);
        Q = (void*)bi_mul(B, D);
      } else {
        if ((long)((op == "/"))) {
          N = (void*)bi_mul(A, D);
          Q = (void*)bi_mul(B, C);
        } else {
          if ((long)((op == "^"))) {
            N = (void*)bi_pow(A, e);
            Q = (void*)bi_pow(B, e);
          } else {
            if ((long)((op == "div"))) {
              N = (void*)bi_div(bi_mul(A, D), bi_mul(B, C));
            }
          }
        }
      }
    }
  }
  if ((long)((bi_cmp(Q, bi_zero()) < 0))) {
    N = (void*)bi_neg(N);
    Q = (void*)bi_neg(Q);
  }
  g = (void*)bi_gcd(bi_abs(N), Q);
  if ((long)((bi_zeroq(g) == 0))) {
    N = (void*)bi_div(N, g);
    Q = (void*)bi_div(Q, g);
  }
  r = (void*)bi_texte(N);
  if ((long)((bi_cmp(Q, bi_un()) != 0))) {
    r = (void*)((long)(((long)(r) + (long)("/"))) + (long)(bi_texte(Q)));
  }
  return (void*)r;
  return NULL;
}

void* lsrc_rnum(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rden(void* t) {
  return (void*)0;
  return NULL;
}

void* lsrc_rnul(void* t) {
  void* k = NULL;
  void* ok = NULL;
  void* n = NULL;
  void* rien = NULL;
  n = (void*)((Liste*)t)->len;
  k = (void*)0;
  ok = (void*)1;
  rien = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((k >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 47))) {
        ok = (void*)0;
      } else {
        if ((long)((0 != 48))) {
          ok = (void*)0;
          rien = (void*)0;
        } else {
          k = (void*)((long)(k) + (long)(1));
        }
      }
    }
  }
  return (void*)(rien == 1);
  return NULL;
}

void* lsrc_rnorm(void* p, void* q) {
  return (void*)"";
  return NULL;
}

void* lsrc_signaler(void* lg, void* msg, void* err) {
  void* s = NULL;
  if ((long)((((Liste*)err)->len == 1))) {
    s = (void*)"Rose : erreur — ";
    if ((long)((lg > 0))) {
      s = (void*)((long)(((long)(((long)(s) + (long)("[Ligne "))) + (long)(0))) + (long)(", Colonne 0] "));
    }
liste_joindre((Liste*)err, (long)((long)(s) + (long)(msg)));
    err;
  }
  return NULL;
}

void* lsrc_reserver(void* nom, void* lg, void* err) {
  return NULL;
}

void* lsrc_env_get(void* nom, void* vn, void* vt) {
  void* j = NULL;
  j = (void*)((long)(((Liste*)vn)->len) - (long)(1));
  while ((long)((j >= 1))) {
    if ((long)((((Liste*)vn)->data[(long)j] == nom))) {
      return (void*)((Liste*)vt)->data[(long)j];
    }
    j = (void*)((long)(j) - (long)(1));
  }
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
  void* a = NULL;
  void* n = NULL;
  void* i = NULL;
  void* bb = NULL;
  n = (void*)((Liste*)t)->len;
  i = (void*)0;
  a = (void*)((long)(0) - (long)(1));
  bb = (void*)((long)(0) - (long)(1));
  while ((long)((i < n))) {
    if ((long)((0 == 124))) {
      if ((long)((a < 0))) {
        a = (void*)i;
      } else {
        if ((long)((bb < 0))) {
          bb = (void*)i;
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((a < 0))) {
    return (void*)t;
  }
  if ((long)((bb < 0))) {
    return (void*)NULL;
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_nomid(void* g, void* x, void* p) {
  return (void*)"";
  return NULL;
}

void* lsrc_typex(void* g, void* x, void* p) {
  void* t = NULL;
  void* m = NULL;
  void* k = NULL;
  void* trouve = NULL;
  void* ok = NULL;
  void* dp = NULL;
  void* iv = NULL;
  void* q = NULL;
  void* ivp = NULL;
  void* base_int = NULL;
  void* d = NULL;
  void* r = NULL;
  r = (void*)lsrc_nomid(g, x, p);
  q = (void*)lsrc_SEPR(r);
  t = (void*)lsrc_NOD(r);
  if ((long)((t == "liste"))) {
    if ((long)((lsrc_T0(g, q) == "<"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    d = (void*)lsrc_typex(g, x, q);
    q = (void*)lsrc_SEPR(d);
    iv = (void*)lsrc_NOD(d);
    if ((long)((lsrc_T0(g, q) == ">"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    m = (void*)((Liste*)iv)->len;
    k = (void*)0;
    trouve = (void*)0;
    ok = (void*)1;
    while ((long)((ok == 1))) {
      if ((long)((k >= m))) {
        ok = (void*)0;
      } else {
        if ((long)((0 == 124))) {
          ok = (void*)0;
          trouve = (void*)1;
        } else {
          k = (void*)((long)(k) + (long)(1));
        }
      }
    }
    base_int = (void*)iv;
    if ((long)((trouve == 1))) {
      base_int = (void*)NULL;
    }
    return (void*)((long)(((long)(0) + (long)("|liste|"))) + (long)(base_int));
  }
  if ((long)((t == "pointeur"))) {
    if ((long)((lsrc_T0(g, q) == "<"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    dp = (void*)lsrc_typex(g, x, q);
    q = (void*)lsrc_SEPR(dp);
    ivp = (void*)lsrc_NOD(dp);
    if ((long)((lsrc_T0(g, q) == ">"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    return (void*)((long)(((long)(0) + (long)("|pointeur|"))) + (long)(lsrc_BASE(ivp)));
  }
  return (void*)((long)(((long)(((long)(0) + (long)("|"))) + (long)(t))) + (long)("|vide"));
  return NULL;
}

void* lsrc_i_est_compteur(void* g, void* x) {
  void* j = NULL;
  void* n = NULL;
  n = (void*)((Liste*)g)->len;
  j = (void*)1;
  while ((long)((((long)(j) + (long)(1)) < n))) {
    if ((long)(((lsrc_VX0(x, j) == "pour") && (lsrc_VX0(x, ((long)(j) + (long)(1))) == "i")))) {
      return (void*)1;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* lsrc_atom(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  void* col = NULL;
  void* sa = NULL;
  void* i = NULL;
  void* nc = NULL;
  void* ok = NULL;
  void* q = NULL;
  void* mod = NULL;
  void* u = NULL;
  void* r = NULL;
  void* l = NULL;
  void* ty0 = NULL;
  void* t = NULL;
  void* nom = NULL;
  void* vmf = NULL;
  t = (void*)lsrc_T0(g, p);
  l = (void*)lsrc_GL0(gl, p);
  if ((long)((t == "nombre"))) {
    if ((long)(((lsrc_T1(g, p) == "mot") && (lsrc_VX1(x, p) == "i")))) {
      i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "c", ((long)("0 ") + (long)(lsrc_VX0(x, p))), "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
      return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
    }
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lit", lsrc_VX0(x, p), "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "flottant"))) {
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lit", lsrc_VX0(x, p), "1", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "chaine"))) {
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "ch", lsrc_VX0(x, p), "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "["))) {
Liste* tmp1 = liste_new(1);
tmp1->data[0] = (long)((long)(0) - (long)(1));
    col = (void*)tmp1;
    nc = (void*)0;
    q = (void*)((long)(p) + (long)(1));
    if ((long)((lsrc_T1(g, p) != "]"))) {
      ok = (void*)1;
      while ((long)((ok == 1))) {
        r = (void*)lsrc_expr1(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al);
liste_joindre((Liste*)col, (long)0);
        col;
        nc = (void*)((long)(nc) + (long)(1));
        q = (void*)lsrc_SEPR(r);
        if ((long)((lsrc_T0(g, q) == ","))) {
          q = (void*)((long)(q) + (long)(1));
        } else {
          ok = (void*)0;
        }
      }
    }
    if ((long)((((((nc == 1) && (((Liste*)col)->data[(long)1] >= 0)) && (((Liste*)k)->data[(long)((Liste*)col)->data[(long)1]] == "lit")) && (((Liste*)tx)->data[(long)((Liste*)col)->data[(long)1]] == "0")) && (lsrc_T0(g, q) == ":")))) {
      ty0 = (void*)lsrc_VX0(x, ((long)(q) + (long)(1)));
      q = (void*)((long)(q) + (long)(1));
      q = (void*)((long)(q) + (long)(1));
      if ((long)((lsrc_T0(g, q) == "]"))) {
        q = (void*)((long)(q) + (long)(1));
      }
      i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lstvide", ty0, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
      return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
    }
    if ((long)((lsrc_T0(g, q) == "]"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    sa = (void*)((Liste*)al)->len;
    u = (void*)1;
    while ((long)((u <= nc))) {
liste_joindre((Liste*)al, (long)((Liste*)col)->data[(long)u]);
      al;
      u = (void*)((long)(u) + (long)(1));
    }
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lst", "", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), sa, nc, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((t == "("))) {
    r = (void*)lsrc_expr1(g, x, gl, ((long)(p) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
    q = (void*)lsrc_SEPR(r);
    if ((long)((lsrc_T0(g, q) == ")"))) {
      q = (void*)((long)(q) + (long)(1));
    }
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(lsrc_NOD(r)));
  }
  if ((long)((lsrc_VX0(x, p) == "vrai"))) {
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bol", "1", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((lsrc_VX0(x, p) == "faux"))) {
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bol", "0", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((((t == "mot") && (lsrc_VX0(x, p) == "i")) && (!(lsrc_i_est_compteur(g, x)))))) {
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "c", "0 1", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  if ((long)((lsrc_T1(g, p) == "::"))) {
    mod = (void*)lsrc_VX0(x, p);
    nom = (void*)lsrc_VX1(x, ((long)(p) + (long)(1)));
    i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "app", ((long)(((long)(mod) + (long)(";"))) + (long)(nom)), "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), ((Liste*)al)->len, 0, l);
    return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  }
  vmf = (void*)"";
  if ((long)((t == "var"))) {
    vmf = (void*)"i";
  }
  i = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "v", lsrc_VX0(x, p), vmf, ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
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
  void* j = NULL;
  void* p = NULL;
  void* bar = NULL;
  void* i = NULL;
  void* nt = NULL;
  void* dt = NULL;
  void* q = NULL;
  void* g = NULL;
  void* n = NULL;
  void* texte = NULL;
  n = (void*)((Liste*)s)->len;
  bar = (void*)((long)(0) - (long)(1));
  i = (void*)0;
  while ((long)((i < n))) {
    if ((long)(((0 == 47) && (bar < 0)))) {
      bar = (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((bar < 0))) {
    return (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lit", s, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
  }
  j = (void*)((long)(bar) + (long)(1));
  while ((long)((j < n))) {
    if ((long)((0 == 47))) {
      return (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "cvto_refus", "chaine -> rationnel : plusieurs barres '/'", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
    }
    j = (void*)((long)(j) + (long)(1));
  }
  nt = (void*)NULL;
  dt = (void*)NULL;
  p = (void*)NULL;
  q = (void*)NULL;
  if ((long)((q == 0))) {
    return (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "cvto_refus", "chaine -> rationnel : denominateur nul", "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
  }
  g = (void*)NULL;
  if ((long)((g < 0))) {
    g = (void*)((long)(0) - (long)(g));
  }
  if ((long)((g > 1))) {
    p = (void*)p;
    g = (void*)q;
    0;
    q = (void*)g;
  }
  if ((long)((q < 0))) {
    p = (void*)((long)(0) - (long)(p));
    q = (void*)((long)(0) - (long)(q));
  }
  texte = (void*)((long)(((long)(0) + (long)("/"))) + (long)(0));
  return (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "lit", texte, "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
  return NULL;
}

void* lsrc_cvto_lst_lit(void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* s, void* l) {
  return (void*)0;
  return NULL;
}

void* lsrc_post(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_unai(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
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
  void* op = NULL;
  void* lo = NULL;
  void* ok = NULL;
  void* q = NULL;
  void* r = NULL;
  void* e = NULL;
  void* t = NULL;
  void* d = NULL;
  r = (void*)lsrc_prod(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    t = (void*)lsrc_T0(g, q);
    op = (void*)"";
    if ((long)((t == "+"))) {
      op = (void*)"+";
    }
    if ((long)((t == "-"))) {
      op = (void*)"-";
    }
    if ((long)((op == ""))) {
      ok = (void*)0;
    } else {
      lo = (void*)lsrc_GL0(gl, q);
      d = (void*)lsrc_prod(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
      e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", op, "", e, NULL, 0, 0, lo);
      q = (void*)lsrc_SEPR(d);
    }
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
  return NULL;
}

void* lsrc_compa(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_nonx(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  if ((long)(lsrc_EMOT(g, x, p, "non"))) {
    return (void*)lsrc_nonx_helper(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  }
  return (void*)lsrc_compa(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  return NULL;
}

void* lsrc_nonx_helper(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_etx(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
  return NULL;
}

void* lsrc_expr1(void* g, void* x, void* gl, void* p, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al) {
  return (void*)"";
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
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* lsrc_replier_chaine(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* err) {
  return NULL;
}

void* lsrc_replier_instr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* err) {
  return NULL;
}

void* lsrc_ELTT(void* v) {
  void* ok = NULL;
  void* k = NULL;
  void* n = NULL;
  n = (void*)((Liste*)v)->len;
  k = (void*)0;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    if ((long)((k >= n))) {
      ok = (void*)0;
    } else {
      if ((long)((0 == 124))) {
        ok = (void*)0;
      } else {
        k = (void*)((long)(k) + (long)(1));
      }
    }
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_t_from_texte(void* t, void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_ce_raw(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* sa = NULL;
  void* j = NULL;
  void* msg = NULL;
  void* bi = NULL;
  void* cle_ok = NULL;
  void* sx_pp = NULL;
  void* sx_d = NULL;
  void* sx_tc = NULL;
  void* sx_cnom = NULL;
  void* sx_tp = NULL;
  void* sx_cible = NULL;
  void* sx_snom = NULL;
  void* sx_nb = NULL;
  void* sx_ct = NULL;
  void* tb = NULL;
  void* sx_off = NULL;
  void* sx_nch = NULL;
  void* sx_j = NULL;
  void* sx_bn = NULL;
  void* sx_six = NULL;
  void* bb = NULL;
  void* sx_sa = NULL;
  void* sx_jv = NULL;
  void* kd = NULL;
  void* ti = NULL;
  void* tch = NULL;
  void* sx_ent = NULL;
  void* sx_numok = NULL;
  void* sx_vu = NULL;
  void* sx_el = NULL;
  void* sx_tatt = NULL;
  void* lg0 = NULL;
  void* t_elt = NULL;
  void* n = NULL;
  void* elt = NULL;
  void* sx_tb = NULL;
  void* vue = NULL;
  void* t = NULL;
  void* sx_jn = NULL;
  void* sx_cn = NULL;
  void* nom = NULL;
  void* sx_c = NULL;
  void* sx_tv = NULL;
  void* estfn = NULL;
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)"vide|vide";
  }
  vue = (void*)lsrc_entree(i, foi, fot, fof);
  if ((long)((vue != "0"))) {
    return (void*)lsrc_t_entree(lsrc_vue_flag(vue));
  }
  kd = (void*)((Liste*)k)->data[(long)i];
  lg0 = (void*)((Liste*)lg)->data[(long)i];
  if ((long)((kd == "cvto_refus"))) {
    lsrc_signaler(lg0, ((long)("Transformateur -> : ") + (long)(((Liste*)tx)->data[(long)i])), err);
    return (void*)"vide|vide";
  }
  if ((long)((kd == "cvto"))) {
    return (void*)"?|vide";
  }
  if ((long)((kd == "lit"))) {
    return (void*)lsrc_t_from_texte(((Liste*)tx)->data[(long)i], ((Liste*)tf)->data[(long)i]);
  }
  if ((long)((kd == "ch"))) {
    return (void*)"chaine|vide";
  }
  if ((long)((kd == "c"))) {
    return (void*)"complexe|vide";
  }
  if ((long)((kd == "bol"))) {
    return (void*)"booleen|vide";
  }
  if ((long)((kd == "v"))) {
    nom = (void*)((Liste*)tx)->data[(long)i];
    t = (void*)lsrc_env_get(nom, vn, vt);
    if ((long)((t == ""))) {
      t = (void*)lsrc_env_get(nom, gn, gt);
    }
    if ((long)(((t == "") && ((nom == "π") || (nom == "pi"))))) {
      t = (void*)"chaine|vide";
    }
    if ((long)((t == ""))) {
      estfn = (void*)0;
      if ((long)((lsrc_fn_pos(nom) > 0))) {
        estfn = (void*)1;
      }
      if ((long)((estfn == 1))) {
        return (void*)((long)(((long)("n|") + (long)(nom))) + (long)("|0"));
      }
      lsrc_signaler(lg0, ((long)(((long)("Variable '") + (long)(nom))) + (long)("' utilisée sans valeur")), err);
      return (void*)"vide|vide";
    }
    return (void*)t;
  }
  if ((long)((kd == "lstvide"))) {
    return (void*)((long)("liste|") + (long)(((Liste*)tx)->data[(long)i]));
  }
  if ((long)((kd == "lst"))) {
    n = (void*)((Liste*)ac)->data[(long)i];
    sa = (void*)((Liste*)as)->data[(long)i];
    if ((long)((n == 0))) {
      return (void*)"liste|vide";
    }
    t_elt = (void*)lsrc_check_expr(((Liste*)al)->data[(long)sa], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    j = (void*)1;
    while ((long)((j < n))) {
      tch = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
      if ((long)((tch != t_elt))) {
        if ((long)((lsrc_estnum(tch) && lsrc_estnum(t_elt)))) {
          t_elt = (void*)lsrc_promote(tch, t_elt);
        } else {
          lsrc_signaler(lg0, ((long)(((long)(((long)("Liste hétérogène : ") + (long)(lsrc_nomty(t_elt)))) + (long)(" puis "))) + (long)(lsrc_nomty(tch))), err);
          return (void*)"vide|vide";
        }
      }
      j = (void*)((long)(j) + (long)(1));
    }
    if ((long)((((Liste*)err)->len > 1))) {
      return (void*)"vide|vide";
    }
    if ((long)((lsrc_BASE(t_elt) == "liste"))) {
      return (void*)"liste|liste";
    }
    return (void*)((long)("liste|") + (long)(lsrc_BASE(t_elt)));
  }
  if ((long)((kd == "idx"))) {
    tb = (void*)lsrc_check_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    ti = (void*)lsrc_check_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    bb = (void*)lsrc_BASE(tb);
    bi = (void*)lsrc_BASE(ti);
    if ((long)((((((bb != "liste") && (bb != "chaine")) && (bb != "table")) && (bb != "valeur")) && (bb != "?")))) {
      lsrc_signaler(lg0, ((long)(((long)("Index sur un ") + (long)(lsrc_nomty(tb)))) + (long)(", une liste est attendue")), err);
      return (void*)"vide|vide";
    }
    if ((long)((bb == "?"))) {
      return (void*)"?|vide";
    }
    if ((long)(((bb == "table") || (bb == "valeur")))) {
      cle_ok = (void*)0;
      if ((long)((bi == "entier"))) {
        cle_ok = (void*)1;
      } else {
        if ((long)((bi == "rationnel"))) {
          cle_ok = (void*)1;
        } else {
          if ((long)((bi == "flottant"))) {
            cle_ok = (void*)1;
          } else {
            if ((long)((bi == "chaine"))) {
              cle_ok = (void*)1;
            } else {
              if ((long)((bi == "booleen"))) {
                cle_ok = (void*)1;
              }
            }
          }
        }
      }
      if ((long)(((bb == "table") && (cle_ok == 0)))) {
        lsrc_signaler(lg0, "Index d'une table doit être un texte ou un nombre", err);
        return (void*)"vide|vide";
      }
      return (void*)"?|vide";
    }
    if ((long)((bi != "entier"))) {
      msg = (void*)"Index d'une liste doit être entier";
      if ((long)((bb == "chaine"))) {
        msg = (void*)"Index d'une chaîne doit être entier";
      }
      lsrc_signaler(lg0, msg, err);
      return (void*)"vide|vide";
    }
    if ((long)((bb == "chaine"))) {
      return (void*)"chaine|vide";
    }
    elt = (void*)lsrc_ELTT(tb);
    if ((long)((elt == "liste"))) {
      return (void*)"liste|?";
    }
    if ((long)((elt == "?"))) {
      return (void*)"?|vide";
    }
    return (void*)((long)(elt) + (long)("|vide"));
  }
  if ((long)((kd == "uni"))) {
    t = (void*)lsrc_check_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((((Liste*)tx)->data[(long)i] == "non"))) {
      if ((long)((lsrc_BASE(t) != "booleen"))) {
        lsrc_signaler(lg0, ((long)("La condition de non doit être booléenne, trouvé ") + (long)(lsrc_nomty(t))), err);
        return (void*)"vide|vide";
      }
      return (void*)"booleen|vide";
    }
    if ((long)((lsrc_BASE(t) == "?"))) {
      return (void*)"?|vide";
    }
    if ((long)((!(lsrc_estnum(t))))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)("Unaire ") + (long)(((Liste*)tx)->data[(long)i]))) + (long)(" sur un "))) + (long)(lsrc_nomty(t))), err);
      return (void*)"vide|vide";
    }
    return (void*)t;
  }
  if ((long)(((((((kd == "fac") || (kd == "prim")) || (kd == "term")) || (kd == "super")) || (kd == "sfact")) || (kd == "mfact")))) {
    t = (void*)lsrc_check_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((lsrc_BASE(t) != "entier"))) {
      lsrc_signaler(lg0, ((long)("Factorielle attend un entier, trouvé ") + (long)(lsrc_nomty(t))), err);
      return (void*)"vide|vide";
    }
    return (void*)"entier|vide";
  }
  if ((long)((kd == "bin"))) {
    return (void*)lsrc_check_bin(i, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
  }
  if ((long)((kd == "cnom"))) {
    lsrc_signaler(lg0, "Nom de champ employé comme expression", err);
    return (void*)"vide|vide";
  }
  if ((long)((kd == "strct"))) {
    sx_snom = (void*)((Liste*)tx)->data[(long)i];
    sx_six = (void*)sc_index(sx_snom, fnoms);
    if ((long)((sx_six == 0))) {
      lsrc_signaler(lg0, ((long)(((long)("Structure '") + (long)(sx_snom))) + (long)("' inconnue")), err);
      return (void*)"vide|vide";
    }
    sx_sa = (void*)((Liste*)as)->data[(long)i];
    sx_nb = (void*)((Liste*)ac)->data[(long)i];
    sx_j = (void*)0;
    while ((long)((sx_j < sx_nb))) {
      sx_jn = (void*)((Liste*)al)->data[(long)((long)(sx_sa) + (long)(sx_j))];
      sx_jv = (void*)((Liste*)al)->data[(long)((long)(((long)(sx_sa) + (long)(sx_j))) + (long)(1))];
      sx_cn = (void*)((Liste*)tx)->data[(long)sx_jn];
      sx_off = (void*)sc_champ_off(sx_cn, sx_six, fparams);
      if ((long)((sx_off < 0))) {
        lsrc_signaler(lg0, ((long)(((long)(((long)("Champ '") + (long)(sx_cn))) + (long)("' absent de la structure "))) + (long)(sx_snom)), err);
      } else {
        sx_d = (void*)0;
        while ((long)((sx_d < sx_j))) {
          if ((long)((((Liste*)tx)->data[(long)((Liste*)al)->data[(long)((long)(sx_sa) + (long)(sx_d))]] == sx_cn))) {
            lsrc_signaler(lg0, ((long)(((long)("Champ '") + (long)(sx_cn))) + (long)("' fourni deux fois")), err);
          }
          sx_d = (void*)((long)(sx_d) + (long)(2));
        }
        sx_tv = (void*)lsrc_check_expr(sx_jv, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
        sx_tatt = (void*)sc_champ_type(sx_cn, sx_six, fparams);
        if ((long)((((!(sc_compat(sx_tv, sx_tatt, fnoms))) && (lsrc_BASE(sx_tv) != "?")) && (lsrc_BASE(sx_tatt) != "?")))) {
          sx_numok = (void*)(lsrc_estnum(sx_tv) && lsrc_estnum(sx_tatt));
          if ((long)((!((sx_numok && (lsrc_promote(sx_tv, sx_tatt) == sx_tatt)))))) {
            lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)("Champ '") + (long)(sx_cn))) + (long)("' de "))) + (long)(sx_snom))) + (long)(" : "))) + (long)(lsrc_nomty(sx_tv)))) + (long)(" reçu, "))) + (long)(lsrc_nomty(sx_tatt)))) + (long)(" attendu")), err);
          }
        }
      }
      sx_j = (void*)((long)(sx_j) + (long)(2));
    }
    sx_nch = (void*)sc_taille(sx_six, fparams);
    sx_c = (void*)1;
    while ((long)((sx_c <= sx_nch))) {
      sx_ent = (void*)lsrc_piece(((Liste*)fparams)->data[(long)sx_six], 59, sx_c);
      sx_pp = (void*)lsrc_premier_pipe(sx_ent);
      sx_cnom = (void*)NULL;
      sx_vu = (void*)0;
      sx_d = (void*)0;
      while ((long)((sx_d < sx_nb))) {
        if ((long)((((Liste*)tx)->data[(long)((Liste*)al)->data[(long)((long)(sx_sa) + (long)(sx_d))]] == sx_cnom))) {
          sx_vu = (void*)1;
        }
        sx_d = (void*)((long)(sx_d) + (long)(2));
      }
      if ((long)((sx_vu == 0))) {
        lsrc_signaler(lg0, ((long)(((long)(((long)("Champ '") + (long)(sx_cnom))) + (long)("' manquant dans le littéral "))) + (long)(sx_snom)), err);
      }
      sx_c = (void*)((long)(sx_c) + (long)(1));
    }
    return (void*)((long)("pointeur|") + (long)(sx_snom));
  }
  if ((long)((kd == "champ"))) {
    sx_tb = (void*)lsrc_check_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    sx_bn = (void*)lsrc_BASE(sx_tb);
    sx_snom = (void*)sx_bn;
    if ((long)((sx_bn == "pointeur"))) {
      sx_snom = (void*)lsrc_ELTT(sx_tb);
    }
    sx_six = (void*)sc_index(sx_snom, fnoms);
    if ((long)((sx_six == 0))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)(((long)("Accès au champ '") + (long)(((Liste*)tx)->data[(long)i]))) + (long)("' sur un "))) + (long)(lsrc_nomty(sx_tb)))) + (long)(" : structure attendue")), err);
      return (void*)"vide|vide";
    }
    sx_ct = (void*)sc_champ_type(((Liste*)tx)->data[(long)i], sx_six, fparams);
    if ((long)((sx_ct == ""))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)("Champ '") + (long)(((Liste*)tx)->data[(long)i]))) + (long)("' absent de la structure "))) + (long)(sx_snom)), err);
      return (void*)"vide|vide";
    }
    return (void*)sx_ct;
  }
  if ((long)((kd == "adr"))) {
    sx_cible = (void*)((Liste*)a)->data[(long)i];
    if ((long)((((Liste*)k)->data[(long)sx_cible] == "champ"))) {
      sx_tc = (void*)lsrc_check_expr(sx_cible, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
      sx_bn = (void*)lsrc_BASE(sx_tc);
      if ((long)((sc_est(sx_bn, fnoms) || (sx_bn == "pointeur")))) {
        lsrc_signaler(lg0, ((long)(((long)("Adresse d'un champ ") + (long)(lsrc_nomty(sx_tc)))) + (long)(" non supportée en v1 (la valeur EST déjà une référence)")), err);
        return (void*)"vide|vide";
      }
      return (void*)((long)("pointeur|") + (long)(sx_bn));
    }
    sx_tv = (void*)lsrc_check_expr(sx_cible, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    sx_bn = (void*)lsrc_BASE(sx_tv);
    if ((long)(((sx_bn == "pointeur") && sc_est(lsrc_ELTT(sx_tv), fnoms)))) {
      return (void*)sx_tv;
    }
    if ((long)(sc_est(sx_bn, fnoms))) {
      return (void*)((long)("pointeur|") + (long)(sx_bn));
    }
    lsrc_signaler(lg0, ((long)(((long)("Adresse d'un ") + (long)(lsrc_nomty(sx_tv)))) + (long)(" non supportée : les scalaires Rose sont des liaisons immuables ; adressez une structure ou un champ")), err);
    return (void*)"vide|vide";
  }
  if ((long)((kd == "deref"))) {
    sx_tp = (void*)lsrc_check_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    if ((long)((lsrc_BASE(sx_tp) == "?"))) {
      return (void*)"?|vide";
    }
    if ((long)((lsrc_BASE(sx_tp) != "pointeur"))) {
      lsrc_signaler(lg0, ((long)(((long)("Déréférencement d'un ") + (long)(lsrc_nomty(sx_tp)))) + (long)(", pointeur attendu")), err);
      return (void*)"vide|vide";
    }
    sx_el = (void*)lsrc_ELTT(sx_tp);
    if ((long)(sc_est(sx_el, fnoms))) {
      lsrc_signaler(lg0, "Déréférencement d'un pointeur de structure non supporté : une structure EST déjà une référence", err);
      return (void*)"vide|vide";
    }
    return (void*)((long)(sx_el) + (long)("|vide"));
  }
  if ((long)((kd == "app"))) {
    return (void*)lsrc_check_appel(i, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
  }
  lsrc_signaler(lg0, "Expression inconnue", err);
  return (void*)"vide|vide";
  return NULL;
}

void* lsrc_check_bin(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* op = NULL;
  void* gb = NULL;
  void* td = NULL;
  void* pb_g = NULL;
  void* r = NULL;
  void* lg0 = NULL;
  void* pb_d = NULL;
  void* est_uni = NULL;
  void* okordre = NULL;
  void* bd = NULL;
  void* tg = NULL;
  op = (void*)((Liste*)tx)->data[(long)i];
  lg0 = (void*)((Liste*)lg)->data[(long)i];
  tg = (void*)lsrc_check_expr(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
  td = (void*)lsrc_check_expr(((Liste*)b)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
  if ((long)((((Liste*)err)->len > 1))) {
    return (void*)"vide|vide";
  }
  pb_g = (void*)lsrc_BASE(tg);
  pb_d = (void*)lsrc_BASE(td);
  if ((long)(((pb_g == "pointeur") || (pb_d == "pointeur")))) {
    if ((long)((op == "+"))) {
      if ((long)(((pb_g == "pointeur") && (pb_d == "pointeur")))) {
        lsrc_signaler(lg0, "Addition de deux pointeurs interdite", err);
        return (void*)"vide|vide";
      }
      if ((long)(((pb_g == "pointeur") && ((pb_d == "entier") || (pb_d == "?"))))) {
        return (void*)tg;
      }
      if ((long)(((pb_d == "pointeur") && ((pb_g == "entier") || (pb_g == "?"))))) {
        return (void*)td;
      }
    }
    if ((long)((op == "-"))) {
      if ((long)(((pb_g == "pointeur") && ((pb_d == "entier") || (pb_d == "?"))))) {
        return (void*)tg;
      }
      if ((long)(((pb_g == "pointeur") && (pb_d == "pointeur")))) {
        return (void*)"entier|vide";
      }
    }
    if ((long)(((op == "==") || (op == "!=")))) {
      return (void*)"booleen|vide";
    }
    lsrc_signaler(lg0, ((long)(((long)("Opération '") + (long)(op))) + (long)("' interdite sur un pointeur")), err);
    return (void*)"vide|vide";
  }
  if ((long)((sc_est(pb_g, fnoms) || sc_est(pb_d, fnoms)))) {
    if ((long)(((op == "==") || (op == "!=")))) {
      return (void*)"booleen|vide";
    }
    lsrc_signaler(lg0, ((long)(((long)("Opération '") + (long)(op))) + (long)("' interdite sur une structure")), err);
    return (void*)"vide|vide";
  }
  if ((long)(((op == "et") || (op == "ou")))) {
    if ((long)((lsrc_BASE(tg) != "booleen"))) {
      lsrc_signaler(lg0, ((long)("La condition de et/ou doit être booléenne, trouvé ") + (long)(lsrc_nomty(tg))), err);
      return (void*)"vide|vide";
    }
    if ((long)((lsrc_BASE(td) != "booleen"))) {
      lsrc_signaler(lg0, ((long)("La condition de et/ou doit être booléenne, trouvé ") + (long)(lsrc_nomty(td))), err);
      return (void*)"vide|vide";
    }
    return (void*)"booleen|vide";
  }
  if ((long)((((((op == "==") || (op == "!=")) || (op == "≈")) || (op == "?=")) || (op == "=~")))) {
    if ((long)(((((tg != td) && (!((lsrc_estnum(tg) && lsrc_estnum(td))))) && (lsrc_BASE(tg) != "?")) && (lsrc_BASE(td) != "?")))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)(((long)("Comparaison ") + (long)(lsrc_nomty(tg)))) + (long)(" "))) + (long)(op))) + (long)(" "))) + (long)(lsrc_nomty(td)))) + (long)(" impossible")), err);
      return (void*)"vide|vide";
    }
    return (void*)"booleen|vide";
  }
  if ((long)(((((op == "<") || (op == "<=")) || (op == ">")) || (op == ">=")))) {
    okordre = (void*)0;
    if ((long)((lsrc_estnum(tg) && lsrc_estnum(td)))) {
      okordre = (void*)1;
    }
    if ((long)(((lsrc_BASE(tg) == "chaine") && (lsrc_BASE(td) == "chaine")))) {
      okordre = (void*)1;
    }
    if ((long)(((lsrc_BASE(tg) == "?") || (lsrc_BASE(td) == "?")))) {
      okordre = (void*)1;
    }
    if ((long)((okordre == 0))) {
      lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)(((long)("Ordre ") + (long)(lsrc_nomty(tg)))) + (long)(" "))) + (long)(op))) + (long)(" "))) + (long)(lsrc_nomty(td)))) + (long)(" impossible")), err);
      return (void*)"vide|vide";
    }
    return (void*)"booleen|vide";
  }
  if ((long)((op == "+"))) {
    if ((long)(((lsrc_BASE(tg) == "chaine") && (lsrc_BASE(td) == "chaine")))) {
      return (void*)"chaine|vide";
    }
    if ((long)((lsrc_estnum(tg) && lsrc_estnum(td)))) {
      return (void*)lsrc_promote(tg, td);
    }
    if ((long)(((lsrc_BASE(tg) == "?") || (lsrc_BASE(td) == "?")))) {
      return (void*)"?|vide";
    }
    if ((long)(((lsrc_BASE(tg) == "irrationnel") || (lsrc_BASE(td) == "irrationnel")))) {
      return (void*)"?|vide";
    }
    lsrc_signaler(lg0, ((long)(((long)(((long)(((long)("Addition ") + (long)(lsrc_nomty(tg)))) + (long)(" + "))) + (long)(lsrc_nomty(td)))) + (long)(" impossible")), err);
    return (void*)"vide|vide";
  }
  if ((long)(((op == "-") || (op == "*")))) {
    if ((long)((lsrc_estnum(tg) && lsrc_estnum(td)))) {
      return (void*)lsrc_promote(tg, td);
    }
    if ((long)(((lsrc_BASE(tg) == "?") || (lsrc_BASE(td) == "?")))) {
      return (void*)"?|vide";
    }
    if ((long)(((lsrc_BASE(tg) == "irrationnel") || (lsrc_BASE(td) == "irrationnel")))) {
      return (void*)"?|vide";
    }
    lsrc_signaler(lg0, ((long)(((long)(((long)(((long)(((long)(((long)("Opération ") + (long)(lsrc_nomty(tg)))) + (long)(" "))) + (long)(op))) + (long)(" "))) + (long)(lsrc_nomty(td)))) + (long)(" impossible")), err);
    return (void*)"vide|vide";
  }
  if ((long)((op == "/"))) {
    if ((long)((lsrc_estnum(tg) && lsrc_estnum(td)))) {
      r = (void*)lsrc_promote(tg, td);
      if ((long)((lsrc_BASE(r) == "entier"))) {
        return (void*)"rationnel|vide";
      }
      return (void*)r;
    }
    if ((long)(((lsrc_BASE(tg) == "?") || (lsrc_BASE(td) == "?")))) {
      return (void*)"?|vide";
    }
    if ((long)(((lsrc_BASE(tg) == "irrationnel") || (lsrc_BASE(td) == "irrationnel")))) {
      return (void*)"?|vide";
    }
    lsrc_signaler(lg0, ((long)(((long)(((long)(((long)("Division ") + (long)(lsrc_nomty(tg)))) + (long)(" / "))) + (long)(lsrc_nomty(td)))) + (long)(" impossible")), err);
    return (void*)"vide|vide";
  }
  if ((long)((op == "%"))) {
    if ((long)(((lsrc_BASE(tg) == "entier") && (lsrc_BASE(td) == "entier")))) {
      return (void*)"entier|vide";
    }
    if ((long)(((((lsrc_BASE(tg) == "?") || (lsrc_BASE(td) == "?")) || (lsrc_BASE(tg) == "entier|?")) || (lsrc_BASE(td) == "entier|?")))) {
      return (void*)"?|vide";
    }
    lsrc_signaler(lg0, "Le modulo exige deux entiers", err);
    return (void*)"vide|vide";
  }
  if ((long)((op == "div"))) {
    if ((long)((!((lsrc_estnum(tg) || (lsrc_BASE(tg) == "booleen")))))) {
      lsrc_signaler(lg0, ((long)("div attend un nombre à gauche, trouvé ") + (long)(lsrc_nomty(tg))), err);
      return (void*)"vide|vide";
    }
    if ((long)((!((lsrc_estnum(td) || (lsrc_BASE(td) == "booleen")))))) {
      lsrc_signaler(lg0, ((long)("div attend un nombre à droite, trouvé ") + (long)(lsrc_nomty(td))), err);
      return (void*)"vide|vide";
    }
    if ((long)(((lsrc_BASE(tg) == "flottant") || (lsrc_BASE(td) == "flottant")))) {
      return (void*)"flottant|vide";
    }
    return (void*)"entier|vide";
  }
  if ((long)((op == "^"))) {
    if ((long)(((lsrc_BASE(tg) == "irrationnel") && (lsrc_BASE(td) == "entier")))) {
      return (void*)"?|vide";
    }
    if ((long)((!(lsrc_estnum(tg))))) {
      lsrc_signaler(lg0, ((long)("Puissance sur une base ") + (long)(lsrc_nomty(tg))), err);
      return (void*)"vide|vide";
    }
    if ((long)((lsrc_BASE(td) == "flottant"))) {
      return (void*)"flottant|vide";
    }
    bd = (void*)lsrc_BASE(td);
    if ((long)((((bd == "entier") || (bd == "rationnel")) || (bd == "booleen")))) {
      gb = (void*)((Liste*)b)->data[(long)i];
      est_uni = (void*)1;
      if ((long)((lsrc_entree(gb, foi, fot, fof) != "0"))) {
        est_uni = (void*)0;
      } else {
        if ((long)((((Liste*)k)->data[(long)gb] != "uni"))) {
          est_uni = (void*)0;
        } else {
          if ((long)((((Liste*)tx)->data[(long)gb] != "-"))) {
            est_uni = (void*)0;
          }
        }
      }
      if ((long)((est_uni == 1))) {
        if ((long)((lsrc_BASE(tg) == "entier"))) {
          return (void*)"rationnel|vide";
        }
        return (void*)tg;
      }
      if ((long)((lsrc_BASE(tg) == "entier"))) {
        return (void*)"entier|vide";
      }
      return (void*)tg;
    }
    lsrc_signaler(lg0, ((long)(((long)("Exposant ") + (long)(lsrc_nomty(td)))) + (long)(" impossible")), err);
    return (void*)"vide|vide";
  }
  lsrc_signaler(lg0, ((long)(((long)("Opérateur '") + (long)(op))) + (long)("' inconnu")), err);
  return (void*)"vide|vide";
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
  return NULL;
}

void* lsrc_cmp_str(void* a, void* b) {
  void* cb = NULL;
  void* ca = NULL;
  void* n = NULL;
  void* la = NULL;
  void* lb = NULL;
  void* i = NULL;
  la = (void*)((Liste*)a)->len;
  lb = (void*)((Liste*)b)->len;
  n = (void*)la;
  if ((long)((lb < n))) {
    n = (void*)lb;
  }
  i = (void*)0;
  while ((long)((i < n))) {
    ca = (void*)NULL;
    cb = (void*)NULL;
    if ((long)((ca < cb))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((ca > cb))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((la < lb))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)((la > lb))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* lsrc_check_expr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* nc = NULL;
  void* jc = NULL;
  void* t = NULL;
  nc = (void*)((Liste*)tni)->len;
  jc = (void*)1;
  while ((long)((jc <= nc))) {
    if ((long)((((Liste*)tni)->data[(long)jc] == i))) {
      return (void*)((Liste*)tnt)->data[(long)jc];
    }
    jc = (void*)((long)(jc) + (long)(1));
  }
  t = (void*)lsrc_ce_raw(i, k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
  if ((long)((((Liste*)err)->len == 1))) {
liste_joindre((Liste*)tni, (long)i);
    tni;
liste_joindre((Liste*)tnt, (long)t);
    tnt;
  }
  return (void*)t;
  return NULL;
}

void* lsrc_t_entree(void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_rden1(void* p, void* q) {
  void* nq = NULL;
  void* np = NULL;
  void* g = NULL;
  np = (void*)p;
  nq = (void*)q;
  if ((long)((nq < 0))) {
    np = (void*)((long)(0) - (long)(np));
    nq = (void*)((long)(0) - (long)(nq));
  }
  if ((long)((np == 0))) {
    return (void*)1;
  }
  g = (void*)lsrc_pgcd2(np, nq);
  if ((long)((g > 1))) {
    nq = (void*)((long)(nq) / (long)(g));
  }
  return (void*)(nq == 1);
  return NULL;
}

void* lsrc_contient(void* s, void* d) {
  void* m = NULL;
  void* n = NULL;
  void* i = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)d)->len;
  if ((long)((m == 0))) {
    return (void*)1;
  }
  i = (void*)0;
  while ((long)((((long)(i) + (long)(m)) <= n))) {
    if ((long)((0 == d))) {
      return (void*)1;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* lsrc_val_d(void* v) {
  return (void*)0;
  0;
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
  return (void*)"";
  return NULL;
}

void* lsrc_tick_t(void* tc) {
  return (void*)"";
  return NULL;
}

void* lsrc_tick_b(void* bc) {
  void* s = NULL;
  s = (void*)((long)("_") + (long)(0));
liste_joindre((Liste*)bc, (long)0);
  bc;
  return (void*)s;
  return NULL;
}

void* lsrc_own(void* i, void* k, void* tx, void* tf, void* foi, void* fot, void* fof, void* tni, void* tnt) {
  return (void*)"";
  return NULL;
}

void* lsrc_e_bloc(void* fb, void* cc, void* nom) {
liste_joindre((Liste*)fb, (long)nom);
  fb;
liste_joindre((Liste*)cc, (long)((long)(((Liste*)fb)->len) - (long)(1)));
  cc;
  return NULL;
}

void* lsrc_e_ligne(void* fl, void* flb, void* fp, void* cc, void* dest, void* op, void* argstr, void* msg, void* na) {
  void* l = NULL;
  l = (void*)"  ";
  if ((long)((dest != ""))) {
    l = (void*)((long)(((long)(l) + (long)(dest))) + (long)(" = "));
  }
  l = (void*)((long)(l) + (long)(op));
  if ((long)(na)) {
    l = (void*)((long)(((long)(l) + (long)(" "))) + (long)(argstr));
  }
  if ((long)((msg != ""))) {
    l = (void*)((long)(((long)(((long)(l) + (long)(" \\\""))) + (long)(msg))) + (long)("\\\""));
  }
liste_joindre((Liste*)fl, (long)l);
  fl;
liste_joindre((Liste*)flb, (long)((Liste*)cc)->data[(long)((long)(((Liste*)cc)->len) - (long)(1))]);
  flb;
liste_joindre((Liste*)fp, (long)op);
  fp;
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
  void* mgj = NULL;
  void* mgn = NULL;
  mgj = (void*)1;
  mgn = (void*)((Liste*)sg)->len;
  while ((long)(((mgj < mgn) && (((Liste*)sg)->data[(long)mgj] != k)))) {
    mgj = (void*)((long)(mgj) + (long)(1));
  }
  if ((long)((mgj >= mgn))) {
liste_joindre((Liste*)sg, (long)k);
    sg;
  }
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
  void* neg = NULL;
  void* k = NULL;
  void* ep = NULL;
  void* ip = NULL;
  void* e = NULL;
  void* fp = NULL;
  void* j = NULL;
  void* eneg = NULL;
  void* ei = NULL;
  void* z = NULL;
  void* nn = NULL;
  void* der = NULL;
  void* d = NULL;
  void* fin = NULL;
  void* s = NULL;
  void* r = NULL;
  s = (void*)t;
  neg = (void*)0;
  if ((long)(((((Liste*)s)->len > 0) && (0 == "-")))) {
    neg = (void*)1;
    s = (void*)NULL;
  } else {
    if ((long)(((((Liste*)s)->len > 0) && (0 == "+")))) {
      s = (void*)NULL;
    }
  }
  ei = (void*)((long)(0) - (long)(1));
  j = (void*)0;
  while ((long)((j < ((Liste*)s)->len))) {
    if ((long)(((0 == "e") || (0 == "E")))) {
      ei = (void*)j;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  e = (void*)0;
  if ((long)((ei >= 0))) {
    ep = (void*)NULL;
    s = (void*)NULL;
    eneg = (void*)0;
    if ((long)(((((Liste*)ep)->len > 0) && (0 == "-")))) {
      eneg = (void*)1;
      ep = (void*)NULL;
    } else {
      if ((long)(((((Liste*)ep)->len > 0) && (0 == "+")))) {
        ep = (void*)NULL;
      }
    }
    e = (void*)NULL;
    if ((long)(eneg)) {
      e = (void*)((long)(0) - (long)(e));
    }
  }
  ip = (void*)s;
  fp = (void*)"";
  d = (void*)((long)(0) - (long)(1));
  j = (void*)0;
  while ((long)((j < ((Liste*)s)->len))) {
    if ((long)((0 == "."))) {
      d = (void*)j;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((d >= 0))) {
    ip = (void*)NULL;
    fp = (void*)NULL;
  }
  k = (void*)0;
  while ((long)((k < e))) {
    if ((long)((((Liste*)fp)->len > 0))) {
      ip = (void*)((long)(ip) + (long)(0));
      fp = (void*)NULL;
    } else {
      ip = (void*)((long)(ip) + (long)("0"));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  z = (void*)0;
  while ((long)(((long)((z < 0)) - (long)(e)))) {
    fp = (void*)((long)("0") + (long)(fp));
    z = (void*)((long)(z) + (long)(1));
  }
  fin = (void*)0;
  while ((long)((fin == 0))) {
    nn = (void*)((Liste*)fp)->len;
    if ((long)((nn <= 0))) {
      fin = (void*)1;
    } else {
      der = (void*)NULL;
      if ((long)((der == "0"))) {
        fp = (void*)NULL;
      } else {
        fin = (void*)1;
      }
    }
  }
  if ((long)((((Liste*)ip)->len == 0))) {
    ip = (void*)"0";
  }
  r = (void*)ip;
  if ((long)((((Liste*)fp)->len > 0))) {
    r = (void*)((long)(((long)(r) + (long)("."))) + (long)(fp));
  }
  if ((long)(neg)) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)r;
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
  void* j = NULL;
  void* v = NULL;
  void* l2 = NULL;
  void* trouve = NULL;
  void* var = NULL;
  void* nt = NULL;
  void* ct = NULL;
  void* sf = NULL;
  void* l4 = NULL;
  void* kd = NULL;
  void* t = NULL;
  void* nu = NULL;
  void* nn = NULL;
  void* d = NULL;
  void* l1 = NULL;
  void* l3 = NULL;
  void* lgn = NULL;
  kd = (void*)((Liste*)ik)->data[(long)ix];
  lgn = (void*)((Liste*)ilg)->data[(long)ix];
  v = (void*)"";
  sf = (void*)"";
  if ((long)((kd == "aff"))) {
    v = (void*)lsrc_em_expr(((Liste*)ie)->data[(long)ix], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "afficher", v, "", 1);
    return (void*)0;
  }
  if ((long)((kd == "lire"))) {
    t = (void*)lsrc_tick_t(tc);
    nu = (void*)"1";
    nn = (void*)((Liste*)tri)->len;
    j = (void*)1;
    trouve = (void*)0;
    while ((long)(((j < nn) && (trouve == 0)))) {
      if ((long)((((Liste*)tri)->data[(long)j] == ix))) {
        nu = (void*)((Liste*)trt)->data[(long)j];
        trouve = (void*)1;
      }
      j = (void*)((long)(j) + (long)(1));
    }
    lsrc_e_ligne(fl, flb, fp, cc, t, "lire", ((long)("%") + (long)(((Liste*)ino)->data[(long)ix])), nu, 1);
    lsrc_e_ligne(fl, flb, fp, cc, "", "affect", t, ((Liste*)ino)->data[(long)ix], 1);
    return (void*)0;
  }
  if ((long)((kd == "affi"))) {
    v = (void*)lsrc_em_expr(((Liste*)ie)->data[(long)ix], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "affect", v, ((Liste*)ino)->data[(long)ix], 1);
    return (void*)0;
  }
  if ((long)((kd == "si"))) {
    v = (void*)lsrc_em_expr(((Liste*)ie)->data[(long)ix], "b", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    sf = (void*)lsrc_tick_b(bc);
    l1 = (void*)((long)(((long)(".alors_") + (long)(0))) + (long)(sf));
    l2 = (void*)((long)(((long)(".sinon_") + (long)(0))) + (long)(sf));
    l3 = (void*)((long)(((long)(".fin_") + (long)(0))) + (long)(sf));
    lsrc_e_ligne(fl, flb, fp, cc, "", "br.cond", ((long)(((long)(((long)(((long)(v) + (long)(" "))) + (long)(l1))) + (long)(" "))) + (long)(l2)), "", 1);
    lsrc_e_bloc(fb, cc, l1);
    lsrc_em_corps(((Liste*)ib1)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l3, "", 1);
    lsrc_e_bloc(fb, cc, l2);
    if ((long)((((Liste*)ib2)->data[(long)ix] != ""))) {
      lsrc_em_corps(((Liste*)ib2)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
    }
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l3, "", 1);
    lsrc_e_bloc(fb, cc, l3);
    return (void*)0;
  }
  if ((long)((kd == "tq"))) {
    sf = (void*)lsrc_tick_b(bc);
    l1 = (void*)((long)(((long)(".cond_") + (long)(0))) + (long)(sf));
    l2 = (void*)((long)(((long)(".corps_") + (long)(0))) + (long)(sf));
    l3 = (void*)((long)(((long)(".fin_") + (long)(0))) + (long)(sf));
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l1, "", 1);
    lsrc_e_bloc(fb, cc, l1);
    v = (void*)lsrc_em_expr(((Liste*)ie)->data[(long)ix], "b", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br.cond", ((long)(((long)(((long)(((long)(v) + (long)(" "))) + (long)(l2))) + (long)(" "))) + (long)(l3)), "", 1);
    lsrc_e_bloc(fb, cc, l2);
    lsrc_em_corps(((Liste*)ib1)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l1, "", 1);
    lsrc_e_bloc(fb, cc, l3);
    return (void*)0;
  }
  if ((long)((kd == "pour"))) {
    var = (void*)((Liste*)ino)->data[(long)ix];
    sf = (void*)lsrc_tick_b(bc);
    l1 = (void*)((long)(((long)(".cond_") + (long)(0))) + (long)(sf));
    l2 = (void*)((long)(((long)(".corps_") + (long)(0))) + (long)(sf));
    l3 = (void*)((long)(((long)(".incr_") + (long)(0))) + (long)(sf));
    l4 = (void*)((long)(((long)(".fin_") + (long)(0))) + (long)(sf));
    v = (void*)lsrc_em_expr(((Liste*)ie)->data[(long)ix], "z", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "affect", v, var, 1);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l1, "", 1);
    lsrc_e_bloc(fb, cc, l1);
    d = (void*)lsrc_em_expr(((Liste*)ie2)->data[(long)ix], "z", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    ct = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, ct, "cmp.lt.z", ((long)(((long)(((long)("%") + (long)(var))) + (long)(" "))) + (long)(d)), "", 1);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br.cond", ((long)(((long)(((long)(((long)(ct) + (long)(" "))) + (long)(l2))) + (long)(" "))) + (long)(l4)), "", 1);
    lsrc_e_bloc(fb, cc, l2);
    lsrc_em_corps(((Liste*)ib1)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l3, "", 1);
    lsrc_e_bloc(fb, cc, l3);
    nt = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, nt, "add.z", ((long)(((long)("%") + (long)(var))) + (long)(" @c1")), "", 1);
    lsrc_e_ligne(fl, flb, fp, cc, "", "affect", nt, var, 1);
    lsrc_e_ligne(fl, flb, fp, cc, "", "br", l1, "", 1);
    lsrc_e_bloc(fb, cc, l4);
    return (void*)0;
  }
  if ((long)((kd == "retour"))) {
    if ((long)((((Liste*)ie)->data[(long)ix] >= 0))) {
      v = (void*)lsrc_em_expr(((Liste*)ie)->data[(long)ix], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
      lsrc_e_ligne(fl, flb, fp, cc, "", "ret", v, "", 1);
    } else {
      lsrc_e_ligne(fl, flb, fp, cc, "", "ret.u", "", "", 0);
    }
    return (void*)0;
  }
  if ((long)((kd == "expr"))) {
    lsrc_em_expr(((Liste*)ie)->data[(long)ix], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    return (void*)0;
  }
  if ((long)((kd == "bloc"))) {
    lsrc_em_corps(((Liste*)ib1)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
  }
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
  void* j = NULL;
  void* p = NULL;
  void* debut = NULL;
  void* wl = NULL;
  void* jj = NULL;
  void* n = NULL;
  void* chb = NULL;
  void* pc = NULL;
  void* w = NULL;
  pc = (void*)ipc;
  j = (void*)0;
  n = (void*)((Liste*)cs)->len;
  debut = (void*)0;
  while ((long)((j < n))) {
    chb = (void*)((long)(j) + (long)(64));
    if ((long)((chb > n))) {
      chb = (void*)n;
    }
    w = (void*)NULL;
    wl = (void*)((Liste*)w)->len;
    p = (void*)0;
    while ((long)((p < wl))) {
      if ((long)((0 == 44))) {
        jj = (void*)((long)(j) + (long)(p));
        if ((long)((jj > debut))) {
          pc = (void*)lsrc_rir_instr(NULL, pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
          debut = (void*)((long)(jj) + (long)(1));
        }
      }
      p = (void*)((long)(p) + (long)(1));
    }
    j = (void*)chb;
  }
  if ((long)((debut < n))) {
    pc = (void*)lsrc_rir_instr(NULL, pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
  }
  return (void*)pc;
  return NULL;
}

void* lsrc_rir_patcher(void* ops) {
Liste* tmp2 = liste_new(1);
tmp2->data[0] = (long)"";
  return (void*)tmp2;
  return NULL;
}

void* lsrc_rir_patch_op(void* ch, void* pos, void* labels, void* cibles, void* tab) {
  void* parts = NULL;
  void* cur = NULL;
  void* j = NULL;
  void* n = NULL;
  void* lab = NULL;
  void* i = NULL;
Liste* tmp3 = liste_new(1);
tmp3->data[0] = (long)"";
  parts = (void*)tmp3;
  cur = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)ch)->len;
  while ((long)((i < n))) {
    if ((long)((((Liste*)ch)->data[(long)i] == "@"))) {
      j = (void*)((long)(i) + (long)(1));
      lab = (void*)"";
      while ((long)(((j < n) && lsrc_est_suite(NULL)))) {
        lab = (void*)((long)(lab) + (long)(((Liste*)ch)->data[(long)j]));
        j = (void*)((long)(j) + (long)(1));
      }
      if ((long)(((((Liste*)lab)->len > 0) && table_cle_existe((Table*)tab, (const char*)lab)))) {
liste_joindre((Liste*)parts, (long)cur);
        parts;
liste_joindre((Liste*)parts, (long)0);
        parts;
        cur = (void*)"";
        i = (void*)j;
      } else {
        cur = (void*)((long)(cur) + (long)("@"));
        i = (void*)((long)(i) + (long)(1));
      }
    } else {
      cur = (void*)((long)(cur) + (long)(((Liste*)ch)->data[(long)i]));
      i = (void*)((long)(i) + (long)(1));
    }
  }
liste_joindre((Liste*)parts, (long)cur);
  parts;
  return (void*)lsrc_rnat_join(parts, 1, ((Liste*)parts)->len);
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
  void* blk = NULL;
  void* b = NULL;
  b = (void*)((long)(0) + (long)(1));
  blk = (void*)((Liste*)blocs)->data[(long)b];
  return (void*)((Liste*)blk)->data[(long)((long)(((long)(i) - (long)(((long)(b) - (long)(1))))) * (long)(128))];
  return NULL;
}

void* lsrc_lire_programme_reg(void* chemin, void* noms, void* sources) {
  return (void*)"";
  return NULL;
}

void* lsrc_lire_programme(void* chemin) {
  return (void*)"";
  return NULL;
}

void* lsrc_lire_programme_deja_lu(void* chemin, void* src) {
  void* s = NULL;
  void* n = NULL;
  if ((long)((g4_pos(src, "importer") >= 0))) {
    return (void*)lsrc_lire_programme(chemin);
  }
Liste* tmp4 = liste_new(1);
tmp4->data[0] = (long)"";
  n = (void*)tmp4;
Liste* tmp5 = liste_new(1);
tmp5->data[0] = (long)"";
  s = (void*)tmp5;
liste_joindre((Liste*)n, (long)lsrc_ls_norm(chemin));
  n;
liste_joindre((Liste*)s, (long)src);
  s;
  return (void*)lsrc_lire_programme_reg(chemin, n, s);
  return NULL;
}

void* io_wr_trouver(void* p) {
  return (void*)0;
  return NULL;
}

void* io_wr_ecrire(void* p, void* d) {
  return (void*)0;
  return NULL;
}

void* vtag(void* v) {
  return (void*)"";
  return NULL;
}

void* vpay(void* v) {
  return (void*)NULL;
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
  return (void*)"";
  return NULL;
}

void* digit_at(void* s, void* i) {
  return (void*)0;
  return NULL;
}

void* digits_only(void* s) {
  void* c = NULL;
  void* n = NULL;
  void* i = NULL;
  n = (void*)((Liste*)s)->len;
  if ((long)((n == 0))) {
    return (void*)0;
  }
  i = (void*)0;
  while ((long)((i < n))) {
    c = (void*)((Liste*)s)->data[(long)i];
    if ((long)(((c < "0") || (c > "9")))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
  return NULL;
}

void* lit_nombre(void* t) {
  return (void*)0;
  return NULL;
}

void* lset(void* l, void* i, void* v) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp6 = liste_new(1);
tmp6->data[0] = (long)"";
  r = (void*)tmp6;
  k = (void*)1;
  while ((long)((k < ((Liste*)l)->len))) {
    if ((long)((k == i))) {
liste_joindre((Liste*)r, (long)v);
      r;
    } else {
liste_joindre((Liste*)r, (long)((Liste*)l)->data[(long)k]);
      r;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* iset(void* l, void* i, void* v) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp7 = liste_new(1);
tmp7->data[0] = (long)0;
  r = (void*)tmp7;
  k = (void*)1;
  while ((long)((k < ((Liste*)l)->len))) {
    if ((long)((k == i))) {
liste_joindre((Liste*)r, (long)v);
      r;
    } else {
liste_joindre((Liste*)r, (long)((Liste*)l)->data[(long)k]);
      r;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  if ((long)((a == "0"))) {
    return (void*)"0";
  }
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    return (void*)NULL;
  }
  return (void*)((long)("-") + (long)(a));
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
  return (void*)"";
  return NULL;
}

void* bmul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bdivmod(void* a, void* b) {
  void* pb = NULL;
  void* neg = NULL;
  void* x = NULL;
  void* rr = NULL;
  void* dm = NULL;
  void* bn = NULL;
  void* pa = NULL;
  void* la = NULL;
  void* rem = NULL;
  void* lb = NULL;
  void* y = NULL;
  void* qv = NULL;
  void* qbig = NULL;
  void* r = NULL;
Liste* tmp8 = liste_new(1);
tmp8->data[0] = (long)"";
  r = (void*)tmp8;
  la = (void*)((Liste*)a)->len;
  lb = (void*)((Liste*)b)->len;
  if ((long)((la == 0))) {
    a = (void*)"0";
    la = (void*)1;
  }
  if ((long)((lb == 0))) {
    b = (void*)"0";
    lb = (void*)1;
  }
  if ((long)(((la <= 18) && (lb <= 18)))) {
    x = (void*)NULL;
    y = (void*)NULL;
    rem = (void*)((long)(x) % (long)(y));
    qv = (void*)((long)(x) - (long)(rem));
liste_joindre((Liste*)r, (long)0);
    y = (void*)r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  pa = (void*)bi_depuis_chaine(a);
  pb = (void*)bi_depuis_chaine(b);
  dm = (void*)bi_divmod_pos(bi_abs(pa), bi_abs(pb));
  qbig = (void*)bi_flat_q(dm);
  rr = (void*)bi_flat_r(dm);
  neg = (void*)0;
  bn = (void*)0;
  if ((long)((((Liste*)pa)->data[(long)0] != ((Liste*)pb)->data[(long)0]))) {
    neg = (void*)1;
  }
  if ((long)((((Liste*)pb)->data[(long)0] < 0))) {
    bn = (void*)1;
  }
  if ((long)((neg && (bi_zeroq(rr) == 0)))) {
    qbig = (void*)bi_add_pos(qbig, bi_un());
    rr = (void*)bi_sub_pos(bi_abs(pb), rr);
  }
  if ((long)(neg)) {
    qbig = (void*)bi_neg(qbig);
  }
  if ((long)(bn)) {
    rr = (void*)bi_neg(rr);
  }
liste_joindre((Liste*)r, (long)bi_texte(qbig));
  r;
liste_joindre((Liste*)r, (long)bi_texte(rr));
  r;
  return (void*)r;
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
  return (void*)"";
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
  void* t = NULL;
  void* rn = NULL;
  void* x = NULL;
  void* an = NULL;
  void* v = NULL;
  void* ld = NULL;
  void* g = NULL;
  void* y = NULL;
  void* u = NULL;
  void* rd = NULL;
  void* ln = NULL;
  n = (void*)bnorm(n);
  d = (void*)bnorm(d);
  if ((long)((d == "0"))) {
    return (void*)"r:0/1";
  }
  if ((long)(((((Liste*)d)->len > 0) && (0 == "-")))) {
    n = (void*)bneg(n);
    d = (void*)bneg(d);
  }
  if ((long)((n == "0"))) {
    return (void*)"r:0/1";
  }
  if ((long)((d == "1"))) {
    return (void*)vi(n);
  }
  an = (void*)babs(n);
  ln = (void*)((Liste*)an)->len;
  ld = (void*)((Liste*)d)->len;
  if ((long)(((ln <= 18) && (ld <= 18)))) {
    x = (void*)NULL;
    y = (void*)NULL;
    u = (void*)x;
    v = (void*)y;
    while ((long)((v > 0))) {
      t = (void*)((long)(u) % (long)(v));
      u = (void*)v;
      v = (void*)t;
    }
    if ((long)((u > 1))) {
      n = (void*)NULL;
      d = (void*)NULL;
    }
    if ((long)((d == "1"))) {
      return (void*)vi(n);
    }
    return (void*)((long)(((long)(((long)("r:") + (long)(n))) + (long)("/"))) + (long)(d));
  }
  rn = (void*)bi_depuis_chaine(n);
  rd = (void*)bi_depuis_chaine(d);
  g = (void*)bi_gcd(bi_abs(rn), rd);
  if ((long)(((bi_zeroq(g) == 0) && (bi_cmp(g, bi_un()) != 0)))) {
    n = (void*)bi_texte(bi_div(rn, g));
    d = (void*)bi_texte(bi_div(rd, g));
  }
  if ((long)((d == "1"))) {
    return (void*)vi(n);
  }
  return (void*)((long)(((long)(((long)("r:") + (long)(n))) + (long)("/"))) + (long)(d));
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
  void* a = NULL;
  void* d = NULL;
  void* b = NULL;
  void* c = NULL;
  a = (void*)rat_num(x);
  b = (void*)rat_den(x);
  c = (void*)rat_num(y);
  d = (void*)rat_den(y);
  return (void*)rat_make(bsub(bmul(a, d), bmul(c, b)), bmul(b, d));
  return NULL;
}

void* rat_mul(void* x, void* y) {
  return (void*)rat_make(bmul(rat_num(x), rat_num(y)), bmul(rat_den(x), rat_den(y)));
  return NULL;
}

void* rat_div(void* x, void* y) {
  if ((long)((rat_num(y) == "0"))) {
    return (void*)"r:0/1";
  }
  return (void*)rat_make(bmul(rat_num(x), rat_den(y)), bmul(rat_den(x), rat_num(y)));
  return NULL;
}

void* rat_cmp(void* x, void* y) {
  return (void*)NULL;
  return NULL;
}

void* rat_dec(void* v) {
  return (void*)"";
  return NULL;
}

void* num_at(void* s, void* q) {
  void* m = NULL;
  void* x = NULL;
  void* j = NULL;
  void* n = NULL;
  void* d = NULL;
  void* c = NULL;
  void* fin = NULL;
  void* encore = NULL;
  n = (void*)((Liste*)s)->len;
  fin = (void*)((long)(q) + (long)(8));
  if ((long)((fin > n))) {
    fin = (void*)n;
  }
  x = (void*)NULL;
  m = (void*)((Liste*)x)->len;
  d = (void*)0;
  encore = (void*)1;
  while ((long)(((d < m) && encore))) {
    c = (void*)NULL;
    if ((long)(((c < 48) || (c > 57)))) {
      encore = (void*)0;
    } else {
      d = (void*)((long)(d) + (long)(1));
    }
  }
  if ((long)((d == 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)(((d == m) && (fin < n)))) {
    j = (void*)((long)(q) + (long)(d));
    while ((long)((((j < n) && (0 >= 48)) && (0 <= 57)))) {
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)NULL;
  }
  return (void*)NULL;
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
  void* lst_seq = NULL;
liste_joindre((Liste*)lst_seq, (long)"");
  lst_seq;
  return (void*)NULL;
  return NULL;
}

void* lst_empty(void) {
  return (void*)"";
  return NULL;
}

void* body_off(void* p) {
  void* n = NULL;
  void* i = NULL;
  i = (void*)0;
  n = (void*)((Liste*)p)->len;
  while ((long)((((i < n) && (0 >= 48)) && (0 <= 57)))) {
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(((i < n) && (0 == 35)))) {
    while ((long)(((i < n) && (0 != 124)))) {
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)i;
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
  return (void*)"";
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
  return (void*)lst_len(t);
  return NULL;
}

void* tab_body(void* t) {
  return (void*)lst_body(t);
  return NULL;
}

void* tab_get(void* t, void* k) {
  void* x = NULL;
  void* stop = NULL;
  void* p = NULL;
  void* ln = NULL;
  void* q = NULL;
  void* fin = NULL;
  void* e2 = NULL;
  void* r = NULL;
  void* N = NULL;
  void* dv = NULL;
  void* e = NULL;
  void* lkk = NULL;
  void* n = NULL;
  void* lv = NULL;
  void* avance = NULL;
  void* lk = NULL;
  void* m = NULL;
  void* f = NULL;
  void* d = NULL;
  void* rv = NULL;
  N = (void*)((Liste*)t)->len;
  n = (void*)num_at(t, 2);
  if ((long)((n < 0))) {
    return (void*)"v:";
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
          r = (void*)((long)(((long)(q) + (long)(lkk))) + (long)(1));
          e2 = (void*)r;
          while ((long)((((e2 < m) && (0 >= 48)) && (0 <= 57)))) {
            e2 = (void*)((long)(e2) + (long)(1));
          }
          if ((long)(((e2 < m) && (e2 > r)))) {
            lv = (void*)NULL;
            if ((long)((((long)(((long)(e2) + (long)(1))) + (long)(lv)) <= m))) {
              return (void*)NULL;
            }
          }
          rv = (void*)((long)(p) + (long)(r));
          lv = (void*)num_at(t, rv);
          dv = (void*)((Liste*)NULL)->len;
          return (void*)NULL;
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
      ln = (void*)num_at(t, p);
      if ((long)((ln < 0))) {
        return (void*)"v:";
      }
      q = (void*)((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1));
      if ((long)(((ln == lk) && (0 == k)))) {
        rv = (void*)((long)(((long)(q) + (long)(ln))) + (long)(1));
        lv = (void*)num_at(t, rv);
        dv = (void*)((Liste*)NULL)->len;
        return (void*)NULL;
      }
      lv = (void*)num_at(t, ((long)(((long)(q) + (long)(ln))) + (long)(1)));
      if ((long)((lv < 0))) {
        return (void*)"v:";
      }
      p = (void*)((long)(((long)(((long)(((long)(((long)(((long)(q) + (long)(ln))) + (long)(1))) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lv))) + (long)(1));
    } else {
      p = (void*)((long)(p) + (long)(avance));
    }
  }
  return (void*)"v:";
  return NULL;
}

void* tab_has(void* t, void* k) {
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
  void* t = NULL;
  t = (void*)vtag(v);
  if ((long)((t == "f"))) {
    return (void*)3;
  }
  if ((long)((t == "r"))) {
    return (void*)2;
  }
  if ((long)(((t == "i") || (t == "g")))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* val_promouvoir(void* v, void* rang) {
  return (void*)"";
  return NULL;
}

void* val_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_sub(void* a, void* b) {
  return (void*)"";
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
  void* rn = NULL;
  void* sn = NULL;
  void* en = NULL;
  void* ei = NULL;
  void* negp = NULL;
  void* p = NULL;
  void* ane = NULL;
  void* pn = NULL;
  void* rb = NULL;
  void* ta = NULL;
  void* ra = NULL;
  void* q = NULL;
  void* tb = NULL;
  void* pd = NULL;
  void* sd = NULL;
  void* rd = NULL;
  void* neg = NULL;
  void* ed = NULL;
  ta = (void*)vtag(a);
  tb = (void*)vtag(b);
  if ((long)((ta == "c"))) {
    if ((long)((tb == "i"))) {
      return (void*)cx_pow(a, NULL);
    }
    if ((long)(((tb == "r") || (tb == "f")))) {
      return (void*)cx_pow(a, NULL);
    }
    return (void*)vi("0");
  }
  if ((long)((ta == "q"))) {
    if ((long)((tb == "i"))) {
      ei = (void*)NULL;
      if ((long)((ei < 0))) {
        return (void*)"i:0";
      }
      if ((long)((((long)(ei) % (long)(2)) == 0))) {
        return (void*)vi(bpow(irr_rad(a), ((long)(ei) / (long)(2))));
      }
      return (void*)irr_norm(bpow(irr_rad(a), ei));
    }
    return (void*)"i:0";
  }
  ra = (void*)a;
  rb = (void*)b;
  if ((long)(((ta == "i") || (ta == "g")))) {
    ra = (void*)rat_make(vpay(a), "1");
  } else {
    if ((long)(((ta != "r") && (ta != "f")))) {
      return (void*)vi("0");
    }
  }
  if ((long)(((tb == "i") || (tb == "g")))) {
    rb = (void*)rat_make(vpay(b), "1");
  } else {
    if ((long)(((tb != "r") && (tb != "f")))) {
      return (void*)vi("0");
    }
  }
  en = (void*)rat_num(rb);
  ed = (void*)rat_den(rb);
  if ((long)((ed == "1"))) {
    neg = (void*)0;
    if ((long)(((((Liste*)en)->len > 0) && (0 == "-")))) {
      neg = (void*)1;
      en = (void*)babs(en);
    }
    ane = (void*)NULL;
    pn = (void*)bpow(rat_num(ra), ane);
    pd = (void*)bpow(rat_den(ra), ane);
    if ((long)(neg)) {
      if ((long)((pn == "0"))) {
        NULL;
        NULL;
        return (void*)vi("0");
      }
      return (void*)rat_make(pd, pn);
    }
    return (void*)rat_make(pn, pd);
  }
  q = (void*)NULL;
  p = (void*)NULL;
  negp = (void*)0;
  if ((long)((p < 0))) {
    negp = (void*)1;
    p = (void*)((long)(0) - (long)(p));
  }
  sn = (void*)rat_num(ra);
  sd = (void*)rat_den(ra);
  if ((long)(((((Liste*)sn)->len <= 12) && (((Liste*)sd)->len <= 12)))) {
    rn = (void*)racine_q_exacte(NULL, q);
    rd = (void*)racine_q_exacte(NULL, q);
    if ((long)(((rn >= 0) && (rd > 0)))) {
      pn = (void*)bpow(NULL, p);
      pd = (void*)bpow(NULL, p);
      if ((long)(negp)) {
        return (void*)rat_make(pd, pn);
      }
      return (void*)rat_make(pn, pd);
    }
  }
  NULL;
  NULL;
  return (void*)vi("0");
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
  return (void*)"";
  return NULL;
}

void* cx_div(void* a, void* b) {
  void* pb = NULL;
  void* den = NULL;
  void* pa = NULL;
  void* im = NULL;
  void* re = NULL;
  pa = (void*)cx_parts(a);
  pb = (void*)cx_parts(b);
  den = (void*)rat_add(rat_mul(((Liste*)pb)->data[(long)1], ((Liste*)pb)->data[(long)1]), rat_mul(((Liste*)pb)->data[(long)2], ((Liste*)pb)->data[(long)2]));
  if ((long)(cx_zero(den))) {
    return (void*)vi("0");
  }
  re = (void*)rat_div(rat_add(rat_mul(((Liste*)pa)->data[(long)1], ((Liste*)pb)->data[(long)1]), rat_mul(((Liste*)pa)->data[(long)2], ((Liste*)pb)->data[(long)2])), den);
  im = (void*)rat_div(rat_sub(rat_mul(((Liste*)pa)->data[(long)2], ((Liste*)pb)->data[(long)1]), rat_mul(((Liste*)pa)->data[(long)1], ((Liste*)pb)->data[(long)2])), den);
  return (void*)vc(re, im);
  return NULL;
}

void* cx_neg(void* a) {
  return (void*)"";
  return NULL;
}

void* cx_conj(void* a) {
  void* pa = NULL;
  pa = (void*)cx_parts(a);
  return (void*)vc(((Liste*)pa)->data[(long)1], rat_sub(vi("0"), ((Liste*)pa)->data[(long)2]));
  return NULL;
}

void* cx_pow(void* a, void* e) {
  void* neg = NULL;
  void* n = NULL;
  void* r = NULL;
  void* b = NULL;
  neg = (void*)0;
  n = (void*)e;
  if ((long)((n < 0))) {
    neg = (void*)1;
    n = (void*)((long)(0) - (long)(n));
  }
  r = (void*)vi("1");
  b = (void*)a;
  while ((long)((n > 0))) {
    if ((long)((((long)(n) % (long)(2)) == 1))) {
      r = (void*)cx_mul(r, b);
    }
    b = (void*)cx_mul(b, b);
    n = (void*)((long)(n) / (long)(2));
  }
  if ((long)((neg == 1))) {
    return (void*)cx_div(vi("1"), r);
  }
  return (void*)r;
  return NULL;
}

void* cx_p10(void* k) {
  return (void*)"";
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
  void* pa = NULL;
  void* n = NULL;
  void* S = NULL;
  void* d = NULL;
  void* nd = NULL;
  void* s = NULL;
  void* rac = NULL;
  void* r = NULL;
  pa = (void*)cx_parts(v);
  s = (void*)rat_add(rat_mul(((Liste*)pa)->data[(long)1], ((Liste*)pa)->data[(long)1]), rat_mul(((Liste*)pa)->data[(long)2], ((Liste*)pa)->data[(long)2]));
  n = (void*)babs(rat_num(s));
  d = (void*)rat_den(s);
  nd = (void*)bmul(n, d);
  r = (void*)cx_isqrt(nd);
  if ((long)((bmul(r, r) == nd))) {
    return (void*)cx_flottant(rat_make(r, d));
  }
  S = (void*)cx_p10(18);
  rac = (void*)cx_isqrt(bmul(nd, bmul(S, S)));
  return (void*)cx_flottant(rat_make(rac, bmul(d, S)));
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
  return (void*)0;
  return NULL;
}

void* ent_tronc(void* v) {
  void* t = NULL;
  void* nn = NULL;
  void* w = NULL;
  void* q = NULL;
  void* num = NULL;
  void* p = NULL;
  void* dd = NULL;
  void* i = NULL;
  void* rm = NULL;
  t = (void*)vtag(v);
  p = (void*)vpay(v);
  nn = (void*)"";
  dd = (void*)"1";
  num = (void*)0;
  if ((long)(((t == "r") || (t == "f")))) {
    nn = (void*)rat_num(v);
    dd = (void*)rat_den(v);
    num = (void*)1;
  } else {
    i = (void*)0;
    while ((long)(((i < ((Liste*)p)->len) && (0 != "/")))) {
      i = (void*)((long)(i) + (long)(1));
    }
    if ((long)((i < ((Liste*)p)->len))) {
      nn = (void*)NULL;
      dd = (void*)NULL;
      num = (void*)1;
    } else {
      if ((long)(((t == "s") && est_nombre_decimal(p)))) {
        w = (void*)vf(p);
        nn = (void*)rat_num(w);
        dd = (void*)rat_den(w);
        num = (void*)1;
      }
    }
  }
  if ((long)((!(num)))) {
    return (void*)bnorm(p);
  }
  q = (void*)bdiv(nn, dd);
  rm = (void*)bmod(nn, dd);
  if ((long)((((rm != "0") && (((Liste*)nn)->len > 0)) && (0 == "-")))) {
    q = (void*)badd(q, "1");
  }
  return (void*)q;
  return NULL;
}

void* fact_big(void* n) {
  void* k = NULL;
  void* r = NULL;
  r = (void*)"1";
  k = (void*)2;
  while ((long)((k <= n))) {
    r = (void*)bmul(r, NULL);
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tok_line(void* s) {
  void* buf_parts = NULL;
  void* tok = NULL;
  void* j = NULL;
  void* cs = NULL;
  void* n = NULL;
  void* done = NULL;
  void* ch = NULL;
  void* fin = NULL;
  void* i = NULL;
  void* nx = NULL;
  void* c = NULL;
  n = (void*)((Liste*)s)->len;
  cs = (void*)mc_scan_caracteres(s);
  i = (void*)0;
  while ((long)((i < n))) {
    c = (void*)((Liste*)cs)->data[(long)((long)(i) + (long)(1))];
    if ((long)((((c == " ") || (c == "\\t")) || (c == "\\r")))) {
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)(((c == "(") || (c == ")")))) {
liste_joindre((Liste*)tok, (long)c);
        tok;
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((c == "\\\""))) {
          j = (void*)((long)(i) + (long)(1));
Liste* tmp11 = liste_new(1);
tmp11->data[0] = (long)"";
          buf_parts = (void*)tmp11;
          done = (void*)0;
          while ((long)(((j < n) && (!(done))))) {
            ch = (void*)((Liste*)cs)->data[(long)((long)(j) + (long)(1))];
            if ((long)(((ch == "\\\\") && (((long)(j) + (long)(1)) < n)))) {
              nx = (void*)((Liste*)cs)->data[(long)((long)(j) + (long)(2))];
              if ((long)((nx == "n"))) {
liste_joindre((Liste*)buf_parts, (long)"\\n");
                buf_parts;
              } else {
                if ((long)((nx == "t"))) {
liste_joindre((Liste*)buf_parts, (long)"\\t");
                  buf_parts;
                } else {
                  if ((long)((nx == "r"))) {
liste_joindre((Liste*)buf_parts, (long)"\\r");
                    buf_parts;
                  } else {
liste_joindre((Liste*)buf_parts, (long)nx);
                    buf_parts;
                  }
                }
              }
              j = (void*)((long)(j) + (long)(2));
            } else {
              if ((long)((ch == "\\\""))) {
                done = (void*)1;
                j = (void*)((long)(j) + (long)(1));
              } else {
liste_joindre((Liste*)buf_parts, (long)ch);
                buf_parts;
                j = (void*)((long)(j) + (long)(1));
              }
            }
          }
liste_joindre((Liste*)tok, (long)lsrc_rnat_join(buf_parts, 1, ((Liste*)buf_parts)->len));
          tok;
          i = (void*)j;
        } else {
          j = (void*)i;
          fin = (void*)0;
          while ((long)(((j < n) && (!(fin))))) {
            ch = (void*)((Liste*)cs)->data[(long)((long)(j) + (long)(1))];
            if ((long)(((((((ch == " ") || (ch == "\\t")) || (ch == "\\r")) || (ch == "(")) || (ch == ")")) || (ch == "\\\"")))) {
              fin = (void*)1;
            }
            if ((long)((!(fin)))) {
              j = (void*)((long)(j) + (long)(1));
            }
          }
liste_joindre((Liste*)tok, (long)0);
          tok;
          i = (void*)j;
        }
      }
    }
  }
  return (void*)0;
  return NULL;
}

void* trim(void* s) {
  return (void*)"";
  return NULL;
}

void* parse_noms(void* p, void* tend) {
  return (void*)0;
  return NULL;
}

void* parse_rir(void* txt) {
  void* line = NULL;
  void* fn_pn = NULL;
  void* ptypes = NULL;
  void* line_start = NULL;
  void* p = NULL;
  void* tend = NULL;
  void* pn = NULL;
  void* tok = NULL;
  void* lines = NULL;
  void* glob_nom = NULL;
  void* fn_first = NULL;
  void* en_fn = NULL;
  void* nfn = NULL;
  void* gcount = NULL;
  void* nsl = NULL;
  void* q = NULL;
  void* op_len = NULL;
  void* slot_nom = NULL;
  void* ix = NULL;
  void* soff = NULL;
  void* fn_nops = NULL;
  void* h = NULL;
  void* li = NULL;
  void* fn_nslots = NULL;
  void* fn_soff = NULL;
  void* fn_nom = NULL;
  void* fn_pt = NULL;
  void* isop = NULL;
  void* op_start = NULL;
  lines = (void*)mc_scan_lignes(txt);
  li = (void*)1;
  en_fn = (void*)0;
  nfn = (void*)0;
  nsl = (void*)0;
  pn = (void*)0;
  ptypes = (void*)"";
  soff = (void*)1;
  gcount = (void*)0;
  while ((long)((li < ((Liste*)lines)->len))) {
    line = (void*)trim(((Liste*)lines)->data[(long)li]);
    isop = (void*)0;
    if ((long)((((Liste*)line)->len >= 5))) {
      if ((long)((digits_only(NULL) && (0 == " ")))) {
        isop = (void*)1;
      }
    }
    if ((long)(isop)) {
liste_joindre((Liste*)op_start, (long)((Liste*)tok)->len);
      op_start;
      tok_line(NULL);
liste_joindre((Liste*)op_len, (long)((long)(((Liste*)tok)->len) - (long)(((Liste*)op_start)->data[(long)((long)(((Liste*)op_start)->len) - (long)(1))])));
      op_len;
    } else {
      line_start = (void*)((Liste*)tok)->len;
      tok_line(line);
      tend = (void*)((long)(((Liste*)tok)->len) - (long)(1));
      p = (void*)line_start;
      h = (void*)((Liste*)tok)->data[(long)p];
      if ((long)((h == "fonction"))) {
        if ((long)(en_fn)) {
liste_joindre((Liste*)fn_nops, (long)((long)(((long)(((Liste*)op_start)->len) - (long)(1))) - (long)(((Liste*)fn_first)->data[(long)nfn])));
          fn_nops;
liste_joindre((Liste*)fn_nslots, (long)nsl);
          fn_nslots;
liste_joindre((Liste*)fn_pn, (long)pn);
          fn_pn;
liste_joindre((Liste*)fn_pt, (long)ptypes);
          fn_pt;
        }
        nfn = (void*)((long)(nfn) + (long)(1));
liste_joindre((Liste*)fn_nom, (long)((Liste*)tok)->data[(long)((long)(p) + (long)(1))]);
        fn_nom;
liste_joindre((Liste*)fn_first, (long)((long)(((Liste*)op_start)->len) - (long)(1)));
        fn_first;
liste_joindre((Liste*)fn_soff, (long)((Liste*)slot_nom)->len);
        fn_soff;
        en_fn = (void*)1;
        nsl = (void*)0;
        pn = (void*)0;
        ptypes = (void*)"";
        soff = (void*)((Liste*)slot_nom)->len;
      }
      if ((long)((en_fn && (h == "param")))) {
        pn = (void*)((long)(pn) + (long)(1));
        if ((long)((ptypes != ""))) {
          ptypes = (void*)((long)(ptypes) + (long)(";"));
        }
        ptypes = (void*)((long)(ptypes) + (long)(((Liste*)tok)->data[(long)((long)(p) + (long)(2))]));
      }
      if ((long)((en_fn && (h == "n_slots")))) {
        nsl = (void*)NULL;
      }
      if ((long)((en_fn && (h == "noms")))) {
        q = (void*)parse_noms(p, tend);
      }
      if ((long)((en_fn && (h == "globaux")))) {
        q = (void*)((long)(p) + (long)(1));
        while ((long)((q <= tend))) {
          ix = (void*)NULL;
liste_joindre((Liste*)glob_nom, (long)((Liste*)slot_nom)->data[(long)((long)(soff) + (long)(ix))]);
          glob_nom;
          gcount = (void*)((long)(gcount) + (long)(1));
          q = (void*)((long)(q) + (long)(1));
        }
      }
    }
    li = (void*)((long)(li) + (long)(1));
  }
  if ((long)(en_fn)) {
liste_joindre((Liste*)fn_nops, (long)((long)(((long)(((Liste*)op_start)->len) - (long)(1))) - (long)(((Liste*)fn_first)->data[(long)nfn])));
    fn_nops;
liste_joindre((Liste*)fn_nslots, (long)nsl);
    fn_nslots;
liste_joindre((Liste*)fn_pn, (long)pn);
    fn_pn;
liste_joindre((Liste*)fn_pt, (long)ptypes);
    fn_pt;
  }
  return (void*)0;
  return NULL;
}

void* nfn_index(void* l) {
  return (void*)((long)(((Liste*)l)->len) - (long)(1));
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
  if ((long)(table_cle_existe((Table*)m, (const char*)i))) {
    NULL;
  }
table_inserer((Table*)m, (const char*)i, (long)v);
  m;
  return (void*)m;
  return NULL;
}

void* mem_get(void* m, void* i) {
  return (void*)"";
  return NULL;
}

void* mem_sp(void* m) {
  return (void*)NULL;
  return NULL;
}

void* mem_liste(void* m) {
  void* r = NULL;
  void* n = NULL;
  void* i = NULL;
Liste* tmp12 = liste_new(1);
tmp12->data[0] = (long)"";
  r = (void*)tmp12;
  i = (void*)1;
  n = (void*)mem_sp(m);
  while ((long)((i < n))) {
liste_joindre((Liste*)r, (long)mem_get(m, i));
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* mem_table(void* l) {
Table* tmp13 = table_new();
  return (void*)tmp13;
  return NULL;
}

void* read_var(void* m, void* base, void* fi, void* name) {
  return (void*)"";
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
  void* slot_gidx = NULL;
  void* fn_soff = NULL;
  void* g = NULL;
  g = (void*)((Liste*)slot_gidx)->data[(long)((long)(((Liste*)fn_soff)->data[(long)fi]) + (long)(ix))];
  if ((long)((g > 0))) {
    return (void*)mem_set(m, g, v);
  }
  return (void*)mem_set(m, ((long)(base) + (long)(ix)), v);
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
  void* arity = NULL;
  void* cand = NULL;
  void* op = NULL;
  void* x = NULL;
  void* cx2 = NULL;
  void* bname = NULL;
  void* j = NULL;
  void* v = NULL;
  void* tx = NULL;
  void* codes = NULL;
  void* tok = NULL;
  void* ln = NULL;
  void* tv = NULL;
  void* fi2 = NULL;
  void* cx1 = NULL;
  void* q = NULL;
  void* y = NULL;
  void* r = NULL;
  void* rose_var_vv = NULL;
  void* sel = NULL;
  void* ix = NULL;
  void* q1 = NULL;
  void* q2 = NULL;
  void* h = NULL;
  void* t = NULL;
  void* pr = NULL;
  void* pp = NULL;
  void* guard = NULL;
  void* nn = NULL;
  void* k = NULL;
  void* rv = NULL;
  void* uop = NULL;
  void* sargs = NULL;
  t = (void*)((Liste*)tok)->data[(long)p];
  if ((long)((t == "slot"))) {
    return (void*)rc_rend(((long)(p) + (long)(2)), read_slot(m, base, fi, NULL));
  }
  if ((long)((t == "entier"))) {
    return (void*)rc_rend(((long)(p) + (long)(2)), vi(bnorm(((Liste*)tok)->data[(long)((long)(p) + (long)(1))])));
  }
  if ((long)((t == "flottant"))) {
    return (void*)rc_rend(((long)(p) + (long)(2)), vf(((Liste*)tok)->data[(long)((long)(p) + (long)(1))]));
  }
  if ((long)((t != "("))) {
    ln = (void*)lit_nombre(t);
    if ((long)((ln == 1))) {
      return (void*)rc_rend(((long)(p) + (long)(1)), vi(bnorm(t)));
    }
    if ((long)((ln == 2))) {
      return (void*)rc_rend(((long)(p) + (long)(1)), vf(t));
    }
    return (void*)rc_rend(((long)(p) + (long)(1)), vi("0"));
  }
  h = (void*)((Liste*)tok)->data[(long)((long)(p) + (long)(1))];
  if ((long)((h == "n"))) {
    return (void*)rc_rend(((long)(p) + (long)(4)), vi(bnorm(((Liste*)tok)->data[(long)((long)(p) + (long)(2))])));
  }
  if ((long)((h == "f"))) {
    return (void*)rc_rend(((long)(p) + (long)(4)), vf(((Liste*)tok)->data[(long)((long)(p) + (long)(2))]));
  }
  if ((long)((h == "s"))) {
    return (void*)rc_rend(((long)(p) + (long)(4)), vs(((Liste*)tok)->data[(long)((long)(p) + (long)(2))]));
  }
  if ((long)((h == "c"))) {
    cx1 = (void*)vi(bnorm(((Liste*)tok)->data[(long)((long)(p) + (long)(2))]));
    cx2 = (void*)vi(bnorm(((Liste*)tok)->data[(long)((long)(p) + (long)(3))]));
    return (void*)rc_rend(((long)(p) + (long)(5)), vc(cx1, cx2));
  }
  if ((long)((h == "b"))) {
    if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(2))] == "vraie"))) {
      return (void*)rc_rend(((long)(p) + (long)(4)), vb(1));
    } else {
      return (void*)rc_rend(((long)(p) + (long)(4)), vb(0));
    }
  }
  if ((long)(((h == "fn") || (h == "fonction")))) {
    return (void*)rc_rend(((long)(p) + (long)(4)), ((long)("n:") + (long)(((Liste*)tok)->data[(long)((long)(p) + (long)(2))])));
  }
  if ((long)(((h == "surcharge") || (h == "appel_surcharge")))) {
    bname = (void*)((Liste*)tok)->data[(long)((long)(p) + (long)(2))];
    q = (void*)((long)(p) + (long)(3));
Liste* tmp15 = liste_new(1);
tmp15->data[0] = (long)"";
    sargs = (void*)tmp15;
    codes = (void*)"";
    guard = (void*)0;
    while ((long)((((q < ((Liste*)tok)->len) && (((Liste*)tok)->data[(long)q] != ")")) && (guard < 100000)))) {
      q = (void*)eval_expr(q, m, base, fi);
      // Assignation ignorée (conflit avec fonction): vv
liste_joindre((Liste*)sargs, (long)vv);
      sargs;
      tv = (void*)vtag(vv);
      if ((long)((tv == "n"))) {
        codes = (void*)((long)(codes) + (long)("n"));
      } else {
        codes = (void*)((long)(codes) + (long)(0));
      }
      guard = (void*)((long)(guard) + (long)(1));
    }
    arity = (void*)((long)(((Liste*)sargs)->len) - (long)(1));
    cand = (void*)((long)(((long)(bname) + (long)("@"))) + (long)(0));
    sel = (void*)"";
    fi2 = (void*)find_fn(((long)(((long)(cand) + (long)("@"))) + (long)(codes)));
    if ((long)((fi2 > 0))) {
      sel = (void*)((long)(((long)(cand) + (long)("@"))) + (long)(codes));
    }
    if ((long)((sel == ""))) {
      fi2 = (void*)find_fn(cand);
      if ((long)((fi2 > 0))) {
        sel = (void*)cand;
      }
    }
    if ((long)((sel == ""))) {
      sel = (void*)bname;
    }
    pr = (void*)call_fn(m, sel, sargs);
    return (void*)rc_rend(((long)(q) + (long)(1)), ((Liste*)pr)->data[(long)1]);
  }
  if ((long)((h == "v"))) {
    rv = (void*)read_var(m, base, fi, ((Liste*)tok)->data[(long)((long)(p) + (long)(2))]);
    if ((long)(((vtag(rv) == "v") && (((Liste*)vpay(rv))->len == 0)))) {
      if ((long)((find_fn(((Liste*)tok)->data[(long)((long)(p) + (long)(2))]) > 0))) {
        return (void*)rc_rend(((long)(p) + (long)(4)), ((long)("n:") + (long)(((Liste*)tok)->data[(long)((long)(p) + (long)(2))])));
      }
    }
    return (void*)rc_rend(((long)(p) + (long)(4)), rv);
  }
  if ((long)(((h == "bin") || (h == "binaire")))) {
    op = (void*)((Liste*)tok)->data[(long)((long)(p) + (long)(2))];
    if ((long)(((((Liste*)tok)->data[(long)((long)(p) + (long)(3))] == "slot") && (((Liste*)tok)->data[(long)((long)(p) + (long)(7))] == ")")))) {
      x = (void*)read_slot(m, base, fi, NULL);
      if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(5))] == "slot"))) {
        y = (void*)read_slot(m, base, fi, NULL);
        return (void*)rc_rend(((long)(p) + (long)(8)), val_bin(op, x, y));
      }
      if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(5))] == "entier"))) {
        y = (void*)vi(bnorm(((Liste*)tok)->data[(long)((long)(p) + (long)(6))]));
        return (void*)rc_rend(((long)(p) + (long)(8)), val_bin(op, x, y));
      }
      if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(5))] == "v"))) {
        y = (void*)read_var(m, base, fi, ((Liste*)tok)->data[(long)((long)(p) + (long)(6))]);
        return (void*)rc_rend(((long)(p) + (long)(8)), val_bin(op, x, y));
      }
    }
    if ((long)((((((Liste*)tok)->data[(long)((long)(p) + (long)(3))] == "entier") && (((Liste*)tok)->data[(long)((long)(p) + (long)(5))] == "slot")) && (((Liste*)tok)->data[(long)((long)(p) + (long)(7))] == ")")))) {
      x = (void*)vi(bnorm(((Liste*)tok)->data[(long)((long)(p) + (long)(4))]));
      y = (void*)read_slot(m, base, fi, NULL);
      return (void*)rc_rend(((long)(p) + (long)(8)), val_bin(op, x, y));
    }
    q1 = (void*)eval_expr(((long)(p) + (long)(3)), m, base, fi);
    x = (void*)rc_val();
    q2 = (void*)eval_expr(q1, m, base, fi);
    y = (void*)rc_val();
    return (void*)rc_rend(((long)(q2) + (long)(1)), val_bin(op, x, y));
  }
  if ((long)((((((h == "neg") || (h == "non")) || (h == "uni")) || (h == "fact")) || (h == "term")))) {
    pp = (void*)((long)(p) + (long)(2));
    uop = (void*)"";
    if ((long)((h == "uni"))) {
      uop = (void*)((Liste*)tok)->data[(long)((long)(p) + (long)(2))];
      pp = (void*)((long)(p) + (long)(3));
    }
    q1 = (void*)eval_expr(pp, m, base, fi);
    x = (void*)rc_val();
    v = (void*)x;
    if ((long)((((h == "neg") || (uop == "-")) || (uop == "neg")))) {
      v = (void*)val_neg(x);
    }
    if ((long)(((h == "non") || (uop == "non")))) {
      v = (void*)vb((!(val_truth(x))));
    }
    if ((long)((h == "fact"))) {
      v = (void*)vi(fact_big(NULL));
    }
    if ((long)((h == "term"))) {
      nn = (void*)NULL;
      v = (void*)vi(bdiv(bmul(NULL, NULL), "2"));
    }
    return (void*)rc_rend(((long)(q1) + (long)(1)), v);
  }
  if ((long)((h == "mfact"))) {
    k = (void*)NULL;
    q1 = (void*)eval_expr(((long)(p) + (long)(3)), m, base, fi);
    x = (void*)rc_val();
    nn = (void*)NULL;
    r = (void*)"1";
    j = (void*)nn;
    while ((long)((j > 0))) {
      r = (void*)bmul(r, NULL);
      j = (void*)((long)(j) - (long)(k));
    }
    return (void*)rc_rend(((long)(q1) + (long)(1)), vi(r));
  }
  if ((long)((h == "idx"))) {
    q1 = (void*)eval_expr(((long)(p) + (long)(2)), m, base, fi);
    x = (void*)rc_val();
    q2 = (void*)eval_expr(q1, m, base, fi);
    y = (void*)rc_val();
    tx = (void*)vtag(x);
    v = (void*)"v:";
    if ((long)((tx == "s"))) {
      ix = (void*)NULL;
      0;
      v = (void*)vs(NULL);
    }
  }
  if ((long)((tx == "l"))) {
    v = (void*)lst_get(x, NULL);
  }
  if ((long)((tx == "t"))) {
    v = (void*)tab_get(x, val_str(y));
  }
  return (void*)rc_rend(((long)(q2) + (long)(1)), v);
  return NULL;
}

void* pack_ret(void* v, void* m) {
Liste* tmp16 = liste_new(1);
tmp16->data[0] = (long)"";
  return (void*)tmp16;
  return NULL;
}

void* unpack_mem(void* p) {
Liste* tmp17 = liste_new(1);
tmp17->data[0] = (long)"";
  return (void*)tmp17;
  return NULL;
}

void* rev_enc(void* l) {
  void* v = NULL;
  void* r = NULL;
  void* i = NULL;
  r = (void*)((long)(0) + (long)(";"));
  i = (void*)1;
  while ((long)((i < ((Liste*)l)->len))) {
    v = (void*)NULL;
    r = (void*)((long)(((long)(((long)(r) + (long)(0))) + (long)(":"))) + (long)(v));
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rev_dec(void* s) {
Liste* tmp18 = liste_new(1);
tmp18->data[0] = (long)"";
  return (void*)tmp18;
  return NULL;
}

void* rev_pousse_txt(void* pile, void* v) {
  return (void*)"";
  return NULL;
}

void* rev_depile_txt(void* pile) {
  void* k = NULL;
  void* v = NULL;
  void* q = NULL;
  void* n = NULL;
  void* p = NULL;
  void* d = NULL;
  void* len = NULL;
  void* r = NULL;
Liste* tmp19 = liste_new(1);
tmp19->data[0] = (long)"";
  r = (void*)tmp19;
  if ((long)((((Liste*)pile)->len == 0))) {
liste_joindre((Liste*)r, (long)"");
    r;
liste_joindre((Liste*)r, (long)"");
    r;
    return (void*)r;
  }
  n = (void*)0;
  p = (void*)0;
  while ((long)(((p < ((Liste*)pile)->len) && (0 != "|")))) {
    p = (void*)((long)(p) + (long)(1));
  }
  n = (void*)NULL;
  if ((long)((n < 1))) {
liste_joindre((Liste*)r, (long)"");
    r;
liste_joindre((Liste*)r, (long)"");
    r;
    return (void*)r;
  }
  q = (void*)((long)(p) + (long)(1));
  k = (void*)0;
  while ((long)(((long)((k < n)) - (long)(1)))) {
    d = (void*)q;
    while ((long)(((d < ((Liste*)pile)->len) && (0 != ":")))) {
      d = (void*)((long)(d) + (long)(1));
    }
    len = (void*)NULL;
    q = (void*)((long)(((long)(d) + (long)(1))) + (long)(len));
    k = (void*)((long)(k) + (long)(1));
  }
  d = (void*)q;
  while ((long)(((d < ((Liste*)pile)->len) && (0 != ":")))) {
    d = (void*)((long)(d) + (long)(1));
  }
  len = (void*)NULL;
  v = (void*)NULL;
liste_joindre((Liste*)r, (long)v);
  r;
liste_joindre((Liste*)r, (long)((long)(((long)(0) + (long)("|"))) + (long)(0)));
  r;
  return (void*)r;
  return NULL;
}

void* rev_premiere_txt(void* pile) {
  void* cur = NULL;
  void* v = NULL;
  void* rr = NULL;
  cur = (void*)pile;
  v = (void*)"";
  while ((long)((rev_taille_txt(cur) > 0))) {
    rr = (void*)rev_depile_txt(cur);
    v = (void*)((Liste*)rr)->data[(long)1];
    cur = (void*)((Liste*)rr)->data[(long)2];
  }
  return (void*)v;
  return NULL;
}

void* rev_taille_txt(void* pile) {
  void* p = NULL;
  p = (void*)0;
  while ((long)(((p < ((Liste*)pile)->len) && (0 != "|")))) {
    p = (void*)((long)(p) + (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* rev_encoder(void* m, void* fs) {
  return (void*)((long)(((long)(((long)("REV1|") + (long)(rev_enc(m)))) + (long)("|"))) + (long)(rev_enc(fs)));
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
Liste* tmp23 = liste_new(1);
tmp23->data[0] = (long)"";
  return (void*)tmp23;
  return NULL;
}

void* rev_restaure_fichiers(void* s, void* noms) {
  return (void*)0;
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
  void* r = NULL;
  void* p = NULL;
  void* d = NULL;
  void* garde = NULL;
Liste* tmp24 = liste_new(1);
tmp24->data[0] = (long)"";
  r = (void*)tmp24;
  p = (void*)mc_scan_pos(txt, motif, 0);
  garde = (void*)0;
  while ((long)(((p >= 0) && (garde < 256)))) {
    d = (void*)((long)(p) + (long)(((Liste*)motif)->len));
    while ((long)(((d < ((Liste*)txt)->len) && (0 != "\\\"")))) {
      d = (void*)((long)(d) + (long)(1));
    }
liste_joindre((Liste*)r, (long)0);
    r;
    p = (void*)mc_scan_pos(txt, motif, ((long)(d) + (long)(1)));
    garde = (void*)((long)(garde) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rev_token_est(void* toks, void* nom) {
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
  void* reseau = NULL;
  void* io = NULL;
  void* j = NULL;
  void* toks = NULL;
  void* p = NULL;
  void* chemins = NULL;
  void* i = NULL;
  void* alea = NULL;
  void* horloge = NULL;
  toks = (void*)mc_tokens_du(src);
Liste* tmp25 = liste_new(8);
tmp25->data[0] = (long)"";
tmp25->data[1] = (long)"temps";
tmp25->data[2] = (long)"millisecondes";
tmp25->data[3] = (long)"ms";
tmp25->data[4] = (long)"time";
tmp25->data[5] = (long)"duree";
tmp25->data[6] = (long)"horloge";
tmp25->data[7] = (long)"maintenant";
  horloge = (void*)tmp25;
Liste* tmp26 = liste_new(7);
tmp26->data[0] = (long)"";
tmp26->data[1] = (long)"graine";
tmp26->data[2] = (long)"hasard";
tmp26->data[3] = (long)"prng";
tmp26->data[4] = (long)"graine_systeme";
tmp26->data[5] = (long)"remplir_hasard";
tmp26->data[6] = (long)"remplir_hasard_philox";
  alea = (void*)tmp26;
Liste* tmp27 = liste_new(20);
tmp27->data[0] = (long)"";
tmp27->data[1] = (long)"socket";
tmp27->data[2] = (long)"http";
tmp27->data[3] = (long)"http_get";
tmp27->data[4] = (long)"http_post";
tmp27->data[5] = (long)"url";
tmp27->data[6] = (long)"fetch";
tmp27->data[7] = (long)"curl";
tmp27->data[8] = (long)"telecharger";
tmp27->data[9] = (long)"envoyer";
tmp27->data[10] = (long)"recevoir";
tmp27->data[11] = (long)"connecter";
tmp27->data[12] = (long)"reseau";
tmp27->data[13] = (long)"réseau";
tmp27->data[14] = (long)"requete";
tmp27->data[15] = (long)"requête";
tmp27->data[16] = (long)"dns";
tmp27->data[17] = (long)"ping";
tmp27->data[18] = (long)"ecrire_reseau";
tmp27->data[19] = (long)"lire_reseau";
  reseau = (void*)tmp27;
Liste* tmp28 = liste_new(6);
tmp28->data[0] = (long)"";
tmp28->data[1] = (long)"lire_texte";
tmp28->data[2] = (long)"ecrire_texte";
tmp28->data[3] = (long)"ecrire_bytes";
tmp28->data[4] = (long)"ecrire_binaire";
tmp28->data[5] = (long)"lire_octets";
  io = (void*)tmp28;
  i = (void*)1;
  while ((long)((i < ((Liste*)horloge)->len))) {
    if ((long)(rev_token_est(toks, ((Liste*)horloge)->data[(long)i]))) {
      return (void*)((long)(((long)("horloge : ") + (long)(((Liste*)horloge)->data[(long)i]))) + (long)("() lit une source extérieure non reproductible"));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  i = (void*)1;
  while ((long)((i < ((Liste*)alea)->len))) {
    if ((long)(rev_token_est(toks, ((Liste*)alea)->data[(long)i]))) {
      return (void*)((long)(((long)("aléa matériel : ") + (long)(((Liste*)alea)->data[(long)i]))) + (long)("() utilise une entropie externe non reproductible"));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  i = (void*)1;
  while ((long)((i < ((Liste*)reseau)->len))) {
    if ((long)(rev_token_est(toks, ((Liste*)reseau)->data[(long)i]))) {
      return (void*)((long)(((long)("réseau : ") + (long)(((Liste*)reseau)->data[(long)i]))) + (long)("() est une E/S externe non journalisable"));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(rev_token_est(toks, "quitter"))) {
    return (void*)"sortie anticipée irréversible : quitter()";
  }
  if ((long)(rev_token_est(toks, "afficher_erreur"))) {
    return (void*)"sortie stderr irréversible : afficher_erreur()";
  }
  if ((long)((rev_token_est(toks, "importer") && (mc_scan_pos(src, "reversible.rose", 0) < 0)))) {
    return (void*)"importer : source externe non journalisée";
  }
  if ((long)((mc_scan_pos(toks, " << ", 0) >= 0))) {
    return (void*)"saisie clavier irréversible : << (entrée externe)";
  }
  i = (void*)1;
  while ((long)((i < ((Liste*)io)->len))) {
    chemins = (void*)rev_extraire_chaines(rir, ((long)(((long)("(app ") + (long)(((Liste*)io)->data[(long)i]))) + (long)(" (s \\\"")));
    j = (void*)1;
    while ((long)((j < ((Liste*)chemins)->len))) {
      p = (void*)((Liste*)chemins)->data[(long)j];
      if ((long)(((0 != "/dev/") && (!(rev_est_suivi(p, fichiers)))))) {
        return (void*)((long)(((long)(((long)(((long)(((long)(((long)("I/O externe non suivie : ") + (long)(((Liste*)io)->data[(long)i]))) + (long)("(\\\""))) + (long)(p))) + (long)("\\\") — déclarez rev_suivre(\\\""))) + (long)(p))) + (long)("\\\")"));
      }
      j = (void*)((long)(j) + (long)(1));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)"";
  return NULL;
}

void* inv_tag(void* v) {
  return (void*)"";
  return NULL;
}

void* inv_pay(void* v) {
  void* p = NULL;
  p = (void*)0;
  while ((long)(((p < ((Liste*)v)->len) && (0 != ":")))) {
    p = (void*)((long)(p) + (long)(1));
  }
  if ((long)((p < ((Liste*)v)->len))) {
    return (void*)NULL;
  }
  return (void*)"";
  return NULL;
}

void* inv_ent(void* n) {
  return (void*)((long)("i:") + (long)(0));
  return NULL;
}

void* inv_chaine(void* s) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* inv_liste_vide(void) {
  return (void*)"l:0|";
  return NULL;
}

void* inv_liste_longueur(void* l) {
  return (void*)0;
  return NULL;
}

void* inv_liste_corps(void* l) {
  return (void*)lst_body(l);
  return NULL;
}

void* inv_liste_items(void* l) {
  void* j = NULL;
  void* r = NULL;
  void* p = NULL;
  void* ln = NULL;
  void* garde = NULL;
  void* b = NULL;
Liste* tmp29 = liste_new(1);
tmp29->data[0] = (long)"";
  r = (void*)tmp29;
  b = (void*)inv_liste_corps(l);
  p = (void*)0;
  garde = (void*)0;
  while ((long)(((p < ((Liste*)b)->len) && (garde < 100000)))) {
    j = (void*)p;
    while ((long)(((j < ((Liste*)b)->len) && (0 != ":")))) {
      j = (void*)((long)(j) + (long)(1));
    }
    ln = (void*)NULL;
liste_joindre((Liste*)r, (long)0);
    r;
    p = (void*)((long)(((long)(j) + (long)(2))) + (long)(ln));
    garde = (void*)((long)(garde) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* inv_liste_depuis(void* items) {
  void* parts = NULL;
  void* k = NULL;
Liste* tmp30 = liste_new(1);
tmp30->data[0] = (long)((long)(((long)("l:") + (long)(0))) + (long)("|"));
  parts = (void*)tmp30;
  k = (void*)1;
  while ((long)((k < ((Liste*)items)->len))) {
liste_joindre((Liste*)parts, (long)((long)(((long)(((long)(0) + (long)(":"))) + (long)(((Liste*)items)->data[(long)k]))) + (long)("|")));
    parts;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)lsrc_rnat_join(parts, 1, ((Liste*)parts)->len);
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
  return (void*)((long)(((long)(((long)("A|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ(ancien)));
  return NULL;
}

void* inv_code_add(void* ix, void* k) {
  return (void*)((long)(((long)(((long)("P|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ(k)));
  return NULL;
}

void* inv_code_sub(void* ix, void* k) {
  return (void*)"";
  return NULL;
}

void* inv_code_joindre(void* ix) {
  return (void*)((long)(((long)(((long)("J|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ("")));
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
  void* j = NULL;
  void* p = NULL;
  void* champ1 = NULL;
  void* champ2 = NULL;
  void* r = NULL;
Liste* tmp31 = liste_new(1);
tmp31->data[0] = (long)"";
  r = (void*)tmp31;
  p = (void*)0;
  j = (void*)p;
  while ((long)(((j < ((Liste*)c)->len) && (0 != "|")))) {
    j = (void*)((long)(j) + (long)(1));
  }
liste_joindre((Liste*)r, (long)0);
  r;
  p = (void*)((long)(j) + (long)(1));
  champ1 = (void*)inv_lire_champ_prefixe(c, p);
liste_joindre((Liste*)r, (long)((Liste*)champ1)->data[(long)2]);
  r;
  p = (void*)NULL;
  if ((long)(((p < ((Liste*)c)->len) && (0 == "|")))) {
    p = (void*)((long)(p) + (long)(1));
  }
  champ2 = (void*)inv_lire_champ_prefixe(c, p);
liste_joindre((Liste*)r, (long)((Liste*)champ2)->data[(long)2]);
  r;
  return (void*)r;
  return NULL;
}

void* inv_lire_champ_prefixe(void* s, void* p) {
Liste* tmp32 = liste_new(1);
tmp32->data[0] = (long)"";
  return (void*)tmp32;
  return NULL;
}

void* inv_trace(void) {
  void* r = NULL;
Liste* tmp33 = liste_new(1);
tmp33->data[0] = (long)"";
  r = (void*)tmp33;
  return (void*)r;
  return NULL;
}

void* inv_ajouter(void* t, void* c) {
Liste* tmp34 = liste_new(1);
tmp34->data[0] = (long)"";
  return (void*)tmp34;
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
Liste* tmp35 = liste_new(1);
tmp35->data[0] = (long)"";
  return (void*)tmp35;
  return NULL;
}

void* inv_boucle(void* corps, void* n) {
Liste* tmp36 = liste_new(1);
tmp36->data[0] = (long)"";
  return (void*)tmp36;
  return NULL;
}

void* inv_si(void* cond, void* etat) {
  return (void*)"";
  return NULL;
}

void* inv_lset(void* m, void* i, void* v) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp37 = liste_new(1);
tmp37->data[0] = (long)"";
  r = (void*)tmp37;
  k = (void*)1;
  while ((long)((k < ((Liste*)m)->len))) {
    if ((long)((k == i))) {
liste_joindre((Liste*)r, (long)v);
      r;
    } else {
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)k]);
      r;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* inv_est_dans(void* l, void* v) {
  return (void*)0;
  return NULL;
}

void* inv_appliquer_code(void* m, void* c) {
Liste* tmp38 = liste_new(1);
tmp38->data[0] = (long)"";
  return (void*)tmp38;
  return NULL;
}

void* a0(void* s) {
  if ((long)(inv_est_entier(s))) {
    return (void*)NULL;
  }
  return (void*)0;
  return NULL;
}

void* inv_position_valeur(void* s) {
Liste* tmp39 = liste_new(1);
tmp39->data[0] = (long)"";
  return (void*)tmp39;
  return NULL;
}

void* inv_executer(void* m, void* t) {
Liste* tmp40 = liste_new(1);
tmp40->data[0] = (long)"";
  return (void*)tmp40;
  return NULL;
}

void* inv_canonique(void* m, void* fs, void* noms) {
  return (void*)"";
  return NULL;
}

void* inv_refuser(void* cause) {
  NULL;
  NULL;
  return (void*)3;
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
  return (void*)"";
  return NULL;
}

void* tmp_trace(void* v0) {
  void* l = NULL;
Liste* tmp41 = liste_new(1);
tmp41->data[0] = (long)"";
  l = (void*)tmp41;
liste_joindre((Liste*)l, (long)0);
  l;
  return (void*)rev_enc(l);
  return NULL;
}

void* tmp_noter(void* chrono, void* v) {
  void* l = NULL;
  l = (void*)rev_dec(chrono);
liste_joindre((Liste*)l, (long)0);
  l;
  return (void*)rev_enc(l);
  return NULL;
}

void* tmp_longueur(void* chrono) {
  return (void*)((long)(((Liste*)rev_dec(chrono))->len) - (long)(1));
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
  return (void*)rev_pousse_txt(pile, tmp_snapshot(v));
  return NULL;
}

void* tmp_etat_journal(void* pile, void* pas) {
  return (void*)"";
  return NULL;
}

void* tmp_variable(void* nom, void* v0) {
Liste* tmp42 = liste_new(1);
tmp42->data[0] = (long)"";
  return (void*)tmp42;
  return NULL;
}

void* tmp_changements(void* variable) {
  return (void*)((long)(tmp_longueur(((Liste*)variable)->data[(long)3])) - (long)(1));
  return NULL;
}

void* tmp_valeur_courante(void* variable) {
  return (void*)"";
  return NULL;
}

void* tmp_changer(void* variable, void* nv, void* code) {
Liste* tmp43 = liste_new(1);
tmp43->data[0] = (long)"";
  return (void*)tmp43;
  return NULL;
}

void* tmp_changer_delta(void* variable, void* slot, void* delta) {
Liste* tmp44 = liste_new(1);
tmp44->data[0] = (long)"";
  return (void*)tmp44;
  return NULL;
}

void* tmp_chrono_depuis_deltas(void* inv, void* ancre) {
  return (void*)"";
  return NULL;
}

void* tmp_accord(void* variable, void* pas) {
  void* t = NULL;
  void* j = NULL;
  void* n = NULL;
  n = (void*)tmp_changements(variable);
  if ((long)(((pas < 1) || (pas > n)))) {
    return (void*)0;
  }
  t = (void*)inv_etat_a(((Liste*)variable)->data[(long)3], ((long)(n) - (long)(pas)));
  j = (void*)tmp_etat_journal(((Liste*)variable)->data[(long)2], pas);
  return (void*)(t == j);
  return NULL;
}

void* rev_etat(void* variable, void* pas) {
  void* t = NULL;
  void* j = NULL;
  void* n = NULL;
  n = (void*)tmp_changements(variable);
  if ((long)(((pas < 1) || (pas > n)))) {
    return (void*)"";
  }
  t = (void*)inv_etat_a(((Liste*)variable)->data[(long)3], ((long)(n) - (long)(pas)));
  j = (void*)tmp_etat_journal(((Liste*)variable)->data[(long)2], pas);
  if ((long)((t != j))) {
    return (void*)"";
  }
  return (void*)t;
  return NULL;
}

void* inv_historique(void* variable) {
Liste* tmp45 = liste_new(1);
tmp45->data[0] = (long)"";
  return (void*)tmp45;
  return NULL;
}

void* inv_est_avant(void* chrono, void* index, void* variable, void* valeur) {
  return (void*)0;
  return NULL;
}

void* exec_fn(void* m0, void* base, void* fi) {
Liste* tmp46 = liste_new(1);
tmp46->data[0] = (long)"";
  return (void*)tmp46;
  return NULL;
}

void* calculer_purete(void) {
Liste* tmp47 = liste_new(1);
tmp47->data[0] = (long)0;
  return (void*)tmp47;
  return NULL;
}

void* tok_eg(void* p, void* s) {
  return (void*)0;
  return NULL;
}

void* detecter_fib(void* fi) {
  void* fn_pn = NULL;
  void* glob_nom = NULL;
  void* fn_first = NULL;
  void* slot_nom = NULL;
  void* tok = NULL;
  void* fn_nslots = NULL;
  void* fn_soff = NULL;
  void* q = NULL;
  void* fn_nom = NULL;
  void* p = NULL;
  void* nom = NULL;
  void* fn_nops = NULL;
  void* first = NULL;
  void* param = NULL;
  void* op_len = NULL;
  void* h = NULL;
  void* op_start = NULL;
  if ((long)(((fi < 1) || (fi >= ((Liste*)fn_nom)->len)))) {
    return (void*)0;
  }
  if ((long)((((((Liste*)fn_pn)->data[(long)fi] != 1) || (((Liste*)fn_nslots)->data[(long)fi] != 1)) || (((Liste*)fn_nops)->data[(long)fi] != 3)))) {
    return (void*)0;
  }
  if ((long)((((Liste*)glob_nom)->len != 1))) {
    return (void*)0;
  }
  first = (void*)((long)(((Liste*)fn_first)->data[(long)fi]) + (long)(1));
  if ((long)((((long)(first) + (long)(2)) >= ((Liste*)op_start)->len))) {
    return (void*)0;
  }
  if ((long)((((((Liste*)op_len)->data[(long)first] != 10) || (((Liste*)op_len)->data[(long)((long)(first) + (long)(1))] != 3)) || (((Liste*)op_len)->data[(long)((long)(first) + (long)(2))] != 37)))) {
    return (void*)0;
  }
  p = (void*)((Liste*)op_start)->data[(long)first];
  if ((long)((((long)((((Liste*)op_start)->data[(long)((long)(first) + (long)(1))] != p)) + (long)(10)) || ((long)((((Liste*)op_start)->data[(long)((long)(first) + (long)(2))] != p)) + (long)(13))))) {
    return (void*)0;
  }
  h = (void*)((long)(p) - (long)(12));
  if ((long)((h < 1))) {
    return (void*)0;
  }
  nom = (void*)((Liste*)fn_nom)->data[(long)fi];
  param = (void*)((Liste*)slot_nom)->data[(long)((Liste*)fn_soff)->data[(long)fi]];
  q = (void*)((long)(p) + (long)(13));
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
  if ((long)((((Liste*)tok)->data[(long)p] != "saut_si_faux_abstrait"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(1))] != "2"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(2))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(3))] != "bin"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(4))] != "<"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(5))] != "slot"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(6))] != "0"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(7))] != "entier"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(8))] != "2"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(9))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(10))] != "retour_abstrait"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(11))] != "slot"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(p) + (long)(12))] != "0"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(0))] != "retour"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(1))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(2))] != "bin"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(3))] != "+"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(4))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(5))] != "app"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(6))] != nom))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(7))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(8))] != "bin"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(9))] != "-"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(10))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(11))] != "v"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(12))] != param))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(13))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(14))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(15))] != "n"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(16))] != "1"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(17))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(18))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(19))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(20))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(21))] != "app"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(22))] != nom))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(23))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(24))] != "bin"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(25))] != "-"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(26))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(27))] != "v"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(28))] != param))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(29))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(30))] != "("))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(31))] != "n"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(32))] != "2"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(33))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(34))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(35))] != ")"))) {
    return (void*)0;
  }
  if ((long)((((Liste*)tok)->data[(long)((long)(q) + (long)(36))] != ")"))) {
    return (void*)0;
  }
  return (void*)1;
  return NULL;
}

void* calculer_fib(void) {
Liste* tmp48 = liste_new(1);
tmp48->data[0] = (long)0;
  return (void*)tmp48;
  return NULL;
}

void* cache_key_of(void* name, void* args) {
  return (void*)"";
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
Liste* tmp49 = liste_new(1);
tmp49->data[0] = (long)"";
  return (void*)tmp49;
  return NULL;
}

void* detecter_acc(void* fi) {
  return (void*)0;
  return NULL;
}

void* calculer_acc(void) {
  void* fn_nom = NULL;
  void* r = NULL;
  void* i = NULL;
Liste* tmp50 = liste_new(1);
tmp50->data[0] = (long)0;
  r = (void*)tmp50;
  i = (void*)1;
  while ((long)((i < ((Liste*)fn_nom)->len))) {
liste_joindre((Liste*)r, (long)detecter_acc(i));
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* call_fn(void* m, void* name, void* args) {
Liste* tmp51 = liste_new(1);
tmp51->data[0] = (long)"";
  return (void*)tmp51;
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
  return (void*)7;
  return NULL;
}

void* v_vide(void) {
Liste* tmp52 = liste_new(1);
tmp52->data[0] = (long)0;
  return (void*)tmp52;
  return NULL;
}

void* v_ent(void* n) {
Liste* tmp53 = liste_new(1);
tmp53->data[0] = (long)0;
  return (void*)tmp53;
  return NULL;
}

void* v_boo(void* b) {
Liste* tmp54 = liste_new(1);
tmp54->data[0] = (long)0;
  return (void*)tmp54;
  return NULL;
}

void* v_ch(void* s) {
Liste* tmp55 = liste_new(1);
tmp55->data[0] = (long)0;
  return (void*)tmp55;
  return NULL;
}

void* v_liste(void) {
Liste* tmp56 = liste_new(1);
tmp56->data[0] = (long)0;
  return (void*)tmp56;
  return NULL;
}

void* v_table(void) {
Liste* tmp57 = liste_new(1);
tmp57->data[0] = (long)0;
  return (void*)tmp57;
  return NULL;
}

void* v_bigz(void* signe, void* cnt, void* digits) {
Liste* tmp58 = liste_new(1);
tmp58->data[0] = (long)0;
  return (void*)tmp58;
  return NULL;
}

void* v_err(void* code) {
Liste* tmp59 = liste_new(1);
tmp59->data[0] = (long)0;
  return (void*)tmp59;
  return NULL;
}

void* v_tag(void* v) {
  return (void*)0;
  return NULL;
}

void* v_est(void* v, void* t) {
  void* r = NULL;
  r = (void*)0;
  if ((long)((((Liste*)v)->data[(long)0] == 0))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* v_ent_val(void* v) {
  if ((long)((((Liste*)v)->data[(long)0] == 1))) {
    return (void*)((Liste*)v)->data[(long)1];
  }
  if ((long)((((Liste*)v)->data[(long)0] == 2))) {
    return (void*)((Liste*)v)->data[(long)1];
  }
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
  return (void*)0;
  return NULL;
}

void* v_ch_car(void* v, void* k) {
  return (void*)"";
  return NULL;
}

void* v_liste_idx(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(1) + (long)(0))];
  return NULL;
}

void* v_big_signe(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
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
  return (void*)0;
  return NULL;
}

void* v_tab_val(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* bz_depuis_entier(void* n) {
Liste* tmp60 = liste_new(1);
tmp60->data[0] = (long)0;
  return (void*)tmp60;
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
  return (void*)9;
  return NULL;
}

void* vt_cpl(void) {
  return (void*)10;
  return NULL;
}

void* vt_irr(void) {
  return (void*)0;
  return NULL;
}

void* vt_tabav(void) {
  return (void*)0;
  return NULL;
}

void* vt_rope(void) {
  return (void*)13;
  return NULL;
}

void* vt_lstav(void) {
  return (void*)0;
  return NULL;
}

void* tv_copier(void* v, void* debut, void* cnt) {
Liste* tmp61 = liste_new(1);
tmp61->data[0] = (long)0;
  return (void*)tmp61;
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
Liste* tmp62 = liste_new(1);
tmp62->data[0] = (long)0;
  return (void*)tmp62;
  return NULL;
}

void* v_flt_ch(void* s) {
Liste* tmp63 = liste_new(1);
tmp63->data[0] = (long)0;
  return (void*)tmp63;
  return NULL;
}

void* tv_flt_depuis_entier(void* n) {
Liste* tmp64 = liste_new(1);
tmp64->data[0] = (long)0;
  return (void*)tmp64;
  return NULL;
}

void* v_flt_ent(void* n) {
Liste* tmp65 = liste_new(1);
tmp65->data[0] = (long)0;
  return (void*)tmp65;
  return NULL;
}

void* tv_flt_signe(void* v) {
  return (void*)0;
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
  return (void*)((Liste*)v)->data[(long)((long)(4) + (long)(0))];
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
  return (void*)0;
  return NULL;
}

void* tv_flt_neg(void* v) {
  void* d = NULL;
  void* k = NULL;
  void* s = NULL;
  s = (void*)((Liste*)v)->data[(long)1];
  if ((long)((s == 0))) {
    s = (void*)0;
  } else {
    s = (void*)((long)(0) - (long)(s));
  }
Liste* tmp66 = liste_new(1);
tmp66->data[0] = (long)0;
  d = (void*)tmp66;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)3]))) {
liste_joindre((Liste*)d, (long)((Liste*)v)->data[(long)((long)(4) + (long)(k))]);
    d;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)v_flt(s, ((Liste*)v)->data[(long)2], ((Liste*)v)->data[(long)3], d);
  return NULL;
}

void* tv_flt_inverser(void* d, void* cnt) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp67 = liste_new(1);
tmp67->data[0] = (long)0;
  r = (void*)tmp67;
  k = (void*)((long)(0) - (long)(1));
  while ((long)((k >= 0))) {
liste_joindre((Liste*)r, (long)((Liste*)d)->data[(long)((long)(1) + (long)(k))]);
    r;
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_flt_add(void* a, void* b) {
Liste* tmp68 = liste_new(1);
tmp68->data[0] = (long)0;
  return (void*)tmp68;
  return NULL;
}

void* tv_flt_mul(void* a, void* b) {
Liste* tmp69 = liste_new(1);
tmp69->data[0] = (long)0;
  return (void*)tmp69;
  return NULL;
}

void* tv_flt_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* v_rat(void* n, void* d) {
Liste* tmp70 = liste_new(1);
tmp70->data[0] = (long)0;
  return (void*)tmp70;
  return NULL;
}

void* tv_rat_num(void* v) {
Liste* tmp71 = liste_new(1);
tmp71->data[0] = (long)0;
  return (void*)tmp71;
  return NULL;
}

void* tv_rat_den(void* v) {
Liste* tmp72 = liste_new(1);
tmp72->data[0] = (long)0;
  return (void*)tmp72;
  return NULL;
}

void* tv_rat_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_rat_brut(void* v) {
  void* den = NULL;
  void* n = NULL;
  void* num = NULL;
  void* d = NULL;
  void* nc = NULL;
  num = (void*)tv_rat_num(NULL);
  den = (void*)tv_rat_den(NULL);
  nc = (void*)((Liste*)num)->data[(long)2];
  if ((long)((nc > 12))) {
    return (void*)((long)(((long)(bz_texte(num)) + (long)("/"))) + (long)(bz_texte(den)));
  }
  n = (void*)bz_vers_entier(num);
  d = (void*)bz_vers_entier(den);
  if ((long)((((n == 0) || (d == 1)) || (d == ((long)(0) - (long)(1)))))) {
    return (void*)NULL;
  }
  return (void*)((long)(((long)(0) + (long)("/"))) + (long)(0));
  return NULL;
}

void* tv_rat_add(void* a, void* b) {
Liste* tmp73 = liste_new(1);
tmp73->data[0] = (long)0;
  return (void*)tmp73;
  return NULL;
}

void* tv_rat_mul(void* a, void* b) {
Liste* tmp74 = liste_new(1);
tmp74->data[0] = (long)0;
  return (void*)tmp74;
  return NULL;
}

void* v_cpl(void* re, void* im) {
Liste* tmp75 = liste_new(1);
tmp75->data[0] = (long)0;
  return (void*)tmp75;
  return NULL;
}

void* tv_cpl_re(void* v) {
  return (void*)tv_copier(NULL, 2, ((Liste*)v)->data[(long)1]);
  return NULL;
}

void* tv_cpl_im(void* v) {
Liste* tmp76 = liste_new(1);
tmp76->data[0] = (long)0;
  return (void*)tmp76;
  return NULL;
}

void* tv_cpl_conj(void* v) {
Liste* tmp77 = liste_new(1);
tmp77->data[0] = (long)0;
  return (void*)tmp77;
  return NULL;
}

void* tv_cpl_mul(void* a, void* b) {
Liste* tmp78 = liste_new(1);
tmp78->data[0] = (long)0;
  return (void*)tmp78;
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
Liste* tmp79 = liste_new(1);
tmp79->data[0] = (long)0;
  return (void*)tmp79;
  return NULL;
}

void* tv_irr_signe(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_irr_cnt(void* v) {
  return (void*)((Liste*)v)->data[(long)2];
  return NULL;
}

void* tv_irr_chiffre(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_irr_radicande(void* v) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp80 = liste_new(3);
tmp80->data[0] = (long)6;
tmp80->data[1] = (long)((Liste*)v)->data[(long)1];
tmp80->data[2] = (long)((Liste*)v)->data[(long)2];
  r = (void*)tmp80;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)2]))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(3) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  void* r = NULL;
Liste* tmp81 = liste_new(2);
tmp81->data[0] = (long)12;
tmp81->data[1] = (long)0;
  r = (void*)tmp81;
  return (void*)r;
  return NULL;
}

void* tv_tabav_cnt(void* v) {
  return (void*)((Liste*)v)->data[(long)1];
  return NULL;
}

void* tv_tabav_off(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_tabav_cle(void* v, void* k) {
Liste* tmp82 = liste_new(1);
tmp82->data[0] = (long)0;
  return (void*)tmp82;
  return NULL;
}

void* tv_tabav_val(void* v, void* k) {
  void* o = NULL;
  void* kl = NULL;
  o = (void*)tv_tabav_off(NULL, NULL);
  kl = (void*)((Liste*)v)->data[(long)o];
  return (void*)tv_copier(NULL, ((long)(((long)(o) + (long)(2))) + (long)(kl)), ((Liste*)v)->data[(long)((long)(((long)(o) + (long)(1))) + (long)(kl))]);
  return NULL;
}

void* tv_tabav_ajouter(void* t, void* cle, void* val) {
  void* k = NULL;
  void* r = NULL;
Liste* tmp83 = liste_new(2);
tmp83->data[0] = (long)12;
tmp83->data[1] = (long)((long)(((Liste*)t)->data[(long)1]) + (long)(1));
  r = (void*)tmp83;
  k = (void*)0;
  while ((long)(((long)((k < ((Liste*)NULL)->len)) - (long)(2)))) {
liste_joindre((Liste*)r, (long)((Liste*)t)->data[(long)((long)(2) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)r, (long)((Liste*)NULL)->len);
  r;
  k = (void*)0;
  while ((long)((k < ((Liste*)NULL)->len))) {
liste_joindre((Liste*)r, (long)((Liste*)cle)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)r, (long)((Liste*)NULL)->len);
  r;
  k = (void*)0;
  while ((long)((k < ((Liste*)NULL)->len))) {
liste_joindre((Liste*)r, (long)((Liste*)val)->data[(long)k]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_tabav_inserer(void* t, void* cle, void* val) {
Liste* tmp84 = liste_new(1);
tmp84->data[0] = (long)0;
  return (void*)tmp84;
  return NULL;
}

void* tv_tabav_idx(void* t, void* cle) {
Liste* tmp85 = liste_new(1);
tmp85->data[0] = (long)0;
  return (void*)tmp85;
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
  return (void*)0;
  return NULL;
}

void* tv_lstav_off(void* v, void* k) {
  return (void*)0;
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
  void* j = NULL;
  void* n = NULL;
  void* o = NULL;
  void* s = NULL;
  void* cnt = NULL;
  s = (void*)"[";
  cnt = (void*)((Liste*)v)->data[(long)1];
  j = (void*)0;
  while ((long)((j < cnt))) {
    if ((long)((j > 0))) {
      s = (void*)((long)(s) + (long)(", "));
    }
    o = (void*)tv_lstav_off(NULL, j);
    n = (void*)((Liste*)v)->data[(long)o];
    s = (void*)((long)(s) + (long)(tv_valeur_texte(tv_copier(NULL, ((long)(o) + (long)(1)), n))));
    j = (void*)((long)(j) + (long)(1));
  }
  s = (void*)((long)(s) + (long)("]"));
  return (void*)s;
  return NULL;
}

void* tv_valeur_texte_brut(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_valeur_texte(void* v) {
  void* t = NULL;
  void* k = NULL;
  void* n = NULL;
  void* s = NULL;
  t = (void*)((Liste*)v)->data[(long)0];
  if ((long)((t == 0))) {
    return (void*)"";
  }
  if ((long)((t == 1))) {
    return (void*)NULL;
  }
  if ((long)((t == 2))) {
    if ((long)((((Liste*)v)->data[(long)1] != 0))) {
      return (void*)"vrai";
    }
    return (void*)"faux";
  }
  if ((long)((t == 3))) {
    s = (void*)"";
    k = (void*)0;
    while ((long)(((long)((k < ((Liste*)NULL)->len)) - (long)(1)))) {
      s = (void*)((long)(s) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    return (void*)s;
  }
  if ((long)((t == 4))) {
    s = (void*)"[";
    k = (void*)0;
    while ((long)(((long)((k < ((Liste*)NULL)->len)) - (long)(1)))) {
      if ((long)((k > 0))) {
        s = (void*)((long)(s) + (long)(", "));
      }
      s = (void*)((long)(s) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    s = (void*)((long)(s) + (long)("]"));
    return (void*)s;
  }
  if ((long)((t == 5))) {
    s = (void*)"[";
    n = (void*)((long)(((long)(((Liste*)NULL)->len) - (long)(1))) / (long)(2));
    k = (void*)0;
    while ((long)((k < n))) {
      if ((long)((k > 0))) {
        s = (void*)((long)(s) + (long)(", "));
      }
      s = (void*)((long)(((long)(((long)(s) + (long)(0))) + (long)(" => "))) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    s = (void*)((long)(s) + (long)("]"));
    return (void*)s;
  }
  if ((long)((t == 6))) {
    return (void*)bz_texte(NULL);
  }
  if ((long)((t == 7))) {
    return (void*)((long)(((long)("erreur(") + (long)(0))) + (long)(")"));
  }
  if ((long)((t == 8))) {
    return (void*)tv_flt_texte(NULL);
  }
  if ((long)((t == 9))) {
    return (void*)tv_rat_texte(NULL);
  }
  if ((long)((t == 10))) {
    return (void*)tv_cpl_texte(NULL);
  }
  if ((long)((t == 11))) {
    return (void*)tv_irr_texte(NULL);
  }
  if ((long)((t == 12))) {
    return (void*)tv_tabav_texte(NULL);
  }
  if ((long)((t == 13))) {
    return (void*)tv_rope_texte(NULL);
  }
  if ((long)((t == 14))) {
    return (void*)tv_lstav_texte(NULL);
  }
  return (void*)"";
  return NULL;
}

void* o_ent(void* n) {
  void* r = NULL;
Liste* tmp91 = liste_new(2);
tmp91->data[0] = (long)1;
tmp91->data[1] = (long)NULL;
  r = (void*)tmp91;
  return (void*)r;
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
Liste* tmp94 = liste_new(1);
tmp94->data[0] = (long)0;
  return (void*)tmp94;
  return NULL;
}

void* o_long(void* v) {
  return (void*)0;
  return NULL;
}

void* o_chcode(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(1) + (long)(0))];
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
  return (void*)0;
  return NULL;
}

void* o_tabval(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* o_bzdep(void* n) {
  void* k = NULL;
  void* x = NULL;
  void* y = NULL;
  void* s = NULL;
  void* cnt = NULL;
  void* r = NULL;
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
Liste* tmp95 = liste_new(3);
tmp95->data[0] = (long)6;
tmp95->data[1] = (long)s;
tmp95->data[2] = (long)cnt;
  r = (void*)tmp95;
  k = (void*)0;
  y = (void*)x;
  while ((long)((k < cnt))) {
liste_joindre((Liste*)r, (long)((long)(y) % (long)(10)));
    r;
    y = (void*)((long)(y) / (long)(10));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* o_bzvers(void* v) {
  return (void*)0;
  return NULL;
}

void* o_bztexte(void* v) {
  void* k = NULL;
  void* debute = NULL;
  void* d = NULL;
  void* s = NULL;
  void* cnt = NULL;
  cnt = (void*)((Liste*)v)->data[(long)2];
  s = (void*)"";
  k = (void*)((long)(cnt) - (long)(1));
  debute = (void*)0;
  while ((long)((k >= 0))) {
    d = (void*)((Liste*)v)->data[(long)((long)(3) + (long)(k))];
    if ((long)(((debute == 1) || (d > 0)))) {
      s = (void*)((long)(s) + (long)(0));
      debute = (void*)1;
    }
    k = (void*)((long)(k) - (long)(1));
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
  return (void*)0;
  return NULL;
}

void* bz_add_pos(void* a, void* b) {
Liste* tmp99 = liste_new(1);
tmp99->data[0] = (long)0;
  return (void*)tmp99;
  return NULL;
}

void* bz_sub_pos(void* a, void* b) {
Liste* tmp100 = liste_new(1);
tmp100->data[0] = (long)0;
  return (void*)tmp100;
  return NULL;
}

void* bz_add(void* a, void* b) {
Liste* tmp101 = liste_new(1);
tmp101->data[0] = (long)0;
  return (void*)tmp101;
  return NULL;
}

void* bz_neg(void* a) {
Liste* tmp102 = liste_new(1);
tmp102->data[0] = (long)0;
  return (void*)tmp102;
  return NULL;
}

void* bz_zeroq(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_odd(void* v) {
  void* r = NULL;
  r = (void*)0;
  if ((long)((((long)(((Liste*)v)->data[(long)3]) % (long)(2)) == 1))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* bz_div2(void* v) {
Liste* tmp103 = liste_new(1);
tmp103->data[0] = (long)0;
  return (void*)tmp103;
  return NULL;
}

void* bz_mul(void* a, void* b) {
Liste* tmp104 = liste_new(1);
tmp104->data[0] = (long)0;
  return (void*)tmp104;
  return NULL;
}

void* bz_div_small(void* v, void* d) {
Liste* tmp105 = liste_new(1);
tmp105->data[0] = (long)0;
  return (void*)tmp105;
  return NULL;
}

void* bz_rest_small(void* v, void* d) {
  return (void*)0;
  return NULL;
}

void* op_add(void* a, void* b) {
Liste* tmp106 = liste_new(1);
tmp106->data[0] = (long)0;
  return (void*)tmp106;
  return NULL;
}

void* op_sub(void* a, void* b) {
Liste* tmp107 = liste_new(1);
tmp107->data[0] = (long)0;
  return (void*)tmp107;
  return NULL;
}

void* bz_neg_si_besoin(void* v) {
  void* r = NULL;
  r = (void*)NULL;
  if ((long)((((Liste*)v)->data[(long)0] == 1))) {
    r = (void*)bz_neg(o_bzdep(((Liste*)v)->data[(long)1]));
  }
  if ((long)((((Liste*)v)->data[(long)0] == 6))) {
    r = (void*)bz_neg(NULL);
  }
  return (void*)r;
  return NULL;
}

void* op_mul(void* a, void* b) {
Liste* tmp108 = liste_new(1);
tmp108->data[0] = (long)0;
  return (void*)tmp108;
  return NULL;
}

void* op_div(void* a, void* b) {
Liste* tmp109 = liste_new(1);
tmp109->data[0] = (long)0;
  return (void*)tmp109;
  return NULL;
}

void* op_mod(void* a, void* b) {
Liste* tmp110 = liste_new(1);
tmp110->data[0] = (long)0;
  return (void*)tmp110;
  return NULL;
}

void* op_neg(void* a) {
  void* r = NULL;
  void* x = NULL;
  r = (void*)o_err(6);
  if ((long)((((Liste*)a)->data[(long)0] == 1))) {
    x = (void*)((Liste*)a)->data[(long)1];
    if ((long)(((x >= ((long)(0) - (long)(1000000000))) && (x <= 1000000000)))) {
      r = (void*)o_ent(((long)(0) - (long)(x)));
    } else {
      r = (void*)bz_neg(o_bzdep(x));
    }
  }
  if ((long)((((Liste*)a)->data[(long)0] == 6))) {
    r = (void*)bz_neg(NULL);
  }
  return (void*)r;
  return NULL;
}

void* op_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* op_eq(void* a, void* b) {
Liste* tmp111 = liste_new(1);
tmp111->data[0] = (long)0;
  return (void*)tmp111;
  return NULL;
}

void* op_pow(void* a, void* e) {
  void* exp = NULL;
  void* base = NULL;
  void* r = NULL;
  base = (void*)NULL;
  exp = (void*)NULL;
  r = (void*)o_ent(1);
  while ((long)((exp > 0))) {
    if ((long)((((long)(exp) % (long)(2)) == 1))) {
      r = (void*)op_mul(r, base);
    }
    base = (void*)op_mul(base, base);
    exp = (void*)((long)(exp) / (long)(2));
  }
  return (void*)r;
  return NULL;
}

void* op_ch_longueur(void* s) {
Liste* tmp112 = liste_new(1);
tmp112->data[0] = (long)0;
  return (void*)tmp112;
  return NULL;
}

void* op_ch_joint(void* a, void* b) {
  void* k = NULL;
  void* r = NULL;
  void* s = NULL;
  s = (void*)"";
  k = (void*)0;
  while ((long)((k < o_long(NULL)))) {
    s = (void*)((long)(s) + (long)(0));
    k = (void*)((long)(k) + (long)(1));
  }
  k = (void*)0;
  while ((long)((k < o_long(NULL)))) {
    s = (void*)((long)(s) + (long)(0));
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)o_ch(s);
  return (void*)r;
  return NULL;
}

void* op_ch_idx(void* s, void* k) {
  void* r = NULL;
  void* c = NULL;
  c = (void*)"";
  if ((long)(((0 >= 0) && (0 < o_long(NULL))))) {
    c = (void*)NULL;
  }
  r = (void*)o_ch(c);
  return (void*)r;
  return NULL;
}

void* op_ch_contient(void* s, void* ch) {
  void* k = NULL;
  void* ok = NULL;
  void* trouve = NULL;
  void* m = NULL;
  void* j = NULL;
  void* n = NULL;
  void* r = NULL;
  trouve = (void*)0;
  k = (void*)0;
  n = (void*)o_long(NULL);
  m = (void*)o_long(NULL);
  while ((long)(((((long)(k) + (long)(m)) <= n) && (trouve == 0)))) {
    ok = (void*)1;
    j = (void*)0;
    while ((long)((j < m))) {
      if ((long)((o_chcode(NULL, ((long)(k) + (long)(j))) != o_chcode(NULL, j)))) {
        ok = (void*)0;
      }
      j = (void*)((long)(j) + (long)(1));
    }
    if ((long)((ok == 1))) {
      trouve = (void*)1;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)o_boo(trouve);
  return (void*)r;
  return NULL;
}

void* op_lst_longueur(void* l) {
Liste* tmp113 = liste_new(1);
tmp113->data[0] = (long)0;
  return (void*)tmp113;
  return NULL;
}

void* op_lst_joindre(void* l, void* x) {
Liste* tmp114 = liste_new(1);
tmp114->data[0] = (long)0;
  return (void*)tmp114;
  return NULL;
}

void* op_lst_idx(void* l, void* k) {
Liste* tmp115 = liste_new(1);
tmp115->data[0] = (long)0;
  return (void*)tmp115;
  return NULL;
}

void* op_tab_inserer(void* t, void* cle, void* val) {
Liste* tmp116 = liste_new(1);
tmp116->data[0] = (long)0;
  return (void*)tmp116;
  return NULL;
}

void* op_tab_cle_existe(void* t, void* cle) {
Liste* tmp117 = liste_new(1);
tmp117->data[0] = (long)0;
  return (void*)tmp117;
  return NULL;
}

void* op_tab_idx(void* t, void* cle) {
Liste* tmp118 = liste_new(1);
tmp118->data[0] = (long)0;
  return (void*)tmp118;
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
  return (void*)0;
  return NULL;
}

void* bi_lim_coef(void) {
  return (void*)0;
  return NULL;
}

void* bi_normalise(void* signe, void* tmp) {
Liste* tmp119 = liste_new(1);
tmp119->data[0] = (long)0;
  return (void*)tmp119;
  return NULL;
}

void* bi_zero(void) {
Liste* tmp120 = liste_new(1);
tmp120->data[0] = (long)0;
  return (void*)tmp120;
  return NULL;
}

void* bi_un(void) {
Liste* tmp121 = liste_new(1);
tmp121->data[0] = (long)0;
  return (void*)tmp121;
  return NULL;
}

void* bi_depuis_entier(void* n) {
Liste* tmp122 = liste_new(1);
tmp122->data[0] = (long)0;
  return (void*)tmp122;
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
  return (void*)0;
  return NULL;
}

void* bi_parse_bloc(void* s) {
  return (void*)0;
  return NULL;
}

void* bi_depuis_chaine(void* s) {
Liste* tmp123 = liste_new(1);
tmp123->data[0] = (long)0;
  return (void*)tmp123;
  return NULL;
}

void* bi_zeroq(void* v) {
  void* r = NULL;
  r = (void*)0;
  if ((long)(((((Liste*)v)->data[(long)1] == 1) && (((Liste*)v)->data[(long)2] == 0)))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* bi_cmp_pos(void* a, void* b) {
  void* k = NULL;
  void* x = NULL;
  void* na = NULL;
  void* y = NULL;
  void* r = NULL;
  void* nb = NULL;
  na = (void*)((Liste*)a)->data[(long)1];
  nb = (void*)((Liste*)b)->data[(long)1];
  r = (void*)0;
  if ((long)((na > nb))) {
    r = (void*)1;
  }
  if ((long)((na < nb))) {
    r = (void*)((long)(0) - (long)(1));
  }
  k = (void*)((long)(na) - (long)(1));
  while ((long)(((k >= 0) && (r == 0)))) {
    x = (void*)((Liste*)a)->data[(long)((long)(2) + (long)(k))];
    y = (void*)0;
    if ((long)((k < nb))) {
      y = (void*)((Liste*)b)->data[(long)((long)(2) + (long)(k))];
    }
    if ((long)((x > y))) {
      r = (void*)1;
    }
    if ((long)((x < y))) {
      r = (void*)((long)(0) - (long)(1));
    }
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* bi_abs(void* v) {
Liste* tmp124 = liste_new(1);
tmp124->data[0] = (long)0;
  return (void*)tmp124;
  return NULL;
}

void* bi_avec_signe(void* v, void* s) {
Liste* tmp125 = liste_new(1);
tmp125->data[0] = (long)0;
  return (void*)tmp125;
  return NULL;
}

void* bi_neg(void* v) {
  void* r = NULL;
  void* s = NULL;
  s = (void*)((long)(0) - (long)(1));
  if ((long)((((Liste*)v)->data[(long)0] < 0))) {
    s = (void*)0;
  }
  r = (void*)bi_avec_signe(NULL, s);
  return (void*)r;
  return NULL;
}

void* bi_add_pos(void* a, void* b) {
  void* k = NULL;
  void* x = NULL;
  void* na = NULL;
  void* n = NULL;
  void* carry = NULL;
  void* y = NULL;
  void* s = NULL;
  void* tmp = NULL;
  void* r = NULL;
  void* nb = NULL;
  na = (void*)((Liste*)a)->data[(long)1];
  nb = (void*)((Liste*)b)->data[(long)1];
  n = (void*)na;
  if ((long)((nb > n))) {
    n = (void*)nb;
  }
Liste* tmp126 = liste_new(1);
tmp126->data[0] = (long)0;
  tmp = (void*)tmp126;
  carry = (void*)0;
  k = (void*)0;
  while ((long)(((k < n) || (carry > 0)))) {
    x = (void*)0;
    y = (void*)0;
    if ((long)((k < na))) {
      x = (void*)((Liste*)a)->data[(long)((long)(2) + (long)(k))];
    }
    if ((long)((k < nb))) {
      y = (void*)((Liste*)b)->data[(long)((long)(2) + (long)(k))];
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

void* bi_sub_pos(void* a, void* b) {
Liste* tmp127 = liste_new(1);
tmp127->data[0] = (long)0;
  return (void*)tmp127;
  return NULL;
}

void* bi_add(void* a, void* b) {
  void* sb = NULL;
  void* sa = NULL;
  void* s = NULL;
  void* sg = NULL;
  void* tmp = NULL;
  void* bb = NULL;
  void* r = NULL;
  void* aa = NULL;
  void* c = NULL;
  sa = (void*)((Liste*)a)->data[(long)0];
  sb = (void*)((Liste*)b)->data[(long)0];
  aa = (void*)bi_abs(NULL);
  bb = (void*)bi_abs(NULL);
  if ((long)((sa == sb))) {
    s = (void*)bi_add_pos(aa, bb);
    r = (void*)bi_avec_signe(s, sa);
    return (void*)r;
  }
  c = (void*)bi_cmp_pos(aa, bb);
  if ((long)((c == 0))) {
    return (void*)bi_zero();
  }
  tmp = (void*)bi_zero();
  if ((long)((c > 0))) {
    tmp = (void*)bi_sub_pos(aa, bb);
  }
  if ((long)((c < 0))) {
    tmp = (void*)bi_sub_pos(bb, aa);
  }
  sg = (void*)sa;
  if ((long)((c < 0))) {
    sg = (void*)sb;
  }
  r = (void*)bi_avec_signe(tmp, sg);
  return (void*)r;
  return NULL;
}

void* bi_sub(void* a, void* b) {
Liste* tmp128 = liste_new(1);
tmp128->data[0] = (long)0;
  return (void*)tmp128;
  return NULL;
}

void* bi_add_shift(void* a, void* b, void* decal) {
Liste* tmp129 = liste_new(1);
tmp129->data[0] = (long)0;
  return (void*)tmp129;
  return NULL;
}

void* bi_decale(void* a, void* decal) {
Liste* tmp130 = liste_new(1);
tmp130->data[0] = (long)0;
  return (void*)tmp130;
  return NULL;
}

void* bi_mul_small(void* a, void* q) {
Liste* tmp131 = liste_new(1);
tmp131->data[0] = (long)0;
  return (void*)tmp131;
  return NULL;
}

void* bi_mul_ecole(void* a, void* b) {
Liste* tmp132 = liste_new(1);
tmp132->data[0] = (long)0;
  return (void*)tmp132;
  return NULL;
}

void* bi_bas(void* a, void* m) {
Liste* tmp133 = liste_new(1);
tmp133->data[0] = (long)0;
  return (void*)tmp133;
  return NULL;
}

void* bi_haut(void* a, void* m) {
Liste* tmp134 = liste_new(1);
tmp134->data[0] = (long)0;
  return (void*)tmp134;
  return NULL;
}

void* bi_mul_karatsuba(void* a, void* b) {
Liste* tmp135 = liste_new(1);
tmp135->data[0] = (long)0;
  return (void*)tmp135;
  return NULL;
}

void* bi_mul(void* a, void* b) {
  void* r = NULL;
  void* sg = NULL;
  void* p = NULL;
  p = (void*)bi_mul_karatsuba(bi_abs(NULL), bi_abs(NULL));
  sg = (void*)0;
  if ((long)((((Liste*)a)->data[(long)0] != ((Liste*)b)->data[(long)0]))) {
    sg = (void*)((long)(0) - (long)(1));
  }
  r = (void*)bi_avec_signe(p, sg);
  return (void*)r;
  return NULL;
}

void* bi_tmp_rev(void* tmp) {
Liste* tmp136 = liste_new(1);
tmp136->data[0] = (long)0;
  return (void*)tmp136;
  return NULL;
}

void* bi_div_small_pos(void* a, void* d) {
  void* k = NULL;
  void* cur = NULL;
  void* rest = NULL;
  void* tmp = NULL;
  void* r = NULL;
Liste* tmp137 = liste_new(1);
tmp137->data[0] = (long)0;
  tmp = (void*)tmp137;
  rest = (void*)0;
  k = (void*)((long)(((Liste*)a)->data[(long)1]) - (long)(1));
  while ((long)((k >= 0))) {
    cur = (void*)((long)(((long)(rest) * (long)(100000000))) + (long)(((Liste*)a)->data[(long)((long)(2) + (long)(k))]));
liste_joindre((Liste*)tmp, (long)((long)(cur) / (long)(0)));
    tmp;
    rest = (void*)((long)(cur) % (long)(0));
    k = (void*)((long)(k) - (long)(1));
  }
  r = (void*)bi_tmp_rev(tmp);
  return (void*)r;
  return NULL;
}

void* bi_rest_small(void* a, void* d) {
  void* k = NULL;
  void* rest = NULL;
  void* cur = NULL;
  rest = (void*)0;
  k = (void*)((long)(((Liste*)a)->data[(long)1]) - (long)(1));
  while ((long)((k >= 0))) {
    cur = (void*)((long)(((long)(rest) * (long)(100000000))) + (long)(((Liste*)a)->data[(long)((long)(2) + (long)(k))]));
    rest = (void*)((long)(cur) % (long)(0));
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)rest;
  return NULL;
}

void* bi_flat(void* q, void* r) {
Liste* tmp138 = liste_new(1);
tmp138->data[0] = (long)0;
  return (void*)tmp138;
  return NULL;
}

void* bi_flat_q(void* f) {
  void* k = NULL;
  void* r = NULL;
  void* n = NULL;
  n = (void*)((Liste*)f)->data[(long)0];
Liste* tmp139 = liste_new(2);
tmp139->data[0] = (long)0;
tmp139->data[1] = (long)n;
  r = (void*)tmp139;
  k = (void*)0;
  while ((long)((k < n))) {
liste_joindre((Liste*)r, (long)((Liste*)f)->data[(long)((long)(1) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_flat_r(void* f) {
Liste* tmp140 = liste_new(1);
tmp140->data[0] = (long)0;
  return (void*)tmp140;
  return NULL;
}

void* bi_divmod_pos(void* a, void* b) {
Liste* tmp141 = liste_new(1);
tmp141->data[0] = (long)0;
  return (void*)tmp141;
  return NULL;
}

void* bi_div_pos(void* a, void* b) {
Liste* tmp142 = liste_new(1);
tmp142->data[0] = (long)0;
  return (void*)tmp142;
  return NULL;
}

void* bi_mod_pos(void* a, void* b) {
Liste* tmp143 = liste_new(1);
tmp143->data[0] = (long)0;
  return (void*)tmp143;
  return NULL;
}

void* bi_div(void* a, void* b) {
Liste* tmp144 = liste_new(1);
tmp144->data[0] = (long)0;
  return (void*)tmp144;
  return NULL;
}

void* bi_mod(void* a, void* b) {
Liste* tmp145 = liste_new(1);
tmp145->data[0] = (long)0;
  return (void*)tmp145;
  return NULL;
}

void* bi_pow_binaire(void* a, void* e) {
Liste* tmp146 = liste_new(1);
tmp146->data[0] = (long)0;
  return (void*)tmp146;
  return NULL;
}

void* bi_tab_get(void* tab, void* d) {
  void* k = NULL;
  void* pos = NULL;
  void* j = NULL;
  void* sg = NULL;
  void* cnt = NULL;
  void* r = NULL;
  pos = (void*)1;
  k = (void*)0;
  while ((long)((k < d))) {
    cnt = (void*)((Liste*)tab)->data[(long)((long)(pos) + (long)(1))];
    pos = (void*)((long)(((long)(pos) + (long)(2))) + (long)(cnt));
    k = (void*)((long)(k) + (long)(1));
  }
  sg = (void*)((Liste*)tab)->data[(long)pos];
  cnt = (void*)((Liste*)tab)->data[(long)((long)(pos) + (long)(1))];
Liste* tmp147 = liste_new(2);
tmp147->data[0] = (long)sg;
tmp147->data[1] = (long)cnt;
  r = (void*)tmp147;
  j = (void*)0;
  while ((long)((j < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)tab)->data[(long)((long)(((long)(pos) + (long)(2))) + (long)(j))]);
    r;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_tab_ajoute(void* tab, void* v) {
Liste* tmp148 = liste_new(1);
tmp148->data[0] = (long)0;
  return (void*)tmp148;
  return NULL;
}

void* bi_pow(void* a, void* e) {
Liste* tmp149 = liste_new(1);
tmp149->data[0] = (long)0;
  return (void*)tmp149;
  return NULL;
}

void* bi_gcd_euclide(void* a, void* b) {
Liste* tmp150 = liste_new(1);
tmp150->data[0] = (long)0;
  return (void*)tmp150;
  return NULL;
}

void* bi_top(void* a, void* k) {
Liste* tmp151 = liste_new(1);
tmp151->data[0] = (long)0;
  return (void*)tmp151;
  return NULL;
}

void* bi_comb_big(void* ca, void* a, void* cb, void* b) {
Liste* tmp152 = liste_new(1);
tmp152->data[0] = (long)0;
  return (void*)tmp152;
  return NULL;
}

void* bi_gcd(void* a, void* b) {
Liste* tmp153 = liste_new(1);
tmp153->data[0] = (long)0;
  return (void*)tmp153;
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
  return (void*)3;
  return NULL;
}

void* gc_c_queue(void) {
  return (void*)4;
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
  return (void*)0;
  return NULL;
}

void* gc_c_pic(void) {
  return (void*)0;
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
  return (void*)11;
  return NULL;
}

void* gc_c_fresh(void) {
  return (void*)0;
  return NULL;
}

void* gc_nouveau(void) {
  void* m = NULL;
  void* pl = NULL;
  void* ar = NULL;
Table* tmp154 = table_new();
  m = (void*)tmp154;
Table* tmp155 = table_new();
  ar = (void*)tmp155;
Table* tmp156 = table_new();
  pl = (void*)tmp156;
table_inserer((Table*)m, (const char*)gc_c_arena(), (long)ar);
  m;
table_inserer((Table*)m, (const char*)gc_c_libre(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_pool(), (long)pl);
  m;
table_inserer((Table*)m, (const char*)gc_c_tete(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_queue(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_alloc(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_libere(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_reuse(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_pic(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_vivants(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_save(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_restore(), (long)0);
  m;
table_inserer((Table*)m, (const char*)gc_c_fresh(), (long)0);
  m;
  return (void*)m;
  return NULL;
}

void* gc_arena(void* m) {
  return NULL;
}

void* gc_pool(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_pool()];
  return NULL;
}

void* gc_libre(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_libre()];
  return NULL;
}

void* gc_tete(void* m) {
  return NULL;
}

void* gc_queue(void* m) {
  return NULL;
}

void* gc_set(void* m, void* cle, void* valeur) {
  NULL;
table_inserer((Table*)m, (const char*)cle, (long)valeur);
  m;
  return (void*)0;
  return NULL;
}

void* gc_allouer(void* m, void* valeur) {
  void* vivants = NULL;
  void* queue = NULL;
  void* reuse = NULL;
  void* index = NULL;
  void* tete = NULL;
  tete = (void*)((Liste*)m)->data[(long)gc_c_tete()];
  queue = (void*)((Liste*)m)->data[(long)gc_c_queue()];
  index = (void*)0;
  reuse = (void*)0;
  if ((long)((tete != queue))) {
    index = (void*)((Liste*)m)->data[(long)gc_c_pool()];
Liste* tmp157 = liste_new(1);
tmp157->data[0] = (long)tete;
    tmp157;
    reuse = (void*)1;
    gc_set(m, gc_c_tete(), ((long)(tete) + (long)(1)));
    gc_set(m, gc_c_reuse(), ((long)(((Liste*)m)->data[(long)gc_c_reuse()]) + (long)(1)));
  } else {
    index = (void*)((Liste*)m)->data[(long)gc_c_libre()];
    gc_set(m, gc_c_libre(), ((long)(index) + (long)(1)));
    gc_set(m, gc_c_fresh(), ((long)(((Liste*)m)->data[(long)gc_c_fresh()]) + (long)(1)));
  }
  gc_set(m, gc_c_alloc(), ((long)(((Liste*)m)->data[(long)gc_c_alloc()]) + (long)(1)));
  if ((long)((reuse == 1))) {
    NULL;
  }
table_inserer((Table*)((Liste*)m)->data[(long)gc_c_arena()], (const char*)index, (long)valeur);
  ((Liste*)m)->data[(long)gc_c_arena()];
  vivants = (void*)((long)(0) + (long)(1));
  gc_set(m, gc_c_vivants(), vivants);
  if ((long)((vivants > 0))) {
    gc_set(m, gc_c_pic(), vivants);
  }
  return (void*)index;
  return NULL;
}

void* gc_liberer(void* m, void* index) {
  return (void*)0;
  return NULL;
}

void* gc_save(void* m) {
  void* r = NULL;
Liste* tmp158 = liste_new(1);
tmp158->data[0] = (long)((Liste*)m)->data[(long)gc_c_libre()];
  r = (void*)tmp158;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_tete()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_queue()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_vivants()]);
  r;
  gc_set(m, gc_c_save(), ((long)(((Liste*)m)->data[(long)gc_c_save()]) + (long)(1)));
  return (void*)r;
  return NULL;
}

void* gc_restore(void* m, void* cp) {
  void* k = NULL;
  void* libre_sauve = NULL;
  void* libre = NULL;
  void* vivants_sauve = NULL;
  void* queue = NULL;
  void* tete_sauve = NULL;
  libre_sauve = (void*)((Liste*)cp)->data[(long)0];
  tete_sauve = (void*)((Liste*)cp)->data[(long)1];
  vivants_sauve = (void*)((Liste*)cp)->data[(long)3];
  libre = (void*)((Liste*)m)->data[(long)gc_c_libre()];
  queue = (void*)((Liste*)cp)->data[(long)2];
  k = (void*)libre_sauve;
  while ((long)((k < libre))) {
    gc_set(((Liste*)m)->data[(long)gc_c_pool()], queue, k);
    queue = (void*)((long)(queue) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  gc_set(m, gc_c_tete(), tete_sauve);
  gc_set(m, gc_c_queue(), queue);
  gc_set(m, gc_c_vivants(), vivants_sauve);
  gc_set(m, gc_c_restore(), ((long)(((Liste*)m)->data[(long)gc_c_restore()]) + (long)(1)));
  return (void*)0;
  return NULL;
}

void* gc_lire(void* m, void* index) {
  return (void*)((Liste*)m)->data[(long)gc_c_arena()];
Liste* tmp159 = liste_new(1);
tmp159->data[0] = (long)index;
  tmp159;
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
  return (void*)((Liste*)m)->data[(long)gc_c_libere()];
  return NULL;
}

void* gc_reutilises(void* m) {
  return NULL;
}

void* gc_pic_vivants(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_pic()];
  return NULL;
}

void* gc_nb_vivants(void* m) {
  return (void*)((Liste*)m)->data[(long)9];
  return NULL;
}

void* gc_saves(void* m) {
  return NULL;
}

void* gc_restores(void* m) {
  return NULL;
}

void* gc_frais(void* m) {
  return NULL;
}

void* gc_compteurs(void* m) {
  void* r = NULL;
Liste* tmp160 = liste_new(1);
tmp160->data[0] = (long)((Liste*)m)->data[(long)gc_c_alloc()];
  r = (void*)tmp160;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_libere()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_reuse()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_pic()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_vivants()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_libre()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_tete()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_queue()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_save()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_restore()]);
  r;
liste_joindre((Liste*)r, (long)((Liste*)m)->data[(long)gc_c_fresh()]);
  r;
  return (void*)r;
  return NULL;
}

void* t_xor32(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* t_melange(void* hh, void* hl, void* out) {
  return (void*)0;
  return NULL;
}

void* t_bit(void* hh, void* hl, void* prof) {
  return (void*)0;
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
  void* a = NULL;
  void* k = NULL;
  void* nn = NULL;
  void* deb = NULL;
  void* g = NULL;
  void* tag = NULL;
  void* b = NULL;
  tag = (void*)((Liste*)cle)->data[(long)1];
  deb = (void*)((Liste*)fl)->len;
  nn = (void*)0;
  if ((long)((tag == 1))) {
liste_joindre((Liste*)fl, (long)((Liste*)cle)->data[(long)2]);
    fl;
    nn = (void*)1;
  }
  if ((long)((tag == 9))) {
    a = (void*)((Liste*)cle)->data[(long)2];
    b = (void*)((Liste*)cle)->data[(long)3];
    g = (void*)t_pgcd(a, b);
    if ((long)((g > 0))) {
      a = (void*)((long)(a) / (long)(g));
      b = (void*)((long)(b) / (long)(g));
    }
    if ((long)((b < 0))) {
      a = (void*)((long)(0) - (long)(a));
      b = (void*)((long)(0) - (long)(b));
    }
liste_joindre((Liste*)fl, (long)a);
    fl;
liste_joindre((Liste*)fl, (long)b);
    fl;
    nn = (void*)2;
  }
  if ((long)((tag == 3))) {
    nn = (void*)((long)(((Liste*)cle)->len) - (long)(2));
    k = (void*)0;
    while ((long)((k < nn))) {
liste_joindre((Liste*)fl, (long)((Liste*)cle)->data[(long)((long)(2) + (long)(k))]);
      fl;
      k = (void*)((long)(k) + (long)(1));
    }
  }
liste_joindre((Liste*)cl, (long)tag);
  cl;
liste_joindre((Liste*)cl, (long)deb);
  cl;
liste_joindre((Liste*)cl, (long)nn);
  cl;
liste_joindre((Liste*)cl, (long)0);
  cl;
liste_joindre((Liste*)cl, (long)0);
  cl;
  return (void*)((long)(((long)(((Liste*)cl)->len) - (long)(1))) / (long)(5));
  return NULL;
}

void* t_stock_valeur(void* vl, void* val) {
  return (void*)0;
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
  return (void*)0;
  return NULL;
}

void* t_ins_rec(void* nd, void* cl, void* fl, void* prof, void* id, void* hh, void* hl, void* kid, void* vr, void* cle, void* sup) {
  return (void*)0;
  return NULL;
}

void* t_idx_chaine(void* nd, void* cl, void* fl, void* id, void* hh, void* hl, void* cle, void* cnt) {
  void* fk = NULL;
  void* cur = NULL;
  void* fhl = NULL;
  void* fhh = NULL;
  cur = (void*)id;
  while ((long)((cur != 0))) {
liste_joindre((Liste*)cnt, (long)1);
    cnt;
    fhh = (void*)t_nd_lire(nd, cur, 4);
    fhl = (void*)t_nd_lire(nd, cur, 2);
    fk = (void*)t_nd_lire(nd, cur, 5);
    if ((long)((fk >= 0))) {
      if ((long)(((fhh == hh) && (fhl == hl)))) {
        if ((long)((t_cle_egale(fl, cl, fk, cle) == 1))) {
          return (void*)t_nd_lire(nd, cur, 3);
        }
      }
    }
    cur = (void*)t_nd_lire(nd, cur, 1);
  }
  return (void*)((long)(0) - (long)(1));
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
  void* z = NULL;
  void* vr = NULL;
  void* h = NULL;
Liste* tmp161 = liste_new(1);
tmp161->data[0] = (long)0;
  h = (void*)tmp161;
  t_hash(cle, h);
Liste* tmp162 = liste_new(1);
tmp162->data[0] = (long)0;
  z = (void*)tmp162;
  vr = (void*)t_idx_rec(nd, cl, fl, 0, racine, ((Liste*)h)->data[(long)1], ((Liste*)h)->data[(long)2], cle, z);
  if ((long)((vr < 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  return (void*)((Liste*)vl)->data[(long)vr];
  return NULL;
}

void* t_supprimer(void* nd, void* cl, void* vl, void* fl, void* racine, void* cle) {
  return (void*)0;
  return NULL;
}

void* t_collecter(void* nd, void* id, void* paires) {
  void* cur = NULL;
  void* n2 = NULL;
  void* n = NULL;
  void* n1 = NULL;
  if ((long)((id == 0))) {
    return (void*)0;
  }
  if ((long)((t_nd_lire(nd, id, 4) >= 0))) {
    cur = (void*)id;
    n = (void*)0;
    while ((long)((cur != 0))) {
liste_joindre((Liste*)paires, (long)t_nd_lire(nd, cur, 5));
      paires;
liste_joindre((Liste*)paires, (long)t_nd_lire(nd, cur, 3));
      paires;
      n = (void*)((long)(n) + (long)(1));
      cur = (void*)t_nd_lire(nd, cur, 1);
    }
    return (void*)n;
  }
  n1 = (void*)t_collecter(nd, t_nd_lire(nd, id, 0), paires);
  n2 = (void*)t_collecter(nd, t_nd_lire(nd, id, 1), paires);
  return (void*)((long)(n1) + (long)(n2));
  return NULL;
}

void* t_trier(void* paires, void* tri) {
  void* local = NULL;
  void* k = NULL;
  void* m = NULL;
  void* j = NULL;
  void* new = NULL;
  void* q = NULL;
  void* n = NULL;
  void* vr = NULL;
  void* kid = NULL;
  void* cherche = NULL;
  n = (void*)((long)(((Liste*)paires)->len) / (long)(2));
Liste* tmp163 = liste_new(1);
tmp163->data[0] = (long)0;
  local = (void*)tmp163;
  k = (void*)0;
  while ((long)((k < n))) {
    kid = (void*)((Liste*)paires)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(k))];
    vr = (void*)((Liste*)paires)->data[(long)((long)(((long)(2) + (long)(2))) * (long)(k))];
    m = (void*)((long)(((Liste*)local)->len) / (long)(2));
    j = (void*)0;
    cherche = (void*)1;
    while ((long)((cherche == 1))) {
      if ((long)((j >= m))) {
        cherche = (void*)0;
      } else {
        if ((long)((((Liste*)local)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(j))] > kid))) {
          cherche = (void*)0;
        } else {
          j = (void*)((long)(j) + (long)(1));
        }
      }
    }
Liste* tmp164 = liste_new(1);
tmp164->data[0] = (long)0;
    new = (void*)tmp164;
    q = (void*)0;
    while ((long)((q < j))) {
liste_joindre((Liste*)new, (long)((Liste*)local)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(q))]);
      new;
liste_joindre((Liste*)new, (long)((Liste*)local)->data[(long)((long)(((long)(2) + (long)(2))) * (long)(q))]);
      new;
      q = (void*)((long)(q) + (long)(1));
    }
liste_joindre((Liste*)new, (long)kid);
    new;
liste_joindre((Liste*)new, (long)vr);
    new;
    while ((long)((q < m))) {
liste_joindre((Liste*)new, (long)((Liste*)local)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(q))]);
      new;
liste_joindre((Liste*)new, (long)((Liste*)local)->data[(long)((long)(((long)(2) + (long)(2))) * (long)(q))]);
      new;
      q = (void*)((long)(q) + (long)(1));
    }
    local = (void*)new;
    k = (void*)((long)(k) + (long)(1));
  }
  j = (void*)1;
  while ((long)((j < ((Liste*)local)->len))) {
liste_joindre((Liste*)tri, (long)((Liste*)local)->data[(long)j]);
    tri;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)n;
  return NULL;
}

void* t_cles(void* cl, void* fl, void* racine, void* nd, void* sortie) {
  void* t = NULL;
  void* k = NULL;
  void* nn = NULL;
  void* base = NULL;
  void* j = NULL;
  void* n = NULL;
  void* p = NULL;
  void* kid = NULL;
  void* cnt = NULL;
  void* tag = NULL;
  void* off = NULL;
Liste* tmp165 = liste_new(1);
tmp165->data[0] = (long)0;
  p = (void*)tmp165;
  t_collecter(nd, racine, p);
Liste* tmp166 = liste_new(1);
tmp166->data[0] = (long)0;
  t = (void*)tmp166;
  n = (void*)t_trier(p, t);
  k = (void*)0;
  cnt = (void*)0;
  while ((long)((k < n))) {
    kid = (void*)((Liste*)t)->data[(long)((long)(((long)(1) + (long)(2))) * (long)(k))];
    if ((long)((kid >= 0))) {
      base = (void*)((long)(((long)(1) + (long)(5))) * (long)(((long)(kid) - (long)(1))));
      tag = (void*)((Liste*)cl)->data[(long)base];
      off = (void*)((Liste*)cl)->data[(long)((long)(base) + (long)(1))];
      nn = (void*)((Liste*)cl)->data[(long)((long)(base) + (long)(2))];
liste_joindre((Liste*)sortie, (long)tag);
      sortie;
liste_joindre((Liste*)sortie, (long)nn);
      sortie;
      j = (void*)0;
      while ((long)((j < nn))) {
liste_joindre((Liste*)sortie, (long)((Liste*)fl)->data[(long)((long)(off) + (long)(j))]);
        sortie;
        j = (void*)((long)(j) + (long)(1));
      }
      cnt = (void*)((long)(cnt) + (long)(1));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)cnt;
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
  return (void*)8;
  return NULL;
}

void* cr_idx_etat(void* a) {
  return (void*)((long)(((Liste*)NULL)->len) - (long)(cr_cell()));
  return NULL;
}

void* cr_racine(void* a) {
  return (void*)((Liste*)a)->data[(long)((long)(cr_idx_etat(NULL)) + (long)(1))];
  return NULL;
}

void* cr_cache_debut(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_cache_long(void* a) {
  return (void*)0;
  return NULL;
}

void* cr_longueur(void* a) {
  return (void*)((Liste*)a)->data[(long)((long)(cr_idx_etat(NULL)) + (long)(4))];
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
  return (void*)((Liste*)a)->data[(long)((long)(0) + (long)(2))];
  return NULL;
}

void* cr_n(void* a, void* k) {
  return (void*)0;
  return NULL;
}

void* cr_h(void* a, void* k) {
  return (void*)0;
  return NULL;
}

void* cr_maj(void* a, void* rac, void* cache, void* clong, void* lng, void* haut, void* dernier) {
liste_joindre((Liste*)NULL, (long)cr_etat());
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
liste_joindre((Liste*)NULL, (long)0);
  NULL;
  return (void*)NULL;
  return NULL;
}

void* cr_creer(void) {
Liste* tmp167 = liste_new(1);
tmp167->data[0] = (long)0;
  return (void*)tmp167;
  return NULL;
}

void* cr_noeud(void* a, void* g, void* d) {
Liste* tmp168 = liste_new(1);
tmp168->data[0] = (long)0;
  return (void*)tmp168;
  return NULL;
}

void* cr_feuille(void* a, void* s) {
Liste* tmp169 = liste_new(1);
tmp169->data[0] = (long)0;
  return (void*)tmp169;
  return NULL;
}

void* cr_equilibrer(void* a, void* r) {
Liste* tmp170 = liste_new(1);
tmp170->data[0] = (long)0;
  return (void*)tmp170;
  return NULL;
}

void* cr_join(void* a, void* x, void* y) {
Liste* tmp171 = liste_new(1);
tmp171->data[0] = (long)0;
  return (void*)tmp171;
  return NULL;
}

void* cr_concat(void* a, void* x, void* y) {
Liste* tmp172 = liste_new(1);
tmp172->data[0] = (long)0;
  return (void*)tmp172;
  return NULL;
}

void* cr_aplatir_rec(void* a, void* k) {
  void* debut = NULL;
  void* j = NULL;
  void* d = NULL;
  void* g = NULL;
  void* cnt = NULL;
  void* ar = NULL;
  if ((long)((0 == 0))) {
    return (void*)NULL;
  }
  if ((long)((cr_kind(NULL, NULL) == cr_feuille_kind()))) {
    debut = (void*)cr_g(NULL, NULL);
    cnt = (void*)cr_d(NULL, NULL);
    j = (void*)0;
    while ((long)((j < cnt))) {
liste_joindre((Liste*)NULL, (long)((Liste*)a)->data[(long)((long)(debut) + (long)(j))]);
      NULL;
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)NULL;
  }
  g = (void*)cr_g(NULL, NULL);
  d = (void*)cr_d(NULL, NULL);
  ar = (void*)cr_aplatir_rec(NULL, g);
  ar = (void*)cr_aplatir_rec(ar, d);
  return (void*)ar;
  return NULL;
}

void* cr_aplatir(void* a) {
Liste* tmp173 = liste_new(1);
tmp173->data[0] = (long)0;
  return (void*)tmp173;
  return NULL;
}

void* cr_codes(void* a) {
  void* cnt = NULL;
  void* j = NULL;
  void* r = NULL;
  void* debut = NULL;
Liste* tmp174 = liste_new(1);
tmp174->data[0] = (long)0;
  r = (void*)tmp174;
  debut = (void*)cr_cache_debut(NULL);
  cnt = (void*)cr_cache_long(NULL);
  j = (void*)0;
  while ((long)((j < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)a)->data[(long)((long)(debut) + (long)(j))]);
    r;
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* cr_collecter(void* a, void* k, void* debut, void* fin, void* pos, void* acc) {
Liste* tmp175 = liste_new(1);
tmp175->data[0] = (long)0;
  return (void*)tmp175;
  return NULL;
}

void* cr_codes_chaine(void* c, void* debut, void* fin) {
  return (void*)"";
  return NULL;
}

void* cr_tranche(void* a, void* debut, void* fin) {
  return (void*)"";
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
  if ((long)(((0 >= 128) && (0 < 192)))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* u_tete(void* b) {
  if ((long)((0 < 128))) {
    return (void*)1;
  }
  if ((long)(((0 >= 194) && (0 < 224)))) {
    return (void*)2;
  }
  if ((long)(((0 >= 224) && (0 < 240)))) {
    return (void*)3;
  }
  if ((long)(((0 >= 240) && (0 < 245)))) {
    return (void*)4;
  }
  return (void*)0;
  return NULL;
}

void* u_decode(void* bytes, void* k) {
  return (void*)0;
  return NULL;
}

void* u_encode(void* cp) {
Liste* tmp176 = liste_new(1);
tmp176->data[0] = (long)0;
  return (void*)tmp176;
  return NULL;
}

void* u_cps(void* s) {
Liste* tmp177 = liste_new(1);
tmp177->data[0] = (long)0;
  return (void*)tmp177;
  return NULL;
}

void* u_bytes(void* s) {
Liste* tmp178 = liste_new(1);
tmp178->data[0] = (long)0;
  return (void*)tmp178;
  return NULL;
}

void* u_points(void* bytes) {
Liste* tmp179 = liste_new(1);
tmp179->data[0] = (long)0;
  return (void*)tmp179;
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
  return (void*)NULL;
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
  void* k = NULL;
  void* m = NULL;
  void* x = NULL;
  void* n = NULL;
  void* bx = NULL;
  void* y = NULL;
  void* by = NULL;
  void* lim = NULL;
  x = (void*)u_bytes(NULL);
  y = (void*)u_bytes(NULL);
  n = (void*)NULL;
  m = (void*)NULL;
  k = (void*)0;
  lim = (void*)n;
  if ((long)((m < lim))) {
    lim = (void*)m;
  }
  while ((long)((k < lim))) {
    bx = (void*)u_get(x, k);
    by = (void*)u_get(y, k);
    if ((long)((bx < by))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((bx > by))) {
      return (void*)1;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((n < m))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)((n > m))) {
    return (void*)1;
  }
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
Liste* tmp180 = liste_new(1);
tmp180->data[0] = (long)0;
  return (void*)tmp180;
  return NULL;
}

void* u_dec_base(void* cp) {
  return (void*)0;
  return NULL;
}

void* u_dec_mark(void* cp) {
  void* t = NULL;
  void* k = NULL;
  void* n = NULL;
  t = (void*)u_tab();
  k = (void*)1;
  n = (void*)((Liste*)t)->len;
  while ((long)((((long)(k) + (long)(2)) < n))) {
    if ((long)((((Liste*)t)->data[(long)k] == 0))) {
      return (void*)((Liste*)t)->data[(long)((long)(k) + (long)(2))];
    }
    k = (void*)((long)(k) + (long)(3));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* u_compose(void* base, void* mark) {
  void* t = NULL;
  void* k = NULL;
  void* n = NULL;
  t = (void*)u_tab();
  k = (void*)1;
  n = (void*)((Liste*)t)->len;
  while ((long)((((long)(k) + (long)(2)) < n))) {
    if ((long)(((((Liste*)t)->data[(long)((long)(k) + (long)(1))] == 0) && (((Liste*)t)->data[(long)((long)(k) + (long)(2))] == 0)))) {
      return (void*)((Liste*)t)->data[(long)k];
    }
    k = (void*)((long)(k) + (long)(3));
  }
  return (void*)((long)(0) - (long)(1));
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
  return (void*)1;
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
  return (void*)7;
  return NULL;
}

void* fx_err_inconnu(void) {
  return (void*)1;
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
  return (void*)0;
  return NULL;
}

void* fx_erreur_texte(void* c) {
  return (void*)"";
  return NULL;
}

void* fx_vide(void) {
Liste* tmp181 = liste_new(1);
tmp181->data[0] = (long)0;
  return (void*)tmp181;
  return NULL;
}

void* fx_ent(void* n) {
Liste* tmp182 = liste_new(1);
tmp182->data[0] = (long)0;
  return (void*)tmp182;
  return NULL;
}

void* fx_boo(void* b) {
Liste* tmp183 = liste_new(1);
tmp183->data[0] = (long)0;
  return (void*)tmp183;
  return NULL;
}

void* fx_boo2(void* b) {
  void* r = NULL;
  void* x = NULL;
  x = (void*)0;
  if ((long)(NULL)) {
    x = (void*)1;
  }
Liste* tmp184 = liste_new(2);
tmp184->data[0] = (long)2;
tmp184->data[1] = (long)x;
  r = (void*)tmp184;
  return (void*)r;
  return NULL;
}

void* fx_err(void* c) {
Liste* tmp185 = liste_new(1);
tmp185->data[0] = (long)0;
  return (void*)tmp185;
  return NULL;
}

void* fx_ch(void* s) {
  void* k = NULL;
  void* r = NULL;
  void* n = NULL;
Liste* tmp186 = liste_new(1);
tmp186->data[0] = (long)3;
  r = (void*)tmp186;
  k = (void*)0;
  n = (void*)((Liste*)NULL)->len;
  while ((long)((k < n))) {
liste_joindre((Liste*)r, (long)0);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* fx_tag(void* v) {
  return (void*)0;
  return NULL;
}

void* fx_ent_val(void* v) {
  return (void*)0;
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
  void* k = NULL;
  void* n = NULL;
  void* s = NULL;
  s = (void*)"";
  k = (void*)0;
  n = (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  while ((long)((k < n))) {
    s = (void*)((long)(s) + (long)(0));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)s;
  return NULL;
}

void* fx_vers_chaine(void* v) {
  if ((long)((((Liste*)v)->data[(long)0] == 0))) {
    return (void*)"<vide>";
  }
  if ((long)((((Liste*)v)->data[(long)0] == 1))) {
    return (void*)NULL;
  }
  if ((long)((((Liste*)v)->data[(long)0] == 2))) {
    if ((long)((((Liste*)v)->data[(long)1] == 0))) {
      return (void*)"faux";
    }
    return (void*)"vrai";
  }
  if ((long)((((Liste*)v)->data[(long)0] == 3))) {
    return (void*)fx_ch_de(NULL);
  }
  if ((long)((((Liste*)v)->data[(long)0] == 7))) {
    return (void*)((long)("erreur:") + (long)(fx_erreur_texte(((Liste*)v)->data[(long)1])));
  }
  return (void*)"<?>";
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
  if ((long)((0 == 0))) {
    return (void*)2;
  }
  if ((long)((0 == 1))) {
    return (void*)1;
  }
  if ((long)((0 == 2))) {
    return (void*)0;
  }
  if ((long)((0 == 3))) {
    return (void*)1;
  }
  if ((long)((0 == 4))) {
    return (void*)1;
  }
  if ((long)((0 == 5))) {
    return (void*)1;
  }
  if ((long)((0 == 6))) {
    return (void*)1;
  }
  if ((long)((0 == 7))) {
    return (void*)1;
  }
  if ((long)((0 == 8))) {
    return (void*)2;
  }
  if ((long)((0 == 9))) {
    return (void*)3;
  }
  if ((long)((0 == 10))) {
    return (void*)4;
  }
  return (void*)((long)(0) - (long)(1));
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
  return (void*)0;
  return NULL;
}

void* fx_type_ok(void* v, void* code) {
  return (void*)0;
  return NULL;
}

void* fx_sysfs_secondes(void) {
  return (void*)0;
  return NULL;
}

void* fx_temps_secondes(void) {
  void* t = NULL;
  void* sec = NULL;
  t = (void*)NULL;
  sec = (void*)0;
  if ((long)((t > 0))) {
    sec = (void*)((long)(t) / (long)(1000000000));
  }
  if ((long)((sec == 0))) {
    sec = (void*)fx_sysfs_secondes();
  }
  return (void*)sec;
  return NULL;
}

void* fx_nat_ecrire_bytes(void* a0, void* a1) {
Liste* tmp187 = liste_new(1);
tmp187->data[0] = (long)0;
  return (void*)tmp187;
  return NULL;
}

void* fx_nat_lire_texte(void* a0) {
Liste* tmp188 = liste_new(1);
tmp188->data[0] = (long)0;
  return (void*)tmp188;
  return NULL;
}

void* fx_nat_temps(void) {
Liste* tmp189 = liste_new(1);
tmp189->data[0] = (long)0;
  return (void*)tmp189;
  return NULL;
}

void* fx_nat_hasard(void* a0) {
Liste* tmp190 = liste_new(1);
tmp190->data[0] = (long)0;
  return (void*)tmp190;
  return NULL;
}

void* fx_nat_chaine(void* a0) {
Liste* tmp191 = liste_new(1);
tmp191->data[0] = (long)0;
  return (void*)tmp191;
  return NULL;
}

void* fx_nat_graine(void* a0) {
Liste* tmp192 = liste_new(1);
tmp192->data[0] = (long)0;
  return (void*)tmp192;
  return NULL;
}

void* fx_eval_simple(void* e) {
  return (void*)"";
  return NULL;
}

void* fx_nat_eval_expr(void* a0) {
Liste* tmp193 = liste_new(1);
tmp193->data[0] = (long)0;
  return (void*)tmp193;
  return NULL;
}

void* ffi_appeler(void* nom, void* nb, void* a0, void* a1) {
  void* k = NULL;
  void* types = NULL;
  void* ar = NULL;
  k = (void*)fx_trouver(NULL);
  if ((long)((k < 0))) {
    return (void*)fx_err(fx_err_inconnu());
  }
  ar = (void*)fx_sym_arite(k);
  if ((long)((ar > 2))) {
    return (void*)fx_err(fx_err_indispo());
  }
  if ((long)((nb != ar))) {
    return (void*)fx_err(fx_err_arite());
  }
  types = (void*)fx_sym_params(k);
  if ((long)((nb >= 1))) {
    if ((long)((fx_type_ok(a0, NULL) == 0))) {
      return (void*)fx_err(fx_err_type());
    }
  }
  if ((long)((nb >= 2))) {
    if ((long)((fx_type_ok(a1, NULL) == 0))) {
      return (void*)fx_err(fx_err_type());
    }
  }
  if ((long)((k == 0))) {
    return (void*)fx_nat_ecrire_bytes(a0, a1);
  }
  if ((long)((k == 1))) {
    return (void*)fx_nat_lire_texte(a0);
  }
  if ((long)((k == 2))) {
    return (void*)fx_nat_temps();
  }
  if ((long)((k == 3))) {
    return (void*)fx_nat_hasard(a0);
  }
  if ((long)((k == 4))) {
    return (void*)fx_nat_chaine(a0);
  }
  if ((long)((k == 5))) {
    return (void*)fx_nat_graine(a0);
  }
  if ((long)((k == 6))) {
    return (void*)fx_nat_eval_expr(a0);
  }
  if ((long)((k == 7))) {
    return (void*)fx_err(fx_err_indispo());
  }
  if ((long)((k == 8))) {
    return (void*)fx_err(fx_err_indispo());
  }
  return (void*)fx_err(fx_err_inconnu());
  return NULL;
}

void* ffi_ecrire_bytes(void* chemin, void* octets) {
  return (void*)ffi_appeler("ecrire_bytes", 2, fx_ch(NULL), fx_ch(NULL));
  return NULL;
}

void* ffi_lire_texte(void* chemin) {
  return (void*)ffi_appeler("lire_texte", 1, fx_ch(NULL), fx_vide());
  return NULL;
}

void* ffi_temps(void) {
Liste* tmp194 = liste_new(1);
tmp194->data[0] = (long)0;
  return (void*)tmp194;
  return NULL;
}

void* ffi_hasard(void* n) {
Liste* tmp195 = liste_new(1);
tmp195->data[0] = (long)0;
  return (void*)tmp195;
  return NULL;
}

void* ffi_chaine(void* v) {
Liste* tmp196 = liste_new(1);
tmp196->data[0] = (long)0;
  return (void*)tmp196;
  return NULL;
}

void* ffi_graine(void* n) {
Liste* tmp197 = liste_new(1);
tmp197->data[0] = (long)0;
  return (void*)tmp197;
  return NULL;
}

void* ffi_eval_expr(void* expr) {
Liste* tmp198 = liste_new(1);
tmp198->data[0] = (long)0;
  return (void*)tmp198;
  return NULL;
}

void* sc_chemin_horloge(void) {
  return (void*)"/sys/class/rtc/rtc0/since_epoch";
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
  void* t = NULL;
  t = (void*)NULL;
  if ((long)((t > 0))) {
    return (void*)((long)(t) / (long)(1000000000));
  }
  return (void*)NULL;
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
  return (void*)0;
  return NULL;
}

void* rep_vtag(void* v) {
  return (void*)NULL;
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
  return (void*)"";
  return NULL;
}

void* rep_babs(void* a) {
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    return (void*)NULL;
  }
  return (void*)a;
  return NULL;
}

void* rep_bneg(void* a) {
  return (void*)"";
  return NULL;
}

void* rep_bcmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* rep_badd_pos(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bsub_pos(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_badd(void* a, void* b) {
  void* na = NULL;
  void* nb = NULL;
  void* bb = NULL;
  void* r = NULL;
  void* aa = NULL;
  void* c = NULL;
  na = (void*)0;
  nb = (void*)0;
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    na = (void*)1;
  }
  if ((long)(((((Liste*)b)->len > 0) && (0 == "-")))) {
    nb = (void*)1;
  }
  aa = (void*)rep_babs(a);
  bb = (void*)rep_babs(b);
  if ((long)((na == nb))) {
    r = (void*)rep_badd_pos(aa, bb);
    if ((long)(na)) {
      r = (void*)((long)("-") + (long)(r));
    }
    return (void*)rep_bnorm(r);
  }
  c = (void*)rep_bcmp(aa, bb);
  if ((long)((c >= 0))) {
    r = (void*)rep_bsub_pos(aa, bb);
    if ((long)(na)) {
      r = (void*)((long)("-") + (long)(r));
    }
    return (void*)rep_bnorm(r);
  }
  r = (void*)rep_bsub_pos(bb, aa);
  if ((long)(nb)) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)rep_bnorm(r);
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
Liste* tmp199 = liste_new(1);
tmp199->data[0] = (long)"";
  return (void*)tmp199;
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
  return (void*)"";
  return NULL;
}

void* rep_fact_big(void* n) {
  return (void*)"";
  return NULL;
}

void* rep_fib_big(void* n) {
  void* a = NULL;
  void* k = NULL;
  void* b = NULL;
  void* c = NULL;
  if ((long)((n <= 0))) {
    return (void*)"0";
  }
  if ((long)((n <= 2))) {
    return (void*)"1";
  }
  a = (void*)"0";
  b = (void*)"1";
  k = (void*)2;
  while ((long)((k <= n))) {
    c = (void*)rep_badd(a, b);
    a = (void*)b;
    b = (void*)c;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)b;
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
  void* ta = NULL;
  void* x = NULL;
  void* tb = NULL;
  void* y = NULL;
  ta = (void*)rep_vtag(a);
  tb = (void*)rep_vtag(b);
  if ((long)(((ta == "s") && (tb == "s")))) {
    if ((long)((rep_vpay(a) < rep_vpay(b)))) {
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)((rep_vpay(a) > rep_vpay(b)))) {
      return (void*)1;
    }
    return (void*)0;
  }
  if ((long)(((ta == "b") && (tb == "b")))) {
    x = (void*)0;
    if ((long)((rep_vpay(a) == "1"))) {
      x = (void*)1;
    }
    y = (void*)0;
    if ((long)((rep_vpay(b) == "1"))) {
      y = (void*)1;
    }
    return (void*)((long)(x) - (long)(y));
  }
  if ((long)(((ta == "i") && (tb == "i")))) {
    return (void*)rep_bcmp(rep_vpay(a), rep_vpay(b));
  }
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
  return (void*)rep_vi(rep_bsub(rep_vpay(a), rep_vpay(b)));
  return NULL;
}

void* rep_val_mul(void* a, void* b) {
  return (void*)"";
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
  return (void*)rep_vi(rep_bpow(rep_vpay(a), NULL));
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
Liste* tmp200 = liste_new(1);
tmp200->data[0] = (long)"";
  return (void*)tmp200;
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
  if ((long)((op == "ou"))) {
    return (void*)1;
  }
  if ((long)((op == "et"))) {
    return (void*)2;
  }
  if ((long)(((((((op == "==") || (op == "!=")) || (op == "<")) || (op == ">")) || (op == "<=")) || (op == ">=")))) {
    return (void*)3;
  }
  if ((long)(((op == "+") || (op == "-")))) {
    return (void*)4;
  }
  if ((long)((((op == "*") || (op == "/")) || (op == "%")))) {
    return (void*)5;
  }
  if ((long)((op == "^"))) {
    return (void*)6;
  }
  return (void*)0;
  return NULL;
}

void* rep_var_get(void* vars, void* nom) {
  void* k = NULL;
  void* e = NULL;
  void* eq = NULL;
  void* i = NULL;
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
    if ((long)(((eq > 0) && (0 == nom)))) {
      return (void*)NULL;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)"";
  return NULL;
}

void* rep_var_set(void* vars, void* nom, void* val) {
Liste* tmp201 = liste_new(1);
tmp201->data[0] = (long)"";
  return (void*)tmp201;
  return NULL;
}

void* rep_parse_atom(void* t, void* p, void* vars) {
Liste* tmp202 = liste_new(1);
tmp202->data[0] = (long)"";
  return (void*)tmp202;
  return NULL;
}

void* rep_parse_postfix(void* t, void* p, void* vars) {
Liste* tmp203 = liste_new(1);
tmp203->data[0] = (long)"";
  return (void*)tmp203;
  return NULL;
}

void* rep_parse_pow(void* t, void* p, void* vars) {
Liste* tmp204 = liste_new(1);
tmp204->data[0] = (long)"";
  return (void*)tmp204;
  return NULL;
}

void* rep_parse_mul(void* t, void* p, void* vars) {
Liste* tmp205 = liste_new(1);
tmp205->data[0] = (long)"";
  return (void*)tmp205;
  return NULL;
}

void* rep_parse_add(void* t, void* p, void* vars) {
  void* op = NULL;
  void* v = NULL;
  void* q = NULL;
  void* d = NULL;
  void* fin = NULL;
  void* r = NULL;
  r = (void*)rep_parse_mul(t, p, vars);
  q = (void*)NULL;
  fin = (void*)0;
  while ((long)((fin == 0))) {
    op = (void*)rep_op_at(t, q);
    if ((long)(((op != "+") && (op != "-")))) {
      fin = (void*)1;
    } else {
      d = (void*)rep_parse_mul(t, ((long)(q) + (long)(1)), vars);
      v = (void*)((Liste*)r)->data[(long)2];
      if ((long)((op == "+"))) {
        v = (void*)rep_val_add(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      }
      if ((long)((op == "-"))) {
        v = (void*)rep_val_sub(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      }
Liste* tmp206 = liste_new(4);
tmp206->data[0] = (long)"";
tmp206->data[1] = (long)((Liste*)d)->data[(long)1];
tmp206->data[2] = (long)v;
tmp206->data[3] = (long)((Liste*)d)->data[(long)3];
      r = (void*)tmp206;
      q = (void*)NULL;
    }
  }
  return (void*)r;
  return NULL;
}

void* rep_parse_cmp(void* t, void* p, void* vars) {
Liste* tmp207 = liste_new(1);
tmp207->data[0] = (long)"";
  return (void*)tmp207;
  return NULL;
}

void* rep_parse_and(void* t, void* p, void* vars) {
Liste* tmp208 = liste_new(1);
tmp208->data[0] = (long)"";
  return (void*)tmp208;
  return NULL;
}

void* rep_parse_or(void* t, void* p, void* vars) {
Liste* tmp209 = liste_new(1);
tmp209->data[0] = (long)"";
  return (void*)tmp209;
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
  void* m = NULL;
  void* k = NULL;
  void* ok = NULL;
  void* n = NULL;
  void* i = NULL;
  n = (void*)((Liste*)s)->len;
  m = (void*)((Liste*)pat)->len;
  i = (void*)0;
  while ((long)((((long)(i) + (long)(m)) <= n))) {
    k = (void*)0;
    ok = (void*)1;
    while ((long)(((k < m) && ok))) {
      if ((long)((0 != 0))) {
        ok = (void*)0;
      }
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)(ok)) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* rep_split_lines(void* s) {
Liste* tmp210 = liste_new(1);
tmp210->data[0] = (long)"";
  return (void*)tmp210;
  return NULL;
}

void* rep_def_name(void* ligne) {
  void* t = NULL;
  void* i = NULL;
  void* nom = NULL;
  t = (void*)rep_trim(ligne);
  if ((long)(((((Liste*)t)->len < 3) || (0 != "$")))) {
    return (void*)"";
  }
  i = (void*)1;
  while ((long)(((i < ((Liste*)t)->len) && (0 != " ")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  nom = (void*)NULL;
  while ((long)(((i < ((Liste*)t)->len) && (0 == " ")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(((i >= ((Liste*)t)->len) || (0 != "=")))) {
    return (void*)"";
  }
  if ((long)((((Liste*)nom)->len == 0))) {
    return (void*)"";
  }
  return (void*)nom;
  return NULL;
}

void* rep_cmd(void* ligne) {
  void* t = NULL;
  void* cmd = NULL;
  void* arg = NULL;
  void* i = NULL;
  void* r = NULL;
Liste* tmp211 = liste_new(1);
tmp211->data[0] = (long)"";
  r = (void*)tmp211;
  t = (void*)rep_trim(ligne);
  i = (void*)0;
  while ((long)((((i < ((Liste*)t)->len) && (0 != " ")) && (0 != "\\t")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  cmd = (void*)NULL;
  arg = (void*)rep_trim(NULL);
liste_joindre((Liste*)r, (long)cmd);
  r;
liste_joindre((Liste*)r, (long)arg);
  r;
  return (void*)r;
  return NULL;
}

void* rep_run(void* src) {
  void* rep_ii = NULL;
  void* rep_banniere = NULL;
  void* rep_hist = NULL;
  void* rep_kk = NULL;
  void* rep_v = NULL;
  void* rep_stop = NULL;
  void* rep_menu = NULL;
  void* rep_aide = NULL;
  void* rep_lignes = NULL;
  void* rep_buffer = NULL;
  void* rep_vars = NULL;
  void* rep_method = NULL;
  void* rep_rhs = NULL;
  void* rep_eq = NULL;
  void* rep_val = NULL;
  void* rep_c = NULL;
  void* rep_ligne = NULL;
  void* rep_nomdef = NULL;
  void* rep_out = NULL;
  void* rep_cp = NULL;
  void* rep_arg = NULL;
  rep_lignes = (void*)rep_split_lines(src);
Liste* tmp212 = liste_new(1);
tmp212->data[0] = (long)"";
  rep_vars = (void*)tmp212;
Liste* tmp213 = liste_new(1);
tmp213->data[0] = (long)"";
  rep_buffer = (void*)tmp213;
Liste* tmp214 = liste_new(1);
tmp214->data[0] = (long)"";
  rep_hist = (void*)tmp214;
  rep_method = (void*)"jit";
  rep_stop = (void*)0;
  rep_out = (void*)"";
  rep_out = (void*)((long)(((long)(rep_out) + (long)(rep_banniere))) + (long)("\\n"));
  rep_ii = (void*)1;
  while ((long)(((rep_ii < ((Liste*)rep_lignes)->len) && (!(rep_stop))))) {
    rep_ligne = (void*)rep_trim(((Liste*)rep_lignes)->data[(long)rep_ii]);
    rep_out = (void*)((long)(((long)(((long)(rep_out) + (long)("rose["))) + (long)(rep_method))) + (long)("]> "));
    if ((long)((((Liste*)rep_ligne)->len > 0))) {
liste_joindre((Liste*)rep_hist, (long)rep_ligne);
      rep_hist;
      if ((long)((0 == ":"))) {
        rep_cp = (void*)rep_cmd(rep_ligne);
        rep_c = (void*)((Liste*)rep_cp)->data[(long)1];
        rep_arg = (void*)((Liste*)rep_cp)->data[(long)2];
        if ((long)((((rep_c == ":quit") || (rep_c == ":q")) || (rep_c == ":exit")))) {
          rep_stop = (void*)1;
        } else {
          if ((long)(((rep_c == ":methode") || (rep_c == ":method")))) {
            if ((long)((((Liste*)rep_arg)->len == 0))) {
              rep_out = (void*)((long)(((long)(((long)(rep_out) + (long)("(méthode courante : "))) + (long)(rep_method))) + (long)(")\\n"));
              rep_out = (void*)((long)(rep_out) + (long)("Choix : :methode jit | aot | interprete\\n"));
            } else {
              if ((long)(((rep_arg == "jit") || (rep_arg == "j")))) {
                rep_method = (void*)"jit";
                rep_out = (void*)((long)(rep_out) + (long)("(méthode : jit — invitation mise à jour)\\n"));
              } else {
                if ((long)(((rep_arg == "aot") || (rep_arg == "natif")))) {
                  rep_method = (void*)"aot";
                  rep_out = (void*)((long)(rep_out) + (long)("(méthode : aot — invitation mise à jour)\\n"));
                } else {
                  if ((long)(((((rep_arg == "interprete") || (rep_arg == "interprété")) || (rep_arg == "interpréteur")) || (rep_arg == "i")))) {
                    rep_method = (void*)"interprete";
                    rep_out = (void*)((long)(rep_out) + (long)("(méthode : interprete — invitation mise à jour)\\n"));
                  } else {
                    rep_out = (void*)((long)(((long)(((long)(rep_out) + (long)("rose: :methode attend jit, aot ou interprete (reçu : "))) + (long)(rep_arg))) + (long)(")\\n"));
                  }
                }
              }
            }
          } else {
            if ((long)(((((rep_c == ":aide") || (rep_c == ":help")) || (rep_c == ":h")) || (rep_c == ":?")))) {
              rep_menu = (void*)NULL;
              rep_out = (void*)((long)(((long)(((long)(((long)(rep_out) + (long)(0))) + (long)("\\n"))) + (long)(rep_aide))) + (long)("\\n"));
            } else {
              if ((long)(((rep_c == ":show") || (rep_c == ":code")))) {
                if ((long)((((Liste*)rep_buffer)->len <= 1))) {
                  rep_out = (void*)((long)(rep_out) + (long)("(buffer vide)\\n"));
                } else {
                  rep_kk = (void*)1;
                  while ((long)((rep_kk < ((Liste*)rep_buffer)->len))) {
                    rep_out = (void*)((long)(((long)(rep_out) + (long)(((Liste*)rep_buffer)->data[(long)rep_kk]))) + (long)("\\n"));
                    rep_kk = (void*)((long)(rep_kk) + (long)(1));
                  }
                }
              } else {
                if ((long)((rep_c == ":reset"))) {
Liste* tmp215 = liste_new(1);
tmp215->data[0] = (long)"";
                  rep_buffer = (void*)tmp215;
Liste* tmp216 = liste_new(1);
tmp216->data[0] = (long)"";
                  rep_vars = (void*)tmp216;
Liste* tmp217 = liste_new(1);
tmp217->data[0] = (long)"";
                  rep_hist = (void*)tmp217;
                  rep_out = (void*)((long)(rep_out) + (long)("(buffer vidé)\\n"));
                } else {
                  if ((long)((rep_c == ":type"))) {
                    if ((long)((((Liste*)rep_arg)->len == 0))) {
                      rep_out = (void*)((long)(rep_out) + (long)("rose: :type <expression>\\n"));
                    } else {
                      rep_v = (void*)rep_eval(rep_arg, rep_vars);
                      rep_out = (void*)((long)(((long)(rep_out) + (long)(rep_val_type(rep_v)))) + (long)("\\n"));
                    }
                  } else {
                    rep_out = (void*)((long)(((long)(((long)(rep_out) + (long)("rose: commande inconnue : "))) + (long)(rep_c))) + (long)("\\n"));
                  }
                }
              }
            }
          }
        }
      } else {
        rep_nomdef = (void*)rep_def_name(rep_ligne);
        if ((long)((((Liste*)rep_nomdef)->len > 0))) {
          rep_eq = (void*)rep_find(rep_ligne, "=");
          rep_rhs = (void*)rep_trim(NULL);
          rep_val = (void*)rep_eval(rep_rhs, rep_vars);
          rep_vars = (void*)rep_var_set(rep_vars, rep_nomdef, rep_val);
liste_joindre((Liste*)rep_buffer, (long)rep_ligne);
          rep_buffer;
        } else {
          rep_val = (void*)rep_eval(rep_ligne, rep_vars);
          if ((long)((((Liste*)rep_val)->len > 0))) {
            rep_out = (void*)((long)(((long)(rep_out) + (long)(rep_val_str(rep_val)))) + (long)("\\n"));
          } else {
            rep_out = (void*)((long)(rep_out) + (long)("rose: expression non évaluée\\n"));
          }
        }
      }
    }
    rep_ii = (void*)((long)(rep_ii) + (long)(1));
  }
  return (void*)rep_out;
  return NULL;
}

void* cli_banniere(void) {
  return (void*)"Rose 0.1.99 — langage de programmation en français (maths exactes, exécution interprétée, AOT, compilation autonome)\\n";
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
  return (void*)"rose comp-nu prog.rose [-o sortie.bin]\\n\\nCe que ça fait : VRAIE compilation machine AOT. Le source Rose est abaissé\\nen opérations machine, encodé en code natif x86_64 NU puis écrit SANS\\nenveloppe ELF/PE par le linker NU. Le fichier produit est du code machine\\nbrut : ni ELF, ni PE, et surtout PAS un exécutable autonome avec runtime.\\n\\nDifférence avec « comp » : comp fabrique un exécutable autonome (moteur +\\nsource réunis, ~5 Mo) qui interprète le programme ; comp-nu fabrique un\\nbinaire machine nu, sans moteur embarqué.\\n\\nLimite : sous-ensemble « expression constante » (voir rose/docs/COMP_NU.md).\\nTout programme hors de ce sous-ensemble est REFUSÉ, aucun fichier n'est écrit.\\n\\nExemple :\\n  rose comp-nu exemples/bonjour.rose -o bonjour.bin";
  return NULL;
}

void* cli_aide_methode(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_run(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_jit(void) {
  return (void*)"rose jit prog.rose [args…]\\n\\nCe que ça fait : exécute votre programme en accélérant les boucles pendant\\nle déroulement. Les premières fois sont un peu lentes (échauffement), puis\\nça va très vite. C'est identique au défaut de « rose prog.rose », mais vous\\nle choisissez explicitement.\\n\\nLimite : l'accélération n'a pas le temps d'agir sur un programme très court\\n; dans ce cas « rose interprete » démarre plus vite. Aucun fichier n'est\\nproduit.\\n\\nExemple :\\n  rose jit exemples/fibonacci.rose";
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
  return (void*)"";
  return NULL;
}

void* cli_aide_rvm(void) {
  return (void*)"rose rvm fichier.rosebc [classe] [methode] [args…]\\n\\nCe que ça fait : exécute un fichier .rosebc dans la machine virtuelle Rose,\\nqui travaille dans un espace fermé. C'est la deuxième étape, après « rose bc ».\\nUn snapshot v3 exécute TOUT le langage (appels, récursion, chaînes, tables,\\nrationnels, E/S) avec la même mécanique que l'interpréteur (slots + trames).\\nLes anciens .rosebc v1/v2 restent exécutables par la machine à méthodes.\\n\\nLimite : il faut d'abord avoir produit le .rosebc. Les noms de classe et de\\nméthode sont facultatifs (par défaut : Principal et <principal>). Les\\narguments doivent être des nombres entiers.\\n\\nExemple :\\n  rose bc exemples/bonjour.rose -o bonjour.rosebc\\n  rose rvm bonjour.rosebc";
  return NULL;
}

void* cli_aide_aot(void) {
  return (void*)"";
  return NULL;
}

void* cli_aide_console(void) {
  return (void*)"rose console [fichier.rose]\\n\\nCe que ça fait : ouvre la console interactive. Vous tapez du code Rose, il\\nest exécuté tout de suite, et les définitions restent en mémoire. La\\ncommande :methode jit|aot|interprete change la méthode courante, affichée\\ndans l'invite.\\n\\nLimite : tout est perdu à la fermeture, sauf si vous utilisez :save.\\nLe moteur C0 lit un FICHIER SCRIPT (une ligne = une entrée) et affiche la\\ntranscription ; le terminal interactif (historique, complétion) n'est pas\\ncouvert.\\n\\nExemple :\\n  rose console script.txt\\n  rose repl script.txt";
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
  return NULL;
}

void* mc_hex_val(void* c) {
  return (void*)0;
  return NULL;
}

void* mc_elf_gabarit(void* imm) {
  return (void*)"";
  return NULL;
}

void* mc_menu_texte(void) {
  void* s = NULL;
  s = (void*)"";
  s = (void*)((long)(s) + (long)("Comment voulez-vous exécuter votre programme ?\\n"));
  s = (void*)((long)(s) + (long)("  1) Interprété       — démarrage immédiat, RIR mis en cache\\n"));
  s = (void*)((long)(s) + (long)("  2) JIT              — compile à chaud les boucles (rapide après warmup)\\n"));
  s = (void*)((long)(s) + (long)("  3) AOT natif        — binaire natif compilé à l'avance (le plus rapide)\\n"));
  s = (void*)((long)(s) + (long)("  4) Exécutable autonome — moteur+source dans un .exe (universel, ~5 Mo)\\n"));
  s = (void*)((long)(s) + (long)("  5) Transpiler       — générer du JS / Python / C lisible\\n"));
  s = (void*)((long)(s) + (long)("  6) Bytecode RVM     — .rosebc exécuté dans la JVM Rose\\n"));
  s = (void*)((long)(s) + (long)("Votre choix [1-6] : (aucun choix reçu — je prends le défaut : JIT)\\n"));
  s = (void*)((long)(s) + (long)("(méthode choisie : JIT)\\n"));
  return (void*)s;
  return NULL;
}

void* mc_tokens_du(void* src) {
  void* txt_p = NULL;
  void* col = NULL;
  void* ty = NULL;
  void* n = NULL;
  void* blocs = NULL;
  void* o = NULL;
  void* dc = NULL;
  void* bd = NULL;
  void* c = NULL;
  void* i = NULL;
  void* dl = NULL;
  void* txt = NULL;
  void* bf = NULL;
  void* out = NULL;
  void* l = NULL;
  void* out_p = NULL;
Liste* tmp218 = liste_new(1);
tmp218->data[0] = (long)"";
  out_p = (void*)tmp218;
  n = (void*)((Liste*)src)->len;
Liste* tmp219 = liste_new(1);
tmp219->data[0] = (long)"";
  blocs = (void*)tmp219;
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
  i = (void*)0;
  l = (void*)1;
  col = (void*)1;
  while ((long)((i < n))) {
    c = (void*)lsrc_bch(blocs, i);
    o = (void*)NULL;
    if ((long)((o == 10))) {
      l = (void*)((long)(l) + (long)(1));
      col = (void*)1;
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)((((o == 32) || (o == 9)) || (o == 13)))) {
        col = (void*)((long)(col) + (long)(1));
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((o == 35))) {
          while ((long)(((i < n) && (0 != 10)))) {
            i = (void*)((long)(i) + (long)(1));
            col = (void*)((long)(col) + (long)(1));
          }
        } else {
          if ((long)((o == 34))) {
            dl = (void*)l;
            dc = (void*)col;
            i = (void*)((long)(i) + (long)(1));
            col = (void*)((long)(col) + (long)(1));
Liste* tmp220 = liste_new(1);
tmp220->data[0] = (long)"";
            txt_p = (void*)tmp220;
            while ((long)(((i < n) && (0 != 34)))) {
liste_joindre((Liste*)txt_p, (long)lsrc_bch(blocs, i));
              txt_p;
              i = (void*)((long)(i) + (long)(1));
              col = (void*)((long)(col) + (long)(1));
            }
            txt = (void*)lsrc_rnat_join(txt_p, 1, ((Liste*)txt_p)->len);
            if ((long)((i < n))) {
              i = (void*)((long)(i) + (long)(1));
              col = (void*)((long)(col) + (long)(1));
            }
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(0) + (long)(":"))) + (long)(0))) + (long)(" chaine "))) + (long)(txt))) + (long)("\\n")));
            out_p;
          } else {
            if ((long)(((o >= 48) && (o <= 57)))) {
              dl = (void*)l;
              dc = (void*)col;
Liste* tmp221 = liste_new(1);
tmp221->data[0] = (long)"";
              txt_p = (void*)tmp221;
              while ((long)((((i < n) && (0 >= 48)) && (0 <= 57)))) {
liste_joindre((Liste*)txt_p, (long)lsrc_bch(blocs, i));
                txt_p;
                i = (void*)((long)(i) + (long)(1));
                col = (void*)((long)(col) + (long)(1));
              }
              txt = (void*)lsrc_rnat_join(txt_p, 1, ((Liste*)txt_p)->len);
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(0) + (long)(":"))) + (long)(0))) + (long)(" nombre "))) + (long)(txt))) + (long)("\\n")));
              out_p;
            } else {
              if ((long)(lsrc_est_suite(o))) {
                dl = (void*)l;
                dc = (void*)col;
Liste* tmp222 = liste_new(1);
tmp222->data[0] = (long)"";
                txt_p = (void*)tmp222;
                while ((long)(((i < n) && lsrc_est_suite(NULL)))) {
liste_joindre((Liste*)txt_p, (long)lsrc_bch(blocs, i));
                  txt_p;
                  i = (void*)((long)(i) + (long)(1));
                  col = (void*)((long)(col) + (long)(1));
                }
                txt = (void*)lsrc_rnat_join(txt_p, 1, ((Liste*)txt_p)->len);
                ty = (void*)"ident";
                if ((long)((((((((txt == "fn") || (txt == "retour")) || (txt == "si")) || (txt == "sinon")) || (txt == "tant_que")) || (txt == "vrai")) || (txt == "faux")))) {
                  ty = (void*)"mot";
                }
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(((long)(((long)(0) + (long)(":"))) + (long)(0))) + (long)(" "))) + (long)(ty))) + (long)(" "))) + (long)(txt))) + (long)("\\n")));
                out_p;
              } else {
                if ((long)((((c == ">") && (((long)(i) + (long)(1)) < n)) && (0 == 62)))) {
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(0) + (long)(":"))) + (long)(0))) + (long)(" >> >>\\n")));
                  out_p;
                  i = (void*)((long)(i) + (long)(2));
                  col = (void*)((long)(col) + (long)(2));
                } else {
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(((long)(((long)(0) + (long)(":"))) + (long)(0))) + (long)(" "))) + (long)(c))) + (long)(" "))) + (long)(c))) + (long)("\\n")));
                  out_p;
                  i = (void*)((long)(i) + (long)(1));
                  col = (void*)((long)(col) + (long)(1));
                }
              }
            }
          }
        }
      }
    }
  }
liste_joindre((Liste*)out_p, (long)((long)(0) + (long)(":1 eof \\n")));
  out_p;
  out = (void*)lsrc_rnat_join(out_p, 1, ((Liste*)out_p)->len);
  return (void*)out;
  return NULL;
}

void* mc_ast_du(void* src) {
  return (void*)"";
  return NULL;
}

void* mc_latex_du(void* rir, void* apercu) {
  void* v = NULL;
  v = (void*)mc_const_rir(rir);
  if ((long)((((Liste*)v)->len == 0))) {
    v = (void*)"0";
  }
  if ((long)((apercu == 1))) {
    return (void*)((long)(((long)("afficher(") + (long)(v))) + (long)(")\\n"));
  }
  return (void*)((long)(((long)("\\\\mathrm{afficher}\\\\left(") + (long)(v))) + (long)("\\\\right)\\n"));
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
  void* x = NULL;
  void* out = NULL;
  void* b = NULL;
  out = (void*)"";
  x = (void*)v;
  while ((long)((x > 0))) {
    b = (void*)((long)(x) % (long)(128));
    x = (void*)NULL;
    if ((long)((x > 0))) {
      b = (void*)((long)(b) + (long)(128));
    }
    out = (void*)((long)(out) + (long)(sw_octet(b)));
  }
  if ((long)((((Liste*)out)->len == 0))) {
    out = (void*)sw_octet(0);
  }
  return (void*)out;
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
  void* u = NULL;
  void* neg = NULL;
  void* n = NULL;
  neg = (void*)0;
  u = (void*)v;
  if ((long)((v < 0))) {
    neg = (void*)1;
    u = (void*)((long)(((long)(0) - (long)(v))) - (long)(1));
  }
  n = (void*)0;
  while ((long)((u >= 64))) {
    u = (void*)NULL;
    n = (void*)((long)(n) + (long)(1));
  }
  return (void*)((long)(n) + (long)(1));
  return NULL;
}

void* sw_chaine(void* s) {
  return (void*)"";
  return NULL;
}

void* sw_section(void* id, void* c) {
  return (void*)((long)(((long)(sw_octet(id)) + (long)(sw_uleb(((Liste*)c)->len)))) + (long)(c));
  return NULL;
}

void* sw_refus(void* cause) {
  NULL;
  NULL;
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
  return (void*)((long)(sw_octet(32)) + (long)(sw_uleb(i)));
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
  return (void*)((long)(((long)(sw_octet(41)) + (long)(sw_uleb(3)))) + (long)(sw_uleb(off)));
  return NULL;
}

void* sw_st64(void* off) {
  return (void*)"";
  return NULL;
}

void* sw_wrap(void) {
  return (void*)"";
  return NULL;
}

void* sw_fi_alloc(void) {
  return (void*)0;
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
  return (void*)4;
  return NULL;
}

void* sw_fi_lst_append(void) {
  return (void*)0;
  return NULL;
}

void* sw_verif_liste(void) {
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(sw_lget(0)) + (long)(sw_wrap()))) + (long)(sw_ld64(0)))) + (long)(sw_i64c(2)))) + (long)(sw_octet(82)))) + (long)(sw_octet(4)))) + (long)(sw_octet(64)))) + (long)(sw_octet(0)))) + (long)(sw_octet(11)));
  return NULL;
}

void* sw_tokens(void* s) {
  void* k = NULL;
  void* brut = NULL;
  void* cur = NULL;
  void* j = NULL;
  void* n = NULL;
  void* out = NULL;
  void* c = NULL;
Liste* tmp223 = liste_new(1);
tmp223->data[0] = (long)"";
  brut = (void*)tmp223;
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
Liste* tmp224 = liste_new(1);
tmp224->data[0] = (long)"";
  out = (void*)tmp224;
  k = (void*)1;
  while ((long)((k < ((Liste*)brut)->len))) {
liste_joindre((Liste*)out, (long)((Liste*)brut)->data[(long)k]);
    out;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)out;
  return NULL;
}

void* sw_opbin(void* op) {
  return (void*)0;
  return NULL;
}

void* sw_entier(void* s) {
  if ((long)((((((Liste*)s)->len > 1) && (((Liste*)s)->data[(long)0] == "-")) && (((Liste*)s)->data[(long)1] == "-")))) {
    return (void*)NULL;
  }
  return (void*)NULL;
  return NULL;
}

void* sw_slot_de(void* nom, void* noms) {
  void* k = NULL;
  k = (void*)0;
  while ((long)((((long)(k) + (long)(1)) < ((Liste*)noms)->len))) {
    if ((long)((((Liste*)noms)->data[(long)((long)(k) + (long)(1))] == nom))) {
      return (void*)k;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* sw_expr(void* t, void* p, void* base, void* res, void* noms) {
Liste* tmp225 = liste_new(1);
tmp225->data[0] = (long)"";
  return (void*)tmp225;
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
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(sw_i32c(0)) + (long)(sw_ld64(0)))) + (long)(sw_lset(1)))) + (long)(sw_i32c(0)))) + (long)(sw_lget(1)))) + (long)(sw_lget(0)))) + (long)(sw_octet(124)))) + (long)(sw_st64(0)))) + (long)(sw_lget(1)));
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
  return (void*)"";
  return NULL;
}

void* sw_lst_get_locaux(void) {
  return (void*)sw_octet(0);
  return NULL;
}

void* sw_lst_get_code(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_append_locaux(void) {
  return (void*)((long)(((long)(sw_octet(1)) + (long)(sw_octet(7)))) + (long)(sw_octet(126)));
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
  return (void*)octet_brut(((long)(v) % (long)(256)));
  return NULL;
}

void* sb_u32le(void* v) {
  return (void*)"";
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
Liste* tmp226 = liste_new(1);
tmp226->data[0] = (long)"";
  return (void*)tmp226;
  return NULL;
}

void* sb_lignes(void* s) {
  void* cur = NULL;
  void* j = NULL;
  void* n = NULL;
  void* lignes = NULL;
  void* c = NULL;
Liste* tmp227 = liste_new(1);
tmp227->data[0] = (long)"";
  lignes = (void*)tmp227;
  cur = (void*)"";
  j = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((j < n))) {
    c = (void*)((Liste*)s)->data[(long)j];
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
  return (void*)lignes;
  return NULL;
}

void* sb_nom_slot(void* ll, void* slot) {
  void* t = NULL;
  void* m = NULL;
  void* k = NULL;
  void* j = NULL;
  void* n = NULL;
  void* cherche = NULL;
  j = (void*)1;
  while ((long)((j < ((Liste*)ll)->len))) {
    t = (void*)((Liste*)ll)->data[(long)j];
    cherche = (void*)((long)(((long)("[") + (long)(0))) + (long)("]"));
    n = (void*)((Liste*)t)->len;
    m = (void*)((Liste*)cherche)->len;
    k = (void*)0;
    while ((long)((((long)(k) + (long)(m)) <= n))) {
      if ((long)((0 == cherche))) {
        return (void*)NULL;
      }
      k = (void*)((long)(k) + (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)((long)("$s") + (long)(0));
  return NULL;
}

void* sb_est_lit(void* e) {
  return (void*)0;
  return NULL;
}

void* sb_lit_chaine(void* tok) {
  void* f = NULL;
  void* suiv = NULL;
  void* q = NULL;
  void* n = NULL;
  void* d = NULL;
  void* out = NULL;
  void* i = NULL;
  void* c = NULL;
  n = (void*)((Liste*)tok)->len;
  d = (void*)0;
  f = (void*)n;
  q = (void*)octet_brut(34);
  if ((long)(((n >= 2) && (0 == q)))) {
    d = (void*)1;
    f = (void*)((long)(n) - (long)(1));
  }
  out = (void*)"";
  i = (void*)d;
  while ((long)((i < f))) {
    c = (void*)NULL;
    suiv = (void*)"";
    if ((long)((((long)(i) + (long)(1)) < f))) {
      suiv = (void*)NULL;
    }
    if ((long)(((c == octet_brut(92)) && (((Liste*)suiv)->len == 1)))) {
      if ((long)((suiv == "n"))) {
        out = (void*)((long)(out) + (long)(octet_brut(10)));
        i = (void*)((long)(i) + (long)(2));
      } else {
        if ((long)((suiv == "t"))) {
          out = (void*)((long)(out) + (long)(octet_brut(9)));
          i = (void*)((long)(i) + (long)(2));
        } else {
          if ((long)((suiv == "r"))) {
            out = (void*)((long)(out) + (long)(octet_brut(13)));
            i = (void*)((long)(i) + (long)(2));
          } else {
            if ((long)((suiv == octet_brut(92)))) {
              out = (void*)((long)(out) + (long)(octet_brut(92)));
              i = (void*)((long)(i) + (long)(2));
            } else {
              if ((long)((suiv == q))) {
                out = (void*)((long)(out) + (long)(q));
                i = (void*)((long)(i) + (long)(2));
              } else {
                out = (void*)((long)(out) + (long)(c));
                i = (void*)((long)(i) + (long)(1));
              }
            }
          }
        }
      }
    } else {
      out = (void*)((long)(out) + (long)(c));
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)out;
  return NULL;
}

void* sb_desc(void* src) {
Liste* tmp228 = liste_new(1);
tmp228->data[0] = (long)"";
  return (void*)tmp228;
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
  void* tt = NULL;
  void* j = NULL;
  void* kk = NULL;
  void* c = NULL;
  j = (void*)debut;
  c = (void*)0;
  while ((long)((j < fin))) {
    tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
    kk = (void*)"";
    if ((long)((((Liste*)tt)->len > 2))) {
      kk = (void*)((Liste*)tt)->data[(long)2];
    }
    if ((long)(sb_est_op(kk))) {
      if ((long)((c == num))) {
        return (void*)j;
      }
      c = (void*)((long)(c) + (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)fin;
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
  void* tt = NULL;
  void* sortie = NULL;
  void* j = NULL;
  void* kk = NULL;
  void* targ = NULL;
  j = (void*)deb;
  while ((long)((j < fin))) {
    tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
    kk = (void*)"";
    if ((long)((((Liste*)tt)->len > 2))) {
      kk = (void*)((Liste*)tt)->data[(long)2];
    }
    if ((long)(((kk == "saut_si_faux") || (kk == "saut_si_faux_abstrait")))) {
      sortie = (void*)sb_ligne_de_instr(ll, ops0, fin, NULL);
      if ((long)((sortie > j))) {
        j = (void*)sortie;
      }
    }
    if ((long)((kk == "saut"))) {
      targ = (void*)sb_ligne_de_instr(ll, ops0, fin, NULL);
      if ((long)((targ == cible_l))) {
        return (void*)j;
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* sb_compte(void* ll, void* ops0, void* debut, void* fin) {
  return (void*)0;
  return NULL;
}

void* sb_instrs(void* ll, void* ops0, void* debut, void* fin, void* noms, void* desc, void* base) {
  void* kind = NULL;
  void* b2 = NULL;
  void* j = NULL;
  void* cnt = NULL;
  void* ligne = NULL;
  void* tt = NULL;
  void* slot = NULL;
  void* sortie = NULL;
  void* ret = NULL;
  void* r = NULL;
  void* n = NULL;
  void* b1 = NULL;
  void* out = NULL;
  void* neg = NULL;
  void* k = NULL;
  void* ty = NULL;
  void* nom = NULL;
  void* d = NULL;
  void* di = NULL;
  void* nb = NULL;
  out = (void*)"";
  j = (void*)debut;
  cnt = (void*)0;
  while ((long)((j < fin))) {
    tt = (void*)sb_tokens(((Liste*)ll)->data[(long)j]);
    kind = (void*)"";
    if ((long)((((Liste*)tt)->len > 2))) {
      kind = (void*)((Liste*)tt)->data[(long)2];
    }
    ligne = (void*)1;
    ty = (void*)1;
    neg = (void*)0;
    di = (void*)((long)(((long)(base) + (long)(cnt))) + (long)(1));
    if ((long)(((di < ((Liste*)desc)->len) && (di >= 1)))) {
      d = (void*)sb_prend_desc(((Liste*)desc)->data[(long)di], ligne, ty);
      n = (void*)((Liste*)d)->len;
      b1 = (void*)0;
      b2 = (void*)0;
      k = (void*)0;
      while ((long)((k < n))) {
        if ((long)((0 == "|"))) {
          if ((long)((b1 == 0))) {
            b1 = (void*)k;
          } else {
            b2 = (void*)k;
          }
        }
        k = (void*)((long)(k) + (long)(1));
      }
      if ((long)((b1 > 0))) {
        ligne = (void*)NULL;
        ty = (void*)NULL;
        neg = (void*)NULL;
      }
    }
    if ((long)(((kind == "afficher_abstrait") || (kind == "afficher")))) {
      r = (void*)sb_expr(tt, 3, noms, ligne, ty, neg);
      out = (void*)((long)(((long)(((long)(((long)(out) + (long)(sb_octet(1)))) + (long)(sb_u32le(1)))) + (long)(0))) + (long)(sb_u32le(ligne)));
      cnt = (void*)((long)(cnt) + (long)(1));
    }
    if ((long)(((kind == "retour_abstrait") || (kind == "retour")))) {
      r = (void*)sb_expr(tt, 3, noms, ligne, ty, neg);
      out = (void*)((long)(((long)(((long)(((long)(out) + (long)(sb_octet(8)))) + (long)(sb_octet(1)))) + (long)(0))) + (long)(sb_u32le(ligne)));
      cnt = (void*)((long)(cnt) + (long)(1));
    }
    if ((long)((kind == "affect"))) {
      slot = (void*)NULL;
      nom = (void*)sb_nom_slot(noms, slot);
      r = (void*)sb_expr(tt, 6, noms, ligne, ty, neg);
      out = (void*)((long)(((long)(((long)(((long)(((long)(out) + (long)(sb_octet(3)))) + (long)(sb_u32le(((Liste*)nom)->len)))) + (long)(nom))) + (long)(0))) + (long)(sb_u32le(ligne)));
      cnt = (void*)((long)(cnt) + (long)(1));
    }
    if ((long)((kind == "expr"))) {
      r = (void*)sb_expr(tt, 3, noms, ligne, ty, neg);
      out = (void*)((long)(((long)(out) + (long)(sb_octet(9)))) + (long)(0));
      cnt = (void*)((long)(cnt) + (long)(1));
    }
    if ((long)(((kind == "saut_si_faux") || (kind == "saut_si_faux_abstrait")))) {
      ret = (void*)sb_cherche_retour(ll, ops0, ((long)(j) + (long)(1)), fin, j);
      if ((long)((ret >= 0))) {
        r = (void*)sb_expr(tt, 4, noms, ligne, ty, neg);
        nb = (void*)sb_compte(ll, ops0, ((long)(j) + (long)(1)), ret);
        out = (void*)((long)(((long)(((long)(((long)(((long)(out) + (long)(sb_octet(6)))) + (long)(0))) + (long)(sb_u32le(nb)))) + (long)(sb_instrs(ll, ops0, ((long)(j) + (long)(1)), ret, noms, desc, ((long)(base) + (long)(cnt)))))) + (long)(sb_u32le(ligne)));
        cnt = (void*)((long)(cnt) + (long)(1));
        j = (void*)ret;
      } else {
        sortie = (void*)sb_ligne_de_instr(ll, ops0, fin, NULL);
        r = (void*)sb_expr(tt, 4, noms, ligne, ty, neg);
        nb = (void*)sb_compte(ll, ops0, ((long)(j) + (long)(1)), sortie);
        out = (void*)((long)(((long)(((long)(((long)(((long)(((long)(out) + (long)(sb_octet(5)))) + (long)(0))) + (long)(sb_u32le(nb)))) + (long)(sb_instrs(ll, ops0, ((long)(j) + (long)(1)), sortie, noms, desc, ((long)(base) + (long)(cnt)))))) + (long)(sb_octet(0)))) + (long)(sb_u32le(ligne)));
        cnt = (void*)((long)(cnt) + (long)(1));
        j = (void*)((long)(sortie) - (long)(1));
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)out;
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
  return (void*)"";
  return NULL;
}

void* mc_elf_hex(void) {
  void* l = NULL;
Liste* tmp229 = liste_new(90);
tmp229->data[0] = (long)"7f454c460201010000000000000000000200b70001000000b00040000000000040000000000000000000000000000000000000004000380002000000000000000100000005000000000000000000000000004000000000000000400000000000cc220000";
tmp229->data[1] = (long)"00000000cc2200000000000000100000000000000100000006000000000000000000000000000060000000000000006000000000000000000000000000000000200000000010000000000000ea0340f9eb230091090280d20900acf22a0100f92b0500f9";
tmp229->data[2] = (long)"ffc33fd1ffc33fd1ffc310d1fe0300f9090080d20900acf2080090d20800acf2280100f9400580d200f07dd3eb07009472080094090080d20900acf2220140f9e10300aae00302aa4200018b220100f9c0035fd601f07d92220040f95f0400f1c0000054";
tmp229->data[3] = (long)"5f0800f1e1020054200440f900f07dd3c0035fd629f07d922a0540f9000080d20b0080d27f010aeb8a010054674100912c6967389f0102f1ab0000540d1080d28d010dcbbf0101f14b000054000400916b050091f4ffff1700f07dd3c0035fd6000080d2";
tmp229->data[4] = (long)"c0035fd609f07d92204140391f0002f10b0600541f8003f1eb0200541fc003f1cb03005421454039210002d122494039420002d1234d4039630002d1041e80d2000004cb040080d28400a0f2007c049b040082d2217c049b0000018b040880d2427c049b";
tmp229->data[5] = (long)"0000028b0000038b00f07dd3c0035fd621454039210002d1041880d2000004cb040880d2007c049b0000018b00f07dd3c0035fd621454039210002d122494039420002d1041c80d2000004cb040082d2007c049b040880d2217c049b0000018b0000028b";
tmp229->data[6] = (long)"00f07dd3c0035fd600f07dd3c0035fd621fc439342fc4393430001cb7f0000f18b00005405000014030080d22a000014030080d2280000140af07d924b0540f9ec0301aaed0302aa0e0080d20f0080d2100080d2140080d2df010deb2a030054ff010beb";
tmp229->data[7] = (long)"ea020054df010ceb61000054f0030faa340080d2f3410091516973383f0202f1eb0000543f8203f1eb0000543fc203f1eb000054920080d206000014320080d204000014520080d202000014720080d2ef01128bce050091e7ffff179f0200f160fbff54";
tmp229->data[8] = (long)"e30110cb7f0000f10bfbff546400038b8400048b8400048b84600091e00304aa090080d20900acf2220140f9e10300aae00302aa4200018b220100f9e50300aa210080d2a10000f9e10303aaa10400f9060080d2df0003eb0a0100540702068be7400091";
tmp229->data[9] = (long)"47696738c4400091a7682438c6040091f8ffff17a00040b2c0035fd606f07d92c20040f95f0800f16008005427fc4393cb0440f90e0080d20f0080d2ff010bebca050054f3410091d16873383f0202f1eb0000543f8203f1eb0000543fc203f1eb000054";
tmp229->data[10] = (long)"920080d206000014320080d204000014520080d202000014720080d2df0107eb80000054ef01128bce050091ebffff17000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9e30300aa240080d2640000f9e40312aa640400f9";
tmp229->data[11] = (long)"100080d21f0212eb0a010054f301108b73420091d1687338044200917168243810060091f8ffff17600040b2c0035fd6000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9e30300aa240080d2640000f9040080d2640400f9";
tmp229->data[12] = (long)"600040b2c0035fd6c30840f97f0000f12b01005421fc43932200018b4200028b4200028bc30c40f96200028b400040f9c0035fd6eb031eaacc0440f9ed0301aace0c40f9cf1040f9090080d23f010cebca0300542801098b0801088b0801088bd001088b";
tmp229->data[13] = (long)"100240f9a20940925f0400f121010054020a40925f0400f1c1000054e00310aae1030daa5d0100941f0000f1e1000054d001088b000240f91f000deb6000005429050091e9ffff172801098b0801088b0801088be001088b000040f9fe030baac0035fd6";
tmp229->data[14] = (long)"000080d2fe030baac0035fd6020840925f0400f141000054c0035fd603fc4393040080d27f0000f14b00005403000014240080d2e30303cb050080d2e60303aadf0000f1a0000054470180d2c608c79aa5040091fbffff17bf0000f141000054250080d2";
tmp229->data[15] = (long)"aa00048b0b0087d20b00acf26b010a8be60303aabf0000f140010054470180d2c108c79a2298079b42c000916b0500d162010039e60301aaa50400d1f6ffff179f0000f180000054a20580d26b0500d162010039421d009142fc43d342f07dd340400091";
tmp229->data[16] = (long)"090080d20900acf2220140f9e10300aae00302aa4200018b220100f9e50300aa220080d2a20000f9aa0400f9a7400091060080d2df000aebaa00005462696638e2682638c6040091fbffff17a00040b2c0035fd605f07d92e60301aaa80440f9a30840f9";
tmp229->data[17] = (long)"1f0103eb4a010054ab0c40f90c01088b8c010c8b8c010c8b6e010c8bc60100f908050091a80400f9280000146200038b5f2000f14a000054020180d2e30302aa6200038b4200028b4200028be00302aa090080d20900acf2220140f9e10300aae00302aa";
tmp229->data[18] = (long)"4200018b220100f9ea0300aaab0c40f90c0080d29f0108eb4a0100548d010c8bad010d8bad010d8b6e010d8bcf0140f94e010d8bcf0100f98c050091f6ffff170c01088b8c010c8b8c010c8b4e010c8bc60100f908050091a80400f9a30800f9aa0c00f9";
tmp229->data[19] = (long)"a0007fb2c0035fd605f07d92e60301aae70302aaa80440f9ad0840f9aa0c40f9ab1040f9ee030dcb1f010eeb6a0100540c01088b8c010c8b8c010c8b4e010c8bc60100f96e010c8bc70100f908050091a80400f92c000014cd010e8bae010d8bce010e8b";
tmp229->data[20] = (long)"ce010e8bc0010e8b090080d20900acf2220140f9e10300aae00302aa4200018b220100f9ef0300aa10000e8b0c0080d29f0108ebca01005489010c8b2901098b2901098b5101098b310240f9f201098b510200f97101098b310240f91202098b510200f9";
tmp229->data[21] = (long)"8c050091f2ffff170c01088b8c010c8b8c010c8bf2010c8b460200f912020c8b470200f908050091a80400f9e9030dcba90800f9af0c00f9b01000f9c0035fd6eb031eaa0cf07d92ed0301aa900540f98e0d40f98f1140f9090080d23f0110eb4a050054";
tmp229->data[22] = (long)"2801098b0801088b0801088bd101088b200240f9a20940925f0400f121010054020840925f0400f1c1000054e1030daa790000941f0000f10101005401000014d101088b200240f91f000deb6000005429050091e9ffff172a0500915f0110ebea010054";
tmp229->data[23] = (long)"48010a8b0801088b0801088b122100d1d101088b310240f9d301128b710200f9f101088b310240f9f301128b710200f94a050091f1ffff17100600d1900500f980017fb2fe030baac0035fd609f07d92210540f9020080d2030080d2240080d23f0000f1";
tmp229->data[24] = (long)"600300542001005425414039bfb400f1c1000054e4ff9fd2e4ffbff2e4ffdff2e4fffff2220080d25f0001ebaa0100544640009125696638bfc000f12b010054bfe400f1ec000054a5c000d1460180d2637c069b6300058b42040091f3ffff179f0000f1";
tmp229->data[25] = (long)"4a000054e30303cb60f07dd3c0035fd6020840925f0400f18100005406f07d92c80440f903000014060080d2080080d2220840925f0400f18100005427f07d92eb0440f903000014070080d20b0080d20a010b8b421d009142fc43d342f07dd342400091";
tmp229->data[26] = (long)"e00302aa090080d20900acf2220140f9e10300aae00302aa4200018b220100f9e50300aa210080d2a10000f9e1030aaaa10400f9020080d25f0008ebca00005443400091c4686338a468233842040091faffff1706410091020080d25f000bebea000054";
tmp229->data[27] = (long)"43400091e4686338c300028ba468233842040091f9ffff17a00040b2c0035fd606f07d9227f07d92c20440f9e30440f95f0003eb81010054ea0302aa020080d25f000aeb4a01005443400091c4686338e56863389f0005eb6100005442040091f8ffff17";
tmp229->data[28] = (long)"000080d2c0035fd6000180d2c0035fd6000080d2c0035fd6000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9010080d2010400f9000040b2c0035fd6001680d2090080d20900acf2220140f9e10300aa";
tmp229->data[29] = (long)"e00302aa4200018b220100f9410080d2010000f9010080d2010400f901ff9fd2e1ffbff2e1ffdff2e1fffff2010800f901c00091010c00f901c00191011000f900007fb2c0035fd6eb031eaa220840925f0400f1210300540cf07d922df07d928e0540f9";
tmp229->data[30] = (long)"880d40f90f0080d2ff010eeb4a040054e9010f8b2901098b2901098b0101098b200040f9020840925f0400f1a1000054e1030daab0ffff971f2000f160000054ef050091f1ffff17000180d2fe030baac0035fd6e30301aa0cf07d928e0540f9880d40f9";
tmp229->data[31] = (long)"0f0080d2ff010eeb4a010054e9010f8b2901098b2901098b0101098b200040f91f0003eb00feff54ef050091f6ffff17000080d2fe030baac0035fd600fc4393a80b80d2010000d4c0035fd60afc43932b0080d25f0102f14b0100544b0080d25f0120f1";
tmp229->data[32] = (long)"eb0000546b0080d20c0080d22c00a0f25f010ceb4b0000548b0080d2000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9e1030baa010400f97f0900f1200100547f0d00f1000200547f1100f180030054";
tmp229->data[33] = (long)"e1030aaa01400039000040b2c0035fd6020880d24309c29a64a8029b63000391840002910340003904440039000040b2c0035fd6020082d24309c29a020880d24409c29a85a8029b6690029b63800391a5000291c6000291034000390644003905480039";
tmp229->data[34] = (long)"000040b2c0035fd6020080d28200a0f24309c29a020082d24409c29a020880d24509c29aa6a8029b8794029b020880d26890029b63c00391c6000291e700029108010291034000390844003907480039064c0039000040b2c0035fd60afc4393000380d2";
tmp229->data[35] = (long)"090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9010400f9e1030aaa01400039000040b2c0035fd600fc439300f07dd3c0035fd600fc43931f0000f14a000054e00300cb00f07dd3c0035fd600fc439321fc4393";
tmp229->data[36] = (long)"1f0001eb4b000054e00301aa00f07dd3c0035fd600fc439321fc43931f0001eb4a000054e00301aa00f07dd3c0035fd60a0840925f0500f1600500545f0900f1e10900540bf07d926b0940f97f0100f12b0e00540c7683d20c00acf28d0140f96ef182d2";
tmp229->data[37] = (long)"2ebfaef2bf010eeb81000054800540f91f0000f121030054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9a10080d2010400f9810d80d201400039210d80d201440039610e80d201480039810e80d2";
tmp229->data[38] = (long)"014c0039a10c80d2015000398e0100f9800500f9000040b2700000140c5883d20c00acf28d0140f98eaf8bd2ce5aaef2bf010eeb81000054800540f91f0000f161030054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9";
tmp229->data[39] = (long)"210080d2010000f9c10080d2010400f9610c80d201400039010d80d201440039210c80d201480039210d80d2014c0039c10d80d201500039a10c80d2015400398e0100f9800500f9000040b24a0000140cd680d20c00acf28d0140f96e079fd28eb7baf2";
tmp229->data[40] = (long)"bf010eeb81000054800540f91f0000f161030054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9c10080d2010400f9a10c80d201400039c10d80d201440039810e80d201480039210d80d2014c0039";
tmp229->data[41] = (long)"a10c80d201500039410e80d2015400398e0100f9800500f9000040b2240000140c7483d20c00acf28d0140f94eb19cd2ee29a0f2bf010eeb81000054800540f91f0000f121030054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b";
tmp229->data[42] = (long)"220100f9210080d2010000f9a10080d2010400f9810e80d201400039210c80d201440039410c80d201480039810d80d2014c0039a10c80d2015000398e0100f9800500f9000040b2c0035fd61f0000f1600400540c6083d20c00acf28d0140f90e309ad2";
tmp229->data[43] = (long)"aefda1f2bf010eeb81000054800540f91f0000f1e1020054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9810080d2010400f9c10e80d201400039410e80d201440039210c80d201480039210d80d2";
tmp229->data[44] = (long)"014c00398e0100f9800500f9000040b2220000140c6481d20c00acf28d0140f94ed091d28eb8a1f2bf010eeb81000054800540f91f0000f1e1020054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9";
tmp229->data[45] = (long)"810080d2010400f9c10c80d201400039210c80d201440039a10e80d201480039010f80d2014c00398e0100f9800500f9000040b2c0035fd60cfc439309008ed20900acf22a0140f9ab828fd24be9aff22b37cff2ebc6f3f24a010b8b2a0100f9e0030aaa";
tmp229->data[46] = (long)"0bfc5ed300000bca2bb79cd28b9ca3f2abedc8f20bebf7f2007c0b9b0bfc5bd300000bca6b3d82d22b66a2f26b37c9f20b9af2f2007c0b9b0bfc5fd300000bca890500d18a01098a5f0100f160000054007ccc9b030000148a0500d100000a8a00f07dd3";
tmp229->data[47] = (long)"c0035fd60afc439309008ed20900acf22a0100f909008ed20900acf22a0140f9ab828fd24be9aff22b37cff2ebc6f3f24a010b8b2a0100f9e0030aaa0bfc5ed300000bca2bb79cd28b9ca3f2abedc8f20bebf7f2007c0b9b0bfc5bd300000bca6b3d82d2";
tmp229->data[48] = (long)"2b66a2f26b37c9f20b9af2f2007c0b9b0bfc5fd300000bca000080d2c0035fd6020840925f0c00f1e005005403fc4393060080d27f0000f14b00005403000014260080d2e30303cb07008ad20700acf2080080d2024099d24273a7f26908c29a2a8d029b";
tmp229->data[49] = (long)"ea0000f9e720009108050091e30309aa7f0000f1e1feff54000180d2007d009b00600091090080d20900acf2220140f9e10300aae00302aa4200018b220100f9620080d2020000f9060400f9080800f902008ad20200acf203600091e90308aa3f0100f1";
tmp229->data[50] = (long)"e00000544a0040f96a0000f94220009163200091290500d1f9ffff17000040b200007fb2c0035fd6e40301aae50300aa86f07d92a7f07d92c80440f9ea0440f9cb0840f9ec0840f91f010aebc1070054ed030baa7f010ceb4a000054ed030caaa3050091";
tmp229->data[51] = (long)"000180d2637c009b60600091090080d20900acf2220140f9e10300aae00302aa4200018b220100f9ee0300aa600080d2c00100f9c80500f9c0600091e1600091c2610091030080d20f0080d27f000deb6a0300547f000beb6a000054090040f902000014";
tmp229->data[52] = (long)"090080d27f000ceb6a0000542a0040f9020000140a0080d229010a8b29010f8b0a4099d24a73a7f23f010aeb8b00005429010acb2f0080d2020000140f0080d2490000f900200091212000914220009163040091e5ffff17ff0100f180000054200080d2";
tmp229->data[53] = (long)"400000f9ad050091cd0900f9c00140b200007fb2c0035fd67f010ceb40010054ca000054e00305aae10304aae8030aaaeb030caa1d000014e00304aae10305aa1a000014c0600091e1600091260080d2df000bebaa0000540020009121200091c6040091";
tmp229->data[54] = (long)"fbffff17e3030baa7f0000f1a0010054090040f9270040f93f0107eb60000054cb00005406000014002000d1212000d1630400d1f5ffff17e2ffff17e6ffff17e5ffff1706f07d9227f07d92ec0840f9000180d2607d009b00600091090080d20900acf2";
tmp229->data[55] = (long)"220140f9e10300aae00302aa4200018b220100f9ee0300aa600080d2c00100f9c80500f9c0600091e1600091c2610091030080d20f0080d27f000bebea020054090040f97f000ceb6a0000542a0040f9020000140a0080d229010acb29010fcb3f0100f1";
tmp229->data[56] = (long)"ca0000540a4099d24a73a7f229010a8b2f0080d2020000140f0080d2490000f900200091212000914220009163040091e9ffff17ed030baac26100912a0080d25f010deb8a000054422000914a050091fcffff17bf0500f1ed000054490040f93f0100f1";
tmp229->data[57] = (long)"81000054422000d1ad0500d1f9ffff17490040f93f0100f161000054000080d2c00500f9cd0900f9c00140b200007fb2c0035fd6020840925f0c00f18104005406f07d92c70840f9c80440f9e4040091020180d2847c029b80600091090080d20900acf2";
tmp229->data[58] = (long)"220140f9e10300aae00302aa4200018b220100f9ea0300aa610080d2410100f92b0080d201010bca410500f9470900f9c360009144610091050080d2bf0007ebea000054610040f9810000f96320009184200091a5040091f9ffff17400140b200007fb2";
tmp229->data[59] = (long)"c0035fd6e00300cbc0035fd6ff4300d1fe0300f9e40301aae50300aae00305aaedfeff97e50300aae00304aaeafeff97e40300aa86f07d92a7f07d92c80440f9e90440f9ca0840f9eb0840f91f0109eba00100540b010054e0ff9fd2e0ffbff2e0ffdff2";
tmp229->data[60] = (long)"e0fffff2fe0340f9ff430091c0035fd6200080d2fe0340f9ff430091c0035fd6ec030aaa5f010beb4a000054ec030baa8f0500d1020180d2e27d029bcd600091ad01028bee600091ce01028b000080d2ff0100f12b030054ff010aeb6a000054a20140f9";
tmp229->data[61] = (long)"02000014020080d2ff010beb6a000054c30140f902000014030080d25f0003eb200100546b000054200080d20a000014e0ff9fd2e0ffbff2e0ffdff2e0fffff205000014ad2100d1ce2100d1ef0500d1e7ffff171f0100f181000054fe0340f9ff430091";
tmp229->data[62] = (long)"c0035fd6e00300cbfe0340f9ff430091c0035fd626f07d9207f07d92c20440f9e30440f9040080d29f0002eb2a0200549f0003eb8a02005489400091c5686938e8686938bf0008eb00010054bf0008eb6b000054200080d2c0035fd6200080d2e00300cb";
tmp229->data[63] = (long)"c0035fd684040091efffff179f0003ebca000054200080d2e00300cbc0035fd6200080d2c0035fd6000080d2c0035fd6090280d20900acf2200140f9000400d11f0000f16b00005400f07dd3c0035fd6000080d2c0035fd602fc4393090280d20900acf2";
tmp229->data[64] = (long)"230140f9630400d15f0000f16b0500545f0003eb2a05005400fc439300040091090380d20900acf2290140f900f07dd32601008bc60040f9070080d2c26867385f0000f160000054e7040091fcffff17e01c009100fc43d300f07dd300400091090080d2";
tmp229->data[65] = (long)"0900acf2220140f9e10300aae00302aa4200018b220100f9ea0300aa210080d2410100f9e10307aa410500f9020080d25f0007ebca000054c4686238434000914469233842040091faffff17400140b281000014410a80d2e1030139e10d80d2e1070139";
tmp229->data[66] = (long)"610e80d2e10b0139a10c80d2e10f0139010480d2e1130139410780d2e1170139010480d2e11b0139a10c80d2e11f0139410e80d2e1230139410e80d2e1270139a10c80d2e12b0139a10e80d2e12f0139410e80d2e1330139010480d2e1370139400080d2";
tmp229->data[67] = (long)"e1030191c20180d2080880d2010000d4411c80d2e1030139011080d2e1070139811280d2e10b0139400080d2e1030191620080d2080880d2010000d4010480d2e1030139210d80d2e1070139c10d80d2e10b0139810c80d2e10f0139a10c80d2e1130139";
tmp229->data[68] = (long)"010f80d2e1170139010480d2e11b0139010d80d2e11f0139e10d80d2e1230139410e80d2e1270139610e80d2e12b0139010480d2e12f0139810c80d2e1330139a10c80d2e1370139610e80d2e13b0139010480d2e13f0139810d80d2e1430139210d80d2";
tmp229->data[69] = (long)"e1470139a10d80d2e14b0139210d80d2e14f0139810e80d2e1530139a10c80d2e1570139610e80d2e15b0139010480d2e15f0139810c80d2e1630139a10c80d2e1670139610e80d2e16b0139010480d2e16f0139210c80d2e1730139410e80d2e1770139";
tmp229->data[70] = (long)"e10c80d2e17b0139a10e80d2e17f0139a10d80d2e1830139a10c80d2e1870139c10d80d2e18b0139810e80d2e18f0139610e80d2e1930139410180d2e1970139400080d2e1030191c20480d2080880d2010000d4200080d2a80b80d2010000d4c0035fd6";
tmp229->data[71] = (long)"09f07d92270540f9060480d20600acf2020080d25f0007ebca0000544340009124696338c468223842040091faffff17050080d2c568223880f39fd2e0ffbff2e0ffdff2e0fffff2010480d20100acf2020080d2030080d2080780d2010000d4ea0300aa";
tmp229->data[72] = (long)"1f0000f1ab050054e0030aaa014080d20100acf2080a80d2010000d41f0000f1cb0400540b4680d20b00acf2670140f9e01c009100fc43d300f07dd300400091090080d20900acf2220140f9e10300aae00302aa4200018b220100f9eb0300aa060080d2";
tmp229->data[73] = (long)"df0007eb6a010054614100912100068be0030aaae80780d2010000d41f0000f1800000546b000054c600008bf5ffff17e0030aaa280780d2010000d4210080d2610100f9e10306aa610500f9600140b2c0035fd6000280d2090080d20900acf2220140f9";
tmp229->data[74] = (long)"e10300aae00302aa4200018b220100f9210080d2010000f9010080d2010400f9000040b2c0035fd6eb0301aa09f07d92270540f9060480d20600acf2020080d25f0007ebca0000544340009124696338c468223842040091faffff17050080d2c5682238";
tmp229->data[75] = (long)"80f39fd2e0ffbff2e0ffdff2e0fffff2010480d20100acf2224880d2833480d2080780d2010000d4ea0300aa1f0000f18b02005469f17d92270540f921410091060080d2df0007eb6a010054e0030aaae20006cb080880d2010000d41f0000f1ab000054";
tmp229->data[76] = (long)"e40300aa2100048bc600048bf5ffff17e0030aaa280780d2010000d4000080d2c0035fd6eb031eaa17f07d92f80640f9f90e40f91a0080d2610b80d2e1030139200080d2e1030191220080d2080880d2010000d45f0318ebca1200545f0300f140010054";
tmp229->data[77] = (long)"810580d2e1030139010480d2e1070139200080d2e1030191420080d2080880d2010000d442031a8b4200028b4200028b2203028b400040f9df0a00f180000054df0600f1e0080054540000141f0000f1600400540c6083d20c00acf28d0140f90e309ad2";
tmp229->data[78] = (long)"aefda1f2bf010eeb81000054800540f91f0000f1e1020054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9810080d2010400f9c10e80d201400039410e80d201440039210c80d201480039210d80d2";
tmp229->data[79] = (long)"014c00398e0100f9800500f9000040b2220000140c6481d20c00acf28d0140f94ed091d28eb8a1f2bf010eeb81000054800540f91f0000f1e1020054000380d2090080d20900acf2220140f9e10300aae00302aa4200018b220100f9210080d2010000f9";
tmp229->data[80] = (long)"810080d2010400f9c10c80d201400039210c80d201440039a10e80d201480039010f80d2014c00398e0100f9800500f9000040b209f07d922a0540f921410091050080d2bf000aeb8a060054200080d2420105cb080880d2010000d4e40300aa2100048b";
tmp229->data[81] = (long)"a500048bf7ffff1700fc4393e6030191e70306aa1f0000f1aa000054a10580d2e1000039e7040091e00300cb1f0000f1a1000054010680d2e1000039e704009118000014e3030291020080d21f0000f140010054410180d20408c19a8580019ba5c00091";
tmp229->data[82] = (long)"650000396304009142040091e00304aaf6ffff17640400d1050080d2bf0002ebea00005481004039e1000039e7040091840400d1a5040091f9ffff17e20006cb200080d2e1030191080880d2010000d45a0700916affff17a10b80d2e1030139200080d2";
tmp229->data[83] = (long)"e1030191220080d2080880d2010000d4410180d2e1030139200080d2e1030191220080d2080880d2010000d4fe030baac0035fd6e00700f9020840925f0c00f1000800545f0400f1a005005400fc4393e6030191e70306aa1f0000f1aa000054a10580d2";
tmp229->data[84] = (long)"e1000039e7040091e00300cb1f0000f1a1000054010680d2e1000039e704009118000014e3030291020080d21f0000f140010054410180d20408c19a8580019ba5c00091650000396304009142040091e00304aaf6ffff17640400d1050080d2bf0002eb";
tmp229->data[85] = (long)"ea00005481004039e1000039e7040091840400d1a5040091f9ffff17e20006cb200080d2e1030191080880d2010000d44f00001409f07d922a0540f921410091050080d2bf000aeb6a010054200080d2420105cb080880d2010000d41f0000f1ab000054";
tmp229->data[86] = (long)"e40300aa2100048ba500048bf5ffff173e00001409f07d922a0540f92b0940f92061009101008ad20100acf27f0100f1e0000054020040f9220000f900200091212000916b0500d1f9ffff172a0540f92b0940f90d008ad20d00acf20e008cd20e00acf2";
tmp229->data[87] = (long)"ec030baa9f0100f100020054a20140f9ad210091260180d2430180d24408c39a8588039ba5c00091ce0500d1c5010039e20304aac60400d1df0000f1e1feff548c0500d1f0ffff1702008cd20200acf2420400d1df0102ebca000054c30140397fc000f1";
tmp229->data[88] = (long)"61000054ce050091f7ffff175f0100f180000054a20580d2ce0500d1c201003902008cd20200acf242000ecb200080d2e1030eaa080880d2010000d401000014410180d2e1030139200080d2e1030191220080d2080880d2010000d4c0035fd6000080d2";
tmp229->data[89] = (long)"a80b80d2010000d4";
  l = (void*)tmp229;
  return (void*)l;
  return NULL;
}

void* g5_lay_v(void* k) {
  return (void*)0;
  return NULL;
}

void* RET_I(void) {
  return (void*)3596551104;
  return NULL;
}

void* SVC_I(void) {
  return (void*)0;
  return NULL;
}

void* addi(void* rd, void* rn, void* im) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2432696320) + (long)(im))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* addr(void* rd, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* andr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2315255808) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* cmpi(void* rn, void* im) {
  return (void*)((long)(((long)(((long)(((long)(4043309087) + (long)(im))) * (long)(1024))) + (long)(rn))) * (long)(32));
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
  return (void*)0;
  return NULL;
}

void* g4_entier_ou_zero(void* s) {
  return (void*)0;
  return NULL;
}

void* g4_lignes(void* s) {
Liste* tmp230 = liste_new(1);
tmp230->data[0] = (long)"";
  return (void*)tmp230;
  return NULL;
}

void* g4_pos(void* s, void* mot) {
  if ((long)((((Liste*)mot)->len == 0))) {
    return (void*)0;
  }
  return (void*)mc_scan_pos(s, mot, 0);
  return NULL;
}

void* g4_ratio_texte(void* tok) {
  void* a = NULL;
  void* neg = NULL;
  void* digits = NULL;
  void* peri = NULL;
  void* positions = NULL;
  void* chiffre = NULL;
  void* p = NULL;
  void* out = NULL;
  void* reste = NULL;
  void* i = NULL;
  void* fin = NULL;
  void* restes = NULL;
  void* ent = NULL;
  void* part = NULL;
  void* b = NULL;
  p = (void*)g4_pos(tok, "/");
  if ((long)((p < 0))) {
    return (void*)tok;
  }
  a = (void*)NULL;
  b = (void*)NULL;
  if ((long)((b == 0))) {
    return (void*)"0";
  }
  neg = (void*)0;
  if ((long)((a < 0))) {
    neg = (void*)1;
    a = (void*)((long)(0) - (long)(a));
  }
  ent = (void*)((long)(a) / (long)(b));
  reste = (void*)((long)(((long)(a) - (long)(ent))) * (long)(b));
  digits = (void*)"";
Liste* tmp231 = liste_new(1);
tmp231->data[0] = (long)0;
  restes = (void*)tmp231;
Liste* tmp232 = liste_new(1);
tmp232->data[0] = (long)0;
  positions = (void*)tmp232;
  peri = (void*)((long)(0) - (long)(1));
  while ((long)((((reste != 0) && (((Liste*)digits)->len < 200)) && (peri < 0)))) {
    i = (void*)0;
    while ((long)(((i < ((Liste*)restes)->len) && (peri < 0)))) {
      if ((long)((((Liste*)restes)->data[(long)i] == reste))) {
        peri = (void*)((Liste*)positions)->data[(long)i];
      }
      i = (void*)((long)(i) + (long)(1));
    }
    if ((long)((peri < 0))) {
liste_joindre((Liste*)restes, (long)reste);
      restes;
liste_joindre((Liste*)positions, (long)((Liste*)digits)->len);
      positions;
      reste = (void*)((long)(reste) * (long)(10));
      chiffre = (void*)((long)(reste) / (long)(b));
      reste = (void*)((long)(((long)(reste) - (long)(chiffre))) * (long)(b));
      digits = (void*)((long)(digits) + (long)(0));
    }
  }
  part = (void*)ent;
  if ((long)(((neg == 1) && (((Liste*)digits)->len > 0)))) {
    part = (void*)((long)(ent) + (long)(1));
  }
  out = (void*)NULL;
  if ((long)((((Liste*)digits)->len > 0))) {
    out = (void*)((long)(out) + (long)("."));
    fin = (void*)((Liste*)digits)->len;
    if ((long)((peri >= 0))) {
      fin = (void*)peri;
    }
    out = (void*)((long)(out) + (long)(0));
    if ((long)((peri >= 0))) {
      out = (void*)((long)(((long)(((long)(out) + (long)("["))) + (long)(0))) + (long)("]"));
    }
  }
  if ((long)((neg == 1))) {
    out = (void*)((long)("-") + (long)(out));
  }
  return (void*)out;
  return NULL;
}

void* g4_trim(void* s) {
  void* r = NULL;
  void* n = NULL;
  r = (void*)s;
  n = (void*)((Liste*)r)->len;
  while ((long)(((n > 0) && (0 == " ")))) {
    r = (void*)NULL;
    n = (void*)((Liste*)r)->len;
  }
  while ((long)(((n > 0) && (0 == " ")))) {
    r = (void*)NULL;
    n = (void*)((Liste*)r)->len;
  }
  return (void*)r;
  return NULL;
}

void* g5_alloc_inline(void) {
  g5_load(9, 1610612736);
  g5_emit(ldroff(2, 9, 0));
  g5_emit(orrr(1, 31, 0));
  g5_emit(orrr(0, 31, 2));
  g5_emit(addr(2, 2, 1));
  g5_emit(stroff(2, 9, 0));
  return (void*)0;
  return NULL;
}

void* g5_argoff(void* i, void* d) {
  return (void*)((long)(((long)(16) + (long)(8))) * (long)(((long)(((long)(((long)(((long)(g5_lay_v(0)) + (long)(g5_lay_v(2)))) * (long)(d))) + (long)(8))) + (long)(i))));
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
  void* g5_meta = NULL;
  void* g5_code = NULL;
liste_joindre((Liste*)g5_code, (long)0);
  g5_code;
liste_joindre((Liste*)g5_meta, (long)((long)(((long)(((long)("F") + (long)(0))) + (long)("|"))) + (long)(0)));
  g5_meta;
  return (void*)((long)(((Liste*)g5_code)->len) - (long)(1));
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
  void* t = NULL;
  void* j = NULL;
  void* vj = NULL;
  t = (void*)g5_tokens(op);
  if ((long)(((((Liste*)t)->len > 2) && (g5_sub(((Liste*)t)->data[(long)0], 0, 6) == "affect")))) {
    if ((long)(((((Liste*)t)->data[(long)1] == "slot") && (g4_entier_ou_zero(((Liste*)t)->data[(long)2]) == sl)))) {
      return (void*)1;
    }
  }
  vj = (void*)0;
  j = (void*)0;
  while ((long)((j < ((Liste*)t)->len))) {
    if ((long)((((Liste*)t)->data[(long)j] == "joindre"))) {
      vj = (void*)1;
    }
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)(((vj == 1) && (g5_op_slot(op, f, sl) == 1)))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* g5_op_app(void* op) {
  void* t = NULL;
  void* j = NULL;
  t = (void*)g5_tokens(op);
  j = (void*)0;
  while ((long)((j < ((Liste*)t)->len))) {
    if ((long)((((((Liste*)t)->data[(long)j] == "app") || (((Liste*)t)->data[(long)j] == "appel_rir")) || (((Liste*)t)->data[(long)j] == "appel")))) {
      return (void*)1;
    }
    j = (void*)((long)(j) + (long)(1));
  }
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
  return (void*)0;
  return NULL;
}

void* g5_const_clear(void* f) {
  void* g5_snostore = NULL;
table_inserer((Table*)g5_snostore, (const char*)"", (long)1);
  g5_snostore;
  return (void*)0;
  return NULL;
}

void* g5_cps(void* s) {
Liste* tmp233 = liste_new(1);
tmp233->data[0] = (long)0;
  return (void*)tmp233;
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
  void* r = NULL;
  r = (void*)sz;
  while ((long)((r > 4080))) {
    g5_emit(addi(31, 31, 4080));
    r = (void*)((long)(r) - (long)(4080));
  }
  if ((long)((r > 0))) {
    g5_emit(addi(31, 31, r));
  }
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
  return (void*)0;
  return NULL;
}

void* g5_emit_bigcmp(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_bigneg(void* lbl) {
  void* g5_run_aot = NULL;
  void* g5_replil = NULL;
  g5_mark(lbl);
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 3));
  g5_branch(101, ((long)(lbl) + (long)(3)));
  g5_emit(g5_masktag(6, 0));
  g5_emit(ldroff(7, 6, 16));
  g5_emit(ldroff(8, 6, 8));
  g5_emit(addi(4, 7, 1));
  g5_emit(movz(2, 8));
  g5_emit(mulr(4, 4, 2));
  g5_emit(addi(0, 4, 24));
  g5_alloc_inline();
  g5_emit(orrr(10, 31, 0));
  g5_emit(movz(1, 3));
  g5_emit(stroff(1, 10, 0));
  g5_emit(movz(11, 1));
  g5_emit(eorr(1, 8, 11));
  g5_emit(stroff(1, 10, 8));
  g5_emit(stroff(7, 10, 16));
  g5_emit(addi(3, 6, 24));
  g5_emit(addi(4, 10, 24));
  g5_emit(movz(5, 0));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(cmpr(5, 7));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(ldroff(1, 3, 0));
  g5_emit(stroff(1, 4, 0));
  g5_emit(addi(3, 3, 8));
  g5_emit(addi(4, 4, 8));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, ((long)(lbl) + (long)(1)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(g5_tag1(0, 10));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(3)));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(subsr(0, 31, 0));
    g5_branch(106, g5_replil);
  } else {
    g5_emit(subr(0, 31, 0));
  }
  g5_emit(RET_I());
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
  g5_emit(g5_asr3(2, 1));
  g5_load(0, ((long)(0) - (long)(100)));
  g5_load(1, 1610612768);
  g5_emit(movz(3, 0));
  g5_emit(movz(8, 53));
  g5_emit(SVC_I());
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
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
  return (void*)0;
  return NULL;
}

void* g5_emit_gc_restore(void* lbl) {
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
  g5_mark(lbl);
  g5_emit(g5_asr3(10, 1));
  g5_emit(g5_lsl3(10, 10));
  g5_emit(addr(10, 0, 10));
  g5_emit(cmpi(0, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(ldroff(0, 10, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_tascaseecrire(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_graine(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(10, 0));
  g5_load(9, 1610641408);
  g5_emit(stroff(10, 9, 0));
  g5_emit_rng_step();
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_hasard(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_idx(void* lbl) {
  void* lcopyd = NULL;
  void* g5_run_aot = NULL;
  void* ld3 = NULL;
  void* g5_RL = NULL;
  void* lcopy = NULL;
  void* lfound = NULL;
  void* ld2 = NULL;
  void* lscan = NULL;
  void* g5_replil = NULL;
  void* loob = NULL;
  void* ld1 = NULL;
  void* ldone = NULL;
  void* lrap = NULL;
  lscan = (void*)g5_next(1);
  lfound = (void*)g5_next(2);
  loob = (void*)g5_next(3);
  ld1 = (void*)g5_next(4);
  ld2 = (void*)g5_next(5);
  ld3 = (void*)g5_next(6);
  ldone = (void*)g5_next(7);
  lcopy = (void*)g5_next(8);
  lcopyd = (void*)g5_next(9);
  g5_mark(lbl);
  g5_emit(g5_masktag(6, 0));
  g5_emit(ldroff(2, 6, 0));
  g5_emit(cmpi(2, 2));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(g5_asr3(7, 1));
  g5_emit(ldroff(11, 6, 8));
  g5_emit(movz(14, 0));
  g5_emit(movz(15, 0));
  lrap = (void*)g5_next(1);
  g5_emit(movz(9, 32896));
  g5_emit(movk(9, 32896, 1));
  g5_emit(movk(9, 32896, 2));
  g5_emit(movk(9, 32896, 3));
  g5_mark(lrap);
  g5_emit(addi(17, 14, 8));
  g5_emit(cmpr(17, 7));
  g5_branch(112, lscan);
  g5_emit(addi(17, 15, 8));
  g5_emit(cmpr(17, 11));
  g5_branch(112, lscan);
  g5_emit(addr(17, 6, 15));
  g5_emit(ldroff(18, 17, 16));
  g5_emit(andr(18, 18, 9));
  g5_emit(cmpi(18, 0));
  g5_branch(101, lscan);
  g5_emit(addi(15, 15, 8));
  g5_emit(addi(14, 14, 8));
  g5_branch(0, lrap);
  g5_mark(lscan);
  g5_emit(cmpr(15, 11));
  g5_branch(110, loob);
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
  g5_emit(cmpr(14, 7));
  g5_branch(100, lfound);
  g5_emit(addr(15, 15, 18));
  g5_emit(addi(14, 14, 1));
  g5_branch(0, lscan);
  g5_mark(lfound);
  g5_load(0, 24);
  g5_alloc_inline();
  g5_emit(orrr(3, 31, 0));
  g5_emit(movz(4, 1));
  g5_emit(stroff(4, 3, 0));
  g5_emit(orrr(4, 31, 18));
  g5_emit(stroff(4, 3, 8));
  g5_emit(movz(16, 0));
  g5_mark(lcopy);
  g5_emit(cmpr(16, 18));
  g5_branch(110, lcopyd);
  g5_emit(addr(19, 15, 16));
  g5_emit(addi(19, 19, 16));
  g5_emit(ldrbr(17, 6, 19));
  g5_emit(addi(4, 16, 16));
  g5_emit(strbr(17, 3, 4));
  g5_emit(addi(16, 16, 1));
  g5_branch(0, lcopy);
  g5_mark(lcopyd);
  g5_emit(g5_tag1(0, 3));
  g5_emit(RET_I());
  g5_mark(loob);
  g5_load(0, 24);
  g5_alloc_inline();
  g5_emit(orrr(3, 31, 0));
  g5_emit(movz(4, 1));
  g5_emit(stroff(4, 3, 0));
  g5_emit(movz(4, 0));
  g5_emit(stroff(4, 3, 8));
  g5_emit(g5_tag1(0, 3));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(ldroff(3, 6, 16));
  g5_emit(cmpi(3, 0));
  g5_branch(111, ((long)(lbl) + (long)(3)));
  g5_emit(g5_asr3(1, 1));
  if ((long)((g5_run_aot == 1))) {
    g5_emit(ldroff(2, 6, 8));
    g5_emit(cmpr(1, 2));
    g5_branch(102, g5_replil);
  }
  g5_emit(addr(2, 1, 1));
  g5_emit(addr(2, 2, 2));
  g5_emit(addr(2, 2, 2));
  g5_emit(ldroff(3, 6, 24));
  g5_emit(addr(2, 3, 2));
  g5_emit(ldroff(0, 2, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(orrr(11, 31, 30));
  g5_emit(ldroff(12, 6, 8));
  g5_emit(orrr(13, 31, 1));
  g5_emit(ldroff(14, 6, 24));
  g5_emit(ldroff(15, 6, 32));
  g5_emit(movz(9, 0));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(cmpr(9, 12));
  g5_branch(110, ((long)(lbl) + (long)(7)));
  g5_emit(addr(8, 9, 9));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(16, 14, 8));
  g5_emit(ldroff(16, 16, 0));
  g5_emit(g5_tagbits(2, 13));
  g5_emit(cmpi(2, 1));
  g5_branch(101, ((long)(lbl) + (long)(6)));
  g5_emit(g5_tagbits(2, 16));
  g5_emit(cmpi(2, 1));
  g5_branch(101, ((long)(lbl) + (long)(6)));
  g5_emit(orrr(0, 31, 16));
  g5_emit(orrr(1, 31, 13));
  g5_branch(1, ((Liste*)g5_RL)->data[(long)13]);
  g5_emit(cmpi(0, 0));
  g5_branch(101, ((long)(lbl) + (long)(5)));
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(addr(16, 14, 8));
  g5_emit(ldroff(0, 16, 0));
  g5_emit(cmpr(0, 13));
  g5_branch(100, ((long)(lbl) + (long)(5)));
  g5_emit(addi(9, 9, 1));
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(addr(8, 9, 9));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(8, 8, 8));
  g5_emit(addr(0, 15, 8));
  g5_emit(ldroff(0, 0, 0));
  g5_emit(orrr(30, 31, 11));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(7)));
  g5_emit(movz(0, 0));
  g5_emit(orrr(30, 31, 11));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_inser(void* lbl) {
  void* g5_RL = NULL;
  void* lsc = NULL;
  void* lsa = NULL;
  void* lsi = NULL;
  void* lsk = NULL;
  void* lsf = NULL;
  g5_mark(lbl);
  g5_emit(g5_masktag(5, 0));
  g5_emit(orrr(6, 31, 1));
  g5_emit(orrr(7, 31, 2));
  lsi = (void*)g5_next(1);
  lsa = (void*)g5_next(2);
  lsc = (void*)g5_next(3);
  lsf = (void*)g5_next(4);
  lsk = (void*)g5_next(5);
  g5_emit(ldroff(8, 5, 8));
  g5_emit(ldroff(10, 5, 24));
  g5_emit(ldroff(11, 5, 32));
  g5_emit(g5_tagbits(21, 6));
  g5_emit(cmpi(21, 0));
  g5_branch(101, lsk);
  g5_emit(g5_asr3(22, 6));
  g5_emit(ldroff(23, 5, 40));
  g5_emit(cmpr(22, 23));
  g5_branch(113, lsk);
  g5_emit(orrr(24, 31, 22));
  g5_emit(stroff(24, 5, 40));
  g5_branch(0, lsa);
  g5_mark(lsk);
  g5_emit(orrr(20, 31, 30));
  g5_emit(movz(9, 0));
  g5_mark(lsi);
  g5_emit(cmpr(9, 8));
  g5_branch(110, lsa);
  g5_emit(addr(12, 9, 9));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(16, 10, 12));
  g5_emit(ldroff(0, 16, 0));
  g5_emit(g5_tagbits(2, 6));
  g5_emit(cmpi(2, 1));
  g5_branch(101, lsc);
  g5_emit(g5_tagbits(2, 16));
  g5_emit(cmpi(2, 1));
  g5_branch(101, lsc);
  g5_emit(orrr(0, 31, 16));
  g5_emit(orrr(1, 31, 6));
  g5_branch(1, ((Liste*)g5_RL)->data[(long)13]);
  g5_emit(cmpi(0, 0));
  g5_branch(101, lsf);
  g5_branch(0, lsc);
  g5_mark(lsc);
  g5_emit(addr(16, 10, 12));
  g5_emit(ldroff(0, 16, 0));
  g5_emit(cmpr(0, 6));
  g5_branch(100, lsf);
  g5_emit(addi(9, 9, 1));
  g5_branch(0, lsi);
  g5_mark(lsf);
  g5_emit(addr(16, 11, 12));
  g5_emit(stroff(7, 16, 0));
  g5_emit(orrr(30, 31, 20));
  g5_emit(orrr(0, 5, 1));
  g5_emit(RET_I());
  g5_mark(lsa);
  g5_emit(ldroff(13, 5, 16));
  g5_emit(ldroff(10, 5, 24));
  g5_emit(ldroff(11, 5, 32));
  g5_emit(subr(14, 31, 13));
  g5_emit(cmpr(8, 14));
  g5_branch(110, ((long)(lbl) + (long)(1)));
  g5_emit(addr(12, 8, 8));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(14, 10, 12));
  g5_emit(stroff(6, 14, 0));
  g5_emit(addr(14, 11, 12));
  g5_emit(stroff(7, 14, 0));
  g5_emit(addi(8, 8, 1));
  g5_emit(stroff(8, 5, 8));
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(addr(13, 14, 14));
  g5_emit(addr(14, 13, 13));
  g5_emit(addr(14, 14, 14));
  g5_emit(addr(14, 14, 14));
  g5_emit(addr(0, 14, 14));
  g5_alloc_inline();
  g5_emit(orrr(15, 31, 0));
  g5_emit(addr(16, 0, 14));
  g5_emit(movz(12, 0));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(cmpr(12, 8));
  g5_branch(110, ((long)(lbl) + (long)(3)));
  g5_emit(addr(9, 12, 12));
  g5_emit(addr(9, 9, 9));
  g5_emit(addr(9, 9, 9));
  g5_emit(addr(17, 10, 9));
  g5_emit(ldroff(17, 17, 0));
  g5_emit(addr(18, 15, 9));
  g5_emit(stroff(17, 18, 0));
  g5_emit(addr(17, 11, 9));
  g5_emit(ldroff(17, 17, 0));
  g5_emit(addr(18, 16, 9));
  g5_emit(stroff(17, 18, 0));
  g5_emit(addi(12, 12, 1));
  g5_branch(0, ((long)(lbl) + (long)(2)));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(addr(12, 8, 8));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(18, 15, 12));
  g5_emit(stroff(6, 18, 0));
  g5_emit(addr(18, 16, 12));
  g5_emit(stroff(7, 18, 0));
  g5_emit(addi(8, 8, 1));
  g5_emit(stroff(8, 5, 8));
  g5_emit(subr(9, 31, 13));
  g5_emit(stroff(9, 5, 16));
  g5_emit(stroff(15, 5, 24));
  g5_emit(stroff(16, 5, 32));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(RET_I());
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
  return (void*)0;
  return NULL;
}

void* g5_emit_max(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_min(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  g5_emit(g5_asr3(1, 1));
  g5_emit(cmpr(0, 1));
  g5_branch(111, ((long)(lbl) + (long)(1)));
  g5_emit(orrr(0, 31, 1));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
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
  void* g5_aot_script = NULL;
  void* g5_execve_l = NULL;
  g5_mark(lbl);
  g5_make_str(g5_aot_script);
  g5_branch(1, g5_execve_l);
  g5_emit(g5_asr3(0, 0));
  g5_emit(movz(8, 93));
  g5_emit(SVC_I());
  g5_emit(RET_I());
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
  g5_load(9, 1610641408);
  g5_emit(ldroff(10, 9, 0));
  g5_emit(movz(11, 31765));
  g5_emit(movk(11, 32586, 1));
  g5_emit(movk(11, 31161, 2));
  g5_emit(movk(11, 40503, 3));
  g5_emit(addr(10, 10, 11));
  g5_emit(stroff(10, 9, 0));
  g5_emit(orrr(0, 31, 10));
  g5_emit_rng_core(0, 11);
  return (void*)0;
  return NULL;
}

void* g5_emit_sous(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_strcmp(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_streq(void* lbl) {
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
  return (void*)0;
  return NULL;
}

void* g5_emit_table(void* lbl) {
  g5_mark(lbl);
  g5_load(0, 176);
  g5_alloc_inline();
  g5_load(1, 2);
  g5_emit(stroff(1, 0, 0));
  g5_emit(movz(1, 0));
  g5_emit(stroff(1, 0, 8));
  g5_load(1, ((long)(0) - (long)(8)));
  g5_emit(stroff(1, 0, 16));
  g5_emit(addi(1, 0, 48));
  g5_emit(stroff(1, 0, 24));
  g5_emit(addi(1, 0, 112));
  g5_emit(stroff(1, 0, 32));
  g5_load(1, 9223372036854775807);
  g5_emit(stroff(1, 0, 40));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_type(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_tagbits(10, 0));
  g5_emit(cmpi(10, 1));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(cmpi(10, 2));
  g5_branch(101, ((long)(lbl) + (long)(2)));
  g5_emit(g5_masktag(11, 0));
  g5_emit(ldroff(11, 11, 16));
  g5_emit(cmpi(11, 0));
  g5_branch(111, ((long)(lbl) + (long)(3)));
  g5_make_str("liste");
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_make_str("chaine");
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_make_str("entier");
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_make_str("table");
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_est_bool(void* t, void* p, void* f) {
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
  return (void*)0;
  return NULL;
}

void* g5_hasbig(void* t, void* p, void* f) {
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
  return (void*)0;
  return NULL;
}

void* g5_load(void* rd, void* v) {
  void* neg = NULL;
  void* c1 = NULL;
  void* c3 = NULL;
  void* c0 = NULL;
  void* u = NULL;
  void* c2 = NULL;
  u = (void*)v;
  neg = (void*)0;
  if ((long)((u < 0))) {
    neg = (void*)1;
    u = (void*)((long)(0) - (long)(u));
  }
  c0 = (void*)((long)(u) % (long)(65536));
  c1 = (void*)((long)(0) % (long)(65536));
  c2 = (void*)((long)(0) % (long)(65536));
  c3 = (void*)((long)(0) % (long)(65536));
  if ((long)((neg == 1))) {
    c0 = (void*)((long)(65536) - (long)(c0));
    c1 = (void*)((long)(65535) - (long)(c1));
    c2 = (void*)((long)(65535) - (long)(c2));
    c3 = (void*)((long)(65535) - (long)(c3));
    if ((long)((c0 >= 65536))) {
      c0 = (void*)((long)(c0) - (long)(65536));
      c1 = (void*)((long)(c1) + (long)(1));
    }
    if ((long)((c1 >= 65536))) {
      c1 = (void*)((long)(c1) - (long)(65536));
      c2 = (void*)((long)(c2) + (long)(1));
    }
    if ((long)((c2 >= 65536))) {
      c2 = (void*)((long)(c2) - (long)(65536));
      c3 = (void*)((long)(c3) + (long)(1));
    }
    if ((long)((c3 >= 65536))) {
      c3 = (void*)0;
    }
  }
  g5_emit(movz(rd, c0));
  if ((long)((c1 != 0))) {
    g5_emit(movk(rd, c1, 1));
  }
  if ((long)((c2 != 0))) {
    g5_emit(movk(rd, c2, 2));
  }
  if ((long)((c3 != 0))) {
    g5_emit(movk(rd, c3, 3));
  }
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
  return (void*)((long)(((long)(((long)(3544448000) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* g5_lsrk(void* rd, void* rn, void* k) {
  return (void*)0;
  return NULL;
}

void* g5_reciproke(void* c) {
  void* m = NULL;
  void* ok = NULL;
  void* bit = NULL;
  void* j = NULL;
  void* vide = NULL;
  void* res = NULL;
  void* trop = NULL;
  void* qb = NULL;
  void* s = NULL;
  void* i = NULL;
  void* mc = NULL;
  void* r = NULL;
  void* nb = NULL;
  void* lim = NULL;
Liste* tmp234 = liste_new(1);
tmp234->data[0] = (long)0;
  vide = (void*)tmp234;
  s = (void*)1;
  while ((long)((s <= 62))) {
    ok = (void*)0;
    if ((long)((s >= 57))) {
      ok = (void*)1;
    } else {
      lim = (void*)1;
      j = (void*)0;
      while ((long)(((long)((j < s)) + (long)(4)))) {
        lim = (void*)((long)(lim) * (long)(2));
        j = (void*)((long)(j) + (long)(1));
      }
      if ((long)((c <= lim))) {
        ok = (void*)1;
      }
    }
    if ((long)((ok == 1))) {
      m = (void*)0;
      r = (void*)0;
      i = (void*)0;
      nb = (void*)((long)(64) + (long)(s));
      trop = (void*)0;
      while ((long)(((i <= nb) && (trop == 0)))) {
        bit = (void*)0;
        if ((long)((i == 0))) {
          bit = (void*)1;
        }
        r = (void*)((long)(((long)(r) * (long)(2))) + (long)(bit));
        qb = (void*)0;
        if ((long)((r >= c))) {
          r = (void*)((long)(r) - (long)(c));
          qb = (void*)1;
        }
        if ((long)((m >= 4611686018427387904))) {
          trop = (void*)1;
        } else {
          m = (void*)((long)(((long)(m) * (long)(2))) + (long)(qb));
        }
        i = (void*)((long)(i) + (long)(1));
      }
      if ((long)((trop == 0))) {
        mc = (void*)m;
        if ((long)((r > 0))) {
          mc = (void*)((long)(m) + (long)(1));
        }
        if ((long)((mc < 4611686018427387904))) {
Liste* tmp235 = liste_new(1);
tmp235->data[0] = (long)0;
          res = (void*)tmp235;
liste_joindre((Liste*)res, (long)0);
          res;
liste_joindre((Liste*)res, (long)0);
          res;
          return (void*)res;
        }
      }
    }
    s = (void*)((long)(s) + (long)(1));
  }
  return (void*)vide;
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
  return (void*)0;
  return NULL;
}

void* g5_next(void* k) {
  return (void*)0;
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
Liste* tmp236 = liste_new(1);
tmp236->data[0] = (long)0;
  return (void*)tmp236;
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
  void* p = NULL;
  p = (void*)g4_pos(s, "/");
  if ((long)((p < 0))) {
    return (void*)g4_entier_ou_zero(s);
  }
  return (void*)g4_entier_ou_zero(g5_sub(s, 0, p));
  return NULL;
}

void* g5_set_globaux(void* noms, void* gl) {
  void* g5_gnams = NULL;
  void* ix = NULL;
  void* nm = NULL;
  void* q = NULL;
  void* p = NULL;
  void* res = NULL;
  void* pad = NULL;
  void* g5_gtab = NULL;
  void* ln = NULL;
  pad = (void*)((long)(((long)(" ") + (long)(gl))) + (long)(" "));
  res = (void*)"";
  p = (void*)0;
  ln = (void*)((Liste*)noms)->len;
  while ((long)((p < ln))) {
    if ((long)((0 == "["))) {
      q = (void*)((long)(p) + (long)(1));
      while ((long)(((q < ln) && (0 != "]")))) {
        q = (void*)((long)(q) + (long)(1));
      }
      ix = (void*)NULL;
      p = (void*)((long)(q) + (long)(1));
      while ((long)(((p < ln) && (0 == " ")))) {
        p = (void*)((long)(p) + (long)(1));
      }
      q = (void*)p;
      while ((long)(((q < ln) && (0 != " ")))) {
        q = (void*)((long)(q) + (long)(1));
      }
      nm = (void*)NULL;
      if ((long)((g4_pos(pad, ((long)(((long)(" ") + (long)(ix))) + (long)(" "))) >= 0))) {
        if ((long)((((Liste*)res)->len > 0))) {
          res = (void*)((long)(res) + (long)("|"));
        }
        res = (void*)((long)(((long)(((long)(res) + (long)(ix))) + (long)(":"))) + (long)(nm));
      }
      p = (void*)q;
    } else {
      p = (void*)((long)(p) + (long)(1));
    }
  }
liste_joindre((Liste*)g5_gnams, (long)res);
  g5_gnams;
table_inserer((Table*)g5_gtab, (const char*)((long)(((Liste*)g5_gtab)->len) + (long)(1)), (long)g5_table_noms(res));
  g5_gtab;
  return (void*)0;
  return NULL;
}

void* g5_skip_expr(void* t, void* p0) {
  return (void*)0;
  return NULL;
}

void* g5_table_noms(void* s) {
Table* tmp237 = table_new();
  return (void*)tmp237;
  return NULL;
}

void* g5_slot_of(void* f, void* nom) {
  return (void*)0;
  return NULL;
}

void* g5_slotoff(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_sub(void* s, void* a, void* b) {
  void* g5_err = NULL;
  void* deb = NULL;
  void* n = NULL;
  void* fin = NULL;
  if ((long)((((a < 0) || (b < 0)) || (a > b)))) {
liste_joindre((Liste*)g5_err, (long)((long)(((long)(((long)(((long)(((long)(((long)("sous_chaine invalide : ") + (long)(0))) + (long)(".."))) + (long)(0))) + (long)(" sur "))) + (long)(0))) + (long)(" octets")));
    g5_err;
    return (void*)"";
  }
  n = (void*)((Liste*)s)->len;
  fin = (void*)b;
  if ((long)((fin > n))) {
    fin = (void*)n;
  }
  deb = (void*)a;
  if ((long)((deb > n))) {
    deb = (void*)n;
  }
  return (void*)NULL;
  return NULL;
}

void* g5_tag1(void* rd, void* rn) {
  return (void*)0;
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
  return (void*)0;
  return NULL;
}

void* g5_tokens(void* s) {
Liste* tmp238 = liste_new(1);
tmp238->data[0] = (long)"";
  return (void*)tmp238;
  return NULL;
}

void* g5_unescape(void* tok) {
  return (void*)"";
  return NULL;
}

void* g5_utf8(void* cp) {
Liste* tmp239 = liste_new(1);
tmp239->data[0] = (long)0;
  return (void*)tmp239;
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
  return (void*)((long)(((long)(((long)(((long)(((long)(960495616) + (long)(off))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rt));
  return NULL;
}

void* ldrbr(void* rt, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* ldroff(void* rt, void* rn, void* off) {
  return (void*)((long)(((long)(((long)(((long)(((long)(4181721088) + (long)(0))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rt));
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
  return (void*)((long)(((long)(((long)(3531603968) + (long)(im))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* msubr(void* rd, void* rn, void* rm, void* ra) {
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(2600501248) + (long)(rm))) * (long)(65536))) + (long)(ra))) * (long)(1024))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* mulr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2600500224) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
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
  return (void*)0;
  return NULL;
}

void* subr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(3405774848) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* u16le(void* v) {
  return (void*)"";
  return NULL;
}

void* u32le(void* v) {
  void* b2 = NULL;
  void* v1 = NULL;
  void* b3 = NULL;
  void* v2 = NULL;
  void* b1 = NULL;
  void* b0 = NULL;
  void* v3 = NULL;
  b0 = (void*)((long)(v) % (long)(256));
  v1 = (void*)NULL;
  b1 = (void*)((long)(v1) % (long)(256));
  v2 = (void*)NULL;
  b2 = (void*)((long)(v2) % (long)(256));
  v3 = (void*)NULL;
  b3 = (void*)((long)(v3) % (long)(256));
  return (void*)((long)(((long)(((long)(octet_brut(b0)) + (long)(octet_brut(b1)))) + (long)(octet_brut(b2)))) + (long)(octet_brut(b3)));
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
  return (void*)((long)(((long)(((long)(((long)(((long)(2613083136) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
  return NULL;
}

void* addsr(void* rd, void* rn, void* rm) {
  return (void*)0;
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
  return (void*)((long)(((long)(((long)(((long)(((long)(4167067648) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rt));
  return NULL;
}

void* strxr(void* rt, void* rn, void* rm) {
  return (void*)0;
  return NULL;
}

void* ea_rir_vers_elf(void* rir) {
  void* g5_err = NULL;
  void* g5_supprl = NULL;
  void* g5_mmap_l = NULL;
  void* g5_bigmull = NULL;
  void* printl = NULL;
  void* g5_stub0l = NULL;
  void* g5_clexl = NULL;
  void* g5_joindrel = NULL;
  void* g5_lenl = NULL;
  void* g5_chmod_l = NULL;
  void* g5_octetll = NULL;
  void* g5_streql = NULL;
  void* g5_gcrest_l = NULL;
  void* g5_taslire_l = NULL;
  void* g5_bigprol = NULL;
  void* i = NULL;
  void* g5_bigaddl = NULL;
  void* g5_chbigl = NULL;
  void* g5_tasall_l = NULL;
  void* g5_cheminl = NULL;
  void* exitl = NULL;
  void* g5_tamponl = NULL;
  void* g5_stubsl = NULL;
  void* g5_entierl = NULL;
  void* g5_sousl = NULL;
  void* g5_lireoct_l = NULL;
  void* g5_typel = NULL;
  void* g5_lire_l = NULL;
  void* g5_plist_l = NULL;
  void* g5_mprotect_l = NULL;
  void* g5_maxl = NULL;
  void* g5_gcsave_l = NULL;
  void* nfn = NULL;
  void* g5_chbooll = NULL;
  void* g5_replil = NULL;
  void* g5_patche = NULL;
  void* g5_allocl = NULL;
  void* g5_bigcmpl = NULL;
  void* g5_quitl = NULL;
  void* g5_catl = NULL;
  void* g5_carl = NULL;
  void* g5_strcmpl = NULL;
  void* g5_chl = NULL;
  void* g5_gcalloue_l = NULL;
  void* g5_gcliber_l = NULL;
  void* g5_fn = NULL;
  void* g5_argument_l = NULL;
  void* g5_gcstats_l = NULL;
  void* g5_tasecrire_l = NULL;
  void* g5_parl = NULL;
  void* g5_absl = NULL;
  void* g5_grainel = NULL;
  void* g5_ecrire_l = NULL;
  void* g5_nbargs_l = NULL;
  void* principal = NULL;
  void* g5_bignegl = NULL;
  void* g5_ordl = NULL;
  void* g5_hasardl = NULL;
  void* g5_idxl = NULL;
  void* g5_next_tab = NULL;
  void* g5_tablel = NULL;
  void* g5_run_aot = NULL;
  void* k = NULL;
  void* g5_lctr = NULL;
  void* g5_viderl = NULL;
  void* g5_tascaselire_l = NULL;
  void* g5_execve_l = NULL;
  void* g5_tascaseecrire_l = NULL;
  void* g5_inserrel = NULL;
  void* g5_minl = NULL;
  g5_lctr = (void*)0;
Table* tmp240 = table_new();
  g5_next_tab = (void*)tmp240;
  nfn = (void*)g5_parse(rir);
  principal = (void*)0;
  i = (void*)0;
  while ((long)((i < nfn))) {
    if ((long)((((Liste*)g5_fn)->data[(long)i] == "$principal"))) {
      principal = (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  printl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 14))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_plist_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_allocl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_lenl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 6))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_ordl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 3))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_sousl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 10))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_idxl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 7))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_chl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 2))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_joindrel = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 7))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_inserrel = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 5))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_supprl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 7))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_entierl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 4))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_catl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 8))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_streql = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 3))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_stub0l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_stubsl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_tablel = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_clexl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 8))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_nbargs_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 4))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_argument_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 6))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_lire_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 12))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_lireoct_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 12))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_ecrire_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 8))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_mmap_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_mprotect_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_chmod_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 2))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_execve_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 2))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  exitl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_quitl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_carl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 4))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_octetll = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_parl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_absl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 1))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_minl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 1))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_maxl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 1))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_typel = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 4))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_chbooll = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 2))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_hasardl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 2))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_grainel = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_bigprol = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 6))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_bigaddl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 35))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_bignegl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 3))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_bigcmpl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 12))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_strcmpl = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 7))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_gcalloue_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 1))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_gcliber_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_gcsave_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_gcrest_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  g5_gcstats_l = (void*)g5_lctr;
  g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
  k = (void*)0;
  while ((long)((k < 5))) {
    g5_lctr = (void*)((long)(g5_lctr) + (long)(1));
    k = (void*)((long)(k) + (long)(1));
  }
  g5_compile_fonction(principal, principal, printl, exitl);
  i = (void*)0;
  while ((long)((i < nfn))) {
    if ((long)((i != principal))) {
      g5_compile_fonction(i, principal, printl, exitl);
    }
    i = (void*)((long)(i) + (long)(1));
  }
  g5_emit_alloc(g5_allocl);
  g5_emit_len(g5_lenl);
  g5_emit_ordre(g5_ordl);
  g5_emit_sous(g5_sousl);
  g5_emit_idx(g5_idxl);
  g5_emit_ch(g5_chl);
  g5_emit_join(g5_joindrel);
  g5_emit_inser(g5_inserrel);
  g5_emit_suppr(g5_supprl);
  g5_emit_entier(g5_entierl);
  g5_emit_cat(g5_catl);
  g5_emit_streq(g5_streql);
  g5_emit_stub0(g5_stub0l);
  g5_emit_stubs(g5_stubsl);
  g5_emit_table(g5_tablel);
  g5_emit_clex(g5_clexl);
  g5_emit_quit(g5_quitl);
  g5_emit_car(g5_carl);
  g5_emit_octetl(g5_octetll);
  g5_emit_par(g5_parl);
  g5_emit_abs(g5_absl);
  g5_emit_min(g5_minl);
  g5_emit_max(g5_maxl);
  g5_emit_type(g5_typel);
  g5_emit_chbool(g5_chbooll);
  g5_emit_hasard(g5_hasardl);
  g5_emit_graine(g5_grainel);
  g5_emit_bigpromote(g5_bigprol);
  g5_emit_bigadd(g5_bigaddl);
  g5_emit_bigneg(g5_bignegl);
  g5_emit_bigcmp(g5_bigcmpl);
  g5_emit_bigmul(g5_bigmull);
  g5_emit_chbig(g5_chbigl);
  g5_emit_strcmp(g5_strcmpl);
  g5_emit_gc_alloue(g5_gcalloue_l);
  g5_emit_gc_liberer(g5_gcliber_l);
  g5_emit_gc_save(g5_gcsave_l);
  g5_emit_gc_restore(g5_gcrest_l);
  g5_emit_gc_stats(g5_gcstats_l);
  g5_emit_tasall(g5_tasall_l);
  g5_emit_taslire(g5_taslire_l);
  g5_emit_tasecrire(g5_tasecrire_l);
  g5_emit_tascaselire(g5_tascaselire_l);
  g5_emit_tascaseecrire(g5_tascaseecrire_l);
  g5_emit_nbargs(g5_nbargs_l);
  g5_emit_argument(g5_argument_l);
  g5_emit_lire(g5_lire_l);
  g5_emit_lire_octets(g5_lireoct_l);
  g5_emit_ecrire(g5_ecrire_l);
  g5_emit_mmap(g5_mmap_l);
  g5_emit_mprotect(g5_mprotect_l);
  g5_emit_chmod(g5_chmod_l);
  g5_emit_execve(g5_execve_l);
  g5_emit_chemin_moteur(g5_cheminl);
  if ((long)((g5_run_aot == 1))) {
    g5_emit_tampon(g5_tamponl);
    g5_emit_vider(g5_viderl);
    g5_emit_repli(g5_replil);
  }
  g5_emit_plist(g5_plist_l);
  g5_emit_print(printl);
  g5_mark(exitl);
  if ((long)((g5_run_aot == 1))) {
    g5_branch(1, g5_viderl);
  }
  g5_emit(movz(0, 0));
  g5_emit(movz(8, 93));
  g5_emit(SVC_I());
  g5_patche = (void*)g5_patch();
  if ((long)((((Liste*)g5_err)->len > 0))) {
    return (void*)((long)("ERR|") + (long)(((Liste*)g5_err)->data[(long)0]));
  }
  return (void*)((long)("OK|") + (long)(g5_elf(g5_patche)));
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
Liste* tmp241 = liste_new(1);
tmp241->data[0] = (long)"";
  return (void*)tmp241;
  return NULL;
}

void* js_tokens(void* s) {
Liste* tmp242 = liste_new(1);
tmp242->data[0] = (long)"";
  return (void*)tmp242;
  return NULL;
}

void* js_debut(void* s, void* pre) {
  if ((long)((((Liste*)s)->len < ((Liste*)pre)->len))) {
    return (void*)0;
  }
  if ((long)((0 == pre))) {
    return (void*)1;
  }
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
  void* i = NULL;
  void* c = NULL;
  if ((long)((((Liste*)lig)->len < 6))) {
    return (void*)0;
  }
  i = (void*)0;
  while ((long)((i < 4))) {
    c = (void*)NULL;
    if ((long)(((c < "0") || (c > "9")))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((0 != " "))) {
    return (void*)0;
  }
  return (void*)1;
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
  void* js_rel = NULL;
  void* js_code = NULL;
liste_joindre((Liste*)js_code, (long)0);
  js_code;
liste_joindre((Liste*)js_rel, (long)((long)(((long)(kind) + (long)("|"))) + (long)(cible)));
  js_rel;
  return (void*)((long)(((Liste*)js_code)->len) - (long)(1));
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
Liste* tmp243 = liste_new(1);
tmp243->data[0] = (long)0;
  return (void*)tmp243;
  return NULL;
}

void* js_mov(void* rd, void* v0) {
  void* neg = NULL;
  void* v = NULL;
  void* sh = NULL;
  void* c = NULL;
  neg = (void*)0;
  v = (void*)v0;
  if ((long)((v0 < 0))) {
    neg = (void*)1;
    v = (void*)((long)(0) - (long)(v0));
  }
  js_emit(movz(rd, ((long)(v) % (long)(65536))));
  sh = (void*)1;
  while ((long)((sh < 4))) {
    c = (void*)((long)(0) % (long)(65536));
    if ((long)((c > 0))) {
      js_emit(movk(rd, c, sh));
    }
    sh = (void*)((long)(sh) + (long)(1));
  }
  if ((long)((neg == 1))) {
    js_emit(subr(rd, 31, rd));
  }
  return (void*)0;
  return NULL;
}

void* js_newtmp(void) {
  return (void*)0;
  return NULL;
}

void* js_slotoff(void* i) {
  return (void*)((long)(((long)(8) + (long)(8))) * (long)(i));
  return NULL;
}

void* js_frame(void) {
  return (void*)0;
  return NULL;
}

void* js_cond(void* op) {
  return (void*)0;
  return NULL;
}

void* js_expr(void* t, void* p, void* fi) {
  void* ta = NULL;
  void* op = NULL;
  void* ix = NULL;
  void* q = NULL;
  void* tr = NULL;
  void* ts = NULL;
  void* i = NULL;
  void* tok = NULL;
  void* slots = NULL;
  void* fid = NULL;
  void* nb = NULL;
  void* c = NULL;
  if ((long)((p >= ((Liste*)t)->len))) {
    js_erreur("expression vide");
    return (void*)p;
  }
  tok = (void*)((Liste*)t)->data[(long)p];
  if ((long)((tok == "("))) {
    q = (void*)js_expr(t, ((long)(p) + (long)(1)), fi);
    if ((long)(((q < ((Liste*)t)->len) && (((Liste*)t)->data[(long)q] == ")")))) {
      q = (void*)((long)(q) + (long)(1));
    }
    return (void*)q;
  }
  if ((long)(((tok == "n") || (tok == "entier")))) {
    js_mov(0, NULL);
    return (void*)((long)(p) + (long)(2));
  }
  if ((long)((tok == "slot"))) {
    js_emit(ldroff(0, 31, js_slotoff(NULL)));
    return (void*)((long)(p) + (long)(2));
  }
  if ((long)((tok == "v"))) {
    ix = (void*)js_slot_of(fi, ((Liste*)t)->data[(long)((long)(p) + (long)(1))]);
    if ((long)((ix < 0))) {
      js_erreur(((long)("variable inconnue : ") + (long)(((Liste*)t)->data[(long)((long)(p) + (long)(1))])));
      return (void*)((long)(p) + (long)(2));
    }
    js_emit(ldroff(0, 31, js_slotoff(ix)));
    return (void*)((long)(p) + (long)(2));
  }
  if ((long)((tok == "bin"))) {
    op = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(1))];
    q = (void*)js_expr(t, ((long)(p) + (long)(2)), fi);
    ta = (void*)js_newtmp();
    js_emit(stroff(0, 31, js_slotoff(ta)));
    q = (void*)js_expr(t, q, fi);
    js_emit(ldroff(1, 31, js_slotoff(ta)));
    if ((long)((op == "+"))) {
      js_emit(addr(0, 1, 0));
    } else {
      if ((long)((op == "-"))) {
        js_emit(subr(0, 1, 0));
      } else {
        if ((long)((op == "*"))) {
          js_emit(mulr(0, 1, 0));
        } else {
          if ((long)((op == "/"))) {
            js_emit(sdivr(0, 1, 0));
          } else {
            c = (void*)js_cond(op);
            if ((long)((c < 0))) {
              js_erreur(((long)("opérateur non couvert : ") + (long)(op)));
            } else {
              js_emit(cmpr(1, 0));
              js_emit(cset(0, c));
            }
          }
        }
      }
    }
    tr = (void*)js_newtmp();
    js_emit(stroff(0, 31, js_slotoff(tr)));
    return (void*)q;
  }
  if ((long)((tok == "neg"))) {
    q = (void*)js_expr(t, ((long)(p) + (long)(1)), fi);
    js_emit(subr(0, 31, 0));
    tr = (void*)js_newtmp();
    js_emit(stroff(0, 31, js_slotoff(tr)));
    return (void*)q;
  }
  if ((long)(((tok == "app") || (tok == "appel_rir")))) {
    fid = (void*)js_fn_id(((Liste*)t)->data[(long)((long)(p) + (long)(1))]);
    if ((long)((fid < 0))) {
      js_erreur(((long)("fonction inconnue : ") + (long)(((Liste*)t)->data[(long)((long)(p) + (long)(1))])));
      return (void*)((long)(p) + (long)(2));
    }
    q = (void*)((long)(p) + (long)(2));
Liste* tmp244 = liste_new(1);
tmp244->data[0] = (long)0;
    slots = (void*)tmp244;
    nb = (void*)0;
    while ((long)(((q < ((Liste*)t)->len) && (((Liste*)t)->data[(long)q] != ")")))) {
      q = (void*)js_expr(t, q, fi);
      ts = (void*)js_newtmp();
      js_emit(stroff(0, 31, js_slotoff(ts)));
liste_joindre((Liste*)slots, (long)ts);
      slots;
      nb = (void*)((long)(nb) + (long)(1));
    }
    i = (void*)1;
    while ((long)(((i <= nb) && (i <= 8)))) {
      js_emit(ldroff(((long)(i) - (long)(1)), 31, js_slotoff(((Liste*)slots)->data[(long)i])));
      i = (void*)((long)(i) + (long)(1));
    }
    js_emit_rel("BL", NULL);
    tr = (void*)js_newtmp();
    js_emit(stroff(0, 31, js_slotoff(tr)));
    return (void*)q;
  }
  js_erreur(((long)("jeton non couvert : ") + (long)(tok)));
  js_mov(0, 0);
  return (void*)((long)(p) + (long)(1));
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
  return (void*)"";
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
  return (void*)0;
  return NULL;
}

void* or_dummy(void* w) {
  return (void*)0;
  return NULL;
}

void* js_compiler(void* rir) {
  void* js_fn = NULL;
  void* fi = NULL;
  void* code = NULL;
  if ((long)((js_eligible(rir) == 0))) {
    return (void*)((long)("ERR|") + (long)(js_derniere_erreur()));
  }
  js_emit_rel("BL", NULL);
  js_emit_rel("B", "JS_EXIT");
  js_mark("JS_EXIT");
  js_mov(0, 0);
  js_mov(8, 93);
  js_emit(SVC_I());
  js_emit_print();
  fi = (void*)1;
  while ((long)((fi < ((Liste*)js_fn)->len))) {
    if ((long)((js_emit_fn(fi) == 0))) {
      return (void*)((long)("ERR|") + (long)(js_derniere_erreur()));
    }
    fi = (void*)((long)(fi) + (long)(1));
  }
  code = (void*)js_patch();
  return (void*)((long)("OK|") + (long)(js_elf(code)));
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
Liste* tmp245 = liste_new(1);
tmp245->data[0] = (long)"";
  return (void*)tmp245;
  return NULL;
}

void* mc_scan_caracteres(void* s) {
  void* bloc = NULL;
  void* j = NULL;
  void* bn = NULL;
  void* n = NULL;
  void* fin = NULL;
  void* i = NULL;
  void* pas = NULL;
  void* r = NULL;
Liste* tmp246 = liste_new(1);
tmp246->data[0] = (long)"";
  r = (void*)tmp246;
  n = (void*)((Liste*)s)->len;
  i = (void*)0;
  pas = (void*)64;
  while ((long)((i < n))) {
    fin = (void*)((long)(i) + (long)(pas));
    if ((long)((fin > n))) {
      fin = (void*)n;
    }
    bloc = (void*)NULL;
    bn = (void*)((Liste*)bloc)->len;
    j = (void*)0;
    while ((long)((j < bn))) {
liste_joindre((Liste*)r, (long)0);
      r;
      j = (void*)((long)(j) + (long)(1));
    }
    i = (void*)fin;
  }
  return (void*)r;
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
  void* r = NULL;
  r = (void*)lsrc_ls_import_suivant(src, 0);
  if ((long)((0 >= 0))) {
    return (void*)"";
  }
  return (void*)((long)(((long)(((long)(dossier_temp()) + (long)("/rircache_v2front2_"))) + (long)(mc_hashes(src)))) + (long)(".rir"));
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
Liste* tmp247 = liste_new(1);
tmp247->data[0] = (long)"";
  return (void*)tmp247;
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
  void* pre = NULL;
  void* k = NULL;
  void* corps = NULL;
  void* e = NULL;
  void* pay = NULL;
  void* sp1 = NULL;
  void* base = NULL;
  void* exp = NULL;
  void* v = NULL;
  void* n = NULL;
  void* np = NULL;
  void* expmot = NULL;
  void* basech = NULL;
  void* dec = NULL;
  void* i = NULL;
  void* lp = NULL;
  void* lc = NULL;
  lc = (void*)trim(l);
  n = (void*)((Liste*)lc)->len;
  k = (void*)0;
  while ((long)((((k < n) && (0 >= 48)) && (0 <= 57)))) {
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((((k < 1) || (k >= n)) || (0 != " ")))) {
    return (void*)l;
  }
  pay = (void*)NULL;
  pre = (void*)"afficher_abstrait (bin ^ entier ";
  lp = (void*)((Liste*)pre)->len;
  np = (void*)((Liste*)pay)->len;
  if ((long)(((long)((np < lp)) + (long)(3)))) {
    return (void*)l;
  }
  if ((long)((0 != pre))) {
    return (void*)l;
  }
  if ((long)((0 != ")"))) {
    return (void*)l;
  }
  corps = (void*)NULL;
  sp1 = (void*)((long)(0) - (long)(1));
  i = (void*)0;
  while ((long)((i < ((Liste*)corps)->len))) {
    if ((long)(((0 == " ") && (sp1 < 0)))) {
      sp1 = (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((sp1 < 1))) {
    return (void*)l;
  }
  base = (void*)NULL;
  expmot = (void*)NULL;
  if ((long)((0 != "entier "))) {
    return (void*)l;
  }
  exp = (void*)NULL;
  basech = (void*)base;
  if ((long)(((((Liste*)basech)->len > 0) && (0 == "-")))) {
    basech = (void*)NULL;
  }
  if ((long)(((!(digits_only(basech))) || (((Liste*)basech)->len > 40)))) {
    return (void*)l;
  }
  if ((long)(((!(digits_only(exp))) || (((Liste*)exp)->len > 4)))) {
    return (void*)l;
  }
  e = (void*)NULL;
  if ((long)((e > 4096))) {
    return (void*)l;
  }
  v = (void*)bpow(base, e);
  if ((long)((((Liste*)v)->len == 0))) {
    return (void*)l;
  }
  dec = (void*)0;
  while ((long)(((dec < ((Liste*)l)->len) && (0 == " ")))) {
    dec = (void*)((long)(dec) + (long)(1));
  }
  return (void*)((long)(((long)(((long)(0) + (long)(0))) + (long)("afficher_abstrait entier "))) + (long)(v));
  return NULL;
}

void* mc_fold_rir_powers(void* rir) {
  void* nr = NULL;
  void* out = NULL;
  void* i = NULL;
  void* lignes = NULL;
  void* ligne = NULL;
  if ((long)((g4_pos(rir, "afficher_abstrait (bin ^ entier ") < 0))) {
    return (void*)rir;
  }
  lignes = (void*)mc_scan_lignes(rir);
  out = (void*)"";
  i = (void*)1;
  while ((long)((i < ((Liste*)lignes)->len))) {
    ligne = (void*)mc_fold_ligne_puissance(((Liste*)lignes)->data[(long)i]);
    if ((long)((i > 1))) {
      out = (void*)((long)(out) + (long)("\\n"));
    }
    out = (void*)((long)(out) + (long)(ligne));
    i = (void*)((long)(i) + (long)(1));
  }
  nr = (void*)((Liste*)rir)->len;
  if ((long)(((nr > 0) && (0 == "\\n")))) {
    out = (void*)((long)(out) + (long)("\\n"));
  }
  return (void*)out;
  return NULL;
}

void* mcce_tokens(void* s) {
  void* j = NULL;
  void* n = NULL;
  void* d = NULL;
  void* fin = NULL;
  void* i = NULL;
  void* r = NULL;
  void* c = NULL;
Liste* tmp248 = liste_new(1);
tmp248->data[0] = (long)"";
  r = (void*)tmp248;
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  j = (void*)0;
  fin = (void*)0;
  d = (void*)"";
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)(((c == "(") || (c == ")")))) {
liste_joindre((Liste*)r, (long)c);
      r;
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)(((c == " ") || (c == "\\t")))) {
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((c == "\\\""))) {
          j = (void*)((long)(i) + (long)(1));
          fin = (void*)0;
          while ((long)(((j < n) && (fin == 0)))) {
            d = (void*)NULL;
            if ((long)((d == "\\\\"))) {
              j = (void*)((long)(j) + (long)(2));
            } else {
              if ((long)((d == "\\\""))) {
                j = (void*)((long)(j) + (long)(1));
                fin = (void*)1;
              } else {
                j = (void*)((long)(j) + (long)(1));
              }
            }
          }
          if ((long)((j > n))) {
            j = (void*)n;
          }
liste_joindre((Liste*)r, (long)0);
          r;
          i = (void*)j;
        } else {
          j = (void*)i;
          fin = (void*)0;
          while ((long)(((j < n) && (fin == 0)))) {
            d = (void*)NULL;
            if ((long)(((((d == "(") || (d == ")")) || (d == " ")) || (d == "\\t")))) {
              fin = (void*)1;
            } else {
              j = (void*)((long)(j) + (long)(1));
            }
          }
liste_joindre((Liste*)r, (long)0);
          r;
          i = (void*)j;
        }
      }
    }
  }
  return (void*)r;
  return NULL;
}

void* mcce_unescape(void* tok) {
  return (void*)"";
  return NULL;
}

void* mcce_normdec(void* tok) {
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* mcce_eval(void* t, void* p, void* vars) {
Liste* tmp249 = liste_new(1);
tmp249->data[0] = (long)"";
  return (void*)tmp249;
  return NULL;
}

void* mcce_affiche(void* v) {
  if ((long)((((Liste*)v)->len < 2))) {
    return (void*)"";
  }
  if ((long)((0 == "s:"))) {
    return (void*)NULL;
  }
  if ((long)((0 == "n:"))) {
    return (void*)NULL;
  }
  if ((long)((v == "b:1"))) {
    return (void*)"vrai";
  }
  if ((long)((v == "b:0"))) {
    return (void*)"faux";
  }
  return (void*)"";
  return NULL;
}

void* mcce_trim(void* s) {
  void* d = NULL;
  void* f = NULL;
  d = (void*)0;
  f = (void*)((Liste*)s)->len;
  while ((long)(((d < f) && (((0 == " ") || (0 == "\\t")) || (0 == "\\r"))))) {
    d = (void*)((long)(d) + (long)(1));
  }
  while ((long)(((f > d) && (((0 == " ") || (0 == "\\t")) || (0 == "\\r"))))) {
    f = (void*)((long)(f) - (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* mcce_slotname(void* noms, void* slot) {
  return (void*)"";
  return NULL;
}

void* mcce_src_lines(void* src) {
Liste* tmp250 = liste_new(1);
tmp250->data[0] = (long)"";
  return (void*)tmp250;
  return NULL;
}

void* mcce_src_arg(void* a, void* long_ok) {
  void* t = NULL;
  void* inx = NULL;
  void* pp = NULL;
  void* rose_var_vi = NULL;
  void* rose_var_vc = NULL;
  void* opx = NULL;
  void* n = NULL;
  void* gx = NULL;
  void* d = NULL;
  void* gy = NULL;
  void* ar = NULL;
  t = (void*)mcce_trim(a);
  n = (void*)((Liste*)t)->len;
  if ((long)((n < 1))) {
    return (void*)"";
  }
  if ((long)((((n > 2) && (0 == "(")) && (0 == ")")))) {
    inx = (void*)mcce_src_expr(NULL);
    if ((long)((((Liste*)inx)->len > 0))) {
      return (void*)inx;
    }
  }
  if ((long)((long_ok == 1))) {
    pp = (void*)mcce_src_pos(t, "+");
    opx = (void*)"+";
    if ((long)((pp < 0))) {
      pp = (void*)mcce_src_pos(t, "-");
      opx = (void*)"-";
    }
    if ((long)(((pp > 0) && ((long)((pp < n)) - (long)(1))))) {
      gx = (void*)mcce_src_arg(NULL, 1);
      gy = (void*)mcce_src_arg(NULL, 1);
      if ((long)(((((Liste*)gx)->len > 0) && (((Liste*)gy)->len > 0)))) {
        return (void*)((long)(((long)(((long)(((long)(((long)(((long)("(bin ") + (long)(opx))) + (long)(" "))) + (long)(gx))) + (long)(" "))) + (long)(gy))) + (long)(")"));
      }
    }
  }
  if ((long)((0 == "\\\""))) {
    if ((long)(((n < 2) || (0 != "\\\"")))) {
      return (void*)"";
    }
    return (void*)((long)(((long)("(s ") + (long)(t))) + (long)(")"));
  }
  if ((long)((((n > 2) && (0 == "-")) && (0 == "$")))) {
    ar = (void*)mcce_src_arg(NULL, long_ok);
    if ((long)((((Liste*)ar)->len < 4))) {
      return (void*)"";
    }
    if ((long)((0 != "(v "))) {
      return (void*)"";
    }
    return (void*)((long)(((long)("(uni - ") + (long)(ar))) + (long)(")"));
  }
  if ((long)((0 == "$"))) {
    if ((long)((n < 2))) {
      return (void*)"";
    }
    // Assignation ignorée (conflit avec fonction): vi
    while ((long)((vi < n))) {
      // Assignation ignorée (conflit avec fonction): vc
      if ((long)((((((vc < "a") || (vc > "z")) && ((vc < "A") || (vc > "Z"))) && ((vc < "0") || (vc > "9"))) && (vc != "_")))) {
        return (void*)"";
      }
      // Assignation ignorée (conflit avec fonction): vi
    }
    return (void*)((long)(((long)("(v ") + (long)(0))) + (long)(")"));
  }
  d = (void*)t;
  if ((long)((0 == "-"))) {
    d = (void*)NULL;
  }
  if ((long)((mcce_digits(d) == 0))) {
    return (void*)"";
  }
  if ((long)(((((Liste*)d)->len > 12) && (long_ok == 0)))) {
    return (void*)"";
  }
  return (void*)((long)(((long)("(n ") + (long)(mcce_normdec(t)))) + (long)(")"));
  return NULL;
}

void* mcce_src_args(void* s) {
Liste* tmp251 = liste_new(1);
tmp251->data[0] = (long)"";
  return (void*)tmp251;
  return NULL;
}

void* mcce_src_pos(void* s, void* mot) {
  return (void*)0;
  return NULL;
}

void* mcce_src_expr(void* e) {
  void* op = NULL;
  void* p = NULL;
  void* qscan = NULL;
  void* lg = NULL;
  void* po = NULL;
  void* bls = NULL;
  void* als = NULL;
  void* bb = NULL;
  void* r = NULL;
  void* fn = NULL;
  void* aa = NULL;
  void* cscan = NULL;
  void* n = NULL;
  void* connu = NULL;
  void* ar = NULL;
  void* profnd = NULL;
  void* a = NULL;
  void* t = NULL;
  void* k = NULL;
  void* b = NULL;
  t = (void*)mcce_trim(e);
  n = (void*)((Liste*)t)->len;
  p = (void*)mcce_src_pos(t, "==");
  op = (void*)"==";
  if ((long)((p < 0))) {
    p = (void*)mcce_src_pos(t, "!=");
    op = (void*)"!=";
  }
  if ((long)((p < 0))) {
    p = (void*)mcce_src_pos(t, "<=");
    op = (void*)"<=";
  }
  if ((long)((p < 0))) {
    p = (void*)mcce_src_pos(t, ">=");
    op = (void*)">=";
  }
  if ((long)((p < 0))) {
    p = (void*)mcce_src_pos(t, "<");
    op = (void*)"<";
  }
  if ((long)((p < 0))) {
    p = (void*)mcce_src_pos(t, ">");
    op = (void*)">";
  }
  if ((long)((p < 0))) {
    p = (void*)mcce_src_pos(t, "+");
    op = (void*)"+";
  }
  if ((long)((p < 0))) {
    profnd = (void*)0;
    qscan = (void*)((long)(((Liste*)t)->len) - (long)(1));
    while ((long)((qscan >= 0))) {
      cscan = (void*)NULL;
      if ((long)((cscan == ")"))) {
        profnd = (void*)((long)(profnd) + (long)(1));
      }
      if ((long)((cscan == "("))) {
        profnd = (void*)((long)(profnd) - (long)(1));
      }
      if ((long)((((profnd == 0) && (cscan == "-")) && (qscan > 0)))) {
        p = (void*)qscan;
        op = (void*)"-";
        qscan = (void*)((long)(0) - (long)(1));
      }
      qscan = (void*)((long)(qscan) - (long)(1));
    }
  }
  if ((long)((p == 0))) {
    p = (void*)((long)(0) - (long)(1));
  }
  a = (void*)"";
  b = (void*)"";
  r = (void*)"";
  als = (void*)"";
  bls = (void*)"";
Liste* tmp252 = liste_new(1);
tmp252->data[0] = (long)"";
  aa = (void*)tmp252;
Liste* tmp253 = liste_new(1);
tmp253->data[0] = (long)"";
  bb = (void*)tmp253;
  k = (void*)0;
  ar = (void*)"";
  lg = (void*)0;
  if ((long)((p >= 0))) {
    if ((long)((op == "-"))) {
      lg = (void*)1;
    }
    a = (void*)mcce_src_arg(NULL, lg);
    b = (void*)mcce_src_arg(NULL, lg);
    if ((long)(((((Liste*)a)->len == 0) || (((Liste*)b)->len == 0)))) {
      return (void*)"";
    }
    if ((long)(((op == "+") && ((0 != "(s ") || (0 != "(s "))))) {
      return (void*)"";
    }
    return (void*)((long)(((long)(((long)(((long)(((long)(((long)("(bin ") + (long)(op))) + (long)(" "))) + (long)(a))) + (long)(" "))) + (long)(b))) + (long)(")"));
  }
  po = (void*)mcce_src_pos(t, "(");
  if ((long)(((po > 0) && (0 == ")")))) {
    fn = (void*)mcce_trim(NULL);
    connu = (void*)0;
    if ((long)((((((((fn == "longueur") || (fn == "ordre")) || (fn == "caractere")) || (fn == "sous_chaine")) || (fn == "abs")) || (fn == "min")) || (fn == "max")))) {
      connu = (void*)1;
    }
    if ((long)((connu == 0))) {
      return (void*)"";
    }
    if ((long)((((fn == "abs") || (fn == "min")) || (fn == "max")))) {
      lg = (void*)1;
    }
    als = (void*)NULL;
    aa = (void*)mcce_src_args(als);
    r = (void*)((long)("(app ") + (long)(fn));
    k = (void*)1;
    while ((long)((k < ((Liste*)aa)->len))) {
      ar = (void*)mcce_src_arg(((Liste*)aa)->data[(long)k], lg);
      if ((long)((((Liste*)ar)->len == 0))) {
        return (void*)"";
      }
      r = (void*)((long)(((long)(r) + (long)(" "))) + (long)(ar));
      k = (void*)((long)(k) + (long)(1));
    }
    return (void*)((long)(r) + (long)(")"));
  }
  return (void*)mcce_src_arg(t, 0);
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
  return (void*)"";
  return NULL;
}

void* mcf_ok(void* v) {
  if ((long)((((Liste*)v)->len < 3))) {
    return (void*)0;
  }
  if ((long)((((Liste*)((Liste*)v)->data[(long)1])->len == 0))) {
    return (void*)0;
  }
  return (void*)1;
  return NULL;
}

void* mcf_eval(void* t, void* p, void* sv) {
Liste* tmp254 = liste_new(1);
tmp254->data[0] = (long)"";
  return (void*)tmp254;
  return NULL;
}

void* mcf_programme(void* rir) {
  void* lignes_out = NULL;
  void* v = NULL;
  void* i = NULL;
  void* nl = NULL;
  void* cible = NULL;
  void* lc = NULL;
  void* estop = NULL;
  void* pos = NULL;
  void* ix = NULL;
  void* sv = NULL;
  void* no = NULL;
  void* n = NULL;
  void* ev = NULL;
  void* out = NULL;
  void* head = NULL;
  void* pas = NULL;
  void* pc = NULL;
  void* ops = NULL;
  void* t = NULL;
  void* k = NULL;
  void* pay = NULL;
  void* dummypar = NULL;
  void* nf = NULL;
  void* s = NULL;
  void* lignes = NULL;
  void* nums = NULL;
  n = (void*)((Liste*)rir)->len;
  if ((long)(((n < 20) || (n > 12000)))) {
    return (void*)"";
  }
  lignes = (void*)mc_scan_lignes(rir);
  nl = (void*)((Liste*)lignes)->len;
Liste* tmp255 = liste_new(1);
tmp255->data[0] = (long)"";
  ops = (void*)tmp255;
Liste* tmp256 = liste_new(1);
tmp256->data[0] = (long)"";
  nums = (void*)tmp256;
  dummypar = (void*)0;
  nf = (void*)0;
  i = (void*)1;
  while ((long)((i < nl))) {
    lc = (void*)trim(((Liste*)lignes)->data[(long)i]);
    estop = (void*)0;
    if ((long)((((((Liste*)lc)->len >= 5) && digits_only(NULL)) && (0 == " ")))) {
      estop = (void*)1;
    }
    if ((long)((estop == 1))) {
liste_joindre((Liste*)ops, (long)0);
      ops;
liste_joindre((Liste*)nums, (long)0);
      nums;
    } else {
      if ((long)((((((((lc == "rir") || (lc == "ops")) || (lc == "noms")) || (lc == "retour vide")) || (0 == "n_slots ")) || (0 == "noms ")) || (0 == "globaux ")))) {
      } else {
        if ((long)((lc == "fonction $principal"))) {
          nf = (void*)((long)(nf) + (long)(1));
        } else {
          if ((long)((((Liste*)lc)->len > 0))) {
            return (void*)"";
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(((nf != 1) || (((Liste*)ops)->len < 2)))) {
    return (void*)"";
  }
Liste* tmp257 = liste_new(1);
tmp257->data[0] = (long)"";
  pos = (void*)tmp257;
  k = (void*)1;
  while ((long)((k < ((Liste*)ops)->len))) {
liste_joindre((Liste*)pos, (long)"");
    pos;
    k = (void*)((long)(k) + (long)(1));
  }
  k = (void*)1;
  while ((long)((k < ((Liste*)ops)->len))) {
    no = (void*)NULL;
    if ((long)(((no >= 0) && (no < ((Liste*)pos)->len)))) {
      pos = (void*)lset(pos, no, NULL);
    }
    k = (void*)((long)(k) + (long)(1));
  }
Liste* tmp258 = liste_new(1);
tmp258->data[0] = (long)"";
  sv = (void*)tmp258;
  out = (void*)"";
  pc = (void*)1;
  pas = (void*)0;
  lignes_out = (void*)0;
  while ((long)((((pc >= 1) && (pc < ((Liste*)ops)->len)) && (pas < 100000)))) {
    pay = (void*)((Liste*)ops)->data[(long)pc];
    t = (void*)mcce_tokens(pay);
    if ((long)((((Liste*)t)->len < 2))) {
      return (void*)"";
    }
    head = (void*)((Liste*)t)->data[(long)1];
Liste* tmp259 = liste_new(1);
tmp259->data[0] = (long)"";
    ev = (void*)tmp259;
    v = (void*)"";
    if ((long)(((head == "affect") || (head == "affect_ast")))) {
      if ((long)((((Liste*)t)->len < 6))) {
        return (void*)"";
      }
      if ((long)((((((Liste*)t)->data[(long)2] != "slot") || (((Liste*)t)->data[(long)4] != "=")) || (!(digits_only(((Liste*)t)->data[(long)3])))))) {
        return (void*)"";
      }
      ev = (void*)mcf_eval(t, 5, sv);
      if ((long)((!(mcf_ok(ev))))) {
        return (void*)"";
      }
      ix = (void*)((long)(0) + (long)(1));
      while ((long)((((Liste*)sv)->len <= ix))) {
liste_joindre((Liste*)sv, (long)"");
        sv;
      }
      sv = (void*)lset(sv, ix, ((Liste*)ev)->data[(long)1]);
      pc = (void*)((long)(pc) + (long)(1));
    } else {
      if ((long)(((head == "afficher") || (head == "afficher_abstrait")))) {
        ev = (void*)mcf_eval(t, 2, sv);
        if ((long)((!(mcf_ok(ev))))) {
          return (void*)"";
        }
        s = (void*)val_str(((Liste*)ev)->data[(long)1]);
        if ((long)((((Liste*)s)->len > 100000))) {
          return (void*)"";
        }
        if ((long)((lignes_out > 0))) {
          out = (void*)((long)(out) + (long)("\\n"));
        }
        out = (void*)((long)(out) + (long)(s));
        lignes_out = (void*)((long)(lignes_out) + (long)(1));
        pc = (void*)((long)(pc) + (long)(1));
      } else {
        if ((long)((head == "saut"))) {
          if ((long)((((Liste*)t)->len < 3))) {
            return (void*)"";
          }
          if ((long)((!(digits_only(((Liste*)t)->data[(long)2]))))) {
            return (void*)"";
          }
          cible = (void*)NULL;
          if ((long)(((cible < 0) || (cible >= ((Liste*)pos)->len)))) {
            return (void*)"";
          }
          pc = (void*)NULL;
          if ((long)((pc < 1))) {
            return (void*)"";
          }
        } else {
          if ((long)(((head == "saut_si_faux") || (head == "saut_si_faux_abstrait")))) {
            if ((long)((((Liste*)t)->len < 5))) {
              return (void*)"";
            }
            if ((long)((!(digits_only(((Liste*)t)->data[(long)2]))))) {
              return (void*)"";
            }
            ev = (void*)mcf_eval(t, 3, sv);
            if ((long)((!(mcf_ok(ev))))) {
              return (void*)"";
            }
            cible = (void*)NULL;
            if ((long)(((cible < 0) || (cible >= ((Liste*)pos)->len)))) {
              return (void*)"";
            }
            if ((long)(val_truth(((Liste*)ev)->data[(long)1]))) {
              pc = (void*)((long)(pc) + (long)(1));
            } else {
              pc = (void*)NULL;
              if ((long)((pc < 1))) {
                return (void*)"";
              }
            }
          } else {
            return (void*)"";
          }
        }
      }
    }
    pas = (void*)((long)(pas) + (long)(1));
  }
  if ((long)((pas >= 100000))) {
    return (void*)"";
  }
  return (void*)out;
  return NULL;
}

void* bud_lire(void* chemin) {
  return (void*)NULL;
  return NULL;
}

void* bud_entier_chaine(void* s) {
  return (void*)0;
  return NULL;
}

void* bud_tokens(void* txt) {
Liste* tmp260 = liste_new(1);
tmp260->data[0] = (long)"";
  return (void*)tmp260;
  return NULL;
}

void* bud_idx(void* r) {
  return (void*)bud_entier_chaine(((Liste*)r)->data[(long)0]);
  return NULL;
}

void* bud_acc(void* r) {
Liste* tmp261 = liste_new(1);
tmp261->data[0] = (long)"";
  return (void*)tmp261;
  return NULL;
}

void* bud_sceller(void* j, void* p) {
Liste* tmp262 = liste_new(1);
tmp262->data[0] = (long)"";
  return (void*)tmp262;
  return NULL;
}

void* bud_objet(void* t, void* i, void* prefix, void* acc) {
  void* nt = NULL;
  void* j = NULL;
  void* p = NULL;
  void* cle = NULL;
  void* r = NULL;
  nt = (void*)((Liste*)t)->len;
  j = (void*)i;
  p = (void*)acc;
  while ((long)(((j < nt) && (((Liste*)t)->data[(long)j] != "}")))) {
    if ((long)((((Liste*)t)->data[(long)j] == ","))) {
      j = (void*)((long)(j) + (long)(1));
    } else {
      cle = (void*)((long)(prefix) + (long)(((Liste*)t)->data[(long)j]));
      j = (void*)((long)(j) + (long)(1));
      if ((long)(((j < nt) && (((Liste*)t)->data[(long)j] == ":")))) {
        j = (void*)((long)(j) + (long)(1));
      }
      r = (void*)bud_valeur(t, j, cle, p);
      j = (void*)bud_idx(r);
      p = (void*)bud_acc(r);
    }
  }
  if ((long)(((j < nt) && (((Liste*)t)->data[(long)j] == "}")))) {
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)bud_sceller(j, p);
  return NULL;
}

void* bud_valeur(void* t, void* i, void* cle, void* acc) {
Liste* tmp263 = liste_new(1);
tmp263->data[0] = (long)"";
  return (void*)tmp263;
  return NULL;
}

void* bud_parse(void* txt) {
Liste* tmp264 = liste_new(1);
tmp264->data[0] = (long)"";
  return (void*)tmp264;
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
Liste* tmp265 = liste_new(1);
tmp265->data[0] = (long)"";
  return (void*)tmp265;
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
Liste* tmp266 = liste_new(1);
tmp266->data[0] = (long)"";
  return (void*)tmp266;
  return NULL;
}

void* tx_res(void* txt, void* pos) {
Liste* tmp267 = liste_new(1);
tmp267->data[0] = (long)"";
  return (void*)tmp267;
  return NULL;
}

void* tx_nom(void* nom) {
  return (void*)"";
  return NULL;
}

void* tx_lit(void* tok, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_chaine(void* tok, void* c) {
  return (void*)"";
  return NULL;
}

void* tx_op_bin(void* op, void* c) {
  if ((long)((op == "+"))) {
    return (void*)"rAdd";
  }
  if ((long)((op == "-"))) {
    return (void*)"rSub";
  }
  if ((long)((op == "*"))) {
    return (void*)"rMul";
  }
  if ((long)((op == "/"))) {
    return (void*)"rDiv";
  }
  if ((long)(((op == "%") || (op == "mod")))) {
    return (void*)"rMod";
  }
  if ((long)(((op == "^") || (op == "pow")))) {
    return (void*)"rPow";
  }
  if ((long)((op == "<"))) {
    return (void*)"rLt";
  }
  if ((long)((op == "<="))) {
    return (void*)"rLe";
  }
  if ((long)((op == ">"))) {
    return (void*)"rGt";
  }
  if ((long)((op == ">="))) {
    return (void*)"rGe";
  }
  if ((long)((op == "=="))) {
    return (void*)"rEq";
  }
  if ((long)((op == "!="))) {
    return (void*)"rNe";
  }
  if ((long)((op == "et"))) {
    return (void*)"rAnd";
  }
  if ((long)((op == "ou"))) {
    return (void*)"rOr";
  }
  return (void*)op;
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
Liste* tmp268 = liste_new(1);
tmp268->data[0] = (long)"";
  return (void*)tmp268;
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
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* tx_table_noms(void* l) {
Liste* tmp269 = liste_new(1);
tmp269->data[0] = (long)"";
  return (void*)tmp269;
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
  void* v = NULL;
  void* i = NULL;
  i = (void*)0;
  v = (void*)"";
  while ((long)((((long)(i) + (long)(1)) < n))) {
    if ((long)((0 == nom))) {
      v = (void*)NULL;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)v;
  return NULL;
}

void* c0_jeton(void* s) {
  return (void*)"";
  return NULL;
}

void* c0_reg_add(void* cle, void* nom, void* donnees) {
  void* l = NULL;
  l = (void*)((long)("reg add ") + (long)(c0_jeton(cle)));
  if ((long)((((Liste*)nom)->len == 0))) {
    l = (void*)((long)(l) + (long)(" /ve"));
  } else {
    l = (void*)((long)(((long)(l) + (long)(" /v "))) + (long)(c0_jeton(nom)));
  }
  return (void*)((long)(((long)(((long)(((long)(l) + (long)(" /t REG_SZ /d "))) + (long)(c0_jeton(donnees)))) + (long)(" /f"))) + (long)(0));
  return NULL;
}

void* c0_reg_lignes(void* hklm, void* exe, void* en, void* remove) {
  void* ouvrir = NULL;
  void* prog = NULL;
  void* console = NULL;
  void* q = NULL;
  void* nom = NULL;
  void* out = NULL;
  void* rac = NULL;
  void* b = NULL;
  void* desc = NULL;
  b = (void*)NULL;
  q = (void*)NULL;
  rac = (void*)((long)(((long)(((long)(((long)("HKCU") + (long)(b))) + (long)("Software"))) + (long)(b))) + (long)("Classes"));
  if ((long)((hklm == 1))) {
    rac = (void*)((long)(((long)(((long)(((long)("HKLM") + (long)(b))) + (long)("SOFTWARE"))) + (long)(b))) + (long)("Classes"));
  }
  prog = (void*)"Rose.Source.1";
  out = (void*)"";
  if ((long)((remove == 1))) {
    out = (void*)((long)(((long)(((long)(((long)(out) + (long)("reg delete "))) + (long)(c0_jeton(((long)(((long)(rac) + (long)(b))) + (long)(".rose")))))) + (long)(" /f"))) + (long)(0));
    out = (void*)((long)(((long)(((long)(((long)(out) + (long)("reg delete "))) + (long)(c0_jeton(((long)(((long)(rac) + (long)(b))) + (long)(prog)))))) + (long)(" /f"))) + (long)(0));
    return (void*)out;
  }
  nom = (void*)"Fichier source Rose";
  desc = (void*)"Fichier source Rose — exécuter ou éditer avec le shell Rose";
  ouvrir = (void*)"Exécuter avec Rose";
  console = (void*)"Éditer avec le shell Rose";
  if ((long)((en == 1))) {
    nom = (void*)"Rose source file";
    desc = (void*)"Rose source file — run or edit in the Rose shell";
    ouvrir = (void*)"Run with Rose";
    console = (void*)"Edit with Rose shell";
  }
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(rac) + (long)(b))) + (long)(".rose")), "", prog)));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(rac) + (long)(b))) + (long)(prog)), "", nom)));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(rac) + (long)(b))) + (long)(prog)), "FriendlyName", nom)));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(rac) + (long)(b))) + (long)(prog)), "Description", desc)));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(((long)(((long)(rac) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("DefaultIcon")), "", ((long)(((long)(((long)(q) + (long)(exe))) + (long)(",0"))) + (long)(q)))));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(((long)(((long)(((long)(((long)(rac) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("open")), "", ouvrir)));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(rac) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("open"))) + (long)(b))) + (long)("command")), "", ((long)(((long)(((long)(((long)(((long)(((long)(q) + (long)(exe))) + (long)(q))) + (long)(" run "))) + (long)(q))) + (long)("%1"))) + (long)(q)))));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(((long)(((long)(((long)(((long)(rac) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("console")), "", console)));
  out = (void*)((long)(out) + (long)(c0_reg_add(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(rac) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("console"))) + (long)(b))) + (long)("command")), "", ((long)(((long)(((long)(((long)(((long)(((long)(q) + (long)(exe))) + (long)(q))) + (long)(" console "))) + (long)(q))) + (long)("%1"))) + (long)(q)))));
  return (void*)out;
  return NULL;
}

void* c0_assoc_dry(void* hklm, void* exe, void* en, void* remove) {
  return (void*)"";
  return NULL;
}

void* c0_assoc_aide(void) {
  return (void*)"";
  return NULL;
}

void* c0_update_aide(void* cmd) {
  void* t = NULL;
  t = (void*)((long)(((long)("rose ") + (long)(cmd))) + (long)(" [--dry-run] [--force] [--velopack]\\n\\n"));
  t = (void*)((long)(t) + (long)("Découverte site-first : manifeste du site Rose, puis cache local, puis GitHub (repli),\\n"));
  t = (void*)((long)(t) + (long)("puis manifeste Velopack local. Paquet COMPLET uniquement, SHA-256 vérifié,\\n"));
  t = (void*)((long)(t) + (long)("bascule de current, rafraîchissement du PATH, réaffirmation de l'association .rose.\\n\\n"));
  t = (void*)((long)(t) + (long)("C0 : --dry-run affiche ce protocole sans réseau ni écriture.\\n"));
  t = (void*)((long)(t) + (long)("L'application réelle est refusée (rc=3) : aucun client HTTP, aucun lancement de\\n"));
  t = (void*)((long)(t) + (long)("processus, aucune primitive SHA-256, aucun accès au registre/PATH dans le moteur C0.\\n\\n"));
  t = (void*)((long)(((long)(((long)(t) + (long)("Exemple : rose "))) + (long)(cmd))) + (long)(" --dry-run\\n"));
  return (void*)t;
  return NULL;
}

void* c0_update_dry(void* cmd) {
  void* t = NULL;
  t = (void*)((long)(((long)(((long)("rose ") + (long)(cmd))) + (long)(" — dry-run (aucune écriture, aucun appel réseau)"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("Découverte site-first, ordre exact :"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("  1. ROSE_VELOPACK_URL (manifeste imposé)"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("  2. ROSE_LAUNCHER_API (API imposée)"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("  3. site Rose — https://stef302.github.io/Rose/telechargements/releases.json"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("  4. cache site local (TTL 300 s)"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("  5. GitHub (repli) — https://api.github.com/repos/Stef302/Rose/releases"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("  6. manifeste local <racine>/releases.win.json"))) + (long)(0));
  t = (void*)((long)(((long)(t) + (long)("Étapes : version > installée → .nupkg COMPLET → SHA-256 → extraction → current → PATH → association .rose"))) + (long)(0));
  if ((long)((cmd == "install"))) {
    t = (void*)((long)(((long)(t) + (long)("Installation minimale : <préfixe>/bin, artefact vérifié, current, PATH, association HKCU."))) + (long)(0));
  }
  t = (void*)((long)(((long)(t) + (long)("Rien n'a été modifié (rc=0)."))) + (long)(0));
  return (void*)t;
  return NULL;
}

void* c0_octets_bruts(void* l) {
  return (void*)"";
  return NULL;
}

void* c0_reg_file(void* hklm, void* exe, void* en, void* remove) {
  void* t = NULL;
  void* ouvrir = NULL;
  void* k = NULL;
  void* prog = NULL;
  void* console = NULL;
  void* e = NULL;
  void* q = NULL;
  void* nom = NULL;
  void* rac = NULL;
  void* b = NULL;
  void* desc = NULL;
  rac = (void*)"HKEY_CURRENT_USER\\\\Software\\\\Classes";
  if ((long)((hklm == 1))) {
    rac = (void*)"HKEY_LOCAL_MACHINE\\\\SOFTWARE\\\\Classes";
  }
  t = (void*)((long)(((long)(((long)(((long)("Windows Registry Editor Version 5.00") + (long)(0))) + (long)(0))) + (long)(0))) + (long)(0));
  prog = (void*)"Rose.Source.1";
  nom = (void*)"Fichier source Rose";
  desc = (void*)"Fichier source Rose — exécuter ou éditer avec le shell Rose";
  ouvrir = (void*)"Exécuter avec Rose";
  console = (void*)"Éditer avec le shell Rose";
  if ((long)((en == 1))) {
    nom = (void*)"Rose source file";
    desc = (void*)"Rose source file — run or edit in the Rose shell";
    ouvrir = (void*)"Run with Rose";
    console = (void*)"Edit with Rose shell";
  }
  q = (void*)NULL;
  b = (void*)NULL;
  e = (void*)((long)(0) + (long)(0));
  if ((long)((remove == 1))) {
    t = (void*)((long)(((long)(((long)(((long)(((long)(t) + (long)("-"))) + (long)(rac))) + (long)(b))) + (long)(".rose"))) + (long)(e));
    t = (void*)((long)(((long)(((long)(((long)(((long)(t) + (long)("-"))) + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)(e));
    return (void*)t;
  }
  k = (void*)((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(".rose"))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(prog))) + (long)(q))) + (long)(e))) + (long)(e));
  k = (void*)((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(nom))) + (long)(q))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(t) + (long)("\\\"FriendlyName\\\"="))) + (long)(q))) + (long)(nom))) + (long)(q))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)("\\\"Description\\\"="))) + (long)(q))) + (long)(desc))) + (long)(q))) + (long)(e))) + (long)(e));
  k = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("DefaultIcon"))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(exe))) + (long)(",0"))) + (long)(q))) + (long)(e))) + (long)(e));
  k = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("open"))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(ouvrir))) + (long)(q))) + (long)(e))) + (long)(e));
  k = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("open"))) + (long)(b))) + (long)("command"))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(exe))) + (long)(q))) + (long)(" run "))) + (long)(q))) + (long)("%1"))) + (long)(q))) + (long)(e))) + (long)(e));
  k = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("console"))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(console))) + (long)(q))) + (long)(e))) + (long)(e));
  k = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)("[") + (long)(rac))) + (long)(b))) + (long)(prog))) + (long)(b))) + (long)("shell"))) + (long)(b))) + (long)("console"))) + (long)(b))) + (long)("command"))) + (long)("]"))) + (long)(e));
  t = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(t) + (long)(k))) + (long)("@="))) + (long)(q))) + (long)(exe))) + (long)(q))) + (long)(" console "))) + (long)(q))) + (long)("%1"))) + (long)(q))) + (long)(e));
  return (void*)t;
  return NULL;
}

void* c0_refus(void* cmd) {
  return (void*)"";
  return NULL;
}

void* rvm_parts(void* s) {
Liste* tmp270 = liste_new(1);
tmp270->data[0] = (long)"";
  return (void*)tmp270;
  return NULL;
}

void* rvm_vstr_i(void* v) {
  return (void*)0;
  return NULL;
}

void* rvm_octet_c(void* p) {
  void* v = NULL;
  v = (void*)rvm_octet(p);
  return (void*)NULL;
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
  return (void*)NULL;
  return NULL;
}

void* rvm_ival(void* s) {
  return (void*)0;
  return NULL;
}

void* rvm_i2(void* s) {
  return (void*)NULL;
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
  return (void*)"";
  return NULL;
}

void* rvm_bool(void* p) {
  return (void*)rvm_u8(p);
  return NULL;
}

void* rvm_skip_expr(void* p) {
  return (void*)0;
  return NULL;
}

void* rvm_skip_instrs(void* p, void* n) {
  return (void*)0;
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
  void* t = NULL;
  void* rvm_env = NULL;
  void* tdeux = NULL;
  void* paire = NULL;
  void* i = NULL;
  i = (void*)((long)(((Liste*)rvm_env)->len) - (long)(1));
  while ((long)((i >= base))) {
    paire = (void*)((Liste*)rvm_env)->data[(long)i];
    if ((long)(((((Liste*)paire)->len > 0) && (0 == "@")))) {
      i = (void*)((long)(0) + (long)(1));
      paire = (void*)"";
    }
    if ((long)(((((Liste*)paire)->len > 0) && (0 != "@")))) {
      t = (void*)rvm_take(paire, 0);
      if ((long)((rvm_iv(t) == nom))) {
        tdeux = (void*)rvm_take(paire, rvm_ip(t));
        return (void*)rvm_iv(tdeux);
      }
    }
    i = (void*)((long)(i) - (long)(1));
  }
  return (void*)vi("0");
  return NULL;
}

void* rvm_find_fn(void* nom) {
  void* i = NULL;
  void* rvm_fn_nom = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)rvm_fn_nom)->len))) {
    if ((long)((((Liste*)rvm_fn_nom)->data[(long)i] == nom))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* rvm_eval(void* p, void* base, void* prof) {
  void* mutvar = NULL;
  void* ltxt = NULL;
  void* x = NULL;
  void* op = NULL;
  void* j = NULL;
  void* tx = NULL;
  void* v = NULL;
  void* fi = NULL;
  void* i = NULL;
  void* lnom = NULL;
  void* cle = NULL;
  void* tab = NULL;
  void* lst = NULL;
  void* q = NULL;
  void* rationnel = NULL;
  void* y = NULL;
  void* re = NULL;
  void* vent = NULL;
  void* r = NULL;
  void* ix = NULL;
  void* nargs = NULL;
  void* n = NULL;
  void* elem = NULL;
  void* module = NULL;
  void* tag = NULL;
  void* flott = NULL;
  void* k = NULL;
  void* prod = NULL;
  void* texte = NULL;
  void* nn = NULL;
  void* arge = NULL;
  void* na = NULL;
  void* args = NULL;
  void* nom = NULL;
  void* rt = NULL;
  void* b = NULL;
  tag = (void*)rvm_octet(p);
  q = (void*)((long)(p) + (long)(1));
  r = (void*)"";
  v = (void*)vi("0");
  x = (void*)vi("0");
  y = (void*)vi("0");
  if ((long)((tag == 1))) {
    r = (void*)rvm_str(q);
    texte = (void*)rvm_iv(r);
    q = (void*)rvm_ip(r);
    flott = (void*)rvm_octet(q);
    rationnel = (void*)rvm_octet(((long)(q) + (long)(1)));
    q = (void*)((long)(((long)(q) + (long)(4))) + (long)(4));
    if ((long)(((flott == 1) || (rationnel == 1)))) {
      v = (void*)vf(texte);
    } else {
      v = (void*)vi(texte);
    }
  } else {
    if ((long)((tag == 2))) {
      q = (void*)((long)(((long)(q) + (long)(16))) + (long)(4));
      v = (void*)vs("");
    } else {
      if ((long)((tag == 3))) {
        r = (void*)rvm_str(q);
        ltxt = (void*)rvm_iv(r);
        v = (void*)vs(ltxt);
        q = (void*)((long)(rvm_ip(r)) + (long)(4));
      } else {
        if ((long)((tag == 4))) {
          b = (void*)rvm_octet(q);
          v = (void*)vb((b == 1));
          q = (void*)((long)(((long)(q) + (long)(1))) + (long)(4));
        } else {
          if ((long)((tag == 5))) {
            r = (void*)rvm_str(q);
            lnom = (void*)rvm_iv(r);
            v = (void*)rvm_lookup(lnom, base);
            q = (void*)((long)(rvm_ip(r)) + (long)(4));
          } else {
            if ((long)((tag == 6))) {
              r = (void*)rvm_str(q);
              nom = (void*)rvm_iv(r);
              q = (void*)rvm_ip(r);
              r = (void*)rvm_str(q);
              module = (void*)rvm_iv(r);
              q = (void*)rvm_ip(r);
              r = (void*)rvm_u32(q);
              nargs = (void*)rvm_ival(r);
              q = (void*)rvm_ip(r);
              mutvar = (void*)"";
              if ((long)((((nom == "inserer") || (nom == "joindre")) && (nargs >= 2)))) {
                if ((long)((rvm_octet(q) == 5))) {
                  rt = (void*)rvm_str(((long)(q) + (long)(1)));
                  mutvar = (void*)rvm_iv(rt);
                }
              }
Liste* tmp271 = liste_new(1);
tmp271->data[0] = (long)"";
              args = (void*)tmp271;
              i = (void*)0;
              while ((long)((i < nargs))) {
                re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                arge = (void*)rvm_iv(re);
liste_joindre((Liste*)args, (long)arge);
                args;
                q = (void*)rvm_ip(re);
                i = (void*)((long)(i) + (long)(1));
              }
              q = (void*)((long)(q) + (long)(4));
              if ((long)(((nom == "argument") && (((Liste*)args)->len >= 2)))) {
                ix = (void*)((long)(rvm_vstr_i(((Liste*)args)->data[(long)1])) + (long)(4));
                v = (void*)vs(NULL);
              } else {
                if ((long)((nom == "nb_arguments"))) {
                  na = (void*)((long)(0) - (long)(4));
                  if ((long)((na < 0))) {
                    na = (void*)0;
                  }
                  v = (void*)vi(NULL);
                } else {
                  fi = (void*)rvm_find_fn(nom);
                  if ((long)((fi > 0))) {
                    v = (void*)rvm_call_fn(fi, args, ((long)(prof) + (long)(1)));
                  } else {
                    v = (void*)call_prim(nom, args);
                  }
                }
              }
              if ((long)((((Liste*)mutvar)->len > 0))) {
                rvm_lier(mutvar, v);
              }
            } else {
              if ((long)((tag == 7))) {
                r = (void*)rvm_str(q);
                op = (void*)rvm_iv(r);
                q = (void*)rvm_ip(r);
                re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                x = (void*)rvm_iv(re);
                q = (void*)rvm_ip(re);
                re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                y = (void*)rvm_iv(re);
                q = (void*)((long)(rvm_ip(re)) + (long)(4));
                v = (void*)rvm_binaire(op, x, y);
              } else {
                if ((long)((tag == 8))) {
                  r = (void*)rvm_str(q);
                  op = (void*)rvm_iv(r);
                  q = (void*)rvm_ip(r);
                  re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                  x = (void*)rvm_iv(re);
                  q = (void*)((long)(rvm_ip(re)) + (long)(4));
                  v = (void*)x;
                  if ((long)((((op == "-") || (op == "neg")) || (op == "−")))) {
                    v = (void*)val_neg(x);
                  }
                  if ((long)((((op == "non") || (op == "!")) || (op == "¬")))) {
                    v = (void*)vb((!(val_truth(x))));
                  }
                } else {
                  if ((long)((((((tag == 9) || (tag == 11)) || (tag == 12)) || (tag == 13)) || (tag == 14)))) {
                    re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                    x = (void*)rvm_iv(re);
                    q = (void*)((long)(rvm_ip(re)) + (long)(4));
                    nn = (void*)rvm_vstr_i(x);
                    if ((long)((tag == 9))) {
                      v = (void*)vi(fact_big(nn));
                    }
                    if ((long)((tag == 11))) {
                      v = (void*)vi(rvm_sousfact(nn));
                    }
                    if ((long)((tag == 12))) {
                      v = (void*)vi(rvm_primorielle(nn));
                    }
                    if ((long)((tag == 13))) {
                      v = (void*)vi(rvm_terminal(nn));
                    }
                    if ((long)((tag == 14))) {
                      v = (void*)vi(rvm_superfact(nn));
                    }
                  } else {
                    if ((long)((tag == 10))) {
                      re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                      x = (void*)rvm_iv(re);
                      q = (void*)rvm_ip(re);
                      k = (void*)rvm_octet(q);
                      q = (void*)((long)(((long)(q) + (long)(1))) + (long)(4));
                      nn = (void*)rvm_vstr_i(x);
                      prod = (void*)"1";
                      j = (void*)nn;
                      while ((long)((j > 0))) {
                        prod = (void*)bmul(prod, NULL);
                        j = (void*)((long)(j) - (long)(k));
                      }
                      v = (void*)vi(prod);
                    } else {
                      if ((long)((tag == 15))) {
                        re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                        x = (void*)rvm_iv(re);
                        q = (void*)rvm_ip(re);
                        re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                        y = (void*)rvm_iv(re);
                        q = (void*)((long)(rvm_ip(re)) + (long)(4));
                        tx = (void*)vtag(x);
                        v = (void*)"v:";
                        if ((long)((tx == "s"))) {
                          ix = (void*)rvm_vstr_i(y);
                          v = (void*)vs(NULL);
                        }
                        if ((long)((tx == "l"))) {
                          v = (void*)lst_get(x, rvm_vstr_i(y));
                        }
                        if ((long)((tx == "t"))) {
                          v = (void*)tab_get(x, val_str(y));
                        }
                      } else {
                        if ((long)((tag == 16))) {
                          r = (void*)rvm_u32(q);
                          n = (void*)rvm_ival(r);
                          q = (void*)rvm_ip(r);
                          lst = (void*)lst_empty();
                          i = (void*)0;
                          while ((long)((i < n))) {
                            re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                            elem = (void*)rvm_iv(re);
                            lst = (void*)lst_append(lst, elem);
                            q = (void*)rvm_ip(re);
                            i = (void*)((long)(i) + (long)(1));
                          }
                          q = (void*)((long)(q) + (long)(4));
                          v = (void*)lst;
                        } else {
                          if ((long)((tag == 17))) {
                            q = (void*)((long)(((long)(q) + (long)(1))) + (long)(4));
                            v = (void*)lst_empty();
                          } else {
                            if ((long)((tag == 18))) {
                              r = (void*)rvm_u32(q);
                              n = (void*)rvm_ival(r);
                              q = (void*)rvm_ip(r);
                              tab = (void*)tab_empty();
                              i = (void*)0;
                              while ((long)((i < n))) {
                                r = (void*)rvm_str(q);
                                cle = (void*)rvm_iv(r);
                                q = (void*)rvm_ip(r);
                                re = (void*)rvm_eval(q, base, ((long)(prof) + (long)(1)));
                                vent = (void*)rvm_iv(re);
                                tab = (void*)tab_set(tab, cle, vent);
                                q = (void*)rvm_ip(re);
                                i = (void*)((long)(i) + (long)(1));
                              }
                              q = (void*)((long)(q) + (long)(4));
                              v = (void*)tab;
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
  return (void*)((long)(rvm_p10(q)) + (long)(v));
  return NULL;
}

void* rvm_binaire(void* op, void* x, void* y) {
  return (void*)"";
  return NULL;
}

void* rvm_sousfact(void* n) {
  void* r = NULL;
  void* i = NULL;
  r = (void*)"1";
  i = (void*)1;
  while ((long)((i <= n))) {
    r = (void*)bmul(NULL, r);
    if ((long)((((long)(i) % (long)(2)) == 0))) {
      r = (void*)badd(r, "1");
    } else {
      r = (void*)bsub(r, "1");
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rvm_est_premier_str(void* n) {
  return (void*)0;
  return NULL;
}

void* rvm_primorielle(void* n) {
  return (void*)"";
  return NULL;
}

void* rvm_terminal(void* n) {
  return (void*)"";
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
  void* rr = NULL;
  void* rvm_principal = NULL;
  void* fin = NULL;
  void* r = NULL;
  r = (void*)rvm_charger(chemin);
  if ((long)((r != "OK"))) {
    NULL;
    return (void*)1;
  }
  fin = (void*)((long)(((Liste*)rvm_principal)->len) - (long)(1));
  if ((long)((fin < 2))) {
    NULL;
    return (void*)1;
  }
  rr = (void*)rvm_exec(((Liste*)rvm_principal)->data[(long)1], ((Liste*)rvm_principal)->data[(long)2], 0, 0);
  if ((long)((rvm_i2(rr) == 2))) {
    NULL;
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* cn_code_op(void* nom) {
  return (void*)0;
  return NULL;
}

void* bu_noms_ops(void) {
  void* r = NULL;
Liste* tmp272 = liste_new(1);
tmp272->data[0] = (long)"";
  r = (void*)tmp272;
liste_joindre((Liste*)r, (long)"nop");
  r;
liste_joindre((Liste*)r, (long)"imm");
  r;
liste_joindre((Liste*)r, (long)"mov");
  r;
liste_joindre((Liste*)r, (long)"add");
  r;
liste_joindre((Liste*)r, (long)"sub");
  r;
liste_joindre((Liste*)r, (long)"mul");
  r;
liste_joindre((Liste*)r, (long)"and");
  r;
liste_joindre((Liste*)r, (long)"or");
  r;
liste_joindre((Liste*)r, (long)"xor");
  r;
liste_joindre((Liste*)r, (long)"load");
  r;
liste_joindre((Liste*)r, (long)"store");
  r;
liste_joindre((Liste*)r, (long)"jmp");
  r;
liste_joindre((Liste*)r, (long)"call");
  r;
liste_joindre((Liste*)r, (long)"ret");
  r;
liste_joindre((Liste*)r, (long)"syscall");
  r;
liste_joindre((Liste*)r, (long)"hlt");
  r;
liste_joindre((Liste*)r, (long)"jmp_rel8");
  r;
liste_joindre((Liste*)r, (long)"in_port");
  r;
liste_joindre((Liste*)r, (long)"out_port");
  r;
liste_joindre((Liste*)r, (long)"jz_rel8");
  r;
liste_joindre((Liste*)r, (long)"test_al");
  r;
  return (void*)r;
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
Liste* tmp273 = liste_new(1);
tmp273->data[0] = (long)"";
  return (void*)tmp273;
  return NULL;
}

void* bu_sequence(void) {
Liste* tmp274 = liste_new(1);
tmp274->data[0] = (long)0;
  return (void*)tmp274;
  return NULL;
}

void* bu_operation(void* nom, void* args) {
  void* k = NULL;
  void* cn_ops_flat = NULL;
  void* v = NULL;
  void* code = NULL;
  void* cn_ops_idx = NULL;
  code = (void*)cn_code_op(nom);
  if ((long)((code < 0))) {
    return (void*)((long)(0) - (long)(1));
  }
liste_joindre((Liste*)cn_ops_idx, (long)((Liste*)cn_ops_flat)->len);
  cn_ops_idx;
liste_joindre((Liste*)cn_ops_flat, (long)code);
  cn_ops_flat;
  k = (void*)0;
  while ((long)((k < 3))) {
    v = (void*)0;
    if ((long)((k < ((Liste*)args)->len))) {
      v = (void*)((Liste*)args)->data[(long)k];
    }
liste_joindre((Liste*)cn_ops_flat, (long)v);
    cn_ops_flat;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(((Liste*)cn_ops_idx)->len) - (long)(1));
  return NULL;
}

void* cn_le(void* v, void* nb, void* r) {
  return (void*)0;
  return NULL;
}

void* bu_traduire(void* seq, void* cible) {
Liste* tmp275 = liste_new(1);
tmp275->data[0] = (long)0;
  return (void*)tmp275;
  return NULL;
}

void* bu_octets(void* octets) {
  return (void*)"";
  return NULL;
}

void* bu_emettre(void* seq, void* cible, void* chemin) {
  void* o = NULL;
  o = (void*)bu_traduire(seq, cible);
  NULL;
  return (void*)((long)(((Liste*)o)->len) - (long)(1));
  return NULL;
}

void* ln_config(void* adresse_charge, void* alignement, void* entre) {
  void* cfg = NULL;
Liste* tmp276 = liste_new(4);
tmp276->data[0] = (long)adresse_charge;
tmp276->data[1] = (long)alignement;
tmp276->data[2] = (long)entre;
tmp276->data[3] = (long)0;
  cfg = (void*)tmp276;
  return (void*)cfg;
  return NULL;
}

void* ln_ajouter_section(void* nom, void* octets) {
  return (void*)0;
  return NULL;
}

void* ln_ecrire(void* config, void* chemin) {
  void* cn_sec_idx = NULL;
  void* k = NULL;
  void* debut = NULL;
  void* cn_sec_oct = NULL;
  void* s = NULL;
  debut = (void*)((Liste*)cn_sec_idx)->data[(long)((long)(((Liste*)cn_sec_idx)->len) - (long)(1))];
  s = (void*)"";
  k = (void*)((long)(debut) + (long)(1));
  while ((long)((k < ((Liste*)cn_sec_oct)->len))) {
    s = (void*)((long)(s) + (long)(octet_brut(((Liste*)cn_sec_oct)->data[(long)k])));
    k = (void*)((long)(k) + (long)(1));
  }
  NULL;
  return (void*)((long)(((long)(((Liste*)cn_sec_oct)->len) - (long)(1))) - (long)(debut));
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
  return (void*)0;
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
liste_joindre((Liste*)l, (long)v);
  l;
  return (void*)an_nc(l);
  return NULL;
}

void* an_dit(void* msg) {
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
  void* s = NULL;
  s = (void*)t;
  if ((long)(((((Liste*)s)->len >= 2) && (0 == "--")))) {
    s = (void*)NULL;
  }
  return (void*)NULL;
  return NULL;
}

void* an_tk(void* p) {
  return (void*)"";
  return NULL;
}

void* an_tokenize(void* s) {
  void* an_tok = NULL;
  void* j = NULL;
  void* buf = NULL;
  void* n = NULL;
  void* ch = NULL;
  void* fin = NULL;
  void* i = NULL;
  void* nx = NULL;
  void* c = NULL;
  n = (void*)((Liste*)NULL)->len;
  i = (void*)0;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((((c == " ") || (c == "\\t")) || (c == "\\r")))) {
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)(((c == "(") || (c == ")")))) {
        an_ac(an_tok, c);
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((c == "\\\""))) {
          j = (void*)((long)(i) + (long)(1));
          buf = (void*)"";
          fin = (void*)0;
          while ((long)(((j < n) && (fin == 0)))) {
            ch = (void*)NULL;
            if ((long)(((ch == "\\\\") && (((long)(j) + (long)(1)) < n)))) {
              nx = (void*)NULL;
              if ((long)((nx == "n"))) {
                buf = (void*)((long)(buf) + (long)("\\n"));
              } else {
                if ((long)((nx == "t"))) {
                  buf = (void*)((long)(buf) + (long)("\\t"));
                } else {
                  if ((long)((nx == "r"))) {
                    buf = (void*)((long)(buf) + (long)("\\r"));
                  } else {
                    buf = (void*)((long)(buf) + (long)(nx));
                  }
                }
              }
              j = (void*)((long)(j) + (long)(2));
            } else {
              if ((long)((ch == "\\\""))) {
                fin = (void*)1;
                j = (void*)((long)(j) + (long)(1));
              } else {
                buf = (void*)((long)(buf) + (long)(ch));
                j = (void*)((long)(j) + (long)(1));
              }
            }
          }
          an_ac(an_tok, buf);
          i = (void*)j;
        } else {
          j = (void*)i;
          fin = (void*)0;
          while ((long)(((j < n) && (fin == 0)))) {
            ch = (void*)NULL;
            if ((long)(((((((ch == " ") || (ch == "\\t")) || (ch == "\\r")) || (ch == "(")) || (ch == ")")) || (ch == "\\\"")))) {
              fin = (void*)1;
            }
            if ((long)((fin == 0))) {
              j = (void*)((long)(j) + (long)(1));
            }
          }
          an_ac(an_tok, NULL);
          i = (void*)j;
        }
      }
    }
  }
  return (void*)an_nc(an_tok);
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
  void* an_fnnops = NULL;
  void* an_fnsoff = NULL;
  void* an_fnpn = NULL;
  void* an_fnnslots = NULL;
  void* an_opstart = NULL;
  an_ai(an_fnnops, ((long)(an_ni(an_opstart)) - (long)(nops_avant)));
  an_ai(an_fnnslots, nsl);
  an_ai(an_fnpn, pn);
  an_ai(an_fnsoff, soff);
  return (void*)NULL;
  return NULL;
}

void* an_parse(void* rir) {
  return (void*)0;
  return NULL;
}

void* an_nfn(void) {
  void* an_fn_nom = NULL;
  return (void*)an_nc(an_fn_nom);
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
  return (void*)((long)(((long)(((long)(0) - (long)(20))) - (long)(4))) * (long)(an_nslots(NULL)));
  return NULL;
}

void* an_emit(void* code, void* a, void* b, void* c) {
  return (void*)0;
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
  an_emit(9, 0, 5, ((long)(((long)(((long)(0) - (long)(12))) - (long)(4))) * (long)(0)));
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
  void* cadre = NULL;
  void* an_fnpn = NULL;
  void* pn = NULL;
  void* i = NULL;
  void* scr = NULL;
  scr = (void*)an_scratch(NULL);
  an_emit(10, 3, 4, ((long)(0) - (long)(4)));
  an_emit(10, 5, 4, ((long)(0) - (long)(8)));
  an_emit(2, 3, 4, 0);
  cadre = (void*)((long)(((long)(0) - (long)(scr))) + (long)(8));
  an_emit(1, 2, cadre, 0);
  an_emit(4, 1, 2, 4);
  an_emit(2, 5, 3, 0);
  pn = (void*)an_gi(an_fnpn, fi);
  i = (void*)0;
  while ((long)((i < pn))) {
    an_emit(9, 0, 5, ((long)(((long)(4) + (long)(4))) * (long)(i)));
    an_emit(10, 0, 5, ((long)(((long)(((long)(0) - (long)(12))) - (long)(4))) * (long)(i)));
    i = (void*)((long)(i) + (long)(1));
  }
  an_emit(1, 0, 0, 0);
  an_emit(10, 0, 5, scr);
  an_emit(10, 0, 5, ((long)(scr) + (long)(4)));
  an_emit(10, 0, 5, ((long)(scr) + (long)(8)));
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
  void* an_fnnops = NULL;
  void* an_fnentrydesc = NULL;
  void* an_desc = NULL;
  void* base = NULL;
  void* an_fnfirst = NULL;
  void* n = NULL;
  void* nd = NULL;
  void* an_opmap = NULL;
  void* i = NULL;
  void* an_curfn = NULL;
  void* an_fnopbase = NULL;
liste_joindre((Liste*)an_curfn, (long)fi);
  an_curfn;
  an_ai(an_fnopbase, an_ni(an_opmap));
  an_ai(an_fnentrydesc, ((long)(0) + (long)(1)));
  an_prologue(NULL);
  base = (void*)an_gi(an_fnfirst, fi);
  n = (void*)an_gi(an_fnnops, fi);
  i = (void*)0;
  while ((long)((i < n))) {
    an_ai(an_opmap, ((long)(0) + (long)(1)));
    an_lower_op(NULL, ((long)(base) + (long)(i)));
    i = (void*)((long)(i) + (long)(1));
  }
  nd = (void*)NULL;
  if ((long)(((nd < 1) || (an_dget(nd, 1) != 13)))) {
    an_epilogue(NULL);
  }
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
  return (void*)0;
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
  return (void*)0;
  return NULL;
}

void* an_emit_final(void* cible) {
Liste* tmp277 = liste_new(1);
tmp277->data[0] = (long)0;
  return (void*)tmp277;
  return NULL;
}

void* an_abaisse_rir(void* rir, void* cible) {
  void* p = NULL;
  void* prof = NULL;
  void* fi = NULL;
  void* tour = NULL;
  void* change = NULL;
  void* nf = NULL;
  cible = (void*)cible;
  if ((long)((((Liste*)cible)->len == 0))) {
    cible = (void*)"x86_32";
  }
  an_init();
  prof = (void*)an_parse(NULL);
  nf = (void*)an_nfn();
  fi = (void*)1;
  while ((long)((fi <= nf))) {
    an_lower_fn(fi);
    fi = (void*)((long)(fi) + (long)(1));
  }
  an_expand();
  p = (void*)bu_cible(cible);
  tour = (void*)0;
  change = (void*)1;
  while ((long)(((tour < 12) && (change == 1)))) {
    an_raz_calc();
    an_calcul_offsets(p);
    change = (void*)an_marque_longs();
    tour = (void*)((long)(tour) + (long)(1));
  }
  if ((long)((tour >= 12))) {
    an_dit("point_fixe_sauts_non_stable");
  }
  return (void*)an_emit_final(p);
  return NULL;
}

void* cn_entier_rir(void* rir) {
  return (void*)0;
  return NULL;
}

void* cn_soutenable(void* rir) {
  void* q = NULL;
  void* n = NULL;
  void* p = NULL;
  void* nb = NULL;
  n = (void*)((Liste*)rir)->len;
  p = (void*)0;
  nb = (void*)0;
  while ((long)((((long)(p) + (long)(9)) <= n))) {
    if ((long)((0 == "fonction "))) {
      nb = (void*)((long)(nb) + (long)(1));
    }
    p = (void*)((long)(p) + (long)(1));
  }
  if ((long)((nb != 1))) {
    return (void*)0;
  }
  if ((long)((g4_pos(rir, " slot ") >= 0))) {
    return (void*)0;
  }
  if ((long)((g4_pos(rir, "bin ") >= 0))) {
    return (void*)0;
  }
  q = (void*)0;
  while ((long)((((long)(q) + (long)(5)) <= n))) {
    if ((long)((0 == "(app "))) {
      if ((long)((0 != "(app afficher (n "))) {
        return (void*)0;
      }
    }
    q = (void*)((long)(q) + (long)(1));
  }
  if ((long)((g4_pos(rir, "(n ") < 0))) {
    return (void*)0;
  }
  return (void*)1;
  return NULL;
}

void* cn_abaisser(void* rir) {
Liste* tmp278 = liste_new(1);
tmp278->data[0] = (long)0;
  return (void*)tmp278;
  return NULL;
}

void* mc_aot_soutenable(void* rir) {
  return (void*)0;
  return NULL;
}

void* mc_aot_auto_possible(void* rir) {
  void* refus = NULL;
  void* premier_c = NULL;
  void* ls = NULL;
  void* j = NULL;
  void* deb = NULL;
  void* q = NULL;
  void* n = NULL;
  void* p = NULL;
  void* tete_l = NULL;
  void* esp_l = NULL;
  void* i = NULL;
  void* ligne = NULL;
  void* reste_l = NULL;
  n = (void*)((Liste*)rir)->len;
  if ((long)(((n == 0) || (n > 200000)))) {
    return (void*)0;
  }
Liste* tmp279 = liste_new(30);
tmp279->data[0] = (long)"flottant";
tmp279->data[1] = (long)"rationnel";
tmp279->data[2] = (long)"complexe";
tmp279->data[3] = (long)"irrationnel";
tmp279->data[4] = (long)"tampon";
tmp279->data[5] = (long)"(c ";
tmp279->data[6] = (long)"argument";
tmp279->data[7] = (long)"nb_arguments";
tmp279->data[8] = (long)"hasard";
tmp279->data[9] = (long)"graine";
tmp279->data[10] = (long)"/dev/stdin";
tmp279->data[11] = (long)"ecrire";
tmp279->data[12] = (long)"afficher_erreur";
tmp279->data[13] = (long)"surcharge";
tmp279->data[14] = (long)"appel_surcharge";
tmp279->data[15] = (long)"(fn ";
tmp279->data[16] = (long)"fn (";
tmp279->data[17] = (long)"puissance";
tmp279->data[18] = (long)"factorielle";
tmp279->data[19] = (long)"fibonacci";
tmp279->data[20] = (long)"est_premier";
tmp279->data[21] = (long)"pgcd";
tmp279->data[22] = (long)"temps";
tmp279->data[23] = (long)"millisecondes";
tmp279->data[24] = (long)"bin /";
tmp279->data[25] = (long)"bin //";
tmp279->data[26] = (long)"bin div";
tmp279->data[27] = (long)"bin ^";
tmp279->data[28] = (long)"b vraie";
tmp279->data[29] = (long)"b faux";
  refus = (void*)tmp279;
  ls = (void*)mc_scan_lignes(rir);
  i = (void*)1;
  while ((long)((i < ((Liste*)ls)->len))) {
    ligne = (void*)((Liste*)ls)->data[(long)i];
    j = (void*)0;
    while ((long)((j < ((Liste*)refus)->len))) {
      if ((long)((g4_pos(ligne, ((Liste*)refus)->data[(long)j]) >= 0))) {
        return (void*)0;
      }
      j = (void*)((long)(j) + (long)(1));
    }
    q = (void*)g4_pos(ligne, "entier ");
    while ((long)((q >= 0))) {
      p = (void*)((long)(q) + (long)(7));
      if ((long)(((p < ((Liste*)ligne)->len) && (0 == "-")))) {
        p = (void*)((long)(p) + (long)(1));
      }
      deb = (void*)p;
      while ((long)((((p < ((Liste*)ligne)->len) && (0 >= 48)) && (0 <= 57)))) {
        p = (void*)((long)(p) + (long)(1));
      }
      if ((long)((((long)(p) - (long)(deb)) > 18))) {
        return (void*)0;
      }
      if ((long)((((long)(p) - (long)(deb)) == 18))) {
        if ((long)((0 > 0))) {
          return (void*)0;
        }
      }
      q = (void*)g4_pos(NULL, "entier ");
      if ((long)((q >= 0))) {
        q = (void*)((long)(q) + (long)(p));
      }
    }
    premier_c = (void*)NULL;
    if ((long)((((((Liste*)premier_c)->len == 1) && (0 >= 48)) && (0 <= 57)))) {
      reste_l = (void*)NULL;
      esp_l = (void*)g4_pos(reste_l, " ");
      tete_l = (void*)reste_l;
      if ((long)((esp_l > 0))) {
        tete_l = (void*)NULL;
      }
      if ((long)((tete_l == "lire"))) {
        return (void*)0;
      }
    }
    if ((long)(((g4_pos(ligne, "afficher") >= 0) || (g4_pos(ligne, "(app chaine") >= 0)))) {
      if ((long)((((((((g4_pos(ligne, " bin <") >= 0) || (g4_pos(ligne, " bin >") >= 0)) || (g4_pos(ligne, " bin ==") >= 0)) || (g4_pos(ligne, " bin !=") >= 0)) || (g4_pos(ligne, " et ") >= 0)) || (g4_pos(ligne, " ou ") >= 0)) || (g4_pos(ligne, " non ") >= 0)))) {
        return (void*)0;
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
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
  void* r = NULL;
  void* i = NULL;
  void* c = NULL;
  r = (void*)"'";
  i = (void*)0;
  while ((long)((i < ((Liste*)s)->len))) {
    c = (void*)NULL;
    if ((long)((c == "'"))) {
      r = (void*)((long)(r) + (long)("'\\\\''"));
    } else {
      r = (void*)((long)(r) + (long)(c));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(r) + (long)("'"));
  return NULL;
}

int main(void) {
  printf("Pollen shard compilé (pas de $principal)\n");
  return 0;
}