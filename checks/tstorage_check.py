"""tstorage_check.py : stage 21.  Transport's internal storage element.
U1  gravity outlet, one DT: the storage follows the trapezoid ledger exactly; the booked ledger
    (TSTO188-201 after TSRO 81-82) is off by exactly 1/2*DT*((QI_n-QI_1)-(QO_n-QO_1))
U2  plug flow in a gravity basin, four ways: volumes {trapezoid, as booked} x BACK {without the
    offset of TPLU 42A, as printed}
U3  pumped outlet: every pump cycle passes on (1-f1-f2)*QPUMP*DT more than the basin gave up
U4  the cards marked temporary replace DSTART
U5  inflow rising through QPUMP below the stop level ends the run on the next step
U6  pollutant: what is released on the steps the pump stops reaches no element
U7  TPLUGS is PLUGS and TSROUT is SROUTE, apart from the DT cards and the two-outlet block
The ports (plugs_port.py, tstorage_port.py) are mine, in exact rationals.  They are not the engine."""
import json, pathlib, re, sys, difflib
from fractions import Fraction as Fr
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import plugs_port as P, tstorage_port as T
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
rise = [4, 9, 15, 22, 30, 26, 21, 17, 13, 10, 8, 6, 5, 4, 3, 2, 2, 1, 1, 1]
storms = {"tails off to 1 cfs": [Fr(x) for x in rise + [1] * 40], "stops": [Fr(x) for x in rise + [0] * 40]}
DT = Fr(300)

# ---- U1
worst_true, worst_formula, biggest, rows1 = Fr(0), Fr(0), Fr(0), []
for storm, qin in storms.items():
    for k in (600, 1500, 6000):
        storl = qinl = qoul = Fr(0); cumin = cumout = tin = tout = Fr(0); q1 = o1 = None
        for n, q in enumerate(qin, 1):
            term = (qinl + q) * DT / 2 - (qoul * DT / 2 - storl)            # TSRO 48
            qou = term / (DT / 2 + k); stor = term - qou * DT / 2           # exact table, TSRO 65-66
            tin += (q + qinl) * DT / 2; tout += (qou + qoul) * DT / 2       # the trapezoids the routing used
            if n == 1:
                cumin, cumout, q1, o1 = q * DT / 2, (qou + 0) * DT / 2, q, qou   # TSTO188-191
            else:
                cumin += (q + q) * DT / 2; cumout += (qou + qou) * DT / 2   # TSTO198-201 after TSRO 81-82
            worst_true = max(worst_true, abs(stor - (tin - tout)))
            gap = (cumin - cumout) - stor
            worst_formula = max(worst_formula, abs(gap - DT / 2 * ((q - q1) - (qou - o1))))
            biggest = max(biggest, abs(gap))
            qinl, qoul, storl = q, qou, stor
        rows1.append(dict(storm=storm, k=k, cumin_printed=float(cumin), inflow_volume=float(tin), cumout_printed=float(cumout),
                          outflow_volume=float(tout), storage_end=float(storl), printed_ledger=float(cumin - cumout)))
rec("U1 gravity outlet: storage follows the trapezoids exactly; the booked ledger is off by the stated half step",
    worst_true == 0 and worst_formula == 0 and biggest > 0, rows=rows1, biggest_gap_cuft=float(biggest),
    note="six runs; largest gap between CUMIN-CUMOUT and the storage %.0f cu ft" % float(biggest))

# ---- U2
combos = [("trapezoid", "start"), ("trapezoid", "end"), ("after_call", "start"), ("after_call", "end")]
tab = {}
for vol, where in combos:
    lo, hi, exact, plugs, fl_lo, fl_hi, stops = Fr(10), Fr(0), 0, 0, 10.0, 0.0, 0
    for storm, qin in storms.items():
        for k in (600, 1500, 6000):
            r = P.basin(qin, DT, Fr(k), where, vol)
            done = sorted(r["tot"])[:-1]; t = [r["tot"][j] for j in done]
            conc = [Fr(300) if j <= 5 else Fr(60) for j in done]
            m_in = sum(c * r["volin"][j] for c, j in zip(conc, done)); m_out = sum(c * r["tot"][j] * r["volin"][j] for c, j in zip(conc, done))
            lo, hi = min(lo, min(t)), max(hi, max(t)); exact += sum(1 for x in t if x == 1); plugs += len(done); stops += r["stops"]
            fl_lo, fl_hi = min(fl_lo, float(m_out / m_in)), max(fl_hi, float(m_out / m_in))
    tab[vol + "/" + where] = dict(plugs=plugs, exact=exact, min=float(lo), max=float(hi), flush_min=fl_lo, flush_max=fl_hi, stops=stops)
rec("U2 only trapezoid volumes with the offset removed make every plug release exactly itself",
    tab["trapezoid/start"]["exact"] == tab["trapezoid/start"]["plugs"] and all(tab[c]["exact"] < tab[c]["plugs"] / 2 for c in ("trapezoid/end", "after_call/start", "after_call/end")),
    table=tab, note="; ".join("%s: %.0f%% to %.0f%%" % (c, 100 * v["min"], 100 * v["max"]) for c, v in tab.items()))

