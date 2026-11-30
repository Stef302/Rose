/* ═══════════════════════════════════════════════════════════════════════════
   PONT HÔTE — ajouté au JS généré par `rose transpile --cible js`.
   Ce fichier est VOLONTAIREMENT générique : il ne contient AUCUN écran,
   AUCUN libellé métier, AUCUNE règle de navigation. Il sait seulement :
     • instancier le moteur Rose WASM fourni en base64 par le shell Android ;
     • transformer une table de widgets Rose en DOM ;
     • exécuter une intention Rose et relire les callbacks du moteur.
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

  // ── Moteur WASM : fourni par le shell Android (base64 par morceaux) ──────

  function roseInitialiser(base64) {
    var binaire;
    try { binaire = atob(base64); }
    catch (e) {
      var erreur = new Error('base64 Rose invalide : ' + e);
      erreurInitialisation(erreur.message);
      return Promise.reject(erreur);
    }
    var octets = new Uint8Array(binaire.length);
    for (var i = 0; i < binaire.length; i++) octets[i] = binaire.charCodeAt(i);
    return WebAssembly.instantiate(octets, {}).then(function (r) {
      Rose.configure({ instance: r.instance });
      pret = true;
      if (typeof window !== 'undefined') window.roseOctets = null;
      var version = Rose.version();
      v_definir_versions(v_etat, 'CLI Rose 0.1.97 | moteur WASM ' + version);
      // Le statut restait bloqué sur « chargement du moteur WASM… » même
      // après une initialisation réussie.
      v_pret(v_etat, 'Moteur WASM ' + version + ' prêt.');
      rendre();
      return version;
    }).catch(function (e) {
      var detail = (e && e.message) ? e.message : String(e);
      v_echec(v_etat, 'initialisation WASM : ' + detail);
      rendre();
      throw e;
    });
  }

  /** Erreur remontée par la coque Java (asset illisible, WASM vide…).
   *  Sans cela, le shell avalait l'exception et l'écran restait sur
   *  « chargement du moteur WASM… » sans aucune explication. */
  function erreurInitialisation(texte) {
    v_echec(v_etat, String(texte));
    rendre();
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
    var debut = (typeof performance !== 'undefined' && performance.now)
      ? performance.now() : Date.now();
    var id = 'cmd' + (++compteur);
    enAttente[id] = { debut: debut, code: code, methode: methode };
    f(code).then(
      function (texte) { onResultat(id, texte, ''); },
      function (erreur) { onResultat(id, '', String(erreur)); }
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

  function synchroniserFichiers() {
    var obj = lireStockage();
    var noms = Object.keys(obj);
    var cles = rList.apply(null, noms);
    var vals = rList.apply(null, noms.map(function (n) { return String(obj[n]); }));
    v_definir_fichiers(v_etat, rTableFrom(cles, vals));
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
    var morceaux = String(chaine).split(/§([AMDNC])/);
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
    } else if (type === 'pre') {
      noeud = document.createElement('pre');
      noeud.className = classe(widget, 'w-pre');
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
      texteRiche(noeud, texte);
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
    document.body.className = String(rGet(v_etat, 'theme'));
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
    }
    rendre();
    return intention;
  }

  function demarrer() {
    try {
      synchroniserFichiers();
      rendre();
    } catch (e) {
      // Dernier recours : un vrai message d'erreur dans la page, jamais un
      // écran silencieusement vide.
      if (racine) racine.textContent = 'Rose : erreur d’affichage — ' + e;
      throw e;
    }
  }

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
    pret: function () { return pret; }
  };

  if (typeof document !== 'undefined') demarrer();
})();
