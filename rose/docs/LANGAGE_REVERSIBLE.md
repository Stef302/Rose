# LANGAGE_REVERSIBLE.md — Rose comme langage de programmation réversible

**Constat daté : 29/11/2026.** Ce document décrit le mécanisme universel de
rétroactivité implémenté dans **Rose pur** (`briques/reversible/`), sans aucun
fichier `.rs` et sans aucune modification de `rose/src/`.

---

## 1. Principe

Rose devient réversible par un mécanisme **universel**, indépendant de la
sémantique de chaque instruction :

> Avant chaque instruction de premier niveau, on empile une **version
> complète** de l'état observable. L'inverse d'une instruction est, par
> définition, la restauration de la version immédiatement antérieure.

Ainsi, même une instruction non injective (`x = 0`, `joindre(liste, …)`,
écriture de fichier) possède un inverse **unique** : la version journalisée
avant elle. Après N instructions puis N inverses, l'état canonique est
**octet pour octet identique** à l'état initial (empreinte md5 égale).

### État observable

```
E = (M, F)
M = mémoire du programme (slots globaux et locaux, encodés en chaînes RIR)
F = contenu octet pour octet des fichiers explicitement suivis
```

Les fichiers suivis sont déclarés statiquement par `rev_suivre("chemin")`.
Toute autre E/S externe est **refusée** (§5). La sortie stdout n'appartient
pas à `E` : c'est une observation, pas un état mémoire.

### Journal

Le journal est une pile immuable de versions, représentée par une chaîne :

```
J   = chaine(n) + "|" + V0 + V1 + … + V(n-1)
Vi  = chaine(len_i) + ":" + Si
Si  = "REV1|" + encode(M_i) + "|" + encode(F_i)
encode([s1,…,sk]) = chaine(k) + ";" + (chaine(len)+":"+valeur)…
```

