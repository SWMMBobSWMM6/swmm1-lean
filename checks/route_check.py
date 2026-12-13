"""route_check.py : stage 23.  The iteration on QFULL, on a chain of circular pipes
(checks/route_port.py, a float64 port of the cards; not the engine).
W1  a steady inflow stays steady with either depth table
W2  every step of every run satisfies the four-point continuity equation within EPSIL
W3  a smooth daily wave through 10 pipes: printed depth table against the table with the two
    entries of finding 64 set to the circle's values
W4  with the conduits flagged supercritical (no iteration) the printed table does no harm
W5  QFULL never goes below FIRST's value; four calls reach 15/16 of the way
W6  three other pipe sizes"""
import json, math, pathlib, sys
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import route_port as P
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
DT, STEPS = 300.0, 240
def wave(c, base, peak):
    qb = c.qbase
    return [qb * (base + (peak - base) * 0.5 * (1 - math.cos(2 * math.pi * k / STEPS))) for k in range(STEPS + 1)]
def run(table, dynamic=True, n=10, diam=3.0, length=300.0, slope=0.001, base=0.02, peak=0.09):
    c = P.Chain(n, diam, length, 0.013, slope, DT, depth_table=table, dynamic=dynamic)
    h = wave(c, base, peak); c.start(h[0]); out = [c.step(q) for q in h[1:]]
    return c, h[1:], out
def turns(o):
    d = [o[i + 1] - o[i] for i in range(len(o) - 1)]
    return sum(1 for i in range(len(d) - 1) if d[i] * d[i + 1] < 0)

# ---- W1 : steady inflows
def steady(table, frac, epsil=0.0001, dynamic=True, n=10):
    c = P.Chain(n, 3.0, 300.0, 0.013, 0.001, DT, depth_table=table, epsil=epsil, dynamic=dynamic); q = frac * c.qbase; c.start(q)
    for _ in range(400): o = c.step(q)
    o2 = c.step(q)
    return (o - q) / c.qbase, abs(o2 - o) / c.qbase, c.maxqfull / c.qbase - 1
fr = [i * 0.005 for i in range(1, 61)]
sw = {nm: [steady(tb, f) for f in fr] for nm, tb in (("printed", P.DN_PRINTED), ("repaired", P.DN_REPAIRED))}
tight = [steady(P.DN_PRINTED, f, epsil=1e-12) for f in fr]
gain = [(f, g[0]) for f, g in zip(fr, sw["printed"]) if abs(g[0]) > 1e-9]
bound = 10 * P.WD * 0.0001
rec("W1 a steady inflow settles; QFULL stays at its base value; for some inflows the chain passes on more than it receives",
    all(g[1] < 1e-12 and g[2] < 1e-3 for v in sw.values() for g in v) and [g[0] for g in sw["printed"]] == [g[0] for g in sw["repaired"]]
    and 0 < len(gain) < len(fr) and all(abs(g) <= bound for _, g in gain) and all(abs(g[0]) < 1e-9 for g in tight),
    inflows_tried=len(fr), inflows_with_a_gain=len(gain), gains=[dict(inflow_over_qfull=f, gain_over_qfull=g, gain_percent_of_inflow=100 * g / f) for f, g in gain],
    largest_gain_over_qfull=max(abs(g) for _, g in gain), bound_over_qfull=bound, largest_gain_with_epsil_1e_12=max(abs(g[0]) for g in tight),
    note="%d of %d steady inflows: outflow above inflow by up to %.1e of QFULL (bound 10*WD*EPSIL = %.1e); none with EPSIL = 1e-12; both depth tables the same" %
         (len(gain), len(fr), max(abs(g) for _, g in gain), bound))

# ---- W3, W2, W4, W5
cp, inn, a = run(P.DN_PRINTED); cr, _, b = run(P.DN_REPAIRED); cy, _, y = run(P.DN_PRINTED, dynamic=False)
k = max(range(STEPS), key=lambda i: abs(a[i] - b[i]))
series = [dict(step=i + 1, inflow=inn[i], printed=a[i], repaired=b[i]) for i in range(183, 203, 2)]
def made(eps):
    """Water made over the wave: outflow volume + change of storage - inflow volume (trapezoids, scheme-weighted storage)."""
    c = P.Chain(10, 3.0, 300.0, 0.013, 0.001, DT, depth_table=P.DN_REPAIRED, epsil=eps); h = wave(c, 0.02, 0.09); c.start(h[0]); v0 = c.volume()
    o = [h[0]] + [c.step(q) for q in h[1:]]
    return sum((o[i] + o[i + 1]) / 2 * DT for i in range(STEPS)) + (c.volume() - v0) - sum((h[i] + h[i + 1]) / 2 * DT for i in range(STEPS))
