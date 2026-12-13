"""highrf_check.py : stage 26.  HIGHRF, the high-rate filter (treatment level 4, option 43) of the Storage Block.

HIGHRF and TRLINK are run as compiled C: engine_all/c/HIGHRF.c and TRLINK.c are the f2c translations of the
cards, unchanged, compiled with a stand-in f2c.h (checks/highrf_c).  checks/highrf_port.py is a double-precision
port used where a card has to be changed; Z1 ties it to the compiled C.
Z1  the port follows the compiled C step by step
Z2  the cards (text): one 659.0 among six 695.0, five cards with 10.0 minutes, where SBOD, SREFF1, OPRA and BIG are stored
Z3  one storm at the six accepted time steps: the first run agrees, the later ones do not
Z4  bed and flow accounts of the solids in the first run; SREFF1 after a backwash
Z5  BOD in the backwash water counts the backwash steps only
Z6  an inflow below the backwash rate gives a negative effluent
Z7  the summary of TRLINK: the 10**12 that protects the minimum becomes the maximum and fills the average
Z8  the design cards, the two head-loss thresholds and the length of a backwash
All numbers of the filter (OPRAMA, HM, SQM, the storms) are chosen for the test; none is from a 1971 deck."""
import json, pathlib, random, re, struct, subprocess, sys, tempfile
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import highrf_port as F
ROOT = H.parent; FOR = ROOT / "engine_all" / "fortran"; CDIR = ROOT / "engine_all" / "c"
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
random.seed(1971)
tmp = tempfile.mkdtemp(); exe = pathlib.Path(tmp) / "highrf_c"
subprocess.run(["cc", "-O0", "-w", "-I", str(H / "highrf_c"), "-o", str(exe), str(H / "highrf_c" / "harness.c"), str(CDIR / "TRLINK.c"), str(H / "highrf_c" / "storage.c"), "-lm"], check=True)
f32 = lambda x: struct.unpack("<f", struct.pack("<f", x))[0]
COLS = ["qqou", "scou", "bcou", "qqrm", "scrm", "bcrm", "bdou", "ssou", "bdrm", "ssrm", "warm", "waou", "qqin5", "bcin5", "scin5"]
ENDC = ["qqrmmx", "bcrmmx", "scrmmx", "qqrmt", "bcrmt", "scrmt", "qqrmmn", "bcrmmn", "scrmmn"]

def run_c(cases):
    """cases: list of (par, steps); par = dict(n, ua, opm, hm, sqm, se, be, dt); steps = [(qqin, scin, bcin)]"""
    txt = "".join("%d %r %r %r %r %r %r %r %r %d\n" % (p["n"], p["ua"], p["opm"], p["hm"], p["sqm"], p["se"], p["be"], 10.0 / p["dt"], p["dt"], len(st))
                  + "".join("%r %r %r\n" % s for s in st) for p, st in cases)
    out = subprocess.run([str(exe)], input=txt, capture_output=True, text=True, check=True).stdout.split("\n")
    res, rows = [], []
    for ln in out:
        w = ln.split()
        if ln.startswith("STEP"): rows.append(dict(zip(COLS, (f32(float(x)) for x in w[2:]))))
        elif ln.startswith("END"): res.append((rows, dict(zip(ENDC, (f32(float(x)) for x in w[1:]))))); rows = []
    assert len(res) == len(cases)
    return res
def run_port(p, steps, **sw):
    f = F.Filter(p["n"], p["ua"], p["opm"], p["hm"], p["sqm"], p["se"], p["be"], p["dt"], **sw)
    return [f.step(*s) for s in steps]
def params(qdes, opm, hm, sqm, dt, ichemh=0):
    n, ua, se, be = F.design(qdes, opm, ichemh)
    return dict(n=n, ua=f32(ua), opm=f32(opm), hm=f32(hm), sqm=f32(sqm), se=f32(se), be=f32(be), dt=dt, qdes=qdes)
def bw(r): return r["qqrm"] > 0
def cycles(rows):
    """lists of indices of consecutive backwash steps"""
    out, cur = [], []
    for k, r in enumerate(rows):
        if bw(r): cur.append(k)
        elif cur: out.append(cur); cur = []
    if cur: out.append(cur)
    return out
DTS = (10.0, 5.0, 2.5, 2.0, 1.0, 0.5)

