/* app_metadata.c -- metadonnees du paquet .nwa NumWorks de Rose Studio.
 *
 * `eadk_app_name` et `eadk_api_level` sont des exigences du FORMAT de l'app
 * externe NumWorks (sections lues par nwlink), pas du moteur ni de l'UI :
 * elles vivent donc ici, hors de ui6.c qui reste portable. A lier seulement
 * dans un .nwa (le backend EADK est calculatrice/hal_eadk.c).
 */
#include <stdint.h>

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Rose Studio";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;
