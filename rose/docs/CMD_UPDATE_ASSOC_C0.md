# CMD_UPDATE_ASSOC_C0 — `update`, `install`, `assoc` et les args Velopack dans le moteur Rose/C0

**Constat daté au 28/11/2026.** Worktree exclusif `/tmp/opencode/v25cmd2`, HEAD `9b96812`.
Aucun commit, aucun push, aucune publication. Fichier possédé : `compilateur/moteur_complet.rose` et ce document.

---

## 1. Pourquoi il y a des refus (et pas une imitation)

Le binaire Rust (`rose/src/velopack.rs`, `rose/src/assoc_windows.rs`) fait trois
choses que le moteur C0 **ne peut pas faire** :

| Service requis | Rust | Moteur C0 |
|---|---|---|
| HTTP(S) / `curl` | `curl_sans_fenetre()`, `requeter_json()` | aucun socket, aucun lancement de processus (`execve` est un stub qui rend 0) |
| SHA-256 d'un `.nupkg` | `crate::sha256::sha256_hex` | aucune primitive SHA-256 dans le front-end/backend Rose |
| Registre Windows | `reg add` / `reg delete`, `SHChangeNotify` | aucune API registre, aucune détection Windows |
| PATH utilisateur | `ecrire_path_utilisateur()` | aucun accès à l'environnement / au registre |
| Variables d'environnement | `ROSE_VELOPACK_URL`, `VELOCABI`, … | `getenv` absent du moteur C0 |

La règle retenue est donc : **implémenter en Rose pur tout ce qui est vérifiable
sans ces services, refuser explicitement (rc=3) le reste**, sans jamais inventer
une version, un hash, une clé de registre ou un « succès » simulé. Aucune logique
des 4 000 lignes de `velopack.rs` n'est dupliquée : seules les conventions
découvertes (ordre des sources, format des lignes `reg`, sémantique des args de
relance) sont reprises.

**Vérification préalable demandée par la mission :** la découverte site-first
n'existait **pas** dans `compilateur/moteur_complet.rose` avant ce chantier
(recherche `site-first`, `decouvrir`, `releases.win.json`, `nupkg` dans les
modules : aucun résultat hors les URL du stub PE, module distinct non composé
dans le moteur C0). Elle est décrite dans le protocole affiché par `--dry-run`,
pas exécutée (aucun réseau en C0).

---

## 2. Commandes ajoutées

| Commande | Options | Résultat |
|---|---|---|
| `rose update --dry-run` | `-n` équivalent | rc=0 : protocole site-first complet, aucune écriture, aucun réseau |
| `rose update --help` | `rose help update` | rc=0 : aide détaillée |
| `rose update` | `--force`, `--velopack`, `--setup`, `--downloader` acceptés et sans effet hors dry-run | **rc=3** : refus explicite, rien modifié |
| `rose install --dry-run` | idem | rc=0 : étapes d'une installation minimale |
| `rose install` | idem | **rc=3** : refus explicite |
| `rose assoc --dry-run` | `--user`, `--system`/`-s`, `--lang fr|en`, `--remove`, `--exe` | rc=0 : **9 lignes `reg add`** (ou 2 `reg delete`), octet pour octet conformes au Rust |
| `rose assoc` (sans `--dry-run`) | toutes | **rc=3** : registre inaccessible, y compris sur Linux |
| `rose assoc --bogus` | — | rc=2 : option inconnue + aide (identique au Rust) |
| `rose assoc --lang` / `--exe` sans valeur | — | rc=2 : message d'attente (identique au Rust) |
| `rose --veloapp-updated`, `rose --veloapp-obsolete` | n'importe où dans la ligne | rc=0, **silencieux** (identique à `velopack::run_update_launcher`) |

`--veloapp-*` est routé **avant** toute interprétation comme nom de fichier :
sans ce test, `rose --veloapp-updated` tombait dans le chemin par défaut et
renvoyait `rose: fichier introuvable` (rc=1).

L'aide générale (`cli_aide`) mentionne désormais `update`/`install` en précisant
que le C0 ne couvre que le dry-run ; `rose help assoc|update|install` renvoie
l'aide propre à la commande.

---

## 3. Protocole affiché par `update --dry-run`

Ordre exact, lu dans `velopack.rs` (`decouvrir_versions_update`) et
`docs/SITE_SOURCE_UPDATE.md` :

1. `ROSE_VELOPACK_URL` — manifeste imposé (compatibilité, tests `file://`) ;
2. `ROSE_LAUNCHER_API` — API imposée (diagnostic) ;
3. **site Rose** — `https://stef302.github.io/Rose/telechargements/releases.json` ;
4. cache site local (TTL 300 s) ;
5. GitHub en repli — `https://api.github.com/repos/Stef302/Rose/releases` ;
6. manifeste local `<racine>/releases.win.json`.

Étapes annoncées : version strictement supérieure → paquet **complet** `.nupkg`
(les deltas ne sont pas rejoués) → SHA-256 → extraction `app-<version>` →
bascule de `current` → rafraîchissement du binaire du PATH → réaffirmation de
l'association `.rose`. Aucune version n'est codée en dur dans le C0.

---

