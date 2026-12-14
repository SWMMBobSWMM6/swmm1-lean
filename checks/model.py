"""Exact-arithmetic mirror of the definitions in Swmm1/*.lean (fractions.Fraction, Python int).

One Python function per Lean definition, same name, same argument order. Lean's conventions are
kept: natural-number subtraction stops at zero, and x / 0 = 0.
"""
from fractions import Fraction as Fr

def nsub(a, b): return a - b if a >= b else 0          # Nat subtraction
def ndiv(a, b): return a // b if b != 0 else 0         # Nat division
def rdiv(a, b): return Fr(a) / Fr(b) if b != 0 else Fr(0)   # Rat division

# ---- Loops.lean
def tripsF66(a, b, s): return ndiv(nsub(b, a), s) + 1
def tripsC(a, b, s): return ndiv(nsub(b, a), s) + 1 if a <= b else 0
def blockM(n): return (n + 99) // 100
def stepsF(n): return tripsF66(1, n, blockM(n)) * tripsF66(1, blockM(n), 1)
def stepsC(n): return tripsC(1, n, blockM(n)) * tripsC(1, blockM(n), 1)

# ---- Tributary.lean
def place(n, row):
    if not row: return None
    s, rest = row[0], row[1:]
    if s > 0:
        r = place(n, rest)
        return None if r is None else [s] + r
    return [n] + rest
GUTTER, INLET, ERROR = "gutter", "inlet", "error"
def wire(ngoto, n, toG, toI):
    if ngoto != 0 and place(n, toG) is not None: return GUTTER
    if place(n, toI) is not None: return INLET
    return ERROR
def wireTables(ngoto, n, toG, toI):
    if ngoto != 0 and place(n, toG) is not None: return (place(n, toG), toI)
    r = place(n, toI)
    return (toG, r if r is not None else toI)
def feed(cards, toG, toI):
    out = []
    for n in cards:
        out.append(wire(1, n, toG, toI))
        toG, toI = wireTables(1, n, toG, toI)
    return out

# ---- Wshed.lean  (PlaneOut = (depth, wflo, rloss))
def at285(d, ri, rloss, delt): return (d + (ri - rloss) * delt, Fr(0), rloss)
def at280(d, ri, rloss, delt, war, dele):
    w = (ri - rloss) * war - rdiv((d + dele - d) * war, delt)
    return (d + dele, w, rloss) if w > 0 else at285(d, ri, rloss, delt)
def at220(d, s, ri, rloss, delt, war, dele):
    return at285(d, ri, rloss, delt) if (ri - rloss) * delt + d <= s else at280(d, ri, rloss, delt, war, dele)
def at215(d, s, ri, rloss, delt, war, dele):
    if (ri - rloss) * delt + d > 0: return at220(d, s, ri, rloss, delt, war, dele)
    return (Fr(0), Fr(0), ri + rdiv(d, delt))
def balance(d, war, ri, delt, o): return war * (o[0] - d) + o[1] * delt == (ri - o[2]) * delt * war
def war1(a, p, z): return a * p / 10000 * (100 - z)
def war2(a, p): return a * (100 - p) / 100
def war3(a, p, z): return a * p / 10000 * z
def aif(e, n, z, p): return n if e < 0 else (z if e == 0 else p)

# ---- Newton.lean
def clip0(x): return Fr(0) if x < 0 else x
def wF(g, d, s, wcon, q, delt, delr): return delr - delt * (wcon * g(clip0(d - s + Fr(1, 2) * delr)) + q)
def wDF(p23, d, s, wcon, delt, delr): return 1 - delt * (Fr(83333333, 100000000) * wcon * p23(clip0(d - s + Fr(1, 2) * delr)))
def wPass(p53, p23, d, s, wcon, q, delt, delr): return delr - rdiv(wF(p53, d, s, wcon, q, delt, delr), wDF(p23, d, s, wcon, delt, delr))
def rabs(x): return -x if x < 0 else x
def do260(p53, p23, d, s, wcon, q, delt, left, i, delr):
    if left == 0: return delr
    nd = wPass(p53, p23, d, s, wcon, q, delt, delr)
    if i != 1 and rabs(nd - delr) < rabs(Fr(1, 100) * delr): return nd
    return do260(p53, p23, d, s, wcon, q, delt, left - 1, i + 1, nd)
def wNewton(p53, p23, d, s, wcon, q, delt): return do260(p53, p23, d, s, wcon, q, delt, 11, 1, Fr(0))

