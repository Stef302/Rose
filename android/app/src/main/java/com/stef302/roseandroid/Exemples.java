package com.stef302.roseandroid;

/** Exemples fournis avec l'application. Tous ont été exécutés avec succès
 *  dans le module WASM embarqué avant d'être écrits ici (voir APP_ANDROID.md). */
final class Exemples {

    final String titre;
    final String description;
    final String source;

    private Exemples(String titre, String description, String source) {
        this.titre = titre;
        this.description = description;
        this.source = source;
    }

    static final Exemples CALCUL_FORMEL = new Exemples(
        "Calcul formel — 3x − 7x",
        "x est fixé à 5, puis l'expression 3x − 7x est évaluée. Résultat mesuré : 3.",
        "x = 5\n>> 3x - 7x"
    );

    static final Exemples REVERSIBILITE = new Exemples(
        "Réversibilité — aller-retour exact",
        "Sur les entiers exacts, (x + 5) − 5 rend x. Aucune perte d'arrondi : c'est le sens de la réversibilité en arithmétique Rose.",
        "x = 17\n>> (x + 5) - 5"
    );

    static final Exemples BRIQUES = new Exemples(
        "Brique réutilisable — PGCD",
        "Une fonction Rose autonome, sans dépendance : le modèle des « briques universelles » documentées dans rose/docs/BRIQUES_UNIVERSELLES.md. Résultat : 6.",
        "fn pgcd(a: entier, b: entier) -> entier {\n"
        + "    si (b == 0) { retour a }\n"
        + "    retour pgcd(b, a % b)\n"
        + "}\n"
        + ">> pgcd(48, 18)"
    );

    static final Exemples EXACTITUDE = new Exemples(
        "Exactitude — 40!",
        "Les grands entiers sont exacts, sans virgule flottante. Résultat : 815915283247897734345611269596115894272000000000.",
        ">> 40!"
    );

    static final Exemples RECURSIVITE = new Exemples(
        "Récursivité — Fibonacci",
        "Définition de fonction, condition et appel récursif. Résultat : 55.",
        "fn fib(n: entier) -> entier {\n"
        + "    si (n < 2) { retour n }\n"
        + "    retour fib(n - 1) + fib(n - 2)\n"
        + "}\n"
        + ">> fib(10)"
    );

    static final Exemples[] TOUS = new Exemples[] {
        CALCUL_FORMEL, REVERSIBILITE, BRIQUES, EXACTITUDE, RECURSIVITE
    };
}
