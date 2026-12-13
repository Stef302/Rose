# rir_litteral.py -- emballe un RIR textuel en littéral Rose, par morceaux.
# L'AOT 0.1.98 tronque les littéraux de chaîne au-delà de ~4080 octets
# (mesuré) : on découpe en morceaux de 3000 et on concatène à l'exécution.
import sys

src, dst = sys.argv[1], sys.argv[2]
txt = open(src, encoding="utf-8").read()

def esc(s):
    out = []
    for ch in s:
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\t":
            out.append("\\t")
        elif ch == "\r":
            out.append("\\r")
        else:
            out.append(ch)
    return "".join(out)

parts = [txt[i:i + 3000] for i in range(0, len(txt), 3000)] or [""]
lit = " +\n  ".join('"%s"' % esc(p) for p in parts)
open(dst, "w", encoding="utf-8").write("$p_rir = " + lit + "\n")
print("RIR %d octets -> %d morceau(x)" % (len(txt), len(parts)))