# ---- Z1
def storm(p, nsteps):
    q = p["qdes"]; pk = random.uniform(0.5, 1.0) * q; tp = random.uniform(0.15, 0.5) * nsteps; out = []
    for k in range(nsteps):
        x = k / tp; shape = x * 2.718281828 ** (1 - x)
        out.append((f32(max(0.02 * q, min(q, pk * shape * random.uniform(0.9, 1.1)))), f32(random.uniform(60, 400)), f32(random.uniform(30, 300))))
    return out
cases = []
while len(cases) < 300:
    dt = random.choice(DTS); p = params(random.uniform(40, 700), random.uniform(8, 30), random.uniform(8, 20), random.uniform(0.5, 6), dt, random.choice((0, 1)))
    st = storm(p, random.randint(60, 240)); pr = run_port(p, st)
    if any(0 < r["near"] < 1e-4 for r in pr): continue                    # a head within 1e-4 of a threshold: single and double precision may part
    cases.append((p, st, pr))
res = run_c([(p, st) for p, st, _ in cases]); worst = 0.0; nstep = nbw = 0; ok1 = True
for (p, st, pr), (rows, end) in zip(cases, res):
    for a, b in zip(pr, rows):
        nstep += 1; nbw += bw(b)
        for c in COLS[:12]:
            d = abs(a[c] - b[c]) / max(1.0, abs(a[c])); worst = max(worst, d)
        ok1 &= (a["state"] in (4320, 4330)) == bw(b)
    mx = max(r["bcrm"] for r in pr); mn = min(r["bcrm"] for r in pr); tot = sum(r["scrm"] for r in pr)
    ok1 &= abs(end["bcrmmx"] - mx) <= 2e-4 * mx and abs(end["bcrmmn"] - mn) <= 2e-4 * mn and abs(end["scrmt"] - tot) <= 2e-4 * tot
ok1 &= worst < 2e-4 and nbw > 500
rec("Z1 the port gives what the compiled C gives, step by step", ok1, storms=len(cases), steps=nstep, backwash_steps=nbw, largest_relative_difference=worst,
    note="%d storms, %s steps (%s of them backwash), largest relative difference %.1e" % (len(cases), format(nstep, ","), format(nbw, ","), worst))

# ---- Z2
def stmts(name): return [(l[72:80].strip(), l[:72]) for l in (FOR / (name + ".f")).read_text(errors="replace").split("\n") if l.strip() and l[:1] not in "C*"]
hs = stmts("HIGHRF")
def cards(pat): return [t for t, s in hs if re.search(pat, s.replace(" ", ""))]
c659, c695 = cards(r"/659\.0\)"), cards(r"/695\.0\)")
ten, dtc = cards(r"\(10\.0/1440\.0\)"), cards(r"\(OPRA/6\d\d\.0\)\*8\.35\*\(DT/1440\.0\)")
sbod, sreff1, opra, big = cards(r"^\d*SBOD="), cards(r"^\d*SREFF1="), cards(r"^\d*OPRA="), cards(r"=BIG$")
chigh = (CDIR / "HIGHRF.c").read_text()
ok2 = c659 == ["HIGH 65"] and c695 == ["HIGH 41", "HIGH 58", "HIGH 76", "HIGH 81", "HIGH 92", "HIGH105"] and ten == ["HIGH 65", "HIGH 76", "HIGH 81", "HIGH 92", "HIGH105"] \
      and dtc == ["HIGH 41", "HIGH 58"] and sbod == ["HIGH 26", "HIGH 66", "HIGH114"] and sreff1 == ["HIGH 80"] and opra == ["HIGH 40", "HIGH 57", "HIGH104"] \
      and big == ["HIGH 50", "HIGH 51", "HIGH 94", "HIGH 95", "HIGH108", "HIGH109"] and chigh.count("659.f") == 1 and chigh.count("695.f") == 6
