"""melt_check.py : stage 29.  Transport Block: the melt part of INFIL (INFI 18-103) and the storage cost summary
TSTCST.

Both routines are run as compiled C: engine_all/c/INFIL.c and TSTCST.c are the f2c translations of the cards,
unchanged, compiled with a stand-in f2c.h and stand-ins for the formatted input and output routines
(checks/infil_c).  checks/infil_port.py is a port of the melt cards in integer arithmetic.
C1  the port gives the SINFIL the compiled C gives
C2  the daily table: mid-month values kept, every day between its two months, falling stretches rounded up
C3  SINFIL is zero outside the melt period and between 0 and RSMAX inside; no freezing and all freezing give zero
C4  one climate entered with the year starting in January, in July and in October
C5  equal area not reached: MLTEN is 361, not 360
C6  a groundwater figure replaces the other three sources, which are still printed
D1  TSTCST: the three costs as the cards compute them
D2  TSTCST: a flooded unit ends the routine; an outlet type of 3, 4, 7 or 8 stops the run
D3  TSTCST: outlet type 9 goes through the pump cards and divides by QPUMP*DT
D4  the cards (text), Fortran and C
The degree-day values are chosen for the test; they are not from a 1971 deck."""
import json, math, pathlib, random, re, subprocess, sys, tempfile
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import infil_port as P
ROOT = H.parent; FOR = ROOT / "engine_all" / "fortran"; CDIR = ROOT / "engine_all" / "c"
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
random.seed(1971)
tmp = pathlib.Path(tempfile.mkdtemp()); exe_i, exe_t = tmp / "infil", tmp / "tstcst"
for exe, src in ((exe_i, "harness_infil.c"), (exe_t, "harness_tstcst.c")):
    subprocess.run(["cc", "-O0", "-w", "-I", str(H / "infil_c"), "-o", str(exe), str(H / "infil_c" / src), str(H / "infil_c" / "storage.c"), "-lm"], check=True)
fl = lambda item: float(item.split("/")[1]); it = lambda item: int(item.split("/")[0])

def infil_c(cases):
    """cases: (dinfil, ginfil, rinfil, ndyud, rsmax, ulen, ndd).  Returns [(printed DINFIL GINFIL SINFIL RINFIL, QINFIL of the one conduit)]"""
    txt = "".join("%r %r %r %d %r %r %s\n" % (d, g, r, day, rs, ul, " ".join(map(str, ndd))) for d, g, r, day, rs, ul, ndd in cases)
    out = subprocess.run([str(exe_i)], input=txt, capture_output=True, text=True, check=True).stdout.split("\n"); res, cur = [], {}
    for l in out:
        w = l.split()
        if l.startswith("W 4"): cur["printed"] = [fl(x) for x in w[2:6]]
        elif l.startswith("Q"): cur["q"] = float(w[1])
        elif l == "END": res.append(cur); cur = {}
    assert len(res) == len(cases)
    return res
def tstcst_c(cases):
    """cases: (dt, [unit...]) with unit = (icost, iflood, istout, aplan, stormx, cpacre, cpcuyd, cps, storf, qpump, dton).  Returns the list of output lines per case"""
    txt = "".join("%d %r\n" % (len(u), dt) + "".join(" ".join(repr(x) for x in unit) + "\n" for unit in u) for dt, u in cases)
    out = subprocess.run([str(exe_t)], input=txt, capture_output=True, text=True, check=True).stdout.split("\n"); res, cur = [], []
    for l in out:
        if l == "END": res.append(cur); cur = []
        elif l: cur.append(l.split())
    assert len(res) == len(cases)
    return res

# ---- C1
def rand_ndd():
    k = random.random()
    if k < 0.15: return [random.randint(0, 700) for _ in range(12)]
    if k < 0.25: return [random.randint(760, 1500) for _ in range(12)]
    ph = random.randint(0, 11); amp = random.randint(300, 900); mid = random.randint(300, 900)
    return [max(0, int(mid + amp * math.cos(2 * math.pi * (m - ph) / 12) + random.randint(-60, 60))) for m in range(12)]
cases = [(0.0, 0.0, 0.0, random.randint(1, 360), float(random.randint(1, 500)), 6.0, rand_ndd()) for _ in range(3000)]
res = infil_c(cases); worst = 0.0; nz = 0
for (d, g, r, day, rs, ul, ndd), c in zip(cases, res):
    p = P.melt(ndd, day, rs)["sinfil"]; worst = max(worst, abs(p - c["printed"][2]) / max(1.0, abs(p))); nz += p > 0
ok1 = worst < 2e-5 and nz > 300
rec("C1 the port of the melt cards gives the SINFIL the compiled C prints", ok1, cases=len(cases), with_melt=nz, largest_relative_difference=worst,
    note="%s cases, %d of them with melt; largest relative difference %.1e" % (format(len(cases), ","), nz, worst))

