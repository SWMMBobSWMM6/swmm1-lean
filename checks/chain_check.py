#!/usr/bin/env python3
"""chain_check.py : stage 33. Blocks joined by tape, in the whole program (67 C files on checks/rt/rt.c).

The deck of checks/chain_deck.py runs Runoff, Transport and Receiving Water in a row: Transport's outfall is
numbered 14, the estuary junction it feeds. The runtime hands back two tapes at the end of a run: unit 10, the
tape Transport wrote, and unit 11, the scratch tape on which SWFLOW writes each hour's mean inflow at every
junction for the quality program.

M1  the three blocks run to ENDPROGRAM; Receiving Water reads the header Transport wrote
M2  the hourly storm inflow at junction 14 is what cards SWFL254-281 make of the tape (a port, hour by hour)
M3  finding 104: after the last record its flow goes on, hour after hour, through twelve days
M4  finding 104: a 13-day run with a tape does not end; 12 days end; 13 days without the tape end
M5  finding 103: a storm that starts at 23:00 gives its first tape flow for all the time since midnight
M6  two clocks: the storm clock and the hour labels start at the storm's hour, the tide at the card's
M7  the rain is timed by the storm clock: from a start at 03:40 the whole storm falls in one step, times DELT
M8  the numbers on the tape are junction numbers: an outfall numbered 60 loses the storm, with no message
M9  finding 76: Storage reads unit 10 and writes unit 11 whatever the Executive card says
"""
import json, re, struct, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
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

NC, NJ = 28, 18
REC = 4 + 4 * (2 * NC + 3 * NJ)
def hourly_inflow(r, j=14):
    """QINBAR(j) of every hourly record of scratch tape 11 (SWFL562-563)."""
    out = []
    for b in r["tapes"].get(11, []):
        if len(b) == REC:
            v = struct.unpack("<%df" % (2 * NC + 3 * NJ), b[4:]); out.append(v[2 * NC + 1::3][j - 1])
    return out
def transport_tape(r):
    """(header, element numbers, [(time, flow of the first element)]) of tape 10 (TRAN267X and the step records)."""
    t = r["tapes"][10]
    ndt, nouts, npoll, dt, tzero, tarea = struct.unpack("<iiifff", t[1][:24])
    els = list(struct.unpack("<%di" % nouts, t[2][:4 * nouts]))
    recs = [struct.unpack("<ff", b[:8]) for b in t[3:]]
    return dict(ndt=ndt, nouts=nouts, npoll=npoll, dt=dt, tzero=tzero, tarea=tarea), els, recs
def port(recs, tzero, delt, nsteps, ttp=0.0):
    """Cards SWFL254-281 for one junction: the storm inflow of each step, from the tape records (time, flow)."""
    f32 = lambda x: struct.unpack("<f", struct.pack("<f", x))[0]
    tt = [recs[0][0], recs[1][0]]; qt = [recs[0][1], recs[1][1]]; i1, i2 = 0, 1; ninrec = 2; time = tzero; out = []
    for _ in range(nsteps):
        time += delt; qin = 0.0; passes = 0
        while time - tt[i2] >= 0:                                   # SWFL258
            qin += qt[i1] * (tt[i2] - ttp); ttp = tt[i2]; i1, i2 = i2, i1       # SWFL259-265
            if ninrec < len(recs): tt[i2], qt[i2] = recs[ninrec]; ninrec += 1   # SWFL267
            else: tt[i2], qt[i2] = 1000000.0, 0.0                               # SWFL274-276
            passes += 1
            if passes > 10000: return out, "no end"
        qin = (qin + qt[i1] * (time - ttp)) / delt; ttp = time                  # SWFL280-281
        out.append(qin)
    return out, "ok"
def hours(steps, n=12): return [sum(steps[i:i + n]) / n for i in range(0, len(steps) - n + 1, n)]
def stage_tables(out):
    L = out.split("\n"); res = []
    for i, l in enumerate(L):
        if "JUNCTION" in l and i + 1 < len(L) and "HEAD(FEET)" in L[i + 1]:
            js = [int(x) for x in re.findall(r"JUNCTION\s+(\d+)", l)]; rows = []
            for m in L[i + 3:i + 40]:
                w = m.split()
                if len(w) == len(js) + 1:
                    try: rows.append([float(x) for x in w])
                    except ValueError: break
                elif rows: break
            res.append((js, rows))
    return res
