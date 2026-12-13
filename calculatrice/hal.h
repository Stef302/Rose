/* hal.h -- contrat materiel (HAL) de Mini Rose, cote C.
 *
 * Mini Rose est le moteur Rose qui tourne dans l'app calculatrice
 * (app5.rose + runtime C). Ce contrat isole le moteur du materiel :
 *   - ecran  (rectangles pleins, glyphes, chaines) ;
 *   - clavier (codes de touches NEUTRES, voir plus bas) ;
 *   - stockage en LECTURE (donnees externes / script installe) ;
 *   - temps et veille ;
 *   - sortie et erreur (journal du backend).
 *
 * Le meme contrat existe en Rose dans hal.rose (memes noms d'externes,
 * memes codes). Deux backends l'implementent :
 *   - hal_eadk.c : NumWorks EADK (l'appareil, ou l'EADK simulee sous qemu) ;
 *   - hal_hote.c : hote Linux terminal (framebuffer RGB565 + journal texte).
 *
 * CONTRAINTE D'ABI ROSE : l'emetteur ARM de Rose ne passe que TROIS
 * arguments aux fonctions externes (r0..r2 ; r3 = adresse de la
 * fonction). Les primitives appelables depuis Rose prennent donc au plus
 * 3 entiers : les paires de coordonnees sont EMPAQUETTEES par
 * hal_paquet(a, b) = a + 512 + b * 1024 (voir hal.rose). Les fonctions C
 * de confort (hal_rect, hal_glyphe, hal_texte) ne sont pas appelables
 * depuis Rose mais gardent des signatures naturelles.
 */
#ifndef ROSE_HAL_H
#define ROSE_HAL_H

#define HAL_LARGEUR 320
#define HAL_HAUTEUR 240

/* couleur RGB565 (meme representation que l'EADK : 0xFFFF = blanc) */
typedef unsigned short hal_couleur_t;

/* ---- codes de touches NEUTRES (miroir exact de hal.rose) ----
 * 0            : aucun evenement (delai expire)
 * 1..22        : touches nommees
 * 32..126      : caractere ASCII imprimable (texte)
 * 128..144     : touches de fonction (symbole ou fonction mathematique)
 * 255          : fin de scenario de rejeu (QUIT)
 */
#define HAL_TOUCHE_AUCUNE 0
#define HAL_TOUCHE_HAUT 1
#define HAL_TOUCHE_BAS 2
#define HAL_TOUCHE_GAUCHE 3
#define HAL_TOUCHE_DROITE 4
#define HAL_TOUCHE_OK 5
#define HAL_TOUCHE_RETOUR 6
#define HAL_TOUCHE_EFFACER 7
#define HAL_TOUCHE_EXE 8
#define HAL_TOUCHE_MAJ 9
#define HAL_TOUCHE_ALPHA 10
#define HAL_TOUCHE_TOOLBOX 11
#define HAL_TOUCHE_COUPER 12
#define HAL_TOUCHE_COPIER 13
#define HAL_TOUCHE_COLLER 14
#define HAL_TOUCHE_VIDER 15
#define HAL_TOUCHE_ACCUEIL 16
#define HAL_TOUCHE_MARCHE 17
#define HAL_TOUCHE_MAJ_GAUCHE 18
#define HAL_TOUCHE_MAJ_HAUT 19
#define HAL_TOUCHE_MAJ_BAS 20
#define HAL_TOUCHE_MAJ_DROITE 21
#define HAL_TOUCHE_ALPHA_VERROU 22

#define HAL_TOUCHE_PI 128
#define HAL_TOUCHE_RACINE 129
#define HAL_TOUCHE_CARRE 130
#define HAL_TOUCHE_IMAGINAIRE 131
#define HAL_TOUCHE_EE 132
#define HAL_TOUCHE_XNT 133
#define HAL_TOUCHE_VAR 134
#define HAL_TOUCHE_ANS 135
#define HAL_TOUCHE_EXP 136
#define HAL_TOUCHE_LN 137
#define HAL_TOUCHE_LOG 138
#define HAL_TOUCHE_SIN 139
#define HAL_TOUCHE_COS 140
#define HAL_TOUCHE_TAN 141
#define HAL_TOUCHE_ASIN 142
#define HAL_TOUCHE_ACOS 143
#define HAL_TOUCHE_ATAN 144

#define HAL_TOUCHE_QUITTER 255

/* Un caractere du pavé de texte ? */
#define HAL_EST_TEXTE(c) ((c) >= 32 && (c) <= 126)

/* ---- primitives ABI : 3 entiers au plus (appelables depuis Rose) ----
 * xy / lh : coordonnees empaquetees par hal_paquet ; couleurs RGB565.
 */
int hal_init(void);
int hal_efface(int couleur);
int hal_rect3(int xy, int lh, int couleur);
int hal_glyphe3(int xy, int code, int couleurs); /* couleurs = fg | bg << 16 */
/* attendre : 1 (ou negatif) = bloquant ; 0 = non bloquant ; > 1 = delai
 * maximal en millisecondes. Retour : code de touche NEUTRE (0 = delai). */
int hal_evenement(int attendre);
int hal_temps(void);
int hal_veille(int ms);
int hal_donnee_taille(void);
int hal_donnee_lit(int index);                   /* octet, -1 hors bornes */
/* Zone contigue en lecture seule des donnees externes (0 si le backend n'en
 * expose pas) : evite une copie pour les formats binaires (externes_embarques). */
const char *hal_donnee_adresse(void);
int hal_sortie(int valeur);
int hal_erreur(int code);

/* ---- confort C (PAS appelables depuis Rose : > 3 arguments) ---- */
static inline int hal_paquet(int a, int b) { return a + 512 + b * 1024; }
static inline int hal_depaquette_a(int p) { return (p & 1023) - 512; }
static inline int hal_depaquette_b(int p) { return p >> 10; }

static inline int hal_rect(int x, int y, int largeur, int hauteur, int couleur) {
  return hal_rect3(hal_paquet(x, y), hal_paquet(largeur, hauteur), couleur);
}
static inline int hal_glyphe(int x, int y, int code, int fg, int bg) {
  return hal_glyphe3(hal_paquet(x, y), code, fg | (bg << 16));
}

int hal_texte(int x, int y, const char *s, int fg, int bg);

#endif /* ROSE_HAL_H */