## 4. Association `.rose` : ce qui est couvert

Le générateur Rose (`c0_reg_lignes`) reproduit les **9 entrées** de
`assoc_windows::entrees_reg`, dans l'ordre déterministe du Rust :

```
<P>\.rose                          (par défaut) = Rose.Source.1
<P>\Rose.Source.1                  (par défaut) = nom convivial
<P>\Rose.Source.1\FriendlyName                  = nom convivial
<P>\Rose.Source.1\Description                   = description
<P>\Rose.Source.1\DefaultIcon      (par défaut) = "<exe>,0"
<P>\Rose.Source.1\shell\open       (par défaut) = Exécuter avec Rose / Run with Rose
<P>\Rose.Source.1\shell\open\command            = "<exe>" run "%1"
<P>\Rose.Source.1\shell\console    (par défaut) = Éditer avec le shell Rose / Edit with Rose shell
<P>\Rose.Source.1\shell\console\command         = "<exe>" console "%1"
```

`P` = `HKCU\Software\Classes` (défaut) ou `HKLM\SOFTWARE\Classes` (`--system`).
`--remove` produit les 2 `reg delete /f`. Le quoting est la convention `cmd.exe`
(`c0_jeton` : guillemets si espace/tabulation/guillemet, guillemets internes
doublés), donc les lignes `--dry-run` sont directement copiables dans une invite.
`--exe` force le chemin du moteur affiché ; sans `--exe`, le C0 affiche
`rose.exe`.

Le verbe par défaut reste `open` (donc `run` au double-clic) ; `console` est le
second choix du clic droit — conformément au besoin utilisateur documenté dans
`ASSOCIATION_WINDOWS.md`.

---

## 5. Refus et raisons (rc=3)

| Refus | Raison exacte |
|---|---|
| `update` / `install` réels | aucun client HTTP (ni socket ni `curl`), `execve` stub, aucune primitive SHA-256, aucun accès PATH/registre. Le téléchargement ou l'application ne peuvent pas être simulés honnêtement. |
| `assoc` sans `--dry-run` | aucune API registre (`RegSetValueExW`, `reg.exe`) et aucun lancement de processus dans le C0 ; pas de détection Windows non plus. **Rien n'est modifié**, contrairement au binaire Rust qui renvoie 0 et un message d'information hors Windows. |
| `--system` | en plus, HKLM exige une élévation que le C0 ne sait pas demander. |

Pour appliquer réellement : utiliser le binaire Rose installé (`rose update`,
`rose assoc …` sur Windows). `--dry-run` reste la voie de vérification hors
Windows et dans le moteur C0.

---

## 6. Validation

Voir le rapport final du chantier pour les preuves horodatées : `rose verif`,
compilation C0 → ELF sous verrou `flock /tmp/opencode/c0-build.lock` + garde-fou
12 Go, parité 141/141 et point fixe `b3ed9262dd54776a6dbd07bc12368d0e`.

---

## 7. Incident C0 partagé (non causé par ce chantier)

La compilation du composite `9b96812` + ce patch par `C0_h.elf` échoue :
**rc=1, ELF 0 octet, stderr vide**. Ce n'est PAS un défaut des commandes ajoutées
ici. Bisection sous verrou (log `/tmp/opencode/v25cmd2-diag.log`) :

| Source compilée par C0 | Résultat |
|---|---|
| `0e53335` (avant `lire_octets`) | **rc=0**, ELF 3 003 684 o, magic `7f454c46`, machine 183, 1 444 s |
| `d8c263b` (intégration `lire_octets`) | **rc=1**, ELF 0 o, stderr vide, 2 115 s |

Isolation fine (`/tmp/opencode/v25cmd2-tiny-diag.log`) :

- source minuscule SANS `lire_octets` → rc=0, ELF 9 768 o ;
- la même source AVEC `lire_octets("/etc/hostname")` → rc=1, ELF 0 o en 5 s ;
- l'oracle Rust 0.1.93 vérifie cette source (`vérifié`), alors que
  `C0_h.elf --verif` répond **`Fonction 'lire_octets' inconnue`**.

**Cause exacte : désynchronisation de version entre le compilateur C0 figé
(`C0_h.elf`, md5 `2db168b9…`, antérieur à `d8c263b`) et la source post-`d8c263b`.**
`d8c263b` a ajouté la primitive `lire_octets` à la table des signatures du
front-end (`liste_entier|chaine`) et à l'émetteur G5 ; la table du C0 figé ne la
connaît pas, donc toute source qui l'appelle est refusée avant émission. Le
chemin de compilation complète est silencieux (rc=1, aucun ELF) ; seul
`--verif` affiche le diagnostic. Le commit `9b96812` (simple chaîne `cli_info`
« ARM 64 bits » → « native ») est innocent.

Correctif hors périmètre de ce chantier : reconstruire C0 depuis un
`rose_natif.rose` qui connaît `lire_octets`, ou ne pas employer `lire_octets`
dans les sources confiées à l'ancien C0. Pour valider les commandes ajoutées
ici malgré l'incident, la source témoin `0e53335` + ce patch (sans
`lire_octets`) a été compilée et testée : voir le rapport final.
