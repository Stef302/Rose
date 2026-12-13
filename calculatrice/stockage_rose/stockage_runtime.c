/* stockage_runtime.c -- runtime C de l'app de TEST « Rose Stockage ».
 *
 * App .nwa INDEPENDANTE de Rose Studio / Mini Rose (aucun fichier partage
 * avec elles) : la partie logique est ecrite en Rose
 * (rose_stockage.rose, AOT fix25 -> Thumb), ce fichier fournit l'UI EADK
 * et les experiences de stockage.
 *
 * BUT : mesurer, sur une N0120 (firmware officiel 26.4.2), ce qui est
 * REELLEMENT inscriptible depuis une app externe NON PRIVILEGIEE :
 *
 *   A  RAM libre : un enregistrement a `_heap_start` (zone RAM que le crt0
 *      de l'EADK ne zeroise PAS). Persiste-t-il apres sortie de l'app ?
 *      Apres extinction ?
 *   B  Zone de donnees de l'app : la reserve 0xFF du bloc .rodata.stockage
 *      (ou de la section de donnees externes si elle porte l'en-tete).
 *      Est-elle inscriptible a l'execution par svc #32 ?
 *   C  Queue de NOTRE secteur d'app : zone 0xFF situee apres AppSize et
 *      avant la fin du secteur de 64 Kio. svc #32 direct du noyau.
 *   D  Diagnostic : niveau de privilege (svc #0), sonde svc inoffensive
 *      (#16 CRC32), sonde d'ecriture de longueur 0 (#32), et refus
 *      EXPLICITE de la voie « persisting bytes » (reglages, interdite).
 *
 * SECURITE : aucune ecriture ne part sans que l'adresse visee ait ete
 * prouvee « a nous » (en-tete AppInfo de l'app retrouve en balayant en
 * arriere depuis une adresse de notre .text), sans dump prealable, et
 * sans verification que les octets vises sont encore 0xFF. On n'appelle
 * JAMAIS svc #30 (effacer secteur) ni svc #31 (effacement total). Voir
 * README.md de ce dossier pour les adresses et les risques.
 */

#include <eadk.h>
#include <stddef.h>
#include <stdint.h>

/* ── Metadonnees du paquet .nwa (exigences NumWorks) ──────────────────── */
const char eadk_app_name[]
    __attribute__((section(".rodata.eadk_app_name"))) = "Rose Stockage";
const uint32_t eadk_api_level
    __attribute__((section(".rodata.eadk_api_level"))) = 0;

/* ── Constantes de l'experience ───────────────────────────────────────── */
#define RS_MAGIE 0x5253544Bu /* "RSTK" */
#define RS_MAGIE_APP 0xDEC0BEBAu
#define RS_VERSION 1u

#define RS_FICHE 20u /* octets par enregistrement */
#define RS_SLOTS 8
#define RS_RESERVE (RS_FICHE * RS_SLOTS)

#define RS_SECTEUR 0x10000u
#define RS_FLASH_DEBUT 0x90000000u /* flash externe QSPI (N0120) */
#define RS_SLOT_TAILLE 0x400000u   /* 4 Mio par slot firmware A/B */

#define RS_ENTETE_N 16
static const char RS_ENTETE[RS_ENTETE_N] = "ROSE-STOCKAGE-1"; /* NUL compris */

#define RS_MAGIE_RAM 0x52414D31u /* "RAM1" */

/* Couleurs RGB565 */
#define RS_BLANC 0xFFFFu
#define RS_NOIR 0x0000u
#define RS_ROUGE 0xF800u
#define RS_GRIS 0x8410u
#define RS_VERT 0x07E0u
#define RS_BLEU 0x001Fu
#define RS_JAUNE 0xFFE0u

/* ── Zone de donnees compilee dans l'app (flash, lecture seule au
 *    sens ELF : c'est justement ce qu'on essaie d'ecrire). ──────────── */
typedef struct {
  char entete[RS_ENTETE_N];
  uint8_t reserve[RS_RESERVE];
} rs_zone;

