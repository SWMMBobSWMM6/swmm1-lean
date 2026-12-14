import Swmm1.Swqual

/-!
# Stage 30. Receiving Water Block: the boundaries

Four things enter or leave the receiving water at its edges, and stages 13 to 15 left them out:

* the exchange with the ocean in the quality program (LOOPQL, LOOP167-190);
* the weir that can stand in place of the tide (SWFLOW, the cards at labels 650 and 802);
* the storm hydrographs, from the tape of an earlier block and from cards (SWFL254-307);
* the wind (SWFL171-173).

Powers, sines and cosines are not modelled: the weir's `**WEIR3` is an unknown function `pw`, and
the cosine of the wind angle is a number.
-/

namespace Swmm1

/-! ## The ocean exchange (LOOP167-190)

```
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
      DO 223 KCC=1,KCON                                                 LOOP182
      XME(KCC)=1.                                                       LOOP183
  223 XMEO(KCC)=0.                                                      LOOP184
  226 IF(IC.EQ.0) GO TO 227                                             LOOP185
  227 XME(KC)=XME(KC)+QOU(JGW)                                          LOOP188
      XMEO(KC)=XMEO(KC)+QOU(JGW)*(C(JGW,KC)-CS(KC))                     LOOP189
  230 CONTINUE                                                          LOOP190
```
While the water runs out at the boundary junction JGW, XME adds up the outflow and XMEO the outflow
times the concentration above the ocean's.  When it runs in, the junction is given a load. -/

/-- LOOP188-189 over a run of ebb steps; each step is (QOU, C(JGW)). -/
def ebbRun (cs : Rat) : Rat × Rat → List (Rat × Rat) → Rat × Rat
  | s, [] => s
  | (xme, xmeo), (qou, c) :: rest => ebbRun cs (xme + qou, xmeo + qou * (c - cs)) rest

/-- An ebb step with a non-negative outflow and a concentration between the ocean's and `hi` above it. -/
def EbbOk (cs hi : Rat) (p : Rat × Rat) : Prop := 0 ≤ p.1 ∧ cs ≤ p.2 ∧ p.2 ≤ cs + hi

/-- Over any run of such steps XME stays at 1 or more, XMEO stays non-negative, and XMEO is no more
than `hi` times the outflow added up.  The 1 that XME starts from is not outflow. -/
theorem ebb_run_bounds (cs hi : Rat) (steps : List (Rat × Rat)) :
    ∀ (xme xmeo : Rat), (∀ p ∈ steps, EbbOk cs hi p) → 1 ≤ xme → 0 ≤ xmeo → xmeo ≤ hi * (xme - 1) →
      1 ≤ (ebbRun cs (xme, xmeo) steps).1 ∧ 0 ≤ (ebbRun cs (xme, xmeo) steps).2
        ∧ (ebbRun cs (xme, xmeo) steps).2 ≤ hi * ((ebbRun cs (xme, xmeo) steps).1 - 1) := by
  induction steps with
  | nil => intro xme xmeo _ h1 h0 hu; exact ⟨h1, h0, hu⟩
  | cons p rest ih =>
    intro xme xmeo h h1 h0 hu
    obtain ⟨qou, c⟩ := p
    have hp : EbbOk cs hi (qou, c) := h (qou, c) List.mem_cons_self
    obtain ⟨hq, hc0, hc1⟩ := hp
    have a : 0 ≤ qou * (c - cs) := Rat.mul_nonneg hq (by grind)
    have b : 0 ≤ qou * (hi - (c - cs)) := Rat.mul_nonneg hq (by grind)
    show 1 ≤ (ebbRun cs (xme + qou, xmeo + qou * (c - cs)) rest).1 ∧ _
    exact ih (xme + qou) (xmeo + qou * (c - cs)) (fun q hq' => h q (List.mem_cons_of_mem _ hq'))
      (by grind) (by grind) (by grind)

