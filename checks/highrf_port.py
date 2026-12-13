"""highrf_port.py : subroutine HIGHRF (HIGH 23-124) in double precision, card by card, with the design cards
TRTD431-439 and the time-step card TRCH112.  Written for checks/highrf_check.py.  It is not the engine;
highrf_check.py compares it step by step with the compiled C translation.

Switches (all False = the cards as printed):
  c695    HIGH 65 divides by 695.0 like the six other cards
  use_dt  HIGH 65, 76, 81, 92 and 105 take DT/1440 in place of 10.0/1440"""
BIG = 1e12

def design(qdesyn, oprama, ichemh=0):
    """TRTD431-439 (and TRTD467-468): NUNITH, UAREAH, SREFFH, BREFFH as fractions"""
    sreffh = (0.80 + 0.15 * ichemh); breffh = (0.50 + 0.30 * ichemh)
    n = 4; qu = qdesyn / n
    if qu > 62.0: n = int(qdesyn / 62.0 + 1.0)
    if n != (n // 2) * 2: n += 1
    return n, qdesyn * 449.0 / n / oprama, sreffh, breffh

class Filter:
    def __init__(self, n, ua, opm, hm, sqm, se, be, dt, c695=False, use_dt=False):
        self.n, self.ua, self.opm, self.hm, self.sqm, self.se, self.be, self.dt = n, ua, opm, hm, sqm, se, be, dt
        self.hrfd = 10.0 / dt                                   # TRCH112
        self.k695 = 695.0 if c695 else 659.0
        self.ten = dt if use_dt else 10.0
        self.kdt = 0
    def step(self, qqin, scin, bcin):
        s = self; n, ua, dt = s.n, s.ua, s.dt; s.kdt += 1; near = 0.0
        if s.kdt == 1:                                          # HIGH 23-27
            s.label = 4310; s.ndtbw = int(s.hrfd * n - 1.0); s.sbod = 0.0; s.S = 0.0
        s.state = s.label; ds = ds1 = dbod = 0.0
        if s.label == 4310:
            factor = min(s.S * 20.0 / s.sqm, 1.0)                                   # HIGH 32-33
            s.sreff = 0.5 * s.se * (1.0 + factor); s.breff = 0.5 * s.be * (1.0 + factor)
            scou = scin * (1.0 - s.sreff); bcou = bcin * (1.0 - s.breff); qqou = qqin
            s.opra = 449.0 * qqin / (n * ua)                                        # HIGH 40
            ds = scin * s.sreff * (s.opra / 695.0) * 8.35 * (dt / 1440.0); s.S += ds  # HIGH 41-42
            h = ((s.opra / s.opm) ** 1.18) * 0.40 * s.hm + (s.opra / s.opm) * (s.S / s.sqm) * 0.60 * s.hm
            h1 = s.hm * 0.90 * (n - 1) / n; near = abs(h - h1)
            if h >= h1: s.label = 4320                                              # HIGH 48
            qqrm = 0.0; bcrm = BIG; scrm = BIG
        elif s.label in (4320, 4330):
            if s.label == 4320:
                s.kdtbw = 0; s.label = 4330; s.S1 = 0.0
                s.opra = 449.0 * qqin / (ua * (n - 1))                              # HIGH 57
                ds = scin * s.sreff * (s.opra / 695.0) * 8.35 * (dt / 1440.0); s.S += ds
                scou = scin * (1.0 - s.sreff); bcou = bcin * (1.0 - s.breff)
            else:
                s.kdtbw += 1
                if s.kdtbw >= s.ndtbw: s.label = 4340                               # HIGH 71
                sreff2 = (0.5 + n - 1.0) * s.sreff / n; breff2 = (0.5 + n - 1.0) * s.breff / n
                scou = scin * (1.0 - sreff2); bcou = bcin * (1.0 - breff2)
                ds = scin * s.sreff * (s.opra / 695.0) * 8.35 * (s.ten / 1440.0); s.S += ds          # HIGH 76-77
                factr1 = min(s.S1 * 20.0 / s.sqm, 1.0)
                s.sreff1 = 0.5 * s.sreff * (1.0 + factr1)                           # HIGH 80
                ds1 = scin * s.sreff1 * (s.opra / 695.0) * 8.35 * (s.ten / 1440.0); s.S1 += ds1      # HIGH 81-82
            qqrm = (ua * 15.0) / 449.0; qqou = qqin - qqrm                          # HIGH 62-63
            scrm = ua * s.S * 1440.0 / (10.0 * qqrm * 0.646 * 8.35)
            dbod = bcin * s.breff * (s.opra / s.k695) * 8.35 * (s.ten / 1440.0); s.sbod += dbod      # HIGH 65-66
            bcrm = ua * s.sbod * 1440.0 / (10.0 * qqrm * 0.646 * 8.35)
        elif s.label == 4340:
            s.label = 4350
            sreff2 = (0.5 + n - 1.0) * s.sreff / n; breff2 = (0.5 + n - 1.0) * s.breff / n
            scou = scin * (1.0 - sreff2); bcou = bcin * (1.0 - breff2); qqrm = 0.0; qqou = qqin
            ds1 = scin * s.sreff1 * (s.opra / 695.0) * 8.35 * (s.ten / 1440.0); s.S1 += ds1          # HIGH 92-93
            scrm = BIG; bcrm = BIG
        else:                                                                       # 4350
            s.sreff = 0.5 * s.se * 2.0; s.breff = 0.5 * s.be * 2.0
            scou = scin * (1.0 - s.sreff); bcou = bcin * (1.0 - s.breff); qqou = qqin
            s.opra = 449.0 * qqin / (n * ua)
            ds1 = scin * s.sreff1 * (s.opra / 695.0) * 8.35 * (s.ten / 1440.0); s.S1 += ds1          # HIGH105-106
            qqrm = 0.0; scrm = BIG; bcrm = BIG
            h = ((s.opra / s.opm) ** 1.18) * 0.40 * s.hm + (s.opra / s.opm) * (s.S1 / s.sqm) * 0.60 * s.hm
            near = abs(h - s.hm)
            if h >= s.hm:                                                           # HIGH113-116
                s.sbod = 0.0; s.S = s.S1; s.label = 4320
        bdin = qqin * bcin * 0.646 * 8.35 * dt / 1440.0; ssin = qqin * scin * 0.646 * 8.35 * dt / 1440.0; wain = qqin * dt * 60.0
        bdou = qqou * bcou * 0.646 * 8.35 * dt / 1440.0; ssou = qqou * scou * 0.646 * 8.35 * dt / 1440.0   # HIGH119-120
        warm = qqrm * dt * 60.0
        return dict(state=s.state, qqou=qqou, scou=scou, bcou=bcou, qqrm=qqrm, scrm=scrm, bcrm=bcrm, bdou=bdou, ssou=ssou,
                    bdrm=bdin - bdou, ssrm=ssin - ssou, warm=warm, waou=wain - warm, ds=ds, ds1=ds1, dbod=dbod, S=s.S, S1=getattr(s, "S1", 0.0),
                    sbod=s.sbod, opra=s.opra, near=near / s.hm, bdin=bdin, ssin=ssin, sreff=s.sreff, sreff1=getattr(s, "sreff1", None))
