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
long ip;
long rem;
void* seen;
long digs;
long rep;
long stop;
long k;
long found;
long dg;
long frac;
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
  if ((long)((((Liste*)p)->len == 0))) {
    return (void*)0;
  }
  return (void*)(0 == 47);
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
  return (void*)"";
  return NULL;
}

void* lsrc_ls_import_suivant(void* src, void* debut) {
  void* egc = NULL;
  void* ap = NULL;
  void* av = NULL;
  void* ecl = NULL;
  void* q = NULL;
  void* c = NULL;
  void* n = NULL;
  void* fin = NULL;
  void* j = NULL;
  n = (void*)((Liste*)src)->len;
  j = (void*)debut;
  egc = (void*)0;
  ecl = (void*)0;
  while ((long)((j < n))) {
    c = (void*)NULL;
    if ((long)(ecl)) {
      if ((long)((c == 10))) {
        ecl = (void*)0;
      }
    } else {
      if ((long)(egc)) {
        if ((long)((c == 92))) {
          j = (void*)((long)(j) + (long)(1));
        } else {
          if ((long)((c == 34))) {
            egc = (void*)0;
          }
        }
      } else {
        if ((long)((c == 35))) {
          ecl = (void*)1;
        } else {
          if ((long)((c == 34))) {
            egc = (void*)1;
          } else {
            if ((long)((0 == "importer"))) {
              av = (void*)" ";
              if ((long)((j > 0))) {
                av = (void*)((Liste*)src)->data[(long)((long)(j) - (long)(1))];
              }
              ap = (void*)" ";
              if ((long)((((long)(j) + (long)(8)) < n))) {
                ap = (void*)((Liste*)src)->data[(long)((long)(j) + (long)(8))];
              }
              if ((long)(((!(lsrc_est_suite(NULL))) && (!(lsrc_est_suite(NULL)))))) {
                q = (void*)((long)(j) + (long)(8));
                while ((long)(((q < n) && ((((0 == 32) || (0 == 9)) || (0 == 10)) || (0 == 13))))) {
                  q = (void*)((long)(q) + (long)(1));
                }
                if ((long)(((q < n) && (0 == 34)))) {
                  fin = (void*)((long)(q) + (long)(1));
                  while ((long)(((fin < n) && (0 != 34)))) {
                    fin = (void*)((long)(fin) + (long)(1));
                  }
                  if ((long)((fin < n))) {
                    return (void*)((long)(((long)(((long)(((long)(0) + (long)("|"))) + (long)(0))) + (long)("|"))) + (long)(0));
                  }
                }
              }
            }
          }
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)"-1|-1|";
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
  return (void*)"";
  return NULL;
}

void* lsrc_rnat_join_nl(void* p, void* d, void* f) {
  return (void*)"";
  return NULL;
}

void* lsrc_est_chiffre(void* c) {
  return (void*)((0 >= 48) && (0 <= 57));
  return NULL;
}

void* lsrc_est_lettre(void* c) {
  if ((long)((0 < 128))) {
    return (void*)((((0 >= 65) && (0 <= 90)) || ((0 >= 97) && (0 <= 122))) || (0 == 95));
  }
  return (void*)((((((0 >= 192) && (0 <= 214)) || ((0 >= 216) && (0 <= 246))) || ((0 >= 248) && (0 <= 767))) || ((0 >= 880) && (0 <= 1279))) || ((0 >= 7680) && (0 <= 8191)));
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
  void* q = NULL;
  void* n = NULL;
  n = (void*)((Liste*)x)->len;
  q = (void*)((long)(p) + (long)(1));
  if ((long)((q < 0))) {
    q = (void*)0;
  }
  if ((long)((q >= n))) {
    q = (void*)((long)(n) - (long)(1));
  }
  return (void*)((Liste*)x)->data[(long)q];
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
  return (void*)"";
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
  if ((long)((ix <= 0))) {
    return (void*)0;
  }
  return (void*)lsrc_nb_pieces(((Liste*)fparams)->data[(long)ix], 59);
  return NULL;
}

void* sc_champ_pos(void* ch, void* ix, void* fparams) {
  return (void*)0;
  return NULL;
}

void* sc_champ_type(void* ch, void* ix, void* fparams) {
  void* pp = NULL;
  void* ent = NULL;
  void* pos = NULL;
  pos = (void*)sc_champ_pos(ch, ix, fparams);
  if ((long)((pos == 0))) {
    return (void*)"";
  }
  ent = (void*)lsrc_piece(((Liste*)fparams)->data[(long)ix], 59, pos);
  pp = (void*)lsrc_premier_pipe(ent);
  return (void*)NULL;
  return NULL;
}

void* sc_champ_off(void* ch, void* ix, void* fparams) {
  void* pos = NULL;
  pos = (void*)sc_champ_pos(ch, ix, fparams);
  if ((long)((pos == 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  return (void*)((long)(pos) - (long)(1));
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
  void* k = NULL;
  void* c = NULL;
  void* v = NULL;
  void* n = NULL;
  n = (void*)((Liste*)t)->len;
  if ((long)(((n < 1) || (n > 3)))) {
    return (void*)((long)(0) - (long)(1));
  }
  v = (void*)0;
  k = (void*)0;
  while ((long)((k < n))) {
    c = (void*)NULL;
    if ((long)(((c < 48) || (c > 57)))) {
      return (void*)((long)(0) - (long)(1));
    }
    v = (void*)((long)(((long)(((long)(v) * (long)(10))) + (long)(c))) - (long)(48));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)v;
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
  return (void*)0;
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
  void* g = NULL;
  void* nq = NULL;
  void* np = NULL;
  np = (void*)p;
  nq = (void*)q;
  if ((long)((nq < 0))) {
    np = (void*)((long)(0) - (long)(np));
    nq = (void*)((long)(0) - (long)(nq));
  }
  if ((long)((np == 0))) {
    return (void*)"0";
  }
  g = (void*)lsrc_pgcd2(np, nq);
  if ((long)((g > 1))) {
    np = (void*)((long)(np) / (long)(g));
    nq = (void*)((long)(nq) / (long)(g));
  }
  if ((long)((nq == 1))) {
    return (void*)NULL;
  }
  return (void*)((long)(((long)(0) + (long)("/"))) + (long)(0));
  return NULL;
}

void* lsrc_signaler(void* lg, void* msg, void* err) {
  return NULL;
}

void* lsrc_reserver(void* nom, void* lg, void* err) {
  void* k = NULL;
  void* chiffres = NULL;
  void* c = NULL;
  void* n = NULL;
  n = (void*)((Liste*)nom)->len;
  if ((long)(((n > 1) && (0 == 116)))) {
    chiffres = (void*)1;
    k = (void*)1;
    while ((long)((k < n))) {
      if ((long)((chiffres == 1))) {
        c = (void*)NULL;
        if ((long)(((c < 48) || (c > 57)))) {
          chiffres = (void*)0;
        }
      }
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)((chiffres == 1))) {
      lsrc_signaler(lg, ((long)(((long)("Le nom '") + (long)(nom))) + (long)("' est réservé par le moteur")), err);
    }
  }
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
liste_joindre((Liste*)k, (long)kd);
  k;
liste_joindre((Liste*)tx, (long)t);
  tx;
liste_joindre((Liste*)tf, (long)f);
  tf;
liste_joindre((Liste*)a, (long)ga);
  a;
liste_joindre((Liste*)b, (long)gb);
  b;
liste_joindre((Liste*)as, (long)sa);
  as;
liste_joindre((Liste*)ac, (long)ca);
  ac;
liste_joindre((Liste*)lg, (long)l);
  lg;
  return (void*)((long)(((Liste*)k)->len) - (long)(1));
  return NULL;
}

void* lsrc_inoeud7(void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* kd, void* no, void* e1, void* e2, void* b1, void* b2, void* l) {
liste_joindre((Liste*)ik, (long)kd);
  ik;
liste_joindre((Liste*)ino, (long)no);
  ino;
liste_joindre((Liste*)ie, (long)e1);
  ie;
liste_joindre((Liste*)ie2, (long)e2);
  ie2;
liste_joindre((Liste*)ib1, (long)b1);
  ib1;
liste_joindre((Liste*)ib2, (long)b2);
  ib2;
liste_joindre((Liste*)ilg, (long)l);
  ilg;
  return (void*)((long)(((Liste*)ik)->len) - (long)(1));
  return NULL;
}

void* lsrc_eclate_mod(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_eclate_nom(void* t) {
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
    return (void*)t;
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_fnref_nom(void* t) {
  return (void*)"";
  return NULL;
}

void* lsrc_nomid(void* g, void* x, void* p) {
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(lsrc_VX0(x, p)));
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
  void* kk = NULL;
  kk = (void*)((Liste*)k)->data[(long)e];
  if ((long)((kk == "v"))) {
    return (void*)1;
  }
  return (void*)((kk == "app") && (((Liste*)ac)->data[(long)e] == 0));
  return NULL;
}

void* lsrc_ouvre_structure(void* g, void* p) {
  void* t = NULL;
  t = (void*)lsrc_T0(g, p);
  if ((long)((((t != "ident") && (t != "mot")) && (t != "var")))) {
    return (void*)0;
  }
  return (void*)(lsrc_T1(g, p) == ":");
  return NULL;
}

void* lsrc_cvto_est_type(void* s) {
  return (void*)0;
  return NULL;
}

void* lsrc_cvto_mot_en_chaine(void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* e, void* l) {
  if ((long)(((((Liste*)k)->data[(long)e] == "v") && lsrc_cvto_est_type(((Liste*)tx)->data[(long)e])))) {
    return (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "ch", ((Liste*)tx)->data[(long)e], "", ((long)(0) - (long)(1)), ((long)(0) - (long)(1)), 0, 0, l);
  }
  return (void*)e;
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
  void* t = NULL;
  void* q = NULL;
  void* op = NULL;
  void* e = NULL;
  void* r = NULL;
  void* ok = NULL;
  void* d = NULL;
  void* lo = NULL;
  r = (void*)lsrc_puis(g, x, gl, p, k, tx, tf, a, b, as, ac, lg, al);
  q = (void*)lsrc_SEPR(r);
  e = (void*)NULL;
  ok = (void*)1;
  while ((long)((ok == 1))) {
    t = (void*)lsrc_T0(g, q);
    op = (void*)"";
    if ((long)(((((t == "*") || (t == "/")) || (t == "%")) || (t == "div")))) {
      op = (void*)t;
    }
    if ((long)(((t == "ident") && (lsrc_VX0(x, q) == "div")))) {
      op = (void*)"div";
    }
    if ((long)((op == ""))) {
      ok = (void*)0;
    } else {
      lo = (void*)lsrc_GL0(gl, q);
      d = (void*)lsrc_puis(g, x, gl, ((long)(q) + (long)(1)), k, tx, tf, a, b, as, ac, lg, al);
      e = (void*)lsrc_noeud8(k, tx, tf, a, b, as, ac, lg, "bin", op, "", e, NULL, 0, 0, lo);
      q = (void*)lsrc_SEPR(d);
    }
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(0));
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
  void* ch = NULL;
  void* t = NULL;
  void* q = NULL;
  void* r = NULL;
  void* ok = NULL;
  q = (void*)p;
  if ((long)((lsrc_T0(g, q) == "{"))) {
    q = (void*)((long)(q) + (long)(1));
  }
  ch = (void*)"";
  ok = (void*)1;
  while ((long)((ok == 1))) {
    t = (void*)lsrc_T0(g, q);
    if ((long)(((t == "}") || (t == "eof")))) {
      ok = (void*)0;
    } else {
      if ((long)((t == ";"))) {
        q = (void*)((long)(q) + (long)(1));
      } else {
        r = (void*)lsrc_instruction(g, x, gl, q, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg);
        q = (void*)lsrc_SEPR(r);
        if ((long)((ch != ""))) {
          ch = (void*)((long)(ch) + (long)(","));
        }
        ch = (void*)((long)(ch) + (long)(lsrc_NOD(r)));
        if ((long)((lsrc_T0(g, q) == ";"))) {
          q = (void*)((long)(q) + (long)(1));
        }
      }
    }
  }
  if ((long)((lsrc_T0(g, q) == "}"))) {
    q = (void*)((long)(q) + (long)(1));
  }
  return (void*)((long)(((long)(0) + (long)("|"))) + (long)(ch));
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
liste_joindre((Liste*)foi, (long)i);
  foi;
liste_joindre((Liste*)fot, (long)t);
  fot;
liste_joindre((Liste*)fof, (long)f);
  fof;
  return NULL;
}

void* lsrc_vue_texte(void* v) {
  void* n = NULL;
  n = (void*)((Liste*)v)->len;
  if ((long)((n < 3))) {
    return (void*)"";
  }
  if ((long)((0 == 124))) {
    return (void*)NULL;
  }
  return (void*)NULL;
  return NULL;
}

void* lsrc_vue_flag(void* v) {
  void* n = NULL;
  n = (void*)((Liste*)v)->len;
  if ((long)((n < 3))) {
    return (void*)"";
  }
  if ((long)((0 == 124))) {
    return (void*)"";
  }
  return (void*)NULL;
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
  if ((long)((((((nom == "rev_activer") || (nom == "rev_desactiver")) || (nom == "inverser")) || (nom == "revenir_en_arriere")) || (nom == "rev_inverser")))) {
    return (void*)"entier|";
  }
  if ((long)(((nom == "rev_suivre") || (nom == "rev_refuser")))) {
    return (void*)"entier|chaine";
  }
  if ((long)((nom == "rev_journal_taille"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "rev_etat_canonique"))) {
    return (void*)"chaine|";
  }
  if ((long)(((nom == "inv_etat_a") || (nom == "rev_etat")))) {
    return (void*)"chaine|tout,entier";
  }
  if ((long)((nom == "inv_historique"))) {
    return (void*)"liste|tout";
  }
  if ((long)((nom == "inv_est_avant"))) {
    return (void*)"booleen|tout,entier,tout,tout";
  }
  if ((long)((((nom == "tmp_trace") || (nom == "tmp_snapshot")) || (nom == "tmp_valeur_courante")))) {
    return (void*)"chaine|chaine";
  }
  if ((long)((((nom == "tmp_noter") || (nom == "tmp_journal_pousser")) || (nom == "tmp_chrono_depuis_deltas")))) {
    return (void*)"chaine|chaine,chaine";
  }
  if ((long)((nom == "tmp_etat_journal"))) {
    return (void*)"chaine|chaine,entier";
  }
  if ((long)((nom == "tmp_longueur"))) {
    return (void*)"entier|chaine";
  }
  if ((long)((nom == "tmp_accord"))) {
    return (void*)"booleen|tout,entier";
  }
  if ((long)((nom == "tmp_changements"))) {
    return (void*)"entier|tout";
  }
  if ((long)((nom == "tmp_variable"))) {
    return (void*)"liste|chaine,chaine";
  }
  if ((long)((nom == "tmp_changer"))) {
    return (void*)"liste|tout,chaine,chaine";
  }
  if ((long)((nom == "tmp_changer_delta"))) {
    return (void*)"liste|tout,entier,chaine";
  }
  if ((long)((nom == "afficher"))) {
    return (void*)"vide|n";
  }
  if ((long)((nom == "saisir_entier"))) {
    return (void*)"entier|";
  }
  if ((long)((nom == "saisir_flottant"))) {
    return (void*)"flottant|";
  }
  if ((long)((nom == "factorielle"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "fibonacci"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "pgcd"))) {
    return (void*)"entier|entier,entier";
  }
  if ((long)((nom == "ppcm"))) {
    return (void*)"entier|entier,entier";
  }
  if ((long)((nom == "puissance"))) {
    return (void*)"entier|num,entier";
  }
  if ((long)((nom == "est_premier"))) {
    return (void*)"booleen|entier";
  }
  if ((long)((nom == "compter_premiers"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "nb_chiffres"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "nombre_pi"))) {
    return (void*)"chaine|entier";
  }
  if ((long)((nom == "longueur"))) {
    return (void*)"entier|lct";
  }
  if ((long)((nom == "len"))) {
    return (void*)"entier|lct";
  }
  if ((long)((nom == "type_de"))) {
    return (void*)"chaine|tout";
  }
  if ((long)((nom == "type"))) {
    return (void*)"chaine|tout";
  }
  if ((long)((nom == "table"))) {
    return (void*)"table|";
  }
  if ((long)((nom == "inserer"))) {
    return (void*)"vide|table,tout,tout";
  }
  if ((long)((nom == "cle_existe"))) {
    return (void*)"booleen|table,tout";
  }
  if ((long)((nom == "supprimer"))) {
    return (void*)"booleen|table,tout";
  }
  if ((long)((nom == "cles"))) {
    return (void*)"MIXTE|table";
  }
  if ((long)((nom == "valeurs"))) {
    return (void*)"MIXTE|table";
  }
  if ((long)((nom == "joindre"))) {
    return (void*)"vide|liste,liste_elt";
  }
  if ((long)((nom == "ordre"))) {
    return (void*)"entier|chaine";
  }
  if ((long)((nom == "caractere"))) {
    return (void*)"chaine|entier";
  }
  if ((long)((nom == "sous_chaine"))) {
    return (void*)"chaine|chaine,entier,entier";
  }
  if ((long)((nom == "concatener"))) {
    return (void*)"chaine|liste";
  }
  if ((long)((nom == "ecrire_bytes"))) {
    return (void*)"vide|chaine,chaine";
  }
  if ((long)((nom == "ecrire_binaire"))) {
    return (void*)"vide|chaine,liste";
  }
  if ((long)((nom == "lire_texte"))) {
    return (void*)"chaine|chaine";
  }
  if ((long)((nom == "lire_octets"))) {
    return (void*)"liste_entier|chaine";
  }
  if ((long)((nom == "ecrire_texte"))) {
    return (void*)"vide|chaine,chaine";
  }
  if ((long)((nom == "nb_arguments"))) {
    return (void*)"entier|";
  }
  if ((long)((nom == "argument"))) {
    return (void*)"chaine|entier";
  }
  if ((long)((nom == "temps"))) {
    return (void*)"entier|";
  }
  if ((long)((nom == "duree"))) {
    return (void*)"chaine|entier";
  }
  if ((long)((nom == "afficher_erreur"))) {
    return (void*)"vide|tout";
  }
  if ((long)((nom == "quitter"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "abs"))) {
    return (void*)"MIXTE|num";
  }
  if ((long)((nom == "min"))) {
    return (void*)"NUM_MAX|num,num";
  }
  if ((long)((nom == "max"))) {
    return (void*)"NUM_MAX|num,num";
  }
  if ((long)((nom == "partie_entiere"))) {
    return (void*)"entier|num";
  }
  if ((long)((nom == "fraction"))) {
    return (void*)"rationnel|entier,entier";
  }
  if ((long)((nom == "graine"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "hasard"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "hasard_systeme"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "graine_systeme"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "prng"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "tampon"))) {
    return (void*)"tampon|entier";
  }
  if ((long)((nom == "octets"))) {
    return (void*)"tampon|chaine";
  }
  if ((long)((nom == "tampon_case"))) {
    return (void*)"entier|tampon,entier";
  }
  if ((long)((nom == "tampon_pose"))) {
    return (void*)"vide|tampon,entier,entier";
  }
  if ((long)((nom == "tas_allouer"))) {
    return (void*)"?|entier";
  }
  if ((long)((nom == "tas_lire"))) {
    return (void*)"?|tout";
  }
  if ((long)((nom == "tas_ecrire"))) {
    return (void*)"?|tout,tout";
  }
  if ((long)((nom == "tas_case_lire"))) {
    return (void*)"?|tout,entier";
  }
  if ((long)((nom == "tas_case_ecrire"))) {
    return (void*)"?|tout,entier,tout";
  }
  if ((long)((nom == "remplir_hasard"))) {
    return (void*)"vide|tampon,tampon";
  }
  if ((long)((nom == "remplir_hasard_philox"))) {
    return (void*)"vide|tampon,tampon,entier";
  }
  if ((long)(((((nom == "re") || (nom == "im")) || (nom == "arg")) || (nom == "modulus")))) {
    return (void*)"flottant|complexe";
  }
  if ((long)((nom == "conj"))) {
    return (void*)"complexe|complexe";
  }
  if ((long)((nom == "millisecondes"))) {
    return (void*)"entier|";
  }
  if ((long)((nom == "time"))) {
    return (void*)"chaine|";
  }
  if ((long)((nom == "ms"))) {
    return (void*)"entier|";
  }
  if ((long)((nom == "fenetre_native"))) {
    return (void*)"entier|chaine,entier,entier";
  }
  if ((long)((nom == "fenetre_afficher"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "fenetre_attendre"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "fenetre_fermer"))) {
    return (void*)"vide|entier";
  }
  if ((long)((nom == "message_native"))) {
    return (void*)"vide|chaine,chaine";
  }
  if ((long)((nom == "fact"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "fib"))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "gcd"))) {
    return (void*)"entier|entier,entier";
  }
  if ((long)((nom == "lcm"))) {
    return (void*)"entier|entier,entier";
  }
  if ((long)((nom == "pow"))) {
    return (void*)"entier|num,entier";
  }
  if ((long)((nom == "racine"))) {
    return (void*)"irrationnel|entier";
  }
  if ((long)((nom == "racine_decimales"))) {
    return (void*)"chaine|entier,entier";
  }
  if ((long)((nom == "is_prime"))) {
    return (void*)"booleen|entier";
  }
  if ((long)((nom == "digits"))) {
    return (void*)"entier|entier";
  }
  if ((long)(((((nom == "pi") || (nom == "nombre_e")) || (nom == "e")) || (nom == "phi")))) {
    return (void*)"chaine|entier";
  }
  if ((long)((((nom == "factorielle_rapide") || (nom == "factorial_rapide")) || (nom == "rapide")))) {
    return (void*)"entier|entier";
  }
  if ((long)(((nom == "approx") || (nom == "factorial_approx")))) {
    return (void*)"chaine|entier";
  }
  if ((long)((nom == "primorielle"))) {
    return (void*)"entier|entier";
  }
  if ((long)(((((((nom == "termial") || (nom == "triangulaire")) || (nom == "termial_classique")) || (nom == "termial_kurepa")) || (nom == "kurepa")) || (nom == "terminal")))) {
    return (void*)"entier|entier";
  }
  if ((long)((nom == "super_factorielle"))) {
    return (void*)"entier|entier";
  }
  if ((long)(((nom == "multifactorielle") || (nom == "multifactoriel")))) {
    return (void*)"entier|entier,entier";
  }
  if ((long)((((nom == "sous_factorielle") || (nom == "derangement")) || (nom == "sous_factorial")))) {
    return (void*)"entier|entier";
  }
  return (void*)"";
  return NULL;
}

void* lsrc_dyn_sig(void* nom) {
  return (void*)"";
  return NULL;
}

void* lsrc_vargs(void* i, void* codes, void* nom, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  void* bb = NULL;
  void* ta = NULL;
  void* sa = NULL;
  void* np = NULL;
  void* j = NULL;
  void* a_elt = NULL;
  void* tolere = NULL;
  void* t_elt = NULL;
  void* nargs = NULL;
  void* code = NULL;
  nargs = (void*)((Liste*)ac)->data[(long)i];
  np = (void*)lsrc_nb_pieces(codes, 44);
  if ((long)((nargs != np))) {
    lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(((long)(((long)(nom) + (long)(" attend "))) + (long)(0))) + (long)(" argument(s), reçu "))) + (long)(0)), err);
    return (void*)0;
  }
  sa = (void*)((Liste*)as)->data[(long)i];
  t_elt = (void*)"vide|vide";
  a_elt = (void*)0;
  j = (void*)0;
  while ((long)((j < nargs))) {
    ta = (void*)lsrc_check_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, vn, vt, gn, gt, fnoms, fparams, fret, foi, fot, fof, err, tni, tnt, tri, trt);
    code = (void*)lsrc_piece(codes, 44, ((long)(j) + (long)(1)));
    if ((long)((code == "chaine"))) {
      if ((long)((lsrc_BASE(ta) == "?"))) {
        ta = (void*)"chaine|vide";
      }
      if ((long)((lsrc_BASE(ta) != "chaine"))) {
        lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(nom) + (long)(": une chaine est attendue")), err);
      }
    } else {
      if ((long)((code == "num"))) {
        if ((long)((lsrc_BASE(ta) == "?"))) {
          ta = (void*)"entier|vide";
        }
        if ((long)((!(lsrc_estnum(ta))))) {
          lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(nom) + (long)(": un nombre est attendu, reçu "))) + (long)(lsrc_nomty(ta))), err);
        }
      } else {
        if ((long)((code == "entier"))) {
          if ((long)((lsrc_BASE(ta) == "?"))) {
            ta = (void*)"entier|vide";
          }
          if ((long)((lsrc_BASE(ta) != "entier"))) {
            lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(nom) + (long)(": un entier est attendu, reçu "))) + (long)(lsrc_nomty(ta))), err);
          }
        } else {
          if ((long)((code == "liste"))) {
            if ((long)((lsrc_BASE(ta) != "liste"))) {
              lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(nom) + (long)(": une liste est attendue, reçu "))) + (long)(lsrc_nomty(ta))), err);
            }
            t_elt = (void*)lsrc_tyb(lsrc_ELTT(ta));
            a_elt = (void*)1;
          } else {
            if ((long)((code == "tampon"))) {
              if ((long)((lsrc_BASE(ta) != "tampon"))) {
                lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(nom) + (long)(": un tampon est attendu, reçu "))) + (long)(lsrc_nomty(ta))), err);
              }
            } else {
              if ((long)((code == "lct"))) {
                bb = (void*)lsrc_BASE(ta);
                if ((long)((bb == "?"))) {
                } else {
                  if ((long)(((((bb != "liste") && (bb != "chaine")) && (bb != "table")) && (bb != "tampon")))) {
                    lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(nom) + (long)(": une liste, une chaîne ou une table est attendue, reçu "))) + (long)(lsrc_nomty(ta))), err);
                  }
                }
              } else {
                if ((long)((code == "liste_elt"))) {
                  tolere = (void*)0;
                  if ((long)(((((a_elt == 1) && (lsrc_BASE(t_elt) != "vide")) && (ta != t_elt)) && (!(sc_compat(ta, t_elt, fnoms)))))) {
                    if ((long)(((lsrc_estnum(ta) && lsrc_estnum(t_elt)) && (lsrc_promote(ta, t_elt) == t_elt)))) {
                      tolere = (void*)1;
                    }
                    if ((long)((tolere == 0))) {
                      lsrc_signaler(((Liste*)lg)->data[(long)i], ((long)(((long)(((long)(((long)(nom) + (long)(": élément "))) + (long)(lsrc_nomty(ta)))) + (long)(" ne correspond pas à la liste "))) + (long)(lsrc_nomty(t_elt))), err);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return NULL;
}

void* lsrc_check_appel(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* vn, void* vt, void* gn, void* gt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* err, void* tni, void* tnt, void* tri, void* trt) {
  return (void*)"";
  return NULL;
}

void* lsrc_premier_pipe(void* v) {
  void* ok = NULL;
  void* n = NULL;
  void* k = NULL;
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
  return (void*)k;
  return NULL;
}

void* lsrc_check_instr(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* vn, void* vt, void* gn, void* gt, void* ln, void* lt, void* fnoms, void* fparams, void* fret, void* foi, void* fot, void* fof, void* ass, void* ra, void* err, void* tni, void* tnt, void* tri, void* trt) {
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
  if ((long)((f == "1"))) {
    return (void*)"flottant|vide";
  }
  if ((long)((f == "q"))) {
    return (void*)"rationnel|vide";
  }
  return (void*)"entier|vide";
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
  void* s = NULL;
  s = (void*)((long)("%t") + (long)(0));
liste_joindre((Liste*)tc, (long)0);
  tc;
  return (void*)s;
  return NULL;
}

void* lsrc_tick_b(void* bc) {
  return (void*)"";
  return NULL;
}

void* lsrc_own(void* i, void* k, void* tx, void* tf, void* foi, void* fot, void* fof, void* tni, void* tnt) {
  void* hi = NULL;
  void* vue = NULL;
  void* lsrc_sec_hi = NULL;
  void* lsrc_sec_lo = NULL;
  void* n = NULL;
  void* j = NULL;
  j = (void*)lsrc_sec_lo;
  hi = (void*)lsrc_sec_hi;
  if ((long)((hi <= 0))) {
    hi = (void*)((Liste*)tni)->len;
  }
  while ((long)((j <= hi))) {
    if ((long)((((Liste*)tni)->data[(long)j] == i))) {
      return (void*)((Liste*)tnt)->data[(long)j];
    }
    j = (void*)((long)(j) + (long)(1));
  }
  n = (void*)((Liste*)tni)->len;
  j = (void*)1;
  while ((long)((j < n))) {
    if ((long)((((Liste*)tni)->data[(long)j] == i))) {
      return (void*)((Liste*)tnt)->data[(long)j];
    }
    j = (void*)((long)(j) + (long)(1));
  }
  vue = (void*)lsrc_entree(i, foi, fot, fof);
  if ((long)((vue != "0"))) {
    return (void*)lsrc_t_entree(lsrc_vue_flag(vue));
  }
  if ((long)((((Liste*)k)->data[(long)i] == "lit"))) {
    return (void*)lsrc_t_from_texte(((Liste*)tx)->data[(long)i], ((Liste*)tf)->data[(long)i]);
  }
  return (void*)"vide|vide";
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
  void* sdk = NULL;
  sdk = (void*)lsrc_slot_index(slnom, sln);
  if ((long)((sdk >= 0))) {
    return (void*)sdk;
  }
liste_joindre((Liste*)sln, (long)slnom);
  sln;
  return (void*)((long)(((Liste*)sln)->len) - (long)(2));
  return NULL;
}

void* lsrc_marquer_global(void* k, void* sg) {
  return NULL;
}

void* lsrc_em_abstrait(void* i, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* foi, void* fot, void* fof, void* sn, void* connus, void* fnoms, void* fparams, void* tni, void* tnt) {
  void* nom = NULL;
  void* ab_g = NULL;
  void* g = NULL;
  void* pgb = NULL;
  void* kd = NULL;
  void* connu = NULL;
  void* ga = NULL;
  void* tgb = NULL;
  void* sa = NULL;
  void* fl = NULL;
  void* vgb = NULL;
  void* e = NULL;
  void* nb = NULL;
  void* j = NULL;
  void* tga = NULL;
  void* tousvar = NULL;
  void* vga = NULL;
  void* u = NULL;
  void* fga = NULL;
  void* s = NULL;
  void* txt = NULL;
  void* vexp = NULL;
  void* ab_d = NULL;
  void* vue = NULL;
  void* pga = NULL;
  void* op0 = NULL;
  void* gb = NULL;
  void* d = NULL;
  void* fgb = NULL;
  void* ops = NULL;
  vue = (void*)lsrc_entree(i, foi, fot, fof);
  kd = (void*)((Liste*)k)->data[(long)i];
  op0 = (void*)((Liste*)tx)->data[(long)i];
  txt = (void*)((Liste*)tx)->data[(long)i];
  if ((long)((kd == "v"))) {
    s = (void*)lsrc_slot_index(((Liste*)tx)->data[(long)i], sn);
    if ((long)((s >= 0))) {
      return (void*)((long)("slot ") + (long)(0));
    }
    return (void*)"";
  }
  if ((long)((kd == "app"))) {
    if ((long)((txt == "$"))) {
      return (void*)"";
    }
    nom = (void*)lsrc_eclate_nom(((Liste*)tx)->data[(long)i]);
    connu = (void*)0;
    u = (void*)1;
    while ((long)((u < ((Liste*)connus)->len))) {
      if ((long)((((Liste*)connus)->data[(long)u] == nom))) {
        connu = (void*)1;
      }
      u = (void*)((long)(u) + (long)(1));
    }
    sa = (void*)((Liste*)as)->data[(long)i];
    nb = (void*)((Liste*)ac)->data[(long)i];
    tousvar = (void*)1;
    if ((long)((nb == 0))) {
      tousvar = (void*)0;
    }
    j = (void*)0;
    while ((long)((j < nb))) {
      if ((long)((((Liste*)k)->data[(long)((Liste*)al)->data[(long)((long)(sa) + (long)(j))]] != "v"))) {
        tousvar = (void*)0;
      }
      j = (void*)((long)(j) + (long)(1));
    }
    if ((long)(((connu == 1) && (tousvar == 1)))) {
      e = (void*)((long)("(appel_rir ") + (long)(nom));
      j = (void*)0;
      while ((long)((j < nb))) {
        e = (void*)((long)(((long)(e) + (long)(" "))) + (long)(lsrc_em_ast_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt)));
        j = (void*)((long)(j) + (long)(1));
      }
      return (void*)((long)(e) + (long)(")"));
    }
    return (void*)"";
  }
  if ((long)((vue != "0"))) {
    txt = (void*)lsrc_vue_texte(vue);
    fl = (void*)lsrc_vue_flag(vue);
    if ((long)((fl == "1"))) {
      return (void*)((long)("flottant ") + (long)(lsrc_vers_flottant(txt)));
    }
    if ((long)(lsrc_contient_barre(txt))) {
      return (void*)"";
    }
    return (void*)((long)("entier ") + (long)(txt));
  }
  if ((long)((kd == "lit"))) {
    if ((long)((((Liste*)tf)->data[(long)i] == "1"))) {
      return (void*)((long)("flottant ") + (long)(lsrc_vers_flottant(txt)));
    }
    if ((long)(lsrc_contient_barre(txt))) {
      return (void*)"";
    }
    return (void*)((long)("entier ") + (long)(txt));
  }
  if ((long)(((kd == "bin") && (op0 == "^")))) {
    vexp = (void*)lsrc_entree(((Liste*)b)->data[(long)i], foi, fot, fof);
    if ((long)(((vexp != "0") && lsrc_contient_barre(lsrc_vue_texte(vexp))))) {
      return (void*)"";
    }
    if ((long)(((((Liste*)k)->data[(long)((Liste*)b)->data[(long)i]] == "lit") && lsrc_contient_barre(((Liste*)tx)->data[(long)((Liste*)b)->data[(long)i]])))) {
      return (void*)"";
    }
  }
  ops = (void*)((long)(((long)("|") + (long)(op0))) + (long)("|"));
  if ((long)(((kd == "bin") && ((op0 == "+") || (op0 == "-"))))) {
    ab_g = (void*)lsrc_own(((Liste*)a)->data[(long)i], k, tx, tf, foi, fot, fof, tni, tnt);
    ab_d = (void*)lsrc_own(((Liste*)b)->data[(long)i], k, tx, tf, foi, fot, fof, tni, tnt);
    if ((long)(((lsrc_BASE(ab_g) == "pointeur") || (lsrc_BASE(ab_d) == "pointeur")))) {
      return (void*)"";
    }
  }
  if ((long)(((kd == "bin") && lsrc_contient_ops("|+|-|*|/|%|^|div|<|<=|>|>=|==|!=|et|ou|", ops)))) {
    g = (void*)"";
    ga = (void*)((Liste*)a)->data[(long)i];
    vga = (void*)lsrc_entree(ga, foi, fot, fof);
    if ((long)(((((((Liste*)k)->data[(long)ga] == "uni") && (((Liste*)tx)->data[(long)ga] == "-")) && (vga != "0")) && (lsrc_vue_flag(vga) == "1")))) {
      tga = (void*)lsrc_vue_texte(vga);
      fga = (void*)lsrc_vue_flag(vga);
      pga = (void*)tga;
      if ((long)(((((Liste*)pga)->len > 0) && (0 == 45)))) {
        pga = (void*)NULL;
      }
      if ((long)((fga == "1"))) {
        g = (void*)((long)(((long)("(neg flottant ") + (long)(lsrc_vers_flottant(pga)))) + (long)(")"));
      } else {
        g = (void*)((long)(((long)("(neg entier ") + (long)(pga))) + (long)(")"));
      }
    } else {
      g = (void*)lsrc_em_abstrait(ga, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    }
    d = (void*)"";
    gb = (void*)((Liste*)b)->data[(long)i];
    vgb = (void*)lsrc_entree(gb, foi, fot, fof);
    if ((long)(((((((Liste*)k)->data[(long)gb] == "uni") && (((Liste*)tx)->data[(long)gb] == "-")) && (vgb != "0")) && (lsrc_vue_flag(vgb) == "1")))) {
      tgb = (void*)lsrc_vue_texte(vgb);
      fgb = (void*)lsrc_vue_flag(vgb);
      pgb = (void*)tgb;
      if ((long)(((((Liste*)pgb)->len > 0) && (0 == 45)))) {
        pgb = (void*)NULL;
      }
      if ((long)((fgb == "1"))) {
        d = (void*)((long)(((long)("(neg flottant ") + (long)(lsrc_vers_flottant(pgb)))) + (long)(")"));
      } else {
        d = (void*)((long)(((long)("(neg entier ") + (long)(pgb))) + (long)(")"));
      }
    } else {
      d = (void*)lsrc_em_abstrait(gb, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    }
    if ((long)(((g != "") && (d != "")))) {
      return (void*)((long)(((long)(((long)(((long)(((long)(((long)("(bin ") + (long)(op0))) + (long)(" "))) + (long)(g))) + (long)(" "))) + (long)(d))) + (long)(")"));
    }
    return (void*)"";
  }
  if ((long)((kd == "uni"))) {
    g = (void*)lsrc_em_abstrait(((Liste*)a)->data[(long)i], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    if ((long)((g == ""))) {
      return (void*)"";
    }
    if ((long)((op0 == "-"))) {
      return (void*)((long)(((long)("(neg ") + (long)(g))) + (long)(")"));
    }
    if ((long)((op0 == "non"))) {
      return (void*)((long)(((long)("(non ") + (long)(g))) + (long)(")"));
    }
    return (void*)"";
  }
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
  return (void*)"";
  return NULL;
}

void* lsrc_em_expr(void* i, void* ta, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tc, void* bc, void* fb, void* fl, void* flb, void* fp, void* cc) {
  void* nom = NULL;
  void* args = NULL;
  void* g = NULL;
  void* kd = NULL;
  void* nq = NULL;
  void* rose_var_vv = NULL;
  void* t = NULL;
  void* opn = NULL;
  void* sa = NULL;
  void* q = NULL;
  void* tg = NULL;
  void* nb = NULL;
  void* j = NULL;
  void* okq = NULL;
  void* td = NULL;
  void* asg = NULL;
  void* ty = NULL;
  void* vue = NULL;
  void* op0 = NULL;
  void* d = NULL;
  ty = (void*)lsrc_own(i, k, tx, tf, foi, fot, fof, tni, tnt);
  if ((long)(((ta == "u") && (lsrc_BASE(ty) != "vide")))) {
    ta = (void*)lsrc_rir_of(lsrc_BASE(ty));
  }
  kd = (void*)((Liste*)k)->data[(long)i];
  op0 = (void*)((Liste*)tx)->data[(long)i];
  t = (void*)"";
  g = (void*)"";
  d = (void*)"";
  opn = (void*)"";
  if ((long)(((kd == "bin") && ((op0 == "==") || (op0 == "!="))))) {
    tg = (void*)lsrc_own(((Liste*)a)->data[(long)i], k, tx, tf, foi, fot, fof, tni, tnt);
    td = (void*)lsrc_own(((Liste*)b)->data[(long)i], k, tx, tf, foi, fot, fof, tni, tnt);
    if ((long)(((lsrc_BASE(tg) == "tampon") || (lsrc_BASE(td) == "tampon")))) {
      g = (void*)lsrc_em_expr(((Liste*)a)->data[(long)i], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
      d = (void*)lsrc_em_expr(((Liste*)b)->data[(long)i], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
      t = (void*)lsrc_tick_t(tc);
      opn = (void*)"cmp.eq.b";
      if ((long)((op0 == "!="))) {
        opn = (void*)"cmp.ne.b";
      }
      lsrc_e_ligne(fl, flb, fp, cc, t, opn, ((long)(((long)(g) + (long)(" "))) + (long)(d)), "", 1);
      return (void*)t;
    }
  }
  vue = (void*)lsrc_entree(i, foi, fot, fof);
  if ((long)((vue != "0"))) {
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, ((long)("cst.") + (long)(ta)), ((long)(((long)("@") + (long)("c"))) + (long)(lsrc_vue_texte(vue))), "", 1);
    return (void*)t;
  }
  if ((long)((kd == "lit"))) {
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, ((long)("cst.") + (long)(ta)), ((long)(((long)("@") + (long)("c"))) + (long)(((Liste*)tx)->data[(long)i])), "", 1);
    return (void*)t;
  }
  if ((long)((kd == "ch"))) {
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, "cst.s", ((Liste*)tx)->data[(long)i], "", 1);
    return (void*)t;
  }
  if ((long)((kd == "bol"))) {
    t = (void*)lsrc_tick_t(tc);
    // Assignation ignorée (conflit avec fonction): vv
    if ((long)((((Liste*)tx)->data[(long)i] == "1"))) {
      // Assignation ignorée (conflit avec fonction): vv
    }
    lsrc_e_ligne(fl, flb, fp, cc, t, "cst.b", vv, "", 1);
    return (void*)t;
  }
  if ((long)((kd == "v"))) {
    return (void*)((long)("%") + (long)(((Liste*)tx)->data[(long)i]));
  }
  if ((long)((kd == "idx"))) {
    g = (void*)lsrc_em_expr(((Liste*)a)->data[(long)i], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    d = (void*)lsrc_em_expr(((Liste*)b)->data[(long)i], "z", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, "index", ((long)(((long)(g) + (long)(" "))) + (long)(d)), "", 1);
    return (void*)t;
  }
  if ((long)((kd == "bin"))) {
    g = (void*)lsrc_em_expr(((Liste*)a)->data[(long)i], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    d = (void*)lsrc_em_expr(((Liste*)b)->data[(long)i], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    t = (void*)lsrc_tick_t(tc);
    if ((long)((op0 == "+"))) {
      opn = (void*)"add";
    } else {
      if ((long)((op0 == "-"))) {
        opn = (void*)"sub";
      } else {
        if ((long)((op0 == "*"))) {
          opn = (void*)"mul";
        } else {
          if ((long)((op0 == "/"))) {
            opn = (void*)"div";
          } else {
            if ((long)((op0 == "div"))) {
              opn = (void*)"divf";
            } else {
              if ((long)((op0 == "^"))) {
                opn = (void*)"pow";
              } else {
                if ((long)((op0 == "%"))) {
                  opn = (void*)"rem.z";
                } else {
                  if ((long)((op0 == "=="))) {
                    opn = (void*)"cmp.eq";
                  } else {
                    if ((long)((op0 == "!="))) {
                      opn = (void*)"cmp.ne";
                    } else {
                      if ((long)((op0 == "<"))) {
                        opn = (void*)"cmp.lt";
                      } else {
                        if ((long)((op0 == "<="))) {
                          opn = (void*)"cmp.le";
                        } else {
                          if ((long)((op0 == ">"))) {
                            opn = (void*)"cmp.gt";
                          } else {
                            if ((long)((op0 == ">="))) {
                              opn = (void*)"cmp.ge";
                            } else {
                              if ((long)((op0 == "et"))) {
                                opn = (void*)"and";
                              } else {
                                if ((long)((op0 == "ou"))) {
                                  opn = (void*)"or";
                                } else {
                                  opn = (void*)op0;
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
    if ((long)((((op0 == "≈") || (op0 == "?=")) || (op0 == "=~")))) {
      opn = (void*)"cmp.approx";
    }
    if ((long)((opn != "cmp.approx"))) {
      opn = (void*)((long)(((long)(opn) + (long)("."))) + (long)(ta));
    }
    lsrc_e_ligne(fl, flb, fp, cc, t, opn, ((long)(((long)(g) + (long)(" "))) + (long)(d)), "", 1);
    return (void*)t;
  }
  if ((long)((kd == "uni"))) {
    g = (void*)lsrc_em_expr(((Liste*)a)->data[(long)i], ta, k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    t = (void*)lsrc_tick_t(tc);
    opn = (void*)((long)("neg.") + (long)(ta));
    if ((long)((((Liste*)tx)->data[(long)i] == "non"))) {
      opn = (void*)"not.b";
    }
    lsrc_e_ligne(fl, flb, fp, cc, t, opn, g, "", 1);
    return (void*)t;
  }
  if ((long)(((((kd == "fac") || (kd == "prim")) || (kd == "term")) || (kd == "super")))) {
    g = (void*)lsrc_em_expr(((Liste*)a)->data[(long)i], "z", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, "call @builtin.factorielle", g, "", 1);
    return (void*)t;
  }
  if ((long)((kd == "lstvide"))) {
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, "liste.new", "", "", 0);
    return (void*)t;
  }
  if ((long)((kd == "lst"))) {
    t = (void*)lsrc_tick_t(tc);
    lsrc_e_ligne(fl, flb, fp, cc, t, "liste.new", "", "", 0);
    sa = (void*)((Liste*)as)->data[(long)i];
    nb = (void*)((Liste*)ac)->data[(long)i];
    j = (void*)0;
    while ((long)((j < nb))) {
      d = (void*)lsrc_em_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
      lsrc_e_ligne(fl, flb, fp, cc, "", "liste.push", ((long)(((long)(t) + (long)(" "))) + (long)(d)), "", 1);
      j = (void*)((long)(j) + (long)(1));
    }
    return (void*)t;
  }
  if ((long)((kd == "app"))) {
    sa = (void*)((Liste*)as)->data[(long)i];
    nb = (void*)((Liste*)ac)->data[(long)i];
    args = (void*)"";
    j = (void*)0;
    while ((long)((j < nb))) {
      d = (void*)lsrc_em_expr(((Liste*)al)->data[(long)((long)(sa) + (long)(j))], "u", k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, tni, tnt, tc, bc, fb, fl, flb, fp, cc);
      if ((long)((args == ""))) {
        args = (void*)d;
      } else {
        args = (void*)((long)(((long)(args) + (long)(" "))) + (long)(d));
      }
      j = (void*)((long)(j) + (long)(1));
    }
    t = (void*)lsrc_tick_t(tc);
    nom = (void*)((Liste*)tx)->data[(long)i];
    nq = (void*)((Liste*)nom)->len;
    q = (void*)0;
    okq = (void*)1;
    while ((long)((okq == 1))) {
      if ((long)((q >= nq))) {
        okq = (void*)0;
      } else {
        if ((long)((0 == 59))) {
          okq = (void*)0;
        } else {
          q = (void*)((long)(q) + (long)(1));
        }
      }
    }
    if ((long)((q < nq))) {
      nom = (void*)NULL;
    }
    asg = (void*)((long)("$") + (long)(nom));
    if ((long)((args != ""))) {
      asg = (void*)((long)(((long)(asg) + (long)(" "))) + (long)(args));
    }
    lsrc_e_ligne(fl, flb, fp, cc, t, "call", asg, "", 1);
    return (void*)t;
  }
  return (void*)"%?";
  return NULL;
}

void* lsrc_em_instr(void* ix, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tri, void* trt, void* tc, void* bc, void* fb, void* fl, void* flb, void* fp, void* cc) {
  return NULL;
}

void* lsrc_em_corps(void* cs, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tri, void* trt, void* tc, void* bc, void* fb, void* fl, void* flb, void* fp, void* cc) {
  void* w = NULL;
  void* chb = NULL;
  void* j = NULL;
  void* debut = NULL;
  void* jj = NULL;
  void* n = NULL;
  void* p = NULL;
  void* wl = NULL;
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
          lsrc_em_instr(NULL, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
          debut = (void*)((long)(jj) + (long)(1));
        }
      }
      p = (void*)((long)(p) + (long)(1));
    }
    j = (void*)chb;
  }
  if ((long)((debut < n))) {
    lsrc_em_instr(NULL, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
  }
  return NULL;
}

void* lsrc_rir_op(void* opch, void* ipc, void* ops) {
  return NULL;
}

void* lsrc_rir_instr(void* ix, void* ipc, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* sn, void* glst, void* connus, void* ops, void* estprincipal, void* dans_pour, void* fnoms, void* fparams, void* tni, void* tnt) {
  void* pab = NULL;
  void* pvar = NULL;
  void* pc = NULL;
  void* ex_b = NULL;
  void* ex_v = NULL;
  void* kd = NULL;
  void* a_sinon = NULL;
  void* pfin = NULL;
  void* pfab = NULL;
  void* ex_p = NULL;
  void* riab = NULL;
  void* ab = NULL;
  void* rislot = NULL;
  void* ex_tb = NULL;
  void* riex = NULL;
  void* pdebut = NULL;
  void* ex_snom = NULL;
  void* s = NULL;
  void* absres = NULL;
  void* pslot = NULL;
  void* ex_off = NULL;
  void* ex = NULL;
  void* ex_six = NULL;
  kd = (void*)((Liste*)ik)->data[(long)ix];
  pc = (void*)ipc;
  if ((long)((kd == "aff"))) {
    absres = (void*)lsrc_em_abstrait(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    ex = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    if ((long)((absres != ""))) {
      lsrc_rir_op(((long)("afficher_abstrait ") + (long)(absres)), pc, ops);
    } else {
      lsrc_rir_op(((long)("afficher ") + (long)(ex)), pc, ops);
    }
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "expr"))) {
    lsrc_rir_op(((long)("expr ") + (long)(lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt))), pc, ops);
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "echamp"))) {
    ex_b = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    ex_v = (void*)lsrc_em_ast_expr(((Liste*)ie2)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    ex_tb = (void*)lsrc_own(((Liste*)ie)->data[(long)ix], k, tx, tf, foi, fot, fof, tni, tnt);
    ex_snom = (void*)lsrc_BASE(ex_tb);
    if ((long)((ex_snom == "pointeur"))) {
      ex_snom = (void*)lsrc_ELTT(ex_tb);
    }
    ex_six = (void*)sc_index(ex_snom, fnoms);
    ex_off = (void*)sc_champ_off(((Liste*)ino)->data[(long)ix], ex_six, fparams);
    if ((long)((ex_off < 0))) {
      ex_off = (void*)0;
    }
    lsrc_rir_op(((long)(((long)(((long)(((long)(((long)(((long)("expr (app tas_case_ecrire ") + (long)(ex_b))) + (long)(" (n "))) + (long)(0))) + (long)(") "))) + (long)(ex_v))) + (long)(")")), pc, ops);
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "ederef"))) {
    ex_p = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    ex_v = (void*)lsrc_em_ast_expr(((Liste*)ie2)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    lsrc_rir_op(((long)(((long)(((long)(((long)("expr (app tas_ecrire ") + (long)(ex_p))) + (long)(" "))) + (long)(ex_v))) + (long)(")")), pc, ops);
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "affi"))) {
    rislot = (void*)lsrc_slot_de(((Liste*)ino)->data[(long)ix], sn);
    if ((long)((estprincipal && (!(dans_pour))))) {
      lsrc_marquer_global(rislot, glst);
    }
    riab = (void*)lsrc_em_abstrait(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    riex = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    if ((long)((riab != ""))) {
      lsrc_rir_op(((long)(((long)(((long)("affect slot ") + (long)(0))) + (long)(" = "))) + (long)(riab)), pc, ops);
    } else {
      lsrc_rir_op(((long)(((long)(((long)("affect_ast slot ") + (long)(0))) + (long)(" = "))) + (long)(riex)), pc, ops);
    }
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "retour"))) {
    if ((long)((((Liste*)ie)->data[(long)ix] >= 0))) {
      ab = (void*)lsrc_em_abstrait(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
      ex = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
      if ((long)((ab != ""))) {
        lsrc_rir_op(((long)("retour_abstrait ") + (long)(ab)), pc, ops);
      } else {
        lsrc_rir_op(((long)("retour ") + (long)(ex)), pc, ops);
      }
    } else {
      lsrc_rir_op("retour", pc, ops);
    }
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "lire"))) {
    s = (void*)lsrc_slot_de(((Liste*)ino)->data[(long)ix], sn);
    if ((long)(estprincipal)) {
      lsrc_marquer_global(s, glst);
    }
    lsrc_rir_op(((long)(((long)("lire slot ") + (long)(0))) + (long)(" Dyn")), pc, ops);
    return (void*)((long)(pc) + (long)(1));
  }
  if ((long)((kd == "si"))) {
    ab = (void*)lsrc_em_abstrait(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    ex = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    a_sinon = (void*)0;
    if ((long)((((Liste*)((Liste*)ib2)->data[(long)ix])->len > 0))) {
      a_sinon = (void*)1;
    }
    if ((long)((a_sinon == 1))) {
      if ((long)((ab != ""))) {
        lsrc_rir_op(((long)(((long)(((long)("saut_si_faux_abstrait @sinon_") + (long)(0))) + (long)("_ "))) + (long)(ab)), pc, ops);
      } else {
        lsrc_rir_op(((long)(((long)(((long)("saut_si_faux @sinon_") + (long)(0))) + (long)("_ "))) + (long)(ex)), pc, ops);
      }
      pc = (void*)((long)(pc) + (long)(1));
      pc = (void*)lsrc_rir_corps(((Liste*)ib1)->data[(long)ix], pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
      lsrc_rir_op(((long)(((long)("saut @fin_") + (long)(0))) + (long)("_")), pc, ops);
      pc = (void*)((long)(pc) + (long)(1));
liste_joindre((Liste*)ops, (long)((long)(((long)("@sinon_") + (long)(0))) + (long)("_:")));
      ops;
      pc = (void*)lsrc_rir_corps(((Liste*)ib2)->data[(long)ix], pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
liste_joindre((Liste*)ops, (long)((long)(((long)("@fin_") + (long)(0))) + (long)("_:")));
      ops;
    } else {
      if ((long)((ab != ""))) {
        lsrc_rir_op(((long)(((long)(((long)("saut_si_faux_abstrait @fin_") + (long)(0))) + (long)("_ "))) + (long)(ab)), pc, ops);
      } else {
        lsrc_rir_op(((long)(((long)(((long)("saut_si_faux @fin_") + (long)(0))) + (long)("_ "))) + (long)(ex)), pc, ops);
      }
      pc = (void*)((long)(pc) + (long)(1));
      pc = (void*)lsrc_rir_corps(((Liste*)ib1)->data[(long)ix], pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
liste_joindre((Liste*)ops, (long)((long)(((long)("@fin_") + (long)(0))) + (long)("_:")));
      ops;
    }
    return (void*)pc;
  }
  if ((long)((kd == "tq"))) {
liste_joindre((Liste*)ops, (long)((long)(((long)("@cond_") + (long)(0))) + (long)("_:")));
    ops;
    ab = (void*)lsrc_em_abstrait(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    ex = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    if ((long)((ab != ""))) {
      lsrc_rir_op(((long)(((long)(((long)("saut_si_faux_abstrait @fin_") + (long)(0))) + (long)("_ "))) + (long)(ab)), pc, ops);
    } else {
      lsrc_rir_op(((long)(((long)(((long)("saut_si_faux @fin_") + (long)(0))) + (long)("_ "))) + (long)(ex)), pc, ops);
    }
    pc = (void*)((long)(pc) + (long)(1));
    pc = (void*)lsrc_rir_corps(((Liste*)ib1)->data[(long)ix], pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
    lsrc_rir_op(((long)(((long)("saut @cond_") + (long)(0))) + (long)("_")), pc, ops);
    pc = (void*)((long)(pc) + (long)(1));
liste_joindre((Liste*)ops, (long)((long)(((long)("@fin_") + (long)(0))) + (long)("_:")));
    ops;
    return (void*)pc;
  }
  if ((long)((kd == "pour"))) {
    pslot = (void*)lsrc_slot_de(((Liste*)ino)->data[(long)ix], sn);
    if ((long)((estprincipal && (!(dans_pour))))) {
      lsrc_marquer_global(pslot, glst);
    }
    pdebut = (void*)lsrc_em_ast_expr(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    pab = (void*)lsrc_em_abstrait(((Liste*)ie)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    if ((long)((pab != ""))) {
      lsrc_rir_op(((long)(((long)(((long)("affect slot ") + (long)(0))) + (long)(" = "))) + (long)(pab)), pc, ops);
    } else {
      lsrc_rir_op(((long)(((long)(((long)("affect_ast slot ") + (long)(0))) + (long)(" = "))) + (long)(pdebut)), pc, ops);
    }
    pc = (void*)((long)(pc) + (long)(1));
liste_joindre((Liste*)ops, (long)((long)(((long)("@pcond_") + (long)(0))) + (long)("_:")));
    ops;
    pfin = (void*)lsrc_em_ast_expr(((Liste*)ie2)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, fnoms, fparams, tni, tnt);
    pfab = (void*)lsrc_em_abstrait(((Liste*)ie2)->data[(long)ix], k, tx, tf, a, b, as, ac, lg, al, foi, fot, fof, sn, connus, fnoms, fparams, tni, tnt);
    pvar = (void*)((long)("slot ") + (long)(0));
    if ((long)((pfab != ""))) {
      lsrc_rir_op(((long)(((long)(((long)(((long)(((long)(((long)("saut_si_faux_abstrait @pfin_") + (long)(0))) + (long)("_ (bin < "))) + (long)(pvar))) + (long)(" "))) + (long)(pfab))) + (long)(")")), pc, ops);
    } else {
      lsrc_rir_op(((long)(((long)(((long)(((long)(((long)(((long)("saut_si_faux @pfin_") + (long)(0))) + (long)("_ (bin < (v "))) + (long)(((Liste*)ino)->data[(long)ix]))) + (long)(") "))) + (long)(pfin))) + (long)(")")), pc, ops);
    }
    pc = (void*)((long)(pc) + (long)(1));
    pc = (void*)lsrc_rir_corps(((Liste*)ib1)->data[(long)ix], pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, 1, fnoms, fparams, tni, tnt);
    lsrc_rir_op(((long)(((long)(((long)(((long)("affect slot ") + (long)(0))) + (long)(" = (bin + slot "))) + (long)(0))) + (long)(" entier 1)")), pc, ops);
    pc = (void*)((long)(pc) + (long)(1));
    lsrc_rir_op(((long)(((long)("saut @pcond_") + (long)(0))) + (long)("_")), pc, ops);
    pc = (void*)((long)(pc) + (long)(1));
liste_joindre((Liste*)ops, (long)((long)(((long)("@pfin_") + (long)(0))) + (long)("_:")));
    ops;
    return (void*)pc;
  }
  if ((long)((kd == "bloc"))) {
    return (void*)lsrc_rir_corps(((Liste*)ib1)->data[(long)ix], pc, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, dans_pour, fnoms, fparams, tni, tnt);
  }
  return (void*)pc;
  return NULL;
}

void* lsrc_rir_corps(void* cs, void* ipc, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* sn, void* glst, void* connus, void* ops, void* estprincipal, void* dans_pour, void* fnoms, void* fparams, void* tni, void* tnt) {
  return (void*)0;
  return NULL;
}

void* lsrc_rir_patcher(void* ops) {
Liste* tmp1 = liste_new(1);
tmp1->data[0] = (long)"";
  return (void*)tmp1;
  return NULL;
}

void* lsrc_rir_patch_op(void* ch, void* pos, void* labels, void* cibles, void* tab) {
  return (void*)"";
  return NULL;
}

void* lsrc_cibles_distance(void* c, void* p) {
  void* d = NULL;
  d = (void*)((long)(c) - (long)(p));
  if ((long)((d < 0))) {
    d = (void*)((long)(0) - (long)(d));
  }
  return (void*)d;
  return NULL;
}

void* lsrc_position_sous(void* s, void* sub) {
  return (void*)0;
  return NULL;
}

void* lsrc_remplacer_tout(void* s, void* de, void* vers) {
  void* cur = NULL;
  void* nd = NULL;
  void* ns = NULL;
  void* parts = NULL;
  void* i = NULL;
Liste* tmp2 = liste_new(1);
tmp2->data[0] = (long)"";
  parts = (void*)tmp2;
  cur = (void*)"";
  i = (void*)0;
  nd = (void*)((Liste*)de)->len;
  ns = (void*)((Liste*)s)->len;
  while ((long)((i < ns))) {
    if ((long)(((((long)(i) + (long)(nd)) <= ns) && (0 == de)))) {
liste_joindre((Liste*)parts, (long)cur);
      parts;
liste_joindre((Liste*)parts, (long)vers);
      parts;
      cur = (void*)"";
      i = (void*)((long)(i) + (long)(nd));
    } else {
      cur = (void*)((long)(cur) + (long)(((Liste*)s)->data[(long)i]));
      i = (void*)((long)(i) + (long)(1));
    }
  }
liste_joindre((Liste*)parts, (long)cur);
  parts;
  return (void*)lsrc_rnat_join(parts, 1, ((Liste*)parts)->len);
  return NULL;
}

void* lsrc_em_fonction_rir(void* nom, void* ps, void* ra, void* corps, void* estprincipal, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* connus, void* outl, void* fnoms, void* fparams, void* tni, void* tnt) {
  void* ent = NULL;
  void* pc = NULL;
  void* lgg = NULL;
  void* pp = NULL;
  void* np = NULL;
  void* sn = NULL;
  void* u = NULL;
  void* lgn = NULL;
  void* pn = NULL;
  void* pt = NULL;
  void* glst = NULL;
  void* ops = NULL;
Liste* tmp3 = liste_new(1);
tmp3->data[0] = (long)"";
  sn = (void*)tmp3;
Liste* tmp4 = liste_new(1);
tmp4->data[0] = (long)0;
  glst = (void*)tmp4;
  np = (void*)lsrc_nb_pieces(ps, 59);
  u = (void*)1;
  while ((long)((u <= np))) {
    ent = (void*)lsrc_piece(ps, 59, u);
    pp = (void*)lsrc_premier_pipe(ent);
    pn = (void*)NULL;
liste_joindre((Liste*)sn, (long)pn);
    sn;
    u = (void*)((long)(u) + (long)(1));
  }
Liste* tmp5 = liste_new(1);
tmp5->data[0] = (long)"";
  ops = (void*)tmp5;
  pc = (void*)lsrc_rir_corps(corps, 0, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, sn, glst, connus, ops, estprincipal, 0, fnoms, fparams, tni, tnt);
  ops = (void*)lsrc_rir_patcher(ops);
liste_joindre((Liste*)outl, (long)((long)("fonction ") + (long)(nom)));
  outl;
  u = (void*)1;
  while ((long)((u <= np))) {
    ent = (void*)lsrc_piece(ps, 59, u);
    pp = (void*)lsrc_premier_pipe(ent);
    pn = (void*)NULL;
    pt = (void*)NULL;
liste_joindre((Liste*)outl, (long)((long)(((long)(((long)("  param ") + (long)(pn))) + (long)(" "))) + (long)(lsrc_nomty(pt))));
    outl;
    u = (void*)((long)(u) + (long)(1));
  }
liste_joindre((Liste*)outl, (long)((long)("  retour ") + (long)(lsrc_nomty(ra))));
  outl;
liste_joindre((Liste*)outl, (long)((long)("  n_slots ") + (long)(0)));
  outl;
  lgn = (void*)"  noms";
  u = (void*)1;
  while ((long)((u < ((Liste*)sn)->len))) {
    lgn = (void*)((long)(((long)(((long)(((long)(lgn) + (long)(" ["))) + (long)(0))) + (long)("]"))) + (long)(((Liste*)sn)->data[(long)u]));
    u = (void*)((long)(u) + (long)(1));
  }
liste_joindre((Liste*)outl, (long)lgn);
  outl;
  if ((long)((((Liste*)glst)->len > 1))) {
    lgg = (void*)"  globaux";
    u = (void*)1;
    while ((long)((u < ((Liste*)glst)->len))) {
      lgg = (void*)((long)(((long)(lgg) + (long)(" "))) + (long)(0));
      u = (void*)((long)(u) + (long)(1));
    }
liste_joindre((Liste*)outl, (long)lgg);
    outl;
  }
liste_joindre((Liste*)outl, (long)"  ops");
  outl;
  u = (void*)1;
  while ((long)((u < ((Liste*)ops)->len))) {
liste_joindre((Liste*)outl, (long)((Liste*)ops)->data[(long)u]);
    outl;
    u = (void*)((long)(u) + (long)(1));
  }
  return NULL;
}

void* lsrc_em_fonction(void* nom, void* ps, void* ra, void* corps, void* k, void* tx, void* tf, void* a, void* b, void* as, void* ac, void* lg, void* al, void* ik, void* ino, void* ie, void* ie2, void* ib1, void* ib2, void* ilg, void* foi, void* fot, void* fof, void* tni, void* tnt, void* tri, void* trt, void* tc, void* bc, void* outl) {
  void* ent = NULL;
  void* bk = NULL;
  void* fp = NULL;
  void* ret_ok = NULL;
  void* pp = NULL;
  void* ln = NULL;
  void* fl = NULL;
  void* flb = NULL;
  void* np = NULL;
  void* cc = NULL;
  void* tt = NULL;
  void* u = NULL;
  void* pn = NULL;
  void* pop = NULL;
  void* pt = NULL;
  void* arret = NULL;
  void* fb = NULL;
Liste* tmp6 = liste_new(1);
tmp6->data[0] = (long)"";
  fb = (void*)tmp6;
Liste* tmp7 = liste_new(1);
tmp7->data[0] = (long)"";
  fl = (void*)tmp7;
Liste* tmp8 = liste_new(1);
tmp8->data[0] = (long)0;
  flb = (void*)tmp8;
Liste* tmp9 = liste_new(1);
tmp9->data[0] = (long)"";
  fp = (void*)tmp9;
Liste* tmp10 = liste_new(1);
tmp10->data[0] = (long)0;
  cc = (void*)tmp10;
  lsrc_e_bloc(fb, cc, ".entree");
  lsrc_em_corps(corps, k, tx, tf, a, b, as, ac, lg, al, ik, ino, ie, ie2, ib1, ib2, ilg, foi, fot, fof, tni, tnt, tri, trt, tc, bc, fb, fl, flb, fp, cc);
  ret_ok = (void*)0;
  if ((long)((((Liste*)fp)->len > 1))) {
    pop = (void*)((Liste*)fp)->data[(long)((long)(((Liste*)fp)->len) - (long)(1))];
    if ((long)((((Liste*)pop)->len >= 3))) {
      if ((long)((0 == "ret"))) {
        ret_ok = (void*)1;
      }
    }
  }
  if ((long)((ret_ok == 0))) {
    lsrc_e_ligne(fl, flb, fp, cc, "", "ret.u", "", "", 0);
  }
liste_joindre((Liste*)outl, (long)"");
  outl;
  tt = (void*)((long)(((long)("fonction ") + (long)(nom))) + (long)("("));
  np = (void*)lsrc_nb_pieces(ps, 59);
  u = (void*)1;
  while ((long)((u <= np))) {
    if ((long)((u > 1))) {
      tt = (void*)((long)(tt) + (long)(", "));
    }
    ent = (void*)lsrc_piece(ps, 59, u);
    pp = (void*)lsrc_premier_pipe(ent);
    pn = (void*)NULL;
    pt = (void*)NULL;
    tt = (void*)((long)(((long)(((long)(((long)(((long)(tt) + (long)(pn))) + (long)(" %"))) + (long)(pn))) + (long)(" : "))) + (long)(lsrc_rir_of(lsrc_BASE(pt))));
    u = (void*)((long)(u) + (long)(1));
  }
  tt = (void*)((long)(((long)(((long)(tt) + (long)(") -> "))) + (long)(lsrc_rir_of(lsrc_BASE(ra))))) + (long)(" {"));
liste_joindre((Liste*)outl, (long)tt);
  outl;
  ln = (void*)1;
  bk = (void*)1;
  while ((long)((bk < ((Liste*)fb)->len))) {
liste_joindre((Liste*)outl, (long)((long)(((Liste*)fb)->data[(long)bk]) + (long)(":")));
    outl;
    arret = (void*)0;
    while ((long)(((ln < ((Liste*)fl)->len) && (arret == 0)))) {
      if ((long)((((Liste*)flb)->data[(long)ln] != bk))) {
        arret = (void*)1;
      } else {
liste_joindre((Liste*)outl, (long)((Liste*)fl)->data[(long)ln]);
        outl;
        ln = (void*)((long)(ln) + (long)(1));
      }
    }
    bk = (void*)((long)(bk) + (long)(1));
  }
liste_joindre((Liste*)outl, (long)"}");
  outl;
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
  return (void*)0;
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
  void* x = NULL;
  x = (void*)bnorm(n);
  if ((long)(((((Liste*)x)->len >= 2) && (0 == "--")))) {
    x = (void*)NULL;
  }
  return (void*)((long)("i:") + (long)(x));
  return NULL;
}

void* vs(void* s) {
  return (void*)((long)("s:") + (long)(s));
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
  return (void*)0;
  return NULL;
}

void* lit_nombre(void* t) {
  return (void*)0;
  return NULL;
}

void* lset(void* l, void* i, void* v) {
Liste* tmp11 = liste_new(1);
tmp11->data[0] = (long)"";
  return (void*)tmp11;
  return NULL;
}

void* iset(void* l, void* i, void* v) {
Liste* tmp12 = liste_new(1);
tmp12->data[0] = (long)0;
  return (void*)tmp12;
  return NULL;
}

void* bnorm(void* a) {
  void* r = NULL;
  void* i = NULL;
  void* neg = NULL;
  void* n = NULL;
  neg = (void*)0;
  n = (void*)((Liste*)a)->len;
  if ((long)(((n > 0) && (0 == "-")))) {
    neg = (void*)1;
    a = (void*)NULL;
    n = (void*)((long)(n) - (long)(1));
  }
  i = (void*)0;
  while ((long)((((long)((i < n)) - (long)(1)) && (0 == "0")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  r = (void*)NULL;
  if ((long)((neg && (r != "0")))) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)r;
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
  void* da = NULL;
  void* lb = NULL;
  void* carry = NULL;
  void* mor = NULL;
  void* k = NULL;
  void* r = NULL;
  void* i = NULL;
  void* db = NULL;
  void* ib = NULL;
  void* d = NULL;
  void* rev = NULL;
  void* ia = NULL;
  void* s = NULL;
  void* la = NULL;
  void* j = NULL;
  la = (void*)((Liste*)a)->len;
  lb = (void*)((Liste*)b)->len;
  if ((long)(((la < 17) || (lb < 17)))) {
    i = (void*)((long)(la) - (long)(1));
    j = (void*)((long)(lb) - (long)(1));
    carry = (void*)0;
    r = (void*)"";
    while ((long)((((i >= 0) || (j >= 0)) || (carry > 0)))) {
      s = (void*)carry;
      if ((long)((i >= 0))) {
        s = (void*)((long)(s) + (long)(digit_at(a, i)));
      }
      if ((long)((j >= 0))) {
        s = (void*)((long)(s) + (long)(digit_at(b, j)));
      }
      r = (void*)((long)(0) + (long)(r));
      carry = (void*)s;
      10;
      i = (void*)((long)(i) - (long)(1));
      j = (void*)((long)(j) - (long)(1));
    }
    return (void*)r;
  }
  ia = (void*)la;
  ib = (void*)lb;
  carry = (void*)0;
Liste* tmp13 = liste_new(1);
tmp13->data[0] = (long)"";
  mor = (void*)tmp13;
  while ((long)((((ia > 0) || (ib > 0)) || (carry > 0)))) {
    da = (void*)0;
    if ((long)((ia > 0))) {
      d = (void*)((long)(ia) - (long)(8));
      if ((long)((d < 0))) {
        d = (void*)0;
      }
      da = (void*)NULL;
      ia = (void*)d;
    }
    db = (void*)0;
    if ((long)((ib > 0))) {
      d = (void*)((long)(ib) - (long)(8));
      if ((long)((d < 0))) {
        d = (void*)0;
      }
      db = (void*)NULL;
      ib = (void*)d;
    }
    s = (void*)((long)(((long)(da) + (long)(db))) + (long)(carry));
    carry = (void*)s;
    100000000;
liste_joindre((Liste*)mor, (long)brib_huit(((long)(s) % (long)(100000000))));
    mor;
  }
Liste* tmp14 = liste_new(1);
tmp14->data[0] = (long)"";
  rev = (void*)tmp14;
  k = (void*)((long)(((Liste*)mor)->len) - (long)(1));
  while ((long)((k >= 1))) {
liste_joindre((Liste*)rev, (long)((Liste*)mor)->data[(long)k]);
    rev;
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)bnorm(tv_join(rev));
  return NULL;
}

void* bsub_pos(void* a, void* b) {
  void* borrow = NULL;
  void* da = NULL;
  void* lb = NULL;
  void* mor = NULL;
  void* k = NULL;
  void* r = NULL;
  void* i = NULL;
  void* db = NULL;
  void* ib = NULL;
  void* d = NULL;
  void* rev = NULL;
  void* ia = NULL;
  void* s = NULL;
  void* la = NULL;
  void* j = NULL;
  la = (void*)((Liste*)a)->len;
  lb = (void*)((Liste*)b)->len;
  if ((long)(((la < 17) || (lb < 17)))) {
    i = (void*)((long)(la) - (long)(1));
    j = (void*)((long)(lb) - (long)(1));
    borrow = (void*)0;
    r = (void*)"";
    while ((long)((i >= 0))) {
      d = (void*)((long)(digit_at(a, i)) - (long)(borrow));
      if ((long)((j >= 0))) {
        d = (void*)((long)(d) - (long)(digit_at(b, j)));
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
    return (void*)bnorm(r);
  }
  ia = (void*)la;
  ib = (void*)lb;
  borrow = (void*)0;
Liste* tmp15 = liste_new(1);
tmp15->data[0] = (long)"";
  mor = (void*)tmp15;
  while ((long)((ia > 0))) {
    da = (void*)0;
    if ((long)((ia > 0))) {
      d = (void*)((long)(ia) - (long)(8));
      if ((long)((d < 0))) {
        d = (void*)0;
      }
      da = (void*)NULL;
      ia = (void*)d;
    }
    db = (void*)0;
    if ((long)((ib > 0))) {
      d = (void*)((long)(ib) - (long)(8));
      if ((long)((d < 0))) {
        d = (void*)0;
      }
      db = (void*)NULL;
      ib = (void*)d;
    }
    s = (void*)((long)(((long)(da) - (long)(db))) - (long)(borrow));
    borrow = (void*)0;
    if ((long)((s < 0))) {
      s = (void*)((long)(s) + (long)(100000000));
      borrow = (void*)1;
    }
liste_joindre((Liste*)mor, (long)brib_huit(s));
    mor;
  }
Liste* tmp16 = liste_new(1);
tmp16->data[0] = (long)"";
  rev = (void*)tmp16;
  k = (void*)((long)(((Liste*)mor)->len) - (long)(1));
  while ((long)((k >= 1))) {
liste_joindre((Liste*)rev, (long)((Liste*)mor)->data[(long)k]);
    rev;
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)bnorm(tv_join(rev));
  return NULL;
}

void* badd(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bsub(void* a, void* b) {
  return (void*)badd(a, bneg(b));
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
  void* sb = NULL;
  void* da = NULL;
  void* pa = NULL;
  void* r = NULL;
  void* sa = NULL;
  void* db = NULL;
  void* pb = NULL;
  sa = (void*)0;
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    sa = (void*)1;
  }
  sb = (void*)0;
  if ((long)(((((Liste*)b)->len > 0) && (0 == "-")))) {
    sb = (void*)1;
  }
  da = (void*)((long)(((Liste*)a)->len) - (long)(sa));
  db = (void*)((long)(((Liste*)b)->len) - (long)(sb));
  if ((long)(((db <= 9) && (da > 9)))) {
    r = (void*)bmul_small_fen(a, NULL);
    if ((long)(((sb == 1) && (r != "0")))) {
      r = (void*)bneg(r);
    }
    return (void*)r;
  }
  if ((long)(((da > 0) && (da <= 9)))) {
    r = (void*)bmul_small_fen(b, NULL);
    if ((long)(((sa == 1) && (r != "0")))) {
      r = (void*)bneg(r);
    }
    return (void*)r;
  }
  pa = (void*)bi_depuis_chaine(a);
  pb = (void*)bi_depuis_chaine(b);
  return (void*)bi_texte(bi_mul(pa, pb));
  return NULL;
}

void* bdivmod(void* a, void* b) {
Liste* tmp17 = liste_new(1);
tmp17->data[0] = (long)"";
  return (void*)tmp17;
  return NULL;
}

void* bdiv(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bmod(void* a, void* b) {
  void* r = NULL;
  r = (void*)bdivmod(a, b);
  return (void*)((Liste*)r)->data[(long)2];
  return NULL;
}

void* bgcd(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* bdouble_dec(void* s) {
  void* carry = NULL;
  void* reste = NULL;
  void* i = NULL;
  void* d = NULL;
  void* n = NULL;
  n = (void*)((Liste*)s)->len;
  reste = (void*)"";
  carry = (void*)0;
  i = (void*)((long)(n) - (long)(1));
  while ((long)((i >= 0))) {
    d = (void*)((long)(((long)(0) * (long)(2))) + (long)(carry));
    carry = (void*)((long)(d) / (long)(10));
    reste = (void*)((long)(0) + (long)(reste));
    i = (void*)((long)(i) - (long)(1));
  }
  if ((long)((carry > 0))) {
    reste = (void*)((long)(0) + (long)(reste));
  }
  return (void*)reste;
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
  return (void*)vpay(v);
  return NULL;
}

void* rat_split(void* v) {
Liste* tmp18 = liste_new(1);
tmp18->data[0] = (long)"";
  return (void*)tmp18;
  return NULL;
}

void* rat_num(void* v) {
  return (void*)"";
  return NULL;
}

void* rat_den(void* v) {
  void* r = NULL;
  r = (void*)rat_split(v);
  return (void*)((Liste*)r)->data[(long)2];
  return NULL;
}

void* rat_add(void* x, void* y) {
  void* a = NULL;
  void* b = NULL;
  void* c = NULL;
  void* d = NULL;
  a = (void*)rat_num(x);
  b = (void*)rat_den(x);
  c = (void*)rat_num(y);
  d = (void*)rat_den(y);
  return (void*)rat_make(badd(bmul(a, d), bmul(c, b)), bmul(b, d));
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
  void* fp_rem = NULL;
  void* fp_dg = NULL;
  void* fp_ip = NULL;
  void* fp_k = NULL;
  void* fp_guard = NULL;
  void* sgn = NULL;
  void* fp_ni = NULL;
  void* fp_rep = NULL;
  void* fp_ld = NULL;
  void* fp_di = NULL;
  void* fp_frac = NULL;
  void* fp_stop = NULL;
  void* fp_digs = NULL;
  void* fp_ln = NULL;
  void* fp_found = NULL;
  void* fp_vu = NULL;
  void* d = NULL;
  void* nn = NULL;
  nn = (void*)rat_num(v);
  d = (void*)rat_den(v);
  sgn = (void*)"";
  if ((long)(((((Liste*)nn)->len > 0) && (0 == "-")))) {
    sgn = (void*)"-";
    nn = (void*)NULL;
  }
  fp_ln = (void*)((Liste*)nn)->len;
  fp_ld = (void*)((Liste*)d)->len;
  if ((long)(((((((fp_ln >= 1) && (fp_ln <= 18)) && (fp_ld >= 1)) && (fp_ld <= 18)) && digits_only(nn)) && digits_only(d)))) {
    fp_ni = (void*)NULL;
    fp_di = (void*)NULL;
    if ((long)((fp_di > 0))) {
      fp_ip = (void*)fp_ni;
      fp_di = (void*)fp_rem;
      0;
      fp_ni = (void*)0;
      fp_di = (void*)NULL;
      0;
      return (void*)((long)(sgn) + (long)(0));
    }
Liste* tmp19 = liste_new(1);
tmp19->data[0] = (long)0;
    fp_vu = (void*)tmp19;
    fp_digs = (void*)"";
    fp_rep = (void*)((long)(0) - (long)(1));
    fp_stop = (void*)0;
    fp_guard = (void*)0;
    while ((long)((((fp_rem != 0) && (fp_guard < 10000)) && (!(fp_stop))))) {
      fp_k = (void*)1;
      fp_found = (void*)((long)(0) - (long)(1));
      while ((long)((fp_k < ((Liste*)fp_vu)->len))) {
        if ((long)(((((Liste*)fp_vu)->data[(long)fp_k] == fp_rem) && (fp_found < 0)))) {
          fp_found = (void*)fp_k;
        }
        fp_k = (void*)((long)(fp_k) + (long)(1));
      }
      if ((long)((fp_found >= 0))) {
        fp_rep = (void*)((long)(fp_found) - (long)(1));
        fp_stop = (void*)1;
      }
      if ((long)((!(fp_stop)))) {
liste_joindre((Liste*)fp_vu, (long)fp_rem);
        fp_vu;
        fp_rem = (void*)((long)(fp_rem) * (long)(10));
        fp_dg = (void*)fp_rem;
        fp_di = (void*)fp_rem;
        0;
        fp_rem = (void*)0;
        fp_di = (void*)fp_digs;
        0;
        fp_digs = (void*)0;
        NULL;
      }
      fp_guard = (void*)((long)(fp_guard) + (long)(1));
    }
    fp_frac = (void*)"";
    if ((long)((fp_rep >= 0))) {
      fp_frac = (void*)((long)(((long)(((long)(0) + (long)("["))) + (long)(0))) + (long)("]"));
    } else {
      fp_frac = (void*)fp_digs;
    }
    return (void*)((long)(((long)(((long)(sgn) + (long)(0))) + (long)("."))) + (long)(fp_frac));
  }
  return NULL;
}

void* num_at(void* s, void* q) {
  return (void*)0;
  return NULL;
}

void* tv_join(void* mor) {
  void* k = NULL;
  void* suiv = NULL;
  void* n = NULL;
  n = (void*)((Liste*)mor)->len;
  while ((long)((n > 2))) {
Liste* tmp20 = liste_new(1);
tmp20->data[0] = (long)"";
    suiv = (void*)tmp20;
    k = (void*)1;
    while ((long)((((long)(k) + (long)(1)) < n))) {
liste_joindre((Liste*)suiv, (long)((long)(((Liste*)mor)->data[(long)k]) + (long)(((Liste*)mor)->data[(long)((long)(k) + (long)(1))])));
      suiv;
      k = (void*)((long)(k) + (long)(2));
    }
    if ((long)((k < n))) {
liste_joindre((Liste*)suiv, (long)((Liste*)mor)->data[(long)k]);
      suiv;
    }
    mor = (void*)suiv;
    n = (void*)((Liste*)mor)->len;
  }
  if ((long)((n == 2))) {
    return (void*)((Liste*)mor)->data[(long)1];
  }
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
  return (void*)((long)(((long)("l:0#") + (long)(lst_new_id()))) + (long)("|"));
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
  void* i = NULL;
  void* p = NULL;
  p = (void*)vpay(l);
  i = (void*)body_off(p);
  return (void*)NULL;
  return NULL;
}

void* lst_append(void* l, void* v) {
  return (void*)"";
  return NULL;
}

void* lst_get(void* l, void* ix) {
  void* ln = NULL;
  void* k = NULL;
  void* p = NULL;
  void* q = NULL;
  void* N = NULL;
  void* d = NULL;
  void* avance = NULL;
  void* stop = NULL;
  void* m = NULL;
  void* x = NULL;
  void* e = NULL;
  void* n = NULL;
  void* fin = NULL;
  void* f = NULL;
  N = (void*)((Liste*)l)->len;
  n = (void*)num_at(l, 2);
  if ((long)((n < 0))) {
    return (void*)"v:";
  }
  p = (void*)lst_items(l);
  k = (void*)0;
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
        ln = (void*)NULL;
        f = (void*)((long)(((long)(((long)(e) + (long)(1))) + (long)(ln))) + (long)(1));
        if ((long)((f > m))) {
          stop = (void*)1;
        } else {
          if ((long)((k == ix))) {
            return (void*)NULL;
          }
          k = (void*)((long)(k) + (long)(1));
          d = (void*)f;
          avance = (void*)d;
        }
      }
    }
    if ((long)((avance == 0))) {
      ln = (void*)num_at(l, p);
      if ((long)((ln < 0))) {
        return (void*)"v:";
      }
      q = (void*)((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1));
      if ((long)((k == ix))) {
        return (void*)NULL;
      }
      k = (void*)((long)(k) + (long)(1));
      p = (void*)((long)(((long)(q) + (long)(ln))) + (long)(1));
    } else {
      p = (void*)((long)(p) + (long)(avance));
    }
  }
  return (void*)"v:";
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
  return (void*)0;
  return NULL;
}

void* tab_cle_at(void* t, void* ix) {
  return (void*)"";
  return NULL;
}

void* tab_val_at(void* t, void* ix) {
  void* k = NULL;
  void* r = NULL;
  void* p = NULL;
  void* lk = NULL;
  void* q = NULL;
  void* N = NULL;
  void* lv = NULL;
  void* n = NULL;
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
  q = (void*)((long)(((long)(((long)(((long)(p) + (long)(((Liste*)NULL)->len))) + (long)(1))) + (long)(lk))) + (long)(1));
  lv = (void*)num_at(t, q);
  if ((long)((lv < 0))) {
    return (void*)"v:";
  }
  r = (void*)((long)(((long)(q) + (long)(((Liste*)NULL)->len))) + (long)(1));
  return (void*)NULL;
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
  void* t = NULL;
  t = (void*)vtag(v);
  if ((long)((t == "b"))) {
    return (void*)(vpay(v) == "1");
  }
  if ((long)((t == "i"))) {
    return (void*)(vpay(v) != "0");
  }
  if ((long)(((t == "r") || (t == "f")))) {
    return (void*)(rat_num(v) != "0");
  }
  if ((long)((t == "s"))) {
    return (void*)(((Liste*)vpay(v))->len > 0);
  }
  if ((long)((t == "l"))) {
    return (void*)(lst_len(v) > 0);
  }
  if ((long)((t == "t"))) {
    return (void*)(tab_len(v) > 0);
  }
  if ((long)((t == "q"))) {
    return (void*)(0 != 0);
  }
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
  return (void*)(val_cmp(a, b) == 0);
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
  void* ra = NULL;
  void* rb = NULL;
  if ((long)(((vtag(a) == "c") || (vtag(b) == "c")))) {
    return (void*)cx_div(a, b);
  }
  if ((long)(((vtag(a) == "q") && (vtag(b) == "q")))) {
    return (void*)irr_div(a, b);
  }
  if ((long)(((vtag(a) == "q") && (vtag(b) == "i")))) {
    return (void*)irr_div_int(a, vpay(b));
  }
  if ((long)(((vtag(a) == "i") && (vtag(b) == "q")))) {
    return (void*)irr_div(a, b);
  }
  if ((long)(((vtag(a) == "q") || (vtag(b) == "q")))) {
    return (void*)"i:0";
  }
  if ((long)(((vtag(a) == "i") && (vtag(b) == "i")))) {
    return (void*)rat_make(vpay(a), vpay(b));
  }
  ra = (void*)a;
  rb = (void*)b;
  if ((long)((vtag(a) == "i"))) {
    ra = (void*)rat_make(vpay(a), "1");
  }
  if ((long)((vtag(b) == "i"))) {
    rb = (void*)rat_make(vpay(b), "1");
  }
  return (void*)val_garde_f(rat_div(ra, rb), vtag(a), vtag(b));
  return NULL;
}

void* val_div_ent(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* val_mod(void* a, void* b) {
  if ((long)(((vtag(a) == "i") && (vtag(b) == "i")))) {
    return (void*)vi(bmod(vpay(a), vpay(b)));
  }
  return (void*)vi("0");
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
  void* t = NULL;
  t = (void*)vtag(a);
  if ((long)((t == "c"))) {
    return (void*)cx_neg(a);
  }
  if ((long)((t == "q"))) {
    return (void*)"i:0";
  }
  if ((long)((t == "i"))) {
    return (void*)vi(bneg(vpay(a)));
  }
  if ((long)((t == "r"))) {
    return (void*)((long)(((long)(((long)("r:") + (long)(bneg(rat_num(a))))) + (long)("/"))) + (long)(rat_den(a)));
  }
  if ((long)((t == "f"))) {
    return (void*)((long)(((long)(((long)("f:") + (long)(bneg(rat_num(a))))) + (long)("/"))) + (long)(rat_den(a)));
  }
  return (void*)a;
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
  void* i = NULL;
  void* p = NULL;
  p = (void*)vpay(v);
  i = (void*)cx_sep(p);
  if ((long)((i >= ((Liste*)p)->len))) {
    return (void*)vi("0");
  }
  return (void*)NULL;
  return NULL;
}

void* cx_zero(void* v) {
  return (void*)0;
  return NULL;
}

void* vc(void* re, void* im) {
  if ((long)(cx_zero(im))) {
    return (void*)re;
  }
  return (void*)((long)(((long)(((long)("c:") + (long)(re))) + (long)("|"))) + (long)(im));
  return NULL;
}

void* cx_parts(void* v) {
  void* r = NULL;
Liste* tmp21 = liste_new(1);
tmp21->data[0] = (long)"";
  r = (void*)tmp21;
  if ((long)((vtag(v) == "c"))) {
liste_joindre((Liste*)r, (long)cx_re(v));
    r;
liste_joindre((Liste*)r, (long)cx_im(v));
    r;
  } else {
liste_joindre((Liste*)r, (long)v);
    r;
liste_joindre((Liste*)r, (long)vi("0"));
    r;
  }
  return (void*)r;
  return NULL;
}

void* cx_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_add(void* a, void* b) {
  void* pa = NULL;
  void* pb = NULL;
  pa = (void*)cx_parts(a);
  pb = (void*)cx_parts(b);
  return (void*)vc(rat_add(((Liste*)pa)->data[(long)1], ((Liste*)pb)->data[(long)1]), rat_add(((Liste*)pa)->data[(long)2], ((Liste*)pb)->data[(long)2]));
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
  return (void*)"";
  return NULL;
}

void* cx_flottant(void* v) {
  void* t = NULL;
  t = (void*)vtag(v);
  if ((long)((t == "i"))) {
    return (void*)((long)(((long)("f:") + (long)(vpay(v)))) + (long)("/1"));
  }
  return (void*)((long)("f:") + (long)(vpay(v)));
  return NULL;
}

void* cx_module(void* v) {
  return (void*)"";
  return NULL;
}

void* cx_pi_long(void) {
  return (void*)"3141592653589793238";
  return NULL;
}

void* cx_scaled(void* v, void* S) {
  return (void*)"";
  return NULL;
}

void* cx_atan_brut(void* t, void* S) {
  void* rac = NULL;
  void* x2 = NULL;
  void* k = NULL;
  void* somme = NULL;
  void* terme = NULL;
  void* part = NULL;
  void* x = NULL;
  void* j = NULL;
  x = (void*)t;
  k = (void*)0;
  while ((long)((k < 4))) {
    rac = (void*)cx_isqrt(badd(bmul(S, S), bmul(x, x)));
    x = (void*)bdiv(bmul(x, S), badd(S, rac));
    k = (void*)((long)(k) + (long)(1));
  }
  somme = (void*)x;
  terme = (void*)x;
  x2 = (void*)bdiv(bmul(x, x), S);
  j = (void*)1;
  while ((long)((j < 120))) {
    terme = (void*)bdiv(bmul(bsub("0", terme), x2), S);
    part = (void*)bdiv(terme, NULL);
    if ((long)((part == "0"))) {
      j = (void*)120;
    } else {
      somme = (void*)badd(somme, part);
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)bmul_small(somme, 16);
  return NULL;
}

void* cx_arg(void* v) {
  void* S = NULL;
  void* X = NULL;
  void* pa = NULL;
  void* Y = NULL;
  void* aY = NULL;
  void* re = NULL;
  void* t = NULL;
  void* im = NULL;
  void* aX = NULL;
  void* negY = NULL;
  void* ang = NULL;
  void* res = NULL;
  void* negX = NULL;
  pa = (void*)cx_parts(v);
  re = (void*)((Liste*)pa)->data[(long)1];
  im = (void*)((Liste*)pa)->data[(long)2];
  if ((long)((cx_zero(re) && cx_zero(im)))) {
    return (void*)"f:0/1";
  }
  if ((long)(cx_zero(im))) {
    if ((long)((0 == "-"))) {
      return (void*)"f:3141592653589793/1000000000000000";
    }
    return (void*)"f:0/1";
  }
  if ((long)(cx_zero(re))) {
    if ((long)((0 == "-"))) {
      return (void*)"f:-15707963267948966/10000000000000000";
    }
    return (void*)"f:15707963267948966/10000000000000000";
  }
  S = (void*)cx_p10(18);
  X = (void*)cx_scaled(re, S);
  Y = (void*)cx_scaled(im, S);
  aX = (void*)babs(X);
  aY = (void*)babs(Y);
  t = (void*)bdiv(bmul(aY, S), aX);
  ang = (void*)cx_atan_brut(t, S);
  negX = (void*)(0 == "-");
  negY = (void*)(0 == "-");
  res = (void*)ang;
  if ((long)((!(negX)))) {
    if ((long)(negY)) {
      res = (void*)bneg(ang);
    }
  } else {
    if ((long)(negY)) {
      res = (void*)bsub(bneg(cx_pi_long()), ang);
    } else {
      res = (void*)bsub(cx_pi_long(), ang);
    }
  }
  return (void*)cx_flottant(rat_make(res, S));
  return NULL;
}

void* vf(void* s) {
  void* frac_form = NULL;
  void* eneg = NULL;
  void* ip = NULL;
  void* k = NULL;
  void* p10 = NULL;
  void* tag = NULL;
  void* exp = NULL;
  void* fp = NULL;
  void* mant = NULL;
  void* i = NULL;
  void* rv = NULL;
  void* ep = NULL;
  void* num = NULL;
  void* den = NULL;
  void* txt = NULL;
  void* j = NULL;
  txt = (void*)s;
  exp = (void*)0;
  frac_form = (void*)0;
  j = (void*)1;
  while ((long)((((j < ((Liste*)txt)->len) && (0 != "e")) && (0 != "E")))) {
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((j < ((Liste*)txt)->len))) {
    mant = (void*)NULL;
    ep = (void*)NULL;
    eneg = (void*)0;
    if ((long)(((((Liste*)ep)->len > 0) && (0 == "-")))) {
      eneg = (void*)1;
      ep = (void*)NULL;
    }
    if ((long)(((((Liste*)ep)->len > 0) && (0 == "+")))) {
      ep = (void*)NULL;
    }
    exp = (void*)NULL;
    if ((long)(eneg)) {
      exp = (void*)((long)(0) - (long)(exp));
    }
    txt = (void*)mant;
  }
  i = (void*)0;
  while ((long)(((i < ((Liste*)txt)->len) && (0 != "/")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  rv = (void*)"r:0/1";
  if ((long)((i < ((Liste*)txt)->len))) {
    frac_form = (void*)1;
    num = (void*)NULL;
    if ((long)(((((Liste*)num)->len >= 2) && (0 == "--")))) {
      num = (void*)NULL;
    }
    rv = (void*)rat_make(num, NULL);
  } else {
    j = (void*)0;
    while ((long)(((j < ((Liste*)txt)->len) && (0 != ".")))) {
      j = (void*)((long)(j) + (long)(1));
    }
    if ((long)((j >= ((Liste*)txt)->len))) {
      rv = (void*)rat_make(txt, "1");
    } else {
      ip = (void*)NULL;
      fp = (void*)NULL;
      den = (void*)"1";
      k = (void*)0;
      while ((long)((k < ((Liste*)fp)->len))) {
        den = (void*)((long)(den) + (long)("0"));
        k = (void*)((long)(k) + (long)(1));
      }
      rv = (void*)rat_make(((long)(ip) + (long)(fp)), den);
    }
  }
  if ((long)((exp > 0))) {
    p10 = (void*)"1";
    k = (void*)0;
    while ((long)((k < exp))) {
      p10 = (void*)((long)(p10) + (long)("0"));
      k = (void*)((long)(k) + (long)(1));
    }
    rv = (void*)rat_make(bmul(rat_num(rv), p10), rat_den(rv));
  }
  if ((long)((exp < 0))) {
    p10 = (void*)"1";
    k = (void*)0;
    while ((long)(((long)((k < 0)) - (long)(exp)))) {
      p10 = (void*)((long)(p10) + (long)("0"));
      k = (void*)((long)(k) + (long)(1));
    }
    rv = (void*)rat_make(rat_num(rv), bmul(rat_den(rv), p10));
  }
  tag = (void*)"f:";
  if ((long)(frac_form)) {
    tag = (void*)"r:";
  }
  if ((long)((vtag(rv) == "i"))) {
    return (void*)((long)(((long)(tag) + (long)(vpay(rv)))) + (long)("/1"));
  }
  return (void*)((long)(tag) + (long)(vpay(rv)));
  return NULL;
}

void* fib_big(void* n) {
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
  k = (void*)1;
  while ((long)((k < n))) {
    c = (void*)badd(a, b);
    a = (void*)b;
    b = (void*)c;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)b;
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
  void* i = NULL;
  void* fn_nom = NULL;
  i = (void*)1;
  while ((long)((i < ((Liste*)fn_nom)->len))) {
    if ((long)((((Liste*)fn_nom)->data[(long)i] == name))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* fn_arg_score(void* tag, void* pt) {
  return (void*)0;
  return NULL;
}

void* find_fn_sig(void* name, void* args) {
  void* fn_pt = NULL;
  void* fn_pn = NULL;
  void* score = NULL;
  void* sc = NULL;
  void* ok = NULL;
  void* j = NULL;
  void* mscore = NULL;
  void* i = NULL;
  void* meilleur = NULL;
  void* fn_nom = NULL;
  void* na = NULL;
  na = (void*)((long)(((Liste*)args)->len) - (long)(1));
  meilleur = (void*)((long)(0) - (long)(1));
  mscore = (void*)0;
  i = (void*)1;
  while ((long)((i < ((Liste*)fn_nom)->len))) {
    if ((long)(((((Liste*)fn_nom)->data[(long)i] == name) && (((Liste*)fn_pn)->data[(long)i] == na)))) {
      score = (void*)0;
      ok = (void*)1;
      j = (void*)1;
      while ((long)((j <= na))) {
        sc = (void*)fn_arg_score(vtag(((Liste*)args)->data[(long)j]), lsrc_piece(((Liste*)fn_pt)->data[(long)i], 59, j));
        if ((long)((sc < 0))) {
          ok = (void*)0;
        }
        score = (void*)((long)(score) + (long)(sc));
        j = (void*)((long)(j) + (long)(1));
      }
      if ((long)(((ok == 1) && ((meilleur < 0) || (score > mscore))))) {
        mscore = (void*)score;
        meilleur = (void*)i;
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((meilleur > 0))) {
    return (void*)meilleur;
  }
  i = (void*)1;
  while ((long)((i < ((Liste*)fn_nom)->len))) {
    if ((long)((((Liste*)fn_nom)->data[(long)i] == name))) {
      return (void*)i;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)((long)(0) - (long)(1));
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
Table* tmp22 = table_new();
  return (void*)tmp22;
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
Liste* tmp23 = liste_new(1);
tmp23->data[0] = (long)"";
  return (void*)tmp23;
  return NULL;
}

void* mem_table(void* l) {
Table* tmp24 = table_new();
  return (void*)tmp24;
  return NULL;
}

void* read_var(void* m, void* base, void* fi, void* name) {
  return (void*)"";
  return NULL;
}

void* write_var(void* m, void* base, void* fi, void* name, void* v) {
  void* g = NULL;
  void* mc_fi_principal = NULL;
  void* s = NULL;
  if ((long)((fi == mc_fi_principal))) {
    g = (void*)glob_idx(name);
    if ((long)((g > 0))) {
      return (void*)mem_set(m, g, v);
    }
  }
  s = (void*)find_slot(fi, name);
  if ((long)((s >= 0))) {
    return (void*)mem_set(m, ((long)(base) + (long)(s)), v);
  }
  if ((long)((fi != mc_fi_principal))) {
    g = (void*)glob_idx(name);
    if ((long)((g > 0))) {
      return (void*)mem_set(m, g, v);
    }
  }
  return (void*)m;
  return NULL;
}

void* read_slot(void* m, void* base, void* fi, void* ix) {
  void* fn_soff = NULL;
  void* g = NULL;
  void* slot_gidx = NULL;
  g = (void*)((Liste*)slot_gidx)->data[(long)((long)(((Liste*)fn_soff)->data[(long)fi]) + (long)(ix))];
  if ((long)((g > 0))) {
    return (void*)mem_get(m, g);
  }
  return (void*)mem_get(m, ((long)(base) + (long)(ix)));
  return NULL;
}

void* write_slot(void* m, void* base, void* fi, void* ix, void* v) {
Table* tmp25 = table_new();
  return (void*)tmp25;
  return NULL;
}

void* big_sci(void* s) {
  void* take = NULL;
  void* zlast = NULL;
  void* exp = NULL;
  void* r = NULL;
  void* sign = NULL;
  void* zflag = NULL;
  void* m = NULL;
  void* x = NULL;
  void* n = NULL;
  void* d18 = NULL;
  x = (void*)bnorm(s);
  sign = (void*)"";
  if ((long)(((((Liste*)x)->len > 0) && (0 == "-")))) {
    sign = (void*)"-";
    x = (void*)NULL;
  }
  n = (void*)((Liste*)x)->len;
  exp = (void*)((long)(n) - (long)(1));
  take = (void*)17;
  if ((long)((n < take))) {
    take = (void*)n;
  }
  m = (void*)NULL;
  if ((long)((n > 17))) {
    d18 = (void*)digit_at(x, 17);
    if ((long)((d18 >= 5))) {
      m = (void*)badd(m, "1");
    }
  }
  zflag = (void*)1;
  while ((long)(zflag)) {
    zflag = (void*)0;
    if ((long)((((Liste*)m)->len > 1))) {
      zlast = (void*)NULL;
      if ((long)((zlast == "0"))) {
        m = (void*)NULL;
        zflag = (void*)1;
      }
    }
  }
  r = (void*)"";
  if ((long)((((Liste*)m)->len == 1))) {
    r = (void*)m;
  } else {
    r = (void*)((long)(((long)(0) + (long)("."))) + (long)(0));
  }
  return (void*)((long)(((long)(((long)(sign) + (long)(r))) + (long)("e+"))) + (long)(0));
  return NULL;
}

void* prim_math_extra(void* name, void* a) {
  return (void*)"";
  return NULL;
}

void* call_prim(void* name, void* a) {
  void* cv_n = NULL;
  void* ix = NULL;
  void* k = NULL;
  void* g = NULL;
  void* cv_i = NULL;
  void* tas_n = NULL;
  void* tas = NULL;
  void* mc_io_writes = NULL;
  void* i = NULL;
  void* cc_txt = NULL;
  void* tas_ad = NULL;
  void* tas_ctl = NULL;
  void* xz_mq = NULL;
  void* mc_io_reads = NULL;
  void* mc_trace_on = NULL;
  void* ck_k = NULL;
  void* tas_cur = NULL;
  void* t = NULL;
  void* av = NULL;
  void* iod = NULL;
  void* rt = NULL;
  void* fv = NULL;
  void* v = NULL;
  void* li = NULL;
  void* ck_l = NULL;
  void* cv_v = NULL;
  void* rev_actif = NULL;
  void* tas_base = NULL;
  void* xz_r = NULL;
  void* r = NULL;
  void* lav = NULL;
  void* lr = NULL;
  void* inv_preuve = NULL;
  void* oct = NULL;
  void* th = NULL;
  void* n = NULL;
  void* ts = NULL;
  void* mc_trace_buf = NULL;
  void* pn = NULL;
  void* rev_nb = NULL;
  void* pd = NULL;
  void* xz_ln = NULL;
  void* mc_io_unsafe = NULL;
  void* p = NULL;
  void* rev_fichiers = NULL;
  void* ck_i = NULL;
  void* cv_l = NULL;
  void* rev_pfx = NULL;
  void* chemin = NULL;
  void* ck_n = NULL;
  rev_nb = (void*)((long)(((Liste*)a)->len) - (long)(1));
  if ((long)((rev_actif == 1))) {
    if ((long)((((((name == "temps") || (name == "millisecondes")) || (name == "ms")) || (name == "time")) || (name == "duree")))) {
      rev_refuser(((long)(((long)("horloge : ") + (long)(name))) + (long)("() lit une source extérieure non reproductible")));
      return (void*)"v:";
    }
    if ((long)(((((((name == "graine") || (name == "hasard")) || (name == "prng")) || (name == "remplir_hasard")) || (name == "graine_systeme")) || (name == "hasard_systeme")))) {
      rev_refuser(((long)(((long)("aléa matériel : ") + (long)(name))) + (long)("() utilise une entropie externe non reproductible")));
      return (void*)"v:";
    }
    if ((long)((((((((((name == "socket") || (name == "http")) || (name == "http_get")) || (name == "http_post")) || (name == "url")) || (name == "fetch")) || (name == "curl")) || (name == "reseau")) || (name == "réseau")))) {
      rev_refuser(((long)(((long)("réseau : ") + (long)(name))) + (long)("() est une E/S externe non journalisable")));
      return (void*)"v:";
    }
    if ((long)((name == "quitter"))) {
      rev_refuser("sortie anticipée irréversible : quitter()");
      return (void*)"v:";
    }
    if ((long)((name == "afficher_erreur"))) {
      rev_refuser("sortie stderr irréversible : afficher_erreur()");
      return (void*)"v:";
    }
    if ((long)((((((name == "lire_texte") || (name == "ecrire_texte")) || (name == "ecrire_bytes")) || (name == "ecrire_binaire")) || (name == "lire_octets")))) {
      chemin = (void*)"";
      if ((long)((rev_nb >= 1))) {
        chemin = (void*)vpay(((Liste*)a)->data[(long)1]);
      }
      rev_pfx = (void*)((long)(dossier_temp()) + (long)("/rev_etat_"));
      inv_preuve = (void*)(0 == rev_pfx);
      if ((long)((((0 != "/dev/") && (!(rev_est_suivi(chemin, rev_fichiers)))) && (!(inv_preuve))))) {
        rev_refuser(((long)(((long)(((long)(((long)(((long)(((long)("I/O externe non suivie : ") + (long)(name))) + (long)("(\\\""))) + (long)(chemin))) + (long)("\\\") — déclarez rev_suivre(\\\""))) + (long)(chemin))) + (long)("\\\")")));
        return (void*)"v:";
      }
    }
    if ((long)((((((name == "tas_allouer") || (name == "tas_lire")) || (name == "tas_ecrire")) || (name == "tas_case_lire")) || (name == "tas_case_ecrire")))) {
      rev_refuser(((long)(((long)("mémoire bas niveau : ") + (long)(name))) + (long)("() n'est pas journalisée")));
      return (void*)"v:";
    }
  }
  if ((long)((((name == "inverser") || (name == "revenir_en_arriere")) || (name == "rev_inverser")))) {
    return (void*)vi("1");
  }
  if ((long)((name == "rev_activer"))) {
    return (void*)vi("1");
  }
  if ((long)((name == "rev_desactiver"))) {
    return (void*)"v:";
  }
  if ((long)((name == "rev_suivre"))) {
    return (void*)"v:";
  }
  if ((long)((name == "rev_journal_taille"))) {
    return (void*)vi("0");
  }
  if ((long)((name == "rev_refuser"))) {
    if ((long)((rev_nb >= 1))) {
      rev_refuser(vpay(((Liste*)a)->data[(long)1]));
    }
    return (void*)vi("3");
  }
  if ((long)((name == "rev_etat_canonique"))) {
    return (void*)vs("");
  }
  n = (void*)((long)(((Liste*)a)->len) - (long)(1));
  if ((long)((name == "tas_allouer"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    tas_n = (void*)NULL;
    if ((long)((tas_n <= 0))) {
      return (void*)vi("0");
    }
    tas_cur = (void*)1;
    if ((long)(table_cle_existe((Table*)tas_ctl, (const char*)0))) {
      tas_cur = (void*)NULL;
      NULL;
    }
table_inserer((Table*)tas_ctl, (const char*)0, (long)0);
    tas_ctl;
    return (void*)vi(NULL);
  }
  if ((long)((name == "tas_lire"))) {
    if ((long)((n < 1))) {
      return (void*)"v:";
    }
    tas_ad = (void*)NULL;
    if ((long)((tas_ad <= 0))) {
      return (void*)"v:";
    }
    if ((long)((!(table_cle_existe((Table*)tas, (const char*)tas_ad))))) {
      return (void*)vi("0");
    }
    return (void*)NULL;
  }
  if ((long)((name == "tas_ecrire"))) {
    if ((long)((n < 2))) {
      return (void*)"v:";
    }
    tas_ad = (void*)NULL;
    if ((long)((tas_ad > 0))) {
      if ((long)(table_cle_existe((Table*)tas, (const char*)tas_ad))) {
        NULL;
      }
table_inserer((Table*)tas, (const char*)tas_ad, (long)((Liste*)a)->data[(long)2]);
      tas;
    }
    return (void*)((Liste*)a)->data[(long)2];
  }
  if ((long)((name == "tas_case_lire"))) {
    if ((long)((n < 2))) {
      return (void*)"v:";
    }
    tas_base = (void*)NULL;
    if ((long)((tas_base <= 0))) {
      return (void*)vi("0");
    }
    tas_ad = (void*)((long)(tas_base) + (long)(0));
    if ((long)((!(table_cle_existe((Table*)tas, (const char*)tas_ad))))) {
      return (void*)vi("0");
    }
    return (void*)NULL;
  }
  if ((long)((name == "tas_case_ecrire"))) {
    if ((long)((n < 3))) {
      return (void*)"v:";
    }
    tas_base = (void*)NULL;
    if ((long)((tas_base <= 0))) {
      return (void*)((Liste*)a)->data[(long)1];
    }
    tas_ad = (void*)((long)(tas_base) + (long)(0));
    if ((long)(table_cle_existe((Table*)tas, (const char*)tas_ad))) {
      NULL;
    }
table_inserer((Table*)tas, (const char*)tas_ad, (long)((Liste*)a)->data[(long)3]);
    tas;
    return (void*)((Liste*)a)->data[(long)1];
  }
  if ((long)(((name == "fn") || (name == "fonction")))) {
    if ((long)((n < 1))) {
      return (void*)"n:";
    }
    fv = (void*)((Liste*)a)->data[(long)1];
    if ((long)(((vtag(fv) == "s") || (vtag(fv) == "n")))) {
      return (void*)((long)("n:") + (long)(vpay(fv)));
    }
    return (void*)((long)("n:") + (long)(val_str(fv)));
  }
  if ((long)(((name == "longueur") || (name == "len")))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    t = (void*)vtag(((Liste*)a)->data[(long)1]);
    if ((long)((t == "s"))) {
      return (void*)vi(NULL);
    }
    if ((long)((t == "l"))) {
      return (void*)vi(NULL);
    }
    if ((long)((t == "t"))) {
      return (void*)vi(NULL);
    }
    return (void*)vi("0");
  }
  if ((long)(((name == "sous_chaine") || (name == "sub")))) {
    if ((long)((n < 3))) {
      return (void*)vs("");
    }
    return (void*)vs(NULL);
  }
  if ((long)((name == "ordre"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)vi(NULL);
  }
  if ((long)((name == "caractere"))) {
    if ((long)((n < 1))) {
      return (void*)vs("");
    }
    return (void*)vs(NULL);
  }
  if ((long)((name == "chaine"))) {
    if ((long)((n < 1))) {
      return (void*)vs("");
    }
    t = (void*)vtag(((Liste*)a)->data[(long)1]);
    if ((long)((t == "f"))) {
      return (void*)vs(val_str(((Liste*)a)->data[(long)1]));
    }
    if ((long)((t == "r"))) {
      return (void*)vs(rat_pay(((Liste*)a)->data[(long)1]));
    }
    if ((long)((t == "n"))) {
      return (void*)vs(vpay(((Liste*)a)->data[(long)1]));
    }
    return (void*)vs(val_str(((Liste*)a)->data[(long)1]));
  }
  if ((long)((name == "entier"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)vi(ent_tronc(((Liste*)a)->data[(long)1]));
  }
  if ((long)((name == "flottant"))) {
    if ((long)((n < 1))) {
      return (void*)"f:0/1";
    }
    return (void*)vf(vpay(((Liste*)a)->data[(long)1]));
  }
  if ((long)((name == "partie_entiere"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    t = (void*)vtag(((Liste*)a)->data[(long)1]);
    if ((long)((t == "i"))) {
      return (void*)((Liste*)a)->data[(long)1];
    }
    if ((long)(((t == "r") || (t == "f")))) {
      return (void*)vi(bdiv(rat_num(((Liste*)a)->data[(long)1]), rat_den(((Liste*)a)->data[(long)1])));
    }
    return (void*)vi("0");
  }
  if ((long)((name == "abs"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    v = (void*)val_abs(((Liste*)a)->data[(long)1]);
    if ((long)((vtag(v) == "i"))) {
      av = (void*)babs(vpay(v));
      lav = (void*)((Liste*)av)->len;
      if ((long)((lav > 19))) {
        return (void*)((long)("g:") + (long)(big_sci(av)));
      }
      if ((long)((lav == 19))) {
        if ((long)((0 > 0))) {
          return (void*)((long)("g:") + (long)(big_sci(av)));
        }
      }
    }
    return (void*)v;
  }
  if ((long)((name == "re"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) == "c"))) {
      return (void*)cx_re(((Liste*)a)->data[(long)1]);
    }
    return (void*)((Liste*)a)->data[(long)1];
  }
  if ((long)((name == "im"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) == "c"))) {
      return (void*)cx_im(((Liste*)a)->data[(long)1]);
    }
    return (void*)vi("0");
  }
  if ((long)((name == "conj"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)cx_conj(((Liste*)a)->data[(long)1]);
  }
  if ((long)((name == "modulus"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)cx_module(((Liste*)a)->data[(long)1]);
  }
  if ((long)((name == "arg"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)cx_arg(((Liste*)a)->data[(long)1]);
  }
  if ((long)((name == "racine"))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    rt = (void*)vtag(((Liste*)a)->data[(long)1]);
    if ((long)(((rt == "i") || (rt == "g")))) {
      return (void*)irr_norm(vpay(((Liste*)a)->data[(long)1]));
    }
    if ((long)(((rt == "r") || (rt == "f")))) {
      pn = (void*)rat_num(((Liste*)a)->data[(long)1]);
      pd = (void*)rat_den(((Liste*)a)->data[(long)1]);
      if ((long)((((0 != "-") && (irr_carre(pn) == 1)) && (irr_carre(pd) == 1)))) {
        return (void*)rat_make(irr_isqrt(pn), irr_isqrt(pd));
      }
      return (void*)"i:0";
    }
    if ((long)((rt == "q"))) {
      return (void*)((Liste*)a)->data[(long)1];
    }
    return (void*)vi("0");
  }
  xz_r = (void*)prim_math_extra(name, a);
  xz_mq = (void*)NULL;
  xz_ln = (void*)((Liste*)xz_r)->len;
  if ((long)(((xz_mq == "@@") && (xz_ln > 2)))) {
    return (void*)NULL;
  }
  if ((long)(((name == "pgcd") || (name == "gcd")))) {
    if ((long)((n < 2))) {
      return (void*)vi("0");
    }
    return (void*)vi(bgcd(vpay(((Liste*)a)->data[(long)1]), vpay(((Liste*)a)->data[(long)2])));
  }
  if ((long)(((name == "ppcm") || (name == "lcm")))) {
    if ((long)((n < 2))) {
      return (void*)vi("0");
    }
    g = (void*)bgcd(vpay(((Liste*)a)->data[(long)1]), vpay(((Liste*)a)->data[(long)2]));
    if ((long)((g == "0"))) {
      return (void*)vi("0");
    }
    return (void*)vi(bdiv(bmul(vpay(((Liste*)a)->data[(long)1]), vpay(((Liste*)a)->data[(long)2])), g));
  }
  if ((long)(((name == "puissance") || (name == "pow")))) {
    if ((long)((n < 2))) {
      return (void*)vi("0");
    }
    return (void*)val_pow(((Liste*)a)->data[(long)1], ((Liste*)a)->data[(long)2]);
  }
  if ((long)(((name == "fib") || (name == "fibonacci")))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)vi(fib_big(NULL));
  }
  if ((long)(((name == "fact") || (name == "factorielle")))) {
    if ((long)((n < 1))) {
      return (void*)vi("1");
    }
    return (void*)vi(fact_big(NULL));
  }
  if ((long)(((name == "est_premier") || (name == "is_prime")))) {
    if ((long)((n < 1))) {
      return (void*)vb(0);
    }
    return (void*)vb(NULL);
  }
  if ((long)(((name == "nb_chiffres") || (name == "digits")))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)vi(NULL);
  }
  if ((long)(((name == "type") || (name == "type_de")))) {
    if ((long)((n < 1))) {
      return (void*)vs("vide");
    }
    return (void*)vs(val_type(((Liste*)a)->data[(long)1]));
  }
  if ((long)((name == "table"))) {
    return (void*)tab_empty();
  }
  if ((long)((name == "inserer"))) {
    if ((long)((n < 3))) {
      return (void*)"v:";
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) != "t"))) {
      return (void*)((Liste*)a)->data[(long)1];
    }
    return (void*)tab_set(((Liste*)a)->data[(long)1], val_str(((Liste*)a)->data[(long)2]), ((Liste*)a)->data[(long)3]);
  }
  if ((long)((name == "supprimer"))) {
    if ((long)((n < 2))) {
      return (void*)vb(0);
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) != "t"))) {
      return (void*)vb(0);
    }
    return (void*)vb(tab_has(((Liste*)a)->data[(long)1], val_str(((Liste*)a)->data[(long)2])));
  }
  if ((long)(((name == "cle_existe") || (name == "cle_presente")))) {
    if ((long)((n < 2))) {
      return (void*)vb(0);
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) != "t"))) {
      return (void*)vb(0);
    }
    return (void*)vb(tab_has(((Liste*)a)->data[(long)1], val_str(((Liste*)a)->data[(long)2])));
  }
  if ((long)(((name == "cles") || (name == "cles_table")))) {
    if ((long)((n < 1))) {
      return (void*)lst_empty();
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) != "t"))) {
      return (void*)lst_empty();
    }
    ck_n = (void*)tab_len(((Liste*)a)->data[(long)1]);
    ck_l = (void*)lst_empty();
    ck_i = (void*)0;
    while ((long)((ck_i < ck_n))) {
      ck_k = (void*)tab_cle_at(((Liste*)a)->data[(long)1], ck_i);
      if ((long)((vtag(ck_k) != "v"))) {
        ck_l = (void*)lst_append(ck_l, vs(ck_k));
      }
      ck_i = (void*)((long)(ck_i) + (long)(1));
    }
    return (void*)ck_l;
  }
  if ((long)(((name == "valeurs") || (name == "valeurs_table")))) {
    if ((long)((n < 1))) {
      return (void*)lst_empty();
    }
    if ((long)((vtag(((Liste*)a)->data[(long)1]) != "t"))) {
      return (void*)lst_empty();
    }
    cv_n = (void*)tab_len(((Liste*)a)->data[(long)1]);
    cv_l = (void*)lst_empty();
    cv_i = (void*)0;
    while ((long)((cv_i < cv_n))) {
      cv_v = (void*)tab_val_at(((Liste*)a)->data[(long)1], cv_i);
      if ((long)((vtag(cv_v) != "v"))) {
        cv_l = (void*)lst_append(cv_l, cv_v);
      }
      cv_i = (void*)((long)(cv_i) + (long)(1));
    }
    return (void*)cv_l;
  }
  if ((long)((name == "joindre"))) {
    if ((long)((n < 2))) {
      return (void*)"v:";
    }
    return (void*)lst_append(((Liste*)a)->data[(long)1], ((Liste*)a)->data[(long)2]);
  }
  if ((long)((name == "concatener"))) {
    if ((long)((n < 1))) {
      return (void*)vs("");
    }
    cc_txt = (void*)"";
    k = (void*)lst_len(((Liste*)a)->data[(long)1]);
    i = (void*)0;
    while ((long)((i < k))) {
      cc_txt = (void*)((long)(cc_txt) + (long)(vpay(lst_get(((Liste*)a)->data[(long)1], i))));
      i = (void*)((long)(i) + (long)(1));
    }
    return (void*)vs(cc_txt);
  }
  if ((long)((name == "lire_octets"))) {
    if ((long)((n < 1))) {
      return (void*)lst_empty();
    }
    p = (void*)vpay(((Liste*)a)->data[(long)1]);
    oct = (void*)NULL;
    lr = (void*)lst_empty();
    li = (void*)0;
    while ((long)((li < ((Liste*)oct)->len))) {
      lr = (void*)lst_append(lr, vi(NULL));
      li = (void*)((long)(li) + (long)(1));
    }
    return (void*)lr;
  }
  if ((long)((name == "lire_texte"))) {
    if ((long)((n < 1))) {
      return (void*)vs("");
    }
    p = (void*)vpay(((Liste*)a)->data[(long)1]);
    r = (void*)NULL;
    if ((long)(((((Liste*)r)->len == 0) && (0 != "/dev/")))) {
      NULL;
      NULL;
    }
    if ((long)((mc_trace_on == 1))) {
      if ((long)((0 == "/dev/"))) {
liste_joindre((Liste*)mc_io_unsafe, (long)1);
        mc_io_unsafe;
      } else {
liste_joindre((Liste*)mc_io_reads, (long)((long)(((long)("R") + (long)(mc_enc(p)))) + (long)(mc_enc(mc_hashes(r)))));
        mc_io_reads;
      }
    }
    return (void*)vs(r);
  }
  if ((long)((name == "ecrire_texte"))) {
    if ((long)((n < 2))) {
      return (void*)"v:";
    }
    p = (void*)vpay(((Liste*)a)->data[(long)1]);
    iod = (void*)vpay(((Liste*)a)->data[(long)2]);
    NULL;
    if ((long)(((0 != "/dev/") && (0 != iod)))) {
      NULL;
      NULL;
    }
    if ((long)((mc_trace_on == 1))) {
      if ((long)((0 == "/dev/"))) {
        if ((long)((p != "/dev/null"))) {
liste_joindre((Liste*)mc_io_unsafe, (long)1);
          mc_io_unsafe;
        }
      } else {
liste_joindre((Liste*)mc_io_writes, (long)((long)(((long)("T") + (long)(mc_enc(p)))) + (long)(mc_enc(iod))));
        mc_io_writes;
      }
    }
    return (void*)"v:";
  }
  if ((long)(((name == "ecrire_bytes") || (name == "ecrire_binaire")))) {
    if ((long)((n < 2))) {
      return (void*)"v:";
    }
    p = (void*)vpay(((Liste*)a)->data[(long)1]);
    iod = (void*)vpay(((Liste*)a)->data[(long)2]);
    if ((long)(((mc_trace_on == 1) && (p == "/dev/stdout")))) {
liste_joindre((Liste*)mc_trace_buf, (long)iod);
      mc_trace_buf;
      return (void*)"v:";
    }
    NULL;
    if ((long)(((0 != "/dev/") && (0 != iod)))) {
      NULL;
      NULL;
    }
    if ((long)((mc_trace_on == 1))) {
      if ((long)((0 == "/dev/"))) {
        if ((long)((p != "/dev/null"))) {
liste_joindre((Liste*)mc_io_unsafe, (long)1);
          mc_io_unsafe;
        }
      } else {
liste_joindre((Liste*)mc_io_writes, (long)((long)(((long)("W") + (long)(mc_enc(p)))) + (long)(mc_enc(iod))));
        mc_io_writes;
      }
    }
    return (void*)"v:";
  }
  if ((long)((name == "argument"))) {
    if ((long)((n < 1))) {
      return (void*)vs("");
    }
    ix = (void*)NULL;
    if ((long)((ix < 0))) {
      ix = (void*)NULL;
    } else {
      ix = (void*)((long)(ix) + (long)(1));
    }
    return (void*)vs(NULL);
  }
  if ((long)((name == "nb_arguments"))) {
    return (void*)vi(NULL);
  }
  if ((long)((((((name == "temps") || (name == "ms")) || (name == "time")) || (name == "duree")) || (name == "millisecondes")))) {
    ts = (void*)sc_lire_horloge_brut();
    th = (void*)NULL;
    if ((long)((th <= 0))) {
      return (void*)vi("0");
    }
    return (void*)vi(NULL);
  }
  if ((long)(((name == "graine") || (name == "graine_systeme")))) {
    if ((long)((n >= 1))) {
      NULL;
    }
    return (void*)"v:";
  }
  if ((long)((((name == "hasard") || (name == "prng")) || (name == "hasard_systeme")))) {
    if ((long)((n < 1))) {
      return (void*)vi("0");
    }
    return (void*)vi(NULL);
  }
  if ((long)((name == "quitter"))) {
    if ((long)((n >= 1))) {
      NULL;
    }
    return (void*)"v:";
  }
  if ((long)((name == "afficher_erreur"))) {
    if ((long)((n >= 1))) {
      NULL;
    }
    return (void*)"v:";
  }
  if ((long)((name == "afficher"))) {
    if ((long)((n >= 1))) {
      show(((Liste*)a)->data[(long)1]);
    }
    return (void*)"v:";
  }
  return (void*)"v:";
  return NULL;
}

void* show(void* v) {
  void* mc_trace_buf = NULL;
  void* s = NULL;
  void* mc_trace_on = NULL;
  s = (void*)val_str(v);
  if ((long)((mc_trace_on == 1))) {
liste_joindre((Liste*)mc_trace_buf, (long)((long)(s) + (long)("\\n")));
    mc_trace_buf;
    return (void*)0;
  }
  (0 > s);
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
  void* rc = NULL;
  return (void*)NULL;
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
Liste* tmp26 = liste_new(1);
tmp26->data[0] = (long)"";
  return (void*)tmp26;
  return NULL;
}

void* unpack_mem(void* p) {
Liste* tmp27 = liste_new(1);
tmp27->data[0] = (long)"";
  return (void*)tmp27;
  return NULL;
}

void* rev_enc(void* l) {
  return (void*)"";
  return NULL;
}

void* rev_dec(void* s) {
  void* cnt = NULL;
  void* len = NULL;
  void* k = NULL;
  void* r = NULL;
  void* p = NULL;
  void* i = NULL;
  void* d = NULL;
  void* n = NULL;
  void* j = NULL;
Liste* tmp28 = liste_new(1);
tmp28->data[0] = (long)"";
  r = (void*)tmp28;
  n = (void*)((Liste*)s)->len;
  i = (void*)0;
  while ((long)(((i < n) && (0 != ";")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  cnt = (void*)NULL;
  p = (void*)((long)(i) + (long)(1));
  k = (void*)0;
  while ((long)((k < cnt))) {
    j = (void*)p;
    while ((long)(((j < n) && (0 != ":")))) {
      j = (void*)((long)(j) + (long)(1));
    }
    len = (void*)NULL;
    d = (void*)((long)(j) + (long)(1));
liste_joindre((Liste*)r, (long)0);
    r;
    p = (void*)((long)(d) + (long)(len));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* rev_pousse_txt(void* pile, void* v) {
  return (void*)"";
  return NULL;
}

void* rev_depile_txt(void* pile) {
Liste* tmp29 = liste_new(1);
tmp29->data[0] = (long)"";
  return (void*)tmp29;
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
Liste* tmp30 = liste_new(1);
tmp30->data[0] = (long)"";
  return (void*)tmp30;
  return NULL;
}

void* rev_dec_etat(void* s) {
Liste* tmp31 = liste_new(1);
tmp31->data[0] = (long)"";
  return (void*)tmp31;
  return NULL;
}

void* rev_fichiers_du_snap(void* s) {
Liste* tmp32 = liste_new(1);
tmp32->data[0] = (long)"";
  return (void*)tmp32;
  return NULL;
}

void* rev_canonique_listes(void* m, void* fs, void* noms) {
  void* parts = NULL;
  void* i = NULL;
Liste* tmp33 = liste_new(1);
tmp33->data[0] = (long)"REV-ETAT-1\\n";
  parts = (void*)tmp33;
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

void* rev_snapshot_canonique(void* s, void* noms) {
  void* p = NULL;
  p = (void*)rev_parties(s);
  return (void*)rev_canonique_listes(rev_dec(((Liste*)p)->data[(long)1]), rev_dec(((Liste*)p)->data[(long)2]), noms);
  return NULL;
}

void* rev_lire_fichiers(void* noms) {
Liste* tmp34 = liste_new(1);
tmp34->data[0] = (long)"";
  return (void*)tmp34;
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
Liste* tmp35 = liste_new(1);
tmp35->data[0] = (long)"";
  return (void*)tmp35;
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
  if ((long)((((Liste*)l)->len > 1))) {
    return (void*)((Liste*)l)->data[(long)1];
  }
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
  return (void*)"";
  return NULL;
}

void* inv_est_entier(void* s) {
  return (void*)0;
  return NULL;
}

void* inv_soustraire(void* v, void* k) {
  if ((long)(((inv_tag(v) == "i") && inv_est_entier(k)))) {
    return (void*)inv_ent(((long)(0) - (long)(0)));
  }
  return (void*)v;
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
  return (void*)lst_len(l);
  return NULL;
}

void* inv_liste_corps(void* l) {
  return (void*)"";
  return NULL;
}

void* inv_liste_items(void* l) {
Liste* tmp36 = liste_new(1);
tmp36->data[0] = (long)"";
  return (void*)tmp36;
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
  return (void*)((long)(((long)(((long)("M|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ(k)));
  return NULL;
}

void* inv_code_joindre(void* ix) {
  return (void*)"";
  return NULL;
}

void* inv_code_inserer(void* ix, void* k) {
  return (void*)((long)(((long)(((long)("I|") + (long)(inv_champ(NULL)))) + (long)("|"))) + (long)(inv_champ(NULL)));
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
  return (void*)((long)(((long)(((long)("C|") + (long)(inv_champ(cond)))) + (long)("|"))) + (long)(inv_champ("")));
  return NULL;
}

void* inv_code_boucle(void* n) {
  return (void*)"";
  return NULL;
}

void* inv_lire_champ(void* s) {
  void* i = NULL;
  i = (void*)0;
  while ((long)(((i < ((Liste*)s)->len) && (0 != ":")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)(((i < ((Liste*)s)->len) && inv_est_entier(NULL)))) {
    return (void*)NULL;
  }
  return (void*)s;
  return NULL;
}

void* inv_decode(void* c) {
Liste* tmp37 = liste_new(1);
tmp37->data[0] = (long)"";
  return (void*)tmp37;
  return NULL;
}

void* inv_lire_champ_prefixe(void* s, void* p) {
  void* ln = NULL;
  void* r = NULL;
  void* i = NULL;
  void* d = NULL;
Liste* tmp38 = liste_new(1);
tmp38->data[0] = (long)"";
  r = (void*)tmp38;
  i = (void*)p;
  while ((long)(((i < ((Liste*)s)->len) && (0 != ":")))) {
    i = (void*)((long)(i) + (long)(1));
  }
  ln = (void*)0;
  if ((long)((i < ((Liste*)s)->len))) {
    ln = (void*)NULL;
  }
  d = (void*)((long)(i) + (long)(1));
liste_joindre((Liste*)r, (long)0);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
  return NULL;
}

void* inv_trace(void) {
Liste* tmp39 = liste_new(1);
tmp39->data[0] = (long)"";
  return (void*)tmp39;
  return NULL;
}

void* inv_ajouter(void* t, void* c) {
Liste* tmp40 = liste_new(1);
tmp40->data[0] = (long)"";
  return (void*)tmp40;
  return NULL;
}

void* inv_longueur(void* t) {
  return (void*)0;
  return NULL;
}

void* inv_code(void* t, void* i) {
  return (void*)((Liste*)t)->data[(long)i];
  return NULL;
}

void* inv_inverser_ordre(void* t) {
Liste* tmp41 = liste_new(1);
tmp41->data[0] = (long)"";
  return (void*)tmp41;
  return NULL;
}

void* inv_boucle(void* corps, void* n) {
Liste* tmp42 = liste_new(1);
tmp42->data[0] = (long)"";
  return (void*)tmp42;
  return NULL;
}

void* inv_si(void* cond, void* etat) {
  return (void*)"";
  return NULL;
}

void* inv_lset(void* m, void* i, void* v) {
Liste* tmp43 = liste_new(1);
tmp43->data[0] = (long)"";
  return (void*)tmp43;
  return NULL;
}

void* inv_est_dans(void* l, void* v) {
  return (void*)0;
  return NULL;
}

void* inv_appliquer_code(void* m, void* c) {
  void* a = NULL;
  void* tag = NULL;
  void* b = NULL;
  void* sep = NULL;
  void* d = NULL;
  d = (void*)inv_decode(c);
  tag = (void*)((Liste*)d)->data[(long)1];
  a = (void*)a0(((Liste*)d)->data[(long)2]);
  b = (void*)((Liste*)d)->data[(long)3];
  if ((long)((tag == "A"))) {
    return (void*)inv_lset(m, a, b);
  }
  if ((long)((tag == "P"))) {
    return (void*)inv_lset(m, a, inv_soustraire(((Liste*)m)->data[(long)a], b));
  }
  if ((long)((tag == "M"))) {
    return (void*)inv_lset(m, a, inv_additionner(((Liste*)m)->data[(long)a], b));
  }
  if ((long)((tag == "J"))) {
    return (void*)inv_lset(m, a, inv_liste_retirer_dernier(((Liste*)m)->data[(long)a]));
  }
  if ((long)((tag == "I"))) {
    return (void*)inv_lset(m, a, inv_liste_supprimer(((Liste*)m)->data[(long)a], a0(b)));
  }
  if ((long)((tag == "D"))) {
    sep = (void*)inv_position_valeur(b);
    return (void*)inv_lset(m, a, inv_liste_inserer(((Liste*)m)->data[(long)a], NULL, ((Liste*)sep)->data[(long)2]));
  }
  if ((long)((tag == "F"))) {
    NULL;
    return (void*)m;
  }
  return (void*)m;
  return NULL;
}

void* a0(void* s) {
  return (void*)0;
  return NULL;
}

void* inv_position_valeur(void* s) {
  void* i = NULL;
  void* r = NULL;
Liste* tmp44 = liste_new(1);
tmp44->data[0] = (long)"";
  r = (void*)tmp44;
  i = (void*)0;
  while ((long)(((i < ((Liste*)s)->len) && (0 != "|")))) {
    i = (void*)((long)(i) + (long)(1));
  }
liste_joindre((Liste*)r, (long)0);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
  return NULL;
}

void* inv_executer(void* m, void* t) {
Liste* tmp45 = liste_new(1);
tmp45->data[0] = (long)"";
  return (void*)tmp45;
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
  return (void*)0;
  return NULL;
}

void* inv_abs_nom(void* base, void* fi, void* nom) {
  void* g = NULL;
  g = (void*)glob_idx(nom);
  if ((long)((g > 0))) {
    return (void*)g;
  }
  return (void*)((long)(base) + (long)(find_slot(fi, nom)));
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
  void* l = NULL;
  l = (void*)rev_dec(chrono);
  if ((long)(((index < 0) || ((long)((index > ((Liste*)l)->len)) - (long)(1))))) {
    return (void*)"";
  }
  return (void*)((Liste*)l)->data[(long)((long)(index) + (long)(1))];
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
Liste* tmp46 = liste_new(1);
tmp46->data[0] = (long)"";
  return (void*)tmp46;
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
Liste* tmp47 = liste_new(1);
tmp47->data[0] = (long)"";
  return (void*)tmp47;
  return NULL;
}

void* tmp_changer_delta(void* variable, void* slot, void* delta) {
Liste* tmp48 = liste_new(1);
tmp48->data[0] = (long)"";
  return (void*)tmp48;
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
Liste* tmp49 = liste_new(1);
tmp49->data[0] = (long)"";
  return (void*)tmp49;
  return NULL;
}

void* inv_est_avant(void* chrono, void* index, void* variable, void* valeur) {
  return (void*)0;
  return NULL;
}

void* exec_fn(void* m0, void* base, void* fi) {
Liste* tmp50 = liste_new(1);
tmp50->data[0] = (long)"";
  return (void*)tmp50;
  return NULL;
}

void* calculer_purete(void) {
Liste* tmp51 = liste_new(1);
tmp51->data[0] = (long)0;
  return (void*)tmp51;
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
Liste* tmp52 = liste_new(1);
tmp52->data[0] = (long)0;
  return (void*)tmp52;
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
  void* na = NULL;
  void* pn = NULL;
  void* fn_pn = NULL;
  void* base = NULL;
  void* v = NULL;
  void* ns = NULL;
  void* j = NULL;
  void* r = NULL;
  void* fn_nslots = NULL;
  base = (void*)mem_sp(m);
  ns = (void*)((Liste*)fn_nslots)->data[(long)fi];
  pn = (void*)((Liste*)fn_pn)->data[(long)fi];
  na = (void*)((long)(((Liste*)args)->len) - (long)(1));
  j = (void*)0;
  while ((long)((j < ns))) {
    v = (void*)"v:";
    if ((long)(((j < pn) && (j < na)))) {
      v = (void*)((Liste*)args)->data[(long)((long)(j) + (long)(1))];
    }
    m = (void*)mem_set(m, ((long)(base) + (long)(j)), v);
    j = (void*)((long)(j) + (long)(1));
  }
  m = (void*)mem_set(m, 0, NULL);
  r = (void*)exec_fn(m, base, fi);
  m = (void*)mem_set(m, 0, NULL);
  return (void*)r;
  return NULL;
}

void* detecter_acc(void* fi) {
  return (void*)0;
  return NULL;
}

void* calculer_acc(void) {
Liste* tmp53 = liste_new(1);
tmp53->data[0] = (long)0;
  return (void*)tmp53;
  return NULL;
}

void* call_fn(void* m, void* name, void* args) {
Liste* tmp54 = liste_new(1);
tmp54->data[0] = (long)"";
  return (void*)tmp54;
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
  return (void*)3;
  return NULL;
}

void* vt_liste(void) {
  return (void*)0;
  return NULL;
}

void* vt_table(void) {
  return (void*)5;
  return NULL;
}

void* vt_bigz(void) {
  return (void*)6;
  return NULL;
}

void* vt_erreur(void) {
  return (void*)0;
  return NULL;
}

void* v_vide(void) {
Liste* tmp55 = liste_new(1);
tmp55->data[0] = (long)0;
  return (void*)tmp55;
  return NULL;
}

void* v_ent(void* n) {
Liste* tmp56 = liste_new(1);
tmp56->data[0] = (long)0;
  return (void*)tmp56;
  return NULL;
}

void* v_boo(void* b) {
Liste* tmp57 = liste_new(1);
tmp57->data[0] = (long)0;
  return (void*)tmp57;
  return NULL;
}

void* v_ch(void* s) {
Liste* tmp58 = liste_new(1);
tmp58->data[0] = (long)0;
  return (void*)tmp58;
  return NULL;
}

void* v_liste(void) {
Liste* tmp59 = liste_new(1);
tmp59->data[0] = (long)0;
  return (void*)tmp59;
  return NULL;
}

void* v_table(void) {
  void* r = NULL;
Liste* tmp60 = liste_new(1);
tmp60->data[0] = (long)5;
  r = (void*)tmp60;
  return (void*)r;
  return NULL;
}

void* v_bigz(void* signe, void* cnt, void* digits) {
  void* i = NULL;
  void* r = NULL;
Liste* tmp61 = liste_new(3);
tmp61->data[0] = (long)6;
tmp61->data[1] = (long)NULL;
tmp61->data[2] = (long)NULL;
  r = (void*)tmp61;
  i = (void*)1;
  while ((long)((i <= 0))) {
liste_joindre((Liste*)r, (long)((Liste*)digits)->data[(long)i]);
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* v_err(void* code) {
  void* r = NULL;
Liste* tmp62 = liste_new(2);
tmp62->data[0] = (long)7;
tmp62->data[1] = (long)NULL;
  r = (void*)tmp62;
  return (void*)r;
  return NULL;
}

void* v_tag(void* v) {
  return (void*)((Liste*)v)->data[(long)0];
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
  if ((long)((((Liste*)v)->data[(long)1] != 0))) {
    return (void*)1;
  }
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
  return (void*)0;
  return NULL;
}

void* v_big_signe(void* v) {
  return (void*)0;
  return NULL;
}

void* v_big_cnt(void* v) {
  return (void*)((Liste*)v)->data[(long)2];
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
  return (void*)((Liste*)v)->data[(long)((long)(((long)(2) + (long)(2))) * (long)(0))];
  return NULL;
}

void* bz_depuis_entier(void* n) {
Liste* tmp63 = liste_new(1);
tmp63->data[0] = (long)0;
  return (void*)tmp63;
  return NULL;
}

void* bz_vers_entier(void* v) {
  void* x = NULL;
  void* i = NULL;
  void* cnt = NULL;
  void* p = NULL;
  cnt = (void*)((Liste*)v)->data[(long)2];
  x = (void*)0;
  p = (void*)1;
  i = (void*)0;
  while ((long)((i < cnt))) {
    x = (void*)((long)(((long)(x) + (long)(((Liste*)v)->data[(long)((long)(3) + (long)(i))]))) * (long)(p));
    p = (void*)((long)(p) * (long)(10));
    i = (void*)((long)(i) + (long)(1));
  }
  if ((long)((((Liste*)v)->data[(long)1] < 0))) {
    x = (void*)((long)(0) - (long)(x));
  }
  return (void*)x;
  return NULL;
}

void* bz_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* vt_flt(void) {
  return (void*)8;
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
  return (void*)0;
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
Liste* tmp64 = liste_new(1);
tmp64->data[0] = (long)0;
  return (void*)tmp64;
  return NULL;
}

void* tv_listes_egales(void* a, void* b) {
  void* r = NULL;
  void* k = NULL;
  if ((long)((((Liste*)NULL)->len != ((Liste*)NULL)->len))) {
    return (void*)0;
  }
  r = (void*)1;
  k = (void*)0;
  while ((long)((k < ((Liste*)NULL)->len))) {
    if ((long)((((Liste*)a)->data[(long)k] != ((Liste*)b)->data[(long)k]))) {
      r = (void*)0;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tv_pgcd(void* a0, void* b0) {
  void* b = NULL;
  void* t = NULL;
  void* a = NULL;
  a = (void*)NULL;
  b = (void*)NULL;
  if ((long)((a < 0))) {
    a = (void*)((long)(0) - (long)(a));
  }
  if ((long)((b < 0))) {
    b = (void*)((long)(0) - (long)(b));
  }
  while ((long)((b != 0))) {
    t = (void*)((long)(a) % (long)(b));
    a = (void*)b;
    b = (void*)t;
  }
  if ((long)((a < 0))) {
    a = (void*)((long)(0) - (long)(a));
  }
  return (void*)a;
  return NULL;
}

void* v_flt(void* signe, void* exp, void* cnt, void* digits) {
Liste* tmp65 = liste_new(1);
tmp65->data[0] = (long)0;
  return (void*)tmp65;
  return NULL;
}

void* v_flt_ch(void* s) {
Liste* tmp66 = liste_new(1);
tmp66->data[0] = (long)0;
  return (void*)tmp66;
  return NULL;
}

void* tv_flt_depuis_entier(void* n) {
  void* cnt = NULL;
  void* k = NULL;
  void* r = NULL;
  void* x = NULL;
  void* tmp = NULL;
  void* s = NULL;
  s = (void*)1;
  x = (void*)NULL;
  if ((long)((x < 0))) {
    s = (void*)((long)(0) - (long)(1));
    x = (void*)((long)(0) - (long)(x));
  }
Liste* tmp67 = liste_new(1);
tmp67->data[0] = (long)0;
  tmp = (void*)tmp67;
  cnt = (void*)0;
  if ((long)((x == 0))) {
liste_joindre((Liste*)tmp, (long)0);
    tmp;
    cnt = (void*)1;
  }
  while ((long)((x > 0))) {
liste_joindre((Liste*)tmp, (long)((long)(x) % (long)(10)));
    tmp;
    x = (void*)((long)(x) / (long)(10));
    cnt = (void*)((long)(cnt) + (long)(1));
  }
Liste* tmp68 = liste_new(4);
tmp68->data[0] = (long)8;
tmp68->data[1] = (long)s;
tmp68->data[2] = (long)0;
tmp68->data[3] = (long)cnt;
  r = (void*)tmp68;
  k = (void*)((long)(cnt) - (long)(1));
  while ((long)((k >= 0))) {
liste_joindre((Liste*)r, (long)((Liste*)tmp)->data[(long)((long)(1) + (long)(k))]);
    r;
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* v_flt_ent(void* n) {
  return (void*)tv_flt_depuis_entier(NULL);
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
  return (void*)((Liste*)v)->data[(long)3];
  return NULL;
}

void* tv_flt_chiffre(void* v, void* k) {
  return (void*)0;
  return NULL;
}

void* tv_flt_coef(void* v) {
  void* x = NULL;
  void* k = NULL;
  x = (void*)0;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)3]))) {
    x = (void*)((long)(((long)(x) * (long)(10))) + (long)(((Liste*)v)->data[(long)((long)(4) + (long)(k))]));
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)x;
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
Liste* tmp69 = liste_new(1);
tmp69->data[0] = (long)0;
  return (void*)tmp69;
  return NULL;
}

void* tv_flt_inverser(void* d, void* cnt) {
Liste* tmp70 = liste_new(1);
tmp70->data[0] = (long)0;
  return (void*)tmp70;
  return NULL;
}

void* tv_flt_add(void* a, void* b) {
Liste* tmp71 = liste_new(1);
tmp71->data[0] = (long)0;
  return (void*)tmp71;
  return NULL;
}

void* tv_flt_mul(void* a, void* b) {
Liste* tmp72 = liste_new(1);
tmp72->data[0] = (long)0;
  return (void*)tmp72;
  return NULL;
}

void* tv_flt_texte(void* v) {
  return (void*)"";
  return NULL;
}

void* v_rat(void* n, void* d) {
Liste* tmp73 = liste_new(1);
tmp73->data[0] = (long)0;
  return (void*)tmp73;
  return NULL;
}

void* tv_rat_num(void* v) {
Liste* tmp74 = liste_new(1);
tmp74->data[0] = (long)0;
  return (void*)tmp74;
  return NULL;
}

void* tv_rat_den(void* v) {
Liste* tmp75 = liste_new(1);
tmp75->data[0] = (long)0;
  return (void*)tmp75;
  return NULL;
}

void* tv_rat_texte(void* v) {
  void* ent = NULL;
  void* ch = NULL;
  void* digits = NULL;
  void* k = NULL;
  void* peri = NULL;
  void* encours = NULL;
  void* positions = NULL;
  void* nd = NULL;
  void* rest = NULL;
  void* dc = NULL;
  void* deja = NULL;
  void* sg = NULL;
  void* n = NULL;
  void* a = NULL;
  void* dd = NULL;
  void* out = NULL;
  void* num = NULL;
  void* d = NULL;
  void* den = NULL;
  void* restes = NULL;
  void* fin = NULL;
  void* nc = NULL;
  num = (void*)tv_rat_num(NULL);
  den = (void*)tv_rat_den(NULL);
  nc = (void*)((Liste*)num)->data[(long)2];
  dc = (void*)((Liste*)den)->data[(long)2];
  if ((long)(((nc > 12) || (dc > 12)))) {
    return (void*)((long)(((long)(bz_texte(num)) + (long)("/"))) + (long)(bz_texte(den)));
  }
  n = (void*)bz_vers_entier(num);
  d = (void*)bz_vers_entier(den);
  dd = (void*)d;
  if ((long)((dd < 0))) {
    dd = (void*)((long)(0) - (long)(dd));
  }
  if ((long)((dd == 0))) {
    return (void*)"0";
  }
  if ((long)((dd == 1))) {
    return (void*)NULL;
  }
  sg = (void*)0;
  if ((long)((n < 0))) {
    sg = (void*)1;
  }
  a = (void*)n;
  if ((long)((a < 0))) {
    a = (void*)((long)(0) - (long)(a));
  }
  ent = (void*)((long)(a) / (long)(dd));
  rest = (void*)((long)(a) % (long)(dd));
  if ((long)(((sg == 1) && (rest != 0)))) {
    ent = (void*)((long)(0) - (long)(((long)(ent) + (long)(1))));
  }
  out = (void*)NULL;
Liste* tmp76 = liste_new(1);
tmp76->data[0] = (long)0;
  digits = (void*)tmp76;
  nd = (void*)0;
Liste* tmp77 = liste_new(1);
tmp77->data[0] = (long)0;
  restes = (void*)tmp77;
Liste* tmp78 = liste_new(1);
tmp78->data[0] = (long)0;
  positions = (void*)tmp78;
  peri = (void*)((long)(0) - (long)(1));
  encours = (void*)1;
  while ((long)((((rest != 0) && (nd < 200)) && (encours == 1)))) {
    deja = (void*)((long)(0) - (long)(1));
    k = (void*)0;
    while ((long)((k < nd))) {
      if ((long)((((Liste*)restes)->data[(long)((long)(1) + (long)(k))] == rest))) {
        deja = (void*)((Liste*)positions)->data[(long)((long)(1) + (long)(k))];
      }
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)((deja >= 0))) {
      peri = (void*)deja;
      encours = (void*)0;
    } else {
liste_joindre((Liste*)restes, (long)rest);
      restes;
liste_joindre((Liste*)positions, (long)nd);
      positions;
      rest = (void*)((long)(rest) * (long)(10));
      ch = (void*)((long)(rest) / (long)(dd));
      rest = (void*)((long)(rest) % (long)(dd));
liste_joindre((Liste*)digits, (long)ch);
      digits;
      nd = (void*)((long)(nd) + (long)(1));
    }
  }
  if ((long)((nd > 0))) {
    out = (void*)((long)(out) + (long)("."));
    fin = (void*)nd;
    if ((long)((peri >= 0))) {
      fin = (void*)peri;
    }
    k = (void*)0;
    while ((long)((k < fin))) {
      out = (void*)((long)(out) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    if ((long)((peri >= 0))) {
      out = (void*)((long)(out) + (long)("["));
      k = (void*)peri;
      while ((long)((k < nd))) {
        out = (void*)((long)(out) + (long)(0));
        k = (void*)((long)(k) + (long)(1));
      }
      out = (void*)((long)(out) + (long)("]"));
    }
  }
  return (void*)out;
  return NULL;
}

void* tv_rat_brut(void* v) {
  return (void*)"";
  return NULL;
}

void* tv_rat_add(void* a, void* b) {
  void* da = NULL;
  void* y = NULL;
  void* db = NULL;
  void* x = NULL;
  void* nb = NULL;
  void* na = NULL;
  na = (void*)tv_rat_num(NULL);
  da = (void*)tv_rat_den(NULL);
  nb = (void*)tv_rat_num(NULL);
  db = (void*)tv_rat_den(NULL);
  x = (void*)((long)(((long)(((long)(bz_vers_entier(na)) * (long)(bz_vers_entier(db)))) + (long)(bz_vers_entier(nb)))) * (long)(bz_vers_entier(da)));
  y = (void*)((long)(bz_vers_entier(da)) * (long)(bz_vers_entier(db)));
  return (void*)v_rat(x, y);
  return NULL;
}

void* tv_rat_mul(void* a, void* b) {
Liste* tmp79 = liste_new(1);
tmp79->data[0] = (long)0;
  return (void*)tmp79;
  return NULL;
}

void* v_cpl(void* re, void* im) {
Liste* tmp80 = liste_new(1);
tmp80->data[0] = (long)0;
  return (void*)tmp80;
  return NULL;
}

void* tv_cpl_re(void* v) {
Liste* tmp81 = liste_new(1);
tmp81->data[0] = (long)0;
  return (void*)tmp81;
  return NULL;
}

void* tv_cpl_im(void* v) {
  void* o = NULL;
  o = (void*)((long)(2) + (long)(((Liste*)v)->data[(long)1]));
  return (void*)tv_copier(NULL, ((long)(o) + (long)(1)), ((Liste*)v)->data[(long)o]);
  return NULL;
}

void* tv_cpl_conj(void* v) {
Liste* tmp82 = liste_new(1);
tmp82->data[0] = (long)0;
  return (void*)tmp82;
  return NULL;
}

void* tv_cpl_mul(void* a, void* b) {
  void* p4 = NULL;
  void* p1 = NULL;
  void* br = NULL;
  void* p3 = NULL;
  void* ar = NULL;
  void* re = NULL;
  void* im = NULL;
  void* ai = NULL;
  void* bi = NULL;
  void* p2 = NULL;
  ar = (void*)tv_cpl_re(NULL);
  ai = (void*)tv_cpl_im(NULL);
  br = (void*)tv_cpl_re(NULL);
  bi = (void*)tv_cpl_im(NULL);
  p1 = (void*)tv_flt_mul(ar, br);
  p2 = (void*)tv_flt_mul(ai, bi);
  p3 = (void*)tv_flt_mul(ar, bi);
  p4 = (void*)tv_flt_mul(ai, br);
  re = (void*)tv_flt_add(p1, tv_flt_neg(p2));
  im = (void*)tv_flt_add(p3, p4);
  return (void*)v_cpl(re, im);
  return NULL;
}

void* tv_cpl_texte(void* v) {
  void* re = NULL;
  void* im = NULL;
  void* it = NULL;
  void* rt = NULL;
  void* sg = NULL;
  re = (void*)tv_cpl_re(NULL);
  im = (void*)tv_cpl_im(NULL);
  rt = (void*)tv_flt_texte(re);
  it = (void*)tv_flt_texte(im);
  if ((long)((tv_flt_est_zero(im) == 1))) {
    return (void*)rt;
  }
  if ((long)((tv_flt_est_zero(re) == 1))) {
    if ((long)((tv_flt_egale_ent(im, 1) == 1))) {
      return (void*)"i";
    }
    if ((long)((tv_flt_egale_ent(im, ((long)(0) - (long)(1))) == 1))) {
      return (void*)"-i";
    }
    return (void*)((long)(it) + (long)("i"));
  }
  if ((long)((tv_flt_egale_ent(im, 1) == 1))) {
    return (void*)((long)(rt) + (long)("+i"));
  }
  if ((long)((tv_flt_egale_ent(im, ((long)(0) - (long)(1))) == 1))) {
    return (void*)((long)(rt) + (long)("-i"));
  }
  sg = (void*)"+";
  if ((long)((((Liste*)im)->data[(long)1] < 0))) {
    sg = (void*)"";
  }
  return (void*)((long)(((long)(((long)(rt) + (long)(sg))) + (long)(it))) + (long)("i"));
  return NULL;
}

void* tv_racine_exacte(void* n) {
  return (void*)0;
  return NULL;
}

void* v_irr(void* n) {
Liste* tmp83 = liste_new(1);
tmp83->data[0] = (long)0;
  return (void*)tmp83;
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
  return (void*)0;
  return NULL;
}

void* tv_irr_radicande(void* v) {
Liste* tmp84 = liste_new(1);
tmp84->data[0] = (long)0;
  return (void*)tmp84;
  return NULL;
}

void* tv_irr_texte(void* v) {
  return (void*)((long)("√") + (long)(bz_texte(tv_irr_radicande(NULL))));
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
  return (void*)bnorm(vpay(v));
  return NULL;
}

void* irr_norm(void* n) {
  void* r = NULL;
  void* nn = NULL;
  nn = (void*)bnorm(n);
  r = (void*)irr_isqrt(nn);
  if ((long)((bmul(r, r) == nn))) {
    return (void*)vi(r);
  }
  return (void*)((long)("q:") + (long)(nn));
  return NULL;
}

void* irr_add(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* irr_sub(void* a, void* b) {
  void* y = NULL;
  void* p = NULL;
  void* x = NULL;
  x = (void*)irr_rad(a);
  y = (void*)irr_rad(b);
  if ((long)((0 < 0))) {
    return (void*)"i:0";
  }
  p = (void*)bmul(x, y);
  if ((long)((irr_carre(p) == 0))) {
    return (void*)"i:0";
  }
  return (void*)irr_norm(bsub(badd(x, y), bmul_small(irr_isqrt(p), 2)));
  return NULL;
}

void* irr_mul(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* irr_div(void* a, void* b) {
  void* y = NULL;
  void* p = NULL;
  void* x = NULL;
  x = (void*)irr_rad(a);
  y = (void*)irr_rad(b);
  if ((long)((0 == 0))) {
    return (void*)"i:0";
  }
  p = (void*)bmul(x, y);
  if ((long)((irr_carre(p) == 1))) {
    return (void*)rat_make(irr_isqrt(p), y);
  }
  if ((long)((bmod(x, y) == "0"))) {
    return (void*)irr_norm(bdiv(x, y));
  }
  return (void*)"i:0";
  return NULL;
}

void* irr_mul_int(void* q, void* k) {
  if ((long)((0 == "-"))) {
    return (void*)"i:0";
  }
  return (void*)irr_norm(bmul(bmul(k, k), irr_rad(q)));
  return NULL;
}

void* irr_div_int(void* q, void* k) {
  return (void*)"";
  return NULL;
}

void* v_tabav(void) {
Liste* tmp85 = liste_new(1);
tmp85->data[0] = (long)0;
  return (void*)tmp85;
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
  void* o = NULL;
  o = (void*)tv_tabav_off(NULL, NULL);
  return (void*)tv_copier(NULL, ((long)(o) + (long)(1)), ((Liste*)v)->data[(long)o]);
  return NULL;
}

void* tv_tabav_val(void* v, void* k) {
Liste* tmp86 = liste_new(1);
tmp86->data[0] = (long)0;
  return (void*)tmp86;
  return NULL;
}

void* tv_tabav_ajouter(void* t, void* cle, void* val) {
Liste* tmp87 = liste_new(1);
tmp87->data[0] = (long)0;
  return (void*)tmp87;
  return NULL;
}

void* tv_tabav_inserer(void* t, void* cle, void* val) {
Liste* tmp88 = liste_new(1);
tmp88->data[0] = (long)0;
  return (void*)tmp88;
  return NULL;
}

void* tv_tabav_idx(void* t, void* cle) {
  void* cnt = NULL;
  void* j = NULL;
  cnt = (void*)((Liste*)t)->data[(long)1];
  j = (void*)0;
  while ((long)((j < cnt))) {
    if ((long)((tv_listes_egales(tv_tabav_cle(NULL, j), NULL) == 1))) {
      return (void*)tv_tabav_val(NULL, j);
    }
    j = (void*)((long)(j) + (long)(1));
  }
  return (void*)v_vide();
  return NULL;
}

void* tv_tabav_cle_existe(void* t, void* cle) {
  return (void*)0;
  return NULL;
}

void* tv_tabav_texte(void* v) {
  void* cnt = NULL;
  void* kl = NULL;
  void* s = NULL;
  void* vl = NULL;
  void* kc = NULL;
  void* rose_var_vc = NULL;
  void* o = NULL;
  void* j = NULL;
  s = (void*)"[";
  cnt = (void*)((Liste*)v)->data[(long)1];
  j = (void*)0;
  while ((long)((j < cnt))) {
    if ((long)((j > 0))) {
      s = (void*)((long)(s) + (long)(", "));
    }
    o = (void*)tv_tabav_off(NULL, j);
    kl = (void*)((Liste*)v)->data[(long)o];
    kc = (void*)tv_copier(NULL, ((long)(o) + (long)(1)), kl);
    vl = (void*)((Liste*)v)->data[(long)((long)(((long)(o) + (long)(1))) + (long)(kl))];
    // Assignation ignorée (conflit avec fonction): vc
    s = (void*)((long)(((long)(((long)(s) + (long)(tv_valeur_texte_brut(kc)))) + (long)(" => "))) + (long)(tv_valeur_texte_brut(vc)));
    j = (void*)((long)(j) + (long)(1));
  }
  s = (void*)((long)(s) + (long)("]"));
  return (void*)s;
  return NULL;
}

void* v_rope(void) {
Liste* tmp89 = liste_new(1);
tmp89->data[0] = (long)0;
  return (void*)tmp89;
  return NULL;
}

void* tv_rope_longueur(void* v) {
  return (void*)0;
  return NULL;
}

void* tv_rope_ajouter(void* v, void* s) {
Liste* tmp90 = liste_new(1);
tmp90->data[0] = (long)0;
  return (void*)tmp90;
  return NULL;
}

void* tv_rope_texte(void* v) {
  void* o = NULL;
  void* n = NULL;
  void* s = NULL;
  void* k = NULL;
  s = (void*)"";
  o = (void*)2;
  while ((long)((o < ((Liste*)NULL)->len))) {
    n = (void*)((Liste*)v)->data[(long)o];
    k = (void*)0;
    while ((long)((k < n))) {
      s = (void*)((long)(s) + (long)(0));
      k = (void*)((long)(k) + (long)(1));
    }
    o = (void*)((long)(((long)(o) + (long)(1))) + (long)(n));
  }
  return (void*)s;
  return NULL;
}

void* tv_rope_code(void* v, void* k) {
  void* n = NULL;
  void* o = NULL;
  void* rest = NULL;
  o = (void*)2;
  rest = (void*)NULL;
  while ((long)((o < ((Liste*)NULL)->len))) {
    n = (void*)((Liste*)v)->data[(long)o];
    if ((long)((rest < n))) {
      return (void*)((Liste*)v)->data[(long)((long)(((long)(o) + (long)(1))) + (long)(rest))];
    }
    rest = (void*)((long)(rest) - (long)(n));
    o = (void*)((long)(((long)(o) + (long)(1))) + (long)(n));
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* tv_rope_sous(void* v, void* deb, void* fin) {
  return (void*)"";
  return NULL;
}

void* v_lstav(void) {
Liste* tmp91 = liste_new(1);
tmp91->data[0] = (long)0;
  return (void*)tmp91;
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
Liste* tmp92 = liste_new(1);
tmp92->data[0] = (long)0;
  return (void*)tmp92;
  return NULL;
}

void* tv_lstav_ajouter(void* v, void* e) {
Liste* tmp93 = liste_new(1);
tmp93->data[0] = (long)0;
  return (void*)tmp93;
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
Liste* tmp94 = liste_new(1);
tmp94->data[0] = (long)0;
  return (void*)tmp94;
  return NULL;
}

void* o_boo(void* b) {
  void* x = NULL;
  void* r = NULL;
  x = (void*)0;
  if ((long)((0 != 0))) {
    x = (void*)1;
  }
Liste* tmp95 = liste_new(2);
tmp95->data[0] = (long)2;
tmp95->data[1] = (long)x;
  r = (void*)tmp95;
  return (void*)r;
  return NULL;
}

void* o_ch(void* s) {
  void* n = NULL;
  void* r = NULL;
  void* k = NULL;
Liste* tmp96 = liste_new(1);
tmp96->data[0] = (long)3;
  r = (void*)tmp96;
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

void* o_err(void* code) {
Liste* tmp97 = liste_new(1);
tmp97->data[0] = (long)0;
  return (void*)tmp97;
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
  return (void*)0;
  return NULL;
}

void* o_tabval(void* v, void* k) {
  return (void*)((Liste*)v)->data[(long)((long)(((long)(2) + (long)(2))) * (long)(0))];
  return NULL;
}

void* o_bzdep(void* n) {
Liste* tmp98 = liste_new(1);
tmp98->data[0] = (long)0;
  return (void*)tmp98;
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
Liste* tmp99 = liste_new(1);
tmp99->data[0] = (long)0;
  return (void*)tmp99;
  return NULL;
}

void* bz_sig(void* v) {
  return (void*)0;
  return NULL;
}

void* bz_abs(void* v) {
  void* r = NULL;
  void* cnt = NULL;
  void* k = NULL;
  cnt = (void*)((Liste*)v)->data[(long)2];
Liste* tmp100 = liste_new(3);
tmp100->data[0] = (long)6;
tmp100->data[1] = (long)0;
tmp100->data[2] = (long)cnt;
  r = (void*)tmp100;
  k = (void*)0;
  while ((long)((k < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(3) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bz_avec_signe(void* v, void* s) {
  void* r = NULL;
  void* sg = NULL;
  void* cnt = NULL;
  void* k = NULL;
  cnt = (void*)bz_sig(NULL);
  sg = (void*)NULL;
  if ((long)(((cnt == 1) && (((Liste*)v)->data[(long)3] == 0)))) {
    sg = (void*)0;
  }
Liste* tmp101 = liste_new(3);
tmp101->data[0] = (long)6;
tmp101->data[1] = (long)sg;
tmp101->data[2] = (long)cnt;
  r = (void*)tmp101;
  k = (void*)0;
  while ((long)((k < cnt))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(3) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
Liste* tmp102 = liste_new(1);
tmp102->data[0] = (long)0;
  return (void*)tmp102;
  return NULL;
}

void* bz_sub_pos(void* a, void* b) {
Liste* tmp103 = liste_new(1);
tmp103->data[0] = (long)0;
  return (void*)tmp103;
  return NULL;
}

void* bz_add(void* a, void* b) {
Liste* tmp104 = liste_new(1);
tmp104->data[0] = (long)0;
  return (void*)tmp104;
  return NULL;
}

void* bz_neg(void* a) {
Liste* tmp105 = liste_new(1);
tmp105->data[0] = (long)0;
  return (void*)tmp105;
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
Liste* tmp106 = liste_new(1);
tmp106->data[0] = (long)0;
  return (void*)tmp106;
  return NULL;
}

void* bz_mul(void* a, void* b) {
  void* sb = NULL;
  void* z = NULL;
  void* y = NULL;
  void* r = NULL;
  void* sa = NULL;
  void* neg = NULL;
  void* x = NULL;
  void* sg = NULL;
  sa = (void*)((Liste*)a)->data[(long)1];
  sb = (void*)((Liste*)b)->data[(long)1];
  x = (void*)bz_abs(NULL);
  y = (void*)bz_abs(NULL);
  r = (void*)bz_zero();
  while ((long)((bz_zeroq(y) == 0))) {
    if ((long)((bz_odd(y) == 1))) {
      r = (void*)bz_add_pos(r, x);
    }
    x = (void*)bz_add_pos(x, x);
    y = (void*)bz_div2(y);
  }
  neg = (void*)0;
  if ((long)((((sa < 0) && (sb == 0)) || ((sa == 0) && (sb < 0))))) {
    neg = (void*)1;
  }
  sg = (void*)0;
  if ((long)((neg == 1))) {
    sg = (void*)((long)(0) - (long)(1));
  }
  z = (void*)bz_avec_signe(r, sg);
  return (void*)z;
  return NULL;
}

void* bz_div_small(void* v, void* d) {
Liste* tmp107 = liste_new(1);
tmp107->data[0] = (long)0;
  return (void*)tmp107;
  return NULL;
}

void* bz_rest_small(void* v, void* d) {
  void* x = NULL;
  void* cnt = NULL;
  void* rest = NULL;
  void* k = NULL;
  cnt = (void*)bz_sig(NULL);
  rest = (void*)0;
  k = (void*)((long)(cnt) - (long)(1));
  while ((long)((k >= 0))) {
    x = (void*)((long)(((long)(rest) * (long)(10))) + (long)(((Liste*)v)->data[(long)((long)(3) + (long)(k))]));
    rest = (void*)((long)(x) % (long)(0));
    k = (void*)((long)(k) - (long)(1));
  }
  return (void*)rest;
  return NULL;
}

void* op_add(void* a, void* b) {
Liste* tmp108 = liste_new(1);
tmp108->data[0] = (long)0;
  return (void*)tmp108;
  return NULL;
}

void* op_sub(void* a, void* b) {
Liste* tmp109 = liste_new(1);
tmp109->data[0] = (long)0;
  return (void*)tmp109;
  return NULL;
}

void* bz_neg_si_besoin(void* v) {
Liste* tmp110 = liste_new(1);
tmp110->data[0] = (long)0;
  return (void*)tmp110;
  return NULL;
}

void* op_mul(void* a, void* b) {
Liste* tmp111 = liste_new(1);
tmp111->data[0] = (long)0;
  return (void*)tmp111;
  return NULL;
}

void* op_div(void* a, void* b) {
  void* qs2 = NULL;
  void* r = NULL;
  void* rest = NULL;
  void* q = NULL;
  void* tb = NULL;
  void* d = NULL;
  void* abs = NULL;
  void* qs = NULL;
  void* e = NULL;
  void* x = NULL;
  void* sg = NULL;
  void* n = NULL;
  void* neg = NULL;
  tb = (void*)((Liste*)b)->data[(long)0];
  n = (void*)0;
  if ((long)((tb == 1))) {
    n = (void*)((Liste*)b)->data[(long)1];
  }
  if ((long)((tb == 6))) {
    n = (void*)o_bzvers(NULL);
  }
  if ((long)((n == 0))) {
    e = (void*)o_err(4);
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
  q = (void*)bz_div_small(abs, d);
  rest = (void*)bz_rest_small(abs, d);
  neg = (void*)0;
  if ((long)((((((Liste*)a)->data[(long)1] < 0) && (n > 0)) || ((((Liste*)a)->data[(long)1] > 0) && (n < 0))))) {
    neg = (void*)1;
  }
  if ((long)(((neg == 1) && (rest != 0)))) {
    q = (void*)bz_add(q, o_bzdep(1));
  }
  sg = (void*)0;
  if ((long)((neg == 1))) {
    sg = (void*)((long)(0) - (long)(1));
  }
  qs = (void*)bz_avec_signe(q, sg);
  qs2 = (void*)o_bzvers(qs);
  if ((long)(((qs2 >= ((long)(0) - (long)(1000000000))) && (qs2 <= 1000000000)))) {
    r = (void*)o_ent(qs2);
    return (void*)r;
  }
  r = (void*)qs;
  return (void*)r;
  return NULL;
}

void* op_mod(void* a, void* b) {
Liste* tmp112 = liste_new(1);
tmp112->data[0] = (long)0;
  return (void*)tmp112;
  return NULL;
}

void* op_neg(void* a) {
Liste* tmp113 = liste_new(1);
tmp113->data[0] = (long)0;
  return (void*)tmp113;
  return NULL;
}

void* op_cmp(void* a, void* b) {
  return (void*)0;
  return NULL;
}

void* op_eq(void* a, void* b) {
  void* r = NULL;
  void* z = NULL;
  r = (void*)0;
  if ((long)((op_cmp(NULL, NULL) == 0))) {
    r = (void*)1;
  }
  z = (void*)o_boo(r);
  return (void*)z;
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
Liste* tmp119 = liste_new(1);
tmp119->data[0] = (long)0;
  return (void*)tmp119;
  return NULL;
}

void* op_lst_joindre(void* l, void* x) {
Liste* tmp120 = liste_new(1);
tmp120->data[0] = (long)0;
  return (void*)tmp120;
  return NULL;
}

void* op_lst_idx(void* l, void* k) {
Liste* tmp121 = liste_new(1);
tmp121->data[0] = (long)0;
  return (void*)tmp121;
  return NULL;
}

void* op_tab_inserer(void* t, void* cle, void* val) {
Liste* tmp122 = liste_new(1);
tmp122->data[0] = (long)0;
  return (void*)tmp122;
  return NULL;
}

void* op_tab_cle_existe(void* t, void* cle) {
  void* trouve = NULL;
  void* k = NULL;
  void* r = NULL;
  void* key = NULL;
  void* n = NULL;
  key = (void*)0;
  if ((long)((o_long(NULL) > 0))) {
    key = (void*)o_chcode(NULL, 0);
  }
  trouve = (void*)0;
  k = (void*)0;
  n = (void*)o_long(NULL);
  while ((long)((k < n))) {
    if ((long)((o_tabcle(NULL, k) == key))) {
      trouve = (void*)1;
    }
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)o_boo(trouve);
  return (void*)r;
  return NULL;
}

void* op_tab_idx(void* t, void* cle) {
Liste* tmp123 = liste_new(1);
tmp123->data[0] = (long)0;
  return (void*)tmp123;
  return NULL;
}

void* op_afficher(void* v) {
  return (void*)"";
  return NULL;
}

void* bi_base(void) {
  return (void*)100000000;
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
Liste* tmp124 = liste_new(1);
tmp124->data[0] = (long)0;
  return (void*)tmp124;
  return NULL;
}

void* bi_zero(void) {
Liste* tmp125 = liste_new(1);
tmp125->data[0] = (long)0;
  return (void*)tmp125;
  return NULL;
}

void* bi_un(void) {
  void* r = NULL;
Liste* tmp126 = liste_new(3);
tmp126->data[0] = (long)0;
tmp126->data[1] = (long)1;
tmp126->data[2] = (long)1;
  r = (void*)tmp126;
  return (void*)r;
  return NULL;
}

void* bi_depuis_entier(void* n) {
Liste* tmp127 = liste_new(1);
tmp127->data[0] = (long)0;
  return (void*)tmp127;
  return NULL;
}

void* bi_vers_entier(void* v) {
  return (void*)0;
  return NULL;
}

void* bi_huit_chiffres(void* x) {
  void* n = NULL;
  void* s = NULL;
  void* z = NULL;
  s = (void*)NULL;
  n = (void*)((Liste*)s)->len;
  z = (void*)"";
  while ((long)((n < 8))) {
    z = (void*)((long)(z) + (long)("0"));
    n = (void*)((long)(n) + (long)(1));
  }
  return (void*)((long)(z) + (long)(s));
  return NULL;
}

void* bi_texte(void* v) {
  void* k = NULL;
  void* s = NULL;
  void* cnt = NULL;
  void* mor = NULL;
  cnt = (void*)((Liste*)v)->data[(long)1];
Liste* tmp128 = liste_new(1);
tmp128->data[0] = (long)"";
  mor = (void*)tmp128;
  k = (void*)((long)(cnt) - (long)(2));
  while ((long)((k >= 0))) {
liste_joindre((Liste*)mor, (long)bi_huit_chiffres(((Liste*)v)->data[(long)((long)(2) + (long)(k))]));
    mor;
    k = (void*)((long)(k) - (long)(1));
  }
  s = (void*)((long)(0) + (long)(tv_join(mor)));
  if ((long)((((((Liste*)v)->data[(long)0] < 0) && (cnt == 1)) && (((Liste*)v)->data[(long)2] == 0)))) {
    return (void*)"0";
  }
  if ((long)((((Liste*)v)->data[(long)0] < 0))) {
    s = (void*)((long)("-") + (long)(s));
  }
  return (void*)s;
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
  void* n = NULL;
  void* deb = NULL;
  void* r = NULL;
  void* d = NULL;
  void* sg = NULL;
  void* tmp = NULL;
  void* fin = NULL;
  sg = (void*)0;
  deb = (void*)0;
  n = (void*)((Liste*)NULL)->len;
  if ((long)((n > 0))) {
    if ((long)((0 == 45))) {
      sg = (void*)((long)(0) - (long)(1));
      deb = (void*)1;
    }
  }
Liste* tmp129 = liste_new(1);
tmp129->data[0] = (long)0;
  tmp = (void*)tmp129;
  fin = (void*)n;
  while ((long)((fin > deb))) {
    d = (void*)((long)(fin) - (long)(8));
    if ((long)((d < deb))) {
      d = (void*)deb;
    }
liste_joindre((Liste*)tmp, (long)bi_parse_bloc(NULL));
    tmp;
    fin = (void*)d;
  }
  if ((long)((fin == deb))) {
liste_joindre((Liste*)tmp, (long)0);
    tmp;
  }
  r = (void*)bi_normalise(sg, tmp);
  return (void*)r;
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
  void* sa = NULL;
  void* sb = NULL;
  void* r = NULL;
  sa = (void*)((Liste*)a)->data[(long)0];
  sb = (void*)((Liste*)b)->data[(long)0];
  if ((long)((sa != sb))) {
    if ((long)((sa < sb))) {
      return (void*)((long)(0) - (long)(1));
    }
    return (void*)1;
  }
  r = (void*)bi_cmp_pos(NULL, NULL);
  if ((long)((sa < 0))) {
    r = (void*)((long)(0) - (long)(r));
  }
  return (void*)r;
  return NULL;
}

void* bi_abs(void* v) {
Liste* tmp130 = liste_new(1);
tmp130->data[0] = (long)0;
  return (void*)tmp130;
  return NULL;
}

void* bi_avec_signe(void* v, void* s) {
  void* sg = NULL;
  void* r = NULL;
  void* k = NULL;
  sg = (void*)NULL;
  if ((long)((bi_zeroq(NULL) == 1))) {
    sg = (void*)0;
  }
Liste* tmp131 = liste_new(2);
tmp131->data[0] = (long)sg;
tmp131->data[1] = (long)((Liste*)v)->data[(long)1];
  r = (void*)tmp131;
  k = (void*)0;
  while ((long)((k < ((Liste*)v)->data[(long)1]))) {
liste_joindre((Liste*)r, (long)((Liste*)v)->data[(long)((long)(2) + (long)(k))]);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bi_neg(void* v) {
Liste* tmp132 = liste_new(1);
tmp132->data[0] = (long)0;
  return (void*)tmp132;
  return NULL;
}

void* bi_add_pos(void* a, void* b) {
Liste* tmp133 = liste_new(1);
tmp133->data[0] = (long)0;
  return (void*)tmp133;
  return NULL;
}

void* bi_sub_pos(void* a, void* b) {
  void* emprunt = NULL;
  void* nb = NULL;
  void* k = NULL;
  void* y = NULL;
  void* r = NULL;
  void* d = NULL;
  void* x = NULL;
  void* tmp = NULL;
  void* na = NULL;
  na = (void*)((Liste*)a)->data[(long)1];
  nb = (void*)((Liste*)b)->data[(long)1];
Liste* tmp134 = liste_new(1);
tmp134->data[0] = (long)0;
  tmp = (void*)tmp134;
  emprunt = (void*)0;
  k = (void*)0;
  while ((long)((k < na))) {
    x = (void*)((Liste*)a)->data[(long)((long)(2) + (long)(k))];
    y = (void*)0;
    if ((long)((k < nb))) {
      y = (void*)((Liste*)b)->data[(long)((long)(2) + (long)(k))];
    }
    d = (void*)((long)(((long)(x) - (long)(y))) - (long)(emprunt));
    emprunt = (void*)0;
    if ((long)((d < 0))) {
      d = (void*)((long)(d) + (long)(100000000));
      emprunt = (void*)1;
    }
liste_joindre((Liste*)tmp, (long)d);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_add(void* a, void* b) {
Liste* tmp135 = liste_new(1);
tmp135->data[0] = (long)0;
  return (void*)tmp135;
  return NULL;
}

void* bi_sub(void* a, void* b) {
  void* r = NULL;
  r = (void*)bi_add(NULL, bi_neg(NULL));
  return (void*)r;
  return NULL;
}

void* bi_add_shift(void* a, void* b, void* decal) {
Liste* tmp136 = liste_new(1);
tmp136->data[0] = (long)0;
  return (void*)tmp136;
  return NULL;
}

void* bi_decale(void* a, void* decal) {
  void* tmp = NULL;
  void* r = NULL;
  void* k = NULL;
Liste* tmp137 = liste_new(1);
tmp137->data[0] = (long)0;
  tmp = (void*)tmp137;
  k = (void*)0;
  while ((long)((k < decal))) {
liste_joindre((Liste*)tmp, (long)0);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  k = (void*)0;
  while ((long)((k < ((Liste*)a)->data[(long)1]))) {
liste_joindre((Liste*)tmp, (long)((Liste*)a)->data[(long)((long)(2) + (long)(k))]);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_mul_small(void* a, void* q) {
Liste* tmp138 = liste_new(1);
tmp138->data[0] = (long)0;
  return (void*)tmp138;
  return NULL;
}

void* bi_mul_ecole(void* a, void* b) {
  void* nb = NULL;
  void* carry = NULL;
  void* k = NULL;
  void* i0 = NULL;
  void* limb = NULL;
  void* r = NULL;
  void* p = NULL;
  void* qsum = NULL;
  void* i = NULL;
  void* rsum = NULL;
  void* i1 = NULL;
  void* tmp = NULL;
  void* n = NULL;
  void* na = NULL;
  na = (void*)((Liste*)a)->data[(long)1];
  nb = (void*)((Liste*)b)->data[(long)1];
  n = (void*)((long)(na) + (long)(nb));
Liste* tmp139 = liste_new(1);
tmp139->data[0] = (long)0;
  tmp = (void*)tmp139;
  carry = (void*)0;
  k = (void*)0;
  while ((long)((k < n))) {
    i0 = (void*)0;
    if ((long)((k >= nb))) {
      i0 = (void*)((long)(((long)(k) - (long)(nb))) + (long)(1));
    }
    i1 = (void*)k;
    if ((long)((i1 >= na))) {
      i1 = (void*)((long)(na) - (long)(1));
    }
    rsum = (void*)carry;
    qsum = (void*)0;
    i = (void*)i0;
    while ((long)((i <= i1))) {
      p = (void*)((long)(((Liste*)a)->data[(long)((long)(2) + (long)(i))]) * (long)(((Liste*)b)->data[(long)((long)(((long)(2) + (long)(k))) - (long)(i))]));
      qsum = (void*)((long)(qsum) + (long)(((long)(p) / (long)(100000000))));
      rsum = (void*)((long)(rsum) + (long)(((long)(p) % (long)(100000000))));
      i = (void*)((long)(i) + (long)(1));
    }
    limb = (void*)((long)(rsum) % (long)(100000000));
    carry = (void*)((long)(qsum) + (long)(((long)(rsum) / (long)(100000000))));
liste_joindre((Liste*)tmp, (long)limb);
    tmp;
    k = (void*)((long)(k) + (long)(1));
  }
  while ((long)((carry > 0))) {
liste_joindre((Liste*)tmp, (long)((long)(carry) % (long)(100000000)));
    tmp;
    carry = (void*)((long)(carry) / (long)(100000000));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_bas(void* a, void* m) {
Liste* tmp140 = liste_new(1);
tmp140->data[0] = (long)0;
  return (void*)tmp140;
  return NULL;
}

void* bi_haut(void* a, void* m) {
Liste* tmp141 = liste_new(1);
tmp141->data[0] = (long)0;
  return (void*)tmp141;
  return NULL;
}

void* bi_mul_karatsuba(void* a, void* b) {
  void* sb = NULL;
  void* b0 = NULL;
  void* b1 = NULL;
  void* seuil = NULL;
  void* z1 = NULL;
  void* sa = NULL;
  void* z0 = NULL;
  void* acc = NULL;
  void* a1 = NULL;
  void* z2 = NULL;
  void* m = NULL;
  void* rose_var_a0 = NULL;
  void* nb = NULL;
  void* na = NULL;
  na = (void*)((Liste*)a)->data[(long)1];
  nb = (void*)((Liste*)b)->data[(long)1];
  if ((long)(((na == 1) || (nb == 1)))) {
    return (void*)bi_mul_ecole(NULL, NULL);
  }
  seuil = (void*)bi_seuil_karatsuba();
  if ((long)(((na <= seuil) && (nb <= seuil)))) {
    return (void*)bi_mul_ecole(NULL, NULL);
  }
  m = (void*)na;
  if ((long)((nb < m))) {
    m = (void*)nb;
  }
  m = (void*)((long)(((long)(m) + (long)(1))) / (long)(2));
  // Assignation ignorée (conflit avec fonction): a0
  a1 = (void*)bi_haut(NULL, m);
  b0 = (void*)bi_bas(NULL, m);
  b1 = (void*)bi_haut(NULL, m);
  z0 = (void*)bi_mul_karatsuba(a0, b0);
  z2 = (void*)bi_mul_karatsuba(a1, b1);
  sa = (void*)bi_add_pos(a0, a1);
  sb = (void*)bi_add_pos(b0, b1);
  z1 = (void*)bi_mul_karatsuba(sa, sb);
  z1 = (void*)bi_sub_pos(z1, z0);
  z1 = (void*)bi_sub_pos(z1, z2);
  acc = (void*)bi_decale(z2, ((long)(2) * (long)(m)));
  acc = (void*)bi_add_shift(acc, z1, m);
  acc = (void*)bi_add_shift(acc, z0, 0);
  return (void*)acc;
  return NULL;
}

void* bi_mul(void* a, void* b) {
Liste* tmp142 = liste_new(1);
tmp142->data[0] = (long)0;
  return (void*)tmp142;
  return NULL;
}

void* bi_tmp_rev(void* tmp) {
  void* ecart = NULL;
  void* r = NULL;
  void* k = NULL;
Liste* tmp143 = liste_new(1);
tmp143->data[0] = (long)0;
  ecart = (void*)tmp143;
  k = (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  while ((long)((k >= 1))) {
liste_joindre((Liste*)ecart, (long)((Liste*)tmp)->data[(long)k]);
    ecart;
    k = (void*)((long)(k) - (long)(1));
  }
  r = (void*)bi_normalise(0, ecart);
  return (void*)r;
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
  void* cmp = NULL;
  void* nbcor = NULL;
  void* f_norm = NULL;
  void* mv = NULL;
  void* nu = NULL;
  void* vtop = NULL;
  void* vnext = NULL;
  void* qhat = NULL;
  void* qtmp = NULL;
  void* u3 = NULL;
  void* rhat = NULL;
  void* sh = NULL;
  void* u2 = NULL;
  void* res = NULL;
  void* q = NULL;
  void* m = NULL;
  void* v = NULL;
  void* f = NULL;
  void* j = NULL;
  void* u1 = NULL;
  void* r = NULL;
  void* u = NULL;
  void* haut = NULL;
  void* cor = NULL;
  void* d = NULL;
  void* prod = NULL;
  if ((long)((bi_cmp_pos(NULL, NULL) < 0))) {
    f = (void*)bi_flat(bi_zero(), NULL);
    return (void*)f;
  }
  m = (void*)((Liste*)b)->data[(long)1];
  if ((long)((m == 1))) {
    d = (void*)((Liste*)b)->data[(long)2];
    q = (void*)bi_div_small_pos(NULL, d);
    r = (void*)bi_depuis_entier(bi_rest_small(NULL, d));
    f = (void*)bi_flat(q, r);
    return (void*)f;
  }
  f_norm = (void*)((long)(100000000) / (long)(((long)(((Liste*)b)->data[(long)((long)(((long)(2) + (long)(m))) - (long)(1))]) + (long)(1))));
  u = (void*)bi_mul_small(NULL, f_norm);
  v = (void*)bi_mul_small(NULL, f_norm);
  nu = (void*)((Liste*)u)->data[(long)1];
  mv = (void*)((Liste*)v)->data[(long)1];
Liste* tmp148 = liste_new(1);
tmp148->data[0] = (long)0;
  qtmp = (void*)tmp148;
  j = (void*)((long)(nu) - (long)(mv));
  while ((long)((j >= 0))) {
    nu = (void*)((Liste*)u)->data[(long)1];
    u1 = (void*)0;
    if ((long)((((long)(j) + (long)(mv)) < nu))) {
      u1 = (void*)((Liste*)u)->data[(long)((long)(((long)(2) + (long)(j))) + (long)(mv))];
    }
    u2 = (void*)0;
    if ((long)((((long)(((long)(j) + (long)(mv))) - (long)(1)) < nu))) {
      u2 = (void*)((Liste*)u)->data[(long)((long)(((long)(((long)(2) + (long)(j))) + (long)(mv))) - (long)(1))];
    }
    vtop = (void*)((Liste*)v)->data[(long)((long)(((long)(2) + (long)(mv))) - (long)(1))];
    haut = (void*)((long)(((long)(u1) * (long)(100000000))) + (long)(u2));
    qhat = (void*)((long)(haut) / (long)(vtop));
    rhat = (void*)((long)(haut) % (long)(vtop));
    vnext = (void*)0;
    if ((long)((mv >= 2))) {
      vnext = (void*)((Liste*)v)->data[(long)((long)(((long)(2) + (long)(mv))) - (long)(2))];
    }
    u3 = (void*)0;
    if ((long)(((((long)(((long)(j) + (long)(mv))) - (long)(2)) >= 0) && (((long)(((long)(j) + (long)(mv))) - (long)(2)) < nu)))) {
      u3 = (void*)((Liste*)u)->data[(long)((long)(((long)(((long)(2) + (long)(j))) + (long)(mv))) - (long)(2))];
    }
    cor = (void*)1;
    nbcor = (void*)0;
    while ((long)(((cor == 1) && (nbcor < 4)))) {
      cor = (void*)0;
      if ((long)((qhat >= 100000000))) {
        cor = (void*)1;
      } else {
        if ((long)(((long)(((long)((((long)(qhat) * (long)(vnext)) > 100000000)) * (long)(rhat))) + (long)(u3)))) {
          cor = (void*)1;
        }
      }
      if ((long)((cor == 1))) {
        qhat = (void*)((long)(qhat) - (long)(1));
        rhat = (void*)((long)(rhat) + (long)(vtop));
        nbcor = (void*)((long)(nbcor) + (long)(1));
      }
    }
    prod = (void*)bi_mul_small(v, qhat);
    sh = (void*)bi_decale(prod, j);
    cmp = (void*)bi_cmp_pos(u, sh);
    if ((long)((cmp < 0))) {
      qhat = (void*)((long)(qhat) - (long)(1));
      prod = (void*)bi_mul_small(v, qhat);
      sh = (void*)bi_decale(prod, j);
    }
    u = (void*)bi_sub_pos(u, sh);
liste_joindre((Liste*)qtmp, (long)qhat);
    qtmp;
    j = (void*)((long)(j) - (long)(1));
  }
  q = (void*)bi_tmp_rev(qtmp);
  r = (void*)bi_div_small_pos(u, f_norm);
  res = (void*)bi_flat(q, r);
  return (void*)res;
  return NULL;
}

void* bi_div_pos(void* a, void* b) {
Liste* tmp149 = liste_new(1);
tmp149->data[0] = (long)0;
  return (void*)tmp149;
  return NULL;
}

void* bi_mod_pos(void* a, void* b) {
Liste* tmp150 = liste_new(1);
tmp150->data[0] = (long)0;
  return (void*)tmp150;
  return NULL;
}

void* bi_div(void* a, void* b) {
Liste* tmp151 = liste_new(1);
tmp151->data[0] = (long)0;
  return (void*)tmp151;
  return NULL;
}

void* bi_mod(void* a, void* b) {
  void* dm = NULL;
  void* sg = NULL;
  void* r = NULL;
  void* res = NULL;
  dm = (void*)bi_divmod_pos(bi_abs(NULL), bi_abs(NULL));
  r = (void*)bi_flat_r(dm);
  sg = (void*)0;
  if ((long)(((((Liste*)a)->data[(long)0] != ((Liste*)b)->data[(long)0]) && (bi_zeroq(r) == 0)))) {
    r = (void*)bi_sub_pos(bi_abs(NULL), r);
  }
  if ((long)((((Liste*)b)->data[(long)0] < 0))) {
    sg = (void*)((long)(0) - (long)(1));
  }
  res = (void*)bi_avec_signe(r, sg);
  return (void*)res;
  return NULL;
}

void* bi_pow_binaire(void* a, void* e) {
Liste* tmp152 = liste_new(1);
tmp152->data[0] = (long)0;
  return (void*)tmp152;
  return NULL;
}

void* bi_tab_get(void* tab, void* d) {
Liste* tmp153 = liste_new(1);
tmp153->data[0] = (long)0;
  return (void*)tmp153;
  return NULL;
}

void* bi_tab_ajoute(void* tab, void* v) {
Liste* tmp154 = liste_new(1);
tmp154->data[0] = (long)0;
  return (void*)tmp154;
  return NULL;
}

void* bi_pow(void* a, void* e) {
Liste* tmp155 = liste_new(1);
tmp155->data[0] = (long)0;
  return (void*)tmp155;
  return NULL;
}

void* bi_gcd_euclide(void* a, void* b) {
Liste* tmp156 = liste_new(1);
tmp156->data[0] = (long)0;
  return (void*)tmp156;
  return NULL;
}

void* bi_top(void* a, void* k) {
  void* start = NULL;
  void* tmp = NULL;
  void* r = NULL;
  void* j = NULL;
  start = (void*)((long)(((Liste*)a)->data[(long)1]) - (long)(0));
  if ((long)((start < 0))) {
    start = (void*)0;
  }
Liste* tmp157 = liste_new(1);
tmp157->data[0] = (long)0;
  tmp = (void*)tmp157;
  j = (void*)start;
  while ((long)((j < ((Liste*)a)->data[(long)1]))) {
liste_joindre((Liste*)tmp, (long)((Liste*)a)->data[(long)((long)(2) + (long)(j))]);
    tmp;
    j = (void*)((long)(j) + (long)(1));
  }
  r = (void*)bi_normalise(0, tmp);
  return (void*)r;
  return NULL;
}

void* bi_comb_big(void* ca, void* a, void* cb, void* b) {
  void* r = NULL;
  void* s = NULL;
  s = (void*)bi_add(bi_mul(NULL, NULL), bi_mul(NULL, NULL));
  r = (void*)bi_abs(s);
  return (void*)r;
  return NULL;
}

void* bi_gcd(void* a, void* b) {
Liste* tmp158 = liste_new(1);
tmp158->data[0] = (long)0;
  return (void*)tmp158;
  return NULL;
}

void* cnt_limite(void* v) {
  void* r = NULL;
  r = (void*)0;
  if ((long)((((Liste*)v)->data[(long)1] > 3))) {
    r = (void*)1;
  }
  return (void*)r;
  return NULL;
}

void* gc_c_arena(void) {
  return (void*)0;
  return NULL;
}

void* gc_c_libre(void) {
  return (void*)1;
  return NULL;
}

void* gc_c_pool(void) {
  return (void*)2;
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
  return (void*)6;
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
  return (void*)10;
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
Table* tmp159 = table_new();
  return (void*)tmp159;
  return NULL;
}

void* gc_arena(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_arena()];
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
  void* queue = NULL;
  queue = (void*)((Liste*)m)->data[(long)gc_c_queue()];
  gc_set(((Liste*)m)->data[(long)gc_c_pool()], queue, index);
  gc_set(m, gc_c_queue(), ((long)(queue) + (long)(1)));
  gc_set(m, gc_c_libere(), ((long)(((Liste*)m)->data[(long)gc_c_libere()]) + (long)(1)));
  gc_set(m, gc_c_vivants(), ((long)(((Liste*)m)->data[(long)gc_c_vivants()]) + (long)(((long)(0) - (long)(1)))));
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
  gc_set(((Liste*)m)->data[(long)gc_c_arena()], index, valeur);
  return (void*)0;
  return NULL;
}

void* gc_allocs(void* m) {
  return (void*)((Liste*)m)->data[(long)gc_c_alloc()];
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
  return NULL;
}

void* gc_restores(void* m) {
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
  void* h0 = NULL;
  void* k = NULL;
  void* g = NULL;
  void* z0 = NULL;
  void* z2 = NULL;
  void* x3 = NULL;
  void* x1 = NULL;
  void* tmp = NULL;
  void* x0 = NULL;
  void* x2 = NULL;
  void* r3 = NULL;
  void* z1 = NULL;
  void* z3 = NULL;
  void* al = NULL;
  void* h1 = NULL;
  void* c = NULL;
  void* bl = NULL;
  void* tag = NULL;
  void* n = NULL;
  void* r0 = NULL;
  void* r1 = NULL;
  void* a = NULL;
  void* b = NULL;
  void* r2 = NULL;
  void* lo = NULL;
  void* nn = NULL;
  tag = (void*)((Liste*)cle)->data[(long)1];
  h0 = (void*)0;
  h1 = (void*)0;
  if ((long)((tag == 1))) {
    n = (void*)((Liste*)cle)->data[(long)2];
    lo = (void*)((long)(n) % (long)(4294967296));
    if ((long)((lo < 0))) {
      lo = (void*)((long)(lo) + (long)(4294967296));
    }
    h0 = (void*)lo;
    h1 = (void*)1;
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
    al = (void*)((long)(a) % (long)(4294967296));
    if ((long)((al < 0))) {
      al = (void*)((long)(al) + (long)(4294967296));
    }
    bl = (void*)((long)(b) % (long)(4294967296));
    if ((long)((bl < 0))) {
      bl = (void*)((long)(bl) + (long)(4294967296));
    }
    h0 = (void*)al;
    h1 = (void*)bl;
  }
  if ((long)((tag == 3))) {
    h0 = (void*)3418070365;
    h1 = (void*)2213364257;
    nn = (void*)((long)(((Liste*)cle)->len) - (long)(2));
    k = (void*)0;
    while ((long)((k < nn))) {
      h1 = (void*)t_xor32(h1, ((Liste*)cle)->data[(long)((long)(2) + (long)(k))]);
      x0 = (void*)((long)(h1) % (long)(65536));
      x1 = (void*)((long)(h1) / (long)(65536));
      x2 = (void*)((long)(h0) % (long)(65536));
      x3 = (void*)((long)(h0) / (long)(65536));
      z0 = (void*)((long)(x0) * (long)(435));
      z1 = (void*)((long)(x1) * (long)(435));
      z2 = (void*)((long)(x2) * (long)(435));
      z3 = (void*)((long)(((long)(((long)(x0) * (long)(256))) + (long)(x3))) * (long)(435));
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
      h0 = (void*)((long)(((long)(r2) + (long)(r3))) * (long)(65536));
      h1 = (void*)((long)(((long)(r0) + (long)(r1))) * (long)(65536));
      k = (void*)((long)(k) + (long)(1));
    }
  }
Liste* tmp160 = liste_new(1);
tmp160->data[0] = (long)0;
  tmp = (void*)tmp160;
  t_melange(h0, h1, tmp);
liste_joindre((Liste*)out, (long)((Liste*)tmp)->data[(long)1]);
  out;
liste_joindre((Liste*)out, (long)((Liste*)tmp)->data[(long)2]);
  out;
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
  void* b = NULL;
  void* r = NULL;
  void* l = NULL;
  void* nr = NULL;
  void* nl = NULL;
  if ((long)((prof == 64))) {
    return (void*)t_ins_chaine(nd, cl, fl, id, hh, hl, kid, vr, cle, sup);
  }
  l = (void*)0;
  r = (void*)0;
  if ((long)((id != 0))) {
    l = (void*)t_nd_lire(nd, id, 0);
    r = (void*)t_nd_lire(nd, id, 1);
  }
  b = (void*)t_bit(hh, hl, prof);
  nl = (void*)l;
  nr = (void*)r;
  if ((long)((b == 0))) {
    nl = (void*)t_ins_rec(nd, cl, fl, ((long)(prof) + (long)(1)), l, hh, hl, kid, vr, cle, sup);
  } else {
    nr = (void*)t_ins_rec(nd, cl, fl, ((long)(prof) + (long)(1)), r, hh, hl, kid, vr, cle, sup);
  }
  return (void*)t_nd_neuf(nd, nl, nr, 0, 0, ((long)(0) - (long)(1)), 0);
  return NULL;
}

void* t_idx_chaine(void* nd, void* cl, void* fl, void* id, void* hh, void* hl, void* cle, void* cnt) {
  return (void*)0;
  return NULL;
}

void* t_idx_rec(void* nd, void* cl, void* fl, void* prof, void* id, void* hh, void* hl, void* cle, void* cnt) {
  void* b = NULL;
  void* enf = NULL;
  if ((long)((id == 0))) {
    return (void*)((long)(0) - (long)(1));
  }
liste_joindre((Liste*)cnt, (long)1);
  cnt;
  if ((long)((prof == 64))) {
    return (void*)t_idx_chaine(nd, cl, fl, id, hh, hl, cle, cnt);
  }
  b = (void*)t_bit(hh, hl, prof);
  enf = (void*)t_nd_lire(nd, id, 1);
  if ((long)((b == 0))) {
    enf = (void*)t_nd_lire(nd, id, 0);
  }
  return (void*)t_idx_rec(nd, cl, fl, ((long)(prof) + (long)(1)), enf, hh, hl, cle, cnt);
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
  return (void*)2;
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
  return (void*)((Liste*)a)->data[(long)0];
  return NULL;
}

void* cr_g(void* a, void* k) {
  return (void*)((Liste*)a)->data[(long)((long)(0) + (long)(1))];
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
Liste* tmp162 = liste_new(1);
tmp162->data[0] = (long)0;
  return (void*)tmp162;
  return NULL;
}

void* cr_noeud(void* a, void* g, void* d) {
Liste* tmp163 = liste_new(1);
tmp163->data[0] = (long)0;
  return (void*)tmp163;
  return NULL;
}

void* cr_feuille(void* a, void* s) {
Liste* tmp164 = liste_new(1);
tmp164->data[0] = (long)0;
  return (void*)tmp164;
  return NULL;
}

void* cr_equilibrer(void* a, void* r) {
Liste* tmp165 = liste_new(1);
tmp165->data[0] = (long)0;
  return (void*)tmp165;
  return NULL;
}

void* cr_join(void* a, void* x, void* y) {
Liste* tmp166 = liste_new(1);
tmp166->data[0] = (long)0;
  return (void*)tmp166;
  return NULL;
}

void* cr_concat(void* a, void* x, void* y) {
  return (void*)cr_join(NULL, NULL, NULL);
  return NULL;
}

void* cr_aplatir_rec(void* a, void* k) {
Liste* tmp167 = liste_new(1);
tmp167->data[0] = (long)0;
  return (void*)tmp167;
  return NULL;
}

void* cr_aplatir(void* a) {
Liste* tmp168 = liste_new(1);
tmp168->data[0] = (long)0;
  return (void*)tmp168;
  return NULL;
}

void* cr_codes(void* a) {
Liste* tmp169 = liste_new(1);
tmp169->data[0] = (long)0;
  return (void*)tmp169;
  return NULL;
}

void* cr_collecter(void* a, void* k, void* debut, void* fin, void* pos, void* acc) {
Liste* tmp170 = liste_new(1);
tmp170->data[0] = (long)0;
  return (void*)tmp170;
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
  if ((long)((cr_longueur(NULL) != cr_longueur(NULL)))) {
    return (void*)0;
  }
  if ((long)((cr_comparer(NULL, NULL) == 0))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* rose_u_long(void* l) {
  return (void*)0;
  return NULL;
}

void* u_get(void* l, void* k) {
  return (void*)((Liste*)l)->data[(long)((long)(1) + (long)(0))];
  return NULL;
}

void* octet_brut(void* v) {
  return (void*)NULL;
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
  void* b0 = NULL;
  void* len = NULL;
  void* cp = NULL;
  void* n = NULL;
  void* j = NULL;
  n = (void*)NULL;
  if ((long)(((0 < 0) || (0 >= n)))) {
    return (void*)((long)(0) - (long)(1));
  }
  b0 = (void*)u_get(NULL, NULL);
  len = (void*)u_tete(b0);
  if ((long)((len == 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)((len == 1))) {
    return (void*)b0;
  }
  if ((long)((((long)(0) + (long)(len)) > n))) {
    return (void*)((long)(0) - (long)(1));
  }
  j = (void*)1;
  while ((long)((j < len))) {
    if ((long)((u_cont(u_get(NULL, ((long)(0) + (long)(j)))) == 0))) {
      return (void*)((long)(0) - (long)(1));
    }
    j = (void*)((long)(j) + (long)(1));
  }
  cp = (void*)0;
  if ((long)((len == 2))) {
    cp = (void*)((long)(((long)(((long)(b0) % (long)(32))) * (long)(64))) + (long)(((long)(u_get(NULL, ((long)(0) + (long)(1)))) % (long)(64))));
    if ((long)((cp < 128))) {
      return (void*)((long)(0) - (long)(1));
    }
  }
  if ((long)((len == 3))) {
    cp = (void*)((long)(((long)(((long)(((long)(((long)(b0) % (long)(16))) * (long)(4096))) + (long)(((long)(u_get(NULL, ((long)(0) + (long)(1)))) % (long)(64))))) * (long)(64))) + (long)(((long)(u_get(NULL, ((long)(0) + (long)(2)))) % (long)(64))));
    if ((long)((cp < 2048))) {
      return (void*)((long)(0) - (long)(1));
    }
  }
  if ((long)((len == 4))) {
    cp = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(b0) % (long)(8))) * (long)(262144))) + (long)(((long)(u_get(NULL, ((long)(0) + (long)(1)))) % (long)(64))))) * (long)(4096))) + (long)(((long)(u_get(NULL, ((long)(0) + (long)(2)))) % (long)(64))))) * (long)(64))) + (long)(((long)(u_get(NULL, ((long)(0) + (long)(3)))) % (long)(64))));
    if ((long)((cp < 65536))) {
      return (void*)((long)(0) - (long)(1));
    }
  }
  if ((long)(((cp >= 55296) && (cp <= 57343)))) {
    return (void*)((long)(0) - (long)(1));
  }
  if ((long)((cp > 1114111))) {
    return (void*)((long)(0) - (long)(1));
  }
  return (void*)cp;
  return NULL;
}

void* u_encode(void* cp) {
  void* r = NULL;
Liste* tmp171 = liste_new(1);
tmp171->data[0] = (long)0;
  r = (void*)tmp171;
  if ((long)(((0 < 0) || (0 > 1114111)))) {
    return (void*)r;
  }
  if ((long)((0 < 128))) {
liste_joindre((Liste*)r, (long)0);
    r;
  } else {
    if ((long)((0 < 2048))) {
liste_joindre((Liste*)r, (long)((long)(((long)(192) + (long)(0))) / (long)(64)));
      r;
liste_joindre((Liste*)r, (long)((long)(((long)(128) + (long)(0))) % (long)(64)));
      r;
    } else {
      if ((long)((0 < 65536))) {
liste_joindre((Liste*)r, (long)((long)(((long)(224) + (long)(0))) / (long)(4096)));
        r;
liste_joindre((Liste*)r, (long)((long)(((long)(128) + (long)(((long)(0) / (long)(64))))) % (long)(64)));
        r;
liste_joindre((Liste*)r, (long)((long)(((long)(128) + (long)(0))) % (long)(64)));
        r;
      } else {
liste_joindre((Liste*)r, (long)((long)(((long)(240) + (long)(0))) / (long)(262144)));
        r;
liste_joindre((Liste*)r, (long)((long)(((long)(128) + (long)(((long)(0) / (long)(4096))))) % (long)(64)));
        r;
liste_joindre((Liste*)r, (long)((long)(((long)(128) + (long)(((long)(0) / (long)(64))))) % (long)(64)));
        r;
liste_joindre((Liste*)r, (long)((long)(((long)(128) + (long)(0))) % (long)(64)));
        r;
      }
    }
  }
  return (void*)r;
  return NULL;
}

void* u_cps(void* s) {
  void* n = NULL;
  void* r = NULL;
  void* k = NULL;
Liste* tmp172 = liste_new(1);
tmp172->data[0] = (long)0;
  r = (void*)tmp172;
  n = (void*)((Liste*)NULL)->len;
  k = (void*)0;
  while ((long)((k < n))) {
liste_joindre((Liste*)r, (long)0);
    r;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* u_bytes(void* s) {
Liste* tmp173 = liste_new(1);
tmp173->data[0] = (long)0;
  return (void*)tmp173;
  return NULL;
}

void* u_points(void* bytes) {
Liste* tmp174 = liste_new(1);
tmp174->data[0] = (long)0;
  return (void*)tmp174;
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
  void* k = NULL;
  void* r = NULL;
  void* p = NULL;
  p = (void*)u_points(u_bytes(NULL));
  r = (void*)"";
  k = (void*)NULL;
  while ((long)(((k < 0) && (k < 0)))) {
    if ((long)((k >= 0))) {
      r = (void*)((long)(r) + (long)(0));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)r;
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
  return (void*)u_texte(u_points(u_encode(NULL)));
  return NULL;
}

void* u_tab(void) {
Liste* tmp175 = liste_new(1);
tmp175->data[0] = (long)0;
  return (void*)tmp175;
  return NULL;
}

void* u_dec_base(void* cp) {
  void* t = NULL;
  void* n = NULL;
  void* k = NULL;
  t = (void*)u_tab();
  k = (void*)1;
  n = (void*)((Liste*)t)->len;
  while ((long)((((long)(k) + (long)(2)) < n))) {
    if ((long)((((Liste*)t)->data[(long)k] == 0))) {
      return (void*)((Liste*)t)->data[(long)((long)(k) + (long)(1))];
    }
    k = (void*)((long)(k) + (long)(3));
  }
  return (void*)((long)(0) - (long)(1));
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
  void* a = NULL;
  void* k = NULL;
  void* b = NULL;
  void* compose = NULL;
  void* cp = NULL;
  void* cps = NULL;
  void* c = NULL;
  void* d = NULL;
  cps = (void*)u_cps(NULL);
Liste* tmp176 = liste_new(1);
tmp176->data[0] = (long)0;
  d = (void*)tmp176;
  k = (void*)0;
  while ((long)((k < 0))) {
    cp = (void*)u_get(cps, k);
    b = (void*)u_dec_base(cp);
    if ((long)((b >= 0))) {
liste_joindre((Liste*)d, (long)b);
      d;
liste_joindre((Liste*)d, (long)u_dec_mark(cp));
      d;
    } else {
liste_joindre((Liste*)d, (long)cp);
      d;
    }
    k = (void*)((long)(k) + (long)(1));
  }
Liste* tmp177 = liste_new(1);
tmp177->data[0] = (long)0;
  c = (void*)tmp177;
  k = (void*)0;
  while ((long)((k < 0))) {
    a = (void*)u_get(d, k);
    compose = (void*)0;
    if ((long)((((long)(k) + (long)(1)) < 0))) {
      cp = (void*)u_compose(a, u_get(d, ((long)(k) + (long)(1))));
      if ((long)((cp >= 0))) {
liste_joindre((Liste*)c, (long)cp);
        c;
        compose = (void*)1;
        k = (void*)((long)(k) + (long)(2));
      }
    }
    if ((long)((compose == 0))) {
liste_joindre((Liste*)c, (long)a);
      c;
      k = (void*)((long)(k) + (long)(1));
    }
  }
  return (void*)u_texte(c);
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
  return (void*)2;
  return NULL;
}

void* fx_err_type(void) {
  return (void*)0;
  return NULL;
}

void* fx_err_exec(void) {
  return (void*)4;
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
Liste* tmp178 = liste_new(1);
tmp178->data[0] = (long)0;
  return (void*)tmp178;
  return NULL;
}

void* fx_ent(void* n) {
  void* r = NULL;
Liste* tmp179 = liste_new(2);
tmp179->data[0] = (long)1;
tmp179->data[1] = (long)NULL;
  r = (void*)tmp179;
  return (void*)r;
  return NULL;
}

void* fx_boo(void* b) {
Liste* tmp180 = liste_new(1);
tmp180->data[0] = (long)0;
  return (void*)tmp180;
  return NULL;
}

void* fx_boo2(void* b) {
Liste* tmp181 = liste_new(1);
tmp181->data[0] = (long)0;
  return (void*)tmp181;
  return NULL;
}

void* fx_err(void* c) {
Liste* tmp182 = liste_new(1);
tmp182->data[0] = (long)0;
  return (void*)tmp182;
  return NULL;
}

void* fx_ch(void* s) {
Liste* tmp183 = liste_new(1);
tmp183->data[0] = (long)0;
  return (void*)tmp183;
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
  if ((long)((((Liste*)v)->data[(long)0] == 0))) {
    return (void*)1;
  }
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
  if ((long)((0 == 0))) {
    return (void*)"ecrire_bytes";
  }
  if ((long)((0 == 1))) {
    return (void*)"lire_texte";
  }
  if ((long)((0 == 2))) {
    return (void*)"temps";
  }
  if ((long)((0 == 3))) {
    return (void*)"hasard";
  }
  if ((long)((0 == 4))) {
    return (void*)"chaine";
  }
  if ((long)((0 == 5))) {
    return (void*)"graine";
  }
  if ((long)((0 == 6))) {
    return (void*)"eval_expr";
  }
  if ((long)((0 == 7))) {
    return (void*)"charger";
  }
  if ((long)((0 == 8))) {
    return (void*)"appeler0";
  }
  if ((long)((0 == 9))) {
    return (void*)"appeler1";
  }
  if ((long)((0 == 10))) {
    return (void*)"appeler2";
  }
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
  if ((long)((0 == 0))) {
    return (void*)"e";
  }
  if ((long)((0 == 1))) {
    return (void*)"c";
  }
  if ((long)((0 == 2))) {
    return (void*)"e";
  }
  if ((long)((0 == 3))) {
    return (void*)"e";
  }
  if ((long)((0 == 4))) {
    return (void*)"c";
  }
  if ((long)((0 == 5))) {
    return (void*)"v";
  }
  if ((long)((0 == 6))) {
    return (void*)"c";
  }
  if ((long)((0 == 7))) {
    return (void*)"e";
  }
  if ((long)((0 == 8))) {
    return (void*)"f";
  }
  if ((long)((0 == 9))) {
    return (void*)"f";
  }
  if ((long)((0 == 10))) {
    return (void*)"f";
  }
  return (void*)"v";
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
  return (void*)0;
  return NULL;
}

void* fx_nat_ecrire_bytes(void* a0, void* a1) {
Liste* tmp184 = liste_new(1);
tmp184->data[0] = (long)0;
  return (void*)tmp184;
  return NULL;
}

void* fx_nat_lire_texte(void* a0) {
Liste* tmp185 = liste_new(1);
tmp185->data[0] = (long)0;
  return (void*)tmp185;
  return NULL;
}

void* fx_nat_temps(void) {
Liste* tmp186 = liste_new(1);
tmp186->data[0] = (long)0;
  return (void*)tmp186;
  return NULL;
}

void* fx_nat_hasard(void* a0) {
Liste* tmp187 = liste_new(1);
tmp187->data[0] = (long)0;
  return (void*)tmp187;
  return NULL;
}

void* fx_nat_chaine(void* a0) {
  void* t = NULL;
  t = (void*)fx_tag(a0);
  if ((long)((t == 0))) {
    return (void*)fx_ch("<vide>");
  }
  if ((long)((t == 2))) {
    if ((long)((fx_boo_val(a0) == 0))) {
      return (void*)fx_ch("faux");
    }
    return (void*)fx_ch("vrai");
  }
  if ((long)((t == 3))) {
    return (void*)a0;
  }
  if ((long)((t == 1))) {
    return (void*)fx_ch(NULL);
  }
  return (void*)fx_err(fx_err_type());
  return NULL;
}

void* fx_nat_graine(void* a0) {
Liste* tmp188 = liste_new(1);
tmp188->data[0] = (long)0;
  return (void*)tmp188;
  return NULL;
}

void* fx_eval_simple(void* e) {
  return (void*)"";
  return NULL;
}

void* fx_nat_eval_expr(void* a0) {
Liste* tmp189 = liste_new(1);
tmp189->data[0] = (long)0;
  return (void*)tmp189;
  return NULL;
}

void* ffi_appeler(void* nom, void* nb, void* a0, void* a1) {
Liste* tmp190 = liste_new(1);
tmp190->data[0] = (long)0;
  return (void*)tmp190;
  return NULL;
}

void* ffi_ecrire_bytes(void* chemin, void* octets) {
Liste* tmp191 = liste_new(1);
tmp191->data[0] = (long)0;
  return (void*)tmp191;
  return NULL;
}

void* ffi_lire_texte(void* chemin) {
Liste* tmp192 = liste_new(1);
tmp192->data[0] = (long)0;
  return (void*)tmp192;
  return NULL;
}

void* ffi_temps(void) {
Liste* tmp193 = liste_new(1);
tmp193->data[0] = (long)0;
  return (void*)tmp193;
  return NULL;
}

void* ffi_hasard(void* n) {
Liste* tmp194 = liste_new(1);
tmp194->data[0] = (long)0;
  return (void*)tmp194;
  return NULL;
}

void* ffi_chaine(void* v) {
Liste* tmp195 = liste_new(1);
tmp195->data[0] = (long)0;
  return (void*)tmp195;
  return NULL;
}

void* ffi_graine(void* n) {
  return (void*)ffi_appeler("graine", 1, fx_ent(NULL), fx_vide());
  return NULL;
}

void* ffi_eval_expr(void* expr) {
Liste* tmp196 = liste_new(1);
tmp196->data[0] = (long)0;
  return (void*)tmp196;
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
  return (void*)NULL;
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
  void* s = NULL;
  s = (void*)NULL;
  if ((long)((((Liste*)s)->len > 0))) {
    return (void*)1;
  }
  return (void*)0;
  return NULL;
}

void* sc_nb_syscalls(void) {
  return (void*)6;
  return NULL;
}

void* sc_syscall_nom(void* k) {
  return (void*)"";
  return NULL;
}

void* sc_syscall_emis(void* k) {
  if ((long)((0 == 5))) {
    return (void*)0;
  }
  return (void*)1;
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
  if ((long)(((i < 0) || (i >= ((Liste*)s)->len)))) {
    return (void*)0;
  }
  return (void*)NULL;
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
  return (void*)"";
  return NULL;
}

void* rep_bsub(void* a, void* b) {
  return (void*)rep_badd(a, rep_bneg(b));
  return NULL;
}

void* rep_bmul_small(void* a, void* k) {
  void* carry = NULL;
  void* r = NULL;
  void* aa = NULL;
  void* p = NULL;
  void* i = NULL;
  void* neg = NULL;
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
    p = (void*)((long)(((long)(rep_digit_at(aa, i)) * (long)(k))) + (long)(carry));
    r = (void*)((long)(0) + (long)(r));
    carry = (void*)p;
    10;
    i = (void*)((long)(i) - (long)(1));
  }
  if ((long)(neg)) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)rep_bnorm(r);
  return NULL;
}

void* rep_bmul(void* a, void* b) {
  void* k = NULL;
  void* z = NULL;
  void* bb = NULL;
  void* r = NULL;
  void* aa = NULL;
  void* part = NULL;
  void* bn = NULL;
  void* neg = NULL;
  void* an = NULL;
  void* j = NULL;
  neg = (void*)0;
  aa = (void*)rep_babs(a);
  bb = (void*)rep_babs(b);
  an = (void*)0;
  bn = (void*)0;
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    an = (void*)1;
  }
  if ((long)(((((Liste*)b)->len > 0) && (0 == "-")))) {
    bn = (void*)1;
  }
  if ((long)((an != bn))) {
    neg = (void*)1;
  }
  r = (void*)"0";
  j = (void*)((long)(((Liste*)bb)->len) - (long)(1));
  while ((long)((j >= 0))) {
    k = (void*)rep_digit_at(bb, j);
    if ((long)((k > 0))) {
      part = (void*)rep_bmul_small(aa, k);
      z = (void*)0;
      while ((long)(((long)(((long)((z < ((Liste*)bb)->len)) - (long)(1))) - (long)(j)))) {
        part = (void*)((long)(part) + (long)("0"));
        z = (void*)((long)(z) + (long)(1));
      }
      r = (void*)rep_badd(r, part);
    }
    j = (void*)((long)(j) - (long)(1));
  }
  if ((long)((neg && (r != "0")))) {
    r = (void*)((long)("-") + (long)(r));
  }
  return (void*)rep_bnorm(r);
  return NULL;
}

void* rep_bdivmod(void* a, void* b) {
  void* rem = NULL;
  void* r = NULL;
  void* bb = NULL;
  void* aa = NULL;
  void* q = NULL;
  void* i = NULL;
  void* d = NULL;
  void* bn = NULL;
  void* rr = NULL;
  void* neg = NULL;
  void* qq = NULL;
  void* an = NULL;
Liste* tmp197 = liste_new(1);
tmp197->data[0] = (long)"";
  r = (void*)tmp197;
  aa = (void*)rep_babs(a);
  bb = (void*)rep_babs(b);
  neg = (void*)0;
  an = (void*)0;
  bn = (void*)0;
  if ((long)(((((Liste*)a)->len > 0) && (0 == "-")))) {
    an = (void*)1;
  }
  if ((long)(((((Liste*)b)->len > 0) && (0 == "-")))) {
    bn = (void*)1;
  }
  if ((long)((an != bn))) {
    neg = (void*)1;
  }
  q = (void*)"";
  rem = (void*)"0";
  i = (void*)0;
  while ((long)((i < ((Liste*)aa)->len))) {
    rem = (void*)rep_bnorm(rep_badd(rep_bmul_small(rem, 10), NULL));
    d = (void*)0;
    while ((long)((rep_bcmp(rem, bb) >= 0))) {
      rem = (void*)rep_bsub_pos(rem, bb);
      d = (void*)((long)(d) + (long)(1));
    }
    q = (void*)((long)(q) + (long)(0));
    i = (void*)((long)(i) + (long)(1));
  }
  qq = (void*)rep_bnorm(q);
  rr = (void*)rep_bnorm(rem);
  if ((long)(neg)) {
    if ((long)((rr != "0"))) {
      qq = (void*)rep_badd(qq, "1");
      rr = (void*)rep_bsub(bb, rr);
    }
    qq = (void*)rep_bneg(qq);
  }
  if ((long)(bn)) {
    rr = (void*)rep_bneg(rr);
  }
liste_joindre((Liste*)r, (long)qq);
  r;
liste_joindre((Liste*)r, (long)rr);
  r;
  return (void*)r;
  return NULL;
}

void* rep_bdiv(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_bmod(void* a, void* b) {
  void* r = NULL;
  r = (void*)rep_bdivmod(a, b);
  return (void*)((Liste*)r)->data[(long)2];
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
  void* x = NULL;
  x = (void*)rep_bnorm(n);
  if ((long)(((((Liste*)x)->len >= 2) && (0 == "--")))) {
    x = (void*)NULL;
  }
  return (void*)((long)("i:") + (long)(x));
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
  void* t = NULL;
  t = (void*)rep_vtag(v);
  if ((long)(((t == "i") || (t == "s")))) {
    return (void*)rep_vpay(v);
  }
  if ((long)((t == "b"))) {
    if ((long)((rep_vpay(v) == "1"))) {
      return (void*)"vrai";
    }
    return (void*)"faux";
  }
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
  if ((long)(((rep_vtag(a) == "s") && (rep_vtag(b) == "s")))) {
    return (void*)rep_vs(((long)(rep_vpay(a)) + (long)(rep_vpay(b))));
  }
  if ((long)((rep_vtag(a) == "s"))) {
    return (void*)rep_vs(((long)(rep_vpay(a)) + (long)(rep_val_str(b))));
  }
  if ((long)((rep_vtag(b) == "s"))) {
    return (void*)rep_vs(((long)(rep_val_str(a)) + (long)(rep_vpay(b))));
  }
  return (void*)rep_vi(rep_badd(rep_vpay(a), rep_vpay(b)));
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
  return (void*)"";
  return NULL;
}

void* rep_val_mod(void* a, void* b) {
  return (void*)rep_vi(rep_bmod(rep_vpay(a), rep_vpay(b)));
  return NULL;
}

void* rep_val_pow(void* a, void* b) {
  return (void*)"";
  return NULL;
}

void* rep_val_neg(void* a) {
  return (void*)rep_vi(rep_bneg(rep_vpay(a)));
  return NULL;
}

void* rep_call_prim(void* nom, void* a) {
  return (void*)"";
  return NULL;
}

void* rep_tokens(void* s) {
Liste* tmp198 = liste_new(1);
tmp198->data[0] = (long)"";
  return (void*)tmp198;
  return NULL;
}

void* rep_op(void* tok) {
  return (void*)"";
  return NULL;
}

void* rep_op_at(void* t, void* p) {
  if ((long)((p >= ((Liste*)t)->len))) {
    return (void*)"";
  }
  return (void*)rep_op(((Liste*)t)->data[(long)p]);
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
Liste* tmp199 = liste_new(1);
tmp199->data[0] = (long)"";
  return (void*)tmp199;
  return NULL;
}

void* rep_parse_atom(void* t, void* p, void* vars) {
  void* nom = NULL;
  void* args = NULL;
  void* val = NULL;
  void* guard = NULL;
  void* r = NULL;
  void* q = NULL;
  void* rv = NULL;
  void* rr = NULL;
  void* v = NULL;
  void* pref = NULL;
  void* tok = NULL;
Liste* tmp200 = liste_new(4);
tmp200->data[0] = (long)"";
tmp200->data[1] = (long)"u";
tmp200->data[2] = (long)"";
tmp200->data[3] = (long)NULL;
  rr = (void*)tmp200;
  if ((long)((p >= ((Liste*)t)->len))) {
    return (void*)rr;
  }
  tok = (void*)((Liste*)t)->data[(long)p];
  pref = (void*)NULL;
  v = (void*)NULL;
  if ((long)(((pref == "W") && (v == "non")))) {
    r = (void*)rep_parse_atom(t, ((long)(p) + (long)(1)), vars);
Liste* tmp201 = liste_new(4);
tmp201->data[0] = (long)"";
tmp201->data[1] = (long)"";
tmp201->data[2] = (long)rep_vb((!(rep_val_truth(((Liste*)r)->data[(long)2]))));
tmp201->data[3] = (long)((Liste*)r)->data[(long)3];
    rr = (void*)tmp201;
    return (void*)rr;
  }
  if ((long)(((pref == "O") && (v == "-")))) {
    r = (void*)rep_parse_atom(t, ((long)(p) + (long)(1)), vars);
Liste* tmp202 = liste_new(4);
tmp202->data[0] = (long)"";
tmp202->data[1] = (long)"";
tmp202->data[2] = (long)rep_val_neg(((Liste*)r)->data[(long)2]);
tmp202->data[3] = (long)((Liste*)r)->data[(long)3];
    rr = (void*)tmp202;
    return (void*)rr;
  }
  if ((long)(((pref == "O") && (v == "(")))) {
    r = (void*)rep_parse_or(t, ((long)(p) + (long)(1)), vars);
    q = (void*)NULL;
    if ((long)(((q < ((Liste*)t)->len) && (rep_op_at(t, q) == ")")))) {
      q = (void*)((long)(q) + (long)(1));
    }
Liste* tmp203 = liste_new(4);
tmp203->data[0] = (long)"";
tmp203->data[1] = (long)((Liste*)r)->data[(long)1];
tmp203->data[2] = (long)((Liste*)r)->data[(long)2];
tmp203->data[3] = (long)NULL;
    rr = (void*)tmp203;
    return (void*)rr;
  }
  if ((long)((pref == "S"))) {
Liste* tmp204 = liste_new(4);
tmp204->data[0] = (long)"";
tmp204->data[1] = (long)"";
tmp204->data[2] = (long)rep_vs(v);
tmp204->data[3] = (long)NULL;
    rr = (void*)tmp204;
    return (void*)rr;
  }
  if ((long)((pref == "N"))) {
Liste* tmp205 = liste_new(4);
tmp205->data[0] = (long)"";
tmp205->data[1] = (long)"";
tmp205->data[2] = (long)rep_vi(rep_bnorm(v));
tmp205->data[3] = (long)NULL;
    rr = (void*)tmp205;
    return (void*)rr;
  }
  if ((long)((pref == "W"))) {
    if ((long)((v == "vrai"))) {
Liste* tmp206 = liste_new(4);
tmp206->data[0] = (long)"";
tmp206->data[1] = (long)"";
tmp206->data[2] = (long)"b:1";
tmp206->data[3] = (long)NULL;
      rr = (void*)tmp206;
      return (void*)rr;
    }
    if ((long)((v == "faux"))) {
Liste* tmp207 = liste_new(4);
tmp207->data[0] = (long)"";
tmp207->data[1] = (long)"";
tmp207->data[2] = (long)"b:0";
tmp207->data[3] = (long)NULL;
      rr = (void*)tmp207;
      return (void*)rr;
    }
    if ((long)(((((long)(p) + (long)(1)) < ((Liste*)t)->len) && (rep_op_at(t, ((long)(p) + (long)(1))) == "(")))) {
Liste* tmp208 = liste_new(1);
tmp208->data[0] = (long)"";
      args = (void*)tmp208;
      q = (void*)((long)(p) + (long)(2));
      guard = (void*)0;
      while ((long)((((q < ((Liste*)t)->len) && (rep_op_at(t, q) != ")")) && (guard < 1000)))) {
        rv = (void*)rep_parse_or(t, q, vars);
liste_joindre((Liste*)args, (long)((Liste*)rv)->data[(long)2]);
        args;
        q = (void*)NULL;
        guard = (void*)((long)(guard) + (long)(1));
      }
      if ((long)((q < ((Liste*)t)->len))) {
        q = (void*)((long)(q) + (long)(1));
      }
Liste* tmp209 = liste_new(4);
tmp209->data[0] = (long)"";
tmp209->data[1] = (long)"";
tmp209->data[2] = (long)rep_call_prim(v, args);
tmp209->data[3] = (long)NULL;
      rr = (void*)tmp209;
      return (void*)rr;
    }
    nom = (void*)v;
    if ((long)(((((Liste*)nom)->len > 0) && (0 == "$")))) {
      nom = (void*)NULL;
    }
    val = (void*)rep_var_get(vars, nom);
    if ((long)((((Liste*)val)->len == 0))) {
Liste* tmp210 = liste_new(4);
tmp210->data[0] = (long)"";
tmp210->data[1] = (long)"u";
tmp210->data[2] = (long)"";
tmp210->data[3] = (long)NULL;
      rr = (void*)tmp210;
      return (void*)rr;
    }
Liste* tmp211 = liste_new(4);
tmp211->data[0] = (long)"";
tmp211->data[1] = (long)"";
tmp211->data[2] = (long)val;
tmp211->data[3] = (long)NULL;
    rr = (void*)tmp211;
    return (void*)rr;
  }
  return (void*)rr;
  return NULL;
}

void* rep_parse_postfix(void* t, void* p, void* vars) {
  void* r = NULL;
  void* q = NULL;
  void* rr = NULL;
  void* val = NULL;
  r = (void*)rep_parse_atom(t, p, vars);
  q = (void*)NULL;
  val = (void*)((Liste*)r)->data[(long)2];
  while ((long)((((q < ((Liste*)t)->len) && (rep_op_at(t, q) == "!")) && (((Liste*)r)->data[(long)1] != "u")))) {
    val = (void*)rep_vi(rep_fact_big(NULL));
    q = (void*)((long)(q) + (long)(1));
  }
Liste* tmp212 = liste_new(4);
tmp212->data[0] = (long)"";
tmp212->data[1] = (long)((Liste*)r)->data[(long)1];
tmp212->data[2] = (long)val;
tmp212->data[3] = (long)NULL;
  rr = (void*)tmp212;
  return (void*)rr;
  return NULL;
}

void* rep_parse_pow(void* t, void* p, void* vars) {
Liste* tmp213 = liste_new(1);
tmp213->data[0] = (long)"";
  return (void*)tmp213;
  return NULL;
}

void* rep_parse_mul(void* t, void* p, void* vars) {
Liste* tmp214 = liste_new(1);
tmp214->data[0] = (long)"";
  return (void*)tmp214;
  return NULL;
}

void* rep_parse_add(void* t, void* p, void* vars) {
Liste* tmp215 = liste_new(1);
tmp215->data[0] = (long)"";
  return (void*)tmp215;
  return NULL;
}

void* rep_parse_cmp(void* t, void* p, void* vars) {
  void* r = NULL;
  void* res = NULL;
  void* q = NULL;
  void* op = NULL;
  void* c = NULL;
  void* d = NULL;
  void* fin = NULL;
  r = (void*)rep_parse_add(t, p, vars);
  q = (void*)NULL;
  fin = (void*)0;
  while ((long)((fin == 0))) {
    op = (void*)rep_op_at(t, q);
    if ((long)((rep_prec(op) != 3))) {
      fin = (void*)1;
    } else {
      d = (void*)rep_parse_add(t, ((long)(q) + (long)(1)), vars);
      c = (void*)rep_val_cmp(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      res = (void*)0;
      if ((long)((op == "=="))) {
        res = (void*)rep_val_eq(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2]);
      }
      if ((long)((op == "!="))) {
        res = (void*)(!(rep_val_eq(((Liste*)r)->data[(long)2], ((Liste*)d)->data[(long)2])));
      }
      if ((long)((op == "<"))) {
        res = (void*)(c < 0);
      }
      if ((long)((op == "<="))) {
        res = (void*)(c <= 0);
      }
      if ((long)((op == ">"))) {
        res = (void*)(c > 0);
      }
      if ((long)((op == ">="))) {
        res = (void*)(c >= 0);
      }
Liste* tmp216 = liste_new(4);
tmp216->data[0] = (long)"";
tmp216->data[1] = (long)((Liste*)d)->data[(long)1];
tmp216->data[2] = (long)rep_vb(res);
tmp216->data[3] = (long)((Liste*)d)->data[(long)3];
      r = (void*)tmp216;
      q = (void*)NULL;
    }
  }
  return (void*)r;
  return NULL;
}

void* rep_parse_and(void* t, void* p, void* vars) {
Liste* tmp217 = liste_new(1);
tmp217->data[0] = (long)"";
  return (void*)tmp217;
  return NULL;
}

void* rep_parse_or(void* t, void* p, void* vars) {
  void* r = NULL;
  void* q = NULL;
  void* d = NULL;
  r = (void*)rep_parse_and(t, p, vars);
  q = (void*)NULL;
  while ((long)((rep_op_at(t, q) == "ou"))) {
    d = (void*)rep_parse_and(t, ((long)(q) + (long)(1)), vars);
Liste* tmp218 = liste_new(4);
tmp218->data[0] = (long)"";
tmp218->data[1] = (long)((Liste*)d)->data[(long)1];
tmp218->data[2] = (long)rep_vb((rep_val_truth(((Liste*)r)->data[(long)2]) || rep_val_truth(((Liste*)d)->data[(long)2])));
tmp218->data[3] = (long)((Liste*)d)->data[(long)3];
    r = (void*)tmp218;
    q = (void*)NULL;
  }
  return (void*)r;
  return NULL;
}

void* rep_eval(void* expr, void* vars) {
  void* toks = NULL;
  void* r = NULL;
  toks = (void*)rep_tokens(expr);
  if ((long)((((Liste*)toks)->len <= 1))) {
    return (void*)"";
  }
  r = (void*)rep_parse_or(toks, 1, vars);
  if ((long)((((Liste*)r)->data[(long)1] == "u"))) {
    return (void*)"";
  }
  return (void*)((Liste*)r)->data[(long)2];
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
Liste* tmp219 = liste_new(1);
tmp219->data[0] = (long)"";
  return (void*)tmp219;
  return NULL;
}

void* rep_def_name(void* ligne) {
  return (void*)"";
  return NULL;
}

void* rep_cmd(void* ligne) {
Liste* tmp220 = liste_new(1);
tmp220->data[0] = (long)"";
  return (void*)tmp220;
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
  return (void*)"Rose 0.1.99 — langage de programmation en français (maths exactes, exécution interprétée, AOT, compilation autonome)\\nUsage :\\n  rose methode [prog.rose]       menu en français : choisissez COMMENT exécuter votre programme\\n  rose help <commande>           explication détaillée et un exemple pour une commande\\n\\n  rose prog.rose [args…]         exécute votre programme (mode accéléré habituel)\\n  rose run prog.rose [args…]     idem, avec le mot « run » ; interpréteur et accélération\\n  rose jit prog.rose [args…]     Choix explicite : accélère les boucles après un court échauffement\\n  rose interprete prog.rose      Choix explicite : démarre tout de suite, sans accélération\\n  rose comp prog.rose [-o sortie]   exécutable autonome prêt à l'emploi (moteur et source réunis) ; suffixe .exe ajouté sur Windows\\n  rose comp-nu prog.rose [-o sortie.bin]   VRAIE compilation machine : binaire NU (ni ELF ni PE, pas un exécutable autonome)\\n  rose aot prog.rose [-o sortie] binaire natif le plus rapide, compilé à l'avance ; refuse les programmes trop complexes\\n  rose transpile prog.rose --cible js|py|c|wasm [-o sortie]   traduit en JavaScript, Python, C ou WASM ; ne lance rien\\n  rose bc prog.rose [-o sortie]   écrit un fichier de bytecode .rosebc ; ne l'exécute pas\\n  rose rvm fichier.rosebc [classe] [methode] [args…]   exécute un .rosebc dans la machine virtuelle Rose\\n\\nAutres commandes :\\n  rose latex prog.rose              formule LaTeX du programme entier\\n  rose latex prog.rose --apercu     idem, rendu VISIBLE (Unicode, sans LaTeX)\\n  rose latex prog.rose --lignes     seulement les lignes marquées %% (LaTeX brut)\\n  rose latex prog.rose --lignes --apercu   les lignes %% en rendu visible\\n  rose tokens prog.rose             liste les jetons (oracle : ligne:colonne type texte)\\n  rose ast prog.rose                arbre syntaxique (oracle, S-expressions)\\n  rose rir prog.rose                représentation intermédiaire (RIR)\\n  rose verif prog.rose              vérifie le programme (oracle : « vérifié » ou message)\\n  rose llvm prog.rose [-o sortie]   génère du code C ; ne lance pas le programme\\n  rose link objet.o [-o sortie]     lie un objet natif en exécutable\\n  rose info                         état du moteur\\n  rose console [fichier.rose]       console interactive (REPL) — :help, :methode, :more [N] (30 chiffres de plus)\\n  rose repl [fichier.rose]          identique\\n  rose debug-lenteur [-n N] [prog.rose]   OÙ VA LE TEMPS ? lancement, analyse, exécution\n  rose etapes EXPRESSION            détaille les étapes d'une EXPRESSION (exact / formel)\\n  rose wasm lib.wasm                fonctions exportées d'un module WebAssembly\\n  rose update [--dry-run]           installe/met à jour Rose (C0 : dry-run uniquement)\\n  rose install [--dry-run]          installation minimale (C0 : dry-run uniquement)\\n  rose assoc [--user|--system] [--lang fr|en]   associer .rose à rose.exe (Windows)\\n  rose assoc --remove [--user|--system]         retirer l'association .rose\\n  rose assoc --dry-run                          afficher les commandes d'association sans les appliquer\\nNote : `rose comp prog.rose` suffit pour 99 % des usages (exécutable autonome). Les autres commandes sont des options avancées.\\n";
  return NULL;
}

void* cli_info(void) {
  return (void*)"rose 0.1.99\\n  langage           : Rose — langage de programmation en français\\n  architecture      : native (selon la cible de compilation)\\n  maths exactes     : entiers illimités, rationnels, flottants, irrationnels (√n), complexes (a+bi)\\n  exécution         : interpréteur intégré (résultats exacts identiques)\\n  compilation       : exécutable autonome (`rose comp`), binaire machine NU (`rose comp-nu`), AOT optionnel\\n";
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
  return (void*)"";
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
  return (void*)"";
  return NULL;
}

void* cli_aide_aot(void) {
  return (void*)"rose aot prog.rose [-o sortie]\\n\\nCe que ça fait : fabrique un binaire natif compilé à l'avance. C'est le\\nplus rapide au lancement : rien n'est traduit au moment de l'exécution.\\n\\nLimite : Rose refuse explicitement si votre programme ne peut pas être\\ntraduit en natif, et ne produit alors aucun fichier. Dans ce cas, utilisez\\n« rose comp » (exécutable autonome). « orc » est un autre nom pour la même\\nchose.\\n\\nExemple :\\n  rose aot exemples/bonjour.rose -o bonjour-rapide";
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
  void* b = NULL;
  void* j = NULL;
  b = (void*)mc_base(p);
  j = (void*)((long)(((Liste*)b)->len) - (long)(1));
  while ((long)(((j >= 0) && (0 != 46)))) {
    j = (void*)((long)(j) - (long)(1));
  }
  if ((long)((j < 0))) {
    return (void*)b;
  }
  return (void*)NULL;
  return NULL;
}

void* mc_dossier(void* p) {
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
  return (void*)((long)(0) + (long)("/"));
  return NULL;
}

void* mc_const_rir(void* rir) {
  void* r = NULL;
  void* p = NULL;
  void* q = NULL;
  void* m = NULL;
  void* n = NULL;
  void* fin = NULL;
  void* mot = NULL;
  mot = (void*)"afficher_abstrait entier ";
  n = (void*)((Liste*)rir)->len;
  m = (void*)((Liste*)mot)->len;
  p = (void*)0;
  r = (void*)"";
  while ((long)((((long)(p) + (long)(m)) <= n))) {
    if ((long)((0 == mot))) {
      q = (void*)((long)(p) + (long)(m));
      fin = (void*)q;
      while ((long)((((fin < n) && (0 >= 48)) && (0 <= 57)))) {
        fin = (void*)((long)(fin) + (long)(1));
      }
      r = (void*)NULL;
    }
    p = (void*)((long)(p) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* sw_octet(void* v) {
  return (void*)octet_brut(((long)(v) % (long)(256)));
  return NULL;
}

void* sw_u16le(void* v) {
  return (void*)((long)(sw_octet(((long)(v) % (long)(256)))) + (long)(sw_octet(((long)(0) % (long)(256)))));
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
  void* b = NULL;
  void* out = NULL;
  void* u = NULL;
  void* neg = NULL;
  neg = (void*)0;
  u = (void*)v;
  if ((long)((v < 0))) {
    neg = (void*)1;
    u = (void*)((long)(((long)(0) - (long)(v))) - (long)(1));
  }
  out = (void*)"";
  while ((long)((u >= 64))) {
    b = (void*)((long)(u) % (long)(128));
    u = (void*)NULL;
    if ((long)((neg == 1))) {
      b = (void*)((long)(127) - (long)(b));
    }
    out = (void*)((long)(out) + (long)(sw_octet(((long)(b) + (long)(128)))));
  }
  b = (void*)u;
  if ((long)((neg == 1))) {
    b = (void*)((long)(127) - (long)(b));
  }
  out = (void*)((long)(out) + (long)(sw_octet(b)));
  return (void*)out;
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
  return (void*)"";
  return NULL;
}

void* sw_i32c(void* v) {
  return (void*)((long)(sw_octet(65)) + (long)(sw_sleb(v)));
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
  return (void*)((long)(sw_octet(16)) + (long)(sw_uleb(i)));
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
  return (void*)3;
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
Liste* tmp221 = liste_new(1);
tmp221->data[0] = (long)"";
  return (void*)tmp221;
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
  void* nom = NULL;
  void* prim = NULL;
  void* bv = NULL;
  void* q = NULL;
  void* op = NULL;
  void* v = NULL;
  void* opc = NULL;
  void* nb = NULL;
  void* tok = NULL;
  void* mem = NULL;
  void* r = NULL;
  void* head = NULL;
  void* r1 = NULL;
  void* b = NULL;
  void* pos = NULL;
  void* r2 = NULL;
  void* sl = NULL;
  tok = (void*)((Liste*)t)->data[(long)p];
  q = (void*)((long)(p) + (long)(1));
  b = (void*)"";
  nb = (void*)0;
  mem = (void*)0;
  if ((long)((tok == "("))) {
    head = (void*)((Liste*)t)->data[(long)q];
    q = (void*)((long)(q) + (long)(1));
    if ((long)((head == "bin"))) {
      op = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      opc = (void*)sw_opbin(op);
      if ((long)((opc < 0))) {
        sw_refus(((long)("bin ") + (long)(op)));
      }
      r1 = (void*)sw_expr(t, q, base, res, noms);
      q = (void*)NULL;
      b = (void*)((long)(b) + (long)(((Liste*)r1)->data[(long)1]));
      nb = (void*)((long)(nb) + (long)(0));
      mem = (void*)((long)(mem) + (long)(0));
      r2 = (void*)sw_expr(t, q, base, res, noms);
      q = (void*)NULL;
      b = (void*)((long)(b) + (long)(((Liste*)r2)->data[(long)1]));
      nb = (void*)((long)(nb) + (long)(0));
      mem = (void*)((long)(mem) + (long)(0));
      b = (void*)((long)(b) + (long)(sw_octet(opc)));
      nb = (void*)((long)(nb) + (long)(1));
    }
    if ((long)((head == "n"))) {
      v = (void*)sw_entier(((Liste*)t)->data[(long)q]);
      q = (void*)((long)(q) + (long)(1));
      b = (void*)sw_i64c(v);
      nb = (void*)((Liste*)b)->len;
    }
    if ((long)((head == "v"))) {
      nom = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      sl = (void*)sw_slot_de(nom, noms);
      if ((long)((sl < 0))) {
        sw_refus(((long)("variable inconnue : ") + (long)(nom)));
      }
      b = (void*)sw_lget(((long)(sl) + (long)(base)));
      nb = (void*)((Liste*)b)->len;
    }
    if ((long)(((head == "lst") || (head == "lstvide")))) {
      b = (void*)((long)(sw_i64c(0)) + (long)(sw_call(sw_fi_lst_new())));
      nb = (void*)((Liste*)b)->len;
      mem = (void*)1;
      if ((long)((head == "lst"))) {
        while ((long)(((q < ((Liste*)t)->len) && (((Liste*)t)->data[(long)q] != ")")))) {
          r = (void*)sw_expr(t, q, base, res, noms);
          q = (void*)NULL;
          b = (void*)((long)(((long)(b) + (long)(((Liste*)r)->data[(long)1]))) + (long)(sw_call(sw_fi_lst_append())));
          nb = (void*)((long)(((long)(nb) + (long)(0))) + (long)(2));
          mem = (void*)((long)(mem) + (long)(0));
        }
      } else {
        if ((long)(((q < ((Liste*)t)->len) && (((Liste*)t)->data[(long)q] != ")")))) {
          q = (void*)((long)(q) + (long)(1));
        }
      }
    }
    if ((long)((head == "idx"))) {
      r1 = (void*)sw_expr(t, q, base, res, noms);
      q = (void*)NULL;
      r2 = (void*)sw_expr(t, q, base, res, noms);
      q = (void*)NULL;
      b = (void*)((long)(((long)(((Liste*)r1)->data[(long)1]) + (long)(((Liste*)r2)->data[(long)1]))) + (long)(sw_call(sw_fi_lst_get())));
      nb = (void*)((long)(((long)(0) + (long)(0))) + (long)(2));
      mem = (void*)((long)(((long)(1) + (long)(0))) + (long)(0));
    }
    if ((long)((head == "app"))) {
      prim = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      if ((long)((prim == "longueur"))) {
        r1 = (void*)sw_expr(t, q, base, res, noms);
        q = (void*)NULL;
        b = (void*)((long)(((Liste*)r1)->data[(long)1]) + (long)(sw_call(sw_fi_lst_len())));
        nb = (void*)((long)(0) + (long)(2));
        mem = (void*)((long)(1) + (long)(0));
      }
      if ((long)((prim == "joindre"))) {
        r1 = (void*)sw_expr(t, q, base, res, noms);
        q = (void*)NULL;
        r2 = (void*)sw_expr(t, q, base, res, noms);
        q = (void*)NULL;
        b = (void*)((long)(((long)(((Liste*)r1)->data[(long)1]) + (long)(((Liste*)r2)->data[(long)1]))) + (long)(sw_call(sw_fi_lst_append())));
        nb = (void*)((long)(((long)(0) + (long)(0))) + (long)(2));
        mem = (void*)((long)(((long)(1) + (long)(0))) + (long)(0));
      }
      if ((long)(((prim != "longueur") && (prim != "joindre")))) {
        sw_refus(((long)("app ") + (long)(prim)));
      }
    }
    if ((long)((head == "b"))) {
      bv = (void*)((Liste*)t)->data[(long)q];
      q = (void*)((long)(q) + (long)(1));
      if ((long)(((bv == "vraie") || (bv == "vrai")))) {
        b = (void*)sw_i64c(1);
        nb = (void*)((Liste*)b)->len;
      }
      if ((long)((bv == "faux"))) {
        b = (void*)sw_i64c(0);
        nb = (void*)((Liste*)b)->len;
      }
      if ((long)((((bv != "vraie") && (bv != "vrai")) && (bv != "faux")))) {
        sw_refus(((long)("b ") + (long)(bv)));
      }
    }
    if ((long)(((((((((head != "bin") && (head != "n")) && (head != "v")) && (head != "lst")) && (head != "lstvide")) && (head != "idx")) && (head != "app")) && (head != "b")))) {
      sw_refus(head);
    }
    if ((long)((q < ((Liste*)t)->len))) {
      if ((long)((((Liste*)t)->data[(long)q] == ")"))) {
        q = (void*)((long)(q) + (long)(1));
      }
    }
  } else {
    if ((long)((((tok == "entier") || (tok == "f")) || (tok == "n")))) {
      v = (void*)sw_entier(((Liste*)t)->data[(long)q]);
      q = (void*)((long)(q) + (long)(1));
      b = (void*)sw_i64c(v);
      nb = (void*)((Liste*)b)->len;
    }
    if ((long)((tok == "slot"))) {
      sl = (void*)NULL;
      q = (void*)((long)(q) + (long)(1));
      b = (void*)sw_lget(((long)(sl) + (long)(base)));
      nb = (void*)((Liste*)b)->len;
    }
    if ((long)(((tok == "booleen") || (tok == "vrai")))) {
      b = (void*)sw_i64c(1);
      nb = (void*)((Liste*)b)->len;
    }
    if ((long)((tok == "faux"))) {
      b = (void*)sw_i64c(0);
      nb = (void*)((Liste*)b)->len;
    }
    if ((long)((((((((tok != "entier") && (tok != "f")) && (tok != "n")) && (tok != "slot")) && (tok != "booleen")) && (tok != "vrai")) && (tok != "faux")))) {
      sw_refus(((long)("jeton ") + (long)(tok)));
    }
  }
  pos = (void*)NULL;
  while ((long)((((Liste*)pos)->len < 6))) {
    pos = (void*)((long)("0") + (long)(pos));
  }
Liste* tmp222 = liste_new(1);
tmp222->data[0] = (long)pos;
  r = (void*)tmp222;
liste_joindre((Liste*)r, (long)b);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
liste_joindre((Liste*)r, (long)0);
  r;
  return (void*)r;
  return NULL;
}

void* sw_reste(void* ligne, void* mot) {
  return (void*)"";
  return NULL;
}

void* sw_alloc_locaux(void) {
  return (void*)((long)(((long)(sw_octet(1)) + (long)(sw_octet(1)))) + (long)(sw_octet(126)));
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
  return (void*)sw_octet(0);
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
  void* c = NULL;
  c = (void*)sw_verif_liste();
  c = (void*)((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_lget(0)))) + (long)(sw_wrap()))) + (long)(sw_ld64(8)))) + (long)(sw_octet(84)));
  c = (void*)((long)(c) + (long)(sw_octet(69)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_octet(4)))) + (long)(sw_octet(64)))) + (long)(sw_octet(0)))) + (long)(sw_octet(11)));
  c = (void*)((long)(((long)(((long)(c) + (long)(sw_lget(0)))) + (long)(sw_wrap()))) + (long)(sw_ld64(24)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(1)))) + (long)(sw_i64c(8)))) + (long)(sw_octet(126)))) + (long)(sw_octet(124)));
  c = (void*)((long)(((long)(c) + (long)(sw_wrap()))) + (long)(sw_ld64(0)));
  return (void*)c;
  return NULL;
}

void* sw_lst_append_locaux(void) {
  return (void*)"";
  return NULL;
}

void* sw_lst_append_code(void) {
  void* c = NULL;
  c = (void*)sw_verif_liste();
  c = (void*)((long)(((long)(c) + (long)(sw_lget(0)))) + (long)(sw_lset(2)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(2)))) + (long)(sw_wrap()))) + (long)(sw_ld64(8)))) + (long)(sw_lset(3)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(2)))) + (long)(sw_wrap()))) + (long)(sw_ld64(16)))) + (long)(sw_lset(4)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(2)))) + (long)(sw_wrap()))) + (long)(sw_ld64(24)))) + (long)(sw_lset(5)));
  c = (void*)((long)(((long)(((long)(c) + (long)(sw_lget(3)))) + (long)(sw_lget(4)))) + (long)(sw_octet(89)));
  c = (void*)((long)(((long)(c) + (long)(sw_octet(4)))) + (long)(sw_octet(64)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(4)))) + (long)(sw_i64c(2)))) + (long)(sw_octet(126)))) + (long)(sw_lset(6)));
  c = (void*)((long)(((long)(c) + (long)(sw_lget(6)))) + (long)(sw_octet(80)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_octet(4)))) + (long)(sw_octet(64)))) + (long)(sw_i64c(8)))) + (long)(sw_lset(6)))) + (long)(sw_octet(11)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(6)))) + (long)(sw_i64c(8)))) + (long)(sw_octet(126)))) + (long)(sw_call(sw_fi_alloc())))) + (long)(sw_lset(7)));
  c = (void*)((long)(((long)(c) + (long)(sw_i64c(0)))) + (long)(sw_lset(8)));
  c = (void*)((long)(((long)(c) + (long)(sw_octet(2)))) + (long)(sw_octet(64)));
  c = (void*)((long)(((long)(c) + (long)(sw_octet(3)))) + (long)(sw_octet(64)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(8)))) + (long)(sw_lget(3)))) + (long)(sw_octet(89)))) + (long)(sw_octet(13)))) + (long)(sw_uleb(1)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(7)))) + (long)(sw_lget(8)))) + (long)(sw_i64c(8)))) + (long)(sw_octet(126)))) + (long)(sw_octet(124)))) + (long)(sw_wrap()));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(5)))) + (long)(sw_lget(8)))) + (long)(sw_i64c(8)))) + (long)(sw_octet(126)))) + (long)(sw_octet(124)))) + (long)(sw_wrap()))) + (long)(sw_ld64(0)));
  c = (void*)((long)(c) + (long)(sw_st64(0)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(8)))) + (long)(sw_i64c(1)))) + (long)(sw_octet(124)))) + (long)(sw_lset(8)));
  c = (void*)((long)(((long)(c) + (long)(sw_octet(12)))) + (long)(sw_uleb(0)));
  c = (void*)((long)(c) + (long)(sw_octet(11)));
  c = (void*)((long)(c) + (long)(sw_octet(11)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(2)))) + (long)(sw_wrap()))) + (long)(sw_lget(7)))) + (long)(sw_st64(24)));
  c = (void*)((long)(((long)(((long)(((long)(c) + (long)(sw_lget(2)))) + (long)(sw_wrap()))) + (long)(sw_lget(6)))) + (long)(sw_st64(16)));
  c = (void*)((long)(((long)(c) + (long)(sw_lget(7)))) + (long)(sw_lset(5)));
  c = (void*)((long)(c) + (long)(sw_octet(11)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(5)))) + (long)(sw_lget(3)))) + (long)(sw_i64c(8)))) + (long)(sw_octet(126)))) + (long)(sw_octet(124)))) + (long)(sw_wrap()))) + (long)(sw_lget(1)))) + (long)(sw_st64(0)));
  c = (void*)((long)(((long)(((long)(((long)(((long)(((long)(c) + (long)(sw_lget(2)))) + (long)(sw_wrap()))) + (long)(sw_lget(3)))) + (long)(sw_i64c(1)))) + (long)(sw_octet(124)))) + (long)(sw_st64(8)));
  c = (void*)((long)(c) + (long)(sw_lget(0)));
  return (void*)c;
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
  return (void*)sw_section(5, ((long)(((long)(sw_uleb(1)) + (long)(sw_octet(0)))) + (long)(sw_uleb(256))));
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
  return (void*)"";
  return NULL;
}

void* sb_chaine(void* s) {
  return (void*)"";
  return NULL;
}

void* sb_bool(void* b) {
  if ((long)((b == 0))) {
    return (void*)sb_octet(0);
  }
  return (void*)sb_octet(1);
  return NULL;
}

void* sb_tokens(void* s) {
Liste* tmp223 = liste_new(1);
tmp223->data[0] = (long)"";
  return (void*)tmp223;
  return NULL;
}

void* sb_lignes(void* s) {
Liste* tmp224 = liste_new(1);
tmp224->data[0] = (long)"";
  return (void*)tmp224;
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
Liste* tmp225 = liste_new(1);
tmp225->data[0] = (long)"";
  return (void*)tmp225;
  return NULL;
}

void* sb_expr(void* t, void* p, void* ll, void* ligne, void* ty, void* neg) {
  return (void*)"";
  return NULL;
}

void* sb_prend_desc(void* d, void* ligne, void* ty) {
  void* k = NULL;
  void* n = NULL;
  void* pipe = NULL;
  n = (void*)((Liste*)d)->len;
  pipe = (void*)0;
  k = (void*)0;
  while ((long)((k < n))) {
    if ((long)((0 == "|"))) {
      pipe = (void*)((long)(pipe) + (long)(1));
    }
    k = (void*)((long)(k) + (long)(1));
  }
  if ((long)((pipe >= 2))) {
    return (void*)d;
  }
  return (void*)((long)(((long)(((long)(0) + (long)("|"))) + (long)(0))) + (long)("|0"));
  return NULL;
}

void* sb_ligne_de_instr(void* ll, void* debut, void* fin, void* num) {
  return (void*)0;
  return NULL;
}

void* sb_est_op(void* k) {
  if ((long)((((((((((k == "affect") || (k == "expr")) || (k == "afficher")) || (k == "afficher_abstrait")) || (k == "retour")) || (k == "retour_abstrait")) || (k == "saut")) || (k == "saut_si_faux")) || (k == "saut_si_faux_abstrait")))) {
    return (void*)1;
  }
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
  return (void*)0;
  return NULL;
}

void* sb_instrs(void* ll, void* ops0, void* debut, void* fin, void* noms, void* desc, void* base) {
  return (void*)"";
  return NULL;
}

void* sb_kind(void* l) {
  void* t = NULL;
  t = (void*)sb_tokens(l);
  if ((long)((((Liste*)t)->len > 1))) {
    return (void*)((Liste*)t)->data[(long)1];
  }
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
Liste* tmp226 = liste_new(1);
tmp226->data[0] = (long)"";
  return (void*)tmp226;
  return NULL;
}

void* g5_lay_v(void* k) {
  void* g5_lay = NULL;
  void* n = NULL;
  n = (void*)((Liste*)g5_lay)->len;
  return (void*)((Liste*)g5_lay)->data[(long)((long)(((long)(n) - (long)(4))) + (long)(k))];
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
  return (void*)((long)(((long)(((long)(((long)(((long)(2332033024) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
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
  return (void*)0;
  return NULL;
}

void* g4_entier_ou_zero(void* s) {
  return (void*)0;
  return NULL;
}

void* g4_lignes(void* s) {
Liste* tmp227 = liste_new(1);
tmp227->data[0] = (long)"";
  return (void*)tmp227;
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
  void* next = NULL;
  void* base = NULL;
  void* i = NULL;
  void* n = NULL;
  n = (void*)((Liste*)parts)->len;
  base = (void*)((long)(n) - (long)(attendu));
  if ((long)((attendu < 1))) {
    return (void*)"";
  }
  while ((long)((attendu > 1))) {
Liste* tmp228 = liste_new(1);
tmp228->data[0] = (long)"";
    next = (void*)tmp228;
    i = (void*)base;
    while ((long)((((long)(i) + (long)(1)) < n))) {
liste_joindre((Liste*)next, (long)((long)(((Liste*)parts)->data[(long)i]) + (long)(((Liste*)parts)->data[(long)((long)(i) + (long)(1))])));
      next;
      i = (void*)((long)(i) + (long)(2));
    }
    if ((long)((i < n))) {
liste_joindre((Liste*)next, (long)((Liste*)parts)->data[(long)i]);
      next;
    }
    parts = (void*)next;
    attendu = (void*)NULL;
    n = (void*)((Liste*)parts)->len;
    base = (void*)((long)(n) - (long)(attendu));
  }
  return (void*)((Liste*)parts)->data[(long)base];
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
  return (void*)0;
  return NULL;
}

void* g5_cible(void* f, void* tok) {
  void* g5_endlbl = NULL;
  void* g5_fnop = NULL;
  void* c = NULL;
  void* g5_oplbl = NULL;
  void* g5_fop = NULL;
  c = (void*)g4_entier_ou_zero(tok);
  if ((long)((c >= ((Liste*)g5_fnop)->data[(long)f]))) {
    return (void*)((Liste*)g5_endlbl)->data[(long)f];
  }
  return (void*)((Liste*)g5_oplbl)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(c))];
  return NULL;
}

void* g5_op_slot(void* op, void* f, void* sl) {
  void* t = NULL;
  void* j = NULL;
  t = (void*)g5_tokens(op);
  j = (void*)0;
  while ((long)((j < ((Liste*)t)->len))) {
    if ((long)(((((Liste*)t)->data[(long)j] == "slot") && (((long)(j) + (long)(1)) < ((Liste*)t)->len)))) {
      if ((long)((g4_entier_ou_zero(((Liste*)t)->data[(long)((long)(j) + (long)(1))]) == sl))) {
        return (void*)1;
      }
    }
    if ((long)(((((Liste*)t)->data[(long)j] == "v") && (((long)(j) + (long)(1)) < ((Liste*)t)->len)))) {
      if ((long)((g5_slot_of(f, ((Liste*)t)->data[(long)((long)(j) + (long)(1))]) == sl))) {
        return (void*)1;
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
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
  void* na = NULL;
  void* mdep = NULL;
  void* k = NULL;
  void* nsl = NULL;
  void* dep = NULL;
  void* t = NULL;
  void* g5_ops = NULL;
  void* larg = NULL;
  void* p = NULL;
  void* g5_fnop = NULL;
  void* g5_fnslot = NULL;
  void* g5_lay = NULL;
  void* g5_fparam = NULL;
  void* g5_fop = NULL;
  void* j = NULL;
  nsl = (void*)((Liste*)g5_fnslot)->data[(long)f];
  if ((long)((nsl < 1))) {
    nsl = (void*)1;
  }
  if ((long)((((Liste*)g5_fparam)->data[(long)f] > nsl))) {
    nsl = (void*)((Liste*)g5_fparam)->data[(long)f];
  }
  larg = (void*)0;
  mdep = (void*)0;
  k = (void*)0;
  while ((long)((k < ((Liste*)g5_fnop)->data[(long)f]))) {
    t = (void*)g5_tokens(((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(k))]);
    dep = (void*)0;
    j = (void*)0;
    while ((long)((j < ((Liste*)t)->len))) {
      if ((long)((((Liste*)t)->data[(long)j] == "("))) {
        dep = (void*)((long)(dep) + (long)(1));
        if ((long)((dep > mdep))) {
          mdep = (void*)dep;
        }
      } else {
        if ((long)((((Liste*)t)->data[(long)j] == ")"))) {
          dep = (void*)((long)(dep) - (long)(1));
        }
      }
      if ((long)((((((Liste*)t)->data[(long)j] == "app") || (((Liste*)t)->data[(long)j] == "appel_rir")) || (((Liste*)t)->data[(long)j] == "appel")))) {
        p = (void*)((long)(j) + (long)(2));
        na = (void*)0;
        while ((long)(((p < ((Liste*)t)->len) && (((Liste*)t)->data[(long)p] != ")")))) {
          na = (void*)((long)(na) + (long)(1));
          p = (void*)((long)(p) + (long)(g5_atom_len(t, p)));
        }
        if ((long)((na > larg))) {
          larg = (void*)na;
        }
      }
      j = (void*)((long)(j) + (long)(1));
    }
    k = (void*)((long)(k) + (long)(1));
  }
liste_joindre((Liste*)g5_lay, (long)nsl);
  g5_lay;
liste_joindre((Liste*)g5_lay, (long)((long)(larg) + (long)(4)));
  g5_lay;
liste_joindre((Liste*)g5_lay, (long)((long)(((long)(((long)(((long)(8) + (long)(larg))) + (long)(12))) + (long)(8))) + (long)(4)));
  g5_lay;
liste_joindre((Liste*)g5_lay, (long)((long)(mdep) + (long)(1)));
  g5_lay;
  return (void*)0;
  return NULL;
}

void* g5_compile_fonction(void* f, void* principal, void* printl, void* exitl) {
  void* g5_flbl = NULL;
  void* g5_err = NULL;
  void* g5_endlbl = NULL;
  void* g5_ops = NULL;
  void* p = NULL;
  void* g5_run_aot = NULL;
  void* g5_fnop = NULL;
  void* suiv = NULL;
  void* i = NULL;
  void* g5_fparam = NULL;
  void* g5_fop = NULL;
  void* g5_aot_cap = NULL;
  void* g5_oplbl = NULL;
  g5_layout(f);
  g5_mark(((Liste*)g5_flbl)->data[(long)f]);
  if ((long)((f == principal))) {
    g5_emit(ldroff(10, 31, 0));
    g5_emit(addi(11, 31, 8));
    g5_load(9, 1610612752);
    g5_emit(stroff(10, 9, 0));
    g5_emit(stroff(11, 9, 8));
  }
  g5_emit_subsp(g5_framesize(f));
  g5_emit(stroff(30, 31, 0));
  if ((long)((f == principal))) {
    g5_load(9, 1610612736);
    g5_load(8, 1610645504);
    g5_emit(stroff(8, 9, 0));
    if ((long)((g5_run_aot == 1))) {
      g5_emit(stroff(31, 8, 0));
      g5_load(10, ((long)(g5_aot_cap) + (long)(8)));
      g5_emit(addr(10, 8, 10));
      g5_emit(stroff(10, 9, 0));
    }
  }
  p = (void*)0;
  while ((long)(((p < ((Liste*)g5_fparam)->data[(long)f]) && (p < 30)))) {
    g5_emit(stroff(p, 31, g5_slotoff(p)));
    p = (void*)((long)(p) + (long)(1));
  }
  while ((long)((p < ((Liste*)g5_fparam)->data[(long)f]))) {
    g5_load(15, ((long)(((long)(1610621952) + (long)(8))) * (long)(((long)(p) - (long)(30)))));
    g5_emit(ldroff(1, 15, 0));
    g5_emit(stroff(1, 31, g5_slotoff(p)));
    p = (void*)((long)(p) + (long)(1));
  }
  i = (void*)0;
  while ((long)((i < ((Liste*)g5_fnop)->data[(long)f]))) {
    suiv = (void*)g5_essai_boucle(f, i, principal, printl, exitl);
    if ((long)((suiv < 0))) {
      g5_mark(((Liste*)g5_oplbl)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(i))]);
      g5_op(((Liste*)g5_ops)->data[(long)((long)(((Liste*)g5_fop)->data[(long)f]) + (long)(i))], f, principal, printl, exitl);
      if ((long)((((Liste*)g5_err)->len > 0))) {
        return (void*)((long)(0) - (long)(1));
      }
      i = (void*)((long)(i) + (long)(1));
    } else {
      i = (void*)suiv;
    }
  }
  g5_mark(((Liste*)g5_endlbl)->data[(long)f]);
  if ((long)((f == principal))) {
    g5_branch(1, exitl);
  } else {
    g5_emit(ldroff(30, 31, 0));
    g5_emit_addsp(g5_framesize(f));
    g5_emit(RET_I());
  }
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
Liste* tmp229 = liste_new(1);
tmp229->data[0] = (long)0;
  return (void*)tmp229;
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
  return (void*)0;
  return NULL;
}

void* g5_emit_bigpromote(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 3));
  g5_branch(100, ((long)(lbl) + (long)(5)));
  g5_emit(g5_asr3(3, 0));
  g5_emit(movz(6, 0));
  g5_emit(cmpi(3, 0));
  g5_branch(111, ((long)(lbl) + (long)(1)));
  g5_branch(0, ((long)(lbl) + (long)(2)));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(movz(6, 1));
  g5_emit(subr(3, 31, 3));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_load(7, 1610633216);
  g5_emit(movz(8, 0));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_load(2, 1000000000);
  g5_emit(udivr(9, 3, 2));
  g5_emit(msubr(10, 9, 2, 3));
  g5_emit(stroff(10, 7, 0));
  g5_emit(addi(7, 7, 8));
  g5_emit(addi(8, 8, 1));
  g5_emit(orrr(3, 31, 9));
  g5_emit(cmpi(3, 0));
  g5_branch(101, ((long)(lbl) + (long)(3)));
  g5_emit(movz(0, 8));
  g5_emit(mulr(0, 8, 0));
  g5_emit(addi(0, 0, 24));
  g5_alloc_inline();
  g5_emit(movz(2, 3));
  g5_emit(stroff(2, 0, 0));
  g5_emit(stroff(6, 0, 8));
  g5_emit(stroff(8, 0, 16));
  g5_load(2, 1610633216);
  g5_emit(addi(3, 0, 24));
  g5_emit(orrr(9, 31, 8));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(cmpi(9, 0));
  g5_branch(100, ((long)(lbl) + (long)(5)));
  g5_emit(ldroff(10, 2, 0));
  g5_emit(stroff(10, 3, 0));
  g5_emit(addi(2, 2, 8));
  g5_emit(addi(3, 3, 8));
  g5_emit(subi(9, 9, 1));
  g5_branch(0, ((long)(lbl) + (long)(4)));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(g5_tag1(0, 0));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_bigmul(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_chbig(void* lbl) {
  void* lpadend = NULL;
  void* lalloc = NULL;
  void* lzeroend = NULL;
  void* lstripend = NULL;
  void* lpad = NULL;
  void* lsign = NULL;
  void* lfin2 = NULL;
  void* lzero = NULL;
  void* lfin = NULL;
  void* lstrip = NULL;
  void* ldigend = NULL;
  void* lall = NULL;
  void* ldig = NULL;
  g5_mark(lbl);
  lall = (void*)g5_next(1);
  lalloc = (void*)g5_next(2);
  lzero = (void*)g5_next(3);
  lzeroend = (void*)g5_next(4);
  ldig = (void*)g5_next(5);
  ldigend = (void*)g5_next(6);
  lpad = (void*)g5_next(7);
  lpadend = (void*)g5_next(8);
  lstrip = (void*)g5_next(9);
  lstripend = (void*)g5_next(10);
  lsign = (void*)g5_next(11);
  lfin = (void*)g5_next(12);
  lfin2 = (void*)g5_next(13);
  g5_emit(g5_masktag(9, 0));
  g5_emit(ldroff(10, 9, 8));
  g5_emit(ldroff(11, 9, 16));
  g5_mark(lzero);
  g5_emit(cmpi(11, 1));
  g5_branch(110, lzeroend);
  g5_emit(ldroff(2, 9, 24));
  g5_emit(cmpi(2, 0));
  g5_branch(101, lzeroend);
  g5_emit(movz(0, 17));
  g5_alloc_inline();
  g5_emit(movz(2, 1));
  g5_emit(stroff(2, 0, 0));
  g5_emit(movz(2, 1));
  g5_emit(stroff(2, 0, 8));
  g5_emit(movz(2, 48));
  g5_emit(strbio(2, 0, 16));
  g5_emit(g5_tag1(0, 0));
  g5_emit(RET_I());
  g5_mark(lzeroend);
  g5_mark(lall);
  g5_emit(movz(2, 9));
  g5_emit(mulr(0, 11, 2));
  g5_emit(addi(0, 0, 17));
  g5_alloc_inline();
  g5_emit(orrr(12, 31, 0));
  g5_emit(movz(2, 9));
  g5_emit(mulr(2, 11, 2));
  g5_emit(addr(13, 12, 2));
  g5_emit(addi(13, 13, 16));
  g5_emit(addi(14, 9, 24));
  g5_emit(subi(15, 11, 1));
  g5_emit(movz(16, 0));
  g5_emit(orrr(16, 31, 11));
  g5_mark(ldig);
  g5_emit(cmpi(16, 0));
  g5_branch(100, ldigend);
  g5_emit(movz(2, 8));
  g5_emit(mulr(2, 15, 2));
  g5_emit(addr(2, 9, 2));
  g5_emit(addi(2, 2, 24));
  g5_emit(ldroff(2, 2, 0));
  g5_emit(movz(6, 9));
  g5_mark(lpad);
  g5_emit(movz(3, 10));
  g5_emit(udivr(4, 2, 3));
  g5_emit(msubr(5, 3, 4, 2));
  g5_emit(addi(5, 5, 48));
  g5_emit(subi(13, 13, 1));
  g5_emit(strbio(5, 13, 0));
  g5_emit(orrr(2, 31, 4));
  g5_emit(subi(6, 6, 1));
  g5_emit(cmpi(6, 0));
  g5_branch(101, lpad);
  g5_emit(subi(15, 15, 1));
  g5_emit(subi(16, 16, 1));
  g5_branch(0, ldig);
  g5_mark(ldigend);
  g5_mark(lstrip);
  g5_emit(cmpr(13, 12));
  g5_branch(110, lstripend);
  g5_emit(ldrbio(3, 13, 0));
  g5_emit(cmpi(3, 48));
  g5_branch(101, lstripend);
  g5_emit(addi(13, 13, 1));
  g5_branch(0, lstrip);
  g5_mark(lstripend);
  g5_emit(movz(2, 9));
  g5_emit(mulr(2, 11, 2));
  g5_emit(addi(2, 12, 2));
  g5_emit(addi(2, 2, 16));
  g5_emit(subr(7, 2, 13));
  g5_emit(ldroff(10, 9, 8));
  g5_emit(cmpi(10, 0));
  g5_branch(100, lsign);
  g5_emit(movz(2, 45));
  g5_emit(subi(13, 13, 1));
  g5_emit(strbio(2, 13, 0));
  g5_emit(addi(7, 7, 1));
  g5_mark(lsign);
  g5_emit(addi(0, 7, 16));
  g5_alloc_inline();
  g5_emit(orrr(8, 31, 0));
  g5_emit(movz(2, 1));
  g5_emit(stroff(2, 8, 0));
  g5_emit(stroff(7, 8, 8));
  g5_emit(addi(6, 8, 16));
  g5_emit(movz(5, 0));
  g5_mark(lfin);
  g5_emit(cmpr(5, 7));
  g5_branch(110, lfin2);
  g5_emit(ldrbio(3, 13, 5));
  g5_emit(strbr(3, 6, 5));
  g5_emit(addi(13, 13, 1));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, lfin);
  g5_mark(lfin2);
  g5_emit(g5_tag1(0, 8));
  g5_emit(RET_I());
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
  void* lgd0 = NULL;
  void* g5_chbigl = NULL;
  void* lcd1 = NULL;
  void* lneg = NULL;
  void* lnosign = NULL;
  void* lconv = NULL;
  void* g5_run_aot = NULL;
  void* lzero = NULL;
  void* g5_replil = NULL;
  void* lcp0 = NULL;
  void* lgd1 = NULL;
  void* lcp1 = NULL;
  void* lchbig = NULL;
  void* lpos = NULL;
  void* lcd0 = NULL;
  g5_mark(lbl);
  lconv = (void*)g5_next(1);
  lchbig = (void*)g5_next(2);
  if ((long)((g5_run_aot == 1))) {
    g5_emit(g5_tagbits(2, 0));
    g5_emit(cmpi(2, 2));
    g5_branch(100, g5_replil);
    g5_emit(cmpi(2, 3));
    g5_branch(100, lchbig);
  }
  g5_emit(g5_tagbits(2, 0));
  g5_emit(cmpi(2, 1));
  g5_branch(101, lconv);
  g5_emit(RET_I());
  g5_mark(lconv);
  lneg = (void*)g5_next(2);
  lpos = (void*)g5_next(3);
  lcd0 = (void*)g5_next(4);
  lcd1 = (void*)g5_next(5);
  lzero = (void*)g5_next(6);
  lgd0 = (void*)g5_next(7);
  lgd1 = (void*)g5_next(8);
  lnosign = (void*)g5_next(9);
  lcp0 = (void*)g5_next(10);
  lcp1 = (void*)g5_next(11);
  g5_emit(g5_asr3(3, 0));
  g5_emit(movz(4, 0));
  g5_emit(cmpi(3, 0));
  g5_branch(111, lneg);
  g5_branch(0, lpos);
  g5_mark(lneg);
  g5_emit(movz(4, 1));
  g5_emit(subr(3, 31, 3));
  g5_mark(lpos);
  g5_emit(movz(5, 0));
  g5_emit(orrr(6, 31, 3));
  g5_mark(lcd0);
  g5_emit(cmpi(6, 0));
  g5_branch(100, lcd1);
  g5_emit(movz(7, 10));
  g5_emit(udivr(6, 6, 7));
  g5_emit(addi(5, 5, 1));
  g5_branch(0, lcd0);
  g5_mark(lcd1);
  g5_emit(cmpi(5, 0));
  g5_branch(101, lzero);
  g5_emit(movz(5, 1));
  g5_mark(lzero);
  g5_emit(addr(10, 5, 4));
  g5_load(11, 1610627072);
  g5_emit(addr(11, 11, 10));
  g5_emit(orrr(6, 31, 3));
  g5_mark(lgd0);
  g5_emit(cmpi(5, 0));
  g5_branch(100, lgd1);
  g5_emit(movz(7, 10));
  g5_emit(udivr(1, 6, 7));
  g5_emit(msubr(2, 1, 7, 6));
  g5_emit(addi(2, 2, 48));
  g5_emit(subi(11, 11, 1));
  g5_emit(strbio(2, 11, 0));
  g5_emit(orrr(6, 31, 1));
  g5_emit(subi(5, 5, 1));
  g5_branch(0, lgd0);
  g5_mark(lgd1);
  g5_emit(cmpi(4, 0));
  g5_branch(100, lnosign);
  g5_emit(movz(2, 45));
  g5_emit(subi(11, 11, 1));
  g5_emit(strbio(2, 11, 0));
  g5_mark(lnosign);
  g5_emit(addi(2, 10, 7));
  g5_emit(g5_lsr3(2, 2));
  g5_emit(g5_lsl3(2, 2));
  g5_emit(addi(0, 2, 16));
  g5_alloc_inline();
  g5_emit(orrr(5, 31, 0));
  g5_emit(movz(2, 1));
  g5_emit(stroff(2, 5, 0));
  g5_emit(stroff(10, 5, 8));
  g5_emit(addi(7, 5, 16));
  g5_emit(movz(6, 0));
  g5_mark(lcp0);
  g5_emit(cmpr(6, 10));
  g5_branch(110, lcp1);
  g5_emit(ldrbr(2, 11, 6));
  g5_emit(strbr(2, 7, 6));
  g5_emit(addi(6, 6, 1));
  g5_branch(0, lcp0);
  g5_mark(lcp1);
  g5_emit(g5_tag1(0, 5));
  g5_emit(RET_I());
  g5_mark(lchbig);
  g5_branch(1, g5_chbigl);
  return (void*)0;
  return NULL;
}

void* g5_emit_chbool(void* lbl) {
  g5_mark(lbl);
  g5_emit(cmpi(0, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_make_str("vrai");
  g5_branch(0, ((long)(lbl) + (long)(2)));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_make_str("faux");
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(RET_I());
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
  g5_mark(lbl);
  g5_emit(orrr(11, 31, 1));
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
  g5_load(2, 577);
  g5_load(3, 420);
  g5_emit(movz(8, 56));
  g5_emit(SVC_I());
  g5_emit(orrr(10, 31, 0));
  g5_emit(cmpi(0, 0));
  g5_branch(111, ((long)(lbl) + (long)(6)));
  g5_emit(g5_masktag(9, 11));
  g5_emit(ldroff(7, 9, 8));
  g5_emit(addi(1, 9, 16));
  g5_emit(movz(6, 0));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(6, 7));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(orrr(0, 31, 10));
  g5_emit(subr(2, 7, 6));
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  g5_emit(cmpi(0, 0));
  g5_branch(111, ((long)(lbl) + (long)(4)));
  g5_emit(orrr(4, 31, 0));
  g5_emit(addr(1, 1, 4));
  g5_emit(addr(6, 6, 4));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(orrr(0, 31, 10));
  g5_emit(movz(8, 57));
  g5_emit(SVC_I());
  g5_mark(((long)(lbl) + (long)(6)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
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
  void* i = NULL;
  g5_mark(lbl);
  i = (void*)0;
  while ((long)((i < 5))) {
    g5_load(1, i);
    g5_emit(g5_lsl3(1, 1));
    g5_emit(cmpr(0, 1));
    g5_branch(100, ((long)(((long)(lbl) + (long)(1))) + (long)(i)));
    i = (void*)((long)(i) + (long)(1));
  }
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
  i = (void*)0;
  while ((long)((i < 5))) {
    g5_mark(((long)(((long)(lbl) + (long)(1))) + (long)(i)));
    g5_load(0, gc_meta(((long)(((long)(16) + (long)(8))) * (long)(i))));
    g5_emit(ldroff(0, 0, 0));
    g5_emit(g5_lsl3(0, 0));
    g5_emit(RET_I());
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* g5_emit_tasall(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_taslire(void* lbl) {
  g5_mark(lbl);
  g5_emit(cmpi(0, 0));
  g5_branch(100, ((long)(lbl) + (long)(1)));
  g5_emit(ldroff(0, 0, 0));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(movz(0, 0));
  g5_emit(RET_I());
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
  g5_mark(lbl);
  g5_emit(g5_masktag(5, 0));
  g5_emit(orrr(6, 31, 1));
  g5_emit(ldroff(8, 5, 8));
  g5_emit(ldroff(3, 5, 16));
  g5_emit(cmpr(8, 3));
  g5_branch(110, ((long)(lbl) + (long)(2)));
  g5_emit(ldroff(11, 5, 24));
  g5_emit(addr(12, 8, 8));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(14, 11, 12));
  g5_emit(stroff(6, 14, 0));
  g5_emit(addi(8, 8, 1));
  g5_emit(stroff(8, 5, 8));
  g5_branch(0, ((long)(lbl) + (long)(5)));
  g5_mark(((long)(lbl) + (long)(2)));
  g5_emit(addr(2, 3, 3));
  g5_emit(cmpi(2, 8));
  g5_branch(110, ((long)(lbl) + (long)(1)));
  g5_emit(movz(2, 8));
  g5_mark(((long)(lbl) + (long)(1)));
  g5_emit(orrr(3, 31, 2));
  g5_emit(addr(2, 3, 3));
  g5_emit(addr(2, 2, 2));
  g5_emit(addr(2, 2, 2));
  g5_emit(orrr(0, 31, 2));
  g5_alloc_inline();
  g5_emit(orrr(10, 31, 0));
  g5_emit(ldroff(11, 5, 24));
  g5_emit(movz(12, 0));
  g5_mark(((long)(lbl) + (long)(3)));
  g5_emit(cmpr(12, 8));
  g5_branch(110, ((long)(lbl) + (long)(4)));
  g5_emit(addr(13, 12, 12));
  g5_emit(addr(13, 13, 13));
  g5_emit(addr(13, 13, 13));
  g5_emit(addr(14, 11, 13));
  g5_emit(ldroff(15, 14, 0));
  g5_emit(addr(14, 10, 13));
  g5_emit(stroff(15, 14, 0));
  g5_emit(addi(12, 12, 1));
  g5_branch(0, ((long)(lbl) + (long)(3)));
  g5_mark(((long)(lbl) + (long)(4)));
  g5_emit(addr(12, 8, 8));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(12, 12, 12));
  g5_emit(addr(14, 10, 12));
  g5_emit(stroff(6, 14, 0));
  g5_emit(addi(8, 8, 1));
  g5_emit(stroff(8, 5, 8));
  g5_emit(stroff(3, 5, 16));
  g5_emit(stroff(10, 5, 24));
  g5_mark(((long)(lbl) + (long)(5)));
  g5_emit(g5_tag2(0, 5));
  g5_emit(RET_I());
  return (void*)0;
  return NULL;
}

void* g5_emit_len(void* lbl) {
  return (void*)0;
  return NULL;
}

void* g5_emit_lire_octets(void* lbl) {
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
  g5_emit(orrr(12, 31, 11));
  g5_emit(orrr(13, 31, 6));
  g5_emit(addi(14, 13, 8));
  g5_emit(movz(15, 8));
  g5_emit(mulr(14, 14, 15));
  g5_emit(addi(0, 14, 32));
  g5_alloc_inline();
  g5_emit(orrr(14, 31, 0));
  g5_emit(movz(1, 2));
  g5_emit(stroff(1, 14, 0));
  g5_emit(orrr(1, 31, 13));
  g5_emit(stroff(1, 14, 8));
  g5_emit(addi(1, 13, 8));
  g5_emit(stroff(1, 14, 16));
  g5_emit(addi(1, 14, 32));
  g5_emit(stroff(1, 14, 24));
  g5_emit(movz(16, 0));
  g5_mark(((long)(lbl) + (long)(10)));
  g5_emit(cmpr(16, 13));
  g5_branch(110, ((long)(lbl) + (long)(11)));
  g5_emit(addi(1, 12, 16));
  g5_emit(addr(1, 1, 16));
  g5_emit(ldrbio(1, 1, 0));
  g5_emit(g5_lsl3(1, 1));
  g5_emit(addi(2, 14, 32));
  g5_emit(g5_lsl3(3, 16));
  g5_emit(addr(2, 2, 3));
  g5_emit(stroff(1, 2, 0));
  g5_emit(addi(16, 16, 1));
  g5_branch(0, ((long)(lbl) + (long)(10)));
  g5_mark(((long)(lbl) + (long)(11)));
  g5_emit(g5_tag2(0, 14));
  g5_emit(RET_I());
  g5_mark(((long)(lbl) + (long)(9)));
  g5_load(0, ((long)(((long)(32) + (long)(8))) * (long)(8)));
  g5_alloc_inline();
  g5_emit(movz(1, 2));
  g5_emit(stroff(1, 0, 0));
  g5_emit(movz(1, 0));
  g5_emit(stroff(1, 0, 8));
  g5_emit(movz(1, 8));
  g5_emit(stroff(1, 0, 16));
  g5_emit(addi(1, 0, 32));
  g5_emit(stroff(1, 0, 24));
  g5_emit(g5_tag2(0, 0));
  g5_emit(RET_I());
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
  return (void*)0;
  return NULL;
}

void* g5_emit_mmap(void* lbl) {
  g5_mark(lbl);
  g5_emit(g5_asr3(0, 0));
  g5_emit(g5_asr3(1, 1));
  g5_emit(g5_asr3(2, 2));
  g5_emit(g5_asr3(3, 3));
  g5_emit(g5_asr3(4, 4));
  g5_emit(g5_asr3(5, 5));
  g5_emit(movz(8, 222));
  g5_emit(SVC_I());
  g5_emit(g5_lsl3(0, 0));
  g5_emit(RET_I());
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
  g5_mark(lbl);
  g5_load(0, 24);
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

void* g5_emit_subsp(void* sz) {
  void* r = NULL;
  r = (void*)sz;
  while ((long)((r > 4080))) {
    g5_emit(subi(31, 31, 4080));
    r = (void*)((long)(r) - (long)(4080));
  }
  if ((long)((r > 0))) {
    g5_emit(subi(31, 31, r));
  }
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
  void* g5_fn = NULL;
  if ((long)(((f >= 0) && (f < ((Liste*)g5_fn)->len)))) {
    if ((long)((((Liste*)g5_fn)->data[(long)f] == "$principal"))) {
      return (void*)1;
    }
  }
  return (void*)0;
  return NULL;
}

void* g5_labelidx(void* l) {
  void* t = NULL;
  void* g5_lbtabs = NULL;
  if ((long)((l < 0))) {
    return (void*)((long)(0) - (long)(1));
  }
  t = (void*)((Liste*)g5_lbtabs)->data[(long)((long)(l) % (long)(256))];
  if ((long)(table_cle_existe((Table*)t, (const char*)l))) {
    return (void*)g4_entier_ou_zero(NULL);
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* g5_list_kind(void* t, void* p) {
  void* e = NULL;
  void* q = NULL;
  q = (void*)((long)(p) + (long)(2));
  if ((long)(((q >= ((Liste*)t)->len) || (((Liste*)t)->data[(long)q] == ")")))) {
    return (void*)0;
  }
  e = (void*)((Liste*)t)->data[(long)q];
  if ((long)(((e == "(") && (((long)(q) + (long)(1)) < ((Liste*)t)->len)))) {
    e = (void*)((Liste*)t)->data[(long)((long)(q) + (long)(1))];
  }
  if ((long)(((e == "s") || (e == "chaine")))) {
    return (void*)1;
  }
  if ((long)((((e == "b") || (e == "vrai")) || (e == "faux")))) {
    return (void*)2;
  }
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
  return (void*)((long)(((long)(((long)(3548246016) + (long)(rn))) * (long)(32))) + (long)(rd));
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
Liste* tmp230 = liste_new(1);
tmp230->data[0] = (long)"";
  return (void*)tmp230;
  return NULL;
}

void* g5_make_str(void* s) {
  return (void*)0;
  return NULL;
}

void* g5_mark(void* l) {
  void* g5_lbtabs = NULL;
  void* g5_code = NULL;
  void* p = NULL;
  p = (void*)((Liste*)g5_code)->len;
  if ((long)((l >= 0))) {
    if ((long)(table_cle_existe((Table*)((Liste*)g5_lbtabs)->data[(long)((long)(l) % (long)(256))], (const char*)l))) {
      g5_fail(((long)("étiquette marquée deux fois : ") + (long)(0)));
    } else {
table_inserer((Table*)((Liste*)g5_lbtabs)->data[(long)((long)(l) % (long)(256))], (const char*)l, (long)p);
      ((Liste*)g5_lbtabs)->data[(long)((long)(l) % (long)(256))];
    }
  }
  return (void*)p;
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
  return (void*)g5_sub(ligne, 5, ((Liste*)ligne)->len);
  return NULL;
}

void* g5_op(void* op, void* f, void* principal, void* printl, void* exitl) {
  return (void*)0;
  return NULL;
}

void* g5_parse(void* src) {
  void* g5_fnam = NULL;
  void* g5_fn = NULL;
  void* slot = NULL;
  void* i = NULL;
  void* ret = NULL;
  void* g5_fop = NULL;
  void* nm = NULL;
  void* lc = NULL;
  void* t = NULL;
  void* g5_fret = NULL;
  void* g5_fsl = NULL;
  void* g5_ops = NULL;
  void* g5_fnop = NULL;
  void* g5_fnslot = NULL;
  void* noms = NULL;
  void* j = NULL;
  void* g5_oplbl = NULL;
  void* fin_bloc = NULL;
  void* g5_endlbl = NULL;
  void* g5_flbl = NULL;
  void* nmstr = NULL;
  void* nparam = NULL;
  void* u = NULL;
  void* g5_fparam = NULL;
  void* g5_fnmap = NULL;
  void* globaux = NULL;
  void* en_ops = NULL;
  void* ll = NULL;
  void* ops = NULL;
  ll = (void*)g4_lignes(src);
  i = (void*)1;
  lc = (void*)1000000000000;
  while ((long)((i < ((Liste*)ll)->len))) {
    t = (void*)g4_trim(((Liste*)ll)->data[(long)i]);
    if ((long)((g5_sub(t, 0, 9) == "fonction "))) {
      nm = (void*)g4_trim(g5_sub(t, 9, ((Liste*)t)->len));
      slot = (void*)0;
      noms = (void*)"";
      globaux = (void*)"";
      nparam = (void*)0;
      ret = (void*)"vide";
Liste* tmp231 = liste_new(1);
tmp231->data[0] = (long)0;
      ops = (void*)tmp231;
      en_ops = (void*)0;
      i = (void*)((long)(i) + (long)(1));
      fin_bloc = (void*)0;
      while ((long)(((fin_bloc == 0) && (i < ((Liste*)ll)->len)))) {
        u = (void*)g4_trim(((Liste*)ll)->data[(long)i]);
        if ((long)((g5_sub(u, 0, 9) == "fonction "))) {
          fin_bloc = (void*)1;
        } else {
          if ((long)((g5_sub(u, 0, 6) == "param "))) {
            nparam = (void*)((long)(nparam) + (long)(1));
          } else {
            if ((long)((g5_sub(u, 0, 7) == "retour "))) {
              ret = (void*)g4_trim(g5_sub(u, 7, ((Liste*)u)->len));
            } else {
              if ((long)((g5_sub(u, 0, 8) == "n_slots "))) {
                slot = (void*)g4_entier_ou_zero(g5_sub(u, 8, ((Liste*)u)->len));
              } else {
                if ((long)((g5_sub(u, 0, 5) == "noms "))) {
                  noms = (void*)g4_trim(g5_sub(u, 5, ((Liste*)u)->len));
                } else {
                  if ((long)((g5_sub(u, 0, 8) == "globaux "))) {
                    globaux = (void*)g4_trim(g5_sub(u, 8, ((Liste*)u)->len));
                  } else {
                    if ((long)((u == "ops"))) {
                      en_ops = (void*)1;
                    } else {
                      if ((long)(((en_ops == 1) && (((Liste*)u)->len > 0)))) {
liste_joindre((Liste*)ops, (long)g5_nu_op(u));
                        ops;
                      }
                    }
                  }
                }
              }
            }
          }
          i = (void*)((long)(i) + (long)(1));
        }
      }
      if ((long)((nm == "$principal"))) {
        g5_set_globaux(noms, globaux);
      }
liste_joindre((Liste*)g5_fn, (long)nm);
      g5_fn;
      if ((long)((!(table_cle_existe((Table*)g5_fnmap, (const char*)nm))))) {
table_inserer((Table*)g5_fnmap, (const char*)nm, (long)((long)(((Liste*)g5_fn)->len) - (long)(1)));
        g5_fnmap;
      }
liste_joindre((Liste*)g5_fnslot, (long)slot);
      g5_fnslot;
      nmstr = (void*)g5_noms(noms);
liste_joindre((Liste*)g5_fnam, (long)nmstr);
      g5_fnam;
table_inserer((Table*)g5_fsl, (const char*)((long)(((Liste*)g5_fn)->len) - (long)(1)), (long)g5_table_noms(nmstr));
      g5_fsl;
liste_joindre((Liste*)g5_fop, (long)((Liste*)g5_ops)->len);
      g5_fop;
liste_joindre((Liste*)g5_fnop, (long)((Liste*)ops)->len);
      g5_fnop;
liste_joindre((Liste*)g5_flbl, (long)lc);
      g5_flbl;
      lc = (void*)((long)(lc) + (long)(1));
liste_joindre((Liste*)g5_endlbl, (long)lc);
      g5_endlbl;
      lc = (void*)((long)(lc) + (long)(1));
liste_joindre((Liste*)g5_fparam, (long)nparam);
      g5_fparam;
liste_joindre((Liste*)g5_fret, (long)ret);
      g5_fret;
      j = (void*)0;
      while ((long)((j < ((Liste*)ops)->len))) {
liste_joindre((Liste*)g5_ops, (long)((Liste*)ops)->data[(long)j]);
        g5_ops;
liste_joindre((Liste*)g5_oplbl, (long)lc);
        g5_oplbl;
        lc = (void*)((long)(lc) + (long)(1));
        j = (void*)((long)(j) + (long)(1));
      }
    } else {
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)((Liste*)g5_fn)->len;
  return NULL;
}

void* g5_patch(void) {
  void* kind = NULL;
  void* t = NULL;
  void* g5_meta = NULL;
  void* g5_code = NULL;
  void* out = NULL;
  void* l = NULL;
  void* i = NULL;
  void* bar = NULL;
  void* m = NULL;
  void* off = NULL;
Liste* tmp232 = liste_new(1);
tmp232->data[0] = (long)0;
  out = (void*)tmp232;
  i = (void*)1;
  while ((long)((i < ((Liste*)g5_code)->len))) {
    m = (void*)((Liste*)g5_meta)->data[(long)i];
    if ((long)((m == ""))) {
liste_joindre((Liste*)out, (long)((Liste*)g5_code)->data[(long)i]);
      out;
    } else {
      bar = (void*)g4_pos(m, "|");
      l = (void*)g4_entier_ou_zero(g5_sub(m, 1, bar));
      kind = (void*)g4_entier_ou_zero(g5_sub(m, ((long)(bar) + (long)(1)), ((Liste*)m)->len));
      t = (void*)g5_labelidx(l);
      if ((long)((t < 0))) {
        g5_fail(((long)("étiquette inconnue ou non marquée : ") + (long)(0)));
liste_joindre((Liste*)out, (long)0);
        out;
      } else {
        off = (void*)((long)(t) - (long)(i));
        if ((long)((kind <= 1))) {
          if ((long)(((off < ((long)(0) - (long)(33554432))) || (off > 33554431)))) {
            g5_fail(((long)("branche B hors portée : ") + (long)(0)));
          }
        } else {
          if ((long)(((off < ((long)(0) - (long)(262144))) || (off > 262143)))) {
            g5_fail(((long)("branche conditionnelle hors portée : ") + (long)(0)));
          }
        }
        if ((long)((kind == 0))) {
liste_joindre((Liste*)out, (long)((long)(335544320) + (long)(g5_wrap(off, 67108864))));
          out;
        } else {
          if ((long)((kind == 1))) {
liste_joindre((Liste*)out, (long)((long)(2483027968) + (long)(g5_wrap(off, 67108864))));
            out;
          } else {
liste_joindre((Liste*)out, (long)((long)(((long)(((long)(1409286144) + (long)(g5_wrap(off, 524288)))) * (long)(32))) + (long)(((long)(kind) - (long)(100)))));
            out;
          }
        }
      }
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)out;
  return NULL;
}

void* g5_puts(void* s) {
  void* i = NULL;
  g5_emit(addi(3, 31, 64));
  i = (void*)0;
  while ((long)((i < ((Liste*)s)->len))) {
    g5_load(1, NULL);
    g5_emit(strbio(1, 3, 0));
    g5_emit(addi(3, 3, 1));
    i = (void*)((long)(i) + (long)(1));
  }
  g5_emit(movz(0, 1));
  g5_emit(addi(1, 31, 64));
  g5_load(2, ((Liste*)s)->len);
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  return (void*)0;
  return NULL;
}

void* g5_puts2(void* s) {
  void* i = NULL;
  g5_emit(addi(3, 31, 64));
  i = (void*)0;
  while ((long)((i < ((Liste*)s)->len))) {
    g5_load(1, NULL);
    g5_emit(strbio(1, 3, 0));
    g5_emit(addi(3, 3, 1));
    i = (void*)((long)(i) + (long)(1));
  }
  g5_emit(movz(0, 2));
  g5_emit(addi(1, 31, 64));
  g5_load(2, ((Liste*)s)->len);
  g5_emit(movz(8, 64));
  g5_emit(SVC_I());
  return (void*)0;
  return NULL;
}

void* g5_rden(void* s) {
  void* p = NULL;
  p = (void*)g4_pos(s, "/");
  if ((long)((p < 0))) {
    return (void*)1;
  }
  return (void*)g4_entier_ou_zero(g5_sub(s, ((long)(p) + (long)(1)), ((Liste*)s)->len));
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
  void* prof = NULL;
  void* p = NULL;
  void* n = NULL;
  p = (void*)p0;
  prof = (void*)0;
  n = (void*)((Liste*)t)->len;
  while ((long)((p < n))) {
    if ((long)((((Liste*)t)->data[(long)p] == "("))) {
      prof = (void*)((long)(prof) + (long)(1));
    }
    if ((long)((((Liste*)t)->data[(long)p] == ")"))) {
      prof = (void*)((long)(prof) - (long)(1));
      if ((long)((prof == 0))) {
        return (void*)((long)(p) + (long)(1));
      }
    }
    p = (void*)((long)(p) + (long)(1));
  }
  return (void*)p;
  return NULL;
}

void* g5_table_noms(void* s) {
  void* nm = NULL;
  void* ent = NULL;
  void* sep = NULL;
  void* t = NULL;
  void* fin = NULL;
  void* i = NULL;
  void* pbar = NULL;
  void* n = NULL;
Table* tmp233 = table_new();
  t = (void*)tmp233;
  n = (void*)((Liste*)s)->len;
  i = (void*)0;
  while ((long)((i < n))) {
    pbar = (void*)mc_scan_pos(s, "|", i);
    if ((long)((pbar < 0))) {
      fin = (void*)((long)(n) - (long)(i));
    } else {
      fin = (void*)((long)(pbar) - (long)(i));
    }
    ent = (void*)g5_sub(s, i, ((long)(i) + (long)(fin)));
    sep = (void*)g4_pos(ent, ":");
    if ((long)((sep >= 0))) {
      nm = (void*)g5_sub(ent, ((long)(sep) + (long)(1)), ((Liste*)ent)->len);
      if ((long)((!(table_cle_existe((Table*)t, (const char*)nm))))) {
table_inserer((Table*)t, (const char*)nm, (long)g4_entier_ou_zero(g5_sub(ent, 0, sep)));
        t;
      }
    }
    i = (void*)((long)(((long)(i) + (long)(fin))) + (long)(1));
  }
  return (void*)t;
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
  return (void*)"";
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
  void* oj = NULL;
  void* cj = NULL;
  void* r = NULL;
  void* od = NULL;
  void* fin = NULL;
  void* i = NULL;
  void* encore = NULL;
  void* c = NULL;
  void* oc = NULL;
  void* d = NULL;
  void* n = NULL;
  void* j = NULL;
Liste* tmp234 = liste_new(1);
tmp234->data[0] = (long)0;
  r = (void*)tmp234;
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)g5_sub(s, i, ((long)(i) + (long)(1)));
    oc = (void*)NULL;
    if ((long)(((oc == 40) || (oc == 41)))) {
liste_joindre((Liste*)r, (long)c);
      r;
      i = (void*)((long)(i) + (long)(1));
    } else {
      if ((long)(((oc == 32) || (oc == 9)))) {
        i = (void*)((long)(i) + (long)(1));
      } else {
        if ((long)((oc == 34))) {
          j = (void*)((long)(i) + (long)(1));
          fin = (void*)0;
          while ((long)(((j < n) && (fin == 0)))) {
            d = (void*)g5_sub(s, j, ((long)(j) + (long)(1)));
            od = (void*)NULL;
            if ((long)((od == 92))) {
              j = (void*)((long)(j) + (long)(2));
            } else {
              if ((long)((od == 34))) {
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
liste_joindre((Liste*)r, (long)g5_sub(s, i, j));
          r;
          i = (void*)j;
        } else {
          j = (void*)i;
          encore = (void*)1;
          while ((long)(((j < n) && (encore == 1)))) {
            cj = (void*)g5_sub(s, j, ((long)(j) + (long)(1)));
            oj = (void*)NULL;
            if ((long)(((((oj == 40) || (oj == 41)) || (oj == 32)) || (oj == 9)))) {
              encore = (void*)0;
            }
            if ((long)((encore == 1))) {
              j = (void*)((long)(j) + (long)(1));
            }
          }
liste_joindre((Liste*)r, (long)g5_sub(s, i, j));
          r;
          i = (void*)j;
        }
      }
    }
  }
  return (void*)r;
  return NULL;
}

void* g5_unescape(void* tok) {
  void* deb = NULL;
  void* r = NULL;
  void* i = NULL;
  void* c = NULL;
  void* d = NULL;
  void* n = NULL;
  void* fin = NULL;
  n = (void*)((Liste*)tok)->len;
  deb = (void*)1;
  fin = (void*)((long)(n) - (long)(1));
  if ((long)((fin < deb))) {
    fin = (void*)deb;
  }
  r = (void*)"";
  i = (void*)deb;
  while ((long)((i < fin))) {
    c = (void*)NULL;
    if ((long)((c == "\\\\"))) {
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

void* g5_utf8(void* cp) {
  void* r = NULL;
Liste* tmp235 = liste_new(1);
tmp235->data[0] = (long)0;
  r = (void*)tmp235;
  if ((long)((cp < 128))) {
liste_joindre((Liste*)r, (long)cp);
    r;
  } else {
    if ((long)((cp < 2048))) {
liste_joindre((Liste*)r, (long)((long)(192) + (long)(0)));
      r;
liste_joindre((Liste*)r, (long)((long)(128) + (long)(((long)(cp) % (long)(64)))));
      r;
    } else {
      if ((long)((cp < 65536))) {
liste_joindre((Liste*)r, (long)((long)(224) + (long)(0)));
        r;
liste_joindre((Liste*)r, (long)((long)(128) + (long)(((long)(0) % (long)(64)))));
        r;
liste_joindre((Liste*)r, (long)((long)(128) + (long)(((long)(cp) % (long)(64)))));
        r;
      } else {
liste_joindre((Liste*)r, (long)((long)(240) + (long)(0)));
        r;
liste_joindre((Liste*)r, (long)((long)(128) + (long)(((long)(0) % (long)(64)))));
        r;
liste_joindre((Liste*)r, (long)((long)(128) + (long)(((long)(0) % (long)(64)))));
        r;
liste_joindre((Liste*)r, (long)((long)(128) + (long)(((long)(cp) % (long)(64)))));
        r;
      }
    }
  }
  return (void*)r;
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
  void* gi = NULL;
  void* sl = NULL;
  sl = (void*)g5_slot_of(f, nom);
  if ((long)((sl >= 0))) {
    if ((long)((g5_is_principal(f) == 1))) {
      g5_gaddr(sl, 9);
      g5_emit(stroff(0, 9, 0));
    } else {
      g5_emit(stroff(0, 31, g5_slotoff(sl)));
    }
    return (void*)0;
  }
  gi = (void*)g5_global_id(nom);
  if ((long)((gi >= 0))) {
    g5_gaddr(gi, 9);
    g5_emit(stroff(0, 9, 0));
    return (void*)0;
  }
  return (void*)0;
  return NULL;
}

void* gc_meta(void* d) {
  return (void*)((long)(1610633216) + (long)(d));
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
  return (void*)((long)(((long)(((long)(((long)(((long)(3544251392) + (long)(im))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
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
  return (void*)0;
  return NULL;
}

void* strbr(void* rt, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(941647872) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rt));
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
  void* v6 = NULL;
  void* b2 = NULL;
  void* b0 = NULL;
  void* v3 = NULL;
  void* b1 = NULL;
  void* v7 = NULL;
  void* v1 = NULL;
  void* v5 = NULL;
  void* b5 = NULL;
  void* v2 = NULL;
  void* b3 = NULL;
  void* b7 = NULL;
  void* b6 = NULL;
  void* v4 = NULL;
  void* b4 = NULL;
  b0 = (void*)((long)(v) % (long)(256));
  v1 = (void*)NULL;
  b1 = (void*)((long)(v1) % (long)(256));
  v2 = (void*)NULL;
  b2 = (void*)((long)(v2) % (long)(256));
  v3 = (void*)NULL;
  b3 = (void*)((long)(v3) % (long)(256));
  v4 = (void*)NULL;
  b4 = (void*)((long)(v4) % (long)(256));
  v5 = (void*)NULL;
  b5 = (void*)((long)(v5) % (long)(256));
  v6 = (void*)NULL;
  b6 = (void*)((long)(v6) % (long)(256));
  v7 = (void*)NULL;
  b7 = (void*)((long)(v7) % (long)(256));
  return (void*)((long)(((long)(((long)(((long)(((long)(((long)(((long)(octet_brut(b0)) + (long)(octet_brut(b1)))) + (long)(octet_brut(b2)))) + (long)(octet_brut(b3)))) + (long)(octet_brut(b4)))) + (long)(octet_brut(b5)))) + (long)(octet_brut(b6)))) + (long)(octet_brut(b7)));
  return NULL;
}

void* udivr(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2596276224) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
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
  return (void*)0;
  return NULL;
}

void* smulh(void* rd, void* rn, void* rm) {
  return (void*)((long)(((long)(((long)(((long)(((long)(2604694528) + (long)(rm))) * (long)(65536))) + (long)(rn))) * (long)(32))) + (long)(rd));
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
Liste* tmp236 = liste_new(1);
tmp236->data[0] = (long)"";
  return (void*)tmp236;
  return NULL;
}

void* js_tokens(void* s) {
Liste* tmp237 = liste_new(1);
tmp237->data[0] = (long)"";
  return (void*)tmp237;
  return NULL;
}

void* js_debut(void* s, void* pre) {
  return (void*)0;
  return NULL;
}

void* js_trim(void* s) {
  void* d = NULL;
  void* f = NULL;
  d = (void*)0;
  f = (void*)((Liste*)s)->len;
  while ((long)(((d < f) && (0 == " ")))) {
    d = (void*)((long)(d) + (long)(1));
  }
  while ((long)(((f > d) && (0 == " ")))) {
    f = (void*)((long)(f) - (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* js_wrap(void* v, void* m) {
  void* r = NULL;
  r = (void*)((long)(v) % (long)(m));
  if ((long)((r < 0))) {
    r = (void*)((long)(r) + (long)(m));
  }
  return (void*)r;
  return NULL;
}

void* js_erreur(void* msg) {
  void* js_errs = NULL;
liste_joindre((Liste*)js_errs, (long)msg);
  js_errs;
  return (void*)0;
  return NULL;
}

void* js_derniere_erreur(void) {
  void* js_errs = NULL;
  return (void*)((Liste*)js_errs)->data[(long)((long)(((Liste*)js_errs)->len) - (long)(1))];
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
  void* js_lbl = NULL;
  void* js_code = NULL;
liste_joindre((Liste*)js_lbl, (long)((long)(((long)(nom) + (long)("|"))) + (long)(0)));
  js_lbl;
  return (void*)((long)(((Liste*)js_lbl)->len) - (long)(1));
  return NULL;
}

void* js_find(void* nom) {
  return (void*)0;
  return NULL;
}

void* js_patch(void) {
Liste* tmp238 = liste_new(1);
tmp238->data[0] = (long)0;
  return (void*)tmp238;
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
  void* nomlab = NULL;
  void* js_start = NULL;
  void* count = NULL;
  void* js_ops = NULL;
  void* t = NULL;
  void* epi = NULL;
  void* j = NULL;
  void* js_par = NULL;
  void* start = NULL;
  void* js_count = NULL;
  void* q = NULL;
  void* i = NULL;
  void* slot = NULL;
  void* lig = NULL;
  void* np = NULL;
  void* head = NULL;
  epi = (void*)((long)("EPI") + (long)(0));
  nomlab = (void*)NULL;
  js_mark(nomlab);
  js_emit(subi(31, 31, js_frame()));
  js_emit(stroff(30, 31, 0));
  np = (void*)((Liste*)js_par)->data[(long)fi];
  i = (void*)0;
  while ((long)(((i < np) && (i < 8)))) {
    js_emit(stroff(i, 31, js_slotoff(i)));
    i = (void*)((long)(i) + (long)(1));
  }
  i = (void*)0;
  while ((long)(((i < np) && (i < 8)))) {
    js_newtmp();
    i = (void*)((long)(i) + (long)(1));
  }
  start = (void*)((Liste*)js_start)->data[(long)fi];
  count = (void*)((Liste*)js_count)->data[(long)fi];
  j = (void*)1;
  while ((long)(((long)((j <= count)) + (long)(1)))) {
    lig = (void*)((Liste*)js_ops)->data[(long)((long)(((long)(start) + (long)(j))) - (long)(1))];
    if ((long)((js_debut(lig, "NOMS|") != 1))) {
      t = (void*)js_tokens(lig);
      js_mark(((long)(((long)(((long)("OP") + (long)(0))) + (long)("_"))) + (long)(0)));
      head = (void*)((Liste*)t)->data[(long)2];
      if ((long)(((head == "saut_si_faux_abstrait") || (head == "saut_si_faux")))) {
        q = (void*)js_expr(t, 4, fi);
        js_emit_rel("CBZ", ((long)(((long)(((long)("OP") + (long)(0))) + (long)("_"))) + (long)(0)));
      } else {
        if ((long)((head == "saut"))) {
          js_emit_rel("B", ((long)(((long)(((long)("OP") + (long)(0))) + (long)("_"))) + (long)(0)));
        } else {
          if ((long)(((head == "retour") || (head == "retour_abstrait")))) {
            if ((long)(((head == "retour") && (((Liste*)t)->data[(long)3] == "vide")))) {
              js_mov(0, 0);
            } else {
              q = (void*)js_expr(t, 3, fi);
            }
            js_emit_rel("B", epi);
          } else {
            if ((long)(((head == "afficher") || (head == "afficher_abstrait")))) {
              q = (void*)3;
              while ((long)(((q < ((Liste*)t)->len) && (((Liste*)t)->data[(long)q] != ")")))) {
                q = (void*)js_expr(t, q, fi);
                js_emit_rel("BL", "PRINT");
              }
            } else {
              if ((long)(((head == "affect") || (head == "affect_ast")))) {
                slot = (void*)NULL;
                q = (void*)js_expr(t, 5, fi);
                js_emit(stroff(0, 31, js_slotoff(slot)));
              } else {
                if ((long)((head == "expr"))) {
                  q = (void*)js_expr(t, 3, fi);
                } else {
                  js_erreur(((long)("op non couverte : ") + (long)(head)));
                  return (void*)0;
                }
              }
            }
          }
        }
      }
    }
    j = (void*)((long)(j) + (long)(1));
  }
  js_mark(epi);
  js_emit(ldroff(30, 31, 0));
  js_emit(addi(31, 31, js_frame()));
  js_emit(RET_I());
  return (void*)1;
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
  void* nf = NULL;
  void* k = NULL;
  void* js_start = NULL;
  void* count = NULL;
  void* js_ops = NULL;
  void* t = NULL;
  void* ok = NULL;
  void* j = NULL;
  void* w = NULL;
  void* js_count = NULL;
  void* lig = NULL;
  void* start = NULL;
  void* head = NULL;
  void* fi = NULL;
  nf = (void*)js_parse_rir(rir);
  if ((long)((nf < 1))) {
    return (void*)js_erreur("aucune fonction");
  }
  if ((long)((js_fn_id("$principal") < 0))) {
    return (void*)js_erreur("pas de $principal");
  }
  fi = (void*)1;
  while ((long)((fi <= nf))) {
    start = (void*)((Liste*)js_start)->data[(long)fi];
    count = (void*)((Liste*)js_count)->data[(long)fi];
    j = (void*)1;
    while ((long)(((long)((j <= count)) + (long)(1)))) {
      lig = (void*)((Liste*)js_ops)->data[(long)((long)(((long)(start) + (long)(j))) - (long)(1))];
      if ((long)((js_debut(lig, "NOMS|") != 1))) {
        t = (void*)js_tokens(lig);
        head = (void*)((Liste*)t)->data[(long)2];
        ok = (void*)0;
        if ((long)(((((((((((head == "saut_si_faux_abstrait") || (head == "saut_si_faux")) || (head == "saut")) || (head == "retour")) || (head == "retour_abstrait")) || (head == "afficher")) || (head == "afficher_abstrait")) || (head == "affect")) || (head == "affect_ast")) || (head == "expr")))) {
          ok = (void*)1;
        }
        if ((long)((ok == 0))) {
          return (void*)js_erreur(((long)("op refusée : ") + (long)(head)));
        }
        k = (void*)1;
        while ((long)((k < ((Liste*)t)->len))) {
          w = (void*)((Liste*)t)->data[(long)k];
          if ((long)(((w == "(") || (w == ")")))) {
          } else {
            if ((long)(((((((w == "f") || (w == "s")) || (w == "b")) || (w == "c")) || (g4_pos(w, "/") >= 0)) || (or_dummy2(w) == 1)))) {
              return (void*)js_erreur(((long)("jeton refusé : ") + (long)(w)));
            }
          }
          k = (void*)((long)(k) + (long)(1));
        }
      }
      j = (void*)((long)(j) + (long)(1));
    }
    fi = (void*)((long)(fi) + (long)(1));
  }
  return (void*)1;
  return NULL;
}

void* or_dummy2(void* w) {
  return (void*)0;
  return NULL;
}

void* or_dummy(void* w) {
  void* i = NULL;
  void* c = NULL;
  if ((long)((((Liste*)w)->len == 0))) {
    return (void*)1;
  }
  i = (void*)0;
  while ((long)((i < ((Liste*)w)->len))) {
    c = (void*)NULL;
    if ((long)(((((((((((((((c < "0") || (c > "9")) && ((c < "a") || (c > "z"))) && ((c < "A") || (c > "Z"))) && (c != "_")) && (c != "$")) && (c != "+")) && (c != "-")) && (c != "*")) && (c != "/")) && (c != "<")) && (c != ">")) && (c != "=")) && (c != "!")))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)1;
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
  void* deb = NULL;
  void* r = NULL;
  void* p = NULL;
  void* n = NULL;
Liste* tmp239 = liste_new(1);
tmp239->data[0] = (long)"";
  r = (void*)tmp239;
  n = (void*)((Liste*)s)->len;
  deb = (void*)0;
  while ((long)((deb < n))) {
    p = (void*)mc_scan_pos(s, "\\n", deb);
    if ((long)((p < 0))) {
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
liste_joindre((Liste*)r, (long)0);
    r;
    deb = (void*)((long)(p) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* mc_scan_caracteres(void* s) {
Liste* tmp240 = liste_new(1);
tmp240->data[0] = (long)"";
  return (void*)tmp240;
  return NULL;
}

void* mc_hashes(void* src) {
  void* bloc = NULL;
  void* h2 = NULL;
  void* i = NULL;
  void* pas = NULL;
  void* h1 = NULL;
  void* bn = NULL;
  void* c = NULL;
  void* n = NULL;
  void* fin = NULL;
  void* j = NULL;
  n = (void*)((Liste*)src)->len;
  h1 = (void*)2166136261;
  h2 = (void*)5381;
  pas = (void*)64;
  i = (void*)0;
  while ((long)((i < n))) {
    fin = (void*)((long)(i) + (long)(pas));
    if ((long)((fin > n))) {
      fin = (void*)n;
    }
    bloc = (void*)NULL;
    bn = (void*)((Liste*)bloc)->len;
    j = (void*)0;
    while ((long)((j < bn))) {
      c = (void*)NULL;
      h1 = (void*)((long)(((long)(((long)(h1) + (long)(c))) * (long)(16777619))) % (long)(4294967296));
      h2 = (void*)((long)(((long)(((long)(h2) * (long)(33))) + (long)(c))) % (long)(4294967296));
      j = (void*)((long)(j) + (long)(1));
    }
    i = (void*)fin;
  }
  return (void*)((long)(((long)(((long)(((long)(0) + (long)("-"))) + (long)(0))) + (long)("-"))) + (long)(0));
  return NULL;
}

void* dossier_temp(void) {
  return (void*)"/tmp/opencode";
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
  return (void*)((long)(((long)(0) + (long)(":"))) + (long)(s));
  return NULL;
}

void* mc_dec(void* s, void* p) {
Liste* tmp241 = liste_new(1);
tmp241->data[0] = (long)"";
  return (void*)tmp241;
  return NULL;
}

void* mc_io_verifier_rejouer(void* meta) {
  void* r1 = NULL;
  void* tag = NULL;
  void* ok = NULL;
  void* r2 = NULL;
  void* p = NULL;
  void* i = NULL;
  void* d = NULL;
  void* n = NULL;
  n = (void*)((Liste*)meta)->len;
  if ((long)(((n < 1) || (0 != "#")))) {
    return (void*)0;
  }
  i = (void*)1;
  ok = (void*)1;
  while ((long)((i < n))) {
    tag = (void*)NULL;
    r1 = (void*)mc_dec(meta, ((long)(i) + (long)(1)));
    p = (void*)((Liste*)r1)->data[(long)1];
    r2 = (void*)mc_dec(meta, NULL);
    d = (void*)((Liste*)r2)->data[(long)1];
    i = (void*)NULL;
    if ((long)((tag == "R"))) {
      if ((long)((mc_hashes(NULL) != d))) {
        ok = (void*)0;
      }
    } else {
      if ((long)((tag == "W"))) {
        NULL;
      } else {
        if ((long)((tag == "T"))) {
          NULL;
        } else {
          ok = (void*)0;
        }
      }
    }
  }
  return (void*)ok;
  return NULL;
}

void* mc_count_mot(void* s, void* mot) {
  void* done = NULL;
  void* p = NULL;
  void* q = NULL;
  void* n = NULL;
  n = (void*)0;
  p = (void*)0;
  q = (void*)0;
  done = (void*)0;
  while ((long)(((!(done)) && (n < 10000)))) {
    q = (void*)mc_scan_pos(s, mot, p);
    if ((long)((q < 0))) {
      done = (void*)1;
    } else {
      n = (void*)((long)(n) + (long)(1));
      p = (void*)((long)(q) + (long)(((Liste*)mot)->len));
    }
  }
  return (void*)n;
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
Liste* tmp242 = liste_new(1);
tmp242->data[0] = (long)"";
  return (void*)tmp242;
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
  void* cmp = NULL;
  void* da = NULL;
  void* sb = NULL;
  void* w = NULL;
  void* db = NULL;
  void* fail = NULL;
  void* pp = NULL;
  void* nt = NULL;
  void* wb = NULL;
  void* res = NULL;
  void* av = NULL;
  void* sa = NULL;
  void* q = NULL;
  void* op = NULL;
  void* c = NULL;
  void* v = NULL;
  void* r = NULL;
  void* head = NULL;
  void* txt = NULL;
  void* nx = NULL;
  void* a = NULL;
  void* cmpd = NULL;
  void* b = NULL;
  void* uop = NULL;
  void* la = NULL;
Liste* tmp243 = liste_new(1);
tmp243->data[0] = (long)"";
  r = (void*)tmp243;
Liste* tmp244 = liste_new(1);
tmp244->data[0] = (long)"";
  fail = (void*)tmp244;
liste_joindre((Liste*)fail, (long)"!");
  fail;
liste_joindre((Liste*)fail, (long)0);
  fail;
  nt = (void*)((Liste*)t)->len;
  if ((long)((((p < 1) || (p >= nt)) || (((Liste*)t)->data[(long)p] != "(")))) {
    return (void*)fail;
  }
  head = (void*)((Liste*)t)->data[(long)((long)(p) + (long)(1))];
  q = (void*)((long)(p) + (long)(2));
Liste* tmp245 = liste_new(1);
tmp245->data[0] = (long)"";
  a = (void*)tmp245;
Liste* tmp246 = liste_new(1);
tmp246->data[0] = (long)"";
  b = (void*)tmp246;
Liste* tmp247 = liste_new(1);
tmp247->data[0] = (long)"";
  c = (void*)tmp247;
  nx = (void*)0;
  txt = (void*)"";
  v = (void*)0;
  w = (void*)0;
  res = (void*)"";
  if ((long)((head == "s"))) {
liste_joindre((Liste*)r, (long)((long)("s:") + (long)(mcce_unescape(((Liste*)t)->data[(long)q]))));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((head == "n"))) {
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(mcce_normdec(((Liste*)t)->data[(long)q]))));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((head == "b"))) {
liste_joindre((Liste*)r, (long)((long)("b:") + (long)(((Liste*)t)->data[(long)q])));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((head == "v"))) {
    txt = (void*)mcce_var(vars, ((Liste*)t)->data[(long)q]);
    if ((long)((((Liste*)txt)->len < 2))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)txt);
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "uni") || (head == "neg")))) {
    uop = (void*)"-";
    pp = (void*)q;
    if ((long)((head == "uni"))) {
      uop = (void*)((Liste*)t)->data[(long)q];
      pp = (void*)((long)(q) + (long)(1));
    }
    a = (void*)mcce_eval(t, pp, vars);
    if ((long)((0 == "!"))) {
      return (void*)fail;
    }
    q = (void*)NULL;
    if ((long)(((q >= nt) || (((Liste*)t)->data[(long)q] != ")")))) {
      return (void*)fail;
    }
    nx = (void*)((long)(q) + (long)(1));
    if ((long)(((uop == "-") && (0 == "n:")))) {
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(bneg(NULL))));
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    return (void*)fail;
  }
  if ((long)(((head != "app") && (head != "bin")))) {
    return (void*)fail;
  }
  op = (void*)((Liste*)t)->data[(long)q];
  q = (void*)((long)(q) + (long)(1));
  a = (void*)mcce_eval(t, q, vars);
  if ((long)((0 == "!"))) {
    return (void*)fail;
  }
  q = (void*)NULL;
  txt = (void*)((Liste*)a)->data[(long)1];
  res = (void*)NULL;
  v = (void*)mcce_int(NULL);
  if ((long)(((((res == "n:") && (v >= 999999999999999999)) && (!(((head == "app") && (((op == "min") || (op == "max")) || (op == "abs")))))) && (!((((head == "bin") && ((op == "+") || (op == "-"))) && (res == "n:"))))))) {
    return (void*)fail;
  }
Liste* tmp248 = liste_new(1);
tmp248->data[0] = (long)"";
  b = (void*)tmp248;
  if ((long)(((q < nt) && (((Liste*)t)->data[(long)q] == "(")))) {
    b = (void*)mcce_eval(t, q, vars);
    if ((long)((0 == "!"))) {
      return (void*)fail;
    }
    q = (void*)NULL;
  }
Liste* tmp249 = liste_new(1);
tmp249->data[0] = (long)"";
  c = (void*)tmp249;
  if ((long)(((((head == "app") && (op == "sous_chaine")) && (q < nt)) && (((Liste*)t)->data[(long)q] == "(")))) {
    c = (void*)mcce_eval(t, q, vars);
    if ((long)((0 == "!"))) {
      return (void*)fail;
    }
    q = (void*)NULL;
  }
  if ((long)(((q >= nt) || (((Liste*)t)->data[(long)q] != ")")))) {
    return (void*)fail;
  }
  nx = (void*)((long)(q) + (long)(1));
  if ((long)(((head == "app") && (op == "longueur")))) {
    if ((long)((res != "s:"))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(0)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "app") && (op == "ordre")))) {
    if ((long)((res != "s:"))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(0)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "app") && (op == "caractere")))) {
    if ((long)((res != "n:"))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)((long)("s:") + (long)(0)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "app") && (op == "chaine")))) {
    if ((long)((res != "n:"))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)((long)("s:") + (long)(0)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "app") && (op == "sous_chaine")))) {
    if ((long)((((res != "s:") || (((Liste*)b)->len < 2)) || (((Liste*)c)->len < 2)))) {
      return (void*)fail;
    }
    w = (void*)mcce_int(NULL);
    if ((long)((0 != "n:"))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)((long)("s:") + (long)(0)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "app") && (op == "abs")))) {
    if ((long)((res != "n:"))) {
      return (void*)fail;
    }
    da = (void*)NULL;
    av = (void*)babs(da);
    la = (void*)((Liste*)av)->len;
    if ((long)((la > 19))) {
liste_joindre((Liste*)r, (long)((long)("s:") + (long)(big_sci(av))));
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    if ((long)((la == 19))) {
      if ((long)((0 > 0))) {
liste_joindre((Liste*)r, (long)((long)("s:") + (long)(big_sci(av))));
        r;
liste_joindre((Liste*)r, (long)0);
        r;
        return (void*)r;
      }
    }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(bnorm(av))));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)(((head == "app") && ((op == "min") || (op == "max"))))) {
    if ((long)((res != "n:"))) {
      return (void*)fail;
    }
    if ((long)((((Liste*)b)->len < 2))) {
      return (void*)fail;
    }
    if ((long)((0 == "n:"))) {
      da = (void*)NULL;
      db = (void*)NULL;
      cmpd = (void*)NULL;
      if ((long)((op == "min"))) {
        if ((long)((cmpd <= 0))) {
liste_joindre((Liste*)r, (long)txt);
          r;
        } else {
liste_joindre((Liste*)r, (long)((Liste*)b)->data[(long)1]);
          r;
        }
      } else {
        if ((long)((cmpd >= 0))) {
liste_joindre((Liste*)r, (long)txt);
          r;
        } else {
liste_joindre((Liste*)r, (long)((Liste*)b)->data[(long)1]);
          r;
        }
      }
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    w = (void*)mcce_int(NULL);
    if ((long)((op == "min"))) {
      if ((long)((w < v))) {
        v = (void*)w;
      }
      w = (void*)v;
    } else {
      if ((long)((w > v))) {
        v = (void*)w;
      }
      w = (void*)v;
    }
    if ((long)(((w > 1000000000000) || (w < ((long)(0) - (long)(1000000000000)))))) {
      return (void*)fail;
    }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(0)));
    r;
liste_joindre((Liste*)r, (long)0);
    r;
    return (void*)r;
  }
  if ((long)((head == "bin"))) {
    sa = (void*)NULL;
    sb = (void*)"";
    wb = (void*)0;
    cmp = (void*)0;
    if ((long)((((Liste*)b)->len > 1))) {
      sb = (void*)NULL;
      wb = (void*)mcce_int(sb);
    }
    if ((long)((op == "+"))) {
      if ((long)(((res == "s:") && (0 == "s:")))) {
liste_joindre((Liste*)r, (long)((long)(((long)("s:") + (long)(sa))) + (long)(sb)));
        r;
liste_joindre((Liste*)r, (long)0);
        r;
        return (void*)r;
      }
      if ((long)(((res == "n:") && (0 == "n:")))) {
        if ((long)(((v < 999999999999999999) && (wb < 999999999999999999)))) {
          if ((long)(((((long)(v) + (long)(wb)) > 1000000000000) || (((long)(v) + (long)(wb)) < ((long)(0) - (long)(1000000000000)))))) {
            return (void*)fail;
          }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(0)));
          r;
liste_joindre((Liste*)r, (long)0);
          r;
          return (void*)r;
        }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(bnorm(badd(sa, sb)))));
        r;
liste_joindre((Liste*)r, (long)0);
        r;
        return (void*)r;
      }
      return (void*)fail;
    }
    if ((long)(((op == "-") || (op == "*")))) {
      if ((long)(((res != "n:") || (0 != "n:")))) {
        return (void*)fail;
      }
      if ((long)(((op == "-") && ((v >= 999999999999999999) || (wb >= 999999999999999999))))) {
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(bnorm(bsub(sa, sb)))));
        r;
liste_joindre((Liste*)r, (long)0);
        r;
        return (void*)r;
      }
      if ((long)((op == "-"))) {
        v = (void*)((long)(v) - (long)(wb));
      } else {
        v = (void*)((long)(v) * (long)(wb));
      }
      if ((long)(((v > 1000000000000) || (v < ((long)(0) - (long)(1000000000000)))))) {
        return (void*)fail;
      }
liste_joindre((Liste*)r, (long)((long)("n:") + (long)(0)));
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
    if ((long)(((((((op == "==") || (op == "!=")) || (op == "<")) || (op == ">")) || (op == "<=")) || (op == ">=")))) {
      cmp = (void*)0;
      if ((long)(((res == "s:") && (0 == "s:")))) {
        if ((long)((sa < sb))) {
          cmp = (void*)((long)(0) - (long)(1));
        }
        if ((long)((sa > sb))) {
          cmp = (void*)1;
        }
      } else {
        if ((long)(((res == "n:") && (0 == "n:")))) {
          if ((long)((v < wb))) {
            cmp = (void*)((long)(0) - (long)(1));
          }
          if ((long)((v > wb))) {
            cmp = (void*)1;
          }
        } else {
          return (void*)fail;
        }
      }
      v = (void*)0;
      if ((long)(((op == "==") && (cmp == 0)))) {
        v = (void*)1;
      }
      if ((long)(((op == "!=") && (cmp != 0)))) {
        v = (void*)1;
      }
      if ((long)(((op == "<") && (cmp < 0)))) {
        v = (void*)1;
      }
      if ((long)(((op == ">") && (cmp > 0)))) {
        v = (void*)1;
      }
      if ((long)(((op == "<=") && (cmp <= 0)))) {
        v = (void*)1;
      }
      if ((long)(((op == ">=") && (cmp >= 0)))) {
        v = (void*)1;
      }
liste_joindre((Liste*)r, (long)((long)("b:") + (long)(0)));
      r;
liste_joindre((Liste*)r, (long)0);
      r;
      return (void*)r;
    }
  }
  return (void*)fail;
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
  return (void*)mc_scan_lignes(src);
  return NULL;
}

void* mcce_src_arg(void* a, void* long_ok) {
  return (void*)"";
  return NULL;
}

void* mcce_src_args(void* s) {
Liste* tmp250 = liste_new(1);
tmp250->data[0] = (long)"";
  return (void*)tmp250;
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
  return (void*)0;
  return NULL;
}

void* mcf_eval(void* t, void* p, void* sv) {
Liste* tmp251 = liste_new(1);
tmp251->data[0] = (long)"";
  return (void*)tmp251;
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
Liste* tmp252 = liste_new(1);
tmp252->data[0] = (long)"";
  return (void*)tmp252;
  return NULL;
}

void* bud_idx(void* r) {
  return (void*)0;
  return NULL;
}

void* bud_acc(void* r) {
Liste* tmp253 = liste_new(1);
tmp253->data[0] = (long)"";
  return (void*)tmp253;
  return NULL;
}

void* bud_sceller(void* j, void* p) {
  void* r = NULL;
  void* i = NULL;
  void* n = NULL;
Liste* tmp254 = liste_new(1);
tmp254->data[0] = (long)NULL;
  r = (void*)tmp254;
  i = (void*)1;
  n = (void*)((Liste*)p)->len;
  while ((long)((i < n))) {
liste_joindre((Liste*)r, (long)((Liste*)p)->data[(long)i]);
    r;
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* bud_objet(void* t, void* i, void* prefix, void* acc) {
Liste* tmp255 = liste_new(1);
tmp255->data[0] = (long)"";
  return (void*)tmp255;
  return NULL;
}

void* bud_valeur(void* t, void* i, void* cle, void* acc) {
Liste* tmp256 = liste_new(1);
tmp256->data[0] = (long)"";
  return (void*)tmp256;
  return NULL;
}

void* bud_parse(void* txt) {
Liste* tmp257 = liste_new(1);
tmp257->data[0] = (long)"";
  return (void*)tmp257;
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
  void* k = NULL;
  void* eq = NULL;
  void* p = NULL;
  void* q = NULL;
  void* i = NULL;
  void* cle = NULL;
  void* eq2 = NULL;
  void* n = NULL;
  n = (void*)((Liste*)paires)->len;
  i = (void*)1;
  while ((long)((i < n))) {
    p = (void*)((Liste*)paires)->data[(long)i];
    eq = (void*)bud_pos_egale(p);
    if ((long)((eq < 0))) {
      NULL;
      return (void*)((long)(0) - (long)(1));
    }
    if ((long)(((eq == 0) || ((long)((eq == ((Liste*)p)->len)) - (long)(1))))) {
      NULL;
      return (void*)((long)(0) - (long)(2));
    }
    cle = (void*)NULL;
    k = (void*)((long)(i) + (long)(1));
    while ((long)((k < n))) {
      q = (void*)((Liste*)paires)->data[(long)k];
      eq2 = (void*)bud_pos_egale(q);
      if ((long)(((eq2 >= 0) && (0 == cle)))) {
        NULL;
        return (void*)((long)(0) - (long)(3));
      }
      k = (void*)((long)(k) + (long)(1));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* tx_ligne(void* ls, void* i) {
  return (void*)"";
  return NULL;
}

void* tx_trim(void* s) {
  void* i = NULL;
  void* n = NULL;
  void* j = NULL;
  n = (void*)((Liste*)s)->len;
  i = (void*)0;
  while ((long)(((i < n) && (((Liste*)s)->data[(long)i] == 0)))) {
    i = (void*)((long)(i) + (long)(1));
  }
  j = (void*)n;
  while ((long)(((j > i) && (((Liste*)s)->data[(long)((long)(j) - (long)(1))] == 0)))) {
    j = (void*)((long)(j) - (long)(1));
  }
  return (void*)NULL;
  return NULL;
}

void* tx_commence(void* s, void* p) {
  void* lp = NULL;
  lp = (void*)((Liste*)p)->len;
  if ((long)((((Liste*)s)->len < lp))) {
    return (void*)0;
  }
  return (void*)(0 == p);
  return NULL;
}

void* tx_lignes(void* s) {
  void* cur = NULL;
  void* r = NULL;
  void* i = NULL;
  void* c = NULL;
  void* n = NULL;
Liste* tmp258 = liste_new(1);
tmp258->data[0] = (long)"";
  r = (void*)tmp258;
  cur = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    c = (void*)NULL;
    if ((long)((c == "\\n"))) {
liste_joindre((Liste*)r, (long)cur);
      r;
      cur = (void*)"";
    } else {
      cur = (void*)((long)(cur) + (long)(c));
    }
    i = (void*)((long)(i) + (long)(1));
  }
liste_joindre((Liste*)r, (long)cur);
  r;
  return (void*)r;
  return NULL;
}

void* tx_mot(void* s, void* i) {
  void* r = NULL;
  void* c = NULL;
  r = (void*)"";
  while ((long)((i < ((Liste*)s)->len))) {
    c = (void*)NULL;
    if ((long)((c == 0))) {
      return (void*)r;
    }
    r = (void*)((long)(r) + (long)(c));
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)r;
  return NULL;
}

void* tx_mot_suiv(void* s, void* i) {
  return (void*)0;
  return NULL;
}

void* tx_tokens(void* s) {
Liste* tmp259 = liste_new(1);
tmp259->data[0] = (long)"";
  return (void*)tmp259;
  return NULL;
}

void* tx_res(void* txt, void* pos) {
Liste* tmp260 = liste_new(1);
tmp260->data[0] = (long)"";
  return (void*)tmp260;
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
  return (void*)"";
  return NULL;
}

void* tx_token(void* tk, void* i) {
  return (void*)"";
  return NULL;
}

void* tx_suit(void* tk, void* q) {
  void* n = NULL;
  void* z = NULL;
  n = (void*)((Liste*)tk)->len;
  z = (void*)q;
  while ((long)(((z < n) && (tx_token(tk, z) != ")")))) {
    z = (void*)((long)(z) + (long)(1));
  }
  if ((long)((z < n))) {
    z = (void*)((long)(z) + (long)(1));
  }
  return (void*)z;
  return NULL;
}

void* tx_expr(void* tk, void* p, void* c) {
Liste* tmp261 = liste_new(1);
tmp261->data[0] = (long)"";
  return (void*)tmp261;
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
  void* i = NULL;
  void* s = NULL;
  void* mot = NULL;
  s = (void*)"";
  i = (void*)0;
  mot = (void*)"  ";
  if ((long)((c == "py"))) {
    mot = (void*)"  ";
  }
  while ((long)((i < n))) {
    s = (void*)((long)(s) + (long)(mot));
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)s;
  return NULL;
}

void* tx_instr(void* l, void* c, void* indent, void* noms) {
  return (void*)"";
  return NULL;
}

void* tx_table_noms(void* l) {
Liste* tmp262 = liste_new(1);
tmp262->data[0] = (long)"";
  return (void*)tmp262;
  return NULL;
}

void* tx_slot_nom(void* nom, void* tab) {
  return (void*)"";
  return NULL;
}

void* tx_remplace_noms(void* s, void* tab) {
  void* nom = NULL;
  void* r = NULL;
  void* i = NULL;
  void* num = NULL;
  void* n = NULL;
  void* j = NULL;
  r = (void*)"";
  i = (void*)0;
  n = (void*)((Liste*)s)->len;
  while ((long)((i < n))) {
    if ((long)((0 == "(v "))) {
      j = (void*)((long)(i) + (long)(3));
      nom = (void*)"";
      while ((long)(((j < n) && (0 != ")")))) {
        nom = (void*)((long)(nom) + (long)(0));
        j = (void*)((long)(j) + (long)(1));
      }
      num = (void*)tx_slot_nom(nom, tab);
      if ((long)((((Liste*)num)->len > 0))) {
        r = (void*)((long)(((long)(((long)(r) + (long)("(slot "))) + (long)(num))) + (long)(")"));
      } else {
        r = (void*)((long)(((long)(((long)(r) + (long)("(v "))) + (long)(nom))) + (long)(")"));
      }
      i = (void*)((long)(j) + (long)(1));
    } else {
      r = (void*)((long)(r) + (long)(0));
      i = (void*)((long)(i) + (long)(1));
    }
  }
  return (void*)r;
  return NULL;
}

void* tx_init_params(void* params, void* noms, void* c) {
  void* nom = NULL;
  void* s = NULL;
  void* i = NULL;
  void* num = NULL;
  void* fin = NULL;
  s = (void*)"";
  fin = (void*)";";
  if ((long)((c == "py"))) {
    fin = (void*)"";
  }
  i = (void*)1;
  while ((long)((i < ((Liste*)params)->len))) {
    num = (void*)tx_slot_nom(((Liste*)params)->data[(long)i], noms);
    nom = (void*)tx_nom(((Liste*)params)->data[(long)i]);
    if ((long)((((Liste*)num)->len > 0))) {
      s = (void*)((long)(((long)(((long)(((long)(((long)(((long)(s) + (long)("  s"))) + (long)(num))) + (long)(" = "))) + (long)(nom))) + (long)(fin))) + (long)("\\n"));
    }
    i = (void*)((long)(i) + (long)(1));
  }
  return (void*)s;
  return NULL;
}

void* tx_fonction(void* nom, void* params, void* slots, void* ops, void* c, void* noms) {
  return (void*)"";
  return NULL;
}

void* tx_emettre(void* rir, void* c) {
  void* nom = NULL;
  void* nj = NULL;
  void* k = NULL;
  void* i = NULL;
  void* pp = NULL;
  void* params = NULL;
  void* lj = NULL;
  void* noms = NULL;
  void* j = NULL;
  void* ls = NULL;
  void* slots = NULL;
  void* n = NULL;
  void* est = NULL;
  void* out = NULL;
  void* l = NULL;
  void* fin = NULL;
  void* ops = NULL;
  ls = (void*)tx_lignes(rir);
  n = (void*)((Liste*)ls)->len;
  out = (void*)"";
  i = (void*)1;
  while ((long)((i < n))) {
    l = (void*)tx_trim(tx_ligne(ls, i));
    if ((long)(tx_commence(l, "fonction "))) {
      nom = (void*)tx_mot(l, ((Liste*)"fonction ")->len);
Liste* tmp263 = liste_new(1);
tmp263->data[0] = (long)"";
      params = (void*)tmp263;
      slots = (void*)0;
Liste* tmp264 = liste_new(1);
tmp264->data[0] = (long)"";
      ops = (void*)tmp264;
Liste* tmp265 = liste_new(1);
tmp265->data[0] = (long)"";
      noms = (void*)tmp265;
      j = (void*)((long)(i) + (long)(1));
      while ((long)(((j < n) && (tx_commence(tx_trim(tx_ligne(ls, j)), "fonction ") == 0)))) {
        lj = (void*)tx_trim(tx_ligne(ls, j));
        if ((long)(tx_commence(lj, "param "))) {
          pp = (void*)tx_mot(lj, ((Liste*)"param ")->len);
liste_joindre((Liste*)params, (long)pp);
          params;
        }
        if ((long)(tx_commence(lj, "n_slots "))) {
          slots = (void*)NULL;
        }
        if ((long)(tx_commence(lj, "noms "))) {
          noms = (void*)tx_table_noms(lj);
        }
        nj = (void*)tx_mot(lj, 0);
        est = (void*)1;
        k = (void*)0;
        while ((long)((k < ((Liste*)nj)->len))) {
          if ((long)(((((Liste*)nj)->data[(long)k] < 0) || (((Liste*)nj)->data[(long)k] > 9)))) {
            est = (void*)0;
          }
          k = (void*)((long)(k) + (long)(1));
        }
        if ((long)((est == 1))) {
liste_joindre((Liste*)ops, (long)lj);
          ops;
        }
        j = (void*)((long)(j) + (long)(1));
      }
      out = (void*)((long)(out) + (long)(tx_fonction(nom, params, slots, ops, c, noms)));
      i = (void*)j;
    } else {
      i = (void*)((long)(i) + (long)(1));
    }
  }
  fin = (void*)"\\n";
  if ((long)((c == "py"))) {
    fin = (void*)((long)(fin) + (long)("\\nv_principal()\\n"));
  } else {
    if ((long)((c == "c"))) {
      fin = (void*)((long)(fin) + (long)("\\nint main(void) { RV r = v_principal(); (void)r; return 0; }\\n"));
    } else {
      fin = (void*)((long)(fin) + (long)("\\nv_principal();\\n"));
    }
  }
  return (void*)((long)(((long)(((long)(tx_preamble(c)) + (long)("\\n"))) + (long)(out))) + (long)(fin));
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
  return (void*)"";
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
  void* r = NULL;
  void* p = NULL;
  void* n = NULL;
  void* j = NULL;
Liste* tmp266 = liste_new(1);
tmp266->data[0] = (long)"";
  r = (void*)tmp266;
  n = (void*)((Liste*)s)->len;
  j = (void*)0;
  while ((long)(((j < n) && (0 != "|")))) {
    j = (void*)((long)(j) + (long)(1));
  }
  if ((long)((j >= n))) {
liste_joindre((Liste*)r, (long)s);
    r;
liste_joindre((Liste*)r, (long)"");
    r;
liste_joindre((Liste*)r, (long)"");
    r;
    return (void*)r;
  }
liste_joindre((Liste*)r, (long)0);
  r;
  p = (void*)((long)(j) + (long)(1));
  j = (void*)p;
  while ((long)(((j < n) && (0 != "|")))) {
    j = (void*)((long)(j) + (long)(1));
  }
liste_joindre((Liste*)r, (long)0);
  r;
  if ((long)((j < n))) {
liste_joindre((Liste*)r, (long)0);
    r;
  } else {
liste_joindre((Liste*)r, (long)"");
    r;
  }
  return (void*)r;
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
  return (void*)"";
  return NULL;
}

void* rvm_ip(void* s) {
  return (void*)NULL;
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
  void* rvm_b = NULL;
  return (void*)((Liste*)rvm_b)->data[(long)((long)(1) + (long)(p))];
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
  return (void*)"";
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
  void* rvm_env = NULL;
liste_joindre((Liste*)rvm_env, (long)((long)(rvm_pack(nom)) + (long)(rvm_pack(val))));
  rvm_env;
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
  void* garde = NULL;
  void* r = NULL;
  void* st = NULL;
  void* q = NULL;
  void* v = NULL;
  r = (void*)"";
  r = (void*)"";
  q = (void*)p;
  st = (void*)0;
  garde = (void*)0;
  while ((long)((((q < fin) && (st == 0)) && (garde < 100000000)))) {
    r = (void*)rvm_instr(q, base, prof);
    q = (void*)rvm_ip(r);
    st = (void*)rvm_i2(r);
    garde = (void*)((long)(garde) + (long)(1));
  }
  v = (void*)"";
  if ((long)((((Liste*)r)->len >= 20))) {
    v = (void*)rvm_v2(r);
  }
  return (void*)((long)(((long)(rvm_p10(q)) + (long)(rvm_p10(st)))) + (long)(v));
  return NULL;
}

void* rvm_call_fn(void* fi, void* args, void* prof) {
  return (void*)"";
  return NULL;
}

void* rvm_instr(void* p, void* base, void* prof) {
  void* nom = NULL;
  void* da = NULL;
  void* fs = NULL;
  void* garde = NULL;
  void* cont = NULL;
  void* ds = NULL;
  void* key = NULL;
  void* i = NULL;
  void* db = NULL;
  void* court = NULL;
  void* test_p = NULL;
  void* dv = NULL;
  void* fm = NULL;
  void* di = NULL;
  void* fa = NULL;
  void* q = NULL;
  void* fc = NULL;
  void* fmv = NULL;
  void* v = NULL;
  void* fi = NULL;
  void* dc = NULL;
  void* tag = NULL;
  void* cur = NULL;
  void* re = NULL;
  void* r = NULL;
  void* rr = NULL;
  void* tr = NULL;
  void* n = NULL;
  void* fb = NULL;
  void* pn = NULL;
  void* tv = NULL;
  void* b = NULL;
  void* lu = NULL;
  void* rvm_env = NULL;
  void* st = NULL;
  void* test = NULL;
  void* d = NULL;
  void* val = NULL;
  tag = (void*)rvm_octet(p);
  q = (void*)((long)(p) + (long)(1));
  r = (void*)"";
  n = (void*)0;
  b = (void*)0;
  v = (void*)"v:";
  st = (void*)0;
  if ((long)((tag == 1))) {
    r = (void*)rvm_u32(q);
    n = (void*)rvm_ival(r);
    q = (void*)rvm_ip(r);
    i = (void*)0;
    while ((long)((i < n))) {
      re = (void*)rvm_eval(q, base, prof);
      show(rvm_iv(re));
      q = (void*)rvm_ip(re);
      i = (void*)((long)(i) + (long)(1));
    }
    q = (void*)((long)(q) + (long)(4));
  } else {
    if ((long)((tag == 2))) {
      r = (void*)rvm_str(q);
      nom = (void*)rvm_iv(r);
      q = (void*)rvm_ip(r);
      q = (void*)((long)(((long)(q) + (long)(1))) + (long)(4));
      lu = (void*)NULL;
      v = (void*)vs(lu);
      rvm_lier(nom, v);
    } else {
      if ((long)((tag == 3))) {
        r = (void*)rvm_str(q);
        nom = (void*)rvm_iv(r);
        q = (void*)rvm_ip(r);
        re = (void*)rvm_eval(q, base, prof);
        v = (void*)rvm_iv(re);
        q = (void*)((long)(rvm_ip(re)) + (long)(4));
        rvm_lier(nom, v);
      } else {
        if ((long)((tag == 4))) {
          r = (void*)rvm_str(q);
          nom = (void*)rvm_iv(r);
          q = (void*)rvm_ip(r);
          re = (void*)rvm_eval(q, base, prof);
          key = (void*)rvm_iv(re);
          q = (void*)rvm_ip(re);
          re = (void*)rvm_eval(q, base, prof);
          val = (void*)rvm_iv(re);
          q = (void*)((long)(rvm_ip(re)) + (long)(4));
          cur = (void*)rvm_lookup(nom, base);
          if ((long)((vtag(cur) == "t"))) {
            cur = (void*)tab_set(cur, val_str(key), val);
          }
          rvm_lier(nom, cur);
        } else {
          if ((long)((tag == 5))) {
            test_p = (void*)q;
            re = (void*)rvm_eval(q, base, prof);
            test = (void*)rvm_iv(re);
            q = (void*)rvm_ip(re);
            r = (void*)rvm_u32(q);
            n = (void*)rvm_ival(r);
            q = (void*)rvm_ip(r);
            da = (void*)q;
            fa = (void*)rvm_skip_instrs(q, n);
            q = (void*)fa;
            r = (void*)rvm_bool(q);
            b = (void*)rvm_ival(r);
            q = (void*)rvm_ip(r);
            ds = (void*)q;
            fs = (void*)q;
            if ((long)((b == 1))) {
              r = (void*)rvm_u32(q);
              n = (void*)rvm_ival(r);
              q = (void*)rvm_ip(r);
              ds = (void*)q;
              fs = (void*)rvm_skip_instrs(q, n);
              q = (void*)fs;
            }
            q = (void*)((long)(q) + (long)(4));
            if ((long)(val_truth(test))) {
              rr = (void*)rvm_exec(da, fa, base, prof);
              st = (void*)rvm_i2(rr);
              v = (void*)rvm_v2(rr);
            } else {
              if ((long)((b == 1))) {
                rr = (void*)rvm_exec(ds, fs, base, prof);
                st = (void*)rvm_i2(rr);
                v = (void*)rvm_v2(rr);
              }
            }
          } else {
            if ((long)((tag == 6))) {
              test_p = (void*)q;
              re = (void*)rvm_eval(q, base, prof);
              q = (void*)rvm_ip(re);
              r = (void*)rvm_u32(q);
              n = (void*)rvm_ival(r);
              q = (void*)rvm_ip(r);
              dc = (void*)q;
              fc = (void*)rvm_skip_instrs(q, n);
              q = (void*)((long)(fc) + (long)(4));
              garde = (void*)0;
              cont = (void*)1;
              while ((long)(((cont && (st == 0)) && (garde < 10000000)))) {
                tr = (void*)rvm_eval(test_p, base, prof);
                tv = (void*)rvm_iv(tr);
                cont = (void*)val_truth(tv);
                if ((long)(cont)) {
                  rr = (void*)rvm_exec(dc, fc, base, prof);
                  st = (void*)rvm_i2(rr);
                  v = (void*)rvm_v2(rr);
                }
                garde = (void*)((long)(garde) + (long)(1));
              }
            } else {
              if ((long)((tag == 7))) {
                r = (void*)rvm_str(q);
                nom = (void*)rvm_iv(r);
                q = (void*)rvm_ip(r);
                re = (void*)rvm_eval(q, base, prof);
                dv = (void*)rvm_iv(re);
                d = (void*)val_str(dv);
                q = (void*)rvm_ip(re);
                re = (void*)rvm_eval(q, base, prof);
                fmv = (void*)rvm_iv(re);
                fm = (void*)val_str(fmv);
                q = (void*)rvm_ip(re);
                r = (void*)rvm_u32(q);
                n = (void*)rvm_ival(r);
                q = (void*)rvm_ip(r);
                dc = (void*)q;
                fc = (void*)rvm_skip_instrs(q, n);
                q = (void*)((long)(fc) + (long)(4));
                court = (void*)0;
                di = (void*)0;
                fi = (void*)0;
                if ((long)(((((Liste*)d)->len <= 18) && (((Liste*)fm)->len <= 18)))) {
                  di = (void*)NULL;
                  fi = (void*)NULL;
                  if ((long)(((0 == d) && (0 == fm)))) {
                    court = (void*)1;
                  }
                }
                if ((long)(court)) {
                  pn = (void*)rvm_pack(nom);
liste_joindre((Liste*)rvm_env, (long)((long)(pn) + (long)(rvm_pack(((long)("i:") + (long)(0))))));
                  rvm_env;
                  while ((long)((((di < fi) && (st == 0)) && (garde < 10000000)))) {
                    rr = (void*)rvm_exec(dc, fc, base, prof);
                    st = (void*)rvm_i2(rr);
                    v = (void*)rvm_v2(rr);
                    di = (void*)((long)(di) + (long)(1));
liste_joindre((Liste*)rvm_env, (long)((long)(pn) + (long)(rvm_pack(((long)("i:") + (long)(0))))));
                    rvm_env;
                    garde = (void*)((long)(garde) + (long)(1));
                  }
                  d = (void*)NULL;
                } else {
                  while ((long)((((0 < 0) && (st == 0)) && (garde < 10000000)))) {
                    rr = (void*)rvm_exec(dc, fc, base, prof);
                    st = (void*)rvm_i2(rr);
                    v = (void*)rvm_v2(rr);
                    d = (void*)badd(d, "1");
                    rvm_lier(nom, vi(d));
                    garde = (void*)((long)(garde) + (long)(1));
                  }
                }
              } else {
                if ((long)((tag == 8))) {
                  r = (void*)rvm_bool(q);
                  b = (void*)rvm_ival(r);
                  q = (void*)rvm_ip(r);
                  v = (void*)"v:";
                  if ((long)((b == 1))) {
                    re = (void*)rvm_eval(q, base, prof);
                    v = (void*)rvm_iv(re);
                    q = (void*)rvm_ip(re);
                  }
                  q = (void*)((long)(q) + (long)(4));
                  st = (void*)1;
                } else {
                  if ((long)((tag == 9))) {
                    re = (void*)rvm_eval(q, base, prof);
                    q = (void*)rvm_ip(re);
                  } else {
                    if ((long)((tag == 10))) {
                      r = (void*)rvm_u32(q);
                      n = (void*)rvm_ival(r);
                      q = (void*)rvm_ip(r);
                      db = (void*)q;
                      fb = (void*)rvm_skip_instrs(q, n);
                      rr = (void*)rvm_exec(db, fb, base, prof);
                      st = (void*)rvm_i2(rr);
                      v = (void*)rvm_v2(rr);
                      q = (void*)fb;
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
                          dc = (void*)q;
                          fc = (void*)rvm_skip_instrs(q, n);
                          rr = (void*)rvm_exec(dc, fc, base, prof);
                          st = (void*)rvm_i2(rr);
                          v = (void*)rvm_v2(rr);
                          q = (void*)fc;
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
                            re = (void*)rvm_eval(q, base, prof);
                            q = (void*)((long)(rvm_ip(re)) + (long)(4));
                            v = (void*)rvm_iv(re);
                            st = (void*)2;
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
  return (void*)((long)(((long)(rvm_p10(q)) + (long)(rvm_p10(st)))) + (long)(v));
  return NULL;
}

void* rvm_charger(void* chemin) {
  void* nom = NULL;
  void* nsig = NULL;
  void* rvm_b = NULL;
  void* rvm_fn_par = NULL;
  void* rvm_fn_deb = NULL;
  void* i = NULL;
  void* nimp = NULL;
  void* params = NULL;
  void* q = NULL;
  void* nins = NULL;
  void* nb = NULL;
  void* j = NULL;
  void* deb = NULL;
  void* r = NULL;
  void* npar = NULL;
  void* oct = NULL;
  void* txt = NULL;
  void* rvm_fn_nom = NULL;
  void* pn = NULL;
  void* present = NULL;
  void* rvm_fn_fin = NULL;
  void* rvm_principal = NULL;
  void* fin = NULL;
  void* version = NULL;
  txt = (void*)NULL;
  if ((long)((((Liste*)txt)->len == 0))) {
    return (void*)((long)("ERR:rose rvm : lecture impossible : ") + (long)(chemin));
  }
  oct = (void*)u_bytes(txt);
  i = (void*)0;
  while ((long)((i < 0))) {
liste_joindre((Liste*)rvm_b, (long)u_get(oct, i));
    rvm_b;
    i = (void*)((long)(i) + (long)(1));
  }
  nb = (void*)NULL;
  if ((long)((nb < 10))) {
    return (void*)"ERR:bytecode Rose : fichier tronqué";
  }
  i = (void*)0;
  while ((long)((i < 6))) {
    if ((long)((rvm_octet(i) != 0))) {
      return (void*)"ERR:bytecode Rose : magic `ROSEBC` absent";
    }
    i = (void*)((long)(i) + (long)(1));
  }
  r = (void*)rvm_u32(6);
  version = (void*)rvm_ival(r);
  if ((long)((version != 3))) {
    return (void*)"ERR:bytecode Rose : version non supportée (attendu 3)";
  }
  q = (void*)10;
  r = (void*)rvm_u32(q);
  nimp = (void*)rvm_ival(r);
  q = (void*)rvm_ip(r);
  i = (void*)0;
  while ((long)((i < nimp))) {
    r = (void*)rvm_str(q);
    q = (void*)rvm_ip(r);
    i = (void*)((long)(i) + (long)(1));
  }
  r = (void*)rvm_u32(q);
  nsig = (void*)rvm_ival(r);
  q = (void*)rvm_ip(r);
  i = (void*)0;
  while ((long)((i < nsig))) {
    r = (void*)rvm_str(q);
    nom = (void*)rvm_iv(r);
    q = (void*)rvm_ip(r);
    r = (void*)rvm_u32(q);
    npar = (void*)rvm_ival(r);
    q = (void*)rvm_ip(r);
    params = (void*)"";
    j = (void*)0;
    while ((long)((j < npar))) {
      r = (void*)rvm_str(q);
      pn = (void*)rvm_iv(r);
      params = (void*)((long)(params) + (long)(rvm_pack(pn)));
      q = (void*)rvm_ip(r);
      q = (void*)((long)(q) + (long)(2));
      j = (void*)((long)(j) + (long)(1));
    }
    q = (void*)((long)(q) + (long)(2));
    r = (void*)rvm_bool(q);
    q = (void*)rvm_ip(r);
    r = (void*)rvm_bool(q);
    present = (void*)rvm_ival(r);
    q = (void*)rvm_ip(r);
    deb = (void*)q;
    fin = (void*)q;
    if ((long)((present == 1))) {
      r = (void*)rvm_u32(q);
      nins = (void*)rvm_ival(r);
      q = (void*)rvm_ip(r);
      deb = (void*)q;
      fin = (void*)rvm_skip_instrs(q, nins);
      q = (void*)fin;
    }
    r = (void*)rvm_str(q);
    q = (void*)rvm_ip(r);
    r = (void*)rvm_str(q);
    q = (void*)rvm_ip(r);
    r = (void*)rvm_str(q);
    q = (void*)rvm_ip(r);
    r = (void*)rvm_u32(q);
    q = (void*)rvm_ip(r);
liste_joindre((Liste*)rvm_fn_nom, (long)nom);
    rvm_fn_nom;
liste_joindre((Liste*)rvm_fn_deb, (long)deb);
    rvm_fn_deb;
liste_joindre((Liste*)rvm_fn_fin, (long)fin);
    rvm_fn_fin;
liste_joindre((Liste*)rvm_fn_par, (long)params);
    rvm_fn_par;
    i = (void*)((long)(i) + (long)(1));
  }
  r = (void*)rvm_u32(q);
  nins = (void*)rvm_ival(r);
  q = (void*)rvm_ip(r);
liste_joindre((Liste*)rvm_principal, (long)q);
  rvm_principal;
liste_joindre((Liste*)rvm_principal, (long)rvm_skip_instrs(q, nins));
  rvm_principal;
  return (void*)"OK";
  return NULL;
}

void* rvm_run(void* chemin) {
  return (void*)0;
  return NULL;
}

void* cn_code_op(void* nom) {
  if ((long)((nom == "imm"))) {
    return (void*)1;
  }
  if ((long)((nom == "mov"))) {
    return (void*)2;
  }
  if ((long)((nom == "syscall"))) {
    return (void*)14;
  }
  if ((long)((nom == "ret"))) {
    return (void*)13;
  }
  return (void*)((long)(0) - (long)(1));
  return NULL;
}

void* bu_noms_ops(void) {
Liste* tmp267 = liste_new(1);
tmp267->data[0] = (long)"";
  return (void*)tmp267;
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
  void* p = NULL;
Liste* tmp268 = liste_new(1);
tmp268->data[0] = (long)((long)("nom=") + (long)(nom));
  p = (void*)tmp268;
liste_joindre((Liste*)p, (long)"famille=6");
  p;
liste_joindre((Liste*)p, (long)"largeur_operande=8");
  p;
liste_joindre((Liste*)p, (long)"prefixe_reg=72");
  p;
liste_joindre((Liste*)p, (long)"syscall_opcode=15");
  p;
liste_joindre((Liste*)p, (long)"syscall_code=5");
  p;
liste_joindre((Liste*)p, (long)"enveloppe=brut");
  p;
  return (void*)p;
  return NULL;
}

void* bu_sequence(void) {
Liste* tmp269 = liste_new(1);
tmp269->data[0] = (long)0;
  return (void*)tmp269;
  return NULL;
}

void* bu_operation(void* nom, void* args) {
  return (void*)0;
  return NULL;
}

void* cn_le(void* v, void* nb, void* r) {
  void* k = NULL;
  void* x = NULL;
  void* o = NULL;
  x = (void*)v;
  k = (void*)0;
  while ((long)((k < nb))) {
    o = (void*)((long)(x) % (long)(256));
    if ((long)((o < 0))) {
      o = (void*)((long)(o) + (long)(256));
    }
liste_joindre((Liste*)r, (long)o);
    r;
    x = (void*)NULL;
    k = (void*)((long)(k) + (long)(1));
  }
  return (void*)((long)(((Liste*)r)->len) - (long)(1));
  return NULL;
}

void* bu_traduire(void* seq, void* cible) {
Liste* tmp270 = liste_new(1);
tmp270->data[0] = (long)0;
  return (void*)tmp270;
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
Liste* tmp271 = liste_new(1);
tmp271->data[0] = (long)0;
  return (void*)tmp271;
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
  void* var_vals = NULL;
  void* nb_vars = NULL;
  void* op_n1_est_var = NULL;
  void* nb_pad8 = NULL;
  void* op_fin2 = NULL;
  void* i = NULL;
  void* adr_immlo = NULL;
  void* ET_EXEC = NULL;
  void* lvv = NULL;
  void* ELFOSABI_SYSV = NULL;
  void* PT_LOAD = NULL;
  void* fsz = NULL;
  void* kv = NULL;
  void* PF_X = NULL;
  void* EV_CURRENT = NULL;
  void* pad = NULL;
  void* rose_var_vv = NULL;
  void* EM_AARCH64 = NULL;
  void* TEXT_ADDR = NULL;
  void* nb_mots = NULL;
  void* BASE_ADDR = NULL;
  void* PF_R = NULL;
  void* oc2 = NULL;
  void* adr_bytes = NULL;
  void* lg_cs = NULL;
  void* op_fin1 = NULL;
  void* op_n1_val_trouve = NULL;
  void* len_texte = NULL;
  void* iq = NULL;
  void* op_idx = NULL;
  void* op_a2 = NULL;
  void* op_a1 = NULL;
  void* op_n2_val_trouve = NULL;
  void* est_op = NULL;
  void* cv = NULL;
  void* op_fin_ok = NULL;
  void* data_addr = NULL;
  void* ivv = NULL;
  void* cc = NULL;
  void* oc = NULL;
  void* op_idx2 = NULL;
  void* nb_code = NULL;
  void* vn = NULL;
  void* oe = NULL;
  void* adr_immhi = NULL;
  void* vvnum = NULL;
  void* op_sym = NULL;
  void* ELFMAG = NULL;
  void* rose_var_vi = NULL;
  void* var_noms = NULL;
  void* op_n2 = NULL;
  void* op_n1 = NULL;
  void* out_p = NULL;
  void* ip = NULL;
  void* adr_op = NULL;
  void* lg_txt = NULL;
  void* ELFCLASS64 = NULL;
  void* TEXT_OFFSET = NULL;
  void* out = NULL;
  void* kc = NULL;
  void* ELFDATA2LSB = NULL;
  void* PF_W = NULL;
  void* code = NULL;
  void* opcode_x2 = NULL;
  void* op_n2_est_var = NULL;
  void* est_code = NULL;
  nb_vars = (void*)0;
Liste* tmp272 = liste_new(1);
tmp272->data[0] = (long)"";
  var_noms = (void*)tmp272;
Liste* tmp273 = liste_new(1);
tmp273->data[0] = (long)"";
  var_vals = (void*)tmp273;
Liste* tmp274 = liste_new(1);
tmp274->data[0] = (long)"";
  out_p = (void*)tmp274;
  ELFMAG = (void*)"ELF";
  ELFCLASS64 = (void*)2;
  ELFDATA2LSB = (void*)1;
  EV_CURRENT = (void*)1;
  ELFOSABI_SYSV = (void*)0;
  ET_EXEC = (void*)2;
  EM_AARCH64 = (void*)183;
  PT_LOAD = (void*)1;
  PF_R = (void*)4;
  PF_W = (void*)2;
  PF_X = (void*)1;
  BASE_ADDR = (void*)4194304;
  TEXT_OFFSET = (void*)4096;
  TEXT_ADDR = (void*)4198400;
  est_op = (void*)0;
  op_n1 = (void*)0;
  op_n2 = (void*)0;
  op_sym = (void*)"";
  oe = (void*)((Liste*)expr_texte)->len;
  op_idx = (void*)0;
  while ((long)(((op_idx < oe) && (0 == " ")))) {
    op_idx = (void*)((long)(op_idx) + (long)(1));
  }
  op_a1 = (void*)"";
  op_fin1 = (void*)0;
  while ((long)(((op_idx < oe) && (op_fin1 == 0)))) {
    oc = (void*)NULL;
    if ((long)((((((oc >= "0") && (oc <= "9")) || ((oc >= "a") && (oc <= "z"))) || ((oc >= "A") && (oc <= "Z"))) || (oc == "_")))) {
      op_a1 = (void*)((long)(op_a1) + (long)(oc));
      op_idx = (void*)((long)(op_idx) + (long)(1));
    } else {
      op_fin1 = (void*)1;
    }
  }
  if ((long)((((Liste*)op_a1)->len > 0))) {
    op_n1 = (void*)0;
    op_n1_est_var = (void*)0;
    op_n1_val_trouve = (void*)0;
    if ((long)(((0 >= "0") && (0 <= "9")))) {
      op_n1 = (void*)NULL;
      op_n1_est_var = (void*)0;
      op_n1_val_trouve = (void*)1;
    } else {
      vn = (void*)1;
      while ((long)((vn <= nb_vars))) {
        if ((long)((((Liste*)var_noms)->data[(long)vn] == op_a1))) {
          op_n1 = (void*)NULL;
          op_n1_est_var = (void*)1;
          op_n1_val_trouve = (void*)1;
          vn = (void*)((long)(nb_vars) + (long)(1));
        } else {
          vn = (void*)((long)(vn) + (long)(1));
        }
      }
    }
    if ((long)((op_n1_val_trouve == 1))) {
      while ((long)(((op_idx < oe) && (0 == " ")))) {
        op_idx = (void*)((long)(op_idx) + (long)(1));
      }
      op_sym = (void*)NULL;
      if ((long)(((op_sym == "+") || (op_sym == "-")))) {
        op_idx = (void*)((long)(op_idx) + (long)(1));
        while ((long)(((op_idx < oe) && (0 == " ")))) {
          op_idx = (void*)((long)(op_idx) + (long)(1));
        }
        op_a2 = (void*)"";
        op_fin2 = (void*)0;
        while ((long)(((op_idx < oe) && (op_fin2 == 0)))) {
          oc = (void*)NULL;
          if ((long)((((((oc >= "0") && (oc <= "9")) || ((oc >= "a") && (oc <= "z"))) || ((oc >= "A") && (oc <= "Z"))) || (oc == "_")))) {
            op_a2 = (void*)((long)(op_a2) + (long)(oc));
            op_idx = (void*)((long)(op_idx) + (long)(1));
          } else {
            op_fin2 = (void*)1;
          }
        }
        if ((long)((((Liste*)op_a2)->len > 0))) {
          op_n2 = (void*)0;
          op_n2_est_var = (void*)0;
          op_n2_val_trouve = (void*)0;
          if ((long)(((0 >= "0") && (0 <= "9")))) {
            op_n2 = (void*)NULL;
            op_n2_est_var = (void*)0;
            op_n2_val_trouve = (void*)1;
          } else {
            vn = (void*)1;
            while ((long)((vn <= nb_vars))) {
              if ((long)((((Liste*)var_noms)->data[(long)vn] == op_a2))) {
                op_n2 = (void*)NULL;
                op_n2_est_var = (void*)1;
                op_n2_val_trouve = (void*)1;
                vn = (void*)((long)(nb_vars) + (long)(1));
              } else {
                vn = (void*)((long)(vn) + (long)(1));
              }
            }
          }
          if ((long)((op_n2_val_trouve == 1))) {
            op_fin_ok = (void*)1;
            op_idx2 = (void*)op_idx;
            while ((long)((op_idx2 < oe))) {
              oc2 = (void*)NULL;
              if ((long)((oc2 != " "))) {
                op_fin_ok = (void*)0;
                op_idx2 = (void*)oe;
              } else {
                op_idx2 = (void*)((long)(op_idx2) + (long)(1));
              }
            }
            if ((long)((op_fin_ok == 1))) {
              est_op = (void*)1;
            }
          }
        }
      }
    }
  }
  nb_mots = (void*)8;
  if ((long)(((est_op == 1) && (op_n2 <= 4095)))) {
    nb_mots = (void*)9;
  }
  adr_bytes = (void*)((long)(((long)(nb_mots) - (long)(1))) * (long)(4));
  adr_immlo = (void*)((long)(adr_bytes) % (long)(4));
  adr_immhi = (void*)NULL;
  adr_op = (void*)((long)(((long)(((long)(268435456) + (long)(((long)(adr_immlo) * (long)(536870912))))) + (long)(((long)(adr_immhi) * (long)(32))))) + (long)(1));
  if ((long)((cible == "x86_64"))) {
    code = (void*)0;
    est_code = (void*)1;
    kc = (void*)0;
    lg_cs = (void*)((Liste*)code_sortie)->len;
    while ((long)((kc < lg_cs))) {
      cc = (void*)NULL;
      if ((long)(((cc >= "0") && (cc <= "9")))) {
        code = (void*)((long)(((long)(code) * (long)(10))) + (long)(0));
        kc = (void*)((long)(kc) + (long)(1));
      } else {
        est_code = (void*)0;
        kc = (void*)lg_cs;
      }
    }
    if ((long)(((est_code == 0) || (lg_cs == 0)))) {
      code = (void*)0;
    }
    if ((long)((code > 255))) {
      code = (void*)0;
    }
    nb_pad8 = (void*)((long)(((Liste*)texte)->len) % (long)(8));
    if ((long)((nb_pad8 == 1))) {
      nb_pad8 = (void*)7;
    }
    if ((long)((nb_pad8 == 2))) {
      nb_pad8 = (void*)6;
    }
    if ((long)((nb_pad8 == 3))) {
      nb_pad8 = (void*)5;
    }
    if ((long)((nb_pad8 == 4))) {
      nb_pad8 = (void*)4;
    }
    if ((long)((nb_pad8 == 5))) {
      nb_pad8 = (void*)3;
    }
    if ((long)((nb_pad8 == 6))) {
      nb_pad8 = (void*)2;
    }
    if ((long)((nb_pad8 == 7))) {
      nb_pad8 = (void*)1;
    }
    if ((long)((nb_pad8 == 0))) {
      nb_pad8 = (void*)0;
    }
    if ((long)((nb_vars == 0))) {
      nb_pad8 = (void*)0;
    }
    nb_code = (void*)49;
    if ((long)(((est_op == 1) && (op_n2 <= 4095)))) {
      nb_code = (void*)58;
    }
    data_addr = (void*)((long)(4198400) + (long)(nb_code));
    lg_txt = (void*)((Liste*)texte)->len;
    fsz = (void*)((long)(((long)(((long)(((long)(nb_code) + (long)(lg_txt))) + (long)(nb_pad8))) + (long)(8))) * (long)(nb_vars));
liste_joindre((Liste*)out_p, (long)ELFMAG);
    out_p;
liste_joindre((Liste*)out_p, (long)octet_brut(2));
    out_p;
liste_joindre((Liste*)out_p, (long)octet_brut(1));
    out_p;
liste_joindre((Liste*)out_p, (long)octet_brut(1));
    out_p;
liste_joindre((Liste*)out_p, (long)octet_brut(0));
    out_p;
    i = (void*)0;
    while ((long)((i < 8))) {
liste_joindre((Liste*)out_p, (long)octet_brut(0));
      out_p;
      i = (void*)((long)(i) + (long)(1));
    }
liste_joindre((Liste*)out_p, (long)u16le(2));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(62));
    out_p;
liste_joindre((Liste*)out_p, (long)u32le(1));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(4198400));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(64));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(0));
    out_p;
liste_joindre((Liste*)out_p, (long)u32le(0));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(64));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(56));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(1));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(64));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(0));
    out_p;
liste_joindre((Liste*)out_p, (long)u16le(0));
    out_p;
liste_joindre((Liste*)out_p, (long)u32le(1));
    out_p;
liste_joindre((Liste*)out_p, (long)u32le(5));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(4096));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(4198400));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(4198400));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(fsz));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(fsz));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(4096));
    out_p;
    pad = (void*)((long)(4096) - (long)(((Liste*)lsrc_rnat_join(out_p, 1, ((Liste*)out_p)->len))->len));
    i = (void*)0;
    while ((long)((i < pad))) {
liste_joindre((Liste*)out_p, (long)octet_brut(0));
      out_p;
      i = (void*)((long)(i) + (long)(1));
    }
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(((long)(octet_brut(72)) + (long)(octet_brut(199)))) + (long)(octet_brut(192)))) + (long)(octet_brut(1)))) + (long)(octet_brut(0)))) + (long)(octet_brut(0)))) + (long)(octet_brut(0))));
    out_p;
liste_joindre((Liste*)out_p, (long)((long)(((long)(((long)(((long)(((long)(((long)(octet_brut(72)) + (long)(octet_brut(199)))) + (long)(octet_brut(199)))) + (long)(octet_brut(1)))) + (long)(octet_brut(0)))) + (long)(octet_brut(0)))) + (long)(octet_brut(0))));
    out_p;
liste_joindre((Liste*)out_p, (long)((long)(octet_brut(72)) + (long)(octet_brut(190))));
    out_p;
liste_joindre((Liste*)out_p, (long)u64le(data_addr));
    out_p;
liste_joindre((Liste*)out_p, (long)((long)(((long)(octet_brut(72)) + (long)(octet_brut(199)))) + (long)(octet_brut(194))));
    out_p;
liste_joindre((Liste*)out_p, (long)u32le(lg_txt));
    out_p;
liste_joindre((Liste*)out_p, (long)((long)(octet_brut(15)) + (long)(octet_brut(5))));
    out_p;
    if ((long)(((est_op == 1) && (op_n2 <= 4095)))) {
liste_joindre((Liste*)out_p, (long)((long)(((long)(octet_brut(72)) + (long)(octet_brut(199)))) + (long)(octet_brut(192))));
      out_p;
liste_joindre((Liste*)out_p, (long)u32le(op_n1));
      out_p;
      if ((long)((op_sym == "+"))) {
liste_joindre((Liste*)out_p, (long)((long)(octet_brut(72)) + (long)(octet_brut(5))));
        out_p;
liste_joindre((Liste*)out_p, (long)u32le(op_n2));
        out_p;
      } else {
liste_joindre((Liste*)out_p, (long)((long)(octet_brut(72)) + (long)(octet_brut(45))));
        out_p;
liste_joindre((Liste*)out_p, (long)u32le(op_n2));
        out_p;
      }
liste_joindre((Liste*)out_p, (long)((long)(((long)(octet_brut(72)) + (long)(octet_brut(135)))) + (long)(octet_brut(199))));
      out_p;
    } else {
liste_joindre((Liste*)out_p, (long)((long)(((long)(octet_brut(72)) + (long)(octet_brut(199)))) + (long)(octet_brut(199))));
      out_p;
liste_joindre((Liste*)out_p, (long)u32le(code));
      out_p;
    }
liste_joindre((Liste*)out_p, (long)((long)(((long)(octet_brut(72)) + (long)(octet_brut(199)))) + (long)(octet_brut(192))));
    out_p;
liste_joindre((Liste*)out_p, (long)u32le(60));
    out_p;
liste_joindre((Liste*)out_p, (long)((long)(octet_brut(15)) + (long)(octet_brut(5))));
    out_p;
liste_joindre((Liste*)out_p, (long)texte);
    out_p;
    ip = (void*)0;
    while ((long)((ip < nb_pad8))) {
liste_joindre((Liste*)out_p, (long)octet_brut(0));
      out_p;
      ip = (void*)((long)(ip) + (long)(1));
    }
    // Assignation ignorée (conflit avec fonction): vi
    while ((long)((vi <= nb_vars))) {
      // Assignation ignorée (conflit avec fonction): vv
      vvnum = (void*)1;
      ivv = (void*)0;
      lvv = (void*)((Liste*)vv)->len;
      if ((long)((lvv == 0))) {
        vvnum = (void*)0;
      }
      if ((long)(((lvv > 0) && (0 == "-")))) {
        ivv = (void*)1;
      }
      kv = (void*)ivv;
      while ((long)(((kv < lvv) && (vvnum == 1)))) {
        cv = (void*)NULL;
        if ((long)(((cv < "0") || (cv > "9")))) {
          vvnum = (void*)0;
          kv = (void*)lvv;
        } else {
          kv = (void*)((long)(kv) + (long)(1));
        }
      }
      if ((long)((vvnum == 0))) {
        // Assignation ignorée (conflit avec fonction): vv
      }
liste_joindre((Liste*)out_p, (long)u64le(NULL));
      out_p;
      // Assignation ignorée (conflit avec fonction): vi
    }
    iq = (void*)((Liste*)lsrc_rnat_join(out_p, 1, ((Liste*)out_p)->len))->len;
    while ((long)(((long)((iq < 4096)) + (long)(fsz)))) {
liste_joindre((Liste*)out_p, (long)octet_brut(0));
      out_p;
      iq = (void*)((long)(iq) + (long)(1));
    }
    out = (void*)lsrc_rnat_join(out_p, 1, ((Liste*)out_p)->len);
    (0 > 0);
    ((long)(((long)(((long)(((long)("rose: ") + (long)(sortie))) + (long)(" produit (binaire ELF x86_64, "))) + (long)(0))) + (long)(" octets)"));
    return (void*)0;
  }
  out = (void*)((long)(out) + (long)(ELFMAG));
  out = (void*)((long)(out) + (long)(octet_brut(ELFCLASS64)));
  out = (void*)((long)(out) + (long)(octet_brut(ELFDATA2LSB)));
  out = (void*)((long)(out) + (long)(octet_brut(EV_CURRENT)));
  out = (void*)((long)(out) + (long)(octet_brut(ELFOSABI_SYSV)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(octet_brut(0)));
  out = (void*)((long)(out) + (long)(u16le(ET_EXEC)));
  out = (void*)((long)(out) + (long)(u16le(EM_AARCH64)));
  out = (void*)((long)(out) + (long)(u32le(1)));
  out = (void*)((long)(out) + (long)(u64le(TEXT_ADDR)));
  out = (void*)((long)(out) + (long)(u64le(64)));
  out = (void*)((long)(out) + (long)(u64le(0)));
  out = (void*)((long)(out) + (long)(u32le(0)));
  out = (void*)((long)(out) + (long)(u16le(64)));
  out = (void*)((long)(out) + (long)(u16le(56)));
  out = (void*)((long)(out) + (long)(u16le(1)));
  out = (void*)((long)(out) + (long)(u16le(64)));
  out = (void*)((long)(out) + (long)(u16le(0)));
  out = (void*)((long)(out) + (long)(u16le(0)));
  out = (void*)((long)(out) + (long)(u32le(PT_LOAD)));
  out = (void*)((long)(out) + (long)(u32le(5)));
  out = (void*)((long)(out) + (long)(u64le(TEXT_OFFSET)));
  out = (void*)((long)(out) + (long)(u64le(TEXT_ADDR)));
  out = (void*)((long)(out) + (long)(u64le(TEXT_ADDR)));
  nb_pad8 = (void*)((long)(((Liste*)texte)->len) % (long)(8));
  if ((long)((nb_pad8 == 1))) {
    nb_pad8 = (void*)7;
  }
  if ((long)((nb_pad8 == 2))) {
    nb_pad8 = (void*)6;
  }
  if ((long)((nb_pad8 == 3))) {
    nb_pad8 = (void*)5;
  }
  if ((long)((nb_pad8 == 4))) {
    nb_pad8 = (void*)4;
  }
  if ((long)((nb_pad8 == 5))) {
    nb_pad8 = (void*)3;
  }
  if ((long)((nb_pad8 == 6))) {
    nb_pad8 = (void*)2;
  }
  if ((long)((nb_pad8 == 7))) {
    nb_pad8 = (void*)1;
  }
  if ((long)((nb_pad8 == 0))) {
    nb_pad8 = (void*)0;
  }
  fsz = (void*)((long)(((long)(((long)(((long)(((long)(4) * (long)(nb_mots))) + (long)(((Liste*)texte)->len))) + (long)(nb_pad8))) + (long)(8))) * (long)(nb_vars));
  out = (void*)((long)(out) + (long)(u64le(fsz)));
  out = (void*)((long)(out) + (long)(u64le(fsz)));
  out = (void*)((long)(out) + (long)(u64le(fsz)));
  out = (void*)((long)(out) + (long)(u64le(fsz)));
  out = (void*)((long)(out) + (long)(u64le(2097152)));
  pad = (void*)((long)(4096) - (long)(((Liste*)out)->len));
  i = (void*)0;
  while ((long)((i < pad))) {
    out = (void*)((long)(out) + (long)(octet_brut(0)));
    i = (void*)((long)(i) + (long)(1));
  }
  code = (void*)0;
  est_code = (void*)1;
  kc = (void*)0;
  while ((long)((kc < ((Liste*)code_sortie)->len))) {
    cc = (void*)NULL;
    if ((long)(((cc >= "0") && (cc <= "9")))) {
      code = (void*)((long)(((long)(code) * (long)(10))) + (long)(0));
      kc = (void*)((long)(kc) + (long)(1));
    } else {
      est_code = (void*)0;
      kc = (void*)((Liste*)code_sortie)->len;
    }
  }
  if ((long)(((est_code == 0) || (((Liste*)code_sortie)->len == 0)))) {
    code = (void*)0;
  } else {
    if ((long)((code > 255))) {
      code = (void*)0;
    }
  }
  out = (void*)((long)(out) + (long)(u32le(3531604000)));
  out = (void*)((long)(out) + (long)(u32le(adr_op)));
  len_texte = (void*)((Liste*)texte)->len;
  opcode_x2 = (void*)((long)(((long)(((long)(3531603968) + (long)(len_texte))) * (long)(32))) + (long)(2));
  out = (void*)((long)(out) + (long)(u32le(opcode_x2)));
  out = (void*)((long)(out) + (long)(u32le(3531606024)));
  out = (void*)((long)(out) + (long)(u32le(3556769793)));
  if ((long)(((est_op == 1) && (op_n2 <= 4095)))) {
    out = (void*)((long)(out) + (long)(u32le(((long)(((long)(3531603968) + (long)(op_n1))) * (long)(32)))));
    if ((long)((op_sym == "+"))) {
      out = (void*)((long)(out) + (long)(u32le(((long)(((long)(2432696320) + (long)(op_n2))) * (long)(1024)))));
    } else {
      out = (void*)((long)(out) + (long)(u32le(((long)(((long)(3510145024) + (long)(op_n2))) * (long)(1024)))));
    }
  } else {
    out = (void*)((long)(out) + (long)(u32le(((long)(((long)(3531603968) + (long)(code))) * (long)(32)))));
  }
  out = (void*)((long)(out) + (long)(u32le(3531606952)));
  out = (void*)((long)(out) + (long)(u32le(3556769793)));
  out = (void*)((long)(out) + (long)(texte));
  if ((long)((nb_vars > 0))) {
    // Assignation ignorée (conflit avec fonction): vi
    while ((long)((vi <= nb_vars))) {
      // Assignation ignorée (conflit avec fonction): vv
      vvnum = (void*)1;
      ivv = (void*)0;
      lvv = (void*)((Liste*)vv)->len;
      if ((long)((lvv == 0))) {
        vvnum = (void*)0;
      }
      if ((long)(((lvv > 0) && (0 == "-")))) {
        ivv = (void*)1;
      }
      kv = (void*)ivv;
      while ((long)(((kv < lvv) && (vvnum == 1)))) {
        cv = (void*)NULL;
        if ((long)(((cv < "0") || (cv > "9")))) {
          vvnum = (void*)0;
          kv = (void*)lvv;
        } else {
          kv = (void*)((long)(kv) + (long)(1));
        }
      }
      if ((long)((vvnum == 0))) {
        // Assignation ignorée (conflit avec fonction): vv
      }
      out = (void*)((long)(out) + (long)(u64le(NULL)));
      // Assignation ignorée (conflit avec fonction): vi
    }
  }
  iq = (void*)((Liste*)out)->len;
  while ((long)(((long)((iq < 4096)) + (long)(fsz)))) {
    out = (void*)((long)(out) + (long)(octet_brut(0)));
    iq = (void*)((long)(iq) + (long)(1));
  }
  (0 > 0);
  ((long)(((long)(((long)(((long)("rose: ") + (long)(sortie))) + (long)(" produit (binaire ELF autonome, "))) + (long)(0))) + (long)(" octets)"));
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
liste_joindre((Liste*)l, (long)v);
  l;
  return (void*)an_ni(l);
  return NULL;
}

void* an_dernier(void* l) {
  return (void*)0;
  return NULL;
}

void* an_ss(void* l) {
  void* i = NULL;
  i = (void*)((long)(((Liste*)NULL)->len) - (long)(1));
  while ((long)(((i >= 0) && (((Liste*)l)->data[(long)i] != "@@AN@@")))) {
    i = (void*)((long)(i) - (long)(1));
  }
  return (void*)i;
  return NULL;
}

void* an_gc(void* l, void* k) {
  return (void*)((Liste*)l)->data[(long)((long)(an_ss(NULL)) + (long)(0))];
  return NULL;
}

void* an_nc(void* l) {
  return (void*)((long)(((long)(((Liste*)NULL)->len) - (long)(1))) - (long)(an_ss(NULL)));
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
  void* an_fnentrydesc = NULL;
  void* an_dmap = NULL;
  void* an_slot_nom = NULL;
  void* an_opfn = NULL;
  void* an_glob_nom = NULL;
  void* an_desc = NULL;
  void* an_fnopbase = NULL;
  void* an_opmap = NULL;
  void* an_moff = NULL;
  void* an_tok = NULL;
  void* an_labpairs = NULL;
  void* an_opstart = NULL;
  void* an_fnentrymop = NULL;
  void* an_mops = NULL;
  void* an_fnnops = NULL;
  void* an_fnsoff = NULL;
  void* an_llen = NULL;
  void* an_lop = NULL;
  void* an_oplen = NULL;
  void* an_fnpn = NULL;
  void* an_lstart = NULL;
  void* an_fnfirst = NULL;
  void* an_fnnslots = NULL;
  void* an_fn_nom = NULL;
  void* an_labcount = NULL;
  void* an_curfn = NULL;
  void* an_long = NULL;
  an_ac(an_tok, "@@AN@@");
  an_ac(an_fn_nom, "@@AN@@");
  an_ac(an_slot_nom, "@@AN@@");
  an_ac(an_glob_nom, "@@AN@@");
  an_ai(an_lstart, ((long)(0) - (long)(777777777)));
  an_ai(an_llen, ((long)(0) - (long)(777777777)));
  an_ai(an_lop, ((long)(0) - (long)(777777777)));
  an_ai(an_opstart, ((long)(0) - (long)(777777777)));
  an_ai(an_oplen, ((long)(0) - (long)(777777777)));
  an_ai(an_opfn, ((long)(0) - (long)(777777777)));
  an_ai(an_fnfirst, ((long)(0) - (long)(777777777)));
  an_ai(an_fnnops, ((long)(0) - (long)(777777777)));
  an_ai(an_fnnslots, ((long)(0) - (long)(777777777)));
  an_ai(an_fnpn, ((long)(0) - (long)(777777777)));
  an_ai(an_fnsoff, ((long)(0) - (long)(777777777)));
  an_ai(an_desc, ((long)(0) - (long)(777777777)));
  an_ai(an_opmap, ((long)(0) - (long)(777777777)));
  an_ai(an_fnopbase, ((long)(0) - (long)(777777777)));
  an_ai(an_fnentrydesc, ((long)(0) - (long)(777777777)));
  an_ai(an_labpairs, ((long)(0) - (long)(777777777)));
  an_ai(an_mops, ((long)(0) - (long)(777777777)));
  an_ai(an_dmap, ((long)(0) - (long)(777777777)));
  an_ai(an_moff, ((long)(0) - (long)(777777777)));
  an_ai(an_fnentrymop, ((long)(0) - (long)(777777777)));
  an_ai(an_long, ((long)(0) - (long)(777777777)));
liste_joindre((Liste*)an_labcount, (long)0);
  an_labcount;
liste_joindre((Liste*)an_curfn, (long)0);
  an_curfn;
  return (void*)0;
  return NULL;
}

void* an_trim(void* s) {
  return (void*)"";
  return NULL;
}

void* an_digits(void* s) {
  void* i = NULL;
  void* n = NULL;
  void* c = NULL;
  n = (void*)((Liste*)NULL)->len;
  if ((long)((n == 0))) {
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
  void* isop = NULL;
  void* an_lstart = NULL;
  void* an_llen = NULL;
  void* an_lop = NULL;
  void* st = NULL;
  void* an_tok = NULL;
  void* s = NULL;
  st = (void*)((long)(an_nc(an_tok)) + (long)(1));
  s = (void*)an_trim(l);
  isop = (void*)0;
  if ((long)((((Liste*)s)->len >= 5))) {
    if ((long)(((an_digits(NULL) == 1) && (0 == " ")))) {
      isop = (void*)1;
      s = (void*)NULL;
    }
  }
  an_tokenize(s);
  an_ai(an_lstart, st);
  an_ai(an_llen, ((long)(((long)(an_nc(an_tok)) - (long)(st))) + (long)(1)));
  an_ai(an_lop, isop);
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
  void* t = NULL;
  void* prof = NULL;
  void* q = NULL;
  void* an_tok = NULL;
  void* n = NULL;
  prof = (void*)0;
  q = (void*)p;
  n = (void*)an_nc(an_tok);
  while ((long)((q <= n))) {
    t = (void*)an_tk(q);
    if ((long)((t == "("))) {
      prof = (void*)((long)(prof) + (long)(1));
    }
    if ((long)((t == ")"))) {
      prof = (void*)((long)(prof) - (long)(1));
      if ((long)((prof == 0))) {
        return (void*)((long)(q) + (long)(1));
      }
    }
    if ((long)(((prof == 0) && (t != "(")))) {
      return (void*)((long)(q) + (long)(1));
    }
    q = (void*)((long)(q) + (long)(1));
  }
  return (void*)q;
  return NULL;
}

void* an_load_slot(void* fi, void* ix) {
  return (void*)0;
  return NULL;
}

void* an_store_slot(void* fi, void* ix) {
  an_emit(10, 0, 5, ((long)(((long)(((long)(0) - (long)(12))) - (long)(4))) * (long)(0)));
  return (void*)0;
  return NULL;
}

void* an_expr(void* p, void* fi) {
  return (void*)0;
  return NULL;
}

void* an_zero_jz(void* target, void* kind, void* cf) {
  void* scr = NULL;
  scr = (void*)an_scratch(NULL);
  an_emit(9, 0, 5, scr);
  an_emit(9, 1, 5, ((long)(scr) + (long)(1)));
  an_emit(7, 3, 1, 0);
  an_emit(9, 1, 5, ((long)(scr) + (long)(2)));
  an_emit(7, 3, 1, 0);
  an_emit(9, 1, 5, ((long)(scr) + (long)(3)));
  an_emit(7, 3, 1, 0);
  an_emit(20, 255, 0, 0);
  an_emit(19, NULL, NULL, NULL);
  return (void*)0;
  return NULL;
}

void* an_sign_jz(void* target, void* kind, void* cf) {
  void* scr = NULL;
  scr = (void*)an_scratch(NULL);
  an_emit(9, 0, 5, ((long)(scr) + (long)(3)));
  an_emit(1, 1, 128, 0);
  an_emit(6, 3, 1, 0);
  an_emit(20, 128, 0, 0);
  an_emit(19, NULL, NULL, NULL);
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
  void* cf = NULL;
  void* an_curfn = NULL;
  void* q = NULL;
  void* h = NULL;
  void* op = NULL;
  q = (void*)NULL;
  cf = (void*)an_dernier(an_curfn);
  if ((long)((an_tk(p) == "("))) {
    h = (void*)an_tk(((long)(p) + (long)(1)));
    if ((long)(((h == "bin") || (h == "binaire")))) {
      op = (void*)an_tk(((long)(p) + (long)(2)));
      if ((long)(((((((op == "<") || (op == "<=")) || (op == ">")) || (op == ">=")) || (op == "==")) || (op == "!=")))) {
        return (void*)an_jmp_faux_bin(op, p, NULL, NULL, NULL);
      }
    }
  }
  q = (void*)an_expr(p, NULL);
  an_emit(20, 1, 0, 0);
  an_emit(19, NULL, NULL, cf);
  return (void*)q;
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
  void* ix = NULL;
  void* len = NULL;
  void* st = NULL;
  void* q2 = NULL;
  void* an_oplen = NULL;
  void* kw = NULL;
  void* q = NULL;
  void* fin = NULL;
  void* an_opstart = NULL;
  st = (void*)an_gi(an_opstart, ((long)(oi) + (long)(1)));
  len = (void*)an_gi(an_oplen, ((long)(oi) + (long)(1)));
  kw = (void*)an_tk(st);
  if ((long)(((kw == "affect") || (kw == "affect_ast")))) {
    ix = (void*)NULL;
    an_expr(((long)(st) + (long)(4)), NULL);
    an_store_slot(NULL, ix);
  }
  if ((long)(((kw == "afficher") || (kw == "afficher_abstrait")))) {
    q = (void*)((long)(st) + (long)(1));
    fin = (void*)((long)(((long)(st) + (long)(len))) - (long)(1));
    while ((long)((q <= fin))) {
      q2 = (void*)an_expr(q, NULL);
      if ((long)((q2 <= q))) {
        q2 = (void*)((long)(q) + (long)(1));
      }
      an_emit(14, 128, 0, 0);
      q = (void*)q2;
    }
  }
  if ((long)((kw == "saut"))) {
    an_emit(16, NULL, 0, NULL);
  }
  if ((long)(((kw == "saut_si_faux") || (kw == "saut_si_faux_abstrait")))) {
    an_jmp_faux(((long)(st) + (long)(2)), NULL, 0, NULL);
  }
  if ((long)(((kw == "retour") || (kw == "retour_abstrait")))) {
    if ((long)(((long)(((long)((((long)(st) + (long)(1)) <= st)) + (long)(len))) - (long)(1)))) {
      an_expr(((long)(st) + (long)(1)), NULL);
    }
    an_epilogue(NULL);
  }
  if ((long)((kw == "expr"))) {
    an_expr(((long)(st) + (long)(1)), NULL);
  }
  return (void*)0;
  return NULL;
}

void* an_lower_fn(void* fi) {
  return (void*)0;
  return NULL;
}

void* an_mop(void* code, void* a, void* b, void* c, void* tag) {
  void* an_mops = NULL;
  an_ai(an_mops, code);
  an_ai(an_mops, a);
  an_ai(an_mops, b);
  an_ai(an_mops, c);
  an_ai(an_mops, tag);
  return (void*)NULL;
  return NULL;
}

void* an_mget(void* m, void* k) {
  void* an_mops = NULL;
  return (void*)an_gi(an_mops, ((long)(((long)(5) * (long)(((long)(m) - (long)(1))))) + (long)(k)));
  return NULL;
}

void* an_expand(void) {
  void* nf = NULL;
  void* d2 = NULL;
  void* an_fnentrydesc = NULL;
  void* an_mops = NULL;
  void* an_fnentrymop = NULL;
  void* a = NULL;
  void* tag = NULL;
  void* nd = NULL;
  void* b = NULL;
  void* an_dmap = NULL;
  void* code = NULL;
  void* c = NULL;
  void* d = NULL;
  void* an_desc = NULL;
  void* fi = NULL;
  nd = (void*)NULL;
  d = (void*)1;
  while ((long)((d <= nd))) {
    an_ai(an_dmap, ((long)(0) + (long)(1)));
    code = (void*)an_dget(d, 1);
    a = (void*)an_dget(d, 2);
    b = (void*)an_dget(d, 3);
    c = (void*)an_dget(d, 4);
    if ((long)((code == 12))) {
      an_mop(1, 0, 0, a, 1);
      an_mop(12, 2, 0, 0, 0);
    } else {
      tag = (void*)0;
      if ((long)((((code == 16) || (code == 19)) || (code == 11)))) {
        tag = (void*)2;
      }
      an_mop(code, a, b, c, tag);
    }
    d = (void*)((long)(d) + (long)(1));
  }
  nf = (void*)an_nfn();
  fi = (void*)1;
  while ((long)((fi <= nf))) {
    d2 = (void*)an_gi(an_fnentrydesc, fi);
    an_ai(an_fnentrymop, an_gi(an_dmap, d2));
    fi = (void*)((long)(fi) + (long)(1));
  }
  return (void*)0;
  return NULL;
}

void* an_est_long(void* m) {
  return (void*)0;
  return NULL;
}

void* an_raz_calc(void) {
  void* an_moff = NULL;
  an_ai(an_moff, ((long)(0) - (long)(777777777)));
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
  void* nm = NULL;
  void* an_mops = NULL;
  void* disp = NULL;
  void* change = NULL;
  void* an_moff = NULL;
  void* an_long = NULL;
  void* m = NULL;
  nm = (void*)NULL;
  change = (void*)0;
  m = (void*)1;
  while ((long)((m <= nm))) {
    if ((long)(((an_mget(m, 5) == 2) && (an_est_long(m) == 0)))) {
      disp = (void*)((long)(an_octet_cible(m)) - (long)(((long)(an_gi(an_moff, m)) + (long)(2))));
      if ((long)(((disp > 127) || (disp < ((long)(0) - (long)(128)))))) {
        an_ai(an_long, m);
        change = (void*)1;
      }
    }
    m = (void*)((long)(m) + (long)(1));
  }
  return (void*)change;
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
  void* id1 = NULL;
  void* nm = NULL;
  void* disp = NULL;
  void* an_moff = NULL;
  void* id2 = NULL;
  void* c = NULL;
  void* seq = NULL;
  void* an_fnentrymop = NULL;
  void* an_mops = NULL;
  void* tag = NULL;
  void* fi2 = NULL;
  void* mo = NULL;
  void* a = NULL;
  void* ad = NULL;
  void* id0 = NULL;
  void* b = NULL;
  void* id = NULL;
  void* code = NULL;
  void* m = NULL;
  seq = (void*)bu_sequence();
  nm = (void*)NULL;
  m = (void*)1;
  while ((long)((m <= nm))) {
    code = (void*)an_mget(m, 1);
    a = (void*)an_mget(m, 2);
    b = (void*)an_mget(m, 3);
    c = (void*)an_mget(m, 4);
    tag = (void*)an_mget(m, 5);
    if ((long)((tag == 1))) {
      fi2 = (void*)c;
      mo = (void*)an_gi(an_fnentrymop, fi2);
      a = (void*)((long)(an_base()) + (long)(an_gi(an_moff, mo)));
    }
    if ((long)((tag == 2))) {
      disp = (void*)((long)(an_octet_cible(m)) - (long)(((long)(an_gi(an_moff, m)) + (long)(2))));
      if ((long)((an_est_long(m) == 1))) {
        ad = (void*)((long)(an_base()) + (long)(an_octet_cible(m)));
        if ((long)((code == 19))) {
Liste* tmp275 = liste_new(3);
tmp275->data[0] = (long)7;
tmp275->data[1] = (long)0;
tmp275->data[2] = (long)0;
          id0 = (void*)bu_operation("jz_rel8", tmp275);
          bu_ajouter(seq, id0);
        }
Liste* tmp276 = liste_new(3);
tmp276->data[0] = (long)2;
tmp276->data[1] = (long)ad;
tmp276->data[2] = (long)0;
        id1 = (void*)bu_operation("imm", tmp276);
Liste* tmp277 = liste_new(3);
tmp277->data[0] = (long)2;
tmp277->data[1] = (long)0;
tmp277->data[2] = (long)0;
        id2 = (void*)bu_operation("jmp", tmp277);
        bu_ajouter(seq, id1);
        bu_ajouter(seq, id2);
      } else {
Liste* tmp278 = liste_new(3);
tmp278->data[0] = (long)disp;
tmp278->data[1] = (long)0;
tmp278->data[2] = (long)0;
        id = (void*)bu_operation(bu_nom_op(code), tmp278);
        bu_ajouter(seq, id);
      }
      m = (void*)((long)(m) + (long)(1));
    } else {
Liste* tmp279 = liste_new(3);
tmp279->data[0] = (long)a;
tmp279->data[1] = (long)b;
tmp279->data[2] = (long)c;
      id = (void*)bu_operation(bu_nom_op(code), tmp279);
      bu_ajouter(seq, id);
      m = (void*)((long)(m) + (long)(1));
    }
  }
  return (void*)seq;
  return NULL;
}

void* an_abaisse_rir(void* rir, void* cible) {
Liste* tmp280 = liste_new(1);
tmp280->data[0] = (long)0;
  return (void*)tmp280;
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
Liste* tmp281 = liste_new(1);
tmp281->data[0] = (long)0;
  return (void*)tmp281;
  return NULL;
}

void* mc_aot_soutenable(void* rir) {
  void* k = NULL;
  void* seg = NULL;
  void* i = NULL;
  void* permis = NULL;
  void* reste = NULL;
  void* exp = NULL;
  void* q = NULL;
  void* esp = NULL;
  void* e = NULL;
  void* p2 = NULL;
  void* j = NULL;
  void* tete = NULL;
  void* exp_pos = NULL;
  void* fin = NULL;
  void* n = NULL;
  void* p = NULL;
  void* cherche = NULL;
  void* l = NULL;
  void* ligne = NULL;
  void* premier = NULL;
  n = (void*)((Liste*)rir)->len;
  i = (void*)0;
  while ((long)((((long)(i) + (long)(8)) <= n))) {
    if ((long)((0 == "flottant"))) {
      return (void*)0;
    }
    i = (void*)((long)(i) + (long)(1));
  }
  p = (void*)g4_pos(rir, "bin ^");
  while ((long)(((p >= 0) && (p < n)))) {
    q = (void*)((long)(p) + (long)(5));
    while ((long)(((q < n) && (0 != "\\n")))) {
      q = (void*)((long)(q) + (long)(1));
    }
    seg = (void*)NULL;
    e = (void*)g4_pos(seg, "^");
    j = (void*)((long)(e) + (long)(1));
    exp_pos = (void*)((long)(0) - (long)(1));
    cherche = (void*)1;
    while ((long)(((cherche == 1) && (j < ((Liste*)seg)->len)))) {
      p2 = (void*)g4_pos(NULL, "entier");
      if ((long)((p2 < 0))) {
        cherche = (void*)0;
      } else {
        j = (void*)((long)(((long)(j) + (long)(p2))) + (long)(6));
        exp_pos = (void*)j;
      }
    }
    if ((long)((exp_pos >= 0))) {
      j = (void*)exp_pos;
      while ((long)(((j < ((Liste*)seg)->len) && (0 == " ")))) {
        j = (void*)((long)(j) + (long)(1));
      }
      k = (void*)j;
      while ((long)((((k < ((Liste*)seg)->len) && (0 >= 48)) && (0 <= 57)))) {
        k = (void*)((long)(k) + (long)(1));
      }
      exp = (void*)0;
      if ((long)((k > j))) {
        exp = (void*)NULL;
      }
      if ((long)((exp >= 60))) {
        return (void*)0;
      }
    }
    p = (void*)g4_pos(NULL, "bin ^");
    if ((long)((p >= 0))) {
      p = (void*)((long)(p) + (long)(q));
    }
  }
  l = (void*)0;
  while ((long)((l <= n))) {
    fin = (void*)l;
    while ((long)(((fin < n) && (0 != 10)))) {
      fin = (void*)((long)(fin) + (long)(1));
    }
    ligne = (void*)NULL;
    l = (void*)((long)(fin) + (long)(1));
    premier = (void*)NULL;
    if ((long)((((((Liste*)premier)->len == 1) && (0 >= 48)) && (0 <= 57)))) {
      reste = (void*)NULL;
      esp = (void*)g4_pos(reste, " ");
      tete = (void*)reste;
      if ((long)((esp > 0))) {
        tete = (void*)NULL;
      }
      permis = (void*)0;
      if ((long)(((((((((((tete == "afficher") || (tete == "afficher_abstrait")) || (tete == "affect")) || (tete == "affect_ast")) || (tete == "retour")) || (tete == "retour_abstrait")) || (tete == "saut")) || (tete == "saut_si_faux")) || (tete == "saut_si_faux_abstrait")) || (tete == "expr")))) {
        permis = (void*)1;
      }
      if ((long)((permis == 0))) {
        return (void*)0;
      }
    }
  }
  return (void*)1;
  return NULL;
}

void* mc_aot_auto_possible(void* rir) {
  return (void*)0;
  return NULL;
}

void* chemin_moteur(void* temoin) {
  if ((long)((((Liste*)temoin)->len < 0))) {
    return (void*)"";
  }
  return (void*)"";
  return NULL;
}

void* mc_argv0(void) {
  void* mc_sh = NULL;
  return (void*)chemin_moteur(mc_sh);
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