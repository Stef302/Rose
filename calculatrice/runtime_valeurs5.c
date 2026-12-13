/* runtime_valeurs.c -- runtime de VALEURS de l'interpreteur Rose sur ARM.
 *
 * Encodage d'une valeur dans UN entier 32 bits (pas de tuple en Rose) :
 *   bit 0 = 0  -> PETIT ENTIER : valeur = v >> 1 (arithmetique), plage
 *                 [-2^30, 2^30-1] ;
 *   bit 0 = 1  -> POIGNEE d'objet : index = v >> 1 dans la table g_tag.
 *
 * Objets :
 *   1 = CHAINE  : caracteres = mots de g_arene[g_off .. g_off+g_len-1]
 *   2 = TABLE   : elements  = mots de g_arene[g_off .. g_off+g_len-1]
 *   3 = RATIONNEL : 2 mots [numerateur, denominateur] (entiers encodes),
 *                 toujours reduits, denominateur > 0 : decimaux EXACTS.
 *   4 = TABLE ASSOCIATIVE (dict) : mots par paires [cle, valeur], la cle
 *                 etant une CHAINE (poignee).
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
static int g_reclams;
static int g_stage[RV_MOTS];   /* transit des elements de table */
static int g_nstage;

extern int rc_err(int e);
extern int rc_racines(int *buf, int max);
extern void rc_racines_pose(int *buf, int n);

/* --- interrogation (mesure) --- */
int rv_mots_utilises(void) { return g_fin; }
int rv_objets(void) { return g_nobj; }
int rv_pic_mots(void) { return g_pic_mots; }
int rv_pic_objets(void) { return g_pic_obj; }
int rv_erreur(void) { return g_err; }
void rv_reset(void) { g_nobj = 0; g_fin = 0; g_err = 0; g_pic_mots = 0; g_pic_obj = 0; g_reclams = 0; g_nstage = 0; }

/* --- encodage --- */
static int est_int(int v) { return (v & 1) == 0; }
static int brut(int v) { return v >> 1; }
static int encode(int n) { return (int)((unsigned)n << 1); }
static int poignee(int ix) { return (ix << 1) | 1; }
static int indice(int v) { return v >> 1; }
/* Garde de poignee : une valeur impaire n'est un indice sur que si elle
 * designe un objet existant. Sans ce test, rv_truth/cmp/rv_index/rv_texte
 * lisaient g_tag/g_len/g_off hors bornes sur une poignee perimee. */
static int poignee_valide(int v) {
  int ix;
  if (est_int(v)) return 0;
  ix = indice(v);
  return ix >= 0 && ix < g_nobj;
}

/* type d'une valeur : -1 = entier, sinon l'etiquette de l'objet (garde de
 * bornes : une poignee invalide est vue comme un entier). */
static int type_de(int v) {
  int ix;
  if (est_int(v)) return -1;
  ix = indice(v);
  if (ix < 0 || ix >= g_nobj) return -1;
  return g_tag[ix];
}
static int est_chaine(int v) { return type_de(v) == 1; }
static int est_table(int v) { return type_de(v) == 2; }
static int est_ratio(int v) { return type_de(v) == 3; }
static int est_dict(int v) { return type_de(v) == 4; }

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

/* --- rationnels : decimaux EXACTS (numerateur/denominateur reduits) ---
 * Un rationnel est un objet de 2 mots : [num encode, den encode], den > 0.
 * Quand le denominateur vaut 1 on rend un ENTIER simple (indexation intacte).
 */
/* pgcd binaire (Stein) : que des decalages et des soustractions, aucune
 * division 64 bits (la chaine n'a pas de libgcc). */
