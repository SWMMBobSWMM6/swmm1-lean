"""functional_check.py : stage 24.  The conduits with a functional flow-area curve
(checks/functional_port.py, a float64 port of FIRST, PSI, DPSI, DEPTH, RADH and NEWTON; not the engine).
Y1  each DPSI card against the slope of its PSI card, by central difference
Y2  the same with the three repaired cards
Y3  PSI and DEPTH join at their breakpoints and reach 1 at ALPHA = 1
Y4  NEWTON with the cards as printed and with the repaired cards
Y5  in the basket-handle arch with C1 = 0 the error is multiplied by about -9 a pass"""
import json, math, pathlib, random, sys
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import functional_port as F
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
SHAPES = {"rectangular 4 x 6": (2, 4.0, 6.0, 0.0), "rectangular 6 x 4": (2, 6.0, 4.0, 0.0),
          "basket-handle, walls 3, width 4": (10, 3.0, 4.0, 0.0), "basket-handle, walls 1, width 6": (10, 1.0, 6.0, 0.0),
          "triangular bottom 6 x 4, triangle 2": (11, 6.0, 4.0, 2.0), "triangular bottom 5 x 8, triangle 1": (11, 5.0, 8.0, 1.0),
          "round bottom 4 x 5, radius 3": (12, 4.0, 5.0, 3.0), "round bottom 2 x 6, radius 5": (12, 2.0, 6.0, 5.0)}
def junction(s):
    return {2: 0.0, 10: s.g3 / s.afull if s.nt == 10 else 0, 11: (s.g3 * s.g2 / 2) / s.afull if s.nt == 11 else 0, 12: s.p6 / s.afull if s.nt == 12 else 0}[s.nt]
def slope(s, a, h=1e-6): return (s.psi(a + h) - s.psi(a - h)) / (2 * h)
def ratios(s, lo, hi, n=40):
    out = []
    for i in range(n):
        a = lo + (hi - lo) * (i + 0.37) / n
        if s.nt == 12 and a < junction(s):                                   # stay off the table points, where the slope jumps
            alf = a * s.afull / (F.PI_CARD * s.g3 * s.g3)
            if abs(alf / 0.02 - round(alf / 0.02)) < 0.02: continue
        s.psi(a); card = s.dpsi(a); out.append(card / slope(s, a))
    return out

# ---- Y1, Y2
tab, tab2 = {}, {}
for nm, (nt, g1, g2, g3) in SHAPES.items():
    for rep, T in ((False, tab), (True, tab2)):
        s = F.Shape(nt, g1, g2, g3, repaired=rep); j = junction(s); am = F.ALFMAX[nt]
        T[nm] = dict(type=nt, junction=j, chain_factor=(s.afull / (F.PI_CARD * g3 * g3) if nt == 12 else None))
        if nt != 2: T[nm]["lower"] = ratios(s, 0.02, j - 0.01)
        T[nm]["upper"] = ratios(s, j + 0.01, (0.99 if nt == 10 else am - 0.01))
        T[nm]["above_alfmax"] = [] if nt == 10 else ratios(s, am + 0.002, 0.998, 6)
def rng(v): return (min(v), max(v))
ok1 = True; rows1 = []
for nm, t in tab.items():
    lo = rng(t["lower"]) if "lower" in t else None; up = rng(t["upper"]); nt = t["type"]
    rows1.append(dict(shape=nm, type=nt, lower=lo, upper=up, above_alfmax=rng(t["above_alfmax"]) if t["above_alfmax"] else None, chain_factor=t["chain_factor"]))
    near1 = lambda r: r is None or (abs(r[0] - 1) < 0.01 and abs(r[1] - 1) < 0.01)
    if nt in (2, 11): ok1 &= near1(lo) and near1(up)
    if nt == 10: ok1 &= near1(lo) and abs(up[0] - 0.1) < 0.002 and abs(up[1] - 0.1) < 0.002
    if nt == 12: ok1 &= abs(lo[0] * t["chain_factor"] - 1) < 0.01 and abs(lo[1] * t["chain_factor"] - 1) < 0.01 and up[0] < 0.8 and up[1] < 1.0
    if t["above_alfmax"]: ok1 &= near1(rng(t["above_alfmax"]))
rec("Y1 DPSI is the slope of PSI for types 2 and 11; one tenth of it in the basket-handle arch; off in both parts of type 12", ok1, rows=rows1,
    note="; ".join("%s: %s" % (r["shape"].split(",")[0].split(" ")[0] + " " + str(r["type"]), "upper %.3f to %.3f" % r["upper"]) for r in rows1 if r["type"] in (10, 12)))
ok2 = all(abs(x - 1) < 0.01 for t in tab2.values() for k in ("lower", "upper", "above_alfmax") for x in t.get(k, []))
rec("Y2 with DPSI 67, 80 and 83 repaired every card is the slope of its PSI card", ok2,
    worst=max(abs(x - 1) for t in tab2.values() for k in ("lower", "upper", "above_alfmax") for x in t.get(k, [])), note="eight sections, within 1 percent")

# ---- Y3
rows3 = []; ok3 = True
for nm, (nt, g1, g2, g3) in SHAPES.items():
    s = F.Shape(nt, g1, g2, g3); j = junction(s); am = F.ALFMAX[nt]; e = 1e-7
    r = dict(shape=nm, psi_at_1=s.psi(1.0), depth_at_1=s.depth(1.0))
    if nt != 2: r["psi_jump_at_junction"] = abs(s.psi(j + e) - s.psi(j - e)) / s.psi(j); r["depth_jump_at_junction"] = abs(s.depth(j + e) - s.depth(j - e))
    if nt != 10: r["psi_jump_at_alfmax"] = abs(s.psi(am + e) - s.psi(am - e))
    rows3.append(r)
    ok3 &= abs(r["psi_at_1"] - 1) < 1e-5 and abs(r["depth_at_1"] - 1) < 1e-5 and r.get("psi_jump_at_junction", 0) < 0.012 and r.get("psi_jump_at_alfmax", 0) < 1e-4
    if nt in (10, 11): ok3 &= r["depth_jump_at_junction"] < 0.002
