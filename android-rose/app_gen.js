// Rose -> JavaScript ES2020 — préambule émis par `rose transpile --cible js`.
// Aucune dépendance. Fonctionne sous Node.js >= 14 et dans tout navigateur moderne.
"use strict";
class RQ {
  constructor(n, d) {
    n = BigInt(n); d = BigInt(d);
    if (d === 0n) throw new Error("division par zéro");
    if (d < 0n) { n = -n; d = -d; }
    let a = n < 0n ? -n : n, b = d;
    while (b !== 0n) { const t = a % b; a = b; b = t; }
    if (a > 1n) { n = n / a; d = d / a; }
    this.n = n; this.d = d;
  }
}
function qOf(x) { return x instanceof RQ ? x : new RQ(BigInt(x), 1n); }
function fOf(x) { return x instanceof RQ ? Number(x.n) / Number(x.d) : Number(x); }
function isF(x) { return typeof x === "number"; }
function rAdd(a, b) {
  if (isF(a) || isF(b)) return fOf(a) + fOf(b);
  if (a instanceof RQ || b instanceof RQ) { const x = qOf(a), y = qOf(b); return new RQ(x.n * y.d + y.n * x.d, x.d * y.d); }
  if (typeof a === "string" && typeof b === "string") return a + b;
  return BigInt(a) + BigInt(b);
}
function rSub(a, b) {
  if (isF(a) || isF(b)) return fOf(a) - fOf(b);
  if (a instanceof RQ || b instanceof RQ) { const x = qOf(a), y = qOf(b); return new RQ(x.n * y.d - y.n * x.d, x.d * y.d); }
  return BigInt(a) - BigInt(b);
}
function rMul(a, b) {
  if (isF(a) || isF(b)) return fOf(a) * fOf(b);
  if (a instanceof RQ || b instanceof RQ) { const x = qOf(a), y = qOf(b); return new RQ(x.n * y.n, x.d * y.d); }
  if (typeof a === "string" && BigInt(b) >= 0n) return a.repeat(Number(BigInt(b)));
  if (typeof b === "string" && BigInt(a) >= 0n) return b.repeat(Number(BigInt(a)));
  return BigInt(a) * BigInt(b);
}
function rDiv(a, b) {
  if (isF(a) || isF(b)) { const y = fOf(b); if (y === 0) throw new Error("division par zéro"); return fOf(a) / y; }
  const y = qOf(b); if (y.n === 0n) throw new Error("division par zéro");
  const x = qOf(a); return new RQ(x.n * y.d, x.d * y.n);
}
function rMod(a, b) {
  if (isF(a) || isF(b) || a instanceof RQ || b instanceof RQ) throw new Error("Le modulo exige deux entiers");
  const x = BigInt(a), y = BigInt(b);
  if (y === 0n) throw new Error("modulo par zéro");
  let r = x % y;
  if (r !== 0n && ((r < 0n) !== (y < 0n))) r += y;
  return r;
}
function rDivEnt(a, b) {
  if (isF(a) || isF(b)) { const y = fOf(b); if (y === 0) throw new Error("division euclidienne par zéro"); return Math.floor(fOf(a) / y); }
  const x = BigInt(a), y = BigInt(b);
  if (y === 0n) throw new Error("division euclidienne par zéro");
  let q = x / y; if (x % y !== 0n && ((x < 0n) !== (y < 0n))) q -= 1n;
  return q;
}
function rPow(a, b) {
  if (isF(a) || isF(b)) return Math.pow(fOf(a), fOf(b));
  const e = BigInt(b);
  if (a instanceof RQ) {
    const q = a, p = e < 0n ? -e : e;
    if (e >= 0n) return new RQ(q.n ** p, q.d ** p);
    if (q.n === 0n) throw new Error("0^exposant négatif");
    return new RQ(q.d ** p, q.n ** p);
  }
  const x = BigInt(a);
  if (e >= 0n) return x ** e;
  if (x === 0n) throw new Error("0^exposant négatif");
  return new RQ(1n, x ** (-e));
}
function rNeg(a) { if (isF(a)) return -a; if (a instanceof RQ) return new RQ(-a.n, a.d); return -BigInt(a); }
function rCmp(a, b) {
  if (isF(a) || isF(b)) { const x = fOf(a), y = fOf(b); return x < y ? -1 : x > y ? 1 : 0; }
  if (a instanceof RQ || b instanceof RQ) { const x = qOf(a), y = qOf(b); const l = x.n * y.d, r = y.n * x.d; return l < r ? -1 : l > r ? 1 : 0; }
  if (typeof a === "string" && typeof b === "string") return a < b ? -1 : a > b ? 1 : 0;
  const x = BigInt(a), y = BigInt(b); return x < y ? -1 : x > y ? 1 : 0;
}
function rLt(a,b){ return rCmp(a,b) < 0; }
function rLe(a,b){ return rCmp(a,b) <= 0; }
function rGt(a,b){ return rCmp(a,b) > 0; }
function rGe(a,b){ return rCmp(a,b) >= 0; }
function rEq(a,b){ return rCmp(a,b) === 0; }
function rNe(a,b){ return rCmp(a,b) !== 0; }
function rApprox(a, b) {
  if (isF(a) || isF(b)) { const x = fOf(a), y = fOf(b), s = Math.max(Math.abs(x), Math.abs(y), 1); return Math.abs(x - y) <= 1e-9 * s; }
  return rEq(a, b);
}
function rRatStr(n, d, per) {
  if (d === 0n) return "0";
  if (!per) return n + "/" + d;
  if (d === 1n) return n.toString();
  const na = n < 0n ? -n : n, da = d < 0n ? -d : d;
  if (na.toString().length + da.toString().length > 500) return n + "/" + d;
  let ent = n / da; if (n % da !== 0n && ((n < 0n) !== (da < 0n))) ent -= 1n;
  let reste = na % da, digits = "", peri = -1;
  const pos = new Map();
  while (reste !== 0n && digits.length < 200) {
    const k = reste.toString();
    if (pos.has(k)) { peri = pos.get(k); break; }
    pos.set(k, digits.length);
    reste *= 10n;
    const ch = reste / da; reste %= da;
    digits += ch.toString();
  }
  let out = ent.toString();
  if (digits.length) {
    out += ".";
    out += peri >= 0 ? digits.slice(0, peri) : digits;
    if (peri >= 0) out += "[" + digits.slice(peri) + "]";
    else if (digits.length >= 200) out += "…";
  }
  return out;
}
function rFloatStr(x) {
  if (Number.isNaN(x)) return "non_nombre";
  if (!isFinite(x)) return x > 0 ? "infini" : "-infini";
  if (x === Math.floor(x) && Math.abs(x) < 1e16) return x.toString();
  return x.toString().replace(/e([+-])(\d)$/, "e$10$2").replace(/e\+(\d)$/, "e+0$1").replace(/e-(\d)$/, "e-0$1");
}
class RTable {
  constructor() { this.items = []; }
  static key(k) {
    const t = (typeof k === "string") ? "s" : (k instanceof RQ ? "q" : (typeof k === "bigint" ? "i" : (typeof k === "boolean" ? "b" : "f")));
    return t + ":" + (k instanceof RQ ? k.n + "/" + k.d : rStr(k, false));
  }
  set(k, v) {
    const key = RTable.key(k);
    for (const p of this.items) if (p[0] === key) { p[1] = v; p[2] = k; return; }
    this.items.push([key, v, k]);
  }
  get(k) { const key = RTable.key(k); for (const p of this.items) if (p[0] === key) return p[1]; throw new Error("clé absente"); }
  has(k) { const key = RTable.key(k); return this.items.some(p => p[0] === key); }
  del(k) { const key = RTable.key(k); const n = this.items.length; this.items = this.items.filter(p => p[0] !== key); return n !== this.items.length; }
  keys() { return this.items.map(p => p[2]); }
  values() { return this.items.map(p => p[1]); }
}
function rStr(v, per) {
  if (v === null || v === undefined) return "";
  if (typeof v === "boolean") return v ? "vrai" : "faux";
  if (isF(v)) return rFloatStr(v);
  if (v instanceof RQ) return rRatStr(v.n, v.d, per);
  if (typeof v === "bigint") return v.toString();
  if (typeof v === "string") return v;
  if (Array.isArray(v)) return "[" + v.map(x => rStr(x, true)).join(", ") + "]";
  if (v instanceof RTable) return "[" + v.items.map(p => rStr(p[2], false) + " => " + rStr(p[1], per)).join(", ") + "]";
  return String(v);
}
function rPrint(v) { console.log(rStr(v, true)); }
function rList(...xs) { return xs; }
function rTable() { return new RTable(); }
function rTableFrom(keys, vals) { const t = new RTable(); for (let i = 0; i < keys.length; i++) t.set(keys[i], vals[i]); return t; }
function rGet(a, b) {
  if (a instanceof RTable) return a.get(b);
  const i = Number(BigInt(b));
  if (i < 0) throw new Error("index négatif");
  return a[i];
}
function rSet(a, b, v) {
  if (a instanceof RTable) { a.set(b, v); return; }
  const i = Number(BigInt(b));
  if (i < 0) throw new Error("index négatif");
  a[i] = v;
}
function rHas(a, b) { return a instanceof RTable && a.has(b); }
function rDel(a, b) { if (a instanceof RTable) return a.del(b); return false; }
function rKeys(a) { return a instanceof RTable ? a.keys() : []; }
function rValues(a) { return a instanceof RTable ? a.values() : []; }
function rLen(a) {
  if (a instanceof RTable) return BigInt(a.items.length);
  return BigInt(a.length);
}
function rSubch(s, a, b) { return String(s).slice(Number(BigInt(a)), Number(BigInt(b))); }
function rGcd(x, y) { let a = BigInt(x) < 0n ? -BigInt(x) : BigInt(x), b = BigInt(y) < 0n ? -BigInt(y) : BigInt(y); while (b) { const t = a % b; a = b; b = t; } return a; }
function rLcm(x, y) { const a = BigInt(x), b = BigInt(y); return a === 0n || b === 0n ? 0n : (a / rGcd(a, b)) * b; }
function rAbs(x) { if (isF(x)) return Math.abs(x); if (x instanceof RQ) return new RQ(x.n < 0n ? -x.n : x.n, x.d); const n = BigInt(x); return n < 0n ? -n : n; }
function rMin(a, b) { return rCmp(a, b) <= 0 ? a : b; }
function rMax(a, b) { return rCmp(a, b) >= 0 ? a : b; }
function rFact(x) { let n = BigInt(x), r = 1n; for (let i = 2n; i <= n; i++) r *= i; return r; }
function rMFact(x, k) { let n = BigInt(x), p = BigInt(k), r = 1n; if (p < 1n) throw new Error("multifactorielle d'ordre < 1"); while (n > 0n) { r *= n; n -= p; } return r; }
function rPrim(x) { let n = BigInt(x), r = 1n; for (let i = 2n; i <= n; i++) if (n % i === 0n) r *= i; return r; }
function rTerm(x) { const n = BigInt(x); return n * (n + 1n) / 2n; }
function rSfact(x) { const n = BigInt(x); let r = 1n, f = 1n; for (let i = 1n; i <= n; i++) { f *= i; r *= f; } return r; }
function rDer(x) {
  const n = BigInt(x); if (n === 0n) return 1n; if (n === 1n) return 0n;
  let a = 1n, b = 0n;
  for (let i = 2n; i <= n; i++) { const c = (i - 1n) * (a + b); a = b; b = c; }
  return b;
}
function rFib(x) { const n = BigInt(x); if (n < 2n) return n; let a = 0n, b = 1n; for (let i = 2n; i <= n; i++) { const c = a + b; a = b; b = c; } return b; }
// Fonctions définies en Rose
function v_widget(v_type, v_id, v_texte, v_couleur, v_taille) {
  let v_w;
  v_w = rTable();
  rSet(v_w, "type", v_type);
  rSet(v_w, "id", v_id);
  rSet(v_w, "texte", v_texte);
  rSet(v_w, "couleur", v_couleur);
  rSet(v_w, "taille", v_taille);
  return v_w;
}