static uint64_t pgcd64(uint64_t a, uint64_t b) {
  int s = 0;
  if (a == 0) return b;
  if (b == 0) return a;
  while (((a | b) & 1) == 0) { a >>= 1; b >>= 1; s++; }
  while ((a & 1) == 0) a >>= 1;
  while (b) {
    while ((b & 1) == 0) b >>= 1;
    if (a > b) { uint64_t t = a; a = b; b = t; }
    b -= a;
  }
  return a << s;
}
/* division 64 bits par soustractions decalees (aucune instruction de division). */
static uint64_t udiv64(uint64_t n, uint64_t d) {
  uint64_t q = 0, r = 0;
  int i;
  if (d == 0) return 0;
  for (i = 63; i >= 0; i--) {
    r = (r << 1) | ((n >> i) & 1ULL);
    if (r >= d) { r -= d; q |= 1ULL << i; }
  }
  return q;
}
static int creer_ratio(int64_t n, int64_t d) {
  int neg = 0;
  uint64_t un, ud, p;
  if (d == 0) return faute(2);
  if (d < 0) { n = -n; d = -d; }
  if (n < 0) { neg = 1; n = -n; }
  un = (uint64_t)n; ud = (uint64_t)d;
  p = pgcd64(un, ud);
  if (p > 1) { un = udiv64(un, p); ud = udiv64(ud, p); }
  if (ud == 1) return borne(neg ? -(int64_t)un : (int64_t)un);
  if (un >= RV_LIMITE || ud >= RV_LIMITE) return faute(3);
  { int off = g_fin, ix;
    if (g_fin + 2 > RV_MOTS) return faute(4);
    g_arene[g_fin++] = encode(neg ? -(int)un : (int)un);
    g_arene[g_fin++] = encode((int)ud);
    ix = nouvel_objet(3, off, 2);
    if (g_fin > g_pic_mots) g_pic_mots = g_fin;
    return poignee(ix);
  }
}
int rv_ratio(int num, int den) { return creer_ratio(num, den); }
static int ratio_num(int v) { int ix = indice(v); return brut(g_arene[g_off[ix]]); }
static int ratio_den(int v) { int ix = indice(v); return brut(g_arene[g_off[ix] + 1]); }
/* valeur numerique (entier ou rationnel) -> num/den ; 0 si autre type */
static int numerique(int v, int64_t *num, int64_t *den) {
  if (est_int(v)) { *num = brut(v); *den = 1; return 1; }
  if (est_ratio(v)) { *num = ratio_num(v); *den = ratio_den(v); return 1; }
  return 0;
}
static int est_nombre(int v) { return est_int(v) || est_ratio(v); }

/* op : 0 = +, 1 = -, 2 = *, 3 = / (exact) */
static int arith(int a, int b, int op) {
  int64_t na, da, nb, db, n, d;
  if (!numerique(a, &na, &da) || !numerique(b, &nb, &db)) return faute(1);
  if (op == 0) { n = na * db + nb * da; d = da * db; }
  else if (op == 1) { n = na * db - nb * da; d = da * db; }
  else if (op == 2) { n = na * nb; d = da * db; }
  else { if (nb == 0) return faute(2); n = na * db; d = da * nb; }
  return creer_ratio(n, d);
}

int rv_add(int a, int b) {
  if (est_int(a) && est_int(b)) return borne((int64_t)brut(a) + brut(b));
  if (est_chaine(a) && est_chaine(b)) {
    int ia = indice(a), ib = indice(b), k, off = g_fin;
    if (g_fin + g_len[ia] + g_len[ib] > RV_MOTS) return faute(4);
    for (k = 0; k < g_len[ia]; k++) g_arene[g_fin++] = g_arene[g_off[ia] + k];
    for (k = 0; k < g_len[ib]; k++) g_arene[g_fin++] = g_arene[g_off[ib] + k];
    { int ix = nouvel_objet(1, off, g_len[ia] + g_len[ib]);
      if (g_fin > g_pic_mots) g_pic_mots = g_fin;
      return poignee(ix); }
  }
  if (est_nombre(a) && est_nombre(b)) return arith(a, b, 0);
  return faute(1);
}
int rv_sub(int a, int b) {
  if (est_int(a) && est_int(b)) return borne((int64_t)brut(a) - brut(b));
  if (est_nombre(a) && est_nombre(b)) return arith(a, b, 1);
  return faute(1);
}
int rv_mul(int a, int b) {
  if (est_int(a) && est_int(b)) return borne((int64_t)brut(a) * brut(b));
  if (est_nombre(a) && est_nombre(b)) return arith(a, b, 2);
  return faute(1);
}
int rv_div(int a, int b) {
  if (!est_nombre(a) || !est_nombre(b)) return faute(1);
  return arith(a, b, 3);            /* division EXACTE (2.5 pour 10/4) */
}
/* « div » de Rose : division ENTIERE, quotient PLANCHER (vers -infini),
 * comme bdiv du moteur : -7 div 2 = -4, 7 div -2 = -4. */
