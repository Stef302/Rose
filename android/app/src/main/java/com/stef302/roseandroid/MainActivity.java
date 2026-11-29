package com.stef302.roseandroid;

import android.app.Activity;
import android.content.Intent;
import android.content.SharedPreferences;
import android.net.Uri;
import android.os.Bundle;
import android.os.SystemClock;
import android.view.LayoutInflater;
import android.view.View;
import android.webkit.JavascriptInterface;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.widget.Button;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.TextView;
import android.widget.Toast;

import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Application Rose pour Android — interface 100 % native (5 écrans en XML) et
 * moteur réel Rose embarqué sous forme de module WebAssembly exécuté dans une
 * WebView LOCALE (aucun réseau, aucun serveur, aucun plug-in tiers).
 *
 * Le module WASM est le fichier docs/telechargements/rose-wasm.wasm du dépôt
 * Rose : il exporte l'ABI C rose_* documentée dans rose/docs/ARCHI_WASM_PONT.md
 * et utilisée par docs/rose-wasm.js. Aucun moteur factice n'est implémenté ici.
 */
public class MainActivity extends Activity {

    private static final int DEMANDE_OUVRIR = 101;
    private static final int DEMANDE_ENREGISTRER = 102;

    private WebView webView;
    private boolean moteurPret = false;
    private String versionMoteur = "(chargement…)";
    private int compteur = 0;
    private final Map<String, RoseCallback> enAttente = new HashMap<String, RoseCallback>();
    private final List<Runnable> aExecuterQuandPret = new ArrayList<Runnable>();

    private View[] ecrans;
    private Button[] nav;
    private EditText editeur;
    private TextView sortieConsole;
    private TextView metaConsole;
    private TextView statutEditeur;
    private TextView statutFichiers;
    private TextView versionAPropos;

    /** Callback Java d'une commande envoyée au moteur WASM. */
    private interface RoseCallback {
        void surResultat(String resultat, String erreur);
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        SharedPreferences prefs = getSharedPreferences("rose_android", MODE_PRIVATE);
        setTheme(prefs.getBoolean("sombre", false) ? R.style.AppTheme_Dark : R.style.AppTheme_Light);
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        installerEcrans();
        installerNavigation();
        installerEditeur();
        installerExemples();
        installerFichiers();
        installerAPropos();
        initialiserMoteur();
    }

    // ── Navigation entre les 5 écrans ──────────────────────────────────────

    private void installerEcrans() {
        FrameLayout conteneur = (FrameLayout) findViewById(R.id.ecrans);
        LayoutInflater inflateur = LayoutInflater.from(this);
        ecrans = new View[] {
            inflateur.inflate(R.layout.screen_editor, conteneur, false),
            inflateur.inflate(R.layout.screen_console, conteneur, false),
            inflateur.inflate(R.layout.screen_exemples, conteneur, false),
            inflateur.inflate(R.layout.screen_fichiers, conteneur, false),
            inflateur.inflate(R.layout.screen_apropos, conteneur, false)
        };
        for (int i = 0; i < ecrans.length; i++) {
            conteneur.addView(ecrans[i]);
        }
        nav = new Button[] {
            (Button) findViewById(R.id.nav_0), (Button) findViewById(R.id.nav_1),
            (Button) findViewById(R.id.nav_2), (Button) findViewById(R.id.nav_3),
            (Button) findViewById(R.id.nav_4)
        };
        afficherEcran(0);
    }

    private void installerNavigation() {
        for (int i = 0; i < nav.length; i++) {
            final int index = i;
            nav[i].setOnClickListener(new View.OnClickListener() {
                @Override public void onClick(View v) { afficherEcran(index); }
            });
        }
    }

    private void afficherEcran(int index) {
        for (int i = 0; i < ecrans.length; i++) {
            ecrans[i].setVisibility(i == index ? View.VISIBLE : View.GONE);
            nav[i].setAlpha(i == index ? 1.0f : 0.55f);
        }
    }

    // ── Écran Éditeur ───────────────────────────────────────────────────────