/-- LOOP178 without the flow: the concentration the flood is given. -/
def floodConc (xrqd xme xmeo cs : Rat) : Rat := xrqd / xme * xmeo + cs

/-- With XRQD between 0 and 1 and the sums of an ebb as `ebb_run_bounds` leaves them, the flood
concentration lies between the ocean's and `hi` above it. -/
theorem flood_conc_bounds (xrqd xme xmeo cs hi : Rat) (hx0 : 0 ≤ xrqd) (hx1 : xrqd ≤ 1)
    (h1 : 1 ≤ xme) (h0 : 0 ≤ xmeo) (hu : xmeo ≤ hi * (xme - 1)) (hhi : 0 ≤ hi) :
    cs ≤ floodConc xrqd xme xmeo cs ∧ floodConc xrqd xme xmeo cs ≤ cs + hi := by
  unfold floodConc
  have hpos : 0 < xme := by grind
  have hne : xme ≠ 0 := by grind
  have k : xme * xme⁻¹ = 1 := Rat.mul_inv_cancel xme hne
  have hi0 : 0 ≤ xme⁻¹ := Rat.le_of_lt (Rat.inv_pos.mpr hpos)
  have u0 : 0 ≤ xme⁻¹ * xmeo := Rat.mul_nonneg hi0 h0
  have u1 : 0 ≤ xme⁻¹ * (hi * xme - xmeo) := Rat.mul_nonneg hi0 (by grind)
  have e1 : xme⁻¹ * (hi * xme - xmeo) = hi * (xme * xme⁻¹) - xme⁻¹ * xmeo := by grind
  have r0 : 0 ≤ xrqd * (xme⁻¹ * xmeo) := Rat.mul_nonneg hx0 u0
  have r1 : 0 ≤ (1 - xrqd) * (xme⁻¹ * xmeo) := Rat.mul_nonneg (by grind) u0
  have e2 : xrqd / xme * xmeo = xrqd * (xme⁻¹ * xmeo) := by rw [Rat.div_def]; grind
  have hu' : xme⁻¹ * xmeo ≤ hi := by rw [e1, k] at u1; grind
  have r1' : xrqd * (xme⁻¹ * xmeo) ≤ xme⁻¹ * xmeo := by
    have e3 : (1 - xrqd) * (xme⁻¹ * xmeo) = xme⁻¹ * xmeo - xrqd * (xme⁻¹ * xmeo) := by grind
    rw [e3] at r1; grind
  rw [e2]
  generalize xrqd * (xme⁻¹ * xmeo) = r at *
  generalize xme⁻¹ * xmeo = u at *
  constructor <;> grind

/-- The source step (LOOP241) applied to the flood load of LOOP178: the junction rises by the
concentration times QIN over VOL.  DELTQ has gone: the load was divided by it and the source step
multiplies by it. -/
theorem ocean_step_free_of_deltq (c conc qin vol deltq : Rat) (hd : deltq ≠ 0) :
    sourceStep c (conc * qin / deltq) vol deltq = c + conc * qin / vol := by
  unfold sourceStep
  have k : deltq * deltq⁻¹ = 1 := Rat.mul_inv_cancel deltq hd
  rw [Rat.div_def (conc * qin) deltq, Rat.div_def (conc * qin * deltq⁻¹) vol, Rat.div_def (conc * qin) vol]
  have e : conc * qin * deltq⁻¹ * vol⁻¹ * deltq = conc * qin * vol⁻¹ * (deltq * deltq⁻¹) := by grind
  rw [e, k]; grind

/-- A flood step never lowers the concentration at the boundary junction. -/
theorem ocean_never_lowers (c conc qin vol deltq : Rat) (hd : deltq ≠ 0) (hc : 0 ≤ conc)
    (hq : 0 ≤ qin) (hv : 0 < vol) : c ≤ sourceStep c (conc * qin / deltq) vol deltq := by
  rw [ocean_step_free_of_deltq c conc qin vol deltq hd, Rat.div_def]
  have a : 0 ≤ conc * qin * vol⁻¹ :=
    Rat.mul_nonneg (Rat.mul_nonneg hc hq) (Rat.le_of_lt (Rat.inv_pos.mpr hv))
  grind

