"""trcost_check.py : stage 31.  Storage Block: the treatment cost summary TRCOST, and the pump-start cards of the
storage element run as compiled code.

Five routines run as compiled C, the f2c translations of the cards, unchanged, with a stand-in f2c.h and
stand-ins for the input and output routines: TRCOST.c (checks/trcost_c), and TSTORG.c with TINTRP.c, TPLUGS.c
and TSROUT.c (checks/tstorg_c).
H1  a port of TRCOST gives the costs the compiled C prints
H2  the capital recovery factor, the yearly charges and the totals
H3  the pumping stations: the head, and the power charge
H4  capital cost against plant size at the nineteen module sizes
H5  level codes off their lists: bypassed by TREAT, priced by TRCOST
H6  the scrapers and the fine screens
H7  alum
H8  the cost index: blank index cards, and the two 'other' costs based on Worcester 1940
H9  no tributary area; the year of the model
H10 the cards (text), Fortran and C
J1  the compiled TSTORG gives what the stage 21 port gives on that stage's pumped basin
J2  the compiled TSTORG against the port on random hydrographs
J3  the division at TSTO112 with the inflow the same two steps running
J4  the cards (text)
Plant sizes, prices, basins and hydrographs are chosen for the test; none is from a 1971 deck."""
import json, math, pathlib, random, re, subprocess, sys, tempfile
from fractions import Fraction as Fr
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import trcost_port as T, tstorage_port as TS
ROOT = H.parent; FOR = ROOT / "engine_all" / "fortran"; CDIR = ROOT / "engine_all" / "c"
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
random.seed(1971)
tmp = pathlib.Path(tempfile.mkdtemp()); exe_t, exe_s = tmp / "trcost", tmp / "tstorg"
subprocess.run(["cc", "-O0", "-w", "-I", str(H / "trcost_c"), "-o", str(exe_t), str(H / "trcost_c" / "harness_trcost.c"), str(H / "trcost_c" / "storage.c"), "-lm"], check=True)
objs = []
for f in ("TINTRP", "TSROUT", "TPLUGS"):
    subprocess.run(["cc", "-O0", "-w", "-I", str(H / "tstorg_c"), "-c", str(CDIR / (f + ".c")), "-o", str(tmp / (f + ".o"))], check=True); objs.append(str(tmp / (f + ".o")))
subprocess.run(["cc", "-O0", "-w", "-I", str(H / "tstorg_c"), "-o", str(exe_s), str(H / "tstorg_c" / "harness_tstorg.c")] + objs + [str(H / "tstorg_c" / "storage.c"), "-lm"], check=True)
def run(c): return T.parse(subprocess.run([str(exe_t)], input=T.text(c), capture_output=True, text=True).stdout)
MOD = [5., 10., 15., 20., 25., 30., 35., 50., 75., 100., 125., 150., 200., 250., 300., 350., 400., 450., 500.]     # TRTD155-173
def plant(**kw):
    q = kw.pop("q", 50.); return T.case(qmod=q, qdesyn=q * 1.547, **kw)