function v_titre(v_id, v_texte) {
  return v_widget("titre", v_id, v_texte, "accent", "grand");
}

function v_label(v_id, v_texte, v_couleur) {
  return v_widget("texte", v_id, v_texte, v_couleur, "normal");
}

function v_bouton(v_id, v_texte, v_couleur) {
  return v_widget("bouton", v_id, v_texte, v_couleur, "normal");
}

function v_zone(v_id, v_valeur) {
  return v_widget("zone", v_id, v_valeur, "neutre", "normal");
}

function v_bloc(v_id, v_texte) {
  return v_widget("pre", v_id, v_texte, "neutre", "normal");
}

function v_exemple(v_cle, v_nom, v_description, v_source) {
  let v_e;
  v_e = rTable();
  rSet(v_e, "cle", v_cle);
  rSet(v_e, "nom", v_nom);
  rSet(v_e, "description", v_description);
  rSet(v_e, "source", v_source);
  return v_e;
}

function v_est_lettre(v_c) {
  if ((rGe(v_c, "a") && rLe(v_c, "z"))) {
    return true;
  }
  if ((rGe(v_c, "A") && rLe(v_c, "Z"))) {
    return true;
  }
  if ((rEq(v_c, "_") || rEq(v_c, "$"))) {
    return true;
  }
  return false;
}

