# SWMM 1 (1971) in Lean 4: findings

Robert E. Dickinson and Claude (Anthropic). Version 0.5, 12 December 2026. US customary units, as on the 1971 cards.

### Where this stands

Twelve stages are done: 125 theorems in twelve Lean files. Nine stages cover the Runoff Block of the 1971 program, Fortran cards and C translation; stages 10 and 11 cover the Transport Block (the routing equation in ROUTE, then quality routing, load units, the clock and infiltration); stage 12 starts the Storage Block with level-pool routing. Lean 4.24.0 compiles all of them (`lake build`). No theorem uses `sorry`, and the only axioms any of them depends on are Lean's standard ones (Classical.choice, Quot.sound, propext); `checks/axioms.txt` lists them theorem by theorem.

Every theorem statement was also checked a second way, without Lean. Z3 (an SMT solver) proved 79 of them over all real or integer values, sympy reduced 3 to zero symbolically, and the rest were evaluated exactly over stated ranges, with Z3 proving the induction step where there is one. The same machinery was fed 19 deliberately false versions and refused every one. Ten experiments then ran card decks through the Runoff C engine and compared it with the Lean statements; all ten agree.

The first Lean build, of the nine Runoff files, failed at four proof steps out of 85 theorems (`wire_no_error`, `wF_strict_mono`, `remdd_keeps_tenth`, `cNext_range`). All four were repaired without touching a statement. Lean also showed that the hypothesis 0 < m was not needed in `ind_aligned` and `ind_in_range`, and it was dropped. Stages 10 to 12 were written with Lean at hand.

### Fortran and C: one transcription or two?

The C repeats the Fortran card for card, so each Lean definition transcribes a card and serves both languages. That premise was tested: a script evaluated the Fortran and the C of every assignment, IF, GO TO and DO on 300 random sets of values.

| Routine | Cards compared | Same meaning | Structural rewrite | Not resolved by the script |
|---|---|---|---|---|
| HYDR | 80 | 77 | 3 | 0 |
| RHYD | 113 | 93 | 17 | 3 |
| WSHE | 48 | 47 | 1 | 0 |
| GUTT | 100 | 100 | 0 | 0 |
| SFQU | 273 | 261 | 8 | 4 |
| All five | 614 | 578 | 29 | 7 |

A structural rewrite is a GO TO that became `continue`, `break` or an if/else in the C; the tested expression still agrees. The 7 unresolved cards are two STOPs that the C routes through a host stop routine, two GO TOs inside table printing, and three cards (SFQU258-260) that no statement can reach and the C leaves out. WSHED (48 cards) and GUTTER (100 cards) have no unresolved card.

The two languages differ in one rule that matters here. FORTRAN IV on the IBM 360 runs the body of a DO loop before it tests the count, so a loop runs at least once. C tests first. Of 58 DO loops, 32 have fixed bounds and 26 depend on the data. The cards guard the zero-count case by hand at HYDR107, GUTT171, GUTT191 and SFQU387. One loop has no guard, and it is finding 9.

### The twelve stages

