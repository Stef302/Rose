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

/* ═══════════════════════════════════════════════════════════════════════════
   PONT HÔTE — ajouté au JS généré par `rose transpile --cible js`.
   Ce fichier est VOLONTAIREMENT générique : il ne contient AUCUN écran,
   AUCUN libellé métier, AUCUNE règle de navigation. Services fournis :
     • instancier le moteur Rose WASM fourni en base64 par le shell Android ;
     • mettre à jour ce module depuis une URL configurable, avec vérification
       d'empreinte sha256 avant remplacement atomique, statut visible et repli
       explicite sur l'asset embarqué (JAMAIS de repli silencieux) ;
     • fournir une vraie saisie utilisateur input() via un widget DOM ;
     • gérer plusieurs fichiers .rose dans localStorage + résolution de
       `importer "nom.rose"` (pré-processing JS avant le WASM) ;
     • rendre une table de widgets Rose en DOM ;
     • utilitaires testables (copier, recherche, lignes, stats).
   Toute la logique applicative est dans app.rose (voir le doc).
   ═══════════════════════════════════════════════════════════════════════════ */
(function () {
  'use strict';

  // `globalThis` n'existe pas dans les WebView anciennes (avant Chrome 71).
  // Un accès direct à `globalThis.pont` y levait une ReferenceError AVANT le
  // premier rendu : #racine restait vide (écran blank). On prend window en
  // repli, puis this comme dernier recours.
  var hote = (typeof globalThis !== 'undefined') ? globalThis
    : (typeof window !== 'undefined' ? window : this);

  var racine = (typeof document !== 'undefined') ? document.getElementById('racine') : null;
  var noeuds = Object.create(null);
  var pret = false;
  var compteur = 0;
  var enAttente = Object.create(null);
  var STOCKAGE = 'rose-android-rose.v1';
  var REGLAGES = 'rose-android-reglages.v1';
  var WASM_STOCKAGE = 'rose-android-wasm.v1'; // { base64, sha256, source, date }
  var DELAI_SAISIE_MS = 30000;
  var verificationAutoLancee = false;

  // Valeurs par défaut : miroir de res/values/strings.xml. La coque Java les
  // lit au démarrage via pont.reglagesWasm() et peut les remplacer.
  var DEFAUT = {
    urlWasm: 'https://stef302.github.io/Rose/telechargements/rose-wasm.wasm',
    urlChecksums: 'https://raw.githubusercontent.com/Stef302/Rose/main/docs/telechargements/SHA256SUMS',
    shaAttendu: '96c16e29a89d83104d923fa2f49e9f6fafca1bb75021e0366244584b328d7cf9',
    majAuto: true
  };

  // ── Stockage local : service d'hôte générique, pas une règle métier ──────

  function lireStockage() {
    try {
      var brut = (typeof localStorage !== 'undefined') && localStorage.getItem(STOCKAGE);
      return brut ? JSON.parse(brut) : {};
    } catch (e) { return {}; }
  }

  function ecrireStockage(obj) {
    try {
      if (typeof localStorage !== 'undefined') localStorage.setItem(STOCKAGE, JSON.stringify(obj));
    } catch (e) { /* stockage indisponible : on continue en mémoire */ }
  }

  function lireReglages() {
    var r = {};
    try {
      var brut = (typeof localStorage !== 'undefined') && localStorage.getItem(REGLAGES);
      if (brut) r = JSON.parse(brut) || {};
    } catch (e) { r = {}; }
    return {
      urlWasm: typeof r.urlWasm === 'string' && r.urlWasm ? r.urlWasm : DEFAUT.urlWasm,
      urlChecksums: typeof r.urlChecksums === 'string' && r.urlChecksums ? r.urlChecksums : DEFAUT.urlChecksums,
      shaAttendu: typeof r.shaAttendu === 'string' && r.shaAttendu ? r.shaAttendu : DEFAUT.shaAttendu,
      majAuto: r.majAuto !== false
    };
  }

  function ecrireReglages(r) {
    try {
      if (typeof localStorage !== 'undefined') localStorage.setItem(REGLAGES, JSON.stringify(r));
    } catch (e) { /* stockage indisponible */ }
  }

  function synchroniserFichiers() {
    var obj = lireStockage();
    var noms = Object.keys(obj).sort();
    var cles = rList.apply(null, noms);
    var vals = rList.apply(null, noms.map(function (n) { return String(obj[n]); }));
    v_definir_fichiers(v_etat, rTableFrom(cles, vals));
    var total = noms.reduce(function (a, n) { return a + String(obj[n]).length; }, 0);
    var lignes = noms.reduce(function (a, n) {
      return a + String(obj[n]).split('\n').length;
    }, 0);
    v_definir_stats_fichiers(v_etat, noms.length + ' fichier(s) · ' + total + ' caractère(s) · ' + lignes + ' ligne(s)');
  }

  function statutWasm(texte) {
    v_definir_maj_statut(v_etat, String(texte));
    rendre();
  }

  function afficherReglages() {
    var r = lireReglages();
    v_definir_reglages_maj(v_etat, r.urlWasm, r.urlChecksums, r.shaAttendu);
  }

  // ── Empreinte SHA-256 (WebCrypto + repli JS pur pour Node/WebView ancienne)

  /** Parse un fichier de checksums : accepte "sha256  rose-wasm.wasm" (format
   *  GNU coreutils, deux espaces), "sha256 *rose-wasm.wasm" (binaire), une
   *  ligne "hex" nue, ou un JSON {"rose-wasm.wasm":"hex"}. Renvoie la
   *  première empreinte 64 hex dont le nom (si fourni) contient "wasm". */
  function parserChecksums(texte) {
    var t = String(texte || '').trim();
    if (!t) return null;
    var json = null;
    try { json = JSON.parse(t); } catch (e) { /* pas du JSON */ }
    if (json && typeof json === 'object') {
      var nomsJson = Object.keys(json);
      for (var ci = 0; ci < nomsJson.length; ci++) {
        var v = json[nomsJson[ci]];
        if (/^[0-9a-fA-F]{64}$/.test(String(v))) return String(v).toLowerCase();
      }
      return null;
    }
    var lignes = t.split(/\r?\n/);
    for (var i = 0; i < lignes.length; i++) {
      var ligne = lignes[i].trim();
      if (!ligne || /^#/.test(ligne)) continue;
      var m = ligne.match(/^([0-9a-fA-F]{64})\s+[*]?([^\s]+)$/);
      if (m) {
        // On préfère une ligne dont le nom est lié au WASM, mais on accepte
        // aussi une ligne nue (un seul fichier dans le manifeste).
        if (/wasm/i.test(m[2]) || lignes.length === 1) return m[1].toLowerCase();
        continue;
      }
      if (/^[0-9a-fA-F]{64}$/.test(ligne) && lignes.length === 1) return ligne.toLowerCase();
    }
    return null;
  }

  /** SHA-256 d'un Uint8Array. WebCrypto est asynchrone ; le repli synchrone
   *  sert les WebView sans crypto.subtle et les tests Node sans polyfill. */
  function sha256Octets(octets) {
    var crypto = hote.crypto || hote.msCrypto;
    if (crypto && crypto.subtle && crypto.subtle.digest) {
      try {
        return crypto.subtle.digest('SHA-256', octets).then(function (buf) {
          return hex(new Uint8Array(buf));
        });
      } catch (e) { /* repli ci-dessous */ }
    }
    return Promise.resolve(hex(sha256JS(octets)));
  }

  function hex(tableau) {
    var s = '';
    for (var i = 0; i < tableau.length; i++) s += ('0' + tableau[i].toString(16)).slice(-2);
    return s;
  }

  // Implémentation compacte mais exacte de SHA-256 (repli sans WebCrypto).
  function sha256JS(bytes) {
    var K = [0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
      0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
      0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
      0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
      0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
      0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
      0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
      0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2];
    var H = [0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19];
    var len = bytes.length;
    var avec = new Uint8Array(((len + 9 + 63) >> 6) << 6);
    avec.set(bytes); avec[len] = 0x80;
    var dv = new DataView(avec.buffer);
    dv.setUint32(avec.length - 4, (len * 8) >>> 0, false);
    dv.setUint32(avec.length - 8, Math.floor(len / 0x20000000), false);
    var w = new Uint32Array(64);
    for (var off = 0; off < avec.length; off += 64) {
      for (var i = 0; i < 16; i++) w[i] = dv.getUint32(off + i * 4, false);
      for (var j = 16; j < 64; j++) {
        var s0 = w[j-15], s1 = w[j-2];
        var r0 = ((s0 >>> 7) | (s0 << 25)) ^ ((s0 >>> 18) | (s0 << 14)) ^ (s0 >>> 3);
        var r1 = ((s1 >>> 17) | (s1 << 15)) ^ ((s1 >>> 19) | (s1 << 13)) ^ (s1 >>> 10);
        w[j] = (w[j-16] + r0 + w[j-7] + r1) >>> 0;
      }
      var a=H[0],b=H[1],c=H[2],d=H[3],e=H[4],f=H[5],g=H[6],h=H[7];
      for (var k = 0; k < 64; k++) {
        var S1 = ((e >>> 6)|(e << 26)) ^ ((e >>> 11)|(e << 21)) ^ ((e >>> 25)|(e << 7));
        var ch = (e & f) ^ (~e & g);
        var t1 = (h + S1 + ch + K[k] + w[k]) >>> 0;
        var S0 = ((a >>> 2)|(a << 30)) ^ ((a >>> 13)|(a << 19)) ^ ((a >>> 22)|(a << 10));
        var maj = (a & b) ^ (a & c) ^ (b & c);
        var t2 = (S0 + maj) >>> 0;
        h=g; g=f; f=e; e=(d+t1)>>>0; d=c; c=b; b=a; a=(t1+t2)>>>0;
      }
      H[0]=(H[0]+a)>>>0; H[1]=(H[1]+b)>>>0; H[2]=(H[2]+c)>>>0; H[3]=(H[3]+d)>>>0;
      H[4]=(H[4]+e)>>>0; H[5]=(H[5]+f)>>>0; H[6]=(H[6]+g)>>>0; H[7]=(H[7]+h)>>>0;
    }
    var out = new Uint8Array(32), od = new DataView(out.buffer);
    for (var q = 0; q < 8; q++) od.setUint32(q * 4, H[q], false);
    return out;
  }

  function octetsDepuisBase64(base64) {
    var binaire = atob(base64);
    var octets = new Uint8Array(binaire.length);
    for (var i = 0; i < binaire.length; i++) octets[i] = binaire.charCodeAt(i);
    return octets;
  }

  // ── Moteur WASM : fourni par la coque Android (base64 par morceaux) ──────

  var base64Embarque = null;

  function installerWasm(base64, origine) {
    var octets = octetsDepuisBase64(base64);
    return WebAssembly.instantiate(octets, {}).then(function (r) {
      Rose.configure({ instance: r.instance });
      pret = true;
      if (typeof window !== 'undefined') window.roseOctets = null;
      var version = Rose.version();
      v_definir_versions(v_etat, 'CLI Rose 0.1.97 | moteur WASM ' + version + ' (' + origine + ')');
      v_pret(v_etat, 'Moteur WASM ' + version + ' prêt (' + origine + ').');
      rendre();
      return version;
    });
  }

  function roseInitialiser(base64) {
    base64Embarque = base64;
    // Au démarrage suivant, on utilise le module TÉLÉCHARGÉ s'il est encore
    // valide (empreinte vérifiée deux fois : fichier local + réglage courant).
    // Sinon : repli sur l'asset embarqué, avec raison affichée.
    var stocke = wasmStocke();
    if (!stocke) return installerWasm(base64, 'asset embarqué').catch(erreurInit);
    return sha256Octets(octetsDepuisBase64(stocke.base64)).then(function (sha) {
      var r = lireReglages();
      if (sha === stocke.sha256 && sha === r.shaAttendu) {
        return installerWasm(stocke.base64, 'module local (' + sha.slice(0, 12) + ')');
      }
      statutWasm('Module local ignoré — empreinte ' + sha
        + ' ≠ ' + r.shaAttendu + ' ; repli sur l’asset embarqué.');
      return installerWasm(base64, 'repli embarqué');
    }).catch(erreurInit);
  }

  function erreurInit(e) {
    var detail = (e && e.message) ? e.message : String(e);
    v_echec(v_etat, 'initialisation WASM : ' + detail);
    rendre();
    throw e;
  }

  /** Erreur remontée par la coque Java (asset illisible, WASM vide…). */
  function erreurInitialisation(texte) {
    v_echec(v_etat, String(texte));
    v_definir_maj_statut(v_etat, 'Mise à jour impossible : ' + texte);
    rendre();
  }

  // ── Mise à jour auto depuis le site ─────────────────────────────────────

  /** Télécharge, VÉRIFIE puis remplace le module de façon atomique.
   *  Aucun fallback silencieux : chaque échec est affiché avec sa raison. */
  function verifierMiseAJour(automatique) {
    var r = lireReglages();
    if (!r.majAuto && automatique) {
      statutWasm('Mise à jour automatique désactivée.');
      return Promise.resolve(false);
    }
    statutWasm('Mise à jour : téléchargement du checksum…');
    return recupererTexte(r.urlChecksums).then(function (texteChecksums) {
      var attendu = parserChecksums(texteChecksums) || r.shaAttendu;
      statutWasm('Mise à jour : téléchargement du moteur (' + attendu.slice(0, 12) + '…)');
      return recupererOctets(r.urlWasm).then(function (octets) {
        return sha256Octets(octets).then(function (obtenu) {
          if (obtenu !== attendu) {
            var msg = 'Empreinte invalide — attendu ' + attendu + ', reçu ' + obtenu
              + '. Moteur embarqué conservé (aucun remplacement).';
            statutWasm('ÉCHEC : ' + msg);
            return false;
          }
          // Écriture atomique : une seule clé localStorage écrite en entier,
          // et le module n'est installé en mémoire qu'APRÈS validation.
          if (typeof localStorage !== 'undefined') {
            localStorage.setItem(WASM_STOCKAGE, JSON.stringify({
              base64: b64(octets), sha256: obtenu, source: r.urlWasm, date: new Date().toISOString()
            }));
          }
          // Le réglage suit le module vérifié pour qu'il soit reconnu au
          // démarrage suivant (sinon le module local serait rejeté à tort).
          r.shaAttendu = obtenu;
          ecrireReglages(r);
          afficherReglages();
          return installerWasm(b64(octets), 'site (' + obtenu.slice(0, 12) + ')').then(function () {
            statutWasm('Moteur mis à jour depuis le site — sha256 ' + obtenu + ' vérifié.');
            return true;
          });
        });
      });
    }).catch(function (e) {
      var raison = (e && e.message) ? e.message : String(e);
      // Repli EXPLICITE sur l'asset embarqué, jamais silencieux.
      statutWasm('ÉCHEC du téléchargement (' + raison + ') — repli sur le moteur embarqué.');
      if (base64Embarque && !pret) {
        return installerWasm(base64Embarque, 'repli embarqué').then(function () { return false; },
          function (e2) { statutWasm('Repli impossible : ' + e2); return false; });
      }
      return Promise.resolve(false);
    });
  }

  function b64(octets) {
    var s = '';
    for (var i = 0; i < octets.length; i++) s += String.fromCharCode(octets[i]);
    return btoa(s);
  }

  function recupererTexte(url) {
    return recupererOctets(url).then(function (o) {
      if (typeof TextDecoder !== 'undefined') return new TextDecoder('utf-8').decode(o);
      var s = ''; for (var i = 0; i < o.length; i++) s += String.fromCharCode(o[i]); return s;
    });
  }

  function recupererOctets(url) {
    if (typeof fetch !== 'function') return Promise.reject(new Error('fetch indisponible'));
    return fetch(url, { cache: 'no-store' }).then(function (rep) {
      if (!rep.ok) throw new Error('HTTP ' + rep.status + ' pour ' + url);
      if (rep.arrayBuffer) return rep.arrayBuffer().then(function (b) { return new Uint8Array(b); });
      if (rep.blob) return rep.blob().then(function (b) { return b.arrayBuffer(); }).then(function (b) { return new Uint8Array(b); });
      throw new Error('réponse sans arrayBuffer');
    });
  }

  /** Restaure le module téléchargé au démarrage suivant (si présent). */
  function wasmStocke() {
    try {
      var brut = (typeof localStorage !== 'undefined') && localStorage.getItem(WASM_STOCKAGE);
      if (!brut) return null;
      var o = JSON.parse(brut);
      return (o && typeof o.base64 === 'string' && /^[0-9a-f]{64}$/.test(o.sha256)) ? o : null;
    } catch (e) { return null; }
  }

  // ── `importer "nom.rose"` depuis les fichiers localStorage ──────────────
  // Le WASM embarqué n'a pas d'accès au stockage WebView : il échoue sur
  // `importer` (fichier inexistant). Le pont résout les imports en JS AVANT
  // d'appeler le moteur, en concaténant les sources (sémantique Rose :
  // l'import injecte le code du fichier). Profondeur max 8, cycle détecté.
  function resoudreImports(code, visible) {
    var fichiers = lireStockage();
    var deja = Object.create(null);
    function aller(src, profondeur) {
      if (profondeur > 8) throw new Error('importer : profondeur maximale dépassée');
      return src.replace(/importer\s+"([^"]+\.rose)"\s*/g, function (tout, nom) {
        if (deja[nom]) throw new Error('importer : cycle détecté sur ' + nom);
        if (typeof fichiers[nom] !== 'string') {
          if (visible) statutWasm('importer : fichier "' + nom + '" introuvable (non résolu).');
          return tout; // laissé au moteur : son erreur sera affichée normalement
        }
        deja[nom] = true;
        var corps = aller(fichiers[nom], profondeur + 1);
        deja[nom] = false;
        return corps + '\n';
      });
    }
    try { return { code: aller(code, 0), avertissement: '' }; }
    catch (e) { return { code: code, avertissement: e.message }; }
  }

  /** Remplace `input("invite")` dans un source Rose par une chaîne littérale
   *  fournie par l'utilisateur. Le WASM n'a AUCUN callback d'entrée : c'est le
   *  pont qui demande la valeur via le widget DOM, puis qui réécrit le source.
   *  Aucune valeur n'est simulée : si l'utilisateur annule ou si le délai
   *  expire, la promesse est REJETÉE avec une raison explicite. */
  function substituerSaisies(code, fournisseur) {
    var invites = [];
    var valeurs = [];
    var motif = /(^|[^A-Za-z0-9_$])input\s*\(\s*("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')?\s*\)/g;
    var transforme = String(code).replace(motif, function (tout, avant, chaine) {
      var invite = 'Saisie';
      if (chaine) {
        try {
          invite = chaine.charAt(0) === '"'
            ? JSON.parse(chaine)
            : chaine.slice(1, -1).replace(/\\'/g, "'").replace(/\\\\/g, '\\');
        } catch (e) { invite = chaine.slice(1, -1); }
      }
      var marqueur = '§IN' + invites.length + '§';
      invites.push(String(invite));
      return avant + marqueur;
    });
    return new Promise(function (resoudre, rejeter) {
      var i = 0;
      function suivant() {
        if (i >= invites.length) {
          resoudre(transforme.replace(/§IN(\d+)§/g, function (_, n) {
            return JSON.stringify(String(valeurs[Number(n)]));
          }));
          return;
        }
        Promise.resolve().then(function () { return fournisseur(invites[i]); }).then(
          function (v) { valeurs[i] = v; i++; suivant(); },
          rejeter
        );
      }
      suivant();
    });
  }

  /** Lance une intention `executer` produite par Rose. */
  function roseExecuter(code, methode) {
    if (!pret) {
      v_echec(v_etat, 'moteur WASM non initialisé');
      rendre();
      return;
    }
    var f = Rose[methode];
    if (typeof f !== 'function') {
      v_echec(v_etat, 'méthode inconnue : ' + methode);
      rendre();
      return;
    }
    var resolu = resoudreImports(code, true);
    if (resolu.avertissement) {
      v_echec(v_etat, resolu.avertissement);
      rendre();
      return;
    }
    var debut = (typeof performance !== 'undefined' && performance.now)
      ? performance.now() : Date.now();
    var id = 'cmd' + (++compteur);
    enAttente[id] = { debut: debut, code: code, methode: methode };
    substituerSaisies(resolu.code, function (invite) {
      return demanderSaisie(invite, 30);
    }).then(function (codePret) {
      return f(codePret);
    }).then(
      function (texte) { onResultat(id, texte, ''); },
      function (erreur) {
        var detail = (erreur && erreur.message) ? erreur.message : String(erreur);
        onResultat(id, '', 'saisie : ' + detail);
      }
    );
  }

  /** Callback du moteur : Rose décide de la mise en forme (v_resultat). */
  function onResultat(id, texte, erreur) {
    var req = enAttente[id] || { debut: 0, code: '', methode: 'execute' };
    delete enAttente[id];
    var fin = (typeof performance !== 'undefined' && performance.now)
      ? performance.now() : Date.now();
    var meta = Math.max(0, Math.round(fin - req.debut)) + ' ms';
    var affiche = erreur ? ('Rose : erreur — ' + erreur) : texte;
    v_resultat(v_etat, req.code, affiche, meta, req.methode);
    rendre();
  }

  // ── Saisie utilisateur input() — valeur réelle, timeout/refus explicite ──

  var saisieEnCours = null;

  /** Promesse résolue par un vrai clic utilisateur. `refuser()` rejette avec
   *  une raison visible. Le bouton « Annuler » et le timeout font échouer
   *  explicitement : aucune valeur n'est simulée. */
  function demanderSaisie(invite, secondes) {
    if (saisieEnCours) {
      return Promise.reject(new Error('une saisie est déjà en cours'));
    }
    if (typeof document === 'undefined' || !racine) {
      return Promise.reject(new Error('saisie indisponible (pas de DOM)'));
    }
    var delai = (typeof secondes === 'number' && secondes > 0)
      ? secondes * 1000 : DELAI_SAISIE_MS;
    return new Promise(function (resoudre, rejeter) {
      var boite = document.createElement('div');
      boite.id = 'pont-saisie';
      var titre = document.createElement('div');
      titre.textContent = String(invite || 'Saisie');
      var champ = document.createElement('input');
      champ.type = 'text';
      champ.autocomplete = 'off';
      var envoyer = document.createElement('button');
      envoyer.textContent = 'Envoyer';
      var annuler = document.createElement('button');
      annuler.textContent = 'Annuler';
      var horloge = null;
      var termine = false;
      function finir(valeur, erreur) {
        if (termine) return;
        termine = true;
        if (horloge) clearTimeout(horloge);
        if (boite.parentNode) boite.parentNode.removeChild(boite);
        saisieEnCours = null;
        if (erreur) rejeter(new Error(erreur)); else resoudre(valeur);
      }
      envoyer.addEventListener('click', function () { finir(champ.value, null); });
      annuler.addEventListener('click', function () { finir(null, 'saisie annulée par l’utilisateur'); });
      champ.addEventListener('keydown', function (e) {
        if (e.key === 'Enter') finir(champ.value, null);
        if (e.key === 'Escape') finir(null, 'saisie annulée par l’utilisateur');
      });
      boite.appendChild(titre); boite.appendChild(champ);
      boite.appendChild(envoyer); boite.appendChild(annuler);
      document.body.appendChild(boite);
      champ.focus();
      horloge = setTimeout(function () {
        finir(null, 'saisie expirée après ' + Math.round(delai / 1000) + ' s');
      }, delai);
      saisieEnCours = { refuser: function (raison) {
        finir(null, 'saisie refusée : ' + (raison || 'raison non précisée'));
      } };
    });
  }

  /** API exposée au code Rose via `Rose.input()` (voir rose-wasm.js : on
   *  ajoute la fonction au global Rose, le moteur WASM n'a pas de callback
   *  d'entrée : le JS hôte fournit la valeur). */
  function inputRose(invite, secondes) {
    return demanderSaisie(invite, secondes).then(function (v) {
      v_confirmer_saisie(v_etat, 'Saisie reçue : ' + v);
      rendre();
      return v;
    }, function (e) {
      var msg = (e && e.message) ? e.message : String(e);
      v_confirmer_saisie(v_etat, 'Saisie échouée : ' + msg);
      rendre();
      throw e;
    });
  }

  // ── Rendu générique d'une table de widgets Rose ──────────────────────────

  var CLASSES_COULEUR = {
    accent: 'c-accent', rouge: 'c-rouge', vert: 'c-vert',
    bleu: 'c-bleu', gris: 'c-gris', neutre: 'c-neutre'
  };

  function classe(widget, extra) {
    var c = CLASSES_COULEUR[rGet(widget, 'couleur')] || 'c-neutre';
    return c + (extra ? ' ' + extra : '');
  }

  function texteRiche(pre, chaine) {
    if (!pre) return;
    pre.textContent = '';
    var morceaux = String(chaine).split(/§([AMDNCSTOF])/);
    for (var i = 0; i < morceaux.length; i += 2) {
      var t = morceaux[i], code = morceaux[i + 1];
      if (!t) continue;
      if (code) {
        var s = document.createElement('span');
        s.className = 'rich-' + code;
        s.textContent = t;
        pre.appendChild(s);
      } else {
        pre.appendChild(document.createTextNode(t));
      }
    }
  }

  function creer(widget, id) {
    var type = rGet(widget, 'type');
    var noeud;
    if (type === 'titre') {
      noeud = document.createElement('h2');
      noeud.className = classe(widget, 'w-titre');
    } else if (type === 'texte') {
      noeud = document.createElement('p');
      noeud.className = classe(widget, 'w-texte');
    } else if (type === 'bouton') {
      noeud = document.createElement('button');
      noeud.className = classe(widget, id.indexOf('nav:') === 0 ? 'w-nav' : 'w-bouton');
      noeud.addEventListener('click', function () {
        agir(rGet(widget, 'id'), '');
      });
    } else if (type === 'zone') {
      noeud = document.createElement('textarea');
      noeud.className = classe(widget, 'w-zone');
      noeud.rows = 10;
      noeud.spellcheck = false;
      noeud.addEventListener('input', function () {
        agir('saisie:' + rGet(widget, 'id'), noeud.value);
      });
      // Les clés de la vue sont `ap:url`, `ed:recherche`, … (et non les ids
      // internes du widget) : sans ce test les champs de réglage occupaient
      // 10 lignes chacun et repoussaient les boutons hors de l'écran.
      if (id === 'ap:url' || id === 'ap:checksum' || id === 'ap:shaattendu'
          || id === 'ed:recherche') {
        noeud.rows = 2;
      }
    } else if (type === 'pre') {
      noeud = document.createElement('pre');
      noeud.className = classe(widget, 'w-pre');
      if (id === 'apercu') {
        var conteneur = document.createElement('div');
        conteneur.className = 'w-colonnes';
        var gouttiere = document.createElement('div');
        gouttiere.className = 'w-lignes';
        conteneur.appendChild(gouttiere);
        conteneur.appendChild(noeud);
        noeud = conteneur;
        noeud._gouttiere = gouttiere;
        noeud._estPre = true;
      }
    } else {
      noeud = document.createElement('hr');
      noeud.className = 'w-sep';
    }
    noeud.setAttribute('data-widget', id);
    return noeud;
  }

  function maj(widget, noeud) {
    var type = rGet(widget, 'type');
    var texte = String(rGet(widget, 'texte'));
    if (type === 'zone') {
      if (noeud.value !== texte && document.activeElement !== noeud) noeud.value = texte;
    } else if (type === 'pre') {
      var cible = noeud._estPre ? noeud.children[1] : noeud;
      texteRiche(cible, texte);
      if (noeud._gouttiere) {
        var n = Math.max(1, texte.split('\n').length);
        var s = '';
        for (var i = 1; i <= n; i++) s += (i > 1 ? '\n' : '') + i;
        noeud._gouttiere.textContent = rGet(v_etat, 'afficherlignes') ? s : '';
        noeud._gouttiere.style.display = rGet(v_etat, 'afficherlignes') ? '' : 'none';
      }
    } else if (type !== 'separateur') {
      if (noeud.textContent !== texte) noeud.textContent = texte;
    }
  }

  function rendre() {
    if (!racine) return;
    var vue = v_vue(v_etat, rGet(v_etat, 'code'), rGet(v_etat, 'fichiers'));
    var ids = rKeys(vue);
    var presents = Object.create(null);
    for (var i = 0; i < ids.length; i++) {
      var id = ids[i];
      var widget = rGet(vue, id);
      presents[id] = true;
      var noeud = noeuds[id];
      if (!noeud) {
        noeud = creer(widget, id);
        noeuds[id] = noeud;
        racine.appendChild(noeud);
      }
      maj(widget, noeud);
    }
    for (var ancien in noeuds) {
      if (!presents[ancien]) {
        racine.removeChild(noeuds[ancien]);
        delete noeuds[ancien];
      }
    }
    document.body.className = String(rGet(v_etat, 'theme'))
      + (rGet(v_etat, 'navvisible') ? '' : ' sans-nav');
  }

  // ── Boucle événementielle ────────────────────────────────────────────────

  function agir(id, valeur) {
    var intention = v_action(v_etat, rGet(v_etat, 'fichiers'), String(id), String(valeur));
    var type = String(rGet(intention, 'type'));
    if (type === 'executer') {
      roseExecuter(String(rGet(intention, 'code')), String(rGet(intention, 'mode')));
    } else if (type === 'sauver') {
      var obj = lireStockage();
      obj[String(rGet(intention, 'valeur'))] = String(rGet(intention, 'code'));
      ecrireStockage(obj);
      synchroniserFichiers();
    } else if (type === 'ouvrir') {
      var obj2 = lireStockage();
      var nom = String(rGet(intention, 'valeur'));
      if (typeof obj2[nom] === 'string') v_definir_code(v_etat, obj2[nom]);
    } else if (type === 'supprimer') {
      var obj3 = lireStockage();
      var cible = String(rGet(intention, 'valeur'));
      if (typeof obj3[cible] === 'string') {
        delete obj3[cible];
        ecrireStockage(obj3);
        synchroniserFichiers();
        v_definir_fichier_courant(v_etat, '');
        v_definir_stats_fichiers(v_etat, 'Fichier supprimé : ' + cible);
        if (String(rGet(v_etat, 'nomfichier')) === cible) v_definir_code(v_etat, '');
      }
    } else if (type === 'renommer') {
      var obj4 = lireStockage();
      var ancienNom = String(rGet(v_etat, 'fichiercourant')) || String(rGet(intention, 'valeur'));
      var nouveauNom = String(rGet(intention, 'valeur'));
      if (ancienNom && nouveauNom && ancienNom !== nouveauNom && typeof obj4[ancienNom] === 'string') {
        if (typeof obj4[nouveauNom] === 'string') {
          v_definir_stats_fichiers(v_etat, 'Renommage refusé : "' + nouveauNom + '" existe déjà.');
        } else {
          obj4[nouveauNom] = obj4[ancienNom];
          delete obj4[ancienNom];
          ecrireStockage(obj4);
          v_definir_fichier_courant(v_etat, nouveauNom);
          synchroniserFichiers();
          v_definir_stats_fichiers(v_etat, 'Renommé : ' + ancienNom + ' → ' + nouveauNom);
        }
      } else {
        v_definir_stats_fichiers(v_etat, 'Renommage impossible : sélectionnez un fichier et donnez un nouveau nom.');
      }
    } else if (type === 'nouveau') {
      v_definir_fichier_courant(v_etat, '');
      synchroniserFichiers();
    } else if (type === 'copier') {
      copierCode(String(rGet(intention, 'code')));
    } else if (type === 'rechercher') {
      rechercher(String(rGet(intention, 'code')), String(rGet(intention, 'valeur')));
    } else if (type === 'lignes') {
      v_definir_stats_fichiers(v_etat, 'Numéros de ligne affichés dans la coloration.');
      insererEtat(v_etat, 'afficherlignes', !rGet(v_etat, 'afficherlignes'));
    } else if (type === 'stats') {
      var st = v_stats_source(String(rGet(intention, 'code')));
      v_definir_stats_fichiers(v_etat, 'Lignes ' + rGet(st, 'lignes')
        + ' · caractères ' + rGet(st, 'caracteres') + ' · mots ' + rGet(st, 'mots'));
    } else if (type === 'navvisible') {
      v_definir_nav_visible(v_etat, !rGet(v_etat, 'navvisible'));
    } else if (type === 'majverifier') {
      verifierMiseAJour(false);
    } else if (type === 'majreset') {
      ecrireReglages({ urlWasm: DEFAUT.urlWasm, urlChecksums: DEFAUT.urlChecksums,
        shaAttendu: DEFAUT.shaAttendu, majAuto: true });
      afficherReglages();
      statutWasm('Réglages de mise à jour réinitialisés.');
    }
    rendre();
    return intention;
  }

  function insererEtat(t, k, v) { /* l'état est muté par référence */ return rSet(t, k, v); }

  function copierCode(texte) {
    var message = 'Copie indisponible (Clipboard API absente).';
    try {
      if (hote.navigator && hote.navigator.clipboard && hote.navigator.clipboard.writeText) {
        hote.navigator.clipboard.writeText(texte).then(function () {
          v_definir_stats_fichiers(v_etat, 'Code copié dans le presse-papier (' + texte.length + ' caractères).');
          rendre();
        }, function (e) {
          v_definir_stats_fichiers(v_etat, 'Copie refusée : ' + e);
          rendre();
        });
        return;
      }
      // Repli pour WebView ancienne : sélection + execCommand('copy').
      var ta = document.createElement('textarea');
      ta.value = texte;
      document.body.appendChild(ta);
      ta.select();
      var ok = document.execCommand && document.execCommand('copy');
      document.body.removeChild(ta);
      message = ok ? 'Code copié (' + texte.length + ' caractères).' : message;
    } catch (e) { message = 'Copie impossible : ' + e; }
    v_definir_stats_fichiers(v_etat, message);
  }

  function rechercher(code, terme) {
    if (!terme) {
      v_definir_recherche(v_etat, 'Recherche : saisissez un terme.');
      return;
    }
    var lowers = String(code).toLowerCase(), t = terme.toLowerCase();
    var n = 0, pos = lowers.indexOf(t);
    while (pos >= 0) { n++; pos = lowers.indexOf(t, pos + t.length); }
    var lignes = String(code).split('\n').filter(function (l) {
      return l.toLowerCase().indexOf(t) >= 0;
    });
    v_definir_recherche(v_etat, 'Recherche « ' + terme + ' » : ' + n
      + ' occurrence(s), ' + lignes.length + ' ligne(s) — ' + (lignes[0] || '').trim().slice(0, 60));
  }

  function demarrer() {
    try {
      afficherReglages();
      synchroniserFichiers();
      rendre();
    } catch (e) {
      // Dernier recours : un vrai message d'erreur dans la page, jamais un
      // écran silencieusement vide.
      if (racine) racine.textContent = 'Rose : erreur d’affichage — ' + e;
      throw e;
    }
  }

  // API publique du pont, consommée par MainActivity et par les tests.
  hote.pont = {
    demarrer: demarrer,
    rendre: rendre,
    agir: agir,
    roseInitialiser: roseInitialiser,
    roseExecuter: roseExecuter,
    erreurInitialisation: erreurInitialisation,
    onResultat: onResultat,
    vue: function () { return v_vue(v_etat, rGet(v_etat, 'code'), rGet(v_etat, 'fichiers')); },
    etat: function () { return v_etat; },
    colorer: function (s) { return v_colorer(s); },
    pret: function () { return pret; },
    // Nouveaux services
    reglagesWasm: lireReglages,
    /** Applique les valeurs de strings.xml comme DÉFAUTS : n'écrase pas un
     *  réglage déjà choisi par l'utilisateur dans localStorage. */
    definirReglagesParDefaut: function (defaults) {
      if (!defaults) return;
      if (typeof defaults.urlWasm === 'string') DEFAUT.urlWasm = defaults.urlWasm;
      if (typeof defaults.urlChecksums === 'string') DEFAUT.urlChecksums = defaults.urlChecksums;
      if (typeof defaults.shaAttendu === 'string') DEFAUT.shaAttendu = defaults.shaAttendu;
      if (typeof defaults.majAuto === 'boolean') DEFAUT.majAuto = defaults.majAuto;
      afficherReglages();
      rendre();
      // Déclenchement AUTO : la coque Java appelle cette fonction au premier
      // chargement de la page. Une seule fois par session, et seulement si
      // majAuto n'a pas été désactivé par l'utilisateur.
      if (!verificationAutoLancee) {
        verificationAutoLancee = true;
        verifierMiseAJour(true);
      }
    },
    wasmStocke: wasmStocke,
    verifierMiseAJour: verifierMiseAJour,
    parserChecksums: parserChecksums,
    sha256Octets: sha256Octets,
    resoudreImports: function (code) { return resoudreImports(code, false); },
    fichiers: function () { return lireStockage(); },
    demanderSaisie: demanderSaisie,
    substituerSaisies: substituerSaisies,
    refuserSaisie: function (raison) {
      if (saisieEnCours) { saisieEnCours.refuser(raison); return true; }
      return false;
    },
    input: inputRose,
    stats: function (code) { return v_stats_source(code); },
    numerosLignes: function (code) { return v_numeros_lignes(code); },
    rechercher: rechercher
  };

  // Expose input() au moteur Rose via le global Rose (le WASM n'a pas de
  // callback d'entrée : c'est le JS hôte qui fournit la valeur à l'utilisateur).
  if (typeof hote.Rose === 'object' && hote.Rose) hote.Rose.input = inputRose;

  if (typeof document !== 'undefined') demarrer();
})();
