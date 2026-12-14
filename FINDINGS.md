# SWMM 1 (1971) in Lean 4: findings

Robert E. Dickinson and Claude (Anthropic). Version 0.27, 14 December 2026. US customary units, as on the 1971 cards.

### Where this stands

Thirty-five stages are done: 476 theorems in thirty-four Lean files, with the printed shape tables in a thirty-fifth. Nine stages cover the Runoff Block of the 1971 program, Fortran cards and C translation; stages 10 and 11 cover the Transport Block (the routing equation in ROUTE, then quality routing, load units, the clock and infiltration); stage 12 starts the Storage Block with level-pool routing; stages 13 and 14 cover the Receiving Water Block, flow and then quality; stage 15 returns to Transport for the element loop in TRANS, and stages 16 to 18 to Storage for plug flow, the time step, the flow splits and the treatment levels in TREAT; stages 19 and 20 cover the dry-weather routine FILTH and the elements that are not conduits, both in Transport; stage 21 covers the storage element inside Transport, whose cards are also the Storage Block's; stage 22 covers the conduits routed by table, the circular pipe among them, stage 23 the iteration on their full-flow capacity, and stage 24 the four conduit types solved by NEWTON; stage 25 covers SLOP, the routine that puts Transport's elements in order of computation, and the block names and tape counters of the Executive Block; stage 26 covers the high-rate filter of the Storage Block's treatment train; stages 27 and 28 return to Runoff, for the order in which the gutters are computed and for the loads of the surface quality routine SFQUAL; stage 29 covers the melt index of INFIL and the cost summary of Transport's storage element, stage 30 the boundaries of the Receiving Water Block, and stage 31 the treatment cost summary TRCOST; stage 32 runs the whole program from cards and states what a card field holds, stage 33 joins three blocks by tape, stage 34 counts how often the cards behind earlier findings act on the 1971 decks, and stage 35 follows the quality side of the tape. Lean 4.24.0 compiles all of them (`lake build`). No theorem uses `sorry`, and the only axioms any of them depends on are Lean's standard ones (Classical.choice, Quot.sound, propext); `checks/axioms.txt` lists them theorem by theorem.

Every theorem statement was also checked a second way, without Lean. Z3 (an SMT solver) proved 266 of them over all real or integer values, sympy reduced 3 to zero symbolically, and the rest were evaluated exactly over stated ranges, with Z3 proving the induction step where there is one. The same machinery was fed 110 deliberately false versions and refused every one. Ten experiments then ran card decks through the Runoff C engine and compared it with the Lean statements; all ten agree.

The first Lean build, of the nine Runoff files, failed at four proof steps out of 85 theorems (`wire_no_error`, `wF_strict_mono`, `remdd_keeps_tenth`, `cNext_range`). All four were repaired without touching a statement. Lean also showed that the hypothesis 0 < m was not needed in `ind_aligned` and `ind_in_range`, and it was dropped. Stages 10 to 12 were written with Lean at hand.

The largest finding so far is number 24, in the Receiving Water Block. On the step in which the last rain time is reached, the rain rate is not divided by the time step. In the example deck of the 1971 User's Manual this puts 5.25 inches of rain on the estuary in one five-minute step where 0.0175 inch fell, and the stage table printed in that manual (Table 6-4) carries the jump: a Python port of the routine matches the printed table to 0.0026 ft with the cards as printed and misses it by 0.34 ft with the division put in.

Two more findings change results on ordinary decks. Finding 40: the Storage Block converts its time step from minutes to seconds twice on the way into SROUTE, so a basin with a gravity outlet stores 60 times the volume its flows give and passes on one sixtieth of its rated outflow. In a ported run a 200,000 cu ft basin ran off the top of its table at step 4 after 2100 cu ft had entered. The pumped outlet, which the Volume II example uses, does not go through SROUTE. Finding 38: in a plug-flow basin one card makes each plug release between 41 and 134 percent of itself.

Stage 21 adds two that act on ordinary decks, in the Storage Block and in Transport's storage element alike. Finding 56: cards that the listing itself marks temporary start the pump on the step the inflow passes the pump rate and overwrite the start level DSTART of the data card. In a ported run with DSTART = 6 ft the pump started at 2.68 ft. Finding 57: if that happens below the stop level DSTOP, the next step ends the run. Finding 54 corrects stage 16 of this report: for a gravity outlet the plug volumes are booked after the routing routine has replaced the old flow rates, so a plug is the end-of-step rate times DT. With that and the offset of finding 38 together, plugs release between 68 and 172 percent of themselves.

Stage 22 found a data error in the printed program. The depth table of the circular pipe holds 0.24194 and 0.41581 at 6 and 8 percent of the full area, where a circle gives 0.11019 and 0.13418; the entries on either side are right to 0.012. Four other shapes have depth tables that fall as the area grows. ROUTE uses these depths for the water-surface slope of every conduit not flagged supercritical, so a pipe running at a few percent of capacity can be given a slope 3.6 times its own (findings 64 and 65).

Stage 23 measured it on a port of the cards. A smooth daily wave between 2 and 9 percent of capacity went through ten 3 ft pipes. With the two depth entries set to the circle's values the outflow rises and falls once. With the table as printed it has 17 turning points, and at one step it is 23 percent away from the repaired run (finding 67). A second result came out of the same port: with the default tolerance, a conduit in steady flow can pass on slightly more than it receives at every step (finding 68).

Stage 24 found three cards in DPSI, the routine that gives NEWTON the slope of the flow-area curve, that do not return that slope. The largest is in the modified basket-handle conduit: with water in its arch the card returns one tenth of the slope, and in a port of the cards NEWTON gave up in 386 of 400 solves at a typical C1 of 0.1 (finding 70). The rectangular conduit, the most used of the four types, is sound.

Stage 25 is the first since Runoff with compiled code behind it. SLOP, the routine that puts Transport's elements in order of computation, was compiled from the C translation and run on 1,000 networks. For a network without loops it is right (finding 72). For a network with a loop, or with an upstream number that is on no element card, it returns without a message and leaves zeros in the order, and Transport then takes 0 as an element number (finding 73). Element numbers themselves are stored without a test (finding 74).

Stage 26 compiled two more routines of the C translation, HIGHRF (the high-rate filter) and TRLINK, and ran them through 300 storms. Four findings change what the filter reports. Five cards carry 10.0 minutes where the time step belongs, so at the 0.5-minute step the program accepts, a filter that backwashes 3 times in six hours at 10 minutes backwashes 8 times (finding 78). The BOD of the backwash water counts only the backwash steps (finding 79). An inflow below the backwash rate gives a negative effluent (finding 80). And the 10**12 stored as a concentration on steps without backwash becomes the maximum, and fills the average, of the summary table (finding 81). One card divides by 659.0 where six divide by 695.0 (finding 77).

Stage 27 went back to the Runoff engine. HYDRO puts the gutters in order of computation with three short loops, and for gutters that form a tree the order is right: 200 decks with the cards shuffled, 14,873 gutters, each computed once and after the gutters that drain into it (finding 83). Two gutters that drain to each other are left out of the order without a message, and GUTTER then reads past the end of it. In a small network it takes 0 as a gutter number and the C engine stops in the first time step with no printout; in a network of more than 80 gutters it finds old entries there and computes two gutters twice in every step (finding 84).

Stage 28 finished SFQUAL, Runoff's surface quality routine, on the engine. The largest finding of the stage is in the nine cards that add up the area draining to an inlet. They run again at every subarea of the inlet and add the later subareas again, so an inlet with three or more quality subareas gets too large an area, too small a runoff per acre, and too little washoff. Thirty acres on one inlet gave 193 lb of suspended solids as one or two subareas, 124 lb as three and 32 lb as six, with the same water (finding 86). The coliform factor is looked up with the inlet's subscript, not the subarea's (finding 87), and the average coliform concentration of the summary comes from an array used with both subscripts (finding 88).

Stage 29 compiled two more routines of the C translation, both in Transport: INFIL, for its melt index, and TSTCST, the cost summary of the storage element. The melt cards are sound as arithmetic: 3,000 cases gave the same melt in a port of the cards and in the compiled C, and the division on INFI 96 cannot be by zero (finding 91). What the user has to know is that the 360-day year of the degree-day card does not wrap. The same climate gave a freezing area NAREA1 of 29,109 when the card starts in January and 43,139 when it starts in July or October, and on 15 June a melt of 0, 52 and 59 percent of RSMAX for the three starts (finding 92). In TSTCST an outlet of type 9 runs into the pump cards and divides by a pumping rate no card of that type reads (finding 94), and a flooded unit ends the summary for the unit after it (finding 95).

Stage 30 went to the edges of the Receiving Water Block and compiled its two main routines from the C translation, SWFLOW and LOOPQL. The compiled SWFLOW gives the 52 stages the 1971 User's Manual prints for its example, within 0.0047 ft (finding 96). Three findings change results. In the quality program the ocean can add to the boundary junction and cannot take away: an estuary at 10 mg/l beside a clean ocean is at 10 mg/l at every junction ten tides later (finding 97). With a weir at the boundary in place of the tide, the half step takes the weir flow off twice, and in a steady flow toward a pond of 2,000,000 sq ft with a 300-second step the junction above the weir stands 0.27 ft below the pond (finding 101). A storm hydrograph on tape that starts at 13:00 puts 795 cfs into the first step where the tape has 5, and a run with a tape does not get past 1,000,000 seconds of storm time (findings 103 and 104).

Stage 31 priced the treatment plant and went back to a loose end. TRCOST, the Storage Block's cost summary, was compiled from the C translation, and a port agrees with it on 400 plants. Its arithmetic adds up (finding 106). What it prices is another matter: a level whose code is blank or off its list is bypassed by the plant and priced as equipment by the summary, 6,905,008 dollars for seven blank codes (finding 107); the head of a pumping station adds 41 cents to 402,278 dollars (finding 108); a 25-mgd microstrainer plant is priced below a 20-mgd one (finding 109); and the alum of the high-rate filters is never charged (finding 111). The loose end was the division at TSTO112, left open in stage 21. TSTORG now runs as compiled code and agrees with that stage's port on 600 hydrographs (finding 113). When the inflow is above the pump rate and the same two steps running with the pump off, the card divides by zero; in the compiled C the start level is then not a number and the pump cannot start (finding 114).

Stage 32 ran the whole program. Until now each routine of the C translation was compiled alone, beside a harness that did the work of the routines around it, because the C needs a FORTRAN runtime library that could not be installed here. Stage 32 wrote that runtime (`checks/rt/rt.c`: the FORMAT reader and printer, the tapes, REWIND, END FILE, STOP and four arithmetic helpers) and built all 67 C files on it, unchanged. Ten card decks from the archive then went through the whole program, cards in and report out. Baker Street gives 95 of 95 flow and cost figures of the 1971 tables within 1 per cent and 88 to the printed digit, Wingohocking 150 of 153 dry-weather figures as printed, and the Receiving Water example the 52 stages of the manual's table within 0.0041 ft (findings 115 and 116). These are the scores the archive's own build recorded on libf2c, so they do not depend on which runtime reads the cards. The whole run also reached a card no single routine could: TRCHEK tests a time step that is a variable of its own, never set, so a plant with high-rate filters is refused in every run, and findings 77 to 79 describe cards the program as listed cannot reach (finding 118). Finding 107 was seen in a real deck: Baker Street with a level 5 code of 53 runs to the end with no message and is priced 92,499 dollars higher, under the label of another level (finding 120).

Stage 33 joined the blocks. One deck runs Runoff, Transport and Receiving Water in a row in the whole program, Transport's tape feeding the estuary, and the runtime hands back the tapes so the inflow at a junction can be read hour by hour. The hourly inflow is what the cards make of the tape (finding 121), and findings 103, 104 and 76, until now seen on one routine at a time, hold in the whole program: a storm that starts at 23:00 gives its first tape flow 1,236 cfs where the tape says 4.46, the last tape flow goes on for as long as the run lasts, and a 13-day run does not end (findings 125 to 127). Three things are new. The numbers on the tape are taken as junction numbers with no test, so an outfall numbered 60 loses the storm without a word (finding 122). With a tape the estuary has two clocks, the tide on the card's and the storm on the tape's (finding 123). And the rain cards are timed by the storm clock: when that clock starts 220 minutes or more into the day (with a tape the storm's hour, without one the initial time on the card), the whole storm of the manual's example, 0.89 in., lands in one step as 22.25 ft of water and the run stops on a velocity check (finding 124).

Stages 34 and 35 went back over earlier findings with the whole program. Stage 34 built counting copies of nine C files, each adding one statement at the card it counts, and ran the 1971 decks; the reports are the same bytes as the program as listed. Several findings that had only been read from the cards act on these decks, silently: ROUTE sets a conduit's flow to zero 45 times on Kingman Lake, making 16,138 cu ft of water its own equation does not allow (finding 128); QUAL sets 602 negative concentrations to zero on the same deck (finding 129); FINDA runs out of its table three times on Cincinnati (finding 130). Seven others never act on any of them (finding 131). Stage 35 traced one junction's load through the quality program: once the storm tape is read its steady load counts 1,440 times over (finding 132), and the restart tape holds the first hour 25 times (finding 133). The next section ranks what these runs show.

### Which findings act on a 1971 deck

The 1971 decks are the archive's typings of the decks printed in Volume II and the User's Manual. A finding counts here when a run of one of them, through the whole program as listed, reaches the cards it is about. Ordered by what they do to the numbers a user would read.

| Finding | Deck | How often | What it does to the result |
|---|---|---|---|
| 118, TRCHEK's time step | Kingman Lake, basin and plant | every run | the plant with high-rate filters is refused; Storage prints nothing more |
| 24, the last rain time | User's Manual Table 6-3 | once a run | about a third of a foot too much rise at hour 4 of the printed Table 6-4 |
| 119, a refused Storage run | Baker Street, three options | once | the third option is refused and MAIN stops on the next card |
| 129, QUAL's clip | Kingman Lake; Cincinnati; Baker Street | 602; 161; 9 concentrations | pollutant made where the mixing equation goes below zero; no message |
| 128, ROUTE's exits | Kingman Lake; Wingohocking; Cincinnati | 45; 10; 3 conduit steps | flow set to zero (water made) or passed on unchanged (water lost); under 0.04 per cent of the rain; no message |
| 130, FINDA above its table | Cincinnati | 3 calls | the area of an earlier call is used |
| 5, the Horton clock | Baker Street (storm at 23:00) | every step | infiltration read on the clock, not from the start of the rain |
| 33, surcharge | Baker Street; Kingman Lake; Cincinnati | 40; 150; 30 steps | surcharge stored and printed; the gap between the capacity tested and the capacity granted never decides a step |

Findings 103, 104, 122 to 124 and 132 need a deck with a tape into Receiving Water, and no 1971 deck in the archive has one; the chain deck of stage 33 shows them. Findings 77 to 82 and 111 need a plant with high-rate filters that TRCHEK lets through, which as listed none does.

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

### The twenty-eight stages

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
| 13 | Receiving | SWFL 238-253, 347-351, 358-382, 432-436, 460-492 | The last rain break is not divided by DELT; which days get the storm; friction is implicit and cannot reverse a flow; channel flows cancel over the network; a drying junction is emptied by assignment; the full step has no bed test. | Six checks R1-R6 with a Python port of the routine, against Table 6-4 of the 1971 User's Manual |
| 14 | Swqual | LOOP 100-133, 155-160, 195-262; INQU346-352; SWQU 68-70, 111-116, 139-149 | A junction's steady load is multiplied by 1440 on the tape path; the restart tape holds the first hour NQCYC times; advection obeys a maximum principle but is not in flux form; oxygen stays between zero and saturation; BOD stops decaying without oxygen; the day mean is the trapezoid average. | None. Three places checked against the listing page images |
| 15 | Trans | TRAN402-443, 480-481; INIT 55-56; DWLO 96-116; ROUT 56-82; TRAN 40 | Surcharge stores exactly what the conduit refuses, but tests QMAX and grants QFULL; infiltration is counted once per barrel in the time loop and once in the initial condition; ROUTE is called at most NITER times; dry-weather deposition conserves solids hour by hour; SURGE2 shares storage with P2. | None. One place checked against the listing page image |
| 16 | Plugs | PLUG 23-41, 58-75; STRA139, 177-184, 201-204; TPLU 40A-43 | Card PLUG 30 makes BACK too large by VOLOUT - VOLIN with the storage STRAGE passes; the outflow volume still adds up, but plugs release more or less than themselves; an exact zero part-plug stops the run. | Three checks S1-S3 with PLUGS ported to exact arithmetic |
| 17 | Treat | STOR 76; STRA 16; SROU 17, 31; STRD 31, 312-319; TREA194-200, 254-264, 289-322 | DT is converted from minutes to seconds twice on the way into SROUTE, so a gravity basin stores 60 times the volume its flows give and passes on a sixtieth of its rated outflow; the no-flood split sends a full basin QOMAX even when less arrived; the bypass conserves; the clock is right. | Four checks T1-T4 with SROUTE, INTERP and the orifice table ported to exact arithmetic |
| 18 | Levels | TREA388-396, 604-624, 730-749, 772-775; BYPASS; TRLINK; SEDI 43-76; KILL 8-14 | Bar racks take out a fixed 5.40 mg/l of solids whatever arrives; microstrainers and sedimentation tanks take a fixed flow and can leave a negative one; two divisions by zero; the chlorine tank's BOD is not monotone at 12 mg/l; a second chlorination forgets the first; the cascade of levels conserves. | None. Three places checked against the listing page images |
| 19 | Filth | FILT 84-142, 188-254, 264-303, 325-341 | The correction to a measured dry-weather flow leaves the system above the measurement by AINFIL^2/(ADWF+AINFIL); the default sewage strengths match 100 gallons per person where the comments say 85; a guard that tests one area and divides by another; dwellings without people send no coliforms. | None. Three places checked against the listing page images |
| 20 | Special | ROUT186-222, 264-285; TRAN386-397; QUAL 66-76; FIRS 98, 119 | The lift station conserves and its wet well has no top; the flow dividers conserve; the next elements pick up a divider's water only if exactly one of two is named by GEOM3; the weir divider has no floor. | None. One place checked against the listing page image |
| 21 | TStorage | TSRO 39-83; TSTR301-383; TSTO 85-155, 158, 187-201; TPLU 36-46; ROUT224-254; STRA 68-136, 139, 177-178; SROU 56-57 | Transport's storage element converts DT once and carries the plug offset of finding 38. In both blocks the plug volumes of a gravity basin are booked after the old rates are replaced. The pump's start level is overwritten by cards marked temporary; its run fraction is tested only for a negative value; each pump cycle passes on more or less water than the basin gave up; pollutant released on the step the pump stops reaches no element. | Seven checks on two ports in exact arithmetic (not the engine), all pass. Six places checked against the listing page images |
| 22 | Tabular | ROUT138-184; FIND 28-44; ROUT 60-81; DEPT 42-44; TRAN208; DATA 59-62, 77-292 | The circular pipe and ten other types are routed by a search of the flow table, and what is stored satisfies the continuity equation exactly. IOLD is never updated, so the search always runs up from the first segment. FINDA has no answer for a flow ratio above the table and uses the ALPHA of an earlier call. Five printed depth tables fall as the area grows; the circular one is wrong at two entries, and the water-surface slope inherits it. | Six checks: the tables parsed from the DATA cards, a port of the solve and of FINDA in exact arithmetic (not the engine), the circle. All pass. Six places checked against the listing page images |
| 23 | Qfull | ROUT 55-82; TRAN125-133, 402-438, 475-481; FIRS 54-57, 104-115; INIT 56-83 | Each call moves QFULL half way to a target that is never below FIRST's value; the first call reads the old time level and the later ones the new. A uniform flow cannot see the depth table. A settled conduit gains QFULL*WD times the residual of its answer, and the upward search takes answers from the segment below within EPSIL. | Eight checks on a float64 port of a chain of circular pipes and an exact one-conduit port (not the engine), all pass. One more place checked against the listing page image |
| 24 | Functional | PSI 43-87; DPSI 46-84; NEWT 31-55; FIRS 60-101; DEPT 50-79; RADH 69-77 | DPSI is the slope of PSI for the rectangular conduit and the one with a triangular bottom. In the basket-handle arch it is a tenth of the slope and NEWTON seldom arrives; in the round-bottom conduit one card lacks a chain factor and one lacks ALPHA. A wrong slope can stop NEWTON but cannot move its answer. | Five checks on a float64 port of FIRST, PSI, DPSI, DEPTH and NEWTON (not the engine), and sympy for the derivatives. All pass. Three places checked against the listing page images |
| 25 | Slop | SLOP 32-70; TRAN153-176, 350-352; MAIN 4-58; STOR 36-37 | The order of computation puts every element after its upstream elements and, for a network without loops whose upstream numbers are all elements, holds every element. With a loop or a number that is no element, that element and everything downstream are left out, and the unfilled entries are zeros at the end. A Storage card does not move the tape counters. | SLOP.c, the f2c translation, compiled unchanged with a stand-in header and run on 1,000 networks; six more checks, three with the compiled routine and three on the card text. All nine pass. Six places checked against the listing page images |
| 26 | Highrf | HIGH 23-124; TRTD428-439; TRCH 96-112; TRLI 24-39 | The design cards give an even number of units at OPRAMA; the head loss is HM at SQM; in the first run the bed is credited with what the flow loses. HIGH 65 with 659 credits 695/659 of the other cards; a card with 10.0 minutes credits 10/DT of one with DT; filter-run steps add nothing to SBOD; the effluent is negative below the backwash rate; one BIG is the maximum of a run. | HIGHRF.c and TRLINK.c compiled unchanged with a stand-in header and run on 300 storms (45,322 steps) against a float64 port; eight checks, all pass. Five places checked against the listing page images |
| 27 | GutterOrder | HYDR 67-87; RHYD171-207; GUTT 25-34 | The loop that builds the order is a queue: every gutter it reads has its upstream gutters later in the list found, so earlier in the order of computation, and the list is closed under 'drains into'. Gutters whose way downstream never reaches the inlet are never listed. The shift leaves the array as it was above the order. | The Runoff C engine with its probes: 200 shuffled decks, a loop deck, a 100-gutter deck, eleven gutters at the inlet, a dummy gutter; a port of the array cards on 3,000 card sets; seven checks, all pass. Four places checked against the listing page images |
| 28 | SfqualLoads | SFQU184-289, 428 | ATOT for an inlet is the first two areas, twice the third, three times the fourth and so on, never below the true area and above it from the third subarea. Soluble BOD washed off and catch-basin BOD never exceed what was held. An inlet's coliforms are one factor times its solids. TCCOLI of a two-subarea inlet after n steps holds n c1 + n(n+1)/2 c2. | The Runoff C engine and two changed copies of sfqual.c: thirty acres split one to six ways, a bit-for-bit check of ATOT, coliform factors read from the tape, the printed average coliforms against the two-subscript total, zero dry days, a land use of 7; eight checks, all pass. Three places checked against the listing page images |
| 29 | Melt | INFI 18-103; TSTC 31-93; TSTR150, 182 | The daily table keeps the twelve monthly values and every day lies between its two months; FORTRAN's division drops the fraction downward on a rising stretch and upward on a falling one. MFREZ is a day above 750 or 361; the freezing area is at least 1; MLTEN is between MLTBE and 361; the divisor of INFI 96 is positive. A groundwater figure replaces the other three sources. Outlet type 9 takes the branch of type 6 in TSTCST; a flooded unit ends the list of summaries; an acre and a cubic yard cost the two unit prices. | INFIL.c and TSTCST.c compiled unchanged: 3,000 melt cases against a port, one climate with three starting months, a storm on day 360, the groundwater case; 300 cost summaries, flooded units, the nine outlet types. |
| 30 | Boundary | LOOP167-190, 241; SWFL144, 171-173, 254-307, 370-382, 472-482 | Over an ebb XME is at least 1 and XMEO no more than the largest excess times the outflow; the flood concentration lies between the ocean's and the ebb's. The source step turns the flood load into concentration times QIN over VOL, with no DELTQ; it never lowers the junction; two half steps add twice one step. An ebb step leaves MADD alone; a still step restarts the sums. A weir pass books the weir flow of the level it started from; the half step differs from a single count by DELT2*QOU/AS. The first tape step multiplies the tape flow by 1 + TZERO/DELT; past the tape the last flow is current until 1,000,000 s, and from then no pass leaves the loop. Card inflow is a line between cards and beyond them. The wind force has the sign of minus the cosine. | SWFLOW.c and LOOPQL.c compiled unchanged: the manual's deck against its printed table; a weir with three time steps and two pond areas; a crest above the water; tapes that start at 0:00 and 13:00; a 14-day run; cards closer than DELT; five wind directions; 120 quality cases against a port; one tide at three quality steps; SWFLOW's records through LOOPQL. |
| 31 | Trcost | TRCO 41-441; TREA379-691; HIGH126-129; TSTO109-114 | The capital recovery factor is above the interest rate, and for one year is one plus the rate. The head term of a pumping station is under three tenths of a cent a foot; the station's cost curve is continuous at 100 mgd; the power charge is the unit cost times the kilowatts. Microstrainers of 25 mgd or more cost less than a smaller plant over two thirds the size. A code off the list is a bypass in TREAT and equipment in TRCOST. Scrapers go with code 33. The chemical cost is free of the alum. On the steps after the crossing the fraction of TSTO112 is above 1 when the inflow rises, negative when it falls, and its divisor is zero when the inflow repeats. | TRCOST.c compiled unchanged: 400 plants against a port, the nineteen module sizes, blank codes, alum at a hundred times the price, blank index cards. TSTORG.c with TINTRP.c, TPLUGS.c and TSROUT.c compiled unchanged: the stage 21 basin, 600 random hydrographs against that stage's port, a steady inflow above the pump rate. |
| 32 | Cards | MAIN 6-8, 16, 39-45A, 60; TRCH 2-17, 99-112; TRTD 75-99; TRCO420-421 | A number against the right edge of its field reads the same whether blanks are skipped or taken as zeros; each blank after it multiplies it by ten under the zero rule and changes nothing under the skip rule; an all-blank field is zero. -6P multiplies by a million. A time step of zero passes none of TRCHEK's six tests; what passes lies between 0.4999 and 10.0001. A listed treatment code takes a label of its own level; one past the list takes the first label of the next level; a blank code takes a label before the table. | The whole program, 67 C files unchanged on the runtime `checks/rt/rt.c`: ten decks (2869 cards, 29,388 numeric fields), the archive's scoring scripts, three changed copies of one C file each (twelve checks, K1 to K12). Three places checked against the listing page images |
| 33 | Chain | SWFL112-154, 238-281; STOR 36-37; PRTO113X | The storm clock and the tide clock stay apart by the difference of their starts and agree only when the starts agree. A pass through the rain cards with the clock at or past the last rain time leaves PREC as the whole depth of the storm, undivided; the water put on is DELT times the storm. With days of 25 hours and a storm from midnight, runs of up to 12 days stay below 1,000,000 seconds of storm clock and runs of 13 or more reach it; a later start reaches it sooner. | The whole program on a chain deck built for the purpose (Runoff, Transport, Receiving Water; 128 cards), with the tapes read back from the runtime: nine checks, M1 to M9, two changed copies of SWFLOW.c, a port of cards SWFL254-281. Two places checked against the listing page images |
| 34 | Counts | ROUT 96-98, 113-135; QUAL142; FIND 35-43; TRAN408-416; TREA396 | The zero-flow exit of ROUTE makes exactly C2*QFULL*WD*DT cubic feet of water, positive whenever it is taken; the QFULL exit loses water when the equation's line passes above the full point; a solution of the equation leaves nothing out. QUAL's clip adds minus the concentration times the volume when the concentration is negative, and nothing otherwise. | Counting copies of nine C files on the 1971 decks (Baker Street twice, Wingohocking twice, Kingman Lake twice, Cincinnati); the same reports to the byte; eight checks, P1 to P8 |
| 35 | Counts | INQU349-351; LOOP106, 132, 288; SWQU143-147 | For a junction whose storm loads on the tape are zero, the tape path uses 1440 times the steady load the card path uses. | A tracing copy of LOOPQL.c on the chain deck of stage 33; the restart tape read back from the runtime; the manual's estuary at a uniform concentration with a clean ocean; four checks, N1 to N4 |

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

Stage 34 counted these exits on the 1971 decks: they act silently on Kingman Lake, Wingohocking and Cincinnati, and the zero-flow exit makes water (finding 128).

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

Stage 34 counted the clip on the 1971 decks: 602 times on Kingman Lake, 161 on Cincinnati, 9 on Baker Street (finding 129).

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

Theorem `sroute_balance`: while TERM is not negative, the storage changes by exactly DT/2 times (old plus new inflow, minus old plus new outflow), for any value INTERP returns. A coarse or wrong storage table changes the outflow hydrograph; it cannot lose or make water. `lerp_storage_nonneg`: if every table point has AO2DT2 no greater than ATERM, the interpolated storage is never negative, and `lerp_between` keeps the outflow between the two table values. This is SROUTE in its own DT. Finding 40 is about which DT that is.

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

### 24. Receiving Water: on the step that reaches the last rain time, the rate is not divided by the time step

```fortran
      PREC=0.                                                           SWFL244
  390 IF(KRAIN-INRAIN) 395,410,410                                      SWFL245
  395 IF(TIME-INTIME(KRAIN+1)) 405,400,400                              SWFL246
  400 PREC=PREC+RAIN(KRAIN)*(INTIME(KRAIN+1)-TOLD)/(12.*3600.)          SWFL247
      KRAIN=KRAIN+1                                                     SWFL248
      TOLD=INTIME(KRAIN)                                                SWFL249
      GO TO 390                                                         SWFL250
  405 PREC=(PREC+RAIN(KRAIN)*(TIME-TOLD)/(12.*3600.))/DELT              SWFL251
      TOLD=TIME                                                         SWFL252
  410 CONTINUE                                                          SWFL253
```

Label 400 adds up rain depth in feet across the breaks inside a step. Label 405 adds the last piece and divides by DELT, which turns the depth into the rate that SWFL 370 and SWFL 487 need. When label 400 has just used up the last break, the test at 390 jumps straight to 410 and the division at 405 never happens. PREC is then a depth in feet, used as feet per second.

Theorems `prec_inside` and `prec_one_break`: on every other step the cards are exact, the depth applied is the depth that fell. Theorems `prec_last_break` and `prec_last_break_depth`: on that one step the depth applied is DELT times the depth that fell. It happens once in a run, on any deck with two or more rain cards whose last time falls inside the run. The f2c C repeats the cards label for label (SWFLOW.c, L390 to L410), so the Fortran and the C agree here and both carry it.

![Volume IV program listing, PDF page 230 (printed page 232): cards SWFL237 to SWFL254.](evidence/SWFL238-253_volume_IV_listing_page230.png)

*Volume IV program listing, PDF page 230 (printed page 232): cards SWFL237 to SWFL254.*

The example deck of the 1971 User's Manual (Volume III, Table 6-3) has DELT = 300 s and its last rain time at 225 minutes, with 0.21 in/hr before it. The Lean examples give PREC = 7/4800: 5.25 inches of rain in one five-minute step where 0.0175 inch fell. Over the storm the cards put 6.1225 inches on the water; with the division they would put 0.8900.

The same manual prints the result of that deck: Table 6-4, the stage at each hour of day 2. A Python port of the routine (`checks/swflow_port.py`, 18 junctions and 28 channels, double precision) was run both ways against the printed table.

| Hour of day 2 | Junction 2, printed in 1971 | Port, cards as printed | Port, with the division | Junction 8, printed in 1971 | Port, cards as printed | Port, with the division |
|---|---|---|---|---|---|---|
| 2 | -1.0295 | -1.0295 | -1.0295 | -1.0457 | -1.0457 | -1.0457 |
| 3 | -0.5553 | -0.5562 | -0.5562 | -0.5435 | -0.5447 | -0.5447 |
| 4 | 0.3503 | 0.3478 | 0.0057 | 0.4132 | 0.4106 | 0.0167 |
| 5 | 0.5911 | 0.5915 | 0.4912 | 0.5852 | 0.5857 | 0.4982 |
| 6 | 0.8205 | 0.8209 | 0.8630 | 0.8807 | 0.8811 | 0.9067 |
| 12 | -1.9403 | -1.9404 | -1.9408 | -1.9501 | -1.9502 | -1.9504 |
| 25 | -0.6431 | -0.6428 | -0.6319 | -0.6087 | -0.6084 | -0.5990 |

With the cards as printed the port matches all 52 printed stages within 0.0026 ft (mean difference 0.0003 ft). With the division it differs by 0.345 ft at junction 2 and 0.396 ft at junction 8, both at hour 4, the first printed hour after minute 225. The table in the 1971 manual therefore shows this slip: about a third of a foot of the rise between hours 3 and 4 is rain that did not fall.

### 25. Receiving Water: which rain is used, and on which day

```fortran
      IF(NT.LT.NQSWRT) GO TO 350                                        SWFL203
      IF(NT.LE.NQSWRT) GO TO 520                                        SWFL238
```

- The rate on rain card k runs from its own time to the next card's time (SWFL 246-251). The first rate also covers time zero up to its own time, so it runs for two intervals: in the manual's deck RAIN(1) = 0.03 in/hr supplies 0.0150 inch, 30 minutes of it (check R5).
- The last rate is never used. Changing RAIN(15) from 0.21 to 99 in/hr leaves the output identical (check R4).
- Printing and the quality tape start on day NQSWRT (SWFL 203, `.LT.`). Rain and inflow hydrographs start the day after (SWFL 238, `.LE.`). Theorem `first_written_day_no_storm`. The manual's deck has NTCYC = 2 and NQSWRT = 1, so its storm falls on day 2.
- Theorem `storm_never_applied`: a run with NTCYC no larger than NQSWRT gets no rain and no hydrograph at all. With NTCYC = 1 the port applies 0.0 inch (check R6). The cards print no message.

### 26. Receiving Water: friction is taken at the new velocity and cannot reverse a flow

```fortran
      TEMP=DELT*AK(N)/RNT**1.3333333                                    SWFL432
      DELV1=0.5*((1./TEMP+2.*ABS(V2))-                                  SWFL433
     1SQRT((1./TEMP+2.*ABS(V2))**2-4.*V2**2))                           SWFL434
      DELV1=-SIGN(DELV1,V2)                                             SWFL435
      V(N)=V(N)+DELV1+DELV2                                             SWFL436
```