| Stage | Lean file | Cards | What is proved | Engine check |
|---|---|---|---|---|
| 1 | Loops | HYDR 91-96 | The run is ((NSTEP-1)/M + 1)*M steps long, M = (NSTEP+99)/100. Never short, overshoot less than M, exact up to 100 steps. | NSTEP 101, 250, 350 ran 102, 252, 352 steps |
| 2 | Tributary | RHYD112-131 | A subarea aimed at a full gutter falls through to the inlet with no message. The message needs both rows full. | 11 subareas on one gutter: no message, the gutter receives 10 |
| 3 | Wshed | WSHE 37-92 | Every branch of a plane step conserves water, for any Newton result. Outflow is never negative. Loss never exceeds the Horton rate. | 1,962 plane steps, worst imbalance 4.0e-08 of the terms |
| 4 | Newton | WSHE 63-73 | F rises strictly, so one root at most. The root never exceeds the net supply. Pass 1 from a dry plane proposes the whole supply. Exact condition for a negative depth. | 1,600 Newton exits, 0 convergence messages; the sign test predicts all 1,600 |
| 5 | Ledger | HYDR133-139 | A whole run of a plane closes exactly. The printed error equals the storage that HYDR136-137 leave out. | Printed 6.53648 %, from the formula 6.53654 % |
| 6 | Gutter | GUTT 44-166 | Residual of each of the three exits, for any section; closed form for the trapezoid. | 474 exits; formulas agree within 0.002 cu ft |
| 7 | Scale | RHYD105-106, WSHE 50-51 | Width and area enter only as W/A; roughness and slope only as sqrt(S)/n; Horton is read on the clock. | W and A doubled: depths identical to the bit, flows exactly doubled |
| 8 | Rain | WSHE 24, 32 | When DELT divides the cell width every cell is read the same number of times and the storm keeps its duration. | 30-min storm credited 30, 30, 28, 28, 32 min at DELT 1, 5, 4, 7, 8 min |
| 9 | Sfqual | SFQU 35-93, 215-306, 392-400 | The dust-and-dirt stock is a step function with a ceiling; a step never removes more than the stock; the tape holds a rate; one loop differs between Fortran and C. | Dry days 8 to 13 print the same quality tables; day 14 differs |
| 10 | Transport | ROUT 37, 80-136; NEWT 31-56 | What ROUTE stores satisfies the four-point continuity equation exactly at a root of NEWTON's equation; the residual at NEWTON's exit and at each of the four give-up exits; one root at most; what a conduit conserves over a run. | None yet: the 65-unit C needs the f2c runtime, which this session does not have |
| 11 | Quality | QUAL 39-142; TRAN325-346, 457; INFI105-123 | The mixing equation is the trapezoid mass balance of a mixed volume; when its clip can act; solids are conserved between bed and flow; pounds survive the trip from Runoff; the hour turns one step late; infiltration shares add to the whole and ULEN cancels. | None yet, as for stage 10 |
| 12 | Storage | SROU 31-58; INTE 30; STRD318-319; GRAP 65-71; PLUG 51-56 | Level-pool routing conserves for every table value; the TERM reset makes exactly -TERM of water and cannot happen while S is at least O*DT/2; interpolation cannot make storage negative; the DO-loop reading list, read. | None yet, as for stage 10 |

## Findings register

Numbered so they can be cited. Each gives the offending cards, the theorem, and what the engine did. Positive residual means water went missing; negative means water was made.

### 1. The printed continuity error is a bookkeeping slip, not a solver error

```fortran
      SUMST=SUMST+WDEPTH(J,1)*WAREA(J)*PCIMP(J)/10000.*(100.-PCTZER)    HYDR136
     1+WDEPTH(J,2)*(100.-PCIMP(J))/100.                                 HYDR137
```

The pervious term on HYDR137 has no WAREA(J): a depth in feet is added to cubic feet. Plane 3, the impervious area with no detention storage, is not in the sum at all. The scanned 1971 listing reads the same way (Volume IV, PDF page 27).

![Volume IV program listing, PDF page 27: cards HYDR135 to HYDR139.](evidence/HYDR136-137_volume_IV_listing_page27.png)

*Volume IV program listing, PDF page 27: cards HYDR135 to HYDR139.*

Theorems: `run_conserves` (a run of any length keeps rain - loss - outflow - storage at its starting value), `sumst_defect` (true minus printed storage = d2*(100-PCIMP)/100*(WAREA-1) + d3*WAR3), `error_is_defect`.

Engine, the book's default deck: printed storage 2406 cu ft, water standing on the three planes 3829.7 cu ft, difference 1423.7 cu ft, which is 6.53654 % of the rain. The engine printed ERROR = 6.53648 %. Counted properly, the unaccounted water is -0.0001 cu ft out of 21780.

### 2. The eleventh subarea on a gutter is wired to the inlet without a word

```fortran
  240 CONTINUE                                                          RHYD118
C******** DIRECT INLET CONNECTION                                       RHYD119
  260 DO 280 J=1,NIN                                                    RHYD120
```

Nothing stands between label 240 and label 260. When the ten slots of a gutter are taken, the loop ends and control drops into the inlet loop. Theorem `wire_fallthrough`. The gutter cards (RHYD171-188) have the same shape.

Engine: 11 subareas aimed at gutter 1 print 0 messages, and the gutter inflow equals the sum of the first ten subareas (it is 9.1 % short of all eleven). With 21 subareas the message prints once and the run stops before the first step.

### 3. A run of NSTEP steps runs up to M-1 steps longer

```fortran
      M=(NSTEP+99)/100                                                  HYDR 91
      DO 440 II=1,NSTEP,M                                               HYDR 94
      DO 430 IJ=1,M                                                     HYDR 96
```

The inner loop always finishes its block of M. Theorems `stepsC_eq`, `steps_bounds`, `steps_exact_small`. Engine: 36 asked, 36 run, 100 asked, 100 run, 101 asked, 102 run, 250 asked, 252 run, 350 asked, 352 run.

