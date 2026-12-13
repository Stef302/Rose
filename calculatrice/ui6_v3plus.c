/* ui6_v3plus.c -- Rose V3+ : la base V3 (calculatrice/echelle/rose_v3.nwa,
 * source e64f448 : ui6.c d'alors, sans aucun correctif de redessin) avec les
 * greffes utiles de la branche :
 *   + editeur UTF-8 conscient (sequences dessinees d'un bloc, curseur et
 *     retour arriere sur des sequences entieres) ;
 *   + palette TOOLBOX etendue (35 symboles, touches fleches + OK) ;
 *   + touches sqrt et pi mappees vers l'insertion de « √ » et « π » ;
 *   + icone historique de la rose (tuile rouge a coins arrondis).
 * EXPLICITEMENT ABSENTS (ils restent dans la branche principale, ui6.c) :
 *   - le correctif du tremblement (plus de repeint au repos) ;
 *   - le repeint apres ON_OFF (trou de temps > 2 s) ;
 *   - le repeint sur l'evenement ON_OFF (8).
 * La boucle ci-dessous repeint donc a chaque evenement, comme la V3 : c'est
 * ce comportement qui survit a la veille sur la vraie machine (mesure).
 *
 * ui.c -- Rose Studio v2 : editeur de scripts Rose pour NumWorks.
 *
 * Ecran 320x240 RGB565, clavier EADK.
 * - menu principal : Editeur / Exemples / Aide / A propos
 * - editeur : defilement, curseur clignotant, selection (MAJ+fleches),
 *   coloration syntaxique SANS BLEU (rouge vif + lime)
 * - exemples Rose integres, charges dans l'editeur puis executes par
 *   l'interpreteur Rose abaisse en Thumb (app.rose -> rose_executer)
 * - panneau de sortie (resultats / erreur)
 * - memoire douce du dernier script (menu <-> editeur dans la session)
 */
#include <eadk.h>
#include <stdint.h>
#include <stdbool.h>

#include "externes_embarques.h"

/* Methode de redessin de Rose Studio :
 *   1 = A : redessin differentiel par lignes / rectangles modifies
 *           (METHODE OFFICIELLE, par defaut) ;
 *   0 = ancienne Rose V3+ : tout l'ecran a chaque evenement (reference) ;
 *   2 = B : aucun redessin sur Idle/None, seulement sur un evenement reel ;
 *   3 = C : zone de contenu seule (barre de titre gardee si inchangee) ;
 *   4 = D : double tampon complet de la liste d'affichage (rects + textes),
 *           seules les operations absentes de la trame precedente sont
 *           rejouees ; trame identique = zero appel graphique.
 * Les methodes 2 a 4 ne sont plus livrees (essais du 13/12/2026).
 * Aucune variante ne touche au traitement ON_OFF de la V3+ : sur
 * l'evenement 8, tout est redessine (et le tampon de D est invalide). */
#ifndef ROSE_REDRAW
#define ROSE_REDRAW 1   /* A : methode officielle de Rose Studio ; 0 = ancienne V3+ */
#endif

/* 1 si l'evenement n'est pas une touche : Idle 223, None 216, Timeout 225. */
static int est_repos(eadk_event_t e) {
  return e == 223 || e == 216 || e == 225;
}

/* Metadonnees exigees par le format .nwa. */
/* Nom de l'app : redefinissable a la compilation pour le catalogue du
 * flasheur et ses variantes (-DROSE_APP_NOM='"Rose Studio"'). */
#ifndef ROSE_APP_NOM
#define ROSE_APP_NOM "Rose V3+"
#endif
const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = ROSE_APP_NOM;
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

/* ---- interpreteur Rose compile en Thumb ---- */
extern int rose_executer(int *script, int n);

/* ---- etat du runtime rc_* (runtime_app.c) ---- */
void rc_reset(void);
int rc_nout(void);
int rc_out(int k);
int rv_texte(int v, char *buf, int max);
void rv_reset(void);
int rc_erreur(void);
int rc_vars_efface(void);
void rc_plancher_pose(void);   /* garde de pile du runtime (32 Kio) */

/* ---- runtime graphique (runtime_graph6.c) ---- */
int rg_appels(void);
void rg_reset(void);

/* Appelee par l'interpreteur (runtime_app5.c) tous les 8192 tours d'un
 * script : un appel EADK rend la main au noyau (interruptions, chien de
 * garde). Sans cela, un script purement calculatoire ne rend jamais la main
 * et la calculatrice finit par se reinitialiser. */
void rc_yield_app(void) { eadk_timing_msleep(1); }

/* ---- utilitaires sans libc ---- */
static int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }
static void scopy(char *d, const char *s) { while ((*d++ = *s++)) {} }
static void scatch(char *d, const char *s) { while (*d) d++; while ((*d++ = *s++)) {} }

static void u32str(uint32_t x, char *out) {
  char tmp[12]; int i = 0;
  if (x == 0) tmp[i++] = '0';
  while (x) { tmp[i++] = (char)('0' + x % 10); x /= 10; }
  int j = 0; while (i) out[j++] = tmp[--i];
  out[j] = 0;
}
static void i32str(int32_t x, char *out) {
  if (x < 0) { *out++ = '-'; u32str((uint32_t)(-(int64_t)x), out); }
  else u32str((uint32_t)x, out);
}

#if ROSE_REDRAW == 4
/* ---- D : double tampon de la liste d'affichage ----------------------------
 * Chaque primitive (plein, texte) est enregistree au lieu d'etre envoyee.
 * En fin de trame, la nouvelle liste est comparee a la precedente :
 *  - rectangles : un rectangle identique reste a l'ecran ; un rectangle
 *    disparu est efface (noir) ; un rectangle nouveau est dessine ;
 *  - textes : un texte identique a la meme position et non recouvert par un
 *    rectangle modifie n'est pas redessine ;
 *  - ordre d'emission : effacements, rectangles normaux, textes, puis
 *    rectangles « post » (curseur, separateur : dessines apres le texte dans
 *    la reference, ils le restent ici).
 * Trame identique (repos) = aucun appel graphique.
 */
#define DL_RMAX 256      /* rectangles par trame (UI : < 40) */
#define DL_TMAX 1024     /* textes par trame (editeur plein : ~320) */
#define DL_ARENE 6144    /* octets de texte par trame */

typedef struct { int x, y, w, h; eadk_color_t c; int post; } dl_rect;
typedef struct { int x, y; eadk_color_t fg, bg; int off, len; int sale; } dl_txt;

static dl_rect dlr[DL_RMAX], dlr_prec[DL_RMAX];
static int dlr_n, dlr_prec_n;
static dl_txt dlt[DL_TMAX], dlt_prec[DL_TMAX];
static int dlt_n, dlt_prec_n;
static char dla[DL_ARENE], dla_prec[DL_ARENE];
static int dla_n, dla_prec_n;
static int dl_post;       /* 1 : les prochains plein sont des rectangles post */
static int dl_deborde;    /* liste pleine : la suite est dessinee directement */
static int dl_invalide;   /* tout rejouer (ON_OFF, dessin, depassement) */
static int dl_emis;       /* nombre d'appels graphiques emis (mesure) */

static void dl_plein(int x, int y, int w, int h, eadk_color_t c) {
  if (dl_deborde || dlr_n >= DL_RMAX) { dl_deborde = 1; return; }
  dlr[dlr_n].x = x; dlr[dlr_n].y = y; dlr[dlr_n].w = w; dlr[dlr_n].h = h;
  dlr[dlr_n].c = c; dlr[dlr_n].post = dl_post;
  dlr_n++;
}

static void dl_texte(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  int n = 0;
  while (s[n]) n++;
  if (dl_deborde || dlt_n >= DL_TMAX || dla_n + n + 1 > DL_ARENE) { dl_deborde = 1; return; }
  dlt[dlt_n].x = x; dlt[dlt_n].y = y;
  dlt[dlt_n].fg = fg; dlt[dlt_n].bg = bg;
  dlt[dlt_n].off = dla_n;
  dlt[dlt_n].len = n;
  dlt[dlt_n].sale = 0;
  { int k; for (k = 0; k < n; k++) dla[dla_n++] = s[k]; }
  dla[dla_n++] = 0;
  dlt_n++;
}

static int dl_croise(const dl_rect *r, const dl_txt *t) {
  int tw = 7 * t->len, th = 14;
  return t->x < r->x + r->w && t->x + tw > r->x &&
         t->y < r->y + r->h && t->y + th > r->y;
}

static void dl_emis_rect(int x, int y, int w, int h, eadk_color_t c) {
  eadk_display_push_rect_uniform((eadk_rect_t){(uint16_t)x, (uint16_t)y,
                                               (uint16_t)w, (uint16_t)h}, c);
  dl_emis++;
}

static void dl_emis_texte(const dl_txt *t) {
  eadk_display_draw_string(dla + t->off,
                           (eadk_point_t){(uint16_t)t->x, (uint16_t)t->y},
                           false, t->fg, t->bg);
  dl_emis++;
}

/* couleur de fond de la trame courante a (x, y) : dernier rectangle qui
 * couvre le point, sinon noir (le plein(0,0,320,240,NOIR) est toujours la). */
static eadk_color_t dl_fond(int x, int y) {
  int i;
  for (i = dlr_n - 1; i >= 0; i--)
    if (x >= dlr[i].x && x < dlr[i].x + dlr[i].w &&
        y >= dlr[i].y && y < dlr[i].y + dlr[i].h) return dlr[i].c;
  return 0x0000;
}

