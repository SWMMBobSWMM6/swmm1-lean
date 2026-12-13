import Swmm1.Plugs
import Swmm1.Treat

/-!
# Stage 21. Transport Block: the internal storage element (TSTORG, TSROUT, TPLUGS, TSTRDT)

Cards: TSRO 39-83 (routing), TSTR301-308 and 372-383 (the routing tables), TSTO 85-155 (the
pumped outlet), TSTO158 and 187-201 (the gravity outlet and the plug volumes), TPLU 36-46,
ROUT224-254 (the call from ROUTE and what is passed downstream).  The same cards stand in the
Storage Block as SROUTE, STRDAT, STRAGE and PLUGS, so several statements here hold for both.
-/

namespace Swmm1

/-! ## One time step, in seconds

```
 4100   DT2    = 0.5*DT                                                 TSTR301
        AO2DT2(KSTOR,II) = QOUT*DT2                                     TSTR307
 4150   ATERM(KSTOR,II)  = QOUT*DT2 + STOR                              TSTR308
        DT2    = DT/2.0                                                 TSRO 46
        STOR  = TERM - O2DT2                                            TSRO 65
        QOUST = O2DT2/DT2                                               TSRO 66
```
TSTRDT, TSTORG, TSROUT and TPLUGS hold no card that rescales DT.  All four read the DT of
Transport's blank COMMON, in seconds. -/

/-- The table is built with 0.5*DT and read back with DT/2: the rated outflow comes back. -/
theorem tsrout_outflow_rated (term dt otab : Rat) (hdt : dt ≠ 0) :
    (srouteStore term (otab * (1 / 2 * dt)) (dt / 2)).qout = otab := by
  unfold srouteStore; grind

/-- TSRO 48-66: the storage moves by the trapezoid inflow volume minus the trapezoid outflow
volume (no reset at TSRO 53). -/
theorem tsrout_storage_step (qinl qin qoul storl dt o2dt2 : Rat) (hdt : dt ≠ 0)
    (hpos : 0 ≤ srouteTerm qinl qin qoul storl (dt / 2)) :
    (srouteStore (srouteClip (srouteTerm qinl qin qoul storl (dt / 2))) o2dt2 (dt / 2)).stor
      = storl + 1 / 2 * (qin + qinl) * dt
          - 1 / 2 * ((srouteStore (srouteClip (srouteTerm qinl qin qoul storl (dt / 2))) o2dt2 (dt / 2)).qout
              + qoul) * dt :=
  strage_storage_step qinl qin qoul storl dt o2dt2 hdt hpos

/-! ## The plug volumes are booked after the call

