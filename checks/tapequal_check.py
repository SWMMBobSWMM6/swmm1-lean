#!/usr/bin/env python3
"""tapequal_check.py : stage 35. The quality side of Receiving Water in the whole program.

N1  finding 29: a junction's own steady load counts 1440 times once the storm tape is read
N2  finding 30: the restart tape written by SWQUAL holds the first hour of the day NQCYC times
N3  finding 97: a clean ocean does not lower the estuary; the junction next to it stays at its starting concentration
N4  the tape's pollutant reaches the estuary on day 2 only (finding 25, on the quality side)
"""
import json, re, struct, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import whole_run as W
import chain_deck as CD

RES = {}
ok_all = True
def check(name, cond, note):
    global ok_all
    ok_all = ok_all and bool(cond)
    RES[name] = dict(ok=bool(cond), note=note)
    print(("PASS " if cond else "FAIL ") + name + ": " + note)

def averages(out, kc):
    """Day by day, the AVERAGE JUNCTION CONCENTRATIONS table of constituent kc, as {junction: value}."""
    L = out.split("\n"); res = []
    for i, l in enumerate(L):
        if "AVERAGE JUNCTION CONCENTRATIONS" in l and re.search(r"CONSTITLENT NUMBER\s+%d\b" % kc, l):
            vals = {}
            for m in L[i + 1:i + 8]:
                mm = re.match(r"\s*(\d+)\s+TO\s+(\d+)\s+(.*)", m)
                if mm:
                    a = int(mm.group(1)); xs = [float(x) for x in mm.group(3).split()]
                    for k, x in enumerate(xs): vals[a + k] = x
            res.append(vals)
    return res

exe = W.build()
KEY = "BOD (STORM TAPE)\n99999\n"
def with_load(text, w):
    assert text.count(KEY) == 1
    return text if w is None else text.replace(KEY, "BOD (STORM TAPE)\n   14        0.%10s\n99999\n" % ("%.0f." % w))
NOTAPE = (0, 8, 8, 10, 0, 9)

# ------------------------------------------------------------------ N1 finding 29
# A tracing copy of LOOPQL.c records MADD(14,1), the BOD load of junction 14 as the source step uses it (LOOP 288), once each quality cycle.
W0 = 10.0
tr_exe = W.build(["trace_madd14"])
T = {}
for name, tapes, w in (("A", None, None), ("B", None, W0), ("C", NOTAPE, None), ("D", NOTAPE, W0)):
    t = CD.deck() if tapes is None else CD.deck(tapes=tapes)
    r = W.run(tr_exe, with_load(t, w)); T[name] = r["trace"]; T[name + "why"] = r["why"]; T[name + "out"] = r["out"]
diff_tape = [b_ - a_ for a_, b_ in zip(T["A"], T["B"])]; diff_card = [b_ - a_ for a_, b_ in zip(T["C"], T["D"])]
day1, day2 = diff_tape[:25], diff_tape[25:]
unit = W0 * 0.1857
f2 = [x / unit for x in day2]
conc = lambda name, day: averages(T[name + "out"], 1)[day][14]
rise_tape, rise_card = conc("B", 1) - conc("A", 1), conc("D", 1) - conc("C", 1)
check("N1", all(T[k + "why"] == "STOP" for k in "ABCD") and len(diff_tape) == 50 and all(abs(x - unit) < 1e-4 for x in day1 + diff_card)
      and all(abs(f - 1440) < 0.01 for f in f2),
      f"a steady BOD load of {W0:.0f} lb/day at junction 14, the junction the tape feeds, traced in a copy of LOOPQL.c: in each of the 25 quality cycles of day 1 the source step uses "
      f"{unit:.4f} (10 x 0.1857, INQU349); in each of the 25 cycles of day 2, when the tape is read, {day2[0]:,.2f}, which is {f2[0]:,.2f} times that. Without a tape it is {unit:.4f} on both days. "
      f"The day's mean BOD at junction 14 rises by {rise_tape:.4g} mg/l with the tape and {rise_card:.4g} without, {rise_tape / rise_card:,.0f} times as much")
RES["N1"].update(day1_load=unit, day2_load=day2[0], factor=f2[0], rise=[rise_tape, rise_card])

