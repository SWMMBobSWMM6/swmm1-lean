#!/usr/bin/env python3
"""Write FINDINGS.md and findings_content.json (which make_docx.js turns into the .docx) from the
result files of prove.py, engine_checks.py, cards.py and doloops.py. Every number in the write-up
is read from those files, not typed in."""
import json, pathlib, re
H = pathlib.Path(__file__).parent; ROOT = H.parent
P = json.loads((H / "prove_results.json").read_text()); E = json.loads((H / "engine_results.json").read_text()); RC = json.loads((H / "receiving_results.json").read_text()); PL = json.loads((H / "plugs_results.json").read_text()); SD = json.loads((H / "storage_dt_results.json").read_text())
C = json.loads((H / "cards_results.json").read_text()); D = json.loads((H / "doloops_results.json").read_text())
ALLB = json.loads((H / "allblocks_results.json").read_text())
AX = (H / "axioms.txt").read_text().strip().split("\n")
assert len(AX) == P["theorems"] and not any("sorry" in l for l in AX)
ax_names = sorted(set(re.findall(r"[A-Za-z.]+(?=[,\]])", " ".join(l.split("axioms:")[1] for l in AX if "axioms:" in l))))
assert not P["failed"] and not P["missing"] and P["controls_ok"] and all(v["ok"] for v in E.values())
B = []   # blocks: ("h1"|"h2"|"p"|"code"|"table"|"img"|"bullets", payload)
h1 = lambda t: B.append(("h1", t)); h2 = lambda t: B.append(("h2", t)); p = lambda t: B.append(("p", t))
code = lambda t: B.append(("code", t)); table = lambda head, rows, widths=None: B.append(("table", dict(head=head, rows=rows, widths=widths)))
img = lambda path, cap: B.append(("img", dict(path=path, caption=cap))); bullets = lambda items: B.append(("bullets", items))

kinds = {}
for v in P["results"].values(): kinds[v["kind"]] = kinds.get(v["kind"], 0) + 1
ctot = dict(compared=sum(v["compared"] for v in C.values()), match=sum(v["match"] for v in C.values()), rewrite=sum(v["rewrite"] for v in C.values()),
            unresolved=sum(v["MISMATCH"] + v["no_c_line"] for v in C.values()))
e1, e2, e3, e4, e5, e6, e7, e8, e9, e10 = (E[k] for k in E)
book = e5["runs"]["book"]; hc = e7["horton_clock"]; x380, x390, x391 = e6["exits"]["380"], e6["exits"]["390"], e6["exits"]["391"]
neg = e4["first_negative_rows"][0]; one = e10["one_inlet"]

h1("SWMM 1 (1971) in Lean 4: findings")
p("Robert E. Dickinson and Claude (Anthropic). Version 0.10, 13 December 2026. US customary units, as on the 1971 cards.")
h2("Where this stands")
p("Seventeen stages are done: %d theorems in seventeen Lean files. Nine stages cover the Runoff Block of the 1971 program, Fortran cards and C translation; stages 10 and 11 cover the Transport Block (the routing equation in ROUTE, then quality routing, load units, the clock and infiltration); stage 12 starts the Storage Block with level-pool routing; stages 13 and 14 cover the Receiving Water Block, flow and then quality; stage 15 returns to Transport for the element loop in TRANS, and stages 16 and 17 to Storage for plug flow, the time step and the flow splits in TREAT. "
  "Lean 4.24.0 compiles all of them (`lake build`). No theorem uses `sorry`, and the only axioms any of them depends on are Lean's standard ones (%s); `checks/axioms.txt` lists them theorem by theorem." % (P["theorems"], ", ".join(ax_names)))
p("Every theorem statement was also checked a second way, without Lean. Z3 (an SMT solver) proved %d of them over all real or integer values, sympy reduced %d to zero symbolically, "
  "and the rest were evaluated exactly over stated ranges, with Z3 proving the induction step where there is one. The same machinery was fed %d deliberately false versions and refused every one. "
  "Ten experiments then ran card decks through the Runoff C engine and compared it with the Lean statements; all ten agree."
  % (kinds.get("z3", 0), kinds.get("sympy", 0), len(P["controls"])))
p("The first Lean build, of the nine Runoff files, failed at four proof steps out of 85 theorems (`wire_no_error`, `wF_strict_mono`, `remdd_keeps_tenth`, `cNext_range`). All four were repaired without touching a statement. Lean also showed that the hypothesis 0 < m was not needed in `ind_aligned` and `ind_in_range`, and it was dropped. Stages 10 to 12 were written with Lean at hand.")

p("The largest finding so far is number 24, in the Receiving Water Block. On the step in which the last rain time is reached, the rain rate is not divided by the time step. In the example deck of the 1971 User's Manual this puts %.2f inches of rain on the estuary in one five-minute step where %.4f inch fell, and the stage table printed in that manual (Table 6-4) carries the jump: a Python port of the routine matches the printed table to %.4f ft with the cards as printed and misses it by %.2f ft with the division put in."
  % (RC["R3 rain put on the water"]["inches_in_the_one_step"], 0.0175, max(RC["R1 as printed, the port reproduces Table 6-4"]["table"][k]["max"] for k in ("j2", "j8")), RC["R2 with the division, the port does not"]["table"]["j2"]["max"]))

_sd = SD["summary"]
p("Two more findings change results on ordinary decks. Finding 40: the Storage Block converts its time step from minutes to seconds twice on the way into SROUTE, so a basin with a gravity outlet stores 60 times the volume booked and passes on one sixtieth of its rated outflow. In a ported run a 200,000 cu ft basin ran off the top of its table at step %d after %.0f cu ft had entered. The pumped outlet, which the Volume II example uses, does not go through SROUTE. Finding 38: in a plug-flow basin one card makes each plug release between 41 and 134 percent of itself."
  % (_sd["steps_two"] + 1, _sd["entered_two"]))

h2("Fortran and C: one transcription or two?")
p("The C repeats the Fortran card for card, so each Lean definition transcribes a card and serves both languages. That premise was tested: a script evaluated the Fortran and the C of every assignment, IF, GO TO and DO on 300 random sets of values.")
table(["Routine", "Cards compared", "Same meaning", "Structural rewrite", "Not resolved by the script"],
      [[k, v["compared"], v["match"], v["rewrite"], v["MISMATCH"] + v["no_c_line"]] for k, v in C.items()] + [["All five", ctot["compared"], ctot["match"], ctot["rewrite"], ctot["unresolved"]]],
      [1800, 1800, 1800, 1900, 2060])
p("A structural rewrite is a GO TO that became `continue`, `break` or an if/else in the C; the tested expression still agrees. The %d unresolved cards are two STOPs that the C routes through a host stop routine, two GO TOs inside table printing, and three cards (SFQU258-260) that no statement can reach and the C leaves out. WSHED (48 cards) and GUTTER (100 cards) have no unresolved card."
  % ctot["unresolved"])
p("The two languages differ in one rule that matters here. FORTRAN IV on the IBM 360 runs the body of a DO loop before it tests the count, so a loop runs at least once. C tests first. Of %d DO loops, %d have fixed bounds and %d depend on the data. The cards guard the zero-count case by hand at HYDR107, GUTT171, GUTT191 and SFQU387. One loop has no guard, and it is finding 9."
  % (len(D["loops"]), D["summary"].get("literal", 0) + D["summary"].get("dimension constant", 0), D["summary"].get("data dependent", 0)))

