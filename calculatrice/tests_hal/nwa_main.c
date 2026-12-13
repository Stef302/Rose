/* nwa_main.c -- app NumWorks minimale de Mini Rose sur la HAL.
 *
 * Prouve que le backend EADK (hal_eadk.c) se lie contre la VRAIE EADK de
 * nwlink en un .nwa valide : entree `main`, moteur Rose abaisse (rose_app5.o),
 * runtimes C et HAL. L'ecran dessine un en-tete, execute un petit script Rose,
 * affiche ses sorties, puis attend BACK.
 *
 * Ce fichier porte les metadonnees du format .nwa (nom, niveau d'API) : ce
 * sont des exigences du paquet NumWorks, pas du moteur.
 */
#include <eadk.h>
#include <stdint.h>

#include "hal.h"

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Mini Rose HAL";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

extern int rose_executer(int *script, int n);
void rc_reset(void);
int rc_nout(void);
int rc_out(int k);
int rc_erreur(void);
int rv_texte(int v, char *buf, int max);
void rv_reset(void);

static void texte_entier(int x, int y, int v, int fg, int bg) {
  char b[12];
  int n = 0, k;
  unsigned u;
  if (v < 0) { b[n++] = '-'; u = (unsigned)(-v); } else u = (unsigned)v;
  { char t[10]; int m = 0;
    if (u == 0) t[m++] = '0';
    while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
    for (k = m - 1; k >= 0; k--) b[n++] = t[k];
  }
  b[n] = 0;
  hal_texte(x, y, b, fg, bg);
}

static void lancer(const char *s) {
  static int script[512];
  char tampon[64];
  int n = 0, k, l, y = 60;
  script[0] = 0;
  while (s[n] && n < 511) { script[n + 1] = (unsigned char)s[n]; n++; }
  rc_reset();
  rv_reset();
  rose_executer(script, n);
  hal_texte(8, y, "erreur", 0xF800, 0xFFFF);
  texte_entier(80, y, rc_erreur(), 0x0000, 0xFFFF);
  y += 15;
  for (k = 0; k < rc_nout(); k++) {
    l = rv_texte(rc_out(k), tampon, 40);
    tampon[l] = 0;
    hal_texte(8, y, tampon, 0x0000, 0xFFFF);
    y += 15;
  }
}

void main(void) {
  int e;
  hal_init();
  hal_efface(0xFFFF);                       /* fond blanc */
  hal_rect(0, 0, HAL_LARGEUR, 16, 0xF800);  /* bandeau rouge */
  hal_texte(4, 1, "Mini Rose HAL", 0xFFFF, 0xF800);
  texte_entier(4, 24, hal_donnee_taille(), 0x0000, 0xFFFF);
  hal_texte(40, 24, "octets externes", 0x0000, 0xFFFF);
  lancer("x = 6 * 7\n>> x\n>> 10 / 4\n>> \"bonjour\"\n");
  hal_texte(4, HAL_HAUTEUR - 16, "BACK: quitter", 0x8410, 0xFFFF);
  for (;;) {
    e = hal_evenement(1);
    if (e == HAL_TOUCHE_RETOUR || e == HAL_TOUCHE_QUITTER) break;
  }
}