### 4. Rain is sampled once per step, at mid-step

```fortran
      IND=1.+(TIME2-TZERO)/HISTOG                                       WSHE 24
      IF(TIME2.LE.TRAIN) RI=RAIN(IND,NGAG)                              WSHE 32
```

One cell value is applied for the whole step. If DELT divides the cell width the volume is exact (`ind_cell`, `rainySteps_aligned`, `ind_in_range`). If not, cells are read unevenly and some are never read.

| DELT (min) | Steps that read cells 1 to 6 | Rain credited (min) | Engine, from SUMR (min) |
|---|---|---|---|
| 1.0 | [5, 5, 5, 5, 5, 5] | 30 | 30 |
| 5.0 | [1, 1, 1, 1, 1, 1] | 30 | 30 |
| 4.0 | [1, 1, 2, 1, 1, 1] | 28 | 28 |
| 8.0 | [1, 0, 1, 0, 1, 1] | 32 | 32 |
| 7.0 | [1, 0, 1, 1, 1, 0] | 28 | 28 |
| 2.5 | [2, 2, 2, 2, 2, 2] | 30 | 30 |

Six 5-minute cells, a 30-minute storm. At 4-minute steps the eighth step has its mid-point exactly at the end of the storm, passes the .LE. test and reads cell 7, one past the last cell (`ind_le_succ`).

### 5. The Horton curve runs on the clock, not on time since the rain began

```fortran
  215 EXPON=DECAY(J)*TIME2                                              WSHE 50
      IF(EXPON.LT.60.) RLOSS=RLOSS+(WLMAX(J)-WLMIN(J))/EXP(EXPON)       WSHE 51
```

TIME2 starts at TZERO, the hour and minute on the first data card (HYDR 64). Theorem `horton_clock`: start the same storm t0 seconds later in the day and the excess over WLMIN is divided by EXP(DECAY*t0) at every step.

Engine: the default deck started at 00:00 and again at 01:00. The measured ratio of the excess is 0.015923 to 0.015923 over 11 steps; EXP(-0.00115*3600) = 0.015923. Infiltration falls from 12223 to 5844 cu ft. Past DECAY*TIME2 = 60 (14:29:34 with the default decay) the card switches the exponential off (`horton_cutoff`).

### 6. WSHED can store a negative depth

```fortran
  280 DCORR=WDEPTH(J,K)+DEL                                             WSHE 76
  290 WDEPTH(J,K)=DCORR                                                 WSHE 88
```

The Newton exit stores WDEPTH + DEL with no test on its sign. Theorems `root_negative_depth` and `root_nonneg_depth`: the exact root of the scheme is a negative depth exactly when F is already positive at the trial DEL = -WDEPTH. With no detention and no supply that reads DELT*|WCON|*(d/2)**(5/3) > d, a limit on the time step.

Engine: a 2-acre, 4,000-ft wide subarea with 10-minute steps. At 1800 s plane 3 goes from 0.000783 ft to -0.000192 ft through the Newton exit, and the negative depth is still there at the end of the run because WSHE 62 sends a plane below its detention depth straight to label 285. The sign of F at the emptying trial predicted the sign of the stored depth in 1600 of 1600 Newton exits. The water balance still closes: the outflow carried the extra water.

### 7. The ordinary GUTTER exit stores one Newton step more than it tested

```fortran
      IF(ABS(F).LT.0.1) GO TO 380                                       GUTT143
  380 DELD(J)=DEL                                                       GUTT151
      GDEPTH(J)=GDEPTH(J)+DELD(J)                                       GUTT152
      GFLOW(J)=FLOW                                                     GUTT157
```

GUTT143 tests F at the trial DELD. GUTT151 then stores DEL, the next Newton value, and GUTT157 reports the flow of the tested trial. Theorem `at380_residual`; for the trapezoid `trap380_residual` gives the unbooked water as -F*(DELT*DFLOW1/DF) - L*s*F**2/(2*DF**2).

Engine: 312 ordinary exits. Largest |F| at exit 0.099 cu ft, largest unbooked water 0.059 cu ft in a step. The closed form matches the engine within 0.0002 cu ft on 132 trapezoid exits.

### 8. The surcharge exit makes water once, on the step it is entered

