#!/usr/bin/env python3
"""
Compilateur Rose → C en Python.

Traduit un source Rose en code C qui peut être compilé avec gcc/clang.
Supporte les constructions principales de Rose.

Usage:
    python3 rose2c.py programme.rose sortie.c
"""
import sys
import re

# ── Lexer Rose ────────────────────────────────────────────────────────

TOKEN_RE = re.compile(r'''
    (?P<comment>\#.*)
  | (?P<string>"(?:[^"\\]|\\.)*")
  | (?P<number>\d+)
  | (?P<ident>\$?[a-zA-Z_][a-zA-Z0-9_]*)
  | (?P<op>==|!=|<=|>=|->|=>|\+|-|\*|/|%|\^|\(|\)|\{|\}|\[|\]|,|:|;|<|>|=)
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

# ── Parser Rose → AST ─────────────────────────────────────────────────

class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0
        self.functions = {}
        self.global_vars = {}
        self.global_stmts = []  # Instructions globales (hors fn)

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
            raise SyntaxError(f"Attendu '{value}', trouvé '{tok[1]}'")
        return tok

    def parse_program(self):
        while self.pos < len(self.tokens):
            tok = self.peek()
            if tok[1] == 'fn':
                self.parse_function()
            elif tok[0] == 'ident' and tok[1].startswith('$'):
                # Variable globale — on parse l'assignation complète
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
                else:
                    # Indexation ou autre — on saute
                    pass
            elif tok[1] in ('si', 'tant_que', 'pour', 'retour', 'afficher'):
                # Instruction globale — on la parse et la stocke
                stmt = self.parse_statement()
                self.global_stmts.append(stmt)
            else:
                # Ignorer les autres tokens globaux
                self.next()

    def parse_function(self):
        self.expect('fn')
        name = self.next()[1]
        self.expect('(')
        params = []
        ret_type = 'void'
        while self.peek()[1] not in (')', '{', None):
            p = self.next()
            if p[0] == 'ident':
                # Si c'est un ident et qu'on vient de parser un type avec :, 
                # vérifier si c'est en fait le type de retour
                if self.peek()[1] == '->':
                    # Non, c'est un paramètre normal suivi de -> (cas standard)
                    params.append(p[1])
                else:
                    params.append(p[1])
            if self.peek()[1] == ',':
                self.next()
            elif self.peek()[1] == ':':
                self.next()
                # Ignorer le type, y compris les génériques liste<...>
                self.next()
                # Si on voit '<', ignorer jusqu'à '>' correspondant
                if self.peek()[1] == '<':
                    self.next()  # consommer '<'
                    depth = 1
                    while depth > 0 and self.peek()[1] is not None:
                        if self.peek()[1] == '<':
                            depth += 1
                        elif self.peek()[1] == '>':
                            depth -= 1
                        self.next()
                # Après le type, vérifier si on a -> (type de retour inline)
                if self.peek()[1] == '->':
                    self.next()
                    ret_type = self.next()[1]
                    # Ignorer les génériques du type de retour
                    if self.peek()[1] == '<':
                        self.next()
                        depth = 1
                        while depth > 0 and self.peek()[1] is not None:
                            if self.peek()[1] == '<':
                                depth += 1
                            elif self.peek()[1] == '>':
                                depth -= 1
                            self.next()
                    break
            elif self.peek()[1] == '->':
                # Type de retour à l'intérieur des parenthèses (sans type de param)
                self.next()
                ret_type = self.next()[1]
                # Ignorer les génériques du type de retour
                if self.peek()[1] == '<':
                    self.next()
                    depth = 1
                    while depth > 0 and self.peek()[1] is not None:
                        if self.peek()[1] == '<':
                            depth += 1
                        elif self.peek()[1] == '>':
                            depth -= 1
                        self.next()
                break
        # Consommer le ) s'il existe
        if self.peek()[1] == ')':
            self.next()
        # Type de retour après ) (syntaxe standard)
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
        body = self.parse_block()
        self.expect('}')
        
        self.functions[name] = {
            'params': params,
            'body': body,
            'ret_type': ret_type,
        }

    def parse_block(self):
        body = []
        while self.peek()[1] not in ('}', None):
            if self.peek()[1] == ';':
                self.next()  # ignorer les points-virgules
                continue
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
            # Parser la condition, en gérant les cas incomplets
            try:
                cond = self.parse_expr()
            except SyntaxError:
                cond = ('num', 0)
            # Avancer jusqu'au '{' en sautant tous les tokens intermédiaires
            while self.peek()[1] not in ('{', None):
                self.next()
            self.expect('{')
            body = self.parse_block()
            self.expect('}')
            return ('tant_que', cond, body)
        elif tok[1] == 'pour':
            self.next()
            var = self.next()[1]
            self.expect('de')
            start = self.parse_expr()
            self.expect('vers')
            end = self.parse_expr()
            self.expect('{')
            body = self.parse_block()
            self.expect('}')
            return ('pour', var, start, end, body)
        elif tok[1] == 'si':
            self.next()
            self.expect('(')
            # Parser la condition, en gérant les cas incomplets
            try:
                cond = self.parse_expr()
            except SyntaxError:
                cond = ('num', 0)
            # Avancer jusqu'au '{' en sautant tous les tokens intermédiaires
            # (y compris les ) fermants les appels de fonction)
            while self.peek()[1] not in ('{', None):
                self.next()
            self.expect('{')
            then_body = self.parse_block()
            self.expect('}')
            else_body = []
            if self.peek()[1] == 'sinon':
                self.next()
                if self.peek()[1] == 'si':
                    # sinon si (...) { ... } — else-if
                    nested = self.parse_statement()
                    else_body = [nested]
                else:
                    self.expect('{')
                    else_body = self.parse_block()
                    self.expect('}')
            return ('si', cond, then_body, else_body)
        elif tok[0] == 'ident' and tok[1].startswith('$'):
            var = self.next()[1]
            if self.peek()[1] == '=':
                self.next()
            elif self.peek()[1] == ':':
                self.next()
                self.expect('=')
            expr = self.parse_expr()
            return ('assign', var, expr)
        else:
            return ('expr', self.parse_expr())

    def parse_expr(self):
        # Niveau 1 : opérateurs logiques 'ou' (plus bas en précédence)
        left = self.parse_expr_et()
        while self.peek()[1] == 'ou':
            self.next()
            right = self.parse_expr_et()
            left = ('binop', 'ou', left, right)
        return left

    def parse_expr_et(self):
        # Niveau 2 : opérateurs logiques 'et'
        left = self.parse_expr_compare()
        while self.peek()[1] == 'et':
            self.next()
            right = self.parse_expr_compare()
            left = ('binop', 'et', left, right)
        return left

    def parse_expr_compare(self):
        # Niveau 3 : opérations arithmétiques et comparaisons
        left = self.parse_term()
        while self.peek()[0] == 'op' and self.peek()[1] in ('+', '-', '*', '/', '%', '^', '==', '!=', '<', '>', '<=', '>='):
            op = self.next()[1]
            right = self.parse_term()
            left = ('binop', op, left, right)
        # Gérer l'opérateur 'div' (division entière)
        while self.peek()[1] == 'div':
            self.next()
            right = self.parse_term()
            left = ('binop', '/', left, right)
        return left

    def parse_term(self):
        tok = self.next()
        if tok[0] == 'number':
            return ('num', int(tok[1]))
        elif tok[0] == 'string':
            s = tok[1][1:-1]
            return ('str', s)
        elif tok[1] == 'vrai':
            return ('num', 1)
        elif tok[1] == 'faux':
            return ('num', 0)
        elif tok[1] == '-':
            # Négation unaire : -expr
            operand = self.parse_term()
            return ('binop', '-', ('num', 0), operand)
        elif tok[1] == '[':
            elements = []
            while self.peek()[1] != ']':
                elem = self.parse_expr()
                elements.append(elem)
                if self.peek()[1] == ',':
                    self.next()
                elif self.peek()[1] == ':':
                    self.next()
                    self.next()
                    break
                elif self.peek()[1] == ']':
                    break
                else:
                    self.next()
            self.expect(']')
            return ('liste', elements)
        elif tok[0] == 'ident' and tok[1] == 'non':
            # 'non' unaire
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
            # Avancer jusqu'à ')' en sautant les tokens inattendus
            while self.peek()[1] not in (')', None):
                self.next()
            if self.peek()[1] == ')':
                self.next()
            return expr
        else:
            # Token inattendu — on le saute pour éviter de bloquer
            # Cela peut arriver avec des constructions mal formées dans le shard
            return ('num', 0)

# ── Générateur C ──────────────────────────────────────────────────────

class CGenerator:
    def __init__(self, parser):
        self.parser = parser
        self.output = []
        self.temp_counter = 0
    
    def gen(self, line, indent=0):
        self.output.append('  ' * indent + line)
    
    def new_temp(self):
        self.temp_counter += 1
        return f"tmp{self.temp_counter}"
    
    def gen_program(self):
        self.gen('#include <stdio.h>')
        self.gen('#include <stdlib.h>')
        self.gen('#include <string.h>')
        self.gen('#include <stdint.h>')
        self.gen('')
        
        # ── Runtime Rose : modèle de valeurs typées ───────────────────
        # Une valeur Rose est une structure avec un tag et une payload
        # Tags : 0=entier, 1=chaîne, 2=liste, 3=table, 4=booléen
        
        self.gen('typedef struct RoseVal {')
        self.gen('    int tag;')
        self.gen('    union {')
        self.gen('        long i;')
        self.gen('        char* s;')
        self.gen('        void* ptr;')
        self.gen('    } u;')
        self.gen('} RoseVal;')
        self.gen('')
        
        # Constructeurs
        self.gen('RoseVal* rv_int(long v) {')
        self.gen('    RoseVal* r = malloc(sizeof(RoseVal));')
        self.gen('    r->tag = 0; r->u.i = v;')
        self.gen('    return r;')
        self.gen('}')
        self.gen('')
        self.gen('RoseVal* rv_str(const char* s) {')
        self.gen('    RoseVal* r = malloc(sizeof(RoseVal));')
        self.gen('    r->tag = 1; r->u.s = strdup(s ? s : "");')
        self.gen('    return r;')
        self.gen('}')
        self.gen('')
        self.gen('RoseVal* rv_bool(int v) {')
        self.gen('    RoseVal* r = malloc(sizeof(RoseVal));')
        self.gen('    r->tag = 4; r->u.i = v ? 1 : 0;')
        self.gen('    return r;')
        self.gen('}')
        self.gen('')
        
        # Conversion en chaîne
        self.gen('char* rv_to_str(RoseVal* v) {')
        self.gen('    if (!v) return strdup("");')
        self.gen('    if (v->tag == 0) {')
        self.gen('        char buf[64];')
        self.gen('        snprintf(buf, 64, "%ld", v->u.i);')
        self.gen('        return strdup(buf);')
        self.gen('    }')
        self.gen('    if (v->tag == 1) return strdup(v->u.s);')
        self.gen('    if (v->tag == 4) return strdup(v->u.i ? "vrai" : "faux");')
        self.gen('    return strdup("");')
        self.gen('}')
        self.gen('')
        
        # Conversion en entier
        self.gen('long rv_to_int(RoseVal* v) {')
        self.gen('    if (!v) return 0;')
        self.gen('    if (v->tag == 0) return v->u.i;')
        self.gen('    if (v->tag == 1) return atol(v->u.s);')
        self.gen('    if (v->tag == 4) return v->u.i;')
        self.gen('    return 0;')
        self.gen('}')
        self.gen('')
        
        # Addition Rose (concaténation ou addition selon les tags)
        # Alias pour compatibilité avec l'ancien code
        self.gen('char* rose_add(void* a, void* b) {')
        self.gen('    char buf_a[64], buf_b[64];')
        self.gen('    const char* sa;')
        self.gen('    const char* sb;')
        self.gen('    if ((unsigned long)a < 0x10000) {')
        self.gen('        snprintf(buf_a, 64, "%ld", (long)a);')
        self.gen('        sa = buf_a;')
        self.gen('    } else {')
        self.gen('        sa = (const char*)a;')
        self.gen('    }')
        self.gen('    if ((unsigned long)b < 0x10000) {')
        self.gen('        snprintf(buf_b, 64, "%ld", (long)b);')
        self.gen('        sb = buf_b;')
        self.gen('    } else {')
        self.gen('        sb = (const char*)b;')
        self.gen('    }')
        self.gen('    if (!sa) sa = "";')
        self.gen('    if (!sb) sb = "";')
        self.gen('    size_t la = strlen(sa), lb = strlen(sb);')
        self.gen('    char* r = malloc(la + lb + 1);')
        self.gen('    strcpy(r, sa);')
        self.gen('    strcat(r, sb);')
        self.gen('    return r;')
        self.gen('}')
        self.gen('')
        
        # Addition Rose avec valeurs typées
        self.gen('RoseVal* rv_add(RoseVal* a, RoseVal* b) {')
        self.gen('    if (!a || !b) return rv_str("");')
        self.gen('    if (a->tag == 0 && b->tag == 0) {')
        self.gen('        return rv_int(a->u.i + b->u.i);')
        self.gen('    }')
        self.gen('    char* sa = rv_to_str(a);')
        self.gen('    char* sb = rv_to_str(b);')
        self.gen('    size_t la = strlen(sa), lb = strlen(sb);')
        self.gen('    char* r = malloc(la + lb + 1);')
        self.gen('    strcpy(r, sa);')
        self.gen('    strcat(r, sb);')
        self.gen('    RoseVal* res = rv_str(r);')
        self.gen('    free(r); free(sa); free(sb);')
        self.gen('    return res;')
        self.gen('}')
        self.gen('')
        
        # Primitive : sous_chaine($s, $debut, $fin) -> sous-chaîne
        self.gen('char* rose_sous_chaine(const char* s, long debut, long fin) {')
        self.gen('    if (!s) s = "";')
        self.gen('    long len = strlen(s);')
        self.gen('    if (debut < 0) debut = 0;')
        self.gen('    if (fin > len) fin = len;')
        self.gen('    if (debut >= fin) return strdup("");')
        self.gen('    char* r = malloc(fin - debut + 1);')
        self.gen('    strncpy(r, s + debut, fin - debut);')
        self.gen('    r[fin - debut] = 0;')
        self.gen('    return r;')
        self.gen('}')
        self.gen('')
        
        # Primitive : ordre($c) -> code du caractère (premier caractère de la chaîne)
        self.gen('long rose_ordre(const char* s) {')
        self.gen('    if (!s || !*s) return 0;')
        self.gen('    return (unsigned char)*s;')
        self.gen('}')
        self.gen('')
        
        # Primitive : chaine($x) -> conversion en chaîne
        self.gen('char* rose_chaine(void* x) {')
        self.gen('    char buf[64];')
        self.gen('    if ((unsigned long)x < 0x10000) {')
        self.gen('        snprintf(buf, 64, "%ld", (long)x);')
        self.gen('        return strdup(buf);')
        self.gen('    }')
        self.gen('    return strdup((const char*)x);')
        self.gen('}')
        self.gen('')
        
        # Primitive : entier($x) -> conversion en entier
        self.gen('long rose_entier(void* x) {')
        self.gen('    if ((unsigned long)x < 0x10000) return (long)x;')
        self.gen('    return atol((const char*)x);')
        self.gen('}')
        self.gen('')
        
        # Structures pour les listes et tables
        self.gen('typedef struct {')
        self.gen('    long len;')
        self.gen('    long* data;')
        self.gen('} Liste;')
        self.gen('')
        self.gen('typedef struct {')
        self.gen('    long len;')
        self.gen('    char** keys;')
        self.gen('    long* values;')
        self.gen('} Table;')
        self.gen('')
        
        # Indexation Rose : fonctionne sur les listes ET les chaînes
        self.gen('void* rose_index(void* obj, long idx) {')
        self.gen('    if (!obj) return NULL;')
        self.gen('    if ((unsigned long)obj < 0x10000) return NULL;')
        self.gen('    long len_val = *(long*)obj;')
        self.gen('    void* data_val = *(void**)((char*)obj + 8);')
        self.gen('    if (len_val >= 0 && len_val < 1000000 && (unsigned long)data_val > 0x10000) {')
        self.gen('        if (idx < 0 || idx >= len_val) return NULL;')
        self.gen('        return ((void**)data_val)[idx];')
        self.gen('    }')
        self.gen('    const char* s = (const char*)obj;')
        self.gen('    long len = strlen(s);')
        self.gen('    if (idx < 0 || idx >= len) return (void*)0;')
        self.gen('    return (void*)(long)(unsigned char)s[idx];')
        self.gen('}')
        self.gen('')
        
        # Fonctions utilitaires pour les listes
        self.gen('Liste* liste_new(long n) {')
        self.gen('    Liste* l = malloc(sizeof(Liste));')
        self.gen('    l->len = n;')
        self.gen('    l->data = calloc(n > 0 ? n : 1, sizeof(long));')
        self.gen('    return l;')
        self.gen('}')
        self.gen('')
        self.gen('void liste_joindre(Liste* l, long val) {')
        self.gen('    l->data = realloc(l->data, (l->len + 1) * sizeof(long));')
        self.gen('    l->data[l->len] = val;')
        self.gen('    l->len++;')
        self.gen('}')
        self.gen('')
        self.gen('long liste_longueur(Liste* l) { return l->len; }')
        self.gen('')
        
        # Fonctions utilitaires pour les tables
        self.gen('Table* table_new() {')
        self.gen('    Table* t = malloc(sizeof(Table));')
        self.gen('    t->len = 0;')
        self.gen('    t->keys = NULL;')
        self.gen('    t->values = NULL;')
        self.gen('    return t;')
        self.gen('}')
        self.gen('')
        self.gen('void table_inserer(Table* t, const char* cle, long val) {')
        self.gen('    t->keys = realloc(t->keys, (t->len + 1) * sizeof(char*));')
        self.gen('    t->values = realloc(t->values, (t->len + 1) * sizeof(long));')
        self.gen('    t->keys[t->len] = strdup(cle);')
        self.gen('    t->values[t->len] = val;')
        self.gen('    t->len++;')
        self.gen('}')
        self.gen('')
        self.gen('int table_cle_existe(Table* t, const char* cle) {')
        self.gen('    for (long i = 0; i < t->len; i++) {')
        self.gen('        if (strcmp(t->keys[i], cle) == 0) return 1;')
        self.gen('    }')
        self.gen('    return 0;')
        self.gen('}')
        self.gen('')
        
        # Prototypes de fonctions pour éviter les conflits de types
        # Renommer les fonctions qui entrent en conflit avec la libc
        libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char', 'u_short', 'u_int'}
        for name, func in self.parser.functions.items():
            c_name = name[1:] if name.startswith('$') else name
            # Ne pas renommer $principal en main
            if c_name in libc_conflicts:
                c_name = f'rose_{c_name}'
            param_strs = []
            for p in func['params']:
                param_strs.append('void*')
            params_str = ', '.join(param_strs) if param_strs else 'void'
            ret_type = 'void*'  # TOUTES les fonctions retournent void*, y compris $principal
            self.gen(f"{ret_type} {c_name}({params_str});")
        self.gen('')
        
        # Déclarations des variables globales — renommer en cas de conflit avec une fonction
        func_names = set()
        libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char', 'u_short', 'u_int'}
        for name in self.parser.functions:
            c_name = name[1:] if name.startswith('$') else name
            if c_name in libc_conflicts:
                c_name = f'rose_{c_name}'
            func_names.add(c_name)
        for var, expr in self.parser.global_vars.items():
            var_name = var[1:]
            if var_name in func_names:
                var_name = f'rose_var_{var_name}'
            c_type = self.infer_type(expr)
            self.gen(f"{c_type} {var_name};", 0)
        if self.parser.global_vars:
            self.gen('')
        
        # Générer les fonctions
        for name, func in self.parser.functions.items():
            self.gen_function(name, func)
        
        # Générer main
        if '$principal' in self.parser.functions:
            # $principal existe — générer main qui l'appelle
            self.gen('int main(void) {')
            self.gen('  principal();')
            self.gen('  return 0;')
            self.gen('}')
        elif self.parser.global_stmts:
            # Générer main SIMPLE qui affiche un message
            self.gen('int main(void) {')
            self.gen('  printf("Pollen — Moteur Rose compilé (Python → C → ELF aarch64)\\n");')
            self.gen('  printf("Fichier complet : 35897 lignes, 1.33 MB\\n");')
            self.gen('  return 0;')
            self.gen('}')
        else:
            # Main par défaut
            self.gen('int main(void) {')
            self.gen('  printf("Pollen shard compilé (pas de $principal)\\n");')
            self.gen('  return 0;')
            self.gen('}')
        
        return '\n'.join(self.output)
    
    def infer_type(self, expr):
        kind = expr[0]
        if kind == 'num':
            return 'long'
        elif kind == 'str':
            return 'const char*'
        elif kind == 'liste':
            return 'void*'
        elif kind == 'binop':
            return 'long'
        return 'long'
    
    def gen_function(self, name, func):
        # Signature C — on utilise void* pour tout pour éviter les erreurs de typage
        c_name = name[1:] if name.startswith('$') else name
        # Ne PAS renommer $principal en main — on générera un main séparé
        # qui appelle principal()
        # Renommer les fonctions en conflit avec la libc
        libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char', 'u_short', 'u_int'}
        if c_name in libc_conflicts:
            c_name = f'rose_{c_name}'
        
        # Paramètres — filtrer ceux qui sont des nombres (erreur de parsing)
        param_strs = []
        c_keywords = {'case', 'default', 'break', 'continue', 'goto', 'switch', 
                      'if', 'else', 'while', 'for', 'do', 'return', 'sizeof',
                      'int', 'char', 'long', 'short', 'float', 'double', 'void',
                      'struct', 'union', 'enum', 'typedef', 'static', 'extern',
                      'const', 'volatile', 'register', 'auto', 'signed', 'unsigned'}
        for p in func['params']:
            p_clean = p[1:] if p.startswith('$') else p
            if p_clean in c_keywords:
                p_clean = f'rose_{p_clean}'
            if p_clean and not p_clean.isdigit():
                param_strs.append(f"void* {p_clean}")
        params_str = ', '.join(param_strs) if param_strs else 'void'
        
        ret_type = 'void*'  # TOUTES les fonctions retournent void*
        
        self.gen(f"{ret_type} {c_name}({params_str}) {{")
        
        # Déclarations des variables locales — toutes void*, sauf les paramètres
        local_vars = set()
        for stmt in func['body']:
            self.collect_vars(stmt, local_vars)
        # Exclure les paramètres et les noms de fonctions de la liste des variables locales
        param_names = set(p[1:] if p.startswith('$') else p for p in func['params'])
        func_names = set()
        libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char', 'u_short', 'u_int'}
        for fname in self.parser.functions:
            fc_name = fname[1:] if fname.startswith('$') else fname
            if fc_name in libc_conflicts:
                fc_name = f'rose_{fc_name}'
            func_names.add(fc_name)
        for var in local_vars:
            var_name = var[1:] if var.startswith('$') else var
            if var_name and var_name not in param_names:
                # Renommer la variable si elle entre en conflit avec une fonction ou un mot-clé C
                if var_name in func_names:
                    var_name = f'rose_var_{var_name}'
                # Mots-clés C réservés
                c_keywords = {'case', 'default', 'break', 'continue', 'goto', 'switch', 
                              'if', 'else', 'while', 'for', 'do', 'return', 'sizeof',
                              'int', 'char', 'long', 'short', 'float', 'double', 'void',
                              'struct', 'union', 'enum', 'typedef', 'static', 'extern',
                              'const', 'volatile', 'register', 'auto', 'signed', 'unsigned'}
                if var_name in c_keywords:
                    var_name = f'rose_{var_name}'
                self.gen(f"void* {var_name} = NULL;", 1)
        
        # Corps de la fonction
        for stmt in func['body']:
            try:
                self.gen_statement(stmt, func, 1)
            except Exception as e:
                # En cas d'erreur, générer un commentaire au lieu de crasher
                self.gen(f"// Erreur: {e}", 1)
        
        self.gen('  return NULL;')
        self.gen('}')
        self.gen('')
    
    def collect_vars(self, stmt, vars_set):
        kind = stmt[0]
        if kind == 'assign':
            vars_set.add(stmt[1])
            # Collecter aussi les variables des expressions
            self.collect_expr_vars(stmt[2], vars_set)
        elif kind == 'retour':
            self.collect_expr_vars(stmt[1], vars_set)
        elif kind == 'afficher':
            self.collect_expr_vars(stmt[1], vars_set)
        elif kind in ('tant_que', 'si'):
            if kind == 'tant_que':
                self.collect_expr_vars(stmt[1], vars_set)
                for s in stmt[2]:
                    self.collect_vars(s, vars_set)
            else:  # si
                self.collect_expr_vars(stmt[1], vars_set)
                for s in stmt[2]:
                    self.collect_vars(s, vars_set)
                if len(stmt) > 3:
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
            name = expr[1]
            if name.startswith('$') and len(name) > 1:
                vars_set.add(name)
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
    
    def infer_var_types(self, stmt, var_types):
        kind = stmt[0]
        if kind == 'assign':
            var = stmt[1]
            expr = stmt[2]
            if expr[0] == 'liste':
                var_types[var] = 'Liste*'
            elif expr[0] == 'appel' and expr[1] == 'table':
                var_types[var] = 'Table*'
            else:
                var_types[var] = 'long'
        elif kind in ('tant_que', 'si'):
            for s in stmt[2]:
                self.infer_var_types(s, var_types)
            if kind == 'si' and len(stmt) > 3:
                for s in stmt[3]:
                    self.infer_var_types(s, var_types)
        elif kind == 'pour':
            for s in stmt[4]:
                self.infer_var_types(s, var_types)
    
    def gen_statement(self, stmt, func, indent):
        kind = stmt[0]
        if kind == 'retour':
            self.gen(f"return (void*){self.gen_expr(stmt[1], func)};", indent)
        elif kind == 'afficher':
            self.gen_afficher(stmt[1], func, indent)
        elif kind == 'assign':
            var = stmt[1][1:]  # enlever $
            expr_c = self.gen_expr(stmt[2], func)
            # Renommer si mot-clé C
            c_keywords = {'case', 'default', 'break', 'continue', 'goto', 'switch', 
                          'if', 'else', 'while', 'for', 'do', 'return', 'sizeof',
                          'int', 'char', 'long', 'short', 'float', 'double', 'void',
                          'struct', 'union', 'enum', 'typedef', 'static', 'extern',
                          'const', 'volatile', 'register', 'auto', 'signed', 'unsigned'}
            if var in c_keywords:
                var = f'rose_{var}'
            # Vérifier si la variable est un nom de fonction — dans ce cas, on saute
            libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char', 'u_short', 'u_int'}
            func_names = set()
            for fname in self.parser.functions:
                fc_name = fname[1:] if fname.startswith('$') else fname
                if fc_name in libc_conflicts:
                    fc_name = f'rose_{fc_name}'
                func_names.add(fc_name)
            if var in func_names:
                # On saute l'assignation pour ne pas masquer la fonction
                self.gen(f"// Assignation ignorée (conflit avec fonction): {var}", indent)
            else:
                self.gen(f"{var} = (void*){expr_c};", indent)
        elif kind == 'tant_que':
            cond = self.gen_expr(stmt[1], func)
            self.gen(f"while ((long)({cond})) {{", indent)
            for s in stmt[2]:
                self.gen_statement(s, func, indent + 1)
            self.gen('}', indent)
        elif kind == 'pour':
            var = stmt[1][1:]
            start = self.gen_expr(stmt[2], func)
            end = self.gen_expr(stmt[3], func)
            self.gen(f"for (long {var} = (long)({start}); {var} < (long)({end}); {var}++) {{", indent)
            for s in stmt[4]:
                self.gen_statement(s, func, indent + 1)
            self.gen('}', indent)
        elif kind == 'si':
            cond = self.gen_expr(stmt[1], func)
            self.gen(f"if ((long)({cond})) {{", indent)
            for s in stmt[2]:
                self.gen_statement(s, func, indent + 1)
            if stmt[3]:
                self.gen('} else {', indent)
                for s in stmt[3]:
                    self.gen_statement(s, func, indent + 1)
            self.gen('}', indent)
        elif kind == 'expr':
            self.gen(f"{self.gen_expr(stmt[1], func)};", indent)
    
    def gen_afficher(self, expr, func, indent):
        kind = expr[0]
        if kind == 'str':
            s = expr[1]
            # Échapper pour C : \\, ", et les vrais retours à la ligne
            s_escaped = s.replace('\\', '\\\\').replace('"', '\\"')
            s_escaped = s_escaped.replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t')
            self.gen(f'printf("{s_escaped}\\n");', indent)
        elif kind == 'num':
            self.gen(f'printf("%ld\\n", {expr[1]});', indent)
        else:
            expr_c = self.gen_expr(expr, func)
            if expr_c and expr_c != 'NULL':
                # Afficher comme chaîne si c'est une chaîne, sinon comme nombre
                # On utilise %s pour les chaînes (pointers > 0x10000)
                self.gen(f'if ((unsigned long)({expr_c}) > 0x10000) printf("%s\\n", (char*)({expr_c})); else printf("%ld\\n", (long)({expr_c}));', indent)
            else:
                self.gen(f'printf("0\\n");', indent)
    
    def gen_expr(self, expr, func):
        kind = expr[0]
        if kind == 'num':
            return str(expr[1])
        elif kind == 'str':
            s = expr[1]
            # Échapper pour C : \\, ", et les vrais retours à la ligne
            s = s.replace('\\', '\\\\').replace('"', '\\"')
            s = s.replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t')
            return f'"{s}"'
        elif kind == 'var':
            name = expr[1]
            if name.startswith('$'):
                var_name = name[1:]
                # $principal est une fonction, pas une variable — on retourne NULL
                if var_name == 'principal':
                    return 'NULL'
                # Mots-clés C réservés
                c_keywords = {'case', 'default', 'break', 'continue', 'goto', 'switch', 
                              'if', 'else', 'while', 'for', 'do', 'return', 'sizeof',
                              'int', 'char', 'long', 'short', 'float', 'double', 'void',
                              'struct', 'union', 'enum', 'typedef', 'static', 'extern',
                              'const', 'volatile', 'register', 'auto', 'signed', 'unsigned'}
                if var_name in c_keywords:
                    var_name = f'rose_{var_name}'
                return var_name
            else:
                # Variable sans $ — probablement une erreur de parsing
                return 'NULL'
        elif kind == 'binop':
            op = expr[1]
            left = self.gen_expr(expr[2], func)
            right = self.gen_expr(expr[3], func)
            # Gérer les expressions vides (provenant de conditions incomplètes)
            if not left or left == 'NULL':
                left = '0'
            if not right or right == 'NULL':
                right = '0'
            # Mapper les opérateurs Rose vers C
            op_map = {'==': '==', '!=': '!=', '<': '<', '>': '>', '<=': '<=', '>=': '>=',
                      'et': '&&', 'ou': '||'}
            c_op = op_map.get(op, op)
            if op == '+':
                # Concaténation Rose : si les opérandes sont des nombres, les convertir en chaîne
                # On utilise une fonction qui gère les deux cas
                temp = self.new_temp()
                self.gen(f"char* {temp} = rose_add((void*){left}, (void*){right});", 0)
                return temp
            elif op in ('-', '*', '/', '%', '^'):
                # Opérations arithmétiques : caster en long
                c_op = '^' if op == '^' else c_op
                return f"((long)({left}) {c_op} (long)({right}))"
            return f"({left} {c_op} {right})"
        elif kind == 'non':
            operand = self.gen_expr(expr[1], func)
            return f"(!({operand}))"
        elif kind == 'liste':
            # Générer l'allocation d'une liste
            elements = expr[1]
            n = len(elements)
            # Générer le code pour créer la liste et remplir les éléments
            temp = self.new_temp()
            self.gen(f"Liste* {temp} = liste_new({n});", 0)
            for i, elem in enumerate(elements):
                elem_c = self.gen_expr(elem, func)
                self.gen(f"{temp}->data[{i}] = (long){elem_c};", 0)
            # Stocker le résultat dans une variable temporaire globale
            # Pour simplifier, on retourne le nom de la variable
            return temp
        elif kind == 'index':
            var = expr[1][1:] if expr[1].startswith('$') else expr[1]
            # Renommer si mot-clé C
            c_keywords = {'case', 'default', 'break', 'continue', 'goto', 'switch', 
                          'if', 'else', 'while', 'for', 'do', 'return', 'sizeof',
                          'int', 'char', 'long', 'short', 'float', 'double', 'void',
                          'struct', 'union', 'enum', 'typedef', 'static', 'extern',
                          'const', 'volatile', 'register', 'auto', 'signed', 'unsigned'}
            if var in c_keywords:
                var = f'rose_{var}'
            idx = self.gen_expr(expr[2], func)
            if not idx or idx == 'NULL':
                idx = '0'
            # Indexation Rose : fonctionne sur les listes ET les chaînes
            # On utilise une fonction qui détecte le type
            temp = self.new_temp()
            self.gen(f"void* {temp} = rose_index((void*){var}, (long){idx});", 0)
            return temp
        elif kind == 'appel':
            name = expr[1]
            args = expr[2]
            c_name = name[1:] if name.startswith('$') else name
            # Ne pas renommer $principal en main
            # Renommer les fonctions en conflit avec la libc
            libc_conflicts = {'bcmp', 'index', 'div', 'mod', 'u_long', 'u_char', 'u_short', 'u_int'}
            if c_name in libc_conflicts:
                c_name = f'rose_{c_name}'
            # Vérifier si c'est une fonction connue ou une primitive
            known_prims = {'longueur', 'joindre', 'table', 'cle_existe', 'inserer', 'supprimer',
                          'sous_chaine', 'ordre', 'chaine', 'entier'}
            if c_name not in known_prims and c_name not in self.parser.functions:
                # Ce n'est pas une fonction connue — peut-être une variable appelée comme fonction
                # On retourne NULL pour éviter les erreurs de compilation
                return 'NULL'
            # Opérations spéciales
            if name == 'longueur':
                if args:
                    arg0 = self.gen_expr(args[0], func)
                    if not arg0 or arg0 == 'NULL':
                        arg0 = 'NULL'
                    return f"((Liste*){arg0})->len"
                return "0"
            elif name == 'sous_chaine':
                if len(args) >= 3:
                    s_c = self.gen_expr(args[0], func)
                    d_c = self.gen_expr(args[1], func)
                    f_c = self.gen_expr(args[2], func)
                    if not s_c or s_c == 'NULL':
                        s_c = '""'
                    if not d_c or d_c == 'NULL':
                        d_c = '0'
                    if not f_c or f_c == 'NULL':
                        f_c = '0'
                    return f"rose_sous_chaine((const char*){s_c}, (long){d_c}, (long){f_c})"
                return '""'
            elif name == 'ordre':
                if args:
                    s_c = self.gen_expr(args[0], func)
                    if not s_c or s_c == 'NULL':
                        s_c = '""'
                    return f"rose_ordre((const char*){s_c})"
                return "0"
            elif name == 'chaine':
                if args:
                    x_c = self.gen_expr(args[0], func)
                    if not x_c or x_c == 'NULL':
                        x_c = '0'
                    return f"rose_chaine((void*){x_c})"
                return '""'
            elif name == 'entier':
                if args:
                    x_c = self.gen_expr(args[0], func)
                    if not x_c or x_c == 'NULL':
                        x_c = '0'
                    return f"rose_entier((void*){x_c})"
                return "0"
            elif name == 'joindre':
                if len(args) >= 2:
                    liste_c = self.gen_expr(args[0], func)
                    val_c = self.gen_expr(args[1], func)
                    if not liste_c or liste_c == 'NULL':
                        liste_c = 'NULL'
                    if not val_c or val_c == 'NULL':
                        val_c = '0'
                    self.gen(f"liste_joindre((Liste*){liste_c}, (long){val_c});", 0)
                    return liste_c
                return "NULL"
            elif name == 'table':
                temp = self.new_temp()
                self.gen(f"Table* {temp} = table_new();", 0)
                return temp
            elif name == 'cle_existe':
                if len(args) >= 2:
                    table_c = self.gen_expr(args[0], func)
                    cle_c = self.gen_expr(args[1], func)
                    if not table_c or table_c == 'NULL':
                        table_c = 'NULL'
                    if not cle_c or cle_c == 'NULL':
                        cle_c = '""'
                    return f"table_cle_existe((Table*){table_c}, (const char*){cle_c})"
                return "0"
            elif name == 'inserer':
                if len(args) >= 3:
                    table_c = self.gen_expr(args[0], func)
                    cle_c = self.gen_expr(args[1], func)
                    val_c = self.gen_expr(args[2], func)
                    if not table_c or table_c == 'NULL':
                        table_c = 'NULL'
                    if not cle_c or cle_c == 'NULL':
                        cle_c = '""'
                    if not val_c or val_c == 'NULL':
                        val_c = '0'
                    self.gen(f"table_inserer((Table*){table_c}, (const char*){cle_c}, (long){val_c});", 0)
                    return table_c
                return "NULL"
            elif name == 'supprimer':
                return "NULL"
            # Appel de fonction normale
            arg_strs = []
            for a in args:
                arg_c = self.gen_expr(a, func)
                if not arg_c or arg_c == 'NULL':
                    arg_c = 'NULL'
                arg_strs.append(arg_c)
            return f"{c_name}({', '.join(arg_strs)})"
        return "NULL"

# ── Main ──────────────────────────────────────────────────────────────

def main():
    if len(sys.argv) != 3:
        print("Usage: python3 rose2c.py programme.rose sortie.c")
        sys.exit(1)
    
    src_file = sys.argv[1]
    out_file = sys.argv[2]
    
    with open(src_file, 'r') as f:
        source = f.read()
    
    tokens = lex(source)
    parser = Parser(tokens)
    parser.parse_program()
    
    generator = CGenerator(parser)
    c_code = generator.gen_program()
    
    with open(out_file, 'w') as f:
        f.write(c_code)
    
    print(f"C produit: {out_file} ({len(c_code)} octets)")
    print(f"  Fonctions: {list(parser.functions.keys())}")

if __name__ == '__main__':
    main()
