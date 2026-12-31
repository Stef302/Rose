#!/usr/bin/env python3
"""
Compilateur Rose → C en Python, version 2 avec runtime typé unifié.

Toutes les valeurs Rose sont des RV* (pointeurs vers une structure taggée).
"""
import sys
import re

TOKEN_RE = re.compile(r'''
    (?P<comment>\#.*)
  | (?P<string>"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*')
  | (?P<number>\d+(?:\.\d+)?)
  | (?P<ident>\$?[a-zA-Z_][a-zA-Z0-9_]*)
  | (?P<op>==|!=|<=|>=|->|=>|\+|-|\*|/|%|\^|\(|\)|\{|\}|\[|\]|,|:|;|<|>|=|÷)
  | (?P<space>\s+)
''', re.VERBOSE)


def lex(source):
    tokens = []
    pos = 0
    while pos < len(source):
        m = TOKEN_RE.match(source, pos)
        if not m:
            pos += 1
            continue
        pos = m.end()
        if m.lastgroup in ('space', 'comment'):
            continue
        tokens.append((m.lastgroup, m.group()))
    return tokens


class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0
        self.functions = {}
        self.global_vars = {}
        self.global_stmts = []

    def peek(self):
        if self.pos < len(self.tokens):
            return self.tokens[self.pos]
        return (None, None)

    def next(self):
        tok = self.peek()
        self.pos += 1
        return tok

    def expect(self, value):
        tok = self.next()
        if tok[1] != value:
            raise SyntaxError(f"Attendu '{value}', trouvé '{tok[1]}' à pos {self.pos}")
        return tok

    def parse_program(self):
        while self.pos < len(self.tokens):
            tok = self.peek()
            if tok[1] == 'fn':
                self.parse_function()
            elif tok[0] == 'ident' and tok[1].startswith('$'):
                var = self.next()[1]
                if self.peek()[1] == '=':
                    self.next()
                    expr = self.parse_expr()
                    self.global_vars[var] = expr
                    self.global_stmts.append(('assign', var, expr))
                elif self.peek()[1] == ':':
                    self.next()
                    self.expect('=')
                    expr = self.parse_expr()
                    self.global_vars[var] = expr
                    self.global_stmts.append(('assign', var, expr))
            elif tok[1] in ('si', 'tant_que', 'pour', 'retour', 'afficher'):
                stmt = self.parse_statement()
                self.global_stmts.append(stmt)
            else:
                self.next()

    def parse_function(self):
        self.expect('fn')
        name = self.next()[1]
        self.expect('(')
        params = []
        ret_type = 'vide'
        while self.peek()[1] not in (')', '{', None):
            p = self.next()
            if p[0] == 'ident':
                params.append(p[1])
            if self.peek()[1] == ',':
                self.next()
            elif self.peek()[1] == ':':
                self.next()
                self.next()
                if self.peek()[1] == '<':
                    self.next()
                    depth = 1
                    while depth > 0 and self.peek()[1] is not None:
                        if self.peek()[1] == '<':
                            depth += 1
                        elif self.peek()[1] == '>':
                            depth -= 1
                        self.next()
                if self.peek()[1] == '->':
                    self.next()
                    ret_type = self.next()[1]
        self.expect(')')
        if self.peek()[1] == '->':
            self.next()
            ret_type = self.next()[1]
            if self.peek()[1] == '<':
                self.next()
                depth = 1
                while depth > 0 and self.peek()[1] is not None:
                    if self.peek()[1] == '<':
                        depth += 1
                    elif self.peek()[1] == '>':
                        depth -= 1
                    self.next()
        self.expect('{')
        body = self.parse_block(1)
        self.functions[name] = {
            'params': params,
            'body': body,
            'ret_type': ret_type,
        }

    def parse_block(self, initial_depth=1):
        """Parse un bloc en trackant la profondeur des accolades.
        S'arrête quand on rencontre le } qui ferme CE bloc."""
        body = []
        depth = 1  # Le { ouvrant a déjà été consommé
        while depth > 0 and self.peek()[1] is not None:
            tok = self.peek()
            if tok[1] == '{':
                # Accolade ouvrante imbriquée
                # parse_statement va la consommer avec son bloc
                body.append(self.parse_statement())
                # parse_statement a consommé le { et le } de ce bloc
                # La profondeur ne change pas
            elif tok[1] == '}':
                depth -= 1
                self.next()
                if depth == 0:
                    break
                # Sinon, c'est la fermeture d'un bloc imbriqué
                # mais parse_statement l'a déjà géré
            elif tok[1] == ';':
                self.next()
            else:
                body.append(self.parse_statement())
        return body

    def parse_statement(self):
        tok = self.peek()
        if tok[1] == 'retour':
            self.next()
            expr = self.parse_expr()
            return ('retour', expr)
        elif tok[1] == 'afficher':
            self.next()
            self.expect('(')
            expr = self.parse_expr()
            self.expect(')')
            return ('afficher', expr)
        elif tok[1] == 'tant_que':
            self.next()
            self.expect('(')
            cond = self.parse_expr()
            self.expect(')')
            self.expect('{')
            body = self.parse_block(1)
            return ('tant_que', cond, body)
        elif tok[1] == 'pour':
            self.next()
            var = self.next()[1]
            self.expect('de')
            start = self.parse_expr()
            self.expect('vers')
            end = self.parse_expr()
            self.expect('{')
            body = self.parse_block(1)
            return ('pour', var, start, end, body)
        elif tok[1] == 'si':
            self.next()
            self.expect('(')
            cond = self.parse_expr()
            self.expect(')')
            self.expect('{')
            then_body = self.parse_block(1)
            else_body = []
            if self.peek()[1] == 'sinon':
                self.next()
                if self.peek()[1] == 'si':
                    nested = self.parse_statement()
                    else_body = [nested]
                else:
                    self.expect('{')
                    else_body = self.parse_block(1)
            return ('si', cond, then_body, else_body)
        elif tok[0] == 'ident' and tok[1].startswith('$'):
            var = self.next()[1]
            if self.peek()[1] == '=':
                self.next()
            elif self.peek()[1] == ':':
                self.next()
                self.expect('=')
            expr = self.parse_expr()
            # Gestion de la construction Rose: expr { bloc }
            # Exemple: $ix = entier(val_str($y)) { $v = vs(...) }
            if self.peek()[1] == '{':
                self.next()
                block_body = self.parse_block(1)
                # Transformer en si (expr) { bloc }
                return ('si', expr, block_body, [])
            return ('assign', var, expr)
        else:
            return ('expr', self.parse_expr())

    def parse_expr(self):
        left = self.parse_expr_et()
        while self.peek()[1] == 'ou':
            self.next()
            right = self.parse_expr_et()
            left = ('binop', 'ou', left, right)
        return left

    def parse_expr_et(self):
        left = self.parse_expr_compare()
        while self.peek()[1] == 'et':
            self.next()
            right = self.parse_expr_compare()
            left = ('binop', 'et', left, right)
        return left

    def parse_expr_compare(self):
        # Niveau : comparaisons (== != < > <= >=)
        left = self.parse_expr_add()
        while self.peek()[0] == 'op' and self.peek()[1] in ('==', '!=', '<', '>', '<=', '>='):
            op = self.next()[1]
            right = self.parse_expr_add()
            left = ('binop', op, left, right)
        return left

    def parse_expr_add(self):
        # Niveau : addition/soustraction (+ -)
        left = self.parse_expr_mul()
        while self.peek()[0] == 'op' and self.peek()[1] in ('+', '-'):
            op = self.next()[1]
            right = self.parse_expr_mul()
            left = ('binop', op, left, right)
        return left

    def parse_expr_mul(self):
        # Niveau : multiplication/division (* / % ÷ div)
        left = self.parse_expr_pow()
        while True:
            tok = self.peek()
            if tok[0] == 'op' and tok[1] in ('*', '/', '%', '÷'):
                op = self.next()[1]
                right = self.parse_expr_pow()
                left = ('binop', op, left, right)
            elif tok[1] == 'div':
                self.next()
                right = self.parse_expr_pow()
                left = ('binop', '÷', left, right)
            else:
                break
        return left

    def parse_expr_pow(self):
        # Niveau : puissance (^)
        left = self.parse_term()
        while self.peek()[0] == 'op' and self.peek()[1] == '^':
            op = self.next()[1]
            right = self.parse_term()
            left = ('binop', op, left, right)
        return left

    def parse_term(self):
        tok = self.next()
        if tok[0] == 'number':
            if '.' in tok[1]:
                return ('str', tok[1])
            return ('num', int(tok[1]))
        elif tok[0] == 'string':
            s = tok[1][1:-1]
            s = s.replace('\\n', '\n').replace('\\t', '\t').replace('\\r', '\r')
            s = s.replace('\\\\', '\\').replace("\\'", "'").replace('\\"', '"')
            return ('str', s)
        elif tok[1] == 'vrai':
            return ('num', 1)
        elif tok[1] == 'faux':
            return ('num', 0)
        elif tok[1] == '-':
            operand = self.parse_term()
            return ('binop', '-', ('num', 0), operand)
        elif tok[1] == '[':
            # Rose : `[0 : type]` (ou `["" : type]`) est une LISTE VIDE TYPÉE
            # (Expr::ListeVideTypee côté Rust) — le premier littéral n'est PAS
            # un élément, il sert uniquement à fixer le type d'élément.
            # Le parser fusionné (test_moteur_5000.rose:1148) émet « lstvide ».
            if (tok := self.peek())[1] == ']':
                self.next()
                return ('liste', [])
            first = self.parse_expr()
            if self.peek()[1] == ':':
                self.next()  # ':'
                if self.peek()[0] == 'ident':
                    self.next()  # nom du type
                elif self.peek()[1] == '[':
                    # type imbriqué, ex. liste<entier> → on consomme jusqu'à ']'
                    depth = 0
                    while self.peek()[1] != 'EOF':
                        t = self.next()
                        if t[1] == '[':
                            depth += 1
                        elif t[1] == ']':
                            depth -= 1
                            if depth <= 0:
                                self.expect(']')
                                return ('liste', [])
                self.expect(']')
                return ('liste', [])
            elements = [first]
            while self.peek()[1] != ']':
                if self.peek()[1] == ',':
                    self.next()
                if self.peek()[1] == ']':
                    break
                elem = self.parse_expr()
                elements.append(elem)
                if self.peek()[1] == ']':
                    break
                if self.peek()[1] != ',':
                    self.next()
            self.expect(']')
            return ('liste', elements)
        elif tok[0] == 'ident' and tok[1] == 'non':
            operand = self.parse_term()
            return ('non', operand)
        elif tok[0] == 'ident':
            name = tok[1]
            if self.peek()[1] == '(':
                self.next()
                args = []
                while self.peek()[1] != ')':
                    args.append(self.parse_expr())
                    if self.peek()[1] == ',':
                        self.next()
                self.expect(')')
                return ('appel', name, args)
            if self.peek()[1] == '[':
                self.next()
                index = self.parse_expr()
                self.expect(']')
                return ('index', name, index)
            return ('var', name)
        elif tok[1] == '(':
            expr = self.parse_expr()
            self.expect(')')
            return expr
        else:
            return ('num', 0)