/* vide la trame enregistree vers l'ecran, puis devient la reference */
static void dl_vider(void) {
  static char vu_r[DL_RMAX], vu_t[DL_TMAX];
  int i, j;

  if (dl_deborde) dl_invalide = 1;

  if (dl_invalide) {
    /* tout rejouer, dans l'ordre d'origine de la reference */
    for (i = 0; i < dlr_n; i++) if (!dlr[i].post) dl_emis_rect(dlr[i].x, dlr[i].y, dlr[i].w, dlr[i].h, dlr[i].c);
    for (i = 0; i < dlt_n; i++) dl_emis_texte(&dlt[i]);
    for (i = 0; i < dlr_n; i++) if (dlr[i].post) dl_emis_rect(dlr[i].x, dlr[i].y, dlr[i].w, dlr[i].h, dlr[i].c);
  } else {
    for (i = 0; i < dlr_prec_n; i++) vu_r[i] = 0;
    for (i = 0; i < dlt_prec_n; i++) vu_t[i] = 0;

    /* 1. rectangles effaces : presents avant, absents maintenant */
    for (j = 0; j < dlr_prec_n; j++) {
      int trouve = 0;
      for (i = 0; i < dlr_n; i++) {
        if (vu_r[i]) continue;
        if (dlr[i].x == dlr_prec[j].x && dlr[i].y == dlr_prec[j].y &&
            dlr[i].w == dlr_prec[j].w && dlr[i].h == dlr_prec[j].h &&
            dlr[i].c == dlr_prec[j].c && dlr[i].post == dlr_prec[j].post) {
          vu_r[i] = 1; trouve = 1; break;
        }
      }
      if (!trouve) {
        dl_emis_rect(dlr_prec[j].x, dlr_prec[j].y, dlr_prec[j].w, dlr_prec[j].h,
                     dl_fond(dlr_prec[j].x, dlr_prec[j].y));
        for (i = 0; i < dlt_n; i++) if (dl_croise(&dlr_prec[j], &dlt[i])) dlt[i].sale = 1;
      }
    }
    /* 2. rectangles nouveaux (hors post) */
    for (i = 0; i < dlr_n; i++) {
      if (dlr[i].post) continue;
      if (!vu_r[i]) {
        dl_emis_rect(dlr[i].x, dlr[i].y, dlr[i].w, dlr[i].h, dlr[i].c);
        for (j = 0; j < dlt_n; j++) if (dl_croise(&dlr[i], &dlt[j])) dlt[j].sale = 1;
      }
    }
    /* 3. textes : appariement par position + contenu */
    for (i = 0; i < dlt_n; i++) {
      int trouve = 0;
      if (!dlt[i].sale) {
        for (j = 0; j < dlt_prec_n; j++) {
          if (vu_t[j]) continue;
          if (dlt_prec[j].x == dlt[i].x && dlt_prec[j].y == dlt[i].y &&
              dlt_prec[j].len == dlt[i].len && dlt_prec[j].fg == dlt[i].fg &&
              dlt_prec[j].bg == dlt[i].bg) {
            int k, egal = 1;
            for (k = 0; k < dlt[i].len; k++)
              if (dla_prec[dlt_prec[j].off + k] != dla[dlt[i].off + k]) { egal = 0; break; }
            if (egal) { vu_t[j] = 1; trouve = 1; break; }
          }
        }
      }
      dlt[i].sale = !trouve;
    }
    /* 4. textes precedents non repris : effaces avec le fond courant, sauf si
     * un texte plus long ou egal est redessine a la meme position (il couvre
     * deja tout l'ancien avec son propre fond). */
    for (j = 0; j < dlt_prec_n; j++) {
      int x, y, w, couvert = 0;
      if (vu_t[j]) continue;
      x = dlt_prec[j].x; y = dlt_prec[j].y; w = 7 * dlt_prec[j].len;
      for (i = 0; i < dlt_n; i++)
        if (dlt[i].x == x && dlt[i].y == y && dlt[i].len >= dlt_prec[j].len) { couvert = 1; break; }
      if (couvert) continue;
      dl_emis_rect(x, y, w, 14, dl_fond(x, y));
      for (i = 0; i < dlt_n; i++)
        if (dlt[i].x < x + w && dlt[i].x + 7 * dlt[i].len > x &&
            dlt[i].y < y + 14 && dlt[i].y + 14 > y) dlt[i].sale = 1;
    }
    /* 5. textes nouveaux ou invalides */
    for (i = 0; i < dlt_n; i++) if (dlt[i].sale) dl_emis_texte(&dlt[i]);
    /* 6. rectangles post nouveaux (curseur, separateur) */
    for (i = 0; i < dlr_n; i++) {
      if (!dlr[i].post || vu_r[i]) continue;
      dl_emis_rect(dlr[i].x, dlr[i].y, dlr[i].w, dlr[i].h, dlr[i].c);
    }
  }

  /* la trame courante devient la reference */
  dlr_prec_n = dlr_n;
  for (i = 0; i < dlr_n; i++) dlr_prec[i] = dlr[i];
  dlt_prec_n = dlt_n;
  for (i = 0; i < dlt_n; i++) dlt_prec[i] = dlt[i];
  dla_prec_n = dla_n;
  for (i = 0; i < dla_n; i++) dla_prec[i] = dla[i];
  dlr_n = 0; dlt_n = 0; dla_n = 0;
  dl_deborde = 0;
  dl_invalide = 0;
}
#endif

/* ---- ecran ---- */
#define ECRAN_L 320
#define ECRAN_H 240
#define CH 7              /* largeur du glyphe (petite police KD : 7x14) */
#define LH 15             /* pas de ligne */
#define X0 4
#define Y_ED 20
#define NLI 7             /* lignes visibles dans l'editeur */
#define Y_SORTIE (Y_ED + NLI * LH + 2)
#define NSORTIE 6
#define Y_PIED 226

/* Palette : ROUGE VIF + LIME, aucun bleu. */
#define NOIR 0x0000
#define BLANC 0xFFFF
#define ROUGE 0xF800        /* rouge vif : en-tetes, mots-cles, erreurs */
#define ROUGE_SOMBRE 0xA000 /* rouge sombre : operateurs */
#define LIME 0x07E0         /* lime : nombres, curseur, selection */
#define LIME_CLAIR 0xB7E0   /* lime clair : chaines */
#define GRIS 0x8410         /* commentaires, textes secondaires */
#define GRIS_FONCE 0x4208

/* ---- tampon d'edition ---- */
#define MAXL 16
#define MAXC 44
static char lignes[MAXL][MAXC + 1];
static int llen[MAXL];
static int nlig = 1;
static int lig, col;
static int haut;          /* premiere ligne affichee (defilement) */
static int sel_ancre = -1; /* colonne d'ancrage de la selection, -1 = aucune */
static int curseur_on = 1;

/* ---- memoire douce du dernier script ---- */
static char sauv_lignes[MAXL][MAXC + 1];
static int sauv_llen[MAXL];
static int sauv_nlig;
static int sauv_lig, sauv_col;

/* ---- resultats ---- */
static int sorties[32];
static int nsorties;
static int err;
static int execute;
static int dessin_actif;   /* un script graphique a dessine : garder l'ecran */

/* ---- ecrans ---- */
enum { ECRAN_MENU, ECRAN_EDIT, ECRAN_EXEMPLES, ECRAN_AIDE, ECRAN_APROPOS, ECRAN_SYMBOLES, ECRAN_SCRIPTS, ECRAN_CONSOLE };
static int ecran = ECRAN_MENU;
static int menu_sel;
static int ex_sel;

/* ---- scripts embarques dans le .nwa (donnees externes en flash) ---- */
static emb_script emb_liste[EMB_MAX];
static int emb_nb;          /* nombre de scripts listes */
static int emb_genre;       /* 0 aucun, 1 brut, 2 lot, -1 lot invalide */
static int emb_sel;         /* selection dans la liste */
static int emb_haut;        /* premiere entree affichee (defilement) */
static int lecture_seule;   /* le script affiche vient des donnees externes */
static int retour_liste;    /* editeur ouvert depuis la liste : BACK y revient */
static const char *statut;  /* message discret sous l'editeur (0 = aucun) */

/* ---- exemples Rose integres ---- */
/* les 5 exemples de base, puis les exemples de DESSIN generes depuis
 * exemples_dessin.rose (gen_exemples.py -> exemples_inc.h) */
static const char *const exemple_noms[] = {
  "factorielle", "fibonacci", "boucle", "si / sinon", "tant_que"
};
static const char *const exemple_desc[] = {
  "n! par une boucle", "suite de Fibonacci", "carres de 0 a 4",
  "test pair / impair", "compte a rebours", "decimaux, listes, dict, pour"
};
static const char *const exemple_code[] = {
  "# factorielle de 5\n"
  "n = 5\n"
  "f = 1\n"
  "i = 1\n"
  "tant_que i <= n {\n"
  "  f = f * i\n"
  "  i = i + 1\n"
  "}\n"
  ">> f",

  "# Fibonacci\n"
  "a = 0\n"
  "b = 1\n"
  "i = 0\n"
  "tant_que i < 6 {\n"
  "  >> a\n"
  "  c = a + b\n"
  "  a = b\n"
  "  b = c\n"
  "  i = i + 1\n"
  "}",

  "# carres\n"
  "i = 0\n"
  "tant_que i < 5 {\n"
  "  >> i * i\n"
  "  i = i + 1\n"
  "}",

  "# pair ou impair\n"
  "x = 7\n"
  "si x % 2 == 0 {\n"
  "  >> 100\n"
  "} sinon {\n"
  "  >> 200\n"
  "}\n"
  "si x > 5 {\n"
  "  >> x\n"
  "} sinon {\n"
  "  >> 0\n"
  "}",

  "# compte a rebours\n"
  "n = 3\n"
  "tant_que n > 0 {\n"
  "  >> n\n"
  "  n = n - 1\n"
  "}",

  "# nouveautes du langage\n"
  ">> 1.5 + 2.25\n"
  "s = \"bonjour\"\n"
  ">> s[2]\n"
  ">> sous_chaine(s, 1, 4)\n"
  "l = [1, 2]\n"
  "joindre(l, 3)\n"
  ">> l\n"
  "d = table()\n"
  "inserer(d, \"a\", 7)\n"
  ">> d[\"a\"]\n"
  "$t = 0\n"
  "pour i de 0 vers 4 { $t = $t + i }\n"
  ">> $t\n"
  ">> 2 ^ 10"
};
#define NEX_BASE 6