This is a property. Theorem `fric_implicit`: the new speed solves speed + TEMP*speed^2 = |V2|, the friction term evaluated at the new velocity (backward Euler), solved in closed form by the quadratic. Theorems `fric_bounds`, `fric_never_reverses_pos` and `fric_never_reverses_neg`: for any time step and any roughness the friction step takes off between nothing and the whole speed. A forward flow stays forward and a backward flow stays backward. The square root is an assumption in Lean (any non-negative number with the right square), because core Lean has none.

### 27. Receiving Water: the network conserves water, step by step

```fortran
  820 SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL487
      HN(J)=H(J)-DELT*SUMQ/AS(J)                                        SWFL488
      VOL(J)=VOL(J)-DELT*SUMQ                                           SWFL489
```

Theorem `channels_cancel`: each channel adds its flow at one end and subtracts it at the other, so over any network of junctions 1 to n the channel terms add to zero. It is proved by induction over the channel list, for any number of channels, loops and parallel channels included. Theorem `network_step_conserves`: the volume changes of all junctions add up to DELT times the outside terms alone (inflow, outflow, evaporation, rain). Theorem `node_stage_volume`: AS times the stage change equals the volume change, so the stage ledger and the VOL ledger move together. Theorem `tide_node_balance`: at the tide junction the ocean flow is defined as whatever closes the balance, so that junction balances by construction.

The theorem assumes the junction's channel table NCHAN agrees with the channel ends NJUNC, which INDATA builds (INDA249 to INDA304); that agreement is read from the cards, not proved.

### 28. Receiving Water: a junction that dries is emptied by assignment, and the full step never looks

```fortran
      HT(J)=H(J)-DELT2*SUMQ/AS(J)                                       SWFL371
      IF(HT(J)+DEP(J).GT.0.) GO TO 660                                  SWFL372
      HT(J)=-DEP(J)                                                     SWFL373
      VOL(J)=0.                                                         SWFL374
      AS(J)=-AS(J)                                                      SWFL375
      HN(J)=-DEP(J)                                                     SWFL462
      IF(AS(J).LE.0.) GO TO 900                                         SWFL463
```

When the half-step stage reaches the bed, the stage is set to the bed, VOL is set to zero and the junction's channels are closed for the step (SWFL 385-398). Theorem `dry_node_ledger`: the water the junction still held, AS*(H+DEP), leaves the model without flowing anywhere. Theorem `dry_node_loss_bound`: that amount is less than half a step of the junction's net outflow.

The full step has no such test. Theorem `full_step_below_bed`: if DELT times the net outflow exceeds what the junction holds, HN ends below the bed, and no card between SWFL 488 and SWFL 520 looks. Theorem `half_check_passes_full_goes_below`: with the same net outflow at both halves, a junction holding between half a step and a whole step of it passes the dry check and then ends below the bed. The cards recompute the flows between the half step and the full step, so whether this happens on a given deck is not known from this work. It did not happen on the manual's deck.

### 29. Receiving Water quality: on the tape path a junction's steady load is multiplied by 1440

```fortran
 2301 MADD(J,KC)=MADD(J,KC)*0.1857                                      INQU349
      CSPIN(J,KC)=MADD(J,KC)                                            INQU351
      MADD(J,K)=CSPIN(J,K)+(CE(K,L,1)+SLOPE(L)*(TIME-TEO(K)))*0.1857    LOOP159
 2010 MADD(J,K)=CSPIN(J,K)*DELTQ/.1857                                  LOOP106
 2020 MADD(J,K)=MADD(J,K)+CT(K,L,I1)*(TT(I2)-TTP)                       LOOP112
 2045 MADD(J,K)=(MADD(J,K)+CT(K,L,I1)*(TIME-TTP))/DELTQ *  267.408      LOOP132
```

CSPIN is each junction's own steady load, read in pounds per day and stored in (mg/l)*cfs after the factor 0.1857 (INQU349-351). When storm loads come from cards, LOOP159 adds the card load to CSPIN and the steady load goes through unchanged (theorem `card_load_steady`). When they come from the interface tape, LOOP106 divides CSPIN by 0.1857, which takes it back to pounds per day, adds the tape loads in pounds per minute, and LOOP132 converts the sum with 267.408, the factor for pounds per minute. Theorem `conv_267`: 267.408 = 0.1857 * 1440. Theorem `tape_load_split`: the tape part comes out right and the steady part comes out as 1440 * CSPIN. Theorem `tape_load_steady_1440`: with nothing on the tape, the same junction gets 1440 times the load the card path gives it.

![Volume IV program listing, PDF page 214 (printed page 216): cards LOOP100 to LOOP107.](evidence/LOOP100-107_volume_IV_listing_page214.png)

*Volume IV program listing, PDF page 214 (printed page 216): cards LOOP100 to LOOP107.*

![Volume IV program listing, PDF page 215: cards LOOP130 to LOOP132, enlarged.](evidence/LOOP130-132_volume_IV_listing_page215.png)

*Volume IV program listing, PDF page 215: cards LOOP130 to LOOP132, enlarged.*

It acts from the second day cycle on, at every junction that is an input point of the tape and has a steady load of its own for one of the tape's constituents. The f2c C carries the same cards (LOOPQL.c lines 321 and 404). The example deck of the User's Manual has no tape and no steady loads, so no printed table shows it. Stage 35 ran it in the whole program on the chain deck and traced the load: 1,440 times on the day the tape is read (finding 132). The finding rests on the cards, the listing images and the algebra.

### 30. Receiving Water quality: the restart tape holds the first hour, NQCYC times

```fortran
      DO 4465 I=1,NQCYC                                                 SWQU143
      REWIND N10                                                        SWQU144
      READ(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU145
      WRITE(N40)NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU146
 4465 CONTINUE                                                          SWQU147
```

The REWIND is inside the loop, so every pass reads the first hydraulic record again. Theorem `restart_tape_repeats_first`: the restart tape holds that record NQCYC times. Compare SWQU 123-127 a few cards above, which copies the same file correctly with the REWIND after the loop.

![Volume IV program listing, PDF page 240: cards SWQU121 to SWQU151.](evidence/SWQU121-151_volume_IV_listing_page240.png)

*Volume IV program listing, PDF page 240: cards SWQU121 to SWQU151.*

A restarted run reads those records back as its hydraulics (INQU138-140) and sets ISWCH(10) = 1, which skips the refresh at SWQU122. Every quality cycle of a restarted run therefore uses the flows, velocities and volumes of the first cycle of the day. The C has the rewind inside the loop as well (SWQUAL.c line 398).

### 31. Receiving Water quality: advection obeys a maximum principle, and is not in flux form

```fortran
      IF((ABS(U(N)*DELTQ)).GT.LEN(N)) U(N)=SIGN(LEN(N)/DELTQ,U(N))      LOOP211
      SUMQ=SUMQ+ABS(Q(N))                                               LOOP212
  250 DCDT(J,KC)=DCDT(J,KC)+ABS(Q(N))*(U(N)*(C(JL,KC)-C(JH,KC))/LEN(N)) LOOP214
      DCDT(J,KC)=(DCDT(J,KC)/SUMQ)*DELTQ                                LOOP219
      C(J,KC)=C(J,KC)+DCDT(J,KC)                                        LOOP230
      IF(C(J,KC).LT.0.) C(J,KC)=0.                                      LOOP231
```

Only channels flowing into a junction count (LOOP 209-210). Theorem `sweep_range`: after the clip at LOOP211 the fraction of a channel swept in one quality cycle is between 0 and 1. Theorem `advect_bounds`: the new concentration is a weighted average of the junction's own and the upstream ones, so if they all lie between two values, the result does too. It is proved for any number of inflow channels and any quality time step. Theorem `advect_nonneg`: advection never makes a concentration negative, so the test at LOOP231 has nothing to do in exact arithmetic. These are properties.

The step is not a mass balance. Theorem `advect_mass_one_channel`: for a junction fed by one channel, the mass the junction gains differs from the mass the channel delivers by DELTQ * U * (C upstream - C) * (VOL/LEN - A). The two agree only when the junction's volume equals the channel's area times its length. The junction's volume comes from its surface area on the junction card, and the cards do not tie that to the channel geometry.

### 32. Receiving Water quality: oxygen, BOD, sources and the day mean (properties)

- Theorem `do_range`: after LOOP 253-260 dissolved oxygen lies between zero and saturation.
- Theorem `bod_range`: BOD never goes negative and never rises, for a decay fraction between 0 and 1 per quality cycle.
- Theorem `bod_stops_without_oxygen`: LOOP254 limits the BOD removed to the oxygen present, so with no oxygen in a junction its BOD does not decay at all.
- Theorem `source_mass`: LOOP241 puts exactly MADD * DELTQ of mass into the junction.
- Theorem `day_mean_trapezoid`: SWQU116, LOOP273 and SWQU 70 together print the trapezoid-rule average of the concentration over the day.

### 33. Transport: surcharge keeps every cubic foot, but tests one capacity and grants another

```fortran
   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407
      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A
      IF(QI(M).LE.QMAX(M)) GO TO 95                                     TRAN408
      QFULL(M) = P1(M)*SQRT(SLOPE(M))                                   TRAN412
      NNEED=INUE(M,1)                                                   TRAN413
      SURGE2(NNEED) = (QI(M)-QFULL(M))*DT*BARREL(M)                     TRAN414
      QI(M)=QFULL(M)                                                    TRAN416
      QI(M)=TOTAL+RNOFF(NNEED)+SURGE2(M)/DT+DUMY1                       TRAN429
```

Theorem `surcharge_split_conserves`: the flow a conduit refuses is stored at the upstream manhole exactly. Theorem `surge_returned_whole`: TRAN429 gives the whole stored volume back as flow in the next time step. No water is lost in the exchange.

The test and the grant use different capacities. TRAN408 compares the offered flow with QMAX = P4*QFULL (FIRS106, ROUT 81), the largest flow the section can carry, and TRAN416 then gives the conduit QFULL. P4 is 1.08 for a circular pipe and between 1.045 and 1.077 for the other tabulated shapes (BLKDATA); the rectangular shapes compute theirs from PSI, and the three user-supplied types have 1.0. Theorem `accept_not_monotone`: where QMAX is above QFULL, an offered flow just above QMAX is cut to QFULL, so more offered flow means less accepted flow. Theorem `surge_min`: a conduit cannot surcharge a little. The first surcharged step stores more than (QMAX - QFULL)*DT per barrel, which for a circular pipe is 8 percent of a full-pipe time step.

![Volume IV program listing, PDF page 50 (printed page 49): cards TRAN390 to TRAN415.](evidence/TRAN390-415_volume_IV_listing_page50.png)

*Volume IV program listing, PDF page 50 (printed page 49): cards TRAN390 to TRAN415.*

### 34. Transport: infiltration is counted once per barrel

```fortran
      SUM1 = SUM1+QINFIL(M)+QDWF(M)*DVDWF(KDAY)*HVDWF(KHOUR)            INIT 55
      Q(M,1,1) = SUM1/BARREL(M)                                         INIT 56
   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407
      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A
  116 QI(M) = QI(M)*BARREL(M)                                           TRAN442
```

INFIL gives each conduit one share QINFIL(M) and does not look at BARREL. The initial condition adds that share before dividing by the number of barrels (theorem `infil_initial_once`: the element carries TOTAL + QINFIL). The time loop adds it after dividing, and TRAN442 multiplies by BARREL again (theorem `infil_step_per_barrel`: the element carries TOTAL + BARREL*QINFIL). Theorem `infil_step_minus_initial`: the two routines differ by (BARREL - 1)*QINFIL. They agree for single-barrel conduits. On a deck with a multi-barrel conduit, the system receives more infiltration than the QINF the user gave, and the first time step starts from an initial flow that the loop does not reproduce. Card TRAN407A carries an inserted-card number, and it is in the 1971 listing.

### 35. Transport: the iteration loop always ends (a property)

```fortran
      ITER=NITER                                                        TRAN423
  115 CALL ROUTE(NITER)                                                 TRAN435
      ITER = ITER+1                                                     TRAN437
      IF(ITER.GT.NITER) GO TO 115                                       TRAN438
      IF (ITER-NITER.GE.NITER-1) ITER=0                                 ROUT 79
```

TRAN438 jumps backwards while ITER is ABOVE the limit, which reads like an endless loop. ITER is in COMMON and ROUTE resets it. Theorem `route_calls_exact`: for a conduit that is not full, needs iterations and never meets the convergence test at ROUT 76, ROUTE is called exactly NITER times per time step, then the loop ends. With the default NITER = 4 that is four calls.

### 36. Transport: dry-weather deposition conserves solids; the DWDAYS multiplier does not follow the hourly rule

```fortran
      SCOUR(M)=SCOUR(M)+PCT2*SUM2*3600.                                 DWLO102
      SUM3=(1.0-PCT2)*SUM2+(1.0-PCT1)*SCOUR(M)/3600.                    DWLO103
      SCOUR(M)=PCT1*SCOUR(M)                                            DWLO106
      SCOUR(M)=DWDAYS*SCOUR(M)                                          DWLO112
```

Theorem `dw_hour_conserves`: in each hour, bed plus outflow equals old bed plus load. Theorem `dw_hour_keeps_square`: the hour's load is deposited at PCT and the bed, new deposit included, is then kept at PCT, so PCT squared of an hour's load is still on the bed at the end of that hour.

Theorem `dw_bed_bounded`: under that hourly rule, with a steady load L, the bed can never pass PCT^2*L/(1-PCT), however many hours it runs. DWLO112 instead multiplies one day's bed by DWDAYS, as its comment says (ASSUME SAME BED LOAD ACCUMULATION FOR EACH DWDAY). With PCT = 1/2 and one pound an hour the hourly rule holds the bed below 0.5 lb for ever; five dry days by DWLO112 give 2.5 lb. The cap at DWLO116, half the pipe volume, still applies. This is the stated assumption, with its consequence measured.

### 37. Transport: SURGE2 shares its storage with P2

```fortran
      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) TRAN 40
      NNEED=INUE(M,1)                                                   TRAN413
      SURGE2(NNEED) = (QI(M)-QFULL(M))*DT*BARREL(M)                     TRAN414
   95 NNEED=INUE(M,1)                                                   TRAN421
      SURGE2(NNEED)=0.0                                                 TRAN422
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66
```

On every time step each conduit writes SURGE2 of its first upstream element: zero at TRAN422, or a volume at TRAN414. SURGE2 and P2 are the same storage. For a manhole P2 is unused, and the comment at TRAN410 says a manhole is assumed. No card checks it: SLOP orders the elements and TRCHEK checks treatment options only. If a deck joins two conduits directly, the upstream conduit's P2 (its depth-to-length ratio, FIRS 56) is overwritten on the first step. After that the depth term in its water-surface slope is gone (theorem `wslope_without_p2`), and DEPTH divides by P2*DIST at DEPT 76 and 79 for the round-bottom rectangular shape. This is an observation from the cards; no run was made.

### 38. Storage plug flow: one card makes each plug release more or less than itself

```fortran
        VIKK   = VOLIN(KDT)                                             PLUG 25
        VOKK   = VOLOUT(KDT)                                            PLUG 26
      SUM1 = 0.0                                                        PLUG 27
        SUM    = 0.0                                                    PLUG 28
 1000   SUM    = SUM + VOLIN(LP)                                        PLUG 29
      SUM1 = SUM + VOKK - VIKK                                          PLUG 30
        BACK = SUM1  - STOR                                             PLUG 31
 3000 CALL SROUTE                                                       STRA139
      CALL PLUGS                                                        STRA184
```

A plug is the water that entered in one time step. PLUGS walks back from the newest plug, adding volumes, until the sum passes what the basin holds. BACK is then the part of that last plug that has left. STRAGE calls SROUTE first, which moves STOR to the end of the step (theorem `strage_storage_step`), and then PLUGS. Theorem `back_off_with_end_storage`: with that storage, PLUG 30-31 gives the true value plus VOLOUT(KDT) - VOLIN(KDT). Theorem `back_right_only_if_balanced`: it is right only on a step whose inflow equals its outflow. Theorem `back_right_with_start_storage`: the same two cards are exact if STOR is the storage at the start of the step, which is the same thing as dropping card PLUG 30.

![Volume IV program listing, PDF page 182: cards PLUG 13 to PLUG 36.](evidence/PLUG13-36_volume_IV_listing_page182.png)

*Volume IV program listing, PDF page 182: cards PLUG 13 to PLUG 36.*

Cards PLUG 27 and PLUG 30 are indented differently from their neighbours. In TPLUGS, Transport's copy of the routine, the same two cards carry inserted-card numbers, TPLU 40A and TPLU 42A (listing PDF page 113). The comment at PLUG 16 still speaks of a STORE array. The cards read as a later change to a routine that was right without it.

Theorem `outflow_composed`: FRONT, the part of the first plug, is computed as a remainder, so the parts always add up to the step's outflow volume and the error does not show in the water balance. Theorems `front_offset` and `plug_two_step_total`: it moves water between the first and the last plug, and a plug that is last in one step and first in the next releases its volume plus the difference of the two errors.

PLUGS was ported to exact rational arithmetic (`checks/plugs_port.py`), statement for statement, and run on three level-pool basins with two 60-step storms, routed as SROUTE routes. One storm tails off to 1 cfs; the other stops, which takes the routine through its no-inflow branch (PLUG167-187). The port runs the variant without PLUG 30 as the start-of-step storage, which is the same arithmetic.

| Storm | Basin (storage / outflow, s) | Plugs that left | Without PLUG 30: share of itself each plug releases | As printed: smallest share | As printed: largest share | As printed: first-flush mass released |
|---|---|---|---|---|---|---|
| tails off to 1 cfs | 600 | 57 | exactly 1 for all 57 | 73 % | 134 % | 91.8 % |
| tails off to 1 cfs | 1500 | 54 | exactly 1 for all 54 | 41 % | 120 % | 82.6 % |
| tails off to 1 cfs | 6000 | 28 | exactly 1 for all 28 | 48 % | 104 % | 82.9 % |
| stops | 600 | 20 | exactly 1 for all 20 | 73 % | 134 % | 90.9 % |
| stops | 1500 | 20 | exactly 1 for all 20 | 41 % | 130 % | 81.3 % |
| stops | 6000 | 13 | exactly 1 for all 13 | 48 % | 106 % | 81.9 % |

Without the card every plug releases exactly itself, in exact arithmetic, in all six runs. As printed, plugs on the rising limb release less than themselves and plugs on the recession more, so a first flush is held back: with 300 mg/l in the first five plugs and 60 mg/l after, between 81 and 92 percent of the pollutant mass is released by the time the plugs have left. STRA232 keeps the rest on the reservoir ledger SBOD. This applies to plug-flow basins (IPOL = 1). Completely mixed basins (IPOL = 2) do not use FRAC. For a pumped outlet STRAGE sets the storage itself (STRA 81, 120) and the table above is the whole story; for a gravity outlet finding 40 comes first.

![Volume IV program listing, PDF page 180: cards STRA181 to STRA204.](evidence/STRA181-204_volume_IV_listing_page180.png)

*Volume IV program listing, PDF page 180: cards STRA181 to STRA204.*

Corrected in version 0.14. The port behind this table books trapezoid plug volumes, 0.5*(QINST+QINSTL)*DT with QINSTL the rate of the step before. That is what the pumped branch books (STRA 79), so the table stands for a pumped basin. For a gravity outlet it is not what the cards book: SROUTE has replaced QINSTL and QOUSTL before STRA177-178 read them. Finding 54 gives the cards and the table for that case. The theorems of this finding take the plug volumes as given and are not affected.

### 39. Storage plug flow: an exact zero stops the run

```fortran
 1200 IF(BACK) 1300,1400,2000                                           PLUG 35
 1400 WRITE(6,601)                                                      PLUG 39
  601 FORMAT('0 A PART-PLUG = 0.  EXECUTION TERMINATED.')               PLUG 40
      STOP 1400                                                         PLUG 41
```

Theorem `part_plug_zero_stops`: when the boundary between two plugs falls exactly at the outlet, BACK is zero and the program stops. The Lean example is a steady 600 cu ft per step through a basin holding 1,200 cu ft; the port stops there too (check S3). In floating point an exact zero needs volumes that add without rounding, which steady round-number flows can supply. The cards treat a legitimate state as a fatal error.

### 40. Storage: the time step is converted twice on the way into SROUTE

```fortran
        DT     = DT/60.0                                                STOR 76
      DT=DT*60.0                                                        STRD 31
 4100   DT2    = 0.5*DT                                                 STRD312
        AO2DT2(I) = QOUT*DT2                                            STRD318
 4150   ATERM(I)  = QOUT*DT2 + STOR                                     STRD319
      DT=DT*60.0                                                        STRA 16
 3000 CALL SROUTE                                                       STRA139
      DT=DT*60.0                                                        SROU 17
        DT2    = DT/2.0                                                 SROU 31
        STOR  = TERM - O2DT2                                            SROU 50
        QOUST = O2DT2/DT2                                               SROU 51
 9999 DT=DT/60.0                                                        SROU 74
```

STORAG keeps DT in minutes (STOR 76), which is what TREAT uses. Each routine written for seconds multiplies DT by 60 on entry and divides on exit: STRDAT, STRAGE, SROUTE and PLUGS. STRDAT is called from TRTDAT with DT in minutes, so its table is built with DT in seconds. SROUTE and PLUGS are called only from STRAGE (STRA139, STRA184), after STRAGE has already converted, so inside SROUTE the time step is 60 times the number of seconds. The call tree was read from all 66 files; no other caller exists.

![Volume IV program listing, PDF page 177: cards STRA 1 to STRA 26.](evidence/STRA1-26_volume_IV_listing_page177.png)

*Volume IV program listing, PDF page 177: cards STRA 1 to STRA 26.*

![Volume IV program listing, PDF page 186: cards SROU 1 to SROU 38.](evidence/SROU1-38_volume_IV_listing_page186.png)

*Volume IV program listing, PDF page 186: cards SROU 1 to SROU 38.*

Theorem `sroute_single_dt_outflow`: with one conversion SROUTE passes on the rated outflow. Theorem `sroute_double_dt_outflow`: with the second conversion it passes on one sixtieth of the rated outflow. Theorem `sroute_double_dt_storage`: the storage moves by 60 times the trapezoid inflow volume minus the trapezoid outflow volume of the step. (Version 0.13 called these the volumes STRAGE books; finding 54 shows it books something else.) Theorem `sroute_double_dt_steady`: the basin can settle only where its rated outflow is 60 times the inflow.

SROUTE, INTERP and the orifice table of STRDAT were ported to exact rational arithmetic (`checks/storage_dt_check.py`) and one storm was routed through one basin: 20,000 sq ft of plan area, 10 ft deep, an orifice passing 4*sqrt(depth) cfs, 5-minute steps.

| Step | Inflow, cfs | One conversion: outflow, cfs | One conversion: depth, ft | As printed: outflow, cfs | As printed: depth, ft |
|---|---|---|---|---|---|
| 1 | 1 | 0.029 | 0.007 | 0.029 | 0.437 |
| 2 | 3 | 0.144 | 0.036 | 0.098 | 2.180 |
| 3 | 6 | 0.398 | 0.099 | 0.165 | 6.111 |
| 4 | 10 | 0.841 | 0.210 | stopped | above the table |
| 5 | 14 | 1.491 | 0.373 | stopped | above the table |
| 6 | 12 | 2.161 | 0.540 | stopped | above the table |

With one conversion the storm passes in 60 steps with a peak depth of 0.87 ft and a peak outflow of 3.47 cfs, and every step balances exactly. As printed the basin stands at 6.11 ft after 3 steps, having received 2100 cu ft of its 200000 cu ft, and passes on 0.165 cfs where its rating gives 9.89. On the next step TERM is above the last table value and SROUTE stops with its message at SROU 70.

This acts on the gravity outlets, ISTOUT 1 (orifice) and 2 (weir). The pumped outlet, ISTOUT 6, does its own bookkeeping at STRA 68-136 with DT in seconds once and does not call SROUTE. The storage example printed in Volume II (Kingman Lake) is pumped, so no printed table shows this. In PLUGS the second conversion touches only DETENT, the detention times, which no other routine reads. The f2c C has both conversions (STRAGE.c line 115, SROUTE.c line 75). The four cards are set flush left, unlike the cards around them, as PLUG 27 and PLUG 30 are.

### 41. Storage: a full basin is sent QOMAX even when less arrived

```fortran
      IF (DEPTH .LT. DEPMAX)  GO TO 39                                  TREA254
      IF (QQIF .LE. 0.0)  GO TO 39                                      TREA255
        FR2ST      = QOMAX/QQIF                                         TREA256
        QIN(KDT)   = FR2ST*QQIF                                         TREA257
        BODIN(KDT) = FR2ST*BDIF                                         TREA258
        QQOF = (1.0-FR2ST)*QQIF                                         TREA261
        BDOF = (1.0-FR2ST)*BDIF                                         TREA262
```

When the basin stands at its maximum depth, the inflow is cut to QOMAX, the basin's largest outflow, and the rest goes to overflow. Theorem `noflood_split_conserves`: the two parts add up. Theorem `noflood_sends_qomax`: the basin is sent exactly QOMAX. No card asks whether the inflow is above QOMAX. Theorem `noflood_negative_overflow`: when the basin is full and less than QOMAX arrives, the basin is sent more water than arrived and the overflow is negative. Theorem `noflood_load_scaled_up`: the same factor is put on BOD, solids and coliforms, so more pollutant is sent to the basin than arrived, and the negative overflow loads go into the storm totals at TREA313-315. The comment at TREA252 says the inflow MAY NEED TO BE REDUCED; the cards also raise it.

### 42. Storage: the bypass conserves and the clock is right (properties)

- Theorem `treat_split_conserves`: at TREA289-322 every pound goes either to the plant or over the bypass. Theorem `ofact_range`: the bypassed fraction is between 0 and 1.
- Theorem `treat_clock_right`: the clock at TREA194-200 tests `.LT. 60`. It ends with KMIN under 60 and KHOUR under 24 and carries the time of day forward exactly, for a time step that is a whole number of minutes. Transport's clock, which tests `.GT.60`, does not (finding 19).

### 43. Treatment: bar racks take out a fixed amount of solids, whatever arrives

```fortran
 1200   WARM(1) = 6.0*QQIN(1)*0.646*DT/1440.0                           TREA388
        SSRM(1) = WARM(1)*50.0*0.15                                     TREA391
        BDRM(1) = 0.05*SSRM(1)                                          TREA392
        BDOU(1) = BDIN(1) - BDRM(1)                                     TREA395
        SSOU(1) = SSIN(1) - SSRM(1)                                     TREA396
```

The screenings are 6 cu ft per million gallons at 50 lb/cu ft and 15 percent solids, and the cards never look at what the water carries. Theorem `bar_rack_threshold_value`: that is 5.40 mg/l of suspended solids. Theorem `bar_rack_negative`: when the inflow carries less than 5.40 mg/l, SSOU is negative. BOD goes the same way below 0.27 mg/l. The effluent screens at level 5 (TREA660-666) are built the same, at 0.05 cu ft per million gallons, which is 0.045 mg/l.

![Volume IV program listing, PDF page 156: cards TREA361 to TREA400.](evidence/TREA361-400_volume_IV_listing_page156.png)

*Volume IV program listing, PDF page 156: cards TREA361 to TREA400.*

### 44. Treatment: microstrainers take a fixed backwash and divide by the solids removed

```fortran
      IF (SCIN(4) .LE. 70.0)  SCRM1 = SCIN(4)*SCIN(4)/140.0             TREA607
      IF (SCIN(4) .GT. 70.0)  SCRM1 = SCIN(4) - 35.0                    TREA608
        GPMSF  = 10000.0*FMS/SCRM1                                      TREA609
        QQRM(4)= 0.10*NMS                                               TREA614
        QQOU(4)= QQIN(4) - QQRM(4)                                      TREA615
        SCOU(4)= SSOU(4)/(QQOU(4)*0.646*8.35*DT/1440.0)                 TREA623
```

Theorem `ms_effluent_range`: the strained water carries between nothing and 35 mg/l, and the two branches meet at 70 mg/l. Theorem `ms_negative_outflow`: the backwash is 0.10 cfs per strainer whatever the inflow, so an inflow below that leaves the level as a negative flow. Theorem `ms_rate_divisor_zero`: with no solids in the inflow SCRM1 is zero, and TREA609 divides by it. TREA623 divides by QQOU, which is zero when the inflow equals the backwash.

### 45. Treatment: sedimentation takes a fixed sludge flow, and an empty basin divides by zero

```fortran
        QQRM(3) = SSRM(3)*20.0/(8.35*DT*449.0)                          SEDI 58
 3810 IF (QQRM(3) .LT. 0.1)  QQRM(3) = 0.1                              SEDI 60
        QQOU(3) = QQIN(3) - QQRM(3)                                     SEDI 63
 3820 IF (QQRM(3) .LT. 0.1 .AND. DEPTH .NE. 0.0)  QQRM(3) = 0.1         SEDI 65
      IF (DEPTH .EQ. 0.0)  QQRM(3) = 0.0                                SEDI 66
      IF (QQOU(3) .LT. 0.0)  QQOU(3) = 0.0                              SEDI 71
C                   MASS BALANCE INEXACT IN THIS CASE                   SEDI 72
 3850   SCRM(3) = SSRM(3)/(QQRM(3)*FACTOR)                              SEDI 73
        BCRM(3) = BDRM(3)/(QQRM(3)*FACTOR)                              SEDI 74
        SCOU(3) = SSOU(3)/(QQOU(3)*FACTOR)                              SEDI 75
```

Theorem `sedim_negative_outflow`: with separate tanks (ISTOR = 1) the sludge flow is at least 0.1 cfs, so an inflow below 0.1 cfs leaves as a negative flow; SEDI 60-63 has no test. With sedimentation in the storage basin (ISTOR = 2) the cards clip the outflow at zero and say so at SEDI 72. Theorem `sedim_empty_basin_zero_divisor`: when the basin's depth is zero, SEDI 66 sets the sludge flow to zero and SEDI 73-74 divide by it. SEDI 75 divides by the outflow that SEDI 71 has just set to zero.

![Volume IV program listing, PDF page 171: cards SEDI 27 to SEDI 60.](evidence/SEDI27-60_volume_IV_listing_page171.png)

*Volume IV program listing, PDF page 171: cards SEDI 27 to SEDI 60.*

A lead, not a result: the Kingman Lake deck of Volume II uses sedimentation in the storage basin with a pump that stops at zero depth, and the swmm1-c archive's own test of that deck records non-finite values on its output tape. Whether these divisions are their source was not established here.

### 46. Treatment: chlorine

```fortran
 7200   CL2DEM = BCIN(7)/10.0                                           TREA730
      IF (CL2DEM .LT.  6.0)  CL2DEM =  6.0                              TREA731
      IF (CL2DEM .GT. 25.0)  CL2DEM = 25.0                              TREA732
        BCREDU  = 2.0*CL2DEM                                            TREA737
      IF (BCREDU .GT. BCIN(7))  BCREDU = 0.50*BCIN(7)                   TREA738
        BCOU(7) = BCIN(7) - BCREDU                                      TREA739
```

Theorem `cl2_bcou_range`: the BOD leaving the contact tank is between nothing and what entered. Theorems `cl2_below_12` and `cl2_from_12`: under 12 mg/l the tank halves the BOD; from 12 to 60 mg/l it takes off 12 mg/l. Theorem `cl2_not_monotone`: the two rules do not meet. 11.9 mg/l in gives 5.95 mg/l out, and 12 mg/l in gives none.

```fortran
        QKILL = CONVOL/(15.0*60.0)                                      KILL  8
      IF (QKILL .GT. QQIN)  QKILL = QQIN                                KILL  9
        F     = QKILL/QQIN                                              KILL 10
        CCIN  = CCIN*SCIN/SCIF                                          KILL 12
        CCTR  = CCIN*0.001                                              KILL 13
        CCOU  = F*CCTR + (1.0-F)*CCIN                                   KILL 14
```

KILL computes the coliforms left after a dosed fraction F of the flow has had a 99.9 percent kill (theorem `killF_range`: F is between 0 and 1). CCIN is an argument, so KILL 12 changes the caller's CCIN. When a deck chlorinates in the flotation unit (TREA476 or TREA516) and also has a contact tank (TREA752), KILL runs twice. Theorem `kill_twice_forgets_first`: the second call starts from the CCIN the first call left and overwrites CCOU, so the result does not depend on the first tank's volume. The first dose is charged to CL2UT(3) and kills nothing, and the solids ratio is applied twice. The build names the routine SKILL; the listing has KILL.

![Volume IV program listing, PDF page 176: subroutine KILL.](evidence/KILL1-18_volume_IV_listing_page176.png)

*Volume IV program listing, PDF page 176: subroutine KILL.*

### 47. Treatment: the cascade conserves, on three slightly different constants (properties)

- Theorem `plant_conserves`: every level ends with OUT = IN - REMOVED and TRLINK hands OUT to the next level, so over any number of levels what leaves the plant plus everything removed is what entered. With the overflow added back at TREA772-775, the release balances the inflow.
- Theorem `removal_fraction_range`: a removal fraction between 0 and 1 leaves an outflow between nothing and the inflow. The flotation, fine-screen and sedimentation levels clip their fractions into such a range.
- Three constants turn pounds into mg/l: 16050 (TREA301), CONVER = 1000000/(DT*60*62.4) (STOR 77) and FACTOR = 0.646*8.35*DT/1440 (SEDI 48, TREA619). Theorems `conversion_16050_vs_conver` and `conversion_16050_vs_factor`: they differ by 0.152 percent and a little over 0.2 percent, so a load computed with one and turned back with another changes by that much. The coliform cards use 28.32 litres per cubic foot going in (TREA303) and 28.3 coming out (TREA776).

### 48. Dry-weather flow: the correction to a measured flow overshoots when there is infiltration

```fortran
      IF(ADWF.GT.0.0) QQF=AINFIL/ADWF                                   FILT252
      QQ=QQF*DWF                                                        FILT253
      SMMDWF=SMMDWF+ DWF                                                FILT293
      SMMQQ=SMMQQ+QQ                                                    FILT296
      SMTDWF=SMMQQ+SMMDWF                                               FILT297
      QDWF(INPUT)=QDWF(INPUT)+DWF                                       FILT312
      CF2= ADWF/SMTDWF                                                  FILT327
  432 QDWF(I)=QDWF(I)*CF2                                               FILT341
```

