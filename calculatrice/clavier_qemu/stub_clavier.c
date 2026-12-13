/* stub_clavier.c -- EADK simulee sous qemu-arm pour le banc clavier.
 *
 * Les evenements sont lus sur stdin : deux octets little-endian par appel
 * a eadk_event_get (donc une suite de codes eadk_event_t, comme un vrai
 * clavier). Les appels d'ecran sont captures sur stdout :
 *   R x y w h couleur       (push_rect_uniform)
 *   S x y large fg bg texte (draw_string)
 *   E code                 (evenement distribue)
 * Marques speciales (jamais des touches reelles) :
 *   65000  veille avec horloge qui court (+60 s puis Idle 223)
 *   64999  veille avec horloge arretee (Idle 223)
 *   65532  QUIT : fin de scenario (l'app se termine)
 */
#include <eadk.h>
#include <stdint.h>

static uint64_t g_millis;

/* Stockage en lecture de la HAL : aucune donnee externe dans ce banc
 * (l'UI garde donc son menu d'origine, sans entree « Scripts »). */
const char *eadk_external_data = 0;
size_t eadk_external_data_size = 0;

static int lire_octet(void) {
  register int r0 __asm__("r0") = 0;
  register unsigned char *r1 __asm__("r1");
  register int r2 __asm__("r2") = 1;
  unsigned char b;
  r1 = &b;
  __asm__ volatile("push {r7}\n movs r7, #3\n svc 0\n pop {r7}"
                   : "+r"(r0), "+r"(r1), "+r"(r2) : : "memory");
  if (r0 != 1) return -1;
  return b;
}

static void sys_write(const char *s, int n) {
  register int r0 __asm__("r0") = 1;
  register const char *r1 __asm__("r1") = s;
  register int r2 __asm__("r2") = n;
  __asm__ volatile("push {r7}\n movs r7, #4\n svc 0\n pop {r7}"
                   : "+r"(r0) : "r"(r1), "r"(r2) : "memory");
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
  int bas, haut;
  eadk_event_t e;
  (void)timeout;
  g_millis += 400;
  bas = lire_octet();
  haut = lire_octet();
  if (bas < 0 || haut < 0) e = eadk_event_back;
  else e = (eadk_event_t)(bas | (haut << 8));
  if (e == 65000) { g_millis += 60000; e = 223; }
  if (e == 64999) { e = 223; }
  ecrire("E ");
  ecrire_entier(e);
  fin_ligne();
  return e;
}

/* EADK minimale pour le lien. */
void eadk_display_push_rect(eadk_rect_t r, const eadk_color_t *px) { (void)r; (void)px; }
void eadk_display_pull_rect(eadk_rect_t r, eadk_color_t *px) { (void)r; (void)px; }
bool eadk_display_wait_for_vblank(void) { return true; }
void eadk_timing_usleep(uint32_t us) { (void)us; }
void eadk_timing_msleep(uint32_t ms) { (void)ms; }
uint64_t eadk_timing_millis(void) { return g_millis; }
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