    private void installerEditeur() {
        editeur = (EditText) findViewById(R.id.code);
        editeur.setText("x = 5\n>> 3x - 7x");
        editeur.addTextChangedListener(new Coloration());
        statutEditeur = (TextView) findViewById(R.id.statut_editeur);
        sortieConsole = (TextView) findViewById(R.id.sortie_console);
        metaConsole = (TextView) findViewById(R.id.meta_console);
        findViewById(R.id.btn_clear_console).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                sortieConsole.setText("");
                metaConsole.setText(R.string.console_vide);
            }
        });

        findViewById(R.id.btn_exec).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { executer(editeur.getText().toString(), "execute"); }
        });
        findViewById(R.id.btn_analyse).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { executer(editeur.getText().toString(), "analyse"); }
        });
        findViewById(R.id.btn_latex).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { executer(editeur.getText().toString(), "latex"); }
        });
        findViewById(R.id.btn_clear).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { editeur.setText(""); }
        });
        findViewById(R.id.btn_exemple).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                editeur.setText(Exemples.CALCUL_FORMEL.source);
                afficherEcran(0);
            }
        });
    }

    // ── Console ─────────────────────────────────────────────────────────────

    private void executer(final String source, final String methode) {
        final long debut = SystemClock.elapsedRealtime();
        Runnable tache = new Runnable() {
            @Override public void run() {
                final String id = "cmd" + (++compteur);
                enAttente.put(id, new RoseCallback() {
                    @Override public void surResultat(String resultat, String erreur) {
                        long ms = SystemClock.elapsedRealtime() - debut;
                        StringBuilder sb = new StringBuilder();
                        sb.append(">>> source (").append(methode).append(")\n");
                        sb.append(source).append('\n');
                        sb.append("——— sortie · ").append(ms).append(" ms ———\n");
                        if (erreur != null && erreur.length() > 0) {
                            sb.append("Erreur : ").append(erreur).append('\n');
                        }
                        sb.append(resultat == null ? "" : resultat);
                        sb.append('\n');
                        sortieConsole.append(sb.toString());
                        metaConsole.setText("Dernière commande : " + methode + " · " + ms + " ms");
                        afficherEcran(1);
                    }
                });
                String js = "roseExecuter(" + citer(id) + "," + citer(source) + "," + citer(methode) + ")";
                webView.evaluateJavascript(js, null);
            }
        };
        if (moteurPret) {
            tache.run();
        } else {
            aExecuterQuandPret.add(tache);
            sortieConsole.append("En attente du moteur WASM…\n");
            afficherEcran(1);
        }
    }

    // ── Écran Exemples ──────────────────────────────────────────────────────

    private void installerExemples() {
        View ecran = ecrans[2];
        android.widget.LinearLayout liste = (android.widget.LinearLayout) ecran.findViewById(R.id.liste_exemples);
        LayoutInflater inflateur = LayoutInflater.from(this);
        for (final Exemples ex : Exemples.TOUS) {
            View carte = inflateur.inflate(R.layout.item_exemple, liste, false);
            ((TextView) carte.findViewById(R.id.titre)).setText(ex.titre);
            ((TextView) carte.findViewById(R.id.description)).setText(ex.description);
            carte.findViewById(R.id.btn_charger).setOnClickListener(new View.OnClickListener() {
                @Override public void onClick(View v) {
                    editeur.setText(ex.source);
                    statutEditeur.setText("Exemple chargé : " + ex.titre);
                    afficherEcran(0);
                }
            });
            carte.findViewById(R.id.btn_executer).setOnClickListener(new View.OnClickListener() {
                @Override public void onClick(View v) {
                    editeur.setText(ex.source);
                    executer(ex.source, "execute");
                }
            });
            liste.addView(carte);
        }
    }

    // ── Écran Fichiers (Storage Access Framework) ───────────────────────────

    private void installerFichiers() {
        statutFichiers = (TextView) findViewById(R.id.statut_fichiers);
        findViewById(R.id.btn_ouvrir).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType("*/*");
                startActivityForResult(intent, DEMANDE_OUVRIR);
            }
        });
        findViewById(R.id.btn_enregistrer).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType("*/*");
                intent.putExtra(Intent.EXTRA_TITLE, "programme.rose");
                startActivityForResult(intent, DEMANDE_ENREGISTRER);
            }
        });
    }

    @Override
    protected void onActivityResult(int requete, int resultat, Intent donnees) {
        super.onActivityResult(requete, resultat, donnees);
        if (resultat != RESULT_OK || donnees == null || donnees.getData() == null) return;
        Uri uri = donnees.getData();
        try {
            if (requete == DEMANDE_OUVRIR) {
                InputStream entree = getContentResolver().openInputStream(uri);
                String texte = lireTout(entree);
                editeur.setText(texte);
                statutFichiers.setText("Ouvert : " + nom(uri));
                afficherEcran(0);
            } else if (requete == DEMANDE_ENREGISTRER) {
                OutputStream sortie = getContentResolver().openOutputStream(uri);
                sortie.write(editeur.getText().toString().getBytes("UTF-8"));
                sortie.flush();
                sortie.close();
                statutFichiers.setText("Enregistré : " + nom(uri));
            }
        } catch (Exception e) {
            Toast.makeText(this, "Erreur fichier : " + e.getMessage(), Toast.LENGTH_LONG).show();
        }
    }

    private static String nom(Uri uri) {
        String dernier = uri.getLastPathSegment();
        return dernier == null ? uri.toString() : dernier;
    }

    private static String lireTout(InputStream entree) throws Exception {
        if (entree == null) throw new Exception("flux vide");
        try {
            ByteArrayOutputStream tampon = new ByteArrayOutputStream();
            byte[] morceau = new byte[8192];
            int n;
            while ((n = entree.read(morceau)) != -1) tampon.write(morceau, 0, n);
            return new String(tampon.toByteArray(), "UTF-8");
        } finally {
            entree.close();
        }
    }

    // ── Écran À propos / réglages ───────────────────────────────────────────

    private void installerAPropos() {
        versionAPropos = (TextView) findViewById(R.id.version_moteur);
        ((TextView) findViewById(R.id.version_langage)).setText(
            "Version du langage (CLI Rose mesurée ici) : Rose 0.1.93");
        findViewById(R.id.btn_clair).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { changerTheme(false); }
        });
        findViewById(R.id.btn_sombre).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) { changerTheme(true); }
        });
        ((Button) findViewById(R.id.btn_test_moteur)).setOnClickListener(new View.OnClickListener() {
            @Override public void onClick(View v) {
                executer(">> 2 ^ 100", "execute");
            }
        });
    }

    private void changerTheme(boolean sombre) {
        getSharedPreferences("rose_android", MODE_PRIVATE).edit().putBoolean("sombre", sombre).apply();
        recreate();
    }

    // ── Moteur Rose WASM dans une WebView locale ────────────────────────────

    private void initialiserMoteur() {
        webView = (WebView) findViewById(R.id.webview_moteur);
        webView.getSettings().setJavaScriptEnabled(true);
        webView.getSettings().setAllowFileAccess(true);
        webView.getSettings().setAllowContentAccess(false);
        webView.getSettings().setSupportZoom(false);
        webView.addJavascriptInterface(new PontJavascript(), "AndroidBridge");
        webView.setWebViewClient(new WebViewClient() {
            @Override public void onPageFinished(WebView vue, String url) {
                try {
                    InputStream entree = getAssets().open("rose/rose.wasm");
                    byte[] octets = lireOctets(entree);
                    String base64 = android.util.Base64.encodeToString(octets, android.util.Base64.NO_WRAP);
                    // Une transaction Binder Android plafonne à ~1 Mo : on
                    // injecte le base64 (~1,3 Mo) par morceaux de 64 Kio, dans
                    // un tableau JS, puis on joint avant instantiation.
                    final int tailleMorceau = 65536;
                    vue.evaluateJavascript("window.roseOctets = [];", null);
                    int nombreMorceaux = (base64.length() + tailleMorceau - 1) / tailleMorceau;
                    for (int i = 0; i < nombreMorceaux; i++) {
                        String morceau = base64.substring(i * tailleMorceau,
                                Math.min(base64.length(), (i + 1) * tailleMorceau));
                        vue.evaluateJavascript("window.roseOctets.push(" + citer(morceau) + ");", null);
                    }
                    vue.evaluateJavascript(
                        "roseInitialiser(window.roseOctets.join(''))"
                        + ".then(function(v){AndroidBridge.onPret(v);})"
                        + ".catch(function(e){AndroidBridge.onErreur(String(e));})", null);
                } catch (Exception e) {
                    statutEditeur.setText("Impossible de lire rose.wasm : " + e.getMessage());
                }
            }
        });
        webView.loadUrl("file:///android_asset/rose/index.html");
    }

    private static byte[] lireOctets(InputStream entree) throws Exception {
        try {
            ByteArrayOutputStream tampon = new ByteArrayOutputStream();
            byte[] morceau = new byte[16384];
            int n;
            while ((n = entree.read(morceau)) != -1) tampon.write(morceau, 0, n);
            return tampon.toByteArray();
        } finally {
            entree.close();
        }
    }

    private static String citer(String valeur) {
        return JSONObject.quote(valeur == null ? "" : valeur);
    }

    /** Pont Javascript -> Java. Les callbacks WebView ne sont pas sur le UI thread. */
    public class PontJavascript {
        @JavascriptInterface
        public void onPret(String version) {
            runOnUiThread(new Runnable() {
                @Override public void run() {
                    moteurPret = true;
                    versionMoteur = version == null ? "" : version;
                    statutEditeur.setText("Moteur prêt — " + versionMoteur);
                    versionAPropos.setText(versionMoteur);
                    for (Runnable tache : aExecuterQuandPret) tache.run();
                    aExecuterQuandPret.clear();
                }
            });
        }

        @JavascriptInterface
        public void onErreur(String message) {
            runOnUiThread(new Runnable() {
                @Override public void run() {
                    statutEditeur.setText("Erreur du moteur WASM : " + message);
                    versionAPropos.setText("Erreur : " + message);
                }
            });
        }

        @JavascriptInterface
        public void onResultat(String id, String resultat, String erreur) {
            runOnUiThread(new Runnable() {
                @Override public void run() {
                    RoseCallback callback = enAttente.remove(id);
                    if (callback != null) callback.surResultat(resultat, erreur);
                }
            });
        }
    }
}