With KASE = 1 the user gives ADWF, the measured average flow of the whole study area, infiltration included (FILT 84 subtracts AINFIL from it). Each subarea's sewage DWF is estimated, a share of infiltration QQ = (AINFIL/ADWF)*DWF is added for the comparison, and CF2 scales the sewage flows so that sewage plus those shares equals ADWF. The infiltration the model then carries is not those shares. It is AINFIL itself, which INFIL has already shared out among the conduits and TRANS adds on its own (TRAN407A).

Theorem `filth_sewage_total`: after the correction the sewage flows add up to ADWF^2/(ADWF+AINFIL), whatever the subareas were. Theorem `filth_exceeds_measured`: with AINFIL added, the system carries the measured flow plus AINFIL^2/(ADWF+AINFIL). Theorem `filth_excess_positive`: with any infiltration at all, that is above the measurement. The Lean example: a measured 10 cfs with 2 cfs of infiltration becomes 10 1/3 cfs. With infiltration at half the measured flow the excess is a sixth of it. Theorem `filth_right_base`: dividing AINFIL by ADWF - AINFIL at FILT252, the sewage alone, would make the total come out at ADWF exactly. Industrial subareas get no share (FILT253B), which the theorems leave out.

![Volume IV program listing, PDF page 66: cards FILT240 to FILT254.](evidence/FILT240-254_volume_IV_listing_page66.png)

*Volume IV program listing, PDF page 66: cards FILT240 to FILT254.*

![Volume IV program listing, PDF page 67: cards FILT298 to FILT333.](evidence/FILT298-333_volume_IV_listing_page67.png)

*Volume IV program listing, PDF page 67: cards FILT298 to FILT333.*

### 49. Dry-weather flow: the default strengths are for 100 gallons a person, and the comments say 85

```fortran
  412 A1BOD=1300.                                                       FILT136
C  THIS ASSUMES 85 GAL/CAP/DAY AND 0.20LBS/CAP/DAY FOR AVE INCOME       FILT137
      A1SS=1420.                                                        FILT138
C  THIS ASSUMES 85 GAL/CAP/DAY AND 0.22 LBS/CAP/DAY FOR AVE INCOME      FILT139
      ADWF=POPULA*1000.*1.547*100./1000000.                             FILT142
C  THIS ASSUMES 100 GAL/CAP/DAY INCLUDING INFILTRATION                  FILT143
```

Theorem `strength_at_100`: 0.20 and 0.22 lb per person per day at 100 gallons per person per day are 1293 and 1422 lb/day per cfs, which round to the 1300 and 1420 on the cards. Theorem `strength_at_85`: at the 85 gallons the two comments name they would be 1521 and 1673. The numbers agree with FILT142 and the comments at FILT137 and FILT139 do not. The cards compute what FILT142 says.

![Volume IV program listing, PDF page 64: cards FILT130 to FILT156.](evidence/FILT130-156_volume_IV_listing_page64.png)

*Volume IV program listing, PDF page 64: cards FILT130 to FILT156.*

### 50. Dry-weather flow: four smaller points

```fortran
      TDWFA=TOTA-TINA-TPOA                                              FILT108
      TDTR=TDWFA+TRGGA                                                  FILT114
      IF(TDTR.LE.0.0) GO TO 413                                         FILT116
      CF=WTDWFA/TDWFA                                                   FILT117
  416 C2DWF=C1DWF-SUMQPF                                                FILT100
      IF(C2DWF.LE.0.0) GO TO 412                                        FILT101
  117 DWLNGS=POPDEN*ASUB/FAMILY                                         FILT198
      POP=ASUB*POPDEN                                                   FILT249
      D2COLI=A1COLI*POP/(60.*24.*60.)                                   FILT298
      DWF=(206.+3.47*VALUE-1.30*PRICE)*DWLNGS*0.134/(24.*3600.)         FILT232
```

- The strength weighting tests TDTR and divides by TDWFA. Theorem `cf_guard_misses`: with no residential or commercial area left after industry and parks, and some garbage-grinder area, the test passes and the divisor is zero.
- FILT101: when infiltration and process flows together are as large as the measured flow, the routine jumps to label 412, the defaults for a study area with no measurements, and replaces the measured ADWF with 100 gallons per person. It prints no message.
- Dwellings are worked out from people when only people are given (FILT198). People are never worked out from dwellings. Theorem `dwellings_only_no_coliforms`: a subarea described by its dwellings alone sends sewage and no coliforms, and adds nothing to the population total.
- Theorem `linaweaver2_negative`: Linaweaver's metered equation at FILT232 has no floor, so a high enough water price gives a negative sewage flow. For a $20,000 house that needs a price above 212 on the scale of the equation.

### 51. Transport: the lift station conserves, and its wet well has no top

```fortran
  160 WELL2(M) = 0.5*GEOM1(M)                                           FIRS119
  230 WELL2(M) = WELL2(M)+QI(M)*DT                                      ROUT201
      IF (WELL2(M)-GEOM1(M))233,234,234                                 ROUT202
  233 QO(M) = 0.0                                                       ROUT203
  234 IF (WELL2(M).GE.PUMP(M)*DT) GO TO 236                             ROUT205
      QO(M) = WELL2(M)/DT                                               ROUT206
      WELL2(M) = 0.0                                                    ROUT207
  236 QO(M) = PUMP(M)                                                   ROUT209
      WELL2(M) = WELL2(M)-PUMP(M)*DT                                    ROUT210
```

Theorem `lift_conserves`: in each of the three branches, the new well volume plus what is pumped equals the old volume plus what came in. Theorem `lift_idle_below_capacity`: the pump is idle until the well holds GEOM1. Theorem `lift_outflow_range`: the outflow is between nothing and the pump rate. These are properties.

GEOM1 is called the capacity, but nothing stops the well there. Theorem `lift_no_top`: with inflow above the pump rate, once the well is past GEOM1 and one step of pumping, it gains (QI - PUMP)*DT on every step, for any number of steps. The cards have no overflow and no message. A storm larger than the pumps is stored without limit and released later at the pump rate.

![Volume IV program listing, PDF page 91: cards ROUT181 to ROUT215.](evidence/ROUT181-215_volume_IV_listing_page91.png)

*Volume IV program listing, PDF page 91: cards ROUT181 to ROUT215.*

### 52. Transport: a divider's two outflows are picked up by name

```fortran
      NNEED=INUE(M,J)                                                   TRAN388
      NTU = NTYPE(NNEED)                                                TRAN389
      IF (NTU.LE.17.OR.NTU.GE.23) GO TO 79                              TRAN390
      L = GEOM3(NNEED)                                                  TRAN392
      QQ = QO2(NNEED)                                                   TRAN393
      IF (NOE(M).EQ.L) QQ = QO1(NNEED)                                  TRAN394
      TOTAL = TOTAL+QQ                                                  TRAN395
```

Theorems `divider_conserves` and `backwater_split`: the dividers of types 18 and 21 and the backwater element split their inflow into two parts that add up, neither negative. Theorem `weir_head_ends`: in the weir divider the head runs from zero where the weir starts to spill to the design head at the largest flow.

The split is conserved inside the divider. Whether it is conserved in the network depends on the deck. Each element that names the divider as upstream takes QO1 if its own number is the divider's GEOM3, and QO2 otherwise. Theorem `pickup_exact`: with exactly two elements downstream, one of them GEOM3, all the water is picked up. Theorem `pickup_no_match`: if GEOM3 names neither, both take QO2, so the undiverted flow is lost and the diverted flow is counted twice. Theorem `pickup_single`: with one element downstream that is not GEOM3, the undiverted flow is lost. QUAL uses the same rule for the loads (QUAL 71-73). No card checks that GEOM3 names an element downstream of the divider. The cards are in the listing excerpt under finding 33.

Theorem `weir_divider_no_floor`: the weir divider's undiverted flow is the inflow less the weir formula (ROUT271), with no floor, so weir data that give more than arrived leave a negative flow.

### 53. Transport: a constant

```fortran
      AA = 3.1415965*GEOM3(M)*GEOM3(M)                                  FIRS 98
```

Theorem `pi_on_the_card`: the card has 3.1415965 where pi is 3.1415927, 3.8 parts in a million. It is the area of the round bottom of one conduit shape and is past the seventh figure the machine kept. It changes nothing that can be seen.

### 54. Storage, both blocks: the plug volumes of a gravity basin are booked after the old rates are replaced

```fortran
 2200 QINSTL(KSTOR) = QINST                                             TSRO 81
        QOUSTL(KSTOR) = QOUST                                           TSRO 82
 3000 CALL TSROUT                                                       TSTO158
 3200   VOLIN(KSTOR,KTSTEP)  = 0.5*(QINST+QINSTL(KSTOR))*DT             TSTO198
        VOLOUT(KSTOR,KTSTEP) = 0.5*(QOUST+QOUSTL(KSTOR))*DT             TSTO199
        QINSTL = QINST                                                  SROU 56
        QOUSTL = QOUST                                                  SROU 57
 3000 CALL SROUTE                                                       STRA139
 3200   VOLIN(KDT)  = 0.5*(QINST+QINSTL)*DT                             STRA177
        VOLOUT(KDT) = 0.5*(QOUST+QOUSTL)*DT                             STRA178
```

VOLIN and VOLOUT are the plugs: the water that entered and left in the step. The cards are written as trapezoids between the last step's rate and this one's. QINSTL and QOUSTL sit in COMMON, and the routing routine sets them to this step's rates as its last act. The trapezoid cards run after the call. Theorem `booked_after_call`: they give the end-of-step rate times DT. Theorem `booked_minus_trapezoid`: that differs from the trapezoid the routing used by half a step of the change in rate. The f2c C does the same (SROUTE.c lines 126-127, STRAGE.c lines 335-337; TSROUT.c lines 174-175, TSTORG.c lines 414-417).

![Volume IV program listing, PDF page 118: cards TSRO 61 to TSRO 84.](evidence/TSRO61-84_volume_IV_listing_page118.png)

*Volume IV program listing, PDF page 118: cards TSRO 61 to TSRO 84.*

![Volume IV program listing, PDF page 108: cards TSTO186 to TSTO208.](evidence/TSTO187-206_volume_IV_listing_page108.png)

*Volume IV program listing, PDF page 108: cards TSTO186 to TSTO208.*

![Volume IV program listing, PDF page 179: cards STRA121 to STRA180. The pumped branch ends at STRA136 and books its volume before STRA129; the gravity branch books at STRA177 after the call at STRA139.](evidence/STRA121-180_volume_IV_listing_page179.png)

*Volume IV program listing, PDF page 179: cards STRA121 to STRA180. The pumped branch ends at STRA136 and books its volume before STRA129; the gravity branch books at STRA177 after the call at STRA139.*

Theorems `cum_booked_gap` and `ledger_gap`: the errors telescope. After any number of steps CUMIN is off by half a step of the change in inflow rate since step 1, and the printed ledger CUMIN - CUMOUT differs from the change in storage by 0.5*DT*((QI_n - QI_1) - (QO_n - QO_1)). The totals stay close; the single plugs do not. In six ported runs (one DT, exact arithmetic) the storage followed the trapezoids exactly, the formula held at every step, and the largest gap was 3463 cu ft. In the first run the cards print a cumulative inflow of 71400 cu ft where 71850 cu ft entered.

For plug flow this stacks on finding 38. The same six runs, four ways:

| Plug volumes | BACK (PLUG 30, TPLU 42A) | Plugs that left | Released exactly themselves | Smallest share released | Largest share released | First-flush mass released |
|---|---|---|---|---|---|---|
| Trapezoid | Without the offset | 192 | 192 | 100 % | 100 % | 100 to 100 % |
| Trapezoid | As printed (finding 38 alone) | 192 | 16 | 41 % | 134 % | 81 to 92 % |
| As booked by the cards | Without the offset | 189 | 12 | 23 % | 134 % | 100 to 103 % |
| As booked by the cards | As printed (a gravity basin, as the cards run) | 190 | 9 | 68 % | 172 % | 90 to 96 % |

Only the first row is exact. Removing card PLUG 30 alone does not repair a gravity basin; the two rates have to be saved before the call as well. The last row is Transport's storage element as printed. In the Storage Block the double conversion of finding 40 comes on top. The pumped branch books before it updates (TSTO 96 and 148, STRA 79 and 129) and is not affected.

### 55. Transport's storage element: one time step, and the plug offset of finding 38

```fortran
 4100   DT2    = 0.5*DT                                                 TSTR301
        AO2DT2(KSTOR,II) = QOUT*DT2                                     TSTR307
        DT2    = DT/2.0                                                 TSRO 46
        QOUST = O2DT2/DT2                                               TSRO 66
        SUM1=0.0                                                        TPLU 40A
 1000   SUM    = SUM + VOLIN(KSTOR,LP)                                  TPLU 42
        SUM1= SUM + VOKK - VIKK                                         TPLU 42A
        BACK = SUM1 - STOR                                              TPLU 43
```

Transport carries its own copies of the Storage Block's routines for a storage element inside the sewer system (element type 19): TSTRDT, TSTORG, TSROUT, TPLUGS. A script joined continuation cards, dropped the declarations and renamed the subscripts (`checks/tstorage_check.py`, check U7). TPLUGS is then PLUGS statement for statement except for the two DT cards. TSROUT is SROUTE except for the two DT cards and the second outlet of finding 60. The pumped cards of TSTORG are those of STRAGE except that an over-full basin sets a flag where STRAGE stops.

None of the four Transport routines rescales DT; the four Storage Block routines each do it twice (in and out). Theorem `tsrout_outflow_rated`: the table is built with 0.5*DT and read with DT/2, and the rated outflow comes back. Theorem `tsrout_storage_step`: the storage moves by the trapezoids. Finding 40 does not occur here. Theorem `tplugs_back_pumped`: the offset of finding 38 does, with the inserted cards TPLU 40A and 42A.

### 56. Pumped outlet, both blocks: cards marked temporary overwrite the start level

```fortran
C   ***             THE FOLLOWING STATEMENTS, ABOVE 2150, ARE TEMPORARY TSTO105
      IF (QINST .GT. QPUMP(KSTOR) .AND. QOUSTL(KSTOR) .EQ. 0.0)         TSTO109
     *  GO TO 2120                                                      TSTO110
      GO TO 2150                                                        TSTO111
 2120   FON    = (QINST-QPUMP(KSTOR))/(QINST-QINSTL(KSTOR))             TSTO112
        DSTART(KSTOR) = DEPTHZ*(1.0-FON) + FON*DEPTHL(KSTOR)            TSTO113
        DTON(KSTOR)   = DTON(KSTOR) + FON                               TSTO114
      WRITE(6,605)  DSTART(KSTOR), KSTOR                                TSTO115
  605 FORMAT(' ', 60X, 'NEW DSTART =', F6.2, ' FT.',                    TSTO116
 2150 IF (QOUSTL(KSTOR) .EQ. 0.0 .AND. DEPTHZ .GT. DSTART(KSTOR))       TSTO119
     *  GO TO 2200                                                      TSTO120
 2200   FON    = (DEPTHZ - DSTART(KSTOR))/(DEPTHZ - DEPTHL(KSTOR))      TSTO129
        QOUST  = QPUMP(KSTOR)                                           TSTO130
```

The data card gives DSTART, the depth at which pumping starts (TSTR185). With the pump off and the inflow above the pump rate, these cards replace DSTART with a depth inside the current step. Theorem `temp_fon_range`: on the step the inflow rises through QPUMP the fraction is between 0 and 1. Theorem `temp_start_fires`: the new DSTART is below the depth the step reaches, so the test at TSTO119 passes and the pump starts on that step; the DSTART of the data card is not in the statement because it plays no part. Theorem `new_dstart_same_fon`: TSTO129 then returns the same fraction, so the pump runs for the part of the step in which the inflow was above QPUMP. STRAGE holds the same cards at STRA 88-97.

![Volume IV program listing, PDF page 106: cards TSTO 96 to TSTO118.](evidence/TSTO96-118_volume_IV_listing_page106.png)

*Volume IV program listing, PDF page 106: cards TSTO 96 to TSTO118.*

The comment says the cards are temporary. They were printed, and they change what DSTART means: the pump starts when the inflow passes its capacity, not when the water reaches the start level, and the overwritten DSTART stays for the rest of the run. Ported run (`checks/tstorage_port.py`, check U4): a 20,000 sq ft basin holding 2.5 ft, QPUMP = 10 cfs, DSTART = 6 ft, DSTOP = 2 ft, two bursts of inflow. With the cards the pump starts at step 3 at 2.68 ft, the program prints NEW DSTART = 2.658 FT and later NEW DSTART = 2.254 FT, and DSTART ends the run as 2.25 ft. Without the cards the pump starts at step 36 at 6.12 ft and DSTART is still 6 ft. A printed 1971 storage output with a line NEW DSTART would confirm this on the original; this work has none.

### 57. Pumped outlet, both blocks: the run fraction is tested only for a negative value

```fortran
 2200   FON    = (DEPTHZ - DSTART(KSTOR))/(DEPTHZ - DEPTHL(KSTOR))      TSTO129
 2300   FON    = (DEPTHL(KSTOR) - DSTOP(KSTOR))/(DEPTHL(KSTOR) - DEPTHZ)TSTO133
 2400 IF (FON .LT. 0.0)  GO TO 8100                                     TSTO136
        VOLOUT(KSTOR,KTSTEP) = FON*DT*QPUMP(KSTOR)                      TSTO137
        STOR   = STORL(KSTOR) + VOLIN(KSTOR,KTSTEP)-VOLOUT(KSTOR,KTSTEP)TSTO138
```

FON is the part of the step the pump runs. Theorems `fon_start_range` and `fon_stop_range`: starting from at or below DSTART, or stopping from at or above DSTOP, it lies between 0 and 1. Outside those cases nothing holds it there. Theorem `fon_start_over_one`: with the pump off and the water already above DSTART, FON exceeds 1 (the Lean example gives 5), and VOLOUT is more than the pump can move in a step. Theorem `pump_on_below_stop_level`: with the pump running and the water below DSTOP, FON is either negative (`fon_stop_negative`) or above 1 (`fon_stop_over_one`), whichever way the water moves.

![Volume IV program listing, PDF page 107: cards TSTO119 to TSTO158.](evidence/TSTO119-158_volume_IV_listing_page107.png)

*Volume IV program listing, PDF page 107: cards TSTO119 to TSTO158.*

Finding 56 leads straight into the second case. Ported run, check U5: the same basin starting empty. The inflow passes 10 cfs at step 3 with 0.18 ft of water; the cards print NEW DSTART = 0.158 FT and start the pump, below the stop level of 2 ft. On step 4, with the inflow still rising: STOP 901 at step 4 (FON = 14.255, VOLOUT = 42765 cu ft, STOR = -33565 cu ft). TINTRP finds the storage below its table and the program stops at TSTO302. With the inflow falling on step 4 instead: message 692 at step 4 (FON = -80.778), unit marked flooded, and ROUT225 skips the element for the rest of the run. Without the temporary cards the same deck runs all its steps. An initial storage above DSTART with QOUTO = 0 gives the first case at once: STOP 901 at step 1 (FON = 67.667, VOLOUT = 203000 cu ft, STOR = -42400 cu ft).

A stop level of zero avoids this, and the Kingman Lake storage cards of Volume II use DSTOP = 0.0. Then the test DEPTHZ < DSTOP can never pass, the pump never stops, and when the basin would go below empty TINTRP ends the run (TSTO102, STRA 85): in the port, STOP 901 at step 23 (STORZ below the table), with 950 cu ft left at the step before. Whether the printed Kingman run reached that point is not known from this work.

### 58. Pumped outlet: a pump cycle passes on more or less water than the basin gave up

```fortran
        VOLOUT(KSTOR,KTSTEP) = FON*DT*QPUMP(KSTOR)                      TSTO137
        VOLOUZ = DT*QOUSTL(KSTOR)                                       TSTO 97
        VOLOUT(KSTOR,KTSTEP) = VOLOUZ                                   TSTO124
        QOUST  = QPUMP(KSTOR)                                           TSTO130
        QOUST  = 0.0                                                    TSTO134
        QO(M) = QOUST                                                   ROUT247
```

Theorem `pumped_ledger_exact`: the basin's own books are exact; the storage is the initial storage plus CUMIN minus CUMOUT at every step. What goes downstream is a different number. On the step the pump starts the basin gives up FON*DT*QPUMP and the element's outflow is set to QPUMP; on the step it stops the basin gives up FON*DT*QPUMP and the outflow is set to zero. Theorem `pump_cycle_trapezoid`: over a cycle of a start step, n full steps and a stop step, the hydrograph passed on holds (n+1) pump-steps, by the trapezoid rule or by the step sum. Theorem `pump_cycle_gap`: that is (1 - f1 - f2)*QPUMP*DT more than the basin gave up, f1 and f2 being the two fractions. Theorem `pump_cycle_balanced_iff`: the two agree only when f1 + f2 = 1.

| Cycle | Start step, fraction | Full steps | Stop step, fraction | Basin gave up, cu ft | Passed on, cu ft | Difference, cu ft |
|---|---|---|---|---|---|---|
| 1 | 3, 0.833 | 23 | 27, 0.056 | 71,667 | 72,000 | +333 |
| 2 | 35, 0.833 | 20 | 56, 0.068 | 62,704 | 63,000 | +296 |
| 3 | 73, 0.988 | 0 | 74, 0.895 | 5,648 | 3,000 | -2648 |

These are the cycles of the ported run of finding 56 (check U3). The error is at most one pump-step of water per cycle, either way. The third cycle is a start and a stop on consecutive steps: after the second NEW DSTART the start level sits 0.25 ft above the stop level.

### 59. Transport: pollutant released on the step the pump stops reaches no element

```fortran
      IF (VOLOUT(KSTOR,KTSTEP) .LE. 0.0)  GO TO 4200                    TSTO204
      CALL TPLUGS                                                       TSTO206
 4150   SSOUT  = SSOUT  +  SSIN(KSTOR,KP)*FRAC(KP)                      TSTO225
 4300   SBOD(KSTOR)   = SBOD(KSTOR) - BODOUT + BODIN(KSTOR,KTSTEP)      TSTO248
        QO(M) = QOUST                                                   ROUT247
      IF(QO(M).GT.0.0) GO TO 440                                        ROUT248
      CPOLL(M,2,2,1)=0.0                                                ROUT249
  440   CPOLL(M,2,2,1) = BODOUT/(QO(M)*DT)                              ROUT252
```

TSTORG works in pounds, Transport in concentrations. ROUT252 turns the pounds released in the step into a concentration by dividing by QO*DT. Theorem `passed_all`: with an outflow at the end of the step, concentration times flow times DT returns every pound. On the step the pump stops, QOUST is zero while VOLOUT is FON*DT*QPUMP. TPLUGS releases the plugs for that volume, TSTO248 takes the pounds off the reservoir, and ROUT249 sets the concentration to zero. Theorem `passed_none_when_pump_stops`: nothing is passed on.

![Volume IV program listing, PDF page 92: cards ROUT241 to ROUT254.](evidence/ROUT241-254_volume_IV_listing_page92.png)

*Volume IV program listing, PDF page 92: cards ROUT241 to ROUT254.*

Ported run, check U6, 100 mg/l throughout: of the pollutant that left the basin, 2.8 percent went out on the three stop steps and reached no element. The books close exactly in the port: load in = load in the basin + load passed on + load dropped. In the Storage Block TREAT takes the pounds themselves (TREA270), so this finding is Transport's alone.

### 60. Transport's storage element: the two outlets add up and the weir share is never negative

```fortran
      IF (DD.GT.0.0) QOUT=QOUT+CDAOUT*SQRT(64.4*DD)                     TSTR378
      OUT1(KSTOR,II) = QOUT*DT2                                         TSTR379
      IF (H.GT.0.0) QOUT=QOUT+WEIRL*3.33*H*SQRT(H)                      TSTR381
      AO2DT2(KSTOR,II) = QOUT*DT2                                       TSTR382
      QO1(M) = O2DT2/DT2                                                TSRO 76
      QO2(M) = QOUST-QO1(M)                                             TSRO 77
```

Outlet type 9 is an orifice and a weir together; the Storage Block has no such type. Theorem `two_outlets_add`: the orifice flow and the weir flow sum to the routed outflow. Theorem `weir_share_nonneg`: the orifice table is nowhere above the total table and both are read at the same TERM, so the weir share is never negative. A sound piece of code.

### 61. Transport: the circular pipe is routed by table search, and the answer satisfies continuity exactly

```fortran
       DATA  KLASS/2,1,7*2,3*1,3*2,10*3/                                DATA 60
  120 SLUPE=(QNORM(NT,I+1)-QNORM(NT,I))/DALPHA                          ROUT155
      IF(SLUPE+C1(M).EQ.0.0) GO TO 130                                  ROUT156
      ALPHA=(-QNORM(NT,I)-C2+SLUPE*ANORM(NT,I))/(SLUPE+C1(M))           ROUT159
      IF (ALPHA.GT.1.0.OR.ALPHA.LT.0) GO TO 125                         ROUT161
      L=  (ALPHA/DALPHA) + 1.0                                          ROUT162
      PS = QNORM(NT,L)+(ALPHA-ANORM(NT,L))/DALPHA *(QNORM(NT,L+1)       ROUT163
     1-QNORM(NT,L))                                                     ROUT164
      IF(ABS(PS+C1(M)*ALPHA+C2).LE.EPSIL) GO TO 150                     ROUT165
  150 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT182
      Q(M,2,2) = PS*QFULL(M)                                            ROUT183
```

DATA 60 gives class 2, a tabulated flow-area curve, to type 1 (circular) and to types 3 to 9 and 13 to 15. Only types 2, 10, 11 and 12 go through NEWTON, the routine of stage 10. So for most real decks this is the routing. The equation is the same: find the point of the curve on the line PS = -C1*ALPHA - C2. The curve is 50 straight segments, and the cards cross the line with one segment at a time.

![Volume IV program listing, PDF page 121: cards DATA 57 to DATA 60.](evidence/DATA57-60_volume_IV_listing_page121.png)

*Volume IV program listing, PDF page 121: cards DATA 57 to DATA 60.*

![Volume IV program listing, PDF page 90: cards ROUT137 to ROUT180.](evidence/ROUT137-180_volume_IV_listing_page90.png)

*Volume IV program listing, PDF page 90: cards ROUT137 to ROUT180.*

Theorem `tab_cross_on_line`: the ALPHA of ROUT159 is on both lines. Theorem `tab_same_segment_exact`: when it falls inside the segment it was computed from, the PS read back from the table leaves a residual of exactly zero. Theorem `tab_box_exact`: the four-point continuity equation of stage 10 then holds exactly for what ROUT182-183 store. NEWTON stops within a tolerance; this branch, in exact arithmetic, has none to use. (Stage 23 qualifies this for the program as run: with the default EPSIL the upward search accepts some answers from the segment below the right one; see finding 68.) Theorem `tab_box_within_epsil`: an answer accepted from a neighbouring segment is within EPSIL, and continuity is off by at most QFULL*WD*EPSIL. Theorem `tab_parallel_midpoint`: when a segment lies along the line the cards take its middle, which is a solution.

The solve was ported to exact rationals (`checks/tabular_check.py`, check V3) and run on the printed circular table for 3000 lines through random points of the curve. Every answer was a point of the table exactly on the line.

### 62. Transport: IOLD is set once and never updated

```fortran
      IOLD(K)=1                                                         TRAN208
  115 ISIGN = 1                                                         ROUT147
      IF (A(M,1,2).LT.A(M,1,1)) ISIGN = -1                              ROUT148
      I =IOLD(M)                                                        ROUT150
  125 I = I+ISIGN                                                       ROUT167
  126 IF (I.GT.0.AND.I.LT.MMM) GO TO 120                                ROUT168
      GO TO  (127,50),ICHK                                              ROUT169
C     IF I HAS REACHED ZERO OR MMM START AT IOLD AND GO OTHER WAY       ROUT170
  127 ISIGN = -ISIGN                                                    ROUT171
      I = IOLD(M)+ISIGN                                                 ROUT172
```

The design is a search that starts at the segment of the last answer and moves the way the upstream area moved. A script read all 66 files: TRAN208 is the only card that assigns IOLD (check V6; the C has one assignment too, TRANS.c line 646). No card stores the segment found. Theorems `search_order_rising` and `search_order_falling`: with IOLD = 1 the segments are tried in the order 1, 2, ..., MMM-1 whichever way the area moved, for every table size up to 51. With a falling area the cards try segment 1, step to 0, turn round and continue from 2.

![Volume IV program listing, PDF page 47: cards TRAN206 to TRAN211.](evidence/TRAN206-211_volume_IV_listing_page47.png)

*Volume IV program listing, PDF page 47: cards TRAN206 to TRAN211.*

Two consequences. The search starts from segment 1 for every conduit at every iteration; the ported runs, with answers spread evenly over the table, tried 25 segments a call. And where the line crosses the curve twice, the lower crossing is always taken. Theorem `flow_tables_fall_only_near_full`: each of the eight printed flow tables rises to a maximum and falls in its last one or two segments. Theorem `circular_two_crossings`: with C1 = 0.2 and C2 = -1.25 the line meets the circular curve at ALPHA = 0.9405 on the rising limb and again at 0.9862 on the falling one. In the port 169 of the 3000 lines had two crossings, and the lower one was returned every time. That choice is the free-surface branch and is a reasonable one; the cards make it by accident.

### 63. Transport: FINDA has no answer above the table and uses the ALPHA of an earlier call

```fortran
      DO 110 I=1,MMM                                                    FIND 35
      IF (PS-QNORM(NT,I+1)) 107,108,110                                 FIND 36
  107 ALPHA = ANORM(NT,I)+(PS-QNORM(NT,I))/(QNORM(NT,I+1)-QNORM(NT,I))* FIND 37
     1DALPHA                                                            FIND 38
      GO TO 111                                                         FIND 39
  108 ALPHA = ANORM(NT,I+1)                                             FIND 40
      GO TO 111                                                         FIND 41
  110 CONTINUE                                                          FIND 42
  111 AA = ALPHA*AFULL(M)                                               FIND 43
      IF(QI(M).LE.QMAX(M)) GO TO 95                                     TRAN408
    8 QFULL(M) = P1(M)*SQRT(WSLOPE)                                     ROUT 74
      QFULL(M)=QOLD+(QFULL(M)-QOLD)/2.                                  ROUT 77
  105 PS = Q(M,1,2)/QFULL(M)                                            ROUT144
      CALL FINDA(PS,A(M,1,2))                                           ROUT145
```

FINDA turns the upstream flow into the upstream area. Theorems `finda_inverts` and `finda_in_segment`: inside the table it inverts the curve exactly, the division is safe, and it takes the first segment that reaches PS, which is the rising limb. The port inverted 2000 flows exactly (check V4).

![Volume IV program listing, PDF page 68: cards FIND 28 to FIND 44.](evidence/FIND28-44_volume_IV_listing_page68.png)

*Volume IV program listing, PDF page 68: cards FIND 28 to FIND 44.*

Theorems `finda_none_above` and `finda_stale_above_table`: when PS is above every entry the loop runs out, no card sets ALPHA, and FIND 43 multiplies whatever ALPHA held from an earlier call. In the port PS = 1.10 on the circular table (maximum 1.08208) returned the ALPHA it was handed from the call before. For a functional conduit the same failure prints a warning and keeps the old area (FIND 52-53); here nothing is printed. The loop also runs one entry past the table: at I = MMM it compares with QNORM(NT,52), which in COMMON is the first depth entry, zero.

Theorem `finda_ratio_above_p4`: TRANS admits the inflow against QMAX = P4*QFULL as the last call left it; ROUTE then recomputes QFULL from the water-surface slope before it divides. If QFULL has come down, an inflow that passed the test gives a ratio above P4, which for the circular pipe is 1.08 against a table maximum of 1.08208. The cards allow it for any conduit not flagged supercritical. How often a deck reaches it was not run.

### 64. Transport: five printed depth tables fall as the area grows, and the circular one is wrong at two entries

```fortran
       DATA DN1/0.0    ,0.0    ,0.0    ,0.0    ,0.0    ,0.0    ,0.0    ,DATA179
     *          0.05273,0.0    ,0.05584,0.04146,0.05112,0.04500,0.04808,DATA181
     *          0.08574,0.0    ,0.01952,0.07033,0.02896,0.04686,0.05584,DATA183
     *          0.24194,0.0    ,0.05590,0.09098,0.02312,0.02576,0.04056,DATA185
     *          0.41581,0.0    ,0.16479,0.10962,0.07904,0.01584,0.01952,DATA187
     *          0.15280,0.0    ,0.19490,0.12921,0.15000,0.05192,0.01000,DATA189
     *          0.16653,0.0    ,0.20000,0.14813,0.17576,0.10024,0.05952,DATA191
```

Each row is one value of ALPHA = A/AFULL, from 0.02 to 0.12; the columns are circular, rectangular (unused), egg-shaped, horseshoe, gothic, catenary and semi-elliptical. The entries are depth over full depth. Depth cannot fall as the area grows. Theorem `depth_tables_fall`: five of the eight printed tables do, all below ALPHA = 0.12: circular, egg-shaped, gothic, catenary and semi-elliptical. Horseshoe, basket-handle and semi-circular rise throughout. The script that states this parses the DATA cards itself (`checks/shape_tables.py`), and the Lean file of tables is generated from the same cards and compared on every run.

![Volume IV program listing, PDF page 124: cards DATA181 to DATA194. First column: the circular pipe.](evidence/DATA181-194_volume_IV_listing_page124.png)

*Volume IV program listing, PDF page 124: cards DATA181 to DATA194. First column: the circular pipe.*

| ALPHA | Depth, printed table | Depth of a circle | Flow, printed table | Flow of a circle (Manning) |
|---|---|---|---|---|
| 0.02 | 0.05273 | 0.05233 | 0.00526 | 0.00529 |
| 0.04 | 0.08574 | 0.08361 | 0.01414 | 0.01432 |
| 0.06 | 0.24194 | 0.11019 | 0.02553 | 0.02559 |
| 0.08 | 0.41581 | 0.13418 | 0.03862 | 0.03859 |
| 0.10 | 0.15280 | 0.15648 | 0.05315 | 0.05304 |
| 0.12 | 0.16653 | 0.17754 | 0.06877 | 0.06872 |
| 0.14 | 0.18558 | 0.19766 | 0.08551 | 0.08551 |
| 0.16 | 0.20799 | 0.21704 | 0.10326 | 0.10328 |