function v_est_chiffre(v_c) {
  if ((rGe(v_c, "0") && rLe(v_c, "9"))) {
    return true;
  }
  return false;
}

function v_est_ident(v_c) {
  if (v_est_lettre(v_c)) {
    return true;
  }
  if (v_est_chiffre(v_c)) {
    return true;
  }
  return false;
}

function v_est_mot_cle(v_m) {
  let v_mots, v_k;
  v_mots = rList("fn", "si", "sinon", "tant_que", "pour", "de", "vers", "retour", "vrai", "faux", "table", "inserer", "afficher", "fonction", "et", "ou", "non", "importer", "constante", "inserer", "cle", "valeur", "booleen");
  let __r1 = 0n, __r2 = 23n;
  for (v_k = __r1; rLt(v_k, __r2); v_k = rAdd(v_k, 1n)) {
    if (rEq(v_m, rGet(v_mots, v_k))) {
      return true;
    }
  }
  return false;
}

function v_est_type(v_m) {
  let v_types, v_k;
  v_types = rList("entier", "rationnel", "reel", "reelle", "chaine", "booleen", "table", "liste", "complexe", "nombre");
  let __r3 = 0n, __r4 = 10n;
  for (v_k = __r3; rLt(v_k, __r4); v_k = rAdd(v_k, 1n)) {
    if (rEq(v_m, rGet(v_types, v_k))) {
      return true;
    }
  }
  return false;
}

function v_couleur_mot(v_m, v_suivant) {
  if (v_est_mot_cle(v_m)) {
    return "§M";
  }
  if (v_est_type(v_m)) {
    return "§T";
  }
  if (rEq(v_suivant, "(")) {
    return "§F";
  }
  return "§D";
}

function v_couleur_car(v_c) {
  let v_ops, v_n, v_j;
  v_ops = "+ - * / % ^ = < > ! : ; { } ( ) [ ] , . | & ~ ? @";
  v_n = rLen(v_ops);
  v_j = 0n;
  while (rLt(v_j, v_n)) {
    if (rEq(rSubch(v_ops, v_j, rAdd(v_j, 1n)), v_c)) {
      return "§O";
    }
    v_j = rAdd(v_j, 1n);
  }
  return "§D";
}

