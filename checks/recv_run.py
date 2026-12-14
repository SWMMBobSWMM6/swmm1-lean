"""recv_run.py : helpers for recv_check.py (stage 30).  Builds the two harnesses of checks/recv_c, which
compile engine_all/c/SWFLOW.c and LOOPQL.c unchanged, writes their input, and reads their output.
The Python side does what INDATA and TIDCF do with the cards (taken from checks/swflow_port.py)."""
import pathlib, subprocess, tempfile, struct, math, re
import swflow_port as S
H = pathlib.Path(__file__).resolve().parent; ROOT = H.parent; CDIR = ROOT / "engine_all" / "c"
f32 = lambda x: struct.unpack("f", struct.pack("f", x))[0]

def build(variants=()):
    """Compile the harnesses into a temporary directory.  variants: (name, old, new) text changes to a copy of LOOPQL.c or SWFLOW.c"""
    tmp = pathlib.Path(tempfile.mkdtemp()); exe = {}
    for name, src in (("swflow", "harness_swflow.c"), ("loopql", "harness_loopql.c")):
        if not (H / "recv_c" / src).exists(): continue
        exe[name] = tmp / name
        subprocess.run(["cc", "-O0", "-w", "-I", str(H / "recv_c"), "-o", str(exe[name]), str(H / "recv_c" / src), str(H / "recv_c" / "storage.c"), "-lm"], check=True)
    for name, base, unit, changes in variants:
        d = tmp / name; (d / "checks" / "recv_c").mkdir(parents=True); (d / "engine_all" / "c").mkdir(parents=True)
        for f in (H / "recv_c").iterdir(): (d / "checks" / "recv_c" / f.name).write_text(f.read_text())
        text = (CDIR / unit).read_text()
        for old, new in changes:
            assert text.count(old) == 1, (name, old, text.count(old)); text = text.replace(old, new)
        (d / "engine_all" / "c" / unit).write_text(text)
        exe[name] = tmp / (name + ".exe")
        subprocess.run(["cc", "-O0", "-w", "-I", str(d / "checks" / "recv_c"), "-o", str(exe[name]), str(d / "checks" / "recv_c" / ("harness_%s.c" % base)),
                        str(d / "checks" / "recv_c" / "storage.c"), "-lm"], check=True)
    return exe

# ---------------------------------------------------------------- SWFLOW
def deck_case(path):
    """The Table 6-3 deck as a case for the SWFLOW harness (what INDATA and TIDCF hand to SWFLOW)."""
    D = S.read_deck(path)
    L = [l.rstrip("\n").ljust(80) for l in open(path)]
    xy = {}
    for l in L:
        if re.match(r"^ {0,4}\d+ ", l[:6]) and l[70:80].strip() and len(l[70:80].split()) == 2 and l[5:10].strip() == "":
            try: xy[int(l[:5])] = (float(l[70:75]) * 1000.0, float(l[75:80]) * 1000.0)
            except ValueError: pass
    nj = max(D["J"]); delt = D["delt"]
    nqcyc = int(D["period"] + 0.1) * 3600 // int(D["qint"] * 3600. + 0.1); nhcyc = int(D["qint"] * 3600. + 0.1) // int(delt + 0.1)
    nint = int(D["period"] + 0.1) * 3600 // int(delt + 0.1)
    AA = S.tidcf(D["period"], *D["tide_pts"])
    J = [(0.,) * 7] * 0
    junc = []
    for j in range(1, nj + 1):
        d = D["J"].get(j)
        junc.append((d["h"], d["AS"], d["dep"], xy.get(j, (0., 0.))[0], xy.get(j, (0., 0.))[1], d["qin"], d["qou"]) if d else (0.,) * 7)
    chan = [(c["lo"], c["hi"], c["len"], c["b"], c["r"], c["ak"], c["v"]) for c in D["C"]]
    return dict(nj=nj, jgw=D["jgw"], iswch1=D["iswch1"], ntcyc=D["ntcyc"], nqcyc=nqcyc, nhcyc=nhcyc, nqswrt=D["nqswrt"], npdel=(nint + 50) // 100,
                delt=delt, tzero=D["tzero"], period=D["period"], evap=D["evap"], wind=D["wind"], wdir=D["wdir"], A=AA, junc=junc, chan=chan,
                rain=list(zip(D["rain"], D["intime"])), jprt=[], cprt=[], jplt=[], jsw=[], cards=[], tape=None)

