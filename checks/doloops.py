#!/usr/bin/env python3
"""Census of every DO loop in the five Fortran routines: where can FORTRAN IV (body runs at
least once) and C (body may run zero times) part company?

A loop with literal bounds, or whose upper bound is a dimension constant set at HYDR 23-27
(NW, NG, NING, NRANVL, NIN), always runs at least once in both languages. For every other loop
the table gives the count that would have to be zero or negative for the two to differ
(`trips_differ` in Swmm1/Loops.lean), and the nearest guard on the cards, if there is one.
"""
import json, pathlib, re
import cards
HERE = pathlib.Path(__file__).parent
CONST = {"NW": 160, "NG": 160, "NING": 160, "NRANVL": 200, "NIN": 10}
GUARD = {  # upper bound -> what keeps it >= 1 (read from the cards by hand)
 "NOW": "none; NOW = 0 means a deck with no subarea cards, and then SUMR = 0 divides at HYDR139",
 "NOG": "HYDR107 `IF(NOG.EQ.0) GO TO 340` skips GUTTER; RHYD loops over NOG run only for printing",
 "NSTEP": "none; NSTEP = 0 makes M = 0 at HYDR 91, a zero DO increment",
 "M": "M >= 1 whenever NSTEP >= 1 (blockM_pos)",
 "NHISTO": "none; NHISTO = 0 is a storm with no rain values",
 "NRGAG": "none; NRGAG = 0 is a deck with no raingage",
 "NCLEAN": "SFQU 83 sends only DRYDAY > CLFREQ here, so NCLEAN >= 1 (nclean_pos)",
 "NSAVE": "GUTT191 `IF(NSAVE.LT.1) GO TO 610`",
 "NPRNT": "GUTT171 `IF(NPRNT.LT.1) GO TO 510`",
 "KSKIP": "SFQU387 `IF(KSKIP.EQ.0) GO TO 557`",
 "ISKIP": "NONE. ISKIP = NINLTS-1 is 0 for a single inlet: Fortran skips a record, C does not (printback_one_inlet)",
 "NUSTEP": "none; NUSTEP = NTSTEP/NPRINT is 0 when NPRINT > NTSTEP",
 "KTNUM": "none; KTNUM = 0 is a quality deck with no land-use cards",
 "NINLTS": "SFQU122 stops the run unless NINLTS = NOW",
 "NTSTEP": "none; NTSTEP = 0 is a quality run of no steps",
}
rows = []
for ff in ("hydro.f", "rhydro.f", "wshed.f", "gutter.f", "sfqual.f"):
    for s in cards.fortran_statements(cards.ENG / "src" / ff):
        f = cards.parse_f(s["text"])
        if f[0] != "do": continue
        lo, hi = f[2][0], f[2][1]
        if re.match(r"^\d+$", hi) and re.match(r"^\d+$", lo): kind, note = "literal", "%s trips" % (int(hi) - int(lo) + 1)
        elif hi in CONST: kind, note = "dimension constant", "%s = %d" % (hi, CONST[hi])
        elif lo != "1": kind, note = "data dependent", "lower bound %s is itself computed; not analysed here" % lo
        else: kind, note = "data dependent", GUARD.get(hi, "not classified")
        rows.append(dict(card=s["cards"][0], loop="DO %s=%s" % (f[1], ",".join(f[2])), upper=hi, kind=kind, note=note))
summary = {}
for r in rows: summary[r["kind"]] = summary.get(r["kind"], 0) + 1
(HERE / "doloops_results.json").write_text(json.dumps(dict(summary=summary, loops=rows), indent=1))
print("DO loops:", len(rows), summary)
import sys
for r in rows if "-v" in sys.argv else []:
    if r["kind"] == "data dependent": print("  %-8s %-22s %s" % (r["card"], r["loop"], r["note"]))
