/* pilote_hote_c.c -- cote C du banc de parite du backend hote de Mini Rose.
 *
 * Meme sequence d'appels HAL que pilote_hote_rose.rose. Aucune sortie
 * propre : le journal (lignes R/S/O/X) est produit par le backend HAL
 * (hal_hote.c ici), donc les deux journaux sont comparables a l'octet pres.
 */
#include "hal.h"

void hal_hote_pose_evenements(const unsigned short *e, int n);
void hal_hote_pose_donnees(const unsigned char *d, int n);

static const unsigned short evts[] = {5, 32, 128, 255};
static const unsigned char donnees[] = {'H', 'A', 'L', '!'};

void main(void) {
  int k;

  hal_hote_pose_evenements(evts, 4);
  hal_hote_pose_donnees(donnees, 4);

  hal_init();
  hal_efface(0);
  hal_rect3(21002, 41502, 63488);    /* pack(10,20), pack(30,40) */
  hal_rect3(-4613, 10762, 2016);     /* pack(-5,-5), pack(10,10) : rogne */
  hal_rect3(236342, 21012, 31);      /* pack(310,230), pack(20,20) : rogne */
  hal_rect3(11152, 5637, 65535);     /* pack(400,10) : hors ecran */
  hal_rect3(10762, 5632, 65535);     /* hauteur nulle : ignore */
  hal_glyphe3(31246, 82, 65535);     /* 'R' en (14,30) */
  hal_glyphe3(15879, 65, 2016);      /* 'A' en (7,15) */

  for (k = 0; k < 4; k++) hal_sortie(hal_evenement(1));

  hal_sortie(hal_temps());
  hal_veille(5);
  hal_sortie(hal_temps());

  hal_sortie(hal_donnee_taille());
  for (k = 0; k < 4; k++) hal_sortie(hal_donnee_lit(k));
  hal_sortie(hal_donnee_lit(-1));
  hal_sortie(hal_donnee_lit(4));

  hal_sortie(42);
  hal_erreur(7);
}