def case_text(c):
    o = ["%d %d %d %d" % (c["nj"], len(c["chan"]), c["jgw"], c["iswch1"]),
         "%d %d %d %d %d" % (c["ntcyc"], c["nqcyc"], c["nhcyc"], c["nqswrt"], c.get("npdel", 1)),
         "%r %r %r %r %r %r" % (c["delt"], c["tzero"], c["period"], c["evap"], c["wind"], c["wdir"]),
         " ".join(repr(float(a)) for a in c["A"])]
    o += [" ".join(repr(float(v)) for v in j) for j in c["junc"]]
    o += ["%d %d " % (ch[0], ch[1]) + " ".join(repr(float(v)) for v in ch[2:]) for ch in c["chan"]]
    o.append("%d " % len(c["rain"]) + " ".join("%r %r" % (float(r), float(t)) for r, t in c["rain"]))
    for key in ("jprt", "cprt", "jplt", "jsw"): o.append("%d " % len(c[key]) + " ".join(map(str, c[key])))
    o.append("%d" % len(c["cards"])); o += [" ".join(repr(float(v)) for v in row) for row in c["cards"]]
    t = c.get("tape")
    if not t: o.append("0")
    else:
        o.append("1"); o.append("%d %d %r %r" % (len(t["rec"]), len(t["isw"]), float(t["tdelt"]), float(t["tzero"]))); o.append(" ".join(map(str, t["isw"])))
        o += [" ".join(repr(float(v)) for v in row) for row in t["rec"]]
    return "\n".join(o) + "\n"

def run_swflow(exe, c, timeout=60):
    r = subprocess.run([str(exe)], input=case_text(c), capture_output=True, text=True, timeout=timeout)
    nc, nj = len(c["chan"]), c["nj"]
    out = dict(PH={}, PQ={}, R20=[], R22=[], flags=[], rc=r.returncode)
    for l in r.stdout.split("\n"):
        w = l.split()
        if not w: continue
        if w[0] in ("PH", "PQ"): out[w[0]].setdefault(int(w[1]), []).append([float(x) for x in w[3:]])
        elif w[0] == "R20":
            v = [float(x) for x in w[2:]]
            out["R20"].append(dict(nq=int(w[1]), q=v[0:2 * nc:2], u=v[1:2 * nc:2], vol=v[2 * nc::3], qin=v[2 * nc + 1::3], qou=v[2 * nc + 2::3]))
        elif w[0] == "R22": out["R22"].append([float(x) for x in w[1:]])
        elif w[0] in ("FINH", "FINQ", "FINW"): out[w[0]] = [float(x) for x in w[1:]]
        else: out["flags"].append(l.strip())
    return out

# ---------------------------------------------------------------- LOOPQL
def loopql_text(c):
    """c: nj, jgw, nqcyc, ndays, kcon, kcono, iswch4, deltq, xrqd, con [(icon, cs, csat, decay, reaer)], junc [(as, [c...], [madd...])],
    chan [(lo, hi, len)], rec [dict(q, u, vol, qin, qou)]"""
    o = ["%d %d %d %d %d %d %d %d" % (c["nj"], len(c["chan"]), c["jgw"], c["nqcyc"], c["ndays"], c["kcon"], c["kcono"], c.get("iswch4", 0)),
         "%r %r" % (float(c["deltq"]), float(c["xrqd"]))]
    o += ["%d %r %r %r %r" % (k[0], float(k[1]), float(k[2]), float(k[3]), float(k[4])) for k in c["con"]]
    o += [" ".join(repr(float(v)) for v in [j[0]] + list(j[1]) + list(j[2])) for j in c["junc"]]
    o += ["%d %d %r" % (ch[0], ch[1], float(ch[2])) for ch in c["chan"]]
    for r in c["rec"]:
        o.append(" ".join(repr(float(v)) for pair in zip(r["q"], r["u"]) for v in pair) + " " + " ".join(repr(float(v)) for t in zip(r["vol"], r["qin"], r["qou"]) for v in t))
    return "\n".join(o) + "\n"

def run_loopql(exe, c, timeout=60):
    r = subprocess.run([str(exe)], input=loopql_text(c), capture_output=True, text=True, timeout=timeout)
    nj, kcon = c["nj"], c["kcon"]; C, M, flags = [], [], []
    for l in r.stdout.split("\n"):
        w = l.split()
        if not w: continue
        if w[0] == "C":
            v = [float(x) for x in w[3:]]; C.append([v[k * nj:(k + 1) * nj] for k in range(kcon)])
        elif w[0] == "M": M.append([float(x) for x in w[3:]])
        else: flags.append(l.strip())
    return dict(C=C, M=M, flags=flags)