RUNTIME_C = r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <setjmp.h>

typedef enum { RV_ENT, RV_STR, RV_LST, RV_TAB, RV_BOOL } RvTag;

typedef struct RV RV;
typedef struct RVList RVList;
typedef struct RVTab RVTab;

#define RV_CHUNK_SLOTS 16384

typedef struct RVChunk {
    struct RVChunk *next;
    long used;
    RV *slots;
} RVChunk;

struct RV {
    RvTag tag;
    long slen;  // longueur réelle de la chaîne (pour les chaînes binaires avec \0)
    unsigned char marked;
    unsigned char alive;
    unsigned char ascii;  // 1 si tous les octets < 0x80 -> indexation CP en O(1)
    long cp_len;          // cache du nombre de points de code (-1 = non calculé)
    long cp_cached_idx;   // cache d'indexation séquentielle (cp -> octet)
    long cp_cached_byte;
    RV *free_next;
    union {
        long i;
        char *s;
        RVList *lst;
        RVTab *tab;
    } u;
};

struct RVList {
    long len;
    long cap;
    RV **data;
};

struct RVTab {
    long len;
    long cap;
    char **keys;
    RV **values;
};

// ── GC conservateur par arènes ────────────────────────────────────────
// Sans ramasse-miettes, compiler Pollen (35 896 lignes) consommait 3,7 Go
// pour 1 653 lignes (~78 Go projetés) et se faisait tuer avant la fin.
// Les RV vivent dans des arènes réutilisables ; les racines sont les
// globales enregistrées + balayage conservateur de la pile et des registres
// sauvegardés par setjmp().
static RVChunk *g_chunks = NULL;
static RV *g_freelist = NULL;
static RV ***g_roots = NULL;
static long g_root_len = 0, g_root_cap = 0;
static char *g_stack_bottom = NULL;
static long g_allocs = 0;
static long g_gc_threshold = 500000;