```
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
QINSTL and QOUSTL are in COMMON.  The routing routine has replaced them with this step's rates
before the trapezoid cards read them. -/

/-- TSTO198 / STRA177 as written. -/
def bookVol (q ql dt : Rat) : Rat := 1 / 2 * (q + ql) * dt

/-- With QINSTL already equal to QINST the card books the end-of-step rate times DT. -/
theorem booked_after_call (q dt : Rat) : bookVol q q dt = q * dt := by
  unfold bookVol; grind

/-- It differs from the trapezoid the routing used by half a step of the change in rate. -/
theorem booked_minus_trapezoid (q qprev dt : Rat) :
    bookVol q q dt - bookVol q qprev dt = 1 / 2 * dt * (q - qprev) := by
  unfold bookVol; grind

/-- CUMIN (or CUMOUT) as the cards add it up: `first` on step 1 (TSTO188-191), then the
end-of-step rate times DT.  `q 0` is the rate at the end of step 1. -/
def cumBooked (first : Rat) (q : Nat → Rat) (dt : Rat) : Nat → Rat
  | 0 => first
  | n + 1 => cumBooked first q dt n + bookVol (q (n + 1)) (q (n + 1)) dt

/-- The same total with the trapezoid volumes the routing used. -/
def cumTrap (first : Rat) (q : Nat → Rat) (dt : Rat) : Nat → Rat
  | 0 => first
  | n + 1 => cumTrap first q dt n + bookVol (q (n + 1)) (q n) dt

/-- The differences telescope: the cumulative total is off by half a step of the change in
rate since step 1, however long the run. -/
theorem cum_booked_gap (first : Rat) (q : Nat → Rat) (dt : Rat) (n : Nat) :
    cumBooked first q dt n - cumTrap first q dt n = 1 / 2 * dt * (q n - q 0) := by
  induction n with
  | zero => show first - first = 1 / 2 * dt * (q 0 - q 0); grind
  | succ k ih =>
    show cumBooked first q dt k + bookVol (q (k + 1)) (q (k + 1)) dt
        - (cumTrap first q dt k + bookVol (q (k + 1)) (q k) dt) = 1 / 2 * dt * (q (k + 1) - q 0)
    have e := booked_minus_trapezoid (q (k + 1)) (q k) dt
    grind

/-- So the printed ledger CUMIN - CUMOUT does not equal the change in storage.  The gap is
half a step of the change in (inflow - outflow) since step 1. -/
theorem ledger_gap (fi fo : Rat) (qi qo : Nat → Rat) (dt : Rat) (n : Nat) :
    (cumBooked fi qi dt n - cumBooked fo qo dt n) - (cumTrap fi qi dt n - cumTrap fo qo dt n)
      = 1 / 2 * dt * ((qi n - qi 0) - (qo n - qo 0)) := by
  have a := cum_booked_gap fi qi dt n
  have b := cum_booked_gap fo qo dt n
  grind

/-! ## The pumped outlet keeps an exact ledger

```
 2100   VOLIN(KSTOR,KTSTEP) = 0.5*DT*(QINSTL(KSTOR) + QINST)            TSTO 96
        STORZ  = STORL(KSTOR) + VOLIN(KSTOR,KTSTEP) - VOLOUZ            TSTO 98
        STOR   = STORL(KSTOR) + VOLIN(KSTOR,KTSTEP)-VOLOUT(KSTOR,KTSTEP)TSTO138
        CUMIN(KSTOR)  = CUMIN(KSTOR) + VOLIN(KSTOR,KTSTEP)              TSTO146
        CUMOUT(KSTOR) = CUMOUT(KSTOR) + VOLOUT(KSTOR,KTSTEP)            TSTO147
        QINSTL(KSTOR) = QINST                                           TSTO148
```
Here the volumes are booked before QINSTL is replaced. -/

def pumpStor (storo : Rat) (vin vout : Nat → Rat) : Nat → Rat
  | 0 => storo
  | n + 1 => pumpStor storo vin vout n + vin n - vout n

def cumVol (v : Nat → Rat) : Nat → Rat
  | 0 => 0
  | n + 1 => cumVol v n + v n

theorem pumped_ledger_exact (storo : Rat) (vin vout : Nat → Rat) (n : Nat) :
    pumpStor storo vin vout n = storo + cumVol vin n - cumVol vout n := by
  induction n with
  | zero => show storo = storo + 0 - 0; grind
  | succ k ih =>
    show pumpStor storo vin vout k + vin k - vout k
        = storo + (cumVol vin k + vin k) - (cumVol vout k + vout k)
    grind

/-! ## TPLUGS carries the PLUG 30 offset

```
 1000   SUM    = SUM + VOLIN(KSTOR,LP)                                  TPLU 42
        SUM1= SUM + VOKK - VIKK                                         TPLU 42A
        BACK = SUM1 - STOR                                              TPLU 43
```
TPLUGS is PLUGS card for card (two integer names changed, no DT cards).  TSTORG passes the
storage at the end of the step (TSTO138 or TSRO 65). -/

/-- For the pumped outlet BACK is too large by VOLOUT - VOLIN of the step, as in finding 38. -/
theorem tplugs_back_pumped (sumLP vokk vikk storl : Rat) :
    plugBack sumLP vokk vikk (storl + vikk - vokk)
      = plugGone sumLP (storl + vikk - vokk) + (vokk - vikk) :=
  back_off_with_end_storage sumLP vokk vikk (storl + vikk - vokk)

/-! ## Two outlets (ISTOUT = 9)

```
      IF (DD.GT.0.0) QOUT=QOUT+CDAOUT*SQRT(64.4*DD)                     TSTR378
      OUT1(KSTOR,II) = QOUT*DT2                                         TSTR379
      IF (H.GT.0.0) QOUT=QOUT+WEIRL*3.33*H*SQRT(H)                      TSTR381
      AO2DT2(KSTOR,II) = QOUT*DT2                                       TSTR382
      QO1(M) = O2DT2/DT2                                                TSRO 76
      QO2(M) = QOUST-QO1(M)                                             TSRO 77