# ---- Ledger.lean  (Ledger = (depth, sumr, sumi, sumoff); StepIn = (ri, rloss, del))
def sumstPrinted(d1, d2, a, p, z): return d1 * a * p / 10000 * (100 - z) + d2 * (100 - p) / 100
def storageTrue(d1, d2, d3, a, p, z): return d1 * war1(a, p, z) + d2 * war2(a, p) + d3 * war3(a, p, z)
def planeOut(perv, s, delt, war, d, x):
    return at215(d, s, x[0], x[1], delt, war, x[2]) if perv else at220(d, s, x[0], x[1], delt, war, x[2])
def stepLedger(perv, s, delt, war, L, x):
    o = planeOut(perv, s, delt, war, L[0], x)
    return (o[0], L[1] + x[0] * delt * war, L[2] + o[2] * delt * war, L[3] + o[1] * delt)
def unaccounted(war, L): return L[1] - L[2] - L[3] - war * L[0]

# ---- Gutter.lean  (GOut = (depth, gflow, qsur))
def at380(g0, dele, flow): return (g0 + dele, flow, Fr(0))
def at390(dfull, flow, flow1, qsur, qin, delt): return (dfull, flow1, qsur + (qin - flow) * delt)
def at391(g0, qin, qsur): return (g0, qin, qsur)
def gResidual(V, g0, qsur, qin, delt, o): return qin * delt + qsur - o[1] * delt - (V(o[0]) - V(g0)) - o[2]
def trapA(s, b, d): return Fr(1, 2) * s * (d * d) + b * d
def trapV(L, s, b, d): return L * trapA(s, b, d)
def trapDELV(L, s, b, d0, deld): return L * deld * (s * (d0 + Fr(1, 2) * deld) + b)
def trapDDELV(L, s, b, d1): return L * (s * d1 + b)

# ---- Scale.lean
def wcon1(n, rootS, w, a, p): return rdiv(-(rdiv(Fr(1486, 1000), n)) * rootS * w * 100, a * p)
def wcon2(n, rootS, w, a, p): return rdiv(-(rdiv(Fr(1486, 1000), n)) * rootS * w * 100, a * (100 - p))
def horton(E, wlmin, wlmax, decay, time2):
    return wlmin + rdiv(wlmax - wlmin, E(decay * time2)) if decay * time2 < 60 else wlmin

# ---- Rain.lean
def ind(delt, histog, k): return 1 + ndiv(nsub(2 * k, 1) * delt, 2 * histog)
def rains(delt, histog, nhisto, k): return nsub(2 * k, 1) * delt <= 2 * (nhisto * histog)
def rainySteps(delt, histog, nhisto, n): return sum(1 for k in range(1, n + 1) if rains(delt, histog, nhisto, k))
def cellSteps(delt, histog, nhisto, c, n):
    return sum(1 for k in range(1, n + 1) if rains(delt, histog, nhisto, k) and ind(delt, histog, k) == c)

# ---- Sfqual.lean
def rpow(x, n): return Fr(1) if n == 0 else rpow(x, n - 1) * x
def tgs(reff, n): return Fr(1) if n == 0 else tgs(reff, n - 1) + rpow(1 - reff, n)
def totdd(dryday, clfreq, dd, reff):
    return Fr(dryday) * dd if dryday <= clfreq else Fr(clfreq) * dd * tgs(reff, ndiv(dryday, clfreq))
def popss(raw, c, remdd): return c * remdd if raw >= c * remdd else raw
def cNext(c, dt): return Fr(25, 100) if c - Fr(25, 10000) * dt < Fr(25, 100) else c - Fr(25, 10000) * dt
def sumRat(xs): return sum(xs, Fr(0))
def printbackF(nustep, ninlts): return nustep + nsub(nustep, 1) * tripsF66(1, nsub(ninlts, 1), 1)
def printbackC(nustep, ninlts): return nustep + nsub(nustep, 1) * tripsC(1, nsub(ninlts, 1), 1)

# ---- Transport.lean  (Lvl = (a1, a2, q1, q2))
def box(wd, wt, dxdt, o, n): return wd * (n[3] - n[2]) + (1 - wd) * (o[3] - o[2]) + dxdt * (wt * (n[1] - o[1]) + (1 - wt) * (n[0] - o[0]))
def routC1(wd, wt, dxdt, afull, qfull): return rdiv(rdiv(afull, qfull) * dxdt * wt, wd)
def routC2(wd, wt, dxdt, qfull, o, a1n, q1n):
    return rdiv(rdiv((1 - wd) * o[3] - (1 - wd) * o[2] - wd * q1n + dxdt * ((1 - wt) * a1n - (1 - wt) * o[0] - wt * o[1]), qfull), wd)