```fortran
  390 GDEPTH(J)=DFULL(J)                                                GUTT162
      GFLOW(J)=FLOW1                                                    GUTT163
      QSUR(J)=QSUR(J)+(QIN(J)-FLOW)*DELT                                GUTT164
```

FLOW, the mean of FLOW0 and FLOW1, goes into QSUR, but FLOW1 goes out as GFLOW, and the volume gained on the way up to DFULL is charged to nobody. Theorem `at390_residual`: residual = -(V(DFULL) - V(GDEPTH)) - (FLOW1 - FLOW0)*DELT/2. While the element stays pinned the exit conserves exactly (`at390_pinned_exact`).

Engine: a 1-ft pipe, entry at 180 s, residual -279.06 cu ft (formula -279.06); a trapezoid capped at 0.5 ft, entry at 180 s, residual -259.68 cu ft (formula -259.68). Over 114 pinned steps the largest residual is 0.002 cu ft. The 46 pass-through exits (label 391) are exactly zero.

### 9. One loop where the Fortran and the C part company

```fortran
      ISKIP=NINLTS-1                                                    SFQU392
      IF(KTSTEP.EQ.NUSTEP) GO TO 554                                    SFQU397
      DO 553 N=1,ISKIP                                                  SFQU398
      READ(IFPRNT) SKIP1,SKIP2,SKIP3,SKIP4,SKIP5,SKIP6,SKIP7            SFQU399
  553 CONTINUE                                                          SFQU400
```

The quality print-back reads one record per printed step and skips the other inlets' records in between. With a single inlet ISKIP = 0. FORTRAN IV runs the skip loop once all the same; the C runs it not at all. Two cards earlier the same hazard is guarded (IF(KSKIP.EQ.0) GO TO 557, SFQU387); here it is not. The listing confirms the cards (PDF page 41).

![Volume IV program listing, PDF page 41: cards SFQU395 to SFQU412.](evidence/SFQU397-400_volume_IV_listing_page41.png)

*Volume IV program listing, PDF page 41: cards SFQU395 to SFQU412.*

Theorems `printback_agree` (two or more inlets: same records) and `printback_one_inlet` (one inlet: C reads NUSTEP records, Fortran 2*NUSTEP - 1).

Engine: a one-inlet deck with 6 printed steps. The scratch file holds 7 records. The C reads 6. With the one loop switched to the FORTRAN IV rule the engine reads 11, prints the 0:10 values on the 0:05 line and the 0:20 values on the 0:10 line, then repeats the last record. On a 360 the read past the end of the file would have stopped the job. With two inlets (test deck 1) the two builds print the same file.

The header of `c/swmm1.c` says the listing never relies on the one-trip rule on a path that matters. This loop is the exception, and it should be noted there. Which behaviour the engine should keep is a decision for its maintainer: the C prints the table the authors plainly intended, the Fortran rule prints what a 1971 run would have.

### 10. The dust-and-dirt stock is a step function of whole sweeping cycles

```fortran
   17 TGS=1.00                                                          SFQU 88
      DO 99 IK=1,NCLEAN                                                 SFQU 89
      GS=(1.00-REFF)**IK                                                SFQU 90
      TGS=TGS+GS                                                        SFQU 91
      TOTDD(K)=CLFREQ*DD*TGS                                            SFQU 93
```

Theorems `totdd_flat`, `totdd_first_cycle`, `tgs_closed`, `totdd_ceiling`: with CLFREQ = 7 every dry spell of 8 to 13 days starts with CLFREQ*DD*(2 - REFF), and the stock never passes CLFREQ*DD/REFF. Engine: dry days 8 to 13 print identical quality tables; 14 differs from 13.

Washoff (`popss_le_cap`, `remdd_keeps_tenth`, `cNext_range`): a step never removes more than C*REMDD with C between 0.25 and 0.90, so at least a tenth of the stock is always left.

### 11. The interface tape holds rates, not loads

```fortran
  440 SS(J)=POPSS(J) /DT                                                SFQU297
  442 SS(J)=SS(J)*DT                                                    SFQU306
```

Theorems `tape_rate_times_dt`, `tape_sum`. Engine, test deck 1: 72 tape values times DT = 5 min match the printed pounds within 0.0050 lb (the printout carries 0.005). The tape values add to 114.81; the loads add to 574.05 lb; the ratio is 5.0001, which is DT. Anything that sums the tape without DT is short by that factor.

### 12. Scale laws (properties, not defects)

