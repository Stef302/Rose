/* stub_trace.c -- EADK simulée sous qemu-arm pour le traceur Mini Rose.
 * eadk_event_get rejoue k_replay puis rend BACK pour toujours : le traceur
 * sort donc proprement au lieu de boucler si le scénario est mal compté.
 * Chaque événement distribué est écrit sur stdout : "E <code>". */
#include <eadk.h>
#include <stdint.h>

extern const unsigned short k_replay[];
extern const int k_nreplay;
static int rejoue;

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

eadk_event_t eadk_event_get(int32_t *timeout) {
  eadk_event_t e;
  (void)timeout;
  if (rejoue < k_nreplay) e = (eadk_event_t)k_replay[rejoue++];
  else e = eadk_event_back;
  ecrire("E ");
  ecrire_entier(e);
  ecrire("\n");
  return e;
}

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
