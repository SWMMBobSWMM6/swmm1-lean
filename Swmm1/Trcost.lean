import Swmm1.TStorage

/-!
# Stage 31. Storage Block: the treatment cost summary TRCOST, and the pump-start cards followed up

TRCOST prices the seven levels of the treatment plant: the installed equipment, the land, their
yearly charges, and what a storm costs in chlorine, chemicals and other things.  Its cost curves are
powers and logarithms of the design flow; those are unknown numbers here.  What can be stated is
how the pieces are put together.

The second part goes back to the pump-start cards of stage 21 (TSTO109-114, STRA 92-97) for the cases
that stage left: the inflow already above the pump rate on the step before.
-/

namespace Swmm1

/-! ## The yearly charge (TRCO 49-50, 153-154)

```
        CRC = (1.0 + 0.01*RATEPC)**NYRS                                 TRCO 49
        CRF = 0.01*RATEPC*CRC/(CRC - 1.0)                               TRCO 50
        ANNCST(1) = CAPCST(1)*CRF                                       TRCO153
        ALACST(1) = CLACST(1)*0.01*RATEPC                               TRCO154
```
`i` is 0.01*RATEPC and `c` is CRC, the power. -/
def crf (i c : Rat) : Rat := i * c / (c - 1)

/-- With a positive rate the capital recovery factor is above the rate: equipment is paid off,
land (TRCO154) carries interest only. -/
theorem crf_above_rate (i c : Rat) (hi : 0 < i) (hc : 1 < c) : i < crf i c := by
  unfold crf
  have hpos : 0 < c - 1 := by grind
  have hne : c - 1 ≠ 0 := by grind
  have k : (c - 1) * (c - 1)⁻¹ = 1 := Rat.mul_inv_cancel _ hne
  have p : 0 < i * (c - 1)⁻¹ := Rat.mul_pos hi (Rat.inv_pos.mpr hpos)
  have e : i * c * (c - 1)⁻¹ = i * ((c - 1) * (c - 1)⁻¹) + i * (c - 1)⁻¹ := by grind
  rw [Rat.div_def, e, k]
  generalize i * (c - 1)⁻¹ = x at *
  grind

/-- For one year (CRC = 1 + i) the factor is 1 + i: the cost and a year's interest. -/
theorem crf_one_year (i : Rat) (hi : i ≠ 0) : crf i (1 + i) = 1 + i := by
  unfold crf
  have k : i * i⁻¹ = 1 := Rat.mul_inv_cancel i hi
  have e0 : 1 + i - 1 = i := by grind
  rw [e0, Rat.div_def]
  have e : i * (1 + i) * i⁻¹ = (i * i⁻¹) * (1 + i) := by grind
  rw [e, k]; grind

/-! ## The pumping stations (TRCO169-185, 343-359)

```
 2200   CAPCST(2) = 25000.0*(QMGD**0.58)*SITEF*ENR(KENR)/1314.0         TRCO169
        H = HEAD1                                                       TRCO174
      IF (H .LT. 10.0)  H = 10.0                                        TRCO175
        CAPCST(2) = CAPCST(2) + (H-10.0)*(0.0017 +                      TRCO176
     *              (ALOG10(QMGD)-0.778)*0.00095/1.824)                 TRCO177
        OTHCST(2) = 15.00 + UCPOWR*62.4*QDESYN*H/(550.0*1.341*0.7)      TRCO185
```
`lg` is the logarithm of the design flow in mgd. -/

/-- What TRCO176-177 add to the capital cost for the head, in ten-millionths of a dollar a foot. -/
def headFactor (lg : Rat) : Rat := 17000 + (1000 * lg - 778) * 9500 / 1824