# ---- H1
worst = 0.0; n = 0
for i in range(400):
    it = [random.choice((11, 12)), random.choice((21, 22)), random.choice((31, 32, 33, 34, 35)), random.choice((41, 42, 43)), random.choice((51, 52)), random.choice((61, 62)), random.choice((71, 72))]
    c = plant(q=random.choice(MOD + [random.uniform(1, 600)]), itreat=it, istor=random.choice((1, 2)), icl2=random.choice((0, 1)), modyr=random.randint(1970, 1980), ratepc=random.choice((0., 5., 7., 10.)),
              nyrs=random.choice((0, 10, 25, 40)), sitef=random.choice((0., 1., 1.2)), head1=random.uniform(0, 120), head2=random.uniform(0, 120), nscrn=random.randint(2, 6), scrcap=random.uniform(50, 300),
              tsurfa=random.uniform(1e3, 2e5), ovrsed=random.uniform(500, 3000), volcon=random.uniform(1e4, 5e5), stormx=random.uniform(1e4, 1e6), cpcuyd=random.uniform(5, 50), aplan=random.uniform(1e3, 1e5),
              triba=random.uniform(50, 5000), ucland=random.choice((0., 15000.)), ucpowr=random.choice((0., 0.03)), uccl2=random.choice((0., 0.25)), ucpoly=random.choice((0., 1.5)), ucalum=random.choice((0., 0.05)))
    o = run(c); p = T.trcost(c); n += 1
    assert o["flags"] == ["END"] and len(o["rows"]) == 7
    got = sum(o["rows"], []) + o["sub"] + o["tot"] + o["per_acre"] + [o["land"], o["crf"]]; want = sum(p["rows"], []) + p["sub"] + p["tot"] + p["per_acre"] + [p["land"], p["crf"]]
    worst = max(worst, max(abs(a - b) / max(1.0, abs(b)) for a, b in zip(got, want)))
    if o["screens"]: worst = max(worst, max(abs(a - b) / max(1.0, abs(b)) for a, b in zip(o["screens"], [p["screens"][k] for k in ("capsc", "clasc", "annsc", "alasc", "bmsc", "othsc")])))
rec("H1 a port of TRCOST gives every printed cost of the compiled TRCOST.c", worst < 2e-5, cases=n, largest_relative_difference=worst, note="%d plants; largest relative difference %.1e" % (n, worst))

# ---- H2
c = plant(itreat=[12, 22, 33, 43, 52, 62, 72], ratepc=0., nyrs=0, icl2=1); o = run(c)
crf_def = 0.07 * 1.07 ** 25 / (1.07 ** 25 - 1)
ok2 = abs(o["crf"] - crf_def) < 1e-6 and all(abs(r[2] - r[0] * crf_def) <= 2e-5 * r[0] and abs(r[3] - r[1] * 0.07) <= 2e-5 * r[1] for r in o["rows"])
ok2 &= all(abs(o["sub"][i] - sum(r[i] for r in o["rows"])) <= 2e-6 * abs(o["sub"][i]) + 1e-3 for i in range(8))
ok2 &= abs(o["tot"][0] - (o["sub"][0] + o["sub"][1])) <= 1.0 and abs(o["tot"][1] - sum(o["sub"][2:5])) <= 1.0 and abs(o["tot"][2] - sum(o["sub"][5:8])) <= 0.01 and all(abs(a * c["triba"] - b) <= 2e-6 * b for a, b in zip(o["per_acre"], o["tot"]))
c10 = plant(itreat=[12, 22, 33, 43, 52, 62, 72], ratepc=10., nyrs=10); o10 = run(c10)
ok2 &= abs(o10["crf"] - 0.10 * 1.1 ** 10 / (1.1 ** 10 - 1)) < 1e-6 and o10["crf"] > 0.10
rec("H2 the capital recovery factor is i(1+i)^n/((1+i)^n - 1), 0.0858 for the defaults of 7 percent and 25 years; equipment is charged that, land its interest; the totals add up", ok2,
    crf_default=o["crf"], crf_10_percent_10_years=o10["crf"], capital_total=o["tot"][0], note="CRF %.4f by default, %.4f for 10 percent over 10 years" % (o["crf"], o10["crf"]))

# ---- H3
a = run(plant(itreat=[11, 22, 31, 41, 51, 62, 71], head1=10., head2=200.)); lowq = run(plant(q=5., itreat=[11, 22, 31, 41, 51, 62, 71], head1=10., head2=200.))
b = run(plant(itreat=[11, 22, 31, 41, 51, 62, 71], head1=10., head2=200., waint3=4500., waint4=4400., wtrmt1=1e7))
kw = lambda h, eff: 62.4 * 50. * 1.547 * h / (550.0 * 1.341 * eff)
curve = {q: run(plant(q=q, itreat=[11, 22, 31, 41, 51, 61, 71]))["rows"][1][0] for q in (19.99, 20.01, 99.99, 100.01)}
ok3 = 0 <= a["rows"][5][0] - a["rows"][1][0] < 1.0 and a["rows"][1][0] > 300000 and abs(a["rows"][1][7] - (15 + 0.02 * kw(10., 0.7))) < 1e-3 and abs(a["rows"][5][7] - (15 + 0.02 * kw(200., 0.8))) < 1e-3 \
      and a["rows"][1][7] == b["rows"][1][7] and a["rows"][5][7] == b["rows"][5][7] and abs(curve[20.01] / curve[19.99] - 1) < 0.01 and abs(curve[100.01] / curve[99.99] - 1) < 0.001