#include "exemples_inc.h"   /* exemple_dessin_noms / _code / NEX_DESSIN */

#define NEX (NEX_BASE + NEX_DESSIN)
static const char *nom_exemple(int q) {
  return q < NEX_BASE ? exemple_noms[q] : exemple_dessin_noms[q - NEX_BASE];
}
static const char *desc_exemple(int q) {
  return q < NEX_BASE ? exemple_desc[q] : "dessin : voir le script";
}
static const char *code_exemple(int q) {
  return q < NEX_BASE ? exemple_code[q] : exemple_dessin_code[q - NEX_BASE];
}

/* ---- coloration ---- */
static int est_lettre(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
static int est_chiffre(int c) { return c >= '0' && c <= '9'; }

/* vrai si le mot [d, f) est un mot-cle Rose */
static int mot_cle(const char *s, int d, int f) {
  static const char *const cles[] = {"si", "sinon", "tant_que", "fn", "retour", "pour", "vrai", "faux", "et", "ou", "non"};
  int k;
  for (k = 0; k < (int)(sizeof(cles) / sizeof(cles[0])); k++) {
    const char *m = cles[k];
    int n = slen(m), j;
    if (f - d != n) continue;
    for (j = 0; j < n; j++) if (s[d + j] != m[j]) break;
    if (j == n) return 1;
  }
  return 0;
}

/* couleur de chaque caractere de la ligne l (aucun bleu) */
static void colorer(int l, eadk_color_t *c) {
  const char *s = lignes[l];
  int n = llen[l], i = 0;
  while (i < n) {
    char ch = s[i];
    if (ch == '"') {
      int j = i;
      c[j++] = LIME_CLAIR;
      while (j < n && s[j] != '"') c[j++] = LIME_CLAIR;
      if (j < n) c[j++] = LIME_CLAIR;
      i = j;
    } else if (ch == '#') {
      while (i < n) c[i++] = GRIS;
    } else if (est_chiffre((unsigned char)ch)) {
      int j = i;
      while (j < n && est_chiffre((unsigned char)s[j])) c[j++] = LIME;
      i = j;
    } else if (est_lettre((unsigned char)ch)) {
      int j = i;
      while (j < n && est_lettre((unsigned char)s[j])) j++;
      eadk_color_t q = mot_cle(s, i, j) ? ROUGE : BLANC;
      while (i < j) c[i++] = q;
    } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' ||
               ch == '=' || ch == '<' || ch == '>' || ch == '!' || ch == '&' || ch == '|') {
      c[i++] = ROUGE_SOMBRE;
    } else {
      c[i++] = BLANC;
    }
  }
}

/* ---- dessin ---- */
static int saute_bandeau;   /* mode C : la barre de titre reste a l'ecran */
static void texte(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  if (x < 0 || y < 0 || x >= ECRAN_L || y >= ECRAN_H) return;
#if ROSE_REDRAW == 4
  dl_texte(s, x, y, fg, bg);
#else
  eadk_display_draw_string(s, (eadk_point_t){(uint16_t)x, (uint16_t)y}, false, fg, bg);
#endif
}
/* Rectangle TOUJOURS rogne a l'ecran : svc #20 ne recoit jamais de
 * coordonnee negative ni de dimension qui depasse (uint16_t cote noyau). */
static void plein(int x, int y, int w, int h, eadk_color_t c) {
  if (w <= 0 || h <= 0) return;
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x >= ECRAN_L || y >= ECRAN_H) return;
  if (w > ECRAN_L - x) w = ECRAN_L - x;
  if (h > ECRAN_H - y) h = ECRAN_H - y;
  if (w <= 0 || h <= 0) return;
#if ROSE_REDRAW == 4
  dl_plein(x, y, w, h, c);
#else
  eadk_display_push_rect_uniform((eadk_rect_t){(uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h}, c);
#endif
}
static void bandeau(const char *titre, const char *droite) {
  if (saute_bandeau) return;
  plein(0, 0, ECRAN_L, 16, ROUGE);
  texte(titre, 4, 1, BLANC, ROUGE);
  if (droite) texte(droite, 244, 1, LIME_CLAIR, ROUGE);
}
static void pied(const char *s) {
  texte(s, X0, Y_PIED, GRIS, NOIR);
}

/* ---- selection (sur la ligne courante) ---- */
static int sel_debut(void) {
  int a = sel_ancre < 0 ? col : sel_ancre;
  return a < col ? a : col;
}
static int sel_fin(void) {
  int a = sel_ancre < 0 ? col : sel_ancre;
  return a > col ? a : col;
}
static int a_selection(void) { return sel_ancre >= 0 && sel_ancre != col; }

/* ---- UTF-8 : les symboles de la palette font 1 a 4 octets ---- */
/* longueur de la sequence qui commence par cet octet (1 si isole) */
static int utf8_len(unsigned char c) {
  if (c < 0x80) return 1;
  if ((c & 0xE0) == 0xC0) return 2;
  if ((c & 0xF0) == 0xE0) return 3;
  if ((c & 0xF8) == 0xF0) return 4;
  return 1;
}
/* 1 si la sequence a i est COMPLETE et valide (continuations correctes) ;
 * rend sa longueur dans *len. Un octet isole n'est jamais valide. */
static int utf8_valide(const char *s, int n, int i, int *len) {
  unsigned char c = (unsigned char)s[i];
  int l = utf8_len(c), k;
  if (l == 1 && c >= 0x80) return 0;
  if (i + l > n) return 0;
  for (k = 1; k < l; k++)
    if (((unsigned char)s[i + k] & 0xC0) != 0x80) return 0;
  *len = l;
  return 1;
}
/* nombre de glyphes dans [0, fin) : chaque sequence compte pour une cellule */
static int cellules(int l, int fin) {
  int k = 0, n = 0;
  while (k < fin && k < llen[l]) { k += utf8_len((unsigned char)lignes[l][k]); n++; }
  return n;
}
/* debut de la sequence qui precede k (k > 0) */
static int debut_precedent(int l, int k) {
  k--;
  while (k > 0 && ((unsigned char)lignes[l][k] & 0xC0) == 0x80) k--;
  return k;
}
/* fin de la sequence qui commence a k */
static int fin_suivante(int l, int k) {
  int n = utf8_len((unsigned char)lignes[l][k]);
  if (k + n > llen[l]) n = llen[l] - k;
  return k + n;
}
/* ramene k sur une frontiere de sequence (au plus llen) */
static int borne(int l, int k) {
  if (k > llen[l]) k = llen[l];
  while (k > 0 && k < llen[l] && ((unsigned char)lignes[l][k] & 0xC0) == 0x80) k--;
  return k;
}
/* copie la sequence de k dans g (au plus 4 octets + NUL), rend sa longueur */
static int glyphe(int l, int k, char *g) {
  int n = utf8_len((unsigned char)lignes[l][k]), j;
  if (k + n > llen[l]) n = llen[l] - k;
  for (j = 0; j < n; j++) g[j] = lignes[l][k + j];
  g[n] = 0;
  return n;
}

/* ---- editeur de texte ---- */
static void sauvegarder_script(void) {
  int l, k;
  for (l = 0; l < nlig; l++) {
    for (k = 0; k <= llen[l]; k++) sauv_lignes[l][k] = lignes[l][k];
    sauv_llen[l] = llen[l];
  }
  sauv_nlig = nlig;
  sauv_lig = lig;
  sauv_col = col;
}
static void restaurer_script(void) {
  int l, k;
  if (sauv_nlig <= 0) return;
  for (l = 0; l < sauv_nlig; l++) {
    for (k = 0; k <= sauv_llen[l]; k++) lignes[l][k] = sauv_lignes[l][k];
    llen[l] = sauv_llen[l];
  }
  nlig = sauv_nlig;
  lig = sauv_lig < nlig ? sauv_lig : nlig - 1;
  col = sauv_col <= llen[lig] ? sauv_col : llen[lig];
}
static void vider_editeur(void) {
  int l;
  for (l = 0; l < MAXL; l++) { lignes[l][0] = 0; llen[l] = 0; }
  nlig = 1; lig = 0; col = 0; haut = 0; sel_ancre = -1;
}
static void charger_exemple(int q) {
  const char *s = code_exemple(q);
  int l = 0, k = 0;
  vider_editeur();
  while (*s && l < MAXL) {
    char c = *s++;
    if (c == '\n') { lignes[l][k] = 0; llen[l] = k; l++; k = 0; }
    else if (k < MAXC) lignes[l][k++] = c;
  }
  if (l < MAXL) { lignes[l][k] = 0; llen[l] = k; l++; }
  nlig = l; lig = 0; col = 0; haut = 0;
  execute = 0; nsorties = 0; err = 0;
  lecture_seule = 0;
  statut = 0;
}

/* Charge une source quelconque (script embarque) dans l'editeur. La copie vit
 * en RAM : les donnees d'origine, en flash, ne sont jamais modifiees. Rend 1
 * si le script a ete tronque (16 lignes de 44 colonnes au plus).
 * Les sequences UTF-8 sont copiees ENTIERES : jamais d'octet isole a
 * l'ecran, et une sequence qui ne tient plus dans la ligne est sautee avec
 * le reste de la ligne (troncature annoncee). Un octet invalide est ignore. */
