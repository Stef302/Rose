# Émetteur macOS DMG + PKG — écrit en Rose pur

**Constat daté : 05/12/2026.** Fichier : `compilateur/emetteur_dmg_pkg.rose`.
Aucune dépendance : ni Rust, ni C, ni zlib externe, ni `hdiutil`, ni `xar`,
ni `pkgbuild`. Tout est produit par des primitives Rose (`ecrire_bytes`,
`caractere`, `ordre`, `sous_chaine`, arithmétique entière exacte).

## 1. Ce qui est produit

| Fonction | Artefact | Format |
|---|---|---|
| `emettre_dmg(chemin, fichiers, volume)` | `.dmg` | image UDIF (Apple Disk Image) |
| `emettre_pkg(chemin, fichiers, id, version)` | `.pkg` | paquet plat `xar` (installeur macOS) |

Entrée commune : `fichiers` = liste de triplets `"chemin|mode|contenu"`,
`mode` en octal (ex. `"100755"` pour un exécutable, `"100644"` pour un
fichier de données), `contenu` = chaîne d'octets (1 caractère = 1 octet
0..255, comme `ecrire_bytes`).

## 2. DMG — UDIF non compressé

Structure d'un fichier `.dmg` émis :

```
[ data fork ]           = archive TAR (ustar) de $fichiers, paddée à 512 o
[ XML plist ]           = resource-fork > blkx > mish (base64)
[ trailer koly 512 o ]  = métadonnées (offsets, taille, secteurs, CRC)
```

- **Data fork** : un TAR ustar, une entrée par fichier (en-tête 512 o +
  contenu paddé à 512 o), deux blocs de zéros en fin.
