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
enum { ECRAN_MENU, ECRAN_EDIT, ECRAN_EXEMPLES, ECRAN_AIDE, ECRAN_APROPOS, ECRAN_SYMBOLES, ECRAN_SCRIPTS };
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
static void texte(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  if (x < 0 || y < 0 || x >= ECRAN_L || y >= ECRAN_H) return;
  eadk_display_draw_string(s, (eadk_point_t){(uint16_t)x, (uint16_t)y}, false, fg, bg);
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
  eadk_display_push_rect_uniform((eadk_rect_t){(uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h}, c);
}
static void bandeau(const char *titre, const char *droite) {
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

/* ---- UTF-8 : les symboles de la palette font 1 a 3 octets ---- */
/* longueur de la sequence qui commence par cet octet (1 si isole) */
static int utf8_len(unsigned char c) {
  if (c < 0x80) return 1;
  if ((c & 0xE0) == 0xC0) return 2;
  if ((c & 0xF0) == 0xE0) return 3;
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
/* copie la sequence de k dans g (au plus 3 octets + NUL), rend sa longueur */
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
 * si le script a ete tronque (16 lignes de 44 colonnes au plus). */
static int charger_source(const char *s, int n) {
  int l = 0, k = 0, i = 0, tronque = 0;
  vider_editeur();
  while (i < n && l < MAXL) {
    char c = s[i++];
    if (c == '\r' && i < n && s[i] == '\n') continue;
    if (c == '\n') { lignes[l][k] = 0; llen[l] = k; l++; k = 0; }
    else if (k < MAXC) lignes[l][k++] = c;
    else tronque = 1;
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

static void dessiner_editeur(void) {
  eadk_color_t coul[MAXC];
  char g[4];
  char titre[16];
  int l;
  scopy(titre, "ligne ");
  i32str(lig + 1, titre + 6);
  if (lecture_seule) scatch(titre, " E");
  bandeau("EDITEUR", titre);
  if (lig < haut) haut = lig;
  if (lig >= haut + NLI) haut = lig - NLI + 1;
  for (l = 0; l < NLI; l++) {
    int src = haut + l;
    int y = Y_ED + l * LH;
    int k, x;
    if (src >= nlig) break;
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
      plein(cx, y, 2, 13, LIME);
    }
  }
  plein(0, Y_SORTIE - 3, ECRAN_L, 1, GRIS_FONCE);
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
static const char *const menu_items[] = {"Editeur", "Exemples", "Aide", "A propos"};
/* « Scripts » n'apparait que si le .nwa embarque des donnees externes :
 * sans donnee, le menu (et ses captures) reste exactement l'ancien. */
#define NMENU_BASE 4
static int nmenu(void) { return NMENU_BASE + (emb_genre != 0 ? 1 : 0); }
static const char *menu_item(int k) { return k < NMENU_BASE ? menu_items[k] : "Scripts"; }

static void dessiner_menu(void) {
  int k, y;
  bandeau("ROSE STUDIO", "v2");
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
    y += 26;
  }
  pied("HAUT/BAS:choisir  OK:valider  BACK:quitter");
}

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
    "ROSE STUDIO v2",
    "Editeur de scripts Rose",
    "pour NumWorks",
    "",
    "Palette : rouge vif + lime,",
    "aucun bleu.",
    "",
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
 * du lexeur : × ⋅ · ÷ ≤ ≥ ≠ ≈ ← → √ π ² ³ φ) plus les classiques du clavier
 * mathématique (+ - parenthèses, infini, etc.). ^ et ! sont ASCII.
 * 35 symboles = 5 rangees de 7, toutes visibles d'un coup. */
#define NSYM 35
static const char *const sym_code[NSYM] = {
  "+", "-", "×", "÷", "^", "%", "!",
  "=", "≠", "<", ">", "≤", "≥", "≈",
  "√", "π", "²", "³", "φ", "→", "←",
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

static void dessiner_ecran(void) {
  plein(0, 0, ECRAN_L, ECRAN_H, NOIR);
  switch (ecran) {
    case ECRAN_MENU: dessiner_menu(); break;
    case ECRAN_EDIT: dessiner_editeur(); dessiner_resultats(); pied("EXE:executer OK:ligne BACK:menu"); break;
    case ECRAN_EXEMPLES: dessiner_exemples(); break;
    case ECRAN_AIDE: dessiner_aide(); break;
    case ECRAN_APROPOS: dessiner_apropos(); break;
    case ECRAN_SYMBOLES: dessiner_symboles(); break;
    case ECRAN_SCRIPTS: dessiner_scripts(); break;
  }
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
/* tampon unique : le jardin graphique puis le script de l'editeur (les corps
 * de fonctions gardent des positions dans ce tampon) */
static int script[8192];
#define SCRIPT_MAX 8188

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

/* ---- boucle principale ---- */
void main(void) {
  int k;
  for (k = 0; k < MAXL; k++) { lignes[k][0] = 0; llen[k] = 0; }
  lig = 0; col = 0;
  emb_genre = emb_charger(emb_liste, EMB_MAX, &emb_nb);
  restaurer_script();
  dessiner_ecran();
  for (;;) {
    int32_t timeout = 400; /* clignotement du curseur */
    eadk_event_t e = eadk_event_get(&timeout);
    if (e == 0xFFFC) break; /* QUIT : fin de scenario (rejeu qemu) */
    if (ecran == ECRAN_MENU) {
      if (e == eadk_event_back) break;
      if (e == eadk_event_up) { menu_sel = (menu_sel + nmenu() - 1) % nmenu(); }
      else if (e == eadk_event_down) { menu_sel = (menu_sel + 1) % nmenu(); }
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        if (menu_sel == 0) { restaurer_script(); ecran = ECRAN_EDIT; }
        else if (menu_sel == 1) ecran = ECRAN_EXEMPLES;
        else if (menu_sel == 2) ecran = ECRAN_AIDE;
        else if (menu_sel == 3) ecran = ECRAN_APROPOS;
        else ecran = ECRAN_SCRIPTS;
      }
      dessiner_ecran();
      continue;
    }
    if (ecran == ECRAN_SCRIPTS) {
      if (e == eadk_event_back) ecran = ECRAN_MENU;
      else if ((e == eadk_event_up || e == eadk_event_down) && emb_nb > 0)
        emb_sel = (emb_sel + (e == eadk_event_up ? emb_nb - 1 : 1)) % emb_nb;
      else if ((e == eadk_event_ok || e == eadk_event_exe) && emb_nb > 0) {
        charger_source(emb_liste[emb_sel].src, emb_liste[emb_sel].src_len);
        ecran = ECRAN_EDIT;
      }
      dessiner_ecran();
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
      dessiner_ecran();
      continue;
    }
    if (ecran == ECRAN_AIDE || ecran == ECRAN_APROPOS) {
      if (e == eadk_event_back) ecran = ECRAN_MENU;
      dessiner_ecran();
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
      dessiner_ecran();
      continue;
    }
    /* ECRAN_EDIT */
    /* un dessin reste a l'ecran tant qu'aucune touche reelle n'est pressee
     * (l'evenement d'attente du clignotement n'est pas une touche) */
    if (dessin_actif && (e == eadk_event_back || e == eadk_event_exe ||
                         e == eadk_event_ok || e == eadk_event_backspace ||
                         e == eadk_event_left || e == eadk_event_right ||
                         e == eadk_event_up || e == eadk_event_down ||
                         event_vers_caractere(e))) dessin_actif = 0;
    if (e == eadk_event_back) { sauvegarder_script(); ecran = ECRAN_MENU; }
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
    if (!dessin_actif) dessiner_ecran();
  }
}