pr659 = run_port(cases[0][0], cases[0][1]); pr695 = run_port(cases[0][0], cases[0][1], c695=True)
rat = [a["bcrm"] / b["bcrm"] for a, b in zip(pr659, pr695) if a["state"] in (4320, 4330)]
ok2 &= len(rat) > 0 and all(abs(x - 695.0 / 659.0) < 1e-12 for x in rat) and all(a["scrm"] == b["scrm"] and a["qqou"] == b["qqou"] for a, b in zip(pr659, pr695))
rec("Z2 HIGH 65 divides by 659.0 where six cards divide by 695.0; five cards carry 10.0 minutes; SBOD, SREFF1, OPRA and BIG are stored where the report says", ok2,
    c659=c659, c695=c695, ten_minutes=ten, dt_cards=dtc, sbod=sbod, sreff1=sreff1, opra=opra, big=big, bcrm_ratio=695.0 / 659.0,
    note="BCRM as printed over BCRM with 695.0: %.4f on every backwash step; nothing else changes" % (695.0 / 659.0))

# ---- Z3
BASE = dict(qdes=100.0, opm=24.0, hm=15.0, sqm=4.0)
def steady(dt, hours=6.0, q=100.0): return [(q, 200.0, 100.0)] * int(round(hours * 60 / dt))
tab3 = []
for dt in DTS:
    p = params(dt=dt, **BASE); st = steady(dt); rows, end = run_c([(p, st)])[0]; cy = cycles(rows)
    rp = run_port(p, st, use_dt=True); cyr = cycles(rp)
    tab3.append(dict(dt=dt, first_start_min=cy[0][0] * dt, second_start_min=(cy[1][0] * dt if len(cy) > 1 else None), backwashes=len(cy),
                     backwash_water_cuft=sum(r["warm"] for r in rows), scrm_first=rows[cy[0][0]]["scrm"], scrm_last_of_first=rows[cy[0][-1]]["scrm"],
                     repaired=dict(first_start_min=cyr[0][0] * dt, second_start_min=(cyr[1][0] * dt if len(cyr) > 1 else None), backwashes=len(cyr),
                                   scrm_last_of_first=rp[cyr[0][-1]]["scrm"])))
t10 = tab3[0]
ok3 = all(abs(t["first_start_min"] - t10["first_start_min"]) <= 10 for t in tab3) and all(tab3[i]["backwashes"] <= tab3[i + 1]["backwashes"] for i in range(5)) \
      and tab3[-1]["backwashes"] >= 2 * t10["backwashes"] and all(abs(t["repaired"]["backwashes"] - t10["backwashes"]) <= 1 for t in tab3) \
      and all(abs(t["repaired"]["second_start_min"] - t10["second_start_min"]) <= 30 for t in tab3) and tab3[-1]["scrm_last_of_first"] > 3 * t10["scrm_last_of_first"]
rec("Z3 the six time steps TRCHEK accepts: the first backwash starts at the same time, the later history depends on DT", ok3, table=tab3,
    note="backwashes in 6 h of design flow, DT = 10, 5, 2.5, 2, 1, 0.5 min: " + ", ".join(str(t["backwashes"]) for t in tab3) + "; with DT on the five cards: " + ", ".join(str(t["repaired"]["backwashes"]) for t in tab3))

# ---- Z4
ratios, shares, ncyc = [], [], 0
for p, st, pr in cases:
    bed = flow = 0.0
    for r, s in zip(pr, st):
        if r["state"] != 4310: break
        bed += r["ds"] * p["n"] * p["ua"]; flow += s[0] * s[1] * r["sreff"] * 0.646 * 8.35 * p["dt"] / 1440.0
    if flow > 0: ratios.append(bed / flow)
    prev = None
    for r in pr:
        if r["state"] == 4350 and prev in (4340,): shares.append(r["sreff1"] / p["se"]); ncyc += 1
        prev = r["state"]
const = 449.0 / (695.0 * 0.646)
ok4 = all(abs(x - const) < 1e-9 for x in ratios) and len(ratios) > 250 and all(0.25 - 1e-9 <= x <= 1 + 1e-9 for x in shares) and ncyc > 100
low = sum(1 for x in shares if x < 0.999)
rec("Z4 before the first backwash the bed is credited with what the flow loses, to 0.007 percent; after a backwash it is credited at SREFF1, set once on the last backwash step", ok4,
    first_run_ratio=const, runs_after_backwash=ncyc, with_sreff1_below_sreffh=low, lowest_share=min(shares),
    note="bed over flow in the first run: %.5f in %d storms; after a backwash SREFF1 was below SREFFH in %d of %d runs, lowest %.2f of it" % (const, len(ratios), low, ncyc, min(shares)))