/-- With an ocean concentration of zero and XRQD zero, a flood step leaves the boundary junction
exactly as the ebb left it, whatever came in. -/
theorem clean_ocean_changes_nothing (c xme xmeo qin vol deltq : Rat) :
    sourceStep c (floodConc 0 xme xmeo 0 * qin / deltq) vol deltq = c := by
  have e : floodConc 0 xme xmeo 0 = 0 := by unfold floodConc; rw [Rat.div_def]; grind
  rw [e]
  unfold sourceStep
  rw [Rat.div_def, Rat.div_def]; grind

/-- Two steps of half the length, with the same flow and concentration, add twice what one step adds. -/
theorem halving_the_step_doubles_it (c conc qin vol deltq : Rat) (hd : deltq ≠ 0) :
    sourceStep (sourceStep c (conc * qin / (deltq / 2)) vol (deltq / 2)) (conc * qin / (deltq / 2)) vol (deltq / 2) - c
      = 2 * (sourceStep c (conc * qin / deltq) vol deltq - c) := by
  have h2 : deltq / 2 ≠ 0 := by
    intro h
    have : deltq = 0 := by grind
    exact hd this
  rw [ocean_step_free_of_deltq _ conc qin vol (deltq / 2) h2, ocean_step_free_of_deltq _ conc qin vol (deltq / 2) h2,
    ocean_step_free_of_deltq c conc qin vol deltq hd]
  grind

/-- The state the cards keep for one constituent: IFLG, XME, XMEO and the load MADD(JGW,KC). -/
structure Tide where
  iflg : Nat
  xme : Rat
  xmeo : Rat
  madd : Rat
deriving DecidableEq

/-- Label 215: flood. -/
def floodSet (xrqd cs deltq : Rat) (s : Tide) (qin : Rat) : Tide :=
  { s with iflg := 1, madd := floodConc xrqd s.xme s.xmeo cs * qin / deltq }

/-- Label 226: ebb.  The load is not touched. -/
def ebbAdd (cs : Rat) (s : Tide) (qou c : Rat) : Tide :=
  { s with iflg := 2, xme := s.xme + qou, xmeo := s.xmeo + qou * (c - cs) }

/-- LOOP169-189 for one constituent and one quality step. -/
def tideStep (xrqd cs deltq : Rat) (s : Tide) (qin qou c : Rat) : Tide :=
  if 2 ≤ s.iflg then
    if qou ≤ 0 then floodSet xrqd cs deltq s qin else ebbAdd cs s qou c
  else
    if 0 < qin then floodSet xrqd cs deltq (if s.iflg < 1 then { s with xme := 1, xmeo := 0 } else s) qin
    else if qou ≤ 0 then floodSet xrqd cs deltq (if s.iflg < 1 then { s with xme := 1, xmeo := 0 } else s) qin
    else ebbAdd cs { s with xme := 1, xmeo := 0 } qou c

/-- On a step with outflow and no inflow the load keeps the value of the last flood step: no card
of the ebb branch stores into MADD. -/
theorem ebb_keeps_load (xrqd cs deltq : Rat) (s : Tide) (qin qou c : Rat) (hq : 0 < qou) (hi : qin ≤ 0) :
    (tideStep xrqd cs deltq s qin qou c).madd = s.madd := by
  unfold tideStep
  have h1 : ¬ qou ≤ 0 := by grind
  have h2 : ¬ 0 < qin := by grind
  by_cases h : 2 ≤ s.iflg
  · rw [if_pos h, if_neg h1]; rfl
  · rw [if_neg h, if_neg h2, if_neg h1]; rfl

