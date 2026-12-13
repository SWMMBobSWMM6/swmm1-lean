"""slop_check.py : stage 25.  Subroutine SLOP and the Executive Block.

SLOP is run as compiled C: engine_all/c/SLOP.c is the f2c translation of the cards, unchanged, compiled
with a stand-in f2c.h and three stand-in output routines (checks/slop_c).  The rest of Transport is not
compiled (it needs libf2c), so the two cards that fill NIN (TRAN175-176) are done by the harness.
X1  loop-free networks: JR is every element once, each after its upstream elements, and is the Lean model's order
X2  a network with a loop: SLOP ends with zeros at the end of JR; what is left out is the loop and all below it
X3  an upstream number that is no element: the same, and the outcome turns on the word before IR(1)
X4  NIN is never cleared: a second Transport run in one job can find the first run's element numbers
X5  two elements with one number: the later card takes the number; the earlier element feeds nothing
X6  what SLOP prints for an unfilled entry of JR
X7  the cards (text): SLOP has no message and no STOP; JR is used as an element number with no test
X8  the Executive Block's name match (MAIN 41-45A) and the two inserted cards
X9  the tape counters (text): which blocks step them, Storage's fixed units 10 and 11"""
import json, pathlib, random, re, struct, subprocess, sys, tempfile
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import model as M
ROOT = H.parent; FOR = ROOT / "engine_all" / "fortran"; CDIR = ROOT / "engine_all" / "c"
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
random.seed(1971)
tmp = tempfile.mkdtemp(); exe = pathlib.Path(tmp) / "slop_c"
subprocess.run(["cc", "-O0", "-w", "-I", str(H / "slop_c"), "-o", str(exe), str(H / "slop_c" / "harness.c"), str(H / "slop_c" / "storage.c")], check=True)
ONE = struct.unpack("<i", struct.pack("<f", 1.0))[0]          # the word 1.0 read as an integer

def run(cases):
    """cases: list of (cards, keep, word); cards = [(NOE, u1, u2, u3), ...] in card order.  Returns [(JR, rows)]."""
    txt = "".join("%d %d %d\n" % (len(c), keep, word) + "".join("%d %d %d %d\n" % x for x in c) for c, keep, word in cases)
    out = subprocess.run([str(exe)], input=txt, capture_output=True, text=True, check=True).stdout.split("\n")
    res, rows = [], []
    for ln in out:
        if ln.startswith("ROW"): rows.append([int(x) for x in ln.split()[1:]])
        elif ln.startswith("JR"): jr = [int(x) for x in ln.split()[1:]]
        elif ln == "END": res.append((jr, rows)); rows = []
    assert len(res) == len(cases)
    return res
def model(cards):
    """the Lean model's answer for the same cards: internal numbers are card positions; NIN as TRAN176 leaves it"""
    nin = {}
    for k, c in enumerate(cards, 1): nin[c[0]] = k
    up = {k: [nin.get(u, 0) for u in c[1:] if u > 0] for k, c in enumerate(cards, 1)}
    n = len(cards); return up, M.slopRun(up, list(range(1, n + 1)), n, [])[::-1]
def network(n, loop=False, missing=False):
    """n elements with distinct numbers 1..1000, up to three upstream each, cards in random order"""
    ids = random.sample(range(1, 1001), n); ups = {}
    for k, i in enumerate(ids): ups[i] = random.sample(ids[:k], min(k, random.choice((0, 1, 1, 1, 2, 3))))
    note = None
    if loop:                                   # close a loop: some element takes one of its own descendants (or itself) as upstream
        a = random.choice([i for i in ids if len(ups[i]) < 3]); below = {a}
        for i in ids:
            if any(u in below for u in ups[i]): below.add(i)
        ups[a] = ups[a] + [random.choice(sorted(below))]; note = a
    if missing:
        a = random.choice([i for i in ids if len(ups[i]) < 3]); bad = random.choice([x for x in range(1, 1001) if x not in ids])
        ups[a] = ups[a] + [bad]; note = (a, bad)
    cards = [(i, *(ups[i] + [0, 0, 0])[:3]) for i in ids]; random.shuffle(cards)
    return cards, note
def stuck_set(cards):
    """independently of SLOP: elements on a loop or naming a number that is no element, and everything downstream of them"""
    ids = {c[0] for c in cards}; ups = {c[0]: [u for u in c[1:] if u > 0] for c in cards}
    ok = set(); changed = True
    while changed:
        changed = False
        for i in ids - ok:
            if all(u in ok for u in ups[i]): ok.add(i); changed = True
    return ids - ok