# ---- C2
ok2 = True; up = dn = 0
for _ in range(2000):
    ndd = rand_ndd(); x = P.daily(ndd)
    ok2 &= all(x[(m - 1) * 30 + 15] == ndd[m - 1] for m in range(1, 13)) and all(v is not None for v in x[1:376]) and x[1:16] == x[361:376]
    for seg in range(12):
        a, b = ndd[seg - 1], ndd[seg]; lo, hi = min(a, b), max(a, b)                     # the stretch that ends at the middle of month seg+1
        for k in range(0, 31):
            day = (seg - 1) * 30 + 15 + k
            if day < 1: day += 360
            v = x[day]; ok2 &= lo <= v <= hi
            exact = a + (b - a) * k / 30.0
            if b >= a: ok2 &= exact - 1 < v <= exact; up += 1
            else: ok2 &= exact <= v < exact + 1; dn += 1
rec("C2 the daily table keeps the twelve mid-month values, every day lies between its two months, and the dropped fraction goes down on a rising stretch and up on a falling one", ok2,
    tables=2000, note="2,000 tables: %s day values on rising stretches, %s on falling" % (format(up, ","), format(dn, ",")))

# ---- C3
ok3 = True; inside = 0
for _ in range(3000):
    ndd = rand_ndd(); day = random.randint(1, 360); rs = float(random.randint(1, 500)); m = P.melt(ndd, day, rs); s = m["sinfil"]
    ok3 &= -1e-9 <= s <= rs + 1e-9
    if s > 0: inside += 1; ok3 &= m["mltbe"] <= day < m["mlten"]
    if max(ndd) <= 750 or min(ndd) > 750: ok3 &= s == 0.0
    if m["mltbe"] and m["mlten"] > m["mltbe"]: ok3 &= P.melt(ndd, m["mltbe"], rs)["sinfil"] == 0.0 and P.melt(ndd, m["mlten"], rs)["sinfil"] == 0.0
ok3 &= P.melt([700] * 12, 200, 100.)["mfrez"] == 361 and P.melt([900] * 12, 200, 100.)["mltbe"] == 361 and P.melt([0] * 12, 200, 0.0)["sinfil"] == 0.0
rec("C3 SINFIL is between 0 and RSMAX, zero outside the melt period and on its first day; a year never above 750 or always above it gives zero", ok3, cases=3000, inside_melt=inside,
    note="3,000 cases, %d inside a melt period" % inside)

# ---- C4
CLIM = [1265, 1086, 939, 534, 260, 72, 0, 12, 117, 381, 807, 1166]            # January to December
def layout(first):                                                            # first = month (1..12) that the card starts with
    return CLIM[first - 1:] + CLIM[:first - 1]
def cal_to_card(cal, first):                                                  # calendar day (30-day months from 1 January) to day of the card's year
    return (cal - 1 - (first - 1) * 30) % 360 + 1
dates = [("1 March", 61), ("1 April", 91), ("15 April", 105), ("1 May", 121), ("15 May", 135), ("1 June", 151), ("15 June", 165), ("1 July", 181), ("15 July", 195)]
tab4 = []; lay = {}
for name, first in (("January", 1), ("July", 7), ("October", 10)):
    m = P.melt(layout(first), 360, 100.0); back = lambda d: (d - 1 + (first - 1) * 30) % 360 + 1
    lay[name] = dict(mfrez=m["mfrez"], mltbe=m["mltbe"], mlten=m["mlten"], narea1=m["narea1"], melt_begins_calendar=back(m["mltbe"]), melt_ends_card_day=m["mlten"])
cs = [(0.0, 0.0, 0.0, cal_to_card(cal, first), 100.0, 6.0, layout(first)) for _, cal in dates for first in (1, 7, 10)]
rc = infil_c(cs)
for i, (nm, cal) in enumerate(dates):
    tab4.append(dict(date=nm, january=rc[3 * i]["printed"][2], july=rc[3 * i + 1]["printed"][2], october=rc[3 * i + 2]["printed"][2]))
ok4 = lay["January"]["mfrez"] == 1 and lay["July"]["mlten"] == 361 and lay["October"]["mlten"] < 361 and lay["January"]["narea1"] < 0.75 * lay["October"]["narea1"] \
      and lay["July"]["narea1"] == lay["October"]["narea1"] and max(abs(t["january"] - t["october"]) for t in tab4) > 30 and max(abs(t["july"] - t["october"]) for t in tab4) > 5
