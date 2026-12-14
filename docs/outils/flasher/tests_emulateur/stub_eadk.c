/* stub_eadk.c -- EADK simulée sous qemu-arm pour le banc de l'émulateur.
 *
 * Ce banc lie le VRAI .nwa (apps/rose-studio.nwa) à une EADK déterministe et
 * affiche une trace textuelle des appels d'affichage et des événements
 * distribués. La même image ELF est ensuite exécutée par l'interpréteur Thumb
 * de docs/outils/flasher/js/emulateur.js : les deux traces doivent être
 * identiques octet pour octet.
 *
 * Sortie (stdout) :
 *   R x y w h couleur       eadk_display_push_rect_uniform
 *   S x y large fg bg texte eadk_display_draw_string
 *   E code                  eadk_event_get
 *
 * Le scénario d'événements vient de la macro SCENARIO_DEF (liste de codes de
 * eadk.h) : construire_banc.sh la passe à clang.
 */
#include <eadk.h>
#include <stdint.h>

#ifndef SCENARIO_DEF
#define SCENARIO_DEF 4, 30, 52, 5, 5
#endif
static const uint16_t SCENARIO[] = { SCENARIO_DEF };
static const int SCENARIO_N = (int)(sizeof(SCENARIO) / sizeof(SCENARIO[0]));

static int scenario_index;

/* Données externes : lot ROSEPK01 vide (aucune entrée Scripts). */
static const char DONNEES[24] = {
  'R', 'O', 'S', 'E', 'P', 'K', '0', '1', 1, 0, 0, 0, 24, 0, 0, 0,
  'R', 'O', 'S', 'E', 'P', 'K', '0', '1',
};
const char *eadk_external_data = DONNEES;
size_t eadk_external_data_size = sizeof(DONNEES);

static void sys_write(const char *s, int n) {
  register int r0 __asm__("r0") = 1;
  register const char *r1 __asm__("r1") = s;
  register int r2 __asm__("r2") = n;
  __asm__ volatile("movs r7, #4\n svc 0" : "+r"(r0) : "r"(r1), "r"(r2) : "r7", "memory");
}
static void ecrire(const char *s) { int n = 0; while (s[n]) n++; if (n) sys_write(s, n); }
static void ecrire_entier(int v) {
  char b[12]; int n = 0, k; unsigned u;
  if (v < 0) { b[n++] = '-'; u = (unsigned)(-v); } else u = (unsigned)v;
  { char t[10]; int m = 0;
    if (u == 0) t[m++] = '0';
    while (u) { t[m++] = (char)('0' + u % 10); u /= 10; }
    for (k = m - 1; k >= 0; k--) b[n++] = t[k]; }
  sys_write(b, n);
}
static void sep(void) { sys_write(" ", 1); }
static void fin(void) { sys_write("\n", 1); }

void eadk_display_push_rect_uniform(eadk_rect_t r, eadk_color_t c) {
  ecrire("R "); ecrire_entier(r.x); sep(); ecrire_entier(r.y); sep();
  ecrire_entier(r.width); sep(); ecrire_entier(r.height); sep();
  ecrire_entier(c); fin();
}

void eadk_display_draw_string(const char *t, eadk_point_t p, bool large,
                              eadk_color_t fg, eadk_color_t bg) {
  ecrire("S "); ecrire_entier(p.x); sep(); ecrire_entier(p.y); sep();
  ecrire_entier(large ? 1 : 0); sep(); ecrire_entier(fg); sep();
  ecrire_entier(bg); sep(); ecrire(t); fin();
}

eadk_event_t eadk_event_get(int32_t *timeout) {
  (void)timeout;
  if (scenario_index >= SCENARIO_N) {
    ecrire("E "); ecrire_entier(0xFFFC); fin();
    return (eadk_event_t)0xFFFC;
  }
  int e = SCENARIO[scenario_index++];
  ecrire("E "); ecrire_entier(e); fin();
  return (eadk_event_t)e;
}

uint64_t eadk_timing_millis(void) { return 0; }
void eadk_timing_msleep(uint32_t ms) { (void)ms; }
void eadk_timing_usleep(uint32_t us) { (void)us; }

void eadk_display_push_rect(eadk_rect_t r, const eadk_color_t *px) { (void)r; (void)px; }
void eadk_display_pull_rect(eadk_rect_t r, eadk_color_t *px) { (void)r; (void)px; }
bool eadk_display_wait_for_vblank(void) { return true; }
bool eadk_usb_is_plugged(void) { return false; }
uint32_t eadk_random(void) { static uint32_t s = 0x1234567; s = s * 1103515245u + 12345u; return s >> 8; }
void eadk_backlight_set_brightness(uint8_t b) { (void)b; }
uint8_t eadk_backlight_brightness(void) { return 255; }
bool eadk_battery_is_charging(void) { return false; }
uint8_t eadk_battery_level(void) { return 100; }
float eadk_battery_voltage(void) { return 4.0f; }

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
void *memmove(void *d, const void *s, unsigned n) {
  unsigned char *dd = d; const unsigned char *ss = s;
  if (dd < ss) while (n--) *dd++ = *ss++;
  else { dd += n; ss += n; while (n--) *--dd = *--ss; }
  return d;
}
int memcmp(const void *a, const void *b, unsigned n) {
  const unsigned char *x = a, *y = b;
  while (n--) { if (*x != *y) return *x - *y; x++; y++; }
  return 0;
}