For the circular pipe the right values can be computed (check V2). The printed depth table is the circle to within 0.012 at 49 of its 51 entries. At ALPHA = 0.06 and 0.08 it holds 0.24194 and 0.41581 where the circle gives 0.11019 and 0.13418. The flow table is the circle to within 0.0098 everywhere. The listing page shows the two numbers plainly, and the C carries them (BLKDATA.c). For the four other shapes no geometry was at hand, so this work can say that their tables fall but not what the entries should be.

### 65. Transport: the water-surface slope inherits the depth table

```fortran
      A1 = A(M,1,1)/AFULL(M)                                            ROUT 62
      A2 = A(M,2,1)/AFULL(M)                                            ROUT 63
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66
    9 IF (WSLOPE.LT.SLOPE(M)) WSLOPE = SLOPE(M)                         ROUT 73
    8 QFULL(M) = P1(M)*SQRT(WSLOPE)                                     ROUT 74
   50 DALPHA = ANORM(NT,2)-ANORM(NT,1)                                  DEPT 42
      I = ALPHA/DALPHA+1.0                                              DEPT 43
      DEPTH = DNORM(NT,I)+(ALPHA-ANORM(NT,I))/DALPHA*(DNORM(NT,I+1)-    DEPT 44
      SCF(M) = GNO                                                      FIRS114
      IF (AA.GE.1.0) SCF(M) = YES                                       FIRS115
```

For every conduit not flagged supercritical (FIRS113-115; a mild slope leaves the flag at NO) ROUTE replaces the conduit's slope by a water-surface slope: its own slope, plus P2 times the difference in table depth between its two ends, plus a velocity-head term. P2 is the full depth over the length. Theorem `wslope_ge_slope`: ROUT 73 never lets the result go below the conduit's own slope. Theorem `wslope_flat_when_deeper_downstream`: with a depth that does not fall as the area grows, a conduit shallower upstream than downstream and not slowing down keeps its own slope.

![Volume IV program listing, PDF page 89: cards ROUT 61 to ROUT 83.](evidence/ROUT61-83_volume_IV_listing_page89.png)

*Volume IV program listing, PDF page 89: cards ROUT 61 to ROUT 83.*

Theorem `wslope_printed_circular`: with the printed table it does not. A circular pipe with ALPHA = 0.08 upstream and 0.10 downstream, P2 = 0.01 (a 3 ft pipe 300 ft long) and a slope of 0.001 is given a slope of 0.0036301, 3.63 times its own, and QFULL rises by a factor of 1.91. With the circle's depths the term is negative and the slope stays 0.001. Check V5 tried all 66 pairs of table points up to ALPHA = 0.20 with the upstream end the shallower: 11 get a positive depth term from the printed table, none from the circle. ALPHA between 0.04 and 0.10 is a flow of 1.4 to 5.3 percent of full flow, the range of dry-weather flow in a storm-sized pipe.

What QFULL does to the answer: C1 and C2 are both divided by it (ROUT 80, 98), and the flow stored is PS*QFULL. When version 0.15 was written the iteration of ROUT 60-81 had not been ported and the consequence in a run was a prediction. Stage 23 ported it; finding 67 gives the measurement.

### 66. Transport: what the iteration on QFULL does

```fortran
      ITER=NITER                                                        TRAN423
  115 CALL ROUTE(NITER)                                                 TRAN435
      ITER = ITER+1                                                     TRAN437
      IF(ITER.GT.NITER) GO TO 115                                       TRAN438
    6 IF(ITER.GT.NITER) GO TO 7                                         ROUT 60
      QOLD=QFULL(M)                                                     ROUT 61
    8 QFULL(M) = P1(M)*SQRT(WSLOPE)                                     ROUT 74
      DELQ=ABS(QFULL(M)-QOLD)                                           ROUT 75
      IF(DELQ.LT..00002*QFULL(M)) ITER=0                                ROUT 76
      QFULL(M)=QOLD+(QFULL(M)-QOLD)/2.                                  ROUT 77
      QOLD=QFULL(M)                                                     ROUT 78
      IF (ITER-NITER.GE.NITER-1) ITER=0                                 ROUT 79
   10 C1(M) = AFULL(M)/QFULL(M)*DXDT(M)*WT/WD                           ROUT 80
      QMAX(M) = P4(M)*QFULL(M)                                          ROUT 81
```

QFULL is the full-flow capacity that scales every conduit's curve. FIRST sets it from the conduit's slope. For a conduit not flagged supercritical ROUTE resets it at every call from the water-surface slope. Theorem `level_of_call`: the first call of a time step reads the areas and flows of the old time level, each later call those the call before has just written. Theorems `relax_halves_gap` and `relax_between`: a call moves QFULL half way to the value ROUT 74 computes. Theorem `relax_n_gap`: against a target that stands still, k calls leave the first gap divided by 2^k; with NITER = 4 the four calls go fifteen sixteenths of the way. Theorem `converged_within_half`: the test at ROUT 76 compares the target with the QFULL of the call before; when it passes, the half step is still taken and the stored value is within half the tolerance.

Theorems `qfull_target_ge_base`, `relax_ge_base` and `qfull_ge_base`: ROUT 73 keeps the slope at or above the conduit's own, so the target is never below FIRST's value, and neither is QFULL after any number of calls. In the ported runs the smallest QFULL was exactly the base value, and a conduit took 1.65 calls a step on average, the test at ROUT 76 ending most loops early. These cards do what they set out to do. Stage 10's result still covers them: the continuity equation holds for whatever QFULL the last call left (in the port the largest residual was 1.0e-04 of QFULL*WD, the tolerance itself).

### 67. Transport: with the printed depth table a smooth wave leaves the pipes with oscillations

The port (`checks/route_port.py`) follows the cards for a chain of circular pipes joined end to end: FIRST's constants, INITAL's uniform start, the element loop of TRANS, the slope and QFULL cards of finding 66, FINDA, DEPTH, and the table solve of stage 22 with EPSIL = 0.0001 and NITER = 4. It is in double precision and it is not the engine. Ten pipes of 3 ft, 300 ft long, n = 0.013, slope 0.001 (QFULL 21.15 cfs); time step 300 s; inflow a single cosine wave over 20 hours between 2 and 9 percent of QFULL. The run was made twice: with the circular depth table as printed, and with its entries at ALPHA = 0.06 and 0.08 set to the circle's values (finding 64).

| Step | Inflow, cfs | Outflow, printed table, cfs | Outflow, repaired table, cfs |
|---|---|---|---|
| 184 | 1.086 | 1.170 | 1.170 |
| 186 | 1.047 | 1.147 | 1.135 |
| 188 | 1.009 | 1.179 | 1.097 |
| 190 | 0.972 | 1.189 | 1.059 |
| 192 | 0.934 | 1.079 | 1.021 |
| 194 | 0.898 | 1.208 | 0.983 |
| 196 | 0.862 | 0.886 | 0.946 |
| 198 | 0.827 | 1.000 | 0.909 |
| 200 | 0.793 | 0.706 | 0.873 |
| 202 | 0.760 | 0.732 | 0.841 |

The inflow and the repaired run each have 1 turning point over the whole wave. The printed-table run has 17. The steps above are on the recession, where the areas pass down through 10 to 6 percent of full: the repaired outflow falls steadily and the printed one swings between 0.71 and 1.21 cfs. The largest difference is at step 194: 1.208 cfs against 0.983, 23 percent. The slope used reached 3.54 times the pipe's own, and QFULL 1.45 times its base value; in the repaired run 1.009 and 1.004. Volume is conserved in both to within the tolerance: 83749 cu ft in, 83778 out. The surplus is finding 68: over the repaired run the chain made 33.5 cu ft with the default EPSIL and -0.1 with EPSIL = 1e-12.

The mechanism is in three theorems. `c1_times_qfull`: C1 times QFULL is a constant, so a jump in QFULL rescales the whole equation. `ps_falls_when_qfull_rises` and `upstream_area_falls_when_qfull_rises`: at the same inflow a larger QFULL means a smaller flow ratio and FINDA returns a smaller upstream area, so the pipe is told it holds less water and lets the rest go. When the areas leave the two wrong entries QFULL falls back and the pipe refills. Check W4: with the same pipes flagged supercritical, which skips the iteration, the printed table gives one turning point and stays within 0.5 percent of the repaired run.

Theorem `wslope_uniform`: with the same area at both ends the two depths are the same table entry and cancel. A steady uniform flow shows nothing, at any depth; check W1 ran 60 steady inflows with both tables and got identical results. That is one way such an error survives testing.

| Diameter, ft | Length, ft | Slope | Depth error times P2, over slope | Turning points, printed | Turning points, repaired | Largest difference |
|---|---|---|---|---|---|---|
| 1.5 | 200 | 0.0040 | 0.49 | 1 | 1 | 1 % |
| 2.0 | 250 | 0.0020 | 1.05 | 15 | 1 | 16 % |
| 3.0 | 300 | 0.0010 | 2.63 | 17 | 1 | 23 % |
| 4.0 | 400 | 0.0008 | 3.29 | 13 | 1 | 37 % |

Four pipe sizes on the same wave (check W6). The fourth column is 0.263*P2/SLOPE, the spurious slope of finding 65 as a multiple of the pipe's own. Where it is below one the run is clean; above one it oscillates. Flat pipes that are large for their length are the ones affected.

### 68. Transport: with the default tolerance a settled conduit passes on more than it receives

```fortran
      IF (EPSIL.LE.0.0) EPSIL = 0.0001                                  TRAN133
      I =IOLD(M)                                                        ROUT150
      ALPHA=(-QNORM(NT,I)-C2+SLUPE*ANORM(NT,I))/(SLUPE+C1(M))           ROUT159
      L=  (ALPHA/DALPHA) + 1.0                                          ROUT162
      PS = QNORM(NT,L)+(ALPHA-ANORM(NT,L))/DALPHA *(QNORM(NT,L+1)       ROUT163
     1-QNORM(NT,L))                                                     ROUT164
      IF(ABS(PS+C1(M)*ALPHA+C2).LE.EPSIL) GO TO 150                     ROUT165
```

The search runs upward from segment 1 (finding 62), so it reaches the segment below the right one first. That segment's line, carried past its end, meets the line a little way into the right segment; ROUT163 reads PS there on the true curve, and ROUT165 accepts the pair if it is within EPSIL. Theorem `tab_neighbour_residual`: the residual of such an answer is the change of slope between the two segments times the distance of ALPHA past the table point they share. Where the curve is nearly straight that is below 0.0001 for much of a segment.

![Volume IV program listing, PDF page 46: cards TRAN125 to TRAN134.](evidence/TRAN125-134_volume_IV_listing_page46.png)

*Volume IV program listing, PDF page 46: cards TRAN125 to TRAN134.*

Theorem `steady_box`: in a steady state the four-point equation is outflow minus inflow. Theorem `steady_gain`: a conduit that has settled on an answer with residual r passes on QFULL*WD*r more than it receives, at every step. The bound is WD*EPSIL = 0.000055 of QFULL per conduit.

Check W8, one conduit in exact arithmetic with no iteration on QFULL: of 399 steady inflows across the table, 159 settle with outflow different from inflow, every one on an answer taken from the segment below; 111 gain and 48 lose; the largest is 5.43e-05 of QFULL. With EPSIL = 0 none does. Check W1, the ten-pipe chain in the float port: 8 of 60 steady inflows between 0.5 and 30 percent of QFULL leave the chain above the inflow, by up to 4.9e-04 of QFULL, which at those flows is up to 0.36 percent of the flow. Check W7, the daily wave: 349 of 4430 answers (8 percent) came from another segment.

The amounts are small against capacity and they are within the tolerance the user chose. They are also one-signed where the curve bends one way, they repeat at every step, and they add along a line of conduits. Had IOLD held the segment of the last answer, the right segment would be tried first and its own crossing leaves no residual (finding 61). A smaller EPSIL on the data card removes the effect at no cost, since the table solve does not iterate.

### 69. Transport: for the rectangular and the triangular-bottom conduit DPSI is the slope of PSI

```fortran
      P5(M) = GEOM1(M)/GEOM2(M)                                         FIRS 63
      P6(M) = -1.333333*P5(M)                                           FIRS 64
      P7(M) = 2.0*P5(M)+2.0                                             FIRS 65
      AAA = 2.0*R*ALPHA+1.0                                             PSI  45
      CATH = (ALPHA*P7(M)/AAA)**0.6666667                               PSI  46
      PSI = ALPHA*CATH                                                  PSI  47
   25 PSI = P4(M)+(ALPHA-ALFMAX(NT))*(1.0-P4(M))/(1.0-ALFMAX(NT))       PSI  49
      DPSI = CATH*(P6(M)*ALPHA/AAA+1.666667)                            DPSI 50
   35 DPSI = (1.0-P4(M))/(1.0-ALFMAX(NT))                               DPSI 52
      DPSI=CATH*(-0.6666667*ALPHA/AAA*(2.0*GEOM1(M)-GEOM3(M))+1.666667) DPSI 75
```

Four conduit types have a formula for the flow-area curve and go through NEWTON: 2 (rectangular), 10 (modified basket-handle), 11 (rectangular with a triangular bottom) and 12 (rectangular with a round bottom). PSI is the curve, DPSI its slope. Theorem `rect_radius_ratio`: for the rectangle the quantity under the power is the hydraulic radius at that depth over the radius of the full closed section, as Manning needs. Theorem `slope_general`: for PSI = ALPHA*(ALPHA*K/L)**(2/3) with L linear in ALPHA, the product, chain and power rules reduce to CATH*(5/3 - 2/3*ALPHA*k/L), k being the slope of L. Lean has no derivatives without a library, so Lean proves that reduction and sympy confirms that it is the derivative. Theorems `dpsi_rect_card_is_slope` and `dpsi_tri_card_is_slope`: DPSI 50 and DPSI 75 are that formula. Theorems `psi_extension_ends` and `psi_extension_slope`: above ALFMAX the straight line joins the curve, reaches 1 at ALPHA = 1, and DPSI 52 is its slope.

A port of FIRST, PSI, DPSI, DEPTH and NEWTON (`checks/functional_port.py`, double precision, not the engine) compared each card with a central difference of PSI on eight sections (check Y1): for types 2 and 11, and for the basket-handle below its arch, card over slope is 1 to six places. PSI and DEPTH join at every breakpoint and reach 1 at ALPHA = 1 (check Y3). In 400 solves for each section and each C1, NEWTON found every root in three to five passes. These two types are sound.

### 70. Transport: in the arch of the modified basket-handle DPSI returns a tenth of the slope

```fortran
      DPSI = CATH*(-1.333333*R*ALF/AAA+1.666667)*AFULL(M)/GEOM3(M)      DPSI 63X
  105 DPSI = (PSI(ALPHA+0.0005)-PSI(ALPHA-0.0005))/0.01                 DPSI 67
      PS = PSI(ALPHA)                                                   NEWT 36
      D=(PS+C11*ALPHA+C2)/(DPSI(ALPHA)+C11)                             NEWT 37
      IF (ABS(D).LE.EPSIL) GO TO 20                                     NEWT 38
      ALPHA = ALPHA-D                                                   NEWT 39
  150 C2 = -PS                                                          FIND 46
      ALPHA=0.2                                                         FIND 47
      CALL NEWTON(ALPHA,PS,0.0,C2,KFLAG)                                FIND 48
```

Above the rectangular part the curve has no closed form, so DPSI 67 takes a central difference. The two points are 0.001 apart. The difference is divided by 0.01. Theorem `central_difference_tenth`: the card returns one tenth of the central difference. Theorem `basket_slope_tenth`: on a straight stretch of slope m it returns m/10. In the port the card over the slope is 0.100 to 0.101 across the arch of both sections tried. The f2c C has the same divisor (DPSI.c line 175).

![Volume IV program listing, PDF page 58: cards DPSI 61 to DPSI 85.](evidence/DPSI61-85_volume_IV_listing_page58.png)

*Volume IV program listing, PDF page 58: cards DPSI 61 to DPSI 85.*

Theorem `newton_error_step`: with true slope m and a card value g, one pass of NEWTON turns the error e in ALPHA into e*(g - m)/(g + C1). Theorem `newton_tenth_c1_zero`: with g = m/10 and C1 = 0, which is how FINDA calls NEWTON for the upstream area, each pass multiplies the error by -9. Check Y5 measured -9.00, -9.00 and -9.00 on three passes. Theorem `newton_tenth_contracts_iff`: with g = m/10 the passes close in only when C1 is above four fifths of the true slope. C1 is the reach length over the distance the full-pipe velocity covers in a time step; 300 ft, 300 s and 5 ft/s give 0.2, and the slope of the curve is about 1.

![Volume IV program listing, PDF page 77: cards NEWT 30 to NEWT 56.](evidence/NEWT30-56_volume_IV_listing_page77.png)

*Volume IV program listing, PDF page 77: cards NEWT 30 to NEWT 56.*

| Section, water in the arch | DPSI | C1 = 0 (FINDA) | C1 = 0.1 | C1 = 0.3 | C1 = 1 | C1 = 3 |
|---|---|---|---|---|---|---|
| walls 3, width 4 | as printed | 394 gave up, 64 passes | 386 gave up, 109 passes | 366 gave up, 196 passes | 0 gave up, 90 passes | 0 gave up, 7 passes |
| walls 3, width 4 | divided by 0.001 | 0 gave up, 8 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes |
| walls 1, width 6 | as printed | 400 gave up, 30 passes | 400 gave up, 37 passes | 399 gave up, 62 passes | 268 gave up, 233 passes | 0 gave up, 8 passes |
| walls 1, width 6 | divided by 0.001 | 0 gave up, 7 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes |

Check Y4: 400 solves in each cell, roots spread over the arch, NEWTON as on the cards (20 passes, then restarts from ALPHA = 0, 0.05, ... 1.0, then KFLAG = 2). With the card as printed NEWTON gives up in nearly every solve until C1 reaches about 1. With the divisor 0.001 it never gives up and takes three passes. When FINDA's call gives up, FIND 52-53 print a warning and keep the old upstream area. When ROUTE's call gives up, the conduit takes one of the four exits of finding 13, none of which is tested against continuity.

Theorem `newton_fixed_point`: whatever DPSI returns, a pass that moves ALPHA by nothing is on the root. In all the port's solves NEWTON either found the root or gave up; it never returned another point. The wrong card costs convergence, not correctness of the answers that are returned. DPSI 63X, the card for the same conduit below the arch, carries an X: it was revised to add the factor AFULL/GEOM3, and it is right.

### 71. Transport: the round-bottom conduit has two DPSI cards that are not the slope

```fortran
      ALF = ALPHA*AFULL(M)/(3.1415965*GEOM3(M)*GEOM3(M))                PSI  77
      PSI = QNORM(1,I)+(QNORM(1,I+1)-QNORM(1,I))/0.02*(ALF-ANORM(1,I))  PSI  79
      PSI = PSI*P7(M)                                                   PSI  80
      D2 = GEOM3(M)*P5(M)+2.0/GEOM2(M)*(AFULL(M)*ALPHA-P6(M))           PSI  84
      CATH = (ALPHA*D1/D2)**0.6666667                                   PSI  85
      PSI = ALPHA*CATH                                                  PSI  86
      DPSI = (QNORM(1,I+1)-QNORM(1,I))/0.02*P7(M)                       DPSI 80
      DPSI = CATH*(1.666667-1.333333*AFULL(M)/GEOM2(M)/D2)              DPSI 83
```

Type 12 is a rectangle on a circular arc of radius GEOM3. With the water in the arc, PSI reads the circular flow table at ALF, the area as a share of the full circle of that radius, which is ALPHA times k = AFULL/(pi*GEOM3**2). Theorem `round_bottom_chain_factor`: the slope in ALPHA is the table slope times P7 times k. DPSI 80 leaves k out. In the port the card over the slope is 1/k: 1.144 for one section (k = 0.874) and 4.882 for another (k = 0.205).

![Volume IV program listing, PDF page 82: cards PSI 61 to PSI 88.](evidence/PSI61-88_volume_IV_listing_page82.png)

*Volume IV program listing, PDF page 82: cards PSI 61 to PSI 88.*

With the water above the arc PSI has the form of finding 69 with L = D2, whose slope in ALPHA is 2*AFULL/GEOM2. The slope is CATH*(5/3 - 4/3*AFULL*ALPHA/(GEOM2*D2)). DPSI 83 has no ALPHA in that term. Theorem `dpsi_round_card_gap`: the card is below the slope by CATH*4/3*AFULL/(GEOM2*D2)*(1 - ALPHA). Theorem `dpsi_round_card_low`: it is too small everywhere below ALPHA = 1. sympy confirms that the derivative of PSI 86 carries the ALPHA. In the port the card over the slope runs from 0.40 just above the arc to 0.99 near ALFMAX.

| Section | Part | DPSI | C1 = 0 (FINDA) | C1 = 0.1 | C1 = 0.3 | C1 = 1 |
|---|---|---|---|---|---|---|
| 4 x 5, radius 3 | in the arc | as printed | 0 gave up, 7 passes | 0 gave up, 4 passes | 0 gave up, 4 passes | 0 gave up, 4 passes |
| 4 x 5, radius 3 | in the arc | repaired | 0 gave up, 4 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes |
| 4 x 5, radius 3 | above it | as printed | 23 gave up, 51 passes | 19 gave up, 35 passes | 0 gave up, 8 passes | 0 gave up, 5 passes |
| 4 x 5, radius 3 | above it | repaired | 0 gave up, 5 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes |
| 2 x 6, radius 5 | in the arc | as printed | 0 gave up, 32 passes | 0 gave up, 22 passes | 0 gave up, 15 passes | 0 gave up, 11 passes |
| 2 x 6, radius 5 | in the arc | repaired | 0 gave up, 3 passes | 0 gave up, 2 passes | 0 gave up, 2 passes | 0 gave up, 2 passes |
| 2 x 6, radius 5 | above it | as printed | 0 gave up, 9 passes | 0 gave up, 5 passes | 0 gave up, 4 passes | 0 gave up, 4 passes |
| 2 x 6, radius 5 | above it | repaired | 0 gave up, 6 passes | 0 gave up, 3 passes | 0 gave up, 3 passes | 0 gave up, 3 passes |

The effect is milder than in finding 70: NEWTON usually arrives, in more passes, and gives up in a few percent of the FINDA solves on one section. With both cards repaired it takes about three passes and never gives up (check Y2 confirms the repaired cards are the slope to within 1 percent).

One more thing reaches this conduit. DEPT 73-75 read the circular depth table for the water in the arc, so the two wrong entries of finding 64 come along. A section whose arc is 0.052 of its circle shows a step of 0.266 in normalized depth where the arc meets the walls; with the two entries set to the circle's values the step is 0.0015.

### 72. Transport: SLOP puts every element after its upstream elements (a property)

```fortran
      DO 30 N=1,NE                                                      SLOP 51
      I = 1                                                             SLOP 52
   17 IF(IR(I)) 20,20,18                                                SLOP 53
   18 I = I+1                                                           SLOP 54
      IF (I-NE) 17,17,30                                                SLOP 55
   20 DO 25 J=1,3                                                       SLOP 56
      IF (NUE(I,J)) 25,25,22                                            SLOP 57
   22 L = INUE(I,J)                                                     SLOP 58
      IF (IR(L)) 18,18,25                                               SLOP 59
   25 CONTINUE                                                          SLOP 60
      IR(I) = 1                                                         SLOP 61
      JR(N) = I                                                         SLOP 62
   30 CONTINUE                                                          SLOP 63
```

The user enters Transport's elements in any order, each with up to three upstream element numbers. SLOP makes NE passes. Each pass takes the first element, in card order, that is not yet placed and whose upstream elements all are, and writes it to JR(N). TRANS then routes the elements in the order of JR. Theorem `slop_order_good`: in that order no element comes before one of its upstream elements, and none comes twice. Theorems `slop_progress` and `slop_complete`: if the network has no loop and every upstream number is an element, every pass finds an element and NE passes place them all. In Lean, no loop means there is a rank that falls on every step upstream.

This stage has an experiment on compiled code. `engine_all/c/SLOP.c`, the f2c translation of these cards, compiles unchanged against a stand-in for f2c.h, with stand-ins for the three output routines it calls (`checks/slop_c`). Check X1 gave it 400 random networks without loops, 1 to 160 elements each and 33,329 in all, with the cards in random order. Each time it returned every element once, each after its upstream elements, in the same order as the Lean definition.

![Volume IV program listing, PDF page 94: cards SLOP 37 to SLOP 61.](evidence/SLOP37-61_volume_IV_listing_page94.png)

*Volume IV program listing, PDF page 94: cards SLOP 37 to SLOP 61.*

![Volume IV program listing, PDF page 95: cards SLOP 62 to SLOP 70.](evidence/SLOP62-70_volume_IV_listing_page95.png)

*Volume IV program listing, PDF page 95: cards SLOP 62 to SLOP 70.*

### 73. Transport: a loop, or an upstream number that is no element, leaves zeros in the order of computation, with no message

```fortran
   10 JR(I) = 0                                                         SLOP 36
      INUE(N,J) = NIN(L)                                                SLOP 46
   18 I = I+1                                                           SLOP 54
      IF (I-NE) 17,17,30                                                SLOP 55
   22 L = INUE(I,J)                                                     SLOP 58
      IF (IR(L)) 18,18,25                                               SLOP 59
   30 CONTINUE                                                          SLOP 63
      DO 150 I=1,NE                                                     TRAN350
      M=JR(I)                                                           TRAN352
```

A pass that runs out of elements goes to statement 30 with JR(N) still at the zero SLOP 36 gave it. SLOP does not test for that. It has no STOP, and its only WRITE statements print its table (check X7). Theorem `slop_unsequenced_blocks_downstream`: an element with an upstream element that is never placed is never placed. Theorem `slop_stuck_stays`: once a pass finds nothing, no later pass finds anything, so the zeros sit together at the end of JR. Two elements that name each other as upstream, or one that names itself, are never placed, and neither is anything downstream of them.

Check X2 ran the compiled routine on 300 networks with one loop each. Every time it printed its table and returned, with JR ending in zeros. The elements left out were the loop and everything downstream of it and no others: 14 percent of the network on average, and in the worst case all of it.

An upstream number that is on no element card is looked up in NIN all the same (SLOP 46). No card of the run has set that word of NIN. If it holds zero, L is zero at SLOP 58 and SLOP 59 reads IR(0). By the COMMON card SLOP 16 that is PLUTO(160,3), the word before IR(1). Theorem `slop_missing_upstream_never` is the case in which that word reads as not placed: the element is never placed, in any number of passes. Check X3 ran 300 networks with one such number, each three ways. With the word zero or negative, the element and everything downstream are left out. With the word holding 1.0, every element is placed, and the element's internal upstream number is 0. Transport calls SLOP at TRAN186 and first sets PLUTO at TRAN215.

TRANS then runs its element loop over JR and takes each entry as an element number (TRAN350-352). Seven other cards do the same: DWLO 49, 111 and 122, INFI109 and 118, INIT 38 and TRAN510. None of the eight tests the number (check X7). With M = 0, NOE(M) and NTYPE(M) are the words before those arrays, ROUGH(160) and INUE(160,3). What a run prints from there was not traced.

![Volume IV program listing, PDF page 49: cards TRAN346 to TRAN356.](evidence/TRAN346-356_volume_IV_listing_page49.png)

*Volume IV program listing, PDF page 49: cards TRAN346 to TRAN356.*

| Position in JR | External number printed | Internal number printed | Internal upstream numbers printed |
|---|---|---|---|
| 1 | 10 | 1 | 4 4 4 |
| 2 | 0 | 0 | 0 0 0 |
| 3 | 0 | 0 | 0 0 0 |

The one sign on the printout is SLOP's own table. For an unfilled entry SLOP 66-69 print NOE(0) and INUE(0,J), the words before those arrays. The table above is what the compiled C handed to WRITE for three elements 10, 20 and 30 in which 20 and 30 name each other (check X6); 4 is NE+1, SLOP's mark for no upstream element. Storage in the test starts at zero, so the words print as zeros.

### 74. Transport: element numbers are stored without a test

```fortran
C     EXTERNAL ELEMENT NUMBERS MUST BE NUMERIC AND LE 1000.             SLOP  5
      DO 47 K=1,NE                                                      TRAN153
      READ(5,902)NOE(K),(NUE(K,J),J=1,3),NTYPE(K),DIST(K),GEOM1(K),SLOPETRAN154
      NNEED = NOE(K)                                                    TRAN175
   47 NIN(NNEED) = K                                                    TRAN176
  902 FORMAT(5I4,7F8.3)                                                 TRAN541
```

NIN turns the number on an element card into the position of that card. TRAN176 is the only card in the 65 units that stores into NIN, and no card clears it (check X4). Between TRAN153 and TRAN176 no card tests an element number (check X5). Three things follow.

- Two cards with one number. The later card takes the number. Both elements are placed in the order of computation. An element that names the number as upstream gets the later card, and the outflow of the earlier one enters no element. Check X5 ran this through the compiled SLOP.
- A second Transport run in one job. NIN still holds the first run's numbers. An upstream number that is no element of the second network, but was one of the first, points at whichever card has that position now. In check X4 a network of six elements whose last one names 70 gave JR = 1 2 3 4 5 0 by itself. After a run in which element 70 was the fifth card it gave JR = 1 2 3 4 5 6, with the fifth card of the new network taken as the upstream element.
- A number outside 1 to 1000. The format reads four columns, and NIN has 1000 entries (SLOP 16). A number of 0 stores into the word before NIN, which is P2(160), and 1001 into the word after it, P5(1). This is read from the COMMON card. It was not run.

![Volume IV program listing, PDF page 46: cards TRAN149 to TRAN177.](evidence/TRAN149-177_volume_IV_listing_page46.png)

*Volume IV program listing, PDF page 46: cards TRAN149 to TRAN177.*

### 75. Executive Block: a block name that matches none of the six stops the run, on two inserted cards (a property)

```fortran
      DATA PNAME / 4HWATE, 4HTRAN, 4HRECE, 4HENDP                       MAIN  6
     1 , 4HSTOR, 4HGRAP, 4HRSHE, 4HSPOR, 4HIVIN, 4HROGR                 MAIN  7
     2 , 4HAGE , 4HH   /                                                MAIN  8
      DO 240 I = 1,6                                                    MAIN 41
      IF(CNAME(1).NE.PNAME(I,1).OR.CNAME(2).NE.PNAME(I,2)) GO TO 240    MAIN 42
      GO TO (260,280,300,340,360,380),I                                 MAIN 43
  240 CONTINUE                                                          MAIN 44
      WRITE(N6,110) CNAME                                               MAIN 45T
      STOP 1000                                                         MAIN 45A
  260 CALL RUNOFF                                                       MAIN 46
```

The Executive Block reads a card with a block name, runs that block, and reads the next. PNAME(6,2) is filled column by column, so the six names are WATERSHE, TRANSPOR, RECEIVIN, ENDPROGR, STORAGE and GRAPH. Check X8 parses the DATA cards and the computed GO TO and confirms that they go to RUNOFF, TRANS, RECEIV, the end of the run, STORAG and GRAPH. A name that matches none falls out of the loop onto MAIN 45T and 45A, which print it and stop.

Those two cards carry letter suffixes, the mark in this listing of cards put in after the deck was numbered. Without them the card after 240 CONTINUE is 260 CALL RUNOFF, and a block card reading RUNOFF, which is not one of the six names, or any misspelt name, would have started the Runoff Block. As printed the listing is sound here, and the C translation keeps the order (MAIN.c stops, then label L260).

The names are held in REAL variables and compared as numbers (MAIN 42). For the twelve four-letter words of the table that is safe in the C: as IEEE numbers they are all different and none is a NaN (check X8).

![Volume IV program listing, PDF page 9: cards MAIN 37 to MAIN 59.](evidence/MAIN38-58_volume_IV_listing_page9.png)

*Volume IV program listing, PDF page 9: cards MAIN 37 to MAIN 59.*

### 76. Executive Block: the Storage Block reads unit 10 and writes unit 11 whatever the tape card says

```fortran
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            MAIN  4
      READ(N5,100) (JIN(J),JOUT(J),J=1,10)                              MAIN 34
      INCNT=INCNT+1                                                     RUNO  6
      IOUTCT=IOUTCT+1                                                   RUNO  7
      INCNT=INCNT+1                                                     TRAN244
      IOUTCT=IOUTCT+1                                                   TRAN245
      NTRIN=JIN(INCNT)                                                  TRAN246
      NTROUT=JOUT(IOUTCT)                                               TRAN247
      INCNT=INCNT+1                                                     RECE  8
      IOUTCT = IOUTCT + 1                                               SWFL 89
        NSTIN = 10                                                      STOR 36
        NSTOUT = 11                                                     STOR 37
      READ(5,100) NTAPE,NPCV,NQP,NPLOT                                  GRAP 19
```

The tape card gives ten pairs of unit numbers. Runoff, Transport and Receiving Water each step both counters and use the next pair; check X9 finds the six cards above and no others. The Storage Block does not name the counters or their COMMON block. It reads unit 10 and writes unit 11. Theorem `storage_does_not_count`: a Storage card anywhere in the run leaves every other block on the pair it would have had. So in a run of Runoff, Transport, Storage and Receiving Water, the Receiving Water Block uses the third pair, and the blocks connect only if the tape card says that Transport writes unit 10 and Receiving Water reads unit 11. No card checks that it does. GRAPH called from the Executive Block reads its unit number from its own card (GRAP 19); called from Runoff it plots JOUT(IOUTCT) (GRAP 16).

No card tests a counter against 10. An eleventh counting block would read JIN(11), which by MAIN 4 is JOUT(1). What the 1971 User's Manual tells the user about units 10 and 11 was not checked for this report.

![Volume IV program listing, PDF page 127: cards STOR 29 to STOR 43.](evidence/STOR29-43_volume_IV_listing_page127.png)

*Volume IV program listing, PDF page 127: cards STOR 29 to STOR 43.*

### 77. Storage: one card of the high-rate filter divides by 659.0 where six divide by 695.0

```fortran
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(DT/1440.0)           HIGH 41
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(DT/1440.0)           HIGH 58
        DBOD    = BCIN(4)*BREFF*(OPRA/659.0)*8.35*(10.0/1440.0)         HIGH 65
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(10.0/1440.0)         HIGH 76
        DS1     = SCIN(4)*SREFF1*(OPRA/695.0)*8.35*(10.0/1440.0)        HIGH 81
        DS1     = SCIN(4)*SREFF1*(OPRA/695.0)*8.35*(10.0/1440.0)        HIGH 92
        DS1     = SCIN(4)*SREFF1*(OPRA/695.0)*8.35*(10.0/1440.0)        HIGH105
```