Toutes les longueurs sont en **points de code** ; la chaîne est donc
autodélimitée et non ambiguë. Les listes sont des **listes à sentinelle**
(élément factice à l'index 0, données à partir de 1), convention déjà celle
du moteur G5 pour `$m`.

### Sémantique formelle

Soit `⟦i⟧ : E → E` l'effet d'une instruction `i`. À l'étape `t` :

```
J_t     = push(J_{t-1}, E_{t-1})        (sauf si i_t est un inverse)
E_t     = ⟦i_t⟧(J_t.version_dernière)
inv(i_t)= restore(pop(J_t))             // inverse unique, différé d'une étape
```

Propriété (round-trip) :

```
E₀ --i₁…i_N--> E_N --inv_N…inv₁--> E₀'
canonique(E₀) == canonique(E₀')   (octet pour octet, md5 identique)
```

La sérialisation canonique est :

```
REV-ETAT-1\n
1:<slot_1>\n … k:<slot_k>\n
FICHIERS\n
<chemin>:<longueur>:<contenu>\n …
```

`rose verif` vérifie la source Rose ; `rose reversible prog.rose` exécute en
mode journalisé et écrit trois empreintes :
`<hash>.initial.etat`, `<hash>.final.etat`, `<hash>.restaure.etat` dans
`/tmp/opencode/`.

---

## 2. Implémentation — 100 % Rose

| Fichier | Rôle |
|---|---|
| `briques/reversible/reversible.rose` | bibliothèque PURE : encodage, pile, snapshots, canonisation, restauration, refus, primitives |
| `briques/reversible/patcher_moteur.py` | câblage idempotent dans `compilateur/moteur_complet.rose` (outil Python hors moteur, aucun `.rs`) |
| `compilateur/moteur_complet.rose` | moteur auto-hébergé : `exec_fn` journalise, `call_prim` refuse, CLI expose les commandes |
| `briques/tests_reversible.rose` | 23 cas : affectations, listes, fichiers, boucles, pile, canonique, primitives |
| `briques/reversible/exemple.rose` | démonstration aller/retour avec empreintes md5 |
| `briques/reversible/refus/*.rose` | trois cas de refus (horloge, réseau, I/O externe) |

**Aucun Rust** : ni `rose/src/*.rs`, ni fichier `.rs` nouveau. Le moteur rest
est l'oracle de parité, il n'est pas modifié.

### Commandes

```
rose reversible prog.rose     # journalise, prouve initial == restauré (md5)
rose inverser prog.rose       # même protocole, variante CLI explicite
rose prog.rose                # mode normal : aucune instrumentation
```

Mode manuel : si la source appelle `rev_activer()`, le journal est activé
même sans commande `reversible`.

### Primitives

| Primitive | Type | Effet |
|---|---|---|
| `rev_activer()` | `-> entier` | active le journal (détecté aussi statiquement) |
| `rev_desactiver()` | `-> entier` | désactive |
| `rev_suivre(chemin)` | `chaine -> entier` | déclare un fichier dont les octets sont journalisés |
| `inverser()` | `-> entier` | demande la restauration de la version précédente |
| `revenir_en_arriere()` | `-> entier` | alias de `inverser()` |
| `rev_journal_taille(n)` | `entier -> entier` | sonde (identité, pour les tests) |
| `rev_refuser(cause)` | `chaine -> entier` | refus explicite, **rc=3**, cause sur stderr |

L'inverse est **différé d'une instruction** : l'appel à `inverser()` ne
modifie aucun état ; la restauration est appliquée au début de l'instruction
suivante (ou à la fin du principal pour la dernière instruction). Cela garantit
que l'inverse n'empille jamais sa propre version.

---

## 3. Exemple avant / après (md5 mesuré)

`briques/reversible/exemple.rose` produit trois empreintes (constat du
29/11/2026, oracle Rust 0.1.93) :

| Étape | Fichier | md5 |
|---|---|---|
| initial | `/tmp/opencode/rev_demo_initial.etat` | `a6cdfdddeea478e3c1bbcf01fe27e6e0` |
| après 3 modifications | `/tmp/opencode/rev_demo_final.etat` | `9eb758071ce8cc2e0ddc885fd04fa403` |
| après 3 inverses | `/tmp/opencode/rev_demo_restaure.etat` | `a6cdfdddeea478e3c1bbcf01fe27e6e0` |

`initial == restauré` octet pour octet ; `final` diffère : l'aller a bien
modifié l'état. Sur le moteur auto-hébergé, `rose reversible` écrit en plus
les trois empreintes du programme joué (`rev_etat_<hash>.{initial,final,restaure}.etat`).

---

## 4. Limites et refus

Le refus est **explicite**, avec la cause exacte sur stderr et le code
**rc = 3**. Aucun repli silencieux.

| Opération | Cause affichée |
|---|---|
| `temps()`, `millisecondes()`, `ms()`, `time()`, `duree()` | `Rose : erreur — Réversible — horloge : … lit une source extérieure non reproductible` |
| `graine()`, `hasard()`, `prng()`, `remplir_hasard()` | `… aléa matériel : … utilise une entropie externe non reproductible` |
| `socket()`, `http()`, `url()`, `fetch()`, `curl()`, `réseau()` | `… réseau : … est une E/S externe non journalisable` |
| fichier non déclaré | `… I/O externe non suivie : ecrire_texte("/tmp/x") — déclarez rev_suivre("/tmp/x")` |
| `quitter()` | `… sortie anticipée irréversible : quitter()` |
| `afficher_erreur()` | `… sortie stderr irréversible : afficher_erreur()` |
| `importer` hors bibliothèque | `… importer : source externe non journalisée` |
| `<<` (saisie clavier) | `… saisie clavier irréversible : << (entrée externe)` |
| `inverser()` sans version | `… inverser() : journal vide — aucune version à restaurer` |

Le contrôle est **statique** (jetons + RIR, avant exécution) **et dynamique**
(dans `call_prim`, pour les appels calculés). Les caches de résultat du moteur
sont court-circuités en mode réversible : un journal ne doit jamais être
rejoué depuis un cache.

**Limites assumées** : seul le principal est instrumenté ; les fonctions
auxiliaires du moteur ne le sont pas (sinon récursion du hook). La mémoire
journalisée est la mémoire RIR (chaînes taguées), pas les objets Rust internes
du moteur de référence. Les effets non déclarés (stdout, horloge, réseau,
aléa, sous-processus) sont exclus ou refusés. Les grands programmes paient
une copie complète de l'état par instruction : le mécanisme vise la
vérifiabilité, pas la performance.

---

## 5. Validation

Protocole reproductible (voir `briques/reversible/valider.sh`) :

1. `rose verif` sur la bibliothèque, les tests, l'exemple et le moteur patché.
2. `rose briques/tests_reversible.rose` → `23/23 cas réussis`, rc=0.
3. `rose briques/reversible/exemple.rose` → md5 initial == restauré.
4. Compilation du moteur patché par C0 (ELF auto-hébergé aarch64) sous
   `flock -x /tmp/opencode/c0-build.lock` + garde-fou 12 Go.
5. `moteur.elf reversible briques/tests_reversible.rose` et les trois
   fixtures de refus (rc=3, causes exactes).
6. Parité 141/141 avec l'oracle Rust (`scripts/verifier_parite_selfhost.sh`).
7. Point fixe `b3ed9262dd54776a6dbd07bc12368d0e` (dump RIR de
   `compilateur/emetteur.rose`, inchangé).
8. PE structurel valide (`installateur/velopack/verifier-res.py`).

Résultats déjà mesurés le 29/11/2026 dans ce worktree :

- `rose verif` vert sur `reversible.rose`, `tests_reversible.rose`,
  `exemple.rose`, les 3 fixtures et `moteur_complet.rose` patché (0.1.93) ;
- `rose briques/tests_reversible.rose` → `23/23 cas réussis`, rc=0 ;
- exemple : md5 initial = restauré = `a6cdfdddeea478e3c1bbcf01fe27e6e0`,
  final = `9eb758071ce8cc2e0ddc885fd04fa403` ;
- point fixe `b3ed9262dd54776a6dbd07bc12368d0e` ×2, `cmp = 0` ;
- PE32+ aarch64 produit par `compilateur/rose_natif_pe.rose`, contrôlé par
  `verifier_pe.py` : `machine=0xaa64 optional=0x020b sections=.text,.data,.pdata`.

Les résultats dépendant de l'ELF auto-hébergé sont consignés dans le rapport
final du chantier ; ce document ne présume pas d'une mesure non encore
exécutée.
