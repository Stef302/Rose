/* runtime_app6.c -- état du mini-interpréteur Rose (côté C), étapes 2/3/4.
 *
 * Différence avec runtime_app5.c :
 *  - NOMS DE FONCTION de longueur libre : l'interpréteur hache un identifiant
 *    minuscule ((h * 119 + c) % 128) et code le nom par hachage * 32 + longueur ;
 *    les tables g_fn_* ont 128 emplacements ;
 *  - PARAMÈTRES : jusqu'à 8 par fonction (g_fn_param[128][8]), posés un par un
 *    par rc_fn_param après rc_fn_def (plus d'empaquetage 3 lettres max).
 */
#include <stdint.h>

#define RC_MAX_SORTIES 32
#define RC_MAXCADRES 16
#define RC_MAXFONC 128
#define RC_MAXPARAM 8

static int g_pos;
static int g_cadres[RC_MAXCADRES][26];
static int g_prof;                 /* cadre courant (0 = global) */
static int g_out[RC_MAX_SORTIES];
static int g_nout;
static int g_err;
static int g_ticks;
static int g_arret;                /* 1 = budget d'instructions epuise */
static int g_appel_rate;           /* 1 = le dernier rc_appel_entree a echoue */
static int g_eval;                 /* profondeur d'evaluation (bloc + expr_p) */

/* --- fonctions utilisateur : noms hachés sur RC_MAXFONC emplacements ---
 * Le code d'un nom est (h119 * 32 + longueur). g_fn_code[k] garde le code
 * COMPLET + 1 (0 = emplacement libre) : deux noms de même hachage sont
 * distingués par leur code et placés par sondage linéaire, au lieu de
 * s'écraser mutuellement (jj/zz partageaient l'emplacement 48, aa/x le 120). */
static int g_fn_code[RC_MAXFONC];
static int g_fn_np[RC_MAXFONC];
static int g_fn_debut[RC_MAXFONC];
static int g_fn_param[RC_MAXFONC][RC_MAXPARAM];
static int g_retour;               /* 1 = un « retour » est en cours */
static int g_retour_val;
static int g_args[8];              /* arguments évalués avant l'appel */
/* Pile de sauvegarde des arguments : un appel imbriqué dans une liste
 * d'arguments (f(1, g(2))) réutilise g_args ; on sauve/restaure autour de
 * chaque liste évaluée. 64 niveaux (au-delà, même classe de limite que les
 * 16 cadres : les arguments externes ne sont plus restaurés). */
#define RC_MAXARGS 64
static int g_args_sauve[RC_MAXARGS][8];
static int g_nargs;
static int g_fn_courant;           /* fonction en cours d'appel */

/* --- etat des boucles « pour » (pile, cadres imbriques compris) --- */
#define RC_MAXPOUR 8
static int g_pour_c[RC_MAXPOUR];
static int g_pour_cur[RC_MAXPOUR];
static int g_pour_fin[RC_MAXPOUR];
static int g_pour_corps[RC_MAXPOUR];
/* Iteration de dict : g_pour_dict[k] != 0 = boucle sur un dict (poignee de
 * l'objet), g_pour_ix = index de la paire courante. Ces poignees sont des
 * RACINES du recuperateur d'arene tant que la boucle est active. */
static int g_pour_dict[RC_MAXPOUR];
static int g_pour_ix[RC_MAXPOUR];
static int g_npour;

/* Runtime de valeurs : nombre de paires d'un dict (-1 si ce n'est pas un
 * dict) et i-eme cle (0 hors bornes ; une cle est une chaine, jamais 0). */
extern int rv_dict_paires(int d);
extern int rv_dict_cle(int d, int i);

void rc_reset(void) {
  g_pos = 0;
  g_nout = 0;
  g_err = 0;
  g_ticks = 0;
  g_prof = 0;
  g_retour = 0;
  g_retour_val = 0;
  g_arret = 0;
  g_appel_rate = 0;
  g_eval = 0;
  g_nargs = 0;
  g_npour = 0;
  /* les variables globales et les fonctions survivent d'une exécution à
   * l'autre (REPL / préambule de jardin chargé avant le script) */
}

/* efface les 26 variables de tous les cadres (tests / nouvelle session) */
int rc_vars_efface(void) {
  int i, j;
  for (i = 0; i < RC_MAXCADRES; i++)
    for (j = 0; j < 26; j++) g_cadres[i][j] = 0;
  return 0;
}

/* « pour i de a vers b » : borne finale EXCLUSIVE, comme Rose.
 * Le corps est re-execute en revenant au MOT « pour » : la continuation est
 * reconnue par la position du corps (identite unique de la boucle), donc
 * rc_pour_borne publie la borne puis rc_pour_entree decide. Les valeurs sont
 * des entiers ETIQUETES : +1 = +2 sur l'encodage. */