/-- In the middle of a flood the load is the flood concentration times QIN over DELTQ. -/
theorem flood_sets_load (xrqd cs deltq : Rat) (s : Tide) (qin qou c : Rat) (hf : s.iflg = 1) (hq : 0 < qin) :
    (tideStep xrqd cs deltq s qin qou c).madd = floodConc xrqd s.xme s.xmeo cs * qin / deltq := by
  unfold tideStep
  have h : ¬ 2 ≤ s.iflg := by omega
  have h0 : ¬ s.iflg < 1 := by omega
  rw [if_neg h, if_pos hq, if_neg h0]; rfl

/-- One step with neither inflow nor outflow in the middle of an ebb sends the cards to the flood
branch, and the next ebb step starts the sums again: what was added up before is gone. -/
theorem slack_forgets_the_ebb (xrqd cs deltq : Rat) (s : Tide) (c1 qou c2 : Rat) (hs : s.iflg = 2) (hq : 0 < qou) :
    (tideStep xrqd cs deltq (tideStep xrqd cs deltq s 0 0 c1) 0 qou c2).xme = 1 + qou
      ∧ (tideStep xrqd cs deltq (tideStep xrqd cs deltq s 0 0 c1) 0 qou c2).xmeo = 0 + qou * (c2 - cs) := by
  have e1 : tideStep xrqd cs deltq s 0 0 c1 = floodSet xrqd cs deltq s 0 := by
    unfold tideStep
    have h : 2 ≤ s.iflg := by omega
    rw [if_pos h, if_pos (by decide)]
  rw [e1]
  unfold tideStep
  have h : ¬ 2 ≤ (floodSet xrqd cs deltq s 0).iflg := by show ¬ 2 ≤ 1; omega
  have h1 : ¬ qou ≤ 0 := by grind
  rw [if_neg h, if_neg (by decide), if_neg h1]
  exact ⟨rfl, rfl⟩

/-! ## The weir in place of the tide (SWFLOW, labels 650 and 802)

```
      SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL370
      IF (J.EQ.JGW.AND.ISWCH(1).NE.1) GO TO 650                         SWFL370T
  650 CONTINUE
      DELHH=0.
      DO 655 ICT=1,3
      DELHH=DELT2/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)
  655 CONTINUE
      HT(J)=H(J)+DELHH
  802 CONTINUE                                                          SWFL474A
      DELHH=DELHH*2.                                                    SWFL474B
      DO 808 ICT=1,3                                                    SWFL474C
      DELHH=DELT/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)     SWFL474D
  808 CONTINUE                                                          SWFL474E
      HN(J)=H(J)+DELHH                                                  SWFL474F
      DVOL=(HN(JGW)-H(JGW))*AS(JGW)                                     SWFL475
      QIN(JGW)=(DVOL/DELT)+SUMQ                                         SWFL477
```
`head` is H(JGW)-WEIR2 and `pw` is the power. -/

/-- One pass of the loop at 655 or 808. -/
def weirPass (dt as sumq w1 : Rat) (pw : Rat → Rat) (head d : Rat) : Rat :=
  dt / as * (-sumq - w1 * pw (head + d / 2))

/-- The boundary flow SWFL477 books after a pass is the weir formula at the level the pass started
from, with the sign of an outflow. -/
theorem weir_booked_outflow (dt as sumq w1 : Rat) (pw : Rat → Rat) (head d : Rat) (ha : as ≠ 0) (hd : dt ≠ 0) :
    weirPass dt as sumq w1 pw head d * as / dt + sumq = -(w1 * pw (head + d / 2)) := by
  unfold weirPass
  have k1 : as * as⁻¹ = 1 := Rat.mul_inv_cancel as ha
  have k2 : dt * dt⁻¹ = 1 := Rat.mul_inv_cancel dt hd
  rw [Rat.div_def dt as, Rat.div_def _ dt]
  generalize pw (head + d / 2) = p
  have e : dt * as⁻¹ * (-sumq - w1 * p) * as * dt⁻¹ = (dt * dt⁻¹) * (as * as⁻¹) * (-sumq - w1 * p) := by grind
  rw [e, k1, k2]; grind