__attribute__((used, section(".rodata.stockage")))
static const rs_zone rs_zone_interne = {
    "ROSE-STOCKAGE-1", {[0 ... RS_RESERVE - 1] = 0xFF}};

/* ── Enregistrements (meme format pour la RAM et la flash) ────────────── */
typedef struct {
  uint32_t magie;
  uint32_t version;
  uint32_t valeur;
  uint32_t seq;
  uint32_t somme;
} rs_fiche;

typedef struct {
  uint32_t magie;
  uint32_t lancements;
  uint32_t valeur;
  uint32_t seq;
  uint32_t somme;
} rs_ram;

/* ── Etat global ─────────────────────────────────────────────────────── */
extern char _heap_start[];
static rs_ram *rs_ram_zone; /* = _heap_start aligne sur 4, pose a l'init */

static uint32_t rs_base;   /* debut de NOTRE app (AppInfo) */
static uint32_t rs_taille; /* AppSize */
static uint32_t rs_api;
static char rs_app_nom[24];
static int rs_app_ok;

static uint32_t rs_sect_debut; /* = rs_base */
static uint32_t rs_sect_fin;   /* fin du DERNIER secteur de l'app */
static uint32_t rs_persist;    /* debut du secteur « persisting bytes » du slot */

static uint32_t rs_zone_b; /* adresse de la reserve 0xFF (methodes B) */
static int rs_zone_b_externe; /* 1 : donnees externes, 0 : zone interne */
static uint32_t rs_b_debut; /* premiere fiche alignee dans la reserve */
static int rs_b_slots;
static uint32_t rs_cible_c; /* queue 0xFF de notre dernier secteur */
static int rs_cible_c_ok;

static rs_fiche rs_v_a, rs_v_b, rs_v_c;
static int rs_ok_a, rs_ok_b, rs_ok_c;
static uint32_t rs_ram_lancements_avant;
static int rs_ram_valide_avant;

static int rs_valeur;
static int rs_choix; /* 0=A 1=B 2=C 3=D */
static int rs_confirme; /* double OK pour la methode C */

static int rs_diag_clr = -1;
static uint32_t rs_diag_crc;
static int rs_diag_svc32 = -1;
static int rs_diag_fait;

static char rs_msg[2][54];

/* ── Petites aides (pas de libc) ──────────────────────────────────────── */
static void rs_str(char *d, const char *s, int max) {
  int i = 0;
  while (s[i] && i < max - 1) {
    d[i] = s[i];
    i++;
  }
  d[i] = 0;
}

static int rs_cmp_n(const char *a, const char *b, int n) {
  int i;
  for (i = 0; i < n; i++)
    if (a[i] != b[i]) return 0;
  return 1;
}

static char *rs_hex(char *p, uint32_t v) {
  static const char H[] = "0123456789ABCDEF";
  int i;
  *p++ = '0';
  *p++ = 'x';
  for (i = 28; i >= 0; i -= 4) *p++ = H[(v >> i) & 15u];
  *p = 0;
  return p;
}

static char *rs_dec(char *p, uint32_t v) {
  static const uint32_t P[] = {1000000000u, 100000000u, 10000000u, 1000000u,
                              100000u,    10000u,     1000u,     100u,
                              10u,        1u};
  int i, commence = 0;
  for (i = 0; i < 10; i++) {
    uint32_t d = 0;
    while (v >= P[i]) {
      v -= P[i];
      d++;
    }
    if (d || commence || i == 9) {
      *p++ = (char)('0' + d);
      commence = 1;
    }
  }
  *p = 0;
  return p;
}

static void rs_dump(char *out, uint32_t adresse, int n) {
  static const char H[] = "0123456789ABCDEF";
  int i, k = 0;
  for (i = 0; i < n; i++) {
    uint8_t b = *(volatile const uint8_t *)(adresse + (uint32_t)i);
    out[k++] = H[b >> 4];
    out[k++] = H[b & 15u];
    out[k++] = ' ';
  }
  out[k ? k - 1 : 0] = 0;
}