```
-/

/-- The orifice flow and the weir flow add up to the routed outflow. -/
theorem two_outlets_add (qoust qo1 : Rat) : qo1 + (qoust - qo1) = qoust := by grind

/-- The orifice table is nowhere above the total table (TSTR381 only adds), both are read at
the same TERM, so the weir share QO2 is never negative. -/
theorem weir_share_nonneg (x0 x1 a0 a1 b0 b1 xe dt2 : Rat) (hx : x0 < x1) (h0 : x0 ≤ xe)
    (h1 : xe ≤ x1) (ha : a0 ≤ b0) (hb : a1 ≤ b1) (hd : 0 < dt2) :
    0 ≤ lerp x0 b0 x1 b1 xe / dt2 - lerp x0 a0 x1 a1 xe / dt2 := by
  have hpos : 0 < x1 - x0 := by grind
  have hne : x1 - x0 ≠ 0 := by grind
  have hdne : dt2 ≠ 0 := by grind
  have e : lerp x0 b0 x1 b1 xe / dt2 - lerp x0 a0 x1 a1 xe / dt2
      = ((b0 - a0) * (x1 - xe) + (b1 - a1) * (xe - x0)) * ((x1 - x0)⁻¹ * dt2⁻¹) := by
    unfold lerp
    rw [Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def]
    grind
  rw [e]
  have p1 := Rat.mul_nonneg (by grind : 0 ≤ b0 - a0) (by grind : 0 ≤ x1 - xe)
  have p2 := Rat.mul_nonneg (by grind : 0 ≤ b1 - a1) (by grind : 0 ≤ xe - x0)
  have i1 : 0 ≤ (x1 - x0)⁻¹ := Rat.le_of_lt (Rat.inv_pos.mpr hpos)
  have i2 : 0 ≤ dt2⁻¹ := Rat.le_of_lt (Rat.inv_pos.mpr hd)
  exact Rat.mul_nonneg (by grind) (Rat.mul_nonneg i1 i2)

/-! ## The pump: the fraction of the step it runs

```
 2200   FON    = (DEPTHZ - DSTART(KSTOR))/(DEPTHZ - DEPTHL(KSTOR))      TSTO129
        QOUST  = QPUMP(KSTOR)                                           TSTO130
 2300   FON    = (DEPTHL(KSTOR) - DSTOP(KSTOR))/(DEPTHL(KSTOR) - DEPTHZ)TSTO133
        QOUST  = 0.0                                                    TSTO134
 2400 IF (FON .LT. 0.0)  GO TO 8100                                     TSTO136
        VOLOUT(KSTOR,KTSTEP) = FON*DT*QPUMP(KSTOR)                      TSTO137