static RV *rv_new(RvTag tag) {
    RV *r;
    if (g_freelist) {
        r = g_freelist;
        g_freelist = r->free_next;
    } else {
        if (!g_chunks || g_chunks->used >= RV_CHUNK_SLOTS) {
            RVChunk *c = (RVChunk *)calloc(1, sizeof(RVChunk));
            c->slots = (RV *)calloc(RV_CHUNK_SLOTS, sizeof(RV));
            c->next = g_chunks;
            g_chunks = c;
        }
        r = &g_chunks->slots[g_chunks->used++];
    }
    memset(r, 0, sizeof(RV));
    r->tag = tag;
    r->alive = 1;
    return r;
}

static void rv_gc_add_root(RV **p) {
    if (g_root_len >= g_root_cap) {
        g_root_cap = g_root_cap ? g_root_cap * 2 : 512;
        g_roots = (RV ***)realloc(g_roots, (size_t)g_root_cap * sizeof(RV **));
    }
    g_roots[g_root_len++] = p;
}

static void rv_gc_init(char *stack_bottom) {
    g_stack_bottom = stack_bottom;
}

static void rv_mark(RV *r) {
    if (!r || !r->alive || r->marked) return;
    r->marked = 1;
    if (r->tag == RV_LST && r->u.lst) {
        RVList *l = r->u.lst;
        for (long j = 0; j < l->len; j++) rv_mark(l->data[j]);
    } else if (r->tag == RV_TAB && r->u.tab) {
        RVTab *t = r->u.tab;
        for (long j = 0; j < t->len; j++) rv_mark(t->values[j]);
    }
}

static int rv_is_rv_ptr(void *p) {
    uintptr_t v = (uintptr_t)p;
    if ((v & (sizeof(void *) - 1)) != 0) return 0;
    for (RVChunk *c = g_chunks; c; c = c->next) {
        uintptr_t base = (uintptr_t)c->slots;
        uintptr_t end = base + (uintptr_t)RV_CHUNK_SLOTS * sizeof(RV);
        if (v >= base && v < end)
            return ((v - base) % sizeof(RV)) == 0;
    }
    return 0;
}

static void rv_scan_range(char *lo, char *hi) {
    if (lo > hi) { char *t = lo; lo = hi; hi = t; }
    for (char *p = lo; p + sizeof(RV *) <= hi; p += sizeof(void *)) {
        RV *r;
        memcpy(&r, p, sizeof(r));
        if (rv_is_rv_ptr(r)) rv_mark(r);
    }
}

static void rv_gc_collect(void) {
    for (long i = 0; i < g_root_len; i++) rv_mark(*g_roots[i]);
    jmp_buf jb;
    setjmp(jb);
    rv_scan_range((char *)&jb, g_stack_bottom ? g_stack_bottom : (char *)&jb);
    for (RVChunk *c = g_chunks; c; c = c->next) {
        for (long i = 0; i < c->used; i++) {
            RV *r = &c->slots[i];
            if (!r->alive) continue;
            if (r->marked) {
                r->marked = 0;
            } else {
                if (r->tag == RV_STR && r->u.s) free(r->u.s);
                else if (r->tag == RV_LST && r->u.lst) {
                    free(r->u.lst->data); free(r->u.lst);
                } else if (r->tag == RV_TAB && r->u.tab) {
                    RVTab *t = r->u.tab;
                    for (long j = 0; j < t->len; j++) free(t->keys[j]);
                    free(t->keys); free(t->values); free(t);
                }
                r->alive = 0;
                r->free_next = g_freelist;
                g_freelist = r;
            }
        }
    }
}

// Appelé uniquement aux points sûrs (début d'instruction générée), jamais
// au milieu d'une expression : le compilateur C a alors spillé les valeurs
// vivantes sur la pile ou dans des registres callee-saved (capturés par setjmp).
static void rv_gc_maybe(void) {
    if (++g_allocs >= g_gc_threshold) {
        g_allocs = 0;
        rv_gc_collect();
    }
}

static RV *rv_int(long v) {
    RV *r = rv_new(RV_ENT);
    r->u.i = v;
    return r;
}

static RV *rv_bool(int v) {
    RV *r = rv_new(RV_BOOL);
    r->u.i = v ? 1 : 0;
    return r;
}

// Test ASCII par mots de 8 octets (évite un scan octet par octet sur chaque
// chaîne créée, ce qui annulait le gain de l'indexation CP en O(1)).
static int rv_is_ascii_fast(const char *s, long len) {
    long i = 0;
    for (; i + 8 <= len; i += 8) {
        uint64_t w;
        memcpy(&w, s + i, 8);
        if (w & 0x8080808080808080ULL) return 0;
    }
    for (; i < len; i++)
        if ((unsigned char)s[i] >= 0x80) return 0;
    return 1;
}

static RV *rv_str_n(const char *s, long len);

static RV *rv_str(const char *s) {
    long len = s ? (long)strlen(s) : 0;
    return rv_str_n(s ? s : "", len);
}

static RV *rv_str_n(const char *s, long len) {
    RV *r = rv_new(RV_STR);
    r->u.s = malloc(len + 1);
    memcpy(r->u.s, s, len);
    r->u.s[len] = 0;
    r->slen = len;
    r->cp_len = -1;
    r->cp_cached_idx = 0;
    r->cp_cached_byte = 0;
    r->ascii = rv_is_ascii_fast(s, len);
    return r;
}

static RVList *rvlist_new(void) {
    RVList *l = calloc(1, sizeof(RVList));
    l->cap = 8;
    l->data = calloc(l->cap, sizeof(RV *));
    return l;
}

static RV *rv_list(void) {
    RV *r = rv_new(RV_LST);
    r->u.lst = rvlist_new();
    return r;
}

static RVTab *rvtab_new(void) {
    RVTab *t = calloc(1, sizeof(RVTab));
    t->cap = 8;
    t->keys = calloc(t->cap, sizeof(char *));
    t->values = calloc(t->cap, sizeof(RV *));
    return t;
}

static RV *rv_table(void) {
    RV *r = rv_new(RV_TAB);
    r->u.tab = rvtab_new();
    return r;
}

static void rvlist_append(RVList *l, RV *v) {
    if (l->len >= l->cap) {
        l->cap *= 2;
        l->data = realloc(l->data, l->cap * sizeof(RV *));
    }
    l->data[l->len++] = v;
}

static void rvtab_set(RVTab *t, const char *key, RV *v) {
    for (long i = 0; i < t->len; i++) {
        if (strcmp(t->keys[i], key) == 0) {
            t->values[i] = v;
            return;
        }
    }
    if (t->len >= t->cap) {
        t->cap *= 2;
        t->keys = realloc(t->keys, t->cap * sizeof(char *));
        t->values = realloc(t->values, t->cap * sizeof(RV *));
    }
    t->keys[t->len] = strdup(key);
    t->values[t->len] = v;
    t->len++;
}