rec("C4 one climate, three starting months: the freezing area, the end of the melt and SINFIL on a given date all depend on where the 360-day year starts", ok4, layouts=lay, table=tab4,
    largest_january_vs_october=max(abs(t["january"] - t["october"]) for t in tab4), largest_july_vs_october=max(abs(t["july"] - t["october"]) for t in tab4),
    note="freezing area %d, %d, %d for a January, July, October start; SINFIL on 1 June (RSMAX 100): %.1f, %.1f, %.1f" % (lay["January"]["narea1"], lay["July"]["narea1"], lay["October"]["narea1"],
          tab4[5]["january"], tab4[5]["july"], tab4[5]["october"]))

# ---- C5
m = P.melt(layout(7), 360, 100.0); c360 = infil_c([(0.0, 0.0, 0.0, 360, 100.0, 6.0, layout(7))])[0]["printed"][2]
csrc = (CDIR / "INFIL.c").read_text()
ok5 = m["mlten"] == 361 and c360 > 0 and abs(c360 - 100.0 * math.sin((360 - m["mltbe"]) / (361 - m["mltbe"]) * 3.1416)) < 1e-3 and "for (i__ = 1; i__ <= 360; ++i__)" in csrc and "mfrez = i__;" in csrc and "mlten = i__;" in csrc
rec("C5 when the shortfall never makes up the freezing area the DO loop runs out with I = 361, and MLTEN is 361: a storm on day 360 still gets melt", ok5, mltbe=m["mltbe"], mlten=m["mlten"], sinfil_day_360=c360,
    note="July start: melt from day %d, MLTEN %d, SINFIL on day 360 = %.2f" % (m["mltbe"], m["mlten"], c360))

# ---- C6
a = infil_c([(50.0, 30.0, 20.0, cal_to_card(135, 10), 100.0, 6.0, layout(10)), (50.0, 0.0, 20.0, cal_to_card(135, 10), 100.0, 6.0, layout(10)), (50.0, 30.0, 20.0, cal_to_card(135, 10), 100.0, 17.0, layout(10))])
ok6 = a[0]["printed"] == [50.0, 30.0, 0.0, 20.0] and abs(a[0]["q"] - 30.0 / 448.8) < 1e-6 and a[1]["printed"][2] > 50 and abs(a[1]["q"] - (70.0 + a[1]["printed"][2]) / 448.8) < 1e-5 and a[2]["q"] == a[0]["q"]
rec("C6 with a groundwater figure the conduit gets GINFIL alone; the table still prints the base flow and rain figures beside it, and the melt as zero", ok6,
    printed=a[0]["printed"], to_the_conduit_gpm=a[0]["q"] * 448.8, without_groundwater_gpm=a[1]["q"] * 448.8,
    note="printed base 50, groundwater 30, melt 0, rain 20; apportioned %.1f gpm. Without the groundwater figure: %.1f gpm" % (a[0]["q"] * 448.8, a[1]["q"] * 448.8))

# ---- D1
unit = lambda icost=1, iflood=0, istout=2, aplan=5000., stormx=20000., cpacre=10000., cpcuyd=30., cps=5000., storf=0., qpump=0., dton=0.: (icost, iflood, istout, aplan, stormx, cpacre, cpcuyd, cps, storf, qpump, dton)
us = [unit(aplan=float(random.randint(100, 90000)), stormx=float(random.randint(100, 900000)), cpacre=float(random.randint(100, 90000)), cpcuyd=float(random.randint(1, 90)), cps=float(random.randint(0, 90000))) for _ in range(300)]
out = tstcst_c([(300.0, [u]) for u in us]); ok_d1 = True
for u, o in zip(us, out):
    w8 = [l for l in o if l[1] == "8"]; ok_d1 &= len(w8) == 1 and len(o) == 2
    v = [fl(x) for x in w8[0][2:]]; cl, cst = u[5] * u[3] / 43560.0, u[6] * u[4] / 27.0
    ok_d1 &= abs(v[3] - cl) <= 1e-5 * max(1, cl) and abs(v[5] - cst) <= 1e-5 * max(1, cst) and abs(v[7] - (cl + cst + u[7])) <= 1e-5 * (cl + cst + u[7] + 1)
rec("D1 the compiled TSTCST prints land at CPACRE*APLAN/43560, storage at CPCUYD*STORMX/27 and their sum with the pump station", ok_d1, units=len(us), note="300 units")

# ---- D2
o = tstcst_c([(300.0, [unit(iflood=1), unit()]), (300.0, [unit(), unit(iflood=1)]), (300.0, [unit(icost=0, iflood=1), unit()])] + [(300.0, [unit(istout=k), unit()]) for k in (3, 4, 7, 8)])
heads = lambda case: [it(l[2]) for l in case if len(l) > 2 and l[1] == "1"]; sums = lambda case: sum(1 for l in case if len(l) > 1 and l[1] == "8")
ok_d2 = heads(o[0]) == [1] and sums(o[0]) == 0 and heads(o[1]) == [1, 2] and sums(o[1]) == 1 and heads(o[2]) == [2] and sums(o[2]) == 1 \
        and all(["STOP"] in case and sums(case) == 0 for case in o[3:])
