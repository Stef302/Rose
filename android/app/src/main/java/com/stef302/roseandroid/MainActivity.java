package com.stef302.roseandroid;

import android.app.Activity;
import android.os.Bundle;
import android.util.Base64;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;

import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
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

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        web = new WebView(this);
        WebSettings reglages = web.getSettings();
        reglages.setJavaScriptEnabled(true);
        reglages.setDomStorageEnabled(true);   // localStorage : écran Fichiers
        reglages.setAllowFileAccess(true);
        web.setWebViewClient(new WebViewClient() {
            @Override
            public void onPageFinished(WebView vue, String url) {
                preparerMorceaux();
                injecter(0);
            }
        });
        setContentView(web);
        web.loadUrl("file:///android_asset/rose/index.html");
    }

    private void preparerMorceaux() {
        try {
            InputStream entree = getAssets().open("rose/rose.wasm");
            ByteArrayOutputStream sortie = new ByteArrayOutputStream();
            byte[] tampon = new byte[8192];
            int n;
            while ((n = entree.read(tampon)) != -1) sortie.write(tampon, 0, n);
            entree.close();
            String base64 = Base64.encodeToString(sortie.toByteArray(), Base64.NO_WRAP);
            final int taille = 65536;
            for (int i = 0; i < base64.length(); i += taille) {
                morceaux.add(base64.substring(i, Math.min(i + taille, base64.length())));
            }
        } catch (Exception e) {
            morceaux.clear();
        }
    }

    private void injecter(final int index) {
        if (index >= morceaux.size()) {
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