# ---- U3, U4, U6 : a pumped basin that behaves
AREA, DEPMAX, QP, DSTART, DSTOP = Fr(20000), Fr(12), Fr(10), Fr(6), Fr(2)
qin2 = [Fr(x) for x in rise + [1] * 12 + rise + [1] * 40]
conc2 = [Fr(100)] * len(qin2)
A = T.pumped(qin2, DT, AREA, DEPMAX, QP, DSTART, DSTOP, storo=Fr(50000), conc=conc2)
A0 = T.pumped(qin2, DT, AREA, DEPMAX, QP, DSTART, DSTOP, storo=Fr(50000), conc=conc2, temporary=False)
def cycles(run):
    out, cur = [], None
    for x in run["rows"]:
        if x["kind"] == "start": cur = dict(start=x["k"], f1=x["fon"], n=0, basin=x["volout"], down=x["qoust"] * DT)
        elif cur is not None and x["kind"] == "run": cur["n"] += 1; cur["basin"] += x["volout"]; cur["down"] += x["qoust"] * DT
        elif cur is not None and x["kind"] == "stop":
            cur.update(stop=x["k"], f2=x["fon"]); cur["basin"] += x["volout"]; cur["down"] += x["qoust"] * DT; out.append(cur); cur = None
    return out
cy = cycles(A)
ok3 = len(cy) >= 2 and all(c["down"] - c["basin"] == (1 - c["f1"] - c["f2"]) * QP * DT for c in cy) and \
      all(c["down"] == (c["n"] + 1) * QP * DT for c in cy) and A["stor"] == Fr(50000) + A["cumin"] - A["cumout"]
rec("U3 each pump cycle passes on (1 - f1 - f2) pump-steps more than the basin gave up", ok3,
    cycles=[dict(start=c["start"], stop=c["stop"], f1=float(c["f1"]), f2=float(c["f2"]), full_steps=c["n"], basin_cuft=float(c["basin"]),
                 downstream_cuft=float(c["down"]), gap_cuft=float(c["down"] - c["basin"])) for c in cy],
    end=A["end"], note="%d cycles; gaps %s cu ft; the basin's own ledger is exact" % (len(cy), ", ".join("%.0f" % float(c["down"] - c["basin"]) for c in cy)))
first = next(x for x in A["rows"] if x["kind"] == "start"); first0 = next(x for x in A0["rows"] if x["kind"] == "start")
news = [(x["k"], x["note"]) for x in A["rows"] if x["note"]]
rec("U4 the temporary cards start the pump when the inflow passes QPUMP and replace DSTART",
    first["k"] < first0["k"] and first["depth"] < DSTART and first0["depth"] >= DSTART and A["dstart"] != DSTART and A0["dstart"] == DSTART and len(news) >= 2,
    with_cards=dict(first_start_step=first["k"], depth=float(first["depth"]), dstart_at_end=float(A["dstart"]), messages=news),
    without_cards=dict(first_start_step=first0["k"], depth=float(first0["depth"]), dstart_at_end=float(A0["dstart"])),
    note="DSTART card 6 ft: with the cards the pump starts at step %d at %.2f ft and DSTART ends as %.2f ft; without them at step %d at %.2f ft" %
         (first["k"], float(first["depth"]), float(A["dstart"]), first0["k"], float(first0["depth"])))
lost_rows = sum((x["bodout"] for x in A["rows"] if x["kind"] == "stop"), Fr(0))
rec("U6 pollutant released on the steps the pump stops is taken off the reservoir and passed to no element",
    A["bodin"] == A["sbod"] + A["passed"] + A["lost"] and A["lost"] > 0 and A["lost"] == lost_rows,
    bodin=float(A["bodin"]), in_basin=float(A["sbod"]), passed=float(A["passed"]), lost=float(A["lost"]), share=float(A["lost"] / (A["passed"] + A["lost"])),
    note="%.1f%% of the pollutant that left the basin (%d stop steps)" % (100 * float(A["lost"] / (A["passed"] + A["lost"])), sum(1 for x in A["rows"] if x["kind"] == "stop")))

# ---- U5 : the same basin starting empty
B = T.pumped(qin2, DT, AREA, DEPMAX, QP, DSTART, DSTOP, conc=conc2)
qfall = [Fr(x) for x in [4, 9, 15, 2, 1, 1, 1, 1]]
B2 = T.pumped(qfall, DT, AREA, DEPMAX, QP, DSTART, DSTOP)
B0 = T.pumped(qin2, DT, AREA, DEPMAX, QP, DSTART, DSTOP, temporary=False)
C = T.pumped([Fr(4)] * 20, DT, AREA, DEPMAX, QP, DSTART, DSTOP, storo=Fr(160000))
Dz = T.pumped(qin2, DT, AREA, DEPMAX, QP, DSTART, Fr(0))                      # stop level 0, as on the Kingman Lake cards
rec("U5 starting empty with a stop level of 2 ft, the run ends on the step after the pump starts",
    B["end"].startswith("STOP 901 at step 4") and B2["end"].startswith("message 692 at step 4") and B0["end"] == "ran all steps" and C["end"].startswith("STOP 901 at step 1")
    and Dz["end"].startswith("STOP 901") and not any(x["kind"] == "stop" for x in Dz["rows"]),
    rising=B["end"], falling=B2["end"], without_cards=B0["end"], initial_storage_above_start_level=C["end"],
    stop_level_zero=dict(end=Dz["end"], last_storage_cuft=float(Dz["rows"][-1]["stor"]), steps_run=len(Dz["rows"])),
    new_dstart=[x["note"] for x in B["rows"] if x["note"]],
    note="inflow still rising: %s; inflow falling: %s" % (B["end"], B2["end"]))