static int charger_source(const char *s, int n) {
  int l = 0, k = 0, i = 0, tronque = 0, coupe = 0;
  vider_editeur();
  while (i < n && l < MAXL) {
    unsigned char c = (unsigned char)s[i];
    int len;
    if (c == '\n') {
      lignes[l][k] = 0; llen[l] = k; l++; k = 0; coupe = 0; i++;
    } else if (c == '\r' && i + 1 < n && s[i + 1] == '\n') {
      i++;
    } else if (coupe) {
      i++;   /* ligne deja pleine : on saute jusqu'au '\n' */
    } else if (utf8_valide(s, n, i, &len)) {
      if (k + len > MAXC) { tronque = 1; coupe = 1; i += len; }
      else {
        int j;
        for (j = 0; j < len; j++) lignes[l][k++] = s[i + j];
        i += len;
      }
    } else {
      tronque = 1;   /* octet invalide ou sequence incomplete : ignore */
      i++;
    }
  }
  if (i < n) tronque = 1;
  if (l < MAXL) { lignes[l][k] = 0; llen[l] = k; l++; }
  if (l == 0) { lignes[0][0] = 0; llen[0] = 0; l = 1; }
  nlig = l; lig = 0; col = 0; haut = 0;
  execute = 0; nsorties = 0; err = 0;
  lecture_seule = 1;
  statut = tronque ? "embarque (tronque) : lecture seule"
                   : "embarque : lecture seule (RAM)";
  return tronque;
}

/* une ligne de l'editeur a sa place a l'ecran (y compris curseur) */
static void dessiner_ligne_ed(int src) {
  eadk_color_t coul[MAXC];
  char g[5];
  int y = Y_ED + (src - haut) * LH;
  int k, x;
  if (src < haut || src >= haut + NLI || src >= nlig) return;
  colorer(src, coul);
  x = X0;
  for (k = 0; k < llen[src]; ) {
    int n = glyphe(src, k, g);
    eadk_color_t fg = coul[k], bg = NOIR;
    if (src == lig && a_selection() && k < sel_fin() && k + n > sel_debut()) {
      fg = NOIR; bg = LIME;
    }
    texte(g, x, y, fg, bg);
    x += CH;
    k += n;
  }
  if (src == lig && curseur_on && !a_selection()) {
    int cx = X0 + cellules(lig, col) * CH;
#if ROSE_REDRAW == 4
    dl_post = 1;
#endif
    plein(cx, y, 2, 13, LIME);
#if ROSE_REDRAW == 4
    dl_post = 0;
#endif
  }
}

/* Repeint la seule cellule du curseur (clignotement sans redessin). */
static void dessiner_curseur_ed(void) {
  eadk_color_t coul[MAXC];
  char g[5];
  int ly = lig - haut, y, x;
  if (ly < 0 || ly >= NLI || lig >= nlig) return;
  y = Y_ED + ly * LH;
  x = X0 + cellules(lig, col) * CH;
  if (curseur_on && !a_selection()) {
#if ROSE_REDRAW == 4
    dl_post = 1;
#endif
    plein(x, y, 2, 13, LIME);
#if ROSE_REDRAW == 4
    dl_post = 0;
#endif
    return;
  }
  plein(x, y, CH, 13, NOIR);
  if (col < llen[lig]) {
    colorer(lig, coul);
    glyphe(lig, col, g);
    texte(g, x, y, coul[col], NOIR);
  }
}

static void dessiner_editeur(void) {
  char titre[16];
  int l;
  scopy(titre, "ligne ");
  i32str(lig + 1, titre + 6);
  if (lecture_seule) scatch(titre, " E");
  bandeau("EDITEUR", titre);
  if (lig < haut) haut = lig;
  if (lig >= haut + NLI) haut = lig - NLI + 1;
  for (l = 0; l < NLI; l++) dessiner_ligne_ed(haut + l);
#if ROSE_REDRAW == 4
  dl_post = 1;
#endif
  plein(0, Y_SORTIE - 3, ECRAN_L, 1, GRIS_FONCE);
#if ROSE_REDRAW == 4
  dl_post = 0;
#endif
}

static void dessiner_resultats(void) {
  char buf[24];
  int k, y = Y_SORTIE;
  int debut;
  if (statut) { texte(statut, X0, y, GRIS, NOIR); y += LH; }
  if (!execute) {
    texte("EXE : executer", X0, y, GRIS, NOIR);
    return;
  }
  {
    int place = err ? NSORTIE - 1 : NSORTIE;
    if (statut && place > 1) place--;
    debut = nsorties > place ? nsorties - place : 0;
    for (k = debut; k < nsorties && k < debut + place; k++) {
      int l;
      scopy(buf, "= ");
      l = rv_texte(sorties[k], buf + 2, 20);
      buf[2 + l] = 0;
      texte(buf, X0, y, LIME, NOIR);
      y += LH;
    }
    if (debut > 0) texte("...", 300, Y_SORTIE, GRIS, NOIR);
  }
  if (err) {
    scopy(buf, "erreur ");
    i32str(err, buf + 7);
    texte(buf, X0, y, ROUGE, NOIR);
    y += LH;
  }
  if (!nsorties && !err) texte("(aucune sortie)", X0, y, GRIS, NOIR);
}

/* ---- menu principal ---- */
static const char *const menu_items[] = {"Editeur", "Exemples", "Aide", "A propos", "Console"};
/* « Scripts » n'apparait que si le .nwa embarque des donnees externes :
 * sans donnee, le menu (et ses captures) reste exactement l'ancien. */
#define NMENU_BASE 5
static int nmenu(void) { return NMENU_BASE + (emb_nb > 0 || emb_genre < 0 ? 1 : 0); }
static const char *menu_item(int k) { return k < NMENU_BASE ? menu_items[k] : "Scripts"; }

static void dessiner_menu(void) {
  int k, y;
  bandeau("ROSE STUDIO", "v3");
  texte("ROSE STUDIO", 4, 34, ROUGE, NOIR);
  texte("atelier de scripts Rose", 4, 50, GRIS, NOIR);
  plein(4, 66, 312, 2, LIME);
  y = 84;
  for (k = 0; k < nmenu(); k++) {
    if (k == menu_sel) {
      plein(8, y - 2, 304, 20, LIME);
      texte(menu_item(k), 16, y, NOIR, LIME);
    } else {
      texte(menu_item(k), 16, y, BLANC, NOIR);
    }
    y += 24;
  }
  pied("HAUT/BAS:choisir  OK:valider  BACK:quitter");
}

#if ROSE_REDRAW == 1
/* A : une seule ligne du menu (navigation differentielle). */
static void dessiner_menu_ligne(int k) {
  int y = 84 + k * 24;
  if (k == menu_sel) {
    plein(8, y - 2, 304, 20, LIME);
    texte(menu_item(k), 16, y, NOIR, LIME);
  } else {
    plein(8, y - 2, 304, 20, NOIR);
    texte(menu_item(k), 16, y, BLANC, NOIR);
  }
}
#endif

static void dessiner_exemples(void) {
  int k, y = 36;
  bandeau("EXEMPLES", NULL);
  for (k = 0; k < NEX; k++) {
    if (k == ex_sel) {
      plein(8, y - 2, 304, 20, LIME);
      texte(nom_exemple(k), 16, y, NOIR, LIME);
      texte(desc_exemple(k), 120, y, NOIR, LIME);
    } else {
      texte(nom_exemple(k), 16, y, BLANC, NOIR);
      texte(desc_exemple(k), 120, y, GRIS, NOIR);
    }
    y += 22;
  }
  pied("HAUT/BAS:choisir  OK:charger  BACK:menu");
}

#if ROSE_REDRAW == 1
/* A : une seule ligne de la liste d'exemples. */
static void dessiner_exemple_ligne(int k) {
  int y = 36 + k * 22;
  if (k == ex_sel) {
    plein(8, y - 2, 304, 20, LIME);
    texte(nom_exemple(k), 16, y, NOIR, LIME);
    texte(desc_exemple(k), 120, y, NOIR, LIME);
  } else {
    plein(8, y - 2, 304, 20, NOIR);
    texte(nom_exemple(k), 16, y, BLANC, NOIR);
    texte(desc_exemple(k), 120, y, GRIS, NOIR);
  }
}
#endif

/* ---- scripts embarques (donnees externes du flasheur) ---- */
#define NSL 7   /* entrees visibles dans la liste */

static void dessiner_script_ligne(int k) {
  char l[48];
  int y = 36 + (k - emb_haut) * 22;
  int n;
  if (k < emb_haut || k >= emb_haut + NSL) return;
  if (k == emb_sel) plein(8, y - 2, 304, 20, LIME);
  n = emb_nom_copie(&emb_liste[k], l, 26);
  scatch(l, "  ");
  i32str(emb_liste[k].src_len, l + n + 2);
  scatch(l, " o");
  texte(l, 16, y, k == emb_sel ? NOIR : BLANC, k == emb_sel ? LIME : NOIR);
}

static void dessiner_scripts(void) {
  int k;
  bandeau("SCRIPTS EMBARQUES", NULL);
  if (emb_nb <= 0) {
    texte(emb_genre < 0 ? "lot ROSE invalide" : "aucun script embarque", X0, 40, GRIS, NOIR);
    if (emb_genre < 0) texte("verifier les donnees du .nwa", X0, 55, GRIS, NOIR);
  } else {
    if (emb_sel < emb_haut) emb_haut = emb_sel;
    if (emb_sel >= emb_haut + NSL) emb_haut = emb_sel - NSL + 1;
    for (k = 0; k < emb_nb; k++) dessiner_script_ligne(k);
  }
  pied("HAUT/BAS:choisir  OK:ouvrir  BACK:menu");
}

