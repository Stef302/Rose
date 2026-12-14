# Flasheur Rose pour NumWorks

Page web (WebUSB) qui installe une application externe `.nwa` sur une
calculatrice NumWorks, sans serveur ni pilote : tout le travail se fait dans
le navigateur.

- Page : `index.html` (à ouvrir en HTTP/HTTPS, pas `file://`)
- JavaScript : `js/wasm-toolchain.js`, `js/nwa-linker.js`, `js/dfu.js`, `js/flasher.js`
- Binaires : `toolchain/` (binutils wasm + runtime EADK, licences dans
  `toolchain/LICENCES.md`)
- App proposée en un clic : `apps/rose-studio.nwa` (Rose Studio définitive,
  base V3+ reconstruite depuis `calculatrice/ui6_v3plus.c` avec la lecture des
  scripts embarqués et le redessin différentiel (méthode A), icône tuile noire,
  SHA-256 `046fc6e6…`)

## Ce que fait la page

0. propose un **catalogue** des apps Rose (Mini Rose = le moteur seul,
   Rose Studio = toute l'app autour : éditeur, menus, UI), avec icône,
   version, empreinte, taille, ajout à la file ou téléchargement direct ;
1. lit un ou **plusieurs** `.nwa` (ELF ARM relogeables) et affiche nom et icône
   de chacun dans la file d'installation ;
2. peut embarquer un **script `.rose`** (ou n'importe quel fichier) comme
   données externes de chaque app (voir ci-dessous) ;
3. se connecte à la calculatrice par WebUSB (calculatrice allumée, écran
   « CALCULATOR IS CONNECTED », produit USB `0x0483:0xA291` Epsilon ou
   `0x0483:0xA51A` Scandium ; le bootloader `0xDF11` est aussi accepté) ;
4. lit la carte mémoire DFU et les en-têtes de la calculatrice (modèle,
   firmware, région des apps externes, adresse de trampoline) ainsi que la
   **liste des apps déjà installées** (en-têtes d'app dans la zone externe) ;
5. lie les apps avec le runtime EADK et un script de link à la taille de la
   mémoire de l'appareil (`ld.wasm`), convertit en binaire plat
   (`objcopy.wasm`), aligne sur 64 Kio et ajoute le secteur de fin ;
6. efface les pages nécessaires (DFU), écrit l'image par blocs de 2048 octets
   puis redémarre la calculatrice. Le résultat de chaque app est affiché.

## Plusieurs apps, remplacement et suppression

- La file accepte plusieurs `.nwa` (sélection multiple, glisser-déposer,
  catalogue). Chaque app a son propre script `.rose` optionnel, édité quand
  elle est sélectionnée dans la file.
- Chaque app est liée **indépendamment** avec la même base RAM (aucune
  accumulation d'une app à l'autre) ; si une app dépasse la RAM réservée aux
  apps externes, l'erreur le dit clairement au lieu de l'erreur brute de `ld`.
- L'installation écrit les apps à la suite dans la zone externe, dans l'ordre
  de la file. Comme `nwlink install-nwa a.nwa b.nwa`, elle **remplace** les
  apps installées : l'image commence à `externalAppsFlashStart` et un secteur
  `0xFF` marque la fin.
- Après connexion, la page lit et liste les apps déjà installées (nom, taille,
  adresse) et permet de **tout supprimer** (effacement des pages utilisées +
  secteur vide). Le récapitulatif avant installation indique ce qui sera
  remplacé, et le résultat donne l'adresse et la taille de chaque app écrite.

## Catalogue

Les entrées sont dans `js/catalogue.js` : `CATALOGUE` (Rose Studio, la
version définitive ci-dessus : base V3+, icône tuile noire, lecture des
scripts embarqués). Chaque entrée porte nom, surtitre, description, fichier
`.nwa`, version Rose et SHA-256. La page charge chaque `.nwa` pour
afficher son icône réelle et sa taille. Les versions affichées sont la version
Rose du site (`docs/telechargements/VERSION`) et les 8 premiers caractères du
SHA-256 et taille ; les tests Node vérifient que fichiers, noms et empreintes
correspondent.

Pour publier un nouveau build, une seule commande suffit :

```sh
scripts/sync_catalogue_flasher.sh            # apps/rose-studio.nwa par défaut
scripts/sync_catalogue_flasher.sh autre/app.nwa
```

Le script lit le nom d'application dans l'ELF du `.nwa`, la version dans
`docs/telechargements/VERSION`, calcule le SHA-256 et la taille, puis réécrit
le bloc balisé `CATALOGUE:DEBUT` / `CATALOGUE:FIN` de `js/catalogue.js`. Il est
idempotent : sans nouveau build, il ne change rien.

## Embarquer un script `.rose`

Le flasheur accepte un fichier `.rose` (ou du texte collé dans l'éditeur) et le
passe à la liaison comme `--external-data` de `nwlink` :

- **Format** : les octets bruts du fichier, **sans en-tête, sans magic, sans
  terminateur NUL**. Un `.rose` UTF-8 est donc embarqué tel quel ; si l'app
  veut une chaîne C, c'est à elle d'ajouter ou d'exiger son NUL et de borner
  avec la taille.
- **Où** : section ELF `.rodata.eadk_external_data` (objcopy la renomme depuis
  `.data`, attributs `alloc,load,readonly,data,contents`), donc en **flash**,
  liée dans l'image de l'app. Les symboles fournis au lieur sont
  `_eadk_external_data_start` et `_eadk_external_data_size`.
- **Comment l'app les lit** : l'API EADK les expose dans `eadk.h` :

  ```c
  extern const char* eadk_external_data;
  extern size_t eadk_external_data_size;
  ```

  `eadk.o` (`platform.c`) initialise `eadk_external_data` avec l'adresse de
  `_eadk_external_data_start` et `eadk_external_data_size` avec la valeur de
  `_eadk_external_data_size`. Côté app :

  ```c
  #include <eadk.h>
  for (size_t i = 0; i < eadk_external_data_size; i++) {
    char c = eadk_external_data[i];
  }
  ```

- Si l'app ne référence pas ces symboles, `ld --gc-sections` élimine la
  section : les données ne sont **pas** installées. La page le détecte
  (`contientDonnees`) et refuse l'installation plutôt que de laisser croire
  que le script est embarqué.
- **Aucun script n'est obligatoire** : si l'app référence l'API et que rien
  n'est joint, le lieur fournit automatiquement un lot `ROSEPK01` v1 vide
  (24 octets, 0 script). La liaison réussit et l'app n'affiche aucune entrée
  Scripts.
- **Rose Studio lit les données externes** : `externes_embarques.c` (dans
  `calculatrice/`) lit `eadk_external_data` / `eadk_external_data_size` au
  démarrage, détecte le lot `ROSEPK01` (ou un script unique brut), et ajoute
  une entrée **Scripts** au menu quand des données sont présentes. La liste
  affiche nom et taille ; OK ouvre le script dans l'éditeur en **lecture
  seule** (la copie vit en RAM, la flash n'est jamais réécrite). Sans donnée
  externe, l'app est inchangée (même menu, mêmes captures).
  Le flasheur fournit automatiquement ce minimum, donc aucun script n'est
  requis pour installer Rose Studio.
- Parcours : bouton stylé AJOUTER UN SCRIPT .ROSE (sélecteur natif masqué),
  un ou plusieurs fichiers, liste des scripts, éditeur, EMBARQUER / EXPORTER
  / RETIRER.

## Lot multi-scripts (`ROSEPK01`)

Avec plusieurs scripts, le flasheur ne concatène pas du texte au hasard : il
produit un petit conteneur binaire, `ROSEPK01`, fait pour être parsé en C sur
la calculatrice (petit-boutiste) :

| Offset | Taille | Champ |
|---|---|---|
| 0 | 8 | magie `ROSEPK01` |
| 8 | 2 | version (1) |
| 10 | 2 | nombre de scripts `N` |
| 12 | 4 | longueur totale du lot, magie de fin comprise |
| 16 | … | `N` entrées (voir ci-dessous) |
| fin-8 | 8 | magie `ROSEPK01` |

Chaque entrée :

| Taille | Champ |
|---|---|
| 2 | longueur du nom |
| 2 | longueur de la source |
| n | nom UTF-8, sans NUL |
| s | source `.rose` UTF-8 |

Avec un seul script, les données restent **brutes** (pas de conteneur) ; avec
plusieurs, c'est le lot. Côté app, la lecture est simple :

```c
#include <eadk.h>

static const char* p = 0;
static size_t n = 0;

static uint16_t u16(const char* p) {
  return (uint8_t)p[0] | ((uint16_t)(uint8_t)p[1] << 8);
}
static uint32_t u32(const char* p) {
  return (uint32_t)u16(p) | ((uint32_t)u16(p + 2) << 16);
}
static bool est_lot(void) {
  p = eadk_external_data; n = eadk_external_data_size;
  return n >= 24 && !memcmp(p, "ROSEPK01", 8)
      && !memcmp(p + n - 8, "ROSEPK01", 8)
      && u16(p + 8) == 1 && u32(p + 12) == n;
}
/* Parcourt le lot : nom = p+16, source = nom + nomLen, taille = srcLen. */
```

L'app peut alors :

1. **lister** les scripts en parcourant les entrées (afficher chaque nom dans
   une liste défilante) ;
2. **ouvrir en lecture seule** la source choisie dans son éditeur : le texte
   affiché est une vue du lot en flash, jamais réécrit ;
3. si l'utilisateur modifie le texte, garder la copie en **RAM** (elle est
   perdue à la sortie) et afficher clairement « non enregistrable ».

C'est exactement la limite décrite ci-dessous : la flash ne peut être écrite
que par le flasheur à l'installation.

## WebUSB : état de la calculatrice, permissions et erreurs

**État attendu de la calculatrice**

- Cas normal : calculatrice allumée, écran **« CALCULATOR IS CONNECTED »**.
  Le firmware expose alors un produit USB `0x0483:0xA291` (Epsilon) ou
  `0x0483:0xA51A` (Scandium) avec une interface DFU (`0xFE/1/1` ou `2`).
  C'est l'état utilisé par `nwlink install-nwa`.
- Mode DFU : reset + touche 6, produit `0x0483:0xDF11`, nom USB
  « STM32 BOOTLOADER ». Le flasheur l'accepte aussi, mais la détection du
  modèle retombe alors sur la carte mémoire (et non sur `bcdDevice`) : c'est
  un mode de secours, pas le cas conseillé.

**Permissions**

- WebUSB exige un **contexte sécurisé** : HTTPS, ou `http://localhost`.
  Une adresse `http://192.168…:PORT` ou `http://100.x:PORT` n'en est pas un :
  `navigator.usb` y est `undefined` (la page le dit explicitement).
- En iframe, il faut `allow="usb"` ; une entête `Permissions-Policy: usb=()`
  bloque aussi l'accès.
- Aucun pilote ni règle udev n'est nécessaire pour Chrome/Edge/Opera : c'est
  le navigateur qui gère la permission. En revanche, un autre programme qui
  tient l'interface (my.numworks.com, NumWorks Workshop, autre onglet,
  machine virtuelle) provoque un `NetworkError` au `claimInterface`.
- Sur Linux, Chrome détache lui-même les drivers noyau courants ; certains
  appareils exotiques peuvent refuser.

**Erreurs affichées par la page** (le nom et le message réels du navigateur
sont conservés, avec un conseil) :

| Erreur | Cause typique |
|---|---|
| `SecurityError` | page non HTTPS/localhost, iframe sans `allow="usb"`, `Permissions-Policy`, ou interface protégée par le navigateur |
| `NetworkError` | appareil débranché/occupé, transfert refusé par le firmware |
| `NotFoundError` | appareil retiré ou permission expirée |
| `InvalidStateError` | appareil déjà utilisé par un autre onglet/programme, ou sélection annulée |
| `NotAllowedError` | permission refusée dans la fenêtre |
| `NotSupportedError` | navigateur sans WebUSB |

**Démarche de connexion** : ouverture, `selectConfiguration` seulement si
l'appareil n'est pas déjà configuré (sinon `InvalidStateError`), puis essai de
**toutes** les interfaces/alternates exposées (classe DFU d'abord, protocole 2
avant 1) avec `claimInterface` et `selectAlternateInterface` pour chacune.

Le critère de sélection n'est plus « contient la flash interne » :

- chaque carte mémoire DfuSe est comparée aux fenêtres de flash du modèle
  (interne `0x08000000…` **et** externe QSPI/OctoSPI `0x90000000…`) ;
- sur les interfaces qui recouvrent une flash, les en-têtes de la calculatrice
  sont lus et la **zone réelle des apps externes** (champs
  `externalAppsFlashStart/End` de l'en-tête userland) est vérifiée : elle doit
  être entièrement couverte par les segments DFU. L'interface qui la couvre
  est prioritaire, sinon la plus grande surface de flash ;
- sur N0120, les apps externes vivent dans la flash **externe** (OctoSPI autour
  de `0x90000000`, secteurs de persistance vers `0x903f0000`/`0x907f0000`) :
  la flash interne `0x08000000` peut être absente de la carte mémoire DFU, ce
  qui faisait échouer l'ancien filtre.

Toutes les adresses/tailles de segments sont journalisées dans la page
(`· interface 0 alt 0 … : segments 0x90000000 + 0x003f0000 (…), … ;
recouvrement flash … octet(s).`), ainsi que chaque échec
(`· interface … : ÉCHEC NetworkError …`). L'écriture utilise ensuite la zone
lue dans l'en-tête (`externalAppsFlashStart`), pas une adresse en dur.

**Mesures du firmware 26.4.2 (N0120, `.dfu` officiel `stable.dfu`)** :

| Élément | Adresse / valeur |
|---|---|
| Slot A (firmware) | `0x90000000` (en-tête noyau à `+0x8`) |
| En-tête userland slot A | `0x90020000` (magie `FEEDC0DE`) |
| En-tête userland slot B | `0x90420000` |
| Zone apps externes A | `0x90180000 → 0x903f0000` |
| Zone apps externes B | `0x90580000 → 0x907f0000` |
| Zone apps RAM A | `0x240118a4 → 0x24037000` |
| Nom de l'appareil | `0x903f0000` (secteurs de persistance `0x903f0000`/`0x907f0000`) |
| Trampoline A | `0x90020038` (en-tête + 56) |
| Carte mémoire DFU (alt 0) | `0x90030000 + 0x3d0000` (slot A) puis `0x90400000 + 0x400000` (slot B) |
| Carte mémoire DFU (alt 1) | `0x24000000 + 0x37000` (RAM) |
| Slot info en RAM | magie `BADBEEEF` (`0xEFEEDBBA`, cf. `shared/ion/src/device/shared/drivers/usb.h`) + adresses noyau/userland |

L'en-tête userland (`0x90020000`) est **hors** de la fenêtre DFU exposée
(`0x90030000…`) : le flasheur le lit d'abord par le slot info en RAM, puis, si
le firmware refuse cette lecture, tente les adresses canoniques
(base de slot + 64 Kio ou + 128 Kio). Si tout échoue, un message demande un
DUMP.

**DUMP MÉMOIRE** : bouton sur la page une fois la calculatrice connectée. Il
lit 128 octets au début de chaque segment DFU, 64 octets en RAM (slot info) et
64 octets aux adresses canoniques `0x90000000`, `0x90020000`, `0x90420000`
(hors carte : cela dit si le firmware accepte ces lectures). Le résultat
hexadécimal est affiché et copiable : c'est ce texte qu'il faut renvoyer en
cas d'échec.


## Peut-on enregistrer un `.rose` depuis l'app ? Non.

Ce qui suit est vérifié dans les sources officielles présentes localement
(`/tmp/opencode/nwa/epsilon`, commit `ea4d93b`) :

1. **Aucune API de stockage.** `eadk/eadk.h` n'expose que : clavier et
   événements, rétroéclairage, batterie, affichage, temps, USB *branché*
   (`eadk_usb_is_plugged`), aléatoire et données externes. Aucune fonction de
   fichier, de lecture/écriture persistante ou de flash.
2. **Les données externes sont en lecture seule.** Elles sont déclarées
   `extern const char* eadk_external_data` et vivent dans
   `.rodata.eadk_external_data`, liée dans la région FLASH du script de link.
3. **La libc de l'app n'a pas de fichiers.** `eadk/src/platform.c` :
   `_open` renvoie `-1`, `_read` renvoie `0`, `_close` renvoie `-1`, seul
   `_write` écrit vers l'écran.
4. **L'app est non privilégiée.** Elle tourne en userland Epsilon ; les
   svcalls d'écriture flash du noyau (`SVC_FLASH_WRITE_MEMORY_WITH_INTERRUPTIONS`,
   etc.) ne font pas partie de l'ABI EADK. Le seul stockage inscriptible
   de l'app est la RAM (`.data`/`.bss`/tas), perdue à la sortie de l'app.

**Alternatives retenues** (identiques pour toutes les apps externes) : le
script s'embarque **à l'installation** depuis cette page (ci-dessus) et peut
être **exporté** à tout moment depuis l'éditeur (bouton EXPORTER). Une édition
dans l'app ne peut être conservée qu'en RAM, donc perdue à la sortie : il faut
la recopier / la réinstaller depuis le navigateur.

À noter : l'application Python officielle de NumWorks n'est pas une app
externe, c'est une app **interne** du firmware qui a un accès privilégié au
stockage de l'OS. Une app externe n'a que l'API EADK (ci-dessus), on ne peut
donc pas l'imiter.

### Fiche produit et captures

La fiche Rose Studio affiche un carrousel de captures réelles (menu, éditeur +
console, palette de symboles, exemples) rendues dans un cadre de calculatrice
NumWorks : flèches, indicateurs de position, clavier (←/→) et visionneuse
plein écran (clic sur l'écran, Échap pour fermer).

Les images `captures/*.png` (320×240) sont rejouées depuis les traces qemu
`calculatrice/clavier_qemu/captures_ui/*.txt` (lignes R/S/E = rectangles,
chaînes, événements) avec :

```sh
python3 scripts/rendre_captures_flasher.py
```

La police de la calculatrice est approchée par DejaVu Sans Mono ; les traces
étant la suite exacte des appels d'affichage, l'agencement et les couleurs sont
fidèles.

## Tester en ligne : émulateur Thumb dans le navigateur

Chaque app du catalogue a un bouton **TESTER EN LIGNE** (dans la carte et dans
la fiche) qui ouvre l'application dans un émulateur, sans calculatrice :
l'écran 320×240 s'affiche sur un canvas, un clavier à l'écran et le clavier
physique (flèches, Entrée = OK, Ctrl+Entrée = EXE, Échap = BACK) envoient les
événements. Rien n'est installé, rien n'est envoyé à un serveur.

- `js/emulateur.js` : interpréteur ARMv7-M Thumb (Cortex-M7) en JavaScript,
  écrit pour ce projet. Mémoire plate à régions, registres et drapeaux APSR,
  blocs IT, et tout le sous-ensemble d'encodages réellement émis par le
  compilateur Rose (validé instruction par instruction contre qemu-arm).
  Une instruction non couverte lève une erreur explicite (adresse + demi-mots),
  jamais un faux résultat.
- `js/eadk-sim.js` : l'EADK NumWorks simulée (svc #20 rectangle uniforme,
  #23 événements, #18 `draw_string` par la table trampoline userland,
  #48/#49 temps, #45 aléatoire, luminosité sans effet) et l'écran RGB565.
- `js/emulateur-ui.js` : la fenêtre (canvas, clavier, boucle par tranches), qui
  suspend l'exécution quand l'app attend un événement.

L'app est liée à la volée avec `ld.wasm` comme pour l'installation : c'est le
même `.nwa`, à la même adresse (`0x90000000`), avec la trampoline à
`0x90020038` (celle de l'en-tête userland) et une pile de 32 Kio. Ce n'est pas
une copie du firmware : seuls les services EADK que l'app appelle sont émulés.

### Pourquoi un interpréteur écrit ici ?

Des briques existent pour émuler de l'ARM dans un navigateur (relevées par
l'API GitHub du dépôt, la recherche web n'étant pas disponible) :

- Unicorn (moteur de QEMU) compilé en WebAssembly :
  <https://github.com/petabyt/unicorn-wasm>,
  <https://github.com/elliott-wen/unicorn.wasm> ;
- QEMU en WebAssembly (invité Linux complet) :
  <https://github.com/ktock/qemu-wasm-demo> ;
- interpréteurs Thumb en JavaScript/TypeScript :
  <https://github.com/DirtyHairy/thumbulator.ts>,
  <https://github.com/kaylee-kerin/handyarm>,
  <https://github.com/xobs/jsthumb>.

Aucun ne fournit l'EADK NumWorks : il faudrait de toute façon simuler les
`svc`, la trampoline userland et l'écran. Unicorn-WASM est un gros binaire
opaque (licence GPL) dont l'API JS n'est pas documentée ici, qemu-wasm vise un
invité Linux complet (des dizaines de Mo), et les interpréteurs Thumb existants
sont orientés microcontrôleur/console sans le modèle d'événements EADK.
L'interpréteur de ce dépôt est donc écrit ici : petit, lisible, sans
dépendance, et son exactitude est prouvée par comparaison à `qemu-arm`
(trace identique octet pour octet sur de longs scénarios, cf.
`tests_emulateur/`).

## Tests sans appareil

```sh
node scripts/tester_flasher.js            # flasheur (DFU, lieur, catalogue…)
node scripts/tester_emulateur_flasher.js  # émulateur Thumb (instructions, app, qemu)
```

L'émulateur a ses propres tests (voir `tests_emulateur/README.md`) :

- des séquences machine courtes vérifient les familles d'encodage réellement
  émises (drapeaux, retenue, débordement, blocs IT, multiplications,
  décalages, double mot, table de saut, BL/BX, svc, garde de pile) ;
- le `.nwa` du catalogue est lié comme dans la page puis exécuté : le menu et
  l'éditeur doivent dessiner les bons rectangles, les bons textes (par la
  trampoline) et les bons pixels du framebuffer (captures PNG régénérées) ;
- **parité qemu** : le vrai `.nwa` lié à une EADK simulée
  (`tests_emulateur/rose-studio-banc.elf`) produit exactement la trace de
  `reference.txt` (R/S/E), scénario complet menu → éditeur → exemples →
  console.

Les tests vérifient :

- les trames DFU (`[0x21, adresse LE32]`, `[0x41, adresse LE32]`) ;
- l'analyse de la carte mémoire DfuSe, du slot info et de l'en-tête userland ;
- la lecture du nom et de l'icône NWI d'un `.nwa` ;
- l'embarquement d'un script `.rose` : détection de `eadk_external_data`,
  refus du lien sans données, présence effective des octets dans le binaire lié
  (test synthétique : le symbole `_userland_trampoline_address` d'une copie
  mémoire de Mini Rose est renommé) ;
- le lot multi-scripts `ROSEPK01` : aller-retour, UTF-8, magies, longueur en
  tête, rejet d'un script brut, d'un lot tronqué ou d'une magie abîmée ;
- le diagnostic WebUSB : conservation du nom et du message d'erreur, conseils
  par type d'erreur, énumération des interfaces (DFU d'abord, protocole 2
  avant 1), descripteur fonctionnel DFU (`wTransferSize`, `bcdDFUVersion`) ;
- un **appareil WebUSB simulé** avec la carte mémoire réelle de la N0120
  (QSPI sur alt 0, RAM sur alt 1, aucune flash interne) : l'interface QSPI est
  choisie, y compris quand elle est sur alt 1 ; échec explicite sans flash ;
- les **en-têtes réels 26.4.2** extraits du `.dfu` (slot info `BADBEEEF`,
  userland `0x90020000`) : version `26.4.2`, zone apps `0x90180000→0x903f0000`,
  RAM `0x240118a4→0x24037000`, trampoline `0x90020038`, zone couverte par le
  segment QSPI ;
- le dump hexadécimal (adresses, ASCII, découpage en lignes) ;
- la **parité du lieur** avec `nwlink nwa-bin` : les empreintes SHA-256 de
  sorties de référence sont figées pour deux layouts mémoire différents ;
- la construction de l'image de la zone apps externes (concaténation,
  remplissage 0xFF, secteur de fin, SHA-256 pour deux apps) ;
- le multi-apps : placements rapportés (nom, adresse, taille arrondie) et
  **aller-retour** image écrite → `listerAppsInstallees` (noms, tailles
  d'en-tête, adresses), région vide et taille aberrante ignorée ;
- le catalogue : au moins deux entrées, fichiers présents, nom lu dans le
  `.nwa` = nom du catalogue, SHA-256 et version Rose conformes au site ;
- la planification des pages à effacer ;
- la détection du modèle.

La page a aussi été chargée dans un vrai navigateur (Brave, CDP) : la liaison
de Mini Rose s'exécute en `6.9 Kio de code, 64.0 Kio sur la flash` sans erreur.

## Ce qui exige l'appareil

- l'énumération WebUSB réelle et la sélection de l'interface DFU (le parcours
  des interfaces est testé sur des descripteurs simulés, pas sur la N0120) ;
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