RAINCARD = "    2  25.   1. 300.        12    6    1   3.              1    0   15    1"
def no_rain(text, days=2):
    """The same deck with no rain cards for the estuary (INRAIN = 0)."""
    L = text.split("\n"); c = CD.I(days) + RAINCARD[5:]; k = L.index(c)
    L[k] = c[:65] + "    0" + c[70:]; del L[k + 1:k + 5]
    return "\n".join(L)

exe = W.build()
exe_ttp = W.build(["swflow_ttp"])
exe_end = W.build(["swflow_tape_end"])
QS = 50.0          # QINST(14), the steady inflow on the junction card

# ------------------------------------------------------------------ M1
base = W.run(exe, CD.deck(), dump=(10, 11))
o = base["out"].split("\n")
blocks = [l.strip() for l in o if l.startswith("1WATERSHE") or l.startswith("1TRANSPOR") or l.startswith("1RECEIVIN") or l.startswith("1ENDPROGR")]
hd, els, recs = transport_tape(base)
i = min(k for k, l in enumerate(o) if "2026 RECONSTRUCTION" in l and k + 2 < len(o) and len(o[k + 1].split()) == 6 and o[k + 1].split()[0] == "36")
echo = [o[i + 1].split(), o[i + 2].split()]
peak = max(recs, key=lambda x: x[1])
check("M1", base["why"] == "STOP" and base["stats"]["cards_read"] == base["stats"]["cards"] and blocks == ["1WATERSHE", "1TRANSPOR", "1RECEIVIN", "1ENDPROGR"]
      and (hd["ndt"], hd["nouts"], hd["npoll"], hd["dt"], hd["tzero"]) == (36, 1, 3, 300.0, 0.0) and els == [14] and len(recs) == 36
      and echo[0][:5] == ["36", "1", "3", "300.00", "0.00"] and echo[1] == ["14"],
      f"the chain deck ({base['stats']['cards']} cards) runs Runoff, Transport and Receiving Water to ENDPROGRAM; Transport's tape holds {len(recs)} records for element {els[0]}, "
      f"{recs[0][1]:.2f} cfs at {recs[0][0]:.0f} s, a peak of {peak[1]:.1f} cfs at {peak[0]:.0f} s and {recs[-1][1]:.2f} cfs at {recs[-1][0]:.0f} s; Receiving Water prints the same header")
RES["M1"].update(tape=[[t, round(q, 3)] for t, q in recs], header=hd)

# ------------------------------------------------------------------ M2
qh = hourly_inflow(base)
steps, how = port(recs, 0.0, 300.0, 25 * 12)
ph = [QS + x for x in hours(steps)]
d2 = max(abs(a - b) for a, b in zip(qh[25:50], ph))
vol_recv = sum(steps[:36]) * 300.0; vol_tape = sum(q for _, q in recs) * 300.0
check("M2", len(qh) == 50 and all(abs(x - QS) < 1e-4 for x in qh[:25]) and d2 < 0.005 and how == "ok" and abs(vol_recv - (vol_tape - recs[-1][1] * 300.0 + recs[0][1] * 300.0)) < 1.0,
      f"day 1 gets no storm (every hour {QS:.1f} cfs at junction 14); on day 2 the 25 hourly inflows are within {d2:.4f} cfs of a port of cards SWFL254-281 fed with the tape: "
      f"{qh[25]:.2f}, {qh[26]:.2f}, {qh[27]:.2f} cfs in the first three hours. Up to the last record time the estuary takes in {vol_recv:,.0f} cu ft; the tape's 36 flows times 300 s are {vol_tape:,.0f}: "
      f"the first flow is used for two steps and the last, up to then, for none")
RES["M2"].update(day2=[round(x, 3) for x in qh[25:50]], volume_received=vol_recv, volume_tape=vol_tape)