rec("H3 a pumping station against 200 ft of head is priced within a dollar of one against 10 ft; the power charge of a storm is one hour at the design flow, whatever the storm", ok3,
    station_10_ft=a["rows"][1][0], station_200_ft=a["rows"][5][0], difference=a["rows"][5][0] - a["rows"][1][0], power_10_ft=a["rows"][1][7], power_200_ft=a["rows"][5][7],
    kilowatts_200_ft=kw(200., 0.8), jump_at_20_mgd=curve[20.01] / curve[19.99] - 1, jump_at_100_mgd=curve[100.01] / curve[99.99] - 1,
    note="50 mgd: %s dollars at 10 ft, %s at 200 ft; power charge %.2f and %.2f dollars a storm" % (format(round(a["rows"][1][0]), ","), format(round(a["rows"][5][0]), ","), a["rows"][1][7], a["rows"][5][7]))

# ---- H4
procs = [("bar racks (12)", 0, [12, 21, 31, 41, 51, 61, 71]), ("pumping (22)", 1, [11, 22, 31, 41, 51, 61, 71]), ("flotation (32)", 2, [11, 21, 32, 41, 51, 61, 71]), ("fine screens (34)", 2, [11, 21, 34, 41, 51, 61, 71]),
         ("sedimentation (35)", 2, [11, 21, 35, 41, 51, 61, 71]), ("microstrainers (42)", 3, [11, 21, 31, 42, 51, 61, 71]), ("high-rate filters (43)", 3, [11, 21, 31, 43, 51, 61, 71]),
         ("effluent screens (52)", 4, [11, 21, 31, 41, 52, 61, 71]), ("contact tank (72)", 6, [11, 21, 31, 41, 51, 61, 72])]
tab4 = {}; falls = []
for name, lvl, it in procs:
    cost = [run(plant(q=q, itreat=it, nscrn=max(2, int(q * 1.547 / 240.)), scrcap=q * 1.547 / max(2, int(q * 1.547 / 240.))))["rows"][lvl][0] for q in MOD]; tab4[name] = cost
    falls += [(name, MOD[i], MOD[i + 1], cost[i], cost[i + 1]) for i in range(len(MOD) - 1) if cost[i + 1] < cost[i]]
ms = tab4["microstrainers (42)"]; daf = {q: run(plant(q=q, itreat=[11, 21, 32, 41, 51, 61, 71]))["rows"][2][0] for q in (100.0, 100.1)}
ok4 = [f[:3] for f in falls] == [("microstrainers (42)", 20., 25.)] and abs(ms[3] - ms[5]) < 1.0 and abs(ms[4] / ms[3] - 5.0 / 6.0) < 1e-5 and daf[100.1] < 0.92 * daf[100.0]
rec("H4 over the nineteen module sizes every capital cost rises with size except microstrainers, where 25 mgd is priced below 20 mgd and 30 mgd the same as 20", ok4,
    microstrainers={"%g" % q: v for q, v in zip(MOD[:8], ms[:8])}, falls=falls, flotation_100=daf[100.0], flotation_100_1=daf[100.1],
    note="microstrainers: 20 mgd %s, 25 mgd %s, 30 mgd %s dollars" % tuple(format(round(v), ",") for v in ms[3:6]))

