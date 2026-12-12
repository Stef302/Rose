/* runtime_graph6.c -- primitives graphiques de Rose Studio (EADK 320x240 RGB565).
 *
 * L'interpreteur Rose (app6.rose) appelle rg_* ; ces fonctions passent par
 * l'EADK (eadk_display_push_rect_uniform, svc #20 cote appareil) et dessinent
 * les formes composees par rectangles.
 *
 * Convention d'arguments : les valeurs Rose sont etiquetees (bit 0 = 1 pour
 * une poignee d'objet, 0 pour un petit entier v >> 1). Les coordonnees
 * arrivent EMPAQUETEES par paquet(x, y) = x + 512 + y * 1024 :
 *   y = p >> 10   (plancher, y signe)
 *   x = (p & 1023) - 512
 * (trois arguments au plus : l'emetteur ARM reserve r3 a l'adresse de la
 * fonction externe).
 */
#include <eadk.h>
#include <stdint.h>

#define LARGEUR 320
#define HAUTEUR 240

static int g_appels;

/* Nombre d'appels aux primitives depuis le dernier rg_reset (l'UI s'en sert
 * pour garder le dessin a l'ecran au lieu de le repeindre aussitot). */
int rg_appels(void) { return g_appels; }
void rg_reset(void) { g_appels = 0; }

static int brut(int v) { return v >> 1; }  /* valeur etiquetee -> entier */
static int px(int v) { int p = brut(v); return (p & 1023) - 512; }
static int py(int v) { int p = brut(v); return p >> 10; }

/* Rectangle rogne a l'ecran : un seul appel EADK, jamais de coordonnee
 * negative ou hors ecran (l'EADK prend des uint16_t), sans debordement. */
static void rect(int x, int y, int w, int h, int c) {
  if (w <= 0 || h <= 0) return;
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x >= LARGEUR || y >= HAUTEUR) return;
  if (w > LARGEUR - x) w = LARGEUR - x;
  if (h > HAUTEUR - y) h = HAUTEUR - y;
  if (w <= 0 || h <= 0) return;
  eadk_display_push_rect_uniform(
      (eadk_rect_t){(uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h},
      (eadk_color_t)c);
}

int rg_efface(int c) {
  g_appels++;
  rect(0, 0, LARGEUR, HAUTEUR, brut(c));
  return 0;
}

int rg_dbg[8];
int rg_rect(int a, int b, int c) {
  g_appels++;
  rg_dbg[0]=a; rg_dbg[1]=b; rg_dbg[2]=c;
  rg_dbg[3]=px(a); rg_dbg[4]=py(a); rg_dbg[5]=px(b); rg_dbg[6]=py(b); rg_dbg[7]=brut(c);
  rect(px(a), py(a), px(b), py(b), brut(c));
  return 0;
}

/* Racine carree entiere (rayon borne : boucle simple, sans division). */
static int racine(int v) {
  int r = 0;
  if (v <= 0) return 0;
  while ((r + 1) * (r + 1) <= v) r++;
  return r;
}

/* Disque plein, par lignes horizontales (un rectangle par ligne). */
int rg_cercle(int a, int r, int c) {
  int cx = px(a), cy = py(a), rr = brut(r), cc = brut(c), dy;
  g_appels++;
  if (rr <= 0) { rect(cx, cy, 1, 1, cc); return 0; }
  if (rr > HAUTEUR) rr = HAUTEUR;    /* au-dela, tout est hors ecran */
  for (dy = -rr; dy <= rr; dy++) {
    int dx = racine(rr * rr - dy * dy);
    rect(cx - dx, cy + dy, 2 * dx + 1, 1, cc);
  }
  return 0;
}

/* Segment de Bresenham : chaque point est un rectangle 1x1. */
int rg_ligne(int a, int b, int c) {
  int x1 = px(a), y1 = py(a), x2 = px(b), y2 = py(b), cc = brut(c);
  int dx, dy, sx, sy, err, e2;
  g_appels++;
  /* bornes larges (un script peut viser hors ecran) : jamais de boucle
   * de milliards de pas */
  if (x1 < -512) x1 = -512;
  if (x1 > 1023) x1 = 1023;
  if (y1 < -512) y1 = -512;
  if (y1 > 1023) y1 = 1023;
  if (x2 < -512) x2 = -512;
  if (x2 > 1023) x2 = 1023;
  if (y2 < -512) y2 = -512;
  if (y2 > 1023) y2 = 1023;
  dx = x2 - x1;
  dy = y2 - y1;
  sx = dx >= 0 ? 1 : -1;
  sy = dy >= 0 ? 1 : -1;
  if (dx < 0) dx = -dx;
  if (dy < 0) dy = -dy;
  err = dx - dy;
  for (;;) {
    rect(x1, y1, 1, 1, cc);
    if (x1 == x2 && y1 == y2) break;
    e2 = 2 * err;
    if (e2 > -dy) { err -= dy; x1 += sx; }
    if (e2 < dx) { err += dx; y1 += sy; }
  }
  return 0;
}
