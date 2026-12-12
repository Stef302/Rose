# Traceur pas à pas Mini Rose - harnais qemu

Ce dossier contient la preuve qemu du traceur `../mini_trace.nwa` (généré par
`../mini_rose_texte.rose`, section 6) et les `.nwa` de test pour la rejouer sans
rebuild Rose.

| Fichier | Rôle |
|---|---|
| `mini_trace_hote.nwa` | même génération en mode harnais : `svc #23` = appel à `eadk_event_get` (stub), rectangles enregistrés en mémoire, événement du PROGRAMME fixé à BACK |
| `mini_hote.nwa` | dessin de référence SANS trace (182 rectangles) pour comparer les arguments |
| `stub_trace.c` | EADK simulée : rejoue `k_replay` puis rend BACK, écrit `E <code>` sur stdout |
| `verifie_trace.py` | décode les panneaux (chiffres 7 segments) et vérifie tout |
| `harnais.sh` | compile le stub, lie, lance qemu et exécute le vérificateur |

```
./harnais.sh
```

Sortie attendue :

```
événements OK : 184
panneaux décodés : 184
sp affiché : ['0x40700830']
OK : 184 étapes, svc 2 puis 20x182 puis 23, args tracés == référence, sp constant
```

Les 184 panneaux ont chacun besoin d'un OK ; le stub rejoue 300 OK pour cela.
L'événement du PROGRAMME (le `svc #23` de la boucle) est fixé à BACK en mode
harnais, donc le lancement s'arrête proprement après un seul tour.