/-- If a pass returns what it was given, the change of level times the area equals the time step
times the net inflow, with the weir taken at the middle of the change. -/
theorem weir_fixed_point (dt as sumq w1 : Rat) (pw : Rat → Rat) (head d : Rat) (ha : as ≠ 0)
    (h : weirPass dt as sumq w1 pw head d = d) : as * d = dt * (-sumq - w1 * pw (head + d / 2)) := by
  unfold weirPass at h
  have k1 : as * as⁻¹ = 1 := Rat.mul_inv_cancel as ha
  rw [Rat.div_def dt as] at h
  generalize pw (head + d / 2) = p at *
  have e : as * (dt * as⁻¹ * (-sumq - w1 * p)) = (as * as⁻¹) * (dt * (-sumq - w1 * p)) := by grind
  rw [← h, e, k1]; grind

/-- At the half step SUMQ holds QOU(JGW), which is the weir flow of the step before, and the pass
subtracts the weir flow again.  The half-step level is lower by DELT2*QOU/AS than with the weir
counted once. -/
theorem half_step_counts_weir_twice (dt2 as s qou w1 : Rat) (pw : Rat → Rat) (head d : Rat) :
    weirPass dt2 as (qou + s) w1 pw head d = weirPass dt2 as s w1 pw head d - dt2 / as * qou := by
  unfold weirPass; grind

/-! ## Hydrographs from the tape (SWFL254-281)

```
      TTP=0.                                                            SWFL144
  418 QIN(J)=QINST(J)*DELT                                              SWFL257
  420 IF(TIME-TT(I2)) 435,425,425                                       SWFL258
  430 QIN(J)=QIN(J)+QT(L,I1)*(TT(I2)-TTP)                               SWFL261
      TTP=TT(I2)                                                        SWFL262
      ITEMP=I2                                                          SWFL263
      I2=I1                                                             SWFL264
      I1=ITEMP                                                          SWFL265
      IF(NINREC-NSTEPS) 431,432,432                                     SWFL266
  432 TT(I2)=1000000.                                                   SWFL274
  433 QT(L,I2)=0.                                                       SWFL276
      GO TO 420                                                         SWFL277
  440 QIN(J)=(QIN(J)+QT(L,I1)*(TIME-TTP))/DELT                          SWFL280
      TTP=TIME                                                          SWFL281
```
-/

/-- SWFL257 and 280 when TIME has not reached the next tape time: the step's inflow. -/
def tapeInside (qinst delt q1 time ttp : Rat) : Rat := (qinst * delt + q1 * (time - ttp)) / delt

/-- When TTP is the time of the step before, the inflow is the steady inflow plus the tape flow. -/
theorem tape_regular_step (qinst delt q1 time : Rat) (hd : delt ≠ 0) :
    tapeInside qinst delt q1 time (time - delt) = qinst + q1 := by
  unfold tapeInside
  have k : delt * delt⁻¹ = 1 := Rat.mul_inv_cancel delt hd
  rw [Rat.div_def]
  have e : (qinst * delt + q1 * (time - (time - delt))) * delt⁻¹ = (qinst + q1) * (delt * delt⁻¹) := by grind
  rw [e, k]; grind

