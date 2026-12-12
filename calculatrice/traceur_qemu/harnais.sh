#!/bin/bash
# harnais.sh -- preuve qemu du traceur pas à pas Mini Rose.
#
# Ce que le harnais prouve (voir verifie_trace.py) :
#   - la machine à états : 184 panneaux pour le lancement complet, un OK
#     consommé par panneau, étape 1..184, svc 2 puis 20x182 puis 23 ;
#   - les arguments passés à chaque svc #20 sont EXACTEMENT le dessin de
#     référence (mini_hote.nwa sans trace), tous dans 320x240, w/h > 0 ;
#   - r0..r3 affichés par le panneau = r0..r3 réellement passés au svc
#     (modèle de clobber : les registres sont sauvés puis restaurés) ;
#   - sp affiché constant (= base du cadre) et r0 de l'étape 184 (= svc #23)
#     = sp + 4, l'adresse du délai ré-armé.
#
# mini_trace_hote.nwa est la même génération que mini_trace.nwa en mode
# harnais : svc #23 = appel à eadk_event_get (stub), rectangles enregistrés
# en mémoire au lieu d'être poussés à l'écran, événement du PROGRAMME fixé
# à BACK. Les deux .nwa et le stub sont committés ici ; aucun rebuild Rose
# n'est nécessaire pour rejouer la preuve.
#
# Prérequis : clang (cible ARM), ld.lld, qemu-arm-static, l'include EADK
# d'Epsilon (EADK=... pour pointer ailleurs).
set -e
cd "$(dirname "$0")"
EADK="${EADK:-/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk}"
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os
    -fshort-enums -fomit-frame-pointer -mfloat-abi=hard -mfpu=fpv5-sp-d16
    -I$EADK"

# 300 OK : chaque attente de panneau en consomme un (184 au lancement).
python3 - <<'PY'
ok = ", ".join(["4"] * 300)
open("replay_trace.c", "w").write(
    "#include <eadk.h>\n"
    f"const unsigned short k_replay[] = {{ {ok} }};\n"
    "const int k_nreplay = 300;\n")
PY

clang $CF -c stub_trace.c -o stub_trace.o
clang $CF -c replay_trace.c -o replay_trace.o
ld.lld -Ttext=0x10000 -e main mini_trace_hote.nwa stub_trace.o replay_trace.o -o trace_hote.elf
timeout 60 qemu-arm-static ./trace_hote.elf > trace_hote.out
ld.lld -Ttext=0x10000 -e main mini_hote.nwa -o mini_hote.elf
timeout 30 qemu-arm-static ./mini_hote.elf > ref_rects.bin
python3 verifie_trace.py
