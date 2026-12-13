import Swmm1.Storage

/-!
# Stage 17. Storage Block: the time step inside SROUTE, and the flow splits in TREAT

Cards: STOR 76, STRA 16, SROU 17 and 31, STRD 31 and 312-319 (the time step), TREA194-200
(the clock), TREA254-264 (the no-flood split), TREA289-297 and 320-322 (the bypass).
-/

namespace Swmm1

/-! ## The time step is converted twice on the way into SROUTE

```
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
```
STORAG keeps DT in minutes.  STRDAT turns it into seconds once and builds the table with
`d` = DT/2 in seconds.  STRAGE turns it into seconds and then calls SROUTE, which multiplies
by 60 again, so SROUTE works with 60*d.  `otab` is the rated outflow INTERP finds on the
table: O2DT2 = otab*d. -/

/-- With one conversion SROUTE passes on the rated outflow. -/
theorem sroute_single_dt_outflow (term d otab : Rat) (hd : d ≠ 0) :
    (srouteStore term (otab * d) d).qout = otab := by
  unfold srouteStore; grind

/-- With the second conversion it passes on one sixtieth of it. -/
theorem sroute_double_dt_outflow (term d otab : Rat) (hd : d ≠ 0) :
    (srouteStore term (otab * d) (60 * d)).qout = otab / 60 := by
  unfold srouteStore; grind

/-- And the storage moves by 60 times the trapezoid volumes of the step, d*(QINST+QINSTL) in
and d*(QOUST+QOUSTL) out, with QINSTL and QOUSTL the rates of the step before.  (Corrected in
stage 21: these are not what STRA177-178 book, because SROU 56-57 have replaced QINSTL and
QOUSTL before those cards read them; see `booked_after_call` in TStorage.lean.) -/
theorem sroute_double_dt_storage (qinl qin qoul storl d otab : Rat) (hd : d ≠ 0)
    (hpos : 0 ≤ srouteTerm qinl qin qoul storl (60 * d)) :
    (srouteStore (srouteClip (srouteTerm qinl qin qoul storl (60 * d))) (otab * d) (60 * d)).stor - storl
      = 60 * (d * (qin + qinl)
          - d * ((srouteStore (srouteClip (srouteTerm qinl qin qoul storl (60 * d))) (otab * d) (60 * d)).qout
              + qoul)) := by
  have h60 : 60 * d ≠ 0 := by grind
  have b := sroute_balance qinl qin qoul storl (60 * d) (otab * d) h60 hpos
  grind

/-- A basin can only settle where its rated outflow is 60 times the inflow. -/
theorem sroute_double_dt_steady (q storl d otab : Rat) (hd : d ≠ 0)
    (hpos : 0 ≤ srouteTerm q q (otab / 60) storl (60 * d))
    (hs : (srouteStore (srouteClip (srouteTerm q q (otab / 60) storl (60 * d))) (otab * d) (60 * d)).stor = storl) :
    otab = 60 * q := by
  have e := sroute_double_dt_storage q q (otab / 60) storl d otab hd hpos
  have o := sroute_double_dt_outflow (srouteClip (srouteTerm q q (otab / 60) storl (60 * d))) d otab hd
  rw [hs, o] at e
  have h : d * (60 * (2 * q - 2 * (otab / 60))) = 0 := by grind
  have h2 : 60 * (2 * q - 2 * (otab / 60)) = 0 := by
    rcases Rat.mul_eq_zero.mp h with h3 | h3
    · exact absurd h3 hd
    · exact h3
  grind

/-! ## The bypass around the plant (TREA289-297, 320-322)

```
   50   QQIN(1) = QDESYN                                                TREA289
      IF (QQIF .LT. QDESYN)  QQIN(1) = QQIF                             TREA290
        QQOFR = QQIF - QQIN(1)                                          TREA291
        OFACT = QQOFR/QQIF                                              TREA293
        BDOF  = OFACT*BDIF + BDOF                                       TREA295
        BDIN(1) = (1.0-OFACT)*BDIF                                      TREA320
```
-/
def treatThrough (qqif qdesyn : Rat) : Rat := if qqif < qdesyn then qqif else qdesyn
def ofact (qqif qdesyn : Rat) : Rat := (qqif - treatThrough qqif qdesyn) / qqif

/-- Every pound goes either to the plant or over the bypass. -/
theorem treat_split_conserves (bdif f : Rat) : (1 - f) * bdif + f * bdif = bdif := by grind

/-- The bypassed fraction is between 0 and 1. -/
theorem ofact_range (qqif qdesyn : Rat) (hq : 0 < qqif) (hd : 0 ≤ qdesyn) :
    0 ≤ ofact qqif qdesyn ∧ ofact qqif qdesyn ≤ 1 := by
  have hne : qqif ≠ 0 := by grind
  unfold ofact treatThrough
  by_cases hc : qqif < qdesyn
  · rw [if_pos hc]
    have e : (qqif - qqif) / qqif = 0 := by grind
    rw [e]; constructor <;> decide +kernel
  · rw [if_neg hc]
    have c : qqif * ((qqif - qdesyn) / qqif) = qqif - qdesyn := by grind
    generalize (qqif - qdesyn) / qqif = t at *
    constructor
    · by_cases h0 : 0 ≤ t
      · exact h0
      · have p := Rat.mul_pos hq (show 0 < -t by grind)
        grind
    · by_cases h1 : t ≤ 1
      · exact h1
      · have p := Rat.mul_pos hq (show 0 < t - 1 by grind)
        grind

