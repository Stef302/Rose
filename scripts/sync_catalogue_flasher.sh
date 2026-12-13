#!/usr/bin/env bash
# Remet le catalogue du flasheur à jour depuis l'application officielle.
#
# Usage : scripts/sync_catalogue_flasher.sh [chemin.nwa]
#   (par défaut docs/outils/flasher/apps/rose-studio.nwa)
#
# Lit le nom d'application dans l'ELF du .nwa, la version du site dans
# docs/telechargements/VERSION, calcule le SHA-256 et la taille, puis réécrit
# le bloc CATALOGUE de docs/outils/flasher/js/catalogue.js (entre les
# marqueurs CATALOGUE:DEBUT / CATALOGUE:FIN). Une seule commande suffit donc
# à chaque nouveau build.
set -euo pipefail

RACINE=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
cd "$RACINE"

NWA=${1:-docs/outils/flasher/apps/rose-studio.nwa}
CATALOGUE=docs/outils/flasher/js/catalogue.js
FLASHER=docs/outils/flasher
VERSION_FICHIER=docs/telechargements/VERSION

if [ ! -f "$NWA" ]; then
  echo "erreur : $NWA introuvable" >&2
  exit 1
fi
if [ ! -f "$CATALOGUE" ]; then
  echo "erreur : $CATALOGUE introuvable" >&2
  exit 1
fi

node - "$NWA" "$CATALOGUE" "$FLASHER" "$VERSION_FICHIER" <<'NODE'
'use strict';
const fs = require('fs');
const path = require('path');
const crypto = require('crypto');

const [nwaPath, cataloguePath, flasherDir, versionPath] = process.argv.slice(2);
const racine = process.cwd();

// Réutilise la lecture ELF du flasheur (nom de l'app, sans dépendance externe).
require(path.join(racine, flasherDir, 'js', 'wasm-toolchain.js'));
require(path.join(racine, flasherDir, 'js', 'nwa-linker.js'));
const F = globalThis.RoseFlasher;

const bytes = fs.readFileSync(nwaPath);
const nom = F.appName(bytes) || path.basename(nwaPath, '.nwa');
const id = path.basename(nwaPath, '.nwa');
const fichier = path.relative(path.join(racine, flasherDir), nwaPath).split(path.sep).join('/');
const sha256 = crypto.createHash('sha256').update(bytes).digest('hex');
const taille = bytes.length;
const versionRose = fs.existsSync(versionPath) ? fs.readFileSync(versionPath, 'utf8').trim() : '0.0.0';

const source = fs.readFileSync(cataloguePath, 'utf8');
const debut = source.indexOf('// CATALOGUE:DEBUT');
const fin = source.indexOf('// CATALOGUE:FIN');
if (debut < 0 || fin < 0 || fin < debut) {
  console.error('erreur : marqueurs CATALOGUE:DEBUT / CATALOGUE:FIN absents de ' + cataloguePath);
  process.exit(1);
}

const q = (v) => "'" + String(v).replace(/\\/g, '\\\\').replace(/'/g, "\\'") + "'";
const bloc = [
  '// CATALOGUE:DEBUT (généré par scripts/sync_catalogue_flasher.sh)',
  '    {',
  '      ...ROSE_STUDIO,',
  '      id: ' + q(id) + ',',
  '      nom: ' + q(nom) + ',',
  '      fichier: ' + q(fichier) + ',',
  '      versionRose: ' + q(versionRose) + ',',
  '      sha256: ' + q(sha256) + ',',
  '      taille: ' + taille + ',',
  '    },',
  '    // CATALOGUE:FIN',
].join('\n');

fs.writeFileSync(cataloguePath, source.slice(0, debut) + bloc + source.slice(fin + '// CATALOGUE:FIN'.length));

const kio = (taille / 1024).toFixed(1);
console.log('catalogue mis à jour : ' + nom + ' (' + id + ')');
console.log('  fichier : ' + fichier);
console.log('  version : ' + versionRose);
console.log('  sha256  : ' + sha256);
console.log('  taille  : ' + taille + ' o (' + kio + ' Kio)');
NODE