/-- For design flows from 5 to 500 mgd (logarithm 0.699 to 2.699) the factor is between 16,000 and
28,000 ten-millionths of a dollar a foot of head: under three tenths of a cent. -/
theorem head_factor_small (lg : Rat) (h0 : 699 / 1000 ≤ lg) (h1 : lg ≤ 2699 / 1000) :
    16000 ≤ headFactor lg ∧ headFactor lg ≤ 28000 := by
  unfold headFactor
  have a : 0 ≤ (1000 * lg - 699) * (9500 / 1824) := Rat.mul_nonneg (by grind) (by decide +kernel)
  have b : 0 ≤ (2699 - 1000 * lg) * (9500 / 1824) := Rat.mul_nonneg (by grind) (by decide +kernel)
  have e1 : (1000 * lg - 778) * 9500 / 1824 = (1000 * lg - 699) * (9500 / 1824) - 79 * (9500 / 1824) := by
    rw [Rat.div_def, Rat.div_def]; grind
  have e2 : (1000 * lg - 778) * 9500 / 1824 = 1921 * (9500 / 1824) - (2699 - 1000 * lg) * (9500 / 1824) := by
    rw [Rat.div_def, Rat.div_def]; grind
  have n1 : (79 : Rat) * (9500 / 1824) ≤ 1000 := by decide +kernel
  have n2 : (1921 : Rat) * (9500 / 1824) ≤ 11000 := by decide +kernel
  constructor
  · rw [e1]
    generalize (1000 * lg - 699) * (9500 / 1824) = x at *
    generalize (79 : Rat) * (9500 / 1824) = y at *
    grind
  · rw [e2]
    generalize (2699 - 1000 * lg) * (9500 / 1824) = x at *
    generalize (1921 : Rat) * (9500 / 1824) = y at *
    grind

/-- The second and third pieces of the station's cost curve meet at 100 mgd: with `a` = 100**0.73
and `b` = 100**0.27, whose product is 100, TRCO171 and TRCO173 give the same cost. -/
theorem pump_curve_meets_at_100 (a b : Rat) (h : a * b = 100) (hb : b ≠ 0) : 16000 * a = 100 * (16000 / b) := by
  have k : b * b⁻¹ = 1 := Rat.mul_inv_cancel b hb
  have e : 100 * (16000 * b⁻¹) = 16000 * (a * b) * b⁻¹ := by rw [h]; grind
  have e2 : 16000 * (a * b) * b⁻¹ = 16000 * a * (b * b⁻¹) := by grind
  rw [Rat.div_def, e, e2, k]; grind

/-- TRCO185: the power charge of a storm, less its 15 dollars, is the unit cost times the kilowatts
at the design flow: `62.4*Q*H/550` horsepower, 1.341 horsepower to the kilowatt, over the efficiency.
There is no time in it: it is the cost of one hour. -/
def pumpPower (uc q h eff : Rat) : Rat := 15 + uc * (624 / 10) * q * h / (550 * (1341 / 1000) * eff)

theorem pump_power_one_hour (uc q h eff kw : Rat) (he : eff ≠ 0)
    (hk : kw * (550 * (1341 / 1000) * eff) = (624 / 10) * q * h) : pumpPower uc q h eff = 15 + uc * kw := by
  unfold pumpPower
  have hd : 550 * (1341 / 1000) * eff ≠ 0 := by
    intro h0
    have : (550 * (1341 / 1000) : Rat) * eff = 0 := h0
    rcases Rat.mul_eq_zero.mp this with h1 | h1
    · have : (550 * (1341 / 1000) : Rat) ≠ 0 := by decide +kernel
      exact this h1
    · exact he h1
  have k : (550 * (1341 / 1000) * eff) * (550 * (1341 / 1000) * eff)⁻¹ = 1 := Rat.mul_inv_cancel _ hd
  have e : uc * (624 / 10) * q * h = uc * (kw * (550 * (1341 / 1000) * eff)) := by rw [hk]; grind
  rw [Rat.div_def, e]
  generalize 550 * (1341 / 1000) * eff = d at *
  have e2 : uc * (kw * d) * d⁻¹ = uc * kw * (d * d⁻¹) := by grind
  rw [e2, k]; grind

/-! ## Microstrainers (TRCO274-276)