/* ── Appels svc bruts (ABI du noyau Epsilon) ──────────────────────────
 * svc #0  : niveau de privilege (retour r0)
 * svc #16 : CRC32 d'un tampon (r0 = adresse, r1 = longueur)
 * svc #32 : ecriture flash (r0 = dest, r1 = source, r2 = longueur,
 *           r3 = gerer les interruptions ; retour r0 = booleen)
 * JAMAIS #30/#31 (effacement). */
static int rs_svc_clearance(void) {
  register uint32_t r0 __asm__("r0") = 0;
  __asm__ volatile("svc #0" : "+r"(r0) : : "memory");
  return (int)r0;
}

static uint32_t rs_svc_crc32(const void *p, uint32_t n) {
  register uint32_t r0 __asm__("r0") = (uint32_t)p;
  register uint32_t r1 __asm__("r1") = n;
  __asm__ volatile("svc #16" : "+r"(r0), "+r"(r1) : : "memory");
  return r0;
}

static int rs_svc_ecrit_flash(uint32_t dest, const void *src, uint32_t n) {
  register uint32_t r0 __asm__("r0") = dest;
  register uint32_t r1 __asm__("r1") = (uint32_t)src;
  register uint32_t r2 __asm__("r2") = n;
  register uint32_t r3 __asm__("r3") = 1; /* handleInterrupts */
  __asm__ volatile("svc #32" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3) : : "memory");
  return (int)r0;
}

/* ── Retrouver NOTRE en-tete AppInfo et nos bornes ───────────────────── */
static int rs_nom_valide(uint32_t base, uint32_t taille, uint32_t off) {
  const char *p;
  uint32_t i;
  if (off >= taille) return 0;
  p = (const char *)(base + off);
  for (i = 0; i + off < taille && i < 64; i++) {
    char c = p[i];
    if (c == 0) return i > 0;
    if (c < 32 || c > 126) return 0;
  }
  return 0;
}

static int rs_trouve_app(void) {
  uint32_t ancre = (uint32_t)(void *)&rs_trouve_app;
  uint32_t depart = ancre & ~3u;
  uint32_t d;
  for (d = 0; d <= 0x100000u && d <= depart; d += 4) {
    uint32_t p = depart - d;
    const volatile uint32_t *h;
    uint32_t taille;
    if (p < RS_FLASH_DEBUT || p >= RS_FLASH_DEBUT + 2 * RS_SLOT_TAILLE) break;
    if (p & (RS_SECTEUR - 1u)) continue; /* un AppInfo commence un secteur */
    h = (const volatile uint32_t *)p;
    if (h[0] != RS_MAGIE_APP || h[7] != RS_MAGIE_APP) continue;
    taille = h[6];
    if (taille < 32 || taille > RS_SLOT_TAILLE) continue;
    if (ancre < p || ancre >= p + taille) continue;
    if (!rs_nom_valide(p, taille, h[2])) continue;
    {
      const char *n = (const char *)(p + h[2]);
      uint32_t k;
      for (k = 0; k < 23 && n[k]; k++) rs_app_nom[k] = n[k];
      rs_app_nom[k] = 0;
    }
    rs_base = p;
    rs_taille = taille;
    rs_api = h[1];
    return 1;
  }
  return 0;
}

static int rs_slot(uint32_t base, uint32_t *slot) {
  if (base >= RS_FLASH_DEBUT && base < RS_FLASH_DEBUT + RS_SLOT_TAILLE) {
    *slot = 0;
    return 1;
  }
  if (base >= RS_FLASH_DEBUT + RS_SLOT_TAILLE &&
      base < RS_FLASH_DEBUT + 2 * RS_SLOT_TAILLE) {
    *slot = 1;
    return 1;
  }
  return 0;
}

static int rs_bornes(void) {
  uint32_t slot, fin_app, dernier;
  if (!rs_app_ok) return 0;
  if (!rs_slot(rs_base, &slot)) return 0;
  fin_app = rs_base + rs_taille;
  if (fin_app < rs_base) return 0;
  dernier = (fin_app - 1u) & ~(RS_SECTEUR - 1u);
  rs_sect_debut = rs_base;
  rs_sect_fin = dernier + RS_SECTEUR;
  rs_persist = RS_FLASH_DEBUT + slot * RS_SLOT_TAILLE + RS_SLOT_TAILLE - RS_SECTEUR;
  if (rs_sect_fin > rs_persist) return 0;
  return 1;
}

