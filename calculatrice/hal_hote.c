/* hal_hote.c -- backend HAL hote Linux (terminal) de Mini Rose.
 *
 * Fait tourner le MEME moteur (rose_app5.o) et la MEME interface ui6.c sans
 * calculatrice : l'ecran 320x240 est un framebuffer RGB565 en memoire, les
 * appels sont journalises en texte sur la sortie standard dans le MEME
 * format que l'EADK simulee (R/S/E), et le clavier est un flux d'evenements
 * NEUTRES relu sur l'entree standard (2 octets little-endian par touche).
 *
 * Aucune libc : appels systeme Linux ARM directs (le binaire tourne sous
 * qemu-arm-static, ou nativement sur une machine ARM).
 *
 * Le journal texte est la vue canonique de l'ecran : il est identique a
 * celui du backend EADK pour les memes appels, donc comparable par diff.
 * hal_hote_dump() rend l'ecran en texte (grille de caracteres) et
 * hal_hote_ppm() ecrit une image PPM des rectangles.
 */
#include <stdint.h>

#include "hal.h"

/* ---- appels systeme (Linux ARM EABI) ------------------------------------
 * Un seul point d'entree assemble : r0 = numero, r1..r3 = arguments. r7 est
 * reserve par certains compilateurs (pointeur de cadre) : la fonction le
 * sauve et le restaure, et n'est PAS integree (naked). */
__attribute__((naked)) static int sys4(int numero, int a, int b, int c) {
  __asm__ volatile(
      "push {r7, lr}\n"
      "mov r7, r0\n"
      "mov r0, r1\n"
      "mov r1, r2\n"
      "mov r2, r3\n"
      "svc 0\n"
      "pop {r7, pc}\n");
}
static int sys_write(int fd, const char *b, int n) { return sys4(4, fd, (int)b, n); }
static int sys_read(int fd, char *b, int n) { return sys4(3, fd, (int)b, n); }
static int sys_open(const char *p, int drapeaux, int mode) { return sys4(5, (int)p, drapeaux, mode); }
static int sys_close(int fd) { return sys4(6, fd, 0, 0); }

/* ---- sortie texte ------------------------------------------------------- */
static int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }
static void ecrire(const char *s) { int n = slen(s); if (n) sys_write(1, s, n); }
static void ecrire_entier(int v) {
  char b[12];
  int n = 0, k;
  unsigned u;
  if (v < 0) { b[n++] = '-'; u = (unsigned)(-v); } else u = (unsigned)v;
  {
    char t[10];
    int m = 0;
    if (u == 0) t[m++] = '0';
    while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
    for (k = m - 1; k >= 0; k--) b[n++] = t[k];
  }
  sys_write(1, b, n);
}
static void sep(void) { sys_write(1, " ", 1); }
static void fin_ligne(void) { sys_write(1, "\n", 1); }

/* ---- etat -------------------------------------------------------------- */
static uint16_t h_fb[HAL_LARGEUR * HAL_HAUTEUR];
#define H_COLS (HAL_LARGEUR / 7)   /* 45 colonnes de texte */
#define H_ROWS (HAL_HAUTEUR / 15)  /* 16 lignes de texte */
static char h_grille[H_ROWS * H_COLS];
static int h_ms;
static const unsigned short *h_evts;
static int h_evts_n;
static int h_evts_i;
static const unsigned char *h_donnees;
static int h_donnees_n;

/* Fourni par le harnais : donnees externes a lire (stockage en lecture). */
void hal_hote_pose_donnees(const unsigned char *d, int n) {
  h_donnees = d;
  h_donnees_n = n;
}

/* Fourni par le harnais : rejeu d'evenements neutres (sinon, entree std). */
void hal_hote_pose_evenements(const unsigned short *e, int n) {
  h_evts = e;
  h_evts_n = n;
  h_evts_i = 0;
}

/* ---- ecran ------------------------------------------------------------- */
static void rect(int x, int y, int w, int h, int c) {
  int ix, iy;
  if (w <= 0 || h <= 0) return;
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x >= HAL_LARGEUR || y >= HAL_HAUTEUR) return;
  if (w > HAL_LARGEUR - x) w = HAL_LARGEUR - x;
  if (h > HAL_HAUTEUR - y) h = HAL_HAUTEUR - y;
  if (w <= 0 || h <= 0) return;
  for (iy = y; iy < y + h; iy++)
    for (ix = x; ix < x + w; ix++)
      h_fb[iy * HAL_LARGEUR + ix] = (uint16_t)c;
  ecrire("R ");
  ecrire_entier(x); sep(); ecrire_entier(y); sep();
  ecrire_entier(w); sep(); ecrire_entier(h); sep(); ecrire_entier(c);
  fin_ligne();
}

int hal_init(void) {
  int i;
  for (i = 0; i < HAL_LARGEUR * HAL_HAUTEUR; i++) h_fb[i] = 0;
  for (i = 0; i < H_ROWS * H_COLS; i++) h_grille[i] = ' ';
  h_ms = 0;
  return 1;
}

int hal_efface(int couleur) {
  rect(0, 0, HAL_LARGEUR, HAL_HAUTEUR, couleur);
  return 0;
}

