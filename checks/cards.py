#!/usr/bin/env python3
"""Does the C say what the Fortran says, card by card?

The Lean files transcribe statements by card number, and one transcription is meant to serve both
languages. This script tests that premise mechanically. For every executable Fortran card that is
an assignment, a logical IF, an arithmetic IF, a GO TO or a DO, it finds the C line carrying the
same card tag and compares the two:

  * right-hand sides and IF conditions are EVALUATED on 300 random assignments of values to every
    variable and array element (half of them small whole numbers from -1 to 2, so that `<` against `<=`,
    `==` against `!=` and the sign tests of an arithmetic IF are told apart), and must agree every time;
  * the assigned variable, the GO TO targets and the DO bounds must be the same text.

A C line that replaces a GO TO by `continue`, `break`, `return` or an if/else is listed as a
structural rewrite; those are the places where a person, not this script, vouches for the C.
I/O statements, FORMATs, declarations and comments are not compared.

This compares the meaning of expressions in ordinary real arithmetic. It does not model integer
division, 4-byte rounding, or the DO-loop trip rule (see Swmm1/Loops.lean for that one).
"""
import hashlib, json, math, pathlib, random, re, sys
HERE = pathlib.Path(__file__).parent
ENG = HERE.parent / "engine"

# ---------------------------------------------------------------- read the two sources
def fortran_statements(path):
    out, cur = [], None
    for raw in path.read_text().split("\n"):
        line = raw[:72].upper(); tag = raw[72:80].strip().replace(" ", "")
        if not raw.strip() or raw[:1] in "C*": continue
        if len(line) > 5 and line[5] not in " 0":          # continuation card
            if cur: cur["text"] += line[6:]; cur["cards"].append(tag)
            continue
        cur = dict(label=line[:5].strip(), text=line[6:], cards=[tag]); out.append(cur)
    for s in out: s["text"] = re.sub(r"\s+", "", s["text"])
    return out

def split_c(code):
    """One tagged C line -> the simple statements on it (for-headers and if-chains kept whole)."""
    out, t = [], code.strip()
    while t:
        t = re.sub(r"^(?:[{}]\s*|L\d+:\s*)+", "", t).strip()
        if not t: break
        if t.startswith("for"):
            k = paren_span(t, t.index("(")); out.append(t[:k + 1]); t = t[k + 1:].strip(); continue
        if t.startswith("if"):
            k = paren_span(t, t.index("("))
            m = re.match(r"^\s*\{?\s*[^;{}]*;(\s*\}?\s*else\s+(if\s*\(.*?\)\s*)?[^;{}]*;)*", t[k + 1:])
            end = k + 1 + (m.end() if m else 0)
            out.append(t[:end].strip()); t = t[end:].strip(); continue
        k = t.find(";")
        if k < 0: out.append(t); break
        out.append(t[:k + 1]); t = t[k + 1:].strip()
    return out

def c_statements(path, prefix):
    """card tag -> list of C statements. A tagged line carries its card (or card range). Untagged
    statement lines are filed under the cards between the previous tag and the next one."""
    out, gap, incomment, prev = {}, [], False, None
    for raw in path.read_text().split("\n"):
        if incomment:
            if "*/" in raw: incomment = False
            continue
        m = re.search(r"/\*\s*" + prefix + r"\s*(\d+)[A-Z]?(?:\s*-\s*(\d+))?(?![0-9])[^*]*\*/\s*$", raw)
        if "/*" in raw and "*/" not in raw: incomment = True; continue
        code = re.sub(r"/\*.*?\*/", "", raw).strip()
        if not m:
            if code and not code.startswith("#"): gap.append(code)
            continue
        a, b = int(m.group(1)), int(m.group(2) or m.group(1))
        lo = prev + 1 if prev is not None and prev < a and a - prev <= 12 else a
        stmts = split_c(" ".join(gap[-12:] + [code]) if lo < a or (gap and not gap[-1].endswith((";", "{", "}", ":"))) else code)
        gap = []
        for k in range(lo, b + 1):
            cur = out.setdefault(prefix + str(k), [])
            cur.extend(x for x in stmts if x not in cur)
        prev = b
    return out