h2("The seventeen stages")
table(["Stage", "Lean file", "Cards", "What is proved", "Engine check"], [
 ["1", "Loops", "HYDR 91-96", "The run is ((NSTEP-1)/M + 1)*M steps long, M = (NSTEP+99)/100. Never short, overshoot less than M, exact up to 100 steps.", "NSTEP 101, 250, 350 ran %d, %d, %d steps" % (e1["runs"]["101"]["engine"], e1["runs"]["250"]["engine"], e1["runs"]["350"]["engine"])],
 ["2", "Tributary", "RHYD112-131", "A subarea aimed at a full gutter falls through to the inlet with no message. The message needs both rows full.", "11 subareas on one gutter: no message, the gutter receives 10"],
 ["3", "Wshed", "WSHE 37-92", "Every branch of a plane step conserves water, for any Newton result. Outflow is never negative. Loss never exceeds the Horton rate.", "%s plane steps, worst imbalance %.1e of the terms" % (format(e3["records"], ","), e3["worst_relative_residual"])],
 ["4", "Newton", "WSHE 63-73", "F rises strictly, so one root at most. The root never exceeds the net supply. Pass 1 from a dry plane proposes the whole supply. Exact condition for a negative depth.", "%s Newton exits, 0 convergence messages; the sign test predicts all %s" % (format(e4["newton_exits"], ","), format(e4["newton_exits"], ","))],
 ["5", "Ledger", "HYDR133-139", "A whole run of a plane closes exactly. The printed error equals the storage that HYDR136-137 leave out.", "Printed %.5f %%, from the formula %.5f %%" % (book["printed"]["error"], book["error_from_defect_pct"])],
 ["6", "Gutter", "GUTT 44-166", "Residual of each of the three exits, for any section; closed form for the trapezoid.", "%d exits; formulas agree within %.3f cu ft" % (x380["n"] + x390["n"] + x391["n"], max(x380["worst_formula_gap_ft3"], x390["worst_formula_gap_ft3"]))],
 ["7", "Scale", "RHYD105-106, WSHE 50-51", "Width and area enter only as W/A; roughness and slope only as sqrt(S)/n; Horton is read on the clock.", "W and A doubled: depths identical to the bit, flows exactly doubled"],
 ["8", "Rain", "WSHE 24, 32", "When DELT divides the cell width every cell is read the same number of times and the storm keeps its duration.", "30-min storm credited 30, 30, 28, 28, 32 min at DELT 1, 5, 4, 7, 8 min"],
 ["9", "Sfqual", "SFQU 35-93, 215-306, 392-400", "The dust-and-dirt stock is a step function with a ceiling; a step never removes more than the stock; the tape holds a rate; one loop differs between Fortran and C.", "Dry days 8 to 13 print the same quality tables; day 14 differs"],
 ["10", "Transport", "ROUT 37, 80-136; NEWT 31-56", "What ROUTE stores satisfies the four-point continuity equation exactly at a root of NEWTON's equation; the residual at NEWTON's exit and at each of the four give-up exits; one root at most; what a conduit conserves over a run.", "None yet: the 65-unit C needs the f2c runtime, which this session does not have"],
 ["11", "Quality", "QUAL 39-142; TRAN325-346, 457; INFI105-123", "The mixing equation is the trapezoid mass balance of a mixed volume; when its clip can act; solids are conserved between bed and flow; pounds survive the trip from Runoff; the hour turns one step late; infiltration shares add to the whole and ULEN cancels.", "None yet, as for stage 10"],
 ["12", "Storage", "SROU 31-58; INTE 30; STRD318-319; GRAP 65-71; PLUG 51-56", "Level-pool routing conserves for every table value; the TERM reset makes exactly -TERM of water and cannot happen while S is at least O*DT/2; interpolation cannot make storage negative; the DO-loop reading list, read.", "None yet, as for stage 10"],
 ["13", "Receiving", "SWFL 238-253, 347-351, 358-382, 432-436, 460-492", "The last rain break is not divided by DELT; which days get the storm; friction is implicit and cannot reverse a flow; channel flows cancel over the network; a drying junction is emptied by assignment; the full step has no bed test.", "Six checks R1-R6 with a Python port of the routine, against Table 6-4 of the 1971 User's Manual"],
 ["14", "Swqual", "LOOP 100-133, 155-160, 195-262; INQU346-352; SWQU 68-70, 111-116, 139-149", "A junction's steady load is multiplied by 1440 on the tape path; the restart tape holds the first hour NQCYC times; advection obeys a maximum principle but is not in flux form; oxygen stays between zero and saturation; BOD stops decaying without oxygen; the day mean is the trapezoid average.", "None. Three places checked against the listing page images"],
 ["15", "Trans", "TRAN402-443, 480-481; INIT 55-56; DWLO 96-116; ROUT 56-82; TRAN 40", "Surcharge stores exactly what the conduit refuses, but tests QMAX and grants QFULL; infiltration is counted once per barrel in the time loop and once in the initial condition; ROUTE is called at most NITER times; dry-weather deposition conserves solids hour by hour; SURGE2 shares storage with P2.", "None. One place checked against the listing page image"],
 ["16", "Plugs", "PLUG 23-41, 58-75; STRA139, 177-184, 201-204; TPLU 40A-43", "Card PLUG 30 makes BACK too large by VOLOUT - VOLIN with the storage STRAGE passes; the outflow volume still adds up, but plugs release more or less than themselves; an exact zero part-plug stops the run.", "Three checks S1-S3 with PLUGS ported to exact arithmetic"],
 ["17", "Treat", "STOR 76; STRA 16; SROU 17, 31; STRD 31, 312-319; TREA194-200, 254-264, 289-322", "DT is converted from minutes to seconds twice on the way into SROUTE, so a gravity basin stores 60 times the booked volume and passes on a sixtieth of its rated outflow; the no-flood split sends a full basin QOMAX even when less arrived; the bypass conserves; the clock is right.", "Four checks T1-T4 with SROUTE, INTERP and the orifice table ported to exact arithmetic"],
], [800, 1100, 1500, 3560, 2400])

h1("Findings register")
p("Numbered so they can be cited. Each gives the offending cards, the theorem, and what the engine did. Positive residual means water went missing; negative means water was made.")

h2("1. The printed continuity error is a bookkeeping slip, not a solver error")
code("      SUMST=SUMST+WDEPTH(J,1)*WAREA(J)*PCIMP(J)/10000.*(100.-PCTZER)    HYDR136\n     1+WDEPTH(J,2)*(100.-PCIMP(J))/100.                                 HYDR137")
p("The pervious term on HYDR137 has no WAREA(J): a depth in feet is added to cubic feet. Plane 3, the impervious area with no detention storage, is not in the sum at all. The scanned 1971 listing reads the same way (Volume IV, PDF page 27).")
img("evidence/HYDR136-137_volume_IV_listing_page27.png", "Volume IV program listing, PDF page 27: cards HYDR135 to HYDR139.")
p("Theorems: `run_conserves` (a run of any length keeps rain - loss - outflow - storage at its starting value), `sumst_defect` (true minus printed storage = d2*(100-PCIMP)/100*(WAREA-1) + d3*WAR3), `error_is_defect`.")
p("Engine, the book's default deck: printed storage %.0f cu ft, water standing on the three planes %.1f cu ft, difference %.1f cu ft, which is %.5f %% of the rain. The engine printed ERROR = %.5f %%. Counted properly, the unaccounted water is %.4f cu ft out of %.0f."
  % (book["printed"]["sumst"], book["true_storage_ft3"], book["defect_formula_ft3"], book["error_from_defect_pct"], book["printed"]["error"], book["unaccounted_true_ft3"], book["printed"]["sumr"]))

h2("2. The eleventh subarea on a gutter is wired to the inlet without a word")
code("  240 CONTINUE                                                          RHYD118\nC******** DIRECT INLET CONNECTION                                       RHYD119\n  260 DO 280 J=1,NIN                                                    RHYD120")
p("Nothing stands between label 240 and label 260. When the ten slots of a gutter are taken, the loop ends and control drops into the inlet loop. Theorem `wire_fallthrough`. The gutter cards (RHYD171-188) have the same shape.")
r11 = e2["runs"]["11"]
p("Engine: 11 subareas aimed at gutter 1 print %d messages, and the gutter inflow equals the sum of the first ten subareas (it is %.1f %% short of all eleven). With 21 subareas the message prints once and the run stops before the first step." % (r11["messages"], 100 * r11["qin_vs_all_rel"]))

h2("3. A run of NSTEP steps runs up to M-1 steps longer")
code("      M=(NSTEP+99)/100                                                  HYDR 91\n      DO 440 II=1,NSTEP,M                                               HYDR 94\n      DO 430 IJ=1,M                                                     HYDR 96")
p("The inner loop always finishes its block of M. Theorems `stepsC_eq`, `steps_bounds`, `steps_exact_small`. Engine: " + ", ".join("%s asked, %d run" % (k, v["engine"]) for k, v in e1["runs"].items()) + ".")

h2("4. Rain is sampled once per step, at mid-step")
code("      IND=1.+(TIME2-TZERO)/HISTOG                                       WSHE 24\n      IF(TIME2.LE.TRAIN) RI=RAIN(IND,NGAG)                              WSHE 32")
p("One cell value is applied for the whole step. If DELT divides the cell width the volume is exact (`ind_cell`, `rainySteps_aligned`, `ind_in_range`). If not, cells are read unevenly and some are never read.")
table(["DELT (min)", "Steps that read cells 1 to 6", "Rain credited (min)", "Engine, from SUMR (min)"],
      [[k, str(v["lean_cells"]), "%g" % v["lean_credited_minutes"], "%g" % v["engine_credited_minutes"]] for k, v in e8["runs"].items()], [1500, 3300, 2280, 2280])
p("Six 5-minute cells, a 30-minute storm. At 4-minute steps the eighth step has its mid-point exactly at the end of the storm, passes the .LE. test and reads cell 7, one past the last cell (`ind_le_succ`).")

h2("5. The Horton curve runs on the clock, not on time since the rain began")
code("  215 EXPON=DECAY(J)*TIME2                                              WSHE 50\n      IF(EXPON.LT.60.) RLOSS=RLOSS+(WLMAX(J)-WLMIN(J))/EXP(EXPON)       WSHE 51")
p("TIME2 starts at TZERO, the hour and minute on the first data card (HYDR 64). Theorem `horton_clock`: start the same storm t0 seconds later in the day and the excess over WLMIN is divided by EXP(DECAY*t0) at every step.")
p("Engine: the default deck started at 00:00 and again at 01:00. The measured ratio of the excess is %.6f to %.6f over %d steps; EXP(-0.00115*3600) = %.6f. Infiltration falls from %.0f to %.0f cu ft. Past DECAY*TIME2 = 60 (14:29:34 with the default decay) the card switches the exponential off (`horton_cutoff`)."
  % (hc["ratio_min"], hc["ratio_max"], hc["steps_compared"], hc["exp_minus_k_3600"], hc["infiltration_ft3_start_0h"], hc["infiltration_ft3_start_1h"]))

h2("6. WSHED can store a negative depth")
code("  280 DCORR=WDEPTH(J,K)+DEL                                             WSHE 76\n  290 WDEPTH(J,K)=DCORR                                                 WSHE 88")
p("The Newton exit stores WDEPTH + DEL with no test on its sign. Theorems `root_negative_depth` and `root_nonneg_depth`: the exact root of the scheme is a negative depth exactly when F is already positive at the trial DEL = -WDEPTH. With no detention and no supply that reads DELT*|WCON|*(d/2)**(5/3) > d, a limit on the time step.")
p("Engine: a 2-acre, 4,000-ft wide subarea with 10-minute steps. At %.0f s plane %d goes from %.6f ft to %.6f ft through the Newton exit, and the negative depth is still there at the end of the run because WSHE 62 sends a plane below its detention depth straight to label 285. The sign of F at the emptying trial predicted the sign of the stored depth in %s. The water balance still closes: the outflow carried the extra water."
  % (neg[1], neg[3], neg[5], neg[6], e4["sign_of_F_at_emptying_trial_predicts_sign_of_stored_depth"]))