static void dessiner_aide(void) {
  static const char *const l[] = {
    "Syntaxe Rose supportee",
    "- entiers : 42",
    "- variables : a .. z",
    "- operateurs : + - * / %",
    "- comparaisons : < <= > >= == !=",
    "- logiques : et  ou",
    "- x = expression",
    "- >> expression   (affiche)",
    "- si cond { ... } sinon { ... }",
    "- tant_que cond { ... }",
    "- commentaire : # ...",
    "Touches : EXE executer, OK ligne,",
    "MAJ+fleches selection, BACK menu"
  };
  int k;
  bandeau("AIDE", NULL);
  for (k = 0; k < (int)(sizeof(l) / sizeof(l[0])); k++)
    texte(l[k], X0, 28 + k * LH, k == 0 ? LIME : BLANC, NOIR);
  pied("BACK:menu");
}

static void dessiner_apropos(void) {
  static const char *const l[] = {
    "ROSE STUDIO v3",
    "Editeur de scripts Rose",
    "pour NumWorks",
    "Tourne sous Mini Rose,",
    "version reduite du moteur",
    "Rose : l'equivalent portable",
    "de MicroPython.",
    "Palette : rouge vif + lime,",
    "aucun bleu.",
    "Interpreteur ecrit en Rose,",
    "abaisse en Thumb par",
    "l'emetteur ARM de Rose."
  };
  int k;
  bandeau("A PROPOS", NULL);
  for (k = 0; k < (int)(sizeof(l) / sizeof(l[0])); k++)
    texte(l[k], X0, 30 + k * LH, k == 0 ? ROUGE : BLANC, NOIR);
  pied("BACK:menu");
}

/* ---- palette de symboles (menu Symboles ou TOOLBOX dans l'editeur) ---- */
/* Tout ce que Rose accepte (cf. exemples/symboles.rose et les alias Unicode
 * du lexeur) plus les classiques du clavier mathématique.
 * 35 symboles = 5 rangees de 7, toutes visibles d'un coup.
 *
 * LA POLICE DE L'EDITEUR EST CELLE DU SYSTEME (EADK, SmallFont 7x14) : une app
 * externe ne peut pas y ajouter de glyphe. Sa table de points de code
 * (kandinsky/fonts/codepoint_to_glyph_index.cpp) n'a AUCUN glyphe pour
 * ≠ U+2260, ² U+00B2, ³ U+00B3, φ U+03C6 et ← U+2190 : ils s'affichaient en
 * tofu (U+FFFD, carre). La palette insere donc leur forme ASCII, que la
 * police rend partout (editeur, palette, resultats) :
 *   ≠ -> "!="   (different)     ² -> "^2"  (carre)
 *   ³ -> "^3"   (cube)          φ -> "phi" (nombre d'or)
 *   ← -> "<-"   (fleche gauche)
 * Table complete verifiee dans calculatrice/PALETTE_SYMBOLES.md. */
#define NSYM 35
static const char *const sym_code[NSYM] = {
  "+", "-", "×", "÷", "^", "%", "!",
  "=", "!=", "<", ">", "≤", "≥", "≈",
  "√", "π", "^2", "^3", "phi", "→", "<-",
  "(", ")", "[", "]", "{", "}", "±",
  ",", ".", ":", ";", "\"", "_", "∞"
};
static const char *const sym_nom[NSYM] = {
  "plus", "moins", "multiplication", "division", "puissance", "modulo", "factorielle",
  "egal", "different", "inferieur", "superieur", "inferieur ou egal", "superieur ou egal", "environ egal",
  "racine carree", "pi", "carre", "cube", "nombre d'or", "fleche", "fleche gauche",
  "parenthese gauche", "parenthese droite", "crochet gauche", "crochet droit", "accolade gauche", "accolade droite", "plus ou moins",
  "virgule", "point", "deux points", "point-virgule", "guillemet", "souligne", "infini"
};
static int sym_sel;

static void dessiner_symboles(void) {
  int k;
  bandeau("SYMBOLES", NULL);
  for (k = 0; k < NSYM; k++) {
    int cx = 10 + (k % 7) * 44;
    int cy = 34 + (k / 7) * 36;
    if (k == sym_sel) plein(cx - 4, cy - 6, 36, 26, LIME);
    texte(sym_code[k], cx + 8, cy, k == sym_sel ? NOIR : BLANC,
          k == sym_sel ? LIME : NOIR);
  }
  texte(sym_nom[sym_sel], 10, 198, LIME, NOIR);
  texte("FLECHES:choisir", 10, 212, GRIS, NOIR);
  texte("OK:inserer  BACK:annuler", 10, 224, GRIS, NOIR);
}

static void dessiner_console(void);

static void dessiner_vue(void) {
  switch (ecran) {
    case ECRAN_MENU: dessiner_menu(); break;
    case ECRAN_EDIT: dessiner_editeur(); dessiner_resultats();
      pied(retour_liste ? "EXE:executer OK:ligne BACK:liste" : "EXE:executer OK:ligne BACK:menu"); break;
    case ECRAN_EXEMPLES: dessiner_exemples(); break;
    case ECRAN_AIDE: dessiner_aide(); break;
    case ECRAN_APROPOS: dessiner_apropos(); break;
    case ECRAN_SYMBOLES: dessiner_symboles(); break;
    case ECRAN_SCRIPTS: dessiner_scripts(); break;
    case ECRAN_CONSOLE: dessiner_console(); break;
  }
}

static void dessiner_ecran(void) {
  plein(0, 0, ECRAN_L, ECRAN_H, NOIR);
  dessiner_vue();
#if ROSE_REDRAW == 4
  dl_vider();
#endif
}

/* ---- tampon ---- */
static void inserer(char c) {
  int k;
  if (a_selection()) {
    int d = sel_debut(), f = sel_fin();
    for (k = f; k <= llen[lig]; k++) lignes[lig][d + k - f] = lignes[lig][k];
    llen[lig] -= f - d;
    col = d;
    sel_ancre = -1;
  }
  if (llen[lig] >= MAXC) return;
  for (k = llen[lig]; k > col; k--) lignes[lig][k] = lignes[lig][k - 1];
  lignes[lig][col] = c;
  llen[lig]++;
  col++;
  lignes[lig][llen[lig]] = 0;
}

/* insere une chaine UTF-8 entiere a la position du curseur (palette) */
static void inserer_chaine(const char *s) {
  int n = 0, k;
  while (s[n]) n++;
  if (llen[lig] + n > MAXC) return;  /* pas de place : rien n'est insere */
  for (k = 0; k < n; k++) inserer(s[k]);
}

static void effacer_arriere(void) {
  int k;
  if (a_selection()) {
    int d = sel_debut(), f = sel_fin();
    for (k = f; k <= llen[lig]; k++) lignes[lig][d + k - f] = lignes[lig][k];
    llen[lig] -= f - d;
    col = d;
    sel_ancre = -1;
    return;
  }
  if (col == 0) {
    if (lig == 0) return;
    /* fusion avec la ligne precedente */
    int prec = llen[lig - 1];
    if (prec + llen[lig] > MAXC) return;
    for (k = 0; k <= llen[lig]; k++) lignes[lig - 1][prec + k] = lignes[lig][k];
    llen[lig - 1] = prec + llen[lig];
    for (k = lig; k < nlig - 1; k++) { scopy(lignes[k], lignes[k + 1]); llen[k] = llen[k + 1]; }
    nlig--;
    lig--;
    col = prec;
    return;
  }
  {
    int d = debut_precedent(lig, col);   /* toute la sequence UTF-8 */
    for (k = d; k + (col - d) <= llen[lig]; k++) lignes[lig][k] = lignes[lig][k + (col - d)];
    llen[lig] -= col - d;
    col = d;
  }
}

static void nouvelle_ligne(void) {
  int k;
  if (nlig >= MAXL) return;
  for (k = nlig; k > lig + 1; k--) {
    scopy(lignes[k], lignes[k - 1]);
    llen[k] = llen[k - 1];
  }
  lignes[lig + 1][0] = 0;
  llen[lig + 1] = 0;
  nlig++;
  lig++;
  col = 0;
  sel_ancre = -1;
}

/* ---- execution ---- */
/* Tampon unique : le jardin graphique puis le script de l'editeur (les corps
 * de fonctions gardent des positions dans ce tampon). Le jardin fait ~6,6 Ko
 * de source : 8 188 mots ne laissaient que ~650 octets au script de
 * l'utilisateur (un script de 2 000 o etait tronque). 16 K mots = 64 Kio de
 * .bss, largement couverts par la RAM restante de l'app. */
#ifndef SCRIPT_MOTS
#define SCRIPT_MOTS 16384   /* mots de 32 bits ; -DSCRIPT_MOTS=12288 pour tester */
#endif
static int script[SCRIPT_MOTS];
#define SCRIPT_MAX (SCRIPT_MOTS - 4)

#include "jardin_inc.h"   /* JARDIN_SOURCE : jardins/graphique.rose embarque */

