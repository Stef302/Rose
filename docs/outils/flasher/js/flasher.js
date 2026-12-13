/* Rose Flasheur - logique de la page (sélection d'app, scripts .rose
 * embarqués, connexion WebUSB, liaison .nwa puis effacement/écriture de la
 * zone des apps externes). */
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

  const PRESETS = {
    'mini-rose': { url: 'apps/mini-rose.nwa', nom: 'Mini Rose' },
    'rose-studio': { url: '../../telechargements/Rose-Studio.nwa', nom: 'Rose Studio' },
  };

  const etat = {
    assets: null,
    app: null,
    dfu: null,
    infos: null,
    occupe: false,
  };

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

  function nouvelleApp(bytes, nom, icone) {
    return {
      data: bytes, nom, icone,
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
    const app = etat.app;
    const ta = $('editeur-donnees');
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

  /* ───────────────────────── choix de l'app ───────────────────────── */

  async function chargerApp(data, source) {
    await occupe(async () => {
      journalVide();
      const bytes = data instanceof Uint8Array ? data : new Uint8Array(data);
      if (bytes.length < 4 || bytes[0] !== 0x7F || bytes[1] !== 0x45 || bytes[2] !== 0x4C || bytes[3] !== 0x46) {
        throw new Error('Ce fichier n\'est pas un ELF/.nwa valide.');
      }
      let nom = null, icone = null;
      try { nom = F.appName(bytes); } catch (e) { /* nom optionnel */ }
      try { icone = F.appIcon(bytes); } catch (e) { /* icône optionnelle */ }
      const ancienne = etat.app;
      etat.app = nouvelleApp(bytes, nom || source || 'Application', icone);
      reprendreDonnees(ancienne);
      dessinerIcone(icone);
      afficherScriptActif();
      journal('Application chargée : ' + etat.app.nom + ' (' + octets(bytes) + ').');
      await lierApercu();
    });
    rafraichir();
  }

  async function choisirPreset(nom) {
    const preset = PRESETS[nom];
    if (!preset) return;
    await occupe(async () => {
      journalVide();
      journal('Téléchargement de ' + preset.nom + '…');
      const r = await fetch(preset.url);
      if (!r.ok) throw new Error('Fichier ' + preset.url + ' introuvable (' + r.status + ').');
      const bytes = new Uint8Array(await r.arrayBuffer());
      let nomReel = null, icone = null;
      try { nomReel = F.appName(bytes); } catch (e) { /* ignore */ }
      try { icone = F.appIcon(bytes); } catch (e) { /* ignore */ }
      const ancienne = etat.app;
      etat.app = nouvelleApp(bytes, nomReel || preset.nom, icone);
      reprendreDonnees(ancienne);
      dessinerIcone(icone);
      afficherScriptActif();
      journal('Application chargée : ' + etat.app.nom + ' (' + octets(bytes) + ').');
      await lierApercu();
    });
    rafraichir();
  }

  /* Les scripts choisis appartiennent à l'utilisateur, pas au .nwa :
   * on les garde quand on change d'application. */
  function reprendreDonnees(ancienne) {
    if (!ancienne || (!ancienne.scripts.length && !ancienne.externalData)) return;
    etat.app.scripts = ancienne.scripts.map((s) => ({ nom: s.nom, texte: s.texte }));
    etat.app.scriptActif = Math.min(ancienne.scriptActif, Math.max(0, etat.app.scripts.length - 1));
    etat.app.donneesBinaire = ancienne.donneesBinaire;
    etat.app.externalData = ancienne.externalData;
    etat.app.donneesNom = ancienne.donneesNom;
  }

  async function lierApercu() {
    const app = etat.app;
    if (!app) return;
    const ctx = await assets();
    journal('Liaison d\'essai (layout par défaut)…');
    app.donneesEmbarquees = false;
    try {
      app.binaire = await F.linkApp(ctx, app.data, LAYOUT_ESTIMATION, { externalData: app.externalData });
      const rem = app.binaire.length % F.AppSectorSize;
      app.taille = app.binaire.length + (rem ? F.AppSectorSize - rem : F.AppSectorSize);
      app.besoinDonnees = false;
      journal('Liaison OK : ' + octets(app.binaire.length) + ' de code, ' + octets(app.taille) + ' sur la flash (secteur de 64 Kio).', 'ok');
      if (app.externalData) {
        app.donneesEmbarquees = F.contientDonnees(app.binaire, app.externalData);
        if (app.donneesEmbarquees) {
          journal('Données embarquées dans le binaire (' + octets(app.externalData.length) + ').', 'ok');
        } else {
          journal('ATTENTION : cette app ne lit pas eadk_external_data, les scripts ne seraient pas embarqués.', 'ko');
        }
      }
    } catch (e) {
      if (String(e && e.message).includes('_eadk_external_data')) {
        app.binaire = null;
        app.besoinDonnees = true;
        journal('Cette app a besoin de données externes : ajoute un script .rose ci-dessous.', 'ko');
      } else {
        app.binaire = null;
        throw e;
      }
    }
  }

  function dessinerIcone(icone) {
    const canvas = $('icone-app');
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

  /* ───────────────────────── scripts .rose ───────────────────────── */

  async function chargerScripts(fichiers) {
    const app = etat.app;
    if (!app) { journal('Choisis d\'abord une application .nwa.', 'ko'); return; }
    await occupe(async () => {
      for (const f of fichiers) {
        if (estTexte(f.nom, f.bytes)) {
          app.scripts.push({ nom: f.nom, texte: decodeur.decode(f.bytes) });
          app.scriptActif = app.scripts.length - 1;
          app.donneesBinaire = false;
          journal('Script ajouté : ' + f.nom + ' (' + octets(f.bytes.length) + ').');
        } else {
          app.scripts = [];
          app.donneesBinaire = true;
          app.externalData = f.bytes;
          app.donneesNom = f.nom;
          journal('Fichier binaire chargé : ' + f.nom + ' (' + octets(f.bytes.length) + ').');
        }
      }
      majDonnees(app);
      afficherScriptActif();
      await lierApercu();
    });
  }

  function supprimerScript(i) {
    return occupe(async () => {
      const app = etat.app;
      if (!app) return;
      const [retire] = app.scripts.splice(i, 1);
      if (app.scriptActif >= app.scripts.length) app.scriptActif = Math.max(0, app.scripts.length - 1);
      majDonnees(app);
      afficherScriptActif();
      journal('Script retiré : ' + (retire ? retire.nom : i) + '.');
      await lierApercu();
    });
  }

  function selectionnerScript(i) {
    const app = etat.app;
    if (!app) return;
    app.scriptActif = i;
    afficherScriptActif();
    rafraichir();
  }

  async function embarquer() {
    const app = etat.app;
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
      journal('Données prêtes (' + app.donneesNom + ', ' + octets(app.externalData.length) + '), nouvelle liaison…');
      await lierApercu();
    });
  }

  function exporter() {
    const app = etat.app;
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
    const app = etat.app;
    if (!app) return;
    await occupe(async () => {
      app.scripts = [];
      app.scriptActif = 0;
      app.externalData = null;
      app.donneesNom = null;
      app.donneesBinaire = false;
      app.donneesEmbarquees = false;
      afficherScriptActif();
      journal('Scripts retirés.');
      await lierApercu();
    });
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
      const mib = (fw.externalAppsFlashEnd - fw.externalAppsFlashStart) / 1048576;
      $('info-libre').textContent = mib.toFixed(2) + ' Mio au total';
    } else {
      $('info-zone').textContent = 'inconnue';
      $('info-libre').textContent = 'inconnu';
    }
    if (etat.app && etat.app.taille) {
      const total = fw.externalAppsFlashEnd - fw.externalAppsFlashStart;
      const libre = total - etat.app.taille - F.AppSectorSize;
      $('info-libre').textContent = (Math.max(0, libre) / 1024).toFixed(0) + ' Kio libres après installation';
      $('info-libre').className = libre >= 0 ? 'vert' : 'rouge';
    }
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
      // Lectures hors carte (en-têtes canoniques) : disent si le firmware
      // accepte les adresses non listées dans la carte DFU.
      for (const adresse of [0x90000000, 0x90020000, 0x90420000]) {
        try { section('hors carte', adresse, await dfu.upload(adresse, 64)); }
        catch (e) { lignes.push('=== hors carte @ ' + hex(adresse) + ' : ÉCHEC ' + (e && e.message ? e.message : e)); }
      }
      $('dump').textContent = lignes.join('\n');
      $('bloc-dump').hidden = false;
      journal('Dump mémoire prêt : ' + lignes.length + ' lignes. Copie-le et envoie-le.', 'ok');
    });
  }

  /* ───────────────────────── installation ───────────────────────── */

  async function installer() {
    const app = etat.app, infos = etat.infos, dfu = etat.dfu;
    if (!app || !infos || !dfu) return;
    await occupe(async () => {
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
        journal('Liaison de ' + app.nom + ' pour ' + infos.model.name + ' (' + hex(layout.flashStart) + ')…');
        progression(0, 'Liaison');
        const image = await F.buildExternalAppsImage(ctx,
          [{ data: app.data, externalData: app.externalData }], layout,
          (p) => progression(p * 0.2, 'Liaison'));
        if (image.length > layout.flashLength) {
          throw new Error('L\'app ne tient pas dans la zone des apps externes (' + octets(image.length) + ' > ' + octets(layout.flashLength) + ').');
        }
        if (app.externalData && !F.contientDonnees(image, app.externalData)) {
          throw new Error('Les scripts ne seraient pas embarqués : cette app ne lit pas eadk_external_data. Retire-les ou choisis une app qui les lit.');
        }
        journal('Image prête : ' + octets(image.length) + (app.externalData ? ' (scripts inclus)' : '') + '.', 'ok');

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
        await dfu.leave(layout.flashStart);
        journal('Installation réussie. L\'app est dans le menu d\'accueil de la calculatrice.', 'ok');
      } catch (e) {
        journal('ÉCHEC : ' + (e && e.message ? e.message : e), 'ko');
        journal('Rien n\'est cassé : tu peux rebrancher la calculatrice et réessayer.', 'dim');
      } finally {
        try { if (etat.dfu) await etat.dfu.close(); } catch (e) { /* appareil déjà reparti */ }
        etat.dfu = null;
        etat.infos = null;
        $('infos-calc').hidden = true;
        $('etat-connect').textContent = 'Non connectée';
        $('etat-connect').className = 'etat-connect';
      }
    });
  }

  /* ───────────────────────── état des boutons ───────────────────────── */

  function rafraichir() {
    const app = etat.app;
    const pret = !!(app && app.binaire && etat.dfu && etat.infos && $('chk-compris').checked);
    $('btn-installer').disabled = !(pret && !etat.occupe);
    $('btn-connecter').disabled = etat.occupe;
    $('btn-dump').disabled = !(etat.dfu && etat.infos) || etat.occupe;
    $('btn-choisir-app').disabled = etat.occupe;
    $('chk-compris').disabled = etat.occupe;
    $('btn-installer').textContent = etat.occupe && etat.dfu ? 'INSTALLATION EN COURS…' : 'INSTALLER SUR LA CALCULATRICE';
    $('etape-installation').classList.toggle('inactive', !(etat.dfu && etat.infos));

    $('apercu-app').hidden = !app;
    if (app) {
      $('nom-app').textContent = app.nom;
      $('taille-app').textContent = app.taille ? octets(app.taille) : '—';
      $('meta-app').textContent = app.binaire
        ? (octets(app.binaire.length) + ' de code lié')
        : (app.besoinDonnees ? 'données externes requises' : 'liaison…');
    }

    // Bloc scripts .rose
    const ta = $('editeur-donnees');
    $('fichier-donnees').disabled = !app || etat.occupe;
    $('btn-embarquer').disabled = !(app && !etat.occupe && (ta.value.length || app.scripts.length || app.externalData));
    $('btn-exporter').disabled = !(app && !etat.occupe && (app.externalData || ta.value.length));
    $('btn-retirer').disabled = !(app && !etat.occupe && (app.externalData || app.scripts.length));

    const liste = $('liste-scripts');
    liste.textContent = '';
    if (app && app.scripts.length) {
      liste.hidden = false;
      app.scripts.forEach((s, i) => {
        const li = document.createElement('li');
        if (i === app.scriptActif) li.className = 'active';
        const span = document.createElement('span');
        span.textContent = s.nom + ' · ' + octets(encodeur.encode(s.texte).length);
        li.appendChild(span);
        const btn = document.createElement('button');
        btn.type = 'button';
        btn.textContent = '×';
        btn.title = 'Retirer ce script';
        btn.addEventListener('click', (e) => { e.stopPropagation(); supprimerScript(i).catch((err) => journal('Erreur : ' + err.message, 'ko')); });
        li.appendChild(btn);
        li.addEventListener('click', () => selectionnerScript(i));
        liste.appendChild(li);
      });
      const lot = document.createElement('li');
      lot.className = 'lot';
      lot.textContent = app.scripts.length > 1 ? 'LOT ROSE · ' + app.scripts.length + ' SCRIPTS' : 'SCRIPT BRUT';
      liste.appendChild(lot);
    } else {
      liste.hidden = true;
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

    for (const puce of document.querySelectorAll('.puce[data-app]')) puce.disabled = etat.occupe;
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
      const file = e.target.files && e.target.files[0];
      if (!file) return;
      try { await chargerApp(await lireFichier(file), file.name); }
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
      const file = e.dataTransfer.files && e.dataTransfer.files[0];
      if (!file) return;
      try { await chargerApp(await lireFichier(file), file.name); }
      catch (err) { journal('Fichier refusé : ' + err.message, 'ko'); }
    });
    zone.addEventListener('click', (e) => { if (e.target === zone) $('fichier-app').click(); });

    for (const puce of document.querySelectorAll('.puce[data-app]')) {
      puce.addEventListener('click', () => {
        choisirPreset(puce.dataset.app).catch((e) => journal('Erreur : ' + e.message, 'ko'));
      });
    }

    $('fichier-donnees').addEventListener('change', async (e) => {
      const files = e.target.files;
      if (!files || !files.length) return;
      try { await chargerScripts(await lireFichiers(files)); }
      catch (err) { journal('Script refusé : ' + err.message, 'ko'); }
      e.target.value = '';
    });
    $('editeur-donnees').addEventListener('input', () => {
      const app = etat.app;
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
  }

  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', init);
  else init();
})();
