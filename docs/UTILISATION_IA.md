# Utilisation de l'IA dans le projet Rose

Ce document décrit où et comment des outils d'IA interviennent dans le
développement de Rose, pour que les contributions restent vérifiables.

## 1. Aide à l'écriture du code

Des assistants de programmation assistés par IA sont utilisés pour rédiger,
corriger et tester du code, de la documentation et des scripts. Leur
production n'est pas acceptée sur parole : tout changement doit franchir les
mêmes portes que celles décrites dans `CONTRIBUTING.md` :

- le vérificateur Rose (`rose verif`) et le compilateur auto-hébergé C0 ;
- la suite de tests `tests_selfhost/` et la parité self-host
  (`scripts/verifier_parite_selfhost.sh`, corpus de 144 programmes) ;
- les benchmarks re-mesurés pour tout gain de performance annoncé ;
- la relecture et les mesures documentées dans les commits.

Une contribution générée par un outil d'IA sans preuve de sortie (test qui
passe, mesure, sortie réelle de commande) est traitée comme non vérifiée.

## 2. Rien d'IA à l'exécution

Le moteur embarqué dans un exécutable Rose n'appelle aucun modèle ni
service d'IA au moment de l'exécution : il lit, vérifie et exécute du code
Rose de façon déterministe.

## 3. Programmes d'exemple

`briques/ia/` et les démos de `jardins/` contiennent des programmes Rose
écrits dans le langage (manipulation de vecteurs, petit chatbot à règles,
mise en cache de réponses). Ce sont des exemples de programmes, pas des
dépendances du moteur.

## 4. Attribution

Les contributions assistées par IA sont committées comme toute autre
contribution : l'auteur est responsable du contenu, et l'historique du
dépôt doit rester vérifiable par des commandes exécutables (voir
`SECURITY.md` pour la politique de divulgation).
