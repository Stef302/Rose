package com.stef302.roseandroid;

import android.app.Activity;
import android.os.Bundle;
import android.util.Base64;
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
                if (preparerMorceaux()) injecter(0);
            }
        });
        setContentView(web);
        web.loadUrl("file:///android_asset/rose/index.html");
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
