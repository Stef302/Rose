# Artefacts Windows 0.1.97 — constat du 30/11/2026

Chaîne auto-hébergée Rose/C0 (`scripts/build-sans-cargo.sh --windows`), aucun
binaire signé du nupkg, aucun Rust dans le produit livré. Le moteur provient
de `compilateur/moteur_complet.rose` (source md5
`5ca4d458e6e800a85f0600287af9f492`) compilé en ELF C0 puis en RIR puis en PE.

## Preuve de version

`moteur.elf version` rend :
`Rose 0.1.97 — langage de programmation en français (maths exactes, JIT, AOT, compilation autonome)`.

Les chaînes ne sont pas en ASCII dans le PE (le backend C0 les encode en
littéraux x64) : l'absence de `0.1.97` dans `strings rose.exe` n'est donc pas
une anomalie. La version est prouvée par l'ELF C0 dont le RIR a servi à émettre
le PE.

## 5 artefacts PE32+ x86-64 validés

| Fichier | Taille | MD5 | Résultat |
|---|---:|---|---|
| `Rose-win-Setup.exe` | 3 388 416 | `638422a04e4767ba5161c6afad563681` | OK |
| `rose.exe` | 2 656 256 | `dc55f681c8c9983cebada717d1625ca8` | OK |
| `rose-shell.exe` | 124 416 | `c955c6608b0913f7fa541d74cd9b457c` | OK |
| `rose-tray.exe` | 125 952 | `1cbc358a85eb4a8b55c0b12e251782ce` | OK |
| `payload/rose.exe` | 2 656 256 | `dc55f681c8c9983cebada717d1625ca8` | OK |

Validation : `magic MZ`, machine `0x8664`, PE32+ `0x20B`, sections attendues
(`.text`, `.data`), répertoire d'imports non vide, `KERNEL32.DLL` présent.
`verifier-res.py` : **33 garde-fous**, 17 ressources, 7 tailles d'icône,
manifeste `PerMonitorV2`, moteur intégré de 2 656 256 octets.

Identité prouvée :
`rose.exe` = `payload/rose.exe` = RCDATA 3 du setup = moteur complet C0.

## Limite

L'exécution GUI/tray n'a pas pu être testée ici (pas de Windows exploitable).
La validation est **statique** (structure PE, ressources, imports, empreintes).
Un test utilisateur sous Windows reste nécessaire avant publication.
