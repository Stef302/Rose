/* hal_eadk.c -- backend HAL NumWorks (EADK) de Mini Rose.
 *
 * Implemente le contrat hal.h avec l'EADK : ecran par
 * eadk_display_push_rect_uniform / eadk_display_draw_string, clavier par
 * eadk_event_get (traduit en codes de touches NEUTRES), temps par
 * eadk_timing_millis, stockage par eadk_external_data.
 *
 * C'est le backend de l'appareil : le .nwa n'appelle plus l'EADK que par
 * ce fichier. Sous qemu, le meme fichier est lie a une EADK simulee
 * (tests_hal/stub_eadk_hal.c) qui capture les appels.
 */
#include <eadk.h>
#include <stdint.h>

#include "hal.h"

#define LARGEUR HAL_LARGEUR
#define HAUTEUR HAL_HAUTEUR

/* ---- ecran -------------------------------------------------------------- */

/* Rectangle rogne a l'ecran : un seul appel EADK, jamais de coordonnee
 * negative ou hors ecran (l'EADK prend des uint16_t), sans debordement. */
static void rect(int x, int y, int w, int h, int c) {
  if (w <= 0 || h <= 0) return;
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x >= LARGEUR || y >= HAUTEUR) return;
  if (w > LARGEUR - x) w = LARGEUR - x;
  if (h > HAUTEUR - y) h = HAUTEUR - y;
  if (w <= 0 || h <= 0) return;
  eadk_display_push_rect_uniform(
      (eadk_rect_t){(uint16_t)x, (uint16_t)y, (uint16_t)w, (uint16_t)h},
      (eadk_color_t)c);
}

int hal_init(void) { return 1; }

int hal_efface(int couleur) {
  rect(0, 0, LARGEUR, HAUTEUR, couleur);
  return 0;
}

int hal_rect3(int xy, int lh, int couleur) {
  rect(hal_depaquette_a(xy), hal_depaquette_b(xy),
       hal_depaquette_a(lh), hal_depaquette_b(lh), couleur);
  return 0;
}

int hal_texte(int x, int y, const char *s, int fg, int bg) {
  eadk_display_draw_string(s, (eadk_point_t){(uint16_t)x, (uint16_t)y}, false,
                           (eadk_color_t)fg, (eadk_color_t)bg);
  return 0;
}

int hal_glyphe3(int xy, int code, int couleurs) {
  char t[2];
  t[0] = (char)code;
  t[1] = 0;
  return hal_texte(hal_depaquette_a(xy), hal_depaquette_b(xy), t,
                   couleurs & 0xFFFF, (couleurs >> 16) & 0xFFFF);
}

/* ---- clavier ------------------------------------------------------------ */

/* Traduction EADK -> codes neutres de hal.h. Les evenements inconnus
 * (dont le delai expire, 223) deviennent HAL_TOUCHE_AUCUNE. */