made_default, made_tight = made(0.0001), made(1e-12)
rec("W2 every step of every run satisfies the four-point continuity equation within EPSIL",
    max(cp.maxbox, cr.maxbox, cy.maxbox) <= 0.0001 and cp.giveups == cr.giveups == cy.giveups == 0 and cp.finda_miss == cr.finda_miss == 0
    and all(abs(sum(o) * DT - sum(inn) * DT) < 0.001 * sum(inn) * DT for o in (a, b, y)) and abs(made_tight) < 1.0 and 10 < made_default < 100,
    largest_residual_over_qfull_wd=dict(printed=cp.maxbox, repaired=cr.maxbox, flagged=cy.maxbox), water_made_cuft=dict(epsil_default=made_default, epsil_1e_12=made_tight),
    volume_in_cuft=sum(inn) * DT, volume_out_cuft=dict(printed=sum(a) * DT, repaired=sum(b) * DT, flagged=sum(y) * DT),
    note="largest residual %.1e of QFULL*WD; volume in %.0f cu ft, out %.0f (printed) and %.0f (repaired)" % (max(cp.maxbox, cr.maxbox, cy.maxbox), sum(inn) * DT, sum(a) * DT, sum(b) * DT))
rec("W3 with the printed depth table a smooth daily wave leaves the chain with oscillations",
    turns(inn) == 1 and turns(b) == 1 and turns(a) >= 10 and abs(a[k] - b[k]) / b[k] > 0.15 and cp.maxratio > 3 and cr.maxratio < 1.05,
    turning_points=dict(inflow=turns(inn), printed=turns(a), repaired=turns(b)), largest_difference=dict(step=k + 1, inflow=inn[k], printed=a[k], repaired=b[k], percent=100 * abs(a[k] - b[k]) / b[k]),
    largest_slope_ratio=dict(printed=cp.maxratio, repaired=cr.maxratio), largest_qfull_over_base=dict(printed=cp.maxqfull / cp.qbase, repaired=cr.maxqfull / cr.qbase),
    qbase=cp.qbase, series=series, calls_per_conduit_step=dict(printed=cp.calls / (10 * STEPS), repaired=cr.calls / (10 * STEPS)),
    note="turning points: inflow %d, repaired %d, printed %d; at step %d printed %.3f cfs, repaired %.3f (%.0f%%); slope used up to %.2f times the pipe's" %
         (turns(inn), turns(b), turns(a), k + 1, a[k], b[k], 100 * abs(a[k] - b[k]) / b[k], cp.maxratio))
dy = max(abs(y[i] - b[i]) / b[i] for i in range(STEPS))
rec("W4 without the iteration the printed table does no harm", turns(y) == 1 and dy < 0.02 and cy.calls == 10 * STEPS,
    turning_points=turns(y), largest_difference_from_repaired_percent=100 * dy, calls=cy.calls,
    note="conduits flagged supercritical: 1 turning point, within %.1f%% of the repaired run" % (100 * dy))
def relax_n(t, k_, q):
    for _ in range(k_): q = q + (t - q) / 2.
    return q
rec("W5 QFULL never goes below FIRST's value; four calls go 15/16 of the way",
    cp.minqfull >= cp.qbase and cr.minqfull >= cr.qbase and relax_n(26.0, 4, 10.0) == 25.0,
    min_qfull_over_base=dict(printed=cp.minqfull / cp.qbase, repaired=cr.minqfull / cr.qbase), note="smallest QFULL over base %.6f" % (cp.minqfull / cp.qbase))

# ---- W6
rows = []
for diam, length, slope in ((1.5, 200.0, 0.004), (2.0, 250.0, 0.002), (3.0, 300.0, 0.001), (4.0, 400.0, 0.0008)):
    c1_, i1, o1 = run(P.DN_PRINTED, diam=diam, length=length, slope=slope); c2_, _, o2 = run(P.DN_REPAIRED, diam=diam, length=length, slope=slope)
    kk = max(range(STEPS), key=lambda i: abs(o1[i] - o2[i]))
    rows.append(dict(diam=diam, length=length, slope=slope, flag_no=c1_.scf_no, depth_term_over_slope=diam / length * 0.26301 / slope, turns_printed=turns(o1), turns_repaired=turns(o2),
                     percent=100 * abs(o1[kk] - o2[kk]) / o2[kk], slope_ratio=c1_.maxratio, qfull_ratio=c1_.maxqfull / c1_.qbase, residual=max(c1_.maxbox, c2_.maxbox)))
rec("W6 four pipe sizes: the flatter the pipe for its size, the worse", all(r["flag_no"] and r["turns_repaired"] == 1 and r["residual"] <= 0.0001 for r in rows)
    and all((r["turns_printed"] >= 5 and r["percent"] > 5) == (r["depth_term_over_slope"] > 1) for r in rows) and rows[0]["turns_printed"] == 1, rows=rows,
    note="; ".join("%.1f ft at %.4f: %d turning points, %.0f%%" % (r["diam"], r["slope"], r["turns_printed"], r["percent"]) for r in rows))