```
DEPTHL is the depth at the start of the step, DEPTHZ the depth the step would reach with the
pump left as it was. -/

def fonStart (depthz dstart depthl : Rat) : Rat := (depthz - dstart) / (depthz - depthl)
def fonStop (depthl dstop depthz : Rat) : Rat := (depthl - dstop) / (depthl - depthz)

/-- Starting from at or below the start level, the pump runs a fraction between 0 and 1. -/
theorem fon_start_range (depthz dstart depthl : Rat) (hl : depthl ≤ dstart) (hz : dstart < depthz) :
    0 < fonStart depthz dstart depthl ∧ fonStart depthz dstart depthl ≤ 1 := by
  have hd : 0 < depthz - depthl := by grind
  have hi := Rat.inv_pos.mpr hd
  have hne : depthz - depthl ≠ 0 := by grind
  unfold fonStart
  rw [Rat.div_def]
  constructor
  · exact Rat.mul_pos (by grind) hi
  · have p := Rat.mul_nonneg (by grind : 0 ≤ dstart - depthl) (Rat.le_of_lt hi)
    have e : (depthz - dstart) * (depthz - depthl)⁻¹ = 1 - (dstart - depthl) * (depthz - depthl)⁻¹ := by
      grind
    rw [e]; grind

/-- The only test is FON < 0.  With the pump off and the water already above the start level
(an initial storage above DSTART with QOUTO = 0 does it) FON is above 1, and the step takes out
more than the pump can move. -/
theorem fon_start_over_one (depthz dstart depthl : Rat) (hs : dstart < depthl) (hz : depthl < depthz) :
    1 < fonStart depthz dstart depthl := by
  have hd : 0 < depthz - depthl := by grind
  have hi := Rat.inv_pos.mpr hd
  have hne : depthz - depthl ≠ 0 := by grind
  have p := Rat.mul_pos (by grind : 0 < depthl - dstart) hi
  have e : fonStart depthz dstart depthl = 1 + (depthl - dstart) * (depthz - depthl)⁻¹ := by
    unfold fonStart
    rw [Rat.div_def]
    grind
  rw [e]; grind

/-- Initial depth 5 ft, start level 3 ft, pump off, the step would reach 5.5 ft: FON = 5. -/
example : fonStart (11 / 2) 3 5 = 5 := by decide +kernel

/-- Stopping from at or above the stop level, the pump runs a fraction in [0, 1). -/
theorem fon_stop_range (depthl dstop depthz : Rat) (h1 : depthz < dstop) (h2 : dstop ≤ depthl) :
    0 ≤ fonStop depthl dstop depthz ∧ fonStop depthl dstop depthz < 1 := by
  have hd : 0 < depthl - depthz := by grind
  have hi := Rat.inv_pos.mpr hd
  have hne : depthl - depthz ≠ 0 := by grind
  unfold fonStop
  rw [Rat.div_def]
  constructor
  · exact Rat.mul_nonneg (by grind) (Rat.le_of_lt hi)
  · have p := Rat.mul_pos (by grind : 0 < dstop - depthz) hi
    have e : (depthl - dstop) * (depthl - depthz)⁻¹ = 1 - (dstop - depthz) * (depthl - depthz)⁻¹ := by
      grind
    rw [e]; grind

/-- With the pump on, the water below the stop level and rising, FON is again above 1. -/
theorem fon_stop_over_one (depthl dstop depthz : Rat) (h1 : depthl < depthz) (h2 : depthz < dstop) :
    1 < fonStop depthl dstop depthz := by
  have hd : 0 < depthz - depthl := by grind
  have hi := Rat.inv_pos.mpr hd
  have hne : depthz - depthl ≠ 0 := by grind
  have hne2 : depthl - depthz ≠ 0 := by grind
  have p := Rat.mul_pos (by grind : 0 < dstop - depthz) hi
  have e : fonStop depthl dstop depthz = 1 + (dstop - depthz) * (depthz - depthl)⁻¹ := by
    unfold fonStop
    rw [Rat.div_def]
    grind
  rw [e]; grind

example : fonStop 1 3 2 = 2 := by decide +kernel

/-- With the pump on, the water below the stop level and falling, FON is negative and the run
is flagged at TSTO136. -/
theorem fon_stop_negative (depthl dstop depthz : Rat) (h1 : depthz < depthl) (h2 : depthl < dstop) :
    fonStop depthl dstop depthz < 0 := by
  have hd : 0 < depthl - depthz := by grind
  have hi := Rat.inv_pos.mpr hd
  have p := Rat.mul_pos (by grind : 0 < dstop - depthl) hi
  have e : fonStop depthl dstop depthz = -((dstop - depthl) * (depthl - depthz)⁻¹) := by
    unfold fonStop
    rw [Rat.div_def]
    grind
  rw [e]; grind

/-- So a pump that is running with the water already below the stop level cannot be stopped
with a fraction between 0 and 1, whichever way the water moves. -/
theorem pump_on_below_stop_level (depthl dstop depthz : Rat) (hl : depthl < dstop) (hz : depthz < dstop)
    (hne : depthz ≠ depthl) :
    fonStop depthl dstop depthz < 0 ∨ 1 < fonStop depthl dstop depthz := by
  by_cases h : depthz < depthl
  · exact Or.inl (fon_stop_negative depthl dstop depthz h hl)
  · exact Or.inr (fon_stop_over_one depthl dstop depthz (by grind) hz)

/-! ## The cards marked temporary (TSTO105-114, STRA 88-97)

```
C   ***             THE FOLLOWING STATEMENTS, ABOVE 2150, ARE TEMPORARY TSTO105
      IF (QINST .GT. QPUMP(KSTOR) .AND. QOUSTL(KSTOR) .EQ. 0.0)         TSTO109
     *  GO TO 2120                                                      TSTO110
 2120   FON    = (QINST-QPUMP(KSTOR))/(QINST-QINSTL(KSTOR))             TSTO112
        DSTART(KSTOR) = DEPTHZ*(1.0-FON) + FON*DEPTHL(KSTOR)            TSTO113
 2150 IF (QOUSTL(KSTOR) .EQ. 0.0 .AND. DEPTHZ .GT. DSTART(KSTOR))       TSTO119
     *  GO TO 2200                                                      TSTO120