# ---- H5
blank = run(plant(itreat=[0] * 7)); bypass = run(plant(itreat=[11, 21, 31, 41, 51, 61, 71])); odd = run(plant(itreat=[13, 20, 36, 44, 53, 60, 79]))
tr = (FOR / "TREAT.f").read_text(errors="replace").split("\n")
def next_stmt(lines, key):
    i = next(k for k, l in enumerate(lines) if l[72:80].strip() == key)
    return next(re.sub(r"\s+", "", l[:72]) for l in lines[i + 1:] if l.strip() and l[:1] not in "C*")
after = {k: next_stmt(tr, k) for k in ("TREA379", "TREA420", "TREA440", "TREA595", "TREA649", "TREA691")}
tc_src = (FOR / "TRCOST.f").read_text(errors="replace"); tc_code = "\n".join(l[:72] for l in tc_src.split("\n") if l[:1] not in "C*"); tcc = (CDIR / "TRCOST.c").read_text()
ok5 = blank["flags"] == ["END"] and all(r[0] > 100000 for r in blank["rows"]) and all(r[0] == 0 for r in bypass["rows"]) and bypass["tot"][0] == 0 and [r[0] for r in odd["rows"]] == [r[0] for r in blank["rows"]] \
      and all(v.endswith("CALLBYPASS") for v in after.values()) and not re.search(r"GO\s*TO\s*9000", tc_code) and "goto L9000" not in tcc and "9000 WRITE(6,690)" in tc_src
rec("H5 seven blank level codes: TREAT's cards send each level to its bypass, and the cost summary prices equipment at all seven; the message for an unknown type cannot be reached", ok5,
    capital_by_level=[r[0] for r in blank["rows"]], capital_total=blank["tot"][0], all_bypassed_total=bypass["tot"][0], statement_after_each_go_to_in_treat=after,
    note="blank codes: %s dollars of equipment and land; the seven bypass codes: %s" % (format(round(blank["tot"][0]), ","), format(round(bypass["tot"][0]), ",")))

# ---- H6
o32 = run(plant(itreat=[11, 21, 32, 41, 51, 61, 71])); o33 = run(plant(itreat=[11, 21, 33, 41, 51, 61, 71])); o34 = run(plant(itreat=[11, 21, 34, 41, 51, 61, 71]))
extra = o33["rows"][2][0] - o32["rows"][2][0] - o34["rows"][2][0]
ok6 = abs(extra - 500.0 * 50.0) < 2.0 and abs(o33["screens"][0] - o34["rows"][2][0]) < 1.0 and "ADD FOR MECH. SCRAPERS IF NOT PRECEEDED BY FINE SCRE" in tc_src \
      and "      IF (ITREAT(3) .EQ. 33)  CAPCST(3) = CAPCST(3) + 500.0*QMGD        TRCO205" in tc_src and "C??   IF (ICHEM .GT. ))" in tc_src
rec("H6 the scrapers, 500 dollars a mgd, are added for code 33 (screens, then flotation) and not for code 32 (flotation alone); the comment card says the opposite", ok6,
    flotation_32=o32["rows"][2][0], screens_34=o34["rows"][2][0], both_33=o33["rows"][2][0], added_for_33=extra,
    note="50 mgd: code 33 costs %s dollars more than codes 32 and 34 together" % format(round(extra), ","))

# ---- H7
h1 = run(plant(itreat=[11, 21, 31, 43, 51, 61, 71], ucalum=0.03, alumut=50000.)); h2 = run(plant(itreat=[11, 21, 31, 43, 51, 61, 71], ucalum=3.00, alumut=5.0e6))
hi = (FOR / "HIGHRF.f").read_text(errors="replace")
ual = [l[72:80].strip() for l in tc_src.split("\n") if "UCALUM" in l[:72] and l[:1] not in "C*"]; alu = [l for l in tc_code.split("\n") if "ALUMUT" in l and "COMMON" not in l and not l.startswith("     *")]
ok7 = h1["rows"] == h2["rows"] and h1["tot"] == h2["tot"] and abs(h1["rows"][3][6] - 1500. * 1.25) < 1e-3 and ual == ["TRCO 67", "TRCO 87", "TRCO 96"] and not alu \
      and "CHEMUH = QQIN(4)*0.646*8.35*4.0*DT/1440.0" in hi and "ALUMUH = QQIN(4)*0.646*8.35*150.0*DT/1440.0" in hi