HIGHRF is treatment level 4, option 43, of the Storage Block: mixed-media filters that are backwashed one unit at a time. OPRA is the filtering rate in gallons a minute per square foot. Dividing it by 695 gives million gallons a day per square foot (a million gallons a day is 694.4 gallons a minute), and concentration times that times 8.35 times the fraction of a day gives pounds per square foot held in the bed. Seven cards have this expression. Six divide by 695.0. HIGH 65, the one for BOD, divides by 659.0, the same digits with two exchanged. The page image shows it is in the printed listing, and the C translation has it (HIGHRF.c, `659.f` once and `695.f` six times; check Z2).

![Volume IV program listing, PDF page 174: cards HIGH 61 to HIGH 90.](evidence/HIGH61-90_volume_IV_listing_page174.png)

*Volume IV program listing, PDF page 174: cards HIGH 61 to HIGH 90.*

Theorems `dbod_659` and `dbod_659_high`: the card credits 695/659 of what the other form gives, more than 5.4 percent above it. DBOD goes into SBOD and from there into BCRM(4), the BOD concentration of the backwash water, and nowhere else. In the port, BCRM as printed over BCRM with 695.0 is 1.0546 on every backwash step and no other output changes (check Z2). The effect is small beside finding 79.

### 78. Storage: five cards of the high-rate filter carry 10.0 minutes where the time step belongs

```fortran
CC                  ACCORDING TO AJB, THIS SUBROUTINE                   HIGH 19
CC                  IS ONLY VALID FOR DT = 10 MIN.                      HIGH 20
CC                  FIX UP FOR TIME GIVEN IN SUBRT. TRCHEK              HIGH 21
      IF (ABS(DT-0.5) .LT. E)  GO TO 8500                               TRCH100
      IF (ABS(DT-1.0) .LT. E)  GO TO 8500                               TRCH101
      IF (ABS(DT-2.0) .LT. E)  GO TO 8500                               TRCH102
      IF (ABS(DT-2.5) .LT. E)  GO TO 8500                               TRCH103
      IF (ABS(DT-5.0) .LT. E)  GO TO 8500                               TRCH104
      IF (ABS(DT-10.) .LT. E)  GO TO 8500                               TRCH105
 8500   HRFD  = 10.0/DT                                                 TRCH112
        NDTBW  = HRFD*NUNITH - 1.0                                      HIGH 25
```

The comment at the head of HIGHRF says the routine is valid only for a 10-minute step. TRCHEK, the routine the comment points to, accepts six steps from half a minute to 10 minutes and sets HRFD, the number of steps in ten minutes. HIGHRF uses HRFD for the length of a backwash, and that part is right at every step: theorem `backwash_steps_total`, a backwash is NDTBW + 1 = HRFD*NUNITH steps, ten minutes a unit, and a backwash in the compiled C took 4, 8, 16, 20, 40, 80 steps at the six time steps, 10 minutes down to half a minute (check Z8). The cards that credit the bed are another matter. HIGH 41 and 58, in the first filter run, take DT/1440. HIGH 65, 76, 81, 92 and 105, during and after a backwash, take 10.0/1440 (finding 77 lists them). Theorem `ten_minute_ratio`: a card with 10.0 credits 10/DT times what the same card with DT credits. At a half-minute step that is twenty times.

![Volume IV program listing, PDF page 173: cards HIGH 19 to HIGH 60.](evidence/HIGH19-60_volume_IV_listing_page173.png)

*Volume IV program listing, PDF page 173: cards HIGH 19 to HIGH 60.*

![Volume IV program listing, PDF page 141: cards TRCH 94 to TRCH115.](evidence/TRCH94-115_volume_IV_listing_page141.png)

*Volume IV program listing, PDF page 141: cards TRCH 94 to TRCH115.*

| DT, min | First backwash starts, min | Second starts, min | Backwashes in 6 h | Backwash water, cu ft | SS in the backwash water, last step of the first backwash, mg/L | Second starts, DT on the five cards | Backwashes, DT on the five cards |
|---|---|---|---|---|---|---|---|
| 10 | 70 | 200 | 3 | 103,125 | 3,004 | 200 | 3 |
| 5 | 65 | 125 | 5 | 187,500 | 4,119 | 190 | 3 |
| 2.5 | 62.5 | 107.5 | 7 | 250,781 | 6,722 | 182.5 | 3 |
| 2 | 62 | 106 | 7 | 256,875 | 8,061 | 180 | 3 |
| 1 | 60 | 102 | 8 | 268,125 | 14,813 | 176 | 3 |
| 0.5 | 60 | 101 | 8 | 274,688 | 28,454 | 175 | 3 |

Check Z3 ran one storm through the compiled C at each accepted step: six hours at the design flow of 100 cfs, 200 mg/L of solids, four units, OPRAMA = 24 gpm/sq ft, HM = 15 ft, SQM = 4 lb/sq ft. These numbers are chosen for the test. The first backwash starts at the same time whatever the step, within one coarse step. After it the history depends on DT: at 10 minutes the second backwash starts at minute 200, at half a minute at minute 101, one minute after the first one ends, and the filter is in backwash for most of the six hours. The last two columns are the port with DT on the five cards: three backwashes at every step.

The 10.0 on HIGH 64 and 67 is a different 10.0. It is the ten minutes of backwash water a unit gets, and it is right at every step: theorem `backwash_mass_is_bed`, ten minutes of backwash at the concentration of HIGH 64 carry UAREAH*S pounds, the bed of one unit.

Stage 32 ran the whole program and found that the DT of these TRCHEK cards is not the time step of the run: as listed, TRCHEK refuses every plant with high-rate filters, and the cards of findings 77 to 79 are not reached (finding 118).

### 79. Storage: the BOD of the filter's backwash water counts the backwash steps only

```fortran
        SBOD   = 0.0                                                    HIGH 26
        S       = S + DS                                                HIGH 42
        SCRM(4) = UAREAH*S*1440.0/(10.0*QQRM(4)*0.646*8.35)             HIGH 64
        DBOD    = BCIN(4)*BREFF*(OPRA/659.0)*8.35*(10.0/1440.0)         HIGH 65
        SBOD    = SBOD + DBOD                                           HIGH 66
        BCRM(4) = UAREAH*SBOD*1440.0/(10.0*QQRM(4)*0.646*8.35)          HIGH 67
        SBOD    = 0.0                                                   HIGH114
        S       = S1                                                    HIGH115
```

S, the solids held per square foot, is added to on every step of a filter run (HIGH 42, and S1 on HIGH 93 and 106) and carried into the backwash, where HIGH 64 turns it into the solids concentration of the backwash water. SBOD is the same thing for BOD, and HIGH 67 uses it the same way. But SBOD is stored on three cards only (check Z2): it is set to zero at the start and again when a backwash is called, and it is added to on HIGH 66, which only backwash steps reach. Theorem `sbod_ignores_run`: the steps of the filter run add nothing to SBOD, however many they are. Theorem `sbod_backwash_step`: each backwash step adds one DBOD.

|  | Steps of filter run before it | SS in the backwash water, mg/L, step by step | BOD in the backwash water, mg/L, step by step | BOD in the backwash water over BOD removed (BDRM) |
|---|---|---|---|---|
| First backwash | 7 | 1980 / 2321 / 2663 / 3004 | 113 / 225 / 338 / 450 | 33% |
| Second backwash | 9 | 3584 / 3926 / 4267 / 4608 | 113 / 225 / 338 / 450 | 27% |

Check Z5, compiled C, the storm of finding 78 at a 10-minute step. The second filter run is longer than the first and the bed holds nearly twice the solids when it ends, and the solids concentration of the backwash water shows it. The BOD concentration is the same in both, step for step, and grows with the count of backwash steps. Against the pounds of BOD the program itself books as removed at level 4 (BDRM, which TRLINK totals), the backwash water is said to carry 33 and 27 percent. For solids the same comparison gives 95 and 126 percent, so the two solids accounts are not tied either; that was not followed further.

![Volume IV program listing, PDF page 174: cards HIGH 91 to HIGH118.](evidence/HIGH91-118_volume_IV_listing_page174.png)

*Volume IV program listing, PDF page 174: cards HIGH 91 to HIGH118.*

### 80. Storage: an inflow below the filter's backwash rate gives a negative effluent

```fortran
        UAREAH = QU/OPRAMA                                              TRTD439
 4325   QQRM(4) = (UAREAH*15.0)/449.0                                   HIGH 62
        QQOU(4) = QQIN(4) - QQRM(4)                                     HIGH 63
 4390   BDOU(4) = QQOU(4)*BCOU(4)*0.646*8.35*DT/1440.0                  HIGH119
        SSOU(4) = QQOU(4)*SCOU(4)*0.646*8.35*DT/1440.0                  HIGH120
```

A backwash takes 15 gallons a minute per square foot of one unit out of the filtered flow, on every backwash step, whatever the inflow. Theorem `backwash_flow_at_design`: with the design cards that is 15*QDESYN/(NUNITH*OPRAMA). Theorem `effluent_negative_iff`: the effluent of HIGH 63 is negative exactly when the inflow is below it. Theorem `effluent_load_negative`: the pounds of HIGH119-120 are then negative too. No card tests for it. A backwash is called at a high head, so at a high flow, and then runs for ten minutes a unit; the inflow has to fall below the backwash rate in that time.

Check Z6, compiled C: the test filter's backwash rate is 15.63 cfs, 15.6 percent of the design flow. With the inflow at 10 cfs from the step the backwash starts, the effluent is -5.62 cfs on each of the 4 backwash steps, with -8.43 lb of solids and -10.54 lb of BOD, and TRLINK hands the negative flow to level 5. Stage 18 found the same pattern, a fixed flow taken out with no test, at the microstrainer and the sedimentation tank (findings 44 and 45).

### 81. Storage: the 10**12 the filter stores on steps without backwash becomes the maximum and fills the average of the summary

```fortran
        BIG = 10.0**12                                                  TREA 39
        BCRM(4) = BIG                                                   HIGH 50
        SCRM(4) = BIG                                                   HIGH 51
      IF (BCRM(L) .GT. BCRMMX(L))  BCRMMX(L) = BCRM(L)                  TRLI 26
      IF (SCRM(L) .GT. SCRMMX(L))  SCRMMX(L) = SCRM(L)                  TRLI 27
      IF (BCRM(L) .LT. BCRMMN(L))  BCRMMN(L) = BCRM(L)                  TRLI 32
        BCRMT(L) = BCRMT(L) + BCRM(L)                                   TRLI 38
        BCRMT(4) = BCRMT(4)/NDT                                         TREA033
     *       '0MAXIMUM  ', 10F12.1, /,                                  TREA084
     *       ' AVERAGE  ', 10F12.1, /,                                  TREA085
     *       ' MINIMUM  ', 10F12.1, //)                                 TREA086
```

When the user asks for the summary of ranges (IRANGE not zero), TRLINK keeps the maximum, the total and the minimum of each level's removed-stream concentrations, and TREAT prints maximum, average and minimum. On a step with no backwash there is no removed stream, and HIGHRF stores BIG, 10**12, as its BOD and solids concentration (six cards, check Z2). The other levels store 0.0 in that case (TREA408-409, 541-542, 571-572). Theorem `big_leaves_minimum`: BIG leaves the running minimum alone, which is what it is for. Theorem `big_is_the_maximum`: one step with BIG makes BIG the maximum of the run. Theorem `big_in_sum`: and puts the total above BIG.

| LEVEL 4 REMOVAL | Maximum | Average | Minimum |
|---|---|---|---|
| BOD, mg/L, 36 steps with 11 of backwash | 1e+12 | 6.944e+11 | 112.5 |
| Suspended solids, mg/L, same run | 1e+12 | 6.944e+11 | 1980.0 |
| BOD, mg/L, a run with no backwash | 1e+12 | 1e+12 | 1e+12 |

Check Z7: the values the compiled TRLINK holds at the end of the run of finding 79, divided by NDT as TREA033 does. The first step of every run is a filter step, so the maximum is always 10**12. The print format gives each number twelve columns with one decimal, and 10**12 needs 15; a FORTRAN field too narrow for its number is filled with asterisks. That print was not run.

![Volume IV program listing, PDF page 170: cards TRLI 17 to TRLI 45.](evidence/TRLI17-45_volume_IV_listing_page170.png)

*Volume IV program listing, PDF page 170: cards TRLI 17 to TRLI 45.*

### 82. Storage: the filter's design cards, head loss and first run (properties, and two things to know)

```fortran
        NUNITH = 4                                                      TRTD433
      IF (QU .GT. 62.0)  NUNITH = QDESYN/62.0 + 1.0                     TRTD435
        QU     = QDESYN*449.0/NUNITH                                    TRTD438
        UAREAH = QU/OPRAMA                                              TRTD439
        HO      = ((OPRA/OPRAMA)**1.18)*0.40*HM                         HIGH 43
        HCL     = (OPRA/OPRAMA)*(S/SQM)*0.60*HM                         HIGH 44
        H1      = HM*0.90*(NUNITH - 1)/NUNITH                           HIGH 47
      IF (H .GE. H1)  ASSIGN 4320 TO LABEL                              HIGH 48
        OPRA    = 449.0*QQIN(4)/(UAREAH*(NUNITH-1))                     HIGH 57
      IF (H .LT. HM)  GO TO 4390                                        HIGH113
```

- Theorems `hrf_units_even`, `hrf_units_ge_four`, `hrf_unit_flow`: the number of units is even, at least four, and enough that none gets more than 62 cfs at the design flow. So HIGH 57, which divides by NUNITH - 1, cannot divide by zero. Check Z8 ran the design cards for 4,000 design flows.
- Theorem `design_rate_is_max`: at the design flow the filter runs at OPRAMA. Theorem `head_at_design`: at that rate, with the bed holding SQM, the head loss is HM, as the comment on SQM says.
- Theorem `bed_matches_flow`: in the first filter run the bed is credited with the pounds the flow loses, in the ratio 449/(695*0.646) = 1.00007. Check Z4 found that ratio in 300 storms.
- Theorems `factor_range`, `eff_range`, `eff2_is_mean`: a clean bed removes half of the rated efficiency and the full efficiency once it holds a twentieth of SQM; during a backwash the plant removes as NUNITH - 1 units at full efficiency and one at half.
- Theorem `hrf_water_consistent`: the water sent on (HIGH123-124) is the effluent flow of HIGH 63 for DT minutes.
- To know: the first backwash is called at H1, later ones at HM. Theorem `first_trigger_below_hm`: H1 is below HM; for four units it is 0.675 of it. In the test storm the bed held 2.05 lb/sq ft when the first backwash was called and 4.06 at the second.
- To know: OPRA is stored on three cards, HIGH 40, 57 and 104 (check Z2). The later steps of a backwash and the step after it (HIGH 76, 81, 92) credit the bed with the rate of the first backwash step, whatever the inflow has done since.

### 83. Runoff: the gutters are computed upstream first (a property)

```fortran
      DO 2200 I=1,NING                                                  HYDR 67
      IF(NGTOI(I).EQ.0) GO TO 2220                                      HYDR 68
      NSPOT=NG+1-I                                                      HYDR 69
 2200 NGUT(NSPOT)=NGTOI(I)                                              HYDR 70
 2220 DO 2260 I=1,NG                                                    HYDR 72
      KSPOT=NG+1-I                                                      HYDR 73
      ISUB=NGUT(KSPOT)                                                  HYDR 74
      IF(ISUB.LE.0) GO TO 2260                                          HYDR 75
      DO 2240 J=1,NIN                                                   HYDR 76
      IF(NGTOG(ISUB,J).EQ.0) GO TO 2260                                 HYDR 77
      NSPOT=NSPOT-1                                                     HYDR 78
 2240 NGUT(NSPOT)=NGTOG(ISUB,J)                                         HYDR 79
 2260 CONTINUE                                                          HYDR 80
      NSPOT=0                                                           HYDR 82
      DO 2280 I=1,NG                                                    HYDR 83
      IF(NGUT(I).EQ.0) GO TO 2280                                       HYDR 84
      NSPOT=NSPOT+1                                                     HYDR 85
      NGUT(NSPOT)=NGUT(I)                                               HYDR 86
 2280 CONTINUE                                                          HYDR 87
```

A gutter card names the gutter it drains to, or 0 for the inlet, and the cards come in any order. HYDRO writes the gutters at the inlet into the top of the array NGUT. The second loop reads NGUT from the top down and, for each gutter it reads, writes the gutters that drain into it below the last entry written. That is a queue. The third loop moves the entries to the front, and GUTTER computes NGUT(1), NGUT(2) and so on, which is the reverse of the order in which the queue found them.

The Lean file models the queue as a list. Theorem `gut_order_upstream_later`: every gutter the loop read has the gutters that drain into it later in the list, so earlier in the order of computation; each gutter takes its upstream flows from the same time step. Theorem `gut_order_closed`: with at least as many passes as gutters found (the loop makes 160, and there are at most 160 gutters), every gutter that drains into a listed gutter is listed.

Check A1 ran 200 decks through the Runoff C engine with its probes: gutters in a tree, numbered at random, at most ten into one gutter, cards shuffled, 1 to 150 gutters a deck and 14,873 in all. The probe prints a record for each gutter GUTTER computes. In every deck each gutter was computed once a step, after the gutters that drain into it, in the order the list model gives. Check A2 ran the array cards as written, in a Python port, against the list model on 3,000 sets of cards.

![Volume IV program listing, PDF page 26: cards HYDR 61 to HYDR 89.](evidence/HYDR61-89_volume_IV_listing_page26.png)

*Volume IV program listing, PDF page 26: cards HYDR 61 to HYDR 89.*

### 84. Runoff: gutters that drain to each other are left out of the order, and GUTTER reads past the end of it

```fortran
      DO 400 N=1,NOG                                                    GUTT 25
      J=NGUT(N)                                                         GUTT 26
      SUMQW(J)=0.                                                       GUTT 30
      DO 220 JK=1,NIN                                                   GUTT 31
      IF(NWTOG(J,JK).EQ.0) GO TO 240                                    GUTT 32
      NX=NWTOG(J,JK)                                                    GUTT 33
  220 SUMQW(J)=SUMQW(J)+WFLOW(NX)                                       GUTT 34
     2 NGUT(160),SUMQW(160),PCTZER                                      GUTT 16
      COMMON NWTOG(160,10),NGTOG(160,10),NWTOI(10),NGTOI(160)           GUTT 17
      IF(PCTZER.EQ.0.)  PCTZER=25.                                      RHYD 25
```

The queue starts from the inlet and follows 'drains into'. Theorem `gut_off_tree_never_ordered`: a set of gutters none of which is at the inlet, and which holds the gutter each member drains to, is never listed. Gutter 1 draining to gutter 2 and gutter 2 to gutter 1 are such a set, with every gutter that drains into them. In 2,306 of the 3,000 card sets of check A2 there was such a loop, and the port of the cards left out exactly those gutters. No card looks for it and nothing is printed.

NOG, the count of gutters, includes them. GUTTER runs N from 1 to NOG and takes NGUT(N) as a gutter number with no test (check A7), so it reads entries beyond the order. Theorem `shift_order_then_old`: the shift of HYDR 82-87 leaves the order in the first entries and the array as it was above them; it clears nothing. What GUTTER finds there depends on how full the array is.

Few gutters: the entries are zero, and J = 0. By the COMMON cards SUMQW(0) is NGUT(160), which GUTT 30 sets to zero, and NWTOG(0,1) is PCTZER, the percent of impervious area with no detention. RHYD 25 replaces a zero PCTZER by 25, so that word is never zero, and GUTT 33-34 use the real number, read as an integer, as a subarea number. Check A3: three gutters, 1 and 2 draining to each other and 3 to the inlet. The engine computed gutter 3 and stopped in the first time step (return code -11, a memory fault) with no printout. In the session that wrote this report a debugger put the stop at the statement of GUTT 34; the check records only how the run ends. What an IBM 360 did with that subscript is not known.

Many gutters: once the gutters ordered and NOG together pass 160, the entries GUTTER reads still hold part of the order as it stood before the shift. Check A4: 98 gutters in a chain to the inlet and gutters 99 and 100 draining to each other, with a subarea on gutter 99. The run completed with no message. Entries 99 and 100 of NGUT held gutters 37 and 38, and the engine computed those two a second time in every step, after all the others. The outflow of the chain differed from the same deck without the loop by up to 0.62 cfs on a peak of 19.0. The subarea on the loop put its rain into the totals and no flow into the inlet: the printed continuity error went from 0.64 to 7.83 percent. That figure is the one sign on the printout.

![Volume IV program listing, PDF page 19: cards GUTT 8 to GUTT 47.](evidence/GUTT8-47_volume_IV_listing_page19.png)

*Volume IV program listing, PDF page 19: cards GUTT 8 to GUTT 47.*

### 85. Runoff: ten gutter cards can name the inlet, and a downstream number with no card makes a dummy gutter

```fortran
  400 DO 420 J=1,NIN                                                    RHYD181
      IF(NGTOI(J).GT.0) GO TO 420                                       RHYD182
      NGTOI(J)=N                                                        RHYD183
  440 NSTOP=1                                                           RHYD188
      WRITE(6,1130) JK,N,NG                                             RHYD189
 1130 FORMAT('  FOR INLET',I5,5X,'THE ASSIGNED GUTTER NO',I10,5X,       RHYD190
     1'IS LARGER THAN ALLOWED NO',I10)                                  RHYD191
      IF(NWTOG(N,1).EQ.0.AND.NGTOG(N,1).EQ.0) GO TO 540                 RHYD198
      IF(NPG(N).NE.0) GO TO 540                                         RHYD199
      NPG(N)=3                                                          RHYD200
      DO 520 J=1,NING                                                   RHYD202
      NGTOI(J)=N                                                        RHYD204
```

NGTOI, the list of gutters at the inlet, has NING = 160 entries, and HYDR 67 and HYDR122 read all 160. The gutter cards fill it through RHYD181, which scans NIN = 10. The eleventh gutter card that names the inlet falls into the error at 440, whose message says the gutter number is larger than allowed. Check A5, on the engine: eleven gutter cards numbered 1 to 11, all draining to the inlet, stop the run with

```fortran
  FOR INLET    1     THE ASSIGNED GUTTER NO        11     IS LARGER THAN ALLOWED NO       160
```

The dummy gutters of RHYD197-207 are entered through RHYD202, which scans all 160: twelve of them at the inlet ran (check A5). A dummy gutter is made for any number that a subarea or gutter card drains to and that has no gutter card of its own. It is wired to the inlet and passes its inflow on in the same step. So a mistyped downstream number is not an error: check A6, a gutter draining to number 77 with no card 77 gave the same totals as the same gutter draining to the inlet, and no message. Stage 2 (finding 2) covered a full row of ten on a gutter; this is the inlet's row and the gutters with no card.

![Volume IV program listing, PDF page 30: cards RHYD168 to RHYD180.](evidence/RHYD168-180_volume_IV_listing_page30.png)

*Volume IV program listing, PDF page 30: cards RHYD168 to RHYD180.*

![Volume IV program listing, PDF page 31: cards RHYD181 to RHYD208.](evidence/RHYD181-208_volume_IV_listing_page31.png)

*Volume IV program listing, PDF page 31: cards RHYD181 to RHYD208.*

### 86. Runoff quality: the area of an inlet is added up again at each of its subareas

```fortran
C     ...CONVERT RUNOFF FROM CFS TO INCHES/HOUR...                      SFQU187
      IF(KTSTEP.GT.1) GO TO 224                                         SFQU188
      JK=JJ+1                                                           SFQU189
      DO 223 JKL=1,5                                                    SFQU190
      IF(ATOT(J).EQ.0.0) ATOT(J)=ASUB(JJ)                               SFQU191
      IF(JK.GT.KTNUM) GO TO 224                                         SFQU192X
      IF(INPUT(JK).NE.INPUT(JJ)) GO TO 224                              SFQU193
      ATOT(J)=ATOT(J)+ASUB(JK)                                          SFQU194
      JK=JK+1                                                           SFQU195
  223 CONTINUE                                                          SFQU196
  226 RUNOFF=AVGFLO(J)/ATOT(J)                                          SFQU200
```

SFQUAL takes the flow at each saved point (an inlet, J) from the Runoff hydrographs and divides it by the area of the quality subareas (JJ) that drain there, to get runoff in inches an hour. That rate drives everything after it: the BOD washoff, the solids washoff, the flow into the catch basins. The area is added up in the first time step by the cards above. They are inside the loop over subareas, and they run at every subarea. At the first subarea of an inlet they store its area and add the next ones. At the second they add the ones after the second, again. And so on.

Theorems `atot_two`, `atot_three`, `atot_four`: for subareas of areas a, b, c, d on one inlet, ATOT is a + b for two, a + b + 2c for three, a + b + 2c + 3d for four. Theorem `atot_ge_total`: ATOT is never below the true area. Theorem `atot_three_exceeds`: with a third subarea of any size it is above it. One or two subareas on an inlet are right.

| Quality subareas on the inlet | ATOT, acres | Suspended solids, lb | BOD, lb | Solids, area added up once, lb | BOD, area added up once, lb |
|---|---|---|---|---|---|
| 1 | 30 | 193.3 | 11.93 | 193.3 | 11.93 |
| 2 | 30 | 193.3 | 11.93 | 193.3 | 11.93 |
| 3 | 40 | 123.8 | 8.36 | 193.4 | 11.93 |
| 4 | 52.5 | 75.7 | 5.87 | 193.3 | 11.93 |
| 5 | 66 | 48.1 | 4.42 | 193.3 | 11.93 |
| 6 | 80 | 32.2 | 3.55 | 193.3 | 11.93 |

Check B1, on the Runoff C engine: one inlet, the same three Runoff subareas and gutter every time, so the same water; 30 acres and 2,000 ft of gutter of multi-family land, entered as one to six equal quality subareas; twelve dry days; a storm of 0.4 in/hr for 25 minutes and 0.1 in/hr for 30. The split should not matter, and for one and two subareas it does not. From three on the loads fall, to a sixth of the solids at six. The last two columns are a copy of the engine with one line changed so that the area is added up at the first subarea only (`engine/make_qvariants.py`). It is there to measure the effect; it is not offered as the repair.

Check B2 ties the engine to the theorem. Subareas of 12, 10 and 8 acres on the stock engine give, bit for bit over 36 steps of BOD, solids and coliforms, what the changed copy gives when a fourth subarea of 8 acres with no gutter (so no pollutants) is added: ATOT is 12 + 10 + 2 x 8 = 38.

![Volume IV program listing, PDF page 38: cards SFQU183 to SFQU203.](evidence/SFQU183-203_volume_IV_listing_page38.png)

*Volume IV program listing, PDF page 38: cards SFQU183 to SFQU203.*

### 87. Runoff quality: the coliform factor is looked up with the inlet's subscript

```fortran
   18 IF(KLAND(K).EQ.1) SFBOD   =5.0*TOTDD(K)/1000.                     SFQU 97
      IF(KLAND(J).EQ.1)SFCOLI(JJ)=590000000*POPSS(JJ)/DT                SFQU221
      IF(KLAND(J).EQ.2)SFCOLI(JJ)=1220000000*POPSS(JJ)/DT               SFQU222
      IF(KLAND(J).EQ.3)SFCOLI(JJ)=770000000*POPSS(JJ)/DT                SFQU223
      IF(KLAND(J).GE.4)SFCOLI(JJ)=454000000*POPSS(JJ)/DT                SFQU224
```

KLAND is the land use of a subarea: it is read with the subarea card and used with the subarea's subscript everywhere else (SFQU 78-82, 97-101, 356-360). On these four cards the subscript is J, the inlet's place in the list of inlets. So subarea JJ gets the coliform factor of whatever subarea card happens to be number J. When each inlet has one subarea, J and JJ are the same and nothing shows. Theorem `coli_inlet_one_factor`: J is the same for all the subareas of an inlet, so an inlet's coliforms are one factor times its suspended solids, whatever the land uses on it.

Check B3, on the engine: cards 1 and 2 (industrial, single family) drain to point 1 and card 3 (commercial) to point 2. On the tape, coliforms over solids at point 1 is 4.54e+08 at every wet step, the industrial factor of card 1 for both subareas. At point 2 it is 5.9e+08, the single-family factor of card 2, which is a subarea of the other inlet; the commercial factor is 7.7e8, and a copy of the engine with KLAND(JJ) on the four cards gives 7.7e+08. Solids and BOD are the same in both.

![Volume IV program listing, PDF page 38: cards SFQU214 to SFQU229.](evidence/SFQU214-229_volume_IV_listing_page38.png)

*Volume IV program listing, PDF page 38: cards SFQU214 to SFQU229.*

### 88. Runoff quality: the average coliform concentration comes from an array used with two subscripts

```fortran
      IKOUNT(J)=IKOUNT(J)+1                                             SFQU186
      CCOLI(JJ)=SFCOLI(JJ)/(AVGFLO(J)*CONV2)                            SFQU226
      TCCOLI(JJ)=TCCOLI(JJ)+CCOLI(JJ)                                   SFQU227
      TCCOLI(J)=TCCOLI(JJ)                                              SFQU274
      TCCOLI(J)=TCCOLI(J)+TCCOLI(JJ)                                    SFQU283
      CCOLI(J)=TCCOLI(J)/IKOUNT(J)                                      SFQU428
```

Several arrays in SFQUAL hold a value for subarea JJ first and for inlet J afterwards (SFQU269-284). For the amounts of one time step that is safe, because J is never above JJ and each entry is used before it is overwritten. TCCOLI is different: it is a running total kept from step to step. SFQU227 adds each step's concentration to the subarea's entry. SFQU283 then adds the subarea's whole running total to the inlet's entry, at every step, and the inlet's entry is also the entry of one of the subareas.

Theorem `tc_inlet_closed`: for an inlet whose two subareas are cards 1 and 2, with concentrations c1 and c2 at each step, TCCOLI(1) after n steps is n c1 + n(n+1)/2 c2. The sum of the two over n steps would be n (c1 + c2). SFQU428 divides by IKOUNT, which SFQU186 steps once for each subarea at each step, 2n here.

Check B4, on the engine: the 30 acres of finding 86 as one subarea and as two. The coliforms on the tape are the same at every step. The summary prints an average concentration of 3.69e+04 MPN/100 ml for one subarea and 2.7e+05 for two, 7.3 times as much; stopped after 18 steps the ratio is 2.9. A port of the six cards above, fed with the tape's flows and coliforms, gives the four printed values to their three figures.

![Volume IV program listing, PDF page 39: cards SFQU261 to SFQU287.](evidence/SFQU261-287_volume_IV_listing_page39.png)

*Volume IV program listing, PDF page 39: cards SFQU261 to SFQU287.*

### 89. Runoff quality: zero dry days divides zero by zero, and a land use outside 1 to 5 takes the card before it

```fortran
      IF(DRYDAY.GE.1) GO TO 19                                          SFQU 65
      POOCB=SQRT(DRYDAY)*POOCB                                          SFQU 66
      IF(KLAND(K).EQ.1) DD   =0.7*GUTTER(K)                             SFQU 78
      IF(KLAND(K).EQ.5) DD   =1.5*GUTTER(K)                             SFQU 82
   16 TOTDD(K)=DRYDAY*DD                                                SFQU 84
      IF(KLAND(K).EQ.5) SFBOD   =5.0*TOTDD(K)/1000.                     SFQU101
      PO(K)=SFBOD                                                       SFQU104
      POPSS(JJ)=ASUB(JJ)*(A*E+B*E**D)*C(JJ)*REMDD(JJ)/TOTDD(JJ)         SFQU215
```

- Zero dry days. SFQU 65-66 provide for less than one dry day. With DRYDAY = 0 the dust and dirt TOTDD is zero (SFQU 84), and SFQU215 divides the remaining dust, zero, by it. Check B5, on the engine: solids, BOD and coliforms on the tape are not numbers on 35 of 36 steps, every step with runoff, and the summary prints asterisks. That is IEEE arithmetic; what the 360 did with a zero divisor is not known.
- A land use outside 1 to 5. DD and SFBOD are set by five IF cards each and by nothing else, so a card with another land use keeps the values of the card before it. Check B6, on the engine: cards with gutter lengths 600, 200 and 200 ft and land uses 3, 7 and 3 are given 173.25, 173.25 and 57.75 lb of dust and dirt. There is no message. For coliforms SFQU224 treats every land use of 4 or more alike.

### 90. Runoff quality: BOD and catch basins give no more than they held (properties, and one thing to know)

```fortran
      ERT=EXP(-4.6*RUNOFF*T)                                            SFQU204
      P=PO(JJ)*ERT                                                      SFQU205
      POP(JJ)=PO(JJ)-P                                                  SFQU209
C     POPSS(JJ)=AVAIL*REMDD(JJ)*(1.0-ERT)                               SFQU214
      POPSS(JJ)=ASUB(JJ)*(A*E+B*E**D)*C(JJ)*REMDD(JJ)/TOTDD(JJ)         SFQU215
      DRAIN=(RUNOFF*ASUB(JJ) *TSEC*7.48)/CBNUM                          SFQU234
      CBLBS(NEW,JJ)=CBCENT*POCB                                         SFQU239
      IF(KTSTEP.GT.1) CBINC(JJ)=CBLBS(NEW,JJ)-CBLBS(NOLD,JJ)            SFQU241
      PO(JJ)=P                                                          SFQU263
```

- Theorems `bod_storm_balance`, `bod_storm_le`: the soluble BOD washed off and the BOD left add up to what was on the surface, and the washoff of a storm is never more than that. SFQU228-229 add 5 percent of the solids on top, which is a separate source.
- Theorems `cb_increments_sum`, `cb_last_le`: the catch-basin increments of SFQU240-241 add up to the last CBLBS, which is never more than the BOD the basins held. Theorem `drain_area_free`: the gallons to each catch basin (SFQU232-234) do not depend on the area of the subarea.
- Check B7 read the printed totals of six engine runs: catch basins, solids and soluble BOD each stayed within what was held.
- To know: SFQU215 multiplies by REMDD/TOTDD, the fraction of the dust and dirt still there. Theorem `wash_first_step_dust_free`: while nothing has been washed off, the pounds washed off do not depend on the pounds of dust and dirt; they are area times a function of the runoff. Check B7: with 3 and with 6 dry days, twice the dust, the first wet step washes off 0.0017 lb/min in both runs, and the storm totals are 121.5 and 172.1 lb. The card it replaced, SFQU214, still in the deck as a comment, was proportional to REMDD itself.