/* ── Lecture/ecriture des enregistrements ─────────────────────────────── */
static uint32_t rs_somme_fiche(const rs_fiche *f) {
  return f->magie ^ f->version ^ f->valeur ^ f->seq ^ 0xA5A5A5A5u;
}

static uint32_t rs_somme_ram(const rs_ram *r) {
  return r->magie ^ r->lancements ^ r->valeur ^ r->seq ^ 0x5A5A5A5Au;
}

static int rs_lit_fiche(uint32_t adresse, rs_fiche *f) {
  uint8_t b[RS_FICHE];
  uint32_t i;
  for (i = 0; i < RS_FICHE; i++) b[i] = *(volatile const uint8_t *)(adresse + i);
  f->magie = (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) |
             ((uint32_t)b[3] << 24);
  f->version = (uint32_t)b[4] | ((uint32_t)b[5] << 8) | ((uint32_t)b[6] << 16) |
               ((uint32_t)b[7] << 24);
  f->valeur = (uint32_t)b[8] | ((uint32_t)b[9] << 8) | ((uint32_t)b[10] << 16) |
              ((uint32_t)b[11] << 24);
  f->seq = (uint32_t)b[12] | ((uint32_t)b[13] << 8) | ((uint32_t)b[14] << 16) |
           ((uint32_t)b[15] << 24);
  f->somme = (uint32_t)b[16] | ((uint32_t)b[17] << 8) | ((uint32_t)b[18] << 16) |
             ((uint32_t)b[19] << 24);
  return f->magie == RS_MAGIE && f->version == RS_VERSION &&
         f->somme == rs_somme_fiche(f);
}

static int rs_dernier(uint32_t zone, int slots, rs_fiche *out, int *index) {
  int i;
  for (i = slots - 1; i >= 0; i--) {
    if (rs_lit_fiche(zone + (uint32_t)i * RS_FICHE, out)) {
      if (index) *index = i;
      return 1;
    }
  }
  return 0;
}

static int rs_premier_libre(uint32_t zone, int slots, int *index) {
  int i, k;
  for (i = 0; i < slots; i++) {
    int libre = 1;
    for (k = 0; k < (int)RS_FICHE; k++) {
      if (*(volatile const uint8_t *)(zone + (uint32_t)i * RS_FICHE +
                                      (uint32_t)k) != 0xFF) {
        libre = 0;
        break;
      }
    }
    if (libre) {
      *index = i;
      return 1;
    }
  }
  return 0;
}

static void rs_copie_fiche(rs_fiche *d, const rs_fiche *s) {
  d->magie = s->magie;
  d->version = s->version;
  d->valeur = s->valeur;
  d->seq = s->seq;
  d->somme = s->somme;
}

static void rs_remplit(rs_fiche *f, uint32_t seq) {
  f->magie = RS_MAGIE;
  f->version = RS_VERSION;
  f->valeur = (uint32_t)rs_valeur;
  f->seq = seq;
  f->somme = rs_somme_fiche(f);
}

/* Ecrit une fiche a `dest` : refus si l'adresse sort de NOS bornes, si le
 * secteur des reglages est atteint, ou si les octets ne sont pas 0xFF.
 * Rend 0 si le svc d'ecriture a repondu vrai, sinon un code negatif. */
static int rs_ecrit(uint32_t dest, const rs_fiche *f) {
  uint32_t tmp[5];
  uint32_t i;
  int r;
  if (!rs_app_ok) return -1;
  if (dest == rs_cible_c && !rs_cible_c_ok) return -1;
  if (dest < rs_sect_debut + 32u) return -2; /* jamais l'en-tete AppInfo */
  if (dest + RS_FICHE < dest) return -2;
  if (dest + RS_FICHE > rs_sect_fin) return -2;
  if (rs_sect_fin > rs_persist) return -3;
  for (i = 0; i < RS_FICHE; i++)
    if (*(volatile const uint8_t *)(dest + i) != 0xFF) return -4;
  tmp[0] = f->magie;
  tmp[1] = f->version;
  tmp[2] = f->valeur;
  tmp[3] = f->seq;
  tmp[4] = f->somme;
  r = rs_svc_ecrit_flash(dest, tmp, RS_FICHE);
  return r ? 0 : -5;
}

