"""storage_dt_check.py : stage 17.  SROUTE (SROU 17-58), INTERP and the orifice table of STRDAT
(STRD 312-319) in exact rational arithmetic, not the engine.  STRAGE turns DT from minutes into
seconds (STRA 16) and then calls SROUTE, which multiplies DT by 60 again (SROU 17).  The table
was built by STRDAT with DT in seconds (STRD 31).  This script routes one storm through one
orifice basin with the cards as printed and with a single conversion."""
import json, pathlib, sys
from fractions import Fraction as Fr
H = pathlib.Path(__file__).resolve().parent
class Stop(Exception): pass

def interp(x, y, xe):                                         # INTE 8-33
    if xe < x[0]: raise Stop("XE below the curve (K = -10)")
    for j in range(1, len(x)):
        if xe < x[j]: return y[j - 1] + (y[j] - y[j - 1]) * (xe - x[j - 1]) / (x[j] - x[j - 1])
        if xe == x[j]: return y[j]
    raise Stop("XE above the curve (K = 10)")

def route(qin, dt_min, depths, stors, qouts, double=True):
    dt_s = dt_min * 60                                        # STRA 16, STRD 31
    d = dt_s / 2                                              # STRD312
    ao2 = [q * d for q in qouts]; aterm = [q * d + s for q, s in zip(qouts, stors)]      # STRD318-319
    dt_sroute = dt_s * 60 if double else dt_s                 # SROU 17
    dt2 = dt_sroute / 2                                       # SROU 31
    qinl, qoul, storl = Fr(0), Fr(0), Fr(0)
    rows, resets = [], 0
    for kdt, q in enumerate(qin, 1):
        term = (qinl + q) * dt2 - (qoul * dt2 - storl)        # SROU 33
        if term < 0: term = Fr(0); resets += 1                # SROU 35-38
        try: o2 = interp(aterm, ao2, term)                    # SROU 47
        except Stop as e: return rows, resets, "step %d: %s" % (kdt, e)
        stor = term - o2; qou = o2 / dt2                      # SROU 50-51
        volin = Fr(1, 2) * (q + qinl) * dt_s if kdt > 1 else Fr(1, 2) * q * dt_s        # STRA166, 177
        volout = Fr(1, 2) * (qou + qoul) * dt_s                                           # STRA167, 178
        rated = interp(stors, qouts, stor)                    # the rating curve at the stored volume
        rows.append(dict(kdt=kdt, qin=q, qout=qou, stor=stor, dstor=stor - storl, volin=volin, volout=volout, rated=rated,
                         depth=interp(stors, depths, stor)))
        qinl, qoul, storl = q, qou, stor
    return rows, resets, None

if __name__ == "__main__":
    R, ok_all = {}, True
    def rec(name, ok, **kw):
        global ok_all
        R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
    depths = [Fr(i) for i in range(11)]                       # 0 to 10 ft
    stors = [Fr(20000) * z for z in depths]                   # 20,000 sq ft of plan area
    qouts = [Fr(round(4.0 * float(z) ** 0.5 * 1000), 1000) for z in depths]   # an orifice: 4*sqrt(depth) cfs, 12.65 cfs at 10 ft
    qin = [Fr(x) for x in [1, 3, 6, 10, 14, 12, 10, 8, 6, 5, 4, 3, 2, 2, 1, 1] + [1] * 44]
    one, r1, stop1 = route(qin, Fr(5), depths, stors, qouts, double=False)
    two, r2, stop2 = route(qin, Fr(5), depths, stors, qouts, double=True)
    rec("T1 one conversion: the storage moves by inflow volume minus outflow volume, and the outflow is the rated one",
        stop1 is None and all(r["dstor"] == r["volin"] - r["volout"] for r in one[1:]) and all(r["qout"] == r["rated"] for r in one),
        note="%d steps, peak depth %.2f ft, peak outflow %.2f cfs" % (len(one), max(float(r["depth"]) for r in one), max(float(r["qout"]) for r in one)))
    rec("T2 as printed: the storage moves by 60 times that", all(r["dstor"] == 60 * (r["volin"] - r["volout"]) for r in two[1:]) and len(two) > 2,
        note="exact on all %d steps completed" % len(two))
    rec("T3 as printed: the outflow passed on is one sixtieth of the rated outflow", all(r["qout"] * 60 == r["rated"] for r in two) and len(two) > 2,
        note="step %d: rated %.2f cfs at %.2f ft, passed on %.3f cfs" % (two[-1]["kdt"], float(two[-1]["rated"]), float(two[-1]["depth"]), float(two[-1]["qout"])))
    rec("T4 as printed: the basin runs off the top of its table", stop2 is not None and "above" in stop2,
        note="%s, after %.0f cu ft had entered a basin holding %.0f" % (stop2, float(sum(r["volin"] for r in two)), float(stors[-1])))
    R["series"] = dict(one=[[r["kdt"], float(r["qin"]), float(r["qout"]), float(r["depth"])] for r in one[:20]],
                       two=[[r["kdt"], float(r["qin"]), float(r["qout"]), float(r["depth"])] for r in two])
    R["summary"] = dict(peak_depth_one=max(float(r["depth"]) for r in one), peak_out_one=max(float(r["qout"]) for r in one),
                        stop_two=stop2, steps_two=len(two), entered_two=float(sum(r["volin"] for r in two)), capacity=float(stors[-1]),
                        last_depth_two=float(two[-1]["depth"]), last_out_two=float(two[-1]["qout"]), last_rated_two=float(two[-1]["rated"]))
    (H / "storage_dt_results.json").write_text(json.dumps(R, indent=1))
    print("storage time-step checks:", "all pass" if ok_all else "FAILED")
    sys.exit(0 if ok_all else 1)