# ---------------------------------------------------------------- evaluation
class V(float):
    """A number that is also an array: V('WDEPTH')(J, K) is another number."""
    def __new__(cls, name, seed, small):
        h = int(hashlib.sha256(("%s|%s" % (seed, name)).encode()).hexdigest()[:12], 16)
        val = float(h % 4 - 1) if small else 0.5 + (h % 100000) / 50000.0      # small: -1, 0, 1, 2
        o = float.__new__(cls, val); o.nm, o.seed, o.small = name, seed, small
        return o
    def __call__(self, *args): return V("%s(%s)" % (self.nm, ",".join("%.9g" % a for a in args)), self.seed, self.small)
class Env(dict):
    def __init__(self, seed, small):
        dict.__init__(self); self.seed, self.small = seed, small
        self.update(SQRT=math.sqrt, EXP=math.exp, ABS=abs, SIN=math.sin, COS=math.cos, FLOAT=float, IFIX=float, INT=float, POW=lambda a, b: a ** b, __builtins__={})
    def __missing__(self, k): return V(k, self.seed, self.small)
ENVS = [(s, s % 2 == 0) for s in range(300)]
def same(e1, e2):
    """Equal on every random assignment where both can be evaluated (a division by zero or a root
    of a negative number in the whole-number assignments is skipped); at least 60 must evaluate."""
    done = 0
    for seed, small in ENVS:
        try:
            a = eval(e1, Env(seed, small)); b = eval(e2, Env(seed, small))
            if isinstance(a, complex) or isinstance(b, complex): continue
            if isinstance(a, bool) or isinstance(b, bool):
                if bool(a) != bool(b): return False, "truth values differ"
            elif abs(a - b) > 1e-9 * max(1.0, abs(a), abs(b)): return False, "values differ (%r vs %r)" % (a, b)
            done += 1
        except (ZeroDivisionError, ValueError, OverflowError, TypeError): continue
        except Exception as ex: return False, "cannot evaluate: %s" % ex
    return (True, "") if done >= 60 else (False, "could be evaluated on only %d assignments" % done)

def f2py(e):
    for a, b in ((".GT.", ">"), (".GE.", ">="), (".LT.", "<"), (".LE.", "<="), (".EQ.", "=="), (".NE.", "!="), (".AND.", " and "), (".OR.", " or "), (".NOT.", " not ")):
        e = e.replace(a, b)
    return re.sub(r"(?<![\w.])(\d+)\.(?![\d\w])", r"\1.0", e)
RENAME = {"GUTTERA": "GUTTER", "CC": "C", "TZEROQ": "TZERO", "RUNOFF_": "RUNOFF"}     # sfqual.c names that differ from the cards
def c2py(e):
    e = re.sub(r"\b(GUTTERA|CC|TZEROQ|RUNOFF_)(?![A-Za-z0-9_])", lambda m_: RENAME[m_.group(1)], e)
    e = e.replace("&&", " and ").replace("||", " or ")
    e = re.sub(r"!(?!=)", " not ", e)
    e = re.sub(r"\((float|int|double)\)", "", e)
    e = re.sub(r"(?<![\w])((?:\d+\.\d*|\.\d+|\d+)(?:[eE][-+]?\d+)?)f\b", r"\1", e)
    return re.sub(r"(?<![\w.])(\d+)\.(?![\d\w])", r"\1.0", e)

def split_top(s, sep):
    depth = 0
    for i, ch in enumerate(s):
        if ch == "(": depth += 1
        elif ch == ")": depth -= 1
        elif ch == sep and depth == 0: return s[:i], s[i + 1:]
    return None
def paren_span(s, start):
    depth = 0
    for i in range(start, len(s)):
        if s[i] == "(": depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0: return i
    return -1