# ---- X1
cs = [network(random.randint(1, 160))[0] for _ in range(400)]; res = run([(c, 0, 0) for c in cs]); ok1 = True; nel = 0
for c, (jr, rows) in zip(cs, res):
    n = len(c); up, mjr = model(c); pos = {m: k for k, m in enumerate(jr)}; nel += n
    ok1 &= sorted(jr) == list(range(1, n + 1)) and jr == mjr and all(pos[u] < pos[i] for i in up for u in up[i])
rec("X1 loop-free networks: the compiled C gives every element once, after its upstream elements, in the model's order", ok1, networks=400, elements=nel,
    note="400 networks, %d elements, 1 to 160 each" % nel)

# ---- X2
cs = [network(random.randint(2, 120), loop=True) for _ in range(300)]; res = run([(c, 0, 0) for c, _ in cs]); ok2 = True; left = []; rows2 = 0
for (c, a), (jr, rows) in zip(cs, res):
    n = len(c); up, mjr = model(c); nz = [m for m in jr if m]; z = n - len(nz)
    ok2 &= jr == mjr + [0] * (n - len(mjr)) and jr == nz + [0] * z and z >= 1 and {c[m - 1][0] for m in nz} == {x[0] for x in c} - stuck_set(c) and len(rows) == n
    left.append(z / n); rows2 += len(rows)
rec("X2 a loop: SLOP returns with zeros at the end of JR; left out are the loop and everything downstream, and nothing else", ok2, networks=300,
    largest_share_left_out=max(left), mean_share_left_out=sum(left) / len(left), note="300 networks; on average %.0f%% of the elements left out, at most %.0f%%; SLOP printed its table (%d rows) and returned each time" % (100 * sum(left) / len(left), 100 * max(left), rows2))

# ---- X3
cs = [network(random.randint(2, 120), missing=True) for _ in range(300)]
r0 = run([(c, 0, 0) for c, _ in cs]); r1 = run([(c, 0, ONE) for c, _ in cs]); rneg = run([(c, 0, -5) for c, _ in cs]); ok3 = True; inue0 = 0
for (c, (a, bad)), (jr0, _), (jr1, rows1), (jrn, _) in zip(cs, r0, r1, rneg):
    n = len(c); up, mjr = model(c); nz = [m for m in jr0 if m]
    ok3 &= jr0 == mjr + [0] * (n - len(mjr)) and jr0 == jrn and 0 in jr0 and {c[m - 1][0] for m in nz} == {x[0] for x in c} - stuck_set(c)
    ok3 &= sorted(jr1) == list(range(1, n + 1))                                    # word before IR(1) positive: every element is sequenced
    k = [i for i, x in enumerate(c, 1) if x[0] == a][0]; row = [r for r in rows1 if r[11] == k][0]; j = c[k - 1][1:].index(bad)
    ok3 &= row[12 + j] == 0; inue0 += row[12 + j] == 0                                 # and its internal upstream number is 0
rec("X3 an upstream number that is no element: left out with everything downstream when the word before IR(1) is zero or negative; sequenced, with internal upstream number 0, when it is positive", ok3,
    networks=300, note="300 networks, each run with PLUTO(160,3) = 0, a negative word, and 1.0")

# ---- X4
first = [(10, 0, 0, 0), (20, 10, 0, 0), (30, 20, 0, 0), (40, 30, 0, 0), (70, 40, 0, 0)]
second = [(1, 0, 0, 0), (2, 0, 0, 0), (3, 0, 0, 0), (4, 0, 0, 0), (5, 0, 0, 0), (6, 70, 0, 0)]     # 70 is no element of the second network
ra = run([(first, 0, 0), (second, 1, 0)])[1]; rb = run([(second, 0, 0)])[0]
nin_writes = []
for f in sorted(FOR.glob("*.f")):
    for ln in f.read_text(errors="replace").split("\n"):
        if ln[:1] not in "C*" and re.search(r"\bNIN\s*\([^)]*\)\s*=", ln[:72]): nin_writes.append(ln[72:80].strip())