int rv_div_ent(int a, int b) {
  int x, y, q;
  if (!est_int(a) || !est_int(b)) return faute(1);
  x = brut(a);
  y = brut(b);
  if (y == 0) return faute(2);
  q = x / y;
  if ((x % y != 0) && ((x < 0) != (y < 0))) q--;
  return encode(q);
}
int rv_mod(int a, int b) {
  int x, y, r;
  if (!est_int(a) || !est_int(b)) return faute(1);
  if (brut(b) == 0) return faute(2);
  x = brut(a); y = brut(b);
  r = x % y;
  /* modulo EUCLIDIEN de Rose (le reste suit le signe du diviseur) :
   * (0-17) % 5 = 3, alors que le % de C rend -2. */
  if (r != 0 && ((r < 0) != (y < 0))) r += y;
  return encode(r);
}
int rv_est_zero(int v) {
  int64_t n, d;
  if (numerique(v, &n, &d)) return n == 0;
  return 0;
}

/* puissance : entier^entier >= 0, exacte aussi pour un exposant negatif */
int rv_pow(int a, int b) {
  if (!est_int(b)) return faute(1);
  if (brut(b) < 0) return rv_div(rv_int(1), rv_pow(a, encode(-brut(b))));
  { int e = brut(b), r = rv_int(1);
    while (e > 0) {
      if (e & 1) r = rv_mul(r, a);
      a = rv_mul(a, a);
      e >>= 1;
    }
    return r;
  }
}

