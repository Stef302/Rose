/* Rose Flasheur - logique de la page (sélection d'app, script .rose embarqué,
 * connexion WebUSB, liaison .nwa puis effacement/écriture de la zone des
 * apps externes). */
(function () {
  'use strict';

  const F = globalThis.RoseFlasher;
  const $ = (id) => document.getElementById(id);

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
    app: null,      // { data, nom, icone, externalData, donneesNom, binaire, taille }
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

  /* ───────────────────────── choix de l'app ───────────────────────── */

  function octets(valeur) {
    const n = typeof valeur === 'number' ? valeur : valeur.length;
    return n < 1024 ? n + ' o' : (n / 1024).toFixed(1) + ' Kio';
  }
  function hex(v) { return '0x' + (v >>> 0).toString(16).padStart(8, '0'); }

  function nouvelleApp(bytes, nom, icone) {
    return {
      data: bytes, nom, icone,
      externalData: null, donneesNom: null, donneesTexte: null, donneesBinaire: false,
      binaire: null, taille: 0, besoinDonnees: false, donneesEmbarquees: false,
    };
  }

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
      journal('Application chargée : ' + etat.app.nom + ' (' + octets(bytes) + ').');
      await lierApercu();
    });
    rafraichir();
  }

  /* Le script choisi appartient à l'utilisateur, pas au .nwa : on le garde
   * quand on change d'application. */
  function reprendreDonnees(ancienne) {
    if (!ancienne || !ancienne.externalData) return;
    etat.app.externalData = ancienne.externalData;
    etat.app.donneesNom = ancienne.donneesNom;
    etat.app.donneesTexte = ancienne.donneesTexte;
    etat.app.donneesBinaire = ancienne.donneesBinaire;
    $('editeur-donnees').value = ancienne.donneesTexte || '';
    $('editeur-donnees').disabled = ancienne.donneesBinaire;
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
      journal('Application chargée : ' + etat.app.nom + ' (' + octets(bytes) + ').');
      await lierApercu();
    });
    rafraichir();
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
          journal('Script embarqué dans le binaire (' + octets(app.externalData.length) + ').', 'ok');
        } else {
          journal('ATTENTION : cette app ne lit pas eadk_external_data, le script ne serait pas embarqué.', 'ko');
        }
      }
    } catch (e) {
      if (String(e && e.message).includes('_eadk_external_data')) {
        app.binaire = null;
        app.besoinDonnees = true;
        journal('Cette app a besoin de données externes : charge un script .rose ci-dessous.', 'ko');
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

  /* ───────────────────────── script .rose embarqué ───────────────────────── */

  function estTexte(nom, bytes) {
    if (/\.(rose|txt|md|json|csv|xml)$/i.test(nom || '')) return true;
    if (bytes.includes(0)) return false;
    try { new TextDecoder('utf-8', { fatal: true }).decode(bytes); return true; }
    catch (e) { return false; }
  }

  function nomPropre(nom) {
    return String(nom || 'script.rose').replace(/[^A-Za-z0-9._-]/g, '_');
  }

  async function chargerDonnees(bytes, nom) {
    const app = etat.app;
    if (!app) { journal('Choisis d\'abord une application .nwa.', 'ko'); return; }
    await occupe(async () => {
      app.externalData = bytes;
      app.donneesNom = nom || 'donnees.bin';
      app.donneesBinaire = !estTexte(nom, bytes);
      const editeur = $('editeur-donnees');
      if (app.donneesBinaire) {
        app.donneesTexte = null;
        editeur.value = '';
        editeur.disabled = true;
        editeur.placeholder = 'Fichier binaire de ' + octets(bytes.length) + ' : pas d\'édition texte.';
        journal('Données externes binaires chargées (' + octets(bytes.length) + ').');
      } else {
        app.donneesTexte = new TextDecoder().decode(bytes);
        editeur.value = app.donneesTexte;
        editeur.disabled = false;
        journal('Script chargé (' + octets(bytes.length) + ', ' + nom + ').');
      }
      await lierApercu();
    });
  }

  async function embarquerTexte() {
    const app = etat.app;
    if (!app || app.donneesBinaire) return;
    const texte = $('editeur-donnees').value;
    if (!texte.length) { journal('Le script est vide.', 'ko'); return; }
    await occupe(async () => {
      app.externalData = new TextEncoder().encode(texte);
      app.donneesTexte = texte;
      app.donneesNom = app.donneesNom || nomPropre(app.nom + '.rose');
      journal('Script prêt à embarquer (' + octets(app.externalData.length) + '), nouvelle liaison…');
      await lierApercu();
    });
  }

  function exporterDonnees() {
    const app = etat.app;
    if (!app) return;
    const contenu = app.donneesBinaire
      ? (app.externalData || new Uint8Array(0))
      : new TextEncoder().encode($('editeur-donnees').value);
    if (!contenu.length) { journal('Rien à exporter.', 'ko'); return; }
    const blob = new Blob([contenu], { type: app.donneesBinaire ? 'application/octet-stream' : 'text/plain;charset=utf-8' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = nomPropre(app.donneesNom || app.nom + '.rose');
    document.body.appendChild(a);
    a.click();
    a.remove();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
    journal('Exporté : ' + a.download + ' (' + octets(contenu.length) + ').', 'ok');
  }

  async function retirerDonnees() {
    const app = etat.app;
    if (!app) return;
    await occupe(async () => {
      app.externalData = null;
      app.donneesNom = null;
      app.donneesTexte = null;
      app.donneesBinaire = false;
      app.donneesEmbarquees = false;
      const editeur = $('editeur-donnees');
      editeur.value = '';
      editeur.disabled = false;
      editeur.placeholder = '… ou colle ici un script Rose, puis EMBARQUER';
      journal('Script retiré.');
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
        $('etat-connect').textContent = 'Échec de la connexion';
        $('etat-connect').className = 'etat-connect ko';
        const message = e && e.name === 'NotFoundError'
          ? 'Aucune calculatrice sélectionnée.'
          : (e && e.message ? e.message : e);
        journal('Connexion impossible : ' + message, 'ko');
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
          throw new Error('Le script ne serait pas embarqué : cette app ne lit pas eadk_external_data. Retire le script ou choisis une app qui le lit.');
        }
        journal('Image prête : ' + octets(image.length) + (app.externalData ? ' (script inclus)' : '') + '.', 'ok');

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

    // Bloc script .rose
    const editeur = $('editeur-donnees');
    $('btn-embarquer').disabled = !(app && !app.donneesBinaire && editeur.value.length && !etat.occupe);
    $('btn-exporter').disabled = !(app && (app.externalData || editeur.value.length) && !etat.occupe);
    $('btn-retirer').disabled = !(app && app.externalData && !etat.occupe);
    $('fichier-donnees').disabled = !app || etat.occupe;
    editeur.disabled = !app || app.donneesBinaire || etat.occupe;

    const etatDonnees = $('etat-donnees');
    if (app && app.externalData) {
      etatDonnees.textContent = (app.donneesNom || 'données') + ' · ' + octets(app.externalData.length) +
        (app.donneesEmbarquees ? ' · embarqué' : ' · NON lu par l\'app');
      etatDonnees.className = 'donnees-etat ' + (app.donneesEmbarquees ? 'ok' : 'ko');
    } else if (app && app.besoinDonnees) {
      etatDonnees.textContent = 'requis par cette app';
      etatDonnees.className = 'donnees-etat ko';
    } else {
      etatDonnees.textContent = 'aucun script';
      etatDonnees.className = 'donnees-etat';
    }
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
      const file = e.target.files && e.target.files[0];
      if (!file) return;
      try { await chargerDonnees(await lireFichier(file), file.name); }
      catch (err) { journal('Script refusé : ' + err.message, 'ko'); }
      e.target.value = '';
    });
    $('btn-embarquer').addEventListener('click', () => {
      embarquerTexte().catch((e) => journal('Erreur : ' + e.message, 'ko'));
    });
    $('btn-exporter').addEventListener('click', exporterDonnees);
    $('btn-retirer').addEventListener('click', () => {
      retirerDonnees().catch((e) => journal('Erreur : ' + e.message, 'ko'));
    });
    $('editeur-donnees').addEventListener('input', rafraichir);

    $('btn-connecter').addEventListener('click', connecter);
    $('chk-compris').addEventListener('change', rafraichir);
    $('btn-installer').addEventListener('click', installer);
    rafraichir();
  }

  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', init);
  else init();
})();