# type 12 reads the circular depth table in its arc: the two wrong entries of finding 64 reach it when the arc is a small part of its circle
import route_port as RP
def depth_step_12(g1, g2, g3):
    s = F.Shape(12, g1, g2, g3); j = junction(s); return abs(s.depth(j + 1e-7) - s.depth(j - 1e-7)), j * s.afull / (F.PI_CARD * g3 * g3)
step_a, alf_a = depth_step_12(4.0, 5.0, 3.0); step_b, alf_b = depth_step_12(2.0, 6.0, 5.0)
saved = list(F.DN1); F.DN1[3], F.DN1[4] = RP.DN_REPAIRED[3], RP.DN_REPAIRED[4]
step_b_repaired, _ = depth_step_12(2.0, 6.0, 5.0); F.DN1[:] = saved
ok3 &= step_a < 0.012 and step_b > 0.2 and step_b_repaired < 0.012
rec("Y3 PSI and DEPTH join at their breakpoints and reach 1 at ALPHA = 1, except DEPTH of type 12 where its arc meets the wrong circular entries", ok3, rows=rows3,
    round_bottom_depth_step=dict(arc_share_of_circle=[alf_a, alf_b], printed_table=[step_a, step_b], with_the_two_entries_repaired=step_b_repaired),
    note="largest step in PSI %.2f percent; DEPTH of the round bottom with an arc at %.3f of its circle steps by %.3f, and by %.4f with the two entries of finding 64 repaired" %
         (100 * max(r.get("psi_jump_at_junction", 0) for r in rows3), alf_b, step_b, step_b_repaired))

# ---- Y4
C1S = [0.0, 0.1, 0.3, 1.0, 3.0]
def newton_trial(nt, g1, g2, g3, repaired, lo, hi, n=400, seed=24):
    random.seed(seed); s = F.Shape(nt, g1, g2, g3, repaired=repaired); out = {}
    for c1 in C1S:
        okc = fail = wrong = passes = 0
        for _ in range(n):
            astar = random.uniform(lo, hi); c2 = -s.psi(astar) - c1 * astar
            a0 = 0.2 if c1 == 0 else min(0.99, max(0.01, astar + random.uniform(-0.1, 0.1)))      # FIND 47 starts at 0.2; ROUTE starts at the old area
            a, ps, kf, np_ = s.newton(a0, c1, c2); passes += np_
            if kf == 2: fail += 1
            elif abs(ps + c1 * a + c2) < 2e-3 * (1 + c1): okc += 1
            else: wrong += 1
        out["%g" % c1] = dict(found=okc, gave_up=fail, wrong=wrong, passes=passes / n)
    return out
rows4 = []
for nm in ("rectangular 4 x 6", "basket-handle, walls 3, width 4", "basket-handle, walls 1, width 6", "triangular bottom 6 x 4, triangle 2", "round bottom 4 x 5, radius 3", "round bottom 2 x 6, radius 5"):
    nt, g1, g2, g3 = SHAPES[nm]; s0 = F.Shape(nt, g1, g2, g3); j = junction(s0)
    for part, (lo, hi) in (("lower", (0.02, max(0.03, j - 0.01))), ("upper", (j + 0.01, 0.94))):
        if nt == 2 and part == "lower": continue
        rows4.append(dict(shape=nm, type=nt, part=part, card=newton_trial(nt, g1, g2, g3, False, lo, hi), repaired=newton_trial(nt, g1, g2, g3, True, lo, hi)))
arch = [r for r in rows4 if r["type"] == 10 and r["part"] == "upper"]
ok4 = all(v["wrong"] == 0 for r in rows4 for k in ("card", "repaired") for v in r[k].values()) and all(v["gave_up"] == 0 and v["passes"] < 9 for r in rows4 for v in r["repaired"].values()) \
      and all(r["card"][c]["gave_up"] >= 340 for r in arch for c in ("0", "0.1", "0.3")) and all(r["card"]["3"]["gave_up"] == 0 for r in arch) \
      and all(v["gave_up"] == 0 and v["passes"] < 9 for r in rows4 if r["type"] in (2, 11) for v in r["card"].values())
rec("Y4 with DPSI 67 as printed NEWTON gives up in the basket-handle arch unless C1 is large; it never returns a wrong root", ok4, rows=rows4, cases_per_cell=400,
    note="arch, C1 = 0 / 0.1 / 0.3: gave up in " + "; ".join("%d / %d / %d of 400" % tuple(r["card"][c]["gave_up"] for c in ("0", "0.1", "0.3")) for r in arch))

# ---- Y5
s = F.Shape(10, 3.0, 4.0, 0.0); astar = 0.8; c2 = -s.psi(astar); a = astar + 1e-5; errs = [a - astar]
for _ in range(3):
    ps = s.psi(a); d = (ps + c2) / s.dpsi(a); a -= d; errs.append(a - astar)
fac = [errs[i + 1] / errs[i] for i in range(3)]
rec("Y5 in the arch with C1 = 0 each pass multiplies the error by about -9", all(abs(f + 9) < 0.2 for f in fac), errors=errs, factors=fac,
    note="factors %.2f, %.2f, %.2f" % tuple(fac))
(H / "functional_results.json").write_text(json.dumps(R, indent=1))
print("functional conduit checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
