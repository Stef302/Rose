# Rose Stockage — app de test du stockage inscriptible (N0120)

App `.nwa` de **test**, totalement séparée de Rose Studio / Mini Rose : aucun
fichier partagé avec elles. Elle sert à expérimenter, sur la N0120 (firmware
officiel 26.4.2), ce qu'une app externe **non privilégiée** peut réellement
écrire et retrouver après relance / extinction.

> ⚠️ **Risque documenté** : selon l'emplacement d'une écriture, la
> calculatrice peut être réinitialisée ou l'app corrompue. Les écritures de
> cette app ne visent QUE son propre secteur, ne font JAMAIS d'effacement, et
> vérifient l'appartenance de l'adresse avant de partir. La réinstallation
> restaure l'app. À tester en connaissance de cause.

## Ce que l'app affiche

- l'en-tête AppInfo retrouvé : base, `AppSize`, niveau d'API ;
- notre secteur (`base … base + N × 64 Kio`) et l'adresse du secteur
  « persisting bytes » du slot (affichée en gris, **jamais écrite**) ;
- les adresses cibles B et C et un **dump de 8 octets** avant toute écriture ;
- la valeur éditable (HAUT/BAS), les verdicts **Persiste / Perdu** par méthode ;
- le diagnostic D (niveau de privilège, sonde CRC32, sonde d'écriture
  longueur 0).

Touches : GAUCHE/DROITE choisit la méthode, HAUT/BAS change la valeur,
OK/EXE exécute, BACK quitte.

## Les méthodes

| Méthode | Cible | Question mesurée |
|---|---|---|
| **A RAM libre** | `_heap_start` (RAM, non zéroïsée par le crt0 EADK) | L'enregistrement survit-il à la sortie de l'app ? À l'extinction ? |
| **B zone de données** | réserve 0xFF du bloc `.rodata.stockage` compilé dans l'app, ou de la section de données externes si elle porte l'en-tête | Cette zone est-elle inscriptible à l'exécution par `svc #32` ? |
| **C svc secteur** | queue 0xFF de NOTRE dernier secteur, **après** `AppSize` | `svc #32` direct depuis une app externe : accepté ou refusé ? |
| **D diagnostic** | aucune écriture réelle | `svc #0` (privilège), `svc #16` (CRC32), `svc #32` longueur 0 ; voie « persisting bytes » refusée explicitement |

Chaque méthode écrit des enregistrements de 20 octets dans 8 emplacements
0xFF (160 octets) : une écriture ne peut que passer des bits de 1 à 0, donc
elle **ajoute** à la suite, sans jamais effacer. Quand les 8 emplacements sont
pleins, l'app refuse : aucun effacement automatique.

Format d'un enregistrement (petit-boutiste) :

| Offset | Champ |
|---|---|
| 0 | magie `RSTK` (`0x5253544B`) |
| 4 | version (1) |
| 8 | valeur éditable |
| 12 | numéro de séquence |
| 16 | somme de contrôle `magie ^ version ^ valeur ^ seq ^ 0xA5A5A5A5` |

## Sécurité : comment l'adresse est prouvée « à nous »

1. On part d'une adresse de notre `.text` (`&rs_trouve_app`) et on balaie en
   arrière, de 4 en 4, jusqu'à trouver un en-tête AppInfo valide :
   magie `0xDEC0BEBA` au début **et** à l'offset 28, `AppSize` raisonnable,
   ancre contenue dans `[base, base+AppSize)`, nom NUL-terminé imprimable dans
   l'app.
2. L'AppInfo trouvée donne `base` et `taille`. Notre dernier secteur est
   `((base+taille-1) & ~0xFFFF) + 0x10000`.
3. Le slot est déduit de `base` (A : `0x90000000..0x90400000`, B :
   `0x90400000..0x90800000`) et le début du secteur des réglages vaut
   `slot + 4 Mio − 64 Kio` (A : `0x903F0000`, B : `0x907F0000`).
   Toute cible doit rester **avant** cette adresse.
4. Avant écriture : la cible doit être dans `[base, fin du dernier secteur]`,
   et ses 20 octets doivent être **tous 0xFF**. Sinon refus, rien n'est écrit.
5. Aucun appel à `svc #30` (effacer secteur) ni `svc #31` (effacement total)
   n'existe dans le code. Seul `svc #32` (écriture) est utilisé.

Conséquence : même si un calcul d'adresse était faux, on ne peut pas écraser
le noyau, le bootloader, les réglages ou une autre app : on refuserait
(adresse hors bornes) ou on n'écrirait que dans des octets 0xFF déjà libres.

## Adresses utilisées et pourquoi

| Symbole | Valeur / calcul | Pourquoi |
|---|---|---|
| `RS_FLASH_DEBUT` | `0x90000000` | origine de la flash externe QSPI (N0120) |
| `RS_SLOT_TAILLE` | `0x400000` | 4 Mio par slot firmware A/B |
| `RS_SECTEUR` | `0x10000` | unité de secteur des apps externes (`ExternalAppsSectorUnit`) |
| `rs_base` | mesuré à l'exécution | début de notre AppInfo, seul propriétaire de nos secteurs |
| `rs_sect_fin` | `((base+AppSize-1)&~0xFFFF)+0x10000` | borne dure de nos écritures |
| `rs_persist` | `slot+4 Mio−64 Kio` | début des réglages, affiché, jamais approché |
| `rs_cible_c` | `align32(base+AppSize)` | queue libre de notre secteur, après le code |
| `_heap_start` | symbole du script de link EADK | RAM de l'app non zéroïsée, non utilisée par malloc ici |

