"""receiving_check.py : stage 13 against the stage table printed in the 1971 User's Manual.
Runs the Volume III Table 6-3 example deck through checks/swflow_port.py (a Python port of the
SWFLOW hydraulic core, not the engine) with the rain cards as printed and with the missing
division, and compares both with Table 6-4 (day 2, junctions 2 and 8, printed p. 332)."""
import json, copy, pathlib, sys
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import swflow_port as S
root = H.parent
D = S.read_deck(root / "engine_all/decks/receiving_table_6-3.dat")
ref = json.loads((root / "engine_all/reference/manual_recv.json").read_text())
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
def series(o, j): return [o[1][-1][j]] + [x[j] for x in o[2]]          # hour 0 = end of day 1
def diffs(o):
    out = {}
    for j, key in ((2, "j2"), (8, "j8")):
        d = [abs(a - b) for a, b in zip(series(o, j), ref[key])]
        out[key] = dict(max=max(d), at_hour=d.index(max(d)), mean=sum(d) / len(d), hour4=series(o, j)[4], manual_hour4=ref[key][4])
    return out
oP, rainP = S.run(D); oD, rainD = S.run(D, divide_last=True); oN, _ = S.run(D, no_rain=True)
dP, dD = diffs(oP), diffs(oD)
rec("R1 as printed, the port reproduces Table 6-4", max(dP["j2"]["max"], dP["j8"]["max"]) < 0.005, table=dP,
    note="largest difference %.4f ft over 52 printed stages" % max(dP["j2"]["max"], dP["j8"]["max"]))
rec("R2 with the division, the port does not", min(dD["j2"]["max"], dD["j8"]["max"]) > 0.3 and dD["j2"]["at_hour"] == 4 and dD["j8"]["at_hour"] == 4, table=dD,
    note="differs by %.3f and %.3f ft at hour 4" % (dD["j2"]["max"], dD["j8"]["max"]))
step = 0.21 * 300. / 43200. * 300. * 12.
rec("R3 rain put on the water", abs(rainP * 12 - 6.1225) < 1e-3 and abs(rainD * 12 - 0.89) < 1e-9 and abs((rainP - rainD) * 12 - (step - 0.0175)) < 1e-9,
    inches_as_printed=rainP * 12, inches_with_division=rainD * 12, inches_in_the_one_step=step,
    note="%.4f in as printed, %.4f in with the division; %.2f in fall in the one step" % (rainP * 12, rainD * 12, step))
D2 = copy.deepcopy(D); D2["rain"][-1] = 99.0
o2, rain2 = S.run(D2)
rec("R4 the last rate on the cards is never used", rain2 == rainP and series(o2, 2) == series(oP, 2), note="RAIN(15) changed from 0.21 to 99 in/hr: output identical")
D3 = copy.deepcopy(D); D3["rain"][0] = 0.0
o3, rain3 = S.run(D3, divide_last=True)
rec("R5 the first rate runs from time zero to the second time", abs((rainD - rain3) * 12 - 0.03 * 0.5) < 1e-9, note="RAIN(1) = 0.03 in/hr supplies %.4f in = 30 minutes of it" % ((rainD - rain3) * 12))
D4 = copy.deepcopy(D); D4["ntcyc"] = 1
o4, rain4 = S.run(D4)
rec("R6 no storm on the first written day", rain4 == 0.0 and series(oN, 2)[0] == series(oP, 2)[0], note="NTCYC = NQSWRT = 1: rain applied %.1f in" % (rain4 * 12))
R["hourly"] = dict(hours=ref["hours"], manual_j2=ref["j2"], printed_j2=series(oP, 2), divided_j2=series(oD, 2), norain_j2=series(oN, 2),
                   manual_j8=ref["j8"], printed_j8=series(oP, 8), divided_j8=series(oD, 8))
(H / "receiving_results.json").write_text(json.dumps(R, indent=1))
print("receiving checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