# ------------------------------------------------------------------ M3 the last flow goes on
r12 = W.run(exe, CD.deck(days=12), dump=(10, 11)); q12 = hourly_inflow(r12)
e12 = W.run(exe_end, CD.deck(days=12), dump=(11,)); qe = hourly_inflow(e12)
qlast = recs[-1][1]
after = q12[25 + 3:]                                   # from the fourth hour of day 2 to the end of day 12
held = all(abs(x - (QS + qlast)) < 0.005 for x in after)
stopped = all(abs(x - QS) < 0.005 for x in qe[25 + 3:])
extra = sum(x - QS for x in after) * 3600.0
short = W.run(exe, CD.deck(ndt=8, days=3), dump=(10, 11)); _, _, recs8 = transport_tape(short); q8 = hourly_inflow(short)
check("M3", r12["why"] == "STOP" and len(q12) == 300 and held and stopped and len(recs8) == 8 and all(abs(x - (QS + recs8[-1][1])) < 0.005 for x in q8[26:]),
      f"a 12-day run: the tape ends at {recs[-1][0]:.0f} s of day 2 with {qlast:.2f} cfs, and junction 14 receives {QS + qlast:.2f} cfs in each of the {len(after)} hours after that, "
      f"{extra:,.0f} cu ft the tape does not hold; in a copy that stops the flow with the tape every one of those hours is {QS:.1f}. "
      f"With Transport stopped after 8 steps the tape ends at {recs8[-1][1]:.1f} cfs, near the peak, and {QS + recs8[-1][1]:.1f} cfs goes on")
RES["M3"].update(hours_after=len(after), extra_cu_ft=extra, short_last=recs8[-1][1])

# ------------------------------------------------------------------ M4 thirteen days
r13 = W.run(exe, CD.deck(days=13), alarm=15)
lastday = [l.strip() for l in r13["out"].split("\n") if "DAY IS" in l][-1]
n13 = W.run(exe, CD.deck(days=13, tapes=(0, 8, 8, 10, 0, 9)), alarm=60)
l12 = W.run(exe, no_rain(CD.deck(hour=23, days=12), days=12), alarm=15)
l11 = W.run(exe, no_rain(CD.deck(hour=23, days=11), days=11), alarm=60)
check("M4", r13["rc"] == 9 and lastday == "0DAY IS  12" and r12["rc"] == 0 and n13["rc"] == 0 and n13["why"] == "STOP" and l12["rc"] == 9 and l11["rc"] == 0,
      f"13 days with the tape: the run is still going at the time limit, the last thing printed is day 12 ({r13['why'][:10]}, exit status {r13['rc']}); "
      f"12 days end; 13 days with no tape on the Executive card end. The storm clock stands still on day 1, so 1,000,000 seconds comes 12.1 days of 25 hours into the run. "
      f"With the storm at 23:00 (no rain on the estuary) 11 days end and 12 do not")

# ------------------------------------------------------------------ M5 a storm at 23:00
d23 = no_rain(CD.deck(hour=23))
a23 = W.run(exe, d23, dump=(10, 11)); b23 = W.run(exe_ttp, d23, dump=(11,)); m0 = W.run(exe, no_rain(CD.deck()), dump=(11,))
hd23, _, recs23 = transport_tape(a23)
qa, qb, qm = hourly_inflow(a23), hourly_inflow(b23), hourly_inflow(m0)
st23, _ = port(recs23, hd23["tzero"], 300.0, 12)
sv23, _ = port(recs23, hd23["tzero"], 300.0, 12, ttp=hd23["tzero"])
first_step = st23[0]
peak23 = max(q for _, q in recs23)
check("M5", a23["why"] == "STOP" and hd23["tzero"] == 82800.0 and abs(recs23[0][0] - 83100.0) < 0.5 and abs(qa[25] - (QS + sum(st23) / 12)) < 0.01
      and abs(qb[25] - (QS + sum(sv23) / 12)) < 0.01 and abs(sv23[0] - recs23[0][1]) < 1e-3 and abs(first_step - recs23[0][1] * 277.0) < 0.05
      and max(abs(x - y) for x, y in zip(qa[26:50], qb[26:50])) < 0.01 and peak23 > peak[1] + 1.0,
      f"the same storm starting at 23:00, no rain on the estuary: the tape's times are seconds of the day, the first {recs23[0][0]:.0f}. On the first storm step junction 14 gets "
      f"{first_step:,.1f} cfs of storm water where the tape says {recs23[0][1]:.2f}, 277 times as much; the first hour's mean inflow is {qa[25]:.2f} cfs "
      f"against {qb[25]:.2f} in a copy whose tape clock starts at the storm's start; a port of the cards gives both. The later hours agree. "
      f"The surplus is {recs23[0][1] * 82800.0:,.0f} cu ft. (The storm itself is larger at 23:00, a peak of {peak23:.1f} cfs on the tape against {peak[1]:.1f} from midnight: finding 5, the Horton clock, carried down the chain)")