/-- On the first storm step TTP is zero (SWFL144) and TIME is the tape's TZERO plus DELT.  The tape
flow is multiplied by 1 + TZERO/DELT. -/
theorem tape_first_step (qinst delt q1 tzero : Rat) (hd : delt ≠ 0) :
    tapeInside qinst delt q1 (tzero + delt) 0 = qinst + q1 * (1 + tzero / delt) := by
  unfold tapeInside
  have k : delt * delt⁻¹ = 1 := Rat.mul_inv_cancel delt hd
  rw [Rat.div_def, Rat.div_def]
  have e : (qinst * delt + q1 * (tzero + delt - 0)) * delt⁻¹
      = (qinst + q1) * (delt * delt⁻¹) + q1 * (tzero * delt⁻¹) := by grind
  rw [e, k]; grind

/-- The water that step adds beyond a start at TZERO: the first tape flow times TZERO. -/
theorem tape_first_step_volume (qinst delt q1 tzero : Rat) (hd : delt ≠ 0) :
    delt * (tapeInside qinst delt q1 (tzero + delt) 0 - tapeInside qinst delt q1 (tzero + delt) tzero)
      = q1 * tzero := by
  unfold tapeInside
  have k : delt * delt⁻¹ = 1 := Rat.mul_inv_cancel delt hd
  rw [Rat.div_def, Rat.div_def]
  have e : delt * ((qinst * delt + q1 * (tzero + delt - 0)) * delt⁻¹
      - (qinst * delt + q1 * (tzero + delt - tzero)) * delt⁻¹) = (delt * delt⁻¹) * (q1 * tzero) := by grind
  rw [e, k]; grind

/-- The two tape records the cards hold, with their times, and TTP and the volume so far. -/
structure TapeSt where
  t1 : Rat
  q1 : Rat
  t2 : Rat
  q2 : Rat
  ttp : Rat
  acc : Rat
deriving DecidableEq

/-- One pass through SWFL259-265 and 274-277 once the tape has been read to its end. -/
def tapeEndPass (s : TapeSt) : TapeSt :=
  { t1 := s.t2, q1 := s.q2, t2 := 1000000, q2 := 0, ttp := s.t2, acc := s.acc + s.q1 * (s.t2 - s.ttp) }

/-- `n` passes. -/
def tapeEndPasses : Nat → TapeSt → TapeSt
  | 0, s => s
  | n + 1, s => tapeEndPasses n (tapeEndPass s)

/-- After the pass that takes in the last record, that record's flow is the current flow and the
next tape time is 1,000,000 seconds. -/
theorem tape_end_holds_last (s : TapeSt) :
    (tapeEndPass s).q1 = s.q2 ∧ (tapeEndPass s).t1 = s.t2 ∧ (tapeEndPass s).t2 = 1000000 := ⟨rfl, rfl, rfl⟩

/-- Once TIME is 1,000,000 or more, every pass leaves the next tape time at 1,000,000, so the test
at SWFL258 sends the program round again.  No number of passes reaches label 435. -/
theorem tape_end_loop (time : Rat) (h : 1000000 ≤ time) (n : Nat) :
    ∀ s : TapeSt, ¬ time < (tapeEndPasses (n + 1) s).t2 := by
  induction n with
  | zero => intro s; show ¬ time < (1000000 : Rat); grind
  | succ k ih => intro s; exact ih (tapeEndPass s)

/-- LOOPQL meets the end of the same tape differently (LOOP124): the next time is put one tape
interval past the last, so its clock test is passed after a finite number of steps. -/
theorem loop_tape_end_advances (tprev tlast : Rat) (h : tprev < tlast) :
    tlast < tlast + tlast - tprev ∧ (tlast + tlast - tprev) - tlast = tlast - tprev := by
  constructor <;> grind

/-! ## Hydrographs from cards (SWFL288-307)

```
      SLOPE=(QE(L,2)-QE(L,1))/(TE-TEO)                                  SWFL306
  500 QIN(J)=QINST(J)+QE(L,1)+SLOPE*(TIME-TEO)                          SWFL307
```
-/
def cardQ (qinst q1 q2 te teo time : Rat) : Rat := qinst + q1 + (q2 - q1) / (te - teo) * (time - teo)