rec("D2 a flooded unit that asked for costs ends the routine, so the unit after it gets no summary; outlet types 3, 4, 7 and 8 stop the run", ok_d2,
    first_flooded=dict(headings=heads(o[0]), summaries=sums(o[0])), second_flooded=dict(headings=heads(o[1]), summaries=sums(o[1])),
    note="unit 1 flooded: heading for unit 1, the flood message, nothing for unit 2")

# ---- D3
o = tstcst_c([(300.0, [unit(istout=k, storf=6000., qpump=q, dton=12.)]) for k, q in ((1, 0.), (2, 0.), (6, 4.), (9, 0.), (9, 4.))])
pump = lambda case: [[fl(x) for x in l[2:]] for l in case if len(l) > 1 and l[1] == "2"]
ok_d3 = pump(o[0]) == [] and pump(o[1]) == [] and len(pump(o[2])) == 1 and abs(pump(o[2])[0][0] - 5.0) < 1e-6 and abs(pump(o[2])[0][1] - 16.0) < 1e-6 \
        and len(pump(o[3])) == 1 and math.isinf(pump(o[3])[0][0]) and len(pump(o[4])) == 1 and abs(pump(o[4])[0][0] - 5.0) < 1e-6 and all(sums(c) == 1 for c in o)
z = tstcst_c([(300.0, [unit(istout=9, storf=0., qpump=0., dton=0.)])])
ok_d3 &= len(pump(z[0])) == 1 and math.isnan(pump(z[0])[0][0])
rec("D3 outlet type 9 (weir and orifice) gets the two pump lines: STORF over QPUMP*DT, with a QPUMP no card of that type reads", ok_d3,
    type6=pump(o[2])[0], type9_qpump_zero=[str(x) for x in pump(o[3])[0]], type9_all_zero=[str(x) for x in pump(z[0])[0]],
    note="type 6: %.1f steps to empty; type 9 with QPUMP = 0: %s (STORF 6,000 cu ft) or %s (STORF 0)" % (pump(o[2])[0][0], pump(o[3])[0][0], pump(z[0])[0][0]))

# ---- D4
def stmts(name): return {l[72:80].strip(): re.sub(r"\s+", "", l[:72]) for l in (FOR / (name + ".f")).read_text(errors="replace").split("\n") if l.strip() and l[:1] not in "C*"}
inf, tc, tr = stmts("INFIL"), stmts("TSTCST"), stmts("TSTRDT")
qp = [t for t, s in tr.items() if "QPUMP(KSTOR)" in s and s.startswith(("2600READ", "READ"))]
ctst = (CDIR / "TSTCST.c").read_text()
ok_d4 = inf["INFI 44"] == "NY=((NY2-NY1)*(NX-NX1))/30+NY1" and inf["INFI 60"] == "NY=((NY2-NY1)*(NX-NX1))/30+NY1" and inf["INFI 71"] == "IF(NDXDAY(I).GT.750)GOTO160" and inf["INFI 73"] == "160MFREZ=I" \
        and inf["INFI 75"] == "IF(NDYUD.LE.MFREZ)GOTO200" and inf["INFI 82"] == "MLTBE=I" and inf["INFI 90"] == "185MLTEN=I" and inf["INFI 20"] == "IF(GINFIL)10,10,50" and inf["INFI102"] == "50QINF=GINFIL" \
        and inf["INFI100"] == "40QINF=RINFIL+SINFIL+DINFIL" and tc["TSTC 45"] == "GOTO(8000,8000,901,901,4600,4600,901,901),K" and tr["TSTR150"] == "GOTO(2100,2200,906,906,906,2600,906,906,2900),K" \
        and tc["TSTC 36"] == "IF(IFLOOD(KSTOR).EQ.1)GOTO902" and tc["TSTC 90"] == "902WRITE(6,692)" and tc["TSTC 93"] == "9999RETURN" and tc["TSTC 53"] == "4600DTMORE(KSTOR)=STORF(KSTOR)/(QPUMP(KSTOR)*DT)" \
        and qp == ["TSTR182"] and ctst.count("case 8:  goto L901;") == 1 and "case 9" not in ctst and re.search(r"case 8:  goto L901;\s*\}\s*(/\*.*?\*/\s*)*L4600:", ctst, re.S) is not None
rec("D4 the cards as the report quotes them; QPUMP is read on one card, TSTR182, for outlet type 6; the C has the same eight cases and falls into L4600", bool(ok_d4), qpump_read_on=qp, note="INFI 20-102, TSTC 36-93, TSTR150, TSTR182")

(H / "melt_results.json").write_text(json.dumps(R, indent=1))
print("melt and storage-cost checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