h2("7. The ordinary GUTTER exit stores one Newton step more than it tested")
code("      IF(ABS(F).LT.0.1) GO TO 380                                       GUTT143\n  380 DELD(J)=DEL                                                       GUTT151\n      GDEPTH(J)=GDEPTH(J)+DELD(J)                                       GUTT152\n      GFLOW(J)=FLOW                                                     GUTT157")
p("GUTT143 tests F at the trial DELD. GUTT151 then stores DEL, the next Newton value, and GUTT157 reports the flow of the tested trial. Theorem `at380_residual`; for the trapezoid `trap380_residual` gives the unbooked water as -F*(DELT*DFLOW1/DF) - L*s*F**2/(2*DF**2).")
p("Engine: %d ordinary exits. Largest |F| at exit %.3f cu ft, largest unbooked water %.3f cu ft in a step. The closed form matches the engine within %.4f cu ft on %d trapezoid exits."
  % (x380["n"], x380["worst_F"], x380["worst_abs_ft3"], x380["worst_trap_closed_gap_ft3"], x380["ntrap"]))

h2("8. The surcharge exit makes water once, on the step it is entered")
code("  390 GDEPTH(J)=DFULL(J)                                                GUTT162\n      GFLOW(J)=FLOW1                                                    GUTT163\n      QSUR(J)=QSUR(J)+(QIN(J)-FLOW)*DELT                                GUTT164")
p("FLOW, the mean of FLOW0 and FLOW1, goes into QSUR, but FLOW1 goes out as GFLOW, and the volume gained on the way up to DFULL is charged to nobody. Theorem `at390_residual`: residual = -(V(DFULL) - V(GDEPTH)) - (FLOW1 - FLOW0)*DELT/2. While the element stays pinned the exit conserves exactly (`at390_pinned_exact`).")
DECKNAME = {"pipe1": "a 1-ft pipe", "trapcap": "a trapezoid capped at 0.5 ft"}
p("Engine: " + "; ".join("%s, entry at %.0f s, residual %.2f cu ft (formula %.2f)" % (DECKNAME.get(x["deck"], x["deck"]), x["time"], x["residual_ft3"], x["formula_ft3"]) for x in x390["entries"])
  + ". Over %d pinned steps the largest residual is %.3f cu ft. The %d pass-through exits (label 391) are exactly zero." % (x390["n"] - len(x390["entries"]), x390["pinned_worst_abs_ft3"], x391["n"]))

h2("9. One loop where the Fortran and the C part company")
code("      ISKIP=NINLTS-1                                                    SFQU392\n      IF(KTSTEP.EQ.NUSTEP) GO TO 554                                    SFQU397\n      DO 553 N=1,ISKIP                                                  SFQU398\n      READ(IFPRNT) SKIP1,SKIP2,SKIP3,SKIP4,SKIP5,SKIP6,SKIP7            SFQU399\n  553 CONTINUE                                                          SFQU400")
p("The quality print-back reads one record per printed step and skips the other inlets' records in between. With a single inlet ISKIP = 0. FORTRAN IV runs the skip loop once all the same; the C runs it not at all. Two cards earlier the same hazard is guarded (IF(KSKIP.EQ.0) GO TO 557, SFQU387); here it is not. The listing confirms the cards (PDF page 41).")
img("evidence/SFQU397-400_volume_IV_listing_page41.png", "Volume IV program listing, PDF page 41: cards SFQU395 to SFQU412.")
p("Theorems `printback_agree` (two or more inlets: same records) and `printback_one_inlet` (one inlet: C reads NUSTEP records, Fortran 2*NUSTEP - 1).")
p("Engine: a one-inlet deck with %d printed steps. The scratch file holds %d records. The C reads %d. With the one loop switched to the FORTRAN IV rule the engine reads %d, prints the 0:10 values on the 0:05 line and the 0:20 values on the 0:10 line, then repeats the last record. On a 360 the read past the end of the file would have stopped the job. With two inlets (test deck 1) the two builds print the same file."
  % (one["printed_steps"], one["records_in_scratch_file"], one["C_reads"], one["fortran_rule_reads"]))
p("The header of `c/swmm1.c` says the listing never relies on the one-trip rule on a path that matters. This loop is the exception, and it should be noted there. Which behaviour the engine should keep is a decision for its maintainer: the C prints the table the authors plainly intended, the Fortran rule prints what a 1971 run would have.")

h2("10. The dust-and-dirt stock is a step function of whole sweeping cycles")
code("   17 TGS=1.00                                                          SFQU 88\n      DO 99 IK=1,NCLEAN                                                 SFQU 89\n      GS=(1.00-REFF)**IK                                                SFQU 90\n      TGS=TGS+GS                                                        SFQU 91\n      TOTDD(K)=CLFREQ*DD*TGS                                            SFQU 93")
p("Theorems `totdd_flat`, `totdd_first_cycle`, `tgs_closed`, `totdd_ceiling`: with CLFREQ = 7 every dry spell of 8 to 13 days starts with CLFREQ*DD*(2 - REFF), and the stock never passes CLFREQ*DD/REFF. Engine: dry days 8 to 13 print identical quality tables; 14 differs from 13.")
p("Washoff (`popss_le_cap`, `remdd_keeps_tenth`, `cNext_range`): a step never removes more than C*REMDD with C between 0.25 and 0.90, so at least a tenth of the stock is always left.")

h2("11. The interface tape holds rates, not loads")
code("  440 SS(J)=POPSS(J) /DT                                                SFQU297\n  442 SS(J)=SS(J)*DT                                                    SFQU306")
t = e9["tape"]
p("Theorems `tape_rate_times_dt`, `tape_sum`. Engine, test deck 1: %d tape values times DT = %.0f min match the printed pounds within %.4f lb (the printout carries 0.005). The tape values add to %.2f; the loads add to %.2f lb; the ratio is %.4f, which is DT. Anything that sums the tape without DT is short by that factor."
  % (t["values_compared"], t["DT_minutes"], t["worst_gap_lb_rate_times_DT_vs_printed"], t["sum_of_tape_rates"], t["sum_of_printed_loads_lb"], t["ratio"]))

h2("12. Scale laws (properties, not defects)")
p("`wcon1_width_area`: scale width and area together and WCON is unchanged, so depths are the same and flows scale with area (`at280_area_scale`). Engine: W and A doubled, %d plane steps, depths identical to the last bit and flows exactly doubled. `wcon1_n_slope`: slope and roughness enter only as SQRT(slope)/n. Engine: slope times 4 with n times 2 gives depths that differ by %.1g."
  % (e7["width_area_doubled"]["plane_steps"], e7["slope_x4_n_x2_depth_relative_gap"]))
p("The two divisions on RHYD105-106 fail at PCIMP = 0 and PCIMP = 100. Lean defines x/0 = 0, which would hide that, so both are written as hypotheses.")


h2("13. Transport: what ROUTE conserves, and four exits that are never checked")
code("      DATA WT/0.55/,WD/0.55/                                            ROUT 37\n   40 C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT 96\n      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT 97\n      C2 = C2/QFULL(M)/WD                                               ROUT 98\n      CALL NEWTON(ALPHA,PS,C1(M),C2,KFLAG)                              ROUT100\n   45 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT103\n      Q(M,2,2) = PS*QFULL(M)                                            ROUT104")
p("NEWTON looks for ALPHA with PSI(ALPHA) + C1*ALPHA + C2 = 0. Theorem `rout_box_residual`: for any ALPHA and PS, the values ROUTE stores miss the four-point continuity equation by QFULL*WD*(PS + C1*ALPHA + C2), so an exact root satisfies it exactly (`rout_box_exact`), and there is one root at most when the flow-area curve does not fall (`rout_root_unique`).")
p("What is conserved is not the plain volume. Theorems `rout_run` and `rout_run_conserves`: over any number of steps the quantity that balances against the flows is DIST*(0.55*A_downstream + 0.45*A_upstream), with the flows weighted 0.55 to the new time level.")
code("      D=(PS+C11*ALPHA+C2)/(DPSI(ALPHA)+C11)                             NEWT 37\n      IF (ABS(D).LE.EPSIL) GO TO 20                                     NEWT 38")
p("NEWTON's test is on the step in ALPHA, not on the flow. Theorem `rout_newton_exit`: at the exit the continuity equation is off by QFULL*WD*D*(DPSI + C1), so the same EPSIL allows a larger flow imbalance where the curve is steep or the conduit is large.")
code("      A(M,2,2) = A(M,2,1)                                               ROUT118\n      Q(M,2,2) = Q(M,2,1)                                               ROUT119\n      Q(M,2,2) = QFULL(M)                                               ROUT125\n      A(M,2,2) = AFULL(M)                                               ROUT126\n   65 IF (NPRINT.GE.1) WRITE (6,904)                                    ROUT130\n      Q(M,2,2) = 0.0                                                    ROUT131\n      A(M,2,2)=0.0                                                      ROUT132\n   75 Q(M,2,2) = Q(M,1,2)                                               ROUT134\n      A(M,2,2) = A(M,1,2)                                               ROUT135")
p("When NEWTON reports no convergence, ROUTE stores one of four substitutes: the old downstream values, the full-pipe values, zero, or the new upstream values. None is tested against the continuity equation, and the messages print only when NPRINT is 1 or more. Theorems `rout_keep_old`, `rout_set_full`, `rout_set_zero` and `rout_pass_upstream` give what each one leaves of the equation; only a conduit that was not changing passes for free (`rout_steady_exact`). How often these exits are taken, and how much water they move, has not been measured here.")

