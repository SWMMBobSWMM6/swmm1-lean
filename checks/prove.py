#!/usr/bin/env python3
"""Check every theorem STATEMENT of Swmm1/*.lean with a prover other than Lean.

This is a check that does not depend on Lean. (The first version of the project was written in a
session without Lean, and this script was then the only check; the files have since compiled under
Lean 4.24.0.) For each theorem it either

  z3     asks the Z3 SMT solver to refute the statement over ALL real (or integer) values and gets
         "unsat" (no counterexample exists). Unknown functions (g, V, E) are uninterpreted in Z3,
         with exactly the hypotheses the Lean statement gives them.
  sympy  reduces the difference of the two sides to 0 symbolically.
  exact  evaluates the statement in exact rational/integer arithmetic over a stated finite range
         (used for statements about lists and loops, which Z3 does not do by itself), and for
         statements proved by induction also proves the induction step with z3.

It then compares the set of names checked with the set of `theorem` names in the Lean files and
fails if they differ. The statements here are re-typed by hand from the Lean; Lean proves its own.
"""
import itertools, json, pathlib, random, re, sys, time
from fractions import Fraction as Fr
import sympy as sp
import z3
import model as M

HERE = pathlib.Path(__file__).parent
R = {}          # name -> dict(kind, ok, detail)

def reg(name, kind, ok, detail=""):
    assert name not in R, name
    R[name] = dict(kind=kind, ok=bool(ok), detail=detail)

def refute(hyps, concl, timeout=60000):
    s = z3.Solver(); s.set("timeout", timeout)
    for h in hyps: s.add(h)
    s.add(z3.Not(concl))
    r = s.check()
    return r == z3.unsat, str(r)

def Z(name, hyps, concl, note="all reals"):
    ok, r = refute(hyps, concl)
    reg(name, "z3", ok, "%s: %s" % (note, r))

def RV(names): return z3.Reals(names)
If, And, Or, Not, Implies = z3.If, z3.And, z3.Or, z3.Not, z3.Implies

