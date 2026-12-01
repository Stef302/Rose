/* ═══════════════════════════════════════════════════════════════════════════
   PONT HÔTE — ajouté au JS généré par `rose transpile --cible js`.
   Ce fichier est VOLONTAIREMENT générique : il ne contient AUCUN écran,
   AUCUN libellé métier, AUCUNE règle de navigation. Services fournis :
     • instancier le moteur Rose WASM fourni en base64 par le shell Android ;
     • mettre à jour ce module depuis une URL configurable, avec vérification
       d'empreinte sha256 avant remplacement atomique, statut visible et repli
       explicite sur l'asset embarqué (JAMAIS de repli silencieux) ;
     • fournir une vraie saisie utilisateur input() via un widget DOM ;
     • gérer plusieurs fichiers .rose dans localStorage + résolution de
       `importer "nom.rose"` (pré-processing JS avant le WASM) ;
     • rendre une table de widgets Rose en DOM ;
     • utilitaires testables (copier, recherche, lignes, stats).
   Toute la logique applicative est dans app.rose (voir le doc).
   ═══════════════════════════════════════════════════════════════════════════ */
(function () {
  'use strict';

  // `globalThis` n'existe pas dans les WebView anciennes (avant Chrome 71).
  // Un accès direct à `globalThis.pont` y levait une ReferenceError AVANT le
  // premier rendu : #racine restait vide (écran blank). On prend window en
  // repli, puis this comme dernier recours.
  var hote = (typeof globalThis !== 'undefined') ? globalThis
    : (typeof window !== 'undefined' ? window : this);

  var racine = (typeof document !== 'undefined') ? document.getElementById('racine') : null;
  var noeuds = Object.create(null);
  var pret = false;
  var compteur = 0;
  var enAttente = Object.create(null);
  var STOCKAGE = 'rose-android-rose.v1';
  var REGLAGES = 'rose-android-reglages.v1';
  var WASM_STOCKAGE = 'rose-android-wasm.v1'; // { base64, sha256, source, date }
  var DELAI_SAISIE_MS = 30000;
  var verificationAutoLancee = false;

  // Valeurs par défaut : miroir de res/values/strings.xml. La coque Java les
  // lit au démarrage via pont.reglagesWasm() et peut les remplacer.
  var DEFAUT = {
    urlWasm: 'https://stef302.github.io/Rose/telechargements/rose-wasm.wasm',
    urlChecksums: 'https://raw.githubusercontent.com/Stef302/Rose/main/docs/telechargements/SHA256SUMS',
    shaAttendu: 'c6a6f9e00036b8ebbbf14d496fbf29619546f217f60fe93ab0dcfcb5046502fe',
    majAuto: true
  };

  // ── Stockage local : service d'hôte générique, pas une règle métier ──────

  function lireStockage() {
    try {
      var brut = (typeof localStorage !== 'undefined') && localStorage.getItem(STOCKAGE);
      return brut ? JSON.parse(brut) : {};
    } catch (e) { return {}; }
  }

  function ecrireStockage(obj) {
    try {
      if (typeof localStorage !== 'undefined') localStorage.setItem(STOCKAGE, JSON.stringify(obj));
    } catch (e) { /* stockage indisponible : on continue en mémoire */ }
  }

  function lireReglages() {
    var r = {};
    try {
      var brut = (typeof localStorage !== 'undefined') && localStorage.getItem(REGLAGES);
      if (brut) r = JSON.parse(brut) || {};
    } catch (e) { r = {}; }
    return {
      urlWasm: typeof r.urlWasm === 'string' && r.urlWasm ? r.urlWasm : DEFAUT.urlWasm,
      urlChecksums: typeof r.urlChecksums === 'string' && r.urlChecksums ? r.urlChecksums : DEFAUT.urlChecksums,
      shaAttendu: typeof r.shaAttendu === 'string' && r.shaAttendu ? r.shaAttendu : DEFAUT.shaAttendu,
      majAuto: r.majAuto !== false
    };
  }

  function ecrireReglages(r) {
    try {
      if (typeof localStorage !== 'undefined') localStorage.setItem(REGLAGES, JSON.stringify(r));
    } catch (e) { /* stockage indisponible */ }
  }

  function synchroniserFichiers() {
    var obj = lireStockage();
    var noms = Object.keys(obj).sort();
    var cles = rList.apply(null, noms);
    var vals = rList.apply(null, noms.map(function (n) { return String(obj[n]); }));
    v_definir_fichiers(v_etat, rTableFrom(cles, vals));
    var total = noms.reduce(function (a, n) { return a + String(obj[n]).length; }, 0);
    var lignes = noms.reduce(function (a, n) {
      return a + String(obj[n]).split('\n').length;
    }, 0);
    v_definir_stats_fichiers(v_etat, noms.length + ' fichier(s) · ' + total + ' caractère(s) · ' + lignes + ' ligne(s)');
  }

  function statutWasm(texte) {
    v_definir_maj_statut(v_etat, String(texte));
    rendre();
  }

  function afficherReglages() {
    var r = lireReglages();
    v_definir_reglages_maj(v_etat, r.urlWasm, r.urlChecksums, r.shaAttendu);
  }

  // ── Empreinte SHA-256 (WebCrypto + repli JS pur pour Node/WebView ancienne)

  /** Parse un fichier de checksums : accepte "sha256  rose-wasm.wasm" (format
   *  GNU coreutils, deux espaces), "sha256 *rose-wasm.wasm" (binaire), une
   *  ligne "hex" nue, ou un JSON {"rose-wasm.wasm":"hex"}. Renvoie la
   *  première empreinte 64 hex dont le nom (si fourni) contient "wasm". */
  function parserChecksums(texte) {
    var t = String(texte || '').trim();
    if (!t) return null;
    var json = null;
    try { json = JSON.parse(t); } catch (e) { /* pas du JSON */ }
    if (json && typeof json === 'object') {
      var nomsJson = Object.keys(json);
      for (var ci = 0; ci < nomsJson.length; ci++) {
        var v = json[nomsJson[ci]];
        if (/^[0-9a-fA-F]{64}$/.test(String(v))) return String(v).toLowerCase();
      }
      return null;
    }
    var lignes = t.split(/\r?\n/);
    for (var i = 0; i < lignes.length; i++) {
      var ligne = lignes[i].trim();
      if (!ligne || /^#/.test(ligne)) continue;
      var m = ligne.match(/^([0-9a-fA-F]{64})\s+[*]?([^\s]+)$/);
      if (m) {
        // On préfère une ligne dont le nom est lié au WASM, mais on accepte
        // aussi une ligne nue (un seul fichier dans le manifeste).
        if (/wasm/i.test(m[2]) || lignes.length === 1) return m[1].toLowerCase();
        continue;
      }
      if (/^[0-9a-fA-F]{64}$/.test(ligne) && lignes.length === 1) return ligne.toLowerCase();
    }
    return null;
  }

  /** SHA-256 d'un Uint8Array. WebCrypto est asynchrone ; le repli synchrone
   *  sert les WebView sans crypto.subtle et les tests Node sans polyfill. */
  function sha256Octets(octets) {
    var crypto = hote.crypto || hote.msCrypto;
    if (crypto && crypto.subtle && crypto.subtle.digest) {
      try {
        return crypto.subtle.digest('SHA-256', octets).then(function (buf) {
          return hex(new Uint8Array(buf));
        });
      } catch (e) { /* repli ci-dessous */ }
    }
    return Promise.resolve(hex(sha256JS(octets)));
  }

  function hex(tableau) {
    var s = '';
    for (var i = 0; i < tableau.length; i++) s += ('0' + tableau[i].toString(16)).slice(-2);
    return s;
  }

  // Implémentation compacte mais exacte de SHA-256 (repli sans WebCrypto).
  function sha256JS(bytes) {
    var K = [0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
      0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
      0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
      0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
      0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
      0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
      0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
      0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2];
    var H = [0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19];
    var len = bytes.length;
    var avec = new Uint8Array(((len + 9 + 63) >> 6) << 6);
    avec.set(bytes); avec[len] = 0x80;
    var dv = new DataView(avec.buffer);
    dv.setUint32(avec.length - 4, (len * 8) >>> 0, false);
    dv.setUint32(avec.length - 8, Math.floor(len / 0x20000000), false);
    var w = new Uint32Array(64);
    for (var off = 0; off < avec.length; off += 64) {
      for (var i = 0; i < 16; i++) w[i] = dv.getUint32(off + i * 4, false);
      for (var j = 16; j < 64; j++) {
        var s0 = w[j-15], s1 = w[j-2];
        var r0 = ((s0 >>> 7) | (s0 << 25)) ^ ((s0 >>> 18) | (s0 << 14)) ^ (s0 >>> 3);
        var r1 = ((s1 >>> 17) | (s1 << 15)) ^ ((s1 >>> 19) | (s1 << 13)) ^ (s1 >>> 10);
        w[j] = (w[j-16] + r0 + w[j-7] + r1) >>> 0;
      }
      var a=H[0],b=H[1],c=H[2],d=H[3],e=H[4],f=H[5],g=H[6],h=H[7];
      for (var k = 0; k < 64; k++) {
        var S1 = ((e >>> 6)|(e << 26)) ^ ((e >>> 11)|(e << 21)) ^ ((e >>> 25)|(e << 7));
        var ch = (e & f) ^ (~e & g);
        var t1 = (h + S1 + ch + K[k] + w[k]) >>> 0;
        var S0 = ((a >>> 2)|(a << 30)) ^ ((a >>> 13)|(a << 19)) ^ ((a >>> 22)|(a << 10));
        var maj = (a & b) ^ (a & c) ^ (b & c);
        var t2 = (S0 + maj) >>> 0;
        h=g; g=f; f=e; e=(d+t1)>>>0; d=c; c=b; b=a; a=(t1+t2)>>>0;
      }
      H[0]=(H[0]+a)>>>0; H[1]=(H[1]+b)>>>0; H[2]=(H[2]+c)>>>0; H[3]=(H[3]+d)>>>0;
      H[4]=(H[4]+e)>>>0; H[5]=(H[5]+f)>>>0; H[6]=(H[6]+g)>>>0; H[7]=(H[7]+h)>>>0;
    }
    var out = new Uint8Array(32), od = new DataView(out.buffer);
    for (var q = 0; q < 8; q++) od.setUint32(q * 4, H[q], false);
    return out;
  }

  function octetsDepuisBase64(base64) {
    var binaire = atob(base64);
    var octets = new Uint8Array(binaire.length);
    for (var i = 0; i < binaire.length; i++) octets[i] = binaire.charCodeAt(i);
    return octets;
  }

  // ── Moteur WASM : fourni par la coque Android (base64 par morceaux) ──────

  var base64Embarque = null;

  function installerWasm(base64, origine) {
    var octets = octetsDepuisBase64(base64);
    return WebAssembly.instantiate(octets, {}).then(function (r) {
      Rose.configure({ instance: r.instance });
      pret = true;
      if (typeof window !== 'undefined') window.roseOctets = null;
      var version = Rose.version();
      v_definir_versions(v_etat, 'CLI Rose 0.1.98 | moteur WASM ' + version + ' (' + origine + ')');
      v_pret(v_etat, 'Moteur WASM ' + version + ' prêt (' + origine + ').');
      rendre();
      return version;
    });
  }

  function roseInitialiser(base64) {
    base64Embarque = base64;
    // Au démarrage suivant, on utilise le module TÉLÉCHARGÉ s'il est encore
    // valide (empreinte vérifiée deux fois : fichier local + réglage courant).
    // Sinon : repli sur l'asset embarqué, avec raison affichée.
    var stocke = wasmStocke();
    if (!stocke) return installerWasm(base64, 'asset embarqué').catch(erreurInit);
    return sha256Octets(octetsDepuisBase64(stocke.base64)).then(function (sha) {
      var r = lireReglages();
      if (sha === stocke.sha256 && sha === r.shaAttendu) {
        return installerWasm(stocke.base64, 'module local (' + sha.slice(0, 12) + ')');
      }
      statutWasm('Module local ignoré — empreinte ' + sha
        + ' ≠ ' + r.shaAttendu + ' ; repli sur l’asset embarqué.');
      return installerWasm(base64, 'repli embarqué');
    }).catch(erreurInit);
  }

  function erreurInit(e) {
    var detail = (e && e.message) ? e.message : String(e);
    v_echec(v_etat, 'initialisation WASM : ' + detail);
    rendre();
    throw e;
  }

  /** Erreur remontée par la coque Java (asset illisible, WASM vide…). */
  function erreurInitialisation(texte) {
    v_echec(v_etat, String(texte));
    v_definir_maj_statut(v_etat, 'Mise à jour impossible : ' + texte);
    rendre();
  }

  // ── Mise à jour auto depuis le site ─────────────────────────────────────

  /** Télécharge, VÉRIFIE puis remplace le module de façon atomique.
   *  Aucun fallback silencieux : chaque échec est affiché avec sa raison. */
  function verifierMiseAJour(automatique) {
    var r = lireReglages();
    if (!r.majAuto && automatique) {
      statutWasm('Mise à jour automatique désactivée.');
      return Promise.resolve(false);
    }
    statutWasm('Mise à jour : téléchargement du checksum…');
    return recupererTexte(r.urlChecksums).then(function (texteChecksums) {
      var attendu = parserChecksums(texteChecksums) || r.shaAttendu;
      statutWasm('Mise à jour : téléchargement du moteur (' + attendu.slice(0, 12) + '…)');
      return recupererOctets(r.urlWasm).then(function (octets) {
        return sha256Octets(octets).then(function (obtenu) {
          if (obtenu !== attendu) {
            var msg = 'Empreinte invalide — attendu ' + attendu + ', reçu ' + obtenu
              + '. Moteur embarqué conservé (aucun remplacement).';
            statutWasm('ÉCHEC : ' + msg);
            return false;
          }
          // Écriture atomique : une seule clé localStorage écrite en entier,
          // et le module n'est installé en mémoire qu'APRÈS validation.
          if (typeof localStorage !== 'undefined') {
            localStorage.setItem(WASM_STOCKAGE, JSON.stringify({
              base64: b64(octets), sha256: obtenu, source: r.urlWasm, date: new Date().toISOString()
            }));
          }
          // Le réglage suit le module vérifié pour qu'il soit reconnu au
          // démarrage suivant (sinon le module local serait rejeté à tort).
          r.shaAttendu = obtenu;
          ecrireReglages(r);
          afficherReglages();
          return installerWasm(b64(octets), 'site (' + obtenu.slice(0, 12) + ')').then(function () {
            statutWasm('Moteur mis à jour depuis le site — sha256 ' + obtenu + ' vérifié.');
            return true;
          });
        });
      });
    }).catch(function (e) {
      var raison = (e && e.message) ? e.message : String(e);
      // Repli EXPLICITE sur l'asset embarqué, jamais silencieux.
      statutWasm('ÉCHEC du téléchargement (' + raison + ') — repli sur le moteur embarqué.');
      if (base64Embarque && !pret) {
        return installerWasm(base64Embarque, 'repli embarqué').then(function () { return false; },
          function (e2) { statutWasm('Repli impossible : ' + e2); return false; });
      }
      return Promise.resolve(false);
    });
  }

  function b64(octets) {
    var s = '';
    for (var i = 0; i < octets.length; i++) s += String.fromCharCode(octets[i]);
    return btoa(s);
  }

  function recupererTexte(url) {
    return recupererOctets(url).then(function (o) {
      if (typeof TextDecoder !== 'undefined') return new TextDecoder('utf-8').decode(o);
      var s = ''; for (var i = 0; i < o.length; i++) s += String.fromCharCode(o[i]); return s;
    });
  }

  function recupererOctets(url) {
    if (typeof fetch !== 'function') return Promise.reject(new Error('fetch indisponible'));
    return fetch(url, { cache: 'no-store' }).then(function (rep) {
      if (!rep.ok) throw new Error('HTTP ' + rep.status + ' pour ' + url);
      if (rep.arrayBuffer) return rep.arrayBuffer().then(function (b) { return new Uint8Array(b); });
      if (rep.blob) return rep.blob().then(function (b) { return b.arrayBuffer(); }).then(function (b) { return new Uint8Array(b); });
      throw new Error('réponse sans arrayBuffer');
    });
  }

  /** Restaure le module téléchargé au démarrage suivant (si présent). */
  function wasmStocke() {
    try {
      var brut = (typeof localStorage !== 'undefined') && localStorage.getItem(WASM_STOCKAGE);
      if (!brut) return null;
      var o = JSON.parse(brut);
      return (o && typeof o.base64 === 'string' && /^[0-9a-f]{64}$/.test(o.sha256)) ? o : null;
    } catch (e) { return null; }
  }

  // ── `importer "nom.rose"` depuis les fichiers localStorage ──────────────
  // Le WASM embarqué n'a pas d'accès au stockage WebView : il échoue sur
  // `importer` (fichier inexistant). Le pont résout les imports en JS AVANT
  // d'appeler le moteur, en concaténant les sources (sémantique Rose :
  // l'import injecte le code du fichier). Profondeur max 8, cycle détecté.
  function resoudreImports(code, visible) {
    var fichiers = lireStockage();
    var deja = Object.create(null);
    function aller(src, profondeur) {
      if (profondeur > 8) throw new Error('importer : profondeur maximale dépassée');
      return src.replace(/importer\s+"([^"]+\.rose)"\s*/g, function (tout, nom) {
        if (deja[nom]) throw new Error('importer : cycle détecté sur ' + nom);
        if (typeof fichiers[nom] !== 'string') {
          if (visible) statutWasm('importer : fichier "' + nom + '" introuvable (non résolu).');
          return tout; // laissé au moteur : son erreur sera affichée normalement
        }
        deja[nom] = true;
        var corps = aller(fichiers[nom], profondeur + 1);
        deja[nom] = false;
        return corps + '\n';
      });
    }
    try { return { code: aller(code, 0), avertissement: '' }; }
    catch (e) { return { code: code, avertissement: e.message }; }
  }

  /** Remplace `input("invite")` dans un source Rose par une chaîne littérale
   *  fournie par l'utilisateur. Le WASM n'a AUCUN callback d'entrée : c'est le
   *  pont qui demande la valeur via le widget DOM, puis qui réécrit le source.
   *  Aucune valeur n'est simulée : si l'utilisateur annule ou si le délai
   *  expire, la promesse est REJETÉE avec une raison explicite. */
  function substituerSaisies(code, fournisseur) {
    var invites = [];
    var valeurs = [];
    var motif = /(^|[^A-Za-z0-9_$])input\s*\(\s*("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')?\s*\)/g;
    var transforme = String(code).replace(motif, function (tout, avant, chaine) {
      var invite = 'Saisie';
      if (chaine) {
        try {
          invite = chaine.charAt(0) === '"'
            ? JSON.parse(chaine)
            : chaine.slice(1, -1).replace(/\\'/g, "'").replace(/\\\\/g, '\\');
        } catch (e) { invite = chaine.slice(1, -1); }
      }
      var marqueur = '§IN' + invites.length + '§';
      invites.push(String(invite));
      return avant + marqueur;
    });
    return new Promise(function (resoudre, rejeter) {
      var i = 0;
      function suivant() {
        if (i >= invites.length) {
          resoudre(transforme.replace(/§IN(\d+)§/g, function (_, n) {
            return JSON.stringify(String(valeurs[Number(n)]));
          }));
          return;
        }
        Promise.resolve().then(function () { return fournisseur(invites[i]); }).then(
          function (v) { valeurs[i] = v; i++; suivant(); },
          rejeter
        );
      }
      suivant();
    });
  }

  /** Lance une intention `executer` produite par Rose. */
  function roseExecuter(code, methode) {
    if (!pret) {
      v_echec(v_etat, 'moteur WASM non initialisé');
      rendre();
      return;
    }
    var f = Rose[methode];
    if (typeof f !== 'function') {
      v_echec(v_etat, 'méthode inconnue : ' + methode);
      rendre();
      return;
    }
    var resolu = resoudreImports(code, true);
    if (resolu.avertissement) {
      v_echec(v_etat, resolu.avertissement);
      rendre();
      return;
    }
    var debut = (typeof performance !== 'undefined' && performance.now)
      ? performance.now() : Date.now();
    var id = 'cmd' + (++compteur);
    enAttente[id] = { debut: debut, code: code, methode: methode };
    substituerSaisies(resolu.code, function (invite) {
      return demanderSaisie(invite, 30);
    }).then(function (codePret) {
      return f(codePret);
    }).then(
      function (texte) { onResultat(id, texte, ''); },
      function (erreur) {
        var detail = (erreur && erreur.message) ? erreur.message : String(erreur);
        onResultat(id, '', 'saisie : ' + detail);
      }
    );
  }

  /** Callback du moteur : Rose décide de la mise en forme (v_resultat). */
  function onResultat(id, texte, erreur) {
    var req = enAttente[id] || { debut: 0, code: '', methode: 'execute' };
    delete enAttente[id];
    var fin = (typeof performance !== 'undefined' && performance.now)
      ? performance.now() : Date.now();
    var meta = Math.max(0, Math.round(fin - req.debut)) + ' ms';
    var affiche = erreur ? ('Rose : erreur — ' + erreur) : texte;
    v_resultat(v_etat, req.code, affiche, meta, req.methode);
    rendre();
  }

  // ── Saisie utilisateur input() — valeur réelle, timeout/refus explicite ──

  var saisieEnCours = null;

  /** Promesse résolue par un vrai clic utilisateur. `refuser()` rejette avec
   *  une raison visible. Le bouton « Annuler » et le timeout font échouer
   *  explicitement : aucune valeur n'est simulée. */
  function demanderSaisie(invite, secondes) {
    if (saisieEnCours) {
      return Promise.reject(new Error('une saisie est déjà en cours'));
    }
    if (typeof document === 'undefined' || !racine) {
      return Promise.reject(new Error('saisie indisponible (pas de DOM)'));
    }
    var delai = (typeof secondes === 'number' && secondes > 0)
      ? secondes * 1000 : DELAI_SAISIE_MS;
    return new Promise(function (resoudre, rejeter) {
      var boite = document.createElement('div');
      boite.id = 'pont-saisie';
      var titre = document.createElement('div');
      titre.textContent = String(invite || 'Saisie');
      var champ = document.createElement('input');
      champ.type = 'text';
      champ.autocomplete = 'off';
      var envoyer = document.createElement('button');
      envoyer.textContent = 'Envoyer';
      var annuler = document.createElement('button');
      annuler.textContent = 'Annuler';
      var horloge = null;
      var termine = false;
      function finir(valeur, erreur) {
        if (termine) return;
        termine = true;
        if (horloge) clearTimeout(horloge);
        if (boite.parentNode) boite.parentNode.removeChild(boite);
        saisieEnCours = null;
        if (erreur) rejeter(new Error(erreur)); else resoudre(valeur);
      }
      envoyer.addEventListener('click', function () { finir(champ.value, null); });
      annuler.addEventListener('click', function () { finir(null, 'saisie annulée par l’utilisateur'); });
      champ.addEventListener('keydown', function (e) {
        if (e.key === 'Enter') finir(champ.value, null);
        if (e.key === 'Escape') finir(null, 'saisie annulée par l’utilisateur');
      });
      boite.appendChild(titre); boite.appendChild(champ);
      boite.appendChild(envoyer); boite.appendChild(annuler);
      document.body.appendChild(boite);
      champ.focus();
      horloge = setTimeout(function () {
        finir(null, 'saisie expirée après ' + Math.round(delai / 1000) + ' s');
      }, delai);
      saisieEnCours = { refuser: function (raison) {
        finir(null, 'saisie refusée : ' + (raison || 'raison non précisée'));
      } };
    });
  }

  /** API exposée au code Rose via `Rose.input()` (voir rose-wasm.js : on
   *  ajoute la fonction au global Rose, le moteur WASM n'a pas de callback
   *  d'entrée : le JS hôte fournit la valeur). */
  function inputRose(invite, secondes) {
    return demanderSaisie(invite, secondes).then(function (v) {
      v_confirmer_saisie(v_etat, 'Saisie reçue : ' + v);
      rendre();
      return v;
    }, function (e) {
      var msg = (e && e.message) ? e.message : String(e);
      v_confirmer_saisie(v_etat, 'Saisie échouée : ' + msg);
      rendre();
      throw e;
    });
  }

  // ── Rendu générique d'une table de widgets Rose ──────────────────────────

  var CLASSES_COULEUR = {
    accent: 'c-accent', rouge: 'c-rouge', vert: 'c-vert',
    bleu: 'c-bleu', gris: 'c-gris', neutre: 'c-neutre'
  };

  function classe(widget, extra) {
    var c = CLASSES_COULEUR[rGet(widget, 'couleur')] || 'c-neutre';
    return c + (extra ? ' ' + extra : '');
  }

  function texteRiche(pre, chaine) {
    if (!pre) return;
    pre.textContent = '';
    var morceaux = String(chaine).split(/§([AMDNCSTOF])/);
    for (var i = 0; i < morceaux.length; i += 2) {
      var t = morceaux[i], code = morceaux[i + 1];
      if (!t) continue;
      if (code) {
        var s = document.createElement('span');
        s.className = 'rich-' + code;
        s.textContent = t;
        pre.appendChild(s);
      } else {
        pre.appendChild(document.createTextNode(t));
      }
    }
  }

  function creer(widget, id) {
    var type = rGet(widget, 'type');
    var noeud;
    if (type === 'titre') {
      noeud = document.createElement('h2');
      noeud.className = classe(widget, 'w-titre');
    } else if (type === 'texte') {
      noeud = document.createElement('p');
      noeud.className = classe(widget, 'w-texte');
    } else if (type === 'bouton') {
      noeud = document.createElement('button');
      noeud.className = classe(widget, id.indexOf('nav:') === 0 ? 'w-nav' : 'w-bouton');
      noeud.addEventListener('click', function () {
        agir(rGet(widget, 'id'), '');
      });
    } else if (type === 'zone') {
      noeud = document.createElement('textarea');
      noeud.className = classe(widget, 'w-zone');
      noeud.rows = 10;
      noeud.spellcheck = false;
      noeud.addEventListener('input', function () {
        agir('saisie:' + rGet(widget, 'id'), noeud.value);
      });
      // Les clés de la vue sont `ap:url`, `ed:recherche`, … (et non les ids
      // internes du widget) : sans ce test les champs de réglage occupaient
      // 10 lignes chacun et repoussaient les boutons hors de l'écran.
      if (id === 'ap:url' || id === 'ap:checksum' || id === 'ap:shaattendu'
          || id === 'ed:recherche') {
        noeud.rows = 2;
      }
    } else if (type === 'pre') {
      noeud = document.createElement('pre');
      noeud.className = classe(widget, 'w-pre');
      if (id === 'apercu') {
        var conteneur = document.createElement('div');
        conteneur.className = 'w-colonnes';
        var gouttiere = document.createElement('div');
        gouttiere.className = 'w-lignes';
        conteneur.appendChild(gouttiere);
        conteneur.appendChild(noeud);
        noeud = conteneur;
        noeud._gouttiere = gouttiere;
        noeud._estPre = true;
      }
    } else {
      noeud = document.createElement('hr');
      noeud.className = 'w-sep';
    }
    noeud.setAttribute('data-widget', id);
    return noeud;
  }

  function maj(widget, noeud) {
    var type = rGet(widget, 'type');
    var texte = String(rGet(widget, 'texte'));
    if (type === 'zone') {
      if (noeud.value !== texte && document.activeElement !== noeud) noeud.value = texte;
    } else if (type === 'pre') {
      var cible = noeud._estPre ? noeud.children[1] : noeud;
      texteRiche(cible, texte);
      if (noeud._gouttiere) {
        var n = Math.max(1, texte.split('\n').length);
        var s = '';
        for (var i = 1; i <= n; i++) s += (i > 1 ? '\n' : '') + i;
        noeud._gouttiere.textContent = rGet(v_etat, 'afficherlignes') ? s : '';
        noeud._gouttiere.style.display = rGet(v_etat, 'afficherlignes') ? '' : 'none';
      }
    } else if (type !== 'separateur') {
      if (noeud.textContent !== texte) noeud.textContent = texte;
    }
  }

  function rendre() {
    if (!racine) return;
    var vue = v_vue(v_etat, rGet(v_etat, 'code'), rGet(v_etat, 'fichiers'));
    var ids = rKeys(vue);
    var presents = Object.create(null);
    for (var i = 0; i < ids.length; i++) {
      var id = ids[i];
      var widget = rGet(vue, id);
      presents[id] = true;
      var noeud = noeuds[id];
      if (!noeud) {
        noeud = creer(widget, id);
        noeuds[id] = noeud;
        racine.appendChild(noeud);
      }
      maj(widget, noeud);
    }
    for (var ancien in noeuds) {
      if (!presents[ancien]) {
        racine.removeChild(noeuds[ancien]);
        delete noeuds[ancien];
      }
    }
    document.body.className = String(rGet(v_etat, 'theme'))
      + (rGet(v_etat, 'navvisible') ? '' : ' sans-nav');
  }

  // ── Boucle événementielle ────────────────────────────────────────────────

  function agir(id, valeur) {
    var intention = v_action(v_etat, rGet(v_etat, 'fichiers'), String(id), String(valeur));
    var type = String(rGet(intention, 'type'));
    if (type === 'executer') {
      roseExecuter(String(rGet(intention, 'code')), String(rGet(intention, 'mode')));
    } else if (type === 'sauver') {
      var obj = lireStockage();
      obj[String(rGet(intention, 'valeur'))] = String(rGet(intention, 'code'));
      ecrireStockage(obj);
      synchroniserFichiers();
    } else if (type === 'ouvrir') {
      var obj2 = lireStockage();
      var nom = String(rGet(intention, 'valeur'));
      if (typeof obj2[nom] === 'string') v_definir_code(v_etat, obj2[nom]);
    } else if (type === 'supprimer') {
      var obj3 = lireStockage();
      var cible = String(rGet(intention, 'valeur'));
      if (typeof obj3[cible] === 'string') {
        delete obj3[cible];
        ecrireStockage(obj3);
        synchroniserFichiers();
        v_definir_fichier_courant(v_etat, '');
        v_definir_stats_fichiers(v_etat, 'Fichier supprimé : ' + cible);
        if (String(rGet(v_etat, 'nomfichier')) === cible) v_definir_code(v_etat, '');
      }
    } else if (type === 'renommer') {
      var obj4 = lireStockage();
      var ancienNom = String(rGet(v_etat, 'fichiercourant')) || String(rGet(intention, 'valeur'));
      var nouveauNom = String(rGet(intention, 'valeur'));
      if (ancienNom && nouveauNom && ancienNom !== nouveauNom && typeof obj4[ancienNom] === 'string') {
        if (typeof obj4[nouveauNom] === 'string') {
          v_definir_stats_fichiers(v_etat, 'Renommage refusé : "' + nouveauNom + '" existe déjà.');
        } else {
          obj4[nouveauNom] = obj4[ancienNom];
          delete obj4[ancienNom];
          ecrireStockage(obj4);
          v_definir_fichier_courant(v_etat, nouveauNom);
          synchroniserFichiers();
          v_definir_stats_fichiers(v_etat, 'Renommé : ' + ancienNom + ' → ' + nouveauNom);
        }
      } else {
        v_definir_stats_fichiers(v_etat, 'Renommage impossible : sélectionnez un fichier et donnez un nouveau nom.');
      }
    } else if (type === 'nouveau') {
      v_definir_fichier_courant(v_etat, '');
      synchroniserFichiers();
    } else if (type === 'copier') {
      copierCode(String(rGet(intention, 'code')));
    } else if (type === 'rechercher') {
      rechercher(String(rGet(intention, 'code')), String(rGet(intention, 'valeur')));
    } else if (type === 'lignes') {
      v_definir_stats_fichiers(v_etat, 'Numéros de ligne affichés dans la coloration.');
      insererEtat(v_etat, 'afficherlignes', !rGet(v_etat, 'afficherlignes'));
    } else if (type === 'stats') {
      var st = v_stats_source(String(rGet(intention, 'code')));
      v_definir_stats_fichiers(v_etat, 'Lignes ' + rGet(st, 'lignes')
        + ' · caractères ' + rGet(st, 'caracteres') + ' · mots ' + rGet(st, 'mots'));
    } else if (type === 'navvisible') {
      v_definir_nav_visible(v_etat, !rGet(v_etat, 'navvisible'));
    } else if (type === 'majverifier') {
      verifierMiseAJour(false);
    } else if (type === 'majreset') {
      ecrireReglages({ urlWasm: DEFAUT.urlWasm, urlChecksums: DEFAUT.urlChecksums,
        shaAttendu: DEFAUT.shaAttendu, majAuto: true });
      afficherReglages();
      statutWasm('Réglages de mise à jour réinitialisés.');
    }
    rendre();
    return intention;
  }

  function insererEtat(t, k, v) { /* l'état est muté par référence */ return rSet(t, k, v); }

  function copierCode(texte) {
    var message = 'Copie indisponible (Clipboard API absente).';
    try {
      if (hote.navigator && hote.navigator.clipboard && hote.navigator.clipboard.writeText) {
        hote.navigator.clipboard.writeText(texte).then(function () {
          v_definir_stats_fichiers(v_etat, 'Code copié dans le presse-papier (' + texte.length + ' caractères).');
          rendre();
        }, function (e) {
          v_definir_stats_fichiers(v_etat, 'Copie refusée : ' + e);
          rendre();
        });
        return;
      }
      // Repli pour WebView ancienne : sélection + execCommand('copy').
      var ta = document.createElement('textarea');
      ta.value = texte;
      document.body.appendChild(ta);
      ta.select();
      var ok = document.execCommand && document.execCommand('copy');
      document.body.removeChild(ta);
      message = ok ? 'Code copié (' + texte.length + ' caractères).' : message;
    } catch (e) { message = 'Copie impossible : ' + e; }
    v_definir_stats_fichiers(v_etat, message);
  }

  function rechercher(code, terme) {
    if (!terme) {
      v_definir_recherche(v_etat, 'Recherche : saisissez un terme.');
      return;
    }
    var lowers = String(code).toLowerCase(), t = terme.toLowerCase();
    var n = 0, pos = lowers.indexOf(t);
    while (pos >= 0) { n++; pos = lowers.indexOf(t, pos + t.length); }
    var lignes = String(code).split('\n').filter(function (l) {
      return l.toLowerCase().indexOf(t) >= 0;
    });
    v_definir_recherche(v_etat, 'Recherche « ' + terme + ' » : ' + n
      + ' occurrence(s), ' + lignes.length + ' ligne(s) — ' + (lignes[0] || '').trim().slice(0, 60));
  }

  function demarrer() {
    try {
      afficherReglages();
      synchroniserFichiers();
      rendre();
    } catch (e) {
      // Dernier recours : un vrai message d'erreur dans la page, jamais un
      // écran silencieusement vide.
      if (racine) racine.textContent = 'Rose : erreur d’affichage — ' + e;
      throw e;
    }
  }

  // API publique du pont, consommée par MainActivity et par les tests.
  hote.pont = {
    demarrer: demarrer,
    rendre: rendre,
    agir: agir,
    roseInitialiser: roseInitialiser,
    roseExecuter: roseExecuter,
    erreurInitialisation: erreurInitialisation,
    onResultat: onResultat,
    vue: function () { return v_vue(v_etat, rGet(v_etat, 'code'), rGet(v_etat, 'fichiers')); },
    etat: function () { return v_etat; },
    colorer: function (s) { return v_colorer(s); },
    pret: function () { return pret; },
    // Nouveaux services
    reglagesWasm: lireReglages,
    /** Applique les valeurs de strings.xml comme DÉFAUTS : n'écrase pas un
     *  réglage déjà choisi par l'utilisateur dans localStorage. */
    definirReglagesParDefaut: function (defaults) {
      if (!defaults) return;
      if (typeof defaults.urlWasm === 'string') DEFAUT.urlWasm = defaults.urlWasm;
      if (typeof defaults.urlChecksums === 'string') DEFAUT.urlChecksums = defaults.urlChecksums;
      if (typeof defaults.shaAttendu === 'string') DEFAUT.shaAttendu = defaults.shaAttendu;
      if (typeof defaults.majAuto === 'boolean') DEFAUT.majAuto = defaults.majAuto;
      afficherReglages();
      rendre();
      // Déclenchement AUTO : la coque Java appelle cette fonction au premier
      // chargement de la page. Une seule fois par session, et seulement si
      // majAuto n'a pas été désactivé par l'utilisateur.
      if (!verificationAutoLancee) {
        verificationAutoLancee = true;
        verifierMiseAJour(true);
      }
    },
    wasmStocke: wasmStocke,
    verifierMiseAJour: verifierMiseAJour,
    parserChecksums: parserChecksums,
    sha256Octets: sha256Octets,
    resoudreImports: function (code) { return resoudreImports(code, false); },
    fichiers: function () { return lireStockage(); },
    demanderSaisie: demanderSaisie,
    substituerSaisies: substituerSaisies,
    refuserSaisie: function (raison) {
      if (saisieEnCours) { saisieEnCours.refuser(raison); return true; }
      return false;
    },
    input: inputRose,
    stats: function (code) { return v_stats_source(code); },
    numerosLignes: function (code) { return v_numeros_lignes(code); },
    rechercher: rechercher
  };

  // Expose input() au moteur Rose via le global Rose (le WASM n'a pas de
  // callback d'entrée : c'est le JS hôte qui fournit la valeur à l'utilisateur).
  if (typeof hote.Rose === 'object' && hote.Rose) hote.Rose.input = inputRose;

  if (typeof document !== 'undefined') demarrer();
})();
