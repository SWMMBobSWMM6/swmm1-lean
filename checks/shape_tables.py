"""shape_tables.py : reads the DATA cards of BLOCK DATA TRBLK (the shape tables of Transport)
and returns them as exact fractions.  ANORM(15,51), QNORM(15,51), DNORM(15,51) are stored by
columns, so every 15 values are one row of the printed table (one ALPHA, fifteen shapes)."""
import re, pathlib
from fractions import Fraction as Fr
F = pathlib.Path(__file__).resolve().parent.parent / "engine_all" / "fortran" / "BLKDATA.f"

def _data():
    stmts, cur = [], None
    for ln in F.read_text().splitlines():
        t = ln[:72]
        if t[:1] in "Cc" or not t.strip(): continue
        cont = len(t) > 5 and t[5] not in " 0" and not t[:5].strip()
        if cont and cur is not None: cur += t[6:]
        else:
            if cur is not None: stmts.append(cur)
            cur = t
    stmts.append(cur)
    out = {}
    for s in stmts:
        s = s.strip()
        if not s.startswith("DATA"): continue
        for name, body in re.findall(r"([A-Z][A-Z0-9]*)\s*/([^/]*)/", s[4:]):
            vals = []
            for tok in body.split(","):
                tok = tok.strip()
                if not tok: continue
                if "H" in tok: vals.append(tok); continue
                m = re.fullmatch(r"(\d+)\*(.+)", tok)
                n, v = (int(m.group(1)), m.group(2)) if m else (1, tok)
                vals += [Fr(v.strip())] * n
            out[name] = vals
    return out

def tables():
    d = _data()
    qn = sum((d["QN%d" % i] for i in range(1, 8)), []); dn = sum((d["DN%d" % i] for i in range(1, 8)), [])
    assert len(qn) == 765 and len(dn) == 765 and len(d["ANORM"]) == 765, (len(qn), len(dn), len(d["ANORM"]))
    col = lambda v, nt: [v[15 * i + nt - 1] for i in range(51)]
    return dict(ANORM={nt: col(d["ANORM"], nt) for nt in range(1, 16)}, QNORM={nt: col(qn, nt) for nt in range(1, 16)},
                DNORM={nt: col(dn, nt) for nt in range(1, 16)}, ALFMAX=d["ALFMAX"], PSIMAX=d["PSIMAX"], KLASS=d["KLASS"], KDEPTH=d["KDEPTH"], MM=d["MM"], NN=d["NN"])

if __name__ == "__main__":
    T = tables()
    names = {1: "circular", 3: "egg", 4: "horseshoe", 5: "gothic", 6: "catenary", 7: "semi-elliptical", 8: "basket-handle", 9: "semi-circular"}
    for nt, nm in names.items():
        q, dd = T["QNORM"][nt], T["DNORM"][nt]
        imax = max(range(51), key=lambda i: q[i])
        falls = [i for i in range(50) if q[i + 1] < q[i]]; dfalls = [i for i in range(50) if dd[i + 1] < dd[i]]
        print("%2d %-16s klass %s max %.5f at alpha %.2f | PSIMAX %.5f ALFMAX %.2f | q(1)=%.5f | falling segments %s | depth falls %s | d(1)=%.4f"
              % (nt, nm, T["KLASS"][nt - 1], float(q[imax]), imax * 0.02, float(T["PSIMAX"][nt - 1]), float(T["ALFMAX"][nt - 1]), float(q[50]), [i + 1 for i in falls], [i + 1 for i in dfalls], float(dd[50])))
