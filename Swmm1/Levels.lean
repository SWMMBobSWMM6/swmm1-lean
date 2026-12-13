import Swmm1.Sfqual

/-!
# Stage 18. Storage Block: the treatment levels (TREAT, BYPASS, TRLINK, SEDIM, KILL)

Cards: TREA388-396 (bar racks), TREA604-624 (microstrainers), TREA730-749 (chlorine contact
tank), TREA772-775 with BYPASS and TRLINK (the cascade), SEDI 43-76 (sedimentation),
KILL 8-14 (coliform kill; the build names the routine SKILL).
Flows are cfs, DT is minutes, loads are pounds per time step, concentrations mg/l.
-/

namespace Swmm1

/-! ## A level that removes a fraction, and the cascade of levels

Every level ends with OUT = IN - REMOVED, and TRLINK hands OUT to the next level. -/

/-- A removal fraction between 0 and 1 leaves an outflow between nothing and the inflow.
The flotation, fine-screen and sedimentation levels clip their fractions into such a range
(TREA478-481, 518-521, 547-549; SEDI 46-47). -/
theorem removal_fraction_range (e x : Rat) (h0 : 0 ≤ e) (h1 : e ≤ 1) (hx : 0 ≤ x) :
    0 ≤ x - e * x ∧ x - e * x ≤ x := by
  have p1 := Rat.mul_nonneg h0 hx
  have p2 := Rat.mul_nonneg (show 0 ≤ 1 - e by grind) hx
  constructor <;> grind

/-- What leaves the last level, given what enters the first and what each level removes. -/
def cascade (x : Rat) : List Rat → Rat
  | [] => x
  | r :: rs => cascade (x - r) rs

/-- Over any number of levels, what leaves the plant plus everything removed is what entered. -/
theorem plant_conserves (x : Rat) (rs : List Rat) : cascade x rs + sumRat rs = x := by
  induction rs generalizing x with
  | nil => show x + 0 = x; grind
  | cons r rs ih =>
    have e := ih (x - r)
    show cascade (x - r) rs + (r + sumRat rs) = x
    grind

/-! ## Bar racks (TREA388-396)

```
 1200   WARM(1) = 6.0*QQIN(1)*0.646*DT/1440.0                           TREA388
        SSRM(1) = WARM(1)*50.0*0.15                                     TREA391
        BDRM(1) = 0.05*SSRM(1)                                          TREA392
        SSOU(1) = SSIN(1) - SSRM(1)                                     TREA396
```
-/
def barWarm (qqin dt : Rat) : Rat := 6 * qqin * (646 / 1000) * dt / 1440
def barSsrm (qqin dt : Rat) : Rat := barWarm qqin dt * 50 * (15 / 100)

/-- Pounds entering in a step at `sc` mg/l (TREA300-302 and 324: WAIN = QQIN*DT*60,
mg/l = 16050 lb/cu ft). -/
def loadLb (sc qqin dt : Rat) : Rat := sc * (qqin * dt * 60) / 16050

/-- The screenings are 6 cu ft per million gallons whatever the water carries.  That is
this many mg/l of suspended solids: 5.40. -/
def barSSmin : Rat := 16050 * 6 * (646 / 1000) * 50 * (15 / 100) / (1440 * 60)

theorem bar_rack_threshold_value : barSSmin = 34561 / 6400 := by decide +kernel

/-- Below 5.40 mg/l the bar racks remove more solids than arrive and SSOU is negative. -/
theorem bar_rack_negative (sc qqin dt : Rat) (hq : 0 < qqin) (hd : 0 < dt) (h : sc < barSSmin) :
    loadLb sc qqin dt - barSsrm qqin dt < 0 := by
  have e : barSSmin = 34561 / 6400 := bar_rack_threshold_value
  rw [e] at h
  have p := Rat.mul_pos (show (0 : Rat) < 2 / 535 by decide +kernel)
    (Rat.mul_pos (Rat.mul_pos hq hd) (show 0 < 34561 / 6400 - sc by grind))
  have key : loadLb sc qqin dt - barSsrm qqin dt
      = -(2 / 535 * (qqin * dt * (34561 / 6400 - sc))) := by
    unfold loadLb barSsrm barWarm; grind
  rw [key]
  generalize 2 / 535 * (qqin * dt * (34561 / 6400 - sc)) = a at *
  grind