def routCommit(afull, qfull, a1n, q1n, alpha, ps): return (a1n, alpha * afull, q1n, ps * qfull)
def wvol(wt, l): return wt * l[1] + (1 - wt) * l[0]
def netOut(wd, o, n): return wd * (n[3] - n[2]) + (1 - wd) * (o[3] - o[2])
def sumBox(wd, wt, dxdt, o, ls): return sum((box(wd, wt, dxdt, a, b) for a, b in zip([o] + ls, ls)), Fr(0))
def sumNet(wd, o, ls): return sum((netOut(wd, a, b) for a, b in zip([o] + ls, ls)), Fr(0))
def lastLvl(o, ls): return ls[-1] if ls else o

# ---- Quality.lean
def qualMix(c1, cin1, cin2, v1, v2, q11, q12, q21, q22, p3, d1, d2, s):
    return rdiv(c1 * (v1 * (p3 - d1 - d2) - q21) + cin1 * q11 + cin2 * q12 + d2 * s * (v1 + v2), v2 * (p3 + d1 + d2) + q22)
def ssStep(pct, t, scour0, dt, ulimit):          # -> (scour, load)
    bed = scour0 + pct * t * dt
    base = (1 - pct) * t + rdiv((1 - pct) * bed, dt)
    if pct * bed > ulimit: return (ulimit, base + rdiv(pct * bed - ulimit, dt))
    return (pct * bed, base)
def pct1(c):
    if c <= 0: return Fr(1)
    if c <= Fr(59, 100): return 1 - Fr(12471, 10000) * c
    if c <= 2: return Fr(3527, 10000) - Fr(1501, 10000) * c
    if c <= 10: return Fr(656, 10000) - Fr(656, 100000) * c
    return Fr(0)
def clockStep(m, s): return (s[0] + m - 60, s[1] + 1) if s[0] + m > 60 else (s[0] + m, s[1])
def clockRun(k0, m, n):
    s = (k0, 0)
    for _ in range(n): s = clockStep(m, s)
    return s
def qinfil(qinf, w, wsum): return rdiv(qinf * rdiv(w, wsum), Fr(4488, 10))

# ---- Storage.lean
def srouteTerm(qinl, qin, qoul, storl, dt2): return (qinl + qin) * dt2 - (qoul * dt2 - storl)
def srouteClip(term): return term if term >= 0 else Fr(0)
def srouteStore(term, o2dt2, dt2): return (term - o2dt2, rdiv(o2dt2, dt2))     # (stor, qout)
def lerp(x0, y0, x1, y1, xe): return y0 + rdiv((y1 - y0) * (xe - x0), x1 - x0)
def graphMC(n): return n // 100 + 1 if (n // 100) * 100 != n else n // 100

# ---- Receiving.lean
def precStep(delt, time, told, acc, brk):
    if not brk: return acc
    (r, tb), rest = brk[0], brk[1:]
    if time < tb: return rdiv(acc + rdiv(r * (time - told), 43200), delt)
    return precStep(delt, time, tb, acc + rdiv(r * (tb - told), 43200), rest)
def fricD(u, a, s): return ((u + 2 * a) - s) / 2
def fricV(v2, d): return v2 - d if v2 >= 0 else v2 + d
def nodeHN(h, delt, sumq, AS): return h - rdiv(delt * sumq, AS)
def nodeVol(vol, delt, sumq): return vol - delt * sumq
def chanSum(j, cs): return sum(((q if lo == j else 0) - (q if hi == j else 0) for lo, hi, q in cs), Fr(0))
def sumJ(f, n): return sum((f(j) for j in range(1, n + 1)), Fr(0))
def tideQin(dvol, delt, sumq): return rdiv(dvol, delt) + sumq if rdiv(dvol, delt) + sumq > 0 else Fr(0)
def tideQou(dvol, delt, sumq): return Fr(0) if rdiv(dvol, delt) + sumq > 0 else -(rdiv(dvol, delt) + sumq)

