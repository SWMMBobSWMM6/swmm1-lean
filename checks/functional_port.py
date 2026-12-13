"""functional_port.py : stage 24.  The conduits with a functional flow-area curve, types 2
(rectangular), 10 (modified basket-handle), 11 (rectangular, triangular bottom) and 12
(rectangular, round bottom): FIRS 60-101, PSI, DPSI, DEPTH, RADH 69-77 and NEWTON, in float64.
My port of the cards as printed; not the engine.  `repaired=True` replaces three DPSI cards by
the derivative of the PSI card they belong to (DPSI 67, 80, 83)."""
import math
import shape_tables as S
_T = S.tables()
QN1 = [float(x) for x in _T["QNORM"][1]]; DN1 = [float(x) for x in _T["DNORM"][1]]
ALFMAX = {2: 0.97, 10: 0.98, 11: 0.98, 12: 0.98}                         # DATA 63
PI_CARD = 3.1415965                                                      # FIRS 98, PSI 77

class Shape:
    def __init__(self, nt, geom1, geom2, geom3=0.0, rough=0.013, repaired=False):
        self.nt, self.g1, self.g2, self.g3, self.rough, self.repaired = nt, geom1, geom2, geom3, rough, repaired
        self.evals = 0
        if nt == 2:                                                      # FIRS 60-67
            self.afull = geom1 * geom2
            rh = self.afull / (2.0 * (geom1 + geom2))
            self.p1 = 1.49 / rough * self.afull * rh ** 0.6666667
            self.p5 = geom1 / geom2; self.p6 = -1.333333 * self.p5; self.p7 = 2.0 * self.p5 + 2.0
            self.p4 = self.psi(ALFMAX[2])
        elif nt == 10:                                                   # FIRS 70-80
            self.g3 = geom1 * geom2
            self.p5 = 0.7853982 * geom2 * geom2
            self.afull = self.g3 + self.p5 / 2.0
            rh = self.afull / (geom2 * 2.570796 + 2.0 * geom1)
            self.p1 = 1.49 / rough * self.afull * rh ** 0.6666667
            rh = self.g3 / (2.0 * (geom1 + geom2))
            self.p6 = 1.49 / rough * self.g3 * rh ** 0.6666667 / self.p1
            self.alm = (self.g3 + self.p5 * (0.96 - 0.5)) / self.afull
            self.p7 = 2.0 * geom1 / geom2 + 2.0
            self.depth_total = geom1 + geom2 / 2.0                       # P2*DIST
            self.p4 = self.psi(self.alm)
        elif nt == 11:                                                   # FIRS 83-90
            self.afull = geom2 * (geom1 - geom3 / 2.0)
            self.p5 = 0.5 * math.sin(math.atan(2.0 * geom3 / geom2))
            self.p6 = geom3 / self.p5 + 2.0 * (geom1 - geom3) + geom2
            rh = self.p5 / math.sqrt(2.0 * geom3 / geom2) * self.p6
            self.p7 = rh ** 0.6666667 / self.afull ** 0.3333333
            self.p1 = 1.49 / rough * self.afull * (self.afull / self.p6) ** 0.6666667
            self.p4 = self.psi(ALFMAX[11])
        elif nt == 12:                                                   # FIRS 93-101
            self.p5 = 2.0 * math.asin(geom2 / 2.0 / geom3)
            self.p6 = geom3 * geom3 / 2.0 * (self.p5 - math.sin(self.p5))
            self.afull = geom2 * geom1 + self.p6
            rh = self.afull / (geom3 * self.p5 + 2.0 * geom1 + geom2)
            self.p1 = 1.49 / rough * self.afull * rh ** 0.6666667
            aa = PI_CARD * geom3 * geom3
            self.p7 = 1.49 / rough * aa * (geom3 / 2.0) ** 0.6666667 / self.p1
            self.depth_total = geom1 + geom3 * (1.0 - math.cos(self.p5 / 2.0))   # P2*DIST
            self.p4 = self.psi(ALFMAX[12])

    # ---- DEPTH (DEPT 30-79) and RADH for type 10 (RADH 69-76)
    def depth(self, alpha):
        if alpha == 0.0: return alpha
        nt = self.nt
        if nt == 2: return alpha
        aa = alpha * self.afull
        if nt == 10:
            if not aa > self.g3: return aa / self.g2 / (self.g1 + self.g2 / 2.0)             # DEPT 53
            alf = (aa - self.g3 + self.p5 / 2.0) / self.p5                                     # DEPT 55
            i = int(alf / 0.02 + 1.0); d1 = DN1[i] if i < 51 else 0.0
            dd = DN1[i - 1] + (alf - (i - 1) * 0.02) / 0.02 * (d1 - DN1[i - 1])                # DEPT 57
            return ((dd - 0.5) * self.g2 + self.g1) / (self.g1 + self.g2 / 2.0)                # DEPT 58
        if nt == 11:
            ab = self.g3 * self.g2 / 2.0
            if aa < ab: return self.g3 / self.g1 * math.sqrt(aa / ab)                          # DEPT 64
            if aa == ab: return self.g3 / self.g1
            return (self.g3 + (aa - ab) / self.g2) / self.g1                                   # DEPT 68
        if nt == 12:
            if not aa > self.p6:
                alf = alpha * self.afull / (PI_CARD * self.g3 * self.g3)                       # DEPT 73
                i = int(alf / 0.02 + 1.0)
                d = DN1[i - 1] + (DN1[i] - DN1[i - 1]) / 0.02 * (alf - (i - 1) * 0.02)         # DEPT 75
                return d * 2.0 * self.g3 / self.depth_total                                    # DEPT 76
            dd = self.depth_total - self.g1                                                    # DEPT 78
            return (dd + (aa - self.p6) / self.g2) / self.depth_total                          # DEPT 79

    def radh10(self, aa):
        dd = (self.g1 + self.g2 / 2.0) * self.depth(aa / self.afull)                           # RADH 69
        if not dd > self.g1: return aa / (self.g2 + 2.0 * dd)                                  # RADH 71
        cathy = dd - self.g1
        theta = math.asin(min(1.0, 2.0 * cathy / self.g2))                                     # RADH 74 (min: guard for rounding at the crown)
        return aa / (2.0 * self.g1 + self.g2 * (1.0 + theta))                                  # RADH 75-76

    # ---- PSI (PSI 29-87); leaves AA, AB, D1, D2, AAA, CATH, ALF, I, R in COMMON /PSIDPS/
    def psi(self, alpha):
        self.evals += 1
        if alpha <= 0.0: return 0.0
        nt = self.nt
        if nt == 2:
            self.R = self.p5
            if alpha > ALFMAX[2]: return self._ext(alpha)                                      # PSI 44, 49
            self.AAA = 2.0 * self.R * alpha + 1.0
            self.CATH = (alpha * self.p7 / self.AAA) ** 0.6666667
            return alpha * self.CATH
        if nt == 10:
            self.AA = alpha * self.afull
            if not self.AA > self.g3:
                self.ALF = self.AA / self.g3; self.R = self.g1 / self.g2
                self.AAA = 2.0 * self.ALF * self.R + 1.0
                self.CATH = (self.ALF * self.p7 / self.AAA) ** 0.6666667 * self.p6
                return self.ALF * self.CATH
            rh = self.radh10(self.AA)
            return 1.49 / self.rough * self.AA * rh ** 0.6666667 / self.p1                     # PSI 61
        if nt == 11:
            self.AB = self.g3 * self.g2 / 2.0; self.AA = alpha * self.afull
            if not self.AA > self.AB: return self.p7 * alpha ** 1.333333                       # PSI 67
            if alpha > ALFMAX[11]: return self._ext(alpha)
            self.AAA = self.g3 / self.p5 - self.g3 + (2.0 * self.g1 - self.g3) * alpha
            self.CATH = (alpha * self.p6 / self.AAA) ** 0.6666667
            return alpha * self.CATH
        if nt == 12:
            self.AA = alpha * self.afull
            if not self.AA > self.p6:
                self.ALF = alpha * self.afull / (PI_CARD * self.g3 * self.g3)                  # PSI 77
                self.I = int(self.ALF / 0.02 + 1.0)
                return (QN1[self.I - 1] + (QN1[self.I] - QN1[self.I - 1]) / 0.02 * (self.ALF - (self.I - 1) * 0.02)) * self.p7
            if alpha > ALFMAX[12]: return self._ext(alpha)
            self.D1 = self.g3 * self.p5 + 2.0 * self.g1 + self.g2
            self.D2 = self.g3 * self.p5 + 2.0 / self.g2 * (self.afull * alpha - self.p6)
            self.CATH = (alpha * self.D1 / self.D2) ** 0.6666667
            return alpha * self.CATH
    def _ext(self, alpha):                                                                     # PSI 49
        am = ALFMAX[self.nt]; return self.p4 + (alpha - am) * (1.0 - self.p4) / (1.0 - am)

    # ---- DPSI (DPSI 32-84); PSI must have been called at the same ALPHA
    def dpsi(self, alpha):
        nt, am = self.nt, ALFMAX[self.nt]
        ext = (1.0 - self.p4) / (1.0 - am)                                                     # DPSI 52
        if nt == 2:
            if alpha <= 0.0: return 1.0e-30
            if alpha > am: return ext
            if alpha < 0.0001: return 1.0e-30 if alpha <= 1.0e-30 else 1.666667 * (alpha * self.p7) ** 0.6666667
            return self.CATH * (self.p6 * alpha / self.AAA + 1.666667)                         # DPSI 50
        if nt == 10:
            if alpha == 0.0: return 1.0e-30
            if self.AA > self.g3:
                if self.repaired: return (self.psi(alpha + 0.0005) - self.psi(alpha - 0.0005)) / 0.001
                return (self.psi(alpha + 0.0005) - self.psi(alpha - 0.0005)) / 0.01            # DPSI 67
            if self.ALF < 0.0001: return self.p6 * 1.666667 * (self.ALF * self.p7) ** 0.6666667 * self.afull / self.g3
            return self.CATH * (-1.333333 * self.R * self.ALF / self.AAA + 1.666667) * self.afull / self.g3   # DPSI 63X
        if nt == 11:
            if alpha == 0.0: return 1.0e-30
            if not self.AA > self.AB: return self.p7 * 1.333333 * alpha ** 0.3333333           # DPSI 72
            if alpha > am: return ext
            return self.CATH * (-0.6666667 * alpha / self.AAA * (2.0 * self.g1 - self.g3) + 1.666667)   # DPSI 75
        if nt == 12:
            if alpha == 0.0: return 1.0e-30
            if not self.AA > self.p6:
                d = (QN1[self.I] - QN1[self.I - 1]) / 0.02 * self.p7                           # DPSI 80
                return d * self.afull / (PI_CARD * self.g3 * self.g3) if self.repaired else d
            if alpha > am: return ext
            if self.repaired: return self.CATH * (1.666667 - 1.333333 * self.afull * alpha / self.g2 / self.D2)
            return self.CATH * (1.666667 - 1.333333 * self.afull / self.g2 / self.D2)          # DPSI 83

    # ---- NEWTON (NEWT 31-55).  Returns (alpha, ps, kflag, passes through NEWT 36)
    def newton(self, alpha, c11, c2, epsil=0.0001):
        help_, ichk, i, n = 0.0, 0, 0, 0
        while True:
            i += 1; n += 1
            ps = self.psi(alpha)                                                               # NEWT 36
            den = self.dpsi(alpha) + c11
            d = (ps + c11 * alpha + c2) / den if den != 0.0 else math.inf                      # NEWT 37
            restart = False
            if abs(d) <= epsil:                                                                # NEWT 38
                if 0.0 <= alpha <= 1.0: return alpha, ps, 1, n                                 # NEWT 54
                restart = True
            else:
                alpha = alpha - d                                                              # NEWT 39
                if alpha < 0.0 or alpha > 1.0 or ichk == 1 or alpha != alpha: restart = True   # NEWT 40
                elif i <= 20: continue                                                         # NEWT 41
                else: alpha = alpha + d / 2.0; ichk = 1; continue                              # NEWT 42-44
            if restart:
                alpha = help_; help_ = help_ + 0.05; i = 0; ichk = 0                           # NEWT 46-49
                if help_ <= 1.05: continue                                                     # NEWT 50
                return alpha, ps, 2, n                                                         # NEWT 52