# ---- Z5
p = params(dt=10.0, **BASE); st = steady(10.0); rows, end = run_c([(p, st)])[0]; cy = cycles(rows)
kk = 0.646 * 8.35 * 10.0 / 1440.0
def cyc_stats(c, start):
    seg = rows[start:c[-1] + 1]
    return dict(run_steps=c[0] - start, bcrm=[rows[k]["bcrm"] for k in c], scrm=[rows[k]["scrm"] for k in c],
                bod_removed_lb=sum(r["bdrm"] for r in seg), bod_in_backwash_lb=sum(rows[k]["bcrm"] * rows[k]["qqrm"] * kk for k in c),
                ss_removed_lb=sum(r["ssrm"] for r in seg), ss_in_backwash_lb=sum(rows[k]["scrm"] * rows[k]["qqrm"] * kk for k in c))
c1, c2 = cyc_stats(cy[0], 0), cyc_stats(cy[1], cy[0][-1] + 1)
ok5 = c2["run_steps"] > c1["run_steps"] and all(abs(a - b) < 1e-3 * a for a, b in zip(c1["bcrm"], c2["bcrm"])) and c2["scrm"][0] > 1.5 * c1["scrm"][0] \
      and all(abs(c1["bcrm"][k] - (k + 1) * c1["bcrm"][0]) < 1e-3 * c1["bcrm"][0] * (k + 1) for k in range(len(c1["bcrm"]))) \
      and c1["bod_in_backwash_lb"] < 0.6 * c1["bod_removed_lb"] and c2["bod_in_backwash_lb"] < 0.4 * c2["bod_removed_lb"] and c1["ss_in_backwash_lb"] > 0.8 * c1["ss_removed_lb"]
rec("Z5 the BOD concentration of the backwash water is the same after a short run and a long one: SBOD counts backwash steps only", ok5, first=c1, second=c2,
    note="runs of %d and %d steps before backwash: BCRM %s and %s mg/L, SCRM %s and %s mg/L; BOD in the backwash water %.0f%% and %.0f%% of the pounds removed, solids %.0f%% and %.0f%%"
         % (c1["run_steps"], c2["run_steps"], "/".join("%.0f" % x for x in c1["bcrm"]), "/".join("%.0f" % x for x in c2["bcrm"]), "/".join("%.0f" % x for x in c1["scrm"]), "/".join("%.0f" % x for x in c2["scrm"]),
            100 * c1["bod_in_backwash_lb"] / c1["bod_removed_lb"], 100 * c2["bod_in_backwash_lb"] / c2["bod_removed_lb"], 100 * c1["ss_in_backwash_lb"] / c1["ss_removed_lb"], 100 * c2["ss_in_backwash_lb"] / c2["ss_removed_lb"]))

# ---- Z6
first = cy[0][0]; st6 = [(100.0, 200.0, 100.0)] * first + [(10.0, 200.0, 100.0)] * 8
rows6, _ = run_c([(p, st6)])[0]; neg = [r for r in rows6 if r["qqou"] < 0]
qqrm = p["ua"] * 15.0 / 449.0
ok6 = len(neg) == p["n"] and all(r["ssou"] < 0 and r["bdou"] < 0 and r["qqin5"] < 0 and r["waou"] < 0 for r in neg) and abs(qqrm - 15.0 * 100.0 / (p["n"] * 24.0)) < 1e-4 \
      and all(abs(r["qqou"] - (10.0 - qqrm)) < 1e-4 for r in neg) and all(r["ssrm"] > r["ssrm"] + r["ssou"] for r in neg)
rec("Z6 an inflow below the backwash rate during a backwash gives a negative effluent flow and negative loads, passed on to level 5", ok6,
    backwash_cfs=qqrm, share_of_design=qqrm / 100.0, effluent_cfs=neg[0]["qqou"], ssou_lb=neg[0]["ssou"], bdou_lb=neg[0]["bdou"], steps=len(neg),
    note="backwash rate %.2f cfs = %.1f%% of design; inflow 10 cfs: effluent %.2f cfs, %.2f lb of solids and %.2f lb of BOD out, on %d steps" % (qqrm, 100 * qqrm / 100.0, neg[0]["qqou"], neg[0]["ssou"], neg[0]["bdou"], len(neg)))