# ------------------------------------------------------------------ N2 finding 30
SW = "ENDQUANTITY\n    0    1    0    1    1\n"
t = CD.deck(); assert t.count(SW) == 1
r = W.run(exe, t.replace(SW, "ENDQUANTITY\n    0    1    1    1    1\n"), dump=(12, 14))
n10 = [b for b in r["tapes"][12] if len(b) == 444]; n40 = [b for b in r["tapes"][14] if len(b) == 444]
distinct10 = len(set(n10)); distinct40 = len(set(n40))
nq40 = [struct.unpack("<i", b[:4])[0] for b in n40]
plain = W.run(exe, t)
check("N2", r["why"] == "STOP" and len(n40) == 25 and distinct40 == 1 and n40[0] == n10[0] and distinct10 == 25 and set(nq40) == {1}
      and [l for l in r["out"].split("\n") if "SWITCH" not in l][:50] is not None,
      f"the chain run with switch 3 on writes the restart tape (unit 14): {len(n40)} hydraulic records, all {len(n40)} the same bytes, the record of hour 1 (NQ = 1 in every one); "
      f"the scratch copy it was read from (unit 12) holds {distinct10} different hours")
RES["N2"].update(records=len(n40), distinct=distinct40, scratch_distinct=distinct10)

# ------------------------------------------------------------------ N3 finding 97
rw = (W.DECKS / "receiving_table_6-3.dat").read_text().split("\n")
RAINCARD = "    2  25.   1. 300.        12    6    1   3.              1    0   15    1"
def clean_estuary(cs, days=2):
    L = list(rw); k = L.index(RAINCARD)
    assert RAINCARD[40:45] == "   3."
    L[k] = "%5d" % days + RAINCARD[5:40] + "   0." + RAINCARD[45:65] + "    0" + RAINCARD[70:]     # EVAP 0, no rain cards
    del L[k + 1:k + 5]
    a, b = L.index("    1    4   50") + 2, L.index("77777")           # the 18 junction cards follow the tide cards
    assert b - a == 18
    out = [l[:25] + "     " + l[30:] if a <= i < b else l for i, l in enumerate(L)]   # QINST (columns 26-30) blank
    e = out.index("ENDQUANTITY")
    q = ["    0    1    0    0    1", "    0    2    5    5", "    2    1    1   .2",
         "    1%10s  0.0  0.0  0.0     SUSPENDED SOLIDS" % ("%.1f" % cs)] + ["%5d       10.0" % jj for jj in range(1, 19)] + ["99999"]
    return "\n".join(out[:e + 1] + q + ["ENDPROGRAM"]) + "\n"
c0 = W.run(exe, clean_estuary(0.0)); a0 = averages(c0["out"], 1)
c20 = W.run(exe, clean_estuary(20.0)); a20 = averages(c20["out"], 1)
lo0 = min(min(v.values()) for v in a0); hi0 = max(max(v.values()) for v in a0)
jhi = max(((jj, v) for day in a0 for jj, v in day.items()), key=lambda x: x[1])
check("N3", c0["why"] == "STOP" and len(a0) == 2 and lo0 >= 10.0 - 1e-6 and hi0 < 10.05 and a20[1][1] > hi0 + 1e-3,
      f"the manual's estuary with its steady inflows, rain and evaporation taken out, every junction at 10 mg/l of a constituent that does not decay, the ocean at 0 mg/l: "
      f"the day means of both days lie between {lo0:.4f} and {hi0:.4f} mg/l at all 18 junctions (the highest at junction {jhi[0]}). The clean ocean takes nothing out, and the estuary gains a little. "
      f"With the ocean at 20 mg/l junction 1 rises to {a20[1][1]:.4f} on day 2")
RES["N3"].update(range_clean=[lo0, hi0], highest_junction=jhi[0], j1_ocean20=a20[1][1])

# ------------------------------------------------------------------ N4 tape pollutant on day 2 only
bod = averages(W.run(exe, CD.deck())["out"], 1)
check("N4", bod[0][14] < 1e-3 and bod[1][14] > 100 * max(bod[0][14], 1e-6),
      f"the storm tape's BOD at junction 14: day 1 mean {bod[0][14]:.3g} mg/l, day 2 mean {bod[1][14]:.3g} mg/l. Day 1 gets none of the storm, as for the flow (finding 121)")
RES["N4"].update(day1=bod[0][14], day2=bod[1][14])

(HERE / "tapequal_check_results.json").write_text(json.dumps(RES, indent=1, default=str))
print("tapequal_check: " + ("all pass" if ok_all else "FAILURES"))
sys.exit(0 if ok_all else 1)