function v_colorer(v_src) {
  let v_out, v_mot, v_n, v_k, v_j, v_c, v_d, v_suivant, v_echappe, v_continue, v_nombre, v_chaine;
  v_out = "";
  v_mot = "";
  v_n = rLen(v_src);
  v_k = 0n;
  v_j = 0n;
  v_c = "";
  v_d = "";
  v_suivant = "";
  v_echappe = false;
  v_continue = true;
  v_nombre = "";
  v_chaine = "";
  while (rLt(v_k, v_n)) {
    v_c = rSubch(v_src, v_k, rAdd(v_k, 1n));
    v_suivant = "";
    if (rLt(rAdd(v_k, 1n), v_n)) {
      v_suivant = rSubch(v_src, rAdd(v_k, 1n), rAdd(v_k, 2n));
    }
    if (v_est_lettre(v_c)) {
      v_mot = rAdd(v_mot, v_c);
      v_k = rAdd(v_k, 1n);
    } else {
      if (rGt(rLen(v_mot), 0n)) {
        v_out = rAdd(rAdd(v_out, v_couleur_mot(v_mot, v_c)), v_mot);
        v_mot = "";
      }
      if (rEq(v_c, "#")) {
        v_chaine = "#";
        v_continue = true;
        v_j = rAdd(v_k, 1n);
        while ((rLt(v_j, v_n) && v_continue)) {
          v_d = rSubch(v_src, v_j, rAdd(v_j, 1n));
          v_chaine = rAdd(v_chaine, v_d);
          if (rEq(v_d, "\n")) {
            v_continue = false;
          }
          v_j = rAdd(v_j, 1n);
        }
        v_out = rAdd(rAdd(v_out, "§C"), v_chaine);
        v_k = v_j;
      } else {
        if (rEq(v_c, "\"")) {
          v_chaine = "\"";
          v_echappe = false;
          v_continue = true;
          v_j = rAdd(v_k, 1n);
          while ((rLt(v_j, v_n) && v_continue)) {
            v_d = rSubch(v_src, v_j, rAdd(v_j, 1n));
            v_chaine = rAdd(v_chaine, v_d);
            if (v_echappe) {
              v_echappe = false;
            } else {
              if (rEq(v_d, "\\")) {
                v_echappe = true;
              } else {
                if (rEq(v_d, "\"")) {
                  v_continue = false;
                }
              }
            }
            v_j = rAdd(v_j, 1n);
          }
          v_out = rAdd(rAdd(v_out, "§S"), v_chaine);
          v_k = v_j;
        } else {
          if (v_est_chiffre(v_c)) {
            v_nombre = v_c;
            v_continue = true;
            v_j = rAdd(v_k, 1n);
            while ((rLt(v_j, v_n) && v_continue)) {
              v_d = rSubch(v_src, v_j, rAdd(v_j, 1n));
              if ((v_est_chiffre(v_d) || rEq(v_d, "."))) {
                v_nombre = rAdd(v_nombre, v_d);
                v_j = rAdd(v_j, 1n);
              } else {
                v_continue = false;
              }
            }
            v_out = rAdd(rAdd(v_out, "§N"), v_nombre);
            v_k = v_j;
          } else {
            if ((rEq(v_c, ">") && rEq(v_suivant, ">"))) {
              v_out = rAdd(v_out, "§A>>");
              v_k = rAdd(v_k, 2n);
            } else {
              v_out = rAdd(rAdd(v_out, v_couleur_car(v_c)), v_c);
              v_k = rAdd(v_k, 1n);
            }
          }
        }
      }
    }
  }
  if (rGt(rLen(v_mot), 0n)) {
    v_out = rAdd(rAdd(v_out, v_couleur_mot(v_mot, "")), v_mot);
  }
  return v_out;
}

function v_stats_source(v_src) {
  let v_lignes, v_mots, v_dans_mot, v_n, v_k, v_c, v_resultat;
  v_lignes = 1n;
  v_mots = 0n;
  v_dans_mot = false;
  v_n = rLen(v_src);
  v_k = 0n;
  v_c = "";
  while (rLt(v_k, v_n)) {
    v_c = rSubch(v_src, v_k, rAdd(v_k, 1n));
    if (rEq(v_c, "\n")) {
      v_lignes = rAdd(v_lignes, 1n);
      v_dans_mot = false;
    } else {
      if (v_est_ident(v_c)) {
        if ((!v_dans_mot)) {
          v_mots = rAdd(v_mots, 1n);
        }
        v_dans_mot = true;
      } else {
        v_dans_mot = false;
      }
    }
    v_k = rAdd(v_k, 1n);
  }
  v_resultat = rTable();
  rSet(v_resultat, "lignes", v_lignes);
  rSet(v_resultat, "caracteres", v_n);
  rSet(v_resultat, "mots", v_mots);
  return v_resultat;
}

function v_numeros_lignes(v_src) {
  let v_out, v_n, v_k, v_c;
  v_out = "";
  v_n = rLen(v_src);
  v_k = 0n;
  v_c = "";
  while (rLt(v_k, v_n)) {
    v_c = rSubch(v_src, v_k, rAdd(v_k, 1n));
    if (rEq(v_c, "\n")) {
      v_out = rAdd(v_out, "\n§N§");
    } else {
      v_out = rAdd(v_out, " ");
    }
    v_k = rAdd(v_k, 1n);
  }
  return v_out;
}

