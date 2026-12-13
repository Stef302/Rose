/* stub_draw.c -- draw_string simulé pour le harnais qemu de Mini Rose TR.
 * Le .nwa TRQ porte une relocation R_ARM_ABS32 sur `stub_draw` : le mot du
 * pool vaut 0 et ld.lld y écrit l'adresse du stub. Le stub écrit sur stdout
 * les arguments REÇUS par l'appel (texte borné à 64 o, point, police,
 * couleurs) : c'est la preuve que la séquence
 *   ldr r6,[pc] ; ldr r6,[r6] ; orrs r6,#1 ; blx r6
 * atteint bien la fonction pointée et que les arguments AAPCS sont posés
 * (r0-r3 + 5e argument sur la pile). */
#include <stdint.h>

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
static void ecrire_hex(uint32_t v) {
  char b[10];
  int k;
  b[0] = '0'; b[1] = 'x';
  for (k = 0; k < 8; k++) {
    int d = (int)((v >> (28 - 4 * k)) & 15);
    b[2 + k] = (char)(d < 10 ? '0' + d : 'a' + d - 10);
  }
  sys_write(b, 10);
}

void stub_draw(const char *texte, uint32_t point, int grand, int coul, int fond) {
  int n = 0;
  while (n < 64 && texte[n]) n++;
  ecrire("D ");
  if (n) sys_write(texte, n);
  ecrire(" point="); ecrire_hex(point);
  ecrire(" grand="); ecrire_entier(grand);
  ecrire(" coul="); ecrire_entier(coul);
  ecrire(" fond="); ecrire_entier(fond);
  ecrire("\n");
}

/* La cible de la relocation du .nwa : une VARIABLE qui contient le pointeur
 * de fonction, comme la table de trampoline de l'EADK. Le mot du pool vaut
 * son adresse (paire, alignée) ; ldr r6,[r6] y lit le pointeur Thumb. */
void (*stub_draw_table)(const char*, uint32_t, int, int, int) = stub_draw;

/* libc minimale parfois émise par clang. */
void *memcpy(void *d, const void *s, unsigned n) {
  unsigned char *dd = d; const unsigned char *ss = s;
  while (n--) *dd++ = *ss++;
  return d;
}
void *memset(void *d, int c, unsigned n) {
  unsigned char *dd = d;
  while (n--) *dd++ = (unsigned char)c;
  return d;
}