# ---------------------------------------------------------------- Loops
rng = range(0, 41)
reg("trips_agree", "exact", all(M.tripsF66(a, b, s) == M.tripsC(a, b, s) for a in rng for b in rng for s in rng if a <= b), "a,b,s in 0..40 (68,921 triples, those with a<=b)")
reg("trips_differ", "exact", all(M.tripsF66(a, b, s) == 1 and M.tripsC(a, b, s) == 0 for a in rng for b in rng for s in rng if b < a), "a,b,s in 0..40, those with b<a")
n = z3.Int("n")
Z("blockM_pos", [n >= 1], (n + 99) / 100 >= 1, "all integers")
N = 200000
reg("steps_F_eq_C", "exact", all(M.stepsF(k) == M.stepsC(k) for k in range(1, N + 1)), "NSTEP = 1..200,000")
reg("stepsC_eq", "exact", all(M.stepsC(k) == ((k - 1) // M.blockM(k) + 1) * M.blockM(k) for k in range(1, N + 1)), "NSTEP = 1..200,000")
n, Mm, q, r, p = z3.Ints("n M q r p")
ok1, _ = refute([n >= 1, Mm >= 1, p + r == n - 1, r >= 0, r < Mm], And(n <= p + Mm, p + Mm < n + Mm))   # p = M*q
ok2 = all(k <= ((k - 1) // m + 1) * m < k + m for k in range(1, 801) for m in range(1, 801))
reg("block_bounds", "z3+exact", ok1 and ok2, "z3 on the division identity n-1 = M*q + r (all integers); also n,M = 1..800 exhaustively")
reg("steps_bounds", "exact", all(k <= M.stepsC(k) < k + M.blockM(k) for k in range(1, N + 1)), "NSTEP = 1..200,000")
reg("steps_exact_small", "exact", all(M.stepsC(k) == k for k in range(1, 101)), "NSTEP = 1..100, the whole range of the theorem")
EX = {"Loops": [M.stepsC(101) == 102, M.stepsC(250) == 252, M.stepsC(350) == 352, M.stepsF(101) == 102,
                M.stepsC(100) == 100, M.stepsC(1000) == 1000, M.stepsC(1002) == 1012]}

# ---------------------------------------------------------------- Tributary
rows = [list(t) for L in range(0, 6) for t in itertools.product((0, 1, 2), repeat=L)]
full = lambda row: all(s > 0 for s in row)
free = lambda row: any(s == 0 for s in row)
reg("place_full", "exact", all(M.place(7, row) is None for row in rows if full(row)), "all rows of length 0..5 over {0,1,2} (364 rows)")
reg("place_free", "exact", all(M.place(7, row) is not None for row in rows if free(row)), "same rows")
pairs = [(g, i) for g in rows for i in rows]
reg("wire_fallthrough", "exact", all(M.wire(ng, 7, g, i) == M.INLET for g, i in pairs if full(g) and free(i) for ng in (0, 1, 3)), "all pairs of such rows (132,496), NGOTO in {0,1,3}")
reg("wire_error", "exact", all(M.wire(ng, 7, g, i) == M.ERROR for g, i in pairs if full(g) and full(i) for ng in (0, 1, 3)), "same")
reg("wire_no_error", "exact", all(M.wire(ng, 7, g, i) != M.ERROR for g, i in pairs if free(i) for ng in (0, 1, 3)), "same")
reg("wire_gutter", "exact", all(M.wire(ng, 7, g, i) == M.GUTTER for g, i in pairs if free(g) for ng in (1, 3)), "same, NGOTO in {1,3}")
EX["Tributary"] = [M.feed(list(range(1, 22)), [0] * 10, [0] * 10) == [M.GUTTER] * 10 + [M.INLET] * 10 + [M.ERROR]]

# ---------------------------------------------------------------- Wshed (z3 terms)
def z285(d, ri, rl, dt): return (d + (ri - rl) * dt, z3.RealVal(0), rl)
def z280(d, ri, rl, dt, war, de):
    w = (ri - rl) * war - (d + de - d) * war / dt
    a = z285(d, ri, rl, dt)
    return tuple(If(w > 0, x, y) for x, y in zip((d + de, w, rl), a))
def z220(d, s, ri, rl, dt, war, de):
    a, b = z285(d, ri, rl, dt), z280(d, ri, rl, dt, war, de)
    return tuple(If((ri - rl) * dt + d <= s, x, y) for x, y in zip(a, b))
def z215(d, s, ri, rl, dt, war, de):
    a = z220(d, s, ri, rl, dt, war, de)
    b = (z3.RealVal(0), z3.RealVal(0), ri + d / dt)
    return tuple(If((ri - rl) * dt + d > 0, x, y) for x, y in zip(a, b))
def zbal(d, war, ri, dt, o): return war * (o[0] - d) + o[1] * dt == (ri - o[2]) * dt * war
d, s, ri, rl, dt, war, de = RV("d s ri rloss delt war del")
Z("at285_balance", [], zbal(d, war, ri, dt, z285(d, ri, rl, dt)))
Z("at280_balance", [dt != 0], zbal(d, war, ri, dt, z280(d, ri, rl, dt, war, de)))
Z("at220_balance", [dt != 0], zbal(d, war, ri, dt, z220(d, s, ri, rl, dt, war, de)))
Z("at215_balance", [dt != 0], zbal(d, war, ri, dt, z215(d, s, ri, rl, dt, war, de)))
Z("at285_wflo", [], z285(d, ri, rl, dt)[1] == 0)
Z("at280_wflo_nonneg", [], z280(d, ri, rl, dt, war, de)[1] >= 0, "all reals (delt = 0 included: z3 leaves x/0 unconstrained)")
Z("at220_wflo_nonneg", [], z220(d, s, ri, rl, dt, war, de)[1] >= 0)
Z("at215_wflo_nonneg", [], z215(d, s, ri, rl, dt, war, de)[1] >= 0)
Z("at285_rloss", [], z285(d, ri, rl, dt)[2] == rl)
Z("at280_rloss", [], z280(d, ri, rl, dt, war, de)[2] == rl)
Z("at220_rloss", [], z220(d, s, ri, rl, dt, war, de)[2] == rl)
Z("at215_loss_limited", [dt > 0], z215(d, s, ri, rl, dt, war, de)[2] <= rl)
Z("at215_depth_nonneg_no_newton", [(ri - rl) * dt + d <= s], z215(d, s, ri, rl, dt, war, de)[0] >= 0)
Z("at280_depth", [(ri - rl) * war - (d + de - d) * war / dt > 0], z280(d, ri, rl, dt, war, de)[0] == d + de)
a, pp, zz = RV("a p z")
Z("war_tile", [], a * pp / 10000 * (100 - zz) + a * (100 - pp) / 100 + a * pp / 10000 * zz == a)
x, y, aa, bb = RV("x y a b")
zaif = lambda e, n_, z_, p_: If(e < 0, n_, If(e == 0, z_, p_))
Z("aif_two_way", [], zaif(aa - bb, x, x, y) == If(aa <= bb, x, y))

# ---------------------------------------------------------------- Newton
zclip = lambda v: If(v < 0, 0, v)
Z("clip0_nonneg", [], zclip(x) >= 0)
Z("clip0_mono", [x <= y], zclip(x) <= zclip(y))
g = z3.Function("g", z3.RealSort(), z3.RealSort())
wcon, qq, A, B, rr = RV("wcon q a b r")
def zF(delr): return delr - dt * (wcon * g(zclip(d - s + delr / 2)) + qq)
def mono(u, v):   # the instances of "g does not decrease" that the proof needs
    xu, xv = zclip(d - s + u / 2), zclip(d - s + v / 2)
    return [Implies(xu <= xv, g(xu) <= g(xv)), Implies(xv <= xu, g(xv) <= g(xu))]
Z("wF_strict_mono", mono(A, B) + [wcon <= 0, dt >= 0, A < B], zF(A) < zF(B), "all reals, g any non-decreasing function")
Z("wF_root_unique", mono(A, B) + [wcon <= 0, dt >= 0, zF(A) == 0, zF(B) == 0], A == B, "all reals, g any non-decreasing function")
Z("wF_at_supply", [g(zclip(d - s + qq * dt / 2)) >= 0, wcon <= 0, dt >= 0], zF(qq * dt) >= 0, "all reals, g any non-negative function")
Z("root_le_supply", mono(rr, qq * dt) + [g(zclip(d - s + qq * dt / 2)) >= 0, wcon <= 0, dt >= 0, zF(rr) == 0], rr <= qq * dt, "all reals, g non-decreasing and non-negative")
Z("root_when_clipped", [g(0) == 0, d - s + rr / 2 <= 0, zF(rr) == 0], rr == qq * dt, "all reals, g(0) = 0")
Z("root_negative_depth", mono(rr, -d) + [wcon <= 0, dt >= 0, zF(-d) > 0, zF(rr) == 0], d + rr < 0, "all reals, g any non-decreasing function")
Z("root_nonneg_depth", mono(rr, -d) + [wcon <= 0, dt >= 0, zF(-d) <= 0, zF(rr) == 0], d + rr >= 0, "all reals, g any non-decreasing function")
p53 = z3.Function("p53", z3.RealSort(), z3.RealSort()); p23 = z3.Function("p23", z3.RealSort(), z3.RealSort())
F0 = 0 - dt * (wcon * p53(zclip(d - s + z3.RealVal(1) / 2 * 0)) + qq)
D0 = 1 - dt * (z3.RealVal(83333333) / 100000000 * wcon * p23(zclip(d - s + z3.RealVal(1) / 2 * 0)))
Z("pass1_dry", [p53(0) == 0, p23(0) == 0, d <= s], 0 - F0 / D0 == qq * dt, "all reals, any power functions with value 0 at 0")
Z("planeImperv_balance", [dt != 0], zbal(d, war, ri, dt, z220(d, s, ri, z3.RealVal(0), dt, war, de)), "all reals, for every Newton result")
Z("planePerv_balance", [dt != 0], zbal(d, war, ri, dt, z215(d, s, ri, rl, dt, war, de)), "all reals, for every Newton result")

# ---------------------------------------------------------------- Ledger
d1, d2, d3 = RV("d1 d2 d3")
zw1 = a * pp / 10000 * (100 - zz); zw2 = a * (100 - pp) / 100; zw3 = a * pp / 10000 * zz
zPr = lambda u, v: u * a * pp / 10000 * (100 - zz) + v * (100 - pp) / 100
zTr = lambda u, v, w_: u * zw1 + v * zw2 + w_ * zw3
Z("sumst_defect", [], zTr(d1, d2, d3) - zPr(d1, d2) == d2 * (100 - pp) / 100 * (a - 1) + d3 * zw3)
Z("sumst_plane1_ok", [], zPr(d1, 0) == zTr(d1, 0, 0))
ok = True
for perv in (True, False):
    o = (z215 if perv else z220)(d, s, ri, rl, dt, war, de)
    ok &= refute([dt != 0], zbal(d, war, ri, dt, o))[0]
reg("planeOut_balance", "z3", ok, "all reals, both kinds of plane")
sr, si, so = RV("sumr sumi sumoff")
ok = True
for perv in (True, False):
    o = (z215 if perv else z220)(d, s, ri, rl, dt, war, de)
    after = (sr + ri * dt * war) - (si + o[2] * dt * war) - (so + o[1] * dt) - war * o[0]
    ok &= refute([dt != 0], after == sr - si - so - war * d)[0]
reg("step_conserves", "z3", ok, "all reals, both kinds of plane, every Newton result")
random.seed(1971)
def rfr(lo, hi, den=1000): return Fr(random.randint(int(lo * den), int(hi * den)), den)
okrun, nruns = True, 0
for trial in range(400):
    perv = trial % 2 == 0
    s_, dt_, war_ = rfr(0, 0.02), rfr(0.1, 600), rfr(1, 5000)
    L0 = (rfr(0, 0.05), rfr(0, 9), rfr(0, 9), rfr(0, 9)) if trial % 4 < 2 else (Fr(0),) * 4
    L = L0
    for k in range(60):
        L = M.stepLedger(perv, s_, dt_, war_, L, (rfr(0, 0.0001, 10**7), rfr(0, 0.0001, 10**7), rfr(-0.02, 0.02, 10**5)))
    okrun &= M.unaccounted(war_, L) == M.unaccounted(war_, L0); nruns += 1
reg("run_conserves", "z3+exact", ok and okrun, "induction step = step_conserves (z3, all reals); plus %d random 60-step runs in exact rationals, difference exactly 0" % nruns)
reg("run_from_dry", "z3+exact", ok and okrun, "same runs; half of them start dry with empty totals")
stT, stP = RV("stTrue stPrinted")
Z("error_is_defect", [sr != 0, sr - si - so == stT], (sr - si - so - stP) * 100 / sr * (sr / 100) == stT - stP)

# ---------------------------------------------------------------- Gutter
V = z3.Function("V", z3.RealSort(), z3.RealSort())
g0, qsur, qin, dtr, dele, flow, flow0, flow1, Fv, dfull = RV("g0 qsur qin dtrial del flow flow0 flow1 F dfull")
zres = lambda o: qin * dt + qsur - o[1] * dt - (V(o[0]) - V(g0)) - o[2]
Z("at391_exact", [], zres((g0, qin, qsur)) == 0, "all reals, any volume function V")
fl = (flow0 + flow1) / 2
Z("at390_residual", [], zres((dfull, flow1, qsur + (qin - fl) * dt)) == -(V(dfull) - V(g0)) - (flow1 - flow0) * dt / 2, "all reals, any volume function V")
Z("at390_pinned_exact", [g0 == dfull], zres((dfull, flow1, qsur + (qin - (flow1 + flow1) / 2) * dt)) == 0, "all reals, any volume function V")
Z("at380_residual", [Fv == (V(g0 + dtr) - V(g0)) + dt * (flow - qin) - qsur], zres((g0 + dele, flow, z3.RealVal(0))) == -Fv - (V(g0 + dele) - V(g0 + dtr)), "all reals, any volume function V")
L_, s_, b_, g0s, qsurs, qins, dts, dtrs, flows, dfl, xs, ys = sp.symbols("L s b g0 qsur qin delt dtrial flow dflow1 x y")
sA = lambda dd: sp.Rational(1, 2) * s_ * dd * dd + b_ * dd
sV = lambda dd: L_ * sA(dd)
sDELV = lambda d0_, dd: L_ * dd * (s_ * (d0_ + dd / 2) + b_)
sDDELV = lambda d1_: L_ * (s_ * d1_ + b_)
reg("trapDELV_exact", "sympy", sp.expand(sDELV(g0s, xs) - (sV(g0s + xs) - sV(g0s))) == 0, "polynomial identity, expands to 0")
reg("trapDDELV_exact", "sympy", sp.expand(sDELV(g0s, ys) - sDELV(g0s, xs) - (sDDELV(g0s + xs) * (ys - xs) + L_ * s_ / 2 * (ys - xs) ** 2)) == 0, "polynomial identity, expands to 0")
sF = sDELV(g0s, dtrs) + dts * (flows - qins) - qsurs
sDF = sDDELV(g0s + dtrs) + dts * dfl
sdel = dtrs - sF / sDF
sres = qins * dts + qsurs - flows * dts - (sV(g0s + sdel) - sV(g0s)) - 0
reg("trap380_residual", "sympy", sp.simplify(sres - (-sF * (dts * dfl) / sDF - L_ * s_ * sF * sF / (2 * sDF * sDF))) == 0, "rational-function identity (DF != 0), simplifies to 0")

# ---------------------------------------------------------------- Scale
nn, n2, rs, rs2, w, k = RV("n n2 rootS rootS2 w k")
c1 = lambda n_, rs_, w_, a_, p_: -(z3.RealVal(1486) / 1000 / n_) * rs_ * w_ * 100 / (a_ * p_)
c2 = lambda n_, rs_, w_, a_, p_: -(z3.RealVal(1486) / 1000 / n_) * rs_ * w_ * 100 / (a_ * (100 - p_))
Z("wcon1_width_area", [k != 0, a != 0, pp != 0, nn != 0], c1(nn, rs, k * w, k * a, pp) == c1(nn, rs, w, a, pp), "all reals with n != 0 (for n = 0 Lean's 1.486/0 = 0 makes both sides 0)")
Z("wcon2_width_area", [k != 0, a != 0, 100 - pp != 0, nn != 0], c2(nn, rs, k * w, k * a, pp) == c2(nn, rs, w, a, pp), "all reals with n != 0 (n = 0: both sides 0 in Lean)")
Z("wcon1_factor", [nn != 0, a * pp != 0], c1(nn, rs, w, a, pp) == rs / nn * (-(z3.RealVal(1486) / 1000) * w * 100 / (a * pp)), "all reals with nonzero divisors (zero divisors: both sides 0 in Lean, checked in exact arithmetic below)")
okf = all(M.wcon1(n_, Fr(3, 7), Fr(40), a_, p_) == M.rdiv(Fr(3, 7), n_) * M.rdiv(-Fr(1486, 1000) * 40 * 100, a_ * p_) for n_ in (Fr(0), Fr(13, 1000)) for a_ in (Fr(0), Fr(5)) for p_ in (Fr(0), Fr(40)))
R["wcon1_factor"]["ok"] &= okf
Z("wcon1_n_slope", [nn != 0, n2 != 0, a * pp != 0, rs / nn == rs2 / n2], c1(nn, rs, w, a, pp) == c1(n2, rs2, w, a, pp), "all reals with nonzero divisors")
o1 = z280(d, ri, rl, dt, k * war, de); o2 = z280(d, ri, rl, dt, war, de)
Z("at280_area_scale", [k > 0, dt != 0], And(o1[0] == o2[0], o1[1] == k * o2[1]), "all reals with delt != 0")
okz = all(M.at280(d_, ri_, rl_, Fr(0), k_ * w_, de_)[:2] == (M.at280(d_, ri_, rl_, Fr(0), w_, de_)[0], k_ * M.at280(d_, ri_, rl_, Fr(0), w_, de_)[1])
          for d_ in (Fr(0), Fr(1, 100)) for ri_ in (Fr(0), Fr(1, 9)) for rl_ in (Fr(0), Fr(1, 5)) for k_ in (Fr(1, 3), Fr(7)) for w_ in (Fr(-2), Fr(0), Fr(9)) for de_ in (Fr(-1, 50), Fr(1, 50)))
R["at280_area_scale"]["ok"] &= okz; R["at280_area_scale"]["detail"] += "; delt = 0 (Lean's x/0 = 0) on 96 exact cases"
E = z3.Function("E", z3.RealSort(), z3.RealSort())
wmin, wmax, dec, t, t0 = RV("wlmin wlmax decay t t0")
zh = lambda tt: If(dec * tt < 60, wmin + (wmax - wmin) / E(dec * tt), wmin)
Z("horton_flat", [wmax == wmin, E(dec * t) != 0], zh(t) == wmin, "all reals, any function E with E != 0 (E = 0: Lean's 0/0 = 0, checked in exact arithmetic)")
R["horton_flat"]["ok"] &= all(M.horton(lambda v: Fr(0), wv, wv, Fr(1, 1000), tv) == wv for wv in (Fr(0), Fr(1, 7)) for tv in (Fr(0), Fr(10), Fr(10**6)))
Z("horton_cutoff", [60 <= dec * t], zh(t) == wmin, "all reals, any function E")
Z("horton_clock", [E(dec * t + dec * t0) == E(dec * t) * E(dec * t0), E(dec * (t + t0)) == E(dec * t + dec * t0), E(dec * t) != 0, E(dec * t0) != 0,
                   dec * (t + t0) < 60, dec * t < 60], zh(t + t0) - wmin == (zh(t) - wmin) / E(dec * t0), "all reals, any E with E(a+b) = E(a)E(b) and E != 0")

# ---------------------------------------------------------------- Rain
ks, ms, ds_ = range(0, 301), range(1, 13), (1, 7, 60, 240)
ms0 = range(0, 13)      # ind_aligned and ind_in_range hold for m = 0 too (Lean: x / 0 = 0)
reg("ind_aligned", "exact", all(M.ind(dd, m * dd, k_) == 1 + M.ndiv(M.nsub(k_, 1), m) for k_ in ks for m in ms0 for dd in ds_), "k = 0..300, m = 0..12, DELT in {1,7,60,240}")
reg("ind_cell", "exact", all(M.ind(dd, m * dd, (c - 1) * m + j) == c for c in range(1, 30) for m in ms for j in range(1, m + 1) for dd in ds_), "c = 1..29, m = 1..12, j = 1..m")
reg("rains_aligned", "exact", all(M.rains(dd, m * dd, nh, k_) == (k_ <= nh * m) for k_ in range(1, 301) for m in ms for nh in range(0, 13) for dd in ds_), "k = 1..300, m = 1..12, NHISTO = 0..12")
reg("rainySteps_aligned", "exact", all(M.rainySteps(dd, m * dd, nh, n_) == min(n_, nh * m) for n_ in range(0, 121) for m in ms for nh in range(0, 13) for dd in (1, 60)), "n = 0..120, m = 1..12, NHISTO = 0..12")
reg("ind_le_succ", "exact", all(M.ind(dd, h, k_) <= nh + 1 for dd in range(1, 25) for h in range(1, 25) for nh in range(0, 9) for k_ in range(0, 80) if M.rains(dd, h, nh, k_)), "DELT, HISTOG = 1..24, NHISTO = 0..8, k = 0..79")
reg("ind_in_range", "exact", all(M.ind(dd, m * dd, k_) <= nh for m in ms0 for nh in range(0, 13) for k_ in range(1, nh * m + 1) for dd in ds_), "m = 0..12, NHISTO = 0..12, all rainy k")
cells = lambda dd: [M.cellSteps(dd, 300, 6, c, 60) for c in range(1, 7)]
EX["Rain"] = [cells(60) == [5] * 6, cells(300) == [1] * 6, cells(240) == [1, 1, 2, 1, 1, 1],
              M.rainySteps(240, 300, 6, 60) == 8 and M.cellSteps(240, 300, 6, 7, 60) == 1,
              cells(480) == [1, 0, 1, 0, 1, 1], cells(420) == [1, 0, 1, 1, 1, 0]]

# ---------------------------------------------------------------- Sfqual
P, T = RV("P T")
reff = z3.Real("reff")
okstep = refute([P >= 0, x >= 0], P * x >= 0)[0]
grid = [Fr(i, 8) for i in range(0, 17)]
reg("rpow_nonneg", "z3+exact", okstep and all(M.rpow(xv, n_) >= 0 for xv in grid for n_ in range(0, 13)), "induction step by z3 (all reals); x = 0..2 by eighths, n = 0..12 exactly")
rsym = sp.symbols("reff")
def stgs(n_): return sum((1 - rsym) ** i for i in range(0, n_ + 1))
okc = all(sp.expand(rsym * stgs(n_) - (1 - (1 - rsym) ** (n_ + 1))) == 0 for n_ in range(0, 16))
okci = refute([reff * T == 1 - P], reff * (T + P) == 1 - P * (1 - reff))[0]
reg("tgs_closed", "z3+sympy", okc and okci, "induction step by z3 (all reals); symbolic in REFF for NCLEAN = 0..15")
reg("tgs_ceiling", "z3+exact", refute([reff * T == 1 - P, P >= 0], reff * T <= 1)[0] and all(rv * M.tgs(rv, n_) <= 1 for rv in grid if rv <= 1 for n_ in range(0, 13)), "from tgs_closed and rpow_nonneg by z3; REFF = 0..1 by eighths, NCLEAN = 0..12 exactly")
dr = range(0, 121)
reg("nclean_pos", "exact", all(dd // c >= 1 for c in range(1, 61) for dd in dr if c < dd), "CLFREQ = 1..60, DRYDAY up to 120")
reg("sfqu89_F_eq_C", "exact", all(M.tripsF66(1, dd // c, 1) == M.tripsC(1, dd // c, 1) for c in range(1, 61) for dd in dr if c < dd), "same")
reg("totdd_flat", "exact", all(M.totdd(a_, c, Fr(23, 10), Fr(7, 10)) == M.totdd(b2, c, Fr(23, 10), Fr(7, 10)) for c in range(1, 16) for a_ in range(c + 1, 61) for b2 in range(c + 1, 61) if a_ // c == b2 // c), "CLFREQ = 1..15, DRYDAY up to 60, DD = 2.3, REFF = 0.7")
dds, rfs = sp.symbols("dd reff")
reg("totdd_first_cycle", "sympy+exact", all(sp.expand(c * dds * (1 + (1 - rfs)) - c * dds * (2 - rfs)) == 0 for c in range(1, 16)) and
    all(M.totdd(dd, c, Fr(23, 10), rv) == c * Fr(23, 10) * (2 - rv) for c in range(1, 16) for dd in range(c + 1, 2 * c) for rv in grid), "symbolic in DD and REFF; CLFREQ = 1..15 exactly")
reg("totdd_ceiling", "exact", all(rv * M.totdd(dd, c, ddv, rv) <= c * ddv for c in range(1, 12) for dd in range(c + 1, 80) for ddv in (Fr(0), Fr(7, 10), Fr(46, 10)) for rv in grid if rv <= 1), "CLFREQ = 1..11, DRYDAY up to 79, REFF = 0..1 by eighths (rests on tgs_ceiling)")
raw, c, rem, dtq = RV("raw c remdd dt")
zpop = If(raw >= c * rem, c * rem, raw)
Z("popss_le_cap", [], zpop <= c * rem)
Z("remdd_keeps_tenth", [c <= z3.RealVal(9) / 10, rem >= 0], rem / 10 <= rem - zpop)
zc = If(c - z3.RealVal(25) / 10000 * dtq < z3.RealVal(25) / 100, z3.RealVal(25) / 100, c - z3.RealVal(25) / 10000 * dtq)
Z("cNext_range", [dtq >= 0, c <= z3.RealVal(9) / 10], And(zc >= z3.RealVal(25) / 100, zc <= z3.RealVal(9) / 10))
Z("tape_rate_times_dt", [dtq != 0], raw / dtq * dtq == raw)
Sv = z3.Real("S")
okt = refute([dtq != 0, Sv * dtq == T], (x / dtq + Sv) * dtq == x + T)[0]
okt2 = all(M.sumRat([v / dv for v in vs]) * dv == M.sumRat(vs) for dv in (Fr(1), Fr(5), Fr(3, 2)) for vs in ([], [Fr(1, 3)], [rfr(0, 50) for _ in range(40)]))
reg("tape_sum", "z3+exact", okt and okt2, "induction step by z3 (all reals); lists of 0, 1 and 40 loads exactly")
reg("printback_agree", "exact", all(M.printbackF(u, ni) == M.printbackC(u, ni) for u in range(0, 400) for ni in range(2, 60)), "NUSTEP = 0..399, NINLTS = 2..59")
reg("printback_one_inlet", "exact", all(M.printbackC(u, 1) == u and M.printbackF(u, 1) == u + M.nsub(u, 1) for u in range(0, 5000)), "NUSTEP = 0..4999")
EX["Sfqual"] = [[dd // 7 for dd in range(8, 15)] == [1, 1, 1, 1, 1, 1, 2], M.printbackC(6, 1) == 6 and M.printbackF(6, 1) == 11]

# ---------------------------------------------------------------- Transport
wd_, wt_, dxdt_, afull_, qfull_, a1n_, q1n_, alpha_, ps_, dpsi_, dd_ = RV("wd wt dxdt afull qfull a1n q1n alpha ps dpsi d")
oa1, oa2, oq1, oq2 = RV("oa1 oa2 oq1 oq2")
O = (oa1, oa2, oq1, oq2)
zbox = lambda o, n_: wd_ * (n_[3] - n_[2]) + (1 - wd_) * (o[3] - o[2]) + dxdt_ * (wt_ * (n_[1] - o[1]) + (1 - wt_) * (n_[0] - o[0]))
zc1 = afull_ / qfull_ * dxdt_ * wt_ / wd_
zc2 = ((1 - wd_) * oq2 - (1 - wd_) * oq1 - wd_ * q1n_ + dxdt_ * ((1 - wt_) * a1n_ - (1 - wt_) * oa1 - wt_ * oa2)) / qfull_ / wd_
NEWL = (a1n_, alpha_ * afull_, q1n_, ps_ * qfull_)
Z("rout_box_residual", [qfull_ != 0, wd_ != 0], zbox(O, NEWL) == qfull_ * wd_ * (ps_ + zc1 * alpha_ + zc2), "all reals, any PSI value")
Z("rout_box_exact", [qfull_ != 0, wd_ != 0, ps_ + zc1 * alpha_ + zc2 == 0], zbox(O, NEWL) == 0, "all reals, any PSI value")
Z("rout_newton_exit", [qfull_ != 0, wd_ != 0, dpsi_ + zc1 != 0, dd_ == (ps_ + zc1 * alpha_ + zc2) / (dpsi_ + zc1)], zbox(O, NEWL) == qfull_ * wd_ * (dd_ * (dpsi_ + zc1)), "all reals")
psi = z3.Function("psi", z3.RealSort(), z3.RealSort()); c1v, c2v = RV("c1 c2")
Z("rout_root_unique", [Implies(A <= B, psi(A) <= psi(B)), Implies(B <= A, psi(B) <= psi(A)), c1v > 0, psi(A) + c1v * A + c2v == 0, psi(B) + c1v * B + c2v == 0], A == B, "all reals, any non-decreasing PSI")
Z("rout_keep_old", [], zbox(O, (a1n_, oa2, q1n_, oq2)) == oq2 - wd_ * q1n_ - (1 - wd_) * oq1 + dxdt_ * (1 - wt_) * (a1n_ - oa1))
Z("rout_set_full", [], zbox(O, (a1n_, afull_, q1n_, qfull_)) == wd_ * (qfull_ - q1n_) + (1 - wd_) * (oq2 - oq1) + dxdt_ * (wt_ * (afull_ - oa2) + (1 - wt_) * (a1n_ - oa1)))
Z("rout_set_zero", [], zbox(O, (a1n_, z3.RealVal(0), q1n_, z3.RealVal(0))) == -(wd_ * q1n_) + (1 - wd_) * (oq2 - oq1) + dxdt_ * ((1 - wt_) * (a1n_ - oa1) - wt_ * oa2))
Z("rout_pass_upstream", [], zbox(O, (a1n_, a1n_, q1n_, q1n_)) == (1 - wd_) * (oq2 - oq1) + dxdt_ * (a1n_ - wt_ * oa2 - (1 - wt_) * oa1))
av, qv = RV("av qv")
Z("rout_steady_exact", [], zbox((av, av, qv, qv), (av, av, qv, qv)) == 0)
na1, na2, nq1, nq2 = RV("na1 na2 nq1 nq2"); NN_ = (na1, na2, nq1, nq2)
zwvol = lambda l: wt_ * l[1] + (1 - wt_) * l[0]
znet = lambda o, n_: wd_ * (n_[3] - n_[2]) + (1 - wd_) * (o[3] - o[2])
okbs = refute([], zbox(O, NN_) == znet(O, NN_) + dxdt_ * (zwvol(NN_) - zwvol(O)))[0]
reg("box_split", "z3", okbs, "all reals: unsat")
okrr, nr = True, 0
for trial in range(300):
    wdv, wtv, dxv = (Fr(55, 100), Fr(55, 100), rfr(0.1, 20)) if trial % 2 else (rfr(0.1, 1), rfr(0, 1), rfr(0.1, 20))
    lv = [tuple(rfr(0, 30) for _ in range(4)) for _ in range(random.randint(0, 40))]
    o_ = tuple(rfr(0, 30) for _ in range(4))
    okrr &= M.sumBox(wdv, wtv, dxv, o_, lv) == M.sumNet(wdv, o_, lv) + dxv * (M.wvol(wtv, M.lastLvl(o_, lv)) - M.wvol(wtv, o_)); nr += 1
reg("rout_run", "z3+exact", okbs and okrr, "induction step = box_split (z3, all reals); %d random runs of 0 to 40 steps in exact rationals" % nr)
Sb, Sn, Vd = RV("sumBox sumNet volChange")
reg("rout_run_conserves", "z3+exact", okbs and okrr and refute([Sb == Sn + dxdt_ * Vd, Sb == 0], dxdt_ * Vd == -Sn)[0], "from rout_run by z3")
# the definitions against each other in exact arithmetic (model.py mirror of the Lean)
okm = True
for trial in range(200):
    wdv, wtv, dxv, af, qf, a1v, q1v, al, pv = [rfr(0.1, 9) for _ in range(9)]
    o_ = tuple(rfr(0, 9) for _ in range(4))
    okm &= M.box(wdv, wtv, dxv, o_, M.routCommit(af, qf, a1v, q1v, al, pv)) == qf * wdv * (pv + M.routC1(wdv, wtv, dxv, af, qf) * al + M.routC2(wdv, wtv, dxv, qf, o_, a1v, q1v))
R["rout_box_residual"]["ok"] &= okm; R["rout_box_residual"]["detail"] += "; also 200 exact-rational cases through checks/model.py"

# ---------------------------------------------------------------- Quality
c1q, ci1, ci2, v1q, v2q, q11, q12, q21, q22, p3q, d1q, d2q, sq, c2q, dtt = RV("c1 cin1 cin2 v1 v2 q11 q12 q21 q22 p3 d1 d2 s c2 dt")
def zmix(p3_, d1_, d2_, s_): return (c1q * (v1q * (p3_ - d1_ - d2_) - q21) + ci1 * q11 + ci2 * q12 + d2_ * s_ * (v1q + v2q)) / (v2q * (p3_ + d1_ + d2_) + q22)
Z("qual_mix_balance", [v2q * (p3q + d1q + d2q) + q22 != 0, c2q == zmix(p3q, d1q, d2q, sq)],
  p3q * (v2q * c2q - v1q * c1q) == ci1 * q11 + ci2 * q12 - c1q * q21 - c2q * q22 - (d1q + d2q) * (v1q * c1q + v2q * c2q) + d2q * sq * (v1q + v2q))
Z("qual_mix_conservative", [dtt != 0, v2q * (2 / dtt) + q22 != 0, c2q == zmix(2 / dtt, 0, 0, 0)],
  v2q * c2q - v1q * c1q == dtt / 2 * (ci1 * q11 + ci2 * q12 - c1q * q21 - c2q * q22))
Z("qual_mix_nonneg", [c1q >= 0, ci1 >= 0, ci2 >= 0, q11 >= 0, q12 >= 0, v1q >= 0, v2q >= 0, d2q >= 0, sq >= 0, v1q * (p3q - d1q - d2q) - q21 >= 0, v2q * (p3q + d1q + d2q) + q22 > 0], zmix(p3q, d1q, d2q, sq) >= 0)
tq, qq_ = RV("t q")
Z("qual_inflow_load", [qq_ != 0], tq / qq_ * qq_ == tq)
pctv, sc0, ulim = RV("pct scour0 ulimit")
bed = sc0 + pctv * tq * dtt
base = (1 - pctv) * tq + (1 - pctv) * bed / dtt
zscour = If(pctv * bed > ulim, ulim, pctv * bed); zload = If(pctv * bed > ulim, base + (pctv * bed - ulim) / dtt, base)
Z("ss_conserves", [dtt != 0], zscour - sc0 + zload * dtt == tq * dtt)
Z("ss_bed_le_cap", [], zscour <= ulim)
kk, mm, lo_, hi_, cc_ = RV("k m lo hi c")
Z("dec_piece", [kk >= 0, lo_ <= cc_, cc_ <= hi_], And(mm - kk * hi_ <= mm - kk * cc_, mm - kk * cc_ <= mm - kk * lo_))
Q = lambda a_, b_: z3.RealVal(a_) / b_
zp1 = If(cc_ <= 0, 1, If(cc_ <= Q(59, 100), 1 - Q(12471, 10000) * cc_, If(cc_ <= 2, Q(3527, 10000) - Q(1501, 10000) * cc_, If(cc_ <= 10, Q(656, 10000) - Q(656, 100000) * cc_, 0))))
Z("pct1_range", [], And(zp1 >= 0, zp1 <= 1))
pop_, dtm = RV("popss dtMin")
Z("runoff_load_into_transport", [dtm != 0], pop_ / dtm / 60 * (60 * dtm) == pop_)
Z("transport_tape_units", [], x / 60 * 60 == x)
okci = all(M.clockRun(k_, m_, n_)[0] + 60 * M.clockRun(k_, m_, n_)[1] == k_ + n_ * m_ and M.clockRun(k_, m_, n_)[0] <= 60 and (k_ + n_ * m_ < 1 or M.clockRun(k_, m_, n_)[0] >= 1)
           for k_ in range(0, 61, 3) for m_ in range(0, 61) for n_ in range(0, 150))
reg("clock_invariant", "exact", okci, "start minute 0..60 by 3, minutes per step 0..60, steps 0..149 (192,150 runs)")
reg("clock_hours", "exact", all(M.clockRun(k_, m_, n_)[1] == (k_ + n_ * m_ - 1) // 60 for k_ in range(0, 61, 3) for m_ in range(0, 61) for n_ in range(0, 150) if k_ + n_ * m_ >= 1), "same runs, those with at least one minute on the clock")
pI = z3.Int("p")
Z("clock_lags", [pI >= 1], And((pI - 1) / 60 <= pI / 60, Implies(pI % 60 == 0, (pI - 1) / 60 + 1 == pI / 60)), "all integers")
reg("clock_frozen", "exact", all(M.clockRun(k_, 0, n_) == (k_, 0) for k_ in range(0, 61) for n_ in range(0, 300)), "start minute 0..60, steps 0..299")
reg("minutes_under_a_minute", "exact", all(dv // 60 == 0 for dv in range(0, 60)), "DT = 0..59 seconds, the whole range of the theorem")
qinf_, wsum_, wv, Sv2 = RV("qinf wsum w S")
zqinf = lambda w_: qinf_ * (w_ / wsum_) / (z3.RealVal(4488) / 10)
okin = refute([wsum_ != 0], zqinf(wv) + qinf_ * (Sv2 / wsum_) / (z3.RealVal(4488) / 10) == qinf_ * ((wv + Sv2) / wsum_) / (z3.RealVal(4488) / 10))[0]
okin2 = True
for trial in range(200):
    ws_ = [rfr(0, 50) for _ in range(random.randint(0, 30))]; qv_ = rfr(0, 900); W_ = rfr(0.5, 99) if trial % 10 else Fr(0)   # OPINF = 0 too (Lean: x / 0 = 0)
    okin2 &= M.sumRat([M.qinfil(qv_, w_, W_) for w_ in ws_]) == M.rdiv(qv_ * M.rdiv(M.sumRat(ws_), W_), Fr(4488, 10))
    if M.sumRat(ws_) != 0: okin2 &= M.sumRat([M.qinfil(qv_, w_, M.sumRat(ws_)) for w_ in ws_]) == qv_ / Fr(4488, 10)
reg("infil_total", "z3+exact", okin and okin2, "induction step by z3 (all reals with OPINF != 0); 200 random lists of 0 to 30 conduits exactly, OPINF = 0 among them")
reg("infil_conserves", "z3+exact", okin and okin2 and refute([Sv2 != 0], qinf_ * (Sv2 / Sv2) / (z3.RealVal(4488) / 10) == qinf_ / (z3.RealVal(4488) / 10))[0], "from infil_total by z3; same random lists")
Z("infil_ulen_cancels", [kk != 0, wsum_ != 0], qinf_ * ((kk * wv) / (kk * wsum_)) / (z3.RealVal(4488) / 10) == zqinf(wv))
EX["Quality"] = [M.clockRun(0, 5, 12)[1] == 0 and M.clockRun(0, 5, 13)[1] == 1 and M.clockRun(0, 5, 25)[1] == 2,
                 M.clockRun(0, 60, 1)[1] == 0 and M.clockRun(0, 60, 2)[1] == 1, M.clockRun(2, 5, 11)[1] == 0 and M.clockRun(2, 5, 12)[1] == 1]
okq = True
for trial in range(300):
    a_ = [rfr(0, 9) for _ in range(13)]
    den = a_[4] * (a_[9] + a_[10] + a_[11]) + a_[8]
    if den == 0: continue
    c2_ = M.qualMix(*a_)
    c1_, i1, i2, v1_, v2_, x11, x12, x21, x22, p3_, e1_, e2_, s_x = a_
    okq &= p3_ * (v2_ * c2_ - v1_ * c1_) == i1 * x11 + i2 * x12 - c1_ * x21 - c2_ * x22 - (e1_ + e2_) * (v1_ * c1_ + v2_ * c2_) + e2_ * s_x * (v1_ + v2_)
    pv, tv_, s0_, dv_, ul_ = rfr(0, 1), rfr(0, 5), rfr(0, 40), rfr(0.5, 600), rfr(0, 30)
    o_s = M.ssStep(pv, tv_, s0_, dv_, ul_)
    okq &= o_s[0] - s0_ + o_s[1] * dv_ == tv_ * dv_ and o_s[0] <= ul_
okq &= all(0 <= M.pct1(Fr(i, 100)) <= 1 for i in range(-300, 1500))
R["qual_mix_balance"]["ok"] &= okq; R["qual_mix_balance"]["detail"] += "; QUAL, the solids step and PCT1 also run 300 times in exact rationals through checks/model.py"

# ---------------------------------------------------------------- Storage
sgQinl, sgQin, sgQoul, sgStorl, sgDt2, sgO2 = RV("qinl qin qoul storl dt2 o2dt2")
sgTerm = (sgQinl + sgQin) * sgDt2 - (sgQoul * sgDt2 - sgStorl)
sgClip = If(sgTerm >= 0, sgTerm, 0)
sgStor, sgQout = sgClip - sgO2, sgO2 / sgDt2
Z("sroute_balance", [sgDt2 != 0, sgTerm >= 0], sgStor - sgStorl == sgDt2 * (sgQinl + sgQin - sgQoul - sgQout), "all reals, any table value")
Z("sroute_reset_makes_water", [sgDt2 != 0, sgTerm < 0], sgStor - sgStorl - sgDt2 * (sgQinl + sgQin - sgQoul - sgQout) == -sgTerm, "all reals, any table value")
Z("sroute_no_reset", [sgQoul * sgDt2 <= sgStorl, sgQinl + sgQin >= 0, sgDt2 >= 0], sgTerm >= 0)
sgQo, sgSt = RV("qout stor")
Z("sroute_on_node", [sgDt2 != 0], And((sgQo * sgDt2 + sgSt) - sgQo * sgDt2 == sgSt, sgQo * sgDt2 / sgDt2 == sgQo))
sgX0, sgY0, sgX1, sgY1, sgXe = RV("x0 y0 x1 y1 xe")
sgLerp = lambda xv: sgY0 + (sgY1 - sgY0) * (xv - sgX0) / (sgX1 - sgX0)
Z("lerp_at_nodes", [sgX0 != sgX1], And(sgLerp(sgX0) == sgY0, sgLerp(sgX1) == sgY1))
Z("lerp_between", [sgX0 < sgX1, sgX0 <= sgXe, sgXe <= sgX1, sgY0 <= sgY1], And(sgY0 <= sgLerp(sgXe), sgLerp(sgXe) <= sgY1))
Z("lerp_storage_nonneg", [sgX0 < sgX1, sgX0 <= sgXe, sgXe <= sgX1, sgY0 <= sgX0, sgY1 <= sgX1], sgLerp(sgXe) <= sgXe)
reg("graphMC_eq_blockM", "exact", all(M.graphMC(sgK) == M.blockM(sgK) for sgK in range(0, 200001)), "NSTEPS = 0..200,000")
reg("graph_loop_F_eq_C", "exact", all(M.tripsF66(1, M.graphMC(sgK), 1) == M.tripsC(1, M.graphMC(sgK), 1) for sgK in range(1, 200001)), "NSTEPS = 1..200,000")
reg("plugs_loop_F_eq_C", "exact", all(M.tripsF66(sgJ + 1, M.nsub(sgL, 1), 1) == M.tripsC(sgJ + 1, M.nsub(sgL, 1), 1) for sgJ in range(0, 160) for sgL in range(sgJ, 160) if sgL != sgJ and sgJ + 1 != sgL), "JP, LP = 0..159 with JP <= LP")
sgOk = True
for trial in range(300):
    sgA = [rfr(0, 50) for _ in range(4)] + [rfr(0.5, 300), rfr(0, 400)]
    sgT = M.srouteTerm(*sgA[:5]); sgS2, sgQ2 = M.srouteStore(M.srouteClip(sgT), sgA[5], sgA[4])
    sgRes = sgS2 - sgA[3] - sgA[4] * (sgA[0] + sgA[1] - sgA[2] - sgQ2)
    sgOk &= (sgRes == 0) if sgT >= 0 else (sgRes == -sgT)
R["sroute_balance"]["ok"] &= sgOk; R["sroute_balance"]["detail"] += "; SROUTE also run 300 times in exact rationals through checks/model.py"

# ---------------------------------------------------------------- Receiving
rvDelt, rvTime, rvTold, rvR1, rvTb, rvR2, rvTb2 = RV("rdelt rtime rtold rr1 rtb rr2 rtb2")
reg("prec_after_storm", "exact", all(M.precStep(rfr(1, 900), rfr(0, 9e4), rfr(0, 9e4), Fr(0), []) == 0 for _ in range(50)), "definition, 50 random cases")
Z("prec_inside", [rvTime < rvTb, rvTime - rvTold == rvDelt, rvDelt != 0], (0 + rvR1 * (rvTime - rvTold) / 43200) / rvDelt == rvR1 / 43200)
Z("prec_one_break", [Not(rvTime < rvTb), rvTime < rvTb2, rvDelt != 0],
  ((0 + rvR1 * (rvTb - rvTold) / 43200) + rvR2 * (rvTime - rvTb) / 43200) / rvDelt * rvDelt == rvR1 * (rvTb - rvTold) / 43200 + rvR2 * (rvTime - rvTb) / 43200)
Z("prec_last_break", [Not(rvTime < rvTb)], 0 + rvR1 * (rvTb - rvTold) / 43200 == rvR1 * (rvTb - rvTold) / 43200)
Z("prec_last_break_depth", [Not(rvTime < rvTb)], (0 + rvR1 * (rvTb - rvTold) / 43200) * rvDelt == rvDelt * (rvR1 * (rvTb - rvTold) / 43200))
rvOk = True
for trial in range(400):          # the Lean function itself, through the mirror: every branch against its closed form
    dl, to = rfr(1, 900), rfr(0, 5000); ti = to + dl; r1v, r2v = rfr(0, 3), rfr(0, 3)
    tb1 = to + rfr(0.001, 1) * dl; tb2 = ti + rfr(0.001, 500)
    rvOk &= M.precStep(dl, ti, to, Fr(0), [(r1v, tb2)]) == r1v / 43200
    rvOk &= M.precStep(dl, ti, to, Fr(0), [(r1v, tb1), (r2v, tb2)]) * dl == r1v * (tb1 - to) / 43200 + r2v * (ti - tb1) / 43200
    rvOk &= M.precStep(dl, ti, to, Fr(0), [(r1v, tb1)]) == r1v * (tb1 - to) / 43200
for nm in ("prec_inside", "prec_one_break", "prec_last_break", "prec_last_break_depth"):
    R[nm]["ok"] &= rvOk; R[nm]["detail"] += "; precStep also run 400 times in exact rationals through checks/model.py"
rvNt, rvNq, rvNtc = z3.Ints("rnt rnqswrt rntcyc")
reg("first_written_day_no_storm", "z3", refute([], And(Not(rvNq < rvNq), Not(Not(rvNq <= rvNq))))[0], "all integers")
reg("storm_never_applied", "z3", refute([rvNtc <= rvNq, rvNt <= rvNtc, rvNt >= 0, rvNq >= 0, rvNtc >= 0], Not(Not(rvNt <= rvNq)))[0], "all integers")
rvU, rvA, rvS, rvV2, rvD = RV("ru ra rs rv2 rd")
rvHs = rvS * rvS == (rvU + 2 * rvA) * (rvU + 2 * rvA) - 4 * (rvA * rvA); rvDD = ((rvU + 2 * rvA) - rvS) / 2
Z("fric_implicit", [rvHs], (rvA - rvDD) * (rvA - rvDD) == rvU * rvDD)
Z("fric_bounds", [rvU > 0, rvA >= 0, rvS >= 0, rvHs], And(0 <= rvDD, rvDD <= rvA))
Z("fric_never_reverses_pos", [rvV2 >= 0, rvD >= 0, rvD <= rvV2], And(0 <= rvV2 - rvD, rvV2 - rvD <= rvV2))
Z("fric_never_reverses_neg", [rvV2 < 0, rvD >= 0, rvD <= -rvV2], And(rvV2 <= rvV2 + rvD, rvV2 + rvD <= 0))
rvOk = True
for trial in range(300):          # rational square roots: s = u + 2*m, a = m*(m+u)/u gives s^2 = u^2 + 4*a*u exactly
    uu, mm = rfr(0.01, 50), rfr(0, 20); aa_ = mm * (mm + uu) / uu; ss = uu + 2 * mm
    dd_ = M.fricD(uu, aa_, ss)
    rvOk &= ss * ss == (uu + 2 * aa_) ** 2 - 4 * aa_ * aa_ and (aa_ - dd_) ** 2 == uu * dd_ and 0 <= dd_ <= aa_
    rvOk &= 0 <= M.fricV(aa_, dd_) <= aa_ and -aa_ <= M.fricV(-aa_, dd_) <= 0
for nm in ("fric_implicit", "fric_bounds"):
    R[nm]["ok"] &= rvOk; R[nm]["detail"] += "; also 300 exact cases with rational square roots"
rvH, rvVol, rvSumq, rvAs, rvDep, rvDt2 = RV("rh rvol rsumq ras rdep rdelt2")
Z("node_stage_volume", [rvAs != 0], rvAs * ((rvH - rvDelt * rvSumq / rvAs) - rvH) == (rvVol - rvDelt * rvSumq) - rvVol)
Z("dry_node_ledger", [], rvAs * ((-rvDep) - rvH) == -(rvAs * (rvH + rvDep)))
Z("dry_node_loss_bound", [rvAs > 0, rvH - rvDt2 * rvSumq / rvAs + rvDep <= 0], rvAs * (rvH + rvDep) <= rvDt2 * rvSumq)
Z("full_step_below_bed", [rvAs > 0, rvAs * (rvH + rvDep) < rvDelt * rvSumq], (rvH - rvDelt * rvSumq / rvAs) + rvDep < 0)
Z("half_check_passes_full_goes_below", [rvAs > 0, rvDelt / 2 * rvSumq < rvAs * (rvH + rvDep), rvAs * (rvH + rvDep) < rvDelt * rvSumq],
  And(0 < (rvH - rvDelt / 2 * rvSumq / rvAs) + rvDep, (rvH - rvDelt * rvSumq / rvAs) + rvDep < 0))
rvDvol = RV("rdvol")[0]; rvQraw = rvDvol / rvDelt + rvSumq
rvQi, rvQo = If(rvQraw > 0, rvQraw, 0), If(rvQraw > 0, 0, -rvQraw)
Z("tide_node_balance", [rvDelt != 0], And(rvDvol == rvDelt * (rvQi - rvQo - rvSumq), rvQi >= 0, rvQo >= 0))
# the sums over junctions: exact evaluation on random networks, and Z3 on the induction steps
def rnet(n, m): return [(random.randint(1, n), random.randint(1, n), rfr(-500, 500)) for _ in range(m)]
rvF = [rfr(-9, 9) for _ in range(40)]; rvG = [rfr(-9, 9) for _ in range(40)]; rvC = rfr(-5, 5)
reg("sumJ_add", "exact", all(M.sumJ(lambda j: rvF[j] + rvG[j], n) == M.sumJ(lambda j: rvF[j], n) + M.sumJ(lambda j: rvG[j], n) for n in range(0, 39)), "n = 0..38, random terms")
reg("sumJ_sub", "exact", all(M.sumJ(lambda j: rvF[j] - rvG[j], n) == M.sumJ(lambda j: rvF[j], n) - M.sumJ(lambda j: rvG[j], n) for n in range(0, 39)), "n = 0..38, random terms")
reg("sumJ_scale", "exact", all(M.sumJ(lambda j: rvC * rvF[j], n) == rvC * M.sumJ(lambda j: rvF[j], n) for n in range(0, 39)), "n = 0..38, random terms")
reg("sumJ_pick_none", "exact", all(M.sumJ(lambda j: rvC if k == j else Fr(0), n) == 0 for n in range(0, 30) for k in range(n + 1, n + 6)), "n = 0..29, k = n+1..n+5")
reg("sumJ_pick", "exact", all(M.sumJ(lambda j: rvC if k == j else Fr(0), n) == rvC for n in range(1, 30) for k in range(1, n + 1)), "n = 1..29, every k in 1..n")
rvOk1 = rvOk2 = True
for trial in range(300):
    n_ = random.randint(1, 30); cs_ = rnet(n_, random.randint(0, 60)); ext_ = [rfr(-900, 900) for _ in range(n_ + 1)]; dl = rfr(1, 900)
    rvOk1 &= M.sumJ(lambda j: M.chanSum(j, cs_), n_) == 0
    rvOk2 &= M.sumJ(lambda j: M.nodeVol(Fr(0), dl, ext_[j] + M.chanSum(j, cs_)), n_) == -(dl * M.sumJ(lambda j: ext_[j], n_))
reg("channels_cancel", "exact", rvOk1, "300 random networks, up to 30 junctions and 60 channels, loops and parallel channels included")
reg("network_step_conserves", "exact", rvOk2, "300 random networks, random outside flows and step")
EX["Receiving"] = [M.precStep(Fr(300), Fr(13500), Fr(13200), Fr(0), [(Fr(21, 100), Fr(13500))]) == Fr(7, 4800),
                   M.precStep(Fr(300), Fr(13500), Fr(13200), Fr(0), [(Fr(21, 100), Fr(13500))]) * 300 * 12 == Fr(21, 4),
                   M.precStep(Fr(300), Fr(13500), Fr(13200), Fr(0), [(Fr(21, 100), Fr(13500))]) / 300 * 300 * 12 == Fr(7, 400)]

# ---------------------------------------------------------------- Swqual
qCs, qDq, qCt, qC, qM, qVol = RV("qcspin qdeltq qctsum qc qmadd qvol")
qTape = (qCs * qDq / (z3.Q(1857, 10000)) + qCt) / qDq * z3.Q(267408, 1000)
reg("conv_267", "exact", Fr(1857, 10000) * 1440 == Fr(267408, 1000), "exact arithmetic")
Z("card_load_steady", [], qCs + 0 * z3.Q(1857, 10000) == qCs)
Z("tape_load_split", [qDq != 0], qTape == 1440 * qCs + qCt / qDq * z3.Q(267408, 1000))
Z("tape_load_steady_1440", [qDq != 0], (qCs * qDq / (z3.Q(1857, 10000)) + 0) / qDq * z3.Q(267408, 1000) == 1440 * (qCs + 0 * z3.Q(1857, 10000)))
Z("source_mass", [qVol != 0], qVol * ((qC + qM / qVol * qDq) - qC) == qM * qDq)
qA, qLen, qQ, qUl, qCup, qHi, qLo, qU, qAr = RV("qa qlen qq qul qcup qhi qlo qu qarea")
qT = RV("qt")[0]
Z("sweep_range", [qA >= 0, qDq >= 0, qLen > 0], And(0 <= If(qA * qDq > qLen, 1, qA * qDq / qLen), If(qA * qDq > qLen, 1, qA * qDq / qLen) <= 1))
Z("adv_term_le", [qQ >= 0, qUl * qDq >= 0, qUl * qDq <= 1, qC <= qHi, qCup <= qHi], qQ * (qUl * (qCup - qC)) * qDq <= (qHi - qC) * qQ)
Z("adv_term_ge", [qQ >= 0, qUl * qDq >= 0, qUl * qDq <= 1, qLo <= qC, qLo <= qCup], (qLo - qC) * qQ <= qQ * (qUl * (qCup - qC)) * qDq)
ok_m, _ = refute([qLen != 0], qVol * (qU / qLen * (qCup - qC) * qDq) - (qU * qAr) * qDq * (qCup - qC) == qDq * qU * (qCup - qC) * (qVol / qLen - qAr))
ok_m0 = all((lambda v, u, a, cu, c, dq: v * (M.rdiv(u, 0) * (cu - c) * dq) - (u * a) * dq * (cu - c) == dq * u * (cu - c) * (M.rdiv(v, 0) - a))(*[rfr(-9, 9) for _ in range(6)]) for _ in range(100))
reg("advect_mass_one_channel", "z3+exact", ok_m and ok_m0, "all reals with LEN != 0; LEN = 0 (Lean's x/0 = 0) by 100 exact cases")
def rins(n, lo, hi, dq): return [(rfr(0, 900), rfr(0, 1) / dq, lo + rfr(0, 1) * (hi - lo)) for _ in range(n)]
qOk = dict(den=True, le=True, ge=True, bounds=True, nonneg=True)
for trial in range(600):
    lo_, hi_ = sorted([rfr(-5, 30), rfr(-5, 30)]); dq = rfr(1, 3600); c_ = lo_ + rfr(0, 1) * (hi_ - lo_)
    ins_ = rins(random.randint(0, 8), lo_, hi_, dq)
    if trial % 7 == 0: ins_ = [(Fr(0), u_, cu_) for q_, u_, cu_ in ins_]          # all flows zero: SUMQ = 0
    qOk["den"] &= M.advDen(ins_) >= 0
    qOk["le"] &= M.advNum(c_, ins_) * dq <= (hi_ - c_) * M.advDen(ins_)
    qOk["ge"] &= (lo_ - c_) * M.advDen(ins_) <= M.advNum(c_, ins_) * dq
    qOk["bounds"] &= lo_ <= M.advect(c_, dq, ins_) <= hi_
    if lo_ >= 0: qOk["nonneg"] &= M.advect(c_, dq, ins_) >= 0
qDen, qNum, qIq = RV("qden qnum qiq")
st_le, _ = refute([qNum * qDq <= (qHi - qC) * qDen, qIq * (qUl * (qCup - qC)) * qDq <= (qHi - qC) * qIq], (qIq * (qUl * (qCup - qC)) + qNum) * qDq <= (qHi - qC) * (qIq + qDen))
st_ge, _ = refute([(qLo - qC) * qDen <= qNum * qDq, (qLo - qC) * qIq <= qIq * (qUl * (qCup - qC)) * qDq], (qLo - qC) * (qIq + qDen) <= (qIq * (qUl * (qCup - qC)) + qNum) * qDq)
st_b, _ = refute([qDen > 0, qNum * qDq <= (qHi - qC) * qDen, (qLo - qC) * qDen <= qNum * qDq, qDen * qT == qNum], And(qLo <= qC + qT * qDq, qC + qT * qDq <= qHi))
reg("advDen_nonneg", "exact", qOk["den"], "600 random inflow lists, 0 to 8 channels")
reg("advNum_le", "z3+exact", st_le and qOk["le"], "induction step by z3 over all reals; 600 random inflow lists")
reg("advNum_ge", "z3+exact", st_ge and qOk["ge"], "induction step by z3 over all reals; 600 random inflow lists")
reg("advect_bounds", "z3+exact", st_b and qOk["bounds"], "the division step by z3 over all reals; 600 random inflow lists, zero-flow lists included")
reg("advect_nonneg", "exact", qOk["nonneg"], "the lists above with lo >= 0")
qB, qD, qK, qCsat, qR = RV("qbod qdo qk qcsat qr")
zCl = If(qB * qK > qD, qD, qB * qK); zOg = If((qCsat - qD) * qR < 0, 0, (qCsat - qD) * qR)
zd = qD - zCl + zOg; zd1 = If(zd > qCsat, qCsat, zd); zDo = If(zd1 < 0, 0, zd1)
Z("do_range", [qCsat >= 0], And(0 <= zDo, zDo <= qCsat))
Z("bod_range", [qB >= 0, qD >= 0, qK >= 0, qK <= 1], And(0 <= qB - zCl, qB - zCl <= qB))
Z("bod_stops_without_oxygen", [qB >= 0, qK >= 0], qB - If(qB * qK > 0, 0, qB * qK) == qB)
qOk2 = True
for trial in range(400):
    b_, d_, k_, cs_, r_ = rfr(0, 40), rfr(0, 12), rfr(0, 1), rfr(0, 12), rfr(0, 2)
    qOk2 &= 0 <= M.doNew(b_, d_, k_, cs_, r_) <= cs_ and 0 <= M.bodNew(b_, d_, k_) <= b_ and M.bodNew(b_, Fr(0), k_) == b_
for nm in ("do_range", "bod_range", "bod_stops_without_oxygen"):
    R[nm]["ok"] &= qOk2; R[nm]["detail"] += "; also 400 exact cases through checks/model.py"
qC0, qCn, qSum, qLast, qTr = RV("qc0 qcn qsum qlast qtrap")
st_t, _ = refute([qCn / 2 + qSum - qLast / 2 == qTr], qC0 / 2 + (qCn + qSum) - qLast / 2 == (qC0 + qCn) / 2 + qTr)
ok_t = all((lambda c0, cs: c0 / 2 + M.sumRat(cs) - M.lastOr(c0, cs) / 2 == M.trapSum(c0, cs))(rfr(0, 20), [rfr(0, 20) for _ in range(n)]) for n in range(0, 40))
reg("day_mean_trapezoid", "z3+exact", st_t and ok_t, "induction step by z3; lists of 0 to 39 values exactly")
reg("restart_tape_repeats_first", "exact", all(M.restartCopy(list(range(1, m + 1)), n) == [1] * n for m in range(1, 30) for n in range(0, 30)), "tapes of 1..29 records, NQCYC = 0..29")
EX["Swqual"] = [M.restartCopy([1, 2, 3], 3) == [1, 1, 1]]

# ---------------------------------------------------------------- Trans
tQi, tQmax, tQfull, tDt, tB, tS, tQ, tTot, tInf = RV("tqi tqmax tqfull tdt tbarrel ts tq ttotal tqinfil")
tAcc = If(tQi <= tQmax, tQi, tQfull); tSur = If(tQi <= tQmax, 0, (tQi - tQfull) * tDt * tB)
Z("surcharge_split_conserves", [], tB * tQi * tDt == tB * tAcc * tDt + tSur)
Z("surge_returned_whole", [tDt != 0], tS / tDt * tDt == tS)
Z("accept_not_monotone", [tQfull < tQmax, tQmax < tQ], If(tQ <= tQmax, tQ, tQfull) < If(tQmax <= tQmax, tQmax, tQfull))
Z("surge_min", [tQmax < tQ, tDt > 0, tB > 0], (tQmax - tQfull) * tDt * tB < If(tQ <= tQmax, 0, (tQ - tQfull) * tDt * tB))
Z("infil_initial_once", [tB != 0], (tTot + tInf) / tB * tB == tTot + tInf)
Z("infil_step_per_barrel", [tB != 0], (tTot / tB + tInf) * tB == tTot + tB * tInf)
Z("infil_step_minus_initial", [tB != 0], (tTot / tB + tInf) * tB - (tTot + tInf) / tB * tB == (tB - 1) * tInf)
reg("route_calls_from", "exact", all(M.routeCalls(n_, f_, n_ + j_) == n_ - j_ for n_ in range(1, 26) for j_ in range(0, n_) for f_ in range(n_ - j_, n_ - j_ + 4)), "NITER = 1..25, every start j, fuel up to 3 spare")
reg("route_calls_exact", "exact", all(M.routeCalls(n_, n_, n_) == n_ for n_ in range(1, 200)), "NITER = 1..199")
tP, tL, tBd = RV("tp tl tbed")
Z("dw_hour_conserves", [], tP * (tS + tP * tL) + ((1 - tP) * tL + (1 - tP) * (tS + tP * tL)) == tS + tL)
Z("dw_hour_keeps_square", [], tP * (0 + tP * tL) == tP * tP * tL)
st_dw, _ = refute([tP >= 0, tBd * (1 - tP) <= tP * tP * tL], tP * (tBd + tP * tL) * (1 - tP) <= tP * tP * tL)
ok_dw = all(M.dwBed(pp_, ll_, n_) * (1 - pp_) <= pp_ * pp_ * ll_ for pp_ in [Fr(k_, 10) for k_ in range(0, 11)] + [Fr(3, 2)] for ll_ in (Fr(0), Fr(1), Fr(37, 3)) for n_ in (0, 1, 2, 5, 24, 60))
reg("dw_bed_bounded", "z3+exact", st_dw and ok_dw, "induction step by z3 over all reals; PCT = 0..1 and 1.5, three loads, up to 60 hours exactly")
tSl, tD1, tD2, tDv = RV("tslope td1 td2 tdv")
Z("wslope_without_p2", [], tSl + 0 * (tD1 - tD2) + tDv == tSl + tDv)
EX["Trans"] = [M.routeCalls(4, 4, 4) == 4, M.dwBed(Fr(1, 2), Fr(1), 120) <= Fr(1, 2), 5 * M.dwBed(Fr(1, 2), Fr(1), 24) > 2]

# ---------------------------------------------------------------- Plugs
pSum, pVo, pVi, pSs, pSe, pMid, pBt, pD, pD2, pV = RV("psum pvokk pvikk psstart psend pmid pbt pd pd2 pv")
pQinl, pQin, pQoul, pStl, pDt, pO2 = RV("pqinl pqin pqoul pstorl pdt po2")
pTerm = (pQinl + pQin) * (pDt / 2) - (pQoul * (pDt / 2) - pStl)
Z("strage_storage_step", [pDt != 0, pTerm >= 0], pTerm - pO2 == pStl + z3.Q(1, 2) * (pQin + pQinl) * pDt - z3.Q(1, 2) * (pO2 / (pDt / 2) + pQoul) * pDt)
Z("back_right_with_start_storage", [], pSum + pVo - pVi - pSs == pSum - (pSs + pVi - pVo))
Z("back_off_with_end_storage", [], pSum + pVo - pVi - pSe == (pSum - pSe) + (pVo - pVi))
Z("back_right_only_if_balanced", [], (pSum + pVo - pVi - pSe == pSum - pSe) == (pVo == pVi))
Z("outflow_composed", [], (pVo - (pMid + pBt)) + pMid + pBt == pVo)
Z("front_offset", [], pVo - (pMid + (pBt + pD)) == (pVo - (pMid + pBt)) - pD)
Z("plug_two_step_total", [], (pBt + pD) + ((pV - pBt) - pD2) == pV + pD - pD2)
pB0 = pSum + pVo - pVi - pSe; pCap = If(pB0 > pVo, pVo, pB0)
Z("part_plug_zero_stops", [pVo >= 0, pSum - pSe == pVi - pVo], And(Not(pCap < 0), pCap == 0))
EX["Plugs"] = [M.plugBranch(M.plugCap(M.plugBack(Fr(1200), Fr(600), Fr(600), Fr(1200)), Fr(600))) == 1400]

# ---------------------------------------------------------------- Treat
uTerm, uD, uO, uQinl, uQin, uQoul, uStl, uQ = RV("uterm ud uotab uqinl uqin uqoul ustorl uq")
Z("sroute_single_dt_outflow", [uD != 0], uO * uD / uD == uO)
Z("sroute_double_dt_outflow", [uD != 0], uO * uD / (60 * uD) == uO / 60)
uT = (uQinl + uQin) * (60 * uD) - (uQoul * (60 * uD) - uStl)
Z("sroute_double_dt_storage", [uD != 0, uT >= 0], (uT - uO * uD) - uStl == 60 * (uD * (uQin + uQinl) - uD * (uO * uD / (60 * uD) + uQoul)))
uTs = (uQ + uQ) * (60 * uD) - ((uO / 60) * (60 * uD) - uStl)
Z("sroute_double_dt_steady", [uD != 0, uTs >= 0, uTs - uO * uD == uStl], uO == 60 * uQ)
uB, uF, uQd, uQm, uX = RV("ubdif uf uqdesyn uqomax ux")
Z("treat_split_conserves", [], (1 - uF) * uB + uF * uB == uB)
uOf = (uQ - If(uQ < uQd, uQ, uQd)) / uQ
Z("ofact_range", [uQ > 0, uQd >= 0], And(0 <= uOf, uOf <= 1))
Z("noflood_split_conserves", [uQ != 0], (uQm / uQ) * uX + (1 - uQm / uQ) * uX == uX)
ok_nf0 = all((lambda qm, x: M.fr2st(qm, Fr(0)) * x + (1 - M.fr2st(qm, Fr(0))) * x == x)(rfr(0, 9), rfr(-9, 9)) for _ in range(50))
R["noflood_split_conserves"]["ok"] &= ok_nf0; R["noflood_split_conserves"]["detail"] += "; QQIF = 0 (Lean's x/0 = 0) by 50 exact cases"
Z("noflood_sends_qomax", [uQ != 0], (uQm / uQ) * uQ == uQm)
Z("noflood_negative_overflow", [uQ > 0, uQ < uQm], And(uQ < (uQm / uQ) * uQ, (1 - uQm / uQ) * uQ < 0))
Z("noflood_load_scaled_up", [uQ > 0, uQ < uQm, uB > 0], uB < (uQm / uQ) * uB)
def clock_ok(fuel, kmin, khour):
    a, b = M.treatClock(fuel, kmin, khour); return a < 60 and b < 24 and (b * 60 + a) % 1440 == (khour * 60 + kmin) % 1440
reg("treat_clock_right", "exact", all(clock_ok(f_, km_, kh_) for f_ in range(0, 30) for kh_ in range(0, 24) for km_ in range(0, 60 * (f_ + 1), 7)), "fuel 0..29, every hour, KMIN in steps of 7 up to the bound")
EX["Treat"] = [M.treatClock(3, 75, 23) == (15, 0)]

# ---------------------------------------------------------------- Levels
vE, vX, vSc, vQ, vDt, vB, vNms, vV, vF = RV("ve vx vsc vq vdt vb vnms vconvol vfactor")
Z("removal_fraction_range", [vE >= 0, vE <= 1, vX >= 0], And(0 <= vX - vE * vX, vX - vE * vX <= vX))
vR, vRest, vC = RV("vr vrestsum vcasc")
st_pl, _ = refute([vC + vRest == vX - vR], vC + (vR + vRest) == vX)
ok_pl = all((lambda x, rs: M.cascade(x, rs) + M.sumRat(rs) == x)(rfr(0, 900), [rfr(-5, 50) for _ in range(n)]) for n in range(0, 25))
reg("plant_conserves", "z3+exact", st_pl and ok_pl, "induction step by z3; 0 to 24 levels exactly")
reg("bar_rack_threshold_value", "exact", M.barSSmin == Fr(34561, 6400), "exact arithmetic: 5.40015625 mg/l")
zLoad = vSc * (vQ * vDt * 60) / 16050; zSsrm = 6 * vQ * z3.Q(646, 1000) * vDt / 1440 * 50 * z3.Q(15, 100)
Z("bar_rack_negative", [vQ > 0, vDt > 0, vSc < z3.Q(34561, 6400)], zLoad - zSsrm < 0)
zMs = If(vSc <= 70, vSc * vSc / 140, vSc - 35)
Z("ms_effluent_range", [vSc >= 0], And(0 <= vSc - zMs, vSc - zMs <= 35))
reg("ms_rate_divisor_zero", "exact", M.msRemoved(Fr(0)) == 0, "exact arithmetic")
Z("ms_negative_outflow", [vQ < z3.Q(10, 100) * vNms], vQ - z3.Q(10, 100) * vNms < 0)
zDem = If(vB / 10 < 6, 6, If(vB / 10 > 25, 25, vB / 10)); zBc = If(2 * zDem > vB, vB - z3.Q(1, 2) * vB, vB - 2 * zDem)
Z("cl2_bcou_range", [vB >= 0], And(0 <= zBc, zBc <= vB))
Z("cl2_below_12", [vB < 12], zBc == vB / 2)
Z("cl2_from_12", [vB >= 12, vB < 60], zBc == vB - 12)
reg("cl2_not_monotone", "exact", M.cl2Bcou(Fr(12)) < M.cl2Bcou(Fr(119, 10)), "exact arithmetic: 0 < 5.95")
zKf = If(vV / 900 > vQ, vQ, vV / 900) / vQ
Z("killF_range", [vV >= 0, vQ > 0], And(0 <= zKf, zKf <= 1))
ok_k = True
for trial in range(300):
    v1, v2, scif_, s3_, s7_, q3_, q7_, c_ = [rfr(0.01, 5000) for _ in range(8)]
    a_ = M.kill(v2, scif_, s7_, q7_, M.kill(v1, scif_, s3_, q3_, c_)[0])[1]
    b_ = (M.killF(v2, q7_) * Fr(1, 1000) + (1 - M.killF(v2, q7_))) * (c_ * s3_ / scif_ * s7_ / scif_)
    ok_k &= a_ == b_ and a_ == M.kill(v2, scif_, s7_, q7_, M.kill(v1 * 7 + 3, scif_, s3_, q3_, c_)[0])[1]
reg("kill_twice_forgets_first", "exact", ok_k, "300 random cases; the result is unchanged when the first tank's volume is changed")
Z("sedim_negative_outflow", [vQ < z3.Q(1, 10)], vQ - If(vX < z3.Q(1, 10), z3.Q(1, 10), vX) < 0)
reg("sedim_empty_basin_zero_divisor", "exact", all(M.sedSludge2(rfr(0, 9), Fr(0)) * rfr(0, 9) == 0 for _ in range(50)), "50 random cases")
reg("conversion_16050_vs_conver", "exact", Fr(16050) * Fr(624, 10) / 1000000 == Fr(100152, 100000), "exact arithmetic")
reg("conversion_16050_vs_factor", "exact", Fr(1002, 1000) < Fr(16050) * Fr(646, 1000) * Fr(835, 100) / 86400, "exact arithmetic: 1.002029")
EX["Levels"] = [M.cl2Bcou(Fr(12)) == 0, M.cl2Bcou(Fr(119, 10)) == Fr(119, 20)]

# ---------------------------------------------------------------- Filth
wA, wI, wB, wS = RV("wadwf wainfil wbase ws")
zCF = lambda base: wA / (wI / base * wS + wS)
Z("filth_sewage_total_base", [wB != 0, wS != 0, wB + wI != 0], wS * zCF(wB) * (wB + wI) == wA * wB)
Z("filth_sewage_total", [wA != 0, wS != 0, wA + wI != 0], wS * zCF(wA) * (wA + wI) == wA * wA)
Z("filth_exceeds_measured", [wA != 0, wS != 0, wA + wI != 0], (wS * zCF(wA) + wI - wA) * (wA + wI) == wI * wI)
Z("filth_excess_positive", [wA > 0, wI > 0, wS != 0], wA < wS * zCF(wA) + wI)
Z("filth_right_base", [wA - wI != 0, wA != 0, wS != 0], wS * zCF(wA - wI) + wI == wA)
ok_f = True
for trial in range(300):
    a_, i_, s_ = rfr(1, 500), rfr(0.01, 300), rfr(0.01, 900)
    tot = s_ * M.filthCF2(a_, i_, a_, s_)
    ok_f &= tot == a_ * a_ / (a_ + i_) and tot + i_ - a_ == i_ * i_ / (a_ + i_) and (a_ == i_ or s_ * M.filthCF2(a_, i_, a_ - i_, s_) + i_ == a_)
for nm in ("filth_sewage_total", "filth_exceeds_measured", "filth_right_base"):
    R[nm]["ok"] &= ok_f; R[nm]["detail"] += "; also 300 exact cases through checks/model.py"
reg("strength_at_100", "exact", 1290 < M.strength(Fr(20, 100), Fr(100)) < 1300 and 1420 < M.strength(Fr(22, 100), Fr(100)) < 1430, "exact arithmetic: 1292.8 and 1422.1")
reg("strength_at_85", "exact", 1520 < M.strength(Fr(20, 100), Fr(85)) < 1522 and 1672 < M.strength(Fr(22, 100), Fr(85)) < 1674, "exact arithmetic: 1521.0 and 1673.1")
wV, wP, wD, wT, wG = RV("wvalue wprice wdwlngs wtdwfa wtrgga")
Z("linaweaver2_negative", [wD > 0, 206 + z3.Q(347, 100) * wV < z3.Q(130, 100) * wP], (206 + z3.Q(347, 100) * wV - z3.Q(130, 100) * wP) * wD * z3.Q(134, 1000) / 86400 < 0)
reg("dwellings_only_no_coliforms", "exact", all(M.filthColi(rfr(0, 9e11), rfr(0, 900), Fr(0)) == 0 for _ in range(50)), "50 random cases")
Z("cf_guard_misses", [wT == 0, wG > 0], And(Not(wT + wG <= 0), wT == 0))
EX["Filth"] = [Fr(7) * M.filthCF2(Fr(10), Fr(2), Fr(10), Fr(7)) + 2 == Fr(31, 3)]

# ---------------------------------------------------------------- Special
yW, yQ, yDt, yG, yP, yR, yDist, yS, yG2, yWeir, yO1, yO2 = RV("ywell yqi ydt ygeom1 ypump yr ydist yslope ygeom2 yweir yqo1 yqo2")
yw = yW + yQ * yDt
yWell = If(yw < yG, yw, If(yw >= yP * yDt, yw - yP * yDt, 0)); yQo = If(yw < yG, 0, If(yw >= yP * yDt, yP, yw / yDt))
Z("lift_conserves", [yDt != 0], yWell + yQo * yDt == yW + yQ * yDt)
Z("lift_idle_below_capacity", [yw < yG], yQo == 0)
Z("lift_outflow_range", [yDt > 0, yP >= 0, yw >= 0], And(0 <= yQo, yQo <= yP))
yN, yW0 = RV("yn yw0"); yX = yW0 + yN * ((yQ - yP) * yDt)
st_lift, _ = refute([yDt > 0, yP >= 0, yP < yQ, yG <= yW0, yP * yDt <= yW0, yN >= 0],
                    If(yX + yQ * yDt < yG, yX + yQ * yDt, If(yX + yQ * yDt >= yP * yDt, yX + yQ * yDt - yP * yDt, 0)) == yW0 + (yN + 1) * ((yQ - yP) * yDt))
ok_lift = all((lambda qi, dt, pump, g1, extra: all(M.liftWell(qi, dt, g1, pump, max(g1, pump * dt) + extra, n) == max(g1, pump * dt) + extra + n * ((qi - pump) * dt) for n in (0, 1, 2, 7, 40)))(rfr(5, 9), rfr(1, 600), rfr(0, 5), rfr(0, 5000), rfr(0, 100)) for _ in range(60))
reg("lift_no_top", "z3+exact", st_lift and ok_lift, "induction step by z3 over all reals; 60 random stations up to 40 steps exactly")
yDiv1 = If(yQ > yG, yG, yQ); yDiv2 = If(yQ > yG, yQ - yG, 0)
Z("divider_conserves", [yQ >= 0, yG >= 0], And(yDiv1 + yDiv2 == yQ, 0 <= yDiv1, yDiv1 <= yG, 0 <= yDiv2))
Z("weir_head_ends", [yS - yDist != 0], And((yDist - yDist) / (yS - yDist) * (yG2 - yG) == 0, (yS - yDist) / (yS - yDist) * (yG2 - yG) == yG2 - yG))
Z("weir_divider_no_floor", [yQ < yWeir], yQ - yWeir < 0)
Z("backwater_split", [yQ >= 0, yR >= 0, yR <= 1], And(yQ * yR + (yQ - yQ * yR) == yQ, 0 <= yQ * yR, 0 <= yQ - yQ * yR))
ok_pk = all((lambda q1, q2: M.pickup(q1, q2, 7, [7, 9]) == q1 + q2 and M.pickup(q1, q2, 7, [3, 9]) == 2 * q2 and M.pickup(q1, q2, 7, [3]) == q2)(rfr(0, 90), rfr(0, 90)) for _ in range(100))
reg("pickup_exact", "exact", ok_pk, "100 random outflow pairs, element numbers as in the statement")
reg("pickup_no_match", "exact", ok_pk, "100 random outflow pairs")
reg("pickup_single", "exact", ok_pk, "100 random outflow pairs")
reg("pi_on_the_card", "exact", Fr(31415965, 10000000) - Fr(31415927, 10000000) == Fr(38, 10000000), "exact arithmetic")

# ---------------------------------------------------------------- TStorage
tsTerm, tsDt, tsO, tsQ, tsQp, tsF, tsF2, tsN, tsQo, tsQo1, tsB = RV("tsterm tsdt tsotab tsq tsqprev tsf tsf2 tsn tsqo tsqo1 tsbod")
Z("tsrout_outflow_rated", [tsDt != 0], (tsO * (z3.Q(1, 2) * tsDt)) / (tsDt / 2) == tsO)
Z("tsrout_storage_step", [pDt != 0, pTerm >= 0], pTerm - pO2 == pStl + z3.Q(1, 2) * (pQin + pQinl) * pDt - z3.Q(1, 2) * (pO2 / (pDt / 2) + pQoul) * pDt)
zBook = lambda q_, ql_, dt_: z3.Q(1, 2) * (q_ + ql_) * dt_
Z("booked_after_call", [], zBook(tsQ, tsQ, tsDt) == tsQ * tsDt)
Z("booked_minus_trapezoid", [], zBook(tsQ, tsQ, tsDt) - zBook(tsQ, tsQp, tsDt) == z3.Q(1, 2) * tsDt * (tsQ - tsQp))
# the two sums: induction step by z3, and the closed forms on random series exactly
tsGk, tsQk, tsQ0 = RV("tsgk tsqk tsq0")
st_cum, _ = refute([tsGk == z3.Q(1, 2) * tsDt * (tsQk - tsQ0)], tsGk + zBook(tsQ, tsQ, tsDt) - zBook(tsQ, tsQk, tsDt) == z3.Q(1, 2) * tsDt * (tsQ - tsQ0))
def ts_series(n): return [rfr(0, 90) for _ in range(n + 1)]
ok_cum = ok_led = ok_pl = True
for _ in range(60):
    n = random.randint(0, 40); qi, qo, dt_, fi, fo = ts_series(n), ts_series(n), rfr(1, 900), rfr(0, 9000), rfr(0, 9000)
    ok_cum &= M.cumBooked(fi, qi, dt_, n) - M.cumTrap(fi, qi, dt_, n) == Fr(1, 2) * dt_ * (qi[n] - qi[0])
    ok_led &= (M.cumBooked(fi, qi, dt_, n) - M.cumBooked(fo, qo, dt_, n)) - (M.cumTrap(fi, qi, dt_, n) - M.cumTrap(fo, qo, dt_, n)) == Fr(1, 2) * dt_ * ((qi[n] - qi[0]) - (qo[n] - qo[0]))
    vin, vout, s0 = ts_series(n), ts_series(n), rfr(0, 9000)
    ok_pl &= M.pumpStor(s0, vin, vout, n) == s0 + M.cumVol(vin, n) - M.cumVol(vout, n)
reg("cum_booked_gap", "z3+exact", st_cum and ok_cum, "induction step by z3 over all reals; 60 random series up to 41 steps exactly")
reg("ledger_gap", "exact", ok_led, "60 random inflow and outflow series up to 41 steps")
tsS, tsVi, tsVo, tsP = RV("tss tsvi tsvo tsp")
st_pl, _ = refute([tsP == tsS + tsVi - tsVo], tsP + tsQ - tsQp == tsS + (tsVi + tsQ) - (tsVo + tsQp))
reg("pumped_ledger_exact", "z3+exact", st_pl and ok_pl, "induction step by z3 over all reals; 60 random runs up to 40 steps exactly")
Z("tplugs_back_pumped", [], pSum + pVo - pVi - (pStl + pVi - pVo) == (pSum - (pStl + pVi - pVo)) + (pVo - pVi))
Z("two_outlets_add", [], tsQo1 + (tsQo - tsQo1) == tsQo)
tsA0, tsA1, tsB0, tsB1, tsD2 = RV("tsa0 tsa1 tsb0 tsb1 tsdt2")
zL = lambda y0_, y1_: y0_ + (y1_ - y0_) * (sgXe - sgX0) / (sgX1 - sgX0)
Z("weir_share_nonneg", [sgX0 < sgX1, sgX0 <= sgXe, sgXe <= sgX1, tsA0 <= tsB0, tsA1 <= tsB1, tsD2 > 0], 0 <= zL(tsB0, tsB1) / tsD2 - zL(tsA0, tsA1) / tsD2)
tsZ, tsDs, tsL, tsDp = RV("tsdepthz tsdstart tsdepthl tsdstop")
zFs = (tsZ - tsDs) / (tsZ - tsL); zFp = (tsL - tsDp) / (tsL - tsZ)
Z("fon_start_range", [tsL <= tsDs, tsDs < tsZ], And(0 < zFs, zFs <= 1))
Z("fon_start_over_one", [tsDs < tsL, tsL < tsZ], 1 < zFs)
Z("fon_stop_range", [tsZ < tsDp, tsDp <= tsL], And(0 <= zFp, zFp < 1))
Z("fon_stop_over_one", [tsL < tsZ, tsZ < tsDp], 1 < zFp)
Z("fon_stop_negative", [tsZ < tsL, tsL < tsDp], zFp < 0)
Z("pump_on_below_stop_level", [tsL < tsDp, tsZ < tsDp, tsZ != tsL], Or(zFp < 0, 1 < zFp))
tsQi, tsQpu, tsQl = RV("tsqinst tsqpump tsqinstl")
zTf = (tsQi - tsQpu) / (tsQi - tsQl)
Z("temp_fon_range", [tsQl <= tsQpu, tsQpu < tsQi], And(0 < zTf, zTf <= 1))
zNd = tsZ * (1 - tsF) + tsF * tsL
Z("temp_start_fires", [0 < tsF, tsL < tsZ], zNd < tsZ)
Z("new_dstart_same_fon", [tsZ != tsL], (tsZ - zNd) / (tsZ - tsL) == tsF)
zCb = tsF * tsDt * tsQ + tsN * (tsDt * tsQ) + tsF2 * tsDt * tsQ; zCd = (tsN + 1) * (tsQ * tsDt)
Z("pump_cycle_trapezoid", [], z3.Q(1, 2) * (0 + tsQ) * tsDt + tsN * (z3.Q(1, 2) * (tsQ + tsQ) * tsDt) + z3.Q(1, 2) * (tsQ + 0) * tsDt == zCd)
Z("pump_cycle_gap", [], zCd - zCb == (1 - tsF - tsF2) * (tsQ * tsDt))
Z("pump_cycle_balanced_iff", [tsQ * tsDt != 0], (zCd == zCb) == (tsF + tsF2 == 1))
zConc = lambda qo_: If(qo_ > 0, tsB / (qo_ * tsDt), 0)
Z("passed_all", [tsQo > 0, tsDt != 0], zConc(tsQo) * (tsQo * tsDt) == tsB)
reg("passed_none_when_pump_stops", "exact", all(M.passedOn(rfr(0, 9000), Fr(0), rfr(1, 900)) == 0 for _ in range(100)), "100 random loads and time steps")
ok_ts = all((lambda z_, l_, f_, n_, qp_, dt_, f2_: (z_ == l_ or M.fonStart(z_, M.newDstart(z_, l_, f_), l_) == f_) and M.cycleDown(n_, qp_, dt_) - M.cycleBasin(f_, f2_, n_, qp_, dt_) == (1 - f_ - f2_) * (qp_ * dt_))(rfr(0, 30), rfr(0, 30), rfr(0, 1), random.randint(0, 60), rfr(0, 90), rfr(1, 900), rfr(0, 1)) for _ in range(200))
R["pump_cycle_gap"]["ok"] &= ok_ts; R["pump_cycle_gap"]["detail"] += "; also 200 random cycles in exact rationals through checks/model.py"
EX["TStorage"] = [M.fonStart(Fr(11, 2), Fr(3), Fr(5)) == 5, M.fonStop(Fr(1), Fr(3), Fr(2)) == 2]

# ---------------------------------------------------------------- Tabular
import shape_tables as ST
TBL = ST.tables(); tbQ = {k: TBL["QNORM"][k] for k in (1, 3, 4, 5, 6, 7, 8, 9)}; tbD = {k: TBL["DNORM"][k] for k in (1, 3, 4, 5, 6, 7, 8, 9)}
tbQ0, tbQ1, tbA0, tbDa, tbC1, tbC2, tbS, tbEps, tbPsv = RV("tbq0 tbq1 tba0 tbda tbc1 tbc2 tbs tbeps tbps")
zAl = lambda s_: (-tbQ0 - tbC2 + s_ * tbA0) / (s_ + tbC1)
Z("tab_cross_on_line", [tbS + tbC1 != 0], (tbQ0 + tbS * (zAl(tbS) - tbA0)) + tbC1 * zAl(tbS) + tbC2 == 0)
zSl = (tbQ1 - tbQ0) / tbDa; zPsAt = lambda al_: tbQ0 + (al_ - tbA0) / tbDa * (tbQ1 - tbQ0)
ok_da0 = all((lambda q0, q1, a0, c1, c2: c1 == 0 or M.tabPs(q0, q1, a0, Fr(0), M.tabAlpha(q0, a0, M.segSlope(q0, q1, Fr(0)), c1, c2)) + c1 * M.tabAlpha(q0, a0, M.segSlope(q0, q1, Fr(0)), c1, c2) + c2 == 0)(rfr(0, 2), rfr(0, 2), rfr(0, 1), rfr(-3, 3), rfr(-3, 3)) for _ in range(200))
st_same, _ = refute([tbDa != 0, zSl + tbC1 != 0], zPsAt(zAl(zSl)) + tbC1 * zAl(zSl) + tbC2 == 0)
reg("tab_same_segment_exact", "z3+exact", st_same and ok_da0, "all reals with DALPHA nonzero by z3; DALPHA = 0 (Lean's x/0 = 0) on 200 random cases exactly")
ok_box = True
for _ in range(200):
    wd, wt, dx, af, qf, a1n, q1n = Fr(55, 100), Fr(55, 100), rfr(0.1, 20), rfr(1, 30), rfr(1, 90), rfr(0, 30), rfr(0, 90); o_ = tuple(rfr(0, 30) for _ in range(4))
    q0, q1, a0, da = rfr(0, 1), rfr(0, 1.1), rfr(0, 1), Fr(1, 50)
    c1, c2 = M.routC1(wd, wt, dx, af, qf), M.routC2(wd, wt, dx, qf, o_, a1n, q1n)
    if M.segSlope(q0, q1, da) + c1 == 0: continue
    al = M.tabAlpha(q0, a0, M.segSlope(q0, q1, da), c1, c2)
    ok_box &= M.box(wd, wt, dx, o_, M.routCommit(af, qf, a1n, q1n, al, M.tabPs(q0, q1, a0, da, al))) == 0
reg("tab_box_exact", "z3+exact", st_same and R["rout_box_exact"]["ok"] and ok_box, "from tab_same_segment_exact and rout_box_exact (both z3); 200 random conduits exactly")
tbR = tbPsv + zc1 * alpha_ + zc2
Z("tab_box_within_epsil", [qfull_ > 0, wd_ > 0, -tbEps <= tbR, tbR <= tbEps], And(-(qfull_ * wd_ * tbEps) <= zbox(O, (a1n_, alpha_ * afull_, q1n_, tbPsv * qfull_)), zbox(O, (a1n_, alpha_ * afull_, q1n_, tbPsv * qfull_)) <= qfull_ * wd_ * tbEps))
st_par, _ = refute([tbDa != 0, zSl + tbC1 == 0, tbC2 + tbQ0 - zSl * tbA0 == 0], zPsAt(tbA0 + tbDa / 2) + tbC1 * (tbA0 + tbDa / 2) + tbC2 == 0)
ok_par0 = all((lambda q0, q1, a0: M.tabPs(q0, q1, a0, Fr(0), a0) + 0 * a0 + (-q0) == 0)(rfr(0, 2), rfr(0, 2), rfr(0, 1)) for _ in range(50))
reg("tab_parallel_midpoint", "z3+exact", st_par and ok_par0, "all reals with DALPHA nonzero by z3; DALPHA = 0 exactly")
reg("search_order_rising", "exact", all(M.tabVisit(1, 1, m, 60) == M.upFromOne(m) for m in range(52)), "MMM = 0..51")
reg("search_order_falling", "exact", all(M.tabVisit(1, -1, m, 60) == M.upFromOne(m) for m in range(52)), "MMM = 0..51")
reg("flow_tables_fall_only_near_full", "exact", [M.falls(tbQ[k]) for k in (1, 3, 4, 5, 6, 7, 8, 9)] == [[49, 50], [49, 50], [49, 50], [49, 50], [50], [50], [49, 50], [49, 50]], "the eight tables as parsed from BLKDATA.f")
reg("depth_tables_fall", "exact", [M.falls(tbD[k]) for k in (1, 3, 4, 5, 6, 7, 8, 9)] == [[5], [2], [], [2, 3], [3, 4], [3, 4, 5], [], []], "the eight tables as parsed from BLKDATA.f")
tbX48, tbX50 = M.circCross(tbQ[1], 48, Fr(1, 5), Fr(-5, 4)), M.circCross(tbQ[1], 50, Fr(1, 5), Fr(-5, 4))
reg("circular_two_crossings", "exact", Fr(47, 50) <= tbX48 <= Fr(48, 50) and Fr(49, 50) <= tbX50 <= 1, "exact arithmetic on the printed table: ALPHA = %.6f and %.6f" % (float(tbX48), float(tbX50)))
zFa = tbA0 + (tbPsv - tbQ0) / (tbQ1 - tbQ0) * tbDa
Z("finda_inverts", [tbQ0 < tbQ1, tbDa != 0], tbQ0 + (zFa - tbA0) / tbDa * (tbQ1 - tbQ0) == tbPsv)
Z("finda_in_segment", [tbQ0 < tbPsv, tbPsv <= tbQ1, tbDa > 0], And(tbA0 < zFa, zFa <= tbA0 + tbDa))
ok_fn = all((lambda q, ps: M.findaLoop(ps + max(q + [Fr(0)]) + Fr(1, 1000), q, 1) is None and M.findaArea(ps + max(q + [Fr(0)]) + Fr(1, 1000), q, lambda i: Fr(i), Fr(7, 9), Fr(3)) == Fr(7, 9) * 3)([rfr(0, 2) for _ in range(random.randint(0, 52))], rfr(0, 1)) for _ in range(300))
reg("finda_none_above", "exact", ok_fn, "300 random tables of 0 to 52 entries")
reg("finda_stale_above_table", "exact", ok_fn, "300 random tables of 0 to 52 entries")
tbQq, tbP4, tbQo, tbQn = RV("tbq tbp4 tbqold tbqnew")
Z("finda_ratio_above_p4", [tbP4 > 0, tbQq <= tbP4 * tbQo, tbP4 * tbQn < tbQq, tbQn > 0], And(tbQn < tbQo, tbP4 < tbQq / tbQn))
tbSl, tbP2, tbD1, tbD2, tbDv = RV("tbslope tbp2 tbd1 tbd2 tbdv"); zW = tbSl + tbP2 * (tbD1 - tbD2) + tbDv; zWs = If(zW < tbSl, tbSl, zW)
Z("wslope_ge_slope", [], tbSl <= zWs)
Z("wslope_flat_when_deeper_downstream", [tbP2 >= 0, tbD1 <= tbD2, tbDv <= 0], zWs == tbSl)
reg("wslope_printed_circular", "exact", M.wslopeCard(Fr(1, 1000), Fr(1, 100), tbD[1][4], tbD[1][5], Fr(0)) == Fr(36301, 10000000), "exact arithmetic on the printed table")
tbFinda = tbQ[1][1:] + [Fr(0)]
EX["Tabular"] = [M.tabVisit(30, -1, 51, 60)[:4] == [30, 29, 28, 27], M.findaLoop(Fr(27, 25), tbFinda, 1) == 48, M.findaLoop(Fr(11, 10), tbFinda, 1) is None,
                 (tbD[1][2], tbD[1][3], tbD[1][4], tbD[1][5]) == (Fr(8574, 100000), Fr(24194, 100000), Fr(41581, 100000), Fr(1528, 10000))]

# ---------------------------------------------------------------- Qfull
def rdiv0(x): return M.rdiv(x, Fr(0))
qfN, qfJ = z3.Ints("qfniter qfj")
reg("level_of_call", "z3", refute([qfN >= 0, qfJ >= 0], (qfN + qfJ > qfN) == (0 < qfJ))[0], "all natural numbers: unsat")
qfO, qfT, qfE, qfB, qfQ, qfQ2 = RV("qfold qftarget qfeps qfbase qfq qfq2")
zRx = lambda o_, t_: o_ + (t_ - o_) / 2
Z("relax_halves_gap", [], qfT - zRx(qfO, qfT) == (qfT - qfO) / 2)
Z("relax_between", [qfO <= qfT], And(qfO <= zRx(qfO, qfT), zRx(qfO, qfT) <= qfT))
qfG, qfP = RV("qfgap qfpow")
st_rn, _ = refute([(qfT - zRx(qfQ, qfT) - qfG) == 0, qfG * qfP == qfT - zRx(qfQ, qfT)], qfG * (qfP * 2) == qfT - qfQ)
ok_rn = all((lambda t, q, k: (t - M.relaxN(t, k, q)) * Fr(2) ** k == t - q)(rfr(0, 90), rfr(0, 90), random.randint(0, 12)) for _ in range(200))
reg("relax_n_gap", "z3+exact", st_rn and ok_rn, "induction step by z3 over all reals; 200 random cases of 0 to 12 calls exactly")
Z("converged_within_half", [-(qfE * qfT) < qfT - qfO, qfT - qfO < qfE * qfT], And(-(qfE * qfT) / 2 < qfT - zRx(qfO, qfT), qfT - zRx(qfO, qfT) < qfE * qfT / 2))
qfR = z3.Function("qfsqrt", z3.RealSort(), z3.RealSort()); qfP1 = z3.Real("qfp1")
Z("qfull_target_ge_base", [Implies(tbSl <= zWs, qfR(tbSl) <= qfR(zWs)), qfP1 >= 0], qfP1 * qfR(tbSl) <= qfP1 * qfR(zWs), "all reals, any non-decreasing square root")
Z("relax_ge_base", [qfB <= qfQ, qfB <= qfT], qfB <= zRx(qfQ, qfT))
ok_rl = all((lambda b, q, ts: M.relaxList(q, ts) >= b)(rfr(0, 20), rfr(20, 90), [rfr(20, 90) for _ in range(random.randint(0, 30))]) for _ in range(200))
reg("qfull_ge_base", "z3+exact", R["relax_ge_base"]["ok"] and ok_rl, "induction step is relax_ge_base (z3); 200 random runs of 0 to 30 calls exactly")
qfD = z3.Real("qfdepth")
Z("wslope_uniform", [], If(tbSl + tbP2 * (qfD - qfD) + 0 < tbSl, tbSl, tbSl + tbP2 * (qfD - qfD) + 0) == tbSl, "all reals, any depth value")
st_c1, _ = refute([qfull_ != 0, wd_ != 0], zc1 * qfull_ == afull_ * dxdt_ * wt_ / wd_)
ok_c1 = all((lambda wt, dx, af, qf: M.routC1(Fr(0), wt, dx, af, qf) * qf == rdiv0(af * dx * wt))(rfr(0, 1), rfr(0, 20), rfr(1, 30), rfr(1, 90)) for _ in range(100))
reg("c1_times_qfull", "z3+exact", st_c1 and ok_c1, "all reals with WD nonzero by z3; WD = 0 (Lean's x/0 = 0) on 100 random cases exactly")
qfF1, qfF2 = RV("qff1 qff2")
Z("ps_falls_when_qfull_rises", [qfQ > 0, qfF1 > 0, qfF1 < qfF2], qfQ / qfF2 < qfQ / qfF1)
qfGf = z3.Function("qffinda", z3.RealSort(), z3.RealSort())
Z("upstream_area_falls_when_qfull_rises", [Implies(qfQ / qfF2 <= qfQ / qfF1, qfGf(qfQ / qfF2) <= qfGf(qfQ / qfF1)), qfQ > 0, qfF1 > 0, qfF1 < qfF2], qfGf(qfQ / qfF2) <= qfGf(qfQ / qfF1), "all reals, any non-decreasing FINDA")
qfQL, qfAL, qfSi, qfSL, qfAl = RV("qfql qfal qfsi qfsl qfalpha")
Z("tab_neighbour_residual", [qfQL + qfSi * (qfAl - qfAL) + tbC1 * qfAl + tbC2 == 0], (qfQL + qfSL * (qfAl - qfAL)) + tbC1 * qfAl + tbC2 == (qfSL - qfSi) * (qfAl - qfAL))
Z("steady_box", [], zbox(O, O) == oq2 - oq1)
zc2s = ((1 - wd_) * oq2 - (1 - wd_) * oq1 - wd_ * oq1 + dxdt_ * ((1 - wt_) * oa1 - (1 - wt_) * oa1 - wt_ * oa2)) / qfull_ / wd_
Z("steady_gain", [qfull_ != 0, wd_ != 0, alpha_ * afull_ == oa2, ps_ * qfull_ == oq2], oq2 - oq1 == qfull_ * wd_ * (ps_ + zc1 * alpha_ + zc2s))
EX["Qfull"] = [M.relaxN(Fr(26), 4, Fr(10)) == 25]

# ---------------------------------------------------------------- Functional
fnA, fnD, fnW, fnC, fnU, fnK, fnL, fnk, fnR, fnAAA, fnG1, fnG3, fnAf, fnD2 = RV("fnalpha fnd fnw fnc fnu fnkk fnl fnk fnr fnaaa fng1 fng3 fnafull fnd2")
Z("rect_radius_ratio", [fnD > 0, fnW > 0, fnA >= 0], (fnA * fnD * fnW / (fnW + 2 * fnA * fnD)) / (fnD * fnW / (2 * (fnD + fnW))) == fnA * (2 * (fnD / fnW) + 2) / (2 * (fnD / fnW) * fnA + 1))
st_sg, _ = refute([fnU == fnA * fnK / fnL, fnA != 0, fnK != 0, fnL != 0], fnC + fnA * (z3.Q(2, 3) * fnC / fnU) * (fnK / fnL - fnA * fnK * fnk / (fnL * fnL)) == fnC * (z3.Q(5, 3) - z3.Q(2, 3) * fnA * fnk / fnL))
_a, _K, _l0, _k = sp.symbols("alpha K l0 k", positive=True); _L = _l0 + _k * _a; _c = (_a * _K / _L) ** sp.Rational(2, 3)
sy_sg = sp.simplify(sp.diff(_a * _c, _a) - _c * (sp.Rational(5, 3) - sp.Rational(2, 3) * _a * _k / _L)) == 0
reg("slope_general", "z3+sympy", st_sg and sy_sg, "the algebra by z3 over all reals; that it is the derivative of ALPHA*(ALPHA*K/L)**(2/3), L linear, by sympy")
def zero_case(f): return all(f(rfr(-3, 3), rfr(-3, 3), rfr(-3, 3), rfr(-3, 3)) for _ in range(50))
st_r, _ = refute([fnAAA != 0], fnC * (z3.Q(5, 3) - z3.Q(2, 3) * fnA * (2 * fnR) / fnAAA) == fnC * ((-z3.Q(4, 3) * fnR) * fnA / fnAAA + z3.Q(5, 3)))
reg("dpsi_rect_card_is_slope", "z3+exact", st_r and zero_case(lambda c, a, r, x: c * (Fr(5, 3) - M.rdiv(Fr(2, 3) * a * 2 * r, Fr(0))) == c * (M.rdiv(-Fr(4, 3) * r * a, Fr(0)) + Fr(5, 3))), "all reals with AAA nonzero by z3; AAA = 0 exactly")
st_t, _ = refute([fnAAA != 0], fnC * (z3.Q(5, 3) - z3.Q(2, 3) * fnA * (2 * fnG1 - fnG3) / fnAAA) == fnC * (-z3.Q(2, 3) * fnA / fnAAA * (2 * fnG1 - fnG3) + z3.Q(5, 3)))
reg("dpsi_tri_card_is_slope", "z3+exact", st_t and zero_case(lambda c, a, g1, g3: c * (Fr(5, 3) - M.rdiv(Fr(2, 3) * a * (2 * g1 - g3), Fr(0))) == c * (M.rdiv(-Fr(2, 3) * a, Fr(0)) * (2 * g1 - g3) + Fr(5, 3))), "all reals with AAA nonzero by z3; AAA = 0 exactly")
zCard = fnC * (z3.Q(5, 3) - z3.Q(4, 3) * fnAf / fnW / fnD2); zTrue = fnC * (z3.Q(5, 3) - z3.Q(2, 3) * fnA * (2 * fnAf / fnW) / fnD2)
st_g, _ = refute([fnW != 0, fnD2 != 0], zCard - zTrue == -(fnC * z3.Q(4, 3) * (fnAf / fnW / fnD2) * (1 - fnA)))
def gap0(c, a, af, x):
    for w, d2 in ((Fr(0), x), (x, Fr(0)), (Fr(0), Fr(0))):
        card = c * (Fr(5, 3) - M.rdiv(M.rdiv(Fr(4, 3) * af, w), d2)); true = c * (Fr(5, 3) - M.rdiv(Fr(2, 3) * a * M.rdiv(2 * af, w), d2))
        if card - true != -(c * Fr(4, 3) * M.rdiv(M.rdiv(af, w), d2) * (1 - a)): return False
    return True
_w, _af, _e0 = sp.symbols("w afull e0", positive=True); _D1 = sp.Symbol("D1", positive=True); _D2 = _e0 + 2 * _af / _w * _a; _c12 = (_a * _D1 / _D2) ** sp.Rational(2, 3)
sy_12 = sp.simplify(sp.diff(_a * _c12, _a) - _c12 * (sp.Rational(5, 3) - sp.Rational(4, 3) * _af * _a / (_w * _D2))) == 0 and sp.simplify(sp.diff(_a * _c12, _a) - _c12 * (sp.Rational(5, 3) - sp.Rational(4, 3) * _af / (_w * _D2))) != 0
reg("dpsi_round_card_gap", "z3+sympy", st_g and zero_case(gap0) and sy_12, "the gap by z3 (zero divisors exactly); by sympy the derivative of PSI 86 carries the ALPHA and is not the card")
Z("dpsi_round_card_low", [fnC > 0, fnA < 1, fnAf > 0, fnW > 0, fnD2 > 0], zCard < zTrue)
fnS, fnB, fnP7, fnKc, fnA0, fnH = RV("fns fnb fnp7 fnkc fna0 fnh")
Z("round_bottom_chain_factor", [fnH != 0], ((fnS * (fnKc * (fnA0 + fnH)) + fnB) * fnP7 - (fnS * (fnKc * fnA0) + fnB) * fnP7) / fnH == fnS * fnP7 * fnKc)
fnFp, fnFm, fnM, fnE, fnG, fnC1, fnF = RV("fnfp fnfm fnm fne fng fnc1 fnf")
Z("central_difference_tenth", [], (fnFp - fnFm) / z3.Q(1, 100) == z3.Q(1, 10) * ((fnFp - fnFm) / z3.Q(1, 1000)))
Z("basket_slope_tenth", [], ((fnM * (fnA0 + z3.Q(1, 2000)) + fnB) - (fnM * (fnA0 - z3.Q(1, 2000)) + fnB)) / z3.Q(1, 100) == fnM / 10)
Z("newton_error_step", [fnG + fnC1 != 0], fnE - (fnM + fnC1) * fnE / (fnG + fnC1) == fnE * (fnG - fnM) / (fnG + fnC1))
Z("newton_tenth_c1_zero", [fnM != 0], fnE - (fnM + 0) * fnE / (fnM / 10 + 0) == -9 * fnE)
Z("newton_tenth_contracts_iff", [], (z3.Q(9, 10) * fnM < fnM / 10 + fnC1) == (z3.Q(4, 5) * fnM < fnC1))
Z("newton_fixed_point", [fnG + fnC1 != 0, fnF / (fnG + fnC1) == 0], fnF == 0)
fnP4, fnAm, fnA1, fnA2 = RV("fnp4 fnam fna1 fna2"); zExt = lambda a_: fnP4 + (a_ - fnAm) * (1 - fnP4) / (1 - fnAm)
Z("psi_extension_ends", [fnAm != 1], And(zExt(fnAm) == fnP4, zExt(z3.RealVal(1)) == 1))
st_es, _ = refute([fnAm != 1], zExt(fnA2) - zExt(fnA1) == (1 - fnP4) / (1 - fnAm) * (fnA2 - fnA1))
reg("psi_extension_slope", "z3+exact", st_es and all((lambda p4, a1, a2: M.psiExt(p4, Fr(1), a2) - M.psiExt(p4, Fr(1), a1) == M.rdiv(1 - p4, Fr(0)) * (a2 - a1))(rfr(0, 2), rfr(0, 1), rfr(0, 1)) for _ in range(50)), "all reals with ALFMAX not 1 by z3; ALFMAX = 1 exactly")

# ---------------------------------------------------------------- Slop
def sl_rank(up, cands):
    """a rank that falls on every step upstream, if the Lean hypothesis `hr` can be met; else None"""
    cs = set(cands)
    if any(u not in cs for i in cs for u in up.get(i, [])): return None
    rank, state = {}, {}
    def go(i):
        if state.get(i) == 1: raise ValueError
        if i in rank: return rank[i]
        state[i] = 1; r = 1 + max([go(u) for u in up.get(i, [])] + [-1]); state[i] = 2; rank[i] = r; return r
    try:
        for i in cs: go(i)
    except ValueError: return None
    return rank
slU = [1, 2, 3, 7]; slSubs = [[u for k, u in enumerate(slU) if m >> k & 1] for m in range(16)]
slAll = [({1: a, 2: b, 3: c}, [1, 2, 3]) for a in slSubs for b in slSubs for c in slSubs]          # every upstream relation on three elements, 7 standing for a number that is no element
def sl_rand():
    n = random.randint(1, 9); ids = random.sample(range(1, 40), n); kind = random.random()
    up = {}
    for k, i in enumerate(ids):
        pool = ids[:k] if kind < 0.5 else ids + [77]
        up[i] = random.sample(pool, min(len(pool), random.randint(0, 3)))
    cands = ids[:]; random.shuffle(cands)
    if random.random() < 0.2: cands = cands + [random.choice(cands)]
    return up, cands
slCases = slAll + [sl_rand() for _ in range(3000)]
def sl_done(up, cands, good):
    if good: return M.slopRun(up, cands, random.randint(0, len(cands)), [])
    pool = list(set(cands)) + [7, 77]; return random.sample(pool, random.randint(0, min(4, len(pool))))
slD = [(up, c, sl_done(up, c, g)) for up, c in slCases for g in (True, False)]
slNote = "all 4,096 upstream relations on three elements (with a number that is no element) and 3,000 random networks of 1 to 9 elements"
reg("slop_elig_spec", "exact", all(M.slopElig(up, d, i) == (i not in d and all(u in d for u in up.get(i, []))) for up, c, d in slD for i in c + [7]), slNote)
reg("slop_pass_good", "exact", all(M.slopGood(up, M.slopPass(up, c, d)) for up, c, d in slD if M.slopGood(up, d)), slNote + "; every good list tried")
reg("slop_order_good", "exact", all(M.slopGood(up, M.slopRun(up, c, n, d)) for up, c, d in slD if M.slopGood(up, d) for n in range(len(c) + 2)), slNote)
reg("slop_upstream_present", "exact", all(u in d for up, c, d in slD if M.slopGood(up, d) for i in d for u in up.get(i, [])), slNote)
reg("slop_pass_subset", "exact", all(x in d or x in c for up, c, d in slD for x in M.slopPass(up, c, d)), slNote)
reg("slop_run_subset", "exact", all(x in d or x in c for up, c, d in slD for n in (1, 2, len(c)) for x in M.slopRun(up, c, n, d)), slNote)
reg("slop_missing_upstream_never", "exact", all(i not in M.slopRun(up, c, n, []) for up, c in slCases for n in range(len(c) + 2) for i in up for u in up[i] if u not in c), slNote)
reg("slop_unsequenced_blocks_downstream", "exact", all(i not in r for up, c in slCases for n in range(len(c) + 2) for r in [M.slopRun(up, c, n, [])] for i in up for u in up[i] if u not in r), slNote)
reg("slop_stuck_stays", "exact", all(M.slopRun(up, c, n, d) == d for up, c, d in slD if M.slopPass(up, c, d) == d for n in range(5)), slNote)
slR = [(up, c, d, sl_rank(up, c)) for up, c, d in slD]; slR = [x for x in slR if x[3] is not None]
reg("slop_progress", "exact", all(any(M.slopElig(up, d, j) for j in c) for up, c, d, r in slR if any(i not in d for i in c)), slNote + "; the %d of them that are loop-free with every upstream number an element" % len(slR))
reg("slop_left_le", "exact", all(M.slopLeft(c, [i] + d) <= M.slopLeft(c, d) for up, c, d in slD for i in c + [7]), slNote)
reg("slop_left_lt", "exact", all(M.slopLeft(c, [i] + d) < M.slopLeft(c, d) for up, c, d in slD for i in c if i not in d), slNote)
reg("slop_pass_left", "exact", all(M.slopLeft(c, M.slopPass(up, c, d)) + 1 <= M.slopLeft(c, d) or M.slopLeft(c, d) == 0 for up, c, d, r in slR), slNote + "; loop-free ones")
reg("slop_run_left", "exact", all(M.slopLeft(c, M.slopRun(up, c, n, d)) + n <= M.slopLeft(c, d) or M.slopLeft(c, M.slopRun(up, c, n, d)) == 0 for up, c, d, r in slR for n in range(len(c) + 2)), slNote + "; loop-free ones")
reg("slop_complete", "exact", all(i in M.slopRun(up, c, len(c), []) for up, c in slCases if sl_rank(up, c) is not None for i in c), slNote + "; loop-free ones")
slB = list(M.EXEC_STEP); slLists = [list(x) for k in range(4) for x in itertools.product(slB, repeat=k)]
reg("tape_count_append", "exact", all(M.tapeCount(a + b) == M.tapeCount(a) + M.tapeCount(b) for a in slLists for b in slLists if len(a) + len(b) <= 5), "every pair of runs of up to five blocks in all")
reg("storage_does_not_count", "exact", all(M.tapeCount(a + ["storage"] + b) == M.tapeCount(a + b) for a in slLists for b in slLists if len(a) + len(b) <= 5), "every pair of runs of up to five blocks in all")
EX["Slop"] = [M.slopRun({3: [2], 2: [1]}, [1, 2, 3], 3, []) == [3, 2, 1], M.slopRun({3: [2], 2: [3]}, [1, 2, 3], 3, []) == [1],
              M.slopRun({3: [2], 2: [7]}, [1, 2, 3], 3, []) == [1], M.tapeCount(["runoff", "transport", "storage", "receiving"]) == 3]

# ---------------------------------------------------------------- Highrf
hfQ, hfN, hfO, hfU, hfHm, hfS, hfSqm, hfE, hfF, hfC, hfOp, hfK, hfDt, hfQi, hfMn, hfBig, hfQr, hfQo, hfX = RV("hfq hfn hfo hfu hfhm hfs hfsqm hfe hff hfc hfop hfk hfdt hfqi hfmn hfbig hfqr hfqo hfx")
hfpw = z3.Function("hfpw", z3.RealSort(), z3.RealSort())
zUa = lambda q, n, o: q * 449 / n / o; zOpra = lambda q, n, u: 449 * q / (n * u)
zDs = lambda c, e, op, k, m: c * e * (op / k) * z3.Q(835, 100) * ((z3.RealVal(m) if isinstance(m, int) else m) / 1440)
zQqrm = lambda u: u * 15 / 449
reg("hrf_units_even", "exact", all(M.hrfUnits(b, k) % 2 == 0 for b in (True, False) for k in range(400)), "both branches, K = 0..399")
reg("hrf_units_ge_four", "exact", all(M.hrfUnits(b, k) >= 4 for b in (True, False) for k in range(400) if (not b) or k >= 5), "both branches, K = 0..399")
Z("hrf_unit_flow", [hfQ < 62 * hfK, hfK <= hfN], hfQ < 62 * hfN)
Z("design_rate_is_max", [hfQ != 0, hfN != 0, hfO != 0], zOpra(hfQ, hfN, zUa(hfQ, hfN, hfO)) == hfO)
Z("head_at_design", [hfpw(1) == 1, hfO != 0, hfSqm != 0], hfpw(hfO / hfO) * z3.Q(2, 5) * hfHm + (hfO / hfO) * (hfSqm / hfSqm) * z3.Q(3, 5) * hfHm == hfHm, "all reals, any function pw with pw(1) = 1")
Z("first_trigger_below_hm", [hfHm > 0, hfN >= 1], hfHm * z3.Q(9, 10) * (hfN - 1) / hfN < hfHm)
zFac = If(hfS * 20 / hfSqm > 1, 1, hfS * 20 / hfSqm)
Z("factor_range", [hfS >= 0, hfSqm > 0], And(zFac >= 0, zFac <= 1))
Z("eff_range", [hfE >= 0, hfF >= 0, hfF <= 1], And(hfE / 2 <= z3.Q(1, 2) * hfE * (1 + hfF), z3.Q(1, 2) * hfE * (1 + hfF) <= hfE))
Z("eff2_is_mean", [hfN != 0], (z3.Q(1, 2) + hfN - 1) * hfE / hfN * hfN == (hfN - 1) * hfE + hfE / 2)
zLoss = hfQi * hfC * z3.Q(646, 1000) * z3.Q(835, 100) * hfDt / 1440 - hfQi * (hfC * (1 - hfE)) * z3.Q(646, 1000) * z3.Q(835, 100) * hfDt / 1440
Z("bed_matches_flow", [hfN != 0, hfU != 0], zDs(hfC, hfE, zOpra(hfQi, hfN, hfU), 695, hfDt) * (hfN * hfU) * (695 * 646) == zLoss * (449 * 1000))
Z("dbod_659", [], zDs(hfC, hfE, hfOp, 659, hfDt) * 659 == zDs(hfC, hfE, hfOp, 695, hfDt) * 695)
Z("dbod_659_high", [zDs(hfC, hfE, hfOp, 695, hfDt) >= 0], zDs(hfC, hfE, hfOp, 695, hfDt) * 1054 <= zDs(hfC, hfE, hfOp, 659, hfDt) * 1000)
hf_ten, _ = refute([], hfC * hfE * hfX * z3.Q(835, 100) * (z3.RealVal(10) / 1440) * hfDt == hfC * hfE * hfX * z3.Q(835, 100) * (hfDt / 1440) * 10)       # hfX stands for OPRA/k
reg("ten_minute_ratio", "z3+exact", hf_ten and all(M.hrfDs(c, e, o, k, Fr(10)) * d == M.hrfDs(c, e, o, k, d) * 10 for c, e, o, d in ((rfr(0, 9), rfr(0, 1), rfr(0, 30), rfr(0, 10)) for _ in range(50)) for k in (Fr(0), Fr(695), Fr(659))),
    "all reals by z3 with OPRA/k as one unknown; k = 0, 695 and 659 on 50 random cases exactly")
hfLists = [[random.random() < 0.5 for _ in range(random.randint(0, 12))] for _ in range(300)]
reg("sbod_ignores_run", "exact", all(M.hrfSbod(d, [False] * m + l) == M.hrfSbod(d, l) for l in hfLists for m in (0, 1, 7) for d in (Fr(3), rfr(0, 5))), "300 random lists of steps, runs of 0, 1 and 7 steps before them")
reg("sbod_backwash_step", "exact", all(M.hrfSbod(d, [True] + l) == d + M.hrfSbod(d, l) for l in hfLists for d in (Fr(3), rfr(0, 5))), "300 random lists of steps")
Z("backwash_mass_is_bed", [hfQr != 0], hfU * hfS * 1440 / (10 * hfQr * z3.Q(646, 1000) * z3.Q(835, 100)) * hfQr * z3.Q(646, 1000) * z3.Q(835, 100) * 10 / 1440 == hfU * hfS)
Z("backwash_flow_at_design", [hfN != 0, hfO != 0], zQqrm(zUa(hfQ, hfN, hfO)) == 15 * hfQ / (hfN * hfO))
Z("effluent_negative_iff", [], (hfQi - zQqrm(hfU) < 0) == (hfQi < zQqrm(hfU)))
Z("effluent_load_negative", [hfQo < 0, hfC > 0, hfK > 0], hfQo * hfC * hfK < 0)
Z("hrf_water_consistent", [], hfQi * hfDt * 60 - zQqrm(hfU) * hfDt * 60 == (hfQi - zQqrm(hfU)) * hfDt * 60)
reg("backwash_loop_count", "exact", all(M.hrfLoop(nd, f, k) == nd - k for nd in range(0, 90) for k in range(0, nd) for f in (nd - k, nd - k + 1, nd + 5)), "NDTBW = 0..89, every KDTBW below it, three amounts of fuel")
reg("backwash_steps_total", "exact", all(1 + M.hrfLoop(nd, f, 0) == nd + 1 for nd in range(1, 200) for f in (nd, nd + 1, 2 * nd)), "NDTBW = 1..199")
Z("big_leaves_minimum", [hfMn <= hfBig], If(hfBig < hfMn, hfBig, hfMn) == hfMn)
hfB = Fr(10) ** 12
hfRuns = [[random.choice((hfB, rfr(0, 5000), rfr(0, 5000))) for _ in range(random.randint(0, 20))] for _ in range(400)]
reg("big_stays_maximum", "exact", all(M.trMaxRun(hfB, xs) == hfB for xs in hfRuns), "400 random runs of 0 to 20 steps")
reg("big_is_the_maximum", "exact", all(M.trMaxRun(mx, xs) == hfB for xs in hfRuns if hfB in xs for mx in (Fr(0), rfr(0, 9000), hfB)), "400 random runs, three starting values")
reg("big_in_sum", "exact", all(hfB <= M.trSum(xs) for xs in hfRuns if hfB in xs), "400 random runs")
EX["Highrf"] = [all(M.hrfH1(hm, Fr(4)) == Fr(27, 40) * hm for hm in (Fr(15), Fr(-2), Fr(7, 3))), 1 + M.hrfLoop(3, 10, 0) == 4, 1 + M.hrfLoop(79, 100, 0) == 80,
                M.hrfDs(Fr(100), Fr(1, 2), Fr(24), Fr(695), Fr(10)) == 20 * M.hrfDs(Fr(100), Fr(1, 2), Fr(24), Fr(695), Fr(1, 2)), M.hrfSbod(Fr(3), [False] * 9 + [True, True]) == M.hrfSbod(Fr(3), [True, True])]

# ---------------------------------------------------------------- GutterOrder
def go_rand():
    """gutters 1..n, each draining to the inlet (0) or to any gutter, itself included: trees, loops, both"""
    n = random.randint(1, 14); down = {g: (0 if random.random() < 0.3 else random.randint(1, n)) for g in range(1, n + 1)}
    up = {}
    for g, d in down.items():
        if d: up.setdefault(d, []).append(g)
    return up, [g for g, d in down.items() if d == 0], down, n
def go_off(down):
    """gutters whose way downstream never reaches the inlet"""
    off = set()
    for g in down:
        seen, x = set(), g
        while x and x not in seen: seen.add(x); x = down[x]
        if x: off.add(g)
    return off
goCases = [go_rand() for _ in range(3000)]; goF = lambda n: (0, 1, n // 2, n, n + 3, 160)
goNote = "3,000 random sets of 1 to 14 gutter cards (trees, loops and both), six amounts of fuel"
reg("gut_queue_kept", "exact", all(y in M.gutBfs(up, f, q) for up, q, d, n in goCases for f in goF(n) for y in q), goNote)
reg("gut_order_upstream_later", "exact", all(M.gutLater(up, f, M.gutBfs(up, f, q)) for up, q, d, n in goCases for f in goF(n)), goNote)
goL = [(up, k, l) for up, q, d, n in goCases for f in goF(n) for l in [M.gutBfs(up, f, q)] for k in (len(l), len(l) + 2)] + \
      [(up, k, l) for up, q, d, n in goCases[:600] for l in [random.sample(range(1, n + 1), random.randint(0, n))] for k in (len(l),) if M.gutLater(up, k, l)]
reg("gut_later_closed", "exact", all(u in l for up, k, l in goL if M.gutLater(up, k, l) and len(l) <= k for x in l for u in up.get(x, [])), "the lists found above and 600 random lists, those that meet the hypothesis")
reg("gut_order_closed", "exact", all(u in l for up, q, d, n in goCases for f in goF(n) for l in [M.gutBfs(up, f, q)] if len(l) <= f for x in l for u in up.get(x, [])), goNote)
reg("gut_off_tree_never_ordered", "exact", all(not (go_off(d) & set(M.gutBfs(up, f, q))) for up, q, d, n in goCases for f in goF(n)) and sum(1 for up, q, d, n in goCases if go_off(d)) > 500,
    goNote + "; S is the set of gutters whose way downstream never reaches the inlet")
goArr = [[random.choice((0, 0, random.randint(1, 160))) for _ in range(random.randint(0, 30))] for _ in range(1000)]
reg("shift_length", "exact", all(len(M.gutShift(l)) == len(l) for l in goArr), "1,000 random arrays of 0 to 30 entries")
reg("filter_zeros", "exact", all([x for x in [0] * z if x != 0] == [] for z in range(200)), "z = 0..199")
reg("shift_order_then_old", "exact", all(M.gutShift([0] * z + b) == b + ([0] * z + b)[len(b):] for z in range(0, 12) for b in ([random.randint(1, 160) for _ in range(random.randint(0, 12))] for _ in range(60))), "z = 0..11, 60 random orders each")
EX["GutterOrder"] = [M.gutBfs({1: [2, 3], 2: [4]}, 160, [1])[::-1] == [4, 3, 2, 1], M.gutBfs({5: [6, 7], 6: [5]}, 160, [1]) == [1],
                     M.gutShift([0, 0, 0, 0, 2, 1]) == [2, 1, 0, 0, 2, 1], M.gutShift([0, 0, 3, 2, 1]) == [3, 2, 1, 2, 1]]

# ---------------------------------------------------------------- SfqualLoads
sqA, sqB, sqC, sqD, sqR, sqAs, sqT, sqCb, sqRate, sqCc, sqTot = RV("sqa sqb sqc sqd sqr sqas sqt sqcb sqrate sqcc sqtot")
sqL = lambda n, lo=0: [rfr(lo, 20) for _ in range(n)]
sqLists = [sqL(random.randint(0, 9)) for _ in range(600)]
reg("atot_one", "exact", all(M.atotInlet([a]) == a for a in sqL(50, -5)), "50 random areas")
reg("atot_two", "exact", all(M.atotInlet([a, b]) == a + b for a, b in zip(sqL(50, -5), sqL(50, -5))), "50 random pairs")
reg("atot_three", "exact", all(M.atotInlet([a, b, c]) == a + b + 2 * c for a, b, c in zip(sqL(50, -5), sqL(50, -5), sqL(50, -5))), "50 random triples")
reg("atot_four", "exact", all(M.atotInlet([a, b, c, d]) == a + b + 2 * c + 3 * d for a, b, c, d in zip(sqL(50, -5), sqL(50, -5), sqL(50, -5), sqL(50, -5))), "50 random sets of four")
reg("sum_nonneg", "exact", all(M.qsum(l) >= 0 for l in sqLists), "600 random lists of 0 to 9 areas")
reg("take_nonneg", "exact", all(M.qsum(l[:n]) >= 0 for l in sqLists for n in range(0, 11)), "600 random lists, 0 to 10 taken")
reg("atot_more_covers", "exact", all(M.qsum(l) <= M.atotAdd(l) + M.atotMore(l) for l in sqLists), "600 random lists")
reg("atot_ge_total", "exact", all(M.qsum(l) <= M.atotInlet(l) for l in sqLists), "600 random lists")
reg("atot_three_exceeds", "exact", all(M.qsum([a, b, c] + r) < M.atotInlet([a, b, c] + r) for r in sqLists[:300] for a, b, c in [(rfr(-5, 20), rfr(-5, 20), rfr(0, 20) + Fr(1, 1000))]), "300 random lists behind three areas, the first two of any sign")
sqE = [[rfr(0, 1) for _ in range(random.randint(0, 12))] for _ in range(400)]
reg("bod_storm_balance", "exact", all(M.bodWashed(po, es) + M.bodRemain(po, es) == po for es in sqE for po in (rfr(-3, 50),)), "400 random storms of 0 to 12 steps")
reg("bod_remain_nonneg", "exact", all(M.bodRemain(po, es) >= 0 for es in sqE for po in (rfr(0, 50),)), "400 random storms")
reg("bod_storm_le", "exact", all(M.bodWashed(po, es) <= po for es in sqE for po in (rfr(0, 50),)), "400 random storms")
Z("drain_area_free", [sqAs != 0, sqCb != 0], (sqR * sqAs * sqT * z3.Q(748, 100)) / (sqCb * sqAs) == sqR * sqT * z3.Q(748, 100) / sqCb)
sqCs = [[rfr(-1, 1) for _ in range(random.randint(0, 12))] for _ in range(400)]
reg("cb_increments_sum", "exact", all(M.qsum(M.cbIncs(pc, pv, cs)) == M.cbLast(pc, pv, cs) - pv for cs in sqCs for pc, pv in [(rfr(-2, 9), rfr(-2, 9))]), "400 random runs of 0 to 12 steps")
reg("cb_last_le", "exact", all(M.cbLast(pc, pv, cs) <= pc for cs in sqCs for pc in (rfr(0, 9),) for pv in (pc * rfr(-1, 1),)), "400 random runs")
Z("wash_first_step_dust_free", [sqTot != 0], sqAs * sqRate * sqCc * sqTot / sqTot == sqAs * sqRate * sqCc)
reg("coli_inlet_one_factor", "exact", all(M.coliSum(k, dt, ps) == M.rdiv(M.coliFactor(k) * M.qsum(ps), dt) for ps in sqLists[:200] for k in range(0, 7) for dt in (Fr(5), Fr(0), rfr(0, 10))), "200 random lists, land uses 0 to 6, three time steps (one of them zero)")
reg("tc_second", "exact", all(M.tcSecond(c, n) == n * c for n in range(0, 60) for c in (Fr(1), rfr(-3, 9))), "n = 0..59")
reg("tc_inlet_closed", "exact", all(2 * M.tcInlet(c1, c2, n) == 2 * n * c1 + n * (n + 1) * c2 for n in range(0, 60) for c1, c2 in ((Fr(1), Fr(1)), (rfr(-3, 9), rfr(-3, 9)))), "n = 0..59")
EX["SfqualLoads"] = [M.atotInlet([Fr(10)] * 3) == 40, M.atotInlet([Fr(5)] * 6) == 80, M.atotInlet([Fr(1)] * 8) == 26, M.coliFactor(4) == M.coliFactor(5), M.tcInlet(Fr(1), Fr(1), 36) == 702]

# ---------------------------------------------------------------- Melt
mlY1, mlY2, mlK, mlA, mlB, mlD, mlE = z3.Ints("mly1 mly2 mlk mla mlb mld mle")
zf30 = lambda a: If(a >= 0, a / 30, -((-a) / 30))                       # z3's integer / rounds down for a positive divisor
zint = lambda y1, y2, k: zf30((y2 - y1) * k) + y1
Z("fdiv30_toward_zero", [], And(z3.Implies(mlA >= 0, And(30 * zf30(mlA) <= mlA, mlA < 30 * zf30(mlA) + 30)), z3.Implies(mlA <= 0, And(mlA <= 30 * zf30(mlA), 30 * zf30(mlA) < mlA + 30))), "all integers")
R["fdiv30_toward_zero"]["ok"] &= all((30 * M.fdiv30(a) <= a < 30 * M.fdiv30(a) + 30) if a >= 0 else (a <= 30 * M.fdiv30(a) < a + 30) for a in range(-2000, 2001)) and all(M.fdiv30(a) == int(a / 30) for a in range(-2000, 2001))
Z("interp_start", [], zint(mlY1, mlY2, 0) == mlY1, "all integers")
Z("interp_end", [], zint(mlY1, mlY2, 30) == mlY2, "all integers")
mlGrid = [(y1, y2, k) for y1 in list(range(0, 61, 7)) + [381, 807, 1265] for y2 in list(range(0, 61, 5)) + [534, 939, 1166] for k in range(0, 31)]
reg("interp_between_rising", "exact", all(y1 <= M.interpDay(y1, y2, k) <= y2 for y1, y2, k in mlGrid if y1 <= y2), "%d grid points, k = 0..30" % len(mlGrid))
reg("interp_between_falling", "exact", all(y2 <= M.interpDay(y1, y2, k) <= y1 for y1, y2, k in mlGrid if y2 <= y1), "the same grid")
def ml_idx():
    tab = [random.choice((random.randint(0, 1500), random.randint(700, 800))) for _ in range(400)]
    return (lambda i: tab[i] if i < 400 else 0), tab
mlCases = [ml_idx() for _ in range(600)]; mlFI = [(f, i) for f in (0, 1, 5, 60, 360) for i in (1, 2, 17, 300)]
reg("first_above_bounds", "exact", all(i <= M.firstAbove(idx, f, i) <= i + f for idx, tab in mlCases for f, i in mlFI if i + f < 400), "600 random daily tables, 20 pairs of start day and days left")
reg("first_above_found", "exact", all(idx(M.firstAbove(idx, f, i)) > 750 for idx, tab in mlCases for f, i in mlFI if i + f < 400 and M.firstAbove(idx, f, i) < i + f), "the same")
reg("mfrez_no_freezing", "exact", all(M.firstAbove(lambda j: c, f, i) == i + f for c in (0, 700, 750) for f in range(0, 365, 7) for i in (1, 5, 200)), "three tables never above 750")
reg("freeze_area_grows", "exact", all(M.freezeRun(idx, f, i, acc)[1] >= acc for idx, tab in mlCases for f, i in mlFI if i + f < 400 for acc in (0, -50, 999)), "600 random daily tables")
reg("freeze_area_positive", "exact", all(M.freezeRun(idx, f + 1, i, 0)[1] >= 1 for idx, tab in mlCases for f, i in mlFI if i + f + 1 < 400 and idx(i) > 750), "the same, starting on a day above 750")
reg("melt_end_bounds", "exact", all(i <= M.meltEnd(idx, na, f, i, acc) <= i + f for idx, tab in mlCases for f, i in mlFI if i + f < 400 for na in (1, 500, 40000) for acc in (0, -30)), "600 random daily tables, three areas")
Z("melt_span_positive", [z3.Not(mlD < mlB), z3.Not(mlD >= mlE)], And(0 <= mlD - mlB, mlD - mlB < mlE - mlB, 0 < mlE - mlB), "all integers")
mlR, mlS, mlG, mlDi, mlRi, mlSi, mlCa, mlCy, mlCp = RV("mlr mls mlg mldi mlri mlsi mlca mlcy mlcp")
Z("sinfil_range", [mlR >= 0, mlS >= 0, mlS <= 1], And(0 <= mlR * mlS, mlR * mlS <= mlR))
Z("groundwater_replaces", [mlG > 0], If(mlG > 0, mlG, mlRi + mlSi + mlDi) == mlG)
reg("tstc_type9_falls_into_pumps", "exact", M.tstrBranch(9) == 2900 and M.tstcBranch(9) == M.tstcBranch(6) == 4600, "the two lists of labels")
reg("flooded_unit_ends_the_summary", "exact", all(M.tstcPrinted(k, [(True, True)] + rest) == [] for k in (1, 2) for rest in ([], [(True, False)], [(False, False), (True, False)], [(True, True)])), "four tails")
Z("tstc_cost_units", [], mlCa * 43560 / 43560 + mlCy * 27 / 27 + mlCp == mlCa + mlCy + mlCp)
EX["Melt"] = [M.interpDay(0, 10, 29) == 9, M.interpDay(10, 0, 1) == 10, M.firstAbove(lambda j: 700, 360, 1) == 361, M.meltEnd(lambda j: 700, 1000, 61, 300, 0) == 319,
              M.meltEnd(lambda j: 749, 1000, 61, 300, 0) == 361, M.tstcPrinted(1, [(True, True), (True, False)]) == [], M.tstcPrinted(1, [(True, False), (True, True)]) == [1]]

# ---------------------------------------------------------------- Boundary
bdRuns = []
for _ in range(400):
    cs, hi = rfr(0, 30), rfr(0, 20)
    steps = [(rfr(0, 9000), cs + hi * Fr(random.randint(0, 100), 100)) for _ in range(random.randint(0, 12))]
    xme = 1 + rfr(0, 5000) * random.choice((0, 1)); xmeo = hi * (xme - 1) * Fr(random.randint(0, 100), 100)
    bdRuns.append((cs, hi, steps, xme, xmeo))
reg("ebb_run_bounds", "exact", all((lambda r: 1 <= r[0] and 0 <= r[1] <= hi * (r[0] - 1))(M.ebbRun(cs, (xme, xmeo), steps)) for cs, hi, steps, xme, xmeo in bdRuns), "400 random ebb runs of 0 to 12 steps")
bdX, bdXme, bdXmeo, bdCs, bdHi, bdC, bdConc, bdQin, bdVol, bdDq = RV("bdx bdxme bdxmeo bdcs bdhi bdc bdconc bdqin bdvol bddq")
zfc = lambda x, xme, xmeo, cs: x / xme * xmeo + cs
Z("flood_conc_bounds", [bdX >= 0, bdX <= 1, bdXme >= 1, bdXmeo >= 0, bdXmeo <= bdHi * (bdXme - 1), bdHi >= 0], And(bdCs <= zfc(bdX, bdXme, bdXmeo, bdCs), zfc(bdX, bdXme, bdXmeo, bdCs) <= bdCs + bdHi))
zsrc = lambda c, madd, vol, dq: c + madd / vol * dq
bdZero = lambda f: all(f(rfr(0, 20), rfr(0, 20), rfr(0, 9000), Fr(0), rfr(1, 4000)) for _ in range(50))        # VOL = 0: Lean's x/0 = 0
ok, r = refute([bdDq != 0, bdVol != 0], zsrc(bdC, bdConc * bdQin / bdDq, bdVol, bdDq) == bdC + bdConc * bdQin / bdVol)
reg("ocean_step_free_of_deltq", "z3+exact", ok and bdZero(lambda c, conc, qin, vol, dq: M.sourceStep(c, M.rdiv(conc * qin, dq), vol, dq) == c + M.rdiv(conc * qin, vol)), "z3 with VOL != 0: %s; VOL = 0 by exact evaluation" % r)
Z("ocean_never_lowers", [bdDq != 0, bdConc >= 0, bdQin >= 0, bdVol > 0], bdC <= zsrc(bdC, bdConc * bdQin / bdDq, bdVol, bdDq))
reg("clean_ocean_changes_nothing", "exact", all((lambda c, xme, xmeo, qin, vol, dq: M.sourceStep(c, M.rdiv(M.floodConc(Fr(0), xme, xmeo, Fr(0)) * qin, dq), vol, dq) == c)(rfr(0, 20), random.choice((Fr(0), rfr(1, 9000))), rfr(0, 90000), rfr(0, 9000), random.choice((Fr(0), rfr(1, 90000))), random.choice((Fr(0), rfr(1, 4000)))) for _ in range(400)), "400 random cases, zeros included")
bdHalf = bdDq / 2
ok, r = refute([bdDq != 0, bdVol != 0], zsrc(zsrc(bdC, bdConc * bdQin / bdHalf, bdVol, bdHalf), bdConc * bdQin / bdHalf, bdVol, bdHalf) - bdC == 2 * (zsrc(bdC, bdConc * bdQin / bdDq, bdVol, bdDq) - bdC))
reg("halving_the_step_doubles_it", "z3+exact", ok and bdZero(lambda c, conc, qin, vol, dq: M.sourceStep(M.sourceStep(c, M.rdiv(conc * qin, dq / 2), vol, dq / 2), M.rdiv(conc * qin, dq / 2), vol, dq / 2) - c == 2 * (M.sourceStep(c, M.rdiv(conc * qin, dq), vol, dq) - c)), "z3 with VOL != 0: %s; VOL = 0 by exact evaluation" % r)
def bd_state(): return (random.randint(0, 3), 1 + rfr(0, 9000), rfr(0, 90000), rfr(0, 50))
bdT = [(rfr(0, 1), rfr(0, 30), rfr(1, 4000), bd_state(), rfr(0, 9000), rfr(1, 9000), rfr(0, 40)) for _ in range(600)]
reg("ebb_keeps_load", "exact", all(M.tideStep(x, cs, dq, s, -qin * random.choice((0, 1)), qou, c)[3] == s[3] for x, cs, dq, s, qin, qou, c in bdT), "600 random states with IFLG 0 to 3, outflow above zero, inflow zero or below")
reg("flood_sets_load", "exact", all(M.tideStep(x, cs, dq, (1,) + s[1:], qin + 1, qou * random.choice((0, 1)), c)[3] == M.rdiv(M.floodConc(x, s[1], s[2], cs) * (qin + 1), dq) for x, cs, dq, s, qin, qou, c in bdT), "600 random states with IFLG = 1 and inflow above zero")
reg("slack_forgets_the_ebb", "exact", all((lambda r: r[1] == 1 + qou and r[2] == qou * (c - cs))(M.tideStep(x, cs, dq, M.tideStep(x, cs, dq, (2,) + s[1:], Fr(0), Fr(0), qin), Fr(0), qou, c)) for x, cs, dq, s, qin, qou, c in bdT), "600 random states with IFLG = 2")
bdDt, bdAs, bdS, bdW1, bdP, bdD, bdQou = RV("bddt bdas bds bdw1 bdp bdd bdqou")
zwp = lambda dt, as_, sumq: dt / as_ * (-sumq - bdW1 * bdP)                    # the power is one unknown number
Z("weir_booked_outflow", [bdAs != 0, bdDt != 0], zwp(bdDt, bdAs, bdS) * bdAs / bdDt + bdS == -(bdW1 * bdP), "all reals, the power as an unknown number")
Z("weir_fixed_point", [bdAs != 0, zwp(bdDt, bdAs, bdS) == bdD], bdAs * bdD == bdDt * (-bdS - bdW1 * bdP), "all reals, the power as an unknown number")
ok, r = refute([bdAs != 0], zwp(bdDt, bdAs, bdQou + bdS) == zwp(bdDt, bdAs, bdS) - bdDt / bdAs * bdQou)
bdPw = lambda v: v * v * v / 7 + 1
reg("half_step_counts_weir_twice", "z3+exact", ok and all((lambda dt, s_, q, w1, h, d: M.weirPass(dt, Fr(0), q + s_, w1, bdPw, h, d) == M.weirPass(dt, Fr(0), s_, w1, bdPw, h, d) - M.rdiv(dt, Fr(0)) * q)(rfr(1, 300), rfr(-900, 900), rfr(0, 900), rfr(0, 2000), rfr(0, 5), rfr(-1, 1)) for _ in range(50)), "z3 with AS != 0: %s; AS = 0 by exact evaluation" % r)
bdQs, bdDe, bdQ1, bdTi, bdTz = RV("bdqs bdde bdq1 bdti bdtz")
ztp = lambda qinst, delt, q1, time, ttp: (qinst * delt + q1 * (time - ttp)) / delt
Z("tape_regular_step", [bdDe != 0], ztp(bdQs, bdDe, bdQ1, bdTi, bdTi - bdDe) == bdQs + bdQ1)
Z("tape_first_step", [bdDe != 0], ztp(bdQs, bdDe, bdQ1, bdTz + bdDe, 0) == bdQs + bdQ1 * (1 + bdTz / bdDe))
Z("tape_first_step_volume", [bdDe != 0], bdDe * (ztp(bdQs, bdDe, bdQ1, bdTz + bdDe, 0) - ztp(bdQs, bdDe, bdQ1, bdTz + bdDe, bdTz)) == bdQ1 * bdTz)
bdTS = [tuple(rfr(0, 2000000, 1) for _ in range(6)) for _ in range(300)]
reg("tape_end_holds_last", "exact", all((lambda r: r[1] == s[3] and r[0] == s[2] and r[2] == 1000000)(M.tapeEndPass(s)) for s in bdTS), "300 random states")
reg("tape_end_loop", "exact", all(not (t < M.tapeEndPasses(n + 1, s)[2]) for s in bdTS[:60] for t in (Fr(1000000), Fr(1000300), Fr(3000000)) for n in range(0, 40)), "60 random states, three times at or past 1,000,000 s, 1 to 40 passes")
bdTp, bdTl = RV("bdtp bdtl")
Z("loop_tape_end_advances", [bdTp < bdTl], And(bdTl < bdTl + bdTl - bdTp, (bdTl + bdTl - bdTp) - bdTl == bdTl - bdTp))
bdQ2, bdTe, bdTo = RV("bdq2 bdte bdto")
zcq = lambda t: bdQs + bdQ1 + (bdQ2 - bdQ1) / (bdTe - bdTo) * (t - bdTo)
Z("card_at_ends", [bdTo < bdTe], And(zcq(bdTo) == bdQs + bdQ1, zcq(bdTe) == bdQs + bdQ2))
Z("card_between", [bdTo < bdTe, bdTo <= bdTi, bdTi <= bdTe, bdQ1 <= bdQ2], And(bdQs + bdQ1 <= zcq(bdTi), zcq(bdTi) <= bdQs + bdQ2))
Z("card_past_the_card", [bdTo < bdTe, bdTe < bdTi, bdQ1 < bdQ2], bdQs + bdQ2 < zcq(bdTi))
bdW, bdCo = RV("bdw bdco")
zfw = lambda w, c: -(w * w) * c * z3.Q(864, 100000000)
Z("wind_head_on_negative", [bdW != 0, bdCo > 0], zfw(bdW, bdCo) < 0)
Z("wind_reverses", [], zfw(bdW, -bdCo) == -zfw(bdW, bdCo))
Z("wind_cross_is_zero", [], zfw(bdW, 0) == 0)
reg("wdir_57", "exact", Fr(360, 57) - 2 * Fr(355, 113) > Fr(32, 1000) and Fr(355, 113) > Fr(314159265358979, 100000000000000), "exact fractions; 355/113 is above pi to 15 digits")
bdS0 = (0, Fr(0), Fr(0), Fr(0)); bdF2 = M.tideStep(Fr(1), Fr(0), Fr(3600), M.tideStep(Fr(1), Fr(0), Fr(3600), bdS0, Fr(900), Fr(0), Fr(10)), Fr(360), Fr(0), Fr(10))
EX["Boundary"] = [M.ebbRun(Fr(2), (Fr(1), Fr(0)), [(Fr(100), Fr(12)), (Fr(300), Fr(11)), (Fr(200), Fr(10))]) == (601, 5300), M.floodConc(Fr(1, 2), Fr(601), Fr(5300), Fr(2)) == 2 + Fr(2650, 601),
                  M.sourceStep(Fr(10), Fr(4 * 5000, 3600), Fr(50000000), Fr(3600)) == 10 + Fr(4, 10000),
                  M.tideStep(Fr(1), Fr(0), Fr(3600), M.tideStep(Fr(1), Fr(0), Fr(3600), bdF2, Fr(0), Fr(500), Fr(10)), Fr(0), Fr(800), Fr(9))[3] == bdF2[3],
                  M.tapeInside(Fr(10), Fr(300), Fr(5), Fr(46800 + 300), Fr(0)) == 795,
                  M.tapeEndPass((Fr(5400), Fr(12), Fr(6000), Fr(6), Fr(5400), Fr(0))) == (6000, 6, 1000000, 0, 6000, 7200)]

# ---------------------------------------------------------------- Trcost
tcI, tcC, tcLg, tcA, tcB, tcUc, tcQ, tcH, tcEff, tcKw, tcQ2, tcTot, tcTr, tcV = RV("tci tcc tclg tca tcb tcuc tcq tch tceff tckw tcq2 tctot tctr tcv")
Z("crf_above_rate", [tcI > 0, tcC > 1], tcI < tcI * tcC / (tcC - 1))
Z("crf_one_year", [tcI != 0], tcI * (1 + tcI) / ((1 + tcI) - 1) == 1 + tcI)
zhf = lambda lg: 17000 + (1000 * lg - 778) * 9500 / z3.RealVal(1824)
Z("head_factor_small", [tcLg >= z3.Q(699, 1000), tcLg <= z3.Q(2699, 1000)], And(16000 <= zhf(tcLg), zhf(tcLg) <= 28000))
Z("pump_curve_meets_at_100", [tcA * tcB == 100, tcB != 0], 16000 * tcA == 100 * (16000 / tcB))
zden = 550 * z3.Q(1341, 1000) * tcEff
Z("pump_power_one_hour", [tcEff != 0, tcKw * zden == z3.Q(624, 10) * tcQ * tcH], 15 + tcUc * z3.Q(624, 10) * tcQ * tcH / zden == 15 + tcUc * tcKw)
zms = lambda q: z3.If(q < 25, 30000, 20000) * q
Z("ms_cost_drops_at_25", [tcQ < 25, tcQ2 >= 25, 2 * tcQ2 < 3 * tcQ], zms(tcQ2) < zms(tcQ))
reg("ms_modules", "exact", M.msCap(Fr(20)) == M.msCap(Fr(30)) and M.msCap(Fr(25)) < M.msCap(Fr(20)), "the three module sizes")
reg("listed_codes_agree", "exact", M.treatBranch(1) == M.costBranch(1) and M.treatBranch(2) == M.costBranch(2), "the two listed codes")
reg("unlisted_code_bypassed_and_costed", "exact", all(M.treatBranch(k) == "bypass" and M.costBranch(k) == "equipment" for k in range(-200, 201) if k not in (1, 2)), "every K from -200 to 200 except 1 and 2")
reg("scrapers_added_with_screens", "exact", all(M.scraperAdd(33, q) == 500 * q and M.scraperAdd(32, q) == 0 for q in (rfr(0, 500) for _ in range(100))), "100 random flows")
reg("alum_not_charged", "exact", all((lambda ch, up: M.chcost4(ch, up, rfr(0, 9e5), rfr(0, 5)) == M.chcost4(ch, up, rfr(0, 9e5), rfr(0, 5)))(rfr(0, 9000), rfr(0, 5)) for _ in range(200)), "200 random cases")
Z("alum_nine_tenths", [], (tcV * 150) * z3.Q(3, 100) == z3.Q(9, 10) * ((tcV * 4) * z3.Q(125, 100)))
Z("per_acre_times_acres", [tcTr != 0], tcTot / tcTr * tcTr == tcTot)
tcQi, tcQp, tcQl, tcDz, tcDl, tcF = RV("tcqi tcqp tcql tcdz tcdl tcf")
Z("temp_fon_divisor_zero_iff", [], (tcQi - tcQl == 0) == (tcQi == tcQl))
Z("temp_fon_above_one_when_rising", [tcQp < tcQl, tcQl < tcQi], 1 < (tcQi - tcQp) / (tcQi - tcQl))
Z("temp_fon_negative_when_falling", [tcQp < tcQi, tcQi < tcQl], (tcQi - tcQp) / (tcQi - tcQl) < 0)
Z("new_dstart_above_when_negative", [tcF < 0, tcDl < tcDz], tcDz < tcDz * (1 - tcF) + tcF * tcDl)
tcHF = M.headFactor(Fr(1699, 1000))
EX["Trcost"] = [M.crf(Fr(7, 100), Fr(107, 100)) == Fr(107, 100), (200 - 10) * tcHF / 10000000 < Fr(42, 100) and (200 - 10) * tcHF / 10000000 > Fr(41, 100),
                M.msCap(Fr(20)) == 600000 and M.msCap(Fr(25)) == 500000 and M.msCap(Fr(30)) == 600000, M.treatBranch(0 - 10) == "bypass" and M.costBranch(0 - 10) == "equipment",
                M.pumpPower(Fr(2, 100), Fr(7735, 100), Fr(30), Fr(7, 10)) == 15 + Fr(2, 100) * Fr(624, 10) * Fr(7735, 100) * 30 / (550 * Fr(1341, 1000) * Fr(7, 10)),
                M.tempFon(Fr(20), Fr(10), Fr(0)) == Fr(1, 2) and M.newDstart(Fr(33, 20), Fr(3, 2), Fr(1, 2)) == Fr(63, 40) and M.fonStop(Fr(63, 40), Fr(2), Fr(27, 16)) == Fr(34, 9),
                M.tempFon(Fr(20), Fr(10), Fr(15)) == 2]

# ---------------------------------------------------------------- stage 32: card fields, TRCHEK's step test, labels (Cards.lean)
random.seed(3201)
def cdDigs(): return [random.randint(0, 9) for _ in range(random.randint(0, 7))]
def cdCols(): return [None if random.random() < 0.3 else random.randint(0, 9) for _ in range(random.randint(0, 9))]
cdF = [(random.randint(0, 6), cdDigs(), random.randint(0, 5), cdCols(), random.randint(0, 99)) for _ in range(600)]
reg("p10_pos", "exact", all(M.p10(t) > 0 for t in range(0, 80)), "t = 0..79")
reg("leading_blanks_skip", "exact", all(M.readSkip(a, M.blanks(k) + cs) == M.readSkip(a, cs) for k, ds, t, cs, a in cdF), "600 random fields")
reg("leading_blanks_zero", "exact", all(M.readZero(0, M.blanks(k) + cs) == M.readZero(0, cs) for k, ds, t, cs, a in cdF), "600 random fields")
reg("digits_same", "exact", all(M.readSkip(a, M.digits(ds)) == M.readZero(a, M.digits(ds)) for k, ds, t, cs, a in cdF), "600 random digit runs")
reg("right_justified_same", "exact", all(M.readSkip(0, M.blanks(k) + M.digits(ds)) == M.readZero(0, M.blanks(k) + M.digits(ds)) for k, ds, t, cs, a in cdF), "600 random fields")
reg("skip_only_blanks", "exact", all(M.readSkip(a, M.blanks(t)) == a for t in range(0, 12) for a in range(0, 40)), "t = 0..11, acc = 0..39")
reg("zero_only_blanks", "exact", all(M.readZero(a, M.blanks(t)) == a * M.p10(t) for t in range(0, 12) for a in range(0, 40)), "t = 0..11, acc = 0..39")
reg("all_blank_is_zero", "exact", all(M.readSkip(0, M.blanks(w)) == 0 and M.readZero(0, M.blanks(w)) == 0 for w in range(0, 81)), "widths 0..80")
reg("trailing_blanks_skip", "exact", all(M.readSkip(a, cs + M.blanks(t)) == M.readSkip(a, cs) for k, ds, t, cs, a in cdF), "600 random fields")
reg("trailing_blanks_zero", "exact", all(M.readZero(a, cs + M.blanks(t)) == M.readZero(a, cs) * M.p10(t) for k, ds, t, cs, a in cdF), "600 random fields")
reg("short_of_the_edge", "exact", all(M.readZero(0, M.blanks(k) + M.digits(ds) + M.blanks(t)) == M.readSkip(0, M.blanks(k) + M.digits(ds) + M.blanks(t)) * M.p10(t)
                                       for k, ds, t, cs, a in cdF), "600 random fields")
reg("rules_part", "exact", all(M.readSkip(0, M.blanks(k) + M.digits(ds) + M.blanks(t)) < M.readZero(0, M.blanks(k) + M.digits(ds) + M.blanks(t))
                                for k, ds, t, cs, a in cdF if t > 0 and M.readSkip(0, M.blanks(k) + M.digits(ds)) > 0), "the random fields with a number and a trailing blank")
cdX, cdDt = RV("cdx cddt")
reg("scale_minus_six", "z3+exact", refute([], cdX * 1000000 == 1000000 * cdX)[0] and M.r10(6) == 1000000 and all(M.scaleMinus(6, x) == 1000000 * x for x in (rfr(-50, 50) for _ in range(200))), "all reals; 200 random values through the mirror")
reg("scale_minus_three", "z3+exact", refute([], cdX * 1000 == 1000 * cdX)[0] and M.r10(3) == 1000 and all(M.scaleMinus(3, x) == 1000 * x for x in (rfr(-50, 50) for _ in range(200))), "all reals; 200 random values through the mirror")
reg("f_point_zero", "exact", all(M.fNoPoint(n, 0) == n for n in range(0, 3000)), "n = 0..2999")
def znear(dt, x): return z3.If(dt - x < 0, x - dt, dt - x) < z3.Q(1, 10000)
def zstep(dt): return z3.Or(znear(dt, z3.Q(1, 2)), znear(dt, 1), znear(dt, 2), znear(dt, z3.Q(5, 2)), znear(dt, 5), znear(dt, 10))
reg("unset_step_refused", "exact", not M.stepOk(Fr(0)), "the six tests at zero")
Z("accepted_step_range", [zstep(cdDt)], And(z3.Q(4999, 10000) < cdDt, cdDt < z3.Q(100001, 10000)))
reg("listed_steps_pass", "exact", all(M.stepOk(x) for x in (Fr(1, 2), Fr(1), Fr(2), Fr(5, 2), Fr(5), Fr(10))), "the six steps")
reg("listed_code_in_table", "exact", all(3 <= M.labelIx(L, c) <= 20 for L in range(1, 8) for c in range(10 * L + 1, M.lastCode(L) + 1)), "every listed code of the seven levels")
reg("one_past_is_next_level", "exact", all(M.labelIx(L, M.lastCode(L) + 1) == M.labelIx(L + 1, 10 * (L + 1) + 1) for L in range(1, 7)), "levels 1 to 6")
reg("blank_code_before_table", "exact", all(M.labelIx(L, 0) < 1 for L in range(1, 8)), "levels 1 to 7")
reg("listed_levels_apart", "exact", all(M.labelIx(L, c) < M.labelIx(Mv, e) for L in range(1, 8) for Mv in range(L + 1, 8)
                                         for c in range(10 * L + 1, M.lastCode(L) + 1) for e in range(10 * Mv + 1, M.lastCode(Mv) + 1)), "every pair of listed codes at two levels")
EX["Cards"] = [M.readSkip(0, M.blanks(3) + M.digits([2, 5])) == 25 and M.readZero(0, M.blanks(3) + M.digits([2, 5])) == 25
               and M.readSkip(0, M.blanks(2) + M.digits([2, 5]) + M.blanks(1)) == 25 and M.readZero(0, M.blanks(2) + M.digits([2, 5]) + M.blanks(1)) == 250,
               M.readSkip(0, [1, None, 5]) == 15 and M.readZero(0, [1, None, 5]) == 105,
               M.fNoPoint(1250, 2) == Fr(25, 2) and M.fNoPoint(1314, 0) == 1314,
               M.scaleMinus(6, Fr(58, 10)) == 5800000,
               M.stepOk(Fr(1, 2)) and M.stepOk(Fr(10)) and not M.stepOk(Fr(0)) and not M.stepOk(Fr(3)) and not M.stepOk(Fr(1, 4)),
               M.labelIx(5, 51) == 15 and M.labelIx(5, 52) == 16 and M.labelIx(5, 53) == 17 and M.labelIx(6, 61) == 17 and M.labelIx(5, 0) == -36,
               M.labelIx(1, 19) == 11 and M.labelIx(3, 35) == 11]

# ---------------------------------------------------------------- stage 33: blocks joined by tape (Chain.lean)
random.seed(3301)
chTc, chTs, chD = RV("chtc chts chd")
chN = z3.Int("chn")
Z("clocks_apart", [chN >= 0], (chTs + z3.ToReal(chN) * chD) - (chTc + z3.ToReal(chN) * chD) == chTs - chTc, "all reals, every step count")
Z("clocks_agree_iff", [chN >= 0], ((chTs + z3.ToReal(chN) * chD) == (chTc + z3.ToReal(chN) * chD)) == (chTs == chTc), "all reals, every step count")
def chStorm():
    t = Fr(0); bs = []
    for _ in range(random.randint(0, 9)):
        t += rfr(1, 900, 1); bs.append((rfr(0, 3), t))
    return bs
chCases = [(chStorm(), rfr(1, 600, 1), rfr(0, 2000, 1), rfr(0, 1)) for _ in range(400)]
reg("prec_all_at_once", "exact", all(M.precStep(dl, (bs[-1][1] if bs else Fr(0)) + ex, told, pr, bs) == pr + M.rainDepth(told, bs) for bs, dl, ex, pr in chCases for told in (Fr(0), rfr(-50, 50))),
    "400 random storms of 0 to 9 cards, a clock at or past the last card, two starting values of TOLD")
reg("prec_all_at_once_water", "exact", all(M.precStep(dl, (bs[-1][1] if bs else Fr(0)) + ex, Fr(0), Fr(0), bs) * dl == dl * M.rainDepth(Fr(0), bs) for bs, dl, ex, pr in chCases), "the 400 storms")
reg("twelve_days_end", "exact", all(M.stormAtDay(0, 90000, n) < 1000000 for n in range(0, 13)), "n = 0..12")
reg("thirteen_days_do_not", "exact", all(1000000 <= M.stormAtDay(0, 90000, n) for n in range(13, 400)), "n = 13..399")
reg("later_start_sooner", "exact", all(M.stormAtDay(a, p_, n) <= M.stormAtDay(a + b, p_, n) for a in range(0, 86401, 7200) for b in range(0, 86401, 10800) for p_ in (86400, 90000) for n in range(0, 20)),
    "starts every two hours, days of 24 and 25 hours, 0 to 19 days")
EX["Chain"] = [M.tapeInside(Fr(50), Fr(300), Fr(446, 100), Fr(82800 + 300), Fr(0)) == 50 + Fr(446, 100) * 277,
               M.rainDepth(Fr(0), M.manualRain) == Fr(89, 1200),
               M.precStep(Fr(300), Fr(13500), Fr(0), Fr(0), M.manualRain) == Fr(89, 1200) and Fr(89, 1200) * 300 == Fr(89, 4),
               M.precStep(Fr(300), Fr(13200), Fr(0), Fr(0), M.manualRain) == (M.rainDepth(Fr(0), M.manualRain) - Fr(21, 100) * 300 / 43200) / 300,
               M.precStep(Fr(300), Fr(300), Fr(0), Fr(0), M.manualRain) == Fr(3, 100) / 43200,
               M.stormAtDay(0, 90000, 12) == 990000 and M.stormAtDay(82800, 90000, 12) == 1072800 and M.stormAtDay(82800, 90000, 11) == 982800]

# ---------------------------------------------------------------- stages 34 and 35: the counted exits, the clip, the steady load (Counts.lean)
ctC1, ctC2, ctQ, ctW, ctD, ctPs, ctAl, ctC, ctV, ctDq, ctWl = RV("ctc1 ctc2 ctq ctw ctd ctps ctal ctc ctv ctdq ctwl")
def ctShort(ps, al, c1, c2, q, w, d): return (ps + c1 * al + c2) * q * w * d
Z("zero_exit_makes_water", [ctC2 > 0, ctQ > 0, ctW > 0, ctD > 0], 0 < ctShort(0, 0, ctC1, ctC2, ctQ, ctW, ctD))
Z("zero_exit_amount", [], ctShort(0, 0, ctC1, ctC2, ctQ, ctW, ctD) == ctC2 * ctQ * ctW * ctD)
Z("qfull_exit_loses_water", [1 + ctC1 + ctC2 < 0, ctQ > 0, ctW > 0, ctD > 0], ctShort(1, 1, ctC1, ctC2, ctQ, ctW, ctD) < 0)
Z("solution_exact", [ctPs + ctC1 * ctAl + ctC2 == 0], ctShort(ctPs, ctAl, ctC1, ctC2, ctQ, ctW, ctD) == 0)
def ctClip(c, v): return (If(c < 0, 0, c) - c) * v
Z("clip_adds_when_negative", [ctC < 0, ctV > 0], And(ctClip(ctC, ctV) == -ctC * ctV, 0 < ctClip(ctC, ctV)))
Z("clip_adds_nothing_otherwise", [ctC >= 0], ctClip(ctC, ctV) == 0)
Z("steady_load_1440", [ctDq != 0], (ctWl * z3.Q(1857, 10000) * ctDq / z3.Q(1857, 10000) + 0) / ctDq * z3.Q(267408, 1000) == 1440 * (ctWl * z3.Q(1857, 10000)))
EX["Counts"] = [M.routeShort(0, 0, Fr(1, 2), Fr(1, 100), 200, Fr(55, 100), 300) == 330, M.routeShort(1, 1, Fr(1, 5), Fr(-3, 2), 100, Fr(55, 100), 300) == -4950,
                M.clipAdds(Fr(-1, 5), 5000) == 1000, M.steadyLoad(10) == Fr(1857, 1000) and M.tapeLoad(M.steadyLoad(10), Fr(3600), Fr(0)) == Fr(267408, 100)]

# ---------------------------------------------------------------- controls: false statements must be refused
# Each line below is a WRONG version of a theorem. The same machinery has to find a counterexample.
CTRL = {}
def ctrl(name, proved): CTRL[name] = not proved
ctrl("at280_balance without DELT != 0", refute([], zbal(d, war, ri, dt, z280(d, ri, rl, dt, war, de)))[0])
ctrl("wF_strict_mono without WCON <= 0", refute(mono(A, B) + [dt >= 0, A < B], zF(A) < zF(B))[0])
ctrl("printed storage equals true storage", refute([], zTr(d1, d2, d3) == zPr(d1, d2))[0])
ctrl("surcharge exit conserves on entry", refute([], zres((dfull, flow1, qsur + (qin - fl) * dt)) == 0)[0])
ctrl("ordinary exit residual is just -F", refute([Fv == (V(g0 + dtr) - V(g0)) + dt * (flow - qin) - qsur], zres((g0 + dele, flow, z3.RealVal(0))) == -Fv)[0])
ctrl("Newton root always keeps depth >= 0", refute(mono(rr, -d) + [wcon <= 0, dt >= 0, d >= 0, qq >= 0, s == 0, zF(rr) == 0], d + rr >= 0)[0])
ctrl("the run is always NSTEP steps", all(M.stepsC(k) == k for k in range(1, 300)))
ctrl("4-minute steps credit a 30-minute storm in full", sum(M.cellSteps(240, 300, 6, cc, 60) for cc in range(1, 7)) * 240 == 1800)
ctrl("a full gutter row prints the error message", all(M.wire(1, 7, [1] * 10, [0] * 10) == M.ERROR for _ in (0,)))
ctrl("the stock grows with every dry day", M.totdd(8, 7, Fr(23, 10), Fr(7, 10)) != M.totdd(9, 7, Fr(23, 10), Fr(7, 10)))
ctrl("one inlet: Fortran and C read the same records", M.printbackF(6, 1) == M.printbackC(6, 1))
ctrl("Horton does not depend on the start hour", refute([E(dec * t + dec * t0) == E(dec * t) * E(dec * t0), E(dec * (t + t0)) == E(dec * t + dec * t0), E(dec * t) != 0, E(dec * t0) != 0, dec * (t + t0) < 60, dec * t < 60], zh(t + t0) == zh(t))[0])
ctrl("ROUTE's stored values always satisfy the continuity equation", refute([qfull_ != 0, wd_ != 0], zbox(O, NEWL) == 0)[0])
ctrl("the pass-upstream substitute conserves", refute([], zbox(O, (a1n_, a1n_, q1n_, q1n_)) == 0)[0])
ctrl("the clip at QUAL142 never acts", refute([c1q >= 0, ci1 >= 0, ci2 >= 0, q11 >= 0, q12 >= 0, q21 >= 0, v1q >= 0, v2q >= 0, d2q >= 0, sq >= 0, d1q >= 0, p3q > 0, v2q * (p3q + d1q + d2q) + q22 > 0], zmix(p3q, d1q, d2q, sq) >= 0)[0])
ctrl("the Transport hour turns after 60 minutes", M.clockRun(0, 5, 12)[1] == 1)
ctrl("the solids step conserves even with DT = 0", refute([], zscour - sc0 + zload * dtt == tq * dtt)[0])
ctrl("level-pool routing conserves when TERM is reset", refute([sgDt2 != 0], sgStor - sgStorl == sgDt2 * (sgQinl + sgQin - sgQoul - sgQout))[0])
ctrl("interpolation keeps storage non-negative on any table", refute([sgX0 < sgX1, sgX0 <= sgXe, sgXe <= sgX1], sgLerp(sgXe) <= sgXe)[0])
ctrl("the last rain break is divided by DELT like the others", refute([Not(rvTime < rvTb), rvDelt != 0, rvDelt != 1], (0 + rvR1 * (rvTb - rvTold) / 43200) * rvDelt == rvR1 * (rvTb - rvTold) / 43200)[0])
ctrl("the friction step can reverse the flow", refute([rvU > 0, rvA >= 0, rvS >= 0, rvHs], rvDD > rvA)[0])
ctrl("channel flows cancel even when a channel end lies outside the junction list", M.sumJ(lambda j: M.chanSum(j, [(1, 9, Fr(5))]), 3) == 0)
ctrl("the full step cannot go below the bed", refute([rvAs > 0, rvDelt > 0], (rvH - rvDelt * rvSumq / rvAs) + rvDep >= 0)[0])
ctrl("the tape path passes a steady load unchanged, like the card path", refute([qDq != 0], (qCs * qDq / (z3.Q(1857, 10000)) + 0) / qDq * z3.Q(267408, 1000) == qCs)[0])
ctrl("advection stays in bounds without the clip at LOOP211", refute([qQ >= 0, qUl * qDq >= 0, qC <= qHi, qCup <= qHi], qQ * (qUl * (qCup - qC)) * qDq <= (qHi - qC) * qQ)[0])
ctrl("advection is in flux form for any junction volume", refute([qLen != 0], qVol * (qU / qLen * (qCup - qC) * qDq) == (qU * qAr) * qDq * (qCup - qC))[0])
ctrl("BOD keeps decaying when the oxygen is gone", refute([qB > 0, qK > 0], qB - If(qB * qK > 0, 0, qB * qK) < qB)[0])
ctrl("the restart tape holds the day's records in order", M.restartCopy([1, 2, 3], 3) == [1, 2, 3])
ctrl("accepted flow never falls when offered flow rises", refute([tQfull < tQmax, tQi <= tQ], tAcc <= If(tQ <= tQmax, tQ, tQfull))[0])
ctrl("the time loop counts infiltration once, like the initial condition", refute([tB != 0], (tTot / tB + tInf) * tB == tTot + tInf)[0])
ctrl("ROUTE is called once per conduit per step", all(M.routeCalls(n_, n_, n_) == 1 for n_ in range(1, 9)))
ctrl("DWDAYS times one day's bed stays under the hourly rule's ceiling", 5 * M.dwBed(Fr(1, 2), Fr(1), 24) * (1 - Fr(1, 2)) <= Fr(1, 4))
ctrl("PLUG 30-31 is exact with the storage at the end of the step", refute([], pSum + pVo - pVi - pSe == pSum - pSe)[0])
ctrl("a part-plug of exactly zero lets the run go on", M.plugBranch(M.plugCap(M.plugBack(Fr(1200), Fr(600), Fr(600), Fr(1200)), Fr(600))) == 2000)
ctrl("SROUTE passes on the rated outflow with DT converted twice", refute([uD != 0], uO * uD / (60 * uD) == uO)[0])
ctrl("the no-flood split never sends the basin more than arrived", refute([uQ > 0, uQm >= 0], (uQm / uQ) * uQ <= uQ)[0])
ctrl("bar racks never take out more solids than arrive", refute([vQ > 0, vDt > 0, vSc >= 0], zLoad - zSsrm >= 0)[0])
ctrl("more BOD into the chlorine tank never means less out", refute([vB >= 0, vX >= vB], If(2 * If(vX / 10 < 6, 6, If(vX / 10 > 25, 25, vX / 10)) > vX, vX / 2, vX - 2 * If(vX / 10 < 6, 6, If(vX / 10 > 25, 25, vX / 10))) >= zBc)[0])
ctrl("a second chlorination adds to the first", all((lambda v1, v2, sc, q, c: M.kill(v2, sc, sc, q, M.kill(v1, sc, sc, q, c)[0])[1] < M.kill(v2, sc, sc, q, c)[1])(rfr(100, 900), rfr(100, 900), rfr(1, 9), rfr(1, 9), rfr(1, 9)) for _ in range(20)))
ctrl("after CF2 the sewage flows plus the infiltration equal the measured flow", refute([wA > 0, wI > 0, wS > 0], wS * zCF(wA) + wI == wA)[0])
ctrl("1300 lb/day/cfs is the strength at 85 gallons per person", 1290 < M.strength(Fr(20, 100), Fr(85)) < 1310)
ctrl("the wet well never holds more than its capacity plus one step of inflow", refute([yDt > 0, yP >= 0, yQ >= 0, yW >= 0, yW <= yG + yQ * yDt, yG >= 0], yWell <= yG + yQ * yDt)[0])
ctrl("a divider's water is all picked up whatever GEOM3 names", M.pickup(Fr(5), Fr(2), 7, [3, 9]) == 7)
ctrl("the plug volume booked after the call is the trapezoid", refute([], zBook(tsQ, tsQ, tsDt) == zBook(tsQ, tsQp, tsDt))[0])
ctrl("FON on a pump start is never above 1", refute([tsDs < tsZ, tsZ != tsL], zFs <= 1)[0])
ctrl("the start level on the data card decides when the pump starts", refute([0 < tsF, tsL < tsZ, tsDs > tsZ], zNd >= tsDs)[0])
ctrl("a pump cycle passes on what the basin gave up", refute([tsQ * tsDt != 0, tsF >= 0, tsF <= 1, tsF2 >= 0, tsF2 <= 1, tsN >= 0], zCd == zCb)[0])
ctrl("the pollutant released on the step the pump stops is passed on", all(M.passedOn(Fr(b), Fr(0), Fr(300)) == b for b in (1, 50, 900)))
ctrl("with IOLD = 1 a falling upstream area starts the search from the top of the table", M.tabVisit(1, -1, 51, 60)[:1] == [50])
ctrl("a line crosses the printed circular flow table at most once", sum(1 for i in range(1, 51) if Fr(i - 1, 50) <= M.circCross(tbQ[1], i, Fr(1, 5), Fr(-5, 4)) <= Fr(i, 50)) <= 1)
ctrl("FINDA finds an area for every flow ratio", M.findaLoop(Fr(11, 10), tbFinda, 1) is not None)
ctrl("the printed circular depth table never falls", M.falls(tbD[1]) == [])
ctrl("a pipe shallower upstream than downstream keeps its own slope whatever the depth values", refute([tbP2 >= 0, tbDv <= 0], zWs == tbSl)[0])
ctrl("four calls bring QFULL to its target", M.relaxN(Fr(26), 4, Fr(10)) == 26)
ctrl("one call can leave QFULL below the base value", not refute([qfB <= qfQ, qfB <= qfT], qfB <= zRx(qfQ, qfT))[0])
ctrl("an answer read on the next segment leaves no residual", refute([qfQL + qfSi * (qfAl - qfAL) + tbC1 * qfAl + tbC2 == 0], (qfQL + qfSL * (qfAl - qfAL)) + tbC1 * qfAl + tbC2 == 0)[0])
ctrl("a settled conduit passes on exactly what it receives", refute([qfull_ != 0, wd_ != 0, alpha_ * afull_ == oa2, ps_ * qfull_ == oq2], oq2 == oq1)[0])
ctrl("a larger QFULL gives the same inflow a larger share", refute([qfQ > 0, qfF1 > 0, qfF1 < qfF2], qfQ / qfF2 > qfQ / qfF1)[0])
ctrl("DPSI 83 is the slope of PSI 86", refute([fnW != 0, fnD2 != 0], zCard == zTrue)[0])
ctrl("a difference over 0.001 divided by 0.01 is the slope", refute([], (fnFp - fnFm) / z3.Q(1, 100) == (fnFp - fnFm) / z3.Q(1, 1000))[0])
ctrl("DPSI 80 is the slope in ALPHA whatever the section", refute([fnH != 0], ((fnS * (fnKc * (fnA0 + fnH)) + fnB) * fnP7 - (fnS * (fnKc * fnA0) + fnB) * fnP7) / fnH == fnS * fnP7)[0])
ctrl("with a tenth of the slope and C1 = 0 the error shrinks", all(abs(e - (m + 0) * e / (m / 10)) < abs(e) for m, e in ((Fr(1), Fr(1, 100)), (Fr(13, 10), Fr(-1, 50)))))
ctrl("NE passes sequence every element whatever the network", all(i in M.slopRun(up, c, len(c), []) for up, c in slAll for i in c))
ctrl("a pass always finds an element while one is left", all(any(M.slopElig(up, d, j) for j in c) for up, c, d in slD if any(i not in d for i in c)))
ctrl("the order of computation is the order of the cards", all(M.slopRun(up, c, len(c), [])[::-1] == c for up, c in slAll if sl_rank(up, c) is not None))
ctrl("a mistyped upstream number stops only the element that names it", all(j in M.slopRun(up, c, len(c), []) for up, c in slAll for i in c if any(u not in c for u in up[i]) and all(all(u in c for u in up[j]) for j in c if j != i) and sl_rank({k: [u for u in v if u in c] for k, v in up.items()}, c) is not None for j in c if j != i))
ctrl("Storage steps the tape counters as the other blocks do", all(M.tapeCount(a + ["storage"] + b) == M.tapeCount(a + b) + 1 for a in slLists[:6] for b in slLists[:6]))
ctrl("HIGH 65 credits what the six other cards credit", refute([], zDs(hfC, hfE, hfOp, 659, hfDt) == zDs(hfC, hfE, hfOp, 695, hfDt))[0])
ctrl("a card with 10.0 minutes credits what the card with DT credits", refute([], zDs(hfC, hfE, hfOp, 695, 10) == zDs(hfC, hfE, hfOp, 695, hfDt))[0])
ctrl("the first backwash waits for HM", refute([hfHm > 0, hfN >= 1], hfHm * z3.Q(9, 10) * (hfN - 1) / hfN >= hfHm)[0])
ctrl("the effluent of a backwash step is never negative", refute([hfQi >= 0, hfU >= 0], hfQi - zQqrm(hfU) >= 0)[0])
ctrl("a longer filter run leaves more BOD for the backwash water", all(M.hrfSbod(Fr(3), [False] * 7 + l) > M.hrfSbod(Fr(3), l) for l in hfLists))
ctrl("BIG leaves the maximum alone", all(M.trMaxRun(Fr(0), xs) < hfB for xs in hfRuns if hfB in xs))
ctrl("every gutter with a card is put in the order", all(set(M.gutBfs(up, 160, q)) == set(d) for up, q, d, n in goCases))
ctrl("the gutters are computed in the order they are found", all(M.gutBfs(up, 160, q) == M.gutBfs(up, 160, q)[::-1] for up, q, d, n in goCases))
ctrl("the shift leaves zeros above the order", all(all(x == 0 for x in M.gutShift(l)[len([y for y in l if y]):]) for l in goArr))
ctrl("ATOT is the area of the inlet", all(M.atotInlet(l) == M.qsum(l) for l in sqLists))
ctrl("an inlet's coliforms follow the land use of each subarea", all(M.coliSum(2, Fr(5), [p1, p2]) == M.sfcoli(2, p1, Fr(5)) + M.sfcoli(3, p2, Fr(5)) for p1, p2 in zip(sqL(40), sqL(40))))
ctrl("TCCOLI of an inlet with two subareas is the sum of the two concentrations over the steps", all(M.tcInlet(Fr(1), Fr(1), n) == 2 * n for n in range(0, 40)))
ctrl("more dust and dirt gives more washoff in the first step", refute([sqTot > 0, sqD > sqTot, sqAs > 0, sqRate > 0, sqCc > 0], sqAs * sqRate * sqCc * sqD / sqD > sqAs * sqRate * sqCc * sqTot / sqTot)[0])
ctrl("FORTRAN's integer division rounds down", refute([], 30 * zf30(mlA) <= mlA)[0])
ctrl("a line and its mirror image give mirror-image tables", all(M.interpDay(a, b, k) == M.interpDay(b, a, 30 - k) for a, b, k in mlGrid))
ctrl("with groundwater given the four sources are added", refute([mlG > 0, mlDi > 0], If(mlG > 0, mlG, mlRi + mlSi + mlDi) == mlG + mlRi + mlSi + mlDi)[0])
ctrl("the cost summary treats outlet type 9 as a gravity outlet", M.tstcBranch(9) == M.tstcBranch(2))
ctrl("a flooded unit leaves the other units' summaries alone", all(M.tstcPrinted(1, [(True, True)] + rest) == M.tstcPrinted(2, rest) for rest in ([(True, False)], [(True, False), (True, False)])))
ctrl("the flood load carries the water that came in, DELTQ seconds of it", refute([bdDq != 0, bdVol != 0], zsrc(bdC, bdConc * bdQin / bdDq, bdVol, bdDq) == bdC + bdConc * bdQin * bdDq / bdVol)[0])
ctrl("the load at the boundary junction is zero on an ebb step", all(M.tideStep(x, cs, dq, s, Fr(0), qou, c)[3] == 0 for x, cs, dq, s, qin, qou, c in bdT))
ctrl("the half step counts the weir once", refute([bdAs != 0], zwp(bdDt, bdAs, bdQou + bdS) == zwp(bdDt, bdAs, bdS))[0])
ctrl("the first tape step is the steady inflow plus the tape flow whatever TZERO", refute([bdDe != 0], ztp(bdQs, bdDe, bdQ1, bdTz + bdDe, 0) == bdQs + bdQ1)[0])
ctrl("past 1,000,000 seconds some pass gets to label 435", any(Fr(1000300) < M.tapeEndPasses(n + 1, s)[2] for s in bdTS[:60] for n in range(0, 40)))
ctrl("360 degrees over 57 is the full circle to a thousandth", abs(Fr(360, 57) - 2 * Fr(355, 113)) < Fr(1, 1000))
ctrl("the head adds a dollar a foot to a pumping station", refute([tcLg >= z3.Q(699, 1000), tcLg <= z3.Q(2699, 1000)], zhf(tcLg) >= 10000000)[0])
ctrl("a bigger microstrainer plant never costs less", refute([tcQ < tcQ2, tcQ > 0], zms(tcQ) <= zms(tcQ2))[0])
ctrl("a level code off the list is priced as a bypass", all(M.costBranch(k) == "bypass" for k in (0, -10, 3, 13)))
ctrl("the scrapers are added for code 32, flotation without screens", M.scraperAdd(32, Fr(50)) == 500 * 50)
ctrl("with the pump off and the inflow above the pump rate the fraction of TSTO112 is between 0 and 1", refute([tcQp < tcQi, tcQi != tcQl], And(0 <= (tcQi - tcQp) / (tcQi - tcQl), (tcQi - tcQp) / (tcQi - tcQl) <= 1))[0])
ctrl("a number short of the right edge reads the same under both blank rules", all(M.readSkip(0, M.blanks(k) + M.digits(ds) + M.blanks(t)) == M.readZero(0, M.blanks(k) + M.digits(ds) + M.blanks(t)) for k, ds, t, cs, a in cdF))
ctrl("a blank inside a number is skipped by both rules", M.readZero(0, [1, None, 5]) == 15)
ctrl("a time step of zero passes one of the six tests of TRCH100-105", M.stepOk(Fr(0)))
ctrl("every step the tests accept is one of the six", refute([zstep(cdDt)], z3.Or(cdDt == z3.Q(1, 2), cdDt == 1, cdDt == 2, cdDt == z3.Q(5, 2), cdDt == 5, cdDt == 10))[0])
ctrl("53 at level 5 takes one of level 5's two labels", M.labelIx(5, 53) in (15, 16))
ctrl("a blank code takes a label inside the table of 21", all(1 <= M.labelIx(L, 0) <= 21 for L in range(1, 8)))
ctrl("-6P divides what is read by a million", refute([], cdX * 1000000 == cdX / 1000000)[0])
ctrl("the storm clock and the tide clock agree whatever their two starts", refute([chN >= 0], (chTs + z3.ToReal(chN) * chD) == (chTc + z3.ToReal(chN) * chD))[0])
ctrl("a step past the last rain time gets the storm's depth divided by DELT", all(M.precStep(Fr(300), Fr(13500) + ex, Fr(0), Fr(0), M.manualRain) == M.rainDepth(Fr(0), M.manualRain) / 300 for ex in (Fr(0), Fr(300), Fr(9000))))
ctrl("a 13-day run from midnight stays below 1,000,000 seconds", M.stormAtDay(0, 90000, 13) < 1000000)
ctrl("with a storm at 23:00 twelve days stay below 1,000,000 seconds", M.stormAtDay(82800, 90000, 12) < 1000000)
ctrl("the zero-flow exit of ROUTE leaves the step's continuity exact", refute([ctC2 > 0, ctQ > 0, ctW > 0, ctD > 0], ctShort(0, 0, ctC1, ctC2, ctQ, ctW, ctD) == 0)[0])
ctrl("QUAL's clip never adds pollutant", refute([ctV > 0], ctClip(ctC, ctV) <= 0)[0])
ctrl("on a day with the tape a junction's steady load is used as it is", M.tapeLoad(M.steadyLoad(10), Fr(3600), Fr(0)) == M.steadyLoad(10))
ctrl_ok = all(CTRL.values())

# ---------------------------------------------------------------- coverage against the Lean files
lean_names, lean_examples = [], {}
for f in sorted((HERE.parent / "Swmm1").glob("*.lean")):
    txt = f.read_text()
    lean_names += re.findall(r"^theorem\s+([A-Za-z0-9_']+)", txt, re.M)
    lean_examples[f.stem] = len(re.findall(r"^example\b", txt, re.M))
missing = sorted(set(lean_names) - set(R)); extra = sorted(set(R) - set(lean_names))
bad = sorted(k for k, v in R.items() if not v["ok"])
ex_ok = all(all(v) for v in EX.values())
ex_cov = {k: (len(EX.get(k, [])), lean_examples.get(k, 0)) for k in lean_examples if lean_examples[k] or k in EX}
ex_cov_ok = all(a == b for a, b in ex_cov.values())
out = dict(theorems=len(lean_names), checked=len(R), passed=len(R) - len(bad), failed=bad, missing=missing, extra=extra,
           examples={k: dict(evaluated=a, in_lean=b) for k, (a, b) in ex_cov.items()}, examples_ok=ex_ok and ex_cov_ok,
           controls={k: ("refused, as it should be" if v else "ACCEPTED A FALSE STATEMENT") for k, v in CTRL.items()}, controls_ok=ctrl_ok,
           z3=z3.get_version_string(), sympy=sp.__version__, results=R)
(HERE / "prove_results.json").write_text(json.dumps(out, indent=1))
kinds = {}
for v in R.values(): kinds[v["kind"]] = kinds.get(v["kind"], 0) + 1
print("theorems in Lean files:", len(lean_names), "| checked:", len(R), "| passed:", len(R) - len(bad))
print("by method:", kinds)
print("worked examples evaluated / in Lean:", ex_cov, "all true:", ex_ok)
print("controls (false statements refused):", sum(CTRL.values()), "of", len(CTRL))
print("failed:", bad, "| not checked:", missing, "| checked but not in Lean:", extra)
sys.exit(0 if not (bad or missing or extra) and ex_ok and ex_cov_ok and ctrl_ok else 1)
