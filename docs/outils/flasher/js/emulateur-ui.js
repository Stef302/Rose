/* Rose Flasheur - interface de l'émulateur Thumb dans la page.
 *
 * Ouvre une fenêtre « TESTER EN LIGNE » : lie le .nwa choisi avec la même
 * chaîne que le flasheur (ld.wasm + eadk.o), puis exécute l'image dans
 * l'interpréteur Thumb (emulateur.js) avec l'EADK simulée (eadk-sim.js) :
 * écran 320x240 RGB565 sur canvas, clavier DOM + touches du clavier physique,
 * événements, luminosité sans effet.
 *
 * Aucun serveur : tout tourne dans le navigateur.
 */
(function (root) {
  'use strict';

  const LARGEUR = 320, HAUTEUR = 240;
  /* Mêmes adresses que le layout de développement du flasheur : la
   * trampoline est celle de l'en-tête userland (0x90020038 pour 26.4.2). */
  const LAYOUT = {
    flashStart: 0x90000000, flashLength: 0x800000,
    ramStart: 0x24000000, ramLength: 0x50000,
    trampolineStart: 0x90020038,
  };

  /* ── table des touches : nom DOM -> code eadk ── */
  const TOUCHES = {
    left: 0, up: 1, down: 2, right: 3, ok: 4, back: 5, home: 6,
    shift: 12, alpha: 13, xnt: 14, var: 15, toolbox: 16, backspace: 17,
    exp: 18, ln: 19, log: 20, imaginary: 21, comma: 22, power: 23,
    sine: 24, cosine: 25, tangent: 26, pi: 27, sqrt: 28, square: 29,
    seven: 30, eight: 31, nine: 32, left_parenthesis: 33, right_parenthesis: 34,
    four: 36, five: 37, six: 38, multiplication: 39, division: 40,
    one: 42, two: 43, three: 44, plus: 45, minus: 46,
    zero: 48, dot: 49, ee: 50, ans: 51, exe: 52,
    shift_left: 54, shift_up: 55, shift_down: 56, shift_right: 57,
    alpha_lock: 67, cut: 68, copy: 69, paste: 70, clear: 71,
    left_bracket: 72, right_bracket: 73, left_brace: 74, right_brace: 75,
    underscore: 76, sto: 77, arcsine: 78, arccosine: 79, arctangent: 80,
    equal: 81, lower: 82, greater: 83, colon: 122, semicolon: 123,
    double_quotes: 124, percent: 125, space: 154, question: 156, exclamation: 157,
  };
  const LETTRES_BASSES = {
    a: 126, b: 127, c: 128, d: 129, e: 130, f: 131, g: 132, h: 133,
    i: 134, j: 135, k: 136, l: 137, m: 138, n: 139, o: 140, p: 141,
    q: 142, r: 144, s: 145, t: 146, u: 147, v: 148, w: 150, x: 151,
    y: 152, z: 153,
  };
  const LETTRES_HAUTES = {
    a: 180, b: 181, c: 182, d: 183, e: 184, f: 185, g: 186, h: 187,
    i: 188, j: 189, k: 190, l: 191, m: 192, n: 193, o: 194, p: 195,
    q: 196, r: 198, s: 199, t: 200, u: 201, v: 202, w: 204, x: 205,
    y: 206, z: 207,
  };
  const PONCTUATION = {
    '+': 'plus', '-': 'minus', '*': 'multiplication', '/': 'division',
    '^': 'power', '(': 'left_parenthesis', ')': 'right_parenthesis',
    '=': 'equal', '>': 'greater', '<': 'lower', '{': 'left_brace',
    '}': 'right_brace', ' ': 'space', '[': 'left_bracket', ']': 'right_bracket',
    ',': 'comma', '.': 'dot', '!': 'exclamation', '%': 'percent',
    '_': 'underscore', ':': 'colon', ';': 'semicolon', '"': 'double_quotes',
  };
  const CHIFFRES = { 0: 'zero', 1: 'one', 2: 'two', 3: 'three', 4: 'four', 5: 'five', 6: 'six', 7: 'seven', 8: 'eight', 9: 'nine' };

  function codeTouche(key, shift) {
    if (CHIFFRES[key] !== undefined) return TOUCHES[CHIFFRES[key]];
    if (LETTRES_BASSES[key] !== undefined) return shift ? LETTRES_HAUTES[key] : LETTRES_BASSES[key];
    if (PONCTUATION[key] !== undefined) return TOUCHES[PONCTUATION[key]];
    return null;
  }

  /* ── état de la machine ── */
  let machine = null;

  function $(id) { return document.getElementById(id); }

  /* Rendu du tampon RGB565 vers le canvas visible. */
  function dessinerEcran(m) {
    const { ecran, ctx, image } = m;
    const px = ecran.pixels, d = image.data;
    for (let i = 0, j = 0; i < px.length; i++, j += 4) {
      const c = px[i];
      d[j] = ((c >> 11) & 31) * 255 / 31;
      d[j + 1] = ((c >> 5) & 63) * 255 / 63;
      d[j + 2] = (c & 31) * 255 / 31;
      d[j + 3] = 255;
    }
    ctx.putImageData(image, 0, 0);
  }

  /* Texte : peintre canvas de la page (police monospace). */
  function peintreCanvas(x, y, texte, grande, fg, bg, ecran) {
    const taille = grande ? 20 : 13;
    const largeur = grande ? 11 : 7;
    const haut = grande ? 20 : 13;
    if (bg) ecran.rectangle(x, y, largeur * texte.length, haut, bg);
    if (!texte) return;
    const off = document.createElement('canvas');
    off.width = Math.max(1, largeur * texte.length + 4);
    off.height = haut + 4;
    const c = off.getContext('2d');
    c.font = taille + 'px "DejaVu Sans Mono", ui-monospace, monospace';
    c.textBaseline = 'top';
    c.fillStyle = '#' + rgbHex(fg);
    c.fillText(texte, 0, 0);
    const im = c.getImageData(0, 0, off.width, off.height).data;
    for (let j = 0; j < off.height; j++) {
      for (let i = 0; i < off.width; i++) {
        const alpha = im[(j * off.width + i) * 4 + 3];
        if (!alpha) continue;
        const xx = x + i, yy = y + j;
        if (xx >= 0 && xx < LARGEUR && yy >= 0 && yy < HAUTEUR) {
          ecran.pixels[yy * LARGEUR + xx] = fg;
        }
      }
    }
  }
  function rgbHex(c) {
    const [r, g, b] = root.RoseFlasher.rgb565VersRgb(c);
    return [r, g, b].map((v) => v.toString(16).padStart(2, '0')).join('');
  }

  /* ── boucle d'exécution par tranches ── */
  function planifierTour(m, delai) {
    if (m.ferme) return;
    if (m.minuteur) { clearTimeout(m.minuteur); m.minuteur = null; }
    m.minuteur = setTimeout(() => { m.minuteur = null; tour(m); }, delai || 0);
  }

  function tour(m) {
    if (!m || m.ferme) return;
    const debut = performance.now();
    try {
      do {
        m.cpu.executer(20000);
      } while (!m.cpu.attente && performance.now() - debut < 14);
    } catch (e) {
      arreterSurErreur(m, e);
      return;
    }
    dessinerEcran(m);
    if (m.cpu.attente) {
      m.cpu.attente = false;
      etat('en attente d\'une touche');
      return; // reprendra sur événement ou après le délai
    }
    etat('en cours');
    planifierTour(m, 0);
  }

  function reprendre(m) {
    if (!m || m.ferme) return;
    if (m.minuteur) { clearTimeout(m.minuteur); m.minuteur = null; }
    if (!m.enMarche) { m.enMarche = true; }
    planifierTour(m, 0);
  }

  function etat(texte) {
    const el = $('emu-etat');
    if (el) el.textContent = texte;
  }

  function arreterSurErreur(m, e) {
    etat('arrêt : ' + (e && e.message ? e.message : e));
    m.enMarche = false;
    const err = m.cpu.erreur;
    if (err && root.console) {
      console.error('émulateur :', err.message, 'à 0x' + (err.adresse >>> 0).toString(16),
        'demi-mots 0x' + err.hw.toString(16));
    }
  }

  /* Touche pressée : file d'événements + réveil. */
  function envoyer(code) {
    const m = machine;
    if (!m || m.ferme || code == null) return;
    m.sim.evenement(code);
    if (!m.cpu.attente) return;
    reprendre(m);
  }

  /* ── ouverture / fermeture ── */
  async function ouvrirEmulateur(entree, bytes, assets) {
    if (!entree || !bytes) return;
    const boite = $('emulateur');
    if (!boite) return;
    fermerEmulateur();
    boite.hidden = false;
    $('emu-titre').textContent = entree.nom || 'Rose Studio';
    $('emu-sous-titre').textContent = 'test en ligne dans le navigateur · ' + (entree.versionRose ? 'v' + entree.versionRose : '');
    etat('liaison de l\'application…');
    const contexte = $('emu-canvas').getContext('2d');
    contexte.fillStyle = '#000';
    contexte.fillRect(0, 0, LARGEUR, HAUTEUR);
    try {
      const binaire = await root.RoseFlasher.linkApp(
        { ldWasm: assets.ldWasm, objcopyWasm: assets.objcopyWasm, eadkObject: assets.eadkObject },
        bytes, LAYOUT, {});
      const cpu = new root.RoseFlasher.Thumb(new root.RoseFlasher.Memoire());
      cpu.chargerBinaire(binaire, {
        flashBase: LAYOUT.flashStart, ramBase: LAYOUT.ramStart,
        ramTaille: LAYOUT.ramLength, flashTaille: LAYOUT.flashLength,
      });
      const ecran = new root.RoseFlasher.Ecran();
      ecran.peintreTexte = peintreCanvas;
      const m = {
        cpu, ecran, ctx: contexte, entree, bytes, assets,
        image: contexte.createImageData(LARGEUR, HAUTEUR),
        ferme: false, enMarche: false, minuteur: null,
      };
      m.sim = new root.RoseFlasher.EadkSim(cpu, {
        ecran, mode: 'navigateur',
        suspendre: (delai) => {
          /* Expiration du délai : l'OS rend l'événement « repos » (223),
           * puis la boucle reprend. Délai négatif = attendre une touche. */
          if (delai > 0) {
            m.minuteur = setTimeout(() => {
              m.minuteur = null;
              m.sim.evenement(223);
              tour(m);
            }, Math.min(delai, 2000));
          }
        },
      });
      m.sim.installerTrampoline(LAYOUT.trampolineStart, LAYOUT.flashStart + LAYOUT.flashLength - 16);
      machine = m;
      etat('démarrage…');
      planifierTour(m, 0);
    } catch (e) {
      etat('impossible : ' + (e && e.message ? e.message : e));
    }
  }

  function fermerEmulateur() {
    const m = machine;
    if (m) {
      m.ferme = true;
      if (m.minuteur) clearTimeout(m.minuteur);
    }
    machine = null;
    const boite = $('emulateur');
    if (boite) boite.hidden = true;
  }

  /* ── clavier physique ── */
  function surTouche(e) {
    if (!machine || machine.ferme) return;
    const shift = e.shiftKey;
    let code = null;
    switch (e.key) {
      case 'ArrowLeft': code = shift ? TOUCHES.shift_left : TOUCHES.left; break;
      case 'ArrowUp': code = shift ? TOUCHES.shift_up : TOUCHES.up; break;
      case 'ArrowDown': code = shift ? TOUCHES.shift_down : TOUCHES.down; break;
      case 'ArrowRight': code = shift ? TOUCHES.shift_right : TOUCHES.right; break;
      case 'Enter': code = e.ctrlKey ? TOUCHES.exe : TOUCHES.ok; break;
      case 'Escape': code = TOUCHES.back; break;
      case 'Backspace': code = TOUCHES.backspace; break;
      case 'Delete': code = TOUCHES.clear; break;
      case 'Home': code = TOUCHES.home; break;
      default:
        code = codeTouche(e.key.length === 1 ? e.key.toLowerCase() : e.key, shift);
    }
    if (code == null) return;
    e.preventDefault();
    envoyer(code);
  }

  /* ── clavier de la page ── */
  const RANGEE_1 = [
    ['◀', 'left'], ['▲', 'up'], ['▼', 'down'], ['▶', 'right'],
    ['OK', 'ok'], ['EXE', 'exe'], ['BACK', 'back'], ['⌂', 'home'],
  ];
  const RANGEE_2 = [
    ['SHIFT', 'shift'], ['ALPHA', 'alpha'], ['x,n,t', 'xnt'], ['var', 'var'],
    ['TOOLBOX', 'toolbox'], ['⌫', 'backspace'], ['CLEAR', 'clear'],
  ];
  const RANGEE_3 = [
    ['7', 'seven'], ['8', 'eight'], ['9', 'nine'], ['(', 'left_parenthesis'], [')', 'right_parenthesis'],
    ['4', 'four'], ['5', 'five'], ['6', 'six'], ['×', 'multiplication'], ['÷', 'division'],
    ['1', 'one'], ['2', 'two'], ['3', 'three'], ['+', 'plus'], ['-', 'minus'],
    ['0', 'zero'], ['.', 'dot'], ['×10^x', 'ee'], ['ans', 'ans'], ['=', 'equal'],
  ];
  const RANGEE_4 = [
    ['[', 'left_bracket'], [']', 'right_bracket'], ['{', 'left_brace'], ['}', 'right_brace'],
    [',', 'comma'], ['<', 'lower'], ['>', 'greater'], ['^', 'power'], ['_', 'underscore'],
    [':', 'colon'], [';', 'semicolon'], ['"', 'double_quotes'], ['!', 'exclamation'], ['%', 'percent'],
    ['espace', 'space'], ['√', 'sqrt'], ['π', 'pi'], ['x²', 'square'], ['e^x', 'exp'],
  ];

  function construireClavier() {
    const zone = $('emu-clavier');
    if (!zone || zone.dataset.pret) return;
    zone.dataset.pret = '1';
    const groupes = [
      { classe: 'emu-pad', touches: RANGEE_1 },
      { classe: 'emu-pad', touches: RANGEE_2 },
      { classe: 'emu-touches', touches: RANGEE_3 },
      { classe: 'emu-touches', touches: RANGEE_4 },
    ];
    for (const g of groupes) {
      const div = document.createElement('div');
      div.className = g.classe;
      for (const [libelle, nom] of g.touches) {
        const b = document.createElement('button');
        b.type = 'button';
        b.className = 'emu-touche';
        b.textContent = libelle;
        b.dataset.touche = nom;
        b.addEventListener('click', () => envoyer(TOUCHES[nom]));
        div.appendChild(b);
      }
      zone.appendChild(div);
    }
  }

  function initialiserEmulateur() {
    const boite = $('emulateur');
    if (!boite) return;
    construireClavier();
    $('emu-fermer').addEventListener('click', fermerEmulateur);
    boite.addEventListener('click', (e) => { if (e.target === boite) fermerEmulateur(); });
    document.addEventListener('keydown', (e) => {
      if (boite.hidden) return;
      if (e.key === 'Escape' && !machine) { fermerEmulateur(); return; }
      surTouche(e);
    });
    if ($('emu-relancer')) {
      $('emu-relancer').addEventListener('click', () => {
        const m = machine;
        if (!m) return;
        ouvrirEmulateur(m.entree, m.bytes, m.assets);
      });
    }
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.ouvrirEmulateur = ouvrirEmulateur;
  root.RoseFlasher.fermerEmulateur = fermerEmulateur;
  root.RoseFlasher.initialiserEmulateur = initialiserEmulateur;
  root.RoseFlasher.TOUCHES_EADK = TOUCHES;
  root.RoseFlasher.LETTRES_BASSES_EADK = LETTRES_BASSES;
})(typeof globalThis !== 'undefined' ? globalThis : this);