function v_ecran_editeur(v_v, v_code, v_etat) {
  rSet(v_v, "ed:entete", v_label("ed:entete", "Code Rose — éditable", "gris"));
  rSet(v_v, "ed:code", v_zone("code", v_code));
  rSet(v_v, "ed:btn_exec", v_bouton("btn_exec", "Exécuter", "vert"));
  rSet(v_v, "ed:btn_analyse", v_bouton("btn_analyse", "Analyser", "bleu"));
  rSet(v_v, "ed:btn_latex", v_bouton("btn_latex", "LaTeX", "bleu"));
  rSet(v_v, "ed:btn_effacer", v_bouton("btn_effacer", "Effacer", "gris"));
  rSet(v_v, "ed:btn_copier", v_bouton("btn_copier", "Copier le code", "bleu"));
  rSet(v_v, "ed:btn_lignes", v_bouton("btn_lignes", "Numéros de ligne", "bleu"));
  rSet(v_v, "ed:btn_stats", v_bouton("btn_stats", "Stats du fichier", "bleu"));
  rSet(v_v, "ed:recherche", v_zone("recherche", rGet(v_etat, "recherche")));
  rSet(v_v, "ed:btn_rechercher", v_bouton("btn_rechercher", "Rechercher", "bleu"));
  rSet(v_v, "ed:rstatut", v_label("ed:rstatut", rGet(v_etat, "recherche_statut"), "gris"));
  rSet(v_v, "ed:sep", v_widget("separateur", "ed:sep", "", "gris", "normal"));
  rSet(v_v, "ed:col_titre", v_label("ed:col_titre", "Coloration (calculée en Rose)", "gris"));
  rSet(v_v, "ed:apercu", v_bloc("apercu", v_colorer(v_code)));
  rSet(v_v, "ed:statut", v_label("ed:statut", rGet(v_etat, "statut"), "gris"));
}

function v_ecran_console(v_v, v_etat) {
  rSet(v_v, "co:entete", v_label("co:entete", "Sortie du moteur Rose", "gris"));
  rSet(v_v, "co:sortie", v_bloc("sortie", rGet(v_etat, "sortie")));
  rSet(v_v, "co:effacer", v_bouton("btn_console_effacer", "Effacer la console", "rouge"));
}

function v_ecran_exemples(v_v) {
  let v_k, v_e, v_prefixe;
  rSet(v_v, "ex:entete", v_label("ex:entete", "5 exemples exécutables", "gris"));
  let __r5 = 0n, __r6 = 5n;
  for (v_k = __r5; rLt(v_k, __r6); v_k = rAdd(v_k, 1n)) {
    v_e = rGet(v_exemples, rGet(v_ex_keys, v_k));
    v_prefixe = rAdd(rAdd("ex:", rGet(v_ex_keys, v_k)), ":");
    rSet(v_v, rAdd(v_prefixe, "titre"), v_titre(rAdd(v_prefixe, "titre"), rGet(v_e, "nom")));
    rSet(v_v, rAdd(v_prefixe, "desc"), v_label(rAdd(v_prefixe, "desc"), rGet(v_e, "description"), "gris"));
    rSet(v_v, rAdd(v_prefixe, "charger"), v_bouton(rAdd(v_prefixe, "charger"), "Charger", "bleu"));
    rSet(v_v, rAdd(v_prefixe, "exec"), v_bouton(rAdd(v_prefixe, "exec"), "Exécuter", "vert"));
  }
}

function v_ecran_fichiers(v_v, v_etat, v_fichiers) {
  let v_noms, v_n, v_j;
  rSet(v_v, "fi:entete", v_label("fi:entete", "Fichiers .rose (stockage local WebView)", "gris"));
  rSet(v_v, "fi:nom", v_zone("nomfichier", rGet(v_etat, "nomfichier")));
  rSet(v_v, "fi:sauver", v_bouton("btn_sauver", "Enregistrer", "vert"));
  rSet(v_v, "fi:nouveau", v_bouton("btn_nouveau", "Nouveau fichier", "bleu"));
  rSet(v_v, "fi:renommer", v_bouton("btn_renommer", "Renommer", "bleu"));
  rSet(v_v, "fi:supprimer", v_bouton("btn_supprimer", "Supprimer", "rouge"));
  rSet(v_v, "fi:statut", v_label("fi:statut", rGet(v_etat, "fstatut"), "gris"));
  rSet(v_v, "fi:stats", v_label("fi:stats", rGet(v_etat, "fichiers_stats"), "gris"));
  v_noms = rKeys(v_fichiers);
  v_n = rLen(v_noms);
  rSet(v_v, "fi:liste_titre", v_label("fi:liste_titre", "Fichiers enregistrés (toucher pour ouvrir)", "gris"));
  let __r7 = 0n, __r8 = v_n;
  for (v_j = __r7; rLt(v_j, __r8); v_j = rAdd(v_j, 1n)) {
    rSet(v_v, rAdd("fi:f:", rGet(v_noms, v_j)), v_bouton(rAdd("fichier:", rGet(v_noms, v_j)), rGet(v_noms, v_j), "bleu"));
    rSet(v_v, rAdd("fi:x:", rGet(v_noms, v_j)), v_bouton(rAdd("supprimer:", rGet(v_noms, v_j)), rAdd("✕ ", rGet(v_noms, v_j)), "rouge"));
  }
}