int hal_rect3(int xy, int lh, int couleur) {
  rect(hal_depaquette_a(xy), hal_depaquette_b(xy),
       hal_depaquette_a(lh), hal_depaquette_b(lh), couleur);
  return 0;
}

static void case_texte(int x, int y, int c) {
  int col = x / 7, lig = y / 15;
  if (lig >= 0 && lig < H_ROWS && col >= 0 && col < H_COLS)
    h_grille[lig * H_COLS + col] = (char)c;
}

int hal_texte(int x, int y, const char *s, int fg, int bg) {
  int k;
  ecrire("S ");
  ecrire_entier(x); sep(); ecrire_entier(y); sep(); ecrire_entier(0); sep();
  ecrire_entier(fg); sep(); ecrire_entier(bg); sep();
  ecrire(s);
  fin_ligne();
  for (k = 0; s[k]; k++) case_texte(x + 7 * k, y, (unsigned char)s[k]);
  return 0;
}

int hal_glyphe3(int xy, int code, int couleurs) {
  char t[2];
  int x = hal_depaquette_a(xy), y = hal_depaquette_b(xy);
  int fg = couleurs & 0xFFFF, bg = (couleurs >> 16) & 0xFFFF;
  t[0] = (char)code;
  t[1] = 0;
  ecrire("S ");
  ecrire_entier(x); sep(); ecrire_entier(y); sep(); ecrire_entier(0); sep();
  ecrire_entier(fg); sep(); ecrire_entier(bg); sep();
  sys_write(1, t, 1);
  fin_ligne();
  case_texte(x, y, code);
  return 0;
}

/* ---- clavier (rejeu) ---------------------------------------------------- */
int hal_evenement(int attendre) {
  unsigned char b[2];
  int n = 0, r;
  (void)attendre; /* le flux de rejeu fournit les delais (code 0) */
  if (h_evts) {
    r = (h_evts_i < h_evts_n) ? h_evts[h_evts_i++] : HAL_TOUCHE_QUITTER;
    h_ms++;
    return r;
  }
  while (n < 2) {
    r = sys_read(0, (char *)b + n, 2 - n);
    if (r <= 0) return HAL_TOUCHE_QUITTER; /* fin du rejeu */
    n += r;
  }
  h_ms++;
  return b[0] | (b[1] << 8);
}

/* ---- temps, stockage, sortie -------------------------------------------- */
int hal_temps(void) { return h_ms; }
int hal_veille(int ms) { if (ms > 0) h_ms += ms; return ms; }

int hal_donnee_taille(void) { return h_donnees_n; }
const char *hal_donnee_adresse(void) { return (const char *)h_donnees; }
int hal_donnee_lit(int index) {
  if (index < 0 || index >= h_donnees_n) return -1;
  return h_donnees[index];
}

int hal_sortie(int valeur) {
  ecrire("O ");
  ecrire_entier(valeur);
  fin_ligne();
  return valeur;
}
int hal_erreur(int code) {
  ecrire("X ");
  ecrire_entier(code);
  fin_ligne();
  return code;
}

/* ---- vues de l'ecran ---------------------------------------------------- */
/* Ecran en texte : la grille des glyphes recus (les rectangles ne portent
 * pas de texte). Les lignes vides de fin sont omises. */
void hal_hote_dump(void) {
  int l, c, derniere = -1;
  for (l = 0; l < H_ROWS; l++)
    for (c = 0; c < H_COLS; c++)
      if (h_grille[l * H_COLS + c] != ' ') { derniere = l; break; }
  for (l = 0; l <= derniere; l++) {
    int fin = H_COLS;
    while (fin > 0 && h_grille[l * H_COLS + fin - 1] == ' ') fin--;
    sys_write(1, &h_grille[l * H_COLS], fin);
    fin_ligne();
  }
}

static int h_ppm_fd;
static void ppm_ecrire(const char *s) { sys_write(h_ppm_fd, s, slen(s)); }
static void ppm_octet(int v) { char c = (char)(v & 0xFF); sys_write(h_ppm_fd, &c, 1); }
static void ppm_entier(int v) {
  char b[12];
  int n = 0, k;
  unsigned u = (unsigned)v;
  char t[10];
  int m = 0;
  if (u == 0) t[m++] = '0';
  while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
  for (k = m - 1; k >= 0; k--) b[n++] = t[k];
  sys_write(h_ppm_fd, b, n);
}

/* Ecrit un PPM P6 320x240 (RGB565 -> RGB888). Retour : 0 si OK. */
int hal_hote_ppm(const char *chemin) {
  int i;
  h_ppm_fd = sys_open(chemin, 577, 420); /* O_WRONLY|O_CREAT|O_TRUNC, 0644 */
  if (h_ppm_fd < 0) return -1;
  ppm_ecrire("P6\n");
  ppm_entier(HAL_LARGEUR); ppm_ecrire(" ");
  ppm_entier(HAL_HAUTEUR); ppm_ecrire("\n255\n");
  for (i = 0; i < HAL_LARGEUR * HAL_HAUTEUR; i++) {
    int c = h_fb[i];
    int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    ppm_octet((r * 255) / 31);
    ppm_octet((g * 255) / 63);
    ppm_octet((b * 255) / 31);
  }
  sys_close(h_ppm_fd);
  return 0;
}