### 91. Transport: the melt index of INFIL (properties, and three things to know)

```fortran
      NY=((NY2-NY1)*(NX-NX1))/30 + NY1                                  INFI 44
C     DETERMINE BEGINNING OF FREEZING PERIOD(MFREZ)                     INFI 69
      DO 150 I=1,360                                                    INFI 70
      IF(NDXDAY(I).GT.750) GO TO 160                                    INFI 71
  150 CONTINUE                                                          INFI 72
  160 MFREZ=I                                                           INFI 73
      DO 180 I=MLTBE,360                                                INFI 85
      NTOT=NTOT+(750-NDXDAY(I))                                         INFI 86
      IF(NTOT.GE.NAREA1) GO TO 185                                      INFI 87
  180 CONTINUE                                                          INFI 88
C     IF EQUAL AREA NOT REACHED SET MLTEN=360                           INFI 89
  185 MLTEN=I                                                           INFI 90
      XXARG= ((XNDYUD-XMLTBE)/(XMLTEN-XMLTBE))*3.1416                   INFI 96
      SINFIL=RSMAX*SIN(XXARG)                                           INFI 97
```

INFIL estimates the infiltration into the sewers from four sources: a base flow DINFIL, a groundwater figure GINFIL, a rain figure RINFIL and the melt SINFIL. The melt is the only one computed. The user gives twelve monthly degree-day values and the day of the storm, NDYUD, in a year of twelve 30-day months. The cards put the monthly values on the 15th of each month, fill in the days between by integer interpolation, call the days above 750 the freezing period, add up the excess over 750 (NAREA1), and let the melt run from the first day back at or below 750 (MLTBE) until the shortfall below 750 has made up that area (MLTEN). Between the two days the melt is RSMAX times a half sine wave.

- Theorems `interp_start`, `interp_end`, `interp_between_rising`, `interp_between_falling`: the twelve monthly values are kept, and every daily value lies between the two monthly values on either side. Check C2: 2,000 tables, and days 1 to 15 equal days 361 to 375, so the year closes on itself in the table.
- Theorems `first_above_bounds`, `first_above_found`, `mfrez_no_freezing`: MFREZ is a day above 750, or 361 when no day is; with 361 the test at INFI 75 sends every storm day to SINFIL = 0. Theorem `freeze_area_positive`: once the search has stopped on a freezing day, NAREA1 is at least 1.
- Theorems `melt_end_bounds`, `melt_span_positive`, `sinfil_range`: MLTEN is never before MLTBE and never past 361; a storm day that passes the tests at INFI 84 and INFI 91 has MLTBE at or before it and MLTEN after it, so XMLTEN - XMLTBE on INFI 96 is at least 1; SINFIL is between zero and RSMAX. Check C3: 3,000 cases, 416 of them inside a melt period, none outside the range; SINFIL is zero on the first day of the melt and on every day outside it.
- Check C1: a port of the cards in integer arithmetic (`checks/infil_port.py`) and `engine_all/c/INFIL.c`, compiled unchanged, gave the same SINFIL in 3,000 cases, 474 of them with melt; largest relative difference 7.9e-06, which is single precision.
- To know, first: FORTRAN's integer division drops the fraction toward zero (theorem `fdiv30_toward_zero`). On a rising stretch the daily value is the straight line rounded down, on a falling stretch rounded up, so a fall is not the mirror image of a rise. From 0 to 10 in thirty days, day 29 is 9; from 10 to 0, day 1 is still 10. The difference is under one degree-day.
- To know, second: MFREZ = 361, MLTBE = 361 and MLTEN = 361 all come from reading the DO variable after the loop has run out. The C translation leaves 361 there. The FORTRAN standard of 1966 calls the variable undefined at that point; the cards rely on the compiler leaving 361.
- To know, third: the comment at INFI 89 says MLTEN is set to 360 when the equal area is not reached. The card after it stores the DO variable, 361. Check C5: melt from day 269, MLTEN 361, and a storm on day 360 still gets a melt of 3.41 percent of RSMAX. With 360 it would get none.

![Volume IV program listing, PDF page 72: cards INFI 17 to INFI 60.](evidence/INFI17-60_volume_IV_listing_page72.png)

*Volume IV program listing, PDF page 72: cards INFI 17 to INFI 60.*

![Volume IV program listing, PDF page 73: cards INFI 61 to INFI104.](evidence/INFI61-104_volume_IV_listing_page73.png)

*Volume IV program listing, PDF page 73: cards INFI 61 to INFI104.*

### 92. Transport: the melt depends on the month the degree-day card starts with

```fortran
C     STORM OCCURED AFTER FREEZING BEGAN                                INFI 76
      NTOT=0                                                            INFI 77
      DO 170 I=MFREZ,360                                                INFI 78
      IF(NDXDAY(I).LE.750) GO TO 175                                    INFI 79
  170 NTOT=NTOT+(NDXDAY(I)-750)                                         INFI 80
  175 NAREA1=NTOT                                                       INFI 81
      MLTBE=I                                                           INFI 82
```

The searches for the freezing period and for the melt run from day 1 to day 360 of the card's year and stop there. The interpolation closes the year on itself; the searches do not. So the answer depends on which month is in the first column of the degree-day card, and the cards themselves do not name it.

Check C4 entered one climate three ways. The monthly values, January to December, are 1265, 1086, 939, 534, 260, 72, 0, 12, 117, 381, 807, 1166: above 750 from mid November to late March. The storm day is given as the same calendar date in each layout, and RSMAX is 100, so the melt reads as percent.

| First month on the card | MFREZ | Freezing area NAREA1 | MLTBE | MLTEN | What happens |
|---|---|---|---|---|---|
| January | 1 | 29,109 | 89 | 164 | Day 1 is already freezing. November and December are at the far end of the array and are not counted. |
| July | 132 | 43,139 | 269 | 361 | The whole winter is counted. The melt runs into the end of the array: MLTEN is 361. |
| October | 42 | 43,139 | 179 | 274 | The whole winter and the whole melt are inside the array. |

| Storm day | SINFIL, January start | SINFIL, July start | SINFIL, October start |
|---|---|---|---|
| 1 March | 0.0 | 0.0 | 0.0 |
| 1 April | 8.4 | 6.8 | 6.6 |
| 15 April | 62.1 | 52.0 | 50.5 |
| 1 May | 97.4 | 88.8 | 87.1 |
| 15 May | 93.7 | 100.0 | 99.9 |
| 1 June | 51.8 | 85.4 | 88.7 |
| 15 June | 0.0 | 52.0 | 58.8 |
| 1 July | 0.0 | 0.0 | 9.9 |
| 15 July | 0.0 | 0.0 | 0.0 |

The melt begins on the same calendar day in all three. With a January start the freezing area is 67 percent of the full one, the melt is over in mid June, and a storm on 15 June gets no melt where the October layout gives 59 percent of RSMAX. The largest difference between the January and October columns is 58.8; between July and October, 9.9. The numbers are from `engine_all/c/INFIL.c`, compiled unchanged.

For a climate that freezes over the turn of the year, a card that starts in a month after the melt and before the freeze holds both. A card that starts in January holds half a winter.

### 93. Transport: a groundwater figure replaces the other three sources, and the table prints all four

```fortran
      SINFIL=0.0                                                        INFI 19
      IF(GINFIL)10,10,50                                                INFI 20
   40 QINF=RINFIL+SINFIL+DINFIL                                         INFI100
      GO TO 60                                                          INFI101
   50 QINF=GINFIL                                                       INFI102
      WRITE(6,620)DINFIL,GINFIL,SINFIL,RINFIL                           INFI115
  615 FORMAT('0',20X,'TOTAL AREA INFILTRATION(IN GPM) DUE TO:'//,       INFI130
     110X,'BASE FLOW',5X,'GROUND WATER',11X,'MELT    ',5X,'  RAIN'//)   INFI131
```

Theorem `groundwater_replaces`: with GINFIL above zero, the infiltration apportioned to the conduits is GINFIL, whatever the other three are. The melt cards are skipped, so SINFIL is printed as zero. DINFIL and RINFIL are printed as the user gave them, under a heading that says the total is due to the four columns.

Check C6, the compiled C: base flow 50 gpm, groundwater 30, rain 20, a storm day inside the melt. The table printed 50, 30, 0 and 20, and the one conduit received 30.0 gpm. With the groundwater card left at zero, the same deck sent 169.9 gpm. A reader who adds the printed row gets 100 gpm; the conduits got 30.

### 94. Transport's storage element: the cost summary sends outlet type 9 through the pump cards

```fortran
 2000   K = ISTOUT(KSTOR)                                               TSTR149
      GO TO (2100,2200, 906, 906, 906,2600, 906, 906,2900), K           TSTR150
 2600 READ(5,526)  QPUMP(KSTOR),DSTART(KSTOR),DSTOP(KSTOR)              TSTR182

        K = ISTOUT(KSTOR)                                               TSTC 44
      GO TO (8000,8000, 901, 901,4600,4600, 901, 901), K                TSTC 45
C                   FOLLOWING IS TEMPORARY, DOWN TO 8000                TSTC 51
 4600   DTMORE(KSTOR) = STORF(KSTOR)/(QPUMP(KSTOR)*DT)                  TSTC 53
        DTPUMP(KSTOR) = DTON(KSTOR) - 1.0 + DTMORE(KSTOR)               TSTC 54
      WRITE(6,602)  DTMORE(KSTOR),DTPUMP(KSTOR)                         TSTC 55
```

The input routine reads four kinds of outlet for Transport's storage element: types 1 and 2 (gravity), 6 (pumps) and 9 (gravity with a fixed weir and an orifice). Its computed GO TO has nine labels. The cost summary's has eight. With K = 9 the computed GO TO has no label to go to. The C translation passes to the next statement, as IBM's FORTRAN IV did for a value outside the list, and the next statement is 4600, the first of the pump cards. Theorem `tstc_type9_falls_into_pumps`: type 9 has a branch of its own in TSTRDT and takes the branch of type 6 in TSTCST.

QPUMP is read on one card, TSTR182, for type 6. For a type 9 unit the word holds what storage held. Check D3, `engine_all/c/TSTCST.c` compiled unchanged with storage at zero: a type 6 unit with 6,000 cu ft left, pumped at 4 cfs with a 300-second step, prints 5.0 steps to empty and 16.0 steps pumped. A type 9 unit with the same 6,000 cu ft prints the two pump lines with inf and inf; with nothing left in the basin, nan and nan, zero over zero. The cost lines after them are right. Types 1 and 2 print no pump lines.

The same list sends types 3, 4, 7 and 8 to a STOP with the message that the type is not presently modelled. TSTRDT has already stopped the run for those and for type 5, so the STOP cannot be reached. Type 5 has the pump label in TSTCST and the error label in TSTRDT.

![Volume IV program listing, PDF page 111: cards TSTC 31 to TSTC 59.](evidence/TSTC31-59_volume_IV_listing_page111.png)

*Volume IV program listing, PDF page 111: cards TSTC 31 to TSTC 59.*

![Volume IV program listing, PDF page 99: cards TSTR147 to TSTR151.](evidence/TSTR147-151_volume_IV_listing_page99.png)

*Volume IV program listing, PDF page 99: cards TSTR147 to TSTR151.*

### 95. Transport's storage element: a flooded unit ends the cost summary, and the costs themselves are sound

```fortran
      DO 9000  KSTOR=1,NSTOR                                            TSTC 31
      IF (ICOST(KSTOR) .LT.1)  GO TO 9000                               TSTC 32
      WRITE(6,601)  KSTOR                                               TSTC 34
      IF (IFLOOD(KSTOR) .EQ. 1)  GO TO 902                              TSTC 36
        CLAND(KSTOR)  = CPACRE(KSTOR)*APLAN(KSTOR)/43560.0              TSTC 38
        CSTOR(KSTOR)  = CPCUYD(KSTOR)*STORMX(KSTOR)/27.0                TSTC 39
        CTOTAL(KSTOR) = CLAND(KSTOR) + CSTOR(KSTOR) + CPS(KSTOR)        TSTC 40
 9000 CONTINUE                                                          TSTC 79
      GO TO 9999                                                        TSTC 80
  902 WRITE(6,692)                                                      TSTC 90
  692 FORMAT('0', 10X, '***  UNIT FLOODED, SO SUMMARY IS INVALID')      TSTC 91
 9999 RETURN                                                            TSTC 93
```

The message for a flooded unit is outside the loop over units, and after it the routine returns. Theorem `flooded_unit_ends_the_summary`: when a unit that asked for costs is flooded, no later unit gets a summary. Transport allows two storage units. Check D2, the compiled C: with unit 1 flooded the output is the heading for unit 1 and the message, and nothing for unit 2, whose costs were asked for and which did not flood. With unit 2 flooded, unit 1 is printed in full. A flooded unit that did not ask for costs is passed over by TSTC 32 and does no harm.

Theorem `tstc_cost_units`: one acre of land (43,560 sq ft) costs CPACRE and one cubic yard of storage (27 cu ft) costs CPCUYD, and the total adds the pump station. Check D1: 300 units through the compiled C, each printed cost equal to the cards' formula to single precision.

![Volume IV program listing, PDF page 112: cards TSTC 61 to TSTC 94.](evidence/TSTC61-94_volume_IV_listing_page112.png)

*Volume IV program listing, PDF page 112: cards TSTC 61 to TSTC 94.*

### 96. Receiving Water: the compiled SWFLOW gives the stage table printed in the 1971 User's Manual (a property)

Stage 13 ran the example deck of the User's Manual (Volume III, Table 6-3) through a Python port of SWFLOW's hydraulic core and compared it with the stages the manual prints for junctions 2 and 8 (Table 6-4). Stage 30 runs the same deck through `engine_all/c/SWFLOW.c`, the f2c translation, compiled unchanged. INDATA and TIDCF are not compiled: the Python side hands SWFLOW the numbers they make of the cards (`checks/recv_run.py`).

Check F1: over the 52 printed stages the compiled C differs from the manual by at most 0.0047 ft, and from the stage 13 port by at most 0.0053 ft. The C is single precision, the port double. This is the first whole routine of Transport, Storage or Receiving Water in this report to be run as compiled code against a 1971 printed result.

### 97. Receiving Water quality: the ocean can add to the boundary junction and cannot take away

```fortran
      DO 230 KC=1,KCONO                                                 LOOP167
      IC=ICON(KC)                                                       LOOP168
      IF(IFLG-1) 208,210,220                                            LOOP169
  208 DO 209 KCC=1,KCON                                                 LOOP170
      XME(KCC)=1.                                                       LOOP171
  209 XMEO(KCC)=0.                                                      LOOP172
  210 IF(QIN(JGW)) 211,211,215                                          LOOP173
  211 IF(QOU(JGW)) 215,215,221                                          LOOP174
  215 IFLG=1                                                            LOOP175
      IF(IC.EQ.0) GO TO 218                                             LOOP176
      MADD(JGW,IC)=((XRQD/XME(IC)*XMEO(IC)+CSAT(KC))*QIN(JGW))/DELTQ    LOOP177
  218 MADD(JGW,KC)=((XRQD/XME(KC)*XMEO(KC)+CS(KC)  )*QIN(JGW))/DELTQ    LOOP178
      GO TO 230                                                         LOOP179
  220 IF(QOU(JGW)) 215,215,226                                          LOOP180
  221 IFLG=2                                                            LOOP181
  227 XME(KC)=XME(KC)+QOU(JGW)                                          LOOP188
      XMEO(KC)=XMEO(KC)+QOU(JGW)*(C(JGW,KC)-CS(KC))                     LOOP189
  230 CONTINUE                                                          LOOP190
  288 C(J,KC) = C(J,KC)+(MADD(J,KC)/VOL(J))*DELTQ                       LOOP241
```

JGW is the junction where the receiving water meets the ocean. While water leaves there (QOU above zero) the cards add up the outflow in XME and the outflow times the concentration above the ocean's, CS, in XMEO. When water enters (QIN above zero) they give the junction a load: XRQD times the mean of that excess, plus CS, times QIN. The load goes into the concentration through the source step, LOOP241, like the load of an outfall. Nothing else in LOOPQL happens at the boundary on a flood step: the advection cards (stage 15) take only the channels that flow into a junction, and on the flood the channels at JGW flow out of it.

So on the flood the boundary junction keeps the concentration the ebb left, and the load is added on top. Theorem `ocean_never_lowers`: with a concentration and a QIN that are not negative, a flood step never lowers the junction. Theorem `clean_ocean_changes_nothing`: with CS = 0 and XRQD = 0 it leaves the junction exactly as it was, whatever came in. The water that comes in has, in effect, the concentration of the junction it enters.

Check G2, `engine_all/c/LOOPQL.c` compiled unchanged: four junctions in a line, 10 mg/l of a conservative substance everywhere, a tide that brings in 40 percent of the estuary's volume on each flood, CS = 0, XRQD = 0. After ten tides every junction holds 10.000000 mg/l. With XRQD = 1 the boundary junction ends at 10.0170 mg/l, above where it started. In 250 quality steps and four other settings no flood step lowered the boundary junction.

Check G6 took the records the compiled SWFLOW writes for the manual's deck and gave them to the compiled LOOPQL: eighteen junctions, the manual's tide and rain, 2,620 cfs of inflow at five junctions. With 10 mg/l everywhere, CS = 0 and XRQD = 0, every junction is at 10 mg/l after the two days. The inflow junctions hold their concentration too: in this scheme a junction's own concentration stands for the concentration of whatever enters it, and that has to be set on the junction cards.

![Volume IV program listing, PDF page 215: cards LOOP169 to LOOP183.](evidence/LOOP169-183_volume_IV_listing_page215.png)

*Volume IV program listing, PDF page 215: cards LOOP169 to LOOP183.*

![Volume IV program listing, PDF page 216: cards LOOP184 to LOOP199.](evidence/LOOP184-199_volume_IV_listing_page216.png)

*Volume IV program listing, PDF page 216: cards LOOP184 to LOOP199.*

### 98. Receiving Water quality: the ocean's load is divided by DELTQ, and the source step multiplies by DELTQ

```fortran
      MADD(JTT,KC)=CPP                                                  INQU259
  229 MADD(J,KC)=MADD(J,KC)*QIN(J)                                      INQU309
 2301 MADD(J,KC)=MADD(J,KC)*0.1857                                      INQU349
  218 MADD(JGW,KC)=((XRQD/XME(KC)*XMEO(KC)+CS(KC)  )*QIN(JGW))/DELTQ    LOOP178
  288 C(J,KC) = C(J,KC)+(MADD(J,KC)/VOL(J))*DELTQ                       LOOP241
```

Every other load in MADD is a concentration times a flow: pounds a day times 0.1857 is mg/l times cfs, and the oxygen of an inflow is its mg/l times QIN (INQU309). The source step divides by the volume and multiplies by DELTQ, the length of the quality step in seconds. QIN at the boundary is a flow too: SWFLOW writes the average of QIN(JGW) over the hydraulic steps (SWFL499, 547). The ocean's load is that concentration times that flow, divided by DELTQ.

Theorem `ocean_step_free_of_deltq`: a flood step raises the boundary junction by the concentration times QIN over VOL. DELTQ has gone. Theorem `halving_the_step_doubles_it`: two quality steps of half the length, with the same flow and concentration, add twice what one step adds.

| Quality step, s | Flood steps | Water in, percent of the junction | Rise at the boundary junction, mg/l |
|---|---|---|---|
| 3600 | 6 | 78 | 0.00101 |
| 1800 | 12 | 79 | 0.00202 |
| 900 | 25 | 80 | 0.00405 |

Check G3, the compiled C: the same flood into the same estuary, everything at 5 mg/l, an ocean at CS = 5 mg/l, XRQD = 0, run with three quality steps. The water that comes in is the same each time, about three quarters of the junction's volume. What it adds to the junction doubles each time the step is halved. A worked example in the Lean file: 5,000 cfs for an hour at 4 mg/l into 50,000,000 cu ft is 18,000,000 cu ft of water, 36 percent of the junction, and the junction rises by 0.0004 mg/l.

Findings 97 and 98 together: the exchange with the ocean, as coded, is close to none. XRQD and CS move the answer in the fourth decimal place.

### 99. Receiving Water quality: through the ebb the boundary junction keeps receiving the load of the last flood step

The ebb branch, labels 221 to 227, stores into XME and XMEO and nothing else. MADD(JGW,KC) keeps what the last flood step put there, and the source step adds it at every quality step of the ebb, with no water coming in. Theorem `ebb_keeps_load`: on a step with outflow and no inflow the load is what it was.

Check G4, the compiled C, XRQD = 1, CS = 5 mg/l, ten tides: the load printed after each step is 5.814 (mg/l)(cfs) on the last flood step and the same on the 13 ebb steps after it. A copy of `LOOPQL.c` with the load set to zero on the ebb, made to measure this, leaves the boundary junction at 10.01389 mg/l where the stock file leaves 10.01724. The effect is small because of finding 98.

### 100. Receiving Water quality: the mean of the ebb (properties, and two things to know)

- Theorem `ebb_run_bounds`: over any run of ebb steps with concentrations between CS and CS + hi, XME is 1 or more, XMEO is not negative, and XMEO is at most hi times the outflow added up. Theorem `flood_conc_bounds`: with XRQD between 0 and 1 the flood concentration lies between CS and CS + hi.
- To know, first: XME starts at 1, not 0, so the division on LOOP178 cannot be by zero. The 1 counts as one cfs of outflow at the ocean's concentration. Three ebb steps of 100, 300 and 200 cfs give XME = 601.
- To know, second: the mean is of the last unbroken run of ebb steps. A step with neither inflow nor outflow in the middle of an ebb goes to label 215, and the next ebb step starts the sums again at label 221. Theorem `slack_forgets_the_ebb`. Check G5, the compiled C: with one still step put in the middle of an ebb, the flood that follows is given 7.1934 mg/l, the mean of the steps after the still one; the mean of the whole ebb is 5.9932.
- Check G1: a port of the quality cycle and the compiled `LOOPQL.c` gave the same concentrations in 120 cases and 6,000 quality steps, a third of them with a decaying substance and its oxygen; largest relative difference 8.3e-07.

### 101. Receiving Water: with a weir at the boundary the half step takes the weir flow off twice

```fortran
      SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL370
      IF (J.EQ.JGW.AND.ISWCH(1).NE.1) GO TO 650                         SWFL370T
  650 CONTINUE
      DELHH=0.
      DO 655 ICT=1,3
      DELHH=DELT2/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)
  655 CONTINUE
      HT(J)=H(J)+DELHH

      DVOL=(HN(JGW)-H(JGW))*AS(JGW)                                     SWFL475
      QOU(JGW)=0.                                                       SWFL476
      QIN(JGW)=(DVOL/DELT)+SUMQ                                         SWFL477
      IF (QIN(JGW).GT.0.) GO TO 815                                     SWFL478
      QOU(JGW)=-QIN(JGW)                                                SWFL479
```

When switch 1 is not 1 the boundary junction is not a tide but a pond behind a weir: WEIR1 times the head over WEIR2 to the power WEIR3. The six cards at label 650 carry no sequence numbers in the 1971 listing. At the end of each step SWFL475-479 book the weir flow as QOU(JGW). At the next half step SWFL370 puts QOU(JGW) into SUMQ, and the cards at 650 then take the weir flow off again. The full step (SWFL474A-F) starts from the channels alone and counts it once.

Theorem `half_step_counts_weir_twice`: the half-step level is lower by DELT2 times QOU over AS than with the weir counted once. That level is the one the channels see when their flows for the step are worked out. In a steady flow Q the channel into the pond needs its slope, so the junction above settles lower by about that amount: DELT times Q over twice the pond's area.

| Pond area, sq ft | DELT, s | Weir pond, ft | Junction above, ft | Junction above, weir counted once, ft | Difference, ft | DELT*Q/(2*AS), ft |
|---|---|---|---|---|---|---|
| 20,000,000 | 300 | 2.0801 | 2.0603 | 2.0833 | 0.0230 | 0.0225 |
| 20,000,000 | 150 | 2.0801 | 2.0724 | 2.0833 | 0.0109 | 0.0112 |
| 20,000,000 | 75 | 2.0801 | 2.0781 | 2.0833 | 0.0052 | 0.0056 |
| 2,000,000 | 300 | 2.0883 | 1.8148 | 2.0833 | 0.2685 | 0.2250 |
| 2,000,000 | 150 | 2.0809 | 1.9727 | 2.0833 | 0.1106 | 0.1125 |
| 2,000,000 | 75 | 2.0802 | 2.0314 | 2.0833 | 0.0520 | 0.0563 |

Check F2, `engine_all/c/SWFLOW.c` compiled unchanged: four junctions in a line, 3,000 cfs entering at the far end, a weir of coefficient 1,000, crest at 0 and exponent 1.5 at the boundary, run to a steady state. The weir pond stands at the head that passes 3,000 cfs, 2.080 ft. The junction above it stands below the pond in every run, with the water flowing toward the weir, and its level changes with the time step. The fifth column is a copy of `SWFLOW.c` with one line added so that the half step counts the weir once: the junction above stands 0.0032 ft above the pond for every time step and pond area. The copy is there to measure the effect; it is not offered as the repair.

![Volume IV program listing, PDF page 232: cards SWFL351 to SWFL382, with the weir cards at label 650.](evidence/SWFL351-382_volume_IV_listing_page232.png)

*Volume IV program listing, PDF page 232: cards SWFL351 to SWFL382, with the weir cards at label 650.*

![Volume IV program listing, PDF page 234: cards SWFL461 to SWFL491.](evidence/SWFL461-491_volume_IV_listing_page234.png)

*Volume IV program listing, PDF page 234: cards SWFL461 to SWFL491.*

### 102. Receiving Water: the weir cards have no branch for water below the crest, and three passes

- The head H(JGW) - WEIR2 + DELHH/2 goes to the power WEIR3 whatever its sign. Check F3, the compiled C: crest at 2 ft, water at 0 ft. The power of a negative number is not a number; the stage at the boundary is not a number from the first step; the dry-channel test at SWFL423 does not pass for a value that is not a number, so the channel at the boundary is given no flow; and the run goes to its end with no message. The 3,000 cfs has nowhere to go and stands 9.00 ft deep behind the boundary after two days. With the crest at the starting water level the run is in order.
- Theorem `weir_booked_outflow`: the outflow SWFL477 books is the weir formula at the level the last pass started from, not at the level it stores. Theorem `weir_fixed_point`: if the passes have settled, the change of level times the area is the time step times the net inflow with the weir at the middle of the change. There are three passes and no test that they have settled.
- The boundary junction's full step takes no rain and no evaporation: SWFL487 is for the other junctions. With a tide that does not matter, since the stage is given. With a weir the rain on the pond is in the half step and not in the full step.

### 103. Receiving Water: the first storm step takes the first tape flow for all the time since midnight

```fortran
      READ (N21)      NSTEPS,MJSW,NQUAL,TDELT,TZERO,TAREA               SWFL128X
      TTP=0.                                                            SWFL144
      TIME=TZERO                                                        SWFL154
  418 QIN(J)=QINST(J)*DELT                                              SWFL257
  420 IF(TIME-TT(I2)) 435,425,425                                       SWFL258
  440 QIN(J)=(QIN(J)+QT(L,I1)*(TIME-TTP))/DELT                          SWFL280
      TTP=TIME                                                          SWFL281

      TIME=TZERO                                                        LOOP 80
      TTP=TIME                                                          LOOP 81
```

Storm hydrographs come to the Receiving Water Block on the tape an earlier block wrote. Its header carries TZERO, the clock time at which the storm starts, in seconds: Runoff writes 3600 times the hour plus 60 times the minute (RHYD 26). SWFLOW sets its storm clock TIME to TZERO and averages the tape flow over each step from TTP, the end of the step before, to TIME. TTP starts at zero. LOOPQL reads the same tape for the loads and starts TTP at TIME.

Theorem `tape_first_step`: on the first storm step the tape flow is multiplied by 1 + TZERO/DELT. Theorem `tape_first_step_volume`: the water added beyond a start at TZERO is the first tape flow times TZERO. Theorem `tape_regular_step`: on every later step the inflow is the steady inflow plus the tape flow.

Check F4, the compiled C: a tape that starts at 13:00 (TZERO = 46,800 s), a first flow of 5 cfs, DELT = 300 s, a steady inflow of 10 cfs. The first storm step is given 795 cfs. The same tape with TZERO = 0 gives 15. Every later step is the same in the two runs. The first step adds 234,000 cu ft; the tape holds 415,200 cu ft to its last record.

![Volume IV program listing, PDF page 228: cards SWFL119 to SWFL152.](evidence/SWFL119-152_volume_IV_listing_page228.png)

*Volume IV program listing, PDF page 228: cards SWFL119 to SWFL152.*

### 104. Receiving Water: the last tape flow goes on to 1,000,000 seconds, and there the program goes round without end

```fortran
  420 IF(TIME-TT(I2)) 435,425,425                                       SWFL258
  425 DO 430 L=1,MJSW                                                   SWFL259
      J=ISW(L)                                                          SWFL260
  430 QIN(J)=QIN(J)+QT(L,I1)*(TT(I2)-TTP)                               SWFL261
      TTP=TT(I2)                                                        SWFL262
      ITEMP=I2                                                          SWFL263
      I2=I1                                                             SWFL264
      I1=ITEMP                                                          SWFL265
      IF(NINREC-NSTEPS) 431,432,432                                     SWFL266
  432 TT(I2)=1000000.                                                   SWFL274
      DO 433 L=1,MJSW                                                   SWFL275
  433 QT(L,I2)=0.                                                       SWFL276
      GO TO 420                                                         SWFL277

 2030 TT(I2)=TT(I1)+TT(I1)-TT(I2)                                       LOOP124
```

The cards hold two tape records: the current one, whose flow is in use, and the next. When the tape has no more records they make up a next record of zero flow at 1,000,000 seconds.

- Each tape flow is in use from its own time to the time of the next record, and the first from time zero. Check F5, the compiled C, records every 600 s and DELT = 300 s: each tape flow is given to the two steps after its record time, and the first to four.
- Theorem `tape_end_holds_last`: after the last record is taken in, its flow is the current flow and the next time is 1,000,000 s. Check F5: the last record of the test tape is 6 cfs, and 6 cfs is still entering 25 hours later. The 25-hour run took in 922,200 cu ft of storm water; the tape holds 415,200 to its last record. LOOPQL puts its made-up record one tape interval after the last (LOOP124, theorem `loop_tape_end_advances`), so the loads stop where the flow goes on.
- Theorem `tape_end_loop`: once TIME is 1,000,000 or more, every pass through SWFL259-277 leaves the next tape time at 1,000,000, so the test at SWFL258 sends the program round again. No number of passes reaches label 435. Check F6, the compiled C: a 14-day run of 25-hour days with a tape wrote 302 records for the quality program, 277 hours of storm time, and then did not come back; the harness stopped it after eight seconds. The same deck for 12 days ends, and so does the 14-day deck without a tape. 1,000,000 seconds is 11.6 days.

![Volume IV program listing, PDF page 230: cards SWFL237 to SWFL282.](evidence/SWFL237-282_volume_IV_listing_page230.png)

*Volume IV program listing, PDF page 230: cards SWFL237 to SWFL282.*

### 105. Receiving Water: hydrographs from cards, and the wind (properties, and four things to know)

```fortran
      IF(TIME.LE.TE) GO TO 480                                          SWFL288
      TEO=TE                                                            SWFL289
      READ (N5,104) TE,(QE(JJ,2),JJ=1,NJSW)                             SWFL295
      SLOPE=(QE(L,2)-QE(L,1))/(TE-TEO)                                  SWFL306
  500 QIN(J)=QINST(J)+QE(L,1)+SLOPE*(TIME-TEO)                          SWFL307

      FWIND(N)=-WIND**2*COS(WDIR/57.-ATAN2((X(NH)-X(NL)),(Y(NH)-Y(NL))))SWFL172
     1 *8.64E-6                                                         SWFL173
```

- Theorems `card_at_ends`, `card_between`: between two hydrograph cards the inflow is the straight line from one to the other, and a rising hydrograph stays between them.
- To know, first: one card is read a step. Theorem `card_past_the_card`: when TIME is past the later card the line is carried on beyond it. Check F7, the compiled C: cards every 150 s (0, 50, 200, 500, 300, 100, 20, 0 cfs) with DELT = 300 s and a steady 10 cfs. The four steps get 110, 510, 1410, -490 cfs; the cards at those times say 210, 310, 30, 10. With the cards 600 s apart the steps are on the line.
- To know, second: TEO is first stored at SWFL289. On a first step that is not yet past the first card it is used as storage left it; the C has zero there.
- Theorems `wind_head_on_negative`, `wind_reverses`, `wind_cross_is_zero`: a wind from the bearing of a channel's higher-numbered end pushes toward the lower-numbered end, the opposite wind pushes the other way, and a cosine of zero gives no force. Check F8: the compiled C gives the formula for three channels and five directions.
- To know, third: WDIR/57. is not degrees to radians (theorem `wdir_57`: 360 degrees comes out 0.033 past the full circle). A channel running north gets 0.8 percent of the full force, with the opposite sign, from a wind at 90 degrees and 2.4 percent from one at 270 degrees; a channel running east gets 3.3 percent from a wind at 360 degrees.
- To know, fourth: the bearing comes from the X and Y of the junction cards. Without them every channel gets the full force along its own numbering, whichever way it runs (check F8).

![Volume IV program listing, PDF page 229: cards SWFL170 to SWFL177.](evidence/SWFL170-177_volume_IV_listing_page229.png)

*Volume IV program listing, PDF page 229: cards SWFL170 to SWFL177.*

### 106. Storage: the cost summary adds up, and equipment is amortised where land carries interest (properties)

```fortran
        CRC = (1.0 + 0.01*RATEPC)**NYRS                                 TRCO 49
        CRF = 0.01*RATEPC*CRC/(CRC - 1.0)                               TRCO 50
        ANNCST(1) = CAPCST(1)*CRF                                       TRCO153
        ALACST(1) = CLACST(1)*0.01*RATEPC                               TRCO154
        CAPTOT = CPCSTT + CLCSTT                                        TRCO404
        ANNTOT = ANCSTT + ALCSTT + BSICMT                               TRCO405
        STMTOT = C2CSTT + CHCSTT + OTCSTT                               TRCO406
```

TRCOST prices each of the seven treatment levels: installed equipment, land, the yearly charge on each, a yearly minimum for maintenance, and the chlorine, chemicals and other costs of the storm. It is the last thing the Storage Block does (STOR149).