/* ── Etat RAM (_heap_start, non zeroise par le crt0 EADK) ────────────── */
static void rs_ram_init(void) {
  rs_ram_zone = (rs_ram *)(((uint32_t)_heap_start + 3u) & ~3u);
  rs_ram_lancements_avant = rs_ram_zone->lancements;
  rs_ram_valide_avant = (rs_ram_zone->magie == RS_MAGIE_RAM &&
                         rs_ram_zone->somme == rs_somme_ram(rs_ram_zone));
  if (rs_ram_valide_avant) {
    rs_ram_zone->lancements++;
  } else {
    rs_ram_zone->magie = RS_MAGIE_RAM;
    rs_ram_zone->lancements = 1;
    rs_ram_zone->valeur = 0;
    rs_ram_zone->seq = 0;
    rs_ram_lancements_avant = 0;
  }
  rs_ram_zone->somme = rs_somme_ram(rs_ram_zone);
}

static void rs_ram_enregistre(void) {
  if (!rs_ram_valide_avant) rs_ram_zone->lancements = 1;
  rs_ram_zone->magie = RS_MAGIE_RAM;
  rs_ram_zone->valeur = (uint32_t)rs_valeur;
  rs_ram_zone->seq++;
  rs_ram_zone->somme = rs_somme_ram(rs_ram_zone);
  rs_v_a.magie = RS_MAGIE;
  rs_v_a.version = RS_VERSION;
  rs_v_a.valeur = rs_ram_zone->valeur;
  rs_v_a.seq = rs_ram_zone->seq;
  rs_v_a.somme = rs_somme_fiche(&rs_v_a);
  rs_ok_a = 1;
  rs_ram_valide_avant = 1;
}

/* ── Initialisation ──────────────────────────────────────────────────── */
static void rs_msg_set(const char *l1, const char *l2) {
  rs_str(rs_msg[0], l1, 54);
  rs_str(rs_msg[1], l2, 54);
}

static void rs_init_etat(void) {
  int idx;
  rs_app_ok = rs_trouve_app();
  if (rs_app_ok) rs_app_ok = rs_bornes();

  /* Methode B : donnees externes si elles portent notre en-tete, sinon la
   * zone .rodata.stockage compilee dans l'app. */
  rs_zone_b = (uint32_t)&rs_zone_interne;
  rs_zone_b_externe = 0;
  if (eadk_external_data && eadk_external_data_size >= sizeof(rs_zone) &&
      rs_cmp_n(eadk_external_data, RS_ENTETE, RS_ENTETE_N)) {
    rs_zone_b = (uint32_t)eadk_external_data;
    rs_zone_b_externe = 1;
  }
  if (rs_app_ok && (rs_zone_b < rs_base || rs_zone_b + sizeof(rs_zone) > rs_base + rs_taille))
    rs_app_ok = 0; /* incoherent : plus rien n'est ecrit */

  /* La reserve commence apres l'en-tete, alignee sur 4 (les adresses de
   * donnees externes ne sont pas alignees par nwlink). */
  rs_b_debut = (rs_zone_b + RS_ENTETE_N + 3u) & ~3u;
  rs_b_slots = (int)((rs_zone_b + sizeof(rs_zone) - rs_b_debut) / RS_FICHE);
  if (rs_b_slots > RS_SLOTS) rs_b_slots = RS_SLOTS;
  if (rs_b_slots < 0) rs_b_slots = 0;

  /* Methode C : queue 0xFF du dernier secteur, APRES AppSize. */
  rs_cible_c_ok = 0;
  if (rs_app_ok) {
    uint32_t fin = rs_base + rs_taille;
    uint32_t c = (fin + 31u) & ~31u;
    if (c >= fin && c + RS_RESERVE <= rs_sect_fin && c >= rs_sect_debut) {
      rs_cible_c = c;
      rs_cible_c_ok = 1;
    }
  } else {
    rs_cible_c = 0;
  }

  rs_ram_init();

  rs_ok_b = (rs_app_ok && rs_b_slots > 0) ? rs_dernier(rs_b_debut, rs_b_slots, &rs_v_b, &idx) : 0;
  rs_ok_c = (rs_app_ok && rs_cible_c_ok) ? rs_dernier(rs_cible_c, RS_SLOTS, &rs_v_c, &idx) : 0;
  rs_v_a.magie = 0;
  rs_ok_a = rs_ram_valide_avant;
  if (rs_ok_a) {
    rs_v_a.valeur = rs_ram_zone->valeur;
    rs_v_a.seq = rs_ram_zone->seq;
  }

  rs_valeur = 0;
  if (rs_ok_b) rs_valeur = (int)rs_v_b.valeur;
  if (rs_ok_c && (!rs_ok_b || rs_v_c.seq >= rs_v_b.seq)) rs_valeur = (int)rs_v_c.valeur;
  if (rs_ok_a && (!rs_ok_b && !rs_ok_c)) rs_valeur = (int)rs_v_a.valeur;

  rs_msg_set("OK = enregistrer par la methode choisie.", "Les octets vises sont vides (0xFF).");
}

