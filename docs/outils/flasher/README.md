# Flasheur Rose pour NumWorks

Page web (WebUSB) qui installe une application externe `.nwa` sur une
calculatrice NumWorks, sans serveur ni pilote : tout le travail se fait dans
le navigateur.

- Page : `index.html` (à ouvrir en HTTP/HTTPS, pas `file://`)
- JavaScript : `js/wasm-toolchain.js`, `js/nwa-linker.js`, `js/dfu.js`, `js/flasher.js`
- Binaires : `toolchain/` (binutils wasm + runtime EADK, licences dans
  `toolchain/LICENCES.md`)
- Apps proposées en un clic : `apps/mini-rose.nwa` (Mini Rose, version gardée,
  SHA-256 `8dd726f4…`) et `../../telechargements/Rose-Studio.nwa`

## Ce que fait la page

1. lit un `.nwa` (ELF ARM relogeable) et affiche son nom et son icône ;
2. se connecte à la calculatrice par WebUSB (calculatrice allumée, écran
   « CALCULATOR IS CONNECTED », produit USB `0x0483:0xA291` Epsilon ou
   `0x0483:0xA51A` Scandium ; le bootloader `0xDF11` est aussi accepté) ;
3. lit la carte mémoire DFU et les en-têtes de la calculatrice (modèle,
   firmware, région des apps externes, adresse de trampoline) ;
4. lie le `.nwa` avec le runtime EADK et un script de link à la taille de la
   mémoire de l'appareil (`ld.wasm`), convertit en binaire plat
   (`objcopy.wasm`), aligne sur 64 Kio et ajoute le secteur de fin ;
5. efface les pages nécessaires (DFU), écrit l'image par blocs de 2048 octets
   puis redémarre la calculatrice.

## Tests sans appareil

```sh
node scripts/tester_flasher.js
```

Les tests vérifient :

- les trames DFU (`[0x21, adresse LE32]`, `[0x41, adresse LE32]`) ;
- l'analyse de la carte mémoire DfuSe, du slot info et de l'en-tête userland ;
- la lecture du nom et de l'icône NWI d'un `.nwa` ;
- la **parité du lieur** avec `nwlink nwa-bin` : les empreintes SHA-256 de
  sorties de référence sont figées pour deux layouts mémoire différents ;
- la construction de l'image de la zone apps externes (concaténation,
  remplissage 0xFF, secteur de fin, SHA-256 pour deux apps) ;
- la planification des pages à effacer ;
- la détection du modèle.

La page a aussi été chargée dans un vrai navigateur (Brave, CDP) : la liaison
de Mini Rose s'exécute en `6.9 Kio de code, 64.0 Kio sur la flash` sans erreur.

## Ce qui exige l'appareil

- l'énumération WebUSB réelle et la sélection de l'interface DFU ;
- la lecture des en-têtes sur la calculatrice (adresses de la région apps) ;
- l'effacement et l'écriture de la flash, puis le redémarrage ;
- la vérification que l'app apparaît bien dans le menu d'accueil.

Aucune calculatrice n'étant branchée sur la machine de développement, ces
étapes sont implémentées d'après la documentation DFU STM32 (AN3156) et le
comportement de `nwlink install-nwa`, mais pas rejouées ici.

## Limites

- Chrome / Edge / Opera uniquement (WebUSB), page en HTTPS.
- Installation d'apps externes seulement : pas de flashage complet du
  firmware (pas d'image Rose, risque de brique, et N0120 n'est pas marqué
  comme flashable par le bootloader DFU).
- L'installation **remplace toutes les apps externes** déjà présentes.
- Sur N0120 (firmware 26.4.2), une app externe revient à l'accueil au
  rallumage et quitter l'app après un réveil remet la calculatrice à zéro :
  comportement général des apps externes, pas un bug de Mini Rose.

## Déploiement

Les fichiers sont statiques : publier `docs/` (GitHub Pages) suffit. La page
est servie à `/outils/flasher/`. Aucun traitement côté serveur.