rec("H7 the price of alum is read, given a default and printed, and no cost uses it: a hundred times the price and a hundred times the alum leave every figure as it was", ok7,
    chemical_cost=h1["rows"][3][6], cards_naming_ucalum=ual, alum_over_polymer_at_default_prices=150 * 0.03 / (4 * 1.25),
    note="at the doses of HIGH126-127 and the default prices the alum would cost %.0f percent of the polymer that is charged" % (100 * 150 * 0.03 / (4 * 1.25)))

# ---- H8
z = run(plant(itreat=[12, 22, 31, 41, 52, 61, 71], ienr=[0] * 11))
y70 = run(plant(itreat=[12, 21, 31, 41, 52, 61, 71], modyr=1970)); y80 = run(plant(itreat=[12, 21, 31, 41, 52, 61, 71], modyr=1980))
ok8 = z["flags"] == ["END"] and all(r[0] == 0 for r in z["rows"][:1] + z["rows"][4:5]) and math.isnan(z["rows"][0][1]) and math.isnan(z["tot"][0]) \
      and abs(y80["rows"][0][7] - 20 - (y70["rows"][0][7] - 20) * 2400. / 1385.) < 0.05 and y70["rows"][4][7] == y80["rows"][4][7] \
      and "        OTHCST(1) = 20.0 + 0.07*WTRMT1*ENR(KENR)/250.0                  TRCO158" in tc_src and "        OTHCST(5) = 15.0 + 0.30*WTRMT5*1000.0/250.0                     TRCO331" in tc_src
rec("H8 with the index cards blank the equipment costs nothing, the land costs are not numbers, and there is no message; the screenings cost of level 1 follows the index and that of level 5 uses 1000", ok8,
    level1_capital=z["rows"][0][0], level1_land=str(z["rows"][0][1]), capital_total=str(z["tot"][0]), level1_other_1970=y70["rows"][0][7], level1_other_1980=y80["rows"][0][7], level5_other=y70["rows"][4][7],
    note="level 1 other cost %s dollars in 1970 and %s in 1980; level 5 %s in both" % (format(round(y70["rows"][0][7]), ","), format(round(y80["rows"][0][7]), ","), format(round(y70["rows"][4][7]), ",")))

# ---- H9
t0 = run(plant(itreat=[12, 21, 31, 41, 51, 61, 71], triba=0.)); e69 = run(plant(modyr=1969)); e81 = run(plant(modyr=1981)); e70 = run(plant(modyr=1970)); e80 = run(plant(modyr=1980))
ok9 = all(math.isinf(x) for x in t0["per_acre"]) and e69["flags"] == ["STOP", "END"] and e81["flags"] == ["STOP", "END"] and e70["flags"] == ["END"] and e80["flags"] == ["END"]
rec("H9 a tributary area of zero gives infinite costs per acre and no message; a year of the model outside 1970 to 1980 stops the run", ok9, per_acre=[str(x) for x in t0["per_acre"]], note="1969 and 1981 stop; 1970 and 1980 run")

# ---- H10
def stmts(name):
    out = {}
    for l in (FOR / (name + ".f")).read_text(errors="replace").split("\n"):
        if l.strip() and l[:1] not in "C*": out.setdefault(l[72:80].strip(), []).append(re.sub(r"\s+", "", l[:72]))
    return out