```
-/

def tempFon (qinst qpump qinstl : Rat) : Rat := (qinst - qpump) / (qinst - qinstl)
def newDstart (depthz depthl fon : Rat) : Rat := depthz * (1 - fon) + fon * depthl

/-- On the step the inflow rises through QPUMP the fraction is between 0 and 1. -/
theorem temp_fon_range (qinst qpump qinstl : Rat) (h0 : qinstl ≤ qpump) (h1 : qpump < qinst) :
    0 < tempFon qinst qpump qinstl ∧ tempFon qinst qpump qinstl ≤ 1 := by
  have hd : 0 < qinst - qinstl := by grind
  have hi := Rat.inv_pos.mpr hd
  have hne : qinst - qinstl ≠ 0 := by grind
  unfold tempFon
  rw [Rat.div_def]
  constructor
  · exact Rat.mul_pos (by grind) hi
  · have p := Rat.mul_nonneg (by grind : 0 ≤ qpump - qinstl) (Rat.le_of_lt hi)
    have e : (qinst - qpump) * (qinst - qinstl)⁻¹ = 1 - (qpump - qinstl) * (qinst - qinstl)⁻¹ := by
      grind
    rw [e]; grind

/-- The start level the user gave is replaced by one below the depth the step reaches, so the
test at TSTO119 passes and the pump starts on that step.  The DSTART of the data card does not
appear in the statement: it plays no part. -/
theorem temp_start_fires (depthz depthl f : Rat) (hf : 0 < f) (hd : depthl < depthz) :
    newDstart depthz depthl f < depthz := by
  have p := Rat.mul_pos hf (by grind : 0 < depthz - depthl)
  have e : newDstart depthz depthl f = depthz - f * (depthz - depthl) := by
    unfold newDstart; grind
  rw [e]; grind

/-- And TSTO129 then gives back the same fraction: the pump is run for the part of the step
during which the inflow was above QPUMP. -/
theorem new_dstart_same_fon (depthz depthl f : Rat) (hz : depthz ≠ depthl) :
    fonStart depthz (newDstart depthz depthl f) depthl = f := by
  have hne : depthz - depthl ≠ 0 := by grind
  unfold fonStart newDstart
  rw [Rat.div_def]
  have e : (depthz - (depthz * (1 - f) + f * depthl)) = f * (depthz - depthl) := by grind
  rw [e]
  grind

/-! ## One pump cycle: what the basin gives up and what goes downstream

```
        VOLOUT(KSTOR,KTSTEP) = FON*DT*QPUMP(KSTOR)                      TSTO137
        VOLOUZ = DT*QOUSTL(KSTOR)                                       TSTO 97
        VOLOUT(KSTOR,KTSTEP) = VOLOUZ                                   TSTO124
        QO(M) = QOUST                                                   ROUT247
