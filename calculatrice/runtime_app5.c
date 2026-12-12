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

/* --- fonctions utilisateur : noms hachés sur RC_MAXFONC emplacements --- */
static int g_fn_existe[RC_MAXFONC];
static int g_fn_np[RC_MAXFONC];
static int g_fn_debut[RC_MAXFONC];
static int g_fn_param[RC_MAXFONC][RC_MAXPARAM];
static int g_retour;               /* 1 = un « retour » est en cours */
static int g_retour_val;
static int g_args[8];              /* arguments évalués avant l'appel */
static int g_fn_courant;           /* fonction en cours d'appel */

void rc_reset(void) {
  g_pos = 0;
  g_nout = 0;
  g_err = 0;
  g_ticks = 0;
  g_prof = 0;
  g_retour = 0;
  g_retour_val = 0;
  /* les variables globales et les fonctions survivent d'une exécution à
   * l'autre (REPL / préambule de jardin chargé avant le script) */
}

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

/* Garde-fou : une boucle du script saisi ne bloque jamais la calculatrice. */
int rc_tick(void) {
  g_ticks++;
  if (g_ticks > 2000000) {
    g_err = 4;
    return 1;
  }
  return 0;
}

int rc_nout(void) { return g_nout; }
int rc_out(int k) { return (k >= 0 && k < g_nout) ? g_out[k] : 0; }
int rc_erreur(void) { return g_err; }

/* --- racines du récupérateur d'arène (étape 2) : cadre courant + sorties --- */
#define RC_RACINES (26 + RC_MAX_SORTIES)
int rc_racines(int *buf, int max) {
  int n = 0, k;
  for (k = 0; k < 26 && n < max; k++) buf[n++] = g_cadres[g_prof][k];
  for (k = 0; k < g_nout && n < max; k++) buf[n++] = g_out[k];
  return n;
}
void rc_racines_pose(int *buf, int n) {
  int k, m = 0;
  for (k = 0; k < 26 && m < n; k++) g_cadres[g_prof][k] = buf[m++];
  for (k = 0; k < g_nout && m < n; k++) g_out[k] = buf[m++];
}

/* --- fonctions utilisateur (étape 3) --- */
int rc_fn_def(int code, int debut, int np) {
  int k, nom = code / 32;
  if (nom < 0 || nom >= RC_MAXFONC) return 0;
  if (np < 0 || np > RC_MAXPARAM) np = RC_MAXPARAM;
  g_fn_existe[nom] = 1;
  g_fn_np[nom] = np;
  g_fn_debut[nom] = debut;
  for (k = 0; k < RC_MAXPARAM; k++) g_fn_param[nom][k] = 0;
  return 1;
}
/* Lettre du k-ième paramètre (après rc_fn_def, pendant la définition). */
int rc_fn_param(int code, int k, int c) {
  int nom = code / 32;
  if (nom >= 0 && nom < RC_MAXFONC && k >= 0 && k < RC_MAXPARAM) g_fn_param[nom][k] = c;
  return c;
}
int rc_fn_existe(int code) {
  int nom = code / 32;
  return (nom >= 0 && nom < RC_MAXFONC) ? g_fn_existe[nom] : 0;
}
int rc_fn_np(int code) { int nom = code / 32; return (nom >= 0 && nom < RC_MAXFONC) ? g_fn_np[nom] : 0; }
int rc_fn_debut(int code) { int nom = code / 32; return (nom >= 0 && nom < RC_MAXFONC) ? g_fn_debut[nom] : 0; }

int rc_arg_pose(int k, int v) { if (k >= 0 && k < 8) g_args[k] = v; return v; }
int rc_arg_lire(int k) { return (k >= 0 && k < 8) ? g_args[k] : 0; }

/* Nouveau cadre = copie du cadre courant (les globales restent visibles),
 * puis les paramètres sont liés par rc_appel_param. */
int rc_appel_entree(int code) {
  int k;
  if (g_prof + 1 >= RC_MAXCADRES) { g_err = 5; return 0; }
  for (k = 0; k < 26; k++) g_cadres[g_prof + 1][k] = g_cadres[g_prof][k];
  g_prof++;
  g_fn_courant = code / 32;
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
  if (g_prof > 0) g_prof--;
  return g_prof;
}

int rc_retour(int v) { g_retour = 1; g_retour_val = v; return v; }
int rc_retour_actif(void) { return g_retour; }
int rc_retour_valeur(void) { return g_retour_val; }
int rc_retour_efface(void) { g_retour = 0; g_retour_val = 0; return 0; }