# ---- Swqual.lean
def cardLoad(cspin, ce): return cspin + ce * Fr(1857, 10000)
def tapeLoad(cspin, deltq, ctsum): return rdiv(rdiv(cspin * deltq, Fr(1857, 10000)) + ctsum, deltq) * Fr(267408, 1000)
def sourceStep(c, madd, vol, deltq): return c + rdiv(madd, vol) * deltq
def advNum(c, ins): return sum((q * (ul * (cup - c)) for q, ul, cup in ins), Fr(0))
def advDen(ins): return sum((q for q, ul, cup in ins), Fr(0))
def advect(c, deltq, ins): return c if advDen(ins) == 0 else c + rdiv(advNum(c, ins), advDen(ins)) * deltq
def sweep(a, deltq, ln): return Fr(1) if a * deltq > ln else rdiv(a * deltq, ln)
def closs(bod, dox, k): return dox if bod * k > dox else bod * k
def ogain(dox, csat, r): return Fr(0) if (csat - dox) * r < 0 else (csat - dox) * r
def bodNew(bod, dox, k): return bod - closs(bod, dox, k)
def doNew(bod, dox, k, csat, r):
    d = dox - closs(bod, dox, k) + ogain(dox, csat, r); d1 = csat if d > csat else d
    return Fr(0) if d1 < 0 else d1
def trapSum(c0, cs): return Fr(0) if not cs else (c0 + cs[0]) / 2 + trapSum(cs[0], cs[1:])
def lastOr(c0, cs): return cs[-1] if cs else c0
def restartCopy(tape, n): return [tape[0]] * n if tape else []

# ---- Trans.lean
def accept(qi, qmax, qfull): return qi if qi <= qmax else qfull
def surge(qi, qmax, qfull, dt, barrel): return Fr(0) if qi <= qmax else (qi - qfull) * dt * barrel
def elemFlowInit(total, qinfil, barrel): return rdiv(total + qinfil, barrel) * barrel
def elemFlowStep(total, qinfil, barrel): return (rdiv(total, barrel) + qinfil) * barrel
def routeCalls(niter, fuel, it):
    if fuel == 0: return 0
    if 2 * niter <= it + 1: return 1 + routeCalls(niter, fuel - 1, 1) if 1 > niter else 1
    return 1 + routeCalls(niter, fuel - 1, it + 1) if it + 1 > niter else 1
def dwHour(p, s, l): return (p * (s + p * l), (1 - p) * l + (1 - p) * (s + p * l))     # (scour, out)
def dwBed(p, l, n):
    b = Fr(0)
    for _ in range(n): b = dwHour(p, b, l)[0]
    return b

# ---- Plugs.lean
def plugBack(sumLP, vokk, vikk, stor): return sumLP + vokk - vikk - stor
def plugGone(sumLP, sEnd): return sumLP - sEnd
def plugFront(vokk, mid, back): return vokk - (mid + back)
def plugCap(back, vokk): return vokk if back > vokk else back
def plugBranch(back): return 1300 if back < 0 else (1400 if back == 0 else 2000)

# ---- Treat.lean
def treatThrough(qqif, qdesyn): return qqif if qqif < qdesyn else qdesyn
def ofact(qqif, qdesyn): return rdiv(qqif - treatThrough(qqif, qdesyn), qqif)
def fr2st(qomax, qqif): return rdiv(qomax, qqif)
def treatClock(fuel, kmin, khour):
    while fuel > 0 and kmin >= 60:
        kmin -= 60; khour = khour + 1 - 24 if khour + 1 > 23 else khour + 1; fuel -= 1
    return (kmin, khour)

# ---- Levels.lean
def cascade(x, rs):
    for r in rs: x = x - r
    return x
def barWarm(qqin, dt): return 6 * qqin * Fr(646, 1000) * dt / 1440
def barSsrm(qqin, dt): return barWarm(qqin, dt) * 50 * Fr(15, 100)
def loadLb(sc, qqin, dt): return sc * (qqin * dt * 60) / 16050
barSSmin = Fr(16050) * 6 * Fr(646, 1000) * 50 * Fr(15, 100) / (1440 * 60)
def msRemoved(sc): return sc * sc / 140 if sc <= 70 else sc - 35
def msQqou(qqin, nms): return qqin - Fr(10, 100) * nms
def cl2dem(b): return Fr(6) if b / 10 < 6 else (Fr(25) if b / 10 > 25 else b / 10)
def cl2Bcou(b): return b - Fr(1, 2) * b if 2 * cl2dem(b) > b else b - 2 * cl2dem(b)
def killF(convol, qqin): return rdiv(qqin if convol / 900 > qqin else convol / 900, qqin)
def kill(convol, scif, scin, qqin, ccin):
    c = rdiv(ccin * scin, scif); f = killF(convol, qqin)
    return (c, f * (c * Fr(1, 1000)) + (1 - f) * c)                 # (ccin, ccou)
