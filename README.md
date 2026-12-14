# swmm1-lean: SWMM 1 (1971) in Lean 4

Theorems about EPA SWMM Version 1 (October 1971, report 11024 DOC 10/71, Volume IV program
listing): the Runoff Block (stages 1 to 9, Fortran cards and the C translation in
`swmm1-runoff-engine`) and the Transport Block (stage 10, the routing equation; stage 11, quality
routing, load units, the clock and infiltration; stage 15, the element loop in TRANS; stage 19, dry-weather flow in FILTH; stage 20, the elements that are not conduits), the Storage Block (stage 12, level-pool
routing; stage 16, plug flow; stage 17, the time step and the flow splits in TREAT; stage 18, the treatment levels) and the Receiving Water Block (stage 13, the flow routine SWFLOW; stage 14, quality).
House style of `dickinsonre/swmm5-xsect-lean`: Lean 4.24.0, exact rationals, no Mathlib, each
definition a card-by-card transcription with the card in a comment.

**Status, 14 December 2026: all thirty-five files compile under Lean 4.24.0.** 476 theorems, no `sorry`,
axioms limited to propext, Classical.choice and Quot.sound (`checks/axioms.txt`). Every statement
was also checked with Z3, sympy or exact evaluation, and ten experiments tie the statements to the
C engine. Read `FINDINGS.md` first.

## What is here