static int event_vers_caractere(eadk_event_t e) {
  switch (e) {
    case eadk_event_zero: return '0';
    case eadk_event_one: return '1';
    case eadk_event_two: return '2';
    case eadk_event_three: return '3';
    case eadk_event_four: return '4';
    case eadk_event_five: return '5';
    case eadk_event_six: return '6';
    case eadk_event_seven: return '7';
    case eadk_event_eight: return '8';
    case eadk_event_nine: return '9';
    case eadk_event_plus: return '+';
    case eadk_event_minus: return '-';
    case eadk_event_multiplication: return '*';
    case eadk_event_division: return '/';
    case eadk_event_power: return '^';
    case eadk_event_left_parenthesis: return '(';
    case eadk_event_right_parenthesis: return ')';
    case eadk_event_equal: return '=';
    case eadk_event_greater: return '>';
    case eadk_event_lower: return '<';
    case eadk_event_left_brace: return '{';
    case eadk_event_right_brace: return '}';
    case eadk_event_space: return ' ';
    case eadk_event_left_bracket: return '[';
    case eadk_event_right_bracket: return ']';
    case eadk_event_comma: return ',';
    case eadk_event_dot: return '.';
    case eadk_event_exclamation: return '!';
    case eadk_event_percent: return '%';
    case eadk_event_underscore: return '_';
    case eadk_event_colon: return ':';
    case eadk_event_semicolon: return ';';
    case eadk_event_double_quotes: return '"';
    default: break;
  }
  /* les codes d'evenements des lettres ne sont pas contigus (eadk.h) */
  switch (e) {
    case eadk_event_lower_a: return 'a';
    case eadk_event_upper_a: return 'A';
    case eadk_event_lower_b: return 'b';
    case eadk_event_upper_b: return 'B';
    case eadk_event_lower_c: return 'c';
    case eadk_event_upper_c: return 'C';
    case eadk_event_lower_d: return 'd';
    case eadk_event_upper_d: return 'D';
    case eadk_event_lower_e: return 'e';
    case eadk_event_upper_e: return 'E';
    case eadk_event_lower_f: return 'f';
    case eadk_event_upper_f: return 'F';
    case eadk_event_lower_g: return 'g';
    case eadk_event_upper_g: return 'G';
    case eadk_event_lower_h: return 'h';
    case eadk_event_upper_h: return 'H';
    case eadk_event_lower_i: return 'i';
    case eadk_event_upper_i: return 'I';
    case eadk_event_lower_j: return 'j';
    case eadk_event_upper_j: return 'J';
    case eadk_event_lower_k: return 'k';
    case eadk_event_upper_k: return 'K';
    case eadk_event_lower_l: return 'l';
    case eadk_event_upper_l: return 'L';
    case eadk_event_lower_m: return 'm';
    case eadk_event_upper_m: return 'M';
    case eadk_event_lower_n: return 'n';
    case eadk_event_upper_n: return 'N';
    case eadk_event_lower_o: return 'o';
    case eadk_event_upper_o: return 'O';
    case eadk_event_lower_p: return 'p';
    case eadk_event_upper_p: return 'P';
    case eadk_event_lower_q: return 'q';
    case eadk_event_upper_q: return 'Q';
    case eadk_event_lower_r: return 'r';
    case eadk_event_upper_r: return 'R';
    case eadk_event_lower_s: return 's';
    case eadk_event_upper_s: return 'S';
    case eadk_event_lower_t: return 't';
    case eadk_event_upper_t: return 'T';
    case eadk_event_lower_u: return 'u';
    case eadk_event_upper_u: return 'U';
    case eadk_event_lower_v: return 'v';
    case eadk_event_upper_v: return 'V';
    case eadk_event_lower_w: return 'w';
    case eadk_event_upper_w: return 'W';
    case eadk_event_lower_x: return 'x';
    case eadk_event_upper_x: return 'X';
    case eadk_event_lower_y: return 'y';
    case eadk_event_upper_y: return 'Y';
    case eadk_event_lower_z: return 'z';
    case eadk_event_upper_z: return 'Z';
    default: break;
  }
  return 0;
}

static void executer_script(void) {
  int n = 0, l, k;
  const char *j = JARDIN_SOURCE;
  script[0] = 0; /* porteuse Rose */
  while (*j && n < SCRIPT_MAX) script[++n] = (unsigned char)*j++;
  if (n < SCRIPT_MAX) script[++n] = '\n';
  for (l = 0; l < nlig; l++) {
    for (k = 0; k < llen[l]; k++) {
      if (n < SCRIPT_MAX) script[++n] = (unsigned char)lignes[l][k];
    }
    if (n < SCRIPT_MAX) script[++n] = '\n';
  }
  rc_vars_efface();   /* pas de poignee perimee d'une execution a l'autre */
  rc_reset();
  rv_reset();
  rg_reset();
  rose_executer(script, n);
  if (rg_appels() > 0) dessin_actif = 1;  /* garder le dessin a l'ecran */
  nsorties = rc_nout();
  if (nsorties > 32) nsorties = 32;
  for (k = 0; k < nsorties; k++) sorties[k] = rc_out(k);
  err = rc_erreur();
  execute = 1;
}

#if ROSE_REDRAW == 3
/* ---- C : zone de contenu seule -------------------------------------------
 * La barre de titre n'est redessinee que quand son texte change (ecran,
 * numero de ligne, marqueur de lecture seule) ; sinon on efface et on
 * redessine la seule zone sous le bandeau. */
static int vu_ecran = -1, vu_lig = -1, vu_ls = -1;
static void rafraichir(void) {
  int titre_change = (ecran != vu_ecran) ||
      (ecran == ECRAN_EDIT && (lig != vu_lig || lecture_seule != vu_ls));
  if (titre_change) {
    dessiner_ecran();
    vu_ecran = ecran; vu_lig = lig; vu_ls = lecture_seule;
  } else {
    plein(0, 16, ECRAN_L, ECRAN_H - 16, NOIR);
    saute_bandeau = 1;
    dessiner_vue();
    saute_bandeau = 0;
  }
}
#else
#define rafraichir() dessiner_ecran()
#endif

#if ROSE_REDRAW == 1
/* ---- A : redessin differentiel -------------------------------------------
 * Seules les zones reellement modifiees sont repeintes : deux lignes du menu,
 * de la liste d'exemples ou des scripts, une ligne (et le curseur) dans
 * l'editeur. Rend 1 si la touche a ete traitee ici. */
static int nav_differentielle(eadk_event_t e) {
  if (ecran == ECRAN_MENU && (e == eadk_event_up || e == eadk_event_down)) {
    int a = menu_sel;
    menu_sel = (menu_sel + (e == eadk_event_up ? nmenu() - 1 : 1)) % nmenu();
    dessiner_menu_ligne(a);
    dessiner_menu_ligne(menu_sel);
    return 1;
  }
  if (ecran == ECRAN_EXEMPLES && (e == eadk_event_up || e == eadk_event_down)) {
    int a = ex_sel;
    ex_sel = (ex_sel + (e == eadk_event_up ? NEX - 1 : 1)) % NEX;
    dessiner_exemple_ligne(a);
    dessiner_exemple_ligne(ex_sel);
    return 1;
  }
  if (ecran == ECRAN_SCRIPTS && (e == eadk_event_up || e == eadk_event_down) && emb_nb > 0) {
    int a = emb_sel, h = emb_haut;
    emb_sel = (emb_sel + (e == eadk_event_up ? emb_nb - 1 : 1)) % emb_nb;
    if (emb_sel < emb_haut) emb_haut = emb_sel;
    if (emb_sel >= emb_haut + NSL) emb_haut = emb_sel - NSL + 1;
    if (h != emb_haut) dessiner_ecran();
    else { dessiner_script_ligne(a); dessiner_script_ligne(emb_sel); }
    return 1;
  }
  if (ecran == ECRAN_EDIT && !dessin_actif &&
      (e == eadk_event_left || e == eadk_event_right ||
       e == eadk_event_up || e == eadk_event_down)) {
    int al = lig, ah = haut;
    if (e == eadk_event_left) { if (col > 0) col = debut_precedent(lig, col); }
    else if (e == eadk_event_right) { if (col < llen[lig]) col = fin_suivante(lig, col); }
    else if (e == eadk_event_up) { if (lig > 0) { lig--; col = borne(lig, col); } }
    else { if (lig + 1 < nlig) { lig++; col = borne(lig, col); } }
    sel_ancre = -1;
    if (lig < haut) haut = lig;
    if (lig >= haut + NLI) haut = lig - NLI + 1;
    if (haut != ah) dessiner_ecran();
    else { dessiner_ligne_ed(al); dessiner_ligne_ed(lig); }
    return 1;
  }
  return 0;
}
#endif

/* ---- console interactive ------------------------------------------------
 * Saisie au clavier, historique, execution comme le REPL : un onglet
 * « Console » du menu. Les variables persistent d'une commande a l'autre
 * (x = 5 puis >> x) : l'arene n'est PAS remise a zero entre deux commandes,
 * les valeurs referencees par les variables restent donc valides.
 * Commandes : aide, info, vider. Tout le reste est du Rose.
 */
#define CONS_LIGNES 24
#define CONS_HIST 8
#define CONS_VUES 7              /* lignes de sortie visibles */
/* petite rose VECTORIELLE (rectangles) : aucun glyphe de police, donc
 * toujours lisible a 320x240 - la police bitmap de la calculatrice n'a ni
 * emoji ni fleur (verifie dans sa table de points de code). */
static void dessiner_rose_mini(int x, int y) {
  plein(x + 5, y, 4, 4, ROUGE);            /* bouton */
  plein(x + 3, y + 3, 8, 4, ROUGE);        /* coeur */
  plein(x + 1, y + 5, 4, 4, ROUGE_SOMBRE); /* petale gauche */
  plein(x + 9, y + 5, 4, 4, ROUGE_SOMBRE); /* petale droite */
  plein(x + 4, y + 7, 6, 3, LIME);         /* calice */
  plein(x + 6, y + 10, 2, 7, LIME);        /* tige */
  plein(x + 2, y + 12, 4, 2, LIME);        /* feuille gauche */
  plein(x + 8, y + 13, 4, 2, LIME);        /* feuille droite */
}
static char cons_journal[28] = "demarrage";
static int cons_lancements;      /* compteur de lancements (RAM) */
#define Y_ENTREE 180            /* sous les 8 lignes de sortie (50..169) */
static char cons_out[CONS_LIGNES][MAXC + 1];
static unsigned char cons_coul[CONS_LIGNES];
static int cons_n;
static char cons_in[MAXC + 1];
static int cons_len, cons_col;
static char cons_hist[CONS_HIST][MAXC + 1];
static int cons_hn, cons_hix;
static int cons_pret;            /* session initialisee (variables / arene) */
static char cons_ans[24];        /* dernier resultat, en texte : une poignee
                                  * d'arene serait perimee a la commande suivante */
