# Tags Git `latest` et `stable` — Procédure de publication

**Constat daté au 23/12/2026.** Ce document décrit la procédure pour maintenir
les tags Git `latest` et `stable` alignés avec la dernière version stable de Rose.

## Problème résolu

L'API GitHub `/releases/latest` retourne la release la plus récente par
`published_at`, pas celle pointée par un tag Git. Cela créait une incohérence :

- **Tag Git `v0.1.98`** : dernière version stable (publiée le 03/12/2026)
- **API `/releases/latest`** : pointait vers `fix84-setup` (publié le 21/12/2026, non versionné)

**Solution** : le code Rust lit maintenant `releases.json` du site comme source
de vérité (commit `cf4c5a8`), au lieu de `/releases/latest/download/releases.win.json`.

## Tags créés

Deux tags Git annotés ont été créés et poussés vers GitHub :

```bash
git tag -a latest v0.1.98 -m "Tag latest : pointe vers la dernière version stable (v0.1.98)"
git tag -a stable v0.1.98 -m "Tag stable : version stable recommandée (v0.1.98)"
git push origin latest stable
```

**Vérification** :

```bash
gh api repos/Stef302/Rose/tags --paginate --jq '.[].name' | grep -E '^(latest|stable)$'
# Sortie attendue :
# stable
# latest
```

## Procédure pour les prochaines versions

À chaque nouvelle version stable (ex. `v0.1.99`) :

### 1. Créer la release GitHub

```bash
python3 scripts/publier-release.py 0.1.99 "Rose v0.1.99 — [titre]" notes.md
```

Le script `publier-release.py` :
- Met à jour `rose/Cargo.toml` et `rose/Cargo.lock`
- Construit les artefacts (Windows, Linux, WASM)
- Met à jour `docs/telechargements/releases.json` (manifeste du site)
- Pousse le tag Git `v0.1.99` vers GitHub
- Crée la release GitHub avec les assets

### 2. Mettre à jour les tags `latest` et `stable`

```bash
# Supprimer les anciens tags (locaux et distants)
git tag -d latest stable
git push origin :latest :stable

# Recréer les tags vers la nouvelle version
git tag -a latest v0.1.99 -m "Tag latest : pointe vers la dernière version stable (v0.1.99)"
git tag -a stable v0.1.99 -m "Tag stable : version stable recommandée (v0.1.99)"

# Pousser les nouveaux tags
git push origin latest stable
```

### 3. Vérifier la cohérence

```bash
# Vérifier que les tags pointent vers la bonne version
git show latest --no-patch --format="%H %s"
git show stable --no-patch --format="%H %s"

# Vérifier que le site est à jour
curl -s https://stef302.github.io/Rose/telechargements/releases.json | jq '.versions[0].version'
# Sortie attendue : "0.1.99"

# Vérifier que le tag Git existe sur GitHub
gh api repos/Stef302/Rose/git/refs/tags/latest --jq '.object.sha'
gh api repos/Stef302/Rose/git/refs/tags/stable --jq '.object.sha'
```

## Code Rust modifié

### `rose/src/velopack.rs` (commit `cf4c5a8`)

**Avant** :

```rust
pub fn url_manifeste() -> String {
    if let Ok(u) = std::env::var("ROSE_VELOPACK_URL") {
        return u;
    }
    "https://github.com/Stef302/Rose/releases/latest/download/releases.win.json".to_string()
}
```

**Après** :

```rust
pub fn url_manifeste() -> String {
    if let Ok(u) = std::env::var("ROSE_VELOPACK_URL") {
        return u;
    }
    // Source de vérité : le manifeste du site, pas l'API GitHub.
    URL_MANIFESTE_SITE.to_string()
}
```

**Ordre de priorité dans `decouvrir_versions_update()`** :

1. `ROSE_VELOPACK_URL` posé → CE manifeste (compatibilité, tests)
2. `ROSE_LAUNCHER_API` posé → cette URL (diagnostic, tests `file://`)
3. **Manifeste du SITE (`releases.json`)** — source de vérité
4. API GitHub publique (`lister_versions`) — repli si le site est inaccessible
5. Manifeste local (`<racine>/releases.win.json`) — dernier recours hors ligne

## Pourquoi le site est la source de vérité

Le fichier `docs/telechargements/releases.json` contient :

- **Toutes les versions** (pas seulement la dernière)
- **Les assets** avec leurs URLs, SHA-256 et tailles
- **Les changelogs** complets
- **Les dates** de publication ISO-8601

L'API GitHub `/releases/latest` ne retourne que :

- **Une seule release** (la plus récente par `published_at`)
- **Pas de contrôle de stabilité** : une release `fix84-setup` (non versionnée)
  peut être plus récente que `v0.1.98` (stable)

Le site est donc **plus fiable** et **plus complet** pour le launcher.

## Notes importantes

- **Les tags Git `latest` et `stable` sont indépendants de l'API GitHub** :
  ils pointent vers un commit, pas vers une release. Ils servent de référence
  pour les scripts et la documentation, mais le launcher lit `releases.json`.

- **Ne pas créer de release GitHub nommée `latest`** : cela créerait une
  confusion avec les tags Git et ne résoudrait pas le problème (l'API
  `/releases/latest` retournerait toujours la release la plus récente par
  `published_at`).

- **Le script `publier-release.py` met à jour `releases.json` automatiquement** :
  il n'est pas nécessaire de modifier manuellement le manifeste du site.

## Vérification finale

Après chaque publication, vérifier :

```bash
# 1. Le tag Git v0.1.99 existe
gh api repos/Stef302/Rose/git/refs/tags/v0.1.99 --jq '.object.sha'

# 2. Les tags latest/stable pointent vers v0.1.99
git ls-remote --tags origin | grep -E '(latest|stable)'

# 3. Le site est à jour
curl -s https://stef302.github.io/Rose/telechargements/releases.json | jq '.versions[0]'

# 4. Le code compile (si Rust est installé)
cargo check --manifest-path rose/Cargo.toml
```

---

**Dernière mise à jour** : 23/12/2026  
**Commit de référence** : `cf4c5a8` (fix(velopack): utiliser releases.json du site comme source de vérité)