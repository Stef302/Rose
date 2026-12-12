/* runtime_valeurs.c -- runtime de VALEURS de l'interpreteur Rose sur ARM.
 *
 * Encodage d'une valeur dans UN entier 32 bits (pas de tuple en Rose) :
 *   bit 0 = 0  -> PETIT ENTIER : valeur = v >> 1 (arithmetique), plage
 *                 [-2^30, 2^30-1] ;
 *   bit 0 = 1  -> POIGNEE d'objet : index = v >> 1 dans la table g_tag.
 *
 * Objets (etape 1) :
 *   1 = CHAINE  : caracteres = mots de g_arene[g_off .. g_off+g_len-1]
 *   2 = TABLE   : elements  = mots de g_arene[g_off .. g_off+g_len-1]
 *
 * L'arène est un tampon STATIQUE a bump (aucune recuperation a l'etape 1) :
 * c'est exactement le "tas" mesure (rv_mots_utilises = pic). Les tailles sont
 * des parametres de compilation pour chiffrer chaque etape.
 */
#include <stdint.h>

#ifndef RV_MOTS
#define RV_MOTS 4096          /* 16 Kio d'arène de valeurs */
#endif
#ifndef RV_OBJMAX
#define RV_OBJMAX 128         /* descripteurs d'objets */
#endif

#define RV_LIMITE (1073741824) /* 2^30 */

static int g_tag[RV_OBJMAX];
static int g_off[RV_OBJMAX];
static int g_len[RV_OBJMAX];
static int g_nobj;
static int g_arene[RV_MOTS];
static int g_fin;
static int g_err;
static int g_pic_mots;
static int g_pic_obj;

extern int rc_err(int e);

/* --- interrogation (mesure) --- */
int rv_mots_utilises(void) { return g_fin; }
int rv_objets(void) { return g_nobj; }
int rv_pic_mots(void) { return g_pic_mots; }
int rv_pic_objets(void) { return g_pic_obj; }
int rv_erreur(void) { return g_err; }
void rv_reset(void) { g_nobj = 0; g_fin = 0; g_err = 0; g_pic_mots = 0; g_pic_obj = 0; }

/* --- encodage --- */
static int est_int(int v) { return (v & 1) == 0; }
static int brut(int v) { return v >> 1; }
static int encode(int n) { return (int)((unsigned)n << 1); }
static int poignee(int ix) { return (ix << 1) | 1; }
static int indice(int v) { return v >> 1; }

static int faute(int code) { g_err = code; rc_err(code); return 0; }

static int nouvel_objet(int tag, int off, int len) {
  int ix;
  if (g_nobj >= RV_OBJMAX) return faute(4);
  ix = g_nobj++;
  g_tag[ix] = tag;
  g_off[ix] = off;
  g_len[ix] = len;
  if (g_nobj > g_pic_obj) g_pic_obj = g_nobj;
  return ix;
}

/* --- constructeurs --- */
int rv_int(int n) { return encode(n); }
int rv_est_int(int v) { return est_int(v); }

/* --- entiers : arithmetique bornee, debordement SIGNALE (le mur bigint) --- */
static int borne(int64_t x) {
  if (x >= RV_LIMITE || x < -RV_LIMITE) return faute(3);
  return encode((int)x);
}

int rv_add(int a, int b) {
  if (est_int(a) && est_int(b)) return borne((int64_t)brut(a) + brut(b));
  if (!est_int(a) && !est_int(b) && g_tag[indice(a)] == 1 && g_tag[indice(b)] == 1) {
    int ia = indice(a), ib = indice(b), k, off = g_fin;
    if (g_fin + g_len[ia] + g_len[ib] > RV_MOTS) return faute(4);
    for (k = 0; k < g_len[ia]; k++) g_arene[g_fin++] = g_arene[g_off[ia] + k];
    for (k = 0; k < g_len[ib]; k++) g_arene[g_fin++] = g_arene[g_off[ib] + k];
    { int ix = nouvel_objet(1, off, g_len[ia] + g_len[ib]);
      if (g_fin > g_pic_mots) g_pic_mots = g_fin;
      return poignee(ix); }
  }
  return faute(1);
}
int rv_sub(int a, int b) { if (est_int(a) && est_int(b)) return borne((int64_t)brut(a) - brut(b)); return faute(1); }
int rv_mul(int a, int b) { if (est_int(a) && est_int(b)) return borne((int64_t)brut(a) * brut(b)); return faute(1); }
int rv_div(int a, int b) {
  if (!est_int(a) || !est_int(b)) return faute(1);
  if (brut(b) == 0) return faute(2);
  if (brut(a) == -1073741824 && brut(b) == -1) return faute(3);
  return encode(brut(a) / brut(b));
}
int rv_mod(int a, int b) {
  if (!est_int(a) || !est_int(b)) return faute(1);
  if (brut(b) == 0) return faute(2);
  return encode(brut(a) % brut(b));
}
int rv_est_zero(int v) { return (est_int(v) && brut(v) == 0) ? 1 : 0; }