/-! ## Microstrainers (TREA604-624)

```
      IF (SCIN(4) .LE. 70.0)  SCRM1 = SCIN(4)*SCIN(4)/140.0             TREA607
      IF (SCIN(4) .GT. 70.0)  SCRM1 = SCIN(4) - 35.0                    TREA608
        GPMSF  = 10000.0*FMS/SCRM1                                      TREA609
        QQRM(4)= 0.10*NMS                                               TREA614
        QQOU(4)= QQIN(4) - QQRM(4)                                      TREA615
```
-/
def msRemoved (sc : Rat) : Rat := if sc ≤ 70 then sc * sc / 140 else sc - 35

/-- The strained water carries between nothing and 35 mg/l. -/
theorem ms_effluent_range (sc : Rat) (h : 0 ≤ sc) :
    0 ≤ sc - msRemoved sc ∧ sc - msRemoved sc ≤ 35 := by
  unfold msRemoved
  by_cases hc : sc ≤ 70
  · rw [if_pos hc]
    have i140 : (0 : Rat) ≤ 1 / 140 := by decide +kernel
    have p1 := Rat.mul_nonneg (Rat.mul_nonneg h (show 0 ≤ 140 - sc by grind)) i140
    have p2 := Rat.mul_nonneg
      (Rat.mul_nonneg (show 0 ≤ 70 - sc by grind) (show 0 ≤ 70 - sc by grind)) i140
    have e1 : sc - sc * sc / 140 = sc * (140 - sc) * (1 / 140) := by grind
    have e2 : 35 - (sc - sc * sc / 140) = (70 - sc) * (70 - sc) * (1 / 140) := by grind
    rw [← e1] at p1
    rw [← e2] at p2
    generalize sc - sc * sc / 140 = x at *
    constructor <;> grind
  · rw [if_neg hc]; constructor <;> grind

/-- With no solids in the inflow SCRM1 is zero, and TREA609 divides by it. -/
theorem ms_rate_divisor_zero : msRemoved 0 = 0 := by decide +kernel

def msQqou (qqin nms : Rat) : Rat := qqin - (10 / 100) * nms

/-- The backwash is 0.10 cfs per strainer whatever the inflow, so an inflow below that leaves
the level as a negative flow. -/
theorem ms_negative_outflow (qqin nms : Rat) (h : qqin < (10 / 100) * nms) : msQqou qqin nms < 0 := by
  unfold msQqou; grind

/-! ## Chlorine contact tank (TREA730-739)

```
 7200   CL2DEM = BCIN(7)/10.0                                           TREA730
      IF (CL2DEM .LT.  6.0)  CL2DEM =  6.0                              TREA731
      IF (CL2DEM .GT. 25.0)  CL2DEM = 25.0                              TREA732
        BCREDU  = 2.0*CL2DEM                                            TREA737
      IF (BCREDU .GT. BCIN(7))  BCREDU = 0.50*BCIN(7)                   TREA738
        BCOU(7) = BCIN(7) - BCREDU                                      TREA739
```
-/
def cl2dem (b : Rat) : Rat := if b / 10 < 6 then 6 else if b / 10 > 25 then 25 else b / 10
def cl2Bcou (b : Rat) : Rat := if 2 * cl2dem b > b then b - 1 / 2 * b else b - 2 * cl2dem b