static RV *rvtab_get(RVTab *t, const char *key) {
    for (long i = 0; i < t->len; i++) {
        if (strcmp(t->keys[i], key) == 0) return t->values[i];
    }
    return rv_str("");
}

static int rvtab_has(RVTab *t, const char *key) {
    for (long i = 0; i < t->len; i++) {
        if (strcmp(t->keys[i], key) == 0) return 1;
    }
    return 0;
}

static char *rv_to_cstr(RV *v) {
    if (!v) return strdup("");
    switch (v->tag) {
        case RV_ENT: {
            char buf[64];
            snprintf(buf, sizeof(buf), "%ld", v->u.i);
            return strdup(buf);
        }
        case RV_STR: {
            char *r = malloc(v->slen + 1);
            memcpy(r, v->u.s, v->slen);
            r[v->slen] = 0;
            return r;
        }
        case RV_BOOL:
            return strdup(v->u.i ? "vrai" : "faux");
        default:
            return strdup("");
    }
}

static long rv_to_int(RV *v) {
    if (!v) return 0;
    switch (v->tag) {
        case RV_ENT:
        case RV_BOOL:
            return v->u.i;
        case RV_STR:
            return atol(v->u.s ? v->u.s : "0");
        default:
            return 0;
    }
}

static int rv_truth(RV *v) {
    if (!v) return 0;
    switch (v->tag) {
        case RV_ENT:
        case RV_BOOL:
            return v->u.i != 0;
        case RV_STR:
            return v->slen > 0 && !(v->slen == 1 && v->u.s[0] == '0')
                   && !(v->slen == 4 && memcmp(v->u.s, "faux", 4) == 0);
        case RV_LST:
            return v->u.lst->len > 0;
        case RV_TAB:
            return v->u.tab->len > 0;
    }
    return 0;
}

// Helper : extraire la valeur booléenne d'un RV* (rapide pour RV_BOOL)
static int rv_truth_fast(RV *v) {
    if (!v) return 0;
    if (v->tag == RV_BOOL || v->tag == RV_ENT) return v->u.i != 0;
    return rv_truth(v);
}

static int rv_eq(RV *a, RV *b) {
    if (!a || !b) return a == b;
    if (a->tag != b->tag) {
        char *sa = rv_to_cstr(a), *sb = rv_to_cstr(b);
        int r = strcmp(sa, sb) == 0;
        free(sa); free(sb);
        return r;
    }
    switch (a->tag) {
        case RV_ENT:
        case RV_BOOL:
            return a->u.i == b->u.i;
        case RV_STR:
            if (a->slen != b->slen) return 0;
            return memcmp(a->u.s, b->u.s, a->slen) == 0;
        default:
            return a == b;
    }
}

static int rv_cmp(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    if (a->tag == RV_ENT && b->tag == RV_ENT) {
        return (a->u.i > b->u.i) - (a->u.i < b->u.i);
    }
    char *sa = rv_to_cstr(a), *sb = rv_to_cstr(b);
    int r = strcmp(sa, sb);
    free(sa); free(sb);
    return r;
}

// Forward declaration pour rv_strlen (utilisé avant sa définition)
static long rv_strlen(RV *v);

static RV *rv_add(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    if (a->tag == RV_ENT && b->tag == RV_ENT) return rv_int(a->u.i + b->u.i);
    if (a->tag == RV_BOOL && b->tag == RV_BOOL) return rv_int(a->u.i + b->u.i);
    if (a->tag == RV_STR && b->tag == RV_STR) {
        long la = a->slen, lb = b->slen;
        char *r = malloc((size_t)(la + lb + 1));
        memcpy(r, a->u.s, la);
        memcpy(r + la, b->u.s, lb);
        r[la + lb] = 0;
        RV *res = rv_str_n(r, la + lb);
        free(r);
        return res;
    }
    char *sa = rv_to_cstr(a), *sb = rv_to_cstr(b);
    size_t la = (size_t)rv_strlen(a), lb = (size_t)rv_strlen(b);
    char *r = malloc(la + lb + 1);
    memcpy(r, sa, la);
    memcpy(r + la, sb, lb);
    r[la + lb] = 0;
    RV *res = rv_str_n(r, (long)(la + lb));
    free(r); free(sa); free(sb);
    return res;
}

static RV *rv_sub(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    return rv_int(rv_to_int(a) - rv_to_int(b));
}

static RV *rv_mul(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    if (a->tag == RV_STR || b->tag == RV_STR) {
        char *sa = rv_to_cstr(a), *sb = rv_to_cstr(b);
        size_t la = strlen(sa), lb = strlen(sb);
        char *r = malloc(la * lb + 1);
        r[0] = 0;
        for (size_t i = 0; i < lb; i++) strcat(r, sa);
        RV *res = rv_str(r);
        free(r); free(sa); free(sb);
        return res;
    }
    return rv_int(rv_to_int(a) * rv_to_int(b));
}

static RV *rv_div(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    long x = rv_to_int(a), y = rv_to_int(b);
    if (y == 0) return rv_str("0");
    return rv_int(x / y);
}

static RV *rv_mod(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    long x = rv_to_int(a), y = rv_to_int(b);
    if (y == 0) return rv_int(0);
    long r = x % y;
    if (r < 0) r += (y < 0 ? -y : y);
    return rv_int(r);
}

static RV *rv_pow(RV *a, RV *b) {
    if (!a) a = rv_str("");
    if (!b) b = rv_str("");
    long x = rv_to_int(a), y = rv_to_int(b);
    long r = 1;
    for (long i = 0; i < y; i++) r *= x;
    return rv_int(r);
}

static long rv_strlen(RV *v) {
    if (!v || v->tag != RV_STR) return 0;
    return v->slen;
}

// ── Sémantique UTF-8 des chaînes Rose ─────────────────────────────────
// `longueur(s)`, `s[i]`, `sous_chaine(s,a,b)` et `ordre(s)` travaillent en
// POINTS DE CODE Unicode (le lexeur de Pollen teste `lsrc_uni(247)` = « ÷ »).
// Les octets invalides / continuations isolées comptent pour 1 point de code,
// ce qui préserve aussi le parcours des chaînes binaires (ELF).
static long rv_cp_step(RV *v, long p) {
    const char *s = v->u.s;
    long slen = v->slen;
    if (v->ascii) return (p >= 0 && p < slen) ? 1 : 0;
    if (p < 0 || p >= slen) return 0;
    unsigned char c = (unsigned char)s[p];
    if (c < 0x80) return 1;
    if (c >= 0xC2 && c <= 0xDF && p + 1 < slen &&
        ((unsigned char)s[p + 1] & 0xC0) == 0x80) return 2;
    if (c >= 0xE0 && c <= 0xEF && p + 2 < slen &&
        ((unsigned char)s[p + 1] & 0xC0) == 0x80 &&
        ((unsigned char)s[p + 2] & 0xC0) == 0x80) return 3;
    if (c >= 0xF0 && c <= 0xF4 && p + 3 < slen &&
        ((unsigned char)s[p + 1] & 0xC0) == 0x80 &&
        ((unsigned char)s[p + 2] & 0xC0) == 0x80 &&
        ((unsigned char)s[p + 3] & 0xC0) == 0x80) return 4;
    return 1;
}

