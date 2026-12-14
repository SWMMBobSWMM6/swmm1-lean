#!/usr/bin/env python3
"""chain_deck.py : one deck that runs three blocks in a row, Runoff to Transport to Receiving Water, joined by tapes.

It follows the recipe of the archive's tools/mk_chain.py (a 2026 construction, not a 1971 deck):
  WATERSHED   the three-subarea Runoff test deck of the archive's workbench (engine_all/decks/runoff_workbench_test1.dat),
              with the plot card and the surface-quality cards the whole program reads after it
  TRANSPORT   two manholes, two 4-ft pipes, an outfall manhole numbered as the estuary junction it feeds; 2,000 gpm of infiltration
  RECEIVING   the User's Manual Table 6-3 estuary (engine_all/decks/receiving_table_6-3.dat), storm tape in, three constituents
Tapes: Runoff writes unit 8, Transport reads 8 and writes 10, Receiving Water reads 10.

deck(hour=0, minute=0, days=2, outfall=14, ndt=36, tapes=(0, 8, 8, 10, 10, 9)) -> the text of the deck
"""
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
D = ROOT / "engine_all" / "decks"

def I(*v, w=5): return "".join("%*d" % (w, x) for x in v)
def F(vals, w=10): return "".join(" " * w if x is None else "%*s" % (w, x) for x in vals)
def el(noe, u1, u2, u3, nt, *g):
    g = list(g) + [None] * (7 - len(g)); return (I(noe, u1, u2, u3, nt, w=4) + F(g, 8)).rstrip()

def deck(hour=0, minute=0, days=2, outfall=14, ndt=36, tapes=(0, 8, 8, 10, 10, 9), infil="2000."):
    run = (D / "runoff_workbench_test1.dat").read_text().split("\n")
    while run and not run[-1].strip(): run.pop()
    # the Runoff control card: INLET, NSTEP, NHR (I3), NMN (I2), DELT, NRGAG (RHYD 22)
    assert run[2] == "    1   36  0 0  5.0    1  25.", run[2]
    run[2] = "    1   36%3d%2d  5.0    1  25." % (hour, minute)
    H = ["SWMM 1 CHAIN: RUNOFF TO TRANSPORT TO RECEIVING WATER", "    1      23.0      0.10    5      25.0    1      30.0", "TEST STORM 1        1.25",
         I(*tapes, 0, 0, w=4), I(11, 12, 13, 14, 15, w=4)]
    SF = [I(0), I(3, 2) + "   5." + I(hour, minute, 36, 0), F(["5.", "7."]) + I(1), F(["1.", "100.", "150."]),
          I(1, 1, 1) + F(["10.00", "800."]), I(2, 1, 1) + F(["5.00", "300."]), I(3, 2, 2) + F(["8.00", "500."])]
    T = ["TRANSPORT", I(0, 1), " CHAIN TEST: TWO INLETS, TWO PIPES, OUTFALL TO ESTUARY JUNCTION 14",
         I(5, ndt, 2, 2, 2, 1, 0, 3, 4), F(["300.", ".0001", "1."]), I(1, 1, 0, 1, 0),
         el(1, 0, 0, 0, 16, "8."), el(11, 1, 0, 0, 1, "800.", "4.", ".4", ".013"), el(2, 11, 0, 0, 16, "8."), el(12, 2, 0, 0, 1, "900.", "4.", ".4", ".013"),
         el(outfall, 12, 0, 0, 16, "8."),
         I(outfall), I(1, 2), I(12, outfall), "%8s" % infil, "  180      0.     1.5", I(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    rw = (D / "receiving_table_6-3.dat").read_text().split("\n")
    a = rw.index("RECEIVING"); k = rw.index("ENDQUANTITY")
    R = rw[a + 1:k + 1]
    # the control card: NTCYC, PERIOD, QINT, DELT, TZERO, ... (INDA106); NTCYC is the number of days
    assert R[6].startswith("    2  25.   1. 300."), R[6]
    R[6] = I(days) + R[6][5:]
    Q = [I(0, 1, 0, 1, 1), I(0, 2, 5, 5), I(2, 3, 1) + F([".2"], 5),
         I(1) + F(["0.0"]) + F(["8.0", ".4-8", ".2"], 5) + " " * 5 + "BOD (STORM TAPE)", "99999",
         I(1) + F(["0.0"]) + F(["0.0", "0.0", "0.0"], 5) + " " * 5 + "SUSPENDED SOLIDS", "99999",
         I(1) + F(["0.0"]) + F(["0.0", "0.0", "0.0"], 5) + " " * 5 + "COLIFORMS", "99999"]
    return "\n".join(H + ["WATERSHED"] + run + SF + T + ["RECEIVING"] + R + Q + ["ENDPROGRAM"]) + "\n"

if __name__ == "__main__":
    import sys
    sys.stdout.write(deck())
