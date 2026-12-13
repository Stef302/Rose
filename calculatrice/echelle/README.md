# Échelle de variantes Rose Studio

But : localiser l'étape qui réinitialise la calculatrice (N0120, firmware
officiel 26.4.2) en testant des variantes de l'app de moins en moins
dépouillées. Chaque variante est une app `.nwa` complète, installable,
portant son propre nom dans la grille d'apps.

Base : sources `calculatrice/` du commit `e64f448`. L'app actuelle
(`calculatrice/rose_studio7.nwa`, 80 632 o) est reproduite à l'octet près
depuis ces sources (sha256 `308e918a…87873`) : la chaîne de cette échelle
est donc exactement celle de l'app livrée, seule la découpe change.

## Les variantes

| Fichier | Nom dans la grille | Contenu |
|---|---|---|
| `rose_v0.nwa` | **Rose V0** | UI seule : menu, navigation, éditeur, affichage. Ni interpréteur ni graphique (externes neutres). |
| `rose_v1a.nwa` | **Rose V1a** | UI + interpréteur et runtimes **liés mais jamais exécutés** (`EXE` ne les appelle pas). Graphique absent. |
| `rose_v1.nwa` | **Rose V1** | UI + interpréteur qui exécute les scripts, graphique absent (`rg_*` neutres). |
| `rose_v2.nwa` | **Rose V2** | UI + interpréteur + graphique, mais seuls les 6 exemples texte sont au menu (dessin possible en tapant un script). |
| `rose_v3.nwa` | **Rose V3** | App complète actuelle (9 exemples, graphique réel). |

Toutes validées `nwlink` 1.0.0 : `nwa-name`, `nwa-bin` et `nwa-elf` OK.

## Identité et empreinte

Tailles en octets. `.text`/`.rodata`/`.data`/`.bss`/`.heap` sont les sections
de l'ELF rendu par `nwlink nwa-elf` (vue RAM par défaut 256 Kio ; sur
l'appareil, `install-nwa` relie avec la carte réelle, donc seul `.bss` compte
pour la mémoire occupée, `.heap` est l'espace restant indicatif).

| Variante | `.nwa` | `.bin` | `.text` | `.rodata` | `.data` | `.bss` | `.heap` restant |
|---|---|---|---|---|---|---|---|
| Rose V0 | 26 116 | 18 828 | 5 152 | 10 934 | 12 | 34 516 | 227 616 |
| Rose V1a | 79 892 | 52 952 | 39 276 | 10 934 | 12 | 80 828 | 181 304 |
| Rose V1 | 79 768 | 52 896 | 39 220 | 10 934 | 12 | 80 824 | 181 308 |
| Rose V2 | 79 440 | 52 560 | 39 760 | 10 059 | 12 | 80 860 | 181 272 |
| Rose V3 | 80 632 | 53 532 | 39 856 | 10 934 | 12 | 80 860 | 181 272 |

sha256 des `.nwa` (aussi dans `MANIFESTE.sha256`) :

| Variante | sha256 `.nwa` |
|---|---|
| Rose V0 | `e321003175afe80ee542f25e079d00d38239475a889b119eec75a6eabba8f00a` |
| Rose V1a | `2eb8d276f2aa23c7d0b3c0c1cc6b7bf2baf8c62581c2d325b0ddc9a378d7d7e1` |
| Rose V1 | `5f6e337f8596803f70221af56fa27062f6b71a4b66146903536c57db788640df` |
| Rose V2 | `26efbecaa7d4f05e31110b19fdcfacaad52cd3a74fde0ba1838c2312472e4d07` |
| Rose V3 | `ee56b1efcb92e3cf8c9d70eedb610a333b21084a2f14e131c92cd4b6a509e514` |

sha256 des `.bin` correspondants (pour recoupement, non livrés) :

| Variante | sha256 `.bin` |
|---|---|
| Rose V0 | `50e3c469c6943db7f5ba3538e6a7ea57f25507e4e882537b04f2574f88933a4e` |
| Rose V1a | `d7697b1e0ab74f5dd4d5198d7605b1120920c9839b0a72ee517139ec44056816` |
| Rose V1 | `4376fc15ca453687a0520f98a121decfb652965b3cdf56fd061bed29091b01f0` |
| Rose V2 | `fea9429a181f7f2d863c525689d7aa40a3d7d664f02630dc3e1bf95860d32d1c` |
| Rose V3 | `017f4a5b99480b00b735d7bf95ddbe1ae8c9c53a572d30ea3094dfa1316bf3ae` |