static long rv_cp_len(RV *v) {
    if (v->ascii) return v->slen;
    if (v->cp_len >= 0) return v->cp_len;
    long n = 0, p = 0;
    while (p < v->slen) {
        long step = rv_cp_step(v, p);
        p += step > 0 ? step : 1;
        n++;
    }
    v->cp_len = n;
    return n;
}

static long rv_cp_to_byte(RV *v, long idx) {
    if (idx <= 0) return 0;
    if (v->ascii) return idx < v->slen ? idx : v->slen;
    long p = 0, n = 0;
    // Cache d'indexation séquentielle : les balayages de lexeur/analyseur
    // avancent par pas croissants sur la même chaîne (sous_chaine($src,i,i+k)).
    if (idx >= v->cp_cached_idx) {
        p = v->cp_cached_byte;
        n = v->cp_cached_idx;
    }
    // Optimisation : pour les grandes chaînes non-ASCII, utiliser une
    // approximation si l'écart est petit (<= 64 points de code).
    // Cela évite les rescans complets quand le cache est invalidé.
    if (!v->ascii && v->slen > 1000 && idx < v->cp_cached_idx &&
        (v->cp_cached_idx - idx) <= 64) {
        // Revenir en arrière de manière incrémentale
        p = v->cp_cached_byte;
        n = v->cp_cached_idx;
        while (n > idx && p > 0) {
            p--;
            // Compter les points de code en arrière
            unsigned char c = (unsigned char)v->u.s[p];
            if ((c & 0xC0) != 0x80) n--;
        }
        v->cp_cached_idx = idx;
        v->cp_cached_byte = p;
        return p;
    }
    while (p < v->slen && n < idx) {
        long step = rv_cp_step(v, p);
        p += step > 0 ? step : 1;
        n++;
    }
    v->cp_cached_idx = idx;
    v->cp_cached_byte = p;
    return p;
}

static long rv_cp_decode(RV *v, long p) {
    if (v->ascii) return (p >= 0 && p < v->slen) ? (unsigned char)v->u.s[p] : 0;
    const char *s = v->u.s;
    long step = rv_cp_step(v, p);
    if (step <= 0) return 0;
    unsigned char c = (unsigned char)s[p];
    if (step == 1) return c < 0x80 ? c : 0xFFFD;
    long cp = 0;
    if (step == 2) cp = (c & 0x1F);
    else if (step == 3) cp = (c & 0x0F);
    else cp = (c & 0x07);
    for (long j = 1; j < step; j++) cp = (cp << 6) | ((unsigned char)s[p + j] & 0x3F);
    return cp;
}

static RV *rv_longueur(RV *v) {
    if (!v) return rv_int(0);
    if (v->tag == RV_STR) return rv_int(rv_cp_len(v));
    if (v->tag == RV_LST) return rv_int(v->u.lst->len);
    if (v->tag == RV_TAB) return rv_int(v->u.tab->len);
    return rv_int(0);
}

static RV *rv_joindre(RV *lst, RV *val) {
    if (lst && lst->tag == RV_LST) rvlist_append(lst->u.lst, val);
    return lst;
}

static RV *rv_inserer(RV *tab, RV *key, RV *val) {
    if (tab && tab->tag == RV_TAB) {
        char *k = rv_to_cstr(key);
        rvtab_set(tab->u.tab, k, val);
        free(k);
    }
    return tab;
}

static RV *rv_cle_existe(RV *tab, RV *key) {
    if (tab && tab->tag == RV_TAB) {
        char *k = rv_to_cstr(key);
        int r = rvtab_has(tab->u.tab, k);
        free(k);
        return rv_bool(r);
    }
    return rv_bool(0);
}

static RV *rv_supprimer(RV *obj, RV *idx) {
    if (!obj) return obj;
    if (obj->tag == RV_LST) {
        long i = rv_to_int(idx);
        RVList *l = obj->u.lst;
        if (i >= 0 && i < l->len) {
            for (long j = i; j + 1 < l->len; j++) l->data[j] = l->data[j + 1];
            l->len--;
        }
    } else if (obj->tag == RV_TAB) {
        // Supprimer une clé de table
        char *key = rv_to_cstr(idx);
        RVTab *t = obj->u.tab;
        for (long i = 0; i < t->len; i++) {
            if (strcmp(t->keys[i], key) == 0) {
                free(t->keys[i]);
                for (long j = i; j + 1 < t->len; j++) {
                    t->keys[j] = t->keys[j + 1];
                    t->values[j] = t->values[j + 1];
                }
                t->len--;
                break;
            }
        }
        free(key);
    }
    return obj;
}

static RV *rv_sous_chaine(RV *s, RV *debut, RV *fin) {
    if (!s || s->tag != RV_STR) return rv_str("");
    long len = rv_cp_len(s);
    long d = rv_to_int(debut), f = rv_to_int(fin);
    if (d < 0) d = 0;
    if (f > len) f = len;
    if (d >= f) return rv_str("");
    long bd = rv_cp_to_byte(s, d);
    long bf = rv_cp_to_byte(s, f);
    return rv_str_n(s->u.s + bd, bf - bd);
}

static RV *rv_ordre(RV *s) {
    if (!s || s->tag != RV_STR || !s->u.s || !s->u.s[0]) return rv_int(0);
    return rv_int(rv_cp_decode(s, 0));
}

static RV *rv_chaine(RV *v) {
    char *s = rv_to_cstr(v);
    RV *r = rv_str(s);
    free(s);
    return r;
}

static RV *rv_entier(RV *v) {
    return rv_int(rv_to_int(v));
}

static RV *rv_index(RV *obj, RV *idx) {
    if (!obj) return rv_str("");
    long i = rv_to_int(idx);
    if (obj->tag == RV_STR) {
        if (i < 0) return rv_str("");
        long bd = rv_cp_to_byte(obj, i);
        long step = rv_cp_step(obj, bd);
        if (step <= 0) return rv_str("");
        return rv_str_n(obj->u.s + bd, step);
    }
    if (obj->tag == RV_LST) {
        RVList *l = obj->u.lst;
        if (i < 0 || i >= l->len) return rv_str("");
        return l->data[i] ? l->data[i] : rv_str("");
    }
    if (obj->tag == RV_TAB) {
        char *k = rv_to_cstr(idx);
        RV *r = rvtab_get(obj->u.tab, k);
        free(k);
        return r;
    }
    return rv_str("");
}