static int g_pour_fin_attente;
int rc_pour_borne(int b) { g_pour_fin_attente = b; return b; }
int rc_pour_entree(int c, int a, int corps) {
  int k;
  if (g_npour > 0) {
    k = g_npour - 1;
    if (g_pour_corps[k] == corps) {          /* continuation de CETTE boucle */
      int cle;
      if (g_pour_dict[k] != 0) {             /* boucle sur un dict */
        g_pour_ix[k]++;
        cle = rv_dict_cle(g_pour_dict[k], g_pour_ix[k]);
        if (cle == 0) { g_npour--; return 0; }
        if (g_pour_c[k] >= 'a' && g_pour_c[k] <= 'z')
          g_cadres[g_prof][g_pour_c[k] - 'a'] = cle;
        return 1;
      }
      g_pour_cur[k] += 2;
      if (g_pour_cur[k] < g_pour_fin[k]) {
        if (g_pour_c[k] >= 'a' && g_pour_c[k] <= 'z')
          g_cadres[g_prof][g_pour_c[k] - 'a'] = g_pour_cur[k];
        return 1;
      }
      g_npour--;
      return 0;
    }
  }
  if (g_npour >= RC_MAXPOUR) { g_err = 5; return 0; }
  if ((a & 1) || (g_pour_fin_attente & 1)) { g_err = 1; return 0; }
  /* Rose affecte la variable de boucle a la borne initiale meme quand la
   * boucle ne tourne pas (mesure : « pour j de 3 vers 0 » laisse j = 3). */
  if (c >= 'a' && c <= 'z') g_cadres[g_prof][c - 'a'] = a;
  if ((a >> 1) >= (g_pour_fin_attente >> 1)) return 0;
  g_pour_c[g_npour] = c;
  g_pour_cur[g_npour] = a;
  g_pour_fin[g_npour] = g_pour_fin_attente;
  g_pour_corps[g_npour] = corps;
  g_pour_dict[g_npour] = 0;                 /* boucle numerique */
  g_npour++;
  if (c >= 'a' && c <= 'z') g_cadres[g_prof][c - 'a'] = a;
  return 1;
}
/* « pour k dans d » : meme pile de boucles, un dict dans g_pour_dict.
 * La variable de boucle (une lettre a..z) recoit la cle suivante a chaque
 * tour ; la continuation est reconnue par la position du corps, comme le
 * « pour » numerique. Un dict vide ne pousse aucun cadre et ne touche pas
 * la variable (comme MicroPython, la variable reste non liee). */
int rc_pour_dict_entree(int c, int d, int corps) {
  int k, cle;
  if (g_npour > 0) {
    k = g_npour - 1;
    if (g_pour_corps[k] == corps && g_pour_dict[k] != 0) {
      g_pour_ix[k]++;
      cle = rv_dict_cle(g_pour_dict[k], g_pour_ix[k]);
      if (cle == 0) { g_npour--; return 0; }
      if (g_pour_c[k] >= 'a' && g_pour_c[k] <= 'z')
        g_cadres[g_prof][g_pour_c[k] - 'a'] = cle;
      return 1;
    }
  }
  if (g_npour >= RC_MAXPOUR) { g_err = 5; return 0; }
  if (rv_dict_paires(d) < 0) { g_err = 1; return 0; }
  cle = rv_dict_cle(d, 0);
  if (cle == 0) return 0;                   /* dict vide : aucune iteration */
  k = g_npour;
  g_pour_c[k] = c;
  g_pour_cur[k] = 0;
  g_pour_fin[k] = 0;
  g_pour_corps[k] = corps;
  g_pour_dict[k] = d;
  g_pour_ix[k] = 0;
  g_npour++;
  if (c >= 'a' && c <= 'z') g_cadres[g_prof][c - 'a'] = cle;
  return 1;
}
int rc_pour_sortie(void) { if (g_npour > 0) g_npour--; return g_npour; }

/* Valeur Rose etiquetee -> entier brut (bit 0 = etiquette) : la HAL recoit
 * des entiers ordinaires, jamais l'encodage du moteur. */
int rc_brut(int v) { return v >> 1; }

int rc_pos(void) { return g_pos; }
int rc_set(int p) { g_pos = p; return p; }

int rc_profondeur(void) { return g_prof; }

int rc_var_get(int c) {
  if (c >= 'a' && c <= 'z') return g_cadres[g_prof][c - 'a'];
  return 0;
}
int rc_var_set(int c, int v) {
  if (c >= 'a' && c <= 'z') g_cadres[g_prof][c - 'a'] = v;
  return v;
}