# ---- W7 : answers accepted from another segment
share = cp.from_other_segment / cp.accepted
rec("W7 the upward search accepts some answers from a segment that does not hold them", 0 < share < 0.5 and cp.maxbox > 0.5e-4 and cp.maxbox <= 1e-4,
    accepted=cp.accepted, from_another_segment=cp.from_other_segment, share=share, segments_tried_per_call=cp.tried / cp.calls, largest_residual_over_qfull_wd=cp.maxbox,
    note="%d of %d answers (%.0f%%); largest residual %.2e against EPSIL = 1e-4; %.1f segments tried a call" % (cp.from_other_segment, cp.accepted, 100 * share, cp.maxbox, cp.tried / cp.calls))
# ---- W8 : one conduit in exact rationals, no iteration on QFULL
from fractions import Fraction as Fr
import shape_tables as ST
QX = ST.tables()["QNORM"][1]; DAX = Fr(1, 50); WX = Fr(55, 100)
def x_table(alpha):
    L = min(int(alpha / DAX) + 1, 50); return QX[L - 1] + (alpha - (L - 1) * DAX) / DAX * (QX[L] - QX[L - 1])
def x_finda(ps):
    for i in range(1, 51):
        if ps <= QX[i]: return (i - 1) * DAX + (ps - QX[i - 1]) / (QX[i] - QX[i - 1]) * DAX
def x_solve(c1, c2, eps):
    for i in range(1, 51):                                               # upward from segment 1 (IOLD = 1)
        sl = (QX[i] - QX[i - 1]) / DAX
        if sl + c1 == 0: continue
        al = (-QX[i - 1] - c2 + sl * (i - 1) * DAX) / (sl + c1)
        if al > 1 or al < 0: continue
        ps = x_table(al)
        if abs(ps + c1 * al + c2) <= eps: return al, ps, i, min(int(al / DAX) + 1, 50)
def x_steady(frac, eps, steps=40, qf=Fr(21), af=Fr(7), dxdt=Fr(1)):
    """Returns (outflow - inflow, residual of the last answer, QFULL, answer taken from another segment, last change of outflow, box identity held)."""
    c1 = af / qf * dxdt; q1 = frac * qf; a1 = x_finda(frac) * af; a2, q2 = a1, q1; ident = True
    for _ in range(steps):
        c2 = ((1 - WX) * q2 - (1 - WX) * q1 - WX * q1 + dxdt * ((1 - WX) * a1 - (1 - WX) * a1 - WX * a2)) / qf / WX
        al, ps, i, L = x_solve(c1, c2, eps); r = ps + c1 * al + c2
        a2n, q2n = al * af, ps * qf
        ident &= WX * (q2n - q1) + (1 - WX) * (q2 - q1) + dxdt * WX * (a2n - a2) == qf * WX * r        # rout_box_residual, exactly
        last = abs(q2n - q2); a2, q2 = a2n, q2n
        if last == 0: break
    return q2 - q1, r, qf, i != L, last, ident
xs = [x_steady(Fr(i, 400), Fr(1, 10000)) for i in range(1, 400)]
xg = [x for x in xs if abs(x[0]) > Fr(1, 10 ** 9)]
x0 = [x_steady(Fr(i, 400), Fr(0)) for i in range(1, 400, 7)]
rec("W8 in exact arithmetic a settled conduit gains QFULL*WD times the residual of its answer",
    all(x[5] and abs(x[1]) <= Fr(1, 10000) for x in xs) and len(xg) > 0 and all(x[3] and x[4] < Fr(1, 10 ** 9) and abs(x[0] - x[2] * WX * x[1]) < Fr(1, 10 ** 8) for x in xg)
    and all(x[0] == 0 and x[5] for x in x0),
    inflows=len(xs), with_a_gain=len(xg), largest_gain_over_qfull=float(max(abs(x[0] / x[2]) for x in xg)), all_gains_from_another_segment=all(x[3] for x in xg),
    gains_positive=sum(1 for x in xg if x[0] > 0), bound_over_qfull=float(WX * Fr(1, 10000)),
    note="%d of %d steady inflows settle with outflow different from inflow, each on an answer taken from the segment below; largest %.2e of QFULL (bound WD*EPSIL = %.2e); none with EPSIL = 0" %
         (len(xg), len(xs), float(max(abs(x[0] / x[2]) for x in xg)), float(WX * Fr(1, 10000))))
(H / "route_results.json").write_text(json.dumps(R, indent=1))
print("QFULL iteration checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
