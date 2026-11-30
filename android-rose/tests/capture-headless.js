// Capture headless des écrans Rose Android (vérification visuelle du rouge).
// Usage : node android-rose/tests/capture-headless.js
// Dépendance OPTIONELLE : Playwright déjà installé sur cette machine.
const { chromium } = require('/home/clausake/cookdrive-project/node_modules/playwright');
const path = require('path');
const fs = require('fs');

const pageHtml = path.join(__dirname, '..', '..', 'android', 'app', 'src', 'main', 'assets', 'rose', 'index.html');
const sortie = process.env.CAPTURE_DIR || '/tmp/opencode';
const executable = '/home/clausake/.cache/ms-playwright/chromium_headless_shell-1248/chrome-headless-shell-linux-arm64/chrome-headless-shell';

(async () => {
  fs.mkdirSync(sortie, { recursive: true });
  const navigateur = await chromium.launch({ headless: true, executablePath: executable });
  const page = await navigateur.newPage({ viewport: { width: 412, height: 915 }, deviceScaleFactor: 1 });
  const erreurs = [];
  page.on('pageerror', e => erreurs.push(String(e)));
  await page.goto('file://' + pageHtml);
  await page.waitForSelector('[data-widget="ed:code"]', { timeout: 10000 });

  const sombre = await page.$eval('.c-accent', e => getComputedStyle(e).color);
  await page.screenshot({ path: path.join(sortie, 'rose-editeur-sombre.png'), fullPage: true });
  // La barre d'onglets est masquée par défaut : on change d'écran via le pont,
  // pas par un clic sur un bouton devenu invisible.
  await page.evaluate(() => window.pont.agir('nav:4', ''));
  await page.screenshot({ path: path.join(sortie, 'rose-apropos-sombre.png'), fullPage: true });
  const titres = await page.$$eval('.c-accent', els => els.map(e => ({
    texte: e.textContent.trim().slice(0, 40), couleur: getComputedStyle(e).color
  })));
  await page.click('[data-widget="ap:theme"]');
  const clair = await page.$eval('.c-accent', e => getComputedStyle(e).color);
  await page.screenshot({ path: path.join(sortie, 'rose-apropos-clair.png'), fullPage: true });

  await page.evaluate(() => { window.pont.input('Votre nom ?'); });
  const boite = await page.$('#pont-saisie');
  await page.screenshot({ path: path.join(sortie, 'rose-input.png') });
  if (boite) {
    await page.fill('#pont-saisie input', 'Claude');
    await page.click('#pont-saisie button:nth-of-type(1)');
  }
  console.log(JSON.stringify({ sombre, clair, titres, boiteSaisie: !!boite, erreurs }, null, 2));
  await navigateur.close();
})().catch(e => { console.error(e); process.exit(1); });