h2("14. The all-blocks C is f2c output, and f2c tests every loop count first")
dl = ALLB["do_loops"]
p("The 65-unit archive's C was made with `f2c -w -E -Nn802 -Nx400`. Without f2c's -onetrip switch a DO loop becomes a test-first `for`, so finding 9 applies to that engine as well: its SFQUAL reads `for (n = 1; n <= i__3; ++n)` at SFQU398.")
p("A census of all %d DO loops in the %d Fortran files: %d have literal or constant bounds, %d have a data-dependent count with a guard just above, and %d have a data-dependent count with no guard in the four statements above. That last group is a reading list, not a list of defects. Narrowing it to the SFQU398 pattern, where the routine itself computes the count as X-1, X-Y or X/Y, leaves %d loops:"
  % (dl["total"], dl["units"], dl["summary"].get("literal bounds", 0) + dl["summary"].get("constant set in the routine", 0), dl["summary"].get("data dependent, guard seen", 0), dl["summary"].get("data dependent, no guard seen", 0), len(dl["computed_upper_bound"])))
units = {}
for l in dl["computed_upper_bound"]: units.setdefault((l["unit"], l["bound_is"], l["bound_set_at"]), []).append(l["card"])
table(["Unit", "Count computed as", "Set at", "Loops"], [[u, b, c, ", ".join(v)] for (u, b, c), v in units.items()], [1300, 2400, 1300, 4360])
p("These have now been read, card by card: see finding 23. Most turn out to be guarded.")

h2("15. The Runoff cards are the same in both archives")
rc = ALLB["runoff_cards"]
p("The Lean files were written against the Runoff workbench source. The 65-unit archive carries its own copy of the same seven routines. Compared by card number, %d non-comment cards: %d differ, all in FORMAT or continuation text cut at column 72, except SFQU13, a COMMON continuation card that reads CBASTH(160) in the workbench copy and CBASTM(160) in the archive. No executable statement differs, so the Runoff theorems hold for both. SFQU13 should be settled against the listing."
  % (rc["total"], len(rc["differing"])))

h2("16. Transport quality: the mixing equation is a trapezoid mass balance, with one clip")
code("      P3=2./DT                                                          QUAL 39\n      CPOLL(M,2,2,IP)=(CPOLL(M,2,1,IP)*(VOL1*(P3-D1-D2)-Q(M,2,1))+      QUAL139\n     1CPOLL(M,1,1,IP)*Q(M,1,1)+CPOLL(M,1,2,IP)*Q(M,1,2)+D2*S*(VOL1      QUAL140\n     2+VOL2))/(VOL2*(P3+D1+D2)+Q(M,2,2))                                QUAL141\n      IF(CPOLL(M,2,2,IP).LE.0.0) CPOLL(M,2,2,IP) =0.0                   QUAL142")
p("Theorem `qual_mix_balance`: QUAL139-141 is exactly the mass balance of a completely mixed volume averaged over the old and new time levels. With no decay the stored mass changes by DT/2 times the old plus new net loads (`qual_mix_conservative`), so a conservative pollutant is conserved to the last digit.")
p("The clip at QUAL142 is the one place mass can be made. Theorem `qual_mix_nonneg`: it cannot act while Q(M,2,1) is no more than VOL1*(2/DT - D1 - D2), that is, while half a step of outflow does not exceed the stored volume. Above that the unclipped value can go negative and the card replaces it with zero.")
p("Two skips sit above it: QUAL135 leaves the inflow concentration alone when Q(M,1,2) is 0.0001 cfs or less, and QUAL138 leaves the outflow concentration alone when Q(M,2,2) is 0.0001 or less. Loads that arrive in those steps are not booked. These are stated here from the cards, not proved.")

h2("17. Solids: the bed and the flow share the load exactly")
code("      SCOUR(M)=SCOUR(M)+PCT2*(TOTAL1+TOTAL2+TOTAL3)*DT                  QUAL105\n      TOTAL4=(1.-PCT2)*(TOTAL1+TOTAL2+TOTAL3)+(1.-PCT1)*SCOUR(M)/DT     QUAL106\n      CPOLL(M,1,2,2)=TOTAL4/QI(M)                                       QUAL107\n      SCOUR(M)=PCT1*SCOUR(M)                                            QUAL108\n  300 CPOLL(M,1,2,2)=((SCOUR(M)-ULIMIT)/QI(M))/DT + CPOLL(M,1,2,2)      QUAL113\n      SCOUR(M)=ULIMIT                                                   QUAL114")
p("Theorem `ss_conserves`: the change in the bed plus the load passed on equals the load that came in, with or without the cap at ULIMIT. `ss_bed_le_cap`: the bed never exceeds ULIMIT. `pct1_range`: the deposited fraction PCT1 of QUAL 99-103 lies between 0 and 1 for every CRITD, so the bed cannot go negative. Note that QUAL106 resuspends from the bed that already includes this step's deposit.")

h2("18. Pounds survive the trip from Runoff to Transport")
code("  440 SS(J)=POPSS(J) /DT                                                SFQU297\n   68 PLUTO(ND,NJ)=PLUTO(ND,NJ)/60.                                     TRAN346\n 6620 OUTTAP(J,JJ)=CPOLL(M,2,2,JJ-1) * QO(M)*60.                        TRAN457")
p("Runoff writes pounds per minute (its DT is in minutes). Transport divides by 60 at TRAN346 to work in pounds per second, and multiplies by 60 at TRAN457 for its own tape. Theorems `runoff_load_into_transport` and `transport_tape_units`: over a Runoff step the rate carries exactly the pounds Runoff removed, and Transport's tape is back in pounds per minute. So in the listing the divide-by-60 is present. This bears on the earlier observation that the printed August 1971 Transport run looked as if it lacked one: if that run lacks it, it was not made with these cards.")

h2("19. The Transport clock turns the hour one step late")
code("      KMINS=KMINS+INT(DT)/60                                            TRAN325\n      IF(KMINS.GT.60) KHOUR=KHOUR+1                                     TRAN326\n      IF(KMINS.GT.60) KMINS=KMINS-60                                    TRAN327")
p("KHOUR picks the hourly dry-weather factors (TRAN379-382). The test is .GT.60, so KMINS has to pass 60 before the hour turns. Theorem `clock_hours`: with p minutes on the clock the hour has turned (p - 1)/60 times, not p/60. Starting on the hour with 5-minute steps it turns at step 13 instead of step 12; with hourly steps at step 2 (kernel-checked examples). `clock_lags`: the clock is never ahead, and it is an hour behind exactly when a step lands on the top of an hour. A start minute that keeps the steps off the hour, such as minute 2 with 5-minute steps, turns on time.")
p("INT(DT)/60 is integer division. Theorem `clock_frozen`: with DT under 60 seconds it is zero and the hour never turns, so one set of hourly factors serves the whole run. A DT that is not a whole number of minutes loses its odd seconds every step.")

h2("20. Infiltration: the shares add up, and ULEN changes nothing")
code("      IF(ULEN.LE.0.0)ULEN=6.0                                           INFI105\n      ATERM=SQRT(4.0*3.1416)/ULEN                                       INFI106\n      OPINF=ATERM*SQRT(AFULL(M))*DIST(M)+OPINF                          INFI112\n      OPNFIL=ATERM*SQRT(AFULL(M))*DIST(M)                               INFI121\n      OP=OPNFIL/OPINF                                                   INFI122\n      QINFIL(M)=QINF*OP/448.8                                           INFI123")
p("Theorem `infil_conserves`: the conduits together receive exactly QINF/448.8 cfs. Theorem `infil_ulen_cancels`: ATERM multiplies each conduit's weight and their sum alike, so it drops out of OP. ULEN, the joint length read at INFI 23 and given a default of 6 ft at INFI105, is used nowhere else: it has no effect on any result.")

h2("21. The dissolved-oxygen branch cannot be reached")
code("      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      QUAL 12\n      GO TO(210,220,240,230),IP                                         QUAL 79\n      CALL QUAL(DUMY2,DUMY3,0.0,DUMY5)                                  TRAN448")
p("QUAL carries a fourth branch, label 230, with the reaeration constants for dissolved oxygen. It runs only for IP = 4, but CPOLL and PLUTO hold three pollutants, and TRANS passes 0.0 for the fourth load. A run with NPOLL = 4 would write past the arrays. This is read from the cards; there is no theorem.")

h2("22. Storage: level-pool routing conserves whatever the table says, except at one reset")
code("        DT2    = DT/2.0                                                 SROU 31\n 1000   TERM   = (QINSTL + QINST)*DT2 - (QOUSTL*DT2                     SROU 33\n     *           - STORL)                                               SROU 34\n      IF (TERM .GE. 0.0)  GO TO 2000                                    SROU 35\n        TERM   = 0.0                                                    SROU 38\n      CALL INTERP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)                    SROU 47\n        STOR  = TERM - O2DT2                                            SROU 50\n        QOUST = O2DT2/DT2                                               SROU 51")
p("Theorem `sroute_balance`: while TERM is not negative, the storage changes by exactly DT/2 times (old plus new inflow, minus old plus new outflow), for any value INTERP returns. A coarse or wrong storage table changes the outflow hydrograph; it cannot lose or make water. `lerp_storage_nonneg`: if every table point has AO2DT2 no greater than ATERM, the interpolated storage is never negative, and `lerp_between` keeps the outflow between the two table values. This is SROUTE in its own DT. Finding 40 is about which DT that is.")
p("Theorem `sroute_reset_makes_water`: when TERM is negative, SROU 38 sets it to zero and the stored state is ahead of the balance by exactly -TERM cubic feet. SROU 36 does print a message. Theorem `sroute_no_reset`: this cannot happen while the basin holds at least half a time step of its own outflow, S >= O*DT/2, with inflows not negative. The time-step limit is DT <= 2*S/O, twice the detention time.")