/-- The BOD leaving the tank is between nothing and what entered. -/
theorem cl2_bcou_range (b : Rat) (h : 0 ≤ b) : 0 ≤ cl2Bcou b ∧ cl2Bcou b ≤ b := by
  unfold cl2Bcou cl2dem
  have e10 : b = 10 * (b / 10) := by grind
  have hh : b - 1 / 2 * b = 5 * (b / 10) := by grind
  rw [hh]
  generalize b / 10 = t at *
  by_cases h1 : t < 6
  · rw [if_pos h1]
    by_cases h2 : 2 * (6 : Rat) > b
    · rw [if_pos h2]; constructor <;> grind
    · rw [if_neg h2]; constructor <;> grind
  · rw [if_neg h1]
    by_cases h3 : t > 25
    · rw [if_pos h3]
      by_cases h2 : 2 * (25 : Rat) > b
      · rw [if_pos h2]; constructor <;> grind
      · rw [if_neg h2]; constructor <;> grind
    · rw [if_neg h3]
      by_cases h2 : 2 * t > b
      · rw [if_pos h2]; constructor <;> grind
      · rw [if_neg h2]; constructor <;> grind

/-- Under 12 mg/l the tank halves the BOD. -/
theorem cl2_below_12 (b : Rat) (h : b < 12) : cl2Bcou b = b / 2 := by
  unfold cl2Bcou cl2dem
  have e10 : b = 10 * (b / 10) := by grind
  have e2 : b / 2 = 5 * (b / 10) := by grind
  have hh : b - 1 / 2 * b = 5 * (b / 10) := by grind
  rw [hh, e2]
  generalize b / 10 = t at *
  have h1 : t < 6 := by grind
  rw [if_pos h1]
  have h2 : 2 * (6 : Rat) > b := by grind
  rw [if_pos h2]

/-- From 12 to 60 mg/l it takes off 12 mg/l. -/
theorem cl2_from_12 (b : Rat) (h : 12 ≤ b) (h60 : b < 60) : cl2Bcou b = b - 12 := by
  unfold cl2Bcou cl2dem
  have e10 : b = 10 * (b / 10) := by grind
  generalize b / 10 = t at *
  have h1 : t < 6 := by grind
  rw [if_pos h1]
  have h2 : ¬ 2 * (6 : Rat) > b := by grind
  rw [if_neg h2]; grind

/-- So the outflow is not monotone: 11.9 mg/l in gives 5.95 out, 12 mg/l in gives none. -/
theorem cl2_not_monotone : cl2Bcou 12 < cl2Bcou (119 / 10) := by decide +kernel

example : cl2Bcou 12 = 0 := by decide +kernel
example : cl2Bcou (119 / 10) = 119 / 20 := by decide +kernel

/-! ## Coliform kill (KILL 8-14)

```
        QKILL = CONVOL/(15.0*60.0)                                      KILL  8
      IF (QKILL .GT. QQIN)  QKILL = QQIN                                KILL  9
        F     = QKILL/QQIN                                              KILL 10
        CCIN  = CCIN*SCIN/SCIF                                          KILL 12
        CCTR  = CCIN*0.001                                              KILL 13
        CCOU  = F*CCTR + (1.0-F)*CCIN                                   KILL 14
```
CCIN is an argument, so KILL 12 changes the caller's CCIN. -/
def killF (convol qqin : Rat) : Rat := (if convol / 900 > qqin then qqin else convol / 900) / qqin

structure KillOut where
  ccin : Rat
  ccou : Rat

def kill (convol scif scin qqin ccin : Rat) : KillOut :=
  { ccin := ccin * scin / scif,
    ccou := killF convol qqin * (ccin * scin / scif * (1 / 1000))
            + (1 - killF convol qqin) * (ccin * scin / scif) }

/-- The dosed fraction is between 0 and 1. -/
theorem killF_range (convol qqin : Rat) (hv : 0 ≤ convol) (hq : 0 < qqin) :
    0 ≤ killF convol qqin ∧ killF convol qqin ≤ 1 := by
  have hne : qqin ≠ 0 := by grind
  unfold killF
  by_cases hc : convol / 900 > qqin
  · rw [if_pos hc]
    have e : qqin / qqin = 1 := by grind
    rw [e]; constructor <;> decide +kernel
  · rw [if_neg hc]
    have h9 : 0 ≤ convol / 900 := by
      have p := Rat.mul_nonneg hv (show (0 : Rat) ≤ 1 / 900 by decide +kernel)
      have e : convol / 900 = convol * (1 / 900) := by grind
      rw [e]; exact p
    generalize convol / 900 = k at *
    have c : qqin * (k / qqin) = k := by grind
    generalize k / qqin = t at *
    constructor
    · by_cases h0 : 0 ≤ t
      · exact h0
      · have p := Rat.mul_pos hq (show 0 < -t by grind)
        grind
    · by_cases h1 : t ≤ 1
      · exact h1
      · have p := Rat.mul_pos hq (show 0 < t - 1 by grind)
        grind

