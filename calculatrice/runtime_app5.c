/* runtime_app5.c -- état du mini-interpréteur Rose (côté C), étape 2/3.
 *
 * Différence avec runtime_app.c :
 *  - CADRES d'appel : g_cadres[prof][26] empile les variables locales des
 *    fonctions utilisateur (étape 3) ; g_cadres[0] = variables globales a..z.
 *  - RACINES exposées au récupérateur d'arène (étape 2) : rc_racines /
 *    rc_racines_pose lisent et réécrivent les valeurs vivantes entre deux
 *    instructions, après compactage.
 *  - fonction utilisateur : définition (nom, nombre de paramètres, début du
 *    corps), appel (cadre, liaison des paramètres), retour (drapeau + valeur).
 */
#include <stdint.h>

#define RC_MAX_SORTIES 32
#define RC_MAXCADRES 16

static int g_pos;
static int g_cadres[RC_MAXCADRES][26];
static int g_prof;                 /* cadre courant (0 = global) */
static int g_out[RC_MAX_SORTIES];
static int g_nout;
static int g_err;
static int g_ticks;

/* --- fonctions utilisateur : 26 definitions possibles (a..z) --- */
static int g_fn_existe[26];
static int g_fn_np[26];
static int g_fn_debut[26];
static int g_fn_param[26][4];
static int g_retour;               /* 1 = un « retour » est en cours */
static int g_retour_val;
static int g_args[4];              /* arguments évalués avant l'appel */
static int g_fn_courant;           /* fonction en cours d'appel */

void rc_reset(void) {
  g_pos = 0;
  g_nout = 0;
  g_err = 0;
  g_ticks = 0;
  g_prof = 0;
  g_retour = 0;
  g_retour_val = 0;
  /* les variables globales survivent d'une exécution à l'autre (REPL) */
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
  if (g_ticks > 200000) {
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
int rc_fn_def(int code, int debut, int paquet) {
  int k, nom = code / 16, np = code % 16;
  if (nom < 'a' || nom > 'z') return 0;
  g_fn_existe[nom - 'a'] = 1;
  g_fn_np[nom - 'a'] = np;
  g_fn_debut[nom - 'a'] = debut;
  for (k = 0; k < 4; k++) g_fn_param[nom - 'a'][k] = (paquet / (k == 0 ? 1 : k == 1 ? 256 : k == 2 ? 65536 : 16777216)) % 256;
  return 1;
}
int rc_fn_existe(int nom) {
  return (nom >= 'a' && nom <= 'z') ? g_fn_existe[nom - 'a'] : 0;
}
int rc_fn_np(int nom) { return (nom >= 'a' && nom <= 'z') ? g_fn_np[nom - 'a'] : 0; }
int rc_fn_debut(int nom) { return (nom >= 'a' && nom <= 'z') ? g_fn_debut[nom - 'a'] : 0; }

int rc_arg_pose(int k, int v) { if (k >= 0 && k < 4) g_args[k] = v; return v; }
int rc_arg_lire(int k) { return (k >= 0 && k < 4) ? g_args[k] : 0; }

/* Nouveau cadre = copie du cadre courant (les globales restent visibles),
 * puis les paramètres sont liés par rc_appel_param. */
int rc_appel_entree(int nom) {
  int k;
  if (g_prof + 1 >= RC_MAXCADRES) { g_err = 5; return 0; }
  for (k = 0; k < 26; k++) g_cadres[g_prof + 1][k] = g_cadres[g_prof][k];
  g_prof++;
  g_fn_courant = nom;
  return 1;
}
int rc_appel_param(int k, int v) {
  int nom;
  /* le nom de la fonction appelée est dans g_fn_courant */
  nom = g_fn_courant;
  if (k >= 0 && k < g_fn_np[nom - 'a']) {
    int c = g_fn_param[nom - 'a'][k];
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