```
A cycle is a start step (fraction `f1`), `n` full steps and a stop step (fraction `f2`). -/

/-- Volume the basin gives up over the cycle (TSTO137, 124, 137). -/
def cycleBasin (f1 f2 : Rat) (n : Nat) (qp dt : Rat) : Rat :=
  f1 * dt * qp + (n : Rat) * (dt * qp) + f2 * dt * qp

/-- Volume of the hydrograph ROUTE passes on: QPUMP at the end of the start step and of each
full step, zero at the end of the stop step. -/
def cycleDown (n : Nat) (qp dt : Rat) : Rat := ((n : Rat) + 1) * (qp * dt)

/-- The trapezoid rule over the cycle gives the same downstream volume as the step sum. -/
theorem pump_cycle_trapezoid (n : Nat) (qp dt : Rat) :
    1 / 2 * (0 + qp) * dt + (n : Rat) * (1 / 2 * (qp + qp) * dt) + 1 / 2 * (qp + 0) * dt
      = cycleDown n qp dt := by
  unfold cycleDown
  generalize (n : Rat) = m
  grind

/-- Downstream receives (1 - f1 - f2) pump-steps more than the basin gave up. -/
theorem pump_cycle_gap (f1 f2 : Rat) (n : Nat) (qp dt : Rat) :
    cycleDown n qp dt - cycleBasin f1 f2 n qp dt = (1 - f1 - f2) * (qp * dt) := by
  unfold cycleDown cycleBasin
  generalize (n : Rat) = m
  grind

/-- The two agree only when the two fractions add up to one step. -/
theorem pump_cycle_balanced_iff (f1 f2 : Rat) (n : Nat) (qp dt : Rat) (h : qp * dt ≠ 0) :
    cycleDown n qp dt = cycleBasin f1 f2 n qp dt ↔ f1 + f2 = 1 := by
  have g := pump_cycle_gap f1 f2 n qp dt
  constructor
  · intro e
    have z : (1 - f1 - f2) * (qp * dt) = 0 := by grind
    rcases Rat.mul_eq_zero.mp z with a | b
    · grind
    · exact absurd b h
  · intro e
    have z : (1 - f1 - f2) * (qp * dt) = 0 := by
      have y : 1 - f1 - f2 = 0 := by grind
      rw [y]; grind
    grind

/-! ## The pollutant released on the step the pump stops

```
      IF (VOLOUT(KSTOR,KTSTEP) .LE. 0.0)  GO TO 4200                    TSTO204
 4150   SSOUT  = SSOUT  +  SSIN(KSTOR,KP)*FRAC(KP)                      TSTO225
 4300   SBOD(KSTOR)   = SBOD(KSTOR) - BODOUT + BODIN(KSTOR,KTSTEP)      TSTO248
        QO(M) = QOUST                                                   ROUT247
      IF(QO(M).GT.0.0) GO TO 440                                        ROUT248
      CPOLL(M,2,2,1)=0.0                                                ROUT249
  440   CPOLL(M,2,2,1) = BODOUT/(QO(M)*DT)                              ROUT252
```
BODOUT is in pounds; Transport carries a concentration times a flow. -/

/-- ROUT248-252. -/
def routConc (bodout qo dt : Rat) : Rat := if qo > 0 then bodout / (qo * dt) else 0

/-- Pounds the next element receives over the step. -/
def passedOn (bodout qo dt : Rat) : Rat := routConc bodout qo dt * (qo * dt)

/-- With an outflow at the end of the step every pound is passed on. -/
theorem passed_all (bodout qo dt : Rat) (hq : 0 < qo) (hdt : dt ≠ 0) :
    passedOn bodout qo dt = bodout := by
  have hne : qo * dt ≠ 0 := by
    intro z
    rcases Rat.mul_eq_zero.mp z with a | b
    · grind
    · exact hdt b
  unfold passedOn routConc
  rw [if_pos hq]
  grind

/-- On the step the pump stops QOUST is zero (TSTO134) while VOLOUT is FON*DT*QPUMP, so TPLUGS
releases BODOUT pounds, TSTO248 takes them off the reservoir, and nothing is passed on. -/
theorem passed_none_when_pump_stops (bodout dt : Rat) : passedOn bodout 0 dt = 0 := by
  unfold passedOn routConc
  have h : ¬ ((0 : Rat) > 0) := by grind
  rw [if_neg h]
  grind

end Swmm1