- Theorem `crf_above_rate`: the capital recovery factor is above the interest rate. Equipment is charged the factor and land the rate alone, so land is never paid off. Theorem `crf_one_year`: over one year the factor is one plus the rate. Check H2, the compiled C: the factor printed for the defaults of 7 percent and 25 years is 0.0858, and for 10 percent over 10 years 0.1627; every level's yearly charges are those multiples of its capital costs; the subtotals and the three totals add up, and the cost per tributary acre times the acres is the total (theorem `per_acre_times_acres`).
- Check H1: a port of the routine (`checks/trcost_port.py`) and `engine_all/c/TRCOST.c`, compiled unchanged, gave the same figures for 400 plants drawn over all the treatment codes; largest relative difference 1.1e-06, which is single precision.
- Theorem `pump_curve_meets_at_100`: the two upper pieces of the pumping station's cost curve meet at 100 mgd. Check H3: across 20 mgd the curve steps by 0.4 percent and across 100 mgd by 0.02 percent.

![Volume IV program listing, PDF page 191: cards TRCO 61 to TRCO120.](evidence/TRCO61-120_volume_IV_listing_page191.png)

*Volume IV program listing, PDF page 191: cards TRCO 61 to TRCO120.*

### 107. Storage: a level code off its list is bypassed by the plant and priced by the cost summary

```fortran
        K = ITREAT(1) - 10                                              TREA374
      GO TO (1100,1200), K                                              TREA379
C                   11)  FOR NO BAR RACKS                               TREA381
 1100 CALL BYPASS                                                       TREA383

 1000   K = ITREAT(1) - 10                                              TRCO133
        L = 1                                                           TRCO134
      GO TO (2000,1200), K                                              TRCO135
C                   12)  FOR BAR RACKS                                  TRCO137
 1200 IF (SCRCAP .LT. 120.0)  SCRCAP = 120.0                            TRCO139

 9000 WRITE(6,690)  L, ITREAT(L)                                        TRCO454
  690 FORMAT('0*** ITREAT(', I1, ') = ', I2,                            TRCO455
     *       ' IS OF A TYPE NOT PRESENTLY MODELED.  EXECUTION STOPPED') TRCO456
```

Each level has a two-digit code: the level number and then 1 for none, 2 and up for a kind of equipment. TREAT and TRCOST both branch on the second digit with a computed GO TO. When the digit is off the list the program goes on to the statement after the GO TO. In TREAT that statement is the bypass, at all seven levels. In TRCOST it is the first kind of equipment, at all seven levels. TRTDAT, which reads the codes (TRTD 35), does not test them; its own computed GO TO falls to the line that prints the level as not included (TRTD252-257).

Theorem `listed_codes_agree`: for the two codes of level 1 the two routines do the same thing. Theorem `unlisted_code_bypassed_and_costed`: for any other code TREAT bypasses the level and TRCOST prices its equipment. The message at label 9000, written for a type that is not modelled, has no GO TO leading to it in the Fortran or in the C.

Check H5, the compiled C, a 50-mgd plant: with the seven bypass codes (11, 21, 31, 41, 51, 61, 71) the summary totals 0 dollars. With the seven codes left blank it prices bar racks, two pumping stations, flotation, microstrainers, effluent screens and a contact tank, 6,905,008 dollars of equipment and land, for a plant that TREAT ran as seven bypasses. The codes 13, 20, 36, 44, 53, 60 and 79 give the same figures.

![Volume IV program listing, PDF page 192: cards TRCO121 to TRCO180.](evidence/TRCO121-180_volume_IV_listing_page192.png)

*Volume IV program listing, PDF page 192: cards TRCO121 to TRCO180.*

### 108. Storage: the head of a pumping station adds cents to its cost, and the power charge of a storm is for one hour

```fortran
 2200   CAPCST(2) = 25000.0*(QMGD**0.58)*SITEF*ENR(KENR)/1314.0         TRCO169
        H = HEAD1                                                       TRCO174
      IF (H .LT. 10.0)  H = 10.0                                        TRCO175
        CAPCST(2) = CAPCST(2) + (H-10.0)*(0.0017 +                      TRCO176
     *              (ALOG10(QMGD)-0.778)*0.00095/1.824)                 TRCO177
        OTHCST(2) = 15.00 + UCPOWR*62.4*QDESYN*H/(550.0*1.341*0.7)      TRCO185
```

The cost of a station is a power of its capacity, some hundreds of thousands of dollars. TRCO176-177 then add a term for the head over 10 ft: the feet times a number near 0.002. Theorem `head_factor_small`: for capacities from 5 to 500 mgd that number is between 0.0016 and 0.0028, so each foot of head adds under three tenths of a cent. Check H3, the compiled C: a 50-mgd station against 10 ft is priced at 402,278 dollars and against 200 ft at 41 cents more. The outlet station has the same cards (TRCO348-351). The size of the number suggests a fraction of the cost for each foot; as printed it is added in dollars.

To know about TRCO185: the power charge is the unit cost in dollars a kilowatt-hour times the kilowatts at the design flow and the given head (theorem `pump_power_one_hour`). No time multiplies it. The heading over the column is storm event costs. Check H3, a 50-mgd plant: 16.87 dollars a storm for an inlet station against 10 ft and 47.72 for an outlet station against 200 ft (1,636 kW), the same when a hundred times the water is treated.

### 109. Storage: a 25-mgd microstrainer plant is priced below a 20-mgd one

```fortran
 4200   CAPCST(4) = 20000.0                                             TRCO274
      IF (QMGD .LT. 25.0)  CAPCST(4) = 30000.0                          TRCO275
        CAPCST(4) = CAPCST(4)*QMGD*SITEF*ENR(KENR)/1314.0               TRCO276
```

The price is 30,000 dollars a mgd below 25 mgd and 20,000 from 25 mgd up. Theorem `ms_cost_drops_at_25`: a plant of 25 mgd or more is priced below any smaller plant of more than two thirds its size. The design flow of a plant with microstrainers is always one of nineteen module sizes (TRTD155-173), and 20, 25 and 30 mgd are three of them (theorem `ms_modules`).

| Module size, mgd | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 50 |
|---|---|---|---|---|---|---|---|---|
| Installed cost, dollars | 216,895 | 433,790 | 650,685 | 867,580 | 722,983 | 867,580 | 1,012,177 | 1,445,966 |

Check H4, the compiled C, 1975 index: a design flow just over 20 mgd is moved up to the 25-mgd module and priced 144,597 dollars below the 20-mgd plant. The check ran every kind of equipment over the nineteen sizes; this is the one place where the price falls as the size rises. The flotation curve also steps down, by 10 percent just above 100 mgd, but 100 mgd is a module size and the step lies between modules.

![Volume IV program listing, PDF page 194: cards TRCO241 to TRCO300.](evidence/TRCO241-300_volume_IV_listing_page194.png)

*Volume IV program listing, PDF page 194: cards TRCO241 to TRCO300.*

### 110. Storage: the scrapers are added when fine screens come first, and the comment says when they do not

```fortran
C                   ADD FOR MECH. SCRAPERS IF NOT PRECEEDED BY FINE SCRETRCO204
      IF (ITREAT(3) .EQ. 33)  CAPCST(3) = CAPCST(3) + 500.0*QMGD        TRCO205
C                   ADD FOR CHLORINATOR (GAS FEED ASS'D) IF CHLORINE ADDTRCO206
      IF (ICL2 .GT. 0)  CAPCST(3) = CAPCST(3) + 500.0*QMGD              TRCO207
C                   ADD FOR DOSING EQUIP IF POLYMERS ADDED              TRCO208
C??   IF (ICHEM .GT. ))                                                 TRCO209
```

At level 3, code 32 is dissolved air flotation and code 33 is fine screens followed by flotation. The comment adds mechanical scrapers when the flotation is not preceded by fine screens. The card adds them for code 33. Theorem `scrapers_added_with_screens`. Check H6, the compiled C, 50 mgd: code 33 is priced 25,000 dollars above codes 32 and 34 together, which is 500 dollars a mgd. Which of the two the authors meant is not known from this work.

The next comment announces a cost for dosing equipment when polymers are added. The card under it is a comment with two question marks and an unfinished test. Nothing is added.

![Volume IV program listing, PDF page 193: cards TRCO181 to TRCO240.](evidence/TRCO181-240_volume_IV_listing_page193.png)

*Volume IV program listing, PDF page 193: cards TRCO181 to TRCO240.*

### 111. Storage: the alum of the high-rate filters is counted and never charged

```fortran
C                  DOSE POLYMERS AT 4 MG/L AND ALUM AT 150 MG/L         HIGH125
        CHEMUH = QQIN(4)*0.646*8.35*4.0*DT/1440.0                       HIGH126
        ALUMUH = QQIN(4)*0.646*8.35*150.0*DT/1440.0                     HIGH127
        CHEMUT(4) = CHEMUT(4) + CHEMUH                                  HIGH128
        ALUMUT    = ALUMUT    + ALUMUH                                  HIGH129

      READ(5,504)  UCLAND,UCPOWR,UCCL2,UCPOLY,UCALUM                    TRCO 67
      IF (UCALUM .EQ. 0.0)  UCALUM =     0.03                           TRCO 87
        CHCOST(4) = CHEMUT(4)*UCPOLY                                    TRCO300
```

HIGHRF adds up the polymer and the alum it doses. TRCOST reads a price for each, gives each a default, prints both, and charges the polymer. The alum total ALUMUT is in COMMON and no statement of TRCOST uses it; UCALUM is named on three cards, the READ, the default and the WRITE. Theorem `alum_not_charged`.

Check H7, the compiled C: a plant with high-rate filters, run once with alum at 0.03 dollars a pound and 50,000 lb used and once with 3.00 dollars a pound and 5,000,000 lb. Every printed figure is the same; the chemical cost is 1,875 dollars both times. Theorem `alum_nine_tenths`: at the two doses and the default prices the alum left out would cost nine tenths of the polymer charged.

### 112. Storage: three things to know about the cost index and the totals

```fortran
      READ(5,502)  (IENR(I), I=1,11)                                    TRCO 52
        CLACST(1) = ALAND(1)*UCLAND*ENR(KENR)/ENR(1)                    TRCO152
        OTHCST(1) = 20.0 + 0.07*WTRMT1*ENR(KENR)/250.0                  TRCO158
C                     BASED ON WORCESTER, 1940  (ENR = 250)             TRCO159
        OTHCST(5) = 15.0 + 0.30*WTRMT5*1000.0/250.0                     TRCO331
C                     BASED ON WORCESTER, 1940  (ENR = 250)             TRCO332
        CAPTOT = CAPTOT/TRIBA                                           TRCO439
```

- The interest rate, the period, the site factor and the five unit prices have defaults for a blank field. The eleven index values for 1970 to 1980 have none. Check H8, the compiled C, with the index cards blank: the equipment is priced at 0 dollars, the land costs divide zero by zero and are printed as not a number, and so is the capital total. There is no message.
- Both screenings costs are based on Worcester in 1940, when the index was 250. Level 1 brings its cost to the year of the model with ENR(KENR)/250. Level 5 has 1000.0 where level 1 has the index. Check H8: the level 1 cost is 38,800 dollars for 1970 and 67,220 for 1980; the level 5 cost is 24,015 in both.
- The totals are divided by the tributary area with no test. Check H9: with TRIBA zero the three costs per acre are infinite in the compiled C. A year of the model before 1970 or after 1980 stops the run with a message, as the cards say.

### 113. Storage element in Transport: the pumped cards of TSTORG run as compiled code, and findings 56 and 57 stand

Stage 21 read the pumped-outlet cards of TSTORG and ported them in exact rational arithmetic; it had no compiled run. Stage 31 compiles `engine_all/c/TSTORG.c` unchanged, with `TINTRP.c`, `TPLUGS.c` and `TSROUT.c` unchanged beside it, and calls it once a time step as TRANS does (`checks/tstorg_c`).

- Check J1: the basin of finding 56 (20,000 sq ft, 12 ft deep, QPUMP = 10 cfs, DSTART = 6 ft, DSTOP = 2 ft, two bursts of inflow, 92 steps). The compiled C has the same storage and the same pump state as the port at every step, and prints the same two lines, NEW DSTART = 2.658 ft at step 3 and 2.254 ft at step 35. DSTART ends the run as 2.254 ft where the card gave 6. Finding 56 is now seen on compiled code.
- Check J2: 600 random hydrographs over six starting volumes, three start levels and four stop levels. The port and the compiled C ended the same way in 600 of them, with the same pump state and the same storage to within a cubic foot at every step: 382 ran to the end, 206 stopped with STOP 901 after the pump drew more than the basin held, and 12 were marked flooded on a negative fraction. Those are the endings stage 21 reported from its port (finding 57 and check U5).

### 114. Pumped outlet, both blocks: the temporary cards divide by zero when the inflow repeats

```fortran
      IF (QINST .GT. QPUMP(KSTOR) .AND. QOUSTL(KSTOR) .EQ. 0.0)         TSTO109
     *  GO TO 2120                                                      TSTO110
 2120   FON    = (QINST-QPUMP(KSTOR))/(QINST-QINSTL(KSTOR))             TSTO112
        DSTART(KSTOR) = DEPTHZ*(1.0-FON) + FON*DEPTHL(KSTOR)            TSTO113
        DTON(KSTOR)   = DTON(KSTOR) + FON                               TSTO114

 2120   FON    = (QINST-QPUMP)/(QINST-QINSTL)                           STRA 95
```

FON is meant as the part of the step after the inflow rose through the pump rate. The test at TSTO109 asks that the inflow is above the pump rate and the pump off. It does not ask that the inflow of the step before was below the pump rate. Stage 21 proved the fraction lies between 0 and 1 on the step of the crossing and left the other steps.

- Theorem `temp_fon_divisor_zero_iff`: the divisor is zero exactly when the inflow is what it was the step before. Theorem `temp_fon_above_one_when_rising`: with the earlier inflow already above the pump rate and the inflow still rising, the fraction is above 1, and the pump is booked for more than the step (15 then 20 cfs against a 10-cfs pump gives 2). Theorems `temp_fon_negative_when_falling` and `new_dstart_above_when_negative`: with the inflow falling the fraction is negative, the new DSTART is above the water, and the pump does not start.
- How the pump comes to be off with the inflow above its rate: the crossing starts the pump at whatever depth the water has (finding 56). If that is below the stop level DSTOP, the next step stops it with a fraction above 1 (finding 57). The Lean example follows a basin standing at 1.5 ft with DSTOP = 2 ft through inflows of 20, 15 and 15 cfs: fraction 1/2 and DSTART 1.575 ft, then a stop fraction of 34/9, then a divisor of zero.
- Check J3, the compiled C, that basin: on step 3 the program prints NEW DSTART as not a number. DTON, the count of steps pumped, becomes infinite; TSTCST prints it as the pumping time (TSTC 54). No depth is greater than a value that is not a number, so the test at TSTO119 fails and the pump stays off, on step 5 as well, where the inflow has fallen to 5 cfs.
- The same basin with 20 cfs and then a steady 15 cfs: the pump runs on 1 step and the unit floods at step 50. Without the temporary cards (the port of stage 21) the pump runs on 41 steps and the basin ends at 9.06 ft, not flooded.
- STRAGE, the Storage Block's routine, has the same division at STRA 95.

### 115. The whole program: the 67 C files, on a runtime written here, print the figures of the 1971 reports (a property)

Every READ, WRITE, REWIND, END FILE and STOP of the C translation is a call to a FORTRAN runtime library, libf2c, which could not be installed in this session. Stages 25 to 31 therefore compiled one routine at a time beside a harness. Stage 32 wrote the runtime itself, `checks/rt/rt.c`, about 500 lines: a FORMAT reader and printer (I, F, E, A, X, T, P, the slash, quoted text, groups, repeat counts and reversion, which is all the 507 FORMAT statements of the program use), the scratch tapes kept in memory, REWIND, END FILE, STOP, and four arithmetic helpers. It holds none of libf2c's code. Check K1: the 67 C files (25,998 lines) match the archive's checksums and the whole program links with `rt.c` and the C library alone.

| Deck | Blocks run | Cards read | Numeric fields | Report lines | How it ended |
|---|---|---|---|---|---|
| Baker Street, San Francisco, 19-20 Dec 1969 (rectangular trunk) | Executive, Runoff, Transport, Graph, Storage twice | 173 of 173 | 1,524 | 2,783 | ENDPROGRAM, MAIN 53 |
| Baker Street, the trunk as an egg | the same blocks | 173 of 173 | 1,524 | 2,783 | ENDPROGRAM, MAIN 53 |
| Baker Street, three treatment options as printed | the same, Storage three times | 174 of 190 | 1,532 | 2,799 | STOP 1000, MAIN 45A |
| Wingohocking, Philadelphia, 3 July 1967 | Executive, Runoff, Transport, Graph | 383 of 383 | 4,194 | 2,472 | ENDPROGRAM, MAIN 53 |
| Wingohocking, 3-4 Aug 1967, with the basin | Executive, Runoff, Transport, Graph, Storage | 399 of 415 | 4,345 | 2,522 | STOP 693, TRTD580 |
| Kingman Lake, Washington, 22 July 1969 | Executive, Runoff, Transport, Graph, Transport, Graph | 643 of 643 | 7,235 | 3,918 | ENDPROGRAM, MAIN 53 |
| Kingman Lake, basin and plant | Executive, Runoff, Transport, Storage | 394 of 410 | 4,249 | 2,231 | STOP 1000, MAIN 45A |
| Kingman Lake, Potomac-Anacostia | Executive, Receiving Water | 139 of 139 | 1,085 | 1,844 | ENDPROGRAM, MAIN 53 |
| Bloody Run, Cincinnati, 12 May 1970 | Executive, Runoff, Transport, Graph | 310 of 310 | 3,093 | 1,855 | ENDPROGRAM, MAIN 53 |
| User's Manual Table 6-3, demonstration estuary | Executive, Receiving Water | 81 of 81 | 607 | 704 | ENDPROGRAM, MAIN 53 |

The decks are the archive's 2026 typings of the decks printed in Volume II and in the User's Manual, made by its `tools/mk_*.py` and copied here unchanged (`engine_all/decks`). Seven run to the last card. Three stop early, each for a reason of its own: findings 118 and 119, and for the August Wingohocking deck a design flow above the largest module (TRTD580).

- Check K2, Baker Street, San Francisco, storm of 19 to 20 December 1969, scored by the archive's `score_baker.py` against Tables 2-7, 2-8, 2-10 and 2-11 of Volume II: 95 of 95 flow and cost figures within 1 per cent, 88 to the printed digit. With the trunk sewer as an egg the count is 93 of 95 and the 6.48 cfs of the table prints as 6.39. The archive's page builder asserts 95 and 88 for its own build, and its deck maker records the 6.39.
- The quality columns of the same tables do not come out: 10 of 53 within 1 per cent. Suspended solids arriving at the plant in the third of the eleven periods print as 697.65 mg/l where the 1971 table has 53,170.29. The archive's page already charts this difference between the October 1971 listing and the August 1971 printout; this run agrees that the listing gives the lower figure.
- Check K3, Wingohocking, Philadelphia, 3 July 1967: 150 of the 153 dry-weather flow, BOD and suspended solids figures that FILTH prints for 51 subareas are those of Table 5-1 of Volume II. The three others differ by 0.01, 0.01 and 0.07.
- Check K4, Cincinnati and Kingman Lake: dry-weather flow 13.94 cfs and a peak of 1,821.2 cfs at step 14 for Bloody Run, with a printed continuity error of 17.76 per cent; for Kingman Lake peaks of 5,091 cfs without the relief sewer, 4,136 with it and 2,007 in it. Each is the figure the archive's build recorded.

Two runtimes written apart, libf2c under the archive's build and `rt.c` here, give the same scores on the same C. So those scores belong to the 67 files and the decks, and not to the library that read the cards. The scoring scripts are the archive's (`engine_all/tools`, unchanged copies); no printout of the archive's build is in the archive, so the two reports were not compared line by line.

### 116. Receiving Water: the whole block prints the stages of the manual's Table 6-4 (a property)

Finding 96 compiled SWFLOW alone, with INDATA and TIDCF done in Python and the printing stubbed. Check K5 runs the manual's Table 6-3 deck through the whole block as compiled: RECEIV, SWFLOW, INDATA, TIDCF, TRIAN, PRTOUT and the rest. The 26 hourly stages of day 2 at junctions 2 and 8 are within 0.0041 ft of Table 6-4 (junction 2 within 0.0024, junction 8 within 0.0041). Hour 0, which finding 96 had to take from the last hour of day 1, is now the program's own line.

### 117. Cards: what a numeric field holds (properties, and three things to know)

```fortran
  400 FORMAT(I5,F10.1,F10.2,I5,F10.1,I5,F10.1)                          MAIN 16
  501 FORMAT(F10.2, 2I10, F10.4)                                        TRCO 42
      READ(N5,102) CNAME                                                MAIN 39
      IF(CNAME(1).NE.PNAME(I,1).OR.CNAME(2).NE.PNAME(I,2)) GO TO 240    MAIN 42
  102 FORMAT(20A4)                                                      MAIN 60
```

A runtime has to decide what the blanks of a numeric field mean. Two rules were in use. libf2c, and FORTRAN 77 by default, skip them. FORTRAN IV, the language of the 1971 cards, took a blank for a zero. `rt.c` has both, and when it reads a field it works out both values and logs every field where they differ.

- Theorem `right_justified_same`: a number punched against the right edge of its field reads the same under both rules. Theorem `all_blank_is_zero`: so does an all-blank field, as zero. Theorem `short_of_the_edge`: a number that stops t columns short of the edge reads ten to the t times as much under the zero rule; theorem `rules_part`: so the rules part exactly there.
- Check K6: the ten decks hold 29,388 numeric fields on 2,869 cards read. The two rules differ on 0 of them, and run under the zero rule all ten reports are the same bytes. The figures of finding 115 therefore do not depend on the blank rule.
- Check K7, one card moved: the amortisation period of Baker Street, 25 years, punched in columns 18 and 19 where the card has it in 19 and 20. Under the skip rule the report is the same bytes. Under the zero rule the program reads 250 years, prints a capital recovery factor of 0.0700 for 0.0858, and the annual cost falls from 178,026 to 151,281 dollars. A deck keypunched for the 1971 program that is run today on a skip-rule runtime, or the other way round, changes in this way wherever a number is not against the right edge.
- Thing to know: MAIN reads a block name with 20A4 into two words and compares those, so eight columns count (the names are WATERSHE, TRANSPOR, RECEIVIN, STORAGE, GRAPH and ENDPROGR, MAIN 6-8). Check K8: Baker Street with WATERSHEX and ENDPROGRZZ on the cards gives the same report.
- Thing to know: the log lists 47 cards with punches no field reads: 29 block names beyond column 8, 9 storm cards beyond column 32, 5 titles beyond column 40, and two cards of the Kingman decks, an Executive card whose last number runs one column past its field and a hydrograph card with three numbers where SWFL147 reads two. None changes a number.
- Thing to know: the junction card of Receiving Water reads the surface area under -6P and the coordinates under -3P (theorems `scale_minus_six`, `scale_minus_three`): the area is punched in millions of square feet, the coordinates in thousands of feet.

![Volume IV program listing, PDF page 9: cards MAIN 36 to MAIN 59.](evidence/MAIN36-59_volume_IV_listing_page9.png)

*Volume IV program listing, PDF page 9: cards MAIN 36 to MAIN 59.*

### 118. Storage: TRCHEK tests a time step of its own, so a plant with high-rate filters is refused in every run

```fortran
      SUBROUTINE TRCHEK                                                 TRCH  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TRCH  2
     *  BDRM(7),BCRM(7),SCRM(7)                                         TRCH 16
      DIMENSION  NOCOMB(15), NOECON(10)                                 TRCH 17
      IF (ITREAT(4) .NE. 43)  GO TO 9999                                TRCH 96
        E = 0.0001                                                      TRCH 99
      IF (ABS(DT-0.5) .LT. E)  GO TO 8500                               TRCH100
      IF (ABS(DT-10.) .LT. E)  GO TO 8500                               TRCH105
      WRITE(6,650)  DT                                                  TRCH106
        NFLAG = 0                                                       TRCH111
 8500   HRFD  = 10.0/DT                                                 TRCH112

      COMMON  /TBLK/DT,NDT,KDT                                          HIGH 17
```

The time step of the Storage Block lives in COMMON /TBLK/. Ten routines carry that card: HIGHRF, PLUGS, SEDIM, SPRINT, SROUTE, STORAG, STRAGE, STRDAT, TREAT, TRTDAT. TRCHEK has the blank COMMON of cards TRCH 2 to 16 and nothing else, so the DT of TRCH100 to 112 is a variable of TRCHEK's own. No card gives it a value.

- Check K9, the Kingman Lake basin and plant, which has high-rate filters at level 4 (code 43), through the whole program as listed: Runoff and Transport run, Storage reads its cards, and TRCHEK prints 'DT =      0.00 MIN. IS AN UNACCEPTABLE VALUE WITH HIGH RATE FILTERS'. The step on the tape is 5 minutes, one of the six the message lists. NFLAG is cleared and the run ends (finding 119).
- Theorem `unset_step_refused`: zero passes none of the six tests. Theorem `accepted_step_range`: what passes lies between 0.4999 and 10.0001 minutes. After the message the cards fall through to TRCH112, HRFD = 10.0/DT, a division by zero.
- In the C translation an unset variable is 0. On an IBM 360 it held whatever was in storage; the test fails the same way unless that happened to lie within 0.0001 of one of six values.
- Check K10, a changed copy of TRCHEK.c in which DT is the DT of /TBLK/: the test passes, and the design summary of the plant prints 53 of the 55 figures of Volume II, Table 4-3 to the digit, all 55 within 1 per cent. Baker Street, which has no filters, gives the same bytes with the changed copy. The Kingman run then stops at STRA286, STOP 902, with the basin over its depth curve; the deck's maker notes that the 1971 run fed the basin a smaller storm from a tape the appendix does not hold.
- What this means for stage 26. Findings 77, 78 and 79 and the alum of finding 111 are about HIGHRF, which was compiled alone with DT and HRFD set by the harness. They stand as statements about those cards. In the program as listed no run reaches them: every deck that asks for the filters is refused first.
- The archive's own `repair.py` lists this card as its repair R3 and its page calls the Kingman storage deck one that needs the repaired cards. This finding reaches the same place from the whole run, and adds the consequence for stage 26.

![Volume IV program listing, PDF page 140: cards TRCH 1 to TRCH 21. The cards TRCH 94 to TRCH115 are shown under finding 78.](evidence/TRCH1-21_volume_IV_listing_page140.png)

*Volume IV program listing, PDF page 140: cards TRCH 1 to TRCH 21. The cards TRCH 94 to TRCH115 are shown under finding 78.*

### 119. Executive: a block that stops early leaves its cards for MAIN (a thing to know)

```fortran
  220 CONTINUE                                                          MAIN 38
      READ(N5,102) CNAME                                                MAIN 39
      WRITE(N6,106) CNAME                                               MAIN 40
      DO 240 I = 1,6                                                    MAIN 41
      IF(CNAME(1).NE.PNAME(I,1).OR.CNAME(2).NE.PNAME(I,2)) GO TO 240    MAIN 42
      GO TO (260,280,300,340,360,380),I                                 MAIN 43
  240 CONTINUE                                                          MAIN 44
      WRITE(N6,110) CNAME                                               MAIN 45T
      STOP 1000                                                         MAIN 45A

      CALL TRCHEK                                                       TRTD111
   30 IF (NFLAG .EQ. 0)  GO TO 9999                                     TRTD113
```

When TRCHEK refuses a plant, TRTDAT returns at once and Storage returns to MAIN with the rest of its data cards unread. MAIN reads the next card as a block name, does not find it among its six, and stops.

- Check K11, Baker Street with the three treatment options of the 1971 deck: options 1 and 2 print as in finding 115. The third has ISTOR = 2 without code 35 at level 3 and is refused at TRCH 58. MAIN then reads the card '2         1         1         1', prints CORRECT CNAME NOT FOUND, and stops at MAIN 45A with 16 cards unread.
- Check K9, the Kingman deck of finding 118, ends the same way, also with 16 cards unread.
- Nothing is lost in these two decks, since Storage is their last block. A deck with a block after the refused one would not reach it: MAIN has no card that passes over data cards to the next block name.

### 120. Storage: finding 107 in a whole run, and where the label of a level comes from

```fortran
        LR  = ITREAT(L) - L*10                                          TRTD 75
    1   J1    = LR + 2                                                  TRTD 79
    5   J5    = LR + 14                                                 TRTD 92
    6   J6    = LR + 16                                                 TRTD 95
        JM(5) = J5                                                      TRTD 93
        J = JM(L)                                                       TRCO420
 8200 WRITE(6,685)  (NAME(I,J), I=1,4), L, CAPCST(L), CLACST(L),        TRCO421
      COMMON  /BLK1/NAME(4,21)                                          TRCO 17
```

Finding 107 said, from TREAT read and TRCOST compiled alone, that a level whose code is off its list is bypassed by the plant and priced as equipment. Stage 32 put such a code on a card of a 1971 deck and ran the whole program. TRTDAT reads the seven codes, TRCHEK tests pairs of codes against two lists of combinations, and no card tests that a code is one of its level's.

| Level 5 code on the Baker Street card | Label printed for level 5 | Installed cost of level 5, dollars | Capital total, dollars | Annual total, dollars |
|---|---|---|---|---|
| 51, as in the 1971 deck | NO EFFL. SCREENS | 0 | 1,698,134 | 178,026 |
| 53, not on the list | NO OUTLET PUMPS | 91,206 | 1,790,633 | 187,311 |
| blank | sixteen characters from outside the table | 91,206 | 1,790,633 | 187,311 |

- Check K12: with 53 the run goes to the last card with no message. The summary of treatment effectiveness is line for line the one with 51 except for the label of level 5, so the plant bypassed the level; the cost summary prices it at 91,206 dollars installed and the capital total rises by 92,499 dollars. With 29 at level 2 the capital total is 1,890,358 dollars.
- The label is found by arithmetic on the code. Theorem `listed_code_in_table`: a listed code takes a label between 3 and 20 of the 21; theorem `listed_levels_apart`: two levels never share one. Theorem `one_past_is_next_level`: the code one past the end of a level's list takes the first label of the next level, which is why 53 prints NO OUTLET PUMPS, the label of code 61. Theorem `blank_code_before_table`: a blank code takes a label number below 1, before the start of NAME; for level 5 it is label -36, and the run printed sixteen characters of whatever storage lies there.
- With 19 at level 1 the design summary says BAR RACKS NOT INCLUDED, the cost summary labels the level SEDIMENTATION (label 11, the label of code 35 at level 3), and its capital cost is too large for the field and prints as asterisks.

![Volume IV program listing, PDF page 131: cards TRTD 74 to TRTD113.](evidence/TRTD74-113_volume_IV_listing_page131.png)

*Volume IV program listing, PDF page 131: cards TRTD 74 to TRTD113.*

### 121. Three blocks in a row: the estuary receives what the cards make of Transport's tape (a property)

No deck in the archive feeds a tape to the Receiving Water Block, so stage 33 built one, after the recipe of the archive's `tools/mk_chain.py`: the three-subarea Runoff test deck of the archive's workbench, a Transport of two manholes, two 4-ft pipes and an outfall manhole with 2,000 gpm of infiltration, and the estuary of the User's Manual, Table 6-3 (`checks/chain_deck.py`; a 2026 construction, not a 1971 deck). Runoff writes unit 8, Transport reads 8 and writes 10, Receiving Water reads 10. The runtime hands back unit 10 and unit 11, the scratch tape on which SWFLOW writes each hour's mean inflow at every junction (SWFL562).

- Check M1: the 128 cards run through the three blocks to ENDPROGRAM. Transport's tape holds 36 records for element 14: 4.46 cfs at 300 s, a peak of 40.4 cfs at 2,400 s, 4.56 cfs at 10,800 s. Receiving Water prints the same header.
- Check M2: on day 1 junction 14 receives its steady 50.0 cfs in every hour; the storm falls on day 2, as finding 25 says. On day 2 the 25 hourly inflows are within 0.005 cfs of a port of cards SWFL254-281 fed with the tape: 69.52, 60.87 and 54.77 cfs in the first three hours.
- Up to the last record time the estuary takes in 126,570 cu ft; the 36 tape flows times 300 s are 126,599. The first tape flow is used for two steps and the last, up to then, for none (finding 104, first bullet).

### 122. Receiving Water: the element numbers on the tape are taken as junction numbers, with no test

```fortran
      READ(N21) (ISW(L),L=1,MJSW)                                       SWFL131
      DO 418 L=1,MJSW                                                   SWFL255
      J=ISW(L)                                                          SWFL256
  418 QIN(J)=QINST(J)*DELT                                              SWFL257
  440 QIN(J)=(QIN(J)+QT(L,I1)*(TIME-TTP))/DELT                          SWFL280
```

The tape lists the Transport elements whose hydrographs it holds. SWFLOW uses each number as the subscript of the junction that receives the hydrograph. So a Transport model is joined to an estuary by numbering its outfall elements as the junctions they feed; the chain deck numbers its outfall 14. No card compares the numbers with the junctions of the estuary.

- Check M8: the estuary has 18 junctions. With the outfall numbered 60, 99 or 150 the three blocks run to the end, the tape carries that number, no message is printed, and junction 14 receives 50.0 cfs in every hour of day 2. The storm water is added to an entry of QIN that belongs to no junction.
- QIN is cleared for 100 entries (SWFL 65-68). What a number above that overwrites was not followed; the run with 150 ended like the others.
- The cards are on the page image under finding 104 (SWFL237 to SWFL282). Whether the User's Manual states the numbering rule was not checked.

### 123. Receiving Water: with a tape the estuary has two clocks, and the hour labels follow the storm

```fortran
      TZERO=TZERO*3600.0                                                SWFL112
      T=TZERO                                                           SWFL118
      READ (N21)      NSTEPS,MJSW,NQUAL,TDELT,TZERO,TAREA               SWFL128X
      TIME=TZERO                                                        SWFL154
      HOUR=TZERO/3600.                                                  SWFL208
      TIME=TIME+DELT                                                    SWFL239
      T=T+DELT                                                          SWFL313
      H(JGW)=A1+A2*SIN(W*T)+A3*SIN(2.*W*T)+A4*SIN(3.*W*T)               SWFL159
```