```
 4200   CAPCST(4) = 20000.0                                             TRCO274
      IF (QMGD .LT. 25.0)  CAPCST(4) = 30000.0                          TRCO275
        CAPCST(4) = CAPCST(4)*QMGD*SITEF*ENR(KENR)/1314.0               TRCO276
```
-/
def msCap (q : Rat) : Rat := (if q < 25 then 30000 else 20000) * q

/-- A plant of 25 mgd or more costs less than a smaller one of more than two thirds its size. -/
theorem ms_cost_drops_at_25 (q q' : Rat) (h : q < 25) (h' : 25 ≤ q') (hq : 2 * q' < 3 * q) : msCap q' < msCap q := by
  unfold msCap
  have n : ¬ q' < 25 := by grind
  rw [if_pos h, if_neg n]; grind

/-- At the module sizes: 20 mgd costs what 30 mgd costs, and 25 mgd costs less than either. -/
theorem ms_modules : msCap 20 = msCap 30 ∧ msCap 25 < msCap 20 := by decide +kernel

/-! ## A level code outside its list (TREA379, TRCO135)

```
        K = ITREAT(1) - 10                                              TREA374
      GO TO (1100,1200), K                                              TREA379
 1100 CALL BYPASS                                                       TREA383

 1000   K = ITREAT(1) - 10                                              TRCO133
      GO TO (2000,1200), K                                              TRCO135
 1200 IF (SCRCAP .LT. 120.0)  SCRCAP = 120.0                            TRCO139
```
With K outside the list the program goes on to the next statement.  In TREAT that is the bypass;
in TRCOST it is the equipment. -/
inductive Did where
  | bypass
  | equipment
deriving DecidableEq

/-- TREA379: label 1100 for K = 1, label 1200 for K = 2, otherwise the next statement, 1100. -/
def treatBranch (k : Int) : Did := if k = 2 then .equipment else .bypass

/-- TRCO135: label 2000 (no cost) for K = 1, label 1200 for K = 2, otherwise the next statement, 1200. -/
def costBranch (k : Int) : Did := if k = 1 then .bypass else .equipment

/-- For the two codes on the list the two routines agree. -/
theorem listed_codes_agree : treatBranch 1 = costBranch 1 ∧ treatBranch 2 = costBranch 2 := by decide

/-- For any other code the plant bypasses the level and the cost summary prices its equipment. -/
theorem unlisted_code_bypassed_and_costed (k : Int) (h1 : k ≠ 1) (h2 : k ≠ 2) :
    treatBranch k = .bypass ∧ costBranch k = .equipment := by
  unfold treatBranch costBranch
  rw [if_neg h2, if_neg h1]; exact ⟨rfl, rfl⟩

/-! ## Scrapers (TRCO204-205)

```
C                   ADD FOR MECH. SCRAPERS IF NOT PRECEEDED BY FINE SCRETRCO204
      IF (ITREAT(3) .EQ. 33)  CAPCST(3) = CAPCST(3) + 500.0*QMGD        TRCO205
```
Code 32 is dissolved air flotation alone; code 33 is fine screens and then flotation. -/
def scraperAdd (code : Int) (q : Rat) : Rat := if code = 33 then 500 * q else 0

/-- The scrapers are added when fine screens come first and left off when they do not. -/
theorem scrapers_added_with_screens (q : Rat) : scraperAdd 33 q = 500 * q ∧ scraperAdd 32 q = 0 := by
  unfold scraperAdd
  exact ⟨by rw [if_pos rfl], by rw [if_neg (by decide)]⟩

/-! ## Chemicals (HIGH126-129, TRCO300)

```
C                  DOSE POLYMERS AT 4 MG/L AND ALUM AT 150 MG/L         HIGH125
        CHEMUH = QQIN(4)*0.646*8.35*4.0*DT/1440.0                       HIGH126
        ALUMUH = QQIN(4)*0.646*8.35*150.0*DT/1440.0                     HIGH127
        CHCOST(4) = CHEMUT(4)*UCPOLY                                    TRCO300
```
-/
def chcost4 (chemut ucpoly _alumut _ucalum : Rat) : Rat := chemut * ucpoly

