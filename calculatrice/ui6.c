/* ui.c -- Rose Studio v2 : editeur de scripts Rose pour NumWorks.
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
const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Rose Studio";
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
static int ancre_lig = -1; /* ancre de selection (ligne, colonne), -1 = aucune */
static int ancre_col = -1;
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
static uint64_t dernier_millis; /* horodatage du dernier evenement recu */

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

/* ---- selection (peut couvrir plusieurs lignes) ---- */
static int sel_active(void) {
  return ancre_lig >= 0 && (ancre_lig != lig || ancre_col != col);
}
/* pose l'ancre sur la position courante au premier appui MAJ */
static void sel_ancre(void) {
  if (ancre_lig < 0) { ancre_lig = lig; ancre_col = col; }
}
static void sel_efface(void) { ancre_lig = -1; ancre_col = -1; }
static int pos_avant(int l1, int c1, int l2, int c2) {
  return l1 < l2 || (l1 == l2 && c1 < c2);
}
/* bornes normalisees (debut, fin) de la selection */
static void sel_bornes(int *l0, int *c0, int *l1, int *c1) {
  if (pos_avant(ancre_lig, ancre_col, lig, col)) {
    *l0 = ancre_lig; *c0 = ancre_col; *l1 = lig; *c1 = col;
  } else {
    *l0 = lig; *c0 = col; *l1 = ancre_lig; *c1 = ancre_col;
  }
}
/* partie [h0, h1) de la ligne l couverte par la selection ; 0 = aucune */
static int sel_intervalle(int l, int *h0, int *h1) {
  int l0, c0, l1, c1;
  if (!sel_active()) return 0;
  sel_bornes(&l0, &c0, &l1, &c1);
  if (l < l0 || l > l1) return 0;
  *h0 = (l == l0) ? c0 : 0;
  *h1 = (l == l1) ? c1 : llen[l];
  return 1;
}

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
  nlig = 1; lig = 0; col = 0; haut = 0; sel_efface();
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
    {
      int h0 = 0, h1 = 0, sel = sel_intervalle(src, &h0, &h1);
      for (k = 0; k < llen[src]; ) {
        int n = glyphe(src, k, g);
        eadk_color_t fg = coul[k], bg = NOIR;
        if (sel && k < h1 && k + n > h0) { fg = NOIR; bg = LIME; }
        texte(g, x, y, fg, bg);
        x += CH;
        k += n;
      }
    }
    if (src == lig && curseur_on && !sel_active()) {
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

/* Repeint SEULEMENT la cellule du curseur : le clignotement ne doit pas
 * redessiner tout l'ecran (le reste ne change pas). */
static void dessiner_curseur(void) {
  eadk_color_t coul[MAXC];
  char g[4];
  int ly = lig - haut, y, x;
  if (ly < 0 || ly >= NLI || lig >= nlig) return;
  y = Y_ED + ly * LH;
  x = X0 + cellules(lig, col) * CH;
  if (curseur_on && !sel_active()) {
    /* allume : la cellule est deja correcte, seuls les 2 px du curseur changent */
    plein(x, y, 2, 13, LIME);
    return;
  }
  /* eteint : restaurer la cellule sous le curseur */
  plein(x, y, CH, 13, NOIR);
  if (col < llen[lig]) {
    colorer(lig, coul);
    glyphe(lig, col, g);
    texte(g, x, y, coul[col], NOIR);
  }
}

/* ---- menu principal ---- */
static const char *const menu_items[] = {"Editeur", "Exemples", "Aide", "A propos"};
/* « Scripts » n'apparait que si le .nwa embarque des donnees externes :
 * sans donnee, le menu (et ses captures) reste exactement l'ancien. */
#define NMENU_BASE 4
static int nmenu(void) { return NMENU_BASE + (emb_genre != 0 ? 1 : 0); }
static const char *menu_item(int k) { return k < NMENU_BASE ? menu_items[k] : "Scripts"; }

/* Une seule ligne du menu : c'est la seule zone qui change quand la
 * selection se deplace (le bandeau, le titre et le pied ne bougent pas).
 * Appelee pour l'ANCIENNE et la NOUVELLE position : 2 rectangles par
 * navigation au lieu d'un repeint complet. */
static void dessiner_menu_ligne(int k) {
  int y = 84 + k * 26;
  if (k == menu_sel) {
    plein(8, y - 2, 304, 20, LIME);
    texte(menu_item(k), 16, y, NOIR, LIME);
  } else {
    plein(8, y - 2, 304, 20, NOIR);
    texte(menu_item(k), 16, y, BLANC, NOIR);
  }
}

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

/* Une seule ligne de la liste d'exemples (meme raison que ci-dessus). */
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

/* une entree de la liste : nom + taille, surlignee si selectionnee */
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
/* supprime la selection (multi-lignes comprise) ; le curseur revient a son
 * debut. Sans selection : ne fait rien. */
static void supprimer_selection(void) {
  int l0, c0, l1, c1, k, pre, suf;
  if (!sel_active()) { sel_efface(); return; }
  sel_bornes(&l0, &c0, &l1, &c1);
  if (l0 == l1) {
    for (k = c1; k <= llen[l0]; k++) lignes[l0][c0 + k - c1] = lignes[l0][k];
    llen[l0] -= c1 - c0;
  } else {
    pre = c0;
    suf = llen[l1] - c1;
    if (pre + suf > MAXC) suf = MAXC - pre;
    for (k = 0; k < suf; k++) lignes[l0][pre + k] = lignes[l1][c1 + k];
    llen[l0] = pre + suf;
    lignes[l0][llen[l0]] = 0;
    for (k = l1 + 1; k < nlig; k++) {
      scopy(lignes[k - (l1 - l0)], lignes[k]);
      llen[k - (l1 - l0)] = llen[k];
    }
    nlig -= l1 - l0;
  }
  lig = l0; col = c0;
  sel_efface();
}

static void inserer(char c) {
  int k;
  supprimer_selection();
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
  if (llen[lig] + n > MAXC && !sel_active()) return;  /* pas de place : rien n'est insere */
  for (k = 0; k < n; k++) inserer(s[k]);
}

/* coupe la ligne courante en col : la fin passe sur une nouvelle ligne */
static void scinder_ligne(void) {
  int k, q = 0;
  if (nlig >= MAXL) return;
  for (k = nlig; k > lig + 1; k--) {
    scopy(lignes[k], lignes[k - 1]);
    llen[k] = llen[k - 1];
  }
  for (k = col; k <= llen[lig]; k++) lignes[lig + 1][q++] = lignes[lig][k];
  llen[lig + 1] = q - 1;          /* sans le NUL final */
  llen[lig] = col;
  lignes[lig][col] = 0;
  nlig++;
  lig++;
  col = 0;
}

/* presse-papier de l'app (une seule case, comme une calculatrice) */
static char presse[MAXL * (MAXC + 1)];
static int presse_n;
static void copier(void) {
  int l, k, l0, c0, l1, c1;
  presse_n = 0;
  if (sel_active()) {
    sel_bornes(&l0, &c0, &l1, &c1);
    for (l = l0; l <= l1; l++) {
      int d = (l == l0) ? c0 : 0;
      int f = (l == l1) ? c1 : llen[l];
      if (l > l0) presse[presse_n++] = '\n';
      for (k = d; k < f; k++) presse[presse_n++] = lignes[l][k];
    }
  } else {
    for (k = 0; k < llen[lig]; k++) presse[presse_n++] = lignes[lig][k];
  }
}
static void couper(void) {
  copier();
  if (sel_active()) supprimer_selection();
  else { lignes[lig][0] = 0; llen[lig] = 0; col = 0; }
}
static void coller(void) {
  int k;
  if (presse_n > 0) supprimer_selection();
  for (k = 0; k < presse_n; k++) {
    if (presse[k] == '\n') scinder_ligne();
    else inserer(presse[k]);
  }
}
static void vider_ligne(void) {
  lignes[lig][0] = 0; llen[lig] = 0; col = 0; sel_efface();
}

static void effacer_arriere(void) {
  int k;
  if (sel_active()) { supprimer_selection(); return; }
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
  supprimer_selection();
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
  sel_efface();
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
    case eadk_event_sto: return '=';      /* touche STO : affectation Rose */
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
    case eadk_event_question: return '?';
    case eadk_event_ee: return 0;         /* x10^x : chaine "×10^" (event_vers_chaine) */
    case eadk_event_imaginary: return 'i';
    case eadk_event_xnt: return 'x';      /* touche x,n,t */
    case eadk_event_var: return '$';     /* variable locale Rose : $x */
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

/* Touches qui inserent plusieurs octets (symboles UTF-8, noms de fonction,
 * identifiants) : rend NULL si la touche n'insere pas de texte. */
static const char *event_vers_chaine(eadk_event_t e) {
  switch (e) {
    case eadk_event_sqrt: return "√";
    case eadk_event_pi: return "π";
    case eadk_event_square: return "²";        /* touche x² */
    case eadk_event_ee: return "×10^";         /* touche x10^x : notation du lexeur Rose */
    case eadk_event_exp: return "e^";          /* touche e^x */
    case eadk_event_ln: return "ln(";
    case eadk_event_log: return "log(";
    case eadk_event_sine: return "sin(";
    case eadk_event_cosine: return "cos(";
    case eadk_event_tangent: return "tan(";
    case eadk_event_arcsine: return "asin(";
    case eadk_event_arccosine: return "acos(";
    case eadk_event_arctangent: return "atan(";
    case eadk_event_ans: return "ans";
    default: return 0;
  }
}

/* vrai si l'evenement est une touche qui change le tampon d'edition */
static int est_touche_texte(eadk_event_t e) {
  return event_vers_caractere(e) != 0 || event_vers_chaine(e) != 0;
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
/* Evenements du noyau SANS touche (firmware 26.4.2 : None 216, Idle 223,
 * Timeout 225). Idle est emis UNE fois apres chaque attente sans evenement :
 * c'est lui, et lui seul, qui cadence le clignotement du curseur. Les autres
 * ne changent rien a l'ecran : les ignorer evite de tout repeindre au repos
 * (l'ecran « tremblait » a chaque evenement). */
#define EV_IDLE 223

void main(void) {
  int k;
  for (k = 0; k < MAXL; k++) { lignes[k][0] = 0; llen[k] = 0; }
  lig = 0; col = 0;
  emb_genre = emb_charger(emb_liste, EMB_MAX, &emb_nb);
  restaurer_script();
  dessiner_ecran();
  dernier_millis = eadk_timing_millis();
  for (;;) {
    int32_t timeout = 400; /* clignotement du curseur */
    eadk_event_t e = eadk_event_get(&timeout);
    int change = 0;        /* l'ecran doit-il etre redessine ? */
    if (e == 0xFFFC) break; /* QUIT : fin de scenario (rejeu qemu) */
    /* ON_OFF : apres une veille l'ecran peut etre perdu. Un trou de temps
     * entre deux evenements (> 2 s) le trahit : on repeint tout une fois. */
    {
      uint64_t t = eadk_timing_millis();
      if (t - dernier_millis > 2000) { dessin_actif = 0; dessiner_ecran(); }
      dernier_millis = t;
    }
    /* ON_OFF (touche 8) : livree au reveil ; l'horloge peut etre arretee
     * pendant la veille -> repeindre tout sur cet evenement, sans horloge. */
    if (e == 8) { dessin_actif = 0; dessiner_ecran(); continue; }
    if (ecran == ECRAN_MENU) {
      if (e == eadk_event_back) break;
      if (e == eadk_event_up || e == eadk_event_down) {
        /* ne repeindre que les deux lignes qui changent */
        int ancien = menu_sel;
        menu_sel = (menu_sel + (e == eadk_event_up ? nmenu() - 1 : 1)) % nmenu();
        dessiner_menu_ligne(ancien);
        dessiner_menu_ligne(menu_sel);
      }
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        if (menu_sel == 0) { restaurer_script(); ecran = ECRAN_EDIT; }
        else if (menu_sel == 1) ecran = ECRAN_EXEMPLES;
        else if (menu_sel == 2) ecran = ECRAN_AIDE;
        else if (menu_sel == 3) ecran = ECRAN_APROPOS;
        else ecran = ECRAN_SCRIPTS;
        change = 1;
      }
      if (change) dessiner_ecran();
      continue;
    }
    if (ecran == ECRAN_EXEMPLES) {
      if (e == eadk_event_back) { ecran = ECRAN_MENU; change = 1; }
      else if (e == eadk_event_up || e == eadk_event_down) {
        int ancien = ex_sel;
        ex_sel = (ex_sel + (e == eadk_event_up ? NEX - 1 : 1)) % NEX;
        dessiner_exemple_ligne(ancien);
        dessiner_exemple_ligne(ex_sel);
      }
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        charger_exemple(ex_sel);
        sauvegarder_script();
        ecran = ECRAN_EDIT;
        change = 1;
      }
      if (change) dessiner_ecran();
      continue;
    }
    if (ecran == ECRAN_SCRIPTS) {
      if (e == eadk_event_back) { ecran = ECRAN_MENU; change = 1; }
      else if ((e == eadk_event_up || e == eadk_event_down) && emb_nb > 0) {
        emb_sel = (emb_sel + (e == eadk_event_up ? emb_nb - 1 : 1)) % emb_nb;
        change = 1;
      }
      else if ((e == eadk_event_ok || e == eadk_event_exe) && emb_nb > 0) {
        charger_source(emb_liste[emb_sel].src, emb_liste[emb_sel].src_len);
        ecran = ECRAN_EDIT;
        change = 1;
      }
      if (change) dessiner_ecran();
      continue;
    }
    if (ecran == ECRAN_AIDE || ecran == ECRAN_APROPOS) {
      if (e == eadk_event_back) { ecran = ECRAN_MENU; dessiner_ecran(); }
      continue;
    }
    if (ecran == ECRAN_SYMBOLES) {
      if (e == eadk_event_back) { ecran = ECRAN_EDIT; change = 1; }
      else if (e == eadk_event_left) { sym_sel = (sym_sel + NSYM - 1) % NSYM; change = 1; }
      else if (e == eadk_event_right) { sym_sel = (sym_sel + 1) % NSYM; change = 1; }
      else if (e == eadk_event_up) { if (sym_sel >= 7) { sym_sel -= 7; change = 1; } }
      else if (e == eadk_event_down) { if (sym_sel + 7 < NSYM) { sym_sel += 7; change = 1; } }
      else if (e == eadk_event_ok || e == eadk_event_exe) {
        inserer_chaine(sym_code[sym_sel]);
        ecran = ECRAN_EDIT;
        change = 1;
      }
      if (change) dessiner_ecran();
      continue;
    }
    /* ECRAN_EDIT */
    /* un dessin reste a l'ecran tant qu'aucune touche reelle n'est pressee
     * (l'evenement d'attente du clignotement n'est pas une touche) */
    if (dessin_actif && (e == eadk_event_back || e == eadk_event_exe ||
                         e == eadk_event_ok || e == eadk_event_backspace ||
                         e == eadk_event_left || e == eadk_event_right ||
                         e == eadk_event_up || e == eadk_event_down ||
                         est_touche_texte(e))) { dessin_actif = 0; change = 1; }
    if (e == eadk_event_back) { sauvegarder_script(); ecran = ECRAN_MENU; change = 1; }
    else if (e == eadk_event_exe) { executer_script(); sauvegarder_script(); change = !dessin_actif; }
    else if (e == eadk_event_ok) { nouvelle_ligne(); change = 1; }
    else if (e == eadk_event_backspace) { effacer_arriere(); change = 1; }
    else if (e == eadk_event_toolbox) { ecran = ECRAN_SYMBOLES; change = 1; }
    else if (e == eadk_event_left) { if (col > 0) col = debut_precedent(lig, col); sel_efface(); change = 1; }
    else if (e == eadk_event_right) { if (col < llen[lig]) col = fin_suivante(lig, col); sel_efface(); change = 1; }
    else if (e == eadk_event_up) { if (lig > 0) { lig--; col = borne(lig, col); } sel_efface(); change = 1; }
    else if (e == eadk_event_down) { if (lig + 1 < nlig) { lig++; col = borne(lig, col); } sel_efface(); change = 1; }
    else if (e == eadk_event_shift_left) {
      sel_ancre();
      if (col > 0) col = debut_precedent(lig, col);
      else if (lig > 0) { lig--; col = llen[lig]; }
      change = 1;
    } else if (e == eadk_event_shift_right) {
      sel_ancre();
      if (col < llen[lig]) col = fin_suivante(lig, col);
      else if (lig + 1 < nlig) { lig++; col = 0; }
      change = 1;
    } else if (e == eadk_event_shift_up) {
      sel_ancre();
      if (lig > 0) { lig--; col = borne(lig, col); }
      change = 1;
    } else if (e == eadk_event_shift_down) {
      sel_ancre();
      if (lig + 1 < nlig) { lig++; col = borne(lig, col); }
      change = 1;
    } else if (e == eadk_event_cut) {
      couper(); change = 1;
    } else if (e == eadk_event_copy) {
      copier();              /* rien a redessiner */
    } else if (e == eadk_event_paste) {
      coller(); change = 1;
    } else if (e == eadk_event_clear) {
      vider_ligne(); change = 1;
    } else {
      const char *t = event_vers_chaine(e);
      int c = event_vers_caractere(e);
      if (t) { inserer_chaine(t); change = 1; }
      else if (c) { inserer((char)c); change = 1; }
      else if (e == EV_IDLE && !dessin_actif && !sel_active()) {
        curseur_on = !curseur_on; /* delai d'attente : clignotement */
        dessiner_curseur();       /* uniquement la cellule du curseur */
      }
    }
    if (change) dessiner_ecran();
  }
}