/-! ## The no-flood split ahead of storage (TREA254-264)

```
      IF (DEPTH .LT. DEPMAX)  GO TO 39                                  TREA254
      IF (QQIF .LE. 0.0)  GO TO 39                                      TREA255
        FR2ST      = QOMAX/QQIF                                         TREA256
        QIN(KDT)   = FR2ST*QQIF                                         TREA257
        BODIN(KDT) = FR2ST*BDIF                                         TREA258
        QQOF = (1.0-FR2ST)*QQIF                                         TREA261
        BDOF = (1.0-FR2ST)*BDIF                                         TREA262
```
-/
def fr2st (qomax qqif : Rat) : Rat := qomax / qqif

/-- The split adds up. -/
theorem noflood_split_conserves (qomax qqif x : Rat) :
    fr2st qomax qqif * x + (1 - fr2st qomax qqif) * x = x := by grind

/-- A full basin is sent QOMAX, whatever arrived. -/
theorem noflood_sends_qomax (qomax qqif : Rat) (h : qqif ≠ 0) : fr2st qomax qqif * qqif = qomax := by
  unfold fr2st; grind

/-- No card asks whether the inflow is above QOMAX.  When the basin is full and the inflow is
below QOMAX, the basin is sent more water than arrived and the overflow is negative. -/
theorem noflood_negative_overflow (qomax qqif : Rat) (hq : 0 < qqif) (hm : qqif < qomax) :
    qqif < fr2st qomax qqif * qqif ∧ (1 - fr2st qomax qqif) * qqif < 0 := by
  have hne : qqif ≠ 0 := by grind
  have e := noflood_sends_qomax qomax qqif hne
  constructor
  · rw [e]; exact hm
  · have e2 : (1 - fr2st qomax qqif) * qqif = qqif - fr2st qomax qqif * qqif := by grind
    rw [e2, e]; grind

/-- The loads go the same way: more BOD is sent to the basin than arrived. -/
theorem noflood_load_scaled_up (qomax qqif bdif : Rat) (hq : 0 < qqif) (hm : qqif < qomax)
    (hb : 0 < bdif) : bdif < fr2st qomax qqif * bdif := by
  have hne : qqif ≠ 0 := by grind
  have e := noflood_sends_qomax qomax qqif hne
  generalize fr2st qomax qqif = f at *
  have hf : 1 < f := by
    by_cases h1 : 1 < f
    · exact h1
    · have p := Rat.mul_nonneg (show 0 ≤ 1 - f by grind) (Rat.le_of_lt hq)
      grind
  have p := Rat.mul_pos (show 0 < f - 1 by grind) hb
  grind

/-! ## The clock (TREA194-200)

```
   10   KMIN   = KMIN + DT                                              TREA194
   20 IF (KMIN .LT. 60)  GO TO 30                                       TREA195
        KMIN   = KMIN - 60                                              TREA196
        KHOUR  = KHOUR + 1                                              TREA197
      IF (KHOUR .GT. 23)  KHOUR = KHOUR - 24                            TREA198
      GO TO 20                                                          TREA199
```
`treatClock fuel kmin khour` is the loop at label 20, after KMIN has had DT added. -/
def treatClock : Nat → Nat → Nat → Nat × Nat
  | 0, kmin, khour => (kmin, khour)
  | fuel + 1, kmin, khour =>
      if kmin < 60 then (kmin, khour)
      else treatClock fuel (kmin - 60) (if khour + 1 > 23 then khour + 1 - 24 else khour + 1)

/-- Unlike Transport's clock (stage 11) this one tests `.LT. 60`, and it is right: it ends with
KMIN under 60, KHOUR under 24, and the time of day carried forward exactly. -/
theorem treat_clock_right : ∀ (fuel kmin khour : Nat), khour < 24 → kmin < 60 * (fuel + 1) →
    (treatClock fuel kmin khour).1 < 60 ∧ (treatClock fuel kmin khour).2 < 24
      ∧ ((treatClock fuel kmin khour).2 * 60 + (treatClock fuel kmin khour).1) % 1440
          = (khour * 60 + kmin) % 1440 := by
  intro fuel
  induction fuel with
  | zero =>
    intro kmin khour hh hk
    show kmin < 60 ∧ khour < 24 ∧ (khour * 60 + kmin) % 1440 = (khour * 60 + kmin) % 1440
    omega
  | succ fuel ih =>
    intro kmin khour hh hk
    unfold treatClock
    by_cases hc : kmin < 60
    · rw [if_pos hc]
      show kmin < 60 ∧ khour < 24 ∧ (khour * 60 + kmin) % 1440 = (khour * 60 + kmin) % 1440
      omega
    · rw [if_neg hc]
      by_cases hw : khour + 1 > 23
      · rw [if_pos hw]
        have r := ih (kmin - 60) (khour + 1 - 24) (by omega) (by omega)
        refine ⟨r.1, r.2.1, ?_⟩
        rw [r.2.2]; omega
      · rw [if_neg hw]
        have r := ih (kmin - 60) (khour + 1) (by omega) (by omega)
        refine ⟨r.1, r.2.1, ?_⟩
        rw [r.2.2]; omega

/-- 23:50 plus 25 minutes is 00:15. -/
example : treatClock 3 (50 + 25) 23 = (15, 0) := by decide

end Swmm1