row6 = [r for r in ra[1] if r[11] == 6][0]
ok4 = nin_writes == ["TRAN176"] and ra[0] == [1, 2, 3, 4, 5, 6] and row6[12] == 5 and rb[0] == [1, 2, 3, 4, 5, 0]
rec("X4 NIN is set on one card (TRAN176) and cleared on none: after an earlier Transport run a number that is no element can point at an element", ok4,
    nin_assignments=nin_writes, second_run_alone=rb[0], second_run_after_first=ra[0], internal_upstream_found=row6[12],
    note="alone: JR = %s; after a run that had an element 70 as its fifth card: JR = %s, and element 6 takes element %d as upstream" % (rb[0], ra[0], second[row6[12] - 1][0]))

# ---- X5
dup = [(10, 0, 0, 0), (20, 0, 0, 0), (20, 10, 0, 0), (30, 20, 0, 0)]              # cards 2 and 3 both say element 20
jr, rows = run([(dup, 0, 0)])[0]; row4 = [r for r in rows if r[11] == 4][0]
tr = (FOR / "TRANS.f").read_text(errors="replace").split("\n")
blk = [l[:72] for l in tr if re.match(r"TRAN1(5[3-9]|6\d|7[0-6])[A-Z]?$", l[72:80].strip()) and l[:1] not in "C*"]
tests_on_numbers = [l.strip() for l in blk if l.strip().startswith("IF") and re.search(r"NOE|NUE|NNEED", l)]
ok5 = sorted(jr) == [1, 2, 3, 4] and row4[12] == 3 and tests_on_numbers == [] and len(blk) >= 15
rec("X5 two cards with one element number: both are sequenced, the number belongs to the later card, and no card of TRAN153-176 tests an element number", ok5,
    jr=jr, upstream_of_30=row4[12], note="element 30 takes the third card as its upstream; the second card's outflow enters no element")

# ---- X6
c6 = [(10, 0, 0, 0), (20, 30, 0, 0), (30, 20, 0, 0)]; jr6, rows6 = run([(c6, 0, 0)])[0]
ok6 = jr6 == [1, 0, 0] and [r[9:] for r in rows6] == [[1, 10, 1, 4, 4, 4], [2, 0, 0, 0, 0, 0], [3, 0, 0, 0, 0, 0]]
rec("X6 for an unfilled entry SLOP 66-69 print NOE(0) and INUE(0,J): the words before those arrays, here zero", ok6, rows=[r[9:] for r in rows6],
    note="sequence columns printed for 10, 20 <-> 30: " + "; ".join(" ".join(map(str, r[9:])) for r in rows6))

# ---- X7
def stmts(name): return [(l[72:80].strip(), l[:72]) for l in (FOR / (name + ".f")).read_text(errors="replace").split("\n") if l.strip() and l[:1] not in "C*"]
sl = stmts("SLOP"); writes = [t for t, s in sl if re.match(r"\s*\d*\s*WRITE", s)]; stops = [t for t, s in sl if re.search(r"\bSTOP\b", s)]
uses, tested = [], []
for f in sorted(FOR.glob("*.f")):
    st = stmts(f.stem)
    for k, (t, s) in enumerate(st):
        m = re.match(r"\s*\d*\s*([A-Z]\w*)\s*=\s*JR\s*\(", s)
        if m:
            uses.append(t); v = m.group(1)
            if f.stem != "SLOP" and any(re.search(r"IF\s*\(\s*%s\s*(\)|\.(EQ|LE|LT|GT|NE|GE)\.)" % v, s2) for _, s2 in st[k + 1:k + 4]): tested.append(t)
    if any(re.search(r"IF\s*\(\s*JR\s*\(", s) for _, s in st): tested.append(f.stem)
cslop = (CDIR / "SLOP.c").read_text(); ok7c = "s_stop" not in cslop and cslop.count("s_wsfe(&io") == 2 and "_BLNK__1.ir[l - 1] <= 0" in cslop
ok7 = writes == ["SLOP 64", "SLOP 68"] and stops == [] and tested == [] and uses == ["DWLO 49", "DWLO111", "DWLO122", "INFI109", "INFI118", "INIT 38", "SLOP 66", "TRAN352", "TRAN510"] and ok7c
rec("X7 SLOP writes only its table and has no STOP; the eight cards that read JR(I) into an element number do not test it", ok7, writes=writes, reads_of_JR=uses,
    note="reads of JR: " + ", ".join(uses))

