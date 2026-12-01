# Artefacts Windows x64 — Rose 0.1.98 (sans cargo)

État : EN COURS DE MESURE — ce fichier est complété au fur et à mesure ; toute
valeur ci-dessous est une mesure, jamais une prévision.

Worktree : `fork-rose-0198-release`
Dossier de sortie : `/tmp/opencode/w98-win`
Script : `scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/w98-win`

## 1. Chaîne de production

| Étape | Binaire | Rôle |
|---|---|---|
| C0 | `/tmp/opencode/v25cmd1_build/C0_new.elf` (md5 `c2ffa60ddb0ffca5c060ee5d49e95304`) | compilateur natif auto-hébergé, SEUL C0 qui compile `moteur_complet.rose` |
| Moteur 0.1.98 | `/tmp/opencode/w98/rose-98-new.elf` (md5 `481ecb220a020edb2986fdd4776672a9`, 3 763 500 o) | produit par C0 en ~35 min, affiche `Rose 0.1.98` |
| RIR | `moteur.elf rir compilateur/moteur_complet.rose` | dump RIR du moteur complet |
| PE | `emetteur_pe_x64.elf moteur_complet.rir` | moteur complet en PE32+ |
| Lanceurs | `rose_shell_win.elf`, `rose_tray_win.elf` | `rose-shell.exe`, `rose-tray.exe` |
| Setup | `pe_stub_ressources.elf` | `rose-setup.exe` + `.rsrc` (RCDATA 1/3/5/6/7/8/9, FONT 2, MANIFEST 1, ICON 1..7, GROUP_ICON 1) |

`moteur_complet.rose` : md5 `94518b6b073827ed9162cb04865af028`, 985 210 o.

## 2. Correctif appliqué au script (défaut de C0)

`C0_h.elf` (md5 `2db168b907b4a874712857d3957fd078`) est CASSÉ : `rc=1` ou
timeout sur `moteur_complet.rose`. Il était pourtant le PREMIER candidat du
script. La liste de repli par défaut devient :

```
/tmp/opencode/v25cmd1_build/C0_new.elf   ← en tête (seul C0 qui marche)
/tmp/opencode/C0_f.elf
/tmp/opencode/C0_b.elf
/tmp/opencode/C0_h.elf                   ← cassé, gardé en dernier repli
```

Aucune autre modification : ni les délais, ni l'ordre des passes, ni les
artefacts produits.

## 3. Mesures

### 3.1 Précompilation des 4 petits ELF (étape rapide)

Commande :

```
ROSE_C0=/tmp/opencode/v25cmd1_build/C0_new.elf ROSE_PRECOMP_ONLY=1 \
  bash scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/w98-win --reutiliser
```

Temps mesuré : **25,24 s** (`/usr/bin/time`), 4 compilations C0 en parallèle,
`CACHE MISS` sur les 4.

| ELF | taille | md5 | `file` |
|---|---|---|---|
| `emetteur_pe_x64.elf` | 263 424 o | `7a8ce462479883e4ea5197576d5e237d` | ELF 64-bit LSB executable, ARM aarch64 |
| `pe_stub_ressources.elf` | 123 928 o | `7acda4ed7d58d628f8825cde53b2cde1` | ELF 64-bit LSB executable, ARM aarch64 |
| `rose_shell_win.elf` | 104 520 o | `381cce021a7e905175635d1bae070491` | ELF 64-bit LSB executable, ARM aarch64 |
| `rose_tray_win.elf` | 112 400 o | `62f19874972df8972d9c7d4e4b53b5cc` | ELF 64-bit LSB executable, ARM aarch64 |

Les 4 md5 sont IDENTIQUES à ceux de la campagne 0.1.97 : ces quatre sources
(`emetteur_pe_x64.rose`, `pe_stub_ressources.rose`, `rose_shell_win.rose`,
`rose_tray_win.rose`) n'ont pas changé entre 0.1.97 et 0.1.98 ; seul le
moteur embarqué change de version.

### 3.2 Étape lourde (RIR + PE)

- Compilation du moteur par C0 : **non relancée** ici. Le premier essai sans
  `--reutiliser` a été tué par le délai `--timeout` (900 s) du script
  (`rc=124`, 903,53 s), alors que le même C0 a déjà produit
  `/tmp/opencode/w98/rose-98-new.elf` en ~35 min. Cet ELF (md5
  `481ecb220a020edb2986fdd4776672a9`) a été copié en `moteur.elf` avec son
  `.md5` de source, puis le script relancé avec `--reutiliser` :
  `RÉUTILISATION : /tmp/opencode/w98-win/moteur.elf`.
- **RIR complet : SUCCÈS** — `moteur_complet.rir` = 1 579 980 o, `rc=0`,
  stderr vide, md5 de source mémorisé (`94518b6b…`). Début 19:17 UTC,
  fin 19:39 UTC ⇒ **~22 min**. (La campagne 0.1.97 avait produit
  1 572 505 o ; l'écart de ~7,5 Ko est normal, la source 0.1.98 a changé.)
- PE complet : lancé à 19:39 UTC, plafond `PE_TIMEOUT` 4800 s.

Contexte machine pendant l'étape lourde : `free -h` = 116 Gi de 121 Gi utilisés,
~5 Gi disponibles, swap 4,1 Gi utilisé (charge des autres agents). Le RIR a
tourné avec un RSS de pointe bien inférieur au garde-fou de 12 000 000 Ko
(observation à mi-parcours : 78 Mo).

## 4. Non testable ici

(à compléter)