/* --- comparaisons : entiers, ou chaines (ordre lexicographique) --- */
static int cmp(int a, int b) {
  if (est_int(a) && est_int(b)) { int x = brut(a), y = brut(b); return x < y ? -1 : (x > y ? 1 : 0); }
  if (!est_int(a) && !est_int(b) && g_tag[indice(a)] == 1 && g_tag[indice(b)] == 1) {
    int ia = indice(a), ib = indice(b), k, m = g_len[ia] < g_len[ib] ? g_len[ia] : g_len[ib];
    for (k = 0; k < m; k++) {
      int x = g_arene[g_off[ia] + k], y = g_arene[g_off[ib] + k];
      if (x != y) return x < y ? -1 : 1;
    }
    return g_len[ia] < g_len[ib] ? -1 : (g_len[ia] > g_len[ib] ? 1 : 0);
  }
  faute(1);
  return 0;
}
int rv_lt(int a, int b) { return encode(cmp(a, b) < 0 ? 1 : 0); }
int rv_le(int a, int b) { return encode(cmp(a, b) <= 0 ? 1 : 0); }
int rv_gt(int a, int b) { return encode(cmp(a, b) > 0 ? 1 : 0); }
int rv_ge(int a, int b) { return encode(cmp(a, b) >= 0 ? 1 : 0); }
int rv_eq(int a, int b) { return encode(cmp(a, b) == 0 ? 1 : 0); }
int rv_ne(int a, int b) { return encode(cmp(a, b) != 0 ? 1 : 0); }

/* 0/1 BRUT pour les conditions de l'interpreteur (si, tant_que, et, ou). */
int rv_truth(int v) {
  if (est_int(v)) return brut(v) != 0;
  return g_len[indice(v)] != 0;
}

/* --- chaines courtes --- */
int rv_str_debut(void) { return g_fin; }
int rv_str_ajoute(int c) {
  if (g_fin >= RV_MOTS) return faute(4);
  g_arene[g_fin++] = c & 0xFF;
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return c;
}
/* L'interpreteur connait le debut (rv_str_debut) et la longueur. */
int rv_str_cree(int debut, int len) {
  int ix = nouvel_objet(1, debut, len);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}

int rv_longueur(int v) {
  if (est_int(v)) return encode(0);
  return encode(g_len[indice(v)]);
}

/* --- tables a capacite fixe --- */
int rv_tab_debut(void) { return g_fin; }
int rv_tab_ajoute(int v) {
  if (g_fin >= RV_MOTS) return faute(4);
  g_arene[g_fin++] = v;
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return v;
}
int rv_tab_cree(int debut, int len) {
  int ix = nouvel_objet(2, debut, len);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
int rv_index(int t, int ix) {
  int it, i;
  if (est_int(t)) return faute(1);
  it = indice(t);
  if (g_tag[it] != 2) return faute(1);
  if (!est_int(ix)) return faute(1);
  i = brut(ix);
  if (i < 0 || i >= g_len[it]) return faute(1);
  return g_arene[g_off[it] + i];
}

/* --- rendu texte d'une valeur (pour l'ecran / les captures) --- */
int rv_texte(int v, char *buf, int max) {
  int n = 0, k;
  if (est_int(v)) {
    char t[12]; int m = 0; unsigned u; int x = brut(v);
    if (x < 0) { if (n < max) buf[n++] = '-'; u = (unsigned)(-x); } else u = (unsigned)x;
    if (u == 0) t[m++] = '0';
    while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
    for (k = m - 1; k >= 0 && n < max; k--) buf[n++] = t[k];
    return n;
  }
  if (g_tag[indice(v)] == 1) {
    for (k = 0; k < g_len[indice(v)] && n < max; k++) buf[n++] = (char)g_arene[g_off[indice(v)] + k];
    return n;
  }
  if (n < max) buf[n++] = '[';
  for (k = 0; k < g_len[indice(v)] && n < max; k++) {
    if (k && n < max) buf[n++] = ',';
    n += rv_texte(g_arene[g_off[indice(v)] + k], buf + n, max - n);
  }
  if (n < max) buf[n++] = ']';
  return n;
}
