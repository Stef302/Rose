package com.stef302.roseandroid;

import android.app.Activity;
import android.os.Build;
import android.os.Bundle;
import android.util.Base64;
import android.view.View;
import android.view.WindowManager;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;

import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.List;

/**
 * COQUE ANDROID MINIMALE.
 *
 * Cette Activity ne contient AUCUNE logique d'écran, aucun bouton, aucun
 * libellé, aucune navigation : tout cela est écrit en Rose dans
 * android-rose/app.rose, transpilé en app.js par `rose transpile --cible js`.
 *
 * Son unique rôle est de fournir au JS le module WebAssembly du moteur Rose :
 * les WebView Android refusant `fetch('file:///android_asset/...')` (origine
 * nulle), on lit l'asset ici et on l'injecte en base64 par morceaux de 64 Kio
 * pour rester sous la limite detransaction Binder.
 */
public class MainActivity extends Activity {

    private WebView web;
    private final List<String> morceaux = new ArrayList<String>();
    private boolean initialisationLancee = false;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        appliquerAffichageBordEnBord();

        web = new WebView(this);
        // Évite le flash blanc avant l'application du thème sombre par le JS.
        web.setBackgroundColor(0xFF212121);
        WebSettings reglages = web.getSettings();
        reglages.setJavaScriptEnabled(true);
        reglages.setDomStorageEnabled(true);   // localStorage : écran Fichiers
        reglages.setAllowFileAccess(true);
        web.setWebViewClient(new WebViewClient() {
            @Override
            public void onPageFinished(WebView vue, String url) {
                // WebView peut signaler plusieurs finitions de chargement : sans
                // ce garde-fou les morceaux s'accumulaient et le WASM injecté
                // devenait plusieurs modules concaténés (instantiation en échec).
                if (initialisationLancee) return;
                initialisationLancee = true;
                if (!attenteJs.isEmpty()) {
                    web.evaluateJavascript(attenteJs, null);
                    attenteJs = "";
                }
                transmettreReglagesWasm();
                if (preparerMorceaux()) injecter(0);
            }
        });
        setContentView(web);
        web.loadUrl("file:///android_asset/rose/index.html");
    }

    /** L'immersive sticky peut être révoqué quand la fenêtre reprend le focus
     *  (notification, clavier, etc.) : on réapplique les drapeaux. */
    @Override
    public void onWindowFocusChanged(boolean aLeFocus) {
        super.onWindowFocusChanged(aLeFocus);
        if (aLeFocus) appliquerAffichageBordEnBord();
    }

    /**
     * Masque la BARRE DE NAVIGATION SYSTÈME (boutons Android en bas de
     * l'écran) et, quand l'API le permet, rend la barre d'état transparente :
     * c'est la « barre rose » visible sur la capture. Détection par API :
     *   - API >= 19  : SYSTEM_UI_FLAG_IMMERSIVE_STICKY + HIDE_NAVIGATION ;
     *   - API >= 21  : barre d'état translucide (coloré en #212121 par le WebView) ;
     *   - API >= 35  : Window.setNavigationBarColor force le noir car Android 15
     *                  interdit les barres transparentes (edge-to-edge obligatoire).
     * La BARRE D'ONGLETS DE L'APP (Éditeur/Console/…) est, elle, contrôlée
     * depuis l'écran « À propos » (`btn_nav` -> classe CSS `sans-nav`) :
     * `res/values/strings.xml` contient aussi `masquer_barre_onglets` pour un
     * réglage persistant simple (false par défaut = onglets visibles).
     * INCERTITUDE : sans appareil ici, le rendu réel des barres système n'a
     * pas pu être vérifié ; seul le code Java est compilé et signé dans l'APK.
     */
    private void appliquerAffichageBordEnBord() {
        View decor = getWindow().getDecorView();
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.KITKAT) {
            int drapeaux = View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE;
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                getWindow().setStatusBarColor(0xFF000000);
            }
            decor.setSystemUiVisibility(drapeaux);
        }
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
            // Android 15+ (API 35) refuse une barre de navigation transparente.
            if (Build.VERSION.SDK_INT >= 35) getWindow().setNavigationBarColor(0xFF212121);
            else getWindow().setNavigationBarColor(0x00000000);
        }
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_DRAWS_SYSTEM_BAR_BACKGROUNDS);
        // ATTENTION : la barre d'onglets de l'APP (Éditeur/Console/…) reste
        // VISIBLE. Le réglage « Afficher/masquer » de l'écran À propos agit
        // uniquement sur `body.sans-nav` côté JS ; la coque Android ne touche
        // qu'aux barres SYSTÈME (status + navigation).
    }

    private String attenteJs = "";

    private void webEvalApresChargement(String js) {
        attenteJs = attenteJs.isEmpty() ? js : attenteJs + ";" + js;
    }

    private boolean preparerMorceaux() {
        morceaux.clear();
        try {
            InputStream entree = getAssets().open("rose/rose.wasm");
            ByteArrayOutputStream sortie = new ByteArrayOutputStream();
            byte[] tampon = new byte[8192];
            int n;
            while ((n = entree.read(tampon)) != -1) sortie.write(tampon, 0, n);
            entree.close();
            if (sortie.size() == 0) throw new IOException("asset rose.wasm vide");
            String base64 = Base64.encodeToString(sortie.toByteArray(), Base64.NO_WRAP);
            final int taille = 65536;
            for (int i = 0; i < base64.length(); i += taille) {
                morceaux.add(base64.substring(i, Math.min(i + taille, base64.length())));
            }
            return true;
        } catch (Exception e) {
            signalerErreur("Lecture de rose.wasm impossible : " + e);
            return false;
        }
    }

    /** Transmet à la WebView les réglages WASM déclarés dans strings.xml.
     *  Le JS ne les écrase QUE si l'utilisateur n'a pas déjà enregistré un
     *  réglage personnalisé dans localStorage (voir pont.reglagesWasm()). */
    private void transmettreReglagesWasm() {
        try {
            JSONObject r = new JSONObject();
            r.put("urlWasm", getString(R.string.url_wasm));
            r.put("urlChecksums", getString(R.string.url_checksums));
            r.put("shaAttendu", getString(R.string.sha_wasm_attendu));
            r.put("majAuto", Boolean.parseBoolean(getString(R.string.maj_auto)));
            web.evaluateJavascript("pont.definirReglagesParDefaut(" + r.toString() + ")", null);
        } catch (Exception e) {
            signalerErreur("Réglages WASM : " + e);
        }
    }

    /** Transmet l'erreur au rendu Rose au lieu de laisser l'écran bloqué. */
    private void signalerErreur(String message) {
        web.evaluateJavascript("pont.erreurInitialisation(" + JSONObject.quote(message) + ")", null);
    }

    private void injecter(final int index) {
        if (index >= morceaux.size()) {
            if (morceaux.isEmpty()) {
                signalerErreur("Aucun octet WASM à injecter.");
                return;
            }
            web.evaluateJavascript("pont.roseInitialiser(window.roseOctets.join(''))", null);
            return;
        }
        String js = "window.roseOctets=window.roseOctets||[];window.roseOctets.push("
                + JSONObject.quote(morceaux.get(index)) + ");";
        web.evaluateJavascript(js, new android.webkit.ValueCallback<String>() {
            @Override
            public void onReceiveValue(String valeur) { injecter(index + 1); }
        });
    }

    @Override
    public void onBackPressed() {
        // La navigation entre écrans est gérée par Rose : le bouton système
        // revient simplement à l'éditeur plutôt que de quitter l'application.
        web.evaluateJavascript("pont.agir('nav:0','')", null);
    }
}
