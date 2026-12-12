"""plugs_check.py : stage 16.  Runs checks/plugs_port.py (PLUGS in exact rational arithmetic,
not the engine) on three level-pool basins, with STOR as STRAGE passes it (end of step) and
with the storage at the start of the step, and counts how much of each plug is released."""
import json, pathlib, sys
from fractions import Fraction as Fr
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import plugs_port as P
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
rise = [4, 9, 15, 22, 30, 26, 21, 17, 13, 10, 8, 6, 5, 4, 3, 2, 2, 1, 1, 1]
storms = {"tails off to 1 cfs": [Fr(x) for x in rise + [1] * 40], "stops (no-inflow branch, PLUG167-187)": [Fr(x) for x in rise + [0] * 40]}
rows = []
for storm, k in [(st, k) for st in storms for k in (600, 1500, 6000)]:    # k: storage = k seconds of outflow
    qin = storms[storm]
    row = dict(k=k, storm=storm)
    for where in ("start", "end"):
        r = P.basin(qin, Fr(300), Fr(k), where)
        done = sorted(r["tot"])[:-1]                      # every plug that has left; the last one touched is still partly inside
        t = [r["tot"][j] for j in done]
        vin = sum(r["volin"][j] for j in done); vout = sum(r["tot"][j] * r["volin"][j] for j in done)
        conc = [Fr(300) if j <= 5 else Fr(60) for j in done]             # a first flush, mg/l
        m_in = sum(c * r["volin"][j] for c, j in zip(conc, done)); m_out = sum(c * r["tot"][j] * r["volin"][j] for c, j in zip(conc, done))
        row[where] = dict(plugs=len(done), exact_ones=sum(1 for x in t if x == 1), min=float(min(t)), max=float(max(t)),
                          water_ratio=float(vout / vin), flush_ratio=float(m_out / m_in), gap=float(r["worst_composition_gap"]), stops=r["stops"])
    rows.append(row)
rec("S1 with the storage at the start of the step every plug releases exactly itself",
    all(r["start"]["exact_ones"] == r["start"]["plugs"] and r["start"]["gap"] == 0 for r in rows), rows=[dict(k=r["k"], storm=r["storm"], **r["start"]) for r in rows],
    note="%d plugs, two storms on three basins, exact arithmetic" % sum(r["start"]["plugs"] for r in rows))
rec("S2 with the storage STRAGE passes, plugs release more or less than themselves",
    all(r["end"]["exact_ones"] < r["end"]["plugs"] and r["end"]["min"] < 0.9 and r["end"]["max"] > 1.02 for r in rows), rows=[dict(k=r["k"], storm=r["storm"], **r["end"]) for r in rows],
    note="; ".join("k=%d: %.0f%% to %.0f%%, first-flush mass released %.1f%%" % (r["k"], 100 * r["end"]["min"], 100 * r["end"]["max"], 100 * r["end"]["flush_ratio"]) for r in rows))
v = Fr(600); volin = {1: v, 2: v, 3: v}; volout = {1: v, 2: v, 3: v}
try:
    P.plugs(3, volin, volout, 2 * v, 1); stopped = False
except P.Stop:
    stopped = True
rec("S3 steady flow through a basin holding two whole plugs stops the run", stopped, note="STOP 1400 at the second plug back")
(H / "plugs_results.json").write_text(json.dumps(R, indent=1))
print("plug checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