static int touche_eadk(eadk_event_t e) {
  switch (e) {
    case eadk_event_left:  return HAL_TOUCHE_GAUCHE;
    case eadk_event_up:    return HAL_TOUCHE_HAUT;
    case eadk_event_down:  return HAL_TOUCHE_BAS;
    case eadk_event_right: return HAL_TOUCHE_DROITE;
    case eadk_event_ok:    return HAL_TOUCHE_OK;
    case eadk_event_back:  return HAL_TOUCHE_RETOUR;
    case 6:                return HAL_TOUCHE_ACCUEIL;   /* eadk_event_home */
    case 8:                return HAL_TOUCHE_MARCHE;    /* eadk_event_on_off */
    case eadk_event_shift: return HAL_TOUCHE_MAJ;
    case eadk_event_alpha: return HAL_TOUCHE_ALPHA;
    case eadk_event_alpha_lock: return HAL_TOUCHE_ALPHA_VERROU;
    case eadk_event_toolbox:    return HAL_TOUCHE_TOOLBOX;
    case eadk_event_backspace:  return HAL_TOUCHE_EFFACER;
    case eadk_event_exe:        return HAL_TOUCHE_EXE;
    case eadk_event_shift_left:  return HAL_TOUCHE_MAJ_GAUCHE;
    case eadk_event_shift_up:    return HAL_TOUCHE_MAJ_HAUT;
    case eadk_event_shift_down:  return HAL_TOUCHE_MAJ_BAS;
    case eadk_event_shift_right: return HAL_TOUCHE_MAJ_DROITE;
    case eadk_event_cut:   return HAL_TOUCHE_COUPER;
    case eadk_event_copy:  return HAL_TOUCHE_COPIER;
    case eadk_event_paste: return HAL_TOUCHE_COLLER;
    case eadk_event_clear: return HAL_TOUCHE_VIDER;

    /* chiffres */
    case eadk_event_zero:  return '0';
    case eadk_event_one:   return '1';
    case eadk_event_two:   return '2';
    case eadk_event_three: return '3';
    case eadk_event_four:  return '4';
    case eadk_event_five:  return '5';
    case eadk_event_six:   return '6';
    case eadk_event_seven: return '7';
    case eadk_event_eight: return '8';
    case eadk_event_nine:  return '9';

    /* ponctuation et operateurs */
    case eadk_event_dot:                 return '.';
    case eadk_event_comma:               return ',';
    case eadk_event_plus:                return '+';
    case eadk_event_minus:               return '-';
    case eadk_event_multiplication:      return '*';
    case eadk_event_division:            return '/';
    case eadk_event_power:               return '^';
    case eadk_event_left_parenthesis:    return '(';
    case eadk_event_right_parenthesis:   return ')';
    case eadk_event_equal:               return '=';
    case eadk_event_sto:                 return '=';
    case eadk_event_lower:               return '<';
    case eadk_event_greater:             return '>';
    case eadk_event_space:               return ' ';
    case eadk_event_left_bracket:        return '[';
    case eadk_event_right_bracket:       return ']';
    case eadk_event_left_brace:          return '{';
    case eadk_event_right_brace:         return '}';
    case eadk_event_underscore:          return '_';
    case eadk_event_colon:               return ':';
    case eadk_event_semicolon:           return ';';
    case eadk_event_double_quotes:       return '"';
    case eadk_event_percent:             return '%';
    case eadk_event_question:            return '?';
    case eadk_event_exclamation:         return '!';

    /* lettres minuscules */
    case eadk_event_lower_a: return 'a'; case eadk_event_lower_b: return 'b';
    case eadk_event_lower_c: return 'c'; case eadk_event_lower_d: return 'd';
    case eadk_event_lower_e: return 'e'; case eadk_event_lower_f: return 'f';
    case eadk_event_lower_g: return 'g'; case eadk_event_lower_h: return 'h';
    case eadk_event_lower_i: return 'i'; case eadk_event_lower_j: return 'j';
    case eadk_event_lower_k: return 'k'; case eadk_event_lower_l: return 'l';
    case eadk_event_lower_m: return 'm'; case eadk_event_lower_n: return 'n';
    case eadk_event_lower_o: return 'o'; case eadk_event_lower_p: return 'p';
    case eadk_event_lower_q: return 'q'; case eadk_event_lower_r: return 'r';
    case eadk_event_lower_s: return 's'; case eadk_event_lower_t: return 't';
    case eadk_event_lower_u: return 'u'; case eadk_event_lower_v: return 'v';
    case eadk_event_lower_w: return 'w'; case eadk_event_lower_x: return 'x';
    case eadk_event_lower_y: return 'y'; case eadk_event_lower_z: return 'z';

    /* lettres majuscules */
    case eadk_event_upper_a: return 'A'; case eadk_event_upper_b: return 'B';
    case eadk_event_upper_c: return 'C'; case eadk_event_upper_d: return 'D';
    case eadk_event_upper_e: return 'E'; case eadk_event_upper_f: return 'F';
    case eadk_event_upper_g: return 'G'; case eadk_event_upper_h: return 'H';
    case eadk_event_upper_i: return 'I'; case eadk_event_upper_j: return 'J';
    case eadk_event_upper_k: return 'K'; case eadk_event_upper_l: return 'L';
    case eadk_event_upper_m: return 'M'; case eadk_event_upper_n: return 'N';
    case eadk_event_upper_o: return 'O'; case eadk_event_upper_p: return 'P';
    case eadk_event_upper_q: return 'Q'; case eadk_event_upper_r: return 'R';
    case eadk_event_upper_s: return 'S'; case eadk_event_upper_t: return 'T';
    case eadk_event_upper_u: return 'U'; case eadk_event_upper_v: return 'V';
    case eadk_event_upper_w: return 'W'; case eadk_event_upper_x: return 'X';
    case eadk_event_upper_y: return 'Y'; case eadk_event_upper_z: return 'Z';

    /* touches de fonction (symbole ou fonction mathematique) */
    case eadk_event_pi:         return HAL_TOUCHE_PI;
    case eadk_event_sqrt:       return HAL_TOUCHE_RACINE;
    case eadk_event_square:     return HAL_TOUCHE_CARRE;
    case eadk_event_imaginary:  return HAL_TOUCHE_IMAGINAIRE;
    case eadk_event_ee:         return HAL_TOUCHE_EE;
    case eadk_event_xnt:        return HAL_TOUCHE_XNT;
    case eadk_event_var:        return HAL_TOUCHE_VAR;
    case eadk_event_ans:        return HAL_TOUCHE_ANS;
    case eadk_event_exp:        return HAL_TOUCHE_EXP;
    case eadk_event_ln:         return HAL_TOUCHE_LN;
    case eadk_event_log:        return HAL_TOUCHE_LOG;
    case eadk_event_sine:       return HAL_TOUCHE_SIN;
    case eadk_event_cosine:     return HAL_TOUCHE_COS;
    case eadk_event_tangent:    return HAL_TOUCHE_TAN;
    case eadk_event_arcsine:    return HAL_TOUCHE_ASIN;
    case eadk_event_arccosine:  return HAL_TOUCHE_ACOS;
    case eadk_event_arctangent: return HAL_TOUCHE_ATAN;

    /* sentinelles du banc de rejeu */
    case 0xFFFC: return HAL_TOUCHE_QUITTER;

    default: return HAL_TOUCHE_AUCUNE;
  }
}

int hal_evenement(int attendre) {
  /* 0 = non bloquant, 1 (ou negatif) = bloquant, > 1 = delai en ms */
  int32_t timeout = attendre > 1 ? attendre : (attendre == 0 ? 0 : -1);
  return touche_eadk(eadk_event_get(&timeout));
}

/* ---- temps, stockage, sortie -------------------------------------------- */

int hal_temps(void) { return (int)eadk_timing_millis(); }

int hal_veille(int ms) {
  if (ms > 0) eadk_timing_msleep((uint32_t)ms);
  return ms;
}

int hal_donnee_taille(void) { return (int)eadk_external_data_size; }

const char *hal_donnee_adresse(void) { return eadk_external_data; }

int hal_donnee_lit(int index) {
  if (index < 0 || index >= (int)eadk_external_data_size) return -1;
  return (unsigned char)eadk_external_data[index];
}

int hal_sortie(int valeur) { return valeur; }
int hal_erreur(int code) { return code; }
