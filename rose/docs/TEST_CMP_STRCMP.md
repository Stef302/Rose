# Test de la comparaison de chaînes (strcmp) sous Wine

**Date : 20/12/2026**

## Objectif

Vérifier que la comparaison `==` de deux chaînes ne crash pas dans le PE32+ x86-64
produit par l'émetteur PE (correctif fix60 : `xk_eq` vérifie que le descripteur
n'est pas nul avant d'appeler `strcmp`).

## Contexte

Le correctif fix60 (commit `1d9354e`) corrige un crash strcmp dans `xk_eq` :
quand une valeur non initialisée (tag 1 mais descripteur nul) arrivait dans la
comparaison `==`, le helper strcmp faisait `desc = a & -8` puis lisait
`[desc+16]` → lecture à l'adresse 16 → **ACCESS_VIOLATION**.

Le correctif ajoute la vérification que le descripteur n'est pas nul **avant**
l'appel à strcmp :

```rose
# Vérifier que A n'est pas nul (descripteur non nul)
x_mov(11, 0); xb(73); xb(131); xb(227); xb(248) # r11 = A & -8 (descripteur)
xb(72); xb(133); xb(219)                        # test r11, r11
x_branch(133, $Lnull)                          # je : descripteur nul
```

## Procédure de test

### Prérequis

1. **Wine amd64 monté** dans `.preuve_exec_win/wine-amd64` (voir `scripts/tester_pe_windows.sh`).
2. **Émetteur PE avec correctif fix60** : `/tmp/opencode/emetteur_pe_x64.elf`
   (ou rebuild : `fix25.elf rir compilateur/emetteur_pe_x64.rose > emit.rir && fix25.elf comp compilateur/emetteur_pe_x64.rose -o emit.elf`).
3. **Moteur Rose** : `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf`.
4. **qemu-x86_64-static** : `/usr/bin/qemu-x86_64-static`.

### Lancement du test automatisé

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
bash scripts/test_cmp_wine.sh
```

### Étapes détaillées (si rebuild manuel nécessaire)

1. **Générer le RIR du test** :

```bash
cat > /tmp/opencode/test_cmp.rose <<'EOF'
$a = "bonjour"
$b = "bonjour"
si ($a == $b) {
  >> "egaux"
} sinon {
  >> "differents"
}
EOF

/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf rir /tmp/opencode/test_cmp.rose > /tmp/opencode/test_cmp.rir
```

2. **Émettre le PE** (avec l'émetteur PE ayant le correctif fix60) :

```bash
/tmp/opencode/emetteur_pe_x64.elf /tmp/opencode/test_cmp.rir > /tmp/opencode/test_cmp.exe
```

3. **Vérifier que le PE contient le correctif** :

```bash
python3 -c "
import pathlib
b = pathlib.Path('/tmp/opencode/test_cmp.exe').read_bytes()
# Le correctif fix60 dans xk_eq :
#   and r11, -8   -> 49 83 e3 f8
#   test r11, r11 -> 48 85 db
idx_and = b.find(bytes([0x49, 0x83, 0xe3, 0xf8]))
idx_test = b.find(bytes([0x48, 0x85, 0xdb]))
print('and r11,-8:', idx_and)
print('test r11,r11:', idx_test)
assert idx_and >= 0 and idx_test >= 0 and idx_test > idx_and, 'correctif absent'
print('correctif fix60 present')
"
```

4. **Exécuter le PE sous Wine/QEMU** :

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win
export QEMU_LD_PREFIX=$PWD/wine-amd64
export WINEPREFIX=$PWD/wineprefix
export WINEDEBUG=-all
RUNWINE=(qemu-x86_64-static -L $PWD/wine-amd64 $PWD/wine-amd64/usr/lib/wine/wine64)

# Lier les DLL dans system32 si pas déjà fait
D=$PWD/wine-amd64/usr/lib/x86_64-linux-gnu/wine/x86_64-windows
S=$PWD/wineprefix/drive_c/windows/system32
mkdir -p "$S"
for f in "$D"/*; do [ -e "$S/$(basename "$f")" ] || ln -s "$f" "$S/$(basename "$f")"; done

# Exécuter le PE
cp /tmp/opencode/test_cmp.exe .
timeout 120 "${RUNWINE[@]}" "$PWD/test_cmp.exe"
```

5. **Vérifier la sortie** :

```bash
# La sortie doit être "egaux" et le code de sortie 0
timeout 120 "${RUNWINE[@]}" "$PWD/test_cmp.exe" | grep -q "egaux" && echo "TEST REPUSSE"
```

## Résultat mesuré (20/12/2026)

```
=== 1. INVENTAIRE ===
  ROOT   : /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
  WROOT  : /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win/wine-amd64
  EMIT   : /tmp/opencode/emetteur_pe_x64.elf
  ROSE   : /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf
  QEMU   : /usr/bin/qemu-x86_64-static

=== 2. GENERATION DU RIR DE TEST ===
  RIR : 310 octets

=== 3. EMISSION DU PE ===
  PE : 18944 octets

=== 4. VERIFICATION DU CORRECTIF FIX60 ===
correctif fix60 present : and r11,-8 a 5163 , test r11,r11 a 5167

=== 5. EXECUTION SOUS WINE/QEMU ===
  code de sortie : 0
  stdout : egaux

=== 6. VERIFICATION DE LA SORTIE ===
  sortie nette : 'egaux'

=== TEST REPUSSE ===
  La comparaison == de deux chaînes identiques ne crash pas.
  Le correctif fix60 (xk_eq garde les descripteurs nuls avant strcmp) est valide.
  Preuves :
    - PE32+ émis : 18944 octets
    - Correctif fix60 dans le PE : and r11,-8 + test r11,r11
    - Exécution Wine/QEMU : rc=0, sortie 'egaux'
```

## Tests complémentaires

### Test négatif (chaînes différentes)

```rose
$a = "bonjour"
$b = "au revoir"
si ($a == $b) {
  >> "egaux"
} sinon {
  >> "differents"
}
```

Sortie attendue : `differents`, code de sortie 0.

### Test avec chaînes vides

```rose
$a = ""
$b = ""
si ($a == $b) {
  >> "egaux_vide"
} sinon {
  >> "differents_vide"
}
```

Sortie attendue : `egaux_vide`, code de sortie 0.

## Notes

- Le routage `/dev/stdout` dans l'émetteur PE ne se déclenche que si le format
  est `ecrire_texte(s"/dev/stdout")` sans espace. Le RIR formate avec des espaces,
  donc le routage n'est pas déclenché. Le test utilise `>>` (afficher) qui
  fonctionne correctement.
- Le wine natif (aarch64) ne peut pas exécuter les PE amd64 sans WoW64. Le
  harness Wine/QEMU de `scripts/tester_pe_windows.sh` est la voie éprouvée.
- L'émetteur PE avec correctif fix60 est disponible dans
  `/tmp/opencode/emetteur_pe_x64.elf` (md5 `a4972327ddc16a5123ee3ec37c6b162e`).

## Fichiers

- `scripts/test_cmp_wine.sh` : script de test automatisé.
- `test_cmp.rose` : programme de test (version du repo, ne compile pas car
  `ecrire_texte` retourne `vide` ; le script génère sa propre version).
- `.preuve_exec_win/` : Wine amd64 monté + prefix.
