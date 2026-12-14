#!/usr/bin/env python3
"""count_check.py : stage 34. How often the cards behind earlier findings act on the 1971 decks.

Counting copies of nine C files (whole_run.COUNTERS) add one statement each, rt_count[k]++, at the card they
count; checks/rt/rt.c prints the counts when the run ends. Nothing else in the files changes.

P1  the counting build prints the same report, byte for byte, as the program as listed, on seven decks
P2  ROUTE (finding 13): which of its exits the 1971 decks take, and how often
P3  the two exits that set the flow: the cu ft by which the cards' own continuity is out, against the rain
P4  QUAL's clip (finding 16): negative concentrations set to zero
P5  surcharge (finding 33): conduit steps that surcharge, and whether the capacity granted ever exceeds the flow
P6  FINDA (finding 63): the table search runs out on a 1971 deck
P7  bar racks (finding 43): negative solids on the Kingman plant, reached with the TRCHEK copy of stage 32
P8  cards that never acted on these decks
"""
import json, re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import whole_run as W

RES = {}
ok_all = True
def check(name, cond, note):
    global ok_all
    ok_all = ok_all and bool(cond)
    RES[name] = dict(ok=bool(cond), note=note)
    print(("PASS " if cond else "FAIL ") + name + ": " + note)

DECKS = [("baker_street_rect", "Baker Street"), ("baker_street_egg", "Baker Street, egg trunk"), ("wingohocking_jul", "Wingohocking, July"),
         ("wingohocking_aug", "Wingohocking, August"), ("kingman", "Kingman Lake"), ("kingman_storage", "Kingman Lake, basin and plant"), ("cincinnati", "Cincinnati")]
exe = W.build(W.COUNTERS)
plain = W.build()
R, same = {}, 0
for d, _ in DECKS:
    r = W.run(exe, W.DECKS / (d + ".dat")); b = W.run(plain, W.DECKS / (d + ".dat"))
    R[d] = r
    if r["out"] == b["out"] and r["rc"] == b["rc"]: same += 1
c = lambda d, k: R[d]["counts"].get(k, (0, 0.0))
def rain(d):
    m = re.search(r"TOTAL RAINFALL \(CU FT\)\s+([\d.]+)", R[d]["out"]); return float(m.group(1)) if m else None

# ------------------------------------------------------------------ P1
check("P1", same == len(DECKS), f"{same} of {len(DECKS)} decks print the same bytes with the counting copies as with the program as listed")

# ------------------------------------------------------------------ P2
rows = []
for d, name in DECKS:
    rows.append(dict(deck=name, key=d, conduit_steps=c(d, 18)[0], newton=c(d, 15)[0], table=c(d, 17)[0], label50=c(d, 2)[0], table_fail=c(d, 16)[0],
                     first_newton_fail=c(d, 1)[0], undetermined=c(d, 3)[0], to_qfull=c(d, 4)[0], to_zero=c(d, 5)[0], finda_out=c(d, 6)[0]))
msgs = sum(len(re.findall(r"CONTINUITY EQN TRIES|ITERATION FOR DOWNSTREAM FLOW|REASON FOR NON-CONVERGENCE", R[d]["out"])) for d, _ in DECKS)
cards = {d: (W.DECKS / (d + ".dat")).read_text().split("\n") for d, _ in DECKS}
nprint = []
for d, _ in DECKS:
    k = cards[d].index("TRANSPORT"); nprint.append(int(cards[d][k + 3][30:35]))
w, k_, ci = rows[2], rows[4], rows[6]
check("P2", all(r["label50"] == r["to_qfull"] + r["to_zero"] + r["undetermined"] for r in rows) and k_["label50"] == k_["table_fail"] == k_["to_zero"] == 45
      and w["label50"] == 10 and w["table_fail"] == 8 and ci["to_qfull"] == 3 and msgs == 0 and nprint == [0] * 7
      and sum(r["undetermined"] + r["first_newton_fail"] for r in rows) == 0,
      f"Kingman Lake: {k_['label50']} conduit steps of {k_['conduit_steps']:,} leave ROUTE by label 50, all after the table search failed both ways, all with the flow set to zero; "
      f"Wingohocking (July): {w['label50']} ({w['table_fail']} table, {w['label50'] - w['table_fail']} NEWTON), all set to zero; Cincinnati: {ci['label50']}, all sent to label 60. "
      f"The undetermined exit and a failed first NEWTON call never occur. NPRINT is 0 on every deck, so none of this is printed ({msgs} messages)")