/-- The chemical cost of the high-rate filters does not depend on the alum used or on its price. -/
theorem alum_not_charged (chemut ucpoly a1 u1 a2 u2 : Rat) : chcost4 chemut ucpoly a1 u1 = chcost4 chemut ucpoly a2 u2 := rfl

/-- At the two doses and the default prices (1.25 and 0.03 dollars a pound) the alum left out would
cost nine tenths of the polymer charged. `v` is the common factor of HIGH126-127. -/
theorem alum_nine_tenths (v : Rat) : (v * 150) * (3 / 100) = (9 / 10) * ((v * 4) * (125 / 100)) := by grind

/-! ## The totals (TRCO404-406, 439) -/

/-- TRCO404-406 from the eight subtotals. -/
def captot (cap land : Rat) : Rat := cap + land
def anntot (ann ala bas : Rat) : Rat := ann + ala + bas
def stmtot (c2 ch ot : Rat) : Rat := c2 + ch + ot

/-- The cost per tributary acre times the acres is the total, when there are acres. -/
theorem per_acre_times_acres (tot triba : Rat) (h : triba ≠ 0) : tot / triba * triba = tot := by
  have k : triba * triba⁻¹ = 1 := Rat.mul_inv_cancel triba h
  have e : tot * triba⁻¹ * triba = tot * (triba * triba⁻¹) := by grind
  rw [Rat.div_def, e, k]; grind

/-! ## The pump-start cards on the steps after the crossing (TSTO109-114)

```
      IF (QINST .GT. QPUMP(KSTOR) .AND. QOUSTL(KSTOR) .EQ. 0.0)         TSTO109
     *  GO TO 2120                                                      TSTO110
 2120   FON    = (QINST-QPUMP(KSTOR))/(QINST-QINSTL(KSTOR))             TSTO112
        DSTART(KSTOR) = DEPTHZ*(1.0-FON) + FON*DEPTHL(KSTOR)            TSTO113
        DTON(KSTOR)   = DTON(KSTOR) + FON                               TSTO114
```
Stage 21 (`temp_fon_range`) took the step on which the inflow rises through QPUMP.  The test at
TSTO109 does not ask that the inflow of the step before was below QPUMP. -/

/-- The divisor of TSTO112 is zero exactly when the inflow is what it was the step before. -/
theorem temp_fon_divisor_zero_iff (qinst qinstl : Rat) : qinst - qinstl = 0 ↔ qinst = qinstl := by
  constructor <;> intro h <;> grind

/-- Inflow already above the pump rate and still rising: the fraction is above 1. -/
theorem temp_fon_above_one_when_rising (qinst qpump qinstl : Rat) (h0 : qpump < qinstl) (h1 : qinstl < qinst) :
    1 < tempFon qinst qpump qinstl := by
  unfold tempFon
  have hpos : 0 < qinst - qinstl := by grind
  have hne : qinst - qinstl ≠ 0 := by grind
  have k : (qinst - qinstl) * (qinst - qinstl)⁻¹ = 1 := Rat.mul_inv_cancel _ hne
  have p : 0 < (qinstl - qpump) * (qinst - qinstl)⁻¹ := Rat.mul_pos (by grind) (Rat.inv_pos.mpr hpos)
  have e : (qinst - qpump) * (qinst - qinstl)⁻¹
      = (qinst - qinstl) * (qinst - qinstl)⁻¹ + (qinstl - qpump) * (qinst - qinstl)⁻¹ := by grind
  rw [Rat.div_def, e, k]
  generalize (qinstl - qpump) * (qinst - qinstl)⁻¹ = x at *
  grind