function v_ecran_apropos(v_v, v_etat) {
  rSet(v_v, "ap:versions", v_bloc("versions", rGet(v_etat, "versions")));
  rSet(v_v, "ap:methode", v_label("ap:methode", "Interface : Rose transpilé en JS. Moteur : Rose compilé en WASM.", "gris"));
  rSet(v_v, "ap:limites", v_label("ap:limites", "Pas de test sur appareil. Signature de debug. Durée mesurée côté JS.", "gris"));
  rSet(v_v, "ap:aide", v_label("ap:aide", "Saisie : x = input(\"Votre nom ?\") affiche un champ et un bouton Envoyer ; Annuler/délai 30 s refusent explicitement. Modules : importer \"lib.rose\" résout un fichier de l'onglet Fichiers (le moteur ne sait pas charger plusieurs sources).", "gris"));
  rSet(v_v, "ap:test", v_bouton("btn_test", "Tester >> 2^100", "vert"));
  rSet(v_v, "ap:theme", v_bouton("btn_theme", "Basculer le thème", "bleu"));
  rSet(v_v, "ap:nav", v_bouton("btn_nav", "Afficher/masquer la barre d'onglets", "bleu"));
  rSet(v_v, "ap:sep_maj", v_widget("separateur", "ap:sep_maj", "", "gris", "normal"));
  rSet(v_v, "ap:maj_titre", v_titre("ap:maj_titre", "Mise à jour du moteur WASM"));
  rSet(v_v, "ap:maj_statut", v_label("ap:maj_statut", rGet(v_etat, "majstatut"), "gris"));
  rSet(v_v, "ap:url", v_zone("urlwasm", rGet(v_etat, "urlwasm")));
  rSet(v_v, "ap:checksum", v_zone("urlchecksum", rGet(v_etat, "urlchecksum")));
  rSet(v_v, "ap:shaattendu", v_zone("shaattendu", rGet(v_etat, "shaattendu")));
  rSet(v_v, "ap:maj_verifier", v_bouton("btn_maj_verifier", "Vérifier le moteur en ligne", "bleu"));
  rSet(v_v, "ap:maj_reinitialiser", v_bouton("btn_maj_reinitialiser", "Réinitialiser les réglages", "rouge"));
}

function v_vue(v_etat, v_code, v_fichiers) {
  let v_v, v_e, v_k, v_c;
  v_v = rTable();
  v_e = rGet(v_etat, "ecran");
  if (rEq(v_e, 0n)) {
    v_ecran_editeur(v_v, v_code, v_etat);
  }
  if (rEq(v_e, 1n)) {
    v_ecran_console(v_v, v_etat);
  }
  if (rEq(v_e, 2n)) {
    v_ecran_exemples(v_v);
  }
  if (rEq(v_e, 3n)) {
    v_ecran_fichiers(v_v, v_etat, v_fichiers);
  }
  if (rEq(v_e, 4n)) {
    v_ecran_apropos(v_v, v_etat);
  }
  rSet(v_v, "nav:titre", v_label("nav:titre", "Rose · Android", "accent"));
  let __r9 = 0n, __r10 = 5n;
  for (v_k = __r9; rLt(v_k, __r10); v_k = rAdd(v_k, 1n)) {
    v_c = "gris";
    if (rEq(v_e, v_k)) {
      v_c = "vert";
    }
    rSet(v_v, rGet(v_nav_ids, v_k), v_bouton(rGet(v_nav_ids, v_k), rGet(v_nav_noms, v_k), v_c));
  }
  return v_v;
}

function v_intention(v_type, v_valeur, v_code, v_mode) {
  let v_i;
  v_i = rTable();
  rSet(v_i, "type", v_type);
  rSet(v_i, "valeur", v_valeur);
  rSet(v_i, "code", v_code);
  rSet(v_i, "mode", v_mode);
  return v_i;
}