/-- At the two card times the inflow is the steady inflow plus the card's value. -/
theorem card_at_ends (qinst q1 q2 te teo : Rat) (h : teo < te) :
    cardQ qinst q1 q2 te teo teo = qinst + q1 ∧ cardQ qinst q1 q2 te teo te = qinst + q2 := by
  unfold cardQ
  have hne : te - teo ≠ 0 := by grind
  have k : (te - teo) * (te - teo)⁻¹ = 1 := Rat.mul_inv_cancel _ hne
  rw [Rat.div_def]
  generalize (te - teo)⁻¹ = i at *
  constructor
  · grind
  · have e : (q2 - q1) * i * (te - teo) = (q2 - q1) * ((te - teo) * i) := by grind
    rw [e, k]; grind

/-- Between two cards a rising hydrograph stays between them. -/
theorem card_between (qinst q1 q2 te teo time : Rat) (h : teo < te) (h1 : teo ≤ time) (h2 : time ≤ te)
    (hq : q1 ≤ q2) : qinst + q1 ≤ cardQ qinst q1 q2 te teo time ∧ cardQ qinst q1 q2 te teo time ≤ qinst + q2 := by
  unfold cardQ
  have hpos : 0 < te - teo := by grind
  have hne : te - teo ≠ 0 := by grind
  have k : (te - teo) * (te - teo)⁻¹ = 1 := Rat.mul_inv_cancel _ hne
  have i0 : 0 ≤ (te - teo)⁻¹ := Rat.le_of_lt (Rat.inv_pos.mpr hpos)
  have a : 0 ≤ (q2 - q1) * (te - teo)⁻¹ := Rat.mul_nonneg (by grind) i0
  have b : 0 ≤ (q2 - q1) * (te - teo)⁻¹ * (time - teo) := Rat.mul_nonneg a (by grind)
  have c : 0 ≤ (q2 - q1) * (te - teo)⁻¹ * (te - time) := Rat.mul_nonneg a (by grind)
  have e : (q2 - q1) * (te - teo)⁻¹ * (te - time)
      = (q2 - q1) * ((te - teo) * (te - teo)⁻¹) - (q2 - q1) * (te - teo)⁻¹ * (time - teo) := by grind
  rw [Rat.div_def]
  rw [e, k] at c
  generalize (q2 - q1) * (te - teo)⁻¹ * (time - teo) = x at *
  constructor <;> grind

/-- Past the later card the line goes on: a rising hydrograph is put above the card. -/
theorem card_past_the_card (qinst q1 q2 te teo time : Rat) (h : teo < te) (h2 : te < time) (hq : q1 < q2) :
    qinst + q2 < cardQ qinst q1 q2 te teo time := by
  unfold cardQ
  have hpos : 0 < te - teo := by grind
  have hne : te - teo ≠ 0 := by grind
  have k : (te - teo) * (te - teo)⁻¹ = 1 := Rat.mul_inv_cancel _ hne
  have a : 0 < (q2 - q1) * (te - teo)⁻¹ := Rat.mul_pos (by grind) (Rat.inv_pos.mpr hpos)
  have c : 0 < (q2 - q1) * (te - teo)⁻¹ * (time - te) := Rat.mul_pos a (by grind)
  have e : (q2 - q1) * (te - teo)⁻¹ * (time - te)
      = (q2 - q1) * (te - teo)⁻¹ * (time - teo) - (q2 - q1) * ((te - teo) * (te - teo)⁻¹) := by grind
  rw [Rat.div_def]
  rw [e, k] at c
  generalize (q2 - q1) * (te - teo)⁻¹ * (time - teo) = x at *
  grind

/-! ## Wind (SWFL171-173)

```
      FWIND(N)=-WIND**2*COS(WDIR/57.-ATAN2((X(NH)-X(NL)),(Y(NH)-Y(NL))))SWFL172
     1 *8.64E-6                                                         SWFL173
```
`cosv` is the cosine. -/
def fwind (wind cosv : Rat) : Rat := -(wind * wind) * cosv * (864 / 100000000)

