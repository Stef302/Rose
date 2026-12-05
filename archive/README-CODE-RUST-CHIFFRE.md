# archive/ — code historique conservé comme RÉFÉRENCE, chiffré

Ce dossier contient l'**ancien moteur Rust** de Rose (0.1.98), qui n'est
plus utilisé pour produire les livrables. Il est conservé uniquement comme
référence (comparaison de comportement, oracle de parité) et **chiffré par
mot de passe** pour empêcher qu'un agent ou un outil s'en serve par erreur
comme moteur de production : Rose se compile désormais lui-même (self-host
Rose/C0), et le Rust ne doit PAS revenir dans la chaîne.

## Fichiers

| Archive | Contenu | Pourquoi chiffrée |
|---|---|---|
| `rose-reference-rust-0.1.98.7z` | `rose_labs/copies/rose_ref/` : `front.rs`, `interp.rs`, `jit.rs`, `main.rs`, `run.rs`, `i128x.rs`, `Cargo.toml` — l'ancien moteur complet | Référence d'oracle (parité) ; ne doit pas servir de moteur |
| `rose-rust-tests-dead-0.1.98.7z` | `rose/tests/*.rs` (20 tests du moteur Rust), `rose_nostd.rs`, `rose-aot.rs`, `rose-autonome.rs` | Tests d'un moteur qui n'existe plus ici ; conservés pour mémoire |

## Politique de mot de passe

- Le mot de passe est **aléatoire** (24 octets base64), généré à la création.
- Il n'est **PAS** dans le dépôt : il vit sur la machine hôte dans
  `~/.config/opencode/.rose-rust-archive-password` (droits 600).
- Les en-têtes de l'archive sont chiffrés (`-mhe=on`, AES-256 via 7z) :
  même la LISTE des fichiers exige le mot de passe.

Ouvrir une archive :

```sh
7z l -p"$(cat ~/.config/opencode/.rose-rust-archive-password)" archive/rose-reference-rust-0.1.98.7z
7z x -p"$(cat ~/.config/opencode/.rose-rust-archive-password)" archive/rose-reference-rust-0.1.98.7z -o/tmp/opencode/rose-ref
```

## Règle pour les agents

1. **Ne jamais** extraire ces archives pour reconstruire un moteur Rust.
2. Le moteur de production est `rose/target/release/rose` (lanceur →
   `moteur.elf`), produit par **Rose/C0**, ou le binaire de référence externe
   `~/Stefan/ROSE/rose/target/release/rose` (hors de ce dépôt).
3. Si une comparaison de parité est nécessaire, extraire l'archive dans un
   dossier temporaire, s'en servir **comme oracle en lecture seule**, puis
   ne rien rebrancher dans la chaîne de build.

## Le binaire `rose-20`

`rose-20` était l'ancien nom du binaire du moteur Rust. Il est **obsolète** :
le nom canonique est `rose`. Aucun script, skill ou produit livré ne doit
plus pointer vers `rose-20`. Les scripts d'installation le suppriment
explicitement (`installateur/install-linux.sh`), c'est voulu.