def sedSludge1(q): return Fr(1, 10) if q < Fr(1, 10) else q
def sedSludge2(q, depth): return Fr(0) if depth == 0 else (Fr(1, 10) if q < Fr(1, 10) else q)

# ---- Filth.lean
def filthCF2(adwf, ainfil, base, s): return rdiv(adwf, rdiv(ainfil, base) * s + s)
def strength(lb, gpcd): return lb / (gpcd * Fr(1547, 1000) / 1000000)
def linaweaver2(value, price, dwlngs): return (206 + Fr(347, 100) * value - Fr(130, 100) * price) * dwlngs * Fr(134, 1000) / 86400
def filthColi(a1coli, asub, popden): return a1coli * (asub * popden) / 86400

# ---- Special.lean
def liftStep(well, qi, dt, geom1, pump):
    w = well + qi * dt
    if w < geom1: return (w, Fr(0))
    if w >= pump * dt: return (w - pump * dt, pump)
    return (Fr(0), rdiv(w, dt))                                    # (well, qo)
def liftWell(qi, dt, geom1, pump, w0, n):
    w = w0
    for _ in range(n): w = liftStep(w, qi, dt, geom1, pump)[0]
    return w
def divider(qi, geom1): return (geom1, qi - geom1) if qi > geom1 else (qi, Fr(0))
def weirHead(qi, dist, slope, geom1, geom2): return rdiv(qi - dist, slope - dist) * (geom2 - geom1)
def pickup(qo1, qo2, geom3, downs): return sum(((qo1 if d == geom3 else qo2) for d in downs), Fr(0))

# ---- stage 21: Transport's internal storage (TStorage.lean)
def bookVol(q, ql, dt): return Fr(1, 2) * (q + ql) * dt
def cumBooked(first, q, dt, n): return first if n == 0 else cumBooked(first, q, dt, n - 1) + bookVol(q[n], q[n], dt)
def cumTrap(first, q, dt, n): return first if n == 0 else cumTrap(first, q, dt, n - 1) + bookVol(q[n], q[n - 1], dt)
def pumpStor(storo, vin, vout, n): return storo if n == 0 else pumpStor(storo, vin, vout, n - 1) + vin[n - 1] - vout[n - 1]
def cumVol(v, n): return Fr(0) if n == 0 else cumVol(v, n - 1) + v[n - 1]
def fonStart(depthz, dstart, depthl): return rdiv(depthz - dstart, depthz - depthl)
def fonStop(depthl, dstop, depthz): return rdiv(depthl - dstop, depthl - depthz)
def tempFon(qinst, qpump, qinstl): return rdiv(qinst - qpump, qinst - qinstl)
def newDstart(depthz, depthl, fon): return depthz * (1 - fon) + fon * depthl
def cycleBasin(f1, f2, n, qp, dt): return f1 * dt * qp + n * (dt * qp) + f2 * dt * qp
def cycleDown(n, qp, dt): return (n + 1) * (qp * dt)
def routConc(bodout, qo, dt): return rdiv(bodout, qo * dt) if qo > 0 else Fr(0)
def passedOn(bodout, qo, dt): return routConc(bodout, qo, dt) * (qo * dt)

# ---- stage 22: tabular conduits (Tabular.lean); the tables come from shape_tables.py (BLKDATA.f)
def segSlope(q0, q1, da): return rdiv(q1 - q0, da)
def tabAlpha(q0, a0, s, c1, c2): return rdiv(-q0 - c2 + s * a0, s + c1)
def tabPs(qL, q1L, aL, da, alpha): return qL + rdiv(alpha - aL, da) * (q1L - qL)
def tabPass(step, mmm, fuel, i):
    out = []
    while fuel > 0 and 0 < i < mmm: out.append(i); i += step; fuel -= 1
    return out
def tabVisit(iold, isign, mmm, fuel): return tabPass(isign, mmm, fuel, iold) + tabPass(-isign, mmm, fuel, iold - isign)
def upFromOne(mmm): return [k + 1 for k in range(max(mmm - 1, 0))]
def falls(l): return [i + 1 for i in range(len(l) - 1) if l[i + 1] < l[i]]
def circCross(q, i, c1, c2): return tabAlpha(q[i - 1], Fr(i - 1, 50), segSlope(q[i - 1], q[i], Fr(1, 50)), c1, c2)
def findaLoop(ps, q, i):
    for k, x in enumerate(q):
        if ps <= x: return i + k
    return None
