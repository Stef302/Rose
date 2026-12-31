#!/usr/bin/env python3
"""
Mini-compilateur Rose → ELF aarch64 en Python (version complète).

Supporte :
- fn $principal() { ... }
- fn nom() -> type { ... }
- afficher("texte") et afficher(entier)
- Variables locales ($x = expr)
- Opérations arithmétiques (+, -, *, /)
- Appels de fonctions
- Boucles tant_que
- Conditions si / sinon

Usage:
    python3 rose2elf_full.py programme.rose sortie.elf
"""
import struct
import sys
import re

# ── Encodage aarch64 ──────────────────────────────────────────────────

def movz(rd, imm):
    return 0xD2800000 | ((imm & 0xFFFF) << 5) | rd

def movk(rd, imm, shift=0):
    hw = shift // 16
    return 0xF2A00000 | (hw << 21) | ((imm & 0xFFFF) << 5) | rd

def add_imm(rd, rn, imm):
    return 0x91000000 | ((imm & 0xFFF) << 10) | (rn << 5) | rd

def sub_imm(rd, rn, imm):
    return 0xD1000000 | ((imm & 0xFFF) << 10) | (rn << 5) | rd

def adr(rd, offset):
    imm = offset & 0x1FFFFF
    op = (imm & 0x1FFFFC) << 3
    op |= (imm & 0x3) << 29
    return 0x10000000 | op | rd

def svc():
    return 0xD4000001