RES["P2"]["rows"] = rows

# ------------------------------------------------------------------ P3
vol = []
for d, name in DECKS:
    vol.append(dict(deck=name, made_at_zero_exit=c(d, 5)[1], at_pass_through=c(d, 20)[1], pass_through=c(d, 20)[0], set_full=c(d, 21)[0], rain=rain(d)))
kv, wv, cv = vol[4], vol[2], vol[6]
check("P3", kv["made_at_zero_exit"] > 0 and wv["made_at_zero_exit"] > 0 and cv["pass_through"] == 3 and cv["set_full"] == 0 and cv["at_pass_through"] < 0
      and kv["made_at_zero_exit"] / kv["rain"] < 1e-3,
      f"the zero-flow exit makes water: the cards' own continuity is out by {kv['made_at_zero_exit']:,.0f} cu ft on Kingman Lake and {wv['made_at_zero_exit']:,.0f} on Wingohocking, "
      f"{100 * kv['made_at_zero_exit'] / kv['rain']:.3f} per cent of Kingman Lake's rain. On Cincinnati the three steps at label 60 all have the upstream flow above QFULL and pass it on as it is (ROUT134-135); "
      f"there the continuity is out by {-cv['at_pass_through']:,.0f} cu ft the other way, water lost. The exit that sets QFULL (ROUT125-126) never acts")
RES["P3"]["rows"] = vol

# ------------------------------------------------------------------ P4
q = [(name, c(d, 7)[0], c(d, 19)[0]) for d, name in DECKS]
check("P4", all(n <= tot for _, n, tot in q) and q[4][1] == 602 and q[0][1] == 9 and q[2][1] == 0,
      "concentrations the mixing equation makes negative and QUAL142 sets to zero: " + "; ".join(f"{name} {n} of {tot:,}" for name, n, tot in q if tot))
RES["P4"]["rows"] = q

# ------------------------------------------------------------------ P5
s = [(name, c(d, 8)[0], c(d, 9)[0], c(d, 18)[0]) for d, name in DECKS]
printed = [len(re.findall(r"SURCHARGING", R[d]["out"])) for d, _ in DECKS]
check("P5", all(x[2] == 0 for x in s) and [x[1] for x in s] == printed,
      "conduit steps that surcharge (each printed): " + "; ".join(f"{name} {n}" for name, n, _, _ in s) +
      ". In none is the flow no more than the QFULL then granted: the gap of finding 33 between the capacity tested and the capacity granted does not decide a step on these decks")
RES["P5"]["rows"] = s

# ------------------------------------------------------------------ P6
check("P6", c("cincinnati", 6)[0] == 3 and all(c(d, 6)[0] == 0 for d, _ in DECKS if d != "cincinnati") and c("cincinnati", 4)[0] == 3,
      f"FINDA's table search runs out {c('cincinnati', 6)[0]} times on Cincinnati, the deck on which ROUTE also takes label 60 three times; each time FINDA returns the ALPHA of an earlier call (finding 63). "
      f"It never runs out on the other decks. Stage 23 never reached it")

# ------------------------------------------------------------------ P7
kp = W.run(W.build(W.COUNTERS + ["trchek_common"]), W.DECKS / "kingman_storage.dat")
n11, lb = kp["counts"].get(11, (0, 0.0))
check("P7", c("baker_street_rect", 11)[0] == 0 and n11 == 15 and lb > 100 and kp["why"] == "STOP 902",
      f"Baker Street's bar racks never remove more solids than arrive. The Kingman plant, run with the TRCHEK copy of stage 32 on the storm of 22 July: on {n11} steps the bar racks "
      f"take out more than arrives, {lb:,.0f} lb in all, and the plant passes on negative solids (finding 43)")
RES["P7"].update(steps=n11, pounds=lb)

# ------------------------------------------------------------------ P8
never = {k: W.COUNTS[k] for k in (1, 3, 9, 10, 12, 13, 14) if all(c(d, k)[0] == 0 for d, _ in DECKS)}
check("P8", len(never) == 7,
      "never on these seven decks: " + "; ".join(re.sub(r" \([^)]*\)", "", v) for v in never.values()))
RES["P8"]["never"] = never

(HERE / "count_check_results.json").write_text(json.dumps(RES, indent=1, default=str))
print("count_check: " + ("all pass" if ok_all else "FAILURES"))
sys.exit(0 if ok_all else 1)