int rc_emit(int v) {
  if (g_nout < RC_MAX_SORTIES) g_out[g_nout++] = v;
  return v;
}
int rc_err(int e) { g_err = e; return e; }

/* Garde-fou : une boucle du script saisi ne bloque jamais la calculatrice.
 * Au-dela du budget, g_arret reste pose : l'interpreteur (app5.rose) teste
 * rc_arret() dans ses boucles et rend la main avec « erreur 4 ».
 * Tous les 8192 tours, rc_yield_app() laisse le noyau EADK reprendre la main
 * (interruptions, chien de garde) : l'app y branche eadk_timing_msleep(1). */
__attribute__((weak)) void rc_yield_app(void) {}
int rc_tick(void) {
  g_ticks++;
  if ((g_ticks & 8191) == 0) rc_yield_app();
  if (g_ticks > 2000000) {
    g_err = 4;
    g_arret = 1;
    return 1;
  }
  return 0;
}
int rc_arret(void) { return g_arret; }

/* Profondeur d'evaluation : chaque bloc et chaque expr_p empile un niveau.
 * 64 niveaux bornent la pile bien sous les 32 Kio de l'appareil (mesure :
 * ~200 o par bloc, ~330 o par expr_p, 16 cadres d'appel au plus). */
/* Profondeur d'evaluation maximale. Mesuree sous qemu (pile userland de
 * 32 Kio) : ~474 octets de pile par niveau d'expr_p, plus ~1,1 Kio par cadre
 * de fonction. A 64, une expression tres imbriquee atteignait 30 368 octets
 * de pile (reset de la calculatrice) ; 16 laisse ~8 Kio au pire cas et garde
 * 16 cadres possibles. Au-dela : erreur 7 propre, jamais un debordement. */
#define RC_MAX_EVAL 16

/* ---- garde de pile ------------------------------------------------------
 * L'app tourne avec la pile userland de 32 Kio de l'EADK. rc_plancher_pose()
 * (appelee au demarrage par l'UI) lit sp et fixe le plancher ; chaque niveau
 * d'evaluation ou de cadre verifie qu'il reste de la place AVANT d'empiler :
 * au-dela, erreur propre (7 / 5) au lieu d'un debordement qui reinitialise
 * la calculatrice. Sans appel (banc, hote), la garde est inactive et les
 * bornes statiques RC_MAX_EVAL / RC_MAXCADRES s'appliquent.
 */
static char *g_pile_bas;      /* 0 = pas de garde */
void rc_plancher_pose(void) {
  register char *sp __asm__("sp");
  g_pile_bas = sp - 32 * 1024 + 2 * 1024;   /* 2 Kio de marge au-dessus du fond */
}
static int pile_ok(void) {
  register char *sp __asm__("sp");
  return g_pile_bas == 0 || sp > g_pile_bas;
}

int rc_entre_eval(void) {
  if (!pile_ok()) { g_err = 7; g_arret = 1; return 0; }
  if (g_eval >= RC_MAX_EVAL) { g_err = 7; g_arret = 1; return 0; }
  g_eval++;
  return 1;
}
int rc_sortie_eval(void) { if (g_eval > 0) g_eval--; return g_eval; }

int rc_nout(void) { return g_nout; }
int rc_out(int k) { return (k >= 0 && k < g_nout) ? g_out[k] : 0; }
int rc_erreur(void) { return g_err; }

/* --- racines du récupérateur d'arène (étape 2) : cadre courant + sorties --- */
/* + les poignées de dict des boucles « pour k dans d » actives : l'arène est
 * compactée entre deux instructions, y compris DANS le corps d'une boucle, et
 * la boucle garde son dict d'un tour à l'autre. */
#define RC_RACINES (26 + RC_MAX_SORTIES + RC_MAXPOUR)
int rc_racines(int *buf, int max) {
  int n = 0, k;
  for (k = 0; k < 26 && n < max; k++) buf[n++] = g_cadres[g_prof][k];
  for (k = 0; k < g_nout && n < max; k++) buf[n++] = g_out[k];
  for (k = 0; k < g_npour && n < max; k++)
    if (g_pour_dict[k] != 0) buf[n++] = g_pour_dict[k];
  return n;
}
void rc_racines_pose(int *buf, int n) {
  int k, m = 0;
  for (k = 0; k < 26 && m < n; k++) g_cadres[g_prof][k] = buf[m++];
  for (k = 0; k < g_nout && m < n; k++) g_out[k] = buf[m++];
  for (k = 0; k < g_npour && m < n; k++)
    if (g_pour_dict[k] != 0) g_pour_dict[k] = buf[m++];
}