Le secteur « persisting bytes » contient le nom de l'appareil et les octets du
mode examen (voir `shared/ion/src/device/userland/drivers/persisting_bytes.h`
d'Epsilon) : c'est la seule autre zone persistante accessible au noyau, et
elle est **hors sujet** (l'écraser corromprait les réglages).

## Données embarquées

Au départ, la réserve est remplie de 0xFF et l'app affiche la zone choisie.
Deux variantes :

- **données internes** : le bloc `.rodata.stockage` est compilé dans l'app
  (toujours présent, aucun fichier à installer) ;
- **données externes** : si le fichier `donnees_stockage.bin` fourni est joint
  à l'installation (`--external-data`), l'app le reconnaît à son en-tête
  `ROSE-STOCKAGE-1` et utilise sa réserve (affiché `B@… ext`).

## Artefact livré

| Fichier | Taille | SHA-256 |
|---|---|---|
| `rose_stockage.nwa` | 16 244 o | `b433d04ececbaa4fc31c74e679ea8c8542e0fdb688dc251f214cc138a335ddde` |
| `donnees_stockage.bin` | 176 o | `03ce811276556454b2033b19a83ff196fbd8cb16df9f8cf827eb1df6c6f8cc6c` |

Validation `nwlink` 1.0.0 (mesurée) : `nwa-name` → « Rose Stockage »,
`nwa-bin` → 9 152 o, `nwa-elf` → OK.

Constats de build mesurés :

- une section `.noinit` personnalisée survit dans le `.nwa` mais **disparaît**
  au link final de nwlink (script de link EADK) : d'où la RAM persistante
  prise à `_heap_start`, que le crt0 ne zérofie pas ;
- l'adresse des données externes n'est **pas alignée** par nwlink (0x…1ef
  dans la vue locale, taille 176) : la réserve est donc alignée sur 4 à
  l'exécution ;
- `_heap_start` n'est pas aligné non plus (0x…125) : l'enregistrement RAM
  est posé à `align4(_heap_start)`.

## Construire

```sh
./construire.sh        # écrit rose_stockage.nwa dans ce dossier
```

La chaîne est celle du dépôt :

1. `fix25.elf rir rose_stockage.rose` ;
2. abaissement RIR → ARM concaténé (`emetteur_thumb_arm.rose`,
   `abaissement_rir_arm.rose`, `pilote_arm.rose` de `tests_hal/outils`) ;
3. `fix25.elf aot` sous
   `systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0` ;
4. `gen_s.py` → `llvm-mc` → objet Thumb ;
5. `clang` pour `stockage_runtime.c` (EADK) ;
6. `nwlink png-icon-o` pour l'icône 55×56 ;
7. `ld.lld -r` puis validation `nwlink nwa-name` / `nwa-bin` / `nwa-elf`.

Prérequis (outils de la machine, pas du dépôt) : `FIX` (défaut
`/tmp/opencode/fix25/opt.elf`), `NWL` (défaut
`/tmp/opencode/nwa/nwlink/bin/nwlink`), `EADK_INC` (défaut
`/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk`), clang, ld.lld,
llvm-mc, node, python3.

## Installer et tester sur la N0120

1. Installer via le flasheur (`docs/outils/flasher/`) ou
   `nwlink install-nwa rose_stockage.nwa` ; pour la variante externe, joindre
   `donnees_stockage.bin` comme données externes.
2. Lancer **Rose Stockage** depuis la grille.
3. Noter le dump et les adresses affichées (elles doivent être dans
   `0x90000000..0x90800000`, secteur persistant non inclus).
4. Méthode A : OK, puis BACK, relancer : le compteur de lancements doit
   s'incrémenter si la RAM survit. Éteindre, rallumer, relancer : verdict.
5. Méthode B : OK ; relancer l'app : `B donnees` doit afficher `Persiste`.
6. Méthode C : OK **deux fois** (double confirmation) ; relancer : `C svc`
   doit afficher `Persiste`, ou `Perdu` avec le message de refus si le noyau
   interdit l'écriture.
7. Méthode D : OK ; noter `clr`, `crc`, `svc32`.
8. Refaire un tour avec `donnees_stockage.bin` joint pour distinguer
   « zone interne » et « données externes ».

### Ce qu'il faut observer

| Observation | Interprétation |
|---|---|
| A s'incrémente après BACK puis relance | la RAM de l'app survit à la sortie de l'app |
| A repart à 1 après extinction | la RAM ne survit pas à l'extinction (attendu) |
| A s'incrémente après extinction | RAM conservée hors tension (surprenant, à noter) |
| B/C `Persiste` après relance | `svc #32` écrit vraiment notre flash depuis une app externe |
| B/C `Perdu` + « REFUSE par le noyau » | le noyau refuse l'écriture à l'app externe |
| `svc32=1` en D mais C `Perdu` | la sonde passe mais l'écriture réelle échoue : à creuser |
| dump non-0xFF avant écriture | l'app refuse (normal après plusieurs essais, ou réinstallation) |

## Limites connues

- Le cache de données du Cortex-M7 peut rendre une **relecture immédiate**
  trompeuse : le verdict officiel est celui de la **relance**, pas de la même
  session.
- La RAM de l'app (`_heap_start`) peut être réutilisée par Epsilon après la
  sortie de l'app : c'est justement ce que l'expérience A mesure.
- Aucune calculatrice n'est branchée à cet hôte : l'app est validée par
  `nwlink` (format) et par la chaîne AOT, pas exécutée ici.