def findaAlpha(a0, q0, q1, da, ps): return a0 + rdiv(ps - q0, q1 - q0) * da
def findaArea(ps, q, found, stale, afull):
    r = findaLoop(ps, q, 1)
    return (found(r) if r is not None else stale) * afull
def wslopeCard(slope, p2, d1, d2, dv):
    w = slope + p2 * (d1 - d2) + dv
    return slope if w < slope else w

# ---- stage 23: the iteration on QFULL (Qfull.lean)
def qfullRelax(qold, target): return qold + (target - qold) / 2
def relaxN(target, k, q):
    for _ in range(k): q = qfullRelax(q, target)
    return q
def relaxList(q, ts):
    for t in ts: q = qfullRelax(q, t)
    return q

# ---- stage 24: functional shapes (Functional.lean)
def psiExt(p4, am, alpha): return p4 + rdiv((alpha - am) * (1 - p4), 1 - am)

# ---- stage 25: the order of computation (Slop.lean).  up is a dict: element -> list of upstream elements
def slopElig(up, done, i): return i not in done and all(u in done for u in up.get(i, []))
def slopPass(up, cands, done):
    for i in cands:
        if slopElig(up, done, i): return [i] + done
    return done
def slopRun(up, cands, n, done):
    for _ in range(n): done = slopPass(up, cands, done)
    return done
def slopGood(up, l):
    return all(all(u in l[k + 1:] for u in up.get(i, [])) and i not in l[k + 1:] for k, i in enumerate(l))
def slopLeft(cands, done): return len([c for c in cands if c not in done])
EXEC_STEP = dict(runoff=1, transport=1, receiving=1, storage=0, graph=0)
def tapeCount(blocks): return sum(EXEC_STEP[b] for b in blocks)

# ---- stage 26: the high-rate filter (Highrf.lean)
def hrfUnits(big, k): return (k if k % 2 == 0 else k + 1) if big else 4
def hrfUarea(qdes, n, opm): return rdiv(rdiv(qdes * 449, n), opm)
def hrfOpra(qqin, n, ua): return rdiv(449 * qqin, n * ua)
def hrfHead(pw, opra, opm, s, sqm, hm): return pw(rdiv(opra, opm)) * Fr(2, 5) * hm + rdiv(opra, opm) * rdiv(s, sqm) * Fr(3, 5) * hm
def hrfH1(hm, n): return rdiv(hm * Fr(9, 10) * (n - 1), n)
def hrfFactor(s, sqm): return Fr(1) if rdiv(s * 20, sqm) > 1 else rdiv(s * 20, sqm)
def hrfEff(e, f): return Fr(1, 2) * e * (1 + f)
def hrfEff2(e, n): return rdiv((Fr(1, 2) + n - 1) * e, n)
def hrfDs(c, eff, opra, k, mins): return c * eff * rdiv(opra, k) * Fr(835, 100) * (mins / Fr(1440))
def hrfFlowLoss(qqin, c, eff, dt): return qqin * c * Fr(646, 1000) * Fr(835, 100) * dt / 1440 - qqin * (c * (1 - eff)) * Fr(646, 1000) * Fr(835, 100) * dt / 1440
def hrfSbod(dbod, steps): return sum((dbod if b else Fr(0) for b in steps), Fr(0))
def hrfQqrm(ua): return ua * 15 / Fr(449)
def hrfCrm(ua, s, qqrm): return rdiv(ua * s * 1440, 10 * qqrm * Fr(646, 1000) * Fr(835, 100))
def hrfLoop(ndtbw, fuel, k):
    if fuel == 0: return 0
    return 1 if k + 1 >= ndtbw else 1 + hrfLoop(ndtbw, fuel - 1, k + 1)
def trMax(mx, x): return x if x > mx else mx
def trMin(mn, x): return x if x < mn else mn
def trMaxRun(mx, xs):
    for x in xs: mx = trMax(mx, x)
    return mx
def trSum(xs): return sum(xs, Fr(0))

# ---- stage 27: the order of the gutters (GutterOrder.lean).  up is a dict: gutter -> list of gutters draining into it
def gutBfs(up, fuel, q):
    out, q = [], list(q)
    while fuel > 0 and q:
        x = q.pop(0); out.append(x); q += up.get(x, []); fuel -= 1
    return out + q
def gutLater(up, n, l): return all(all(u in l[k + 1:] for u in up.get(x, [])) for k, x in enumerate(l[:n]))
def gutShift(l):
    f = [x for x in l if x != 0]
    return f + l[len(f):]