`wcon1_width_area`: scale width and area together and WCON is unchanged, so depths are the same and flows scale with area (`at280_area_scale`). Engine: W and A doubled, 90 plane steps, depths identical to the last bit and flows exactly doubled. `wcon1_n_slope`: slope and roughness enter only as SQRT(slope)/n. Engine: slope times 4 with n times 2 gives depths that differ by 0.

The two divisions on RHYD105-106 fail at PCIMP = 0 and PCIMP = 100. Lean defines x/0 = 0, which would hide that, so both are written as hypotheses.

### 13. Transport: what ROUTE conserves, and four exits that are never checked

```fortran
      DATA WT/0.55/,WD/0.55/                                            ROUT 37
   40 C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT 96
      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT 97
      C2 = C2/QFULL(M)/WD                                               ROUT 98
      CALL NEWTON(ALPHA,PS,C1(M),C2,KFLAG)                              ROUT100
   45 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT103
      Q(M,2,2) = PS*QFULL(M)                                            ROUT104
```

NEWTON looks for ALPHA with PSI(ALPHA) + C1*ALPHA + C2 = 0. Theorem `rout_box_residual`: for any ALPHA and PS, the values ROUTE stores miss the four-point continuity equation by QFULL*WD*(PS + C1*ALPHA + C2), so an exact root satisfies it exactly (`rout_box_exact`), and there is one root at most when the flow-area curve does not fall (`rout_root_unique`).

What is conserved is not the plain volume. Theorems `rout_run` and `rout_run_conserves`: over any number of steps the quantity that balances against the flows is DIST*(0.55*A_downstream + 0.45*A_upstream), with the flows weighted 0.55 to the new time level.

```fortran
      D=(PS+C11*ALPHA+C2)/(DPSI(ALPHA)+C11)                             NEWT 37
      IF (ABS(D).LE.EPSIL) GO TO 20                                     NEWT 38
```

NEWTON's test is on the step in ALPHA, not on the flow. Theorem `rout_newton_exit`: at the exit the continuity equation is off by QFULL*WD*D*(DPSI + C1), so the same EPSIL allows a larger flow imbalance where the curve is steep or the conduit is large.

```fortran
      A(M,2,2) = A(M,2,1)                                               ROUT118
      Q(M,2,2) = Q(M,2,1)                                               ROUT119
      Q(M,2,2) = QFULL(M)                                               ROUT125
      A(M,2,2) = AFULL(M)                                               ROUT126
   65 IF (NPRINT.GE.1) WRITE (6,904)                                    ROUT130
      Q(M,2,2) = 0.0                                                    ROUT131
      A(M,2,2)=0.0                                                      ROUT132
   75 Q(M,2,2) = Q(M,1,2)                                               ROUT134
      A(M,2,2) = A(M,1,2)                                               ROUT135
```

When NEWTON reports no convergence, ROUTE stores one of four substitutes: the old downstream values, the full-pipe values, zero, or the new upstream values. None is tested against the continuity equation, and the messages print only when NPRINT is 1 or more. Theorems `rout_keep_old`, `rout_set_full`, `rout_set_zero` and `rout_pass_upstream` give what each one leaves of the equation; only a conduit that was not changing passes for free (`rout_steady_exact`). How often these exits are taken, and how much water they move, has not been measured here.

### 14. The all-blocks C is f2c output, and f2c tests every loop count first

The 65-unit archive's C was made with `f2c -w -E -Nn802 -Nx400`. Without f2c's -onetrip switch a DO loop becomes a test-first `for`, so finding 9 applies to that engine as well: its SFQUAL reads `for (n = 1; n <= i__3; ++n)` at SFQU398.

A census of all 402 DO loops in the 66 Fortran files: 145 have literal or constant bounds, 7 have a data-dependent count with a guard just above, and 250 have a data-dependent count with no guard in the four statements above. That last group is a reading list, not a list of defects. Narrowing it to the SFQU398 pattern, where the routine itself computes the count as X-1, X-Y or X/Y, leaves 18 loops:

| Unit | Count computed as | Set at | Loops |
|---|---|---|---|
| GRAPH | MC=NSTEPS/100 | GRAP65 | GRAP71 |
| OUTPUT | NCURVE=N-1 | OUTP71 | OUTP83 |
| PLUGS | M=LP-1 | PLUG171 | PLUG56, PLUG64, PLUG99, PLUG114, PLUG122, PLUG157, PLUG172 |
| SFQUAL | NUSTEP=NTSTEP/NPRINT | SFQU393 | SFQU394 |
| SFQUAL | ISKIP=NINLTS-1 | SFQU392 | SFQU398 |
| TPLUGS | ML=LP-1 | TPLU183 | TPLU68, TPLU76, TPLU111, TPLU126, TPLU134, TPLU169, TPLU184 |