/-- Inflow above the pump rate and falling: the fraction is negative. -/
theorem temp_fon_negative_when_falling (qinst qpump qinstl : Rat) (h0 : qpump < qinst) (h1 : qinst < qinstl) :
    tempFon qinst qpump qinstl < 0 := by
  unfold tempFon
  have hne : qinst - qinstl ≠ 0 := by grind
  have k : (qinst - qinstl) * (qinst - qinstl)⁻¹ = 1 := Rat.mul_inv_cancel _ hne
  rw [Rat.div_def]
  have e : (qinst - qpump) * (qinst - qinstl)⁻¹ * (qinst - qinstl) = (qinst - qpump) * ((qinst - qinstl) * (qinst - qinstl)⁻¹) := by grind
  rw [k] at e
  generalize (qinst - qpump) * (qinst - qinstl)⁻¹ = x at *
  by_cases hx : x < 0
  · exact hx
  · have hx0 : 0 ≤ x := by grind
    have q : 0 ≤ x * (qinstl - qinst) := Rat.mul_nonneg hx0 (by grind)
    have e2 : x * (qinstl - qinst) = -(x * (qinst - qinstl)) := by grind
    rw [e2, e] at q
    grind

/-- With a negative fraction the new DSTART is above the depth the step reaches: the pump does not start. -/
theorem new_dstart_above_when_negative (depthz depthl f : Rat) (hf : f < 0) (hd : depthl < depthz) :
    depthz < newDstart depthz depthl f := by
  unfold newDstart
  have p : 0 < (-f) * (depthz - depthl) := Rat.mul_pos (by grind) (by grind)
  have e : depthz * (1 - f) + f * depthl = depthz + (-f) * (depthz - depthl) := by grind
  rw [e]
  generalize (-f) * (depthz - depthl) = x at *
  grind

/-! ## Worked examples -/

/-- A basin of 20,000 sq ft standing at 1.5 ft, below a stop level of 2 ft, a pump of 10 cfs, a step
of 300 s, inflows 20, 15, 15 cfs.  Step 1: the fraction is 1/2 and DSTART becomes 1.575 ft; the pump
starts.  Step 2: the water is below the stop level, the stop fraction is 34/9, and the pump is off.
Step 3: the inflow is above the pump rate, the pump is off, and the divisor of TSTO112 is zero. -/
example : tempFon 20 10 0 = 1 / 2 ∧ newDstart (33 / 20) (3 / 2) (1 / 2) = 63 / 40
    ∧ fonStop (63 / 40) 2 (27 / 16) = 34 / 9 ∧ (15 : Rat) - 15 = 0 := by decide +kernel

/-- Inflow 15 then 20 cfs with the pump off: the fraction is 2, two steps of pumping booked in one. -/
example : tempFon 20 10 15 = 2 := by decide +kernel


/-- 7 percent over one year: 1.07. -/
example : crf (7 / 100) (107 / 100) = 107 / 100 := by decide +kernel

/-- A 50-mgd station (logarithm 1.699) with 200 ft of head: 190 ft over 10, times 21,797 ten-millionths
of a dollar, is 41 cents. -/
example : (200 - 10) * headFactor (1699 / 1000) / 10000000 < 42 / 100 ∧ (200 - 10) * headFactor (1699 / 1000) / 10000000 > 41 / 100 := by decide +kernel

/-- Microstrainers before the index and site factors: 20 mgd 600,000; 25 mgd 500,000; 30 mgd 600,000. -/
example : msCap 20 = 600000 ∧ msCap 25 = 500000 ∧ msCap 30 = 600000 := by decide +kernel

/-- A blank level code is 0, so K is -10: bypassed in the plant, priced in the summary. -/
example : treatBranch (0 - 10) = .bypass ∧ costBranch (0 - 10) = .equipment := by decide

/-- The power charge for 77.35 cfs against 30 ft at 0.02 dollars a kilowatt-hour and 70 percent. -/
example : pumpPower (2 / 100) (7735 / 100) 30 (7 / 10) = 15 + (2 / 100) * (624 / 10) * (7735 / 100) * 30 / (550 * (1341 / 1000) * (7 / 10)) := by decide +kernel

end Swmm1
