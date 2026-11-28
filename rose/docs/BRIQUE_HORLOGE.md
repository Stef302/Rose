# Brique #6 — Horloge microseconde native + simulée

**État : ✅ brique Rose pure livrée.**

## Brique

`briques/temps/horloge.rose` : une horloge est un compteur monotone de
microsecondes, sans date, sans fuseau, sans appareil.

- `clk_sim_creer(t0)`, `clk_sim_avancer(h, dt)`, `clk_sim_us(h)`,
  `clk_sim_ecart(a,b)` — source SIMULÉE, fonctionnelle (les avancées rendent
  une nouvelle valeur, aucune mutation cachée) : déterministe sous JIT,
  interprète et ELF C0 ;
- `clk_native_us()` — source réelle dérivée de `millisecondes() × 1000` ;
  **résolution réelle = 1 ms**, pas 1 µs. Rend 0 si le backend n'émet pas
  d'horloge (stub G5/C0) ;
- `clk_native_disponible()` — rend vrai seulement si l'horloge native rend
  une valeur exploitable : aucun « temps écoulé » trompeur ;
- `clk_native_ecart_us(debut, fin)` — 0 si l'ordre est inversé.

## Preuve

```
$ ROSE_SANS_JIT=1 rose verif briques/tests_horloge.rose
vérifié
$ ROSE_SANS_JIT=1 rose briques/tests_horloge.rose
TESTS HORLOGE VERTS : 10 contrôles, horloge simulée déterministe
```

Contrôles : init 1 000 000 µs, avance 250, cumul 1 750, écart 2 000, pas nul,
cohérence disponibilité/valeur native, écarts natifs négatif et positif.
Aucune valeur dépendant de l'heure réelle n'est comparée.

Validation C0 : `$C0 briques/tests_horloge.rose > h.elf && ./h.elf` rend
`TESTS HORLOGE VERTS : 10 contrôles, horloge simulée déterministe` (rc=0),
sortie identique à l'oracle. Sous le stub G5, `millisecondes()` rend 0 et
`clk_native_disponible()` rend faux — aucun temps falsifié.