These have now been read, card by card: see finding 23. Most turn out to be guarded.

### 15. The Runoff cards are the same in both archives

The Lean files were written against the Runoff workbench source. The 65-unit archive carries its own copy of the same seven routines. Compared by card number, 1083 non-comment cards: 7 differ, all in FORMAT or continuation text cut at column 72, except SFQU13, a COMMON continuation card that reads CBASTH(160) in the workbench copy and CBASTM(160) in the archive. No executable statement differs, so the Runoff theorems hold for both. SFQU13 should be settled against the listing.

### 16. Transport quality: the mixing equation is a trapezoid mass balance, with one clip

```fortran
      P3=2./DT                                                          QUAL 39
      CPOLL(M,2,2,IP)=(CPOLL(M,2,1,IP)*(VOL1*(P3-D1-D2)-Q(M,2,1))+      QUAL139
     1CPOLL(M,1,1,IP)*Q(M,1,1)+CPOLL(M,1,2,IP)*Q(M,1,2)+D2*S*(VOL1      QUAL140
     2+VOL2))/(VOL2*(P3+D1+D2)+Q(M,2,2))                                QUAL141
      IF(CPOLL(M,2,2,IP).LE.0.0) CPOLL(M,2,2,IP) =0.0                   QUAL142
```

Theorem `qual_mix_balance`: QUAL139-141 is exactly the mass balance of a completely mixed volume averaged over the old and new time levels. With no decay the stored mass changes by DT/2 times the old plus new net loads (`qual_mix_conservative`), so a conservative pollutant is conserved to the last digit.

The clip at QUAL142 is the one place mass can be made. Theorem `qual_mix_nonneg`: it cannot act while Q(M,2,1) is no more than VOL1*(2/DT - D1 - D2), that is, while half a step of outflow does not exceed the stored volume. Above that the unclipped value can go negative and the card replaces it with zero.

Two skips sit above it: QUAL135 leaves the inflow concentration alone when Q(M,1,2) is 0.0001 cfs or less, and QUAL138 leaves the outflow concentration alone when Q(M,2,2) is 0.0001 or less. Loads that arrive in those steps are not booked. These are stated here from the cards, not proved.

### 17. Solids: the bed and the flow share the load exactly

```fortran
      SCOUR(M)=SCOUR(M)+PCT2*(TOTAL1+TOTAL2+TOTAL3)*DT                  QUAL105
      TOTAL4=(1.-PCT2)*(TOTAL1+TOTAL2+TOTAL3)+(1.-PCT1)*SCOUR(M)/DT     QUAL106
      CPOLL(M,1,2,2)=TOTAL4/QI(M)                                       QUAL107
      SCOUR(M)=PCT1*SCOUR(M)                                            QUAL108
  300 CPOLL(M,1,2,2)=((SCOUR(M)-ULIMIT)/QI(M))/DT + CPOLL(M,1,2,2)      QUAL113
      SCOUR(M)=ULIMIT                                                   QUAL114
```

Theorem `ss_conserves`: the change in the bed plus the load passed on equals the load that came in, with or without the cap at ULIMIT. `ss_bed_le_cap`: the bed never exceeds ULIMIT. `pct1_range`: the deposited fraction PCT1 of QUAL 99-103 lies between 0 and 1 for every CRITD, so the bed cannot go negative. Note that QUAL106 resuspends from the bed that already includes this step's deposit.

### 18. Pounds survive the trip from Runoff to Transport

```fortran
  440 SS(J)=POPSS(J) /DT                                                SFQU297
   68 PLUTO(ND,NJ)=PLUTO(ND,NJ)/60.                                     TRAN346
 6620 OUTTAP(J,JJ)=CPOLL(M,2,2,JJ-1) * QO(M)*60.                        TRAN457
```

Runoff writes pounds per minute (its DT is in minutes). Transport divides by 60 at TRAN346 to work in pounds per second, and multiplies by 60 at TRAN457 for its own tape. Theorems `runoff_load_into_transport` and `transport_tape_units`: over a Runoff step the rate carries exactly the pounds Runoff removed, and Transport's tape is back in pounds per minute. So in the listing the divide-by-60 is present. This bears on the earlier observation that the printed August 1971 Transport run looked as if it lacked one: if that run lacks it, it was not made with these cards.