function v_action(v_etat, v_fichiers, v_id, v_valeur) {
  let v_rien, v_k, v_j, v_p, v_noms, v_nf, v_m;
  v_rien = v_intention("", "", "", "");
  let __r11 = 0n, __r12 = 5n;
  for (v_k = __r11; rLt(v_k, __r12); v_k = rAdd(v_k, 1n)) {
    if (rEq(v_id, rGet(v_nav_ids, v_k))) {
      rSet(v_etat, "ecran", v_k);
    }
  }
  if (rEq(v_id, "saisie:code")) {
    rSet(v_etat, "code", v_valeur);
  }
  if (rEq(v_id, "saisie:nomfichier")) {
    rSet(v_etat, "nomfichier", v_valeur);
  }
  if (rEq(v_id, "saisie:recherche")) {
    rSet(v_etat, "recherche", v_valeur);
  }
  if (rEq(v_id, "saisie:urlwasm")) {
    rSet(v_etat, "urlwasm", v_valeur);
  }
  if (rEq(v_id, "saisie:urlchecksum")) {
    rSet(v_etat, "urlchecksum", v_valeur);
  }
  if (rEq(v_id, "saisie:shaattendu")) {
    rSet(v_etat, "shaattendu", v_valeur);
  }
  if (rEq(v_id, "btn_copier")) {
    return v_intention("copier", "", rGet(v_etat, "code"), "");
  }
  if (rEq(v_id, "btn_lignes")) {
    return v_intention("lignes", "", rGet(v_etat, "code"), "");
  }
  if (rEq(v_id, "btn_stats")) {
    return v_intention("stats", "", rGet(v_etat, "code"), "");
  }
  if (rEq(v_id, "btn_rechercher")) {
    return v_intention("rechercher", rGet(v_etat, "recherche"), rGet(v_etat, "code"), "");
  }
  if (rEq(v_id, "btn_exec")) {
    return v_intention("executer", "", rGet(v_etat, "code"), "execute");
  }
  if (rEq(v_id, "btn_analyse")) {
    return v_intention("executer", "", rGet(v_etat, "code"), "analyse");
  }
  if (rEq(v_id, "btn_latex")) {
    return v_intention("executer", "", rGet(v_etat, "code"), "latex");
  }
  if (rEq(v_id, "btn_effacer")) {
    rSet(v_etat, "code", "");
    rSet(v_etat, "statut", "Éditeur vidé.");
  }
  if (rEq(v_id, "btn_exemple")) {
    rSet(v_etat, "code", rGet(rGet(v_exemples, "0"), "source"));
    rSet(v_etat, "ecran", 0n);
    rSet(v_etat, "statut", "Exemple « Calcul formel » chargé.");
  }
  let __r13 = 0n, __r14 = 5n;
  for (v_j = __r13; rLt(v_j, __r14); v_j = rAdd(v_j, 1n)) {
    v_p = rAdd(rAdd("ex:", rGet(v_ex_keys, v_j)), ":");
    if (rEq(v_id, rAdd(v_p, "charger"))) {
      rSet(v_etat, "code", rGet(rGet(v_exemples, rGet(v_ex_keys, v_j)), "source"));
      rSet(v_etat, "ecran", 0n);
      rSet(v_etat, "statut", rAdd("Exemple chargé : ", rGet(rGet(v_exemples, rGet(v_ex_keys, v_j)), "nom")));
    }
    if (rEq(v_id, rAdd(v_p, "exec"))) {
      rSet(v_etat, "code", rGet(rGet(v_exemples, rGet(v_ex_keys, v_j)), "source"));
      rSet(v_etat, "ecran", 0n);
      return v_intention("executer", "", rGet(rGet(v_exemples, rGet(v_ex_keys, v_j)), "source"), "execute");
    }
  }
  if (rEq(v_id, "btn_console_effacer")) {
    rSet(v_etat, "sortie", "");
    rSet(v_etat, "statut", "Console effacée.");
  }
  if (rEq(v_id, "btn_sauver")) {
    rSet(v_etat, "fichiercourant", rGet(v_etat, "nomfichier"));
    rSet(v_etat, "fstatut", rAdd("Enregistré : ", rGet(v_etat, "nomfichier")));
    return v_intention("sauver", rGet(v_etat, "nomfichier"), rGet(v_etat, "code"), "");
  }
  if (rEq(v_id, "btn_nouveau")) {
    rSet(v_etat, "code", "");
    rSet(v_etat, "nomfichier", rAdd("nouveau-", rGet(v_etat, "fichiers_stats")));
    rSet(v_etat, "fichiercourant", "");
    rSet(v_etat, "ecran", 0n);
    rSet(v_etat, "fstatut", "Nouveau fichier : l'éditeur est vide ; Enregistrer pour le nommer.");
    return v_intention("nouveau", "", "", "");
  }
  if (rEq(v_id, "btn_renommer")) {
    return v_intention("renommer", rGet(v_etat, "nomfichier"), "", "");
  }
  if (rEq(v_id, "btn_supprimer")) {
    return v_intention("supprimer", rGet(v_etat, "nomfichier"), "", "");
  }
  v_noms = rKeys(v_fichiers);
  v_nf = rLen(v_noms);
  let __r15 = 0n, __r16 = v_nf;
  for (v_m = __r15; rLt(v_m, __r16); v_m = rAdd(v_m, 1n)) {
    if (rEq(v_id, rAdd("fichier:", rGet(v_noms, v_m)))) {
      rSet(v_etat, "nomfichier", rGet(v_noms, v_m));
      rSet(v_etat, "fichiercourant", rGet(v_noms, v_m));
      rSet(v_etat, "fstatut", rAdd("Fichier sélectionné : ", rGet(v_noms, v_m)));
      return v_intention("ouvrir", rGet(v_noms, v_m), "", "");
    }
    if (rEq(v_id, rAdd("supprimer:", rGet(v_noms, v_m)))) {
      return v_intention("supprimer", rGet(v_noms, v_m), "", "");
    }
  }
  if (rEq(v_id, "btn_nav")) {
    return v_intention("navvisible", "", "", "");
  }
  if (rEq(v_id, "btn_maj_verifier")) {
    return v_intention("majverifier", "", "", "");
  }
  if (rEq(v_id, "btn_maj_reinitialiser")) {
    return v_intention("majreset", "", "", "");
  }
  if (rEq(v_id, "btn_test")) {
    return v_intention("executer", "", ">> 2^100", "execute");
  }
  if (rEq(v_id, "btn_theme")) {
    if (rEq(rGet(v_etat, "theme"), "sombre")) {
      rSet(v_etat, "theme", "clair");
    } else {
      rSet(v_etat, "theme", "sombre");
    }
    return v_intention("theme", rGet(v_etat, "theme"), "", "");
  }
  return v_rien;
}

