# Release v0.1.98-fix1 (04/12/2026)

## Publication

- URL : https://github.com/Stef302/Rose/releases/tag/v0.1.98-fix1
- Tag : `0998022` (`v0.1.98-fix1`)
- Compte : **Stef302** (PAT lu dans `~/.config/opencode/.gh_token`, vérifié par `/user`)
- Assets : 9
- **La release `v0.1.98` (tag `758ade3a`, 9 assets) reste intacte.** Version interne
  `0.1.98` inchangée partout.

## Assets

| Asset | Taille | Origine |
|---|---|---|
| `rose-aarch64-linux` | 3 788 964 o | **reconstruit** depuis `compilateur/moteur_complet.rose` intégré (C0, sans scope) |
| `rose-android-0.1.98.apk` | 115 767 o | repris de v0.1.98 (source inchangée) |
| `rose-langage-0.1.98.vsix` | 74 726 o | repris de v0.1.98 (source inchangée) |
| `rose-shell.exe` | 124 416 o | repris de v0.1.98 (voir limite ci-dessous) |
| `rose-skill.zip` | 37 376 o | repris de v0.1.98 (source inchangée) |
| `rose-tray.exe` | 125 952 o | repris de v0.1.98 (voir limite ci-dessous) |
| `rose-wasm.wasm` | 8 347 o | repris de v0.1.98 (source inchangée) |
| `Rose-win-Setup.exe` | 3 396 096 o | repris de v0.1.98 (voir limite ci-dessous) |
| `rose.exe` | 2 663 936 o | repris de v0.1.98 (voir limite ci-dessous) |

## Validation de l'ELF reconstruit

- `--version` : `Rose 0.1.98`
- `blcheck.py` : **BL=58 214, broken=0**
- parité self-host : **142 tests, 140 conformes, 0 divergents, 2 bloqués**
  (les 2 bloqués sont refusés par les deux moteurs), **verdict RC=0**
- md5 : `8282ed3a95ffb9b181ffdacc777f3b5c`

## Limites honnêtes

- **Première tentative de reconstruction tuée** (rc=143, `final.elf` vide) sous
  `systemd-run --user --scope -p MemoryMax=4G` après 29 min (RSS 3,34 Go).
  Relance **sans scope** réussie : c'est cette méthode qui a produit l'asset publié.
- Les quatre artefacts PE Windows sont repris de v0.1.98. Vérification faite
  le 04/12 : `build-windows-rebuild.sh --selfhost` ne produit **que des stubs**
  (structure PE32+ valide, imports KERNEL32.DLL, vraie table .rsrc) — pas un
  moteur Windows fonctionnel. Le moteur Windows complet n'est pas émissible
  (émetteur G5 x64 limité aux entiers ; le RIR complet est refusé). Reconstruire
  ces PE n'apporterait donc aucun gain fonctionnel. Non testés sur matériel réel.

### Preuve de publication (04/12, 17 h 24)

L'asset a été **téléchargé depuis la release publique** puis exécuté :

```
gh release download v0.1.98-fix1 --pattern rose-aarch64-linux
md5sum  -> 8282ed3a95ffb9b181ffdacc777f3b5c  (identique à final.elf)
./rose-aarch64-linux --version  -> Rose 0.1.98
./rose-aarch64-linux aot g4.rose -o g4_release.elf
./g4_release.elf  -> l=0   (rc=0)
```
- APK/VSIX/WASM/skill repris tels quels : leur source n'a pas changé.
- Le tri O(N³) corrigé laisse un tri O(N²) et des passes superlinéaires ;
  voir `CORRECTIFS_0198_INTEGRES.md`.