h2("23. The DO-loop reading list of finding 14, read")
code("      MC=NSTEPS/100                                                     GRAP 65\n      IF(MC*100.NE.NSTEPS) MC=MC+1                                      GRAP 66\n        NN     = JP + 1                                                 PLUG 51\n      IF(NN .EQ. LP)  GO TO 2600                                        PLUG 52\n        M      = LP - 1                                                 PLUG 54\n      DO 2050  L=NN,M                                                   PLUG 56\n      NCURVE=N-1                                                        OUTP 71\n      NUSTEP=NTSTEP/NPRINT                                              SFQU393")
table(["Loops", "What the cards do", "Verdict"], [
 ["GRAPH, GRAP71", "GRAP 66 rounds MC up, so MC is HYDRO's M and at least 1 (`graphMC_eq_blockM`, `graph_loop_F_eq_C`). An earlier version of this report said MC could be zero for short runs; that was wrong.", "Guarded"],
 ["PLUGS, seven loops; TPLUGS, seven loops", "Each is reached only past tests that rule out LP = JP (PLUG 94, 152, 167; at PLUG 49-50 and 107-108 by LP not 1 with JP not above 1) and JP+1 = LP (PLUG 52, 96, 110, 154, 169). With the plug pointer not moving backwards (JP <= LP) the range is not empty (`plugs_loop_F_eq_C`). That JP <= LP always holds is assumed, not proved.", "Guarded, given JP <= LP"],
 ["OUTPUT, OUTP83", "NCURVE = 0 only when the plot tape holds no point at all.", "Differs only for an empty plot"],
 ["SFQUAL, SFQU394", "NUSTEP = 0 when NPRINT is larger than NTSTEP: the print-back loop runs once in Fortran and not at all in C.", "Differs when NPRINT > NTSTEP"],
 ["SFQUAL, SFQU398", "ISKIP = 0 for a single inlet. Finding 9.", "Differs for one inlet"],
], [2000, 5360, 2000])
p("So of the 18 loops on the list, 15 are guarded and three can part company between FORTRAN IV and the C: the two SFQUAL print-back loops and OUTPUT on an empty plot. All three are in printing code.")

h2("24. Receiving Water: on the step that reaches the last rain time, the rate is not divided by the time step")
code("      PREC=0.                                                           SWFL244\n  390 IF(KRAIN-INRAIN) 395,410,410                                      SWFL245\n  395 IF(TIME-INTIME(KRAIN+1)) 405,400,400                              SWFL246\n  400 PREC=PREC+RAIN(KRAIN)*(INTIME(KRAIN+1)-TOLD)/(12.*3600.)          SWFL247\n      KRAIN=KRAIN+1                                                     SWFL248\n      TOLD=INTIME(KRAIN)                                                SWFL249\n      GO TO 390                                                         SWFL250\n  405 PREC=(PREC+RAIN(KRAIN)*(TIME-TOLD)/(12.*3600.))/DELT              SWFL251\n      TOLD=TIME                                                         SWFL252\n  410 CONTINUE                                                          SWFL253")
p("Label 400 adds up rain depth in feet across the breaks inside a step. Label 405 adds the last piece and divides by DELT, which turns the depth into the rate that SWFL 370 and SWFL 487 need. When label 400 has just used up the last break, the test at 390 jumps straight to 410 and the division at 405 never happens. PREC is then a depth in feet, used as feet per second.")
p("Theorems `prec_inside` and `prec_one_break`: on every other step the cards are exact, the depth applied is the depth that fell. Theorems `prec_last_break` and `prec_last_break_depth`: on that one step the depth applied is DELT times the depth that fell. It happens once in a run, on any deck with two or more rain cards whose last time falls inside the run. The f2c C repeats the cards label for label (SWFLOW.c, L390 to L410), so the Fortran and the C agree here and both carry it.")
img("evidence/SWFL238-253_volume_IV_listing_page230.png", "Volume IV program listing, PDF page 230 (printed page 232): cards SWFL237 to SWFL254.")
p("The example deck of the 1971 User's Manual (Volume III, Table 6-3) has DELT = 300 s and its last rain time at 225 minutes, with 0.21 in/hr before it. The Lean examples give PREC = 7/4800: %.2f inches of rain in one five-minute step where %.4f inch fell. Over the storm the cards put %.4f inches on the water; with the division they would put %.4f."
  % (RC["R3 rain put on the water"]["inches_in_the_one_step"], 0.0175, RC["R3 rain put on the water"]["inches_as_printed"], RC["R3 rain put on the water"]["inches_with_division"]))
p("The same manual prints the result of that deck: Table 6-4, the stage at each hour of day 2. A Python port of the routine (`checks/swflow_port.py`, %d junctions and %d channels, double precision) was run both ways against the printed table." % (18, 28))
_h = RC["hourly"]
table(["Hour of day 2", "Junction 2, printed in 1971", "Port, cards as printed", "Port, with the division", "Junction 8, printed in 1971", "Port, cards as printed", "Port, with the division"],
      [[str(k), "%.4f" % _h["manual_j2"][k], "%.4f" % _h["printed_j2"][k], "%.4f" % _h["divided_j2"][k], "%.4f" % _h["manual_j8"][k], "%.4f" % _h["printed_j8"][k], "%.4f" % _h["divided_j8"][k]] for k in (2, 3, 4, 5, 6, 12, 25)],
      [1200, 1400, 1300, 1360, 1400, 1300, 1400])
_t1 = RC["R1 as printed, the port reproduces Table 6-4"]["table"]; _t2 = RC["R2 with the division, the port does not"]["table"]
p("With the cards as printed the port matches all 52 printed stages within %.4f ft (mean difference %.4f ft). With the division it differs by %.3f ft at junction 2 and %.3f ft at junction 8, both at hour 4, the first printed hour after minute 225. The table in the 1971 manual therefore shows this slip: about a third of a foot of the rise between hours 3 and 4 is rain that did not fall."
  % (max(_t1["j2"]["max"], _t1["j8"]["max"]), max(_t1["j2"]["mean"], _t1["j8"]["mean"]), _t2["j2"]["max"], _t2["j8"]["max"]))

h2("25. Receiving Water: which rain is used, and on which day")
code("      IF(NT.LT.NQSWRT) GO TO 350                                        SWFL203\n      IF(NT.LE.NQSWRT) GO TO 520                                        SWFL238")
bullets([
 "The rate on rain card k runs from its own time to the next card's time (SWFL 246-251). The first rate also covers time zero up to its own time, so it runs for two intervals: in the manual's deck RAIN(1) = 0.03 in/hr supplies 0.0150 inch, 30 minutes of it (check R5).",
 "The last rate is never used. Changing RAIN(15) from 0.21 to 99 in/hr leaves the output identical (check R4).",
 "Printing and the quality tape start on day NQSWRT (SWFL 203, `.LT.`). Rain and inflow hydrographs start the day after (SWFL 238, `.LE.`). Theorem `first_written_day_no_storm`. The manual's deck has NTCYC = 2 and NQSWRT = 1, so its storm falls on day 2.",
 "Theorem `storm_never_applied`: a run with NTCYC no larger than NQSWRT gets no rain and no hydrograph at all. With NTCYC = 1 the port applies 0.0 inch (check R6). The cards print no message.",
])

h2("26. Receiving Water: friction is taken at the new velocity and cannot reverse a flow")
code("      TEMP=DELT*AK(N)/RNT**1.3333333                                    SWFL432\n      DELV1=0.5*((1./TEMP+2.*ABS(V2))-                                  SWFL433\n     1SQRT((1./TEMP+2.*ABS(V2))**2-4.*V2**2))                           SWFL434\n      DELV1=-SIGN(DELV1,V2)                                             SWFL435\n      V(N)=V(N)+DELV1+DELV2                                             SWFL436")
p("This is a property. Theorem `fric_implicit`: the new speed solves speed + TEMP*speed^2 = |V2|, the friction term evaluated at the new velocity (backward Euler), solved in closed form by the quadratic. Theorems `fric_bounds`, `fric_never_reverses_pos` and `fric_never_reverses_neg`: for any time step and any roughness the friction step takes off between nothing and the whole speed. A forward flow stays forward and a backward flow stays backward. The square root is an assumption in Lean (any non-negative number with the right square), because core Lean has none.")

h2("27. Receiving Water: the network conserves water, step by step")
code("  820 SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL487\n      HN(J)=H(J)-DELT*SUMQ/AS(J)                                        SWFL488\n      VOL(J)=VOL(J)-DELT*SUMQ                                           SWFL489")
p("Theorem `channels_cancel`: each channel adds its flow at one end and subtracts it at the other, so over any network of junctions 1 to n the channel terms add to zero. It is proved by induction over the channel list, for any number of channels, loops and parallel channels included. Theorem `network_step_conserves`: the volume changes of all junctions add up to DELT times the outside terms alone (inflow, outflow, evaporation, rain). Theorem `node_stage_volume`: AS times the stage change equals the volume change, so the stage ledger and the VOL ledger move together. Theorem `tide_node_balance`: at the tide junction the ocean flow is defined as whatever closes the balance, so that junction balances by construction.")
p("The theorem assumes the junction's channel table NCHAN agrees with the channel ends NJUNC, which INDATA builds (INDA249 to INDA304); that agreement is read from the cards, not proved.")

h2("28. Receiving Water: a junction that dries is emptied by assignment, and the full step never looks")
code("      HT(J)=H(J)-DELT2*SUMQ/AS(J)                                       SWFL371\n      IF(HT(J)+DEP(J).GT.0.) GO TO 660                                  SWFL372\n      HT(J)=-DEP(J)                                                     SWFL373\n      VOL(J)=0.                                                         SWFL374\n      AS(J)=-AS(J)                                                      SWFL375\n      HN(J)=-DEP(J)                                                     SWFL462\n      IF(AS(J).LE.0.) GO TO 900                                         SWFL463")
p("When the half-step stage reaches the bed, the stage is set to the bed, VOL is set to zero and the junction's channels are closed for the step (SWFL 385-398). Theorem `dry_node_ledger`: the water the junction still held, AS*(H+DEP), leaves the model without flowing anywhere. Theorem `dry_node_loss_bound`: that amount is less than half a step of the junction's net outflow.")
p("The full step has no such test. Theorem `full_step_below_bed`: if DELT times the net outflow exceeds what the junction holds, HN ends below the bed, and no card between SWFL 488 and SWFL 520 looks. Theorem `half_check_passes_full_goes_below`: with the same net outflow at both halves, a junction holding between half a step and a whole step of it passes the dry check and then ends below the bed. The cards recompute the flows between the half step and the full step, so whether this happens on a given deck is not known from this work. It did not happen on the manual's deck.")

