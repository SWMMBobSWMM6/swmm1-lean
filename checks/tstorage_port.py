"""tstorage_port.py : stage 21.  A port of the pumped-outlet cards of TSTORG (TSTO 85-155, with
TINTRP, TSTO203-255 for IPOL = 1 and ROUT243-253) in exact rational arithmetic.  It is my
port of the cards as printed, not the engine.  STRAGE (STRA 68-136) holds the same cards."""
from fractions import Fraction as Fr
import plugs_port as P

class Stop901(Exception): pass          # TSTO302 / TSRO 92 : below the lowest table value
class DivZero(Exception): pass

def tintrp(x, y, xe):
    """TINT 8-31.  Returns (ye, k)."""
    if not xe >= x[0]: return None, -10
    for j in range(1, len(x)):
        if xe < x[j]: return y[j - 1] + (y[j] - y[j - 1]) * (xe - x[j - 1]) / (x[j] - x[j - 1]), 0
        if xe == x[j]: return y[j], 0
    return None, 10

def div(a, b):
    if b == 0: raise DivZero()
    return a / b

def pumped(qin, dt, area, depmax, qpump, dstart, dstop, storo=Fr(0), qouto=Fr(0), conc=None, temporary=True):
    """Returns a dict with one row per step and the run's end state.
    temporary=False leaves out TSTO109-114 (the cards the listing marks temporary)."""
    bdep = [depmax * i / 10 for i in range(11)]; bstor = [area * d for d in bdep]      # TSTR266-275, COTSLO = 0
    qinstl, qoustl, storl = Fr(0), qouto, storo                                         # TSTO 86-88
    depthl, _ = tintrp(bstor, bdep, storo)                                              # TSTO 60-65
    cumin = cumout = Fr(0); dton = Fr(0); lprev = 1; sbod = Fr(0)
    volin, volout, bodin = {}, {}, {}
    rows, end = [], "ran all steps"
    passed = lost = Fr(0)
    for k, q in enumerate(qin, 1):
        note = ""
        volin[k] = Fr(1, 2) * dt * (qinstl + q)                                         # TSTO 96
        volouz = dt * qoustl                                                            # TSTO 97
        storz = storl + volin[k] - volouz                                               # TSTO 98
        depthz, kf = tintrp(bstor, bdep, storz)                                         # TSTO100
        if kf == -10: end = "STOP 901 at step %d (STORZ below the table)" % k; break    # TSTO102
        if kf == 10: end = "flooded at step %d" % k; break                              # TSTO103
        if temporary and q > qpump and qoustl == 0:                                     # TSTO109
            fon = div(q - qpump, q - qinstl)                                            # TSTO112
            dstart = depthz * (1 - fon) + fon * depthl                                  # TSTO113
            dton += fon                                                                 # TSTO114
            note = "NEW DSTART = %.3f FT." % float(dstart)                              # TSTO115
        kind = None
        if qoustl == 0 and depthz > dstart:                                             # TSTO119
            fon = div(depthz - dstart, depthz - depthl); qoust = qpump; kind = "start"  # TSTO129-130
        elif qoustl > 0 and depthz < dstop:                                             # TSTO121
            fon = div(depthl - dstop, depthl - depthz); qoust = Fr(0); kind = "stop"    # TSTO133-134
        else:
            qoust = qoustl; volout[k] = volouz; stor = storz; depth = depthz; fon = None  # TSTO123-126
        if kind:
            if fon < 0: end = "message 692 at step %d (FON = %.3f), unit marked flooded" % (k, float(fon)); break   # TSTO136
            volout[k] = fon * dt * qpump                                                # TSTO137
            stor = storl + volin[k] - volout[k]                                         # TSTO138
            depth, kf = tintrp(bstor, bdep, stor)                                       # TSTO140
            if kf == -10: end = "STOP 901 at step %d (FON = %.3f, VOLOUT = %.0f cu ft, STOR = %.0f cu ft)" % (k, float(fon), float(volout[k]), float(stor)); break
            if kf == 10: end = "flooded at step %d" % k; break
        if depth > depmax: end = "flooded at step %d" % k; break                        # TSTO145
        cumin += volin[k]; cumout += volout[k]                                          # TSTO146-147
        qinstl, qoustl, depthl, storl = q, qoust, depth, stor                           # TSTO148-151
        if qoust > 0: dton += 1                                                         # TSTO154
        bodout = Fr(0)
        if conc is not None:
            bodin[k] = conc[k - 1] * q * dt                                             # ROUT243 (lb with the units left out)
            if volout[k] > 0:                                                           # TSTO204
                jp, lp, frac, lprev, label = P.plugs(k, volin, volout, stor, lprev)     # TSTO206
                if label != 5000:
                    for kp in range(jp, lp + 1):                                        # TSTO223-225
                        if kp >= 1 and kp in frac: bodout += bodin[kp] * frac[kp]
            sbod = sbod - bodout + bodin[k]                                             # TSTO248
            if qoust > 0: passed += bodout / (qoust * dt) * (qoust * dt)                # ROUT252, then conc*flow*DT
            else: lost += bodout                                                        # ROUT248-250
        rows.append(dict(k=k, qin=q, qoust=qoust, volin=volin[k], volout=volout[k], stor=stor, depth=depth,
                         kind=kind or ("run" if qoust > 0 else "off"), fon=fon, note=note, bodout=bodout, dstart=dstart))
    return dict(rows=rows, end=end, cumin=cumin, cumout=cumout, dton=dton, dstart=dstart, sbod=sbod, passed=passed,
                lost=lost, bodin=sum(bodin.values(), Fr(0)), stor=storl)
