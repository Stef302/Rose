/* externes_embarques.h -- scripts .rose embarques dans le .nwa par le flasheur.
 *
 * Le flasheur Rose (docs/outils/flasher/) passe un fichier comme
 * « external data » de l'app : les octets sont en FLASH, exposes par l'EADK
 * en `eadk_external_data` / `eadk_external_data_size` (eadk.h).
 *
 * Deux formats (README du flasheur) :
 *  - un seul script : les octets bruts, sans en-tete ni terminateur ;
 *  - plusieurs scripts : le lot binaire « ROSEPK01 » petit-boutiste :
 *      offset 0   8  magie "ROSEPK01"
 *      offset 8   2  version (1)
 *      offset 10  2  nombre de scripts N
 *      offset 12  4  longueur totale du lot, magie de fin comprise
 *      offset 16  ... N entrees : u16 longueur du nom, u16 longueur de la
 *                     source, nom UTF-8 (sans NUL), source .rose UTF-8
 *      fin - 8    8  magie "ROSEPK01"
 * Aucune copie des sources : `emb_script` pointe DANS la flash.
 */
#ifndef EXTERNES_EMBARQUES_H
#define EXTERNES_EMBARQUES_H

#include <stddef.h>

/* nombre maximal de scripts listes (le flasheur n'en produit pas tant) */
#define EMB_MAX 16

typedef struct {
  const char *nom;      /* nom du script, dans le lot (PAS de NUL final) */
  int nom_len;
  const char *src;      /* source .rose UTF-8, dans la flash */
  int src_len;
} emb_script;

/* Lit eadk_external_data / eadk_external_data_size et remplit `out`.
 * Rend :
 *   0  aucune donnee externe (pointeur nul ou taille nulle) ;
 *   1  un seul script brut (out[0] = toutes les donnees, nom "script.rose") ;
 *   2  lot ROSEPK01 valide (out[0..*nb-1]) ;
 *   -1  commence comme un lot ROSEPK01 mais est invalide (magie, version,
 *       longueur totale ou entree hors bornes) : rien n'est expose (nb = 0).
 * *nb recoit le nombre d'entrees ecrites (<= max). */
int emb_charger(emb_script *out, int max, int *nb);

/* Copie le nom d'un script dans dst (max octets, NUL final compris) et rend
 * sa longueur copiee. Un nom trop long est tronque. */
int emb_nom_copie(const emb_script *s, char *dst, int max);

#endif