RES["M5"].update(first_step_cfs=first_step, hour1=[qa[25], qb[25], qm[25]], surplus_cu_ft=recs23[0][1] * 82800.0, peak_23=peak23, peak_midnight=peak[1], first_flow=recs23[0][1])

# ------------------------------------------------------------------ M6 two clocks
r2 = W.run(exe, CD.deck(hour=2))
t0, t2 = stage_tables(base["out"]), stage_tables(r2["out"])
init = [l.strip() for l in r2["out"].split("\n") if "INITIAL TIME" in l]
lab0 = [r[0] for r in t0[2][1]]; lab2 = [r[0] for r in t2[2][1]]
tide0 = [r[1] for r in t0[2][1]]; tide2 = [r[1] for r in t2[2][1]]
check("M6", r2["why"] == "STOP" and init[0] == "0INITIAL TIME  0.00 HOURS" and lab0[0] == 0.0 and lab0[-1] == 25.0 and lab2[0] == 2.0 and lab2[-1] == 27.0
      and t0[2][0][0] == 1 and tide0 == tide2 and len(tide0) == 26,
      f"the storm at 02:00, the estuary's card still at 0.00 hours: the report prints INITIAL TIME 0.00 HOURS, labels the hours of every day {lab2[0]:.2f} to {lab2[-1]:.2f}, "
      f"and gives at junction 1, the tide, the same 26 stages row for row as the run with the storm at midnight. The tide is on the card's clock, the storm and the labels on the tape's")

# ------------------------------------------------------------------ M7 the rain and the storm clock
def ends(h, m):
    r_ = W.run(exe, CD.deck(hour=h, minute=m)); big = 0.0
    for l in r_["out"].split("\n")[-40:]:
        for x in re.findall(r"-?\d+\.", l):
            try: big = max(big, abs(float(x)))
            except ValueError: pass
    return r_["why"], big, [" ".join(l.split()) for l in r_["out"].split("\n") if "V OVER 20 FPS" in l]
scan = [(m, ends(3, m)) for m in (0, 30, 35, 40, 45)] + [(60, ends(4, 0))]
rw = (W.DECKS / "receiving_table_6-3.dat").read_text()
assert rw.count(RAINCARD) == 1
alone = {}
for tz in ("   3.", " 3.75", "   6."):
    alone[tz.strip()] = W.run(exe, rw.replace(RAINCARD, RAINCARD[:20] + tz + RAINCARD[25:]))["why"]
L = rw.rstrip("\n").split("\n"); k = L.index(RAINCARD); L[k] = RAINCARD[:20] + "   6." + RAINCARD[25:65] + "    0" + RAINCARD[70:]; del L[k + 1:k + 5]
dry6 = W.run(exe, "\n".join(L) + "\n")["why"]
vdepth = [float(re.search(r"DEPTH\s*(\.\d+E[+-]\d+)", l).group(1)) for l in scan[3][1][2]]
rain = [(.03, 15), (.03, 30), (.15, 45), (.15, 60), (.15, 75), (.18, 90), (.18, 105), (.32, 120), (.21, 135), (.45, 150), (.63, 165), (.63, 180), (.21, 195), (.21, 210), (.21, 225)]
depth_in = sum(rain[i][0] * (rain[i + 1][1] - (0 if i == 0 else rain[i][1])) / 60.0 for i in range(len(rain) - 1))
check("M7", [w for _, (w, _, _) in scan] == ["STOP", "STOP", "STOP", "STOP 3333", "STOP 3333", "STOP 3333"] and len(scan[3][1][2]) == 2 and scan[2][1][2] == []
      and all("TIDAL CYCLE 2 QUAL CYCLE 1 HYDRO CYCLE 12" in l for l in scan[3][1][2]) and vdepth == [47.15, 44.15] and alone == {"3.": "STOP", "3.75": "STOP 3333", "6.": "STOP 3333"}
      and dry6 == "STOP" and abs(depth_in - 0.89) < 1e-9 and scan[3][1][1] > 100000,
      f"the rain cards of the estuary end at 225 minutes. The chain with its storm at 03:00, 03:30 or 03:35 runs to the end; at 03:40, 03:45 or 04:00 it prints V OVER 20 FPS for {len(scan[3][1][2])} channels at the twelfth step of the first storm hour, "
      f"with {vdepth[0]:.1f} and {vdepth[1]:.1f} ft of water in channels 20 ft deep, and stops at PRTO113X, STOP 3333, with flows as large as {scan[3][1][1]:,.0f} cfs on the page. The manual's deck alone does the same from the initial time on its card: 3 hours ends, 3.75 and 6 hours stop; "
      f"6 hours with the rain cards out ends. The rain of the cards is {depth_in:.2f} in.; given in one step as a rate it is {depth_in * 300 / 12:.2f} ft of water")