tcs = stmts("TRCOST"); has = lambda d, key, text: text in d.get(key, [])
ok10 = has(tcs, "TRCO 49", "CRC=(1.0+0.01*RATEPC)**NYRS") and has(tcs, "TRCO 50", "CRF=0.01*RATEPC*CRC/(CRC-1.0)") and has(tcs, "TRCO135", "GOTO(2000,1200),K") and has(tcs, "TRCO165", "GOTO(3000,2200),K") \
       and has(tcs, "TRCO191", "GOTO(4000,3200,3200,3400,3500),K") and has(tcs, "TRCO270", "GOTO(5000,4200,4300),K") and has(tcs, "TRCO308", "GOTO(6000,5200),K") and has(tcs, "TRCO339", "GOTO(7000,6200),K") \
       and has(tcs, "TRCO365", "GOTO(8000,7200),K") and has(tcs, "TRCO176", "CAPCST(2)=CAPCST(2)+(H-10.0)*(0.0017+") and has(tcs, "TRCO177", "*(ALOG10(QMGD)-0.778)*0.00095/1.824)") \
       and has(tcs, "TRCO185", "OTHCST(2)=15.00+UCPOWR*62.4*QDESYN*H/(550.0*1.341*0.7)") and has(tcs, "TRCO274", "4200CAPCST(4)=20000.0") and has(tcs, "TRCO275", "IF(QMGD.LT.25.0)CAPCST(4)=30000.0") \
       and has(tcs, "TRCO276", "CAPCST(4)=CAPCST(4)*QMGD*SITEF*ENR(KENR)/1314.0") and has(tcs, "TRCO300", "CHCOST(4)=CHEMUT(4)*UCPOLY") and has(tcs, "TRCO152", "CLACST(1)=ALAND(1)*UCLAND*ENR(KENR)/ENR(1)") \
       and has(tcs, "TRCO439", "CAPTOT=CAPTOT/TRIBA") and has(tcs, "TRCO 52", "READ(5,502)(IENR(I),I=1,11)") \
       and "case 1:  goto L2000;" in tcc and "case 2:  goto L1200;" in tcc and re.search(r"case 2:  goto L1200;\s*\}\s*(/\*.*?\*/\s*)*L1200:", tcc, re.S) is not None
rec("H10 the cards as the report quotes them, and the first computed GO TO in the C", bool(ok10), note="TRCO 49-439")

# ---- J1, J2, J3
def run_s(qin, dt, area, depmax, qpump, dstart, dstop, storo=0, bod=None):
    bdep = [float(depmax) * i / 10 for i in range(11)]; bstor = [float(area) * d for d in bdep]
    txt = "%d %r 6 %d\n%s\n%s\n%r %r 0.0 %r %r %r\n" % (len(qin), float(dt), 1 if bod else 0, " ".join(map(repr, bdep)), " ".join(map(repr, bstor)), float(depmax), float(storo), float(qpump), float(dstart), float(dstop))
    txt += "".join("%r %r\n" % (float(q), float(bod[i]) if bod else 0.0) for i, q in enumerate(qin))
    rows, msgs, flags = [], [], []
    for l in subprocess.run([str(exe_s)], input=txt, capture_output=True, text=True).stdout.split("\n"):
        w = l.split()
        if not w: continue
        if w[0] == "S": rows.append(dict(k=int(w[1]), qoust=float(w[2]), stor=float(w[3]), depth=float(w[4]), volout=float(w[5]), dstart=float(w[6]), dton=float(w[7]), iflood=int(w[8]), bodout=float(w[9]), sbod=float(w[10])))
        elif w[0] == "W": msgs.append((len(rows) + 1, [x.split("/")[1] for x in w[2:]]))
        else: flags.append(l.strip())
    return dict(rows=rows, msgs=msgs, flags=flags)
