# FIX80 — CORRECTION URGENTE

## ✅ PROBLÈME IDENTIFIÉ

**Log** : le setup plante au clic sur le bouton plein écran (zone test 2, appel action 3)

**Cause** : `action_maximiser()` appelle `trace_val($ui_tr_zoom, $ui_zoomed)` qui fait `cappelvers($pos_trace[1])`. Mais `pos_trace[1]` est encore la sentinelle 0 quand `action_maximiser` est appelé, ce qui fait planter le setup.

**Symptômes** :
- Le clic sur le bouton plein écran plante le setup
- Le bouton INSTALLER ne se déclenche jamais
- Aucun fichier n'est extrait

## ✅ CORRECTION FIX80

**Fichier** : `compilateur/pe_stub_ressources.rose`

**Changement** : suppression de l'appel à `trace_val` dans `action_maximiser()`

**Avant** :
```rose
fn action_maximiser() -> entier {
  $sd = drydebut()
  origine()
  clea(1, $ui_hwnd); cldmem(1, 1, 0); ccall(70); cmovst($ui_zoomed, 0)  # IsZoomed(hwnd)
  trace_val($ui_tr_zoom, $ui_zoomed)   # ⚠ PLANTE ICI
  cmovld(0, $ui_zoomed); ccmp32(0, 0)
  cjz32(12)
  # ...
}
```

**Après** :
```rose
fn action_maximiser() -> entier {
  $sd = drydebut()
  origine()
  clea(1, $ui_hwnd); cldmem(1, 1, 0); ccall(70); cmovst($ui_zoomed, 0)  # IsZoomed(hwnd)
  # ⚠ trace_val SUPPRIMÉ : pos_trace[1] est encore la sentinelle 0
  cmovld(0, $ui_zoomed); ccmp32(0, 0)
  cjz32(12)
  # ...
}
```

**Justification** : le diagnostic n'est pas critique. Mieux vaut un setup qui fonctionne sans diagnostic qu'un setup qui plante.

## 📋 PROCHAINES ÉTAPES

1. **Recompiler le setup** avec la correction fix80
2. **Tester** que le bouton plein écran ne plante plus
3. **Tester** que le bouton INSTALLER se déclenche
4. **Vérifier** que les fichiers sont extraits

## ✅ CONCLUSION

La correction fix80 supprime l'appel à `trace_val` dans `action_maximiser()`, ce qui devrait résoudre le plantage du setup au clic sur le bouton plein écran.

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Correction fix80 appliquée, ⏳ Recompile à faire, ⏳ Tests à faire