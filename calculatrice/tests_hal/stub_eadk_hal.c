/* stub_eadk_hal.c -- EADK simulee sous qemu-arm pour le banc de parite HAL.
 *
 * Capture les appels d'ecran dans le MEME format texte que le backend hote
 * (hal_hote.c) :
 *   R x y w h couleur
 *   S x y large fg bg texte
 * et rejoue les evenements EADK de replay_eadk.c (genere). Les codes
 * retournes sont traduits en neutre par hal_eadk.c, et c'est le HARNAIS qui
 * journalise la touche neutre (T n) : les deux journaux sont comparables.
 *
 * Fournit aussi le temps (compteur millisecondes), les donnees externes
 * (donnee de test « HAL! ») et les fonctions EADK minimales du lien.
 */
#include <eadk.h>
#include <stdint.h>

extern const unsigned short k_replay[];
extern const int k_nreplay;
static int rejoue;

/* temps : compteur millisecondes, avance par les evenements et les veilles */
static uint32_t h_ms;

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

void eadk_display_push_rect_uniform(eadk_rect_t r, eadk_color_t c) {
  ecrire("R ");
  ecrire_entier(r.x); sep(); ecrire_entier(r.y); sep(); ecrire_entier(r.width); sep();
  ecrire_entier(r.height); sep(); ecrire_entier(c); fin_ligne();
}

void eadk_display_draw_string(const char *t, eadk_point_t p, bool large,
                              eadk_color_t fg, eadk_color_t bg) {
  ecrire("S ");
  ecrire_entier(p.x); sep(); ecrire_entier(p.y); sep(); ecrire_entier(large ? 1 : 0); sep();
  ecrire_entier(fg); sep(); ecrire_entier(bg); sep();
  ecrire(t);
  fin_ligne();
}

eadk_event_t eadk_event_get(int32_t *timeout) {
  (void)timeout;
  h_ms++; /* une lecture d'evenement = 1 ms, comme le backend hote */
  if (rejoue < k_nreplay) return (eadk_event_t)k_replay[rejoue++];
  return (eadk_event_t)0xFFFC; /* fin de scenario */
}

uint32_t _eadk_timing_millis_high(void) { return 0; }
uint32_t _eadk_timing_millis_low(void) { return h_ms; }
void eadk_timing_usleep(uint32_t us) { h_ms += (us + 999) / 1000; }
void eadk_timing_msleep(uint32_t ms) { h_ms += ms; }

/* stockage en lecture : donnee externe de test */
const char *eadk_external_data = "HAL!";
size_t eadk_external_data_size = 4;

/* EADK minimale pour le lien. */
void eadk_display_push_rect(eadk_rect_t r, const eadk_color_t *px) { (void)r; (void)px; }
void eadk_display_pull_rect(eadk_rect_t r, eadk_color_t *px) { (void)r; (void)px; }
bool eadk_display_wait_for_vblank(void) { return true; }
bool eadk_usb_is_plugged(void) { return false; }
uint32_t eadk_random(void) { return 0; }
void eadk_backlight_set_brightness(uint8_t b) { (void)b; }
uint8_t eadk_backlight_brightness(void) { return 255; }
bool eadk_battery_is_charging(void) { return false; }
uint8_t eadk_battery_level(void) { return 100; }
float eadk_battery_voltage(void) { return 4.0f; }

/* libc minimale parfois emise par clang. */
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