# ---- X8
mn = stmts("MAIN"); data = "".join(s[6:] if s[5] != " " else s for t, s in mn if t in ("MAIN  6", "MAIN  7", "MAIN  8"))
words = re.findall(r"4H(.{4})", data); pname = [[words[i + 6 * j] for j in range(2)] for i in range(6)]         # PNAME(6,2), filled column by column
goto = [int(x) for x in re.search(r"GO TO \(([\d,]+)\),I", [s for t, s in mn if t == "MAIN 43"][0]).group(1).split(",")]
label = {int(m.group(1)): (t, s[6:].strip()) for t, s in mn for m in [re.match(r"\s*(\d+)\s", s[:6] + " ")] if m}
order = [t for t, s in mn]
def dispatch(cname, as_printed=True):
    """MAIN 41-45A.  as_printed=False leaves out the two cards with letter suffixes"""
    for i in range(6):
        if cname == pname[i]: return label[goto[i]][1]
    if as_printed: return "STOP 1000"
    return label[260][1]                                                             # 240 CONTINUE runs on into the next card
names = {"".join(p): dispatch(p) for p in pname}
after240 = order[order.index("MAIN 44") + 1:order.index("MAIN 44") + 4]
asfl = [struct.unpack("<f", w.encode("ascii"))[0] for p in pname for w in p]
cmain = (CDIR / "MAIN.c").read_text()
ok8 = names == {"WATERSHE": "CALL RUNOFF", "TRANSPOR": "CALL TRANS", "RECEIVIN": "CALL RECEIV", "ENDPROGR": "WRITE(N6,104)", "STORAGE ": "CALL STORAG", "GRAPH   ": "CONTINUE"} \
      and after240 == ["MAIN 45T", "MAIN 45A", "MAIN 46"] and dispatch(["RUNO", "FF  "]) == "STOP 1000" and dispatch(["RUNO", "FF  "], False) == "CALL RUNOFF" \
      and all(x == x for x in asfl) and len({struct.pack("<f", x) for x in asfl}) == len(set(w for p in pname for w in p)) \
      and re.search(r's_stop\("1000", \(ftnlen\)4\);\s*L260:\s*runoff_\(\);', cmain) is not None
rec("X8 the six block names go where they should; any other name stops the run on the two inserted cards MAIN 45T and 45A, without which it would start Runoff", ok8, names=names, cards_after_240=after240,
    note="RUNOFF typed as the block name: as printed STOP 1000; without 45T and 45A the next card is 260 CALL RUNOFF")

# ---- X9
def has(name, pat): return [t for t, s in stmts(name) if re.search(pat, s.replace(" ", ""))]
step_in = {f.stem: has(f.stem, r"INCNT=INCNT\+1") for f in sorted(FOR.glob("*.f"))}; step_in = {k: v for k, v in step_in.items() if v}
step_out = {f.stem: has(f.stem, r"IOUTCT=IOUTCT\+1") for f in sorted(FOR.glob("*.f"))}; step_out = {k: v for k, v in step_out.items() if v}
stor = stmts("STORAG"); stor_txt = " ".join(s for _, s in stor)
limit = [t for f in sorted(FOR.glob("*.f")) for t, s in stmts(f.stem) if re.search(r"IF\s*\(\s*(INCNT|IOUTCT)", s)]
tapes = [s for t, s in mn if "COMMON /TAPES/" in s][0]
cstor = (CDIR / "STORAG.c").read_text()
ok9 = step_in == {"RECEIV": ["RECE  8"], "RUNOFF": ["RUNO  6"], "TRANS": ["TRAN244"]} and step_out == {"RUNOFF": ["RUNO  7"], "SWFLOW": ["SWFL 89"], "TRANS": ["TRAN245"]} \
      and has("STORAG", r"NSTIN=10$") == ["STOR 36"] and has("STORAG", r"NSTOUT=11$") == ["STOR 37"] and not re.search(r"INCNT|IOUTCT|JIN|JOUT|TAPES", stor_txt) \
      and limit == [] and "INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)" in tapes.replace(" ", "") + "" and has("GRAPH", r"NTAPE=JOUT\(IOUTCT\)") == ["GRAP 16"] \
      and "nstin = 10;" in cstor and "nstout = 11;" in cstor and "tapes_" not in cstor
rec("X9 Runoff, Transport and Receiving Water step the tape counters; Storage does not name them and reads unit 10, writes unit 11; no card tests a counter against 10", ok9,
    steps_INCNT=step_in, steps_IOUTCT=step_out, note="INCNT: %s; IOUTCT: %s" % (", ".join(v[0] for v in step_in.values()), ", ".join(v[0] for v in step_out.values())))

(H / "slop_results.json").write_text(json.dumps(R, indent=1))
print("SLOP and Executive Block checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