### 19. The Transport clock turns the hour one step late

```fortran
      KMINS=KMINS+INT(DT)/60                                            TRAN325
      IF(KMINS.GT.60) KHOUR=KHOUR+1                                     TRAN326
      IF(KMINS.GT.60) KMINS=KMINS-60                                    TRAN327
```

KHOUR picks the hourly dry-weather factors (TRAN379-382). The test is .GT.60, so KMINS has to pass 60 before the hour turns. Theorem `clock_hours`: with p minutes on the clock the hour has turned (p - 1)/60 times, not p/60. Starting on the hour with 5-minute steps it turns at step 13 instead of step 12; with hourly steps at step 2 (kernel-checked examples). `clock_lags`: the clock is never ahead, and it is an hour behind exactly when a step lands on the top of an hour. A start minute that keeps the steps off the hour, such as minute 2 with 5-minute steps, turns on time.

INT(DT)/60 is integer division. Theorem `clock_frozen`: with DT under 60 seconds it is zero and the hour never turns, so one set of hourly factors serves the whole run. A DT that is not a whole number of minutes loses its odd seconds every step.

### 20. Infiltration: the shares add up, and ULEN changes nothing

```fortran
      IF(ULEN.LE.0.0)ULEN=6.0                                           INFI105
      ATERM=SQRT(4.0*3.1416)/ULEN                                       INFI106
      OPINF=ATERM*SQRT(AFULL(M))*DIST(M)+OPINF                          INFI112
      OPNFIL=ATERM*SQRT(AFULL(M))*DIST(M)                               INFI121
      OP=OPNFIL/OPINF                                                   INFI122
      QINFIL(M)=QINF*OP/448.8                                           INFI123
```

Theorem `infil_conserves`: the conduits together receive exactly QINF/448.8 cfs. Theorem `infil_ulen_cancels`: ATERM multiplies each conduit's weight and their sum alike, so it drops out of OP. ULEN, the joint length read at INFI 23 and given a default of 6 ft at INFI105, is used nowhere else: it has no effect on any result.

### 21. The dissolved-oxygen branch cannot be reached

```fortran
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      QUAL 12
      GO TO(210,220,240,230),IP                                         QUAL 79
      CALL QUAL(DUMY2,DUMY3,0.0,DUMY5)                                  TRAN448
```

QUAL carries a fourth branch, label 230, with the reaeration constants for dissolved oxygen. It runs only for IP = 4, but CPOLL and PLUTO hold three pollutants, and TRANS passes 0.0 for the fourth load. A run with NPOLL = 4 would write past the arrays. This is read from the cards; there is no theorem.

### 22. Storage: level-pool routing conserves whatever the table says, except at one reset

```fortran
        DT2    = DT/2.0                                                 SROU 31
 1000   TERM   = (QINSTL + QINST)*DT2 - (QOUSTL*DT2                     SROU 33
     *           - STORL)                                               SROU 34
      IF (TERM .GE. 0.0)  GO TO 2000                                    SROU 35
        TERM   = 0.0                                                    SROU 38
      CALL INTERP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)                    SROU 47
        STOR  = TERM - O2DT2                                            SROU 50
        QOUST = O2DT2/DT2                                               SROU 51
```

Theorem `sroute_balance`: while TERM is not negative, the storage changes by exactly DT/2 times (old plus new inflow, minus old plus new outflow), for any value INTERP returns. A coarse or wrong storage table changes the outflow hydrograph; it cannot lose or make water. `lerp_storage_nonneg`: if every table point has AO2DT2 no greater than ATERM, the interpolated storage is never negative, and `lerp_between` keeps the outflow between the two table values.

Theorem `sroute_reset_makes_water`: when TERM is negative, SROU 38 sets it to zero and the stored state is ahead of the balance by exactly -TERM cubic feet. SROU 36 does print a message. Theorem `sroute_no_reset`: this cannot happen while the basin holds at least half a time step of its own outflow, S >= O*DT/2, with inflows not negative. The time-step limit is DT <= 2*S/O, twice the detention time.

### 23. The DO-loop reading list of finding 14, read

```fortran
      MC=NSTEPS/100                                                     GRAP 65
      IF(MC*100.NE.NSTEPS) MC=MC+1                                      GRAP 66
        NN     = JP + 1                                                 PLUG 51
      IF(NN .EQ. LP)  GO TO 2600                                        PLUG 52
        M      = LP - 1                                                 PLUG 54
      DO 2050  L=NN,M                                                   PLUG 56
      NCURVE=N-1                                                        OUTP 71
      NUSTEP=NTSTEP/NPRINT                                              SFQU393
```