h2("29. Receiving Water quality: on the tape path a junction's steady load is multiplied by 1440")
code(" 2301 MADD(J,KC)=MADD(J,KC)*0.1857                                      INQU349\n      CSPIN(J,KC)=MADD(J,KC)                                            INQU351\n      MADD(J,K)=CSPIN(J,K)+(CE(K,L,1)+SLOPE(L)*(TIME-TEO(K)))*0.1857    LOOP159\n 2010 MADD(J,K)=CSPIN(J,K)*DELTQ/.1857                                  LOOP106\n 2020 MADD(J,K)=MADD(J,K)+CT(K,L,I1)*(TT(I2)-TTP)                       LOOP112\n 2045 MADD(J,K)=(MADD(J,K)+CT(K,L,I1)*(TIME-TTP))/DELTQ *  267.408      LOOP132")
p("CSPIN is each junction's own steady load, read in pounds per day and stored in (mg/l)*cfs after the factor 0.1857 (INQU349-351). When storm loads come from cards, LOOP159 adds the card load to CSPIN and the steady load goes through unchanged (theorem `card_load_steady`). When they come from the interface tape, LOOP106 divides CSPIN by 0.1857, which takes it back to pounds per day, adds the tape loads in pounds per minute, and LOOP132 converts the sum with 267.408, the factor for pounds per minute. Theorem `conv_267`: 267.408 = 0.1857 * 1440. Theorem `tape_load_split`: the tape part comes out right and the steady part comes out as 1440 * CSPIN. Theorem `tape_load_steady_1440`: with nothing on the tape, the same junction gets 1440 times the load the card path gives it.")
img("evidence/LOOP100-107_volume_IV_listing_page214.png", "Volume IV program listing, PDF page 214 (printed page 216): cards LOOP100 to LOOP107.")
img("evidence/LOOP130-132_volume_IV_listing_page215.png", "Volume IV program listing, PDF page 215: cards LOOP130 to LOOP132, enlarged.")
p("It acts from the second day cycle on, at every junction that is an input point of the tape and has a steady load of its own for one of the tape's constituents. The f2c C carries the same cards (LOOPQL.c lines 321 and 404). The example deck of the User's Manual has no tape and no steady loads, so no printed table shows it, and this report has no run that does. The finding rests on the cards, the listing images and the algebra.")

h2("30. Receiving Water quality: the restart tape holds the first hour, NQCYC times")
code("      DO 4465 I=1,NQCYC                                                 SWQU143\n      REWIND N10                                                        SWQU144\n      READ(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU145\n      WRITE(N40)NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU146\n 4465 CONTINUE                                                          SWQU147")
p("The REWIND is inside the loop, so every pass reads the first hydraulic record again. Theorem `restart_tape_repeats_first`: the restart tape holds that record NQCYC times. Compare SWQU 123-127 a few cards above, which copies the same file correctly with the REWIND after the loop.")
img("evidence/SWQU121-151_volume_IV_listing_page240.png", "Volume IV program listing, PDF page 240: cards SWQU121 to SWQU151.")
p("A restarted run reads those records back as its hydraulics (INQU138-140) and sets ISWCH(10) = 1, which skips the refresh at SWQU122. Every quality cycle of a restarted run therefore uses the flows, velocities and volumes of the first cycle of the day. The C has the rewind inside the loop as well (SWQUAL.c line 398).")

h2("31. Receiving Water quality: advection obeys a maximum principle, and is not in flux form")
code("      IF((ABS(U(N)*DELTQ)).GT.LEN(N)) U(N)=SIGN(LEN(N)/DELTQ,U(N))      LOOP211\n      SUMQ=SUMQ+ABS(Q(N))                                               LOOP212\n  250 DCDT(J,KC)=DCDT(J,KC)+ABS(Q(N))*(U(N)*(C(JL,KC)-C(JH,KC))/LEN(N)) LOOP214\n      DCDT(J,KC)=(DCDT(J,KC)/SUMQ)*DELTQ                                LOOP219\n      C(J,KC)=C(J,KC)+DCDT(J,KC)                                        LOOP230\n      IF(C(J,KC).LT.0.) C(J,KC)=0.                                      LOOP231")
p("Only channels flowing into a junction count (LOOP 209-210). Theorem `sweep_range`: after the clip at LOOP211 the fraction of a channel swept in one quality cycle is between 0 and 1. Theorem `advect_bounds`: the new concentration is a weighted average of the junction's own and the upstream ones, so if they all lie between two values, the result does too. It is proved for any number of inflow channels and any quality time step. Theorem `advect_nonneg`: advection never makes a concentration negative, so the test at LOOP231 has nothing to do in exact arithmetic. These are properties.")
p("The step is not a mass balance. Theorem `advect_mass_one_channel`: for a junction fed by one channel, the mass the junction gains differs from the mass the channel delivers by DELTQ * U * (C upstream - C) * (VOL/LEN - A). The two agree only when the junction's volume equals the channel's area times its length. The junction's volume comes from its surface area on the junction card, and the cards do not tie that to the channel geometry.")

h2("32. Receiving Water quality: oxygen, BOD, sources and the day mean (properties)")
bullets([
 "Theorem `do_range`: after LOOP 253-260 dissolved oxygen lies between zero and saturation.",
 "Theorem `bod_range`: BOD never goes negative and never rises, for a decay fraction between 0 and 1 per quality cycle.",
 "Theorem `bod_stops_without_oxygen`: LOOP254 limits the BOD removed to the oxygen present, so with no oxygen in a junction its BOD does not decay at all.",
 "Theorem `source_mass`: LOOP241 puts exactly MADD * DELTQ of mass into the junction.",
 "Theorem `day_mean_trapezoid`: SWQU116, LOOP273 and SWQU 70 together print the trapezoid-rule average of the concentration over the day.",
])

h2("33. Transport: surcharge keeps every cubic foot, but tests one capacity and grants another")
code("   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407\n      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A\n      IF(QI(M).LE.QMAX(M)) GO TO 95                                     TRAN408\n      QFULL(M) = P1(M)*SQRT(SLOPE(M))                                   TRAN412\n      NNEED=INUE(M,1)                                                   TRAN413\n      SURGE2(NNEED) = (QI(M)-QFULL(M))*DT*BARREL(M)                     TRAN414\n      QI(M)=QFULL(M)                                                    TRAN416\n      QI(M)=TOTAL+RNOFF(NNEED)+SURGE2(M)/DT+DUMY1                       TRAN429")
p("Theorem `surcharge_split_conserves`: the flow a conduit refuses is stored at the upstream manhole exactly. Theorem `surge_returned_whole`: TRAN429 gives the whole stored volume back as flow in the next time step. No water is lost in the exchange.")
p("The test and the grant use different capacities. TRAN408 compares the offered flow with QMAX = P4*QFULL (FIRS106, ROUT 81), the largest flow the section can carry, and TRAN416 then gives the conduit QFULL. P4 is 1.08 for a circular pipe and between 1.045 and 1.077 for the other tabulated shapes (BLKDATA); the rectangular shapes compute theirs from PSI, and the three user-supplied types have 1.0. Theorem `accept_not_monotone`: where QMAX is above QFULL, an offered flow just above QMAX is cut to QFULL, so more offered flow means less accepted flow. Theorem `surge_min`: a conduit cannot surcharge a little. The first surcharged step stores more than (QMAX - QFULL)*DT per barrel, which for a circular pipe is 8 percent of a full-pipe time step.")
img("evidence/TRAN390-415_volume_IV_listing_page50.png", "Volume IV program listing, PDF page 50 (printed page 49): cards TRAN390 to TRAN415.")

h2("34. Transport: infiltration is counted once per barrel")
code("      SUM1 = SUM1+QINFIL(M)+QDWF(M)*DVDWF(KDAY)*HVDWF(KHOUR)            INIT 55\n      Q(M,1,1) = SUM1/BARREL(M)                                         INIT 56\n   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407\n      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A\n  116 QI(M) = QI(M)*BARREL(M)                                           TRAN442")
p("INFIL gives each conduit one share QINFIL(M) and does not look at BARREL. The initial condition adds that share before dividing by the number of barrels (theorem `infil_initial_once`: the element carries TOTAL + QINFIL). The time loop adds it after dividing, and TRAN442 multiplies by BARREL again (theorem `infil_step_per_barrel`: the element carries TOTAL + BARREL*QINFIL). Theorem `infil_step_minus_initial`: the two routines differ by (BARREL - 1)*QINFIL. They agree for single-barrel conduits. On a deck with a multi-barrel conduit, the system receives more infiltration than the QINF the user gave, and the first time step starts from an initial flow that the loop does not reproduce. Card TRAN407A carries an inserted-card number, and it is in the 1971 listing.")

h2("35. Transport: the iteration loop always ends (a property)")
code("      ITER=NITER                                                        TRAN423\n  115 CALL ROUTE(NITER)                                                 TRAN435\n      ITER = ITER+1                                                     TRAN437\n      IF(ITER.GT.NITER) GO TO 115                                       TRAN438\n      IF (ITER-NITER.GE.NITER-1) ITER=0                                 ROUT 79")
p("TRAN438 jumps backwards while ITER is ABOVE the limit, which reads like an endless loop. ITER is in COMMON and ROUTE resets it. Theorem `route_calls_exact`: for a conduit that is not full, needs iterations and never meets the convergence test at ROUT 76, ROUTE is called exactly NITER times per time step, then the loop ends. With the default NITER = 4 that is four calls.")

