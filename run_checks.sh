#!/bin/sh
# Every check. Needs: python3 with z3-solver and sympy, a C compiler, and Lean 4.24.0 (lake) for the last step.
set -e
cd "$(dirname "$0")"
sh engine/build.sh
cd checks
python3 prove.py            # every theorem statement, by z3 / sympy / exact evaluation
python3 engine_checks.py    # ten experiments on the engine
python3 receiving_check.py  # stage 13 against Table 6-4 of the 1971 User's Manual
python3 plugs_check.py      # stage 16: PLUGS in exact arithmetic, with and without card PLUG 30
python3 storage_dt_check.py # stage 17: SROUTE with DT converted once and twice
python3 tstorage_check.py   # stage 21: Transport's storage element, plug volumes, the pumped outlet
python3 gen_shape_data.py --check   # Swmm1/ShapeData.lean is what the DATA cards say
python3 tabular_check.py    # stage 22: the shape tables, the table solve, FINDA, the water-surface slope
python3 route_check.py      # stage 23: the iteration on QFULL, a chain of circular pipes
python3 functional_check.py # stage 24: PSI, DPSI and NEWTON for conduit types 2, 10, 11, 12
python3 slop_check.py       # stage 25: SLOP compiled from the C translation; the Executive Block cards
python3 highrf_check.py     # stage 26: HIGHRF and TRLINK compiled from the C translation; the high-rate filter
python3 gutter_order_check.py   # stage 27: the order of the gutters, on the Runoff engine (one deck ends on a memory fault by design)
python3 sfqual_loads_check.py   # stage 28: SFQUAL's inlet area, BOD, catch basins and coliforms, on the Runoff engine
python3 melt_check.py       # stage 29: INFIL and TSTCST compiled from the C translation; the melt index and the storage cost summary
python3 recv_check.py       # stage 30: SWFLOW and LOOPQL compiled from the C translation; the ocean exchange, the weir, the storm hydrographs, the wind (one run is stopped by the harness clock by design)
python3 trcost_check.py     # stage 31: TRCOST, and TSTORG with TINTRP, TPLUGS and TSROUT, compiled from the C translation; treatment costs and the pump-start cards
python3 whole_check.py      # stage 32: the whole program, 67 C files on the stand-in runtime checks/rt/rt.c; ten decks against the 1971 tables; card fields; TRCHEK; labels
python3 chain_check.py      # stage 33: Runoff, Transport and Receiving Water joined by tape in the whole program (one run is stopped by the runtime clock by design)
python3 count_check.py      # stage 34: how often the cards behind earlier findings act on the 1971 decks (counting copies of nine C files)
python3 tapequal_check.py   # stage 35: the quality side of the tape in the whole program
python3 cards.py            # Fortran against C, card by card
python3 doloops.py           # add -v for the table of data-dependent loops
python3 allblocks.py         # add -v for the lists
cd ..
if command -v lake >/dev/null 2>&1; then
  lake build
  lake env lean check_axioms.lean > checks/axioms.txt
  echo "Lean: build passed; $(grep -c . checks/axioms.txt) theorems, axioms listed in checks/axioms.txt"
  if grep -q sorryAx checks/axioms.txt; then echo "A THEOREM DEPENDS ON sorry"; exit 1; fi
else
  echo "lake not found: the Lean build was skipped (install Lean 4.24.0 with elan)"
fi
echo "All checks passed."