| Loops | What the cards do | Verdict |
|---|---|---|
| GRAPH, GRAP71 | GRAP 66 rounds MC up, so MC is HYDRO's M and at least 1 (`graphMC_eq_blockM`, `graph_loop_F_eq_C`). An earlier version of this report said MC could be zero for short runs; that was wrong. | Guarded |
| PLUGS, seven loops; TPLUGS, seven loops | Each is reached only past tests that rule out LP = JP (PLUG 94, 152, 167; at PLUG 49-50 and 107-108 by LP not 1 with JP not above 1) and JP+1 = LP (PLUG 52, 96, 110, 154, 169). With the plug pointer not moving backwards (JP <= LP) the range is not empty (`plugs_loop_F_eq_C`). That JP <= LP always holds is assumed, not proved. | Guarded, given JP <= LP |
| OUTPUT, OUTP83 | NCURVE = 0 only when the plot tape holds no point at all. | Differs only for an empty plot |
| SFQUAL, SFQU394 | NUSTEP = 0 when NPRINT is larger than NTSTEP: the print-back loop runs once in Fortran and not at all in C. | Differs when NPRINT > NTSTEP |
| SFQUAL, SFQU398 | ISKIP = 0 for a single inlet. Finding 9. | Differs for one inlet |

So of the 18 loops on the list, 15 are guarded and three can part company between FORTRAN IV and the C: the two SFQUAL print-back loops and OUTPUT on an empty plot. All three are in printing code.

## What this does not show

- Lean proves what the definitions say. That the definitions say what the cards say rests on reading the two side by side (each definition quotes its card) and on the engine experiments, not on Lean.
- Exact rational arithmetic stands in for IBM 360 hexadecimal reals and for C floats. Rounding is measured on the engine, not proved. Native and wasm tapes still differ in a few flows on pipe decks (sinf/cosf), as reported with edition 9 of the book.
- D**1.6666667 is an unknown non-decreasing function in the theorems, because core Lean has no real powers and this project uses no Mathlib. The results hold for any rating curve of that kind.
- Newton convergence in WSHED and GUTTER is measured, not proved: 1,600 WSHED exits with no convergence message on six decks is evidence about those decks only.
- The pipe section (GUTT 83-106) is covered by the exit theorems, which hold for any volume function, but has no closed form of its own: it needs sines.
- Not modelled in Runoff: HCURVE, the printing code, the catch-basin and BOD parts of SFQUAL, the tree ordering at HYDR 67-87.
- Transport has two stages. Not modelled there: the element sequencing and surcharge logic in TRANS, DWLOAD, FILTH, the shape tables behind PSI, the melt index in INFIL. Storage has one stage, the routing in SROUTE; its plug-flow quality (PLUGS), treatment (TREAT) and cost routines are not modelled. Receiving Water and the Executive Block are not modelled at all.
- Stages 10 to 12 have no engine experiment. The 65-unit C needs the f2c runtime library, which could not be installed in this session, so they rest on Lean and Z3 alone. How often ROUTE's give-up exits, QUAL's clip or SROUTE's reset act in a real run is not known from this work.
- The Fortran is a 2026 transcription of a scanned listing. Two places were compared with the page image for this report (HYDR136-137, SFQU397-400). The rest rests on the earlier transcription work.
- No 1971 run exists to score against. Finding 9 predicts what an IBM 360 would have done; nobody has run it on one.

## How to rerun it

`sh run_checks.sh` reruns everything in this report: the engine builds, the statement checks, the ten engine experiments, the card comparison, then `lake build` and the axiom listing. It needs Python with z3-solver and sympy, a C compiler, and Lean 4.24.0 (the version swmm5-xsect-lean uses; no dependencies). `checks/run_checks.log` is the log of the run behind this report.

## AI use

Claude (Anthropic) did this work on 12 December 2026 under the direction of Robert E. Dickinson, who asked for Lean proofs of the SWMM 1 code in both Fortran and C and supplied the engine source, the listing and the book it belongs to. Claude read the cards, wrote the Lean files, the Python mirror and the checks, built the probe and one-trip variants of the engine, ran every check and wrote this report. Claude also installed Lean 4.24.0, compiled the files, repaired the four proof steps that failed, and added the Transport and Storage stages from the 65-unit archive Bob supplied. Bob is responsible for what is published.
