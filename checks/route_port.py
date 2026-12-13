"""route_port.py : stage 23.  A float64 port of what Transport does to a chain of circular pipes:
FIRS 54-57, 104-115 (constants), INIT 56-83 (start), TRAN402-438 and 475-481 (the element loop),
ROUT 55-82 (the water-surface slope and QFULL), ROUT138-184 (the table solve), ROUT108-136 (the
exits that give up), FINDA, DEPTH, VEL.  It is my port of the cards as printed, not the engine.
Pipes are joined end to end (a manhole passes its inflow on unchanged, ROUT187-188)."""
import math
import shape_tables as S
_T = S.tables()
QN = [float(x) for x in _T["QNORM"][1]]; DN_PRINTED = [float(x) for x in _T["DNORM"][1]]
DA, MMM, WT, WD = 0.02, 51, 0.55, 0.55                                  # DATA 61-62, ROUT 37

def circle_depth(alpha):
    if alpha <= 0: return 0.0
    lo, hi = 0.0, 2 * math.pi
    for _ in range(90):
        m = (lo + hi) / 2
        if (m - math.sin(m)) / (2 * math.pi) < alpha: lo = m
        else: hi = m
    return (1 - math.cos((lo + hi) / 4)) / 2
DN_REPAIRED = list(DN_PRINTED); DN_REPAIRED[3] = circle_depth(0.06); DN_REPAIRED[4] = circle_depth(0.08)

class Surcharge(Exception): pass

