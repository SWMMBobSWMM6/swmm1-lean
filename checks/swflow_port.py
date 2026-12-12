"""swflow_port.py : a float64 Python port of the hydraulic core of SWFLOW (SWFL 158-520), with the
parts of INDATA and TIDCF it needs, enough to run the Volume III Table 6-3 example deck.
It is NOT the engine: it exists so the rain cards SWFL 244-253 can be tried as printed and with
the missing division, and the result compared with the stage table printed in the 1971 manual.
Not ported: wind, the weir boundary, triangle input (TRIAN), hydrograph input from cards or tape,
quality, printing.  The deck uses none of them.   usage: swflow_port.py DECK [--json]"""
import sys, math, json

def F(card, a, b, scale=1.0):
    s = card[a - 1:b].strip()
    return 0.0 if not s else float(s) * (scale if 'E' not in s.upper() else 1.0)
def I(card, a, b):
    s = card[a - 1:b].strip()
    return int(s) if s else 0

def read_deck(path):
    L = [l.rstrip("\n").ljust(80) for l in open(path)]
    i = L.index(next(l for l in L if l.startswith("QUANTITY")))            # RECEIV's own card
    i += 5                                                              # 4 title cards (TITLE, ALPHA)
    D = {}
    D["iswch1"] = I(L[i], 1, 5); i += 1                                  # INDA100
    c = L[i]; i += 1                                                     # INDA106-108
    D.update(ntcyc=I(c, 1, 5), period=F(c, 6, 10), qint=F(c, 11, 15), delt=F(c, 16, 20), tzero=F(c, 21, 25),
             nhprt=I(c, 26, 30), nqprt=I(c, 31, 35), nplt=I(c, 36, 40), evap=F(c, 41, 45), wind=F(c, 46, 50),
             wdir=F(c, 51, 55), nqswrt=I(c, 56, 60), njsw=I(c, 61, 65), inrain=I(c, 66, 70), jgw=I(c, 71, 75))
    vals = []
    while len(vals) < 2 * D["inrain"]:                                   # INDA128, 8F10.0
        vals += [F(L[i], k * 10 + 1, k * 10 + 10) for k in range(8)]; i += 1
    D["rain"] = [vals[2 * k] for k in range(D["inrain"])]
    D["intime"] = [vals[2 * k + 1] * 60.0 for k in range(D["inrain"])]   # INDA165: minutes to seconds
    i += -(-D["nhprt"] // 8) + -(-D["nqprt"] // 8) + (-(-D["nplt"] // 8) if D["nplt"] else 0)
    ko, ni, maxit = I(L[i], 1, 5), I(L[i], 6, 10), I(L[i], 11, 15); i += 1
    tv = []
    while len(tv) < 2 * ni:
        tv += [F(L[i], k * 10 + 1, k * 10 + 10) for k in range(8)]; i += 1
    D["tide_pts"] = (ko, maxit, [tv[2 * k] for k in range(ni)], [tv[2 * k + 1] for k in range(ni)])
    J = {}
    while True:                                                          # INDA 166
        c = L[i]; i += 1; j = I(c, 1, 5)
        if j > 100: break
        J[j] = dict(h=F(c, 6, 10), AS=F(c, 11, 20, 1e6), qin=F(c, 21, 25), qou=F(c, 26, 30), dep=F(c, 31, 40))
    C = []
    while True:                                                          # INDA 172
        c = L[i]; i += 1; n = I(c, 1, 5)
        if n > 225: break
        a, b = I(c, 6, 10), I(c, 11, 15)
        ak = F(c, 56, 65)
        C.append(dict(lo=min(a, b), hi=max(a, b), len=F(c, 26, 35), b=F(c, 36, 45), r=F(c, 46, 55),
                      ak=ak if ak > 0 else 0.018, v=F(c, 66, 75)))
    D["J"], D["C"] = J, C
    return D

def tidcf(period, ko, maxit, tt, yy):                                     # TIDCF, as printed
    tt, yy = list(tt), list(yy); w = 2. * 3.14159 / period
    if ko != 0:
        t50, y50 = tt[0] + period, yy[0]
        for i in range(4):
            tj, yj = (tt[i + 1], yy[i + 1]) if i + 1 < 4 else (t50, y50)
            tt += [(3. * tt[i] + tj) / 4., (tt[i] + tj) / 2., (tt[i] + 3. * tj) / 4.]
            yy += [0.8535 * yy[i] + 0.1465 * yj, (yy[i] + yj) / 2., 0.1465 * yy[i] + 0.8535 * yj]
    sxx = [[0.] * 7 for _ in range(7)]; sxy = [0.] * 7; aa = [0.] * 7
    for t, y in zip(tt, yy):
        xx = [1.] + [math.sin(j * w * t) for j in (1, 2, 3)] + [math.cos(j * w * t) for j in (1, 2, 3)]
        for j in range(7):
            sxy[j] += xx[j] * y
            for k in range(7): sxx[k][j] += xx[k] * xx[j]
    for it in range(1, maxit + 1):
        delmax = 0.
        for k in range(7):
            s = (sum(-aa[j] * sxx[k][j] for j in range(7) if j != k) + sxy[k]) / sxx[k][k]
            delmax = max(delmax, abs(s - aa[k])); aa[k] = s
        if it >= maxit: raise SystemExit("TIDCF: STOP 6666")
        if delmax <= 0.005: break
    return aa

def run(D, divide_last=False, no_rain=False):
    """Returns {day: [hourly stage dict]} and the rain depth (ft) applied to the water surface."""
    delt, delt2 = D["delt"], D["delt"] / 2.
    nj = max(D["J"]); nc = len(D["C"])
    nqcyc = int(D["period"] + 0.1) * 3600 // int(D["qint"] * 3600. + 0.1)
    nhcyc = int(D["qint"] * 3600. + 0.1) // int(delt + 0.1)
    AA = tidcf(D["period"], *D["tide_pts"])
    w = 6.2832 / (3600. * D["period"]); jgw = D["jgw"]
    tide = lambda t: (AA[0] + AA[1] * math.sin(w * t) + AA[2] * math.sin(2. * w * t) + AA[3] * math.sin(3. * w * t)
                      + AA[4] * math.cos(w * t) + AA[5] * math.cos(2. * w * t) + AA[6] * math.cos(3. * w * t))
    z = lambda: [0.] * (nj + 1)
    H, HT, HN, AS, DEP, QIN, QOU = z(), z(), z(), z(), z(), z(), z()
    for j, d in D["J"].items(): H[j], AS[j], DEP[j], QIN[j], QOU[j] = d["h"], d["AS"], d["dep"], d["qin"], d["qou"]
    ch = D["C"]; LO = [c["lo"] for c in ch]; HI = [c["hi"] for c in ch]
    LEN = [c["len"] for c in ch]; B = [c["b"] for c in ch]; R = [c["r"] for c in ch]; V = [c["v"] for c in ch]
    evap = D["evap"] / (12. * 30. * 86400.)                               # SWFL114
    tzero = D["tzero"] * 3600.; T = tzero; TIME = tzero                   # SWFL112, 118, 154
    H[jgw] = tide(T)                                                      # SWFL159
    AK = [32.1739 * c["ak"] ** 2 / 2.208196 for c in ch]                  # SWFL166
    for n in range(nc): R[n] += (H[LO[n]] + H[HI[n]]) / 2.                # SWFL169
    A = [B[n] * R[n] for n in range(nc)]; AT = A[:]; VT = [0.] * nc; Q = [0.] * nc
    told, krain, inrain = 0., 1, (0 if no_rain else D["inrain"])          # SWFL115-116
    rain, intime = [0.] + D["rain"] + [0.], [0.] + D["intime"] + [0.]     # 1-based
    out, rain_ft, fric = {}, 0., lambda v2, temp: -math.copysign(
        0.5 * ((1. / temp + 2. * abs(v2)) - math.sqrt((1. / temp + 2. * abs(v2)) ** 2 - 4. * v2 ** 2)), v2)
    for nt in range(1, D["ntcyc"] + 1):
        rows = []
        for nq in range(nqcyc):
            for nhh in range(nhcyc):
                prec = 0.
                if nt > D["nqswrt"]:                                      # SWFL238
                    TIME += delt
                    while True:                                           # SWFL245-253
                        if krain >= inrain:
                            if divide_last: prec /= delt                  # the division the cards leave out
                            break
                        if TIME < intime[krain + 1]:
                            prec = (prec + rain[krain] * (TIME - told) / (12. * 3600.)) / delt; told = TIME; break
                        prec += rain[krain] * (intime[krain + 1] - told) / (12. * 3600.)
                        krain += 1; told = intime[krain]
                    rain_ft += prec * delt
                T2 = T + delt2; T += delt
                closed = [False] * nc; dry = [False] * (nj + 1); ntims = 0
                while True:                                               # label 540
                    ndry = 0; ntims += 1; nclos = [False] * nc
                    for n in range(nc):
                        if closed[n]: continue
                        if R[n] <= 0.1: VT[n] = 0.; Q[n] = 0.; continue
                        nl, nh = LO[n], HI[n]
                        delv2 = V[n] * (1. - AT[n] / A[n]) + delt2 * ((V[n] ** 2 * B[n] / A[n]) - 32.1739) * (H[nh] - H[nl]) / LEN[n]
                        v2 = V[n] + delv2
                        VT[n] = V[n] + fric(v2, delt2 * AK[n] / R[n] ** 1.3333333) + delv2
                        Q[n] = VT[n] * A[n]
                    for j in D["J"]:
                        if dry[j]: continue
                        sumq = sum(Q[n] if LO[n] == j else -Q[n] for n in range(nc) if not closed[n] and j in (LO[n], HI[n]))
                        sumq = QOU[j] - QIN[j] + (evap - prec) * AS[j] + sumq
                        HT[j] = H[j] - delt2 * sumq / AS[j]
                        if HT[j] + DEP[j] > 0.: continue
                        HT[j] = -DEP[j]; dry[j] = True; ndry += 1
                        for n in range(nc):
                            if j in (LO[n], HI[n]) and not closed[n]: nclos[n] = True
                    if ndry == 0 or ntims > 2: break
                    for n in range(nc):
                        if not closed[n] and nclos[n]: Q[n] = 0.; V[n] = 0.; closed[n] = True
                HT[jgw] = tide(T2)                                        # SWFL405
                for n in range(nc):
                    if closed[n]: continue
                    nl, nh = LO[n], HI[n]
                    delh = 0.5 * (HT[nh] - H[nh] + HT[nl] - H[nl]); rnt = R[n] + delh; AT[n] = A[n] + B[n] * delh
                    if rnt <= 0.1: V[n] = 0.; Q[n] = 0.; continue
                    delv2 = 2. * VT[n] * (1. - A[n] / AT[n]) + delt * ((VT[n] ** 2 * B[n] / AT[n]) - 32.1739) * (HT[nh] - HT[nl]) / LEN[n]
                    v2 = V[n] + delv2
                    V[n] = V[n] + fric(v2, delt * AK[n] / rnt ** 1.3333333) + delv2
                    Q[n] = 0.5 * (Q[n] + V[n] * AT[n])
                    if abs(V[n]) > 20.: raise SystemExit("V OVER 20 FPS")
                for j in D["J"]:
                    HN[j] = -DEP[j]
                    if dry[j]: continue
                    sumq = sum(Q[n] if LO[n] == j else -Q[n] for n in range(nc) if not closed[n] and j in (LO[n], HI[n]))
                    if j == jgw:
                        HN[j] = tide(T); q = (HN[j] - H[j]) * AS[j] / delt + sumq
                        QIN[j], QOU[j] = (q, 0.) if q > 0. else (0., -q)
                    else:
                        sumq = QOU[j] - QIN[j] + (evap - prec) * AS[j] + sumq
                        HN[j] = H[j] - delt * sumq / AS[j]
                for n in range(nc):
                    delh = 0.5 * (HN[HI[n]] - H[HI[n]] + HN[LO[n]] - H[LO[n]]); R[n] += delh; A[n] += B[n] * delh
                for j in D["J"]: H[j] = HN[j]
            rows.append({j: H[j] for j in D["J"]})
        out[nt] = rows
    return out, rain_ft

if __name__ == "__main__":
    D = read_deck(sys.argv[1])
    for name, kw in (("as printed", {}), ("with the division", dict(divide_last=True)), ("no rain", dict(no_rain=True))):
        o, rf = run(D, **kw)
        print(name, "| rain applied, inches: %.4f" % (rf * 12), "| junction 2, day 2, hours 1-8:", " ".join("%.4f" % r[2] for r in o[2][:8]))