/* ── UI EADK ─────────────────────────────────────────────────────────── */
static void rs_txt(int x, int y, const char *s, uint16_t fg, uint16_t bg) {
  eadk_display_draw_string(s, (eadk_point_t){(uint16_t)x, (uint16_t)y}, false, fg, bg);
}

static const char *rs_nom(int m) {
  if (m == 0) return "A RAM libre";
  if (m == 1) return "B donnees app";
  if (m == 2) return "C svc secteur";
  return "D diagnostic";
}

static void rs_ligne_verdict(int y, const char *nom, int ok, const rs_fiche *f) {
  char l[54], *p;
  p = l;
  rs_str(p, nom, 13);
  while (*p) p++;
  while (p - l < 12) *p++ = ' ';
  if (ok) {
    p = rs_hex(p, f->valeur);
    rs_str(p, " seq=", 6);
    p += 5;
    p = rs_dec(p, f->seq);
  } else {
    rs_str(p, "Perdu", 6);
  }
  rs_txt(2, y, l, ok ? RS_VERT : RS_ROUGE, RS_BLANC);
}

static void rs_ligne_a(int y) {
  char l[54], *p = l;
  rs_str(p, "A noinit:", 11);
  while (*p) p++;
  while (p - l < 12) *p++ = ' ';
  if (rs_ok_a) {
    rs_str(p, "n=", 3);
    p += 2;
    p = rs_dec(p, rs_ram_lancements_avant + 1u);
    rs_str(p, " v=", 4);
    p += 3;
    p = rs_hex(p, rs_v_a.valeur);
  } else {
    rs_str(p, "Perdu", 6);
  }
  rs_txt(2, y, l, rs_ok_a ? RS_VERT : RS_ROUGE, RS_BLANC);
}