DT = Fr(300); AREA, DEPMAX, QP, DSTART, DSTOP = Fr(20000), Fr(12), Fr(10), Fr(6), Fr(2)
rise = [4, 9, 15, 22, 30, 26, 21, 17, 13, 10, 8, 6, 5, 4, 3, 2, 2, 1, 1, 1]                    # the inflow of checks/tstorage_check.py (stage 21, checks U3 to U6)
qin2 = [Fr(x) for x in rise + [1] * 12 + rise + [1] * 40]
P = TS.pumped(qin2, DT, AREA, DEPMAX, QP, DSTART, DSTOP, storo=Fr(50000)); C = run_s(qin2, DT, AREA, DEPMAX, QP, DSTART, DSTOP, storo=50000)
news_p = [(x["k"], float(x["dstart"])) for x in P["rows"] if x["note"]]; news_c = [(k, float(v[0])) for k, v in C["msgs"] if len(v) == 2]
w1 = max(abs(float(a["stor"]) - b["stor"]) / max(1000., float(a["stor"])) for a, b in zip(P["rows"], C["rows"]))
ok_j1 = P["end"] == "ran all steps" and C["flags"] == ["END"] and len(C["rows"]) == len(P["rows"]) == len(qin2) and w1 < 1e-5 and all(float(a["qoust"]) == b["qoust"] for a, b in zip(P["rows"], C["rows"])) \
        and len(news_c) == len(news_p) >= 2 and all(kp == kc and abs(dp - dc) < 1e-4 for (kp, dp), (kc, dc) in zip(news_p, news_c)) and abs(C["rows"][-1]["dstart"] - float(P["dstart"])) < 1e-4 and C["rows"][-1]["dstart"] != 6.0
rec("J1 the compiled TSTORG.c runs the stage 21 basin as that stage's port does: the same storage and pump state at every step, and the same NEW DSTART lines", ok_j1, steps=len(qin2), largest_relative_storage_difference=w1,
    new_dstart_lines=news_c, dstart_at_end=C["rows"][-1]["dstart"], dstart_on_the_card=6.0,
    note="%d steps; NEW DSTART = %s ft; DSTART ends as %.3f ft where the card gave 6" % (len(qin2), ", ".join("%.3f" % d for _, d in news_c), C["rows"][-1]["dstart"]))

agree = n = 0; ends = {}
for t in range(600):
    m = random.randint(6, 40); q = [Fr(random.randint(0, 3000), 100) for _ in range(m)]; q = [sum(q[max(0, i - 2):i + 1], Fr(0)) / len(q[max(0, i - 2):i + 1]) for i in range(m)]
    st = Fr(random.choice((0, 10000, 30000, 60000, 100000, 140000))); ds = Fr(random.choice((0, 1, 2, 4))); da = Fr(random.choice((5, 6, 9)))
    try: r = TS.pumped(q, DT, AREA, DEPMAX, QP, da, ds, storo=st)
    except TS.DivZero: continue
    c = run_s(q, DT, AREA, DEPMAX, QP, da, ds, storo=st); n += 1
    kind = r["end"].split(" at ")[0].split(" (")[0]; ends[kind] = ends.get(kind, 0) + 1
    cend = "STOP 901" if any(f.startswith("STOP 901") for f in c["flags"]) else ("flood" if any(f.startswith("FLOOD") for f in c["flags"]) else "ran all steps")
    pend = "STOP 901" if kind == "STOP 901" else ("flood" if kind in ("flooded", "message 692") else "ran all steps")
    agree += cend == pend and len(c["rows"]) >= len(r["rows"]) and all(abs(float(a["stor"]) - b["stor"]) <= 1.0 and float(a["qoust"]) == b["qoust"] for a, b in zip(r["rows"], c["rows"]))
rec("J2 on random hydrographs the compiled TSTORG.c and the port end the same way with the same storage and pump state", n >= 500 and agree >= 0.985 * n, hydrographs=n, agree=agree, endings=ends,
    note="%d of %d hydrographs agree (the port is exact, the C single precision); endings in the port: %s" % (agree, n, ", ".join("%s %d" % kv for kv in sorted(ends.items()))))

