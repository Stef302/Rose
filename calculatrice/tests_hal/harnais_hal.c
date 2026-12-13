/* harnais_hal.c -- pilote du banc de parite HAL de Mini Rose.
 *
 * Le MEME pilote est lie deux fois avec le MEME rose_app5.o (moteur) et le
 * MEME runtime de valeurs, en changeant seulement le backend HAL :
 *
 *   harnais_eadk.elf : hal_eadk.c + stub_eadk_hal.c (EADK simulee, qemu)
 *   harnais_hote.elf : hal_hote.c (hote terminal, qemu)
 *
 * Il exerce tous les points du contrat (ecran, texte, clavier rejoue, temps,
 * stockage) puis quatre scripts Rose par le moteur. Les deux sorties
 * standard doivent etre IDENTIQUES a l'octet pres (le script de build les
 * compare par diff) : c'est la preuve de parite demandee.
 */
#include "hal.h"

extern int rose_executer(int *script, int n);
void rc_reset(void);
int rc_nout(void);
int rc_out(int k);
int rc_erreur(void);
int rv_texte(int v, char *buf, int max);
void rv_reset(void);

extern const unsigned short k_replay[];
extern const int k_nreplay;

/* runtime graphique historique (calculatrice_runtime_graph6.c) : il doit
 * lui aussi passer par la HAL. Ses valeurs sont etiquetees (brut = v >> 1),
 * d'ou le facteur 2 sur les paquets et les couleurs. */
int rg_efface(int c);
int rg_rect(int a, int b, int c);
int rg_cercle(int a, int r, int c);
int rg_ligne(int a, int b, int c);

#ifdef HAL_HOTE
void hal_hote_pose_donnees(const unsigned char *d, int n);
void hal_hote_pose_evenements(const unsigned short *e, int n);
int hal_hote_ppm(const char *chemin);
#endif

/* ---- sortie sans libc (meme format que le backend) ---------------------- */
static void sys_write(const char *s, int n) {
  register int r0 __asm__("r0") = 1;
  register const char *r1 __asm__("r1") = s;
  register int r2 __asm__("r2") = n;
  __asm__ volatile("movs r7, #4\n svc 0" : "+r"(r0) : "r"(r1), "r"(r2) : "r7", "memory");
}
static void ecrire(const char *s) {
  int n = 0;
  while (s[n]) n++;
  if (n) sys_write(s, n);
}
static void ecrire_entier(int v) {
  char b[12];
  int n = 0, k;
  unsigned u;
  if (v < 0) { b[n++] = '-'; u = (unsigned)(-v); } else u = (unsigned)v;
  { char t[10]; int m = 0;
    if (u == 0) t[m++] = '0';
    while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
    for (k = m - 1; k >= 0; k--) b[n++] = t[k];
  }
  sys_write(b, n);
}
static void fin_ligne(void) { sys_write("\n", 1); }
static void sep(void) { sys_write(" ", 1); }

/* ---- execution d'un script Rose par le moteur --------------------------- */
static void lancer(const char *nom, const char *s) {
  static int script[1024];
  char tampon[64];
  int n = 0, k, l;
  script[0] = 0;
  while (s[n] && n < 1023) { script[n + 1] = (unsigned char)s[n]; n++; }
  rc_reset();
  rv_reset();
  rose_executer(script, n);
  ecrire("P ");
  ecrire(nom);
  ecrire(" erreur=");
  ecrire_entier(rc_erreur());
  ecrire(" sorties=");
  ecrire_entier(rc_nout());
  for (k = 0; k < rc_nout(); k++) {
    sep();
    l = rv_texte(rc_out(k), tampon, 60);
    sys_write(tampon, l);
  }
  fin_ligne();
}

void main(void) {
  int i, e, n;

#ifdef HAL_HOTE
  hal_hote_pose_evenements(k_replay, k_nreplay);
  hal_hote_pose_donnees((const unsigned char *)"HAL!", 4);
#endif
  hal_init();

  /* --- ecran : rectangles, rognage, texte, glyphe ---------------------- */
  hal_efface(0);
  hal_rect(10, 20, 30, 40, 0xF800);
  hal_rect(-5, -5, 10, 10, 0x07E0);        /* rogne a (0,0,5,5) */
  hal_rect(310, 230, 20, 20, 0x001F);      /* rogne a (310,230,10,10) */
  hal_rect(400, 10, 5, 5, 0xFFFF);         /* entierement hors ecran */
  hal_rect(10, 10, 0, 5, 0xFFFF);          /* largeur nulle : ignore */
  hal_texte(14, 30, "Rose", 0xFFFF, 0x0000);
  hal_glyphe(7, 15, 'A', 0x07E0, 0x0000);
  rg_efface(0);
  rg_rect(2 * hal_paquet(50, 60), 2 * hal_paquet(4, 6), 2 * 0x07E0);
  rg_cercle(2 * hal_paquet(100, 100), 2 * 10, 2 * 0xF800);
  rg_ligne(2 * hal_paquet(0, 0), 2 * hal_paquet(50, 30), 2 * 0x001F);

  /* --- clavier : tout le rejeu, jusqu'a la sentinelle 255 -------------- */
  for (;;) {
    e = hal_evenement(1);
    ecrire("T ");
    ecrire_entier(e);
    fin_ligne();
    if (e == HAL_TOUCHE_QUITTER) break;
  }

  /* --- temps ----------------------------------------------------------- */
  ecrire("H ");
  ecrire_entier(hal_temps());
  hal_veille(5);
  sep();
  ecrire_entier(hal_temps());
  fin_ligne();

  /* --- stockage en lecture --------------------------------------------- */
  n = hal_donnee_taille();
  ecrire("D ");
  ecrire_entier(n);
  for (i = 0; i < n; i++) { sep(); ecrire_entier(hal_donnee_lit(i)); }
  sep(); ecrire_entier(hal_donnee_lit(-1));
  sep(); ecrire_entier(hal_donnee_lit(n));
  fin_ligne();

  /* --- moteur Rose : dessin par la HAL --------------------------------- */
  lancer("carre", "dessine_rect(0, 0, 20, 10, ROUGE)\ndessine_rect(10, 10, 30, 20, VERT)\n");
  lancer("derive", "dessine_rect(-10, -10, 15, 15, CYAN)\n>> 1 + 2\n");
  lancer("boucle", "i = 0\ntant_que i < 3 {\n  dessine_rect(i * 10, i * 5, 8, 8, JAUNE)\n  i = i + 1\n}\n");
  lancer("sortie", ">> 10 / 4\n>> \"bonjour\"\n");

  /* --- vue hote (fichier, hors journal de parite) ----------------------- */
#ifdef HAL_HOTE
  hal_hote_ppm("/tmp/opencode/hal_parite/ecran_hote.ppm");
#endif
}