static void rs_dessine(void) {
  char l[54], *p;
  int y;
  eadk_display_push_rect_uniform(eadk_screen_rect, RS_BLANC);
  eadk_display_push_rect_uniform((eadk_rect_t){0, 0, EADK_SCREEN_WIDTH, 13}, RS_ROUGE);
  rs_txt(4, 2, "ROSE STOCKAGE v1", RS_BLANC, RS_ROUGE);

  y = 16;
  if (rs_app_ok) {
    p = l;
    rs_str(p, "app ", 5);
    p += 4;
    p = rs_hex(p, rs_base);
    rs_str(p, " t=", 4);
    p += 3;
    p = rs_hex(p, rs_taille);
    rs_str(p, " api=", 6);
    p += 5;
    p = rs_dec(p, rs_api);
    *p++ = ' ';
    rs_str(p, rs_app_nom, 20);
    rs_txt(2, y, l, RS_NOIR, RS_BLANC);
    y += 11;
    p = l;
    rs_str(p, "notre secteur ", 15);
    p += 14;
    p = rs_hex(p, rs_sect_debut);
    rs_str(p, "..", 3);
    p += 2;
    p = rs_hex(p, rs_sect_fin);
    rs_txt(2, y, l, RS_NOIR, RS_BLANC);
    y += 11;
    p = l;
    rs_str(p, "reglages@", 10);
    p += 9;
    p = rs_hex(p, rs_persist);
    rs_str(p, " (jamais ecrit)", 16);
    rs_txt(2, y, l, RS_GRIS, RS_BLANC);
  } else {
    rs_txt(2, y, "app INTROUVABLE : ecriture refusee", RS_ROUGE, RS_BLANC);
    y += 11;
    rs_txt(2, y, "B/C indisponibles, A seule.", RS_GRIS, RS_BLANC);
  }
  y += 11;

  /* cibles + dump */
  p = l;
  rs_str(p, "B@", 3);
  p += 2;
  p = rs_hex(p, rs_b_debut);
  rs_str(p, rs_zone_b_externe ? " ext" : " int", 5);
  rs_txt(2, y, l, RS_BLEU, RS_BLANC);
  y += 11;
  rs_dump(l, rs_b_debut, 8);
  rs_txt(2, y, l, RS_NOIR, RS_BLANC);
  y += 11;
  if (rs_cible_c_ok) {
    p = l;
    rs_str(p, "C@", 3);
    p += 2;
    p = rs_hex(p, rs_cible_c);
    rs_txt(2, y, l, RS_BLEU, RS_BLANC);
    y += 11;
    rs_dump(l, rs_cible_c, 8);
    rs_txt(2, y, l, RS_NOIR, RS_BLANC);
  } else {
    rs_txt(2, y, "C@ (pas de place en queue de secteur)", RS_GRIS, RS_BLANC);
  }
  y += 11;

  p = l;
  rs_str(p, "valeur ", 8);
  p += 7;
  p = rs_hex(p, (uint32_t)rs_valeur);
  rs_txt(2, y, l, RS_NOIR, RS_BLANC);
  y += 11;

  rs_ligne_a(y);
  y += 11;
  rs_ligne_verdict(y, "B donnees:", rs_ok_b, &rs_v_b);
  y += 11;
  rs_ligne_verdict(y, "C svc   :", rs_ok_c, &rs_v_c);
  y += 11;

  p = l;
  rs_str(p, "D clr=", 7);
  p += 6;
  p = rs_dec(p, rs_diag_clr < 0 ? 0u : (uint32_t)rs_diag_clr);
  rs_str(p, " crc=", 6);
  p += 5;
  p = rs_hex(p, rs_diag_crc);
  rs_str(p, " svc32=", 8);
  p += 7;
  p = rs_dec(p, rs_diag_svc32 < 0 ? 0u : (uint32_t)rs_diag_svc32);
  rs_txt(2, y, l, rs_diag_fait ? RS_NOIR : RS_GRIS, RS_BLANC);
  y += 13;

  eadk_display_push_rect_uniform((eadk_rect_t){0, (uint16_t)y, EADK_SCREEN_WIDTH, 1}, RS_GRIS);
  y += 3;

  p = l;
  rs_str(p, "> ", 3);
  p += 2;
  rs_str(p, rs_nom(rs_choix), 30);
  eadk_display_push_rect_uniform((eadk_rect_t){0, (uint16_t)y, EADK_SCREEN_WIDTH, 11}, RS_BLEU);
  rs_txt(2, y, l, RS_BLANC, RS_BLEU);
  y += 13;

  rs_txt(2, y, "HAUT/BAS valeur  GAUCHE/DROITE choix", RS_NOIR, RS_BLANC);
  y += 11;
  rs_txt(2, y, "OK = executer   BACK = quitter", RS_NOIR, RS_BLANC);
  y += 13;
  rs_txt(2, y, rs_msg[0], RS_ROUGE, RS_BLANC);
  y += 11;
  rs_txt(2, y, rs_msg[1], RS_ROUGE, RS_BLANC);
}