## Ce que chaque variante fait / ne fait pas

| Variante | Interpréteur | Graphique | Exemples au menu | `EXE` | Dessin |
|---|---|---|---|---|---|
| Rose V0 | absent | absent | 9 (chargés dans l'éditeur) | n'exécute rien, affiche `(aucune sortie)` | aucun |
| Rose V1a | lié, jamais appelé | absent | 9 | n'exécute rien | aucun |
| Rose V1 | exécute | absent (stubs) | 9 | exécute, affiche les résultats texte | aucun (les scripts de dessin tournent mais ne peignent rien) |
| Rose V2 | exécute | réel | 6 textes | exécute et dessine (script tapé) | oui, par script tapé |
| Rose V3 | exécute | réel | 9 | exécute et dessine | oui, par les exemples |

Mesuré sous qemu (EADK simulée, même harnais que `rose/docs/APP_CALCULATRICE.md`) :

- exemple `factorielle` puis `EXE` : `= 120` affiché en V1, V2, V3 ; rien en V0 et V1a ;
- exemple `maison` : 251 rectangles en V3 (214 de dessin + 37 d'UI) contre 37
  (UI seule) en V1 : l'interpréteur tourne mais le graphique est neutre ;
- script tapé `efface(2016)` puis `EXE` : écran plein lime en V2 et V3, rien en
  V1 (graphique absent) ;
- menu Exemples : 9 entrées en V0/V1a/V1/V3, 6 en V2.

## Marche à suivre

Installer **une seule** variante à la fois, puis la lancer depuis la grille :

```
nwlink install-nwa calculatrice/echelle/rose_v0.nwa    # ou dépose-le sur my.numworks.com
```

Ordre conseillé : **V0, V1a, V1, V2, V3**. Après chaque test, noter
« OK » ou « reset » (l'appareil redémarre, revient à l'accueil ou redemande
langue/région) et s'arrêter au premier reset : c'est l'étape coupable.

1. **V0** – ouvrir l'app, faire HAUT/BAS dans le menu, entrer dans
   Exemples, Aide, À propos, puis Éditeur → charger un exemple → `EXE`.
   Attendu : `(aucune sortie)`, aucun calcul.
   Un reset ici = défaut avant l'interpréteur : affichage/trampoline EADK,
   mémoire de l'UI, ou chargement de l'app (`.bss` 34,5 Kio).
2. **V1a** – mêmes gestes. Attendu : identique à V0.
   Un reset ici alors que V0 passe = mémoire/chargement (`.bss` 80,8 Kio,
   interpréteur et runtimes liés), pas l'exécution.
3. **V1** – Exemples → `factorielle` → OK → `EXE` ; puis `boucle`, `si / sinon`,
   `tant_que` ; puis `maison` (le script tourne, l'écran ne change pas).
   Attendu : `= 120`, puis `= 0`, `= 1`, `= 4`, `= 9`, `= 16` pour `boucle`.
   Un reset ici = exécution de l'interpréteur/runtimes (arène, pile, cadres).
4. **V2** – Exemples → `factorielle` → `EXE` ; puis Éditeur, taper
   `efface(2016)` (lettres en mode alpha) et `EXE`.
   Attendu : `= 120` puis écran plein lime.
   Un reset au script tapé = primitives graphiques (`rg_rect` → `svc #20`).
5. **V3** – Exemples → `maison`, `drapeau`, `fractale` → `EXE`.
   Attendu : les dessins s'affichent.
   Un reset ici mais pas en V2 = exemples de dessin / jardin embarqué
   exécutés en entier (récursion de `fractale`, boucles du cercle).

Pour V2, `efface(2016)` est volontairement sans lettre majuscule ni accent :
`2016` est la couleur LIME. On peut aussi taper `rectangle(0,0,320,240,2016)`.

## Reproductibilité

- Construit depuis les sources du commit `e64f448` (worktree
  `fork-rose-0198-release`), AOT `fix25.elf` sous
  `systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0`.
- Témoin : en gardant le nom d'origine « Rose Studio », le même chaînage
  redonne le `.nwa` livré à l'octet près (sha256 `308e918a…87873`, 80 632 o).
- V3 n'est donc que l'app actuelle renommée « Rose V3 » pour la grille ;
  V2 en diffère par l'absence des 3 exemples de dessin au menu.