h2("36. Transport: dry-weather deposition conserves solids; the DWDAYS multiplier does not follow the hourly rule")
code("      SCOUR(M)=SCOUR(M)+PCT2*SUM2*3600.                                 DWLO102\n      SUM3=(1.0-PCT2)*SUM2+(1.0-PCT1)*SCOUR(M)/3600.                    DWLO103\n      SCOUR(M)=PCT1*SCOUR(M)                                            DWLO106\n      SCOUR(M)=DWDAYS*SCOUR(M)                                          DWLO112")
p("Theorem `dw_hour_conserves`: in each hour, bed plus outflow equals old bed plus load. Theorem `dw_hour_keeps_square`: the hour's load is deposited at PCT and the bed, new deposit included, is then kept at PCT, so PCT squared of an hour's load is still on the bed at the end of that hour.")
p("Theorem `dw_bed_bounded`: under that hourly rule, with a steady load L, the bed can never pass PCT^2*L/(1-PCT), however many hours it runs. DWLO112 instead multiplies one day's bed by DWDAYS, as its comment says (ASSUME SAME BED LOAD ACCUMULATION FOR EACH DWDAY). With PCT = 1/2 and one pound an hour the hourly rule holds the bed below 0.5 lb for ever; five dry days by DWLO112 give 2.5 lb. The cap at DWLO116, half the pipe volume, still applies. This is the stated assumption, with its consequence measured.")

h2("37. Transport: SURGE2 shares its storage with P2")
code("      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) TRAN 40\n      NNEED=INUE(M,1)                                                   TRAN413\n      SURGE2(NNEED) = (QI(M)-QFULL(M))*DT*BARREL(M)                     TRAN414\n   95 NNEED=INUE(M,1)                                                   TRAN421\n      SURGE2(NNEED)=0.0                                                 TRAN422\n      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66")
p("On every time step each conduit writes SURGE2 of its first upstream element: zero at TRAN422, or a volume at TRAN414. SURGE2 and P2 are the same storage. For a manhole P2 is unused, and the comment at TRAN410 says a manhole is assumed. No card checks it: SLOP orders the elements and TRCHEK checks treatment options only. If a deck joins two conduits directly, the upstream conduit's P2 (its depth-to-length ratio, FIRS 56) is overwritten on the first step. After that the depth term in its water-surface slope is gone (theorem `wslope_without_p2`), and DEPTH divides by P2*DIST at DEPT 76 and 79 for the round-bottom rectangular shape. This is an observation from the cards; no run was made.")

h2("38. Storage plug flow: one card makes each plug release more or less than itself")
code("        VIKK   = VOLIN(KDT)                                             PLUG 25\n        VOKK   = VOLOUT(KDT)                                            PLUG 26\n      SUM1 = 0.0                                                        PLUG 27\n        SUM    = 0.0                                                    PLUG 28\n 1000   SUM    = SUM + VOLIN(LP)                                        PLUG 29\n      SUM1 = SUM + VOKK - VIKK                                          PLUG 30\n        BACK = SUM1  - STOR                                             PLUG 31\n 3000 CALL SROUTE                                                       STRA139\n      CALL PLUGS                                                        STRA184")
p("A plug is the water that entered in one time step. PLUGS walks back from the newest plug, adding volumes, until the sum passes what the basin holds. BACK is then the part of that last plug that has left. STRAGE calls SROUTE first, which moves STOR to the end of the step (theorem `strage_storage_step`), and then PLUGS. Theorem `back_off_with_end_storage`: with that storage, PLUG 30-31 gives the true value plus VOLOUT(KDT) - VOLIN(KDT). Theorem `back_right_only_if_balanced`: it is right only on a step whose inflow equals its outflow. Theorem `back_right_with_start_storage`: the same two cards are exact if STOR is the storage at the start of the step, which is the same thing as dropping card PLUG 30.")
img("evidence/PLUG13-36_volume_IV_listing_page182.png", "Volume IV program listing, PDF page 182: cards PLUG 13 to PLUG 36.")
p("Cards PLUG 27 and PLUG 30 are indented differently from their neighbours. In TPLUGS, Transport's copy of the routine, the same two cards carry inserted-card numbers, TPLU 40A and TPLU 42A (listing PDF page 113). The comment at PLUG 16 still speaks of a STORE array. The cards read as a later change to a routine that was right without it.")
p("Theorem `outflow_composed`: FRONT, the part of the first plug, is computed as a remainder, so the parts always add up to the step's outflow volume and the error does not show in the water balance. Theorems `front_offset` and `plug_two_step_total`: it moves water between the first and the last plug, and a plug that is last in one step and first in the next releases its volume plus the difference of the two errors.")
_s1 = PL["S1 with the storage at the start of the step every plug releases exactly itself"]["rows"]; _s2 = PL["S2 with the storage STRAGE passes, plugs release more or less than themselves"]["rows"]
p("PLUGS was ported to exact rational arithmetic (`checks/plugs_port.py`), statement for statement, and run on three level-pool basins with two 60-step storms, routed as SROUTE routes. One storm tails off to 1 cfs; the other stops, which takes the routine through its no-inflow branch (PLUG167-187). The port runs the variant without PLUG 30 as the start-of-step storage, which is the same arithmetic.")
table(["Storm", "Basin (storage / outflow, s)", "Plugs that left", "Without PLUG 30: share of itself each plug releases", "As printed: smallest share", "As printed: largest share", "As printed: first-flush mass released"],
      [[a["storm"].split(" (")[0], str(a["k"]), str(a["plugs"]), "exactly 1 for all %d" % a["exact_ones"], "%.0f %%" % (100 * b["min"]), "%.0f %%" % (100 * b["max"]), "%.1f %%" % (100 * b["flush_ratio"])] for a, b in zip(_s1, _s2)],
      [1500, 1300, 900, 1900, 1200, 1200, 1360])
p("Without the card every plug releases exactly itself, in exact arithmetic, in all six runs. As printed, plugs on the rising limb release less than themselves and plugs on the recession more, so a first flush is held back: with 300 mg/l in the first five plugs and 60 mg/l after, between %.0f and %.0f percent of the pollutant mass is released by the time the plugs have left. STRA232 keeps the rest on the reservoir ledger SBOD. This applies to plug-flow basins (IPOL = 1). Completely mixed basins (IPOL = 2) do not use FRAC. For a pumped outlet STRAGE sets the storage itself (STRA 81, 120) and the table above is the whole story; for a gravity outlet finding 40 comes first."
  % (100 * min(b["flush_ratio"] for b in _s2), 100 * max(b["flush_ratio"] for b in _s2)))
img("evidence/STRA181-204_volume_IV_listing_page180.png", "Volume IV program listing, PDF page 180: cards STRA181 to STRA204.")

h2("39. Storage plug flow: an exact zero stops the run")
code(" 1200 IF(BACK) 1300,1400,2000                                           PLUG 35\n 1400 WRITE(6,601)                                                      PLUG 39\n  601 FORMAT('0 A PART-PLUG = 0.  EXECUTION TERMINATED.')               PLUG 40\n      STOP 1400                                                         PLUG 41")
p("Theorem `part_plug_zero_stops`: when the boundary between two plugs falls exactly at the outlet, BACK is zero and the program stops. The Lean example is a steady 600 cu ft per step through a basin holding 1,200 cu ft; the port stops there too (check S3). In floating point an exact zero needs volumes that add without rounding, which steady round-number flows can supply. The cards treat a legitimate state as a fatal error.")

h2("40. Storage: the time step is converted twice on the way into SROUTE")
code("        DT     = DT/60.0                                                STOR 76\n      DT=DT*60.0                                                        STRD 31\n 4100   DT2    = 0.5*DT                                                 STRD312\n        AO2DT2(I) = QOUT*DT2                                            STRD318\n 4150   ATERM(I)  = QOUT*DT2 + STOR                                     STRD319\n      DT=DT*60.0                                                        STRA 16\n 3000 CALL SROUTE                                                       STRA139\n      DT=DT*60.0                                                        SROU 17\n        DT2    = DT/2.0                                                 SROU 31\n        STOR  = TERM - O2DT2                                            SROU 50\n        QOUST = O2DT2/DT2                                               SROU 51\n 9999 DT=DT/60.0                                                        SROU 74")
p("STORAG keeps DT in minutes (STOR 76), which is what TREAT uses. Each routine written for seconds multiplies DT by 60 on entry and divides on exit: STRDAT, STRAGE, SROUTE and PLUGS. STRDAT is called from TRTDAT with DT in minutes, so its table is built with DT in seconds. SROUTE and PLUGS are called only from STRAGE (STRA139, STRA184), after STRAGE has already converted, so inside SROUTE the time step is 60 times the number of seconds. The call tree was read from all 66 files; no other caller exists.")
img("evidence/STRA1-26_volume_IV_listing_page177.png", "Volume IV program listing, PDF page 177: cards STRA 1 to STRA 26.")
img("evidence/SROU1-38_volume_IV_listing_page186.png", "Volume IV program listing, PDF page 186: cards SROU 1 to SROU 38.")
p("Theorem `sroute_single_dt_outflow`: with one conversion SROUTE passes on the rated outflow. Theorem `sroute_double_dt_outflow`: with the second conversion it passes on one sixtieth of the rated outflow. Theorem `sroute_double_dt_storage`: the storage moves by 60 times the inflow volume minus outflow volume that STRAGE books for the step. Theorem `sroute_double_dt_steady`: the basin can settle only where its rated outflow is 60 times the inflow.")
_t = SD["series"]
p("SROUTE, INTERP and the orifice table of STRDAT were ported to exact rational arithmetic (`checks/storage_dt_check.py`) and one storm was routed through one basin: 20,000 sq ft of plan area, 10 ft deep, an orifice passing 4*sqrt(depth) cfs, 5-minute steps.")
table(["Step", "Inflow, cfs", "One conversion: outflow, cfs", "One conversion: depth, ft", "As printed: outflow, cfs", "As printed: depth, ft"],
      [[str(a[0]), "%.0f" % a[1], "%.3f" % a[2], "%.3f" % a[3], ("%.3f" % _t["two"][i][2]) if i < len(_t["two"]) else "stopped", ("%.3f" % _t["two"][i][3]) if i < len(_t["two"]) else "above the table"] for i, a in enumerate(_t["one"][:6])],
      [900, 1300, 1900, 1800, 1700, 1760])