/-- A wind from the bearing of the channel's higher-numbered end pushes toward the lower one. -/
theorem wind_head_on_negative (wind cosv : Rat) (hw : wind ≠ 0) (hc : 0 < cosv) : fwind wind cosv < 0 := by
  unfold fwind
  have w2 : 0 < wind * wind := by
    by_cases h : 0 < wind
    · exact Rat.mul_pos h h
    · have hn : 0 < -wind := by grind
      have : 0 < (-wind) * (-wind) := Rat.mul_pos hn hn
      grind
  have p : 0 < wind * wind * cosv := Rat.mul_pos w2 hc
  have c0 : (0 : Rat) < 864 / 100000000 := by decide +kernel
  have q : 0 < wind * wind * cosv * (864 / 100000000) := Rat.mul_pos p c0
  have e : -(wind * wind) * cosv * (864 / 100000000) = -(wind * wind * cosv * (864 / 100000000)) := by grind
  rw [e]
  generalize wind * wind * cosv * (864 / 100000000) = y at *
  grind

/-- The opposite cosine gives the opposite force. -/
theorem wind_reverses (wind cosv : Rat) : fwind wind (-cosv) = -fwind wind cosv := by
  unfold fwind; grind

/-- A cosine of zero gives no force. -/
theorem wind_cross_is_zero (wind : Rat) : fwind wind 0 = 0 := by
  unfold fwind; grind

/-- WDIR/57. is not degrees to radians: 360 degrees comes out more than 0.032 past the full circle,
taking 355/113, which is above pi. -/
theorem wdir_57 : (360 : Rat) / 57 - 2 * (355 / 113) > 32 / 1000 := by decide +kernel

/-! ## Worked examples -/

/-- Three ebb steps of 100, 300, 200 cfs at 12, 11, 10 mg/l over an ocean at 2: XME is 601 and
XMEO is 5,300, a mean excess of 8.82, a little under 5300/600. -/
example : ebbRun 2 (1, 0) [(100, 12), (300, 11), (200, 10)] = (601, 5300) := by decide +kernel

/-- With XRQD = 1/2 the flood is given 2 + 2650/601 mg/l. -/
example : floodConc (1 / 2) 601 5300 2 = 2 + 2650 / 601 := by decide +kernel

/-- A flood step of 3,600 seconds with 5,000 cfs at 4 mg/l into 50,000,000 cu ft: the junction
rises by 4*5000/50,000,000 = 0.0004 mg/l.  The water that came in is 36 percent of the junction. -/
example : sourceStep 10 (4 * 5000 / 3600) 50000000 3600 = 10 + 4 / 10000 := by decide +kernel

/-- Flood, flood, ebb, ebb: the load set on the second flood step is still there after two ebb steps. -/
example : (tideStep 1 0 3600 (tideStep 1 0 3600 (tideStep 1 0 3600 (tideStep 1 0 3600 ⟨0, 0, 0, 0⟩ 900 0 10) 360 0 10) 0 500 10) 0 800 9).madd
    = (tideStep 1 0 3600 (tideStep 1 0 3600 ⟨0, 0, 0, 0⟩ 900 0 10) 360 0 10).madd := by decide +kernel

/-- A tape that starts at 13:00 (46,800 seconds), a 300-second step, a first flow of 5 cfs on top of
a steady 10: the first step is given 795 cfs. -/
example : tapeInside 10 300 5 (46800 + 300) 0 = 795 := by decide +kernel

/-- Past the end of the tape: the last flow, 6 cfs, becomes the current flow with the next time at
1,000,000 seconds. -/
example : tapeEndPass ⟨5400, 12, 6000, 6, 5400, 0⟩ = ⟨6000, 6, 1000000, 0, 6000, 7200⟩ := by decide +kernel

end Swmm1
