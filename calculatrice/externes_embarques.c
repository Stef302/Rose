/* externes_embarques.c -- lecture des scripts embarques (voir le .h).
 *
 * Les donnees vivent en FLASH : aucune copie, aucun ecrit. Les entiers du
 * lot sont lus OCTET PAR OCTET (petit-boutiste impose par le format) : une
 * lecture u16/u32 directe supposerait un alignement que la flash d'une app
 * externe ne garantit pas.
 */
#include <stddef.h>

#include "hal.h"
#include "externes_embarques.h"

#define LOT_MAGIE 8
#define LOT_ENTETE 16

static int u16(const char *p) {
  return (int)(unsigned char)p[0] | ((int)(unsigned char)p[1] << 8);
}

static unsigned u32(const char *p) {
  return (unsigned)u16(p) | ((unsigned)u16(p + 2) << 16);
}

/* 1 si les 8 octets a p sont la magie du lot. */
static int magie(const char *p) {
  static const char m[LOT_MAGIE] = {'R', 'O', 'S', 'E', 'P', 'K', '0', '1'};
  int k;
  for (k = 0; k < LOT_MAGIE; k++) if (p[k] != m[k]) return 0;
  return 1;
}

int emb_charger(emb_script *out, int max, int *nb) {
  const char *p = hal_donnee_adresse();
  size_t n = (size_t)hal_donnee_taille();
  size_t fin;   /* debut de la magie de fin : tout le contenu est avant */
  unsigned q;
  int i, cnt;

  if (nb) *nb = 0;
  if (p == 0 || n == 0 || max <= 0) return 0;

  if (n >= 8 && magie(p)) {
    if (n < LOT_ENTETE + LOT_MAGIE || n > 0x7FFFFFFFu) return -1;
    if (!magie(p + n - LOT_MAGIE)) return -1;
    if (u16(p + 8) != 1) return -1;
    if ((size_t)u32(p + 12) != n) return -1;
    cnt = u16(p + 10);
    fin = n - LOT_MAGIE;
    q = LOT_ENTETE;
    for (i = 0; i < cnt && i < max; i++) {
      int nl, sl;
      if (q + 4 > fin) return -1;
      nl = u16(p + q);
      sl = u16(p + q + 2);
      q += 4;
      if ((size_t)q + (size_t)nl + (size_t)sl > fin) return -1;
      out[i].nom = p + q;
      out[i].nom_len = nl;
      q += (unsigned)nl;
      out[i].src = p + q;
      out[i].src_len = sl;
      q += (unsigned)sl;
    }
    if (nb) *nb = i;
    /* plus d'entrees que de place : les suivantes ne sont pas listees */
    return 2;
  }

  /* script unique : octets bruts */
  if (n > 0x7FFFFFFFu) n = 0x7FFFFFFFu;
  out[0].nom = "script.rose";
  out[0].nom_len = 11;
  out[0].src = p;
  out[0].src_len = (int)n;
  if (nb) *nb = 1;
  return 1;
}

int emb_nom_copie(const emb_script *s, char *dst, int max) {
  int k, n = s->nom_len;
  if (max <= 0) return 0;
  if (n > max - 1) {
    n = max - 1;
    /* ne pas couper au milieu d'une sequence UTF-8 */
    while (n > 0 && ((unsigned char)s->nom[n] & 0xC0) == 0x80) n--;
  }
  for (k = 0; k < n; k++) dst[k] = s->nom[k];
  dst[n] = 0;
  return n;
}