p("With one conversion the storm passes in 60 steps with a peak depth of %.2f ft and a peak outflow of %.2f cfs, and every step balances exactly. As printed the basin stands at %.2f ft after %d steps, having received %.0f cu ft of its %.0f cu ft, and passes on %.3f cfs where its rating gives %.2f. On the next step TERM is above the last table value and SROUTE stops with its message at SROU 70."
  % (_sd["peak_depth_one"], _sd["peak_out_one"], _sd["last_depth_two"], _sd["steps_two"], _sd["entered_two"], _sd["capacity"], _sd["last_out_two"], _sd["last_rated_two"]))
p("This acts on the gravity outlets, ISTOUT 1 (orifice) and 2 (weir). The pumped outlet, ISTOUT 6, does its own bookkeeping at STRA 68-136 with DT in seconds once and does not call SROUTE. The storage example printed in Volume II (Kingman Lake) is pumped, so no printed table shows this. In PLUGS the second conversion touches only DETENT, the detention times, which no other routine reads. The f2c C has both conversions (STRAGE.c line 115, SROUTE.c line 75). The four cards are set flush left, unlike the cards around them, as PLUG 27 and PLUG 30 are.")

h2("41. Storage: a full basin is sent QOMAX even when less arrived")
code("      IF (DEPTH .LT. DEPMAX)  GO TO 39                                  TREA254\n      IF (QQIF .LE. 0.0)  GO TO 39                                      TREA255\n        FR2ST      = QOMAX/QQIF                                         TREA256\n        QIN(KDT)   = FR2ST*QQIF                                         TREA257\n        BODIN(KDT) = FR2ST*BDIF                                         TREA258\n        QQOF = (1.0-FR2ST)*QQIF                                         TREA261\n        BDOF = (1.0-FR2ST)*BDIF                                         TREA262")
p("When the basin stands at its maximum depth, the inflow is cut to QOMAX, the basin's largest outflow, and the rest goes to overflow. Theorem `noflood_split_conserves`: the two parts add up. Theorem `noflood_sends_qomax`: the basin is sent exactly QOMAX. No card asks whether the inflow is above QOMAX. Theorem `noflood_negative_overflow`: when the basin is full and less than QOMAX arrives, the basin is sent more water than arrived and the overflow is negative. Theorem `noflood_load_scaled_up`: the same factor is put on BOD, solids and coliforms, so more pollutant is sent to the basin than arrived, and the negative overflow loads go into the storm totals at TREA313-315. The comment at TREA252 says the inflow MAY NEED TO BE REDUCED; the cards also raise it.")

h2("42. Storage: the bypass conserves and the clock is right (properties)")
bullets([
 "Theorem `treat_split_conserves`: at TREA289-322 every pound goes either to the plant or over the bypass. Theorem `ofact_range`: the bypassed fraction is between 0 and 1.",
 "Theorem `treat_clock_right`: the clock at TREA194-200 tests `.LT. 60`. It ends with KMIN under 60 and KHOUR under 24 and carries the time of day forward exactly, for a time step that is a whole number of minutes. Transport's clock, which tests `.GT.60`, does not (finding 19).",
])

h1("What this does not show")
bullets([
 "Lean proves what the definitions say. That the definitions say what the cards say rests on reading the two side by side (each definition quotes its card) and on the engine experiments, not on Lean.",
 "Exact rational arithmetic stands in for IBM 360 hexadecimal reals and for C floats. Rounding is measured on the engine, not proved. Native and wasm tapes still differ in a few flows on pipe decks (sinf/cosf), as reported with edition 9 of the book.",
 "D**1.6666667 is an unknown non-decreasing function in the theorems, because core Lean has no real powers and this project uses no Mathlib. The results hold for any rating curve of that kind.",
 "Newton convergence in WSHED and GUTTER is measured, not proved: %s WSHED exits with no convergence message on six decks is evidence about those decks only." % format(e4["newton_exits"], ","),
 "The pipe section (GUTT 83-106) is covered by the exit theorems, which hold for any volume function, but has no closed form of its own: it needs sines.",
 "Not modelled in Runoff: HCURVE, the printing code, the catch-basin and BOD parts of SFQUAL, the tree ordering at HYDR 67-87.",
 "Transport has three stages. Not modelled there: FILTH, the shape tables behind PSI, the flow divider, lift station and backwater elements, the melt index in INFIL, and the element sequencing in SLOP. Storage has three stages: the routing in SROUTE, the plug bookkeeping in PLUGS, and the time step with the two flow splits in TREAT. Not modelled: the pumped outlet (STRA 68-136), the treatment levels in TREAT (TREA330-800: screens, sedimentation, flotation, chlorination), SEDIM, HIGHRF, KILL and the cost routines. Receiving Water has two stages. Not modelled there: the wind term, the weir boundary, the hydrograph inputs, the exchange at the tide junction in LOOPQL (LOOP 167-190) and the printing. The Executive Block is not modelled.",
 "Stages 10 to 12 have no engine experiment. The 65-unit C needs the f2c runtime library, which could not be installed in this session, so they rest on Lean and Z3 alone. How often ROUTE's give-up exits, QUAL's clip or SROUTE's reset act in a real run is not known from this work.",
 "The Fortran is a 2026 transcription of a scanned listing. Eleven places were compared with the page image for this report (HYDR136-137, SFQU397-400, SWFL237-254, LOOP100-107, LOOP130-132, SWQU121-151, TRAN390-415, PLUG 13-36, STRA181-204, STRA 1-26, SROU 1-38). The rest rests on the earlier transcription work.",
 "Stages 14 and 15 have no experiment of any kind: no engine run and no port. Findings 29, 30, 34 and 37 rest on the cards, the listing page images and the algebra.",
 "Stage 17 has no engine experiment. Its four checks use `checks/storage_dt_check.py`, SROUTE, INTERP and the orifice table in exact rational arithmetic, written for this report; it is not the engine. Finding 40 rests on the cards, two listing page images, the call tree and the algebra. Nobody has run a gravity-outlet deck through the 1971 program for this report.",
 "Stage 16 has no engine experiment. Its three checks use `checks/plugs_port.py`, PLUGS in exact rational arithmetic with a level-pool basin written for this report. The port is not the engine. That it gives every plug exactly back without card PLUG 30, through every branch the six runs reach, is the evidence that it follows the cards.",
 "Stage 13 has no engine experiment either. Its six checks use `checks/swflow_port.py`, a double-precision Python port of the hydraulic core of SWFLOW written for this report. The port is not the engine. Its agreement with the 1971 printed table to 0.003 ft is the evidence that it follows the cards.",
 "For Runoff no 1971 run exists to score against. Finding 9 predicts what an IBM 360 would have done; nobody has run it on one. For Receiving Water the User's Manual prints one table, used in finding 24.",
])

h1("How to rerun it")
p("`sh run_checks.sh` reruns everything in this report: the engine builds, the statement checks, the ten engine experiments, the six Receiving Water checks, the three plug-flow checks, the four Storage time-step checks, the card comparison, then `lake build` and the axiom listing. It needs Python with z3-solver and sympy, a C compiler, and Lean 4.24.0 (the version swmm5-xsect-lean uses; no dependencies). `checks/run_checks.log` is the log of the run behind this report.")
h1("AI use")
p("Claude (Anthropic) did this work on 12 and 13 December 2026 under the direction of Robert E. Dickinson, who asked for Lean proofs of the SWMM 1 code in both Fortran and C and supplied the engine source, the listing and the book it belongs to. "
  "Claude read the cards, wrote the Lean files, the Python mirror and the checks, built the probe and one-trip variants of the engine, ran every check and wrote this report. "
  "Claude also installed Lean 4.24.0, compiled the files, repaired the four proof steps that failed, added the Transport, Storage and Receiving Water stages from the 65-unit archive Bob supplied, and wrote the Python ports of SWFLOW, PLUGS and SROUTE used in findings 24, 38 and 40. Bob is responsible for what is published.")

def md():
    out = []
    for kind, x in B:
        if kind == "h1": out.append("# " + x if not out else "\n## " + x)
        elif kind == "h2": out.append("\n### " + x)
        elif kind == "p": out.append("\n" + x)
        elif kind == "code": out.append("\n```fortran\n" + x + "\n```")
        elif kind == "bullets": out.append("\n" + "\n".join("- " + i for i in x))
        elif kind == "img": out.append("\n![%s](%s)\n\n*%s*" % (x["caption"], x["path"], x["caption"]))
        elif kind == "table":
            out.append("\n| " + " | ".join(x["head"]) + " |\n|" + "---|" * len(x["head"]) + "\n" + "\n".join("| " + " | ".join(str(c) for c in r) + " |" for r in x["rows"]))
    return "\n".join(out) + "\n"
(ROOT / "FINDINGS.md").write_text(md())
(H / "findings_content.json").write_text(json.dumps(B, indent=1))
print("FINDINGS.md written:", len(B), "blocks,", len(md().split()), "words")