/* ── Executer la methode choisie ─────────────────────────────────────── */
static void rs_execute(void) {
  rs_fiche f;
  int r;
  if (rs_choix == 0) {
    rs_ram_enregistre();
    rs_msg_set("A : ecrit dans la RAM libre (_heap_start).", "Verdict definitif a la relance.");
  } else if (rs_choix == 1) {
    int idx;
    uint32_t seq = rs_ok_b ? rs_v_b.seq + 1u : 1u;
    if (rs_premier_libre(rs_b_debut, rs_b_slots, &idx)) {
      rs_remplit(&f, seq);
      r = rs_ecrit(rs_b_debut + (uint32_t)idx * RS_FICHE, &f);
      if (r == 0) {
        rs_copie_fiche(&rs_v_b, &f);
        rs_ok_b = 1;
        rs_msg_set("B : svc #32 accepte, enregistre.", "Relire apres relance (cache).");
      } else {
        rs_msg_set("B : REFUSE par le noyau ou sans place.", "Rien n'a ete ecrit.");
      }
    } else {
      rs_msg_set("B : reserve pleine (8/8).", "Aucun effacement automatique.");
    }
  } else if (rs_choix == 2) {
    int idx;
    uint32_t seq = rs_ok_c ? rs_v_c.seq + 1u : 1u;
    if (!rs_confirme) {
      rs_confirme = 1;
      rs_msg_set("C : appuyer ENCORE sur OK pour confirmer.", "Cible verifiee 0xFF, dans notre secteur.");
      return;
    }
    rs_confirme = 0;
    if (!rs_cible_c_ok) {
      rs_msg_set("C : refusee (pas de place/zone incoherente).", "Aucune ecriture.");
    } else if (rs_premier_libre(rs_cible_c, RS_SLOTS, &idx)) {
      rs_remplit(&f, seq);
      r = rs_ecrit(rs_cible_c + (uint32_t)idx * RS_FICHE, &f);
      if (r == 0) {
        rs_copie_fiche(&rs_v_c, &f);
        rs_ok_c = 1;
        rs_msg_set("C : svc #32 accepte, enregistre.", "Relire apres relance (cache).");
      } else {
        rs_msg_set("C : REFUSE par le noyau ou sans place.", "Rien n'a ete ecrit.");
      }
    } else {
      rs_msg_set("C : reserve pleine (8/8).", "Aucun effacement automatique.");
    }
  } else {
    static const char sonde[4] = {'R', 'S', 'T', 'K'};
    rs_diag_clr = rs_svc_clearance();
    rs_diag_crc = rs_svc_crc32(sonde, 4);
    if (rs_cible_c_ok)
      rs_diag_svc32 = rs_svc_ecrit_flash(rs_cible_c, sonde, 0);
    else
      rs_diag_svc32 = -1;
    rs_diag_fait = 1;
    rs_msg_set("D : svc #0/#16 lus ; #32 longueur 0.", "persisting bytes : NON (interdit).");
  }
}

/* ── Interface appelee par le Rose (rose_stockage.rose) ──────────────── */
int rs_init(void) {
  rs_init_etat();
  rs_dessine();
  return 0;
}

int rs_cle(void) {
  int32_t delai = -1;
  for (;;) {
    eadk_event_t e = eadk_event_get(&delai);
    if (e == eadk_event_up) return 1;
    if (e == eadk_event_down) return 2;
    if (e == eadk_event_left) return 3;
    if (e == eadk_event_right) return 4;
    if (e == eadk_event_ok || e == eadk_event_exe) return 5;
    if (e == eadk_event_back) return 255;
  }
}

int rs_action(int c) {
  if (c != 5) rs_confirme = 0;
  if (c == 1) {
    rs_valeur++;
  } else if (c == 2) {
    rs_valeur--;
  } else if (c == 3) {
    rs_choix = (rs_choix + 3) & 3;
  } else if (c == 4) {
    rs_choix = (rs_choix + 1) & 3;
  } else if (c == 5) {
    rs_execute();
  }
  rs_dessine();
  return 0;
}

/* ── Point d'entree de l'app .nwa : le crt0 de l'EADK appelle main(). ── */
extern int rose_executer(void);
void main(void) { rose_executer(); }