RES["M7"].update(scan={("03:%02d" % m if m < 60 else "04:00"): w for m, (w, _, _) in scan}, alone=alone, depth_in=depth_in, channels_over=scan[3][1][2], depths=vdepth, largest_flow=scan[3][1][1])

# ------------------------------------------------------------------ M8 a number that is no junction
lost = {}
for of in (60, 99, 150):
    r_ = W.run(exe, CD.deck(outfall=of), dump=(10, 11)); _, e_, _ = transport_tape(r_); q_ = hourly_inflow(r_)
    msg = [l for l in r_["out"].split("\n") if "JUNCTION" in l and ("NOT" in l or "ERROR" in l)]
    lost[of] = dict(why=r_["why"], els=e_, day2_max=max(q_[25:50]), messages=len(msg), cards=r_["stats"]["cards_read"])
check("M8", all(v["why"] == "STOP" and v["els"] == [of] and abs(v["day2_max"] - QS) < 1e-4 and v["messages"] == 0 for of, v in lost.items()),
      f"the estuary has 18 junctions. With Transport's outfall numbered 60, 99 or 150 the three blocks run to the end with no message, the tape carries that number, "
      f"and junction 14 receives {QS:.1f} cfs in every hour of day 2: the storm water is added at a place that is no junction")
RES["M8"].update(lost={str(k_): v for k_, v in lost.items()})

# ------------------------------------------------------------------ M9 Storage's units
bk = (W.DECKS / "baker_street_rect.dat").read_text()
tc, gc = "   0   8   8  10  10  11", "   10    1    2    0"
assert bk.count(tc) == 1 and bk.count(gc) == 1
s1 = W.run(exe, bk.replace(tc, "   0   8   8   9   9  11").replace(gc, "    9    1    2    0"), dump=(9, 10, 11, 12))
s2 = W.run(exe, bk.replace(tc, "   0   8   8  10   9  12"), dump=(9, 10, 11, 12))
b0 = W.run(exe, bk)
n1 = {u: len(v) for u, v in s1["tapes"].items()}; n2 = {u: len(v) for u, v in s2["tapes"].items()}
diff9 = [(x, y) for x, y in zip(s2["out"].split("\n"), b0["out"].split("\n")) if x != y]
check("M9", s1["rc"] == 3 and "unit 10" in s1["why"] and n1[9] > 100 and n1[10] == 0 and s2["why"] == "STOP" and n2[11] == n2[10] > 100 and n2[12] == 0 and n2[9] == 0
      and len(s2["out"].split("\n")) == len(b0["out"].split("\n")) and len(diff9) == 2 and all(x.split()[:2] in (["0", "8"], ["8", "10"]) for x, _ in diff9),
      f"Baker Street with Transport writing unit 9 and Storage given 9 to read on the Executive card: Storage reads unit 10, which is empty, and the run stops at card {s1['stats']['cards_read']} "
      f"of {s1['stats']['cards']} (the runtime's end of file; unit 9 holds {n1[9]} records). With Storage given 9 to read and 12 to write while Transport writes 10: the report is the one of the deck as typed but for the two lines that print the card, "
      f"unit 11 holds {n2[11]} records and unit 12 none")

(HERE / "chain_check_results.json").write_text(json.dumps(RES, indent=1, default=str))
print("chain_check: " + ("all pass" if ok_all else "FAILURES"))
sys.exit(0 if ok_all else 1)