/* --- comparaisons : nombres, ou chaines (ordre lexicographique) --- */
static int cmp(int a, int b) {
  if (est_int(a) && est_int(b)) { int x = brut(a), y = brut(b); return x < y ? -1 : (x > y ? 1 : 0); }
  if (est_chaine(a) && est_chaine(b)) {
    int ia = indice(a), ib = indice(b), k, m = g_len[ia] < g_len[ib] ? g_len[ia] : g_len[ib];
    for (k = 0; k < m; k++) {
      int x = g_arene[g_off[ia] + k], y = g_arene[g_off[ib] + k];
      if (x != y) return x < y ? -1 : 1;
    }
    return g_len[ia] < g_len[ib] ? -1 : (g_len[ia] > g_len[ib] ? 1 : 0);
  }
  if (est_nombre(a) && est_nombre(b)) {
    int64_t na, da, nb, db, g, h;
    numerique(a, &na, &da); numerique(b, &nb, &db);
    g = na * db; h = nb * da;
    return g < h ? -1 : (g > h ? 1 : 0);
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
  int64_t n, d;
  if (numerique(v, &n, &d)) return n != 0;
  if (!poignee_valide(v)) return 0;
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
  int ix;
  if (est_int(v)) return encode(0);
  ix = indice(v);
  if (ix < 0 || ix >= g_nobj) return encode(0);
  if (g_tag[ix] == 4) return encode(g_len[ix] / 2);   /* dict : paires */
  return encode(g_len[ix]);
}

/* --- tables a capacite fixe ---
 * Les elements sont d'abord EMPILES dans une zone de transit : un element
 * qui alloue (chaîne, table imbriquee) ne peut donc plus ecraser les mots
 * deja ecrits pour la table en cours. rv_tab_cree recopie ensuite le bloc
 * dans l'arene. La zone de transit est une pile : une table imbriquee
 * depile ses propres elements avant que la table exterieure n'empile les siens.
 */
int rv_tab_debut(void) { return g_nstage; }
int rv_tab_ajoute(int v) {
  if (g_nstage >= RV_MOTS) return faute(4);
  g_stage[g_nstage++] = v;
  return v;
}
int rv_tab_cree(int debut, int len) {
  int ix, k, off = g_fin;
  if (g_fin + len > RV_MOTS) return faute(4);
  for (k = 0; k < len; k++) g_arene[g_fin++] = g_stage[debut + k];
  g_nstage = debut;              /* depile les elements de cette table */
  ix = nouvel_objet(2, off, len);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
/* --- chaines : indexation, tranche, concatenation ----------------------- */
static int chaine_egale(int a, int b) {
  int ia, ib, k;
  if (!est_chaine(a) || !est_chaine(b)) return 0;
  ia = indice(a); ib = indice(b);
  if (g_len[ia] != g_len[ib]) return 0;
  for (k = 0; k < g_len[ia]; k++)
    if (g_arene[g_off[ia] + k] != g_arene[g_off[ib] + k]) return 0;
  return 1;
}
/* copie de [off, off+len) en une CHAINE neuve. */
static int chaine_copie(int off, int len) {
  int k, debut = g_fin, ix;
  if (g_fin + len > RV_MOTS) return faute(4);
  for (k = 0; k < len; k++) g_arene[g_fin++] = g_arene[off + k];
  ix = nouvel_objet(1, debut, len);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
/* sous_chaine(s, debut, fin) : indices 0-based, fin EXCLUE, bornes rognees. */
int rv_sous_chaine(int s, int debut, int fin) {
  int i, j;
  if (!est_chaine(s)) return faute(1);
  if (!est_int(debut) || !est_int(fin)) return faute(1);
  i = brut(debut); j = brut(fin);
  if (i < 0) i = 0;
  if (j > g_len[indice(s)]) j = g_len[indice(s)];
  if (j < i) j = i;
  return chaine_copie(g_off[indice(s)] + i, j - i);
}
int rv_ordre(int s) {
  if (!est_chaine(s) || g_len[indice(s)] == 0) return faute(1);
  return encode(g_arene[g_off[indice(s)]]);
}
int rv_caractere(int c) {
  int ix, debut;
  if (!est_int(c)) return faute(1);
  debut = g_fin;
  if (g_fin + 1 > RV_MOTS) return faute(4);
  g_arene[g_fin++] = brut(c) & 0xFF;
  ix = nouvel_objet(1, debut, 1);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
/* concatener(liste) : joint toutes les chaines de la liste. */
int rv_concatener(int t) {
  int it, k, total = 0, debut, ix;
  if (est_chaine(t)) return t;
  if (!est_table(t)) return faute(1);
  it = indice(t);
  for (k = 0; k < g_len[it]; k++) {
    int e = g_arene[g_off[it] + k];
    if (!est_chaine(e)) return faute(1);
    total += g_len[indice(e)];
  }
  if (g_fin + total > RV_MOTS) return faute(4);
  debut = g_fin;
  for (k = 0; k < g_len[it]; k++) {
    int e = g_arene[g_off[it] + k], ie = indice(e), j;
    for (j = 0; j < g_len[ie]; j++) g_arene[g_fin++] = g_arene[g_off[ie] + j];
  }
  ix = nouvel_objet(1, debut, total);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}

/* --- listes dynamiques : joindre(l, x) rend une table copiee + x -------- */
int rv_joindre(int t, int v) {
  int it, k, off, ix;
  if (!est_table(t)) return faute(1);
  it = indice(t);
  if (g_fin + g_len[it] + 1 > RV_MOTS) return faute(4);
  off = g_fin;
  for (k = 0; k < g_len[it]; k++) g_arene[g_fin++] = g_arene[g_off[it] + k];
  g_arene[g_fin++] = v;
  ix = nouvel_objet(2, off, g_len[it] + 1);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}

/* --- tables associatives (dict) : paires [cle chaine, valeur] ---------- */
int rv_dict_cree(void) {
  int ix = nouvel_objet(4, g_fin, 0);
  return poignee(ix);
}
static int dict_trouve(int it, int cle) {
  int k;
  for (k = 0; k < g_len[it]; k += 2)
    if (chaine_egale(g_arene[g_off[it] + k], cle)) return k;
  return -1;
}
int rv_dict_set(int d, int cle, int v) {
  int id, k, trouve, nlen, off, ix;
  if (!est_dict(d) || !est_chaine(cle)) return faute(1);
  id = indice(d);
  trouve = dict_trouve(id, cle);
  nlen = (trouve >= 0) ? g_len[id] : g_len[id] + 2;
  if (g_fin + nlen > RV_MOTS) return faute(4);
  off = g_fin;
  for (k = 0; k < g_len[id]; k++) g_arene[g_fin++] = g_arene[g_off[id] + k];
  if (trouve >= 0) g_arene[off + trouve + 1] = v;
  else { g_arene[off + g_len[id]] = cle; g_arene[off + g_len[id] + 1] = v; }
  g_fin = off + nlen;              /* la paire ajoutee occupe 2 mots */
  ix = nouvel_objet(4, off, nlen);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
int rv_dict_existe(int d, int cle) {
  if (!est_dict(d) || !est_chaine(cle)) return faute(1);
  return encode(dict_trouve(indice(d), cle) >= 0 ? 1 : 0);
}
int rv_dict_cles(int d) {
  int id, k, off, ix;
  if (!est_dict(d)) return faute(1);
  id = indice(d);
  if (g_fin + g_len[id] / 2 > RV_MOTS) return faute(4);
  off = g_fin;
  for (k = 0; k < g_len[id]; k += 2) g_arene[g_fin++] = g_arene[g_off[id] + k];
  ix = nouvel_objet(2, off, g_len[id] / 2);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
int rv_dict_valeurs(int d) {
  int id, k, off, ix;
  if (!est_dict(d)) return faute(1);
  id = indice(d);
  if (g_fin + g_len[id] / 2 > RV_MOTS) return faute(4);
  off = g_fin;
  for (k = 1; k < g_len[id]; k += 2) g_arene[g_fin++] = g_arene[g_off[id] + k];
  ix = nouvel_objet(2, off, g_len[id] / 2);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
int rv_dict_supprime(int d, int cle) {
  int id, k, off, ix, n = 0;
  if (!est_dict(d) || !est_chaine(cle)) return faute(1);
  id = indice(d);
  if (g_fin + g_len[id] > RV_MOTS) return faute(4);
  off = g_fin;
  for (k = 0; k < g_len[id]; k += 2) {
    if (chaine_egale(g_arene[g_off[id] + k], cle)) continue;
    g_arene[g_fin++] = g_arene[g_off[id] + k];
    g_arene[g_fin++] = g_arene[g_off[id] + k + 1];
    n += 2;
  }
  ix = nouvel_objet(4, off, n);
  if (g_fin > g_pic_mots) g_pic_mots = g_fin;
  return poignee(ix);
}
/* Itération de dict (pour k dans d) : nombre de paires, -1 si d n'est pas un
 * dict ; i-eme cle (0 hors bornes : une cle est une chaine, jamais 0). */
int rv_dict_paires(int d) {
  if (!est_dict(d)) return -1;
  return g_len[indice(d)] / 2;
}
int rv_dict_cle(int d, int i) {
  int id;
  if (!est_dict(d)) return 0;
  id = indice(d);
  if (i < 0 || i * 2 >= g_len[id]) return 0;
  return g_arene[g_off[id] + i * 2];
}

int rv_index(int t, int ix) {
  int it, i;
  if (est_int(t)) return faute(1);
  it = indice(t);
  if (it < 0 || it >= g_nobj) return faute(1);
  if (g_tag[it] == 2) {                    /* table : indice entier */
    if (!est_int(ix)) return faute(1);
    i = brut(ix);
    if (i < 0 || i >= g_len[it]) return faute(1);
    return g_arene[g_off[it] + i];
  }
  if (g_tag[it] == 1) {                    /* chaine : un caractere */
    if (!est_int(ix)) return faute(1);
    i = brut(ix);
    if (i < 0 || i >= g_len[it]) return faute(1);
    return chaine_copie(g_off[it] + i, 1);
  }
  if (g_tag[it] == 4) {                    /* dict : cle chaine */
    int k;
    if (!est_chaine(ix)) return faute(1);
    k = dict_trouve(it, ix);
    if (k < 0) return faute(1);
    return g_arene[g_off[it] + k + 1];
  }
  return faute(1);
}

static int ecrire_i64(int64_t x, char *buf, int max) {
  char t[24]; int m = 0, n = 0;
  unsigned int u;
  if (x < 0) { if (n < max) buf[n++] = '-'; u = (unsigned int)(-x); }
  else u = (unsigned int)x;
  if (u == 0) t[m++] = '0';
  while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
  while (m > 0 && n < max) buf[n++] = t[--m];
  return n;
}
/* rationnel -> decimal EXACT : 1/3 s'ecrit 0.[3], 1/8 s'ecrit 0.125 */
static int ecrire_ratio(int v, char *buf, int max) {
  int n = ratio_num(v), d = ratio_den(v), ip, r;
  int m = 0, j, k, nc = 0, nvus = 0;
  int vus[32], chiffres[32];
  if (n < 0) { if (m < max) buf[m++] = '-'; n = -n; }
  ip = n / d; r = n % d;
  m += ecrire_i64(ip, buf + m, max - m);
  if (r == 0) return m;
  if (m < max) buf[m++] = '.';
  while (r && nc < 32) {
    int deja = -1, chiffre = 0;
    int64_t t;
    for (j = 0; j < nvus; j++) if (vus[j] == r) { deja = j; break; }
    if (deja >= 0) break;
    vus[nvus++] = r;
    t = (int64_t)r * 10;
    while (t >= d) { t -= d; chiffre++; }   /* 0..9 : pas de division 64 bits */
    r = (int)t;
    chiffres[nc++] = chiffre;
  }
  k = 0;
  while (k < nvus && (int64_t)vus[k] != r) k++;
  for (j = 0; j < nc; j++) {
    if (j == k && m < max) buf[m++] = '[';
    if (m < max) buf[m++] = (char)('0' + chiffres[j]);
  }
  if (k < nc && m < max) buf[m++] = ']';
  return m;
}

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
  if (est_ratio(v)) return ecrire_ratio(v, buf, max);
  if (est_chaine(v)) {
    for (k = 0; k < g_len[indice(v)] && n < max; k++) buf[n++] = (char)g_arene[g_off[indice(v)] + k];
    return n;
  }
  if (est_dict(v)) {
    int id = indice(v);
    if (n < max) buf[n++] = '{';
    for (k = 0; k < g_len[id] && n < max; k += 2) {
      if (k && n < max) buf[n++] = ',';
      n += rv_texte(g_arene[g_off[id] + k], buf + n, max - n);
      if (n < max) buf[n++] = ':';
      n += rv_texte(g_arene[g_off[id] + k + 1], buf + n, max - n);
    }
    if (n < max) buf[n++] = '}';
    return n;
  }
  if (!poignee_valide(v)) { if (n < max) buf[n++] = '?'; return n; }
  if (n < max) buf[n++] = '[';
  for (k = 0; k < g_len[indice(v)] && n < max; k++) {
    if (k && n < max) buf[n++] = ',';
    n += rv_texte(g_arene[g_off[indice(v)] + k], buf + n, max - n);
  }
  if (n < max) buf[n++] = ']';
  return n;
}

/* --- etape 2 : recuperation d'arene -------------------------------------
 *
 * Appelee entre deux instructions de PREMIER niveau (profondeur d'appel 0),
 * quand aucune valeur n'est en vol dans l'interpreteur : les seules valeurs
 * vivantes sont les RACINES (variables a..z du cadre courant + sorties).
 * Marquage des objets atteignables, compactage des descripteurs et des mots
 * dans l'ordre des anciens indices (destination <= source, donc copie sure),
 * traduction des poignees contenues dans les tables et dans les racines.
 */
#define RV_RACINES 66   /* 26 variables + 32 sorties + 8 dicts de boucle */

static int g_vivant[RV_OBJMAX];
static int g_file[RV_OBJMAX];
static int g_nouvel[RV_OBJMAX];
static int g_noff[RV_OBJMAX];
static int g_rac[RV_RACINES];
/* diagnostic : dernier handle invalide vu a la recuperation (0 = aucun) */
int rv_handle_invalide;
int rv_handle_ou;

static void marquer(int v) {
  int t = 0;
  if (est_int(v)) return;
  { int ix = indice(v);
    if (ix < 0 || ix >= g_nobj || g_vivant[ix]) return;
    g_vivant[ix] = 1; g_file[t++] = ix; }
  while (t) {
    int ix = g_file[--t], k, o = g_off[ix], l = g_len[ix];
    if (g_tag[ix] != 2 && g_tag[ix] != 4) continue;
    for (k = 0; k < l; k++) {
      int e = g_arene[o + k];
      if (!est_int(e)) {
        int j = indice(e);
        if (j >= 0 && j < g_nobj && !g_vivant[j]) {
          g_vivant[j] = 1;
          if (t < RV_OBJMAX) g_file[t++] = j;
        }
      }
    }
  }
}

int rv_recupere(void) {
  int nrac, k, i, n = 0, fin = 0, ancien = g_nobj;
  if (g_err) return 0;
  nrac = rc_racines(g_rac, RV_RACINES);
  for (k = 0; k < RV_OBJMAX; k++) { g_vivant[k] = 0; g_nouvel[k] = -1; }
  for (k = 0; k < nrac; k++) marquer(g_rac[k]);
  for (i = 0; i < g_nobj; i++) if (g_vivant[i]) {
    g_nouvel[i] = n++;
    g_noff[i] = fin;
    fin += g_len[i];
  }
  for (i = 0; i < g_nobj; i++) if (g_vivant[i]) {
    int o = g_off[i], l = g_len[i], d = g_noff[i], j;
    if (g_tag[i] == 1) {
      for (j = 0; j < l; j++) g_arene[d + j] = g_arene[o + j];
    } else {
      for (j = 0; j < l; j++) {
        int e = g_arene[o + j], ie;
        if (est_int(e)) { g_arene[d + j] = e; continue; }
        ie = indice(e);
        if (ie < 0 || ie >= g_nobj || !g_vivant[ie]) {
          rv_handle_invalide = e; rv_handle_ou = 1;
          g_arene[d + j] = 0;
        } else g_arene[d + j] = poignee(g_nouvel[ie]);
      }
    }
  }
  { int m = 0;
    for (i = 0; i < g_nobj; i++) if (g_vivant[i]) {
      g_tag[m] = g_tag[i]; g_off[m] = g_noff[i]; g_len[m] = g_len[i]; m++;
    } }
  g_fin = fin;
  g_reclams++;
  /* Les racines sont encore des indices ANCIENS : les valider contre l'ancien
   * g_nobj (avant l'affectation), sinon un objet vivant d'indice >= au nouveau
   * nombre d'objets etait declare invalide et la racine mise a 0. */
  for (k = 0; k < nrac; k++)
    if (!est_int(g_rac[k])) {
      int ik = indice(g_rac[k]);
      if (ik < 0 || ik >= ancien || !g_vivant[ik]) {
        rv_handle_invalide = g_rac[k]; rv_handle_ou = 2;
        g_rac[k] = 0;
      } else g_rac[k] = poignee(g_nouvel[ik]);
    }
  g_nobj = n;
  rc_racines_pose(g_rac, nrac);
  return g_fin;
}
int rv_reclams(void) { return g_reclams; }