q3 = [20, 15, 15, 15, 5]; c3 = run_s(q3, DT, AREA, DEPMAX, QP, 6, 2, storo=30000)
try: TS.pumped([Fr(x) for x in q3], DT, AREA, DEPMAX, QP, Fr(6), Fr(2), storo=Fr(30000)); port_div = False
except TS.DivZero: port_div = True
qs = [20] + [15] * 60; cs = run_s(qs, DT, AREA, DEPMAX, QP, 6, 2, storo=30000); p0 = TS.pumped([Fr(x) for x in qs], DT, AREA, DEPMAX, QP, Fr(6), Fr(2), storo=Fr(30000), temporary=False)
r3 = c3["rows"]; nan_lines = [k for k, v in c3["msgs"] if len(v) == 2 and "nan" in v[0]]
ok_j3 = port_div and abs(r3[0]["dstart"] - 1.575) < 1e-5 and r3[0]["qoust"] == 10.0 and r3[1]["qoust"] == 0.0 and abs(r3[1]["volout"] - 34.0 / 9.0 * 3000.0) < 0.01 and math.isnan(r3[2]["dstart"]) and math.isinf(r3[2]["dton"]) \
        and nan_lines == [3, 4] and all(x["qoust"] == 0.0 for x in r3[2:]) and any(f.startswith("FLOOD") for f in cs["flags"]) and sum(1 for x in cs["rows"] if x["qoust"] > 0) == 1 \
        and p0["end"] == "ran all steps" and sum(1 for x in p0["rows"] if x["qoust"] > 0) > 30
rec("J3 inflow above the pump rate and the same two steps running, with the pump off: TSTO112 divides by zero; in the compiled C DSTART is then not a number, the pump cannot start, and the hours of pumping are infinite", ok_j3,
    steps=[dict(k=x["k"], inflow=q3[x["k"] - 1], pump=x["qoust"], depth=x["depth"], dstart=str(x["dstart"]), dton=str(x["dton"])) for x in r3],
    steady_run=dict(flooded_at_step=len(cs["rows"]), steps_with_pump_on=sum(1 for x in cs["rows"] if x["qoust"] > 0)),
    without_the_temporary_cards=dict(end=p0["end"], steps_with_pump_on=sum(1 for x in p0["rows"] if x["qoust"] > 0), last_depth=float(p0["rows"][-1]["depth"])),
    note="20 cfs then a steady 15 cfs into a basin below its stop level: the pump runs on 1 step and the unit floods at step %d; without the temporary cards the pump runs on %d steps and the basin ends at %.2f ft" %
         (len(cs["rows"]), sum(1 for x in p0["rows"] if x["qoust"] > 0), float(p0["rows"][-1]["depth"])))

# ---- J4
ts, st_ = stmts("TSTORG"), stmts("STRAGE"); tsc = (CDIR / "TSTORG.c").read_text()
ok_j4 = has(ts, "TSTO112", "2120FON=(QINST-QPUMP(KSTOR))/(QINST-QINSTL(KSTOR))") and has(ts, "TSTO109", "IF(QINST.GT.QPUMP(KSTOR).AND.QOUSTL(KSTOR).EQ.0.0)") and has(ts, "TSTO113", "DSTART(KSTOR)=DEPTHZ*(1.0-FON)+FON*DEPTHL(KSTOR)") \
        and has(ts, "TSTO114", "DTON(KSTOR)=DTON(KSTOR)+FON") and has(st_, "STRA 95", "2120FON=(QINST-QPUMP)/(QINST-QINSTL)") and has(stmts("TSTCST"), "TSTC 54", "DTPUMP(KSTOR)=DTON(KSTOR)-1.0+DTMORE(KSTOR)") \
        and re.search(r"fon = \(_BLNK__1\.qinst - _BLNK__1\.qpump\[_BLNK__1\.kstor - 1\]\) / \(\s*_BLNK__1\.qinst - _BLNK__1\.qinstl\[_BLNK__1\.kstor - 1\]\);", tsc) is not None
rec("J4 the cards as the report quotes them; STRAGE has the same division at STRA 95", bool(ok_j4), note="TSTO109-114, STRA 95, TSTC 54")

(H / "trcost_results.json").write_text(json.dumps(R, indent=1))
print("treatment cost and pump-start checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
