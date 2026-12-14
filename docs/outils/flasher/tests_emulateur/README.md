# Banc de l'émulateur Thumb du flasheur

Preuves que l'émulateur de `js/emulateur.js` (ARMv7-M Thumb, Cortex-M7)
exécute le vrai `.nwa` de Rose Studio comme un Cortex-M7, sans navigateur.

## Fichiers

| Fichier | Rôle |
|---|---|
| `stub_eadk.c` | EADK simulée sous qemu (écran en trace `R`/`S`, événements `E`), scénario par `-DSCENARIO_DEF` |
| `crt0.c` | entrée Linux minimale : `main` puis `svc 0` (r7=1) |
| `construire_banc.sh` | compile, lie `../apps/rose-studio.nwa` + EADK simulée, exécute qemu et écrit `reference.txt` |
| `rose-studio-banc.elf` | image ELF du banc (147 856 o), committée pour que le test Node n'ait besoin ni de clang ni de qemu |
| `reference.txt` | trace qemu de référence : 232 lignes `R`/`S`/`E` |
| `police_bitmap.js` | police 7×14 du banc Node, générée depuis DejaVu Sans Mono |
| `gen_police_bitmap.py` | générateur de cette police (PIL) |
| `peintre_bitmap.js` | peintre de texte Node qui utilise cette police |
| `captures/` | captures PNG du vrai `.nwa` exécuté par l'émulateur (`menu.png`, `editeur.png`), régénérées par le test |

## Régénérer l'image du banc

```sh
cd tests_emulateur
./construire_banc.sh                 # scénario par défaut
./construire_banc.sh "4,42,52,5,5"    # autre scénario (codes de eadk.h)
```

Prérequis : clang (cible ARM), ld.lld, qemu-arm-static, et l'en-tête `eadk.h`
(`EADK_INC=...` sinon `/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk`).

## Lancer les tests

```sh
node scripts/tester_emulateur_flasher.js
```

Le test charge `rose-studio-banc.elf` dans l'interpréteur et compare sa sortie
à `reference.txt` octet pour octet : toute divergence de sémantique
d'instruction (drapeaux, carry, débordement, IT, écriture mémoire, branchement)
fait échouer le test à la première ligne différente.

## Ce qui est émulé

Tout le sous-ensemble Thumb-2 émis par le compilateur Rose dans les `.nwa`
Rose Studio et Mini Rose :

- 16 bits : décalages immédiats, add/sub reg et imm3, mov/cmp/add/sub imm8,
  ALU (and/eor/lsl/lsr/asr/adc/sbc/ror/tst/rsb/cmp/cmn/orr/mul/bic/mvn), registres
  spéciaux, BX/BLX, LDR littéral, LDR/STR registre et imm5 (mot/octet/demi,
  signés), SP-relative, ADR/ADD SP, CBZ/CBNZ, SXTH/SXTB/UXTH/UXTB, REV,
  PUSH/POP, IT, LDM/STM, B/B<cond>, UDF/SVC ;
- 32 bits : LDM/STM (dont PUSH.W/POP.W), LDRD/STRD, TBB/TBH, toutes les formes
  « données » (immédiat modifié, immédiat binaire, registre décalé : and/bic/
  orr/orn/eor/add/adc/sbc/sub/rsb, PKH, RRX, MOVW/MOVT, ADDW/SUBW, SSAT,
  BFI/BFC/UBFX/SBFX), chargements/stockages simples (imm12, registre, pré et
  post-index), B/B<cond>.W/BL, décalages registre, extension, CLZ, RBIT,
  MUL/MLA/MLS, SMULL/UMULL/SMLAL/UMLAL, SDIV/UDIV et les opérations DSP
  (SMMUL/SMMLA/SMMLS, SMUAD/SMLAD, SMULx/SMLAx, SMULW/SMLAW).

## Limites

- État ARM (A32) refusé : les `.nwa` sont 100 % Thumb.
- Pas d'exceptions, d'interruptions, de MPU ni de coprocesseur (FPU incluse) :
  seuls `svc` et les instructions vues dans les apps sont traités ; tout le
  reste lève une erreur explicite avec l'adresse et les demi-mots.
- L'auto-modification de code n'est pas gérée (pas de vidage de cache) ; les
  apps Rose n'en font pas.
- L'EADK est simulée, pas le firmware NumWorks : l'écran, les événements et
  les services utilisés par l'app sont reproduits à partir de `eadk.h` ; les
  autres svc sont refusés.
- La pile est fixée à 32 Kio et bornée (débordement signalé).