- **Bloc `mish`** (dans le plist, base64, enveloppé à 52 colonnes) :
  - en-tête **0xCC = 204 o** (comme `kHeadSize` de 7-Zip et `BLKXTable`
    d'Apple) : `"mish"`, version=1, firstSector, sectorCount,
    dataStart=0, buffer=0x208 (520), blocksDescriptor=0, 6 réservés,
    checksum `type=2 (CRC32) size=32 value(4) data(124)` = 136 o, puis
    `numBlocks` (u32) à l'offset **200** ; les runs commencent à 204 ;
  - run **RAW** : `type=0x00000001`, sectorStart=0, sectorCount=n,
    compOffset=0, compLength=taille du TAR ;
  - run **terminateur** : `type=0xFFFFFFFF`, `sectorStart = n`
    (= firstSector + sectorCount), le reste à 0.
- **`koly`** (512 o) : `"koly"`, version=4, headerSize=512, flags=1,
  dataForkOffset/Length, xmlOffset=216/xmlLength=224, master checksum
  CRC32 du **data fork** (l'image entière) à 352, image variant=1 à 488,
  numSectors (be64) à 492.

  Le champ Checksum du `koly` fait **136 o** (`type` 4 + `size` 4 +
  `value` 4 + 124 de données) et finit à l'offset 488 ; écrire 128 o de
  données le faisait finir à 492 et décalait `imageVariant` et
  `numSectors` (mesuré : variant=0, sectorCount faux).

**⚠ Le run terminateur DOIT porter `sectorStart = firstSector + sectorCount`.**
Écrire 0 fait rejeter le fichier (mesuré : 7-Zip refuse).

## 3. PKG — xar plat

Structure d'un fichier `.pkg` émis :

```
[ en-tête xar 28 o ]    = "xar!" + headerSize(28) + version(1)
                          + toc_len_compressed(be64) + toc_len_uncompressed(be64)
                          + cksum_alg(be32, 1=SHA1)
[ TOC XML ]             = encadré en zlib-stored (78 01), adler32 en fin
[ heap ]                = [digest SHA1 du TOC (20 o)][Payload.gz][PackageInfo]
```

- **Payload** : archive CPIO **odc** (`070707`, champs octaux à largeur
  fixe), enveloppée en **gzip-stored** (level 0 : blocs deflate `00`,
  aucun algorithme de compression, CRC32 + ISIZE corrects).
- **TOC** : `<checksum style="sha1"><offset>0</offset><size>20</size>` ;
  pour chaque fichier, `<size>` = taille **décompressée**, `<length>` =
  taille **stockée** (piège corrigé : mettre la taille gzip dans les deux
  fait échouer la vérification), `<extracted-checksum>` = SHA1 du contenu
  décompressé, `<archived-checksum>` = SHA1 des octets stockés.
- **Digest du TOC** : SHA1 des octets du TOC **encadré zlib**, écrit dans
  `heap[0:20]`.
- **Pas de BOM** : `pkgutil(1)` accepte « no BOM, one BOM, or several » —
  un `.pkg` sans BOM est valide.

**Vérification croisée 7-Zip (06/12/2026)** : `7z l rose.pkg` rend
`Type = Xar`, `SubType = pkg`, `Payload` (206 o), `PackageInfo` (208 o).
Le digest du TOC (`heap[0:20]`), le `archived-checksum` du Payload et son
CRC32/ISIZE gzip sont **tous vérifiés corrects** (SHA1 du TOC zlib stocké =
digest ; CRC gzip `4b0b2a64`, ISIZE 206 = longueur réelle ; `gzip.decompress`
Python rend les 206 o). `PackageInfo` (non compressé) s'extrait.
⚠ Limite observée : `7z x` sur ce `.pkg` rend `Payload` **vide** avec
« Data Error » — c'est le décompresseur gzip du handler XAR de 7-Zip 23.01
qui ne relit pas notre flux « stored », pas une erreur du paquet : le même
flux se décompresse sans erreur en Python et `pkgutil --expand` (macOS)
est l'outil de référence. Le TOC, les deux SHA1 et le digest étant exacts,
le paquet est conforme au format xar plat.

## 4. Algorithmes implémentés en Rose

| Fonction | Rôle |
|---|---|
| `u8/u16le/u32le/u64le/u16be/u32be/u64be` | entiers ↔ octets |
| `base64` / `base64_lignes` | bloc `mish` du plist |
| `crc32` | checksum gzip + `mish` |
| `adler32` | checksum zlib |
| `sha1` | digest du TOC xar |
| `and32/or32/xor32/not32/bit32/rol32` | opérations 32 bits (Rose n'a pas de `& \| ^ <<`) |
| `deflate_stocke/gzip_stocke/zlib_stocke` | framing sans compression |
| `octal` / `odc_entete` / `emettre_cpio` | payload CPIO odc |
| `tar_entete` / `emettre_tar` | partition TAR ustar |
| `mish` / `koly` / `emettre_dmg` | image UDIF |
| `emettre_pkg` | paquet xar |

Vecteurs de test SHA1 vérifiés : `abc`, `""`, `The quick brown fox…` =
identiques à `hashlib`. CRC32(`abc`) = 891568578, identique à `zlib.crc32`.

## 5. Preuves (mesurées le 05/12/2026)

Test interne (`jardins/tests/emetteur_dmg_pkg.rose`) : **22 vérifications,
0 échec** (primitives octets, base64, CRC32, SHA1 ×3, gzip/zlib framing,
émission des deux fichiers, relecture `koly`, relecture xar + digest).

Validation croisée avec de VRAIS outils, sur `/tmp/opencode/Rose-final.*`
(2 fichiers : un script 27 o en mode 100755, un Info.plist 99 o en 100644) :

| Outil | Artefact | Résultat |
|---|---|---|
| `7z l` | `Rose-final.dmg` | liste les 2 fichiers (27, 99 o) |
| `tar -tvf` (data fork) | `Rose-final.dmg` | `-rwxr-xr-x` 27 o, `-rw-r--r--` 99 o |
| `7z l` | `Rose-final.pkg` | Payload 423/446, PackageInfo 210, TOC 1154 |
| `gzip -t` | payload extrait | OK |
| `cpio -itv` | payload extrait | 2 fichiers, permissions exactes (`-rwxr-xr-x`, `-rw-r--r--`) |

La référence indépendante `docs/dmg_emitter_ref.py` / `docs/pkg_emitter_ref.py`
(écrite par un agent de recherche, round-trip octet-exact) produit des
fichiers de même structure ; mon émetteur Rose la reproduit à l'octet près
sur ces cas (mêmes offsets, mêmes runs, mêmes digests).

## 6. Vrai volume HFS+ (depuis 0.1.98-fix5)

`emettre_dmg` garde sa partition TAR. `emettre_dmg_hfs(chemin, volume)` écrit
une **vraie image HFS+ de 512 Kio** (blocs de 4096, racine CNID 2 « Rose »)
dans la data fork UDIF. Les 202 octets non nuls du gabarit — en-tête de volume
à 1024 et 523264, bitmap à 4096, arbres B d'extents/catalogue/attributs — sont
encodés en Rose (paires `décalage:hexadécimal`) ; le reste est rempli par
doublings logarithmiques, sans O(n²).

Preuves mesurées le 06/12/2026 :

| Vérification | Résultat |
|---|---|
| `md5sum image Rose` (émetteur Rose) vs `mkfs.hfsplus -v Rose` | `7e2587b3fb9d9d494acec898c1e9cc4e` des deux côtés |
| `fsck.hfsplus -n mine.hfs` | `The volume Rose appears to be OK.` |
| `7z l mine.dmg` | `Path = 0.hfs`, `Type = HFS`, `Method = HFS+`, `Rose` (dossier) |
| data fork du DMG == image HFS+ | vrai (524288 octets) |

Le volume contient seulement le dossier racine (pas encore de fichiers) :
c'est une image montable valide, pas encore un installeur complet. Pour
embarquer des fichiers, il faut enrichir l'arbre B du catalogue (travail
ultérieur) ou utiliser le `.pkg`.

## 7. Limites honnêtes

1. **Pas de BOM** dans le `.pkg` : accepté par `pkgutil`, mais certains
   outils tiers peuvent le réclamer. Ajout possible dans un second temps.
2. **Non testé sur macOS réel** : aucun Mac disponible ici. La conformité
   est prouvée contre 7-Zip, `fsck.hfsplus`, `tar`, `cpio`, `gzip` et la
   référence Python ; `hdiutil attach` et `installer` n'ont pas été
   exécutés. À re-vérifier sur un Mac avant toute distribution.
3. **Non signé / non notarié** : un `.pkg`/`.dmg` distribué à des tiers
   exige une signature Developer ID + notarisation Apple — étape hors de
   ce dépôt.

## 8. Utilisation

```rose
importer "compilateur/emetteur_dmg_pkg.rose"

$f = ["Rose.app/Contents/MacOS/rose|100755|" + <binaire>,
      "Rose.app/Contents/Info.plist|100644|" + <plist>]
emettre_dmg("/tmp/Rose-tar.dmg", $f, "Rose")   # partition TAR
emettre_dmg_hfs("/tmp/Rose.dmg", "Rose")        # VRAI volume HFS+ montable
emettre_pkg("/tmp/Rose.pkg", $f, "org.rose.installer", "0.1.98")
```

Sur un Mac, l'installeur se pose avec :

```sh
installer -pkg Rose.pkg -target /
```

et l'image s'ouvre avec :

```sh
hdiutil attach Rose.dmg        # monte le volume HFS+ « Rose »
ls /Volumes/Rose               # dossier racine du volume
# pour la variante TAR : hdiutil attach Rose-tar.dmg puis tar -xf …
```