/* --- fonctions utilisateur (étape 3) --- */
/* Sondage lineaire sur g_fn_code : le nom est identifie par son code COMPLET,
 * pas seulement par son hachage (128 emplacements). */
static int fn_slot(int code) {
  int h = code / 32, i, k;
  for (i = 0; i < RC_MAXFONC; i++) {
    k = (h + i) % RC_MAXFONC;
    if (g_fn_code[k] == 0) return -1;
    if (g_fn_code[k] == code + 1) return k;
  }
  return -1;
}
static int fn_place(int code) {
  int h = code / 32, i, k;
  for (i = 0; i < RC_MAXFONC; i++) {
    k = (h + i) % RC_MAXFONC;
    if (g_fn_code[k] == 0) { g_fn_code[k] = code + 1; return k; }
    if (g_fn_code[k] == code + 1) return k;
  }
  return -1;
}
int rc_fn_def(int code, int debut, int np) {
  int k = fn_place(code);
  if (k < 0) return 0;
  if (np < 0 || np > RC_MAXPARAM) np = RC_MAXPARAM;
  g_fn_np[k] = np;
  g_fn_debut[k] = debut;
  { int j; for (j = 0; j < RC_MAXPARAM; j++) g_fn_param[k][j] = 0; }
  return 1;
}
/* Lettre du k-ième paramètre (après rc_fn_def, pendant la définition). */
int rc_fn_param(int code, int k, int c) {
  int nom = fn_slot(code);
  if (nom >= 0 && k >= 0 && k < RC_MAXPARAM) g_fn_param[nom][k] = c;
  return c;
}
int rc_fn_existe(int code) {
  return fn_slot(code) >= 0 ? 1 : 0;
}
int rc_fn_np(int code) { int nom = fn_slot(code); return nom >= 0 ? g_fn_np[nom] : 0; }
int rc_fn_debut(int code) {
  int nom = fn_slot(code);
  if (g_appel_rate) return 0x7FFFFFFF;   /* aucun corps a executer */
  return nom >= 0 ? g_fn_debut[nom] : 0;
}

int rc_arg_pose(int k, int v) { if (k >= 0 && k < 8) g_args[k] = v; return v; }
int rc_arg_lire(int k) { return (k >= 0 && k < 8) ? g_args[k] : 0; }

/* Sauvegarde/restauration de g_args autour d'une liste d'arguments : les
 * appels imbriqués (f(1, g(2))) écrivent dans le même g_args, donc les
 * arguments déjà évalués de l'appelant seraient écrasés sans cela. */
int rc_arg_entree(void) {
  int k;
  if (g_nargs < RC_MAXARGS) {
    for (k = 0; k < 8; k++) g_args_sauve[g_nargs][k] = g_args[k];
  }
  g_nargs++;
  return g_nargs;
}
int rc_arg_sortie(void) {
  if (g_nargs > 0) {
    g_nargs--;
    if (g_nargs < RC_MAXARGS) {
      int k;
      for (k = 0; k < 8; k++) g_args[k] = g_args_sauve[g_nargs][k];
    }
  }
  return g_nargs;
}

/* Nouveau cadre = copie du cadre courant (les globales restent visibles),
 * puis les paramètres sont liés par rc_appel_param. */
int rc_appel_entree(int code) {
  if (!pile_ok()) { g_err = 5; g_appel_rate = 1; return 0; }
  int k;
  if (g_prof + 1 >= RC_MAXCADRES) { g_err = 5; g_appel_rate = 1; return 0; }
  for (k = 0; k < 26; k++) g_cadres[g_prof + 1][k] = g_cadres[g_prof][k];
  g_prof++;
  g_fn_courant = fn_slot(code);
  g_appel_rate = 0;
  return 1;
}
int rc_appel_param(int k, int v) {
  int nom = g_fn_courant;
  if (nom >= 0 && nom < RC_MAXFONC && k >= 0 && k < g_fn_np[nom] && k < RC_MAXPARAM) {
    int c = g_fn_param[nom][k];
    if (c >= 'a' && c <= 'z') g_cadres[g_prof][c - 'a'] = v;
  }
  return v;
}
int rc_appel_sortie(void) {
  if (g_appel_rate) { g_appel_rate = 0; return g_prof; }  /* rien n'a ete empile */
  if (g_prof > 0) g_prof--;
  return g_prof;
}

int rc_retour(int v) { g_retour = 1; g_retour_val = v; return v; }
int rc_retour_actif(void) { return g_retour; }
int rc_retour_valeur(void) { return g_retour_val; }
int rc_retour_efface(void) { g_retour = 0; g_retour_val = 0; return 0; }