# ---- U7 : the texts
F = H.parent / "engine_all" / "fortran"
def statements(name, subs=()):
    out = []
    for ln in (F / name).read_text().splitlines():
        t = ln[:72]
        if t[:1] in "Cc" or not t.strip(): continue
        cont = len(t) > 5 and t[5] not in " 0" and not t[:5].strip()
        for a, b in subs: t = re.sub(a, b, t)
        t = re.sub(r"\s+", "", t[6:] if cont else t)
        if cont and out: out[-1] += t
        else: out.append(t)
    return [s for s in out if not s.startswith(("SUBROUTINE", "COMMON", "DIMENSION", "EQUIVALENCE"))]
subs = [(r"\(KSTOR,", "("), (r"\(KSTOR\)", ""), ("KTSTEP", "KDT"), (r"\bNF\b", "NN"), (r"\bML\b", "M"), ("TINTRP", "INTERP"), (r"\bII\b", "I")]
def differ(a, b):
    d = [x for x in difflib.unified_diff(statements(b), statements(a, subs), lineterm="", n=0) if not x.startswith(("---", "+++", "@@"))]
    return sorted(d)
dp = differ("TPLUGS.f", "PLUGS.f"); dr = differ("TSROUT.f", "SROUTE.f")
want_p = sorted(["-DT=DT*60.0", "-9999DT=DT/60.0", "-RETURN", "+9999RETURN"])
want_r = sorted(["-DT=DT*60.0", "-9999DT=DT/60.0", "-RETURN", "+9999RETURN", "-QINSTL=QINST", "+2200QINSTL=QINST", "+IF(ISTOUT.NE.9)GOTO2200", "+DO2100I=1,11",
                 "+2100DUMAO2(I)=OUT1(I)", "+CALLINTERP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)", "+IF(KFLAG.NE.0)GOTO901", "+QO1(M)=O2DT2/DT2", "+QO2(M)=QOUST-QO1(M)"])
def pumped_part(L):
    i = next(k for k, x in enumerate(L) if x.startswith("2000IF(KDT.GT.1)")); j = next(k for k, x in enumerate(L) if x.startswith("3000CALL"))
    return L[i:j]
dq = sorted(x for x in difflib.unified_diff(pumped_part(statements("STRAGE.f")), pumped_part(statements("TSTORG.f", subs)), lineterm="", n=0) if not x.startswith(("---", "+++", "@@")))
want_q = sorted(["-IF(KFLAG.EQ.10)GOTO902", "+IF(KFLAG.EQ.10)GOTO8000", "-IF(KFLAG.EQ.10)GOTO902", "+IF(KFLAG.EQ.10)GOTO8000", "-WRITE(6,605)DSTART", "+WRITE(6,605)DSTART,KSTOR",
                 "-605FORMAT('',60X,'NEWDSTART=',F6.2,'FT.')", "+605FORMAT('',60X,'NEWDSTART=',F6.2,'FT.',',INUNITNO.',I3)",
                 "-2500CUMIN=CUMIN+VOLIN(KDT)", "+2500IF(DEPTH.GT.DEPMAX)GOTO8000", "+CUMIN=CUMIN+VOLIN(KDT)"])
rescale = {n: len(re.findall(r"^ .{4}.\s*(?:\d+\s+)?DT\s*=\s*DT\s*[*/]", (F / n).read_text(), re.M)) for n in
           ("TSTORG.f", "TSROUT.f", "TPLUGS.f", "TSTRDT.f", "STRAGE.f", "SROUTE.f", "PLUGS.f", "STRDAT.f")}
rec("U7 TPLUGS is PLUGS and TSROUT is SROUTE, apart from the DT cards and the two-outlet block",
    dp == want_p and dr == want_r and dq == want_q and all(rescale[n] == 0 for n in ("TSTORG.f", "TSROUT.f", "TPLUGS.f", "TSTRDT.f")) and all(rescale[n] == 2 for n in ("STRAGE.f", "SROUTE.f", "PLUGS.f", "STRDAT.f")),
    tplugs_vs_plugs=dp, tsrout_vs_sroute=dr, pumped_cards_tstorg_vs_strage=dq, dt_rescaling_cards=rescale,
    note="DT-rescaling cards: " + ", ".join("%s %d" % (k[:-2], v) for k, v in rescale.items()))
(H / "tstorage_results.json").write_text(json.dumps(R, indent=1, default=str))
print("transport storage checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