def parse_f(t):
    m = re.match(r"^DO(\d+)([A-Z][A-Z0-9]*)=(.+)$", t)
    if m and split_top(m.group(3), ","): return ("do", m.group(2), m.group(3).split(","))
    if t.startswith("IF("):
        j = paren_span(t, 2); cond, rest = t[3:j], t[j + 1:]
        if re.match(r"^\d+,\d+,\d+$", rest): return ("aif", cond, rest.split(","))
        return ("if", cond, parse_f(rest))
    m = re.match(r"^GOTO(\d+)$", t)
    if m: return ("goto", m.group(1))
    if t in ("CONTINUE", "RETURN", "STOP", "END"): return (t.lower(),)
    if re.match(r"^(WRITE|READ|FORMAT|COMMON|DIMENSION|SUBROUTINE|CALL|REWIND|DATA|INTEGER|REAL|EQUIVALENCE|ENDFILE|PAUSE)", t) and not re.match(r"^(REAL|READ|DATA|CALL)[A-Z0-9]*(\(.*\))?=", t): return ("skip",)
    sp = split_top(t, "=")
    if sp: return ("assign", sp[0], sp[1])
    return ("skip",)

def parse_c(t):
    t = t.strip()
    t = re.sub(r"^(L\d+:\s*)+", "", t).strip()
    t = re.sub(r"\s*[{}]\s*$", "", t).strip()
    m = re.match(r"^for\s*\(\s*(\w+)\s*=\s*(.+?);\s*\1\s*<=\s*(.+?);\s*(?:\1\+\+|\1\s*\+=\s*(.+?))\s*\)$", t)
    if m: return ("do", m.group(1), [m.group(2), m.group(3)] + ([m.group(4)] if m.group(4) else []))
    if t.startswith("if"):
        i = t.index("("); j = paren_span(t, i); cond, rest = t[i + 1:j], t[j + 1:].strip()
        m = re.match(r"^goto L(\d+);\s*else if \((.+)\) goto L(\d+);\s*else goto L(\d+);$", rest)
        if m: return ("aif3", cond, m.group(2), [m.group(1), m.group(3), m.group(4)])
        m = re.match(r"^goto L(\d+);\s*else goto L(\d+);$", rest)
        if m: return ("ifelse", cond, [m.group(1), m.group(2)])
        return ("if", cond, parse_c(rest))
    m = re.match(r"^goto L(\d+);$", t)
    if m: return ("goto", m.group(1))
    if t in ("continue;", "break;", "return;", ";", ""): return (t.rstrip(";") or "continue",)
    sp = split_top(t.rstrip(";"), "=")
    if sp and not re.match(r"^(LB|fio_|LR|LI)\b", t): return ("assign", sp[0].strip(), sp[1].strip())
    return ("skip",)

def compare(f, c):
    """-> (verdict, note)   verdict in match / rewrite / MISMATCH / skip"""
    if f[0] == "skip" or f[0] in ("end",): return "skip", ""
    if f[0] == "assign":
        if c[0] != "assign": return "MISMATCH", "C is not an assignment"
        if re.sub(r"\s+", "", c2py(c[1])).upper() != f[1] and not same(f2py(f[1]), c2py(c[1]))[0]: return "MISMATCH", "different variable assigned: %s vs %s" % (f[1], c[1])
        ok, why = same(f2py(f[2]), c2py(c[2]))
        return ("match", "") if ok else ("MISMATCH", why)
    if f[0] == "if":
        if f[2][0] == "skip": return "skip", ""
        if c[0] != "if": return "MISMATCH", "C is not an if"
        if f[2][0] == "goto" and c[2][0] in ("continue", "break", "return"):
            ok, why = same(f2py(f[1]), c2py(c[1]))
            return ("rewrite", "GO TO %s became `%s`" % (f[2][1], c[2][0])) if ok else ("MISMATCH", "condition: " + why)
        ok, why = same(f2py(f[1]), c2py(c[1]))
        if not ok: return "MISMATCH", "condition: " + why
        v, n = compare(f[2], c[2])
        return v, n
    if f[0] == "aif":
        zero = "0.0"
        if c[0] == "aif3":
            ok = same("(%s) < 0" % f2py(f[1]), c2py(c[1]))[0] and same("(%s) == 0" % f2py(f[1]), c2py(c[2]))[0]
            return ("match", "") if ok and c[3] == f[2] else ("MISMATCH", "arithmetic IF")
        if c[0] == "ifelse":
            lo, z, hi = f[2]
            tests = []
            if lo == z: tests.append("(%s) <= 0" % f2py(f[1]))
            if z == hi: tests.append("(%s) < 0" % f2py(f[1]))
            ok = any(same(tt, c2py(c[1]))[0] for tt in tests) and c[2] == ([lo, hi])
            return ("rewrite", "three-way IF with two equal labels became if/else") if ok else ("MISMATCH", "arithmetic IF")
        if c[0] == "if":
            for name, tt in (("< 0", "(%s) < 0"), ("<= 0", "(%s) <= 0"), ("== 0", "(%s) == 0"), ("!= 0", "(%s) != 0"), ("> 0", "(%s) > 0"), (">= 0", "(%s) >= 0")):
                if same(tt % f2py(f[1]), c2py(c[1]))[0]:
                    return "rewrite", "three-way IF %s became a one-way test `%s` with fall-through" % (",".join(f[2]), name)
        return "MISMATCH", "arithmetic IF has no C counterpart"
    if f[0] == "goto":
        if c[0] == "goto": return ("match", "") if c[1] == f[1] else ("MISMATCH", "GO TO target")
        if c[0] in ("continue", "break", "return"): return "rewrite", "GO TO %s became `%s`" % (f[1], c[0])
        return "MISMATCH", "GO TO"
    if f[0] == "do":
        if c[0] != "do": return "MISMATCH", "C is not a for loop"
        fb = f[2] + (["1"] if len(f[2]) == 2 else []); cb = c[2] + (["1"] if len(c[2]) == 2 else [])
        ok = f[1] == c[1].upper() and all(same(f2py(x), c2py(y))[0] for x, y in zip(fb, cb))
        return ("match", "") if ok else ("MISMATCH", "DO bounds")
    return "skip", ""