# ---- Z7
nb = sum(1 for r in rows if bw(r)); nd = len(rows); BIGF = f32(1e12)
quiet = [(20.0, 200.0, 100.0)] * 36; rowsq, endq = run_c([(p, quiet)])[0]
ok7 = end["bcrmmx"] == BIGF and end["scrmmx"] == BIGF and end["bcrmt"] >= 0.999 * (nd - nb) * BIGF and end["scrmt"] >= 0.999 * (nd - nb) * BIGF \
      and abs(end["bcrmmn"] - min(r["bcrm"] for r in rows)) < 1e-6 * end["bcrmmn"] and end["bcrmmn"] < 1e4 and end["scrmmn"] < 1e5 \
      and not any(bw(r) for r in rowsq) and endq["bcrmmx"] == endq["bcrmmn"] == BIGF and abs(endq["bcrmt"] / 36 - BIGF) < 1e-3 * BIGF and len("%.1f" % 1e12) > 12
rec("Z7 TRLINK's summary of the level 4 removal: maximum 10**12, average near 10**12, minimum the lowest backwash value", ok7,
    steps=nd, backwash_steps=nb, bod=dict(maximum=end["bcrmmx"], average=end["bcrmt"] / nd, minimum=end["bcrmmn"]), ss=dict(maximum=end["scrmmx"], average=end["scrmt"] / nd, minimum=end["scrmmn"]),
    no_backwash=dict(maximum=endq["bcrmmx"], average=endq["bcrmt"] / 36, minimum=endq["bcrmmn"]), columns_needed=len("%.1f" % 1e12),
    note="%d steps, %d of them backwash: BOD maximum %.3g, average %.3g, minimum %.1f mg/L; F12.1 has 12 columns and 10**12 needs %d" % (nd, nb, end["bcrmmx"], end["bcrmt"] / nd, end["bcrmmn"], len("%.1f" % 1e12)))

# ---- Z8
ok8 = True; ns = set()
for i in range(1, 4001):
    q = i * 0.5; n, ua, se, be = F.design(q, 24.0); ns.add(n)
    ok8 &= n >= 4 and n % 2 == 0 and q / n <= 62.0 + 1e-9 and abs(449.0 * q / (n * ua) - 24.0) < 1e-9
tc = stmts("TRCHEK"); acc = [float(m.group(1)) for t, s in tc for m in [re.search(r"ABS\(DT-([\d.]+)\)", s.replace(" ", ""))] if m]
hrfd = [t for t, s in tc if s.replace(" ", "").endswith("HRFD=10.0/DT")]
lens = {}
for dt in DTS:
    pp = params(dt=dt, **BASE); rr, _ = run_c([(pp, steady(dt))])[0]; lens[dt] = sorted({len(c) for c in cycles(rr)[:-1]})
pr8 = run_port(p, st); trig = [(r["S"], r["state"]) for k, r in enumerate(pr8) if r["state"] in (4310, 4350) and k + 1 < len(pr8) and pr8[k + 1]["state"] == 4320]
ok8 &= sorted(acc) == sorted(DTS) and hrfd == ["TRCH112"] and all(lens[dt] == [int(10.0 / dt) * p["n"]] for dt in DTS) and all((10.0 / dt) == int(10.0 / dt) for dt in DTS) \
       and trig[0][1] == 4310 and trig[1][1] == 4350 and trig[1][0] > 1.5 * trig[0][0] and abs(0.9 * 3 / 4 - 0.675) < 1e-12
rec("Z8 the design cards give an even number of units, four or more, at OPRAMA at the design flow; a backwash lasts ten minutes a unit at every accepted DT; the first backwash starts at a lower head than the later ones", ok8,
    units_seen=sorted(ns), accepted_dt=sorted(acc), backwash_steps={str(k): v for k, v in lens.items()}, solids_at_first_trigger=trig[0][0], solids_at_second_trigger=trig[1][0],
    note="backwash steps at DT = 10 ... 0.5: %s; bed at the first and second trigger %.2f and %.2f lb/sq ft (SQM = 4)" % (", ".join(str(lens[dt][0]) for dt in DTS), trig[0][0], trig[1][0]))

(H / "highrf_results.json").write_text(json.dumps(R, indent=1))
print("high-rate filter checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