/-- A second call starts from the CCIN the first call left and overwrites CCOU, so the kill
of the first chlorination is lost: the result does not depend on the first tank's volume `v1`. -/
theorem kill_twice_forgets_first (v1 v2 scif s3 s7 q3 q7 c : Rat) :
    (kill v2 scif s7 q7 (kill v1 scif s3 q3 c).ccin).ccou
      = (killF v2 q7 * (1 / 1000) + (1 - killF v2 q7)) * (c * s3 / scif * s7 / scif) := by
  unfold kill
  generalize killF v2 q7 = f
  grind

/-! ## Sedimentation (SEDI 58-76)

```
        QQRM(3) = SSRM(3)*20.0/(8.35*DT*449.0)                          SEDI 58
 3810 IF (QQRM(3) .LT. 0.1)  QQRM(3) = 0.1                              SEDI 60
        QQOU(3) = QQIN(3) - QQRM(3)                                     SEDI 63
 3820 IF (QQRM(3) .LT. 0.1 .AND. DEPTH .NE. 0.0)  QQRM(3) = 0.1         SEDI 65
      IF (DEPTH .EQ. 0.0)  QQRM(3) = 0.0                                SEDI 66
      IF (QQOU(3) .LT. 0.0)  QQOU(3) = 0.0                              SEDI 71
C                   MASS BALANCE INEXACT IN THIS CASE                   SEDI 72
 3850   SCRM(3) = SSRM(3)/(QQRM(3)*FACTOR)                              SEDI 73
        SCOU(3) = SSOU(3)/(QQOU(3)*FACTOR)                              SEDI 75
```
-/
def sedSludge1 (q : Rat) : Rat := if q < 1 / 10 then 1 / 10 else q
def sedSludge2 (q depth : Rat) : Rat := if depth = 0 then 0 else if q < 1 / 10 then 1 / 10 else q

/-- Separate tanks (ISTOR = 1): the sludge flow is at least 0.1 cfs, so an inflow below
0.1 cfs leaves as a negative flow.  SEDI 60-63 has no test. -/
theorem sedim_negative_outflow (qqin sludge : Rat) (h : qqin < 1 / 10) :
    qqin - sedSludge1 sludge < 0 := by
  unfold sedSludge1
  split <;> grind

/-- Sedimentation in the storage basin (ISTOR = 2): when the basin is empty SEDI 66 sets the
sludge flow to zero, and SEDI 73-74 then divide by it. -/
theorem sedim_empty_basin_zero_divisor (q factor : Rat) : sedSludge2 q 0 * factor = 0 := by
  unfold sedSludge2
  have h : (0 : Rat) = 0 := rfl
  rw [if_pos h]; grind

/-! ## Three constants for one conversion

mg/l = 16050 lb/cu ft (TREA301); CONVER = 1000000/(DT*60*62.4) (STOR 77);
FACTOR = 0.646*8.35*DT/1440 (SEDI 48, TREA619). -/

/-- 16050 and CONVER differ by 0.152 percent. -/
theorem conversion_16050_vs_conver : (16050 : Rat) * (624 / 10) / 1000000 = 100152 / 100000 := by
  decide +kernel

/-- 16050 and FACTOR differ by a little over 0.2 percent. -/
theorem conversion_16050_vs_factor :
    (1002 : Rat) / 1000 < 16050 * (646 / 1000) * (835 / 100) / 86400 := by decide +kernel

end Swmm1