| Path | What it is |
|---|---|
| `Swmm1/Loops.lean` | Stage 1. DO loops in FORTRAN IV against C; the step count (HYDR 91-96) |
| `Swmm1/Tributary.lean` | Stage 2. Where a subarea card lands (RHYD112-131) |
| `Swmm1/Wshed.lean` | Stage 3. One plane, one step: every branch conserves (WSHE 37-92) |
| `Swmm1/Newton.lean` | Stage 4. The equation Newton solves (WSHE 63-73) |
| `Swmm1/Ledger.lean` | Stage 5. The continuity ledger and the printed storage (HYDR133-139) |
| `Swmm1/Gutter.lean` | Stage 6. The three exits of GUTTER (GUTT151-166) |
| `Swmm1/Scale.lean` | Stage 7. Scale laws and the Horton clock (RHYD105-106, WSHE 50-51) |
| `Swmm1/Rain.lean` | Stage 8. Reading the hyetograph (WSHE 24, 32) |
| `Swmm1/Sfqual.lean` | Stage 9. Dust-and-dirt stock, washoff cap, tape, and the SFQU398 loop |
| `Swmm1/Transport.lean` | Stage 10. Transport: the four-point continuity equation in ROUTE (ROUT 80-136) |
| `Swmm1/Quality.lean` | Stage 11. Transport: QUAL mixing and solids, load units, the clock, INFIL shares |
| `Swmm1/Storage.lean` | Stage 12. Storage: level-pool routing (SROUTE, INTERP); the DO-loop reading list |
| `Swmm1/Receiving.lean` | Stage 13. Receiving Water: rain on the water surface, friction, junction continuity over the network, drying |
| `Swmm1/Swqual.lean` | Stage 14. Receiving Water quality: loads from cards and tape, advection, decay and reaeration, the day mean, the restart tape |
| `Swmm1/Trans.lean` | Stage 15. Transport element loop: surcharge, infiltration and barrels, the iteration counter, dry-weather deposition |
| `Swmm1/Plugs.lean` | Stage 16. Storage plug flow: which storage PLUGS needs, the outflow as a sum of plugs, the zero part-plug |
| `Swmm1/Treat.lean` | Stage 17. Storage: the time step inside SROUTE, the bypass and no-flood splits in TREAT, the clock |
| `Swmm1/Levels.lean` | Stage 18. Storage: the treatment levels (bar racks, microstrainers, sedimentation, chlorine), the cascade |
| `Swmm1/Filth.lean` | Stage 19. Transport dry-weather flow: the correction to a measured flow, default strengths, small guards |
| `Swmm1/Special.lean` | Stage 20. Transport elements that are not conduits: lift station, flow dividers, backwater, how their outflows are picked up |
| `Swmm1/TStorage.lean` | Stage 21. Transport's internal storage element (TSTORG, TSROUT, TPLUGS, TSTRDT): one time step, the plug volumes booked after the call, the pumped outlet, the two outlets |
| `Swmm1/Tabular.lean`, `Swmm1/ShapeData.lean` | Stage 22. Conduits routed by table (the circular pipe and ten other types): the solve, IOLD, FINDA, the depth tables and the water-surface slope. ShapeData holds the printed tables, generated from the DATA cards |
| `Swmm1/Qfull.lean` | Stage 23. The iteration on QFULL (ROUT 55-82): half steps to a target never below FIRST's value, what a larger QFULL does, the tolerance in steady flow |
| `Swmm1/Functional.lean` | Stage 24. Conduit types 2, 10, 11, 12: PSI, its slope DPSI, and what a wrong slope does to NEWTON |
| `Swmm1/Slop.lean` | Stage 25. SLOP: the order of computation of Transport's elements; the Executive Block's tape counters |
| `Swmm1/Highrf.lean` | Stage 26. HIGHRF, the high-rate filter of the Storage Block: design cards, head loss, the bed credits, the backwash, and what TRLINK makes of BIG |
| `Swmm1/GutterOrder.lean` | Stage 27. HYDR 67-87: the order in which the gutters are computed, the gutters it leaves out, and what the shift leaves in NGUT |
| `Swmm1/SfqualLoads.lean` | Stage 28. SFQUAL: the area of an inlet (ATOT), BOD washoff, catch basins, the coliform factor and the average coliform total |
| `Swmm1/Melt.lean` | Stage 29. The melt index of INFIL (daily degree-day table, freezing period, melt period, SINFIL) and TSTCST, the cost summary of Transport's storage element |
| `Swmm1/Boundary.lean` | Stage 30. The boundaries of the Receiving Water Block: the ocean exchange in LOOPQL, the weir in place of the tide, storm hydrographs from tape and cards, the wind |
| `Swmm1/Trcost.lean` | Stage 31. The Storage Block's treatment cost summary TRCOST, and the pump-start cards of the storage element (TSTO109-114) on the steps after the inflow has passed the pump rate |
| `Swmm1/Cards.lean` | Stage 32. What a numeric card field holds under the two blank rules; the time-step test of TRCHEK; the arithmetic that turns a treatment code into a label |
| `Swmm1/Chain.lean` | Stage 33. Blocks joined by tape: the two clocks of the Receiving Water Block, the rain on the storm clock, and how long a run with a tape can be |
| `Swmm1/Counts.lean` | Stages 34 and 35. What ROUTE's give-up exits and QUAL's clip do to the water and the pollutant; a junction's steady load once the tape is read |
| `check_axioms.lean`, `checks/axioms.txt` | `#print axioms` for all 476 theorems, and its output |
| `checks/model.py` | The Lean definitions again in exact Python arithmetic, same names |
| `checks/prove.py` | Every theorem statement by Z3, sympy or exact evaluation; 12 false controls |
| `checks/engine_checks.py` | Ten experiments on the C engine |
| `checks/swflow_port.py`, `checks/receiving_check.py` | A Python port of the hydraulic core of SWFLOW (not the engine), and six checks of stage 13 against Table 6-4 of the 1971 User's Manual |
| `checks/plugs_port.py`, `checks/plugs_check.py` | PLUGS in exact rational arithmetic (not the engine), and three checks of stage 16 |
| `checks/storage_dt_check.py` | SROUTE, INTERP and the orifice table in exact rational arithmetic (not the engine), and four checks of stage 17 |
| `checks/shape_tables.py`, `checks/gen_shape_data.py`, `checks/tabular_check.py` | The shape tables parsed from the DATA cards, the generator of ShapeData.lean, and six checks of stage 22 (ports, not the engine) |
| `checks/functional_port.py`, `checks/functional_check.py` | FIRST, PSI, DPSI, DEPTH and NEWTON for the four functional conduit types in float64 (not the engine), and five checks of stage 24 |
| `checks/slop_check.py`, `checks/slop_c` | Stage 25: `engine_all/c/SLOP.c` compiled unchanged with a stand-in `f2c.h` and a harness, run on 1,000 networks; text checks on the SLOP, TRANS, MAIN and STORAG cards |
| `checks/highrf_check.py`, `checks/highrf_port.py`, `checks/highrf_c` | Stage 26: `engine_all/c/HIGHRF.c` and `TRLINK.c` compiled unchanged with a stand-in `f2c.h` and a harness; a float64 port of HIGHRF tied to the compiled C on 300 storms; eight checks |
| `checks/gutter_order_check.py` | Stage 27: the Runoff C engine with its probes on 200 shuffled gutter decks, a deck with two gutters draining to each other (the engine stops on a memory fault; that is the finding), a 100-gutter deck, and a port of the array cards; seven checks |
| `checks/sfqual_loads_check.py` | Stage 28: the Runoff C engine and the two changed copies on generated quality decks (splits of one inlet's land, coliform factors, zero dry days, a land use of 7); eight checks |
| `checks/melt_check.py`, `checks/infil_port.py`, `checks/infil_c` | Stage 29: `engine_all/c/INFIL.c` and `TSTCST.c` compiled unchanged with a stand-in `f2c.h` and two harnesses; an integer port of the melt cards tied to the compiled C on 3,000 cases; one climate with three starting months; ten checks |
| `checks/recv_check.py`, `checks/recv_run.py`, `checks/recv_c` | Stage 30: `engine_all/c/SWFLOW.c` and `LOOPQL.c` compiled unchanged with a stand-in `f2c.h`, in-memory tapes and two harnesses; the manual's Table 6-3 deck against its printed Table 6-4; a port of the quality cycle tied to the compiled C on 120 cases; fifteen checks |
| `checks/trcost_check.py`, `checks/trcost_port.py`, `checks/trcost_c`, `checks/tstorg_c` | Stage 31: `engine_all/c/TRCOST.c` compiled unchanged and tied to a port on 400 plants; `TSTORG.c` with `TINTRP.c`, `TPLUGS.c` and `TSROUT.c` compiled unchanged and tied to the stage 21 port on 600 hydrographs; fourteen checks |
| `checks/whole_check.py`, `checks/whole_run.py`, `checks/rt` | Stage 32: the whole program, all 67 C files unchanged, built on `checks/rt/rt.c` (a stand-in FORTRAN runtime written for this repository: FORMAT reading and printing, tapes in memory, REWIND, END FILE, STOP) and its `f2c.h`; ten decks against the 1971 tables with the archive's scoring scripts; the two blank rules; three changed copies; twelve checks |
| `checks/chain_check.py`, `checks/chain_deck.py` | Stage 33: one deck that runs Runoff, Transport and Receiving Water in a row in the whole program (a 2026 construction after the archive's `mk_chain.py`), with the tapes read back from the runtime; two changed copies of SWFLOW.c; a port of cards SWFL254-281; nine checks |
| `checks/count_check.py` | Stage 34: counting copies of nine C files (`whole_run.COUNTERS`) on the 1971 decks; eight checks |
| `checks/tapequal_check.py` | Stage 35: a tracing copy of LOOPQL.c on the chain deck, the restart tape, a clean ocean; four checks |
| `checks/route_port.py`, `checks/route_check.py` | A chain of circular pipes as the cards route it, in float64 (not the engine), and eight checks of stage 23 |
| `checks/tstorage_port.py`, `checks/tstorage_check.py` | The pumped-outlet cards of TSTORG in exact rational arithmetic (not the engine), and seven checks of stage 21 |
| `checks/cards.py` | Fortran against C, card by card (614 cards) |
| `checks/doloops.py` | Census of the 58 Runoff DO loops: one-trip against zero-trip |
| `checks/allblocks.py` | The 65-unit archive: its Runoff cards against ours, and all 402 DO loops |
| `checks/report.py`, `checks/make_docx.js` | Write `FINDINGS.md` and the .docx from the result files |
| `engine/c`, `engine/src` | Bob Dickinson's Runoff C and Fortran sources, unchanged |
| `engine_all/fortran` | The 65 program units of SWMM 1 as printed (from the swmm1-c archive), unchanged |
| `engine_all/c` | All 67 files of the archive's f2c C, unchanged (65 program units, `commons.c`, `arsin.c`), with `SHA256SUMS` of the archive's copies. Stages 25 to 31 compiled fourteen of them one at a time; stage 32 builds them all |
| `engine_all/decks`, `engine_all/reference`, `engine_all/tools` | Ten card decks made by the archive's `tools/mk_*.py` (Baker Street three ways, Wingohocking twice, Kingman Lake three ways, Cincinnati, and the Receiving Water example of the User's Manual, Table 6-3) and the Runoff test deck of the archive's workbench (`runoff_workbench_test1.dat`), the 1971 printed figures the archive typed from Volume II and the User's Manual, and the archive's scoring scripts, all unchanged copies |
| `engine/make_probe.py` | Adds print-only probes to a copy of `swmm1.c` |
| `engine/make_onetrip.py` | Copy of `sfqual.c` with the FORTRAN IV rule at the one loop SFQU398 |
| `engine/make_qvariants.py` | Two copies of `sfqual.c`, each with one finding's cards changed (SFQU188; SFQU221-224), to measure findings 86 and 87 |
| `evidence/` | Crops of the 1971 listing for the two cards the findings lean on hardest |

## Run it

```
sh run_checks.sh     # python3 with z3-solver and sympy, a C compiler, Lean 4.24.0 (elan)
```

It builds six engines from `engine/c`, checks all 476 statements without Lean (110 false controls
must be refused), runs experiments E1 to E10, compares 614 Fortran cards with the C, censuses the
DO loops of all 65 units, then runs
`lake build` and writes `checks/axioms.txt`. `checks/run_checks.log` is the last full run.

## What the checks do and do not establish

- `lake build` establishes that each theorem follows from the Lean definitions.
- That the definitions say what the cards say rests on reading them side by side (each
  definition quotes its card), on `cards.py` for Fortran against C, and on the engine experiments.
- `prove.py` re-states every theorem by hand for Z3, sympy or exact evaluation: a second opinion
  on the statements that does not depend on Lean.
- Exact rationals stand in for IBM 360 reals and C floats; `D**1.6666667` is an unknown
  non-decreasing function; Newton convergence is measured, not proved. See the last sections of
  `FINDINGS.md`.

## Units

US customary (feet, seconds, cfs, inches per hour on the cards), because the 1971 cards are.

## License

MIT (see `LICENSE`). The 1971 program listing that `engine/src` transcribes and that the two crops
in `evidence/` come from is a U.S. EPA report (11024 DOC 10/71).

## AI use

Claude (Anthropic) did this work on 12 and 13 December 2026 under the direction of Robert E. Dickinson,
who asked for Lean proofs of the SWMM 1 code in both Fortran and C and supplied the engine
source, the listing and the book. Claude read the cards, wrote the Lean files, the Python
mirror and the checks, built the probe and one-trip variants of the engine, ran every check and
wrote the findings, then installed Lean 4.24.0, compiled the files and repaired the four proof
steps that failed. Bob is responsible for what is published.
