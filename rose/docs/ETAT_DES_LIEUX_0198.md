# État des lieux Rose 0.1.98 (08/12/2026)

Ce document répond à la question « où en est Rose par rapport aux grands
chantiers demandés ? ». Chaque ligne sépare ce qui est **mesuré** de ce qui
est **estimé**, et dit franchement ce qui n'est pas atteint.

## 1. Vue d'ensemble

| Chantier demandé | État | Preuve / mesure |
|---|---|---|
| Self-host complet (le moteur contient tout) | ✅ | l'engine assure lecture, vérification, compilation RIR, exécution, et expose `jit`, `aot`, `comp-nu`, `rvm`, `transpile js/py/c/wasm`, `wasm`, `reversible`/`inverser`/`renverser`, `formel` |
| Compilation rapide et peu de RAM | ⚠ partiel | 90 min → 37:48 mesuré ; pic 3 940 Mio sous garde ; L10 a donné ×2,8 sur banc d'accès |
| Objectif 10 s comme Zig | ❌ non atteint | 10 s = 229× le build actuel ; seul N2 incrémental le peut (voir STRATEGIE_INCREMENTALE.md) |
| 40 % de délocalisation en jardins | ⚠ 35,7 % / 30,0 % | DELOCALISATION_40.md (entrées / familles, comptage honnête) |
| Désinstaller les versions téléchargées | ✅ | `rose-setup --desinstaller`, testé en réel |
| Thèmes VSIX sans casser les autres langages | ✅ | thèmes partiels (tokenColors seuls), VSIX reconstruit et publié |
| Benchmark contre les autres langages | ✅ | AUTO_COMPILATION_COMPARATIF.md (chiffres sourcés par URL) |
| Émetteur DMG/PKG en Rose | ✅ avec réserve | PKG : payload réparé, fichiers listés par macOS ; DMG : CRC corrigé, montage macOS en re-vérification |
| Archive du Rust de référence | ✅ | archives 7z protégées par mot de passe, `archive/` |
| Éliminer les binaires obsolètes | ⚠ partiel | version unique 0.1.98 sur le site ; le WASM 8 Ko publié est un moteur RÉDUIT qui calcule faux (mesuré) |
| Skill à jour | ✅ | `rose-dev` zippé (34 Ko) dans la release |
| arm64 ET x86_64 | ⚠ partiel | arm64 : moteur complet publié ; x86_64 : `comp-print --target x86_64` en Rose (ELF x86-64 exécuté sous qemu), pas de moteur complet x86 |
| APP iOS / IPA | ⚠ | IPA non installable (signature Apple requise) ; le projet Xcode compile réellement via le workflow macOS ; app iPhone utilisable = PWA |
| Documenter les manques du langage | ✅ | MANQUES_LANGAGE_0198.md (+ manque trouvé de l'oracle : segfault `chaine()` d'un rationnel local) |
| Identité GitHub Stef302 | ✅ | `gh api user` = Stef302 sur chaque publication |
| Pas de JIT/LLVM/Cargo sur les pages | ⚠ | bannière/VSIX/site corrigés ; le WASM 962 Ko publié est un vieux moteur JIT (sa chaîne interne n'est plus affichée) |

## 2. Les corrections réelles de la période

- **CORR6** : collision nom global / paramètre (segfault).
- **CORR11** : `comp` tronquait les sources accentuées (longueur en points de code au lieu d'octets).
- **CORR12** : `div` entier rendait un rationnel dans une fonction typée (`7/2` au lieu de `3`) ; répare base64/crc32/sha1 de l'émetteur DMG.
- **L10** : accès chaîne sans copie (`vpay`) → ×2,8 vitesse et ×2 mémoire sur le banc d'accès.
- **L4** : cache RIR enfin activable pour les sources dont « importer » n'apparaît qu'en commentaire.
- **PKG** : `<size>`/`<length>` du TOC xar inversés (payload tronqué) puis padding cpio manquant.

## 3. Ce qui bloque les prochains gains (mesuré)

Toute opération élémentaire du self-host coûte ~2 Mo : une boucle de 1 000
itérations, 500 ajouts de liste ou 500 insertions de table touchent chacun
1 Go. Cause : valeurs sérialisées recopiées par opération + allocateur bump
sans libération + aucun GC câblé. Trois structures testées (lexeur par blocs,
troncature des cadres, cadre en table) : aucun gain. La sortie est une refonte
du modèle mémoire de l'interpréteur (voir REFONTE_MEMOIRE_DESIGN.md).

## 4. Réversibilité et calcul formel (la particularité de Rose)

Démontrés le 08/12 : `rose formel 'x^2 - 1'` → `-1 + x²` ; sur
`$x=10; $x=$x+5; $x=$x*2`, le mode `inverser` écrit les états
`initial`/`final`/`restaure` et l'état `restaure` est **identique à
`initial`** à l'octet près (aller-retour exact). C'est la capacité que les
autres langages n'ont pas.

## 5. Conclusion honnête

Rose est autonome (il se compile lui-même sans outil externe), sobre
(3,9 Go contre 8-130 Go pour les chaînes LLVM/Rust), exact en maths et
réversible. Il est lent en temps de compilation et son runtime est limité
par le modèle mémoire de l'interpréteur. Atteindre 10 s demande le cache
incrémental par fonction (N2) ; dépasser le mur mémoire demande la refonte
du cadre (chantier de semaines).