# ---- stage 28: SFQUAL loads (SfqualLoads.lean)
def qsum(l): return sum(l, Fr(0))
def atotAdd(rest): return qsum(rest[:5])
def atotMore(l): return Fr(0) if not l else atotAdd(l[1:]) + atotMore(l[1:])
def atotInlet(l): return Fr(0) if not l else l[0] + atotMore(l)
def bodRemain(po, es):
    for e in es: po = po * e
    return po
def bodWashed(po, es):
    w = Fr(0)
    for e in es: w += po - po * e; po = po * e
    return w
def cbDrain(runoff, asub, tsec, cbden): return rdiv(runoff * asub * tsec * Fr(748, 100), cbden * asub)
def cbIncs(pocb, prev, cs):
    out = []
    for c in cs: out.append(c * pocb - prev); prev = c * pocb
    return out
def cbLast(pocb, prev, cs):
    for c in cs: prev = c * pocb
    return prev
def washRaw(asub, rate, c, remdd, totdd): return rdiv(asub * rate * c * remdd, totdd)
def coliFactor(k): return Fr(590000000) if k == 1 else Fr(1220000000) if k == 2 else Fr(770000000) if k == 3 else Fr(454000000) if k >= 4 else Fr(0)
def sfcoli(k, popss, dt): return rdiv(coliFactor(k) * popss, dt)
def coliSum(k, dt, ps): return qsum([sfcoli(k, p, dt) for p in ps])
def tcSecond(c2, n): return n * c2
def tcInlet(c1, c2, n):
    t = Fr(0)
    for k in range(1, n + 1): t = t + c1 + k * c2
    return t

# ---- stage 29: the melt part of INFIL and TSTCST (Melt.lean)
def fdiv30(a): return a // 30 if a >= 0 else -((-a) // 30)
def interpDay(y1, y2, k): return fdiv30((y2 - y1) * k) + y1
def firstAbove(idx, f, i):
    while f > 0:
        if idx(i) > 750: return i
        f -= 1; i += 1
    return i
def freezeRun(idx, f, i, acc):
    while f > 0:
        if idx(i) <= 750: return (i, acc)
        acc += idx(i) - 750; f -= 1; i += 1
    return (i, acc)
def meltEnd(idx, narea, f, i, acc):
    while f > 0:
        if acc + (750 - idx(i)) >= narea: return i
        acc += 750 - idx(i); f -= 1; i += 1
    return i
def qinf(d, g, r, s): return g if g > 0 else r + s + d
def tstrBranch(k): return {1: 2100, 2: 2200, 3: 906, 4: 906, 5: 906, 6: 2600, 7: 906, 8: 906, 9: 2900}.get(k, 2100)
def tstcBranch(k): return {1: 8000, 2: 8000, 3: 901, 4: 901, 5: 4600, 6: 4600, 7: 901, 8: 901}.get(k, 4600)
def tstcPrinted(k, units):
    if not units: return []
    (cost, flood), rest = units[0], units[1:]
    if not cost: return tstcPrinted(k + 1, rest)
    return [] if flood else [k] + tstcPrinted(k + 1, rest)
def tstcTotal(cpacre, aplan, cpcuyd, stormx, cps): return cpacre * aplan / Fr(43560) + cpcuyd * stormx / Fr(27) + cps

# ---- stage 30: the boundaries of the Receiving Water Block (Boundary.lean)
def ebbRun(cs, s, steps):
    xme, xmeo = s
    for qou, c in steps: xme, xmeo = xme + qou, xmeo + qou * (c - cs)
    return (xme, xmeo)
def floodConc(xrqd, xme, xmeo, cs): return rdiv(xrqd, xme) * xmeo + cs
def floodSet(xrqd, cs, deltq, s, qin): return (1, s[1], s[2], rdiv(floodConc(xrqd, s[1], s[2], cs) * qin, deltq))   # (IFLG, XME, XMEO, MADD)
def ebbAdd(cs, s, qou, c): return (2, s[1] + qou, s[2] + qou * (c - cs), s[3])
def tideStep(xrqd, cs, deltq, s, qin, qou, c):
    if s[0] >= 2: return floodSet(xrqd, cs, deltq, s, qin) if qou <= 0 else ebbAdd(cs, s, qou, c)
    s0 = (s[0], Fr(1), Fr(0), s[3]) if s[0] < 1 else s
    if qin > 0 or qou <= 0: return floodSet(xrqd, cs, deltq, s0, qin)
    return ebbAdd(cs, (s[0], Fr(1), Fr(0), s[3]), qou, c)