static void rv_afficher(RV *v) {
    char *s = rv_to_cstr(v);
    printf("%s\n", s);
    free(s);
}

// ── Primitives système Rose ──────────────────────────────────────────

extern char **environ;
static int g_argc = 0;
static char **g_argv = NULL;

static void rv_init_args(int argc, char **argv) {
    g_argc = argc;
    g_argv = argv;
}

static RV *rv_nb_arguments(void) {
    // argc utilisateur = argc brut - 1 (exclut argv[0])
    return rv_int(g_argc > 0 ? g_argc - 1 : 0);
}

static RV *rv_argument(RV *idx) {
    long i = rv_to_int(idx);
    // argument(0) = argv[1], argument(1) = argv[2], etc.
    if (g_argv && i >= 0 && i + 1 < g_argc) {
        return rv_str(g_argv[i + 1]);
    }
    return rv_str("");
}

static RV *rv_ecrire_bytes(RV *path, RV *content) {
    char *p = rv_to_cstr(path);
    FILE *f = fopen(p, "wb");
    if (f) {
        if (content->tag == RV_STR) {
            fwrite(content->u.s, 1, content->slen, f);
        } else {
            char *c = rv_to_cstr(content);
            fputs(c, f);
            free(c);
        }
        fclose(f);
    }
    free(p);
    return rv_int(0);
}

