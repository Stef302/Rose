/* Rose Flasheur - logique de la page : catalogue, file d'apps multiples,
 * scripts .rose embarqués, connexion WebUSB, lecture des apps installées,
 * liaison .nwa puis effacement/écriture de la zone des apps externes. */
(function () {
  'use strict';

  const F = globalThis.RoseFlasher;
  const $ = (id) => document.getElementById(id);
  const encodeur = new TextEncoder();
  const decodeur = new TextDecoder();

  /* Layout neutre pour estimer la taille d'une app avant connexion
   * (mêmes valeurs par défaut que nwlink). */
  const LAYOUT_ESTIMATION = {
    flashStart: 0x90000000, flashLength: 0x800000,
    ramStart: 0x20000000, ramLength: 0x40000,
    trampolineStart: 0x90010030,
  };

  const etat = {
    assets: null,
    apps: [],          // file d'installation
    actif: 0,
    dfu: null,
    infos: null,
    occupe: false,
    installees: null,
    firmware: { stableVersion: null, stableUrl: null, dfu: null },
    catalogue: new Map(), // id -> { entree, bytes, nom, icone }
  };

  function appActive() { return etat.apps[etat.actif] || null; }

  /* ───────────────────────── journal / progression ───────────────────────── */

  function journal(message, classe) {
    const pre = $('journal');
    const span = document.createElement('span');
    if (classe) span.className = classe;
    span.textContent = message + '\n';
    pre.appendChild(span);
    pre.scrollTop = pre.scrollHeight;
  }
  function journalVide() { $('journal').textContent = ''; }

  function progression(p, libelle) {
    p = Math.max(0, Math.min(1, p));
    $('barre').style.width = (p * 100).toFixed(1) + '%';
    $('pct-progression').textContent = Math.round(p * 100) + ' %';
    if (libelle) $('etape-progression').textContent = libelle;
  }

  async function occupe(fn) {
    if (etat.occupe) return;
    etat.occupe = true;
    rafraichir();
    try { return await fn(); }
    finally { etat.occupe = false; rafraichir(); }
  }

  /* ───────────────────────── ressources wasm ───────────────────────── */

  async function assets() {
    if (!etat.assets) {
      etat.assets = (async () => {
        const chargement = (f) => fetch(f).then((r) => {
          if (!r.ok) throw new Error('Chargement de ' + f + ' impossible (' + r.status + ').');
          return r.arrayBuffer();
        });
        const [ld, objcopy, eadk] = await Promise.all([
          chargement('toolchain/ld.wasm'),
          chargement('toolchain/objcopy.wasm'),
          chargement('toolchain/eadk.o'),
        ]);
        return { ldWasm: ld, objcopyWasm: objcopy, eadkObject: new Uint8Array(eadk) };
      })();
    }
    return etat.assets;
  }

  /* ───────────────────────── utilitaires ───────────────────────── */

  function octets(valeur) {
    const n = typeof valeur === 'number' ? valeur : valeur.length;
    return n < 1024 ? n + ' o' : (n / 1024).toFixed(1) + ' Kio';
  }
  function hex(v) { return '0x' + (v >>> 0).toString(16).padStart(8, '0'); }
  function nomPropre(nom) { return String(nom || 'script.rose').replace(/[^A-Za-z0-9._-]/g, '_'); }

  function estTexte(nom, bytes) {
    if (/\.(rose|txt|md|json|csv|xml)$/i.test(nom || '')) return true;
    if (bytes.includes(0)) return false;
    try { new TextDecoder('utf-8', { fatal: true }).decode(bytes); return true; }
    catch (e) { return false; }
  }

  function estNwa(bytes) {
    return bytes.length >= 4 && bytes[0] === 0x7F && bytes[1] === 0x45 && bytes[2] === 0x4C && bytes[3] === 0x46;
  }

  function nouvelleApp(bytes, nom, icone, source) {
    return {
      data: bytes, nom, icone, source: source || 'fichier',
      scripts: [], scriptActif: 0,
      externalData: null, donneesNom: null, donneesBinaire: false,
      binaire: null, taille: 0, besoinDonnees: false, donneesEmbarquees: false,
    };
  }

  /* Données réellement transmises : brut pour un script, lot ROSE au-delà. */
  function donneesDerivees(app) {
    if (app.donneesBinaire) {
      return app.externalData ? { bytes: app.externalData, nom: app.donneesNom || 'donnees.bin' } : null;
    }
    const scripts = app.scripts.filter((s) => s.texte.length > 0);
    if (!scripts.length) return null;
    if (scripts.length === 1) {
      return { bytes: encodeur.encode(scripts[0].texte), nom: scripts[0].nom };
    }
    return {
      bytes: F.packRoseScripts(scripts.map((s) => ({ nom: s.nom, source: s.texte }))),
      nom: 'lot-rose.rsp',
    };
  }

  function majDonnees(app) {
    const d = donneesDerivees(app);
    app.externalData = d ? d.bytes : null;
    app.donneesNom = d ? d.nom : null;
  }

  function afficherScriptActif() {
    const app = appActive();
    const ta = $('editeur-donnees');
    $('nom-app-scripts').textContent = app ? app.nom.toUpperCase() : 'CETTE APP';
    if (!app || app.donneesBinaire) {
      ta.value = '';
      ta.disabled = true;
      ta.placeholder = app && app.donneesBinaire
        ? 'Fichier binaire de ' + octets(app.externalData ? app.externalData.length : 0) + ' : pas d\'édition texte.'
        : '… ou colle ici un script Rose, puis EMBARQUER';
      return;
    }
    ta.disabled = false;
    ta.placeholder = '… ou colle ici un script Rose, puis EMBARQUER';
    const s = app.scripts[app.scriptActif];
    ta.value = s ? s.texte : '';
  }

  function dessinerIconeSur(canvas, icone) {
    if (!canvas) return;
    const ctx = canvas.getContext('2d');
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    if (!icone) return;
    const img = ctx.createImageData(icone.width, icone.height);
    img.data.set(icone.rgba);
    const tmp = document.createElement('canvas');
    tmp.width = icone.width; tmp.height = icone.height;
    tmp.getContext('2d').putImageData(img, 0, 0);
    ctx.imageSmoothingEnabled = false;
    ctx.drawImage(tmp, 0, 0, canvas.width, canvas.height);
  }

  /* ───────────────────────── file d'apps ───────────────────────── */

  function ajouterApp(app) {
    etat.apps.push(app);
    etat.actif = etat.apps.length - 1;
  }

  async function preparerApp(app) {
    const ctx = await assets();
    app.donneesEmbarquees = false;
    try {
      app.binaire = await F.linkApp(ctx, app.data, LAYOUT_ESTIMATION, { externalData: app.externalData });
      const rem = app.binaire.length % F.AppSectorSize;
      app.taille = app.binaire.length + (rem ? F.AppSectorSize - rem : F.AppSectorSize);
      app.besoinDonnees = false;
      if (app.externalData) {
        app.donneesEmbarquees = F.contientDonnees(app.binaire, app.externalData);
      }
    } catch (e) {
      if (String(e && e.message).includes('_eadk_external_data')) {
        app.binaire = null;
        app.besoinDonnees = true;
      } else {
        app.binaire = null;
        throw e;
      }
    }
  }

  async function lierApercu() {
    const app = appActive();
    if (!app) return;
    journal('Liaison d\'essai de ' + app.nom + ' (layout par défaut)…');
    await preparerApp(app);
    if (app.binaire) {
      journal(app.nom + ' : ' + octets(app.binaire.length) + ' de code, ' + octets(app.taille) + ' sur la flash.', 'ok');
      if (app.externalData) {
        if (app.donneesEmbarquees) journal('Scripts embarqués dans le binaire (' + octets(app.externalData.length) + ').', 'ok');
        else journal('ATTENTION : ' + app.nom + ' ne lit pas eadk_external_data, les scripts ne seraient pas embarqués.', 'ko');
      }
    } else if (app.besoinDonnees) {
      journal(app.nom + ' a besoin de données externes : ajoute un script .rose ci-dessous.', 'ko');
    }
  }

  async function chargerAppsFichiers(fichiers) {
    await occupe(async () => {
      journalVide();
      const ajoutees = [];
      for (const f of fichiers) {
        if (!estNwa(f.bytes)) { journal(f.nom + ' : ce n\'est pas un .nwa valide.', 'ko'); continue; }
        let nom = null, icone = null;
        try { nom = F.appName(f.bytes); } catch (e) { /* optionnel */ }
        try { icone = F.appIcon(f.bytes); } catch (e) { /* optionnel */ }
        const app = nouvelleApp(f.bytes, nom || f.nom, icone, 'fichier');
        ajouterApp(app);
        ajoutees.push(app);
        journal('App ajoutée : ' + app.nom + ' (' + octets(f.bytes.length) + ').');
      }
      for (const app of ajoutees) {
        try { await preparerApp(app); journal(app.nom + ' : ' + (app.binaire ? octets(app.taille) + ' sur la flash.' : 'données externes requises.'), app.binaire ? 'ok' : 'ko'); }
        catch (e) { journal(app.nom + ' : liaison impossible - ' + e.message, 'ko'); }
      }
      if (appActive()) {
        dessinerIconeSur($('icone-app'), appActive().icone);
        afficherScriptActif();
      }
    });
  }

  function selectionnerApp(i) {
    if (!etat.apps[i]) return;
    etat.actif = i;
    dessinerIconeSur($('icone-app'), etat.apps[i].icone);
    afficherScriptActif();
    rafraichir();
  }

  function supprimerApp(i) {
    return occupe(async () => {
      const app = etat.apps[i];
      etat.apps.splice(i, 1);
      if (etat.actif >= etat.apps.length) etat.actif = Math.max(0, etat.apps.length - 1);
      journal((app ? app.nom : 'app') + ' retirée de la file.');
      const a = appActive();
      dessinerIconeSur($('icone-app'), a ? a.icone : null);
      afficherScriptActif();
    });
  }

  /* ───────────────────────── scripts .rose ───────────────────────── */

  async function chargerScripts(fichiers) {
    const app = appActive();
    if (!app) { journal('Choisis d\'abord une application .nwa.', 'ko'); return; }
    await occupe(async () => {
      for (const f of fichiers) {
        if (estTexte(f.nom, f.bytes)) {
          app.scripts.push({ nom: f.nom, texte: decodeur.decode(f.bytes) });
          app.scriptActif = app.scripts.length - 1;
          app.donneesBinaire = false;
          journal('Script ajouté à ' + app.nom + ' : ' + f.nom + ' (' + octets(f.bytes.length) + ').');
        } else {
          app.scripts = [];
          app.donneesBinaire = true;
          app.externalData = f.bytes;
          app.donneesNom = f.nom;
          journal('Fichier binaire chargé pour ' + app.nom + ' : ' + f.nom + ' (' + octets(f.bytes.length) + ').');
        }
      }
      majDonnees(app);
      afficherScriptActif();
      await lierApercu();
    });
  }

  function supprimerScript(i) {
    return occupe(async () => {
      const app = appActive();
      if (!app) return;
      const [retire] = app.scripts.splice(i, 1);
      if (app.scriptActif >= app.scripts.length) app.scriptActif = Math.max(0, app.scripts.length - 1);
      majDonnees(app);
      afficherScriptActif();
      journal('Script retiré de ' + app.nom + ' : ' + (retire ? retire.nom : i) + '.');
      await lierApercu();
    });
  }

  function selectionnerScript(i) {
    const app = appActive();
    if (!app) return;
    app.scriptActif = i;
    afficherScriptActif();
    rafraichir();
  }

  async function embarquer() {
    const app = appActive();
    if (!app) return;
    const ta = $('editeur-donnees');
    if (!app.donneesBinaire) {
      if (!app.scripts.length && ta.value.length) {
        app.scripts.push({ nom: nomPropre(app.nom + '.rose'), texte: ta.value });
        app.scriptActif = 0;
      } else if (app.scripts.length) {
        app.scripts[app.scriptActif].texte = ta.value;
      }
    }
    await occupe(async () => {
      majDonnees(app);
      if (!app.externalData) throw new Error('Aucun script à embarquer.');
      journal('Scripts prêts pour ' + app.nom + ' (' + app.donneesNom + ', ' + octets(app.externalData.length) + '), nouvelle liaison…');
      await lierApercu();
    });
  }

  function exporter() {
    const app = appActive();
    if (!app) return;
    if (!app.donneesBinaire && app.scripts.length) {
      app.scripts[app.scriptActif].texte = $('editeur-donnees').value;
      majDonnees(app);
    }
    const d = donneesDerivees(app);
    if (!d || !d.bytes.length) { journal('Rien à exporter.', 'ko'); return; }
    const blob = new Blob([d.bytes], { type: app.donneesBinaire ? 'application/octet-stream' : 'text/plain;charset=utf-8' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = nomPropre(d.nom);
    document.body.appendChild(a);
    a.click();
    a.remove();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
    journal('Exporté : ' + a.download + ' (' + octets(d.bytes.length) + ').', 'ok');
  }

  async function retirerDonnees() {
    const app = appActive();
    if (!app) return;
    await occupe(async () => {
      app.scripts = [];
      app.scriptActif = 0;
      app.externalData = null;
      app.donneesNom = null;
      app.donneesBinaire = false;
      app.donneesEmbarquees = false;
      afficherScriptActif();
      journal('Scripts retirés de ' + app.nom + '.');
      await lierApercu();
    });
  }

  /* ───────────────────────── catalogue ───────────────────────── */

  function carteCatalogue(entree) {
    const carte = document.createElement('article');
    carte.className = 'carte-app';
    carte.dataset.id = entree.id;

    const entete = document.createElement('div');
    entete.className = 'entete';
    const canvas = document.createElement('canvas');
    canvas.width = 55; canvas.height = 56;
    const textes = document.createElement('div');
    const surtitre = document.createElement('div');
    surtitre.className = 'surtitre';
    surtitre.textContent = entree.surtitre;
    const h3 = document.createElement('h3');
    h3.textContent = entree.nom;
    const version = document.createElement('div');
    version.className = 'version';
    version.textContent = 'chargement…';
    textes.appendChild(surtitre); textes.appendChild(h3); textes.appendChild(version);
    entete.appendChild(canvas); entete.appendChild(textes);

    const p = document.createElement('p');
    p.textContent = entree.description;
    const ul = document.createElement('ul');
    for (const point of entree.points || []) {
      const li = document.createElement('li');
      li.textContent = point;
      ul.appendChild(li);
    }
    const actions = document.createElement('div');
    actions.className = 'actions';
    const btnAjouter = document.createElement('button');
    btnAjouter.type = 'button';
    btnAjouter.className = 'btn btn-rouge';
    btnAjouter.style.cssText = 'font-size:.68rem;padding:9px 14px';
    btnAjouter.textContent = 'AJOUTER À LA FILE';
    btnAjouter.disabled = true;
    const lien = document.createElement('a');
    lien.className = 'btn btn-fantome';
    lien.style.cssText = 'font-size:.68rem;padding:9px 14px';
    lien.href = entree.fichier;
    lien.download = '';
    lien.textContent = 'TÉLÉCHARGER';
    actions.appendChild(btnAjouter); actions.appendChild(lien);

    carte.appendChild(entete); carte.appendChild(p); carte.appendChild(ul); carte.appendChild(actions);

    btnAjouter.addEventListener('click', () => {
      const data = etat.catalogue.get(entree.id);
      if (!data) return;
      if (etat.apps.some((a) => a.catalogueFichier === entree.fichier)) {
        journal(entree.nom + ' est déjà dans la file.', 'dim');
        return;
      }
      occupe(async () => {
        const app = nouvelleApp(data.bytes, data.nom, data.icone, 'catalogue');
        app.catalogueId = entree.id;
        app.catalogueFichier = entree.fichier;
        ajouterApp(app);
        journal('App ajoutée depuis le catalogue : ' + app.nom + ' (' + octets(data.bytes.length) + ').');
        dessinerIconeSur($('icone-app'), app.icone);
        afficherScriptActif();
        await lierApercu();
      });
    });

    return { carte, canvas, version, btnAjouter };
  }

  async function remplirGalerie(grille, entrees, classe) {
    grille.textContent = '';
    for (const entree of entrees) {
      const ui = carteCatalogue(entree);
      if (classe) ui.carte.classList.add(classe);
      grille.appendChild(ui.carte);
      try {
        const r = await fetch(entree.fichier);
        if (!r.ok) throw new Error('HTTP ' + r.status);
        const bytes = new Uint8Array(await r.arrayBuffer());
        let nom = entree.nom, icone = null;
        try { nom = F.appName(bytes) || entree.nom; } catch (e) { /* garde le nom du catalogue */ }
        try { icone = F.appIcon(bytes); } catch (e) { /* optionnel */ }
        etat.catalogue.set(entree.id, { bytes, nom, icone });
        dessinerIconeSur(ui.canvas, icone);
        ui.version.textContent = 'v' + entree.versionRose + ' · ' + entree.sha256.slice(0, 8) + ' · ' + octets(bytes.length);
        ui.btnAjouter.disabled = false;
      } catch (e) {
        ui.version.textContent = 'indisponible : ' + e.message;
        ui.btnAjouter.disabled = true;
      }
    }
  }

  async function initCatalogue() {
    await remplirGalerie($('catalogue-grille'), F.CATALOGUE || []);
  }

  /* ───────────────────────── calculatrice ───────────────────────── */

  async function connecter() {
    await occupe(async () => {
      journalVide();
      $('etat-connect').textContent = 'Sélection de l\'appareil…';
      $('etat-connect').className = 'etat-connect';
      let dfu = null;
      try {
        dfu = await F.DfuDevice.request();
        dfu.onDiagnostic = (m) => journal('· ' + m, 'dim');
        await dfu.open();
        journal('Appareil sélectionné : ' + (dfu.device.productName || 'NumWorks') + '.');
        journal('Lecture des en-têtes de la calculatrice…');
        const infos = await dfu.extractInfos();
        etat.dfu = dfu;
        etat.infos = infos;
        $('etat-connect').textContent = 'Connectée : ' + infos.model.name;
        $('etat-connect').className = 'etat-connect ok';
        journal('Calculatrice ' + infos.model.name + ' prête.', 'ok');
        afficherInfos();
        try {
          await lireInstallees();
        } catch (e) {
          journal('Liste des apps installées impossible : ' + (e && e.message ? e.message : e), 'ko');
        }
      } catch (e) {
        if (dfu) { try { await dfu.close(); } catch (err) { /* déjà fermé */ } }
        const info = F.usbErrorInfo(e);
        $('etat-connect').textContent = 'Échec de la connexion (' + info.name + ')';
        $('etat-connect').className = 'etat-connect ko';
        journal('Connexion impossible : ' + F.formaterErreurUsb(e), 'ko');
      }
    });
  }

  function afficherInfos() {
    const infos = etat.infos;
    if (!infos) return;
    const fw = infos.firmware;
    $('infos-calc').hidden = false;
    $('info-modele').textContent = infos.model.name;
    $('info-firmware').textContent = fw.version !== '0.0.0' ? (fw.version + (fw.patch && fw.patch !== '0000000' ? ' · ' + fw.patch : '')) : 'inconnu';
    $('info-serie').textContent = infos.serialNumber || 'inconnu';
    if (Number.isFinite(fw.externalAppsFlashStart)) {
      $('info-zone').textContent = hex(fw.externalAppsFlashStart) + ' → ' + hex(fw.externalAppsFlashEnd);
    } else {
      $('info-zone').textContent = 'inconnue';
    }
    majEspaceLibre();
  }

  function majEspaceLibre() {
    const infos = etat.infos;
    if (!infos) return;
    const fw = infos.firmware;
    if (!Number.isFinite(fw.externalAppsFlashStart)) { $('info-libre').textContent = 'inconnu'; return; }
    const total = fw.externalAppsFlashEnd - fw.externalAppsFlashStart;
    let utilise = 0;
    if (etat.installees) for (const a of etat.installees) utilise += Math.max(65536, Math.ceil(a.taille / 65536) * 65536);
    let aInstaller = 0;
    for (const a of etat.apps) aInstaller += (a.taille || 0);
    if (aInstaller) aInstaller += 65536; // secteur de fin
    const libre = total - Math.max(utilise, aInstaller);
    $('info-libre').textContent = (Math.max(0, libre) / 1024).toFixed(0) + ' Kio libres';
    $('info-libre').className = libre >= 0 ? 'vert' : 'rouge';
  }

  async function lireInstallees() {
    const infos = etat.infos, dfu = etat.dfu;
    if (!infos || !dfu) return;
    const fw = infos.firmware;
    if (!Number.isFinite(fw.externalAppsFlashStart) || !Number.isFinite(fw.externalAppsFlashEnd)) {
      throw new Error('Zone des apps externes inconnue.');
    }
    etat.installees = await F.listerAppsInstallees(
      (adresse, taille) => dfu.upload(adresse, taille),
      fw.externalAppsFlashStart, fw.externalAppsFlashEnd);
    afficherInstallees();
    majEspaceLibre();
  }

  function afficherInstallees() {
    const bloc = $('bloc-installees');
    const liste = $('liste-installees');
    if (!etat.infos) { bloc.hidden = true; return; }
    bloc.hidden = false;
    liste.textContent = '';
    const apps = etat.installees || [];
    let utilise = 0;
    apps.forEach((a, i) => {
      const li = document.createElement('li');
      const indice = document.createElement('span');
      indice.className = 'indice'; indice.textContent = String(i + 1).padStart(2, '0');
      const nom = document.createElement('span');
      nom.className = 'nom'; nom.textContent = a.nom || '(sans nom)';
      const taille = document.createElement('span');
      taille.className = 'taille'; taille.textContent = octets(a.taille) + ' @ ' + hex(a.adresse);
      li.appendChild(indice); li.appendChild(nom); li.appendChild(taille);
      liste.appendChild(li);
      utilise += Math.max(65536, Math.ceil(a.taille / 65536) * 65536);
    });
    if (!apps.length) {
      const li = document.createElement('li');
      li.className = 'vide';
      li.textContent = 'aucune app externe installée';
      liste.appendChild(li);
    }
    $('etat-installees').textContent = apps.length + ' app(s) · ' + octets(utilise) + ' utilisés';
    $('btn-effacer-apps').disabled = !apps.length || etat.occupe;
    $('btn-relire-apps').disabled = etat.occupe;
  }

  async function effacerInstallees() {
    if (!etat.installees || !etat.installees.length) return;
    if (!window.confirm('Supprimer toutes les applications externes installées ?')) return;
    await occupe(async () => {
      const fw = etat.infos.firmware;
      const debut = fw.externalAppsFlashStart;
      let fin = debut;
      for (const a of etat.installees) fin = Math.max(fin, a.adresse + Math.max(65536, Math.ceil(a.taille / 65536) * 65536));
      const pages = F.pagesToErase(etat.infos.memoryLayout, debut, fin - debut);
      journal('Suppression de ' + etat.installees.length + ' app(s) : effacement de ' + pages.length + ' page(s)…');
      for (let i = 0; i < pages.length; i++) {
        await etat.dfu.eraseSegment(pages[i]);
        progression(0.8 * ((i + 1) / pages.length), 'Suppression');
      }
      await etat.dfu.download(debut, new Uint8Array(65536).fill(0xFF), (p) => progression(0.8 + 0.2 * p, 'Suppression'));
      journal('Applications externes supprimées.', 'ok');
      await lireInstallees();
    });
  }

  /* ───────────────────────── dump mémoire ───────────────────────── */

  async function dumpMemoire() {
    const infos = etat.infos, dfu = etat.dfu;
    if (!infos || !dfu) return;
    await occupe(async () => {
      const lignes = [];
      const section = (titre, base, data) => {
        lignes.push('=== ' + titre + ' @ ' + hex(base) + ' (' + data.length + ' o)');
        lignes.push(...F.hexdump(base, data));
      };
      for (const seg of infos.memoryLayout) {
        const n = Math.min(128, seg.size);
        try { section('segment DFU', seg.address, await dfu.upload(seg.address, n)); }
        catch (e) { lignes.push('=== segment @ ' + hex(seg.address) + ' : ÉCHEC ' + (e && e.message ? e.message : e)); }
      }
      if (infos.model.RAMAddressStart >= 0) {
        try { section('RAM (slot info)', infos.model.RAMAddressStart, await dfu.upload(infos.model.RAMAddressStart, 64, undefined, 1)); }
        catch (e) { lignes.push('=== RAM @ ' + hex(infos.model.RAMAddressStart) + ' : ÉCHEC ' + (e && e.message ? e.message : e)); }
      }
      for (const adresse of [0x90000000, 0x90020000, 0x90420000]) {
        try { section('hors carte', adresse, await dfu.upload(adresse, 64)); }
        catch (e) { lignes.push('=== hors carte @ ' + hex(adresse) + ' : ÉCHEC ' + (e && e.message ? e.message : e)); }
      }
      $('dump').textContent = lignes.join('\n');
      $('bloc-dump').hidden = false;
      journal('Dump mémoire prêt : ' + lignes.length + ' lignes. Copie-le et envoie-le.', 'ok');
    });
  }

  /* ───────────────────────── firmware ───────────────────────── */

  function progressionFw(p, libelle) {
    p = Math.max(0, Math.min(1, p));
    $('fw-barre').style.width = (p * 100).toFixed(1) + '%';
    $('fw-pct').textContent = Math.round(p * 100) + ' %';
    if (libelle) $('fw-etape').textContent = libelle;
  }

  function afficherFirmware() {
    const fw = etat.firmware, infos = etat.infos;
    if (!infos) { $('bloc-firmware').hidden = true; return; }
    $('bloc-firmware').hidden = false;
    const installee = infos.firmware.version;
    $('fw-installee').textContent = installee && installee !== '0.0.0' ? installee : 'inconnue';
    $('fw-stable').textContent = fw.stableVersion || 'à vérifier';
    $('fw-fichier').textContent = fw.dfu ? (fw.dfu.nom + ' · ' + (fw.dfu.version || 'version inconnue')) : 'aucun';
    $('lien-fw-stable').href = fw.stableUrl || ('https://my.numworks.com/firmwares/' + infos.model.name + '/stable.dfu');

    const etatEl = $('etat-firmware');
    const candidate = fw.dfu ? fw.dfu.version : fw.stableVersion;
    if (!candidate) { etatEl.textContent = 'à vérifier'; etatEl.className = 'donnees-etat'; }
    else if (!installee || installee === '0.0.0') { etatEl.textContent = 'version installée inconnue'; etatEl.className = 'donnees-etat ko'; }
    else {
      const c = F.comparerVersions(candidate, installee);
      if (c > 0) { etatEl.textContent = 'MISE À JOUR DISPONIBLE : ' + installee + ' → ' + candidate; etatEl.className = 'donnees-etat ko'; }
      else if (c < 0) { etatEl.textContent = 'fichier plus ancien : ' + candidate + ' < ' + installee; etatEl.className = 'donnees-etat ko'; }
      else { etatEl.textContent = 'à jour (' + installee + ')'; etatEl.className = 'donnees-etat ok'; }
    }

    const details = $('fw-elements');
    details.textContent = '';
    if (fw.dfu) {
      details.hidden = false;
      for (const pe of fw.dfu.plan.elements) {
        const li = document.createElement('li');
        const nom = document.createElement('span');
        nom.className = 'nom';
        nom.textContent = hex(pe.element.address) + ' · ' + octets(pe.element.size);
        const det = document.createElement('span');
        det.className = 'taille';
        det.textContent = pe.ok ? pe.pages.length + ' page(s) à effacer' : 'INACCESSIBLE';
        if (!pe.ok) li.className = 'ko';
        li.appendChild(nom); li.appendChild(det);
        details.appendChild(li);
      }
    } else {
      details.hidden = true;
    }
    const dfuOk = !!(fw.dfu && fw.dfu.plan.ok && etat.dfu);
    $('fw-avertissement').hidden = !fw.dfu;
    $('chk-fw').disabled = !dfuOk || etat.occupe;
    $('btn-installer-fw').disabled = !(dfuOk && $('chk-fw').checked && !etat.occupe);
  }

  async function verifierFirmware() {
    await occupe(async () => {
      const infos = etat.infos;
      if (!infos) return;
      const url = 'https://my.numworks.com/firmwares/' + infos.model.name + '/stable.json';
      journal('Lecture de ' + url + '…');
      try {
        const r = await fetch(url, { cache: 'no-store' });
        if (!r.ok) throw new Error('HTTP ' + r.status);
        const j = await r.json();
        const version = j.version || j.name || j.tag_name || j.firmware_version || null;
        const dfu = j.url || j.dfu || j.download_url || j.firmware_url || null;
        etat.firmware.stableVersion = version;
        etat.firmware.stableUrl = dfu;
        if (version) journal('Version stable publiée : ' + version + '.', 'ok');
        else journal('stable.json lu mais aucune version reconnue : ' + JSON.stringify(j).slice(0, 200), 'ko');
      } catch (e) {
        journal('Récupération en ligne impossible (' + (e && e.message ? e.message : e) + ') : utilise le lien de téléchargement ou charge un .dfu local.', 'ko');
      }
    });
  }

  async function chargerDfuFichier(file) {
    await occupe(async () => {
      const bytes = await lireFichier(file);
      const parsed = F.parseDfuSe(bytes);
      const version = F.extraireVersion(parsed.elements);
      const planif = await etat.dfu.planifierFirmware(parsed.elements);
      etat.firmware.dfu = { nom: file.name, bytes, parsed, version, plan: planif.plan };
      journal('Firmware chargé : ' + file.name + ', version ' + (version || 'inconnue') + ', ' + parsed.elements.length + ' élément(s).', 'ok');
      if (!planif.ok) {
        journal('Ce .dfu n\'est pas entièrement accessible par l\'interface DFU actuelle : connecte-toi en mode DFU bootloader (reset+6) pour flasher le firmware.', 'ko');
      }
    });
  }

  async function installerFirmware() {
    const fw = etat.firmware, dfu = etat.dfu, plan = fw.dfu && fw.dfu.plan;
    if (!plan || !plan.ok || !dfu) return;
    const version = fw.dfu.version || 'inconnue';
    if (!window.confirm('Installer le firmware ' + version + ' ?\n\n' +
      'La calculatrice va être réécrite (flash interne + slots).\n' +
      'Ne débranche pas et ne laisse pas la batterie s\'épuiser.\n\n' +
      'Les apps externes pourront devoir être réinstallées ensuite.')) return;
    await occupe(async () => {
      try {
        for (const pe of plan.elements) journal('Élément ' + hex(pe.element.address) + ' : ' + pe.pages.length + ' page(s), ' + octets(pe.element.size) + '.');
        await F.executerPlanFirmware(dfu, plan, (ev) => {
          progressionFw(ev.p, ev.phase === 'erase' ? 'Effacement firmware' : ev.phase === 'write' ? 'Écriture firmware' : 'Redémarrage');
        });
        progressionFw(1, 'Redémarrage');
        journal('Redémarrage de la calculatrice…');
        try { await dfu.leave(0x08000000); }
        catch (e) { journal('Redémarrage incertain (' + e.message + ') : débranche puis rebranche.', 'dim'); }
        journal('Firmware installé. Rebranche la calculatrice et vérifie la version.', 'ok');
      } catch (e) {
        journal('ÉCHEC FIRMWARE : ' + (e && e.message ? e.message : e), 'ko');
        journal('Ne débranche pas tout de suite : réessaie, ou utilise le mode DFU reset+6.', 'dim');
      } finally {
        try { if (etat.dfu) await etat.dfu.close(); } catch (e) { /* déjà reparti */ }
        etat.dfu = null;
        etat.infos = null;
        etat.installees = null;
        $('infos-calc').hidden = true;
        $('bloc-installees').hidden = true;
        $('bloc-firmware').hidden = true;
        $('etat-connect').textContent = 'Non connectée';
        $('etat-connect').className = 'etat-connect';
      }
    });
  }

  /* ───────────────────────── installation ───────────────────────── */

  function afficherResultats(items) {
    const bloc = $('resultats-install');
    const liste = $('resultats-liste');
    liste.textContent = '';
    if (!items.length) { bloc.hidden = true; return; }
    for (const it of items) {
      const li = document.createElement('li');
      li.className = it.ok ? 'ok' : 'ko';
      li.textContent = (it.ok ? '✓ ' : '✗ ') + it.nom + (it.ok ? ' — installée' : ' — ' + (it.erreur || 'échec'));
      if (it.ok && it.adresse !== undefined) {
        const ad = document.createElement('span');
        ad.className = 'adresse'; ad.textContent = hex(it.adresse) + ' · ' + octets(it.taille);
        li.appendChild(ad);
      }
      liste.appendChild(li);
    }
    bloc.hidden = false;
  }

  async function installer() {
    const apps = etat.apps;
    const infos = etat.infos, dfu = etat.dfu;
    if (!apps.length || !infos || !dfu) return;
    await occupe(async () => {
      $('resultats-install').hidden = true;
      let placements = [];
      try {
        const fw = infos.firmware;
        const layout = {
          flashStart: fw.externalAppsFlashStart,
          flashLength: fw.externalAppsFlashEnd - fw.externalAppsFlashStart,
          ramStart: fw.externalAppsRamStart,
          ramLength: fw.externalAppsRamEnd - fw.externalAppsRamStart,
          trampolineStart: fw.trampolineAddress,
        };
        if (![layout.flashStart, layout.flashLength, layout.ramStart, layout.ramLength, layout.trampolineStart].every(Number.isFinite)) {
          throw new Error('La région des apps externes est inconnue sur cette calculatrice.');
        }

        const ctx = await assets();
        journal('Liaison de ' + apps.length + ' app(s) pour ' + infos.model.name + ' (' + hex(layout.flashStart) + ')…');
        progression(0, 'Liaison');
        const image = await F.buildExternalAppsImage(ctx,
          apps.map((a) => ({ data: a.data, externalData: a.externalData, nom: a.nom })), layout,
          (p) => progression(p * 0.2, 'Liaison'),
          (pl) => placements.push(pl));
        if (image.length > layout.flashLength) {
          throw new Error('Les apps ne tiennent pas dans la zone des apps externes (' + octets(image.length) + ' > ' + octets(layout.flashLength) + ').');
        }
        for (const pl of placements) {
          const app = apps[pl.index];
          if (app.externalData) {
            const portion = image.subarray(pl.adresse - layout.flashStart, pl.adresse - layout.flashStart + pl.tailleArrondie);
            if (!F.contientDonnees(portion, app.externalData)) {
              throw new Error(pl.nom + ' : les scripts ne seraient pas embarqués (app ne lit pas eadk_external_data).');
            }
          }
        }
        journal('Image prête : ' + octets(image.length) + ' pour ' + apps.length + ' app(s).', 'ok');

        const pages = F.pagesToErase(infos.memoryLayout, layout.flashStart, image.length);
        journal('Effacement de ' + pages.length + ' page(s)…');
        for (let i = 0; i < pages.length; i++) {
          await dfu.eraseSegment(pages[i]);
          progression(0.2 + 0.4 * ((i + 1) / pages.length), 'Effacement');
        }
        journal('Effacement terminé.', 'ok');

        journal('Écriture de l\'image…');
        await dfu.download(layout.flashStart, image, (p) => progression(0.6 + 0.4 * p, 'Écriture'));
        journal('Écriture terminée.', 'ok');

        progression(1, 'Redémarrage');
        journal('Redémarrage de la calculatrice…');
        try { await dfu.leave(layout.flashStart); }
        catch (e) { journal('Redémarrage incertain (' + e.message + ') : débranche puis rebranche la calculatrice.', 'dim'); }

        afficherResultats(placements.map((pl) => ({ nom: pl.nom, ok: true, adresse: pl.adresse, taille: pl.tailleArrondie })));
        journal('Installation réussie : ' + placements.map((p) => p.nom).join(', ') + '.', 'ok');
      } catch (e) {
        journal('ÉCHEC : ' + (e && e.message ? e.message : e), 'ko');
        journal('Rien n\'est cassé : tu peux rebrancher la calculatrice et réessayer.', 'dim');
        afficherResultats(apps.map((a) => ({ nom: a.nom, ok: false, erreur: 'opération interrompue' })));
      } finally {
        try { if (etat.dfu) await etat.dfu.close(); } catch (e) { /* appareil déjà reparti */ }
        etat.dfu = null;
        etat.infos = null;
        etat.installees = null;
        $('infos-calc').hidden = true;
        $('bloc-installees').hidden = true;
        $('bloc-firmware').hidden = true;
        $('etat-connect').textContent = 'Non connectée';
        $('etat-connect').className = 'etat-connect';
      }
    });
  }

  /* ───────────────────────── état des boutons ───────────────────────── */

  function rafraichir() {
    const apps = etat.apps;
    const app = appActive();
    const pret = !!(apps.length && apps.every((a) => a.binaire) && etat.dfu && etat.infos && $('chk-compris').checked);

    $('btn-installer').disabled = !(pret && !etat.occupe);
    $('btn-connecter').disabled = etat.occupe;
    $('btn-choisir-app').disabled = etat.occupe;
    $('chk-compris').disabled = etat.occupe;
    $('btn-installer').textContent = etat.occupe && etat.dfu ? 'INSTALLATION EN COURS…' : 'INSTALLER SUR LA CALCULATRICE';
    $('etape-installation').classList.toggle('inactive', !(etat.dfu && etat.infos));
    $('btn-dump').disabled = !(etat.dfu && etat.infos) || etat.occupe;
    $('btn-relire-apps').disabled = !(etat.dfu && etat.infos) || etat.occupe;
    if (etat.installees) $('btn-effacer-apps').disabled = !etat.installees.length || etat.occupe;

    $('apercu-app').hidden = !app;
    if (app) {
      $('nom-app').textContent = app.nom;
      $('taille-app').textContent = app.taille ? octets(app.taille) : '—';
      $('meta-app').textContent = app.binaire
        ? (octets(app.binaire.length) + ' de code lié' + (app.externalData ? ' · scripts inclus' : ''))
        : (app.besoinDonnees ? 'données externes requises' : 'liaison…');
    }

    // File d'apps
    const liste = $('liste-apps');
    liste.textContent = '';
    liste.hidden = !apps.length;
    apps.forEach((a, i) => {
      const li = document.createElement('li');
      if (i === etat.actif) li.className = 'active';
      const indice = document.createElement('span');
      indice.className = 'indice'; indice.textContent = String(i + 1).padStart(2, '0');
      const nom = document.createElement('span');
      nom.className = 'nom'; nom.textContent = a.nom;
      li.appendChild(indice); li.appendChild(nom);
      if (a.externalData) {
        const drapeau = document.createElement('span');
        drapeau.className = 'drapeau' + (a.donneesEmbarquees ? ' ok' : '');
        drapeau.textContent = a.donneesEmbarquees ? 'SCRIPT' : 'SCRIPT NON LU';
        li.appendChild(drapeau);
      }
      const taille = document.createElement('span');
      taille.className = 'taille'; taille.textContent = a.taille ? octets(a.taille) : '…';
      li.appendChild(taille);
      const btn = document.createElement('button');
      btn.type = 'button'; btn.textContent = '×'; btn.title = 'Retirer de la file';
      btn.addEventListener('click', (e) => {
        e.stopPropagation();
        supprimerApp(i).catch((err) => journal('Erreur : ' + err.message, 'ko'));
      });
      li.appendChild(btn);
      li.addEventListener('click', () => selectionnerApp(i));
      liste.appendChild(li);
    });

    // Scripts de l'app active
    const ta = $('editeur-donnees');
    $('fichier-donnees').disabled = !app || etat.occupe;
    $('btn-embarquer').disabled = !(app && !etat.occupe && (ta.value.length || app.scripts.length || app.externalData));
    $('btn-exporter').disabled = !(app && !etat.occupe && (app.externalData || ta.value.length));
    $('btn-retirer').disabled = !(app && !etat.occupe && (app.externalData || app.scripts.length));

    const listeScripts = $('liste-scripts');
    listeScripts.textContent = '';
    if (app && app.scripts.length) {
      listeScripts.hidden = false;
      app.scripts.forEach((sc, i) => {
        const li = document.createElement('li');
        if (i === app.scriptActif) li.className = 'active';
        const span = document.createElement('span');
        span.textContent = sc.nom + ' · ' + octets(encodeur.encode(sc.texte).length);
        li.appendChild(span);
        const btn = document.createElement('button');
        btn.type = 'button'; btn.textContent = '×'; btn.title = 'Retirer ce script';
        btn.addEventListener('click', (e) => {
          e.stopPropagation();
          supprimerScript(i).catch((err) => journal('Erreur : ' + err.message, 'ko'));
        });
        li.appendChild(btn);
        li.addEventListener('click', () => selectionnerScript(i));
        listeScripts.appendChild(li);
      });
      const lot = document.createElement('li');
      lot.className = 'lot';
      lot.textContent = app.scripts.length > 1 ? 'LOT ROSE · ' + app.scripts.length + ' SCRIPTS' : 'SCRIPT BRUT';
      listeScripts.appendChild(lot);
    } else {
      listeScripts.hidden = true;
    }

    const etatDonnees = $('etat-donnees');
    if (app && app.externalData) {
      const type = app.donneesBinaire ? 'binaire' : (app.scripts.length > 1 ? 'lot ROSE' : 'script brut');
      etatDonnees.textContent = (app.donneesNom || 'données') + ' · ' + type + ' · ' + octets(app.externalData.length) +
        (app.donneesEmbarquees ? ' · embarqué' : ' · NON lu par l\'app');
      etatDonnees.className = 'donnees-etat ' + (app.donneesEmbarquees ? 'ok' : 'ko');
    } else if (app && app.besoinDonnees) {
      etatDonnees.textContent = 'requis par cette app';
      etatDonnees.className = 'donnees-etat ko';
    } else {
      etatDonnees.textContent = 'aucun script';
      etatDonnees.className = 'donnees-etat';
    }

    // Récapitulatif avant installation
    const recap = $('recap-liste');
    recap.textContent = '';
    let total = 0;
    if (!apps.length) {
      const li = document.createElement('li');
      li.className = 'vide'; li.textContent = 'Aucune application sélectionnée.';
      recap.appendChild(li);
      $('recap-total').textContent = '';
    } else {
      apps.forEach((a, i) => {
        const li = document.createElement('li');
        li.textContent = (i + 1) + '. ' + a.nom;
        const det = document.createElement('span');
        det.className = 'adresse';
        det.textContent = (a.taille ? octets(a.taille) : '?') + (a.externalData ? ' · scripts' : '');
        li.appendChild(det);
        recap.appendChild(li);
        total += (a.taille || 0);
      });
      total += 65536;
      $('recap-total').textContent = '≈ ' + octets(total) + (etat.installees && etat.installees.length ? ' · remplace ' + etat.installees.length + ' app(s)' : '');
    }
    majEspaceLibre();
    afficherFirmware();
  }

  /* ───────────────────────── branchements ───────────────────────── */

  function lireFichier(file) {
    return new Promise((resolve, reject) => {
      const fr = new FileReader();
      fr.onload = () => resolve(new Uint8Array(fr.result));
      fr.onerror = () => reject(fr.error);
      fr.readAsArrayBuffer(file);
    });
  }
  async function lireFichiers(fileList) {
    const out = [];
    for (const f of fileList) out.push({ nom: f.name, bytes: await lireFichier(f) });
    return out;
  }

  function init() {
    $('btn-choisir-app').addEventListener('click', () => $('fichier-app').click());
    $('fichier-app').addEventListener('change', async (e) => {
      const files = e.target.files;
      if (!files || !files.length) return;
      try { await chargerAppsFichiers(await lireFichiers(files)); }
      catch (err) { journal('Fichier refusé : ' + err.message, 'ko'); }
      e.target.value = '';
    });

    const zone = $('zone-depot');
    for (const evt of ['dragover', 'dragenter']) {
      zone.addEventListener(evt, (e) => { e.preventDefault(); zone.classList.add('survol'); });
    }
    for (const evt of ['dragleave', 'drop']) {
      zone.addEventListener(evt, (e) => { e.preventDefault(); zone.classList.remove('survol'); });
    }
    zone.addEventListener('drop', async (e) => {
      const files = e.dataTransfer.files;
      if (!files || !files.length) return;
      try { await chargerAppsFichiers(await lireFichiers(files)); }
      catch (err) { journal('Fichier refusé : ' + err.message, 'ko'); }
    });
    zone.addEventListener('click', (e) => { if (e.target === zone) $('fichier-app').click(); });

    $('fichier-donnees').addEventListener('change', async (e) => {
      const files = e.target.files;
      if (!files || !files.length) return;
      try { await chargerScripts(await lireFichiers(files)); }
      catch (err) { journal('Script refusé : ' + err.message, 'ko'); }
      e.target.value = '';
    });
    $('editeur-donnees').addEventListener('input', () => {
      const app = appActive();
      if (!app || app.donneesBinaire) return;
      if (!app.scripts.length) {
        app.scripts.push({ nom: nomPropre(app.nom + '.rose'), texte: '' });
        app.scriptActif = 0;
      }
      app.scripts[app.scriptActif].texte = $('editeur-donnees').value;
      rafraichir();
    });
    $('btn-embarquer').addEventListener('click', () => {
      embarquer().catch((e) => journal('Erreur : ' + e.message, 'ko'));
    });
    $('btn-exporter').addEventListener('click', exporter);
    $('btn-retirer').addEventListener('click', () => {
      retirerDonnees().catch((e) => journal('Erreur : ' + e.message, 'ko'));
    });

    $('btn-connecter').addEventListener('click', connecter);
    $('btn-verifier-fw').addEventListener('click', () => {
      verifierFirmware().catch((e) => journal('Vérification impossible : ' + e.message, 'ko'));
    });
    $('fichier-dfu').addEventListener('change', async (e) => {
      const file = e.target.files && e.target.files[0];
      if (!file) return;
      try { await chargerDfuFichier(file); }
      catch (err) { journal('Firmware refusé : ' + err.message, 'ko'); }
      e.target.value = '';
    });
    $('chk-fw').addEventListener('change', rafraichir);
    $('btn-installer-fw').addEventListener('click', () => {
      installerFirmware().catch((e) => journal('Erreur firmware : ' + e.message, 'ko'));
    });
    $('btn-relire-apps').addEventListener('click', () => {
      occupe(() => lireInstallees()).catch((e) => journal('Lecture impossible : ' + e.message, 'ko'));
    });
    $('btn-effacer-apps').addEventListener('click', () => {
      effacerInstallees().catch((e) => journal('Suppression impossible : ' + e.message, 'ko'));
    });
    $('btn-dump').addEventListener('click', () => {
      dumpMemoire().catch((e) => journal('Dump impossible : ' + (e && e.message ? e.message : e), 'ko'));
    });
    $('btn-copier-dump').addEventListener('click', async () => {
      try {
        await navigator.clipboard.writeText($('dump').textContent);
        journal('Dump copié dans le presse-papier.', 'ok');
      } catch (e) {
        journal('Copie impossible : ' + e.message + ' (sélectionne le texte à la main).', 'ko');
      }
    });

    $('chk-compris').addEventListener('change', rafraichir);
    $('btn-installer').addEventListener('click', installer);
    rafraichir();
    initCatalogue().catch((e) => {
      $('catalogue-grille').textContent = 'Catalogue indisponible : ' + e.message;
    });
  }

  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', init);
  else init();
})();