def weirPass(dt, as_, sumq, w1, pw, head, d): return rdiv(dt, as_) * (-sumq - w1 * pw(head + d / 2))
def tapeInside(qinst, delt, q1, time, ttp): return rdiv(qinst * delt + q1 * (time - ttp), delt)
def tapeEndPass(s):
    t1, q1, t2, q2, ttp, acc = s
    return (t2, q2, Fr(1000000), Fr(0), t2, acc + q1 * (t2 - ttp))
def tapeEndPasses(n, s):
    for _ in range(n): s = tapeEndPass(s)
    return s
def cardQ(qinst, q1, q2, te, teo, time): return qinst + q1 + rdiv(q2 - q1, te - teo) * (time - teo)
def fwind(wind, cosv): return -(wind * wind) * cosv * Fr(864, 100000000)

# ---- stage 31: TRCOST, and the pump-start cards followed up (Trcost.lean)
def crf(i, c): return rdiv(i * c, c - 1)
def headFactor(lg): return 17000 + rdiv((1000 * lg - 778) * 9500, Fr(1824))
def pumpPower(uc, q, h, eff): return 15 + rdiv(uc * Fr(624, 10) * q * h, 550 * Fr(1341, 1000) * eff)
def msCap(q): return (30000 if q < 25 else 20000) * q
def treatBranch(k): return "equipment" if k == 2 else "bypass"
def costBranch(k): return "bypass" if k == 1 else "equipment"
def scraperAdd(code, q): return 500 * q if code == 33 else Fr(0)
def chcost4(chemut, ucpoly, alumut, ucalum): return chemut * ucpoly

# ---- stage 32: card fields, the step test of TRCHEK, labels (Cards.lean). A column is None (blank) or a digit.
def readSkip(acc, cols):
    t = "".join(str(c) for c in cols if c is not None)
    return acc * 10 ** len(t) + (int(t) if t else 0)
def readZero(acc, cols):
    t = "".join("0" if c is None else str(c) for c in cols)
    return acc * 10 ** len(t) + (int(t) if t else 0)
def blanks(t): return [None] * t
def digits(ds): return list(ds)
def p10(t): return 10 ** t
def r10(t): return Fr(10) ** t
def fNoPoint(n, d): return Fr(n) / r10(d)
def scaleMinus(k, x): return x * r10(k)
def near(dt, x): return abs(dt - x) < Fr(1, 10000)
def stepOk(dt): return any(near(dt, x) for x in (Fr(1, 2), Fr(1), Fr(2), Fr(5, 2), Fr(5), Fr(10)))
def labelIx(L, c): return c - 10 * L + {1: 2, 2: 4, 3: 6, 4: 11, 5: 14, 6: 16, 7: 18}.get(L, 0)
def lastCode(L): return {1: 12, 2: 22, 3: 35, 4: 43, 5: 52, 6: 62, 7: 72}.get(L, 0)

# ---- stage 33: blocks joined by tape (Chain.lean)
def tideClock(tc, d, n): return tc + n * d
def stormClock(ts, d, n): return ts + n * d
def rainDepth(told, bs):
    total = Fr(0)
    for r, t in bs:
        total += r * (t - told) / 43200; told = t
    return total
def stormAtDay(ts, p, n): return ts + max(n - 1, 0) * p
manualRain = [(Fr(3, 100), Fr(1800)), (Fr(3, 100), Fr(2700)), (Fr(15, 100), Fr(3600)), (Fr(15, 100), Fr(4500)), (Fr(15, 100), Fr(5400)), (Fr(18, 100), Fr(6300)),
              (Fr(18, 100), Fr(7200)), (Fr(32, 100), Fr(8100)), (Fr(21, 100), Fr(9000)), (Fr(45, 100), Fr(9900)), (Fr(63, 100), Fr(10800)), (Fr(63, 100), Fr(11700)),
              (Fr(21, 100), Fr(12600)), (Fr(21, 100), Fr(13500))]

# ---- stages 34 and 35: the counted exits, the clip, the steady load (Counts.lean)
def routeResid(ps, alpha, c1, c2): return ps + c1 * alpha + c2
def routeShort(ps, alpha, c1, c2, qfull, wd, dt): return routeResid(ps, alpha, c1, c2) * qfull * wd * dt
def clipAdds(c, vol): return ((0 if c < 0 else c) - c) * vol
def steadyLoad(w): return w * Fr(1857, 10000)