class Chain:
    def __init__(self, n, diam, length, rough, slope, dt, depth_table=DN_PRINTED, niter=4, epsil=0.0001, dynamic=True):
        self.n, self.dt, self.dn, self.niter, self.epsil = n, dt, depth_table, niter, epsil
        self.afull = 0.7853982 * diam * diam                                         # FIRS 54
        self.p1 = 1.49 / rough * self.afull * (0.25 * diam) ** 0.6666667             # FIRS 55
        self.p2 = diam / length                                                      # FIRS 56
        self.p4 = 1.08                                                               # FIRS 57, DATA 64
        self.slope, self.dist = slope, length
        self.qbase = self.p1 * math.sqrt(slope)                                      # FIRS105
        self.dxdt = length / dt                                                      # FIRS107
        aa = 1.49 / rough * math.sqrt(slope / 32.2) * (self.p2 * length) ** .1666667 * 0.3   # FIRS113
        self.scf_no = (aa < 1.0) and dynamic                                         # FIRS114-115 ('dynamic=False' forces the flag to YES)
        self.qfull = [self.qbase] * n; self.qmax = [self.p4 * self.qbase] * n
        self.c1 = [self.dxdt * self.afull / self.qbase] * n                          # FIRS108
        self.finda_alpha = 0.0; self.finda_miss = 0; self.qold = 0.0                 # statics of FINDA and ROUTE
        self.giveups = 0; self.maxratio = 1.0; self.calls = 0; self.maxbox = 0.0; self.minqfull = self.qbase; self.maxqfull = self.qbase
        self.accepted = 0; self.from_other_segment = 0; self.tried = 0

    def depth(self, alpha):                                                          # DEPT 30, 42-44
        if alpha == 0.0: return alpha
        i = int(alpha / DA + 1.0)
        d1 = self.dn[i] if i < 51 else 0.0
        return self.dn[i - 1] + (alpha - (i - 1) * DA) / DA * (d1 - self.dn[i - 1])

    def finda(self, ps):                                                             # FIND 28-43
        if ps == 0.0: return 0.0
        for i in range(1, MMM + 1):
            nxt = QN[i] if i < 51 else 0.0
            if ps < nxt: self.finda_alpha = (i - 1) * DA + (ps - QN[i - 1]) / (nxt - QN[i - 1]) * DA; break
            if ps == nxt: self.finda_alpha = i * DA; break
        else:
            self.finda_miss += 1
        return self.finda_alpha * self.afull

    def start(self, q0):                                                             # INIT 56-83
        a0 = self.finda(q0 / self.qbase)
        self.A = [[a0, a0, 0.0, 0.0] for _ in range(self.n)]                         # [A(1,1), A(2,1), A(1,2), A(2,2)]
        self.Q = [[q0, q0, 0.0, 0.0] for _ in range(self.n)]

    def route(self, m, state):                                                       # one CALL ROUTE for a conduit that is not full
        A, Q = self.A[m], self.Q[m]; self.calls += 1
        if self.scf_no:                                                              # ROUT 56
            if not state["iter"] > self.niter:                                       # ROUT 60
                self.qold = self.qfull[m]                                            # ROUT 61
                a1, a2, q1, q2 = A[0], A[1], Q[0], Q[1]                              # ROUT 62-65
            else:
                a1, a2, q1, q2 = A[2], A[3], Q[2], Q[3]                              # ROUT 68-71
            vel = lambda q, a: 0.0 if a <= 0.0001 else q / a                         # VEL 3-6
            dv = (vel(q1, a1) ** 2 - vel(q2, a2) ** 2) / self.dist / 64.4
            ws = self.slope + self.p2 * (self.depth(a1 / self.afull) - self.depth(a2 / self.afull)) + dv   # ROUT 66, 72
            if ws < self.slope: ws = self.slope                                      # ROUT 73
            qf = self.p1 * math.sqrt(ws)                                             # ROUT 74
            if abs(qf - self.qold) < .00002 * qf: state["iter"] = 0                  # ROUT 75-76
            qf = self.qold + (qf - self.qold) / 2.                                   # ROUT 77
            self.qold = qf; self.qfull[m] = qf                                       # ROUT 78
            self.minqfull = min(self.minqfull, qf); self.maxqfull = max(self.maxqfull, qf)
            if state["iter"] - self.niter >= self.niter - 1: state["iter"] = 0       # ROUT 79
            self.c1[m] = self.afull / qf * self.dxdt * WT / WD                       # ROUT 80
            self.qmax[m] = self.p4 * qf                                              # ROUT 81
            self.maxratio = max(self.maxratio, ws / self.slope)
        else:
            state["iter"] = 0                                                        # ROUT 58
        qf, c1 = self.qfull[m], self.c1[m]
        A[2] = self.finda(Q[2] / qf)                                                 # ROUT144-145
        isign = -1 if A[2] < A[0] else 1                                             # ROUT147-148
        c2 = ((1.0 - WD) * Q[1] - (1.0 - WD) * Q[0] - WD * Q[2] + self.dxdt * ((1.0 - WT) * A[2] - (1.0 - WT) * A[0] - WT * A[1])) / qf / WD   # ROUT151-153
        i, ichk, iold = 1, 1, 1                                                      # ROUT149-150, TRAN208
        while True:
            if 0 < i < MMM:                                                          # ROUT168
                self.tried += 1
                slupe = (QN[i] - QN[i - 1]) / DA                                     # ROUT155
                ok = False
                if slupe + c1 == 0.0:                                                # ROUT156
                    if not abs(c2 + QN[i - 1] - slupe * (i - 1) * DA) > self.epsil:  # ROUT177
                        alpha = (i - 1) * DA + DA / 2.0; ok = True                   # ROUT178
                else:
                    alpha = (-QN[i - 1] - c2 + slupe * (i - 1) * DA) / (slupe + c1)  # ROUT159
                    ok = not (alpha > 1.0 or alpha < 0)                              # ROUT161
                if ok:
                    L = int(alpha / DA + 1.0)                                        # ROUT162
                    q1L = QN[L] if L < 51 else 0.0
                    ps = QN[L - 1] + (alpha - (L - 1) * DA) / DA * (q1L - QN[L - 1]) # ROUT163-164
                    if slupe + c1 == 0.0 or abs(ps + c1 * alpha + c2) <= self.epsil: # ROUT165
                        self.accepted += 1; self.from_other_segment += (L != i)
                        A[3] = alpha * self.afull; Q[3] = ps * qf; return            # ROUT182-183
                i += isign; continue                                                 # ROUT167
            if ichk == 2: break                                                      # ROUT169
            isign = -isign; i = iold + isign; ichk = 2                               # ROUT171-173
        self.giveups += 1                                                            # ROUT108-136
        if (-c1 * 0.96 - c2) > self.p4:                                              # ROUT113 (ALFMAX = 0.96)
            if Q[2] > qf: Q[3], A[3] = Q[2], A[2]                                    # ROUT124, 134-135
            else: Q[3], A[3] = qf, self.afull                                        # ROUT125-126
        elif c2 > 0: Q[3], A[3] = 0.0, 0.0                                           # ROUT131-132
        else: A[3], Q[3] = A[1], Q[1]                                                # ROUT118-119

    def step(self, qin):
        """One time step for the whole chain.  Returns the outflow of the last pipe."""
        up = qin
        for m in range(self.n):
            A, Q = self.A[m], self.Q[m]
            Q[2] = up                                                                # TRAN407
            if not Q[2] <= self.qmax[m]: raise Surcharge("pipe %d: inflow above QMAX" % (m + 1))   # TRAN408 (outside this port)
            state = dict(iter=self.niter)                                            # TRAN423
            while True:
                self.route(m, state)                                                 # TRAN435
                state["iter"] += 1                                                   # TRAN437
                if not state["iter"] > self.niter: break                             # TRAN438
            up = Q[3]
            box = WD * (Q[3] - Q[2]) + (1 - WD) * (Q[1] - Q[0]) + self.dxdt * (WT * (A[3] - A[1]) + (1 - WT) * (A[2] - A[0]))   # stage 10
            self.maxbox = max(self.maxbox, abs(box) / (self.qfull[m] * WD))
            A[0], A[1], Q[0], Q[1] = A[2], A[3], Q[2], Q[3]                          # TRAN475-481
        return up

    def volume(self):
        """Water in the chain by the scheme's own weighting (stage 10: WT to the downstream end)."""
        return sum(self.dist * (WT * A[1] + (1 - WT) * A[0]) for A in self.A)
