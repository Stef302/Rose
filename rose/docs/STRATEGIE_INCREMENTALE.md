# Stratégie incrémentale « façon Zig »

**Constat daté : 08/12/2026.** Mesures sur ASUS GX10 (ARM64, 20 cœurs,
mémoire unifiée). Le modèle de Zig n'est pas « un compilateur magiquement
rapide » : c'est un **cache d'unités de compilation** contenant l'artefact
de chaque unité, invalidé par contenu (source + dépendances + compilateur).
Un rebuild sans changement ne recompile presque rien.

## Les niveaux, du plus simple au plus profond

| Niveau | Principe | Gain attendu | État |
|---|---|---|---|
| **N0** | Cache de l'artefact final, clé = sha256(source composée) + sha256(C0) | rebuild identique : **38 min → 0,04 s** (mesuré) | ✅ fait (`scripts/build_moteur_sans_rust.sh`) |
| **N1** | Cache du RIR (front-end) par hash source : si C0 change mais pas la source, on saute les ~22 min de front-end | ~22 min par rebuild après changement de moteur | ✅ implémenté (L4, détection d'import réelle), à valider par build |
| **N2** | Cache par FONCTION : clé = texte de la fonction + signatures des fonctions qu'elle appelle ; seules les fonctions changées sont re-vérifiées | rebuild après 1 fonction modifiée : minutes → secondes | ⬜ à faire (le vrai modèle Zig) |
| **N3** | Parallélisme des unités sur 20 cœurs | jusqu'à ×20 théorique, ×2-3 réaliste (dépendances) | ⬜ |
| **N4** | Cache de RÉSULTAT (sortie complète) pour programmes déterministes | rebuild : < 1 s | ⬜ (bloqué par `mc_trace_eligible` qui refuse `quitter`/`temps`) |

## Ce qui est mesuré aujourd'hui

- Build complet de référence : 37 min 52 s (L10), pic 3,94 Go, mono-cœur à 99,9 %.
- `debug-lenteur` et la loi d'échelle : front-end en O(n²·¹) (20 Ko = 0,44 s,
  181 Ko = 48,6 s) → ~22 min à 1 Mo.
- Le chemin de compilation n'utilisait AUCUN cache RIR (mesuré : timeout de
  150 s sans effet sur un rebuild identique) ; seul le mode `run` l'utilisait,
  et il était désactivé pour l'engine parce que le mot « importer » apparaît
  dans ses commentaires (L4 corrige cette détection).
- L10 (accès chaîne sans copie) : ×2,8 en vitesse et ×2 en mémoire sur un banc
  d'accès ; ~1 % sur le build complet.
- L1 (lexeur par blocs) et la troncature des cadres (L9) : essayés, aucun gain,
  retirés.

## Pourquoi N2 est le niveau qui compte

Le temps de build restant est dominé par la VÉRIFICATION de chaque fonction
contre l'environnement complet. Une unité = une fonction dont la clé inclut
les signatures de ses dépendances transitives. Modifier le corps d'une
fonction n'invalide qu'elle ; modifier sa signature invalide ses appelantes.
C'est exactement le graphe de dépendances d'un cache de compilation Zig.

Prérequis mesurés avant N2 :
1. le vérificateur doit être appelable fonction par fonction (aujourd'hui il
   traite la source entière) ;
2. le cache doit être keyé sur du CONTENU, pas sur des chemins ;
3. les cadres de l'interpréteur doivent être bornés (sinon chaque unité coûte
   trop cher en mémoire) : voir PERF_PLAN § 7 et le goulot L9.

## Contrainte matérielle

Chaque build C0 consomme ~3,9 Go de RAM pendant ~38 min. La machine est
partagée : les builds sont lancés par veilleur RAM (seuil 5,5 Go disponibles)
et sous `systemd-run --scope -p MemoryMax=3950M -p MemorySwapMax=0`
(la garde 3800M d'origine a été dépassée : pic mesuré 3 944 Mio).