def loopql_port(c, per_deltq=True, madd_zero_on_ebb=False):
    """The quality cycle of LOOPQL in float64, card for card (LOOP 91-94, 167-261), without storm inputs.
    per_deltq=False drops the division by DELTQ on LOOP177-178; madd_zero_on_ebb sets the boundary load to zero on ebb steps."""
    nj, nc, jgw, kcon, kcono = c["nj"], len(c["chan"]), c["jgw"], c["kcon"], c["kcono"]; deltq, xrqd = c["deltq"], c["xrqd"]
    icon = [0] + [k[0] for k in c["con"]]; cs = [0.] + [k[1] for k in c["con"]]; csat = [0.] + [k[2] for k in c["con"]]
    decay = [0.] + [k[3] for k in c["con"]]; reaer = [0.] + [k[4] for k in c["con"]]
    AS = [0.] + [j[0] for j in c["junc"]]
    C = [[0.] * (kcon + 1)] + [[0.] + list(j[1]) for j in c["junc"]]; MADD = [[0.] * (kcon + 1)] + [[0.] + list(j[2]) for j in c["junc"]]
    LO = [0] + [ch[0] for ch in c["chan"]]; HI = [0] + [ch[1] for ch in c["chan"]]; LEN = [0.] + [ch[2] for ch in c["chan"]]
    nchan = {j: [n for n in range(1, nc + 1) if j in (LO[n], HI[n])] for j in range(1, nj + 1)}
    iflg = 0; xme = [0.] * (kcon + 1); xmeo = [0.] * (kcon + 1); outC, outM, states = [], [], []
    for r in c["rec"]:
        Q = [0.] + list(r["q"]); U = [0.] + list(r["u"]); VOL = [0.] + list(r["vol"]); QIN = [0.] + [max(0., x) for x in r["qin"]]; QOU = [0.] + list(r["qou"])
        for kc in range(1, kcono + 1):                                                          # LOOP167-190
            ic = icon[kc]
            if iflg < 1:
                for k in range(1, kcon + 1): xme[k] = 1.; xmeo[k] = 0.
            if iflg <= 1: flood = QIN[jgw] > 0 or QOU[jgw] <= 0; start_ebb = not flood
            else: flood = QOU[jgw] <= 0; start_ebb = False
            if flood:
                iflg = 1; div = deltq if per_deltq else 1.
                if ic: MADD[jgw][ic] = ((xrqd / xme[ic] * xmeo[ic] + csat[kc]) * QIN[jgw]) / div
                MADD[jgw][kc] = ((xrqd / xme[kc] * xmeo[kc] + cs[kc]) * QIN[jgw]) / div
                continue
            if start_ebb:
                iflg = 2
                for k in range(1, kcon + 1): xme[k] = 1.; xmeo[k] = 0.
            if madd_zero_on_ebb:
                MADD[jgw][kc] = 0.
                if ic: MADD[jgw][ic] = 0.
            if ic: xme[ic] += QOU[jgw]; xmeo[ic] += QOU[jgw] * (C[jgw][ic] - csat[kc])
            xme[kc] += QOU[jgw]; xmeo[kc] += QOU[jgw] * (C[jgw][kc] - cs[kc])
        D = [[0.] * (kcon + 1) for _ in range(nj + 1)]
        for j in range(1, nj + 1):                                                              # LOOP195-221
            if not nchan[j]: continue
            sumq = 0.
            for n in nchan[j]:
                if j == LO[n] and Q[n] >= 0.: continue
                if j == HI[n] and Q[n] <= 0.: continue
                if abs(U[n] * deltq) > LEN[n]: U[n] = math.copysign(LEN[n] / deltq, U[n])
                sumq += abs(Q[n])
                for k in range(1, kcon + 1): D[j][k] += abs(Q[n]) * (U[n] * (C[LO[n]][k] - C[HI[n]][k]) / LEN[n])
            if sumq != 0.:
                for k in range(1, kcon + 1): D[j][k] = D[j][k] / sumq * deltq
        for j in range(1, nj + 1):                                                              # LOOP227-242
            if nchan[j]:
                for k in range(1, kcon + 1): C[j][k] = max(0., C[j][k] + D[j][k])
        for j in range(1, nj + 1):
            if VOL[j] > 0.:
                for k in range(1, kcon + 1): C[j][k] += MADD[j][k] / VOL[j] * deltq
        if c.get("iswch4", 0) == 1:                                                             # LOOP247-262
            for j in range(1, nj + 1):
                if not nchan[j]: continue
                for kc in range(1, kcono + 1):
                    ic = icon[kc]
                    if not ic: continue
                    closs = min(C[j][kc] * decay[kc], C[j][ic]); ogain = max(0., (csat[kc] - C[j][ic]) * AS[j] * reaer[kc])
                    C[j][kc] -= closs; C[j][ic] = max(0., min(csat[kc], C[j][ic] - closs + ogain))
        outC.append([[C[j][k] for j in range(1, nj + 1)] for k in range(1, kcon + 1)]); outM.append([MADD[jgw][k] for k in range(1, kcon + 1)])
        states.append((iflg, xme[1], xmeo[1]))
    return dict(C=outC, M=outM, state=states)

def estuary(nj=4, ndays=2, nqcyc=25, deltq=3600., amp=2.0, depth=10., area=2.0e7, width=1000., length=8000., river=0., period_h=25.):
    """Hydraulic records for a level-pool estuary in a line: junction 1 is the ocean end, channel n joins n and n+1,
    the stage is amp*sin(wt) everywhere, flows follow from continuity, a river enters at the head."""
    w = 2 * math.pi / (period_h * 3600.); rec = []
    for i in range(ndays * nqcyc):
        t = (i + 0.5) * deltq; h = amp * math.sin(w * t); dh = amp * w * math.cos(w * t)
        q = [dh * area * (nj - n) - river for n in range(1, nj)]                                # positive from n to n+1
        u = [x / (width * (depth + h)) for x in q]
        net = dh * area * nj - river                                                            # in from the ocean when positive
        qin = [max(net, 0.)] + [0.] * (nj - 2) + [river]; qou = [max(-net, 0.)] + [0.] * (nj - 1)
        rec.append(dict(q=q, u=u, vol=[area * (depth + h)] * nj, qin=qin, qou=qou))
    return rec