static RV *rv_lire_texte(RV *path) {
    char *p = rv_to_cstr(path);
    FILE *f = fopen(p, "rb");
    if (!f) {
        free(p);
        return rv_str("");
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = malloc(size + 1);
    size_t read = fread(buf, 1, size, f);
    fclose(f);
    free(p);
    RV *r = rv_str_n(buf, (long)read);
    free(buf);
    return r;
}

static RV *rv_quitter(RV *code) {
    exit((int)rv_to_int(code));
    return rv_int(0);
}

static RV *rv_temps_secondes(void) {
    return rv_int((long)time(NULL));
}

static RV *rv_hasard(void) {
    return rv_int(rand());
}

// ── Primitives binaires Rose ─────────────────────────────────────────

static RV *rv_caractere(RV *code) {
    // `caractere(n)` convertit un CODEPOINT Unicode en chaîne UTF-8
    // (1..4 octets). Tronquer à & 0xFF cassait « ÷ » (U+00F7, 215) en
    // octet 0xD7 isolé -> le lexeur de Pollen voyait un caractère invalide.
    unsigned long c = (unsigned long)rv_to_int(code);
    char buf[5];
    int n = 0;
    if (c <= 0x7F) {
        buf[n++] = (char)c;
    } else if (c <= 0x7FF) {
        buf[n++] = (char)(0xC0 | (c >> 6));
        buf[n++] = (char)(0x80 | (c & 0x3F));
    } else if (c <= 0xFFFF) {
        buf[n++] = (char)(0xE0 | (c >> 12));
        buf[n++] = (char)(0x80 | ((c >> 6) & 0x3F));
        buf[n++] = (char)(0x80 | (c & 0x3F));
    } else {
        buf[n++] = (char)(0xF0 | (c >> 18));
        buf[n++] = (char)(0x80 | ((c >> 12) & 0x3F));
        buf[n++] = (char)(0x80 | ((c >> 6) & 0x3F));
        buf[n++] = (char)(0x80 | (c & 0x3F));
    }
    return rv_str_n(buf, n);
}

static RV *rv_octet_brut(RV *v) {
    long b = rv_to_int(v) & 0xFF;
    char buf[1] = { (char)b };
    return rv_str_n(buf, 1);
}

static RV *rv_partie_entiere(RV *v) {
    if (v->tag == RV_STR) {
        // Pour les flottants en chaîne, extraire la partie entière
        double d = atof(v->u.s);
        return rv_int((long)d);
    }
    return rv_int(rv_to_int(v));
}

static RV *rv_u16le(RV *v) {
    long val = rv_to_int(v);
    char buf[2];
    buf[0] = (char)(val & 0xFF);
    buf[1] = (char)((val >> 8) & 0xFF);
    return rv_str_n(buf, 2);
}

static RV *rv_u32le(RV *v) {
    unsigned long val = (unsigned long)rv_to_int(v);
    char buf[4];
    buf[0] = (char)(val & 0xFF);
    buf[1] = (char)((val >> 8) & 0xFF);
    buf[2] = (char)((val >> 16) & 0xFF);
    buf[3] = (char)((val >> 24) & 0xFF);
    return rv_str_n(buf, 4);
}

static RV *rv_u64le(RV *v) {
    unsigned long val = (unsigned long)rv_to_int(v);
    char buf[8];
    for (int i = 0; i < 8; i++) {
        buf[i] = (char)((val >> (i * 8)) & 0xFF);
    }
    return rv_str_n(buf, 8);
}
'''


class CGenerator:
    def __init__(self, parser):
        self.parser = parser
        self.output = []
        self.temp_counter = 0
        # Cache pour optimiser c_name
        self._func_cnames = None

    def _get_func_cnames(self):
        if self._func_cnames is None:
            self._func_cnames = {self.c_name(f) for f in self.parser.functions}
        return self._func_cnames

    def gen(self, line, indent=0):
        self.output.append('    ' * indent + line)

    def new_temp(self):
        self.temp_counter += 1
        return f'tmp{self.temp_counter}'

    def c_name(self, name, is_var=False):
        n = name[1:] if name.startswith('$') else name
        libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char',
                          'u_short', 'u_int', 'execve', 'chmod'}
        c_keywords = {'case', 'default', 'break', 'continue', 'goto', 'switch',
                      'if', 'else', 'while', 'for', 'do', 'return', 'sizeof',
                      'int', 'char', 'long', 'short', 'float', 'double', 'void',
                      'struct', 'union', 'enum', 'typedef', 'static', 'extern',
                      'const', 'volatile', 'register', 'auto', 'signed', 'unsigned'}
        if n in libc_conflicts or n in c_keywords:
            return f'rose_{n}'
        if is_var and n in self._get_func_cnames():
            return f'rose_var_{n}'
        return n

    def gen_program(self):
        self.gen(RUNTIME_C)
        self.gen('')

        for name, func in self.parser.functions.items():
            params = [self.c_name(p, is_var=True) for p in func['params']]
            param_str = ', '.join(f'RV *{p}' for p in params) if params else 'void'
            self.gen(f'RV *{self.c_name(name)}({param_str});')
        self.gen('')

        global_names = set()
        for var in self.parser.global_vars:
            self.gen(f'RV *{self.c_name(var, is_var=True)};')
            global_names.add(self.c_name(var, is_var=True))
        if self.parser.global_vars:
            self.gen('')

        for name, func in self.parser.functions.items():
            self.gen_function(name, func)

        self.gen('int main(int argc, char **argv) {', 0)
        self.gen('    char _gc_sentinel;', 1)
        self.gen('    rv_gc_init(&_gc_sentinel);', 1)
        self.gen('    rv_init_args(argc, argv);', 1)
        for var in self.parser.global_vars:
            cn = self.c_name(var, is_var=True)
            self.gen(f'{cn} = rv_str("");', 1)
            self.gen(f'rv_gc_add_root(&{cn});', 1)
        # Exécuter TOUJOURS les instructions globales d'abord
        # (elles initialisent les tables/listes globales)
        if self.parser.global_stmts:
            main_vars = set()
            for stmt in self.parser.global_stmts:
                self.collect_vars(stmt, main_vars)
            declared = set(global_names)
            for var in sorted(main_vars):
                cn = self.c_name(var, is_var=True)
                if cn in declared:
                    continue
                declared.add(cn)
                self.gen(f'RV *{cn} = rv_str("");', 1)
                self.gen(f'rv_gc_add_root(&{cn});', 1)
            for stmt in self.parser.global_stmts:
                self.gen_statement(stmt, None, 1)
        # Puis appeler $principal si présent
        if '$principal' in self.parser.functions:
            self.gen('    principal();', 1)
        self.gen('    fflush(stdout);')
        self.gen('    return 0;')
        self.gen('}')

        return '\n'.join(self.output)

    def gen_function(self, name, func):
        c_name = self.c_name(name)
        params = [self.c_name(p, is_var=True) for p in func['params']]
        param_str = ', '.join(f'RV *{p}' for p in params) if params else 'void'
        self.gen(f'RV *{c_name}({param_str}) {{')

        local_vars = set()
        for stmt in func['body']:
            self.collect_vars(stmt, local_vars)
        # Rose 0.1.99 : une AFFECTATION (`$g = ...`) à une variable globale
        # depuis une fonction alloue un SLOT LOCAL qui ombre le global
        # (résolution read_var = local d'abord, CORR6b). Seules les mutations
        # EN PLACE (joindre/inserer/supprimer) touchent le global partagé.
        # Sans cette ombre, `$g5_next_tab = table()` dans g5_emit_bigmul
        # remettait à zéro le compteur d'étiquettes global -> doublons G5.
        shadowed = set()
        def collect_shadow(stmts):
            for st in stmts:
                k = st[0]
                if k == 'assign':
                    shadowed.add(st[1])
                elif k == 'tant_que' or k == 'si':
                    collect_shadow(st[2])
                    if k == 'si':
                        collect_shadow(st[3])
        collect_shadow(func['body'])
        # Exclure les variables globales de la déclaration locale
        # (sauf celles qui sont ombrées par une affectation locale)
        global_cnames = {self.c_name(v, is_var=True) for v in self.parser.global_vars}
        shadow_cnames = {self.c_name(v, is_var=True) for v in shadowed}
        declared = set(params)
        for var in sorted(local_vars):
            cn = self.c_name(var, is_var=True)
            if cn in declared or (cn in global_cnames and cn not in shadow_cnames):
                continue
            declared.add(cn)
            self.gen(f'RV *{cn} = rv_str("");', 1)

        for stmt in func['body']:
            self.gen_statement(stmt, func, 1)

        self.gen('    return rv_str("");', 1)
        self.gen('}')
        self.gen('')

    def collect_vars(self, stmt, vars_set):
        kind = stmt[0]
        if kind == 'assign':
            vars_set.add(stmt[1])
            self.collect_expr_vars(stmt[2], vars_set)
        elif kind == 'retour':
            self.collect_expr_vars(stmt[1], vars_set)
        elif kind == 'afficher':
            self.collect_expr_vars(stmt[1], vars_set)
        elif kind == 'tant_que':
            self.collect_expr_vars(stmt[1], vars_set)
            for s in stmt[2]:
                self.collect_vars(s, vars_set)
        elif kind == 'si':
            self.collect_expr_vars(stmt[1], vars_set)
            for s in stmt[2]:
                self.collect_vars(s, vars_set)
            for s in stmt[3]:
                self.collect_vars(s, vars_set)
        elif kind == 'pour':
            vars_set.add(stmt[1])
            self.collect_expr_vars(stmt[2], vars_set)
            self.collect_expr_vars(stmt[3], vars_set)
            for s in stmt[4]:
                self.collect_vars(s, vars_set)
        elif kind == 'expr':
            self.collect_expr_vars(stmt[1], vars_set)

    def collect_expr_vars(self, expr, vars_set):
        if expr is None:
            return
        kind = expr[0]
        if kind == 'var':
            if expr[1].startswith('$'):
                vars_set.add(expr[1])
        elif kind == 'binop':
            self.collect_expr_vars(expr[2], vars_set)
            self.collect_expr_vars(expr[3], vars_set)
        elif kind == 'non':
            self.collect_expr_vars(expr[1], vars_set)
        elif kind == 'index':
            if expr[1].startswith('$'):
                vars_set.add(expr[1])
            self.collect_expr_vars(expr[2], vars_set)
        elif kind == 'appel':
            for arg in expr[2]:
                self.collect_expr_vars(arg, vars_set)
        elif kind == 'liste':
            for elem in expr[1]:
                self.collect_expr_vars(elem, vars_set)

    def gen_statement(self, stmt, func, indent):
        kind = stmt[0]
        self.gen('rv_gc_maybe();', indent)
        if kind == 'retour':
            self.gen(f'return {self.gen_expr(stmt[1], func)};', indent)
        elif kind == 'afficher':
            expr_c = self.gen_expr(stmt[1], func)
            self.gen(f'rv_afficher({expr_c});', indent)
        elif kind == 'assign':
            var = self.c_name(stmt[1], is_var=True)
            expr_c = self.gen_expr(stmt[2], func)
            self.gen(f'{var} = {expr_c};', indent)
        elif kind == 'tant_que':
            cond = self.gen_expr(stmt[1], func)
            self.gen(f'while (rv_truth_fast({cond})) {{', indent)
            for s in stmt[2]:
                self.gen_statement(s, func, indent + 1)
            self.gen('}', indent)
        elif kind == 'pour':
            var = self.c_name(stmt[1], is_var=True)
            start = self.gen_expr(stmt[2], func)
            end = self.gen_expr(stmt[3], func)
            self.gen(f'for (RV *{var} = {start}; rv_to_int({var}) < rv_to_int({end}); {var} = rv_int(rv_to_int({var}) + 1)) {{', indent)
            for s in stmt[4]:
                self.gen_statement(s, func, indent + 1)
            self.gen('}', indent)
        elif kind == 'si':
            cond = self.gen_expr(stmt[1], func)
            self.gen(f'if (rv_truth_fast({cond})) {{', indent)
            for s in stmt[2]:
                self.gen_statement(s, func, indent + 1)
            if stmt[3]:
                self.gen('} else {', indent)
                for s in stmt[3]:
                    self.gen_statement(s, func, indent + 1)
            self.gen('}', indent)
        elif kind == 'expr':
            expr_c = self.gen_expr(stmt[1], func)
            self.gen(f'(void){expr_c};', indent)

    def gen_expr(self, expr, func):
        kind = expr[0]
        if kind == 'num':
            return f'rv_int({expr[1]})'
        elif kind == 'str':
            s = expr[1]
            s = s.replace('\\', '\\\\').replace('"', '\\"')
            s = s.replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t')
            return f'rv_str("{s}")'
        elif kind == 'var':
            return self.c_name(expr[1], is_var=True)
        elif kind == 'binop':
            op = expr[1]
            left = self.gen_expr(expr[2], func)
            right = self.gen_expr(expr[3], func)
            if op == '+':
                return f'rv_add({left}, {right})'
            elif op == '-':
                return f'rv_sub({left}, {right})'
            elif op == '*':
                return f'rv_mul({left}, {right})'
            elif op in ('/', '÷'):
                return f'rv_div({left}, {right})'
            elif op == '%':
                return f'rv_mod({left}, {right})'
            elif op == '^':
                return f'rv_pow({left}, {right})'
            elif op == '==':
                return f'rv_bool(rv_eq({left}, {right}))'
            elif op == '!=':
                return f'rv_bool(!rv_eq({left}, {right}))'
            elif op == '<':
                return f'rv_bool(rv_cmp({left}, {right}) < 0)'
            elif op == '>':
                return f'rv_bool(rv_cmp({left}, {right}) > 0)'
            elif op == '<=':
                return f'rv_bool(rv_cmp({left}, {right}) <= 0)'
            elif op == '>=':
                return f'rv_bool(rv_cmp({left}, {right}) >= 0)'
            elif op == 'et':
                # Si les deux côtés sont déjà des RV_BOOL (tag 4), on peut
                # faire le AND directement sur les valeurs entières sans
                # passer par rv_truth_fast qui fait un switch.
                return f'rv_bool(rv_truth_fast({left}) && rv_truth_fast({right}))'
            elif op == 'ou':
                return f'rv_bool(rv_truth_fast({left}) || rv_truth_fast({right}))'
            return left
        elif kind == 'non':
            operand = self.gen_expr(expr[1], func)
            return f'rv_bool(!rv_truth_fast({operand}))'
        elif kind == 'liste':
            temp = self.new_temp()
            self.gen(f'RV *{temp} = rv_list();', 0)
            for elem in expr[1]:
                elem_c = self.gen_expr(elem, func)
                self.gen(f'rvlist_append({temp}->u.lst, {elem_c});', 0)
            return temp
        elif kind == 'index':
            var = self.c_name(expr[1], is_var=True)
            idx = self.gen_expr(expr[2], func)
            return f'rv_index({var}, {idx})'
        elif kind == 'appel':
            name = expr[1]
            args = expr[2]
            arg_c = [self.gen_expr(a, func) for a in args]

            if name == 'longueur':
                return f'rv_longueur({arg_c[0] if arg_c else "NULL"})'
            elif name == 'joindre':
                return f'rv_joindre({arg_c[0]}, {arg_c[1]})'
            elif name == 'table':
                return 'rv_table()'
            elif name == 'inserer':
                return f'rv_inserer({arg_c[0]}, {arg_c[1]}, {arg_c[2]})'
            elif name == 'cle_existe':
                return f'rv_cle_existe({arg_c[0]}, {arg_c[1]})'
            elif name == 'supprimer':
                return f'rv_supprimer({arg_c[0]}, {arg_c[1]})'
            elif name == 'sous_chaine':
                return f'rv_sous_chaine({arg_c[0]}, {arg_c[1]}, {arg_c[2]})'
            elif name == 'ordre':
                return f'rv_ordre({arg_c[0]})'
            elif name == 'chaine':
                return f'rv_chaine({arg_c[0]})'
            elif name == 'entier':
                return f'rv_entier({arg_c[0]})'
            elif name == 'afficher':
                self.gen(f'rv_afficher({arg_c[0]});', 0)
                return 'rv_str("")'
            elif name == 'nb_arguments':
                return 'rv_nb_arguments()'
            elif name == 'argument':
                return f'rv_argument({arg_c[0]})'
            elif name == 'ecrire_bytes':
                return f'rv_ecrire_bytes({arg_c[0]}, {arg_c[1]})'
            elif name == 'lire_texte':
                return f'rv_lire_texte({arg_c[0]})'
            elif name == 'quitter':
                return f'rv_quitter({arg_c[0]})'
            elif name == 'temps_secondes':
                return 'rv_temps_secondes()'
            elif name == 'hasard':
                return 'rv_hasard()'
            elif name == 'caractere':
                return f'rv_caractere({arg_c[0]})'
            elif name == 'octet_brut':
                return f'rv_octet_brut({arg_c[0]})'
            elif name == 'partie_entiere':
                return f'rv_partie_entiere({arg_c[0]})'
            elif name == 'u16le':
                return f'rv_u16le({arg_c[0]})'
            elif name == 'u32le':
                return f'rv_u32le({arg_c[0]})'
            elif name == 'u64le':
                return f'rv_u64le({arg_c[0]})'

            c_name = self.c_name(name)
            if c_name not in self._get_func_cnames():
                return 'rv_str("")'
            params = ', '.join(arg_c) if arg_c else ''
            return f'{c_name}({params})'
        return 'rv_str("")'


def main():
    if len(sys.argv) != 3:
        print('Usage: rose2c_v2.py entree.rose sortie.c')
        sys.exit(1)
    with open(sys.argv[1], 'r', encoding='utf-8') as f:
        source = f.read()
    tokens = lex(source)
    parser = Parser(tokens)
    parser.parse_program()
    print(f'Fonctions parsées: {len(parser.functions)}')
    print(f'Instructions globales: {len(parser.global_stmts)}')
    gen = CGenerator(parser)
    c_code = gen.gen_program()
    with open(sys.argv[2], 'w', encoding='utf-8') as f:
        f.write(c_code)
    print(f'C produit: {sys.argv[2]} ({len(c_code)} octets)')


if __name__ == '__main__':
    main()