FILES = [("hydro.f", "swmm1.c", "HYDR"), ("rhydro.f", "swmm1.c", "RHYD"), ("wshed.f", "swmm1.c", "WSHE"), ("gutter.f", "swmm1.c", "GUTT"), ("sfqual.f", "sfqual.c", "SFQU")]
def main():
    report = {}
    for ff, cf, pre in FILES:
        fs = fortran_statements(ENG / "src" / ff); cs = c_statements(ENG / "c" / cf, pre)
        tally = dict(match=0, rewrite=0, MISMATCH=0, skip=0, no_c_line=0); rewrites, bad = [], []
        for s in fs:
            f = parse_f(s["text"])
            if f[0] in ("skip", "continue", "return", "stop", "end"): tally["skip"] += 1; continue
            cands = cs.get(re.sub(r"[A-Z]$", "", s["cards"][0]))
            if not cands: tally["no_c_line"] += 1; bad.append(dict(card=s["cards"][0], fortran=s["text"], note="no C line carries this card tag")); continue
            rank = {"match": 0, "rewrite": 1, "MISMATCH": 2, "skip": 3}
            v, note, ctext = min(((*compare(f, parse_c(cc)), cc) for cc in cands), key=lambda r_: rank[r_[0]])
            tally[v] += 1
            if v == "rewrite": rewrites.append(dict(card=s["cards"][0], fortran=s["text"], c=ctext, note=note))
            if v == "MISMATCH": bad.append(dict(card=s["cards"][0], fortran=s["text"], c=ctext, note=note))
        report[pre] = dict(fortran_file=ff, c_file=cf, compared=tally["match"] + tally["rewrite"] + tally["MISMATCH"] + tally["no_c_line"], **tally, rewrites=rewrites, unresolved=bad)
    (HERE / "cards_results.json").write_text(json.dumps(report, indent=1))
    for pre, r in report.items():
        print("%s: compared %d | same meaning %d | structural rewrite %d | unresolved %d | not compared (I/O, FORMAT, CONTINUE...) %d" % (pre, r["compared"], r["match"], r["rewrite"], r["MISMATCH"] + r["no_c_line"], r["skip"]))
    if "-v" in sys.argv:
        for pre, r in report.items():
            for b in r["unresolved"]: print("  ?", b["card"], b["note"], "|", b["fortran"][:70], "|", b.get("c", "")[:90])

if __name__ == "__main__":
    main()