static int cons_ans_pret;

static void cons_ajoute_c(const char *s, int couleur) {
  int k = 0, d;
  if (cons_n >= CONS_LIGNES) {
    for (d = 1; d < CONS_LIGNES; d++) {
      scopy(cons_out[d - 1], cons_out[d]);
      cons_coul[d - 1] = cons_coul[d];
    }
    cons_n = CONS_LIGNES - 1;
  }
  while (s[k] && k < MAXC) { cons_out[cons_n][k] = s[k]; k++; }
  cons_out[cons_n][k] = 0;
  cons_coul[cons_n] = (unsigned char)couleur;
  cons_n++;
}
static void cons_ajoute(const char *s) { cons_ajoute_c(s, 0); }

static int cons_egal(const char *a, const char *b) {
  int k = 0;
  while (a[k] && b[k] && a[k] == b[k]) k++;
  return a[k] == 0 && b[k] == 0;
}

/* 1 si la ligne est une INSTRUCTION (pas une expression a afficher). */
static int cons_instruction(const char *s) {
  static const char *const mots[] = {
    "si", "sinon", "tant_que", "pour", "fn", "retour", ">>", "afficher",
    "joindre", "inserer", "supprimer"
  };
  int k = 0, m;
  int g = 0;   /* dans une chaine ? */
  while (s[k] == ' ') k++;
  for (m = 0; m < (int)(sizeof(mots) / sizeof(mots[0])); m++) {
    const char *t = mots[m];
    int j = 0;
    while (t[j] && s[k + j] == t[j]) j++;
    if (t[j] == 0) {
      char ap = s[k + j];
      if (ap == 0 || ap == ' ') return 1;
    }
  }
  /* affectation : « = » seul (pas ==, !=, <=, >=) hors chaine */
  for (k = 0; s[k]; k++) {
    if (s[k] == '"') { g = !g; continue; }
    if (g) continue;
    if (s[k] == '=') {
      char av = k > 0 ? s[k - 1] : 0;
      char ap = s[k + 1];
      if (av != '=' && av != '!' && av != '<' && av != '>' && ap != '=') return 1;
    }
  }
  return 0;
}

static void cons_execute(void) {
  char ligne[MAXC + 1];
  int k, n;
  if (cons_len == 0) return;
  for (k = 0; k <= cons_len; k++) ligne[k] = cons_in[k];
  cons_ajoute_c(ligne, 1);            /* echo de la commande */
  if (cons_egal(ligne, "aide")) {
    cons_ajoute("Rose : >> 1 + 2   x = 5   si x { }");
    cons_ajoute("commandes : aide  info  vider");
  } else if (cons_egal(ligne, "info")) {
    cons_ajoute("Rose Studio v3 - Mini Rose");
    cons_ajoute("moteur Rose reduit, portable");
  } else if (cons_egal(ligne, "vider")) {
    cons_n = 0;
  } else {
    int enveloppe;
    int len_exec = cons_len;
    /* « ans » = dernier resultat : substitue par sa valeur texte */
    if (cons_ans_pret) {
      char sub[MAXC + 1];
      int i2 = 0, o2 = 0;
      while (ligne[i2] && o2 < MAXC) {
        if ((i2 == 0 || !((ligne[i2-1] >= 'a' && ligne[i2-1] <= 'z') || ligne[i2-1] == '_' || (ligne[i2-1] >= '0' && ligne[i2-1] <= '9')))
            && ligne[i2] == 'a' && ligne[i2+1] == 'n' && ligne[i2+2] == 's'
            && !((ligne[i2+3] >= 'a' && ligne[i2+3] <= 'z') || ligne[i2+3] == '_' || (ligne[i2+3] >= '0' && ligne[i2+3] <= '9'))) {
          int j2 = 0;
          while (cons_ans[j2] && o2 < MAXC) sub[o2++] = cons_ans[j2++];
          i2 += 3;
        } else sub[o2++] = ligne[i2++];
      }
      sub[o2] = 0;
      for (i2 = 0; i2 <= o2; i2++) ligne[i2] = sub[i2];
      len_exec = o2;
    }
    enveloppe = !cons_instruction(ligne);
    n = 0;
    script[0] = 0;
    { const char *j = JARDIN_SOURCE;
      while (*j && n < SCRIPT_MAX) script[++n] = (unsigned char)*j++; }
    if (n < SCRIPT_MAX) script[++n] = '\n';
    if (enveloppe) {
      for (k = 0; k < 4 && n < SCRIPT_MAX; k++) script[++n] = (unsigned char)">> ("[k];
    }
    for (k = 0; k < len_exec && n < SCRIPT_MAX; k++) script[++n] = (unsigned char)ligne[k];
    if (enveloppe && n < SCRIPT_MAX) script[++n] = ')';
    if (n < SCRIPT_MAX) script[++n] = '\n';
    rc_reset();
    rg_reset();
    rose_executer(script, n);
    if (rc_erreur() != 0) {
      char m[16];
      scopy(m, "erreur ");
      i32str(rc_erreur(), m + 7);
      cons_ajoute_c(m, 2);
    } else if (rc_nout() == 0) {
      cons_ajoute_c("ok", 1);
    } else {
      for (k = 0; k < rc_nout() && k < 8; k++) {
        char m[MAXC + 1];
        int l;
        scopy(m, "= ");
        l = rv_texte(rc_out(k), m + 2, MAXC - 2);
        m[2 + l] = 0;
        cons_ajoute_c(m, 0);
        rv_texte(rc_out(k), cons_ans, 20);
        cons_ans_pret = 1;
      }
    }
  }
  /* historique des entrees */
  if (cons_hn < CONS_HIST) {
    for (k = 0; k <= cons_len; k++) cons_hist[cons_hn][k] = ligne[k];
    cons_hn++;
  } else {
    for (k = 1; k < CONS_HIST; k++) scopy(cons_hist[k - 1], cons_hist[k]);
    for (k = 0; k <= cons_len; k++) cons_hist[CONS_HIST - 1][k] = ligne[k];
  }
  cons_hix = cons_hn;
  scopy(cons_journal, "commande");
  cons_len = 0; cons_col = 0; cons_in[0] = 0;
}

static void cons_insere(const char *s) {
  int n = 0, k;
  while (s[n]) n++;
  if (cons_len + n > MAXC) return;
  for (k = cons_len; k >= cons_col; k--) cons_in[k + n] = cons_in[k];
  for (k = 0; k < n; k++) cons_in[cons_col + k] = s[k];
  cons_len += n; cons_col += n;
}

static void cons_efface(void) {
  int d, k;
  if (cons_col == 0) return;
  d = cons_col - 1;
  while (d > 0 && ((unsigned char)cons_in[d] & 0xC0) == 0x80) d--;
  for (k = cons_col; k <= cons_len; k++) cons_in[d + k - cons_col] = cons_in[k];
  cons_len -= cons_col - d;
  cons_col = d;
}

static void cons_gauche(void) {
  int k;
  if (cons_col <= 0) return;
  k = cons_col - 1;
  while (k > 0 && ((unsigned char)cons_in[k] & 0xC0) == 0x80) k--;
  cons_col = k;
}

static void cons_droite(void) {
  int n;
  if (cons_col >= cons_len) return;
  n = utf8_len((unsigned char)cons_in[cons_col]);
  cons_col += n;
  if (cons_col > cons_len) cons_col = cons_len;
}

static void cons_hist_recule(void) {
  if (cons_hn == 0) return;
  if (cons_hix > 0) cons_hix--;
  scopy(cons_in, cons_hist[cons_hix]);
  cons_len = slen(cons_in);
  cons_col = cons_len;
}

static void cons_hist_avance(void) {
  if (cons_hix < cons_hn - 1) { cons_hix++; scopy(cons_in, cons_hist[cons_hix]); }
  else { cons_hix = cons_hn; cons_in[0] = 0; }
  cons_len = slen(cons_in);
  cons_col = cons_len;
}

/* nombre de cellules d'affichage dans [0, fin) */
static int cons_cellules(const char *s, int fin) {
  int k = 0, n = 0;
  while (k < fin && s[k]) { k += utf8_len((unsigned char)s[k]); n++; }
  return n;
}

static void dessiner_console(void) {
  int k, y = 72, debut;
  char m[MAXC + 1];
  bandeau("CONSOLE", "Mini Rose");
  /* interface compacte : logo Rose + variable ans (dernier resultat) */
  dessiner_rose_mini(X0, 20);
  texte("ROSE", X0 + 18, 26, LIME, NOIR);   /* la marque, a cote de la rose */
  scopy(m, "ans = ");
  if (cons_ans_pret) scatch(m, cons_ans);
  else scatch(m, "-");
  texte(m, X0, 40, LIME, NOIR);             /* ans sur sa ligne dediee */
  scopy(m, "derniere: ");
  scatch(m, cons_journal);
  texte(m, X0, 56, GRIS, NOIR);
  debut = cons_n > CONS_VUES ? cons_n - CONS_VUES : 0;
  for (k = debut; k < cons_n; k++, y += LH) {
    eadk_color_t c = cons_coul[k] == 2 ? ROUGE : cons_coul[k] == 1 ? GRIS : LIME;
    texte(cons_out[k], X0, y, c, NOIR);
  }
  plein(0, Y_ENTREE - 4, ECRAN_L, 1, GRIS_FONCE);
  texte(">", X0, Y_ENTREE, LIME, NOIR);
  texte(cons_in, X0 + 2 * CH, Y_ENTREE, BLANC, NOIR);
  plein(X0 + 2 * CH + cons_cellules(cons_in, cons_col) * CH, Y_ENTREE, 2, 13, LIME);
  pied("EXE:executer HAUT/BAS:historique BACK:menu");
  curseur_on = 1;   /* le curseur de saisie reste visible */
}