def b(offset):
    imm = (offset // 4) & 0x3FFFFFF
    return 0x14000000 | imm

def bl(offset):
    imm = (offset // 4) & 0x3FFFFFF
    return 0x94000000 | imm

def ret():
    return 0xD65F03C0

def add_reg(rd, rn, rm):
    return 0x8B000000 | (rm << 16) | (rn << 5) | rd

def sub_reg(rd, rn, rm):
    return 0xCB000000 | (rm << 16) | (rn << 5) | rd

def mul_reg(rd, rn, rm):
    return 0x1B000000 | (rm << 16) | (rn << 5) | rd

def sdiv_reg(rd, rn, rm):
    return 0x1AC00C00 | (rm << 16) | (rn << 5) | rd

def cmp_imm(rn, imm):
    return 0xF100001F | ((imm & 0xFFF) << 10) | (rn << 5)

def cmp_reg(rn, rm):
    return 0xEB00001F | (rm << 16) | (rn << 5)

def b_cond(cond, offset):
    imm = (offset // 4) & 0x7FFFF
    return 0x54000000 | (imm << 5) | (cond & 0xF)

def str_imm(rt, rn, imm):
    return 0xF9000000 | ((imm & 0xFFF) << 10) | (rn << 5) | rt

def ldr_imm(rt, rn, imm):
    return 0xF9400000 | ((imm & 0xFFF) << 10) | (rn << 5) | rt

def stp(rt, rt2, rn, imm):
    return 0xA9800000 | ((imm & 0x7F) << 15) | (rt2 << 10) | (rn << 5) | rt

def ldp(rt, rt2, rn, imm):
    return 0xA8C10000 | ((imm & 0x7F) << 15) | (rt2 << 10) | (rn << 5) | rt

# ── Lexer Rose ────────────────────────────────────────────────────────

TOKEN_RE = re.compile(r'''
    (?P<comment>\#.*)
  | (?P<string>"[^"]*")
  | (?P<number>\d+)
  | (?P<ident>\$?[a-zA-Z_][a-zA-Z0-9_]*)
  | (?P<op>==|!=|<=|>=|=>|\+|-|\*|/|%|\(|\)|\{|\}|\[|\]|,|:|;|<|>|=)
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

# ── Parser Rose ───────────────────────────────────────────────────────

class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0
        self.functions = {}
        self.strings = []
        self.string_map = {}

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
            raise SyntaxError(f"Attendu '{value}', trouvé '{tok[1]}' (position {self.pos})")
        return tok

    def parse_string(self, s):
        if s not in self.string_map:
            self.string_map[s] = len(self.strings)
            self.strings.append(s)
        return self.string_map[s]

    def parse_program(self):
        while self.pos < len(self.tokens):
            tok = self.peek()
            if tok[1] == 'fn':
                self.parse_function()
            else:
                self.next()

    def parse_function(self):
        self.expect('fn')
        name = self.next()[1]
        self.expect('(')
        params = []
        while self.peek()[1] != ')':
            p = self.next()
            if p[0] == 'ident':
                params.append(p[1])
            if self.peek()[1] == ',':
                self.next()
            elif self.peek()[1] == ':':
                self.next()  # ignorer le type
                self.next()  # ignorer le type
        self.expect(')')
        
        ret_type = 'vide'
        if self.peek()[1] == '->':
            self.next()
            ret_type = self.next()[1]
        
        self.expect('{')
        body = self.parse_block()
        self.expect('}')
        
        self.functions[name] = {
            'params': params,
            'body': body,
            'ret_type': ret_type,
            'local_slots': {},
        }

    def parse_block(self):
        body = []
        while self.peek()[1] not in ('}', None):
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
            body = self.parse_block()
            self.expect('}')
            return ('tant_que', cond, body)
        elif tok[1] == 'pour':
            self.next()
            var_tok = self.next()
            var = var_tok[1]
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
            cond = self.parse_expr()
            self.expect(')')
            self.expect('{')
            then_body = self.parse_block()
            self.expect('}')
            else_body = []
            if self.peek()[1] == 'sinon':
                self.next()
                self.expect('{')
                else_body = self.parse_block()
                self.expect('}')
            return ('si', cond, then_body, else_body)
        elif tok[0] == 'ident' and tok[1].startswith('$'):
            var = self.next()[1]
            # Gérer '=' ou ':='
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
        left = self.parse_term()
        while self.peek()[1] in ('+', '-', '*', '/', '==', '!=', '<', '>', '<=', '>=') and self.peek()[0] == 'op':
            op = self.next()[1]
            right = self.parse_term()
            left = ('binop', op, left, right)
        return left

    def parse_term(self):
        tok = self.next()
        if tok[0] == 'number':
            return ('num', int(tok[1]))
        elif tok[0] == 'string':
            s = tok[1][1:-1]
            idx = self.parse_string(s)
            return ('str', idx)
        elif tok[1] == '[':
            # Littéral de liste : [elem1, elem2, ...] ou [0 : type]
            # NOTE: tok est déjà '[', consommé par next() au début de parse_term.
            # On NE refait PAS next() ici.
            elements = []
            while self.peek()[1] != ']':
                elem = self.parse_expr()
                elements.append(elem)
                tok_next = self.peek()
                if tok_next[1] == ',':
                    self.next()
                elif tok_next[1] == ':':
                    # Type annotation : [0 : entier]
                    self.next()
                    self.next()  # ignorer le type
                    break
                elif tok_next[1] == ']':
                    break
                else:
                    # Token inattendu, on avance pour éviter la boucle infinie
                    self.next()
            self.expect(']')
            return ('liste', elements)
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
            # Vérifier si c'est une indexation $var[index]
            if self.peek()[1] == '[':
                self.next()  # consumes '['
                index = self.parse_expr()
                self.expect(']')
                return ('index', name, index)
            return ('var', name)
        elif tok[1] == '(':
            expr = self.parse_expr()
            self.expect(')')
            return expr
        else:
            raise SyntaxError(f"Token inattendu: {tok}")

# ── Émetteur code machine ─────────────────────────────────────────────

class Emitter:
    def __init__(self, parser):
        self.parser = parser
        self.code = []
        self.labels = {}
        self.fixups = []
        self.string_fixups = []  # (index_instruction, string_index)
        self.current_func = None
    
    def emit(self, insn):
        self.code.append(insn)
        return len(self.code) - 1
    
    def mark(self, label):
        self.labels[label] = len(self.code)
    
    def emit_branch(self, label, cond=None, link=False):
        idx = len(self.code)
        self.code.append(0)
        typ = 'bl' if link else ('b' if cond is None else 'b_cond')
        self.fixups.append((idx, typ, label, cond))
    
    def emit_string_addr(self, reg, str_idx):
        idx = len(self.code)
        self.code.append(adr(reg, 0))  # placeholder
        self.string_fixups.append((idx, reg, str_idx))
    
    def resolve(self):
        for idx, typ, label, cond in self.fixups:
            target = self.labels[label]
            offset = (target - idx) * 4
            if typ == 'b':
                self.code[idx] = b(offset)
            elif typ == 'bl':
                self.code[idx] = bl(offset)
            else:
                self.code[idx] = b_cond(cond, offset)
    
    def emit_function(self, name, func):
        self.current_func = func
        self.mark(f"fn_{name}")
        # Prologue
        self.emit(stp(29, 30, 31, -16))
        self.emit(add_imm(29, 31, 0))  # x29 = sp (frame pointer)
        n_locals = len(func['params']) + len(func['local_slots']) + 10
        frame_size = ((n_locals + 1) // 2) * 16
        self.emit(sub_imm(31, 31, frame_size))
        # Sauvegarder les paramètres dans la trame (relatif à x29)
        for i, param in enumerate(func['params']):
            if i < 30:
                self.emit(str_imm(i, 29, i * 8))
        # Corps
        for stmt in func['body']:
            self.emit_statement(stmt, func)
        # Épilogue : retourner 0 par défaut puis exit
        self.emit(movz(0, 0))
        # Pour $principal, faire un exit syscall au lieu de ret
        if name == '$principal':
            self.emit(movz(8, 93))  # syscall exit
            self.emit(svc())
        else:
            self.emit(add_imm(31, 29, frame_size))  # restaurer sp depuis x29
            self.emit(ldp(29, 30, 31, 16))
            self.emit(ret())
    
    def get_slot(self, var, func):
        if var in func['params']:
            return func['params'].index(var)
        if var not in func['local_slots']:
            func['local_slots'][var] = len(func['params']) + len(func['local_slots'])
        return func['local_slots'][var]
    
    def emit_statement(self, stmt, func):
        kind = stmt[0]
        if kind == 'retour':
            self.emit_expr(stmt[1], func)
            # Le résultat est en x0
        elif kind == 'afficher':
            self.emit_afficher(stmt[1], func)
        elif kind == 'assign':
            var = stmt[1]
            self.emit_expr(stmt[2], func)
            slot = self.get_slot(var, func)
            self.emit(str_imm(0, 29, slot * 8))
        elif kind == 'tant_que':
            cond, body = stmt[1], stmt[2]
            loop_id = len(self.labels)
            loop_start = f"loop_{loop_id}"
            loop_end = f"loop_end_{loop_id}"
            self.mark(loop_start)
            self.emit_expr(cond, func)
            self.emit(cmp_imm(0, 0))
            self.emit_branch(loop_end, cond=0)  # b.eq loop_end si x0 == 0
            for s in body:
                self.emit_statement(s, func)
            self.emit_branch(loop_start)
            self.mark(loop_end)
        elif kind == 'pour':
            var, start, end, body = stmt[1], stmt[2], stmt[3], stmt[4]
            loop_id = len(self.labels)
            loop_start = f"pour_{loop_id}"
            loop_end = f"pour_end_{loop_id}"
            # Initialiser la variable de boucle
            self.emit_expr(start, func)
            slot = self.get_slot(var, func)
            self.emit(str_imm(0, 29, slot * 8))
            self.mark(loop_start)
            # Charger la variable de boucle dans x1
            self.emit(ldr_imm(1, 29, slot * 8))
            # Évaluer la borne → x0
            self.emit_expr(end, func)
            # Comparer : x1 (var) vs x0 (end)
            self.emit(cmp_reg(1, 0))  # cmp x1, x0
            self.emit_branch(loop_end, cond=10)  # b.ge loop_end si var >= end
            for s in body:
                self.emit_statement(s, func)
            # Incrémenter la variable
            self.emit(ldr_imm(0, 29, slot * 8))
            self.emit(add_imm(0, 0, 1))
            self.emit(str_imm(0, 29, slot * 8))
            self.emit_branch(loop_start)
            self.mark(loop_end)
        elif kind == 'si':
            cond, then_body, else_body = stmt[1], stmt[2], stmt[3]
            else_label = f"else_{len(self.labels)}"
            end_label = f"endif_{len(self.labels)}"
            self.emit_expr(cond, func)
            self.emit(cmp_imm(0, 0))
            self.emit_branch(else_label, cond=0)  # b.eq else si faux
            for s in then_body:
                self.emit_statement(s, func)
            self.emit_branch(end_label)
            self.mark(else_label)
            for s in else_body:
                self.emit_statement(s, func)
            self.mark(end_label)
        elif kind == 'expr':
            self.emit_expr(stmt[1], func)
    
    def emit_expr(self, expr, func):
        kind = expr[0]
        if kind == 'num':
            val = expr[1]
            if val < 65536:
                self.emit(movz(0, val))
            else:
                self.emit(movz(0, val & 0xFFFF))
                self.emit(movk(0, (val >> 16) & 0xFFFF, 16))
        elif kind == 'str':
            str_idx = expr[1]
            self.emit_string_addr(0, str_idx)
        elif kind == 'liste':
            # Littéral de liste : on allocate un tableau sur la pile
            # et on stocke les éléments
            elements = expr[1]
            # Réserver de la place sur la pile pour le tableau
            # Aligner sur 16 octets (exigence aarch64)
            list_size = ((max(len(elements), 1) * 8 + 16 + 15) // 16) * 16
            self.emit(sub_imm(31, 31, list_size))
            # Stocker la longueur en [sp]
            self.emit(movz(0, len(elements)))
            self.emit(str_imm(0, 31, 0))
            # Stocker les éléments
            for i, elem in enumerate(elements):
                self.emit_expr(elem, func)
                self.emit(str_imm(0, 31, 8 + i * 8))
            # Retourner l'adresse du tableau en x0
            self.emit(add_imm(0, 31, 0))
            self.emit(add_imm(31, 31, list_size))  # restaurer sp
        elif kind == 'index':
            # Indexation $var[index]
            var = expr[1]
            index_expr = expr[2]
            # Charger l'adresse de la liste
            slot = self.get_slot(var, func)
            self.emit(ldr_imm(0, 29, slot * 8))  # x0 = adresse de la liste
            # Évaluer l'index
            self.emit_expr(index_expr, func)  # x0 = index (écrase l'adresse!)
            # Il faut sauvegarder l'adresse de la liste
            # On va faire : charger l'adresse dans x1, l'index dans x0
            self.emit(ldr_imm(1, 29, slot * 8))  # x1 = adresse de la liste
            # Calculer l'adresse de l'élément : x1 + 8 + index*8
            self.emit(add_imm(1, 1, 8))  # x1 += 8 (sauter l'en-tête longueur)
            # Multiplier l'index par 8
            self.emit(movz(2, 8))
            self.emit(mul_reg(0, 0, 2))  # x0 = index * 8
            self.emit(add_reg(0, 1, 0))  # x0 = adresse de l'élément
            # Charger la valeur
            self.emit(ldr_imm(0, 0, 0))  # x0 = *x0
        elif kind == 'var':
            var = expr[1]
            slot = self.get_slot(var, func)
            self.emit(ldr_imm(0, 29, slot * 8))
        elif kind == 'binop':
            op = expr[1]
            self.emit_expr(expr[2], func)  # gauche → x0
            self.emit(str_imm(0, 29, 200 * 8))  # sauvegarder x0
            self.emit_expr(expr[3], func)  # droite → x0
            self.emit(ldr_imm(1, 29, 200 * 8))  # charger gauche dans x1
            if op == '+':
                self.emit(add_reg(0, 1, 0))
            elif op == '-':
                self.emit(sub_reg(0, 1, 0))
            elif op == '*':
                self.emit(mul_reg(0, 1, 0))
            elif op == '/':
                self.emit(sdiv_reg(0, 1, 0))
            elif op in ('==', '!=', '<', '>', '<=', '>='):
                self.emit(cmp_reg(1, 0))
                cond_map = {'==': 0, '!=': 1, '<': 11, '>': 12, '<=': 13, '>=': 10}
                cond = cond_map[op]
                # cset x0, cond
                self.emit(0x1A9F07E0 | (cond << 5))  # cset x0, cond
        elif kind == 'appel':
            name = expr[1]
            args = expr[2]
            
            # Opérations spéciales du runtime Rose
            if name == 'table':
                # Créer une table vide : allouer de la place sur la pile
                # Format : [nb_éléments, cle1, val1, cle2, val2, ...]
                self.emit(sub_imm(31, 31, 16))  # 2 slots de 8 octets
                self.emit(movz(0, 0))  # nb_éléments = 0
                self.emit(str_imm(0, 31, 0))
                self.emit(add_imm(0, 31, 0))  # retourner l'adresse
                self.emit(add_imm(31, 31, 16))  # restaurer sp
            elif name == 'joindre':
                # joindre($liste, elem) → ajouter elem à la liste
                # Args: [liste, elem]
                if len(args) >= 2:
                    # Évaluer la liste → x0 (adresse)
                    self.emit_expr(args[0], func)
                    self.emit(str_imm(0, 29, 200 * 8))  # sauvegarder adresse
                    # Évaluer l'élément → x0
                    self.emit_expr(args[1], func)
                    # Charger l'adresse de la liste dans x1
                    self.emit(ldr_imm(1, 29, 200 * 8))
                    # Charger le nombre d'éléments
                    self.emit(ldr_imm(2, 1, 0))
                    # Calculer l'index du nouvel élément
                    self.emit(add_imm(2, 2, 1))  # nb_elem + 1
                    # Stocker le nouveau nombre
                    self.emit(str_imm(2, 1, 0))
                    # Stocker l'élément à l'index nb_elem (avant incrément)
                    self.emit(sub_imm(2, 2, 1))  # nb_elem
                    self.emit(movz(3, 8))
                    self.emit(mul_reg(2, 2, 3))  # index * 8
                    self.emit(add_reg(2, 1, 2))  # adresse de l'élément
                    self.emit(add_imm(2, 2, 8))  # +8 pour sauter l'en-tête
                    self.emit(str_imm(0, 2, 0))  # stocker l'élément
                    # Retourner l'adresse de la liste en x0
                    self.emit(ldr_imm(0, 29, 200 * 8))
            elif name == 'longueur':
                # longueur($liste) → retourne le nombre d'éléments
                if len(args) >= 1:
                    self.emit_expr(args[0], func)  # x0 = adresse de la liste
                    self.emit(ldr_imm(0, 0, 0))  # x0 = *x0 (longueur)
            elif name == 'inserer':
                # inserer($table, cle, val) → inserer dans une table
                # Pour simplifier : on stocke comme une liste de paires
                if len(args) >= 3:
                    self.emit_expr(args[0], func)  # x0 = adresse table
                    self.emit(str_imm(0, 29, 200 * 8))
                    self.emit_expr(args[1], func)  # x0 = clé
                    self.emit(str_imm(0, 29, 201 * 8))
                    self.emit_expr(args[2], func)  # x0 = valeur
                    # Charger la table
                    self.emit(ldr_imm(1, 29, 200 * 8))
                    # Charger la clé
                    self.emit(ldr_imm(2, 29, 201 * 8))
                    # Charger le nombre d'éléments
                    self.emit(ldr_imm(3, 1, 0))
                    # Calculer la position : 8 + nb_elem * 16 (cle + val)
                    self.emit(movz(4, 16))
                    self.emit(mul_reg(3, 3, 4))
                    self.emit(add_reg(3, 1, 3))
                    self.emit(add_imm(3, 3, 8))  # +8 pour l'en-tête
                    # Stocker la clé
                    self.emit(str_imm(2, 3, 0))
                    # Stocker la valeur
                    self.emit(ldr_imm(0, 29, 201 * 8))
                    self.emit(str_imm(0, 3, 8))
                    # Incrémenter le nombre d'éléments
                    self.emit(ldr_imm(3, 1, 0))
                    self.emit(add_imm(3, 3, 1))
                    self.emit(str_imm(3, 1, 0))
                    # Retourner la table
                    self.emit(ldr_imm(0, 29, 200 * 8))
            elif name == 'cle_existe':
                # cle_existe($table, cle) → retourne vrai/faux
                if len(args) >= 2:
                    self.emit_expr(args[0], func)  # x0 = adresse table
                    self.emit(str_imm(0, 29, 200 * 8))
                    self.emit_expr(args[1], func)  # x0 = clé
                    self.emit(str_imm(0, 29, 201 * 8))
                    # Charger la table et la clé
                    self.emit(ldr_imm(1, 29, 200 * 8))  # x1 = table
                    self.emit(ldr_imm(2, 29, 201 * 8))  # x2 = clé
                    # Charger le nombre d'éléments
                    self.emit(ldr_imm(3, 1, 0))  # x3 = nb_elem
                    # Boucle de recherche (simplifiée : on suppose 0 ou 1 élément)
                    # Pour l'instant, retourner faux (0)
                    self.emit(movz(0, 0))
            elif name == 'supprimer':
                # supprimer($liste, index) → supprimer un élément
                # Pour simplifier : ne rien faire
                self.emit(movz(0, 0))
            else:
                # Appel de fonction utilisateur
                # Sauvegarder les arguments
                for i, arg in enumerate(args):
                    self.emit_expr(arg, func)
                    if i > 0:
                        self.emit(str_imm(i, 29, (200 + i) * 8))
                # Recharger les arguments
                for i in range(len(args)):
                    if i > 0:
                        self.emit(ldr_imm(i, 29, (200 + i) * 8))
                self.emit_branch(f"fn_{name}", link=True)
    
    def emit_afficher(self, expr, func):
        kind = expr[0]
        if kind == 'str':
            str_idx = expr[1]
            s = self.parser.strings[str_idx]
            s_len = len(s.encode('utf-8'))
            # mov x0, #1 (stdout)
            self.emit(movz(0, 1))
            # adr x1, string
            self.emit_string_addr(1, str_idx)
            # mov x2, #len
            self.emit(movz(2, s_len))
            # mov x8, #64 (write)
            self.emit(movz(8, 64))
            self.emit(svc())
        elif kind == 'num':
            val = expr[1]
            # Pour un entier, on écrit les 8 octets en binaire (simplification)
            # TODO: conversion décimale
            self.emit(movz(0, val & 0xFFFF))
            self.emit(str_imm(0, 29, 200 * 8))
            self.emit(movz(0, 1))  # fd
            self.emit(add_imm(1, 29, 200 * 8))  # addr = &slot
            self.emit(movz(2, 8))  # len = 8
            self.emit(movz(8, 64))
            self.emit(svc())
        else:
            # Expression complexe : évaluer puis afficher comme entier
            self.emit_expr(expr, func)
            self.emit(str_imm(0, 29, 200 * 8))
            self.emit(movz(0, 1))
            self.emit(add_imm(1, 29, 200 * 8))
            self.emit(movz(2, 8))
            self.emit(movz(8, 64))
            self.emit(svc())

# ── Construction ELF ──────────────────────────────────────────────────

def build_elf(code: bytes, strings: list, base=0x400000) -> bytes:
    e_ident = b'\x7fELF' + bytes([2, 1, 1, 0]) + b'\x00' * 8
    e_type = struct.pack('<H', 2)
    e_machine = struct.pack('<H', 183)
    e_version = struct.pack('<I', 1)
    e_entry = struct.pack('<Q', base + 0xB0)
    e_phoff = struct.pack('<Q', 64)
    e_shoff = struct.pack('<Q', 0)
    e_flags = struct.pack('<I', 0)
    e_ehsize = struct.pack('<H', 64)
    e_phentsize = struct.pack('<H', 56)
    e_phnum = struct.pack('<H', 1)
    e_shentsize = struct.pack('<H', 0)
    e_shnum = struct.pack('<H', 0)
    e_shstrndx = struct.pack('<H', 0)
    
    elf_header = e_ident + e_type + e_machine + e_version + e_entry + e_phoff + e_shoff + e_flags + e_ehsize + e_phentsize + e_phnum + e_shentsize + e_shnum + e_shstrndx
    
    # Construire les données des chaînes
    str_data = b''
    str_offsets = []
    for s in strings:
        str_offsets.append(len(str_data))
        str_data += s.encode('utf-8') + b'\x00'
    while len(str_data) % 4 != 0:
        str_data += b'\x00'
    
    total_size = 0xB0 + len(code) + len(str_data)
    
    p_type = struct.pack('<I', 1)
    p_flags = struct.pack('<I', 5)
    p_offset = struct.pack('<Q', 0)
    p_vaddr = struct.pack('<Q', base)
    p_paddr = struct.pack('<Q', base)
    p_filesz = struct.pack('<Q', total_size)
    p_memsz = struct.pack('<Q', total_size)
    p_align = struct.pack('<Q', 0x1000)
    
    phdr = p_type + p_flags + p_offset + p_vaddr + p_paddr + p_filesz + p_memsz + p_align
    
    padding = b'\x00' * (0xB0 - len(elf_header) - len(phdr))
    
    return elf_header + phdr + padding + code + str_data, str_offsets

# ── Main ──────────────────────────────────────────────────────────────

def main():
    if len(sys.argv) != 3:
        print("Usage: python3 rose2elf_full.py programme.rose sortie.elf")
        sys.exit(1)
    
    src_file = sys.argv[1]
    out_file = sys.argv[2]
    
    with open(src_file, 'r') as f:
        source = f.read()
    
    tokens = lex(source)
    parser = Parser(tokens)
    parser.parse_program()
    
    emitter = Emitter(parser)
    
    # Émettre $principal en premier
    if '$principal' in parser.functions:
        emitter.emit_function('$principal', parser.functions['$principal'])
    
    # Émettre les autres fonctions
    for name, func in parser.functions.items():
        if name != '$principal':
            emitter.emit_function(name, func)
    
    emitter.resolve()
    
    # PatchER les adresses des chaînes
    code_size = len(emitter.code) * 4
    str_data = b''
    str_offsets = []
    for s in parser.strings:
        str_offsets.append(code_size + len(str_data))
        str_data += s.encode('utf-8') + b'\x00'
    while len(str_data) % 4 != 0:
        str_data += b'\x00'
    
    for idx, reg, str_idx in emitter.string_fixups:
        target = str_offsets[str_idx]
        rel_offset = target - (idx * 4)
        emitter.code[idx] = adr(reg, rel_offset)
    
    code = b''.join(struct.pack('<I', insn) for insn in emitter.code)
    elf, _ = build_elf(code, parser.strings)
    
    with open(out_file, 'wb') as f:
        f.write(elf)
    
    print(f"ELF produit: {out_file} ({len(elf)} octets)")
    print(f"  Fonctions: {list(parser.functions.keys())}")
    print(f"  Chaînes: {parser.strings}")

if __name__ == '__main__':
    main()