TZERO is the estuary's initial time, read in hours from its control card and turned into seconds at SWFL112. T, the argument of the tide, is set from it at SWFL118. Then the tape header is read into the same TZERO (SWFL128X): from here on TZERO is the second of the day at which the storm starts, as Runoff wrote it (RHYD 26). TIME, the clock of the tape, the rain and the hydrograph cards, starts from that at SWFL154, and so do the hour labels of the report.

- Theorem `clocks_apart`: the two clocks stay apart by the difference of their starts. Theorem `clocks_agree_iff`: they agree only when the storm starts at the hour on the estuary's card.
- Check M6: the chain with its storm at 02:00 and the estuary's card at 0.00 hours. The report prints INITIAL TIME 0.00 HOURS and labels the hours of every day 2.00 to 27.00. At junction 1, the tide, the 26 stages of day 2 are row for row those of the run with the storm at midnight.
- So the hour printed beside a stage is the storm's hour of the day, while the tide beside it is the tide of the card's clock. A storm at 23:00 meets the same tide as one at midnight. To have the storm meet the tide of its own hour, the estuary's card has to carry the storm's start time.

![Volume IV program listing, PDF page 227: cards SWFL 87 to SWFL117.](evidence/SWFL87-117_volume_IV_listing_page227.png)

*Volume IV program listing, PDF page 227: cards SWFL 87 to SWFL117.*

![Volume IV program listing, PDF page 228: cards SWFL118 to SWFL124. The tape header cards that follow are shown under finding 103.](evidence/SWFL118-124_volume_IV_listing_page228.png)

*Volume IV program listing, PDF page 228: cards SWFL118 to SWFL124. The tape header cards that follow are shown under finding 103.*

### 124. Receiving Water: the rain is timed by the storm clock, and a run that starts after the last rain time takes the whole storm in one step, times DELT

```fortran
  390 IF(KRAIN-INRAIN) 395,410,410                                      SWFL245
  395 IF(TIME-INTIME(KRAIN+1)) 405,400,400                              SWFL246
  400 PREC=PREC+RAIN(KRAIN)*(INTIME(KRAIN+1)-TOLD)/(12.*3600.)          SWFL247
      KRAIN=KRAIN+1                                                     SWFL248
      TOLD=INTIME(KRAIN)                                                SWFL249
      GO TO 390                                                         SWFL250
  405 PREC=(PREC+RAIN(KRAIN)*(TIME-TOLD)/(12.*3600.))/DELT              SWFL251
  410 CONTINUE                                                          SWFL253

      IF(ABS(V(N)).LE.20.0)GO TO 740                                    SWFL449
      NEXIT=1                                                           SWFL453
      IF (NEXIT.EQ.1) STOP 3333                                         PRTO113X
```

The report heads the rain cards RAIN IN INCHES PER HOUR, AND TIME IN MINUTES, MEASURED FROM START OF STORM. SWFL246 compares those times with TIME, which starts at TZERO: the initial time of the card, or with a tape the storm's second of the day (finding 123). The two agree only for a start at midnight. Finding 24 showed that the step which reaches the last rain time leaves by label 410 with PREC undivided. When TIME starts at or beyond the last rain time, that step is the first, and it has every card behind it.

- Theorem `prec_all_at_once`: with the clock at or past the last rain time, one pass leaves PREC as the whole depth of the storm in feet. Theorem `prec_all_at_once_water`: used as feet a second for DELT seconds, the water put on is DELT times the storm. The rain cards of the manual's deck hold 0.89 in.; the Lean example gives PREC = 89/1200 and 22.25 ft of water in the 300 seconds.
- Check M7, the chain: with its storm at 03:00, 03:30 or 03:35 the run goes to the end. At 03:40, 03:45 or 04:00 the rain lands on the first storm step; eleven steps later the program prints V OVER 20 FPS for two channels, with 47 and 44 ft of water in channels 20 ft deep, the page shows flows as large as 424,723 cfs, and the run stops at PRTO113X, STOP 3333. The rain cards end at 225 minutes, and 03:40 plus one step is 225 minutes.
- The manual's deck alone, no tape, with the initial time on its card changed: 3 hours ends, 3.75 hours and 6 hours stop the same way, and 6 hours with the rain cards taken out ends. So this is a property of the estuary's own cards; the tape only brings a start time the user did not punch.
- A start inside the rain record does less: the first storm step takes all the rain up to its time in one lump, and label 405 divides it, so the volume is right (the Lean example for 03:35). The step that reaches the last rain time then adds the slip of finding 24.

### 125. Finding 103 in the whole program: a storm at 23:00 gives its first tape flow 277 times over

```fortran
      TTP=0.                                                            SWFL144
  440 QIN(J)=(QIN(J)+QT(L,I1)*(TIME-TTP))/DELT                          SWFL280
      TTP=TIME                                                          SWFL281
      TIMX=TIME+TZERO                                                   TRAN496T
```

Transport writes the time of each record as seconds of the day (TRAN496T). SWFLOW starts its tape clock TTP at zero, so the first storm step takes the first tape flow for all the time since midnight. Stage 30 found this on SWFLOW compiled alone, with a tape made in the harness (finding 103, theorems `tape_first_step` and `tape_first_step_volume`).

- Check M5, the chain with its storm at 23:00 and no rain cards for the estuary: the tape's first record is at 83,100 s with 4.46 cfs. On the first storm step junction 14 receives 1,235.9 cfs of storm water, 277 times the tape flow; the first hour's mean inflow is 173.19 cfs, against 70.57 in a changed copy of SWFLOW.c whose tape clock starts at the storm's start. A port of the cards gives both figures. Every later hour is the same in the two. The surplus is 369,418 cu ft.
- Baker Street's storm starts at 23:00 (its Runoff card reads `    1  150 2300   5.    1`). That deck has no Receiving Water block; a 1971 job that sent such a storm on to an estuary would have met this.
- The storm itself is larger at 23:00 than from midnight: a peak of 42.6 cfs on the tape against 40.4. That is finding 5, the Horton curve running on the clock, seen two blocks downstream.

### 126. Finding 104 in the whole program: the last tape flow goes on, and a 13-day run does not end

```fortran
      IF(NT.LE.NQSWRT) GO TO 520                                        SWFL238
      TIME=TIME+DELT                                                    SWFL239
  420 IF(TIME-TT(I2)) 435,425,425                                       SWFL258
  432 TT(I2)=1000000.                                                   SWFL274
      DO 433 L=1,MJSW                                                   SWFL275
  433 QT(L,I2)=0.                                                       SWFL276
      GO TO 420                                                         SWFL277
```

- Check M3, a 12-day run of the chain: the tape ends at 10,800 s of day 2 with 4.56 cfs. Junction 14 receives 54.56 cfs, its steady 50 plus that flow, in each of the 272 hours that follow, to the end of day 12: 4,463,420 cu ft the tape does not hold. In a changed copy of SWFLOW.c that stops the flow with the tape every one of those hours is 50.0.
- Here the last flow is the infiltration, which would go on in any case. With Transport stopped after 8 steps the tape ends near the peak, at 40.4 cfs, and 90.4 cfs goes on at junction 14. A tape that stops before the recession is over leaves the estuary with the storm at that rate for the rest of the run.
- Check M4: 13 days of the chain with the tape do not end; the last thing printed is day 12, and the runtime's clock stops the run. 12 days end, and 13 days with no tape on the Executive card end. Theorems `twelve_days_end` and `thirteen_days_do_not`: the storm clock stands still on day 1 (SWFL238), so with days of 25 hours and a storm from midnight it reaches 1,000,000 seconds in day 13 and not before.
- Theorem `later_start_sooner`: the clock starts at the storm's second of the day, so a later storm reaches the limit sooner. Check M4: with the storm at 23:00, 11 days end and 12 do not.

### 127. Finding 76 in the whole program: Storage reads unit 10 and writes unit 11

```fortran
        NSTIN = 10                                                      STOR 36
        NSTOUT = 11                                                     STOR 37
```

- Check M9, Baker Street with the Executive card changed so that Transport writes unit 9 and Storage is given 9 to read: Storage reads unit 10, which nothing has written, and the run ends there, at card 152 of 173, on the runtime's end of file. Unit 9 holds Transport's 153 records, unread.
- The card changed the other way, Storage given 9 to read and 12 to write while Transport writes 10: the report is the report of the deck as typed, but for the two lines that print the card. Unit 11 holds 153 records and unit 12 none.
- Finding 76 was read from the cards in stage 25; this is its first run.

### 128. Transport: ROUTE's give-up exits act on three 1971 decks, and two of them make or lose water

```fortran
   40 C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT 96
      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT 97
      C2 = C2/QFULL(M)/WD                                               ROUT 98
   50 IF(NPRINT.LT.1) GO TO 52                                          ROUT108
   52 IF ((-C1(M)*ALFMAX(NT)-C2).GT.P4(M)) GO TO 60                     ROUT113
      IF(C2.GT.0) GO TO 65                                              ROUT114
   60 IF (NPRINT.GE.1) WRITE (6,903)                                    ROUT123
      IF(Q(M,1,2).GT.QFULL(M)) GO TO 75                                 ROUT124
   65 IF (NPRINT.GE.1) WRITE (6,904)                                    ROUT130
      Q(M,2,2) = 0.0                                                    ROUT131
      A(M,2,2)=0.0                                                      ROUT132
   75 Q(M,2,2) = Q(M,1,2)                                               ROUT134
      A(M,2,2) = A(M,1,2)                                               ROUT135
```

Finding 13 named four exits that ROUTE takes when its equation has no answer, none of them checked for continuity. Stage 34 counted them on the 1971 decks.

| Deck | ROUTE calls by NEWTON | ROUTE calls by table | Label 50 | Of which the table failed both ways | Flow set to zero | Upstream flow passed on |
|---|---|---|---|---|---|---|
| Baker Street | 1,532 | 1,500 | 0 | 0 | 0 | 0 |
| Baker Street, egg trunk | 0 | 3,028 | 0 | 0 | 0 | 0 |
| Wingohocking, July | 3,647 | 7,601 | 10 | 8 | 10 | 0 |
| Wingohocking, August | 3,723 | 7,941 | 10 | 4 | 10 | 0 |
| Kingman Lake | 2,061 | 23,871 | 45 | 45 | 45 | 0 |
| Kingman Lake, basin and plant | 1,047 | 11,722 | 19 | 19 | 19 | 0 |
| Cincinnati | 990 | 4,106 | 3 | 3 | 0 | 3 |

- NPRINT is 0 on all four decks, so every one of these is silent (check P2). The undetermined exit (ROUT116-120), the QFULL exit (ROUT125-127) and a failed first NEWTON call never act.
- Theorem `zero_exit_makes_water`: the zero-flow exit is taken when C2 is positive, and setting Q and A to zero leaves the equation out by C2*QFULL*WD*DT cubic feet, water made (theorem `zero_exit_amount`). Check P3: 16,138 cu ft on Kingman Lake, 1,554 on Wingohocking. That is 0.038 per cent of Kingman Lake's rain; the printed continuity error does not show it.
- On Cincinnati the three steps at label 60 all have the upstream flow above QFULL, so ROUT134-135 pass the upstream flow and area on unchanged; there the equation is out by 81 cu ft the other way, water lost.
- Small, then, on these decks. Their importance is that they happen on real 1971 data, on Kingman Lake in 45 conduit steps, with nothing in the printout to say so.

### 129. Transport quality: QUAL's clip acts on the 1971 decks

```fortran
      IF(CPOLL(M,2,2,IP).LE.0.0) CPOLL(M,2,2,IP) =0.0                   QUAL142
```

Finding 16 showed that the mixing equation is a trapezoid mass balance with one clip. Theorem `clip_adds_when_negative`: setting a negative concentration to zero adds minus the concentration times the volume; theorem `clip_adds_nothing_otherwise`. Check P4 counts the concentrations the equation makes negative: Baker Street, 9 of 17,550; Wingohocking, July, 0 of 38,295; Kingman Lake, 602 of 86,301; Kingman Lake, basin and plant, 320 of 42,588; Cincinnati, 161 of 17,508. Wingohocking never reaches it. The amount made was not measured.

### 130. Transport: FINDA runs out of its table on Cincinnati

Finding 63 said FINDA has no answer above the table and then uses the ALPHA of an earlier call; stage 23's runs never reached it. Check P6: the table search runs out on 3 calls on Cincinnati, the deck on which ROUTE also takes label 60 three times (finding 128), and on no call of the other decks. The cards are shown under finding 63.

### 131. What never acted on the 1971 decks, and two findings that did with help

- Check P8, never on any of the seven runs: the first NEWTON call does not converge; reason undetermined, the new Q and A are those of the step before; a conduit surcharges though its flow is no more than the QFULL it is then granted; TERM is negative and is reset to zero; a subarea finds all ten gutter places taken and is wired to the inlet; a negative depth is stored; the surcharge exit is taken. Findings 2, 6 and 8 (Runoff) and 22 (SROUTE) are about cards these decks do not reach; Baker Street and Kingman Lake have no gutters.
- Check P5, finding 33: conduits surcharge on 40 steps of Baker Street, 150 of Kingman Lake and 30 of Cincinnati, each printed. In none of them is the flow no more than the QFULL then granted, so the gap between the capacity tested (QMAX) and the capacity granted (QFULL) never decides a step on these decks.
- Check P7, finding 43: Baker Street's bar racks never take out more solids than arrive. The Kingman plant, which TRCHEK refuses as listed, run with the TRCHEK copy of stage 32 on the storm of 22 July: on 15 steps the bar racks take out more than arrives, 117 lb in all, and the plant passes on negative solids.

### 132. Finding 29 in the whole program: once the tape is read, a junction's steady load counts 1440 times

```fortran
 2301 MADD(J,KC)=MADD(J,KC)*0.1857                                      INQU349
      CSPIN(J,KC)=MADD(J,KC)                                            INQU351
 2010 MADD(J,K)=CSPIN(J,K)*DELTQ/.1857                                  LOOP106
 2045 MADD(J,K)=(MADD(J,K)+CT(K,L,I1)*(TIME-TTP))/DELTQ *  267.408      LOOP132
```

Finding 29 rested on the cards and the algebra; no run had shown it. Stage 35 put a steady BOD load of 10 lb/day on junction 14 of the chain deck, the junction Transport's tape feeds, and traced MADD(14) as the source step uses it in each quality cycle, in a copy of LOOPQL.c that adds one statement.

- Check N1: in each of the 25 cycles of day 1 the source step uses 1.8570, 10 times 0.1857. In each of the 25 cycles of day 2, when the tape is read, it uses 2,674.08, 1,440.00 times that. Without a tape it is 1.8570 on both days. Theorem `steady_load_1440`.
- The day's mean BOD at junction 14 rises by 0.5372 mg/l with the tape and 0.0005 without, 1,057 times as much.
- Check N4: the storm tape's own BOD reaches junction 14 on day 2 only, as the flow does (finding 121).

### 133. Findings 30 and 97 in the whole program: the restart tape, and a clean ocean

- Check N2, finding 30: the chain run with switch 3 on writes the restart tape (unit 14 on its Executive card). Its 25 hydraulic records are all the same bytes, the record of hour 1; the scratch copy they were read from holds 25 different hours. The REWIND at SWQU144 is inside the loop. A run restarted from this tape was not made.
- Check N3, finding 97: the manual's estuary with its steady inflows, rain and evaporation taken out, every junction at 10 mg/l of a constituent that does not decay, and the ocean at 0 mg/l. The day means of both days lie between 10.0000 and 10.0100 mg/l at all 18 junctions. The clean ocean takes nothing out; junction 1, the boundary itself, ends highest. With the ocean at 20 mg/l junction 1 reaches 10.0500.

## What this does not show

- Stages 34 and 35 count on seven runs of five 1971 decks as the archive typed them; other decks will reach other cards. The counting copies add a statement each and change nothing else (check P1); the tracing copy of LOOPQL.c adds one. How much pollutant QUAL's clip makes was not measured. The Kingman plant reaches TREAT only with the TRCHEK copy, and on a storm the 1971 run did not use. Findings 98 and 99 (the ocean's load and the ebb) were not rerun; findings 29, 30 and 97 were, on the chain deck and on the manual's estuary changed for the test.
- Stage 33 runs a deck built for it, not a 1971 deck: the Runoff cards are the archive's workbench test deck, the estuary is the manual's, and the Transport between them is five elements after the archive's `mk_chain.py`. Its figures (4.46 cfs, 277 times, 13 days) belong to that deck; the cards behind them do not. The quality side of the tape was examined in stage 35. The two changed copies of SWFLOW.c (`swflow_ttp`, `swflow_tape_end`) are measurements, not repairs. What the estuary's users were told about start times and outfall numbers in the 1971 manual was not checked. The run that does not end is stopped by the runtime's clock after 15 seconds; that it would never end rests on theorem `tape_end_loop` of stage 30.
- Stage 32 runs the C translation, not the 1971 program, on a runtime written for this report (`checks/rt/rt.c`). The runtime's reading and printing follow the FORMAT rules as Claude knows them; they were not compared with an IBM manual or with libf2c's source. Its agreement with the archive's libf2c build is on the scores the archive's scripts compute, since no printout of that build is in the archive. Storage starts at zero and nothing traps a division by zero or an overflow, which an IBM 360 would have. The decks are the archive's 2026 typings of the 1971 decks with the changes their makers list, and the scoring scripts and the typed 1971 tables are the archive's too. The zero rule for blanks is stated from FORTRAN IV as Claude knows it; no IBM manual was read here. What an IBM 360 held in TRCHEK's unset DT is not known. The three changed copies (`trchek_common`, `sroute_dt`, `plugs_dt`) are measurements, not repairs; the last two changed nothing in the one deck they were run on, whose basin is pumped. The tape findings of stage 30 (103 and 104) were not rerun in stage 32, since no deck in the archive feeds a Transport tape to Receiving Water; stage 33 built one and reran them.
- Stage 31 compiled five routines. `engine_all/c/TRCOST.c`, `TSTORG.c`, `TINTRP.c`, `TPLUGS.c` and `TSROUT.c` are unchanged, but the header they include and the input and output routines they call are stand-ins written for this report, and storage starts at zero. TRTDAT, TREAT and TRANS are not compiled: the harnesses hand TRCOST the quantities TRTDAT and TREAT leave in COMMON, and call TSTORG as TRANS does. That TREAT sends a code off its list to the bypass was read from the cards (check H5 finds the statement after each computed GO TO); TREAT itself was not run. That a computed GO TO with no label for its value goes on to the next statement is how the C translation behaves and, as Claude knows the language manual, how IBM's FORTRAN IV did; the manual was not re-read. The cost curves themselves, their sources (Jacksonville 1959, Worcester 1940, Baker Street, Hanover Park) and the index values were not checked against anything outside the listing. Powers and logarithms are not modelled in Lean. The plants, prices, basins and hydrographs are chosen for the test; whether a 1971 run left a level code blank, used microstrainers at 25 mgd, or met two equal inflows above the pump rate is not known from this work. What an IBM 360 did on the division by zero of finding 114 is not known; the compiled C follows IEEE arithmetic. Only the pumped outlet of TSTORG was run; the gravity outlets, which go through TSROUT, and the pollutant cards with TPLUGS were compiled and not exercised.
- Stage 30 compiled two routines. `engine_all/c/SWFLOW.c` and `LOOPQL.c` are unchanged, but the header they include and the input and output routines they call are stand-ins written for this report, storage starts at zero, and INDATA, TIDCF, INQUAL, SWQUAL, PRTOUT and QPRINT are not compiled: the harnesses do their part, in Python for INDATA and TIDCF (taken from the stage 13 port). Apart from the manual's deck, the networks, tides, weirs, tapes and loads are chosen for the test. What the authors meant the ocean exchange to do was not looked up in the User's Manual; findings 97 to 99 say what the cards do. Whether any 1971 run used the weir boundary, a tape with a start time other than zero, or more than eleven days of storm time is not known from this work. What an IBM 360 did with a negative number to a real power (finding 102) is not known; the compiled C follows IEEE arithmetic. The two changed copies, of `SWFLOW.c` and of `LOOPQL.c`, measure findings 101 and 99 and are not repairs. Powers, sines and cosines are not modelled in Lean. Not examined: the tape and card loads of LOOPQL beyond stage 15, the plot tape, the dry-junction cards at the boundary junction, and a junction on both the tape list and the card list.
- Stage 29 compiled two routines. `engine_all/c/INFIL.c` and `TSTCST.c` are unchanged, but the header they include and the input and output routines they call are stand-ins written for this report, and storage starts at zero. `SIN` is not modelled in Lean: the theorem takes the sine as a number between 0 and 1, which holds because the argument is at most 359/360 of 3.1416, below pi. The degree-day values of finding 92 are chosen for the test; none is from a 1971 deck. Which month the User's Manual tells the user to start the degree-day card with was not looked up, so finding 92 says what the cards do with each start, not that a 1971 user was led to the wrong one. What an IBM 360 left in a DO variable after the loop ran out, and what it did on the division by zero of finding 94 (an interrupt, with or without the run going on), are not known from this work. That IBM's FORTRAN IV went on to the next statement when a computed GO TO had no label for the value is from the language manual as Claude knows it; the manual was not re-read for this report. The rest of INFIL, the apportioning by conduit, is in stage 15. TSTCST's place in a full Transport run was read from the cards, not run.
- Stage 28 ran generated decks, not 1971 decks; how many quality subareas a real deck put on one inlet is not known from this work. The comment at SFQU217 calls a subarea a common land use, and there are five land uses, which fits the loop of five at SFQU190; the finding holds from three. The two changed copies of `sfqual.c` measure findings 86 and 87 and are not repairs: what the authors meant ATOT to be was not looked up in the User's Manual. `EXP` is not modelled in Lean; ERT and CBCENT are numbers between 0 and 1. Not examined: subareas of one inlet on cards that are not consecutive, CCOLI on steps without runoff (it keeps its last value), and the print-back of the summary beyond the average coliform column.
- Stage 27 models the queue as a list in Lean, not the array NGUT with its index NSPOT. That the array cards do what the list does rests on the port of check A2 and on the engine. The engine is the Runoff C of this project, not the 1971 program: its storage follows the COMMON cards word for word, which is why reading gutter 0 lands on NGUT(160) and PCTZER, but what an IBM 360 did at GUTT 34 with that subscript (an addressing exception, or a word from elsewhere in storage) is not known. The double computation of finding 84 was measured on one deck. A gutter number on two cards, which would put a gutter in the queue twice, was not examined.
- Stage 26 compiled two routines. `engine_all/c/HIGHRF.c` and `TRLINK.c` are unchanged, but the header they include is a stand-in written for this report, `pow_dd` is defined in the harness as C's `pow`, and the harness does what TREAT does around the calls (the level 4 inflow, the starting values of the ranges). The filter's data (OPRAMA 24, HM 15, SQM 4, the storms) are chosen for the test; none is from a 1971 deck or from the User's Manual, and how often a real run reached a backwash is not known from this work. Whether any 1971 run used the filter with a step below 10 minutes is not known. The compiled C is IEEE single precision, not IBM. The print of finding 81 was not run. The solids account of finding 79 (the backwash water against the pounds removed) was measured, not explained. The chemical doses (HIGH125-129) and the filter's cost cards were not looked at. In Lean the power 1.18 is an unknown function.
- Stage 25 compiled one routine. `engine_all/c/SLOP.c` is unchanged, but the header it includes and the three output routines it calls are stand-ins written for this report, the harness does the work of cards TRAN175-176, and storage starts at zero. The rest of Transport was not compiled, so what a run does after SLOP leaves zeros in JR (finding 73) or takes a wrong upstream element (finding 74) is read from the cards, not run. Reading IR(0) is outside the array in C as in Fortran; the compiled routine read the word before the array, as the layout says, under gcc with no optimisation. What an IBM 360 held in a word no card had set is not known. Finding 76 and the name match of finding 75 rest on the cards and text checks: no job of several blocks was run. The title cards, the scratch units NSCRAT and the User's Manual's instructions for the tape card were not looked at.
- Stage 24 has no engine experiment. Its five checks use `checks/functional_port.py`, a double-precision port of FIRST, PSI, DPSI, DEPTH, RADH (type 10) and NEWTON written for this report; it is not the engine. The slope statements in Lean are algebra, with the product, chain and power rules taken as formulas; sympy and a central difference on the port stand in for the calculus. The solves in check Y4 are single calls of NEWTON with roots and C1 chosen at random, not a routed run: how a deck with a basket-handle or round-bottom conduit behaves over a storm was not run. Whether any 1971 deck used type 10 with water in the arch is not known from this work.
- Stage 23 has no engine experiment. Findings 67 and 68 are measured on `checks/route_port.py`, a double-precision port of the cards for circular pipes joined end to end, written for this report. It is not the engine: the 1971 program ran in IBM single precision, with manholes, inflows along the line, infiltration and the surcharge cards between the conduits, none of which the port has. That the port keeps the continuity equation within EPSIL at every step, keeps a uniform flow uniform, and gives a clean wave with the repaired table is the evidence that it follows the cards. The oscillation of finding 67 was not looked for in any printed 1971 output.
- Stage 22 has no engine experiment. Its six checks parse the DATA cards, compare the circular tables with a circle, and port the table solve and FINDA to exact rationals; the ports are not the engine. The iteration that recomputes QFULL (ROUT 60-81) was not ported in stage 22; stage 23 did that for finding 65. The stage 23 runs never reached finding 63; stage 34 found it reached on 3 calls of Cincinnati (finding 130). Whether the deck that was run in 1971 held the same depth cards as the printed listing is not known. The four non-circular depth tables that fall were not compared with their geometry.
- Stage 10 of this report described NEWTON as ROUTE's solver. It serves conduit types 2, 10, 11 and 12. Type 1, the circular pipe, and ten other types go through the table search of stage 22. The stage 10 theorems hold for both, since they are stated for any ALPHA and PS.
- Stage 21 has no engine experiment. Its seven checks use two ports in exact rational arithmetic written for this report, `checks/plugs_port.py` and `checks/tstorage_port.py`. They are not the engine. Findings 54, 56, 57 and 59 rest on the cards, six listing page images, the C translation read for the same statements, and the algebra. Nobody has run a storage deck through the 1971 program for this report (stage 32 ran three through the C translation, findings 115 and 118), and no printed 1971 storage output was at hand. What happens after a unit is flagged as flooded (ROUT225) was read but not modelled. The division at TSTO112 by QINST - QINSTL, zero when the inflow holds steady above QPUMP with the pump off, was not followed up in that stage. Stage 31 has since run the pumped cards of TSTORG as compiled code and followed the division (findings 113 and 114).
- Stage 16 of this report (version 0.9 to 0.13) called its plug table 'as printed' for a level-pool basin. It booked trapezoid volumes, which the cards do only for a pumped basin. Finding 54 is the correction; the stage 16 theorems stand.
- Lean proves what the definitions say. That the definitions say what the cards say rests on reading the two side by side (each definition quotes its card) and on the engine experiments, not on Lean.
- Exact rational arithmetic stands in for IBM 360 hexadecimal reals and for C floats. Rounding is measured on the engine, not proved. Native and wasm tapes still differ in a few flows on pipe decks (sinf/cosf), as reported with edition 9 of the book.
- D**1.6666667 is an unknown non-decreasing function in the theorems, because core Lean has no real powers and this project uses no Mathlib. The results hold for any rating curve of that kind.
- Newton convergence in WSHED and GUTTER is measured, not proved: 1,600 WSHED exits with no convergence message on six decks is evidence about those decks only.
- The pipe section (GUTT 83-106) is covered by the exit theorems, which hold for any volume function, but has no closed form of its own: it needs sines.
- Not modelled in Runoff: HCURVE and the printing code.
- Transport has eleven stages. Not modelled there: the residential equations of FILTH beyond the one named, the hydraulic radius routine RADH beyond what PSI uses of it, and the velocity-head term DV of the water-surface slope beyond its sign. Storage has five stages: the routing in SROUTE, the plug bookkeeping in PLUGS, the time step with the two flow splits in TREAT, the treatment levels, and the high-rate filter. Stage 31 adds the cost summary TRCOST. Not modelled: the efficiency formulas of flotation and sedimentation beyond their clipped ranges, the data routines TRTDAT and STRDAT, and the print-out. Receiving Water has three stages. Not modelled there: the tide fit TIDCF, the triangle input TRIAN, the plot tape and the printing. Of the Executive Block, stage 25 covers the block names and the tape counters and nothing else.
- Stages 10 to 12 have no engine experiment. The 65-unit C needs the f2c runtime library, which could not be installed in this session, so they rest on Lean and Z3 alone. Stage 32 has since run the whole C on a runtime of its own (finding 115); it did not go back to count these exits. Stage 34 has since counted ROUTE's give-up exits, QUAL's clip and SROUTE's reset on the 1971 decks (findings 128, 129 and 131); SROUTE's reset never acted.
- The Fortran is a 2026 transcription of a scanned listing. Seventy-three places were compared with the page image for this report (HYDR136-137, SFQU397-400, SWFL237-254, LOOP100-107, LOOP130-132, SWQU121-151, TRAN390-415, PLUG 13-36, STRA181-204, STRA 1-26, SROU 1-38, TREA361-400, SEDI 27-60, KILL 1-18, FILT130-156, FILT240-254, FILT298-333, ROUT181-215, TSRO 61-84, TSTO 96-118, TSTO119-158, TSTO186-208, ROUT241-254, STRA121-180, ROUT137-180, FIND 28-44, DATA 57-60, DATA181-194, TRAN206-211, ROUT 61-83, TRAN125-134, DPSI 61-85, PSI 61-88, NEWT 30-56, SLOP 37-61, SLOP 62-70, TRAN149-177, TRAN346-356, MAIN 37-59, STOR 29-43, HIGH 19-60, HIGH 61-90, HIGH 91-118, TRCH 94-115, TRLI 17-45, HYDR 61-89, RHYD168-180, RHYD181-208, GUTT 8-47, SFQU183-203, SFQU214-229, SFQU261-287, INFI 17-60, INFI 61-104, TSTC 31-59, TSTC 61-94, TSTR147-151, LOOP169-183, LOOP184-199, SWFL119-152, SWFL170-177, SWFL237-282, SWFL351-382, SWFL461-491, TRCO 61-120, TRCO121-180, TRCO181-240, TRCO241-300, MAIN 36-59, TRCH 1-21, TRTD 74-113, SWFL 87-117, SWFL118-124). The rest rests on the earlier transcription work.
- Stages 14 and 15 have no experiment of any kind: no engine run and no port. Findings 29, 30, 34 and 37 rest on the cards, the listing page images and the algebra.
- Stage 20 has no experiment of any kind. Finding 52 says what the cards do with a deck whose GEOM3 does not name a downstream element; whether the manual forbids such a deck was not checked.
- Stage 19 has no experiment of any kind. Finding 48 is algebra on the cards, with two places checked against the listing page images; it assumes QINFIL is added to the conduits as stages 11 and 15 found.
- Stage 18 has no experiment of any kind. Its findings are algebra on the cards, three of them checked against the listing page images. The negative flows and the divisions by zero need small or clean inflows; how often a real deck reaches them is not known from this work.
- Stage 17 has no engine experiment. Its four checks use `checks/storage_dt_check.py`, SROUTE, INTERP and the orifice table in exact rational arithmetic, written for this report; it is not the engine. Finding 40 rests on the cards, two listing page images, the call tree and the algebra. Nobody has run a gravity-outlet deck through the 1971 program for this report.
- Stage 16 has no engine experiment. Its three checks use `checks/plugs_port.py`, PLUGS in exact rational arithmetic with a level-pool basin written for this report. The port is not the engine. That it gives every plug exactly back without card PLUG 30, through every branch the six runs reach, is the evidence that it follows the cards.
- Stage 13 has no engine experiment either. Its six checks use `checks/swflow_port.py`, a double-precision Python port of the hydraulic core of SWFLOW written for this report. The port is not the engine. Its agreement with the 1971 printed table to 0.003 ft is the evidence that it follows the cards.
- For Runoff no 1971 run exists to score against. Finding 9 predicts what an IBM 360 would have done; nobody has run it on one. For Receiving Water the User's Manual prints one table, used in finding 24.

## How to rerun it

`sh run_checks.sh` reruns everything in this report: the engine builds, the statement checks, the ten engine experiments, the six Receiving Water checks, the three plug-flow checks, the four Storage time-step checks, the seven checks on Transport's storage element, the six checks on the tabular conduits, the eight checks on the QFULL iteration, the five checks on the functional conduits, the nine checks on SLOP and the Executive Block, the eight checks on the high-rate filter, the seven checks on the order of the gutters, the eight checks on SFQUAL's loads, the ten checks on the melt index and the storage cost summary, the fifteen checks on the boundaries of the Receiving Water Block, the fourteen checks on the treatment costs and the pump-start cards, the twelve checks on the whole program, the nine checks on blocks joined by tape, the eight counts on the 1971 decks, the four checks on the quality side of the tape, the card comparison, then `lake build` and the axiom listing. It needs Python with z3-solver and sympy, a C compiler, and Lean 4.24.0 (the version swmm5-xsect-lean uses; no dependencies). `checks/run_checks.log` is the log of the run behind this report.

## AI use

Claude (Anthropic) did this work from 12 to 14 December 2026 under the direction of Robert E. Dickinson, who asked for Lean proofs of the SWMM 1 code in both Fortran and C and supplied the engine source, the listing and the book it belongs to. Claude read the cards, wrote the Lean files, the Python mirror and the checks, built the probe and one-trip variants of the engine, ran every check and wrote this report. Claude also installed Lean 4.24.0, compiled the files, repaired the four proof steps that failed, added the Transport, Storage and Receiving Water stages from the 65-unit archive Bob supplied, wrote the Python ports of SWFLOW, PLUGS and SROUTE used in findings 24, 38 and 40, and wrote the stand-in FORTRAN runtime `checks/rt/rt.c` on which stages 32 and 33 build and run the whole program, wrote the chain deck of stage 33 and the counting and tracing copies of stages 34 and 35, wrote the stand-in header and the harnesses with which SLOP.c, HIGHRF.c, TRLINK.c, INFIL.c, TSTCST.c, SWFLOW.c, LOOPQL.c, TRCOST.c, TSTORG.c, TINTRP.c, TPLUGS.c and TSROUT.c are compiled for findings 72 to 81 and 91 to 114, and the changed copies of sfqual.c, SWFLOW.c and LOOPQL.c that measure findings 86, 87, 99 and 101. Bob is responsible for what is published.