/* ---- boucle principale ---- */
void main(void) {
  int k;
  rc_plancher_pose();   /* borne la pile userland avant tout empilement */
  /* PREMIER LANCEMENT : tout l'etat mutable est pose explicitement (aucune
   * confiance dans le zero de .bss ni dans l'ordre des initialisations). */
  ecran = ECRAN_MENU; menu_sel = 0; ex_sel = 0; sym_sel = 0;
  emb_nb = 0; emb_genre = 0; emb_sel = 0; emb_haut = 0;
  lecture_seule = 0; retour_liste = 0; statut = 0;
  curseur_on = 1; dessin_actif = 0; execute = 0; nsorties = 0; err = 0;
  cons_n = 0; cons_len = 0; cons_col = 0; cons_in[0] = 0;
  cons_ans[0] = 0; cons_ans_pret = 0; cons_hn = 0; cons_hix = 0; cons_pret = 0;
  cons_lancements++;
  scopy(cons_journal, cons_lancements == 1 ? "lancement 1" : "lancement +");
  sauv_nlig = 0;
  for (k = 0; k < MAXL; k++) { lignes[k][0] = 0; llen[k] = 0; }
  lig = 0; col = 0;
  emb_genre = emb_charger(emb_liste, EMB_MAX, &emb_nb);
  restaurer_script();
  dessiner_ecran();
#if ROSE_REDRAW == 3
  vu_ecran = ecran; vu_lig = lig; vu_ls = lecture_seule;
#endif
  for (;;) {
    int32_t timeout = 400; /* clignotement du curseur */
    eadk_event_t e = eadk_event_get(&timeout);
    if (e == 0xFFFC) break; /* QUIT : fin de scenario (rejeu qemu) */
#if ROSE_REDRAW != 0
    /* Repos (Idle/None/Timeout) : aucune trame complete. Seul le
     * clignotement du curseur change, et seulement dans l'editeur. */
    if (est_repos(e)) {
      if (e == 223) {
        curseur_on = !curseur_on;
#if ROSE_REDRAW == 4
        if (!dessin_actif) dessiner_ecran();  /* la trame differee n'emet que le curseur */
#else
        if (ecran == ECRAN_EDIT && !dessin_actif && !a_selection()) dessiner_curseur_ed();
#endif
      }
      continue;
    }
    /* ON_OFF : comme la V3+, on redessine tout ; en D le tampon est invalide
     * (l'ecran a pu etre perdu pendant la veille). */
    if (e == 8) {
#if ROSE_REDRAW == 4
      dl_invalide = 1;
#endif
      dessiner_ecran();
      continue;
    }
#endif
#if ROSE_REDRAW == 1
    if (nav_differentielle(e)) continue;
#endif
    if (ecran == ECRAN_MENU) {
      if (e == eadk_event_back) break;
      if (e == eadk_event_up) { menu_sel = (menu_sel + nmenu() - 1) % nmenu(); }
      else if (e == eadk_event_down) { menu_sel = (menu_sel + 1) % nmenu(); }
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        if (menu_sel == 0) { restaurer_script(); ecran = ECRAN_EDIT; }
        else if (menu_sel == 1) ecran = ECRAN_EXEMPLES;
        else if (menu_sel == 2) ecran = ECRAN_AIDE;
        else if (menu_sel == 3) ecran = ECRAN_APROPOS;
        else if (menu_sel == 4) {
          if (!cons_pret) { rc_vars_efface(); rv_reset(); cons_pret = 1; }
          ecran = ECRAN_CONSOLE;
        } else ecran = ECRAN_SCRIPTS;
      }
      rafraichir();
      continue;
    }
    if (ecran == ECRAN_SCRIPTS) {
      if (e == eadk_event_back) ecran = ECRAN_MENU;
      else if ((e == eadk_event_up || e == eadk_event_down) && emb_nb > 0)
        emb_sel = (emb_sel + (e == eadk_event_up ? emb_nb - 1 : 1)) % emb_nb;
      else if ((e == eadk_event_ok || e == eadk_event_exe) && emb_nb > 0) {
        charger_source(emb_liste[emb_sel].src, emb_liste[emb_sel].src_len);
        retour_liste = 1;   /* BACK ramene a la liste, pas au menu */
        ecran = ECRAN_EDIT;
      }
      rafraichir();
      continue;
    }
    if (ecran == ECRAN_EXEMPLES) {
      if (e == eadk_event_back) ecran = ECRAN_MENU;
      else if (e == eadk_event_up) ex_sel = (ex_sel + NEX - 1) % NEX;
      else if (e == eadk_event_down) ex_sel = (ex_sel + 1) % NEX;
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        charger_exemple(ex_sel);
        sauvegarder_script();
        ecran = ECRAN_EDIT;
      }
      rafraichir();
      continue;
    }
    if (ecran == ECRAN_CONSOLE) {
      if (e == eadk_event_back) ecran = ECRAN_MENU;
      else if (e == eadk_event_exe) cons_execute();
      else if (e == eadk_event_up || e == eadk_event_down) scopy(cons_journal, "historique");
      else if (e == eadk_event_backspace) cons_efface();
      else if (e == eadk_event_left) cons_gauche();
      else if (e == eadk_event_right) cons_droite();
      else if (e == eadk_event_up) cons_hist_recule();
      else if (e == eadk_event_down) cons_hist_avance();
      else if (e == eadk_event_sqrt) cons_insere("√");
      else if (e == eadk_event_pi) cons_insere("π");
      else {
        int c = event_vers_caractere(e);
        if (c) { char b[2]; b[0] = (char)c; b[1] = 0; cons_insere(b); }
      }
      rafraichir();
      continue;
    }
    if (ecran == ECRAN_AIDE || ecran == ECRAN_APROPOS) {
      if (e == eadk_event_back) ecran = ECRAN_MENU;
      rafraichir();
      continue;
    }
    if (ecran == ECRAN_SYMBOLES) {
      if (e == eadk_event_back) ecran = ECRAN_EDIT;
      else if (e == eadk_event_left) sym_sel = (sym_sel + NSYM - 1) % NSYM;
      else if (e == eadk_event_right) sym_sel = (sym_sel + 1) % NSYM;
      else if (e == eadk_event_up) { if (sym_sel >= 7) sym_sel -= 7; }
      else if (e == eadk_event_down) { if (sym_sel + 7 < NSYM) sym_sel += 7; }
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        inserer_chaine(sym_code[sym_sel]);
        ecran = ECRAN_EDIT;
      }
      rafraichir();
      continue;
    }
    /* ECRAN_EDIT */
    /* un dessin reste a l'ecran tant qu'aucune touche reelle n'est pressee
     * (l'evenement d'attente du clignotement n'est pas une touche) */
    if (dessin_actif && (e == eadk_event_back || e == eadk_event_exe ||
                         e == eadk_event_ok || e == eadk_event_backspace ||
                         e == eadk_event_left || e == eadk_event_right ||
                         e == eadk_event_up || e == eadk_event_down ||
                         event_vers_caractere(e))) {
      dessin_actif = 0;
#if ROSE_REDRAW == 4
      dl_invalide = 1;   /* l'ecran montre le dessin, pas la trame precedente */
#endif
    }
    if (e == eadk_event_back) {
      if (retour_liste) {
        /* retour a la liste : l'editeur ne garde pas le script embarque
         * (sinon le menu Editeur le rouvre sans fin) ; les modifications
         * vivaient en RAM et ne sont pas enregistrables. */
        retour_liste = 0; lecture_seule = 0; statut = 0;
        if (sauv_nlig > 0) restaurer_script(); else vider_editeur();
        ecran = ECRAN_SCRIPTS;
      }
      else { sauvegarder_script(); ecran = ECRAN_MENU; }
    }
    else if (e == eadk_event_exe) { executer_script(); sauvegarder_script(); }
    else if (e == eadk_event_ok) { nouvelle_ligne(); }
    else if (e == eadk_event_backspace) { effacer_arriere(); }
    else if (e == eadk_event_toolbox) { ecran = ECRAN_SYMBOLES; }
    else if (e == eadk_event_left) { if (col > 0) col = debut_precedent(lig, col); sel_ancre = -1; }
    else if (e == eadk_event_right) { if (col < llen[lig]) col = fin_suivante(lig, col); sel_ancre = -1; }
    else if (e == eadk_event_up) { if (lig > 0) { lig--; col = borne(lig, col); } sel_ancre = -1; }
    else if (e == eadk_event_down) { if (lig + 1 < nlig) { lig++; col = borne(lig, col); } sel_ancre = -1; }
    else if (e == eadk_event_shift_left) {
      if (sel_ancre < 0) sel_ancre = col;
      if (col > 0) col = debut_precedent(lig, col);
    } else if (e == eadk_event_shift_right) {
      if (sel_ancre < 0) sel_ancre = col;
      if (col < llen[lig]) col = fin_suivante(lig, col);
    } else if (e == eadk_event_sqrt) {
      inserer_chaine("√");   /* touche √ : sequence UTF-8 complete */
    } else if (e == eadk_event_pi) {
      inserer_chaine("π");   /* touche π */
    } else {
      int c = event_vers_caractere(e);
      if (c) inserer((char)c);
      else curseur_on = !curseur_on; /* delai d'attente : clignotement */
    }
    if (!dessin_actif) rafraichir();
  }
}