function v_resultat(v_etat, v_code, v_sortie, v_meta, v_mode) {
  let v_texte;
  v_texte = rAdd(rAdd(rAdd(rAdd(rAdd(rAdd(">>> source (", v_mode), ")\n"), v_code), "\n——— "), v_meta), " ———\n");
  if (rGt(rLen(v_sortie), 0n)) {
    v_texte = rAdd(v_texte, v_sortie);
  } else {
    v_texte = rAdd(v_texte, "(aucune sortie)");
  }
  rSet(v_etat, "sortie", rAdd(rAdd(rGet(v_etat, "sortie"), v_texte), "\n"));
  rSet(v_etat, "statut", rAdd(rAdd("Commande terminée (", v_mode), ")."));
  rSet(v_etat, "ecran", 1n);
}

function v_definir_code(v_etat, v_code) {
  rSet(v_etat, "code", v_code);
  rSet(v_etat, "ecran", 0n);
  rSet(v_etat, "statut", "Fichier chargé dans l'éditeur.");
}

function v_definir_fichiers(v_etat, v_t) {
  rSet(v_etat, "fichiers", v_t);
}

function v_definir_versions(v_etat, v_texte) {
  rSet(v_etat, "versions", v_texte);
}

function v_pret(v_etat, v_texte) {
  rSet(v_etat, "statut", v_texte);
}

function v_echec(v_etat, v_texte) {
  rSet(v_etat, "statut", rAdd("Erreur moteur : ", v_texte));
}

function v_definir_fichier_courant(v_etat, v_nom) {
  rSet(v_etat, "fichiercourant", v_nom);
}

function v_definir_stats_fichiers(v_etat, v_texte) {
  rSet(v_etat, "fichiers_stats", v_texte);
}

function v_definir_recherche(v_etat, v_texte) {
  rSet(v_etat, "recherche_statut", v_texte);
}

function v_definir_maj_statut(v_etat, v_texte) {
  rSet(v_etat, "majstatut", v_texte);
}

function v_definir_reglages_maj(v_etat, v_url, v_checksum, v_sha) {
  rSet(v_etat, "urlwasm", v_url);
  rSet(v_etat, "urlchecksum", v_checksum);
  rSet(v_etat, "shaattendu", v_sha);
}

function v_definir_nav_visible(v_etat, v_visible) {
  rSet(v_etat, "navvisible", v_visible);
}

function v_confirmer_saisie(v_etat, v_texte) {
  rSet(v_etat, "statut", v_texte);
}

// Programme principal
let v_exemples, v_ex_keys, v_nav_ids, v_nav_noms, v_etat;
v_exemples = rTable();
rSet(v_exemples, "0", v_exemple("0", "Calcul formel", "3x - 7x -> -4x", ">>~ 3x - 7x"));
rSet(v_exemples, "1", v_exemple("1", "Réversibilité", "(x + 5) - 5 rend x", "x = 17\n>> (x + 5) - 5"));
rSet(v_exemples, "2", v_exemple("2", "PGCD récursif", "pgcd(48, 18)", "fn pgcd(a: entier, b: entier) -> entier {\n si (b == 0) { retour a }\n retour pgcd(b, a % b)\n}\n>> pgcd(48, 18)"));
rSet(v_exemples, "3", v_exemple("3", "Factorielle exacte", "40!", ">> 40!"));
rSet(v_exemples, "4", v_exemple("4", "Fibonacci", "fib(10)", "fn fib(n: entier) -> entier {\n si (n < 2) { retour n }\n retour fib(n - 1) + fib(n - 2)\n}\n>> fib(10)"));
v_ex_keys = rList("0", "1", "2", "3", "4");
v_nav_ids = rList("nav:0", "nav:1", "nav:2", "nav:3", "nav:4");
v_nav_noms = rList("Éditeur", "Console", "Exemples", "Fichiers", "À propos");
v_etat = rTable();
rSet(v_etat, "ecran", 0n);
rSet(v_etat, "code", ">>~ 3x - 7x");
rSet(v_etat, "sortie", "");
rSet(v_etat, "statut", "Prêt — chargement du moteur WASM…");
rSet(v_etat, "theme", "sombre");
rSet(v_etat, "versions", "Rose (CLI) : ? | moteur WASM : ?");
rSet(v_etat, "nomfichier", "mon-programme");
rSet(v_etat, "fstatut", "Aucun fichier enregistré.");
rSet(v_etat, "fichiers", rTable());
rSet(v_etat, "fichiercourant", "");
rSet(v_etat, "fichiers_stats", "0 fichier · 0 caractère");
rSet(v_etat, "saisie", "");
rSet(v_etat, "majstatut", "Mise à jour WASM : non vérifiée.");
rSet(v_etat, "urlwasm", "");
rSet(v_etat, "urlchecksum", "");
rSet(v_etat, "shaattendu", "");
rSet(v_etat, "recherche", "");
rSet(v_etat, "recherche_statut", "Recherche : aucun terme.");
rSet(v_etat, "afficherstats", true);
rSet(v_etat, "afficherlignes", true);
rSet(v_etat, "navvisible", false);
