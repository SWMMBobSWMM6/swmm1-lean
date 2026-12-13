"""plugs_port.py : subroutine PLUGS (PLUG 21-192) in exact rational arithmetic, statement for
statement, with the part of STRAGE that feeds it (STRA 165-204) and a level-pool basin routed
as SROUTE does.  It is NOT the engine.  It exists to ask one question: which storage does
PLUGS need in STOR, the value at the start of the time step or the value at the end?
STRAGE calls PLUGS after SROUTE has moved STOR to the end of the step (SROU 50, STRA139-184)."""
from fractions import Fraction as Fr

class Stop(Exception): pass

def plugs(kdt, volin, volout, stor, lprev):
    """Returns (jp, lp, frac{}, lprev, label).  volin/volout are 1-based dicts."""
    frac = {}; label = 0
    lp = kdt; jp = lprev; vikk = volin[kdt]; vokk = volout[kdt]
    summ = Fr(0)
    while True:                                                    # 1000
        summ += volin[lp]                                          # PLUG 29
        back = summ + vokk - vikk - stor                           # PLUG 30-31
        if back > vokk: back = vokk                                # PLUG 32-34
        if back < 0:                                               # PLUG 35-37
            lp -= 1
            if lp - 1 < 0: return jp, lp, frac, lprev, 5000
            continue
        if back == 0: raise Stop("A PART-PLUG = 0")                # PLUG 39-41
        break
    def mid(nn, m): return sum((volin[l] for l in range(nn, m + 1)), Fr(0))
    def fill(nn, m):
        for l in range(nn, m + 1): frac[l] = Fr(1)
    def L2300(): frac[lp] = back / volin[lp]; return lp            # PLUG 68-71 (also 126-128)
    if vikk <= 0:                                                  # 2000 -> 4000
        if lp == jp: frac[lp] = back / volin[lp]; return jp, lp, frac, lp, label        # 4100
        nn = jp + 1
        if nn == lp:                                               # 4200
            frac[jp] = (vokk - back) / volin[jp]; return jp, lp, frac, L2300(), label
        m = lp - 1; sout = mid(nn, m) + summ - stor                # PLUG170-174
        frac[jp] = (vokk - sout) / volin[jp]; fill(nn, m)          # 2400, 2100
        return jp, lp, frac, L2300(), label
    special = (lp == kdt)                                          # PLUG 44: label 3000 block
    if lp == 1:                                                    # 2500 / 3700
        if special: frac[lp] = back / vikk; return jp, lp, frac, lp, label
        return jp, lp, frac, L2300(), label
    if jp > 1:                                                     # 2800 / 3800
        if lp == jp: frac[lp] = back / volin[lp]; return jp, lp, frac, lp, label        # 4100
        nn = jp + 1
        if nn == lp:                                               # 2700 / 3600
            frac[jp] = (vokk - back) / volin[jp]; return jp, lp, frac, L2300(), label
        m = lp - 1; sout = mid(nn, m) + back
        frac[jp] = (vokk - sout) / volin[jp]; fill(nn, m)          # 2400/2100 or PLUG160-162
        return jp, lp, frac, L2300(), label
    nn = jp + 1
    if nn == lp:                                                   # 2600 / 3500
        sout = back + volin[jp]
        frac[jp] = Fr(1) if sout < vokk else (vokk - back) / volin[jp]
        return jp, lp, frac, L2300(), label
    m = lp - 1; sout = mid(nn, m) + back; stot = sout + volin[jp]  # PLUG 53-60 / 111-118
    frac[jp] = Fr(1) if stot < vokk else (vokk - sout) / volin[jp]
    fill(nn, m)
    return jp, lp, frac, L2300(), label

def basin(qin, dt, k, stor_at="end", vol="trapezoid"):
    """Level pool S = k*O routed as SROUTE does; STRA165-204 with IPOL = 1.
    stor_at = 'end' passes PLUGS the storage SROUTE leaves in STOR (the cards);
    'start' passes the storage at the start of the step.
    vol = 'trapezoid' books the trapezoid volumes the routing used (what the pumped branch books,
    and what STRA177-178 would book if QINSTL, QOUSTL still held the last step's rates);
    'after_call' books what the cards book for a gravity outlet: SROU 56-57 (TSRO 81-82) have
    already put this step's rates in QINSTL, QOUSTL, so STRA177-178 (TSTO198-199) give rate*DT.
    Returns per-plug totals of FRAC."""
    volin, volout, tot = {}, {}, {}
    storl, qinl, qoul, lprev = Fr(0), Fr(0), Fr(0), 1
    out_ok, worst, stops, over1 = True, Fr(0), 0, 0
    for kdt in range(1, len(qin) + 1):
        q = qin[kdt - 1]
        term = (qinl + q) * dt / 2 - (qoul * dt / 2 - storl)       # SROU 33
        qou = term / (dt / 2 + k); stor = term - qou * dt / 2       # exact table: O*DT/2 + S = TERM
        if vol == "after_call" and kdt > 1:
            volin[kdt] = (q + q) * dt / 2                                        # STRA177 after SROU 56
            volout[kdt] = (qou + qou) * dt / 2                                   # STRA178 after SROU 57
        else:
            volin[kdt] = (q + qinl) * dt / 2 if kdt > 1 else q * dt / 2          # STRA166, 177
            volout[kdt] = (qou + qoul) * dt / 2                                  # STRA167, 178
        if volout[kdt] > 0 and volin[kdt] >= 0:                                  # STRA182
            try:
                jp, lp, frac, lprev, label = plugs(kdt, volin, volout, stor if stor_at == "end" else storl, lprev)
                if label != 5000:
                    for kp in range(jp, lp + 1):                                 # STRA201
                        if kp in frac and kp >= 1:
                            tot[kp] = tot.get(kp, Fr(0)) + frac[kp]
                            if frac[kp] > 1 or frac[kp] < 0: over1 += 1
                    comp = sum((frac.get(kp, Fr(0)) * volin[kp] for kp in range(max(jp, 1), lp + 1)), Fr(0))
                    worst = max(worst, abs(comp - volout[kdt]))
            except Stop:
                stops += 1
        qinl, qoul, storl = q, qou, stor
    return dict(tot=tot, volin=volin, volout=volout, worst_composition_gap=worst, stops=stops,
                fractions_outside_0_1=over1, stor_end=storl)

if __name__ == "__main__":
    qin = [Fr(x) for x in [4, 9, 15, 22, 30, 26, 21, 17, 13, 10, 8, 6, 5, 4, 3, 2, 2, 1, 1, 1] + [1] * 40]
    for where in ("end", "start"):
        r = basin(qin, Fr(300), Fr(1500), where)
        done = sorted(r["tot"])[:-1]
        bad = [(k, float(r["tot"][k])) for k in done if r["tot"][k] != 1]
        print("STOR at", where, "of step | plugs fully out:", len(done), "| with total fraction != 1:", len(bad),
              "| fractions outside [0,1]:", r["fractions_outside_0_1"], "| worst gap between outflow and its plugs: %.3f cu ft" % float(r["worst_composition_gap"]),
              "| STOPs:", r["stops"], "| first bad:", bad[:4])
