package com.stef302.roseandroid;

import android.text.Editable;
import android.text.TextWatcher;
import android.text.style.ForegroundColorSpan;
import android.widget.EditText;

import java.util.regex.Matcher;
import java.util.regex.Pattern;

/** Coloration syntaxique volontairement simple et sans dépendance :
 *  mots-clés, nombres et opérateur de sortie « >> ».
 *  Les spans sont posés sur l'Editable existant (aucun texte n'est remplacé),
 *  donc le curseur et l'historique de saisie restent intacts. */
final class Coloration implements TextWatcher {

    private static final int COULEUR_MOT_CLE = 0xFF1565C0;
    private static final int COULEUR_NOMBRE = 0xFF2E7D32;
    private static final int COULEUR_SORTIE = 0xFFC62828;

    private static final Pattern NOMBRES = Pattern.compile("\\b\\d+(?:\\.\\d+)?\\b");
    private static final Pattern SORTIE = Pattern.compile(">>");
    private static final String[] MOTS_CLES = {
        "si", "sinon", "pour", "tantque", "fonction", "fn", "retour",
        "variable", "var", "vrai", "faux", "et", "ou", "non", "dans"
    };

    private boolean enCours = false;

    Coloration() { }

    @Override public void beforeTextChanged(CharSequence s, int debut, int avant, int apres) { }

    @Override public void onTextChanged(CharSequence s, int debut, int avant, int apres) { }

    @Override
    public void afterTextChanged(Editable editable) {
        if (enCours) return;
        enCours = true;
        try {
            for (ForegroundColorSpan span : editable.getSpans(0, editable.length(), ForegroundColorSpan.class)) {
                editable.removeSpan(span);
            }
            colorer(editable, SORTIE.matcher(editable), COULEUR_SORTIE);
            colorer(editable, NOMBRES.matcher(editable), COULEUR_NOMBRE);
            for (String mot : MOTS_CLES) {
                Pattern p = Pattern.compile("\\b" + Pattern.quote(mot) + "\\b");
                colorer(editable, p.matcher(editable), COULEUR_MOT_CLE);
            }
        } finally {
            enCours = false;
        }
    }

    private static void colorer(Editable editable, Matcher matcher, int couleur) {
        while (matcher.find()) {
            editable.setSpan(new ForegroundColorSpan(couleur), matcher.start(), matcher.end(),
                    Editable.SPAN_EXCLUSIVE_EXCLUSIVE);
        }
    }
}
