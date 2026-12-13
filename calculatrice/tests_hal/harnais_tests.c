/* harnais_tests.c -- rejoue les scripts de calculatrice/tests/*.rose par le
 * moteur et imprime un resultat normalise par script :
 *
 *   T <nom> erreur=<e> sorties=<n> : <valeur> <valeur> ...
 *
 * Deux scripts de dessin sont ajoutes a la fin : ils n'exercent que la
 * primitive graphique, donc le journal de l'EADK simulee (lignes R) doit
 * etre identique entre l'ANCIEN chemin direct (app5 HEAD -> rg_rect ->
 * graphique EADK) et le NOUVEAU chemin HAL (app5 -> hal_rect3 ->
 * hal_eadk.c -> EADK) : c'est la preuve « captures UI identiques ».
 */
#include "tests_sources.h"

extern int rose_executer(int *script, int n);
void rc_reset(void);
int rc_nout(void);
int rc_out(int k);
int rc_erreur(void);
int rv_texte(int v, char *buf, int max);
void rv_reset(void);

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
static void sep(void) { sys_write(" ", 1); }
static void fin_ligne(void) { sys_write("\n", 1); }

static void lancer(const char *nom, const char *s) {
  static int script[4096];
  char tampon[80];
  int n = 0, k, l;
  script[0] = 0;
  while (s[n] && n < 4095) { script[n + 1] = (unsigned char)s[n]; n++; }
  rc_reset();
  rv_reset();
  rose_executer(script, n);
  ecrire("T ");
  ecrire(nom);
  ecrire(" erreur=");
  ecrire_entier(rc_erreur());
  ecrire(" sorties=");
  ecrire_entier(rc_nout());
  for (k = 0; k < rc_nout(); k++) {
    sep();
    l = rv_texte(rc_out(k), tampon, 70);
    sys_write(tampon, l);
  }
  fin_ligne();
}

void main(void) {
  int t;
  for (t = 0; t < k_ntests; t++) lancer(k_test_noms[t], k_tests[t]);
  /* dessin : la seule primitive materielle du moteur, deux fois */
  lancer("dessin_rects",
         "dessine_rect(10, 10, 20, 10, ROUGE)\n"
         "dessine_rect(0, 0, 319, 239, NOIR)\n"
         "dessine_rect(-8, -8, 16, 16, VERT)\n");
  lancer("dessin_boucle",
         "i = 0\n"
         "tant_que i < 4 {\n"
         "  dessine_rect(i * 12, i * 7, 10, 6, JAUNE)\n"
         "  i = i + 1\n"
         "}\n");
}
