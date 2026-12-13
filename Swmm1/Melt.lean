/-!
# Stage 29. Transport Block: the melt part of INFIL, and the storage cost summary TSTCST

INFIL adds up four sources of infiltration into the sewers.  Stage 15 covered how the total is
shared among the conduits.  This file takes the cards before that (INFI 18-103): the infiltration
from melting ground frost, SINFIL, which is found from twelve monthly degree-day values.

The cards build a table of 360 daily values by straight lines between mid-month points, look
for the first day above 750 (freezing begins), add the excess over 750 until the values come back
to 750 (melt begins), then add the shortfall below 750 until it equals that excess (melt ends).
Between those two days SINFIL is RSMAX times half a sine wave.

`SIN` is not modelled: it appears as a number between 0 and 1.
-/

namespace Swmm1

/-! ## The daily table (INFI 37-68)

```
      NY=((NY2-NY1)*(NX-NX1))/30 + NY1                                  INFI 44
      NY=((NY2-NY1)*(NX-NX1))/30 +NY1                                   INFI 60
```
All integers; FORTRAN's integer division drops the fraction, toward zero. -/

/-- FORTRAN `a/30` for integers. -/
def fdiv30 (a : Int) : Int := if 0 ≤ a then a / 30 else -((-a) / 30)

/-- The division rounds toward zero: down for a positive number, up for a negative one. -/
theorem fdiv30_toward_zero (a : Int) :
    (0 ≤ a → 30 * fdiv30 a ≤ a ∧ a < 30 * fdiv30 a + 30)
      ∧ (a ≤ 0 → a ≤ 30 * fdiv30 a ∧ 30 * fdiv30 a < a + 30) := by
  unfold fdiv30
  constructor <;> intro h <;> split <;> omega

/-- INFI 44 and 60; `k` is NX-NX1, the days past the first mid-month point. -/
def interpDay (y1 y2 k : Int) : Int := fdiv30 ((y2 - y1) * k) + y1

theorem interp_start (y1 y2 : Int) : interpDay y1 y2 0 = y1 := by
  unfold interpDay fdiv30
  simp

/-- Thirty days on, the value is the next month's: the mid-month points are kept. -/
theorem interp_end (y1 y2 : Int) : interpDay y1 y2 30 = y2 := by
  unfold interpDay fdiv30
  split <;> omega

/-- On a rising stretch every daily value lies between the two monthly values. -/
theorem interp_between_rising (y1 y2 k : Int) (h : y1 ≤ y2) (k0 : 0 ≤ k) (k30 : k ≤ 30) :
    y1 ≤ interpDay y1 y2 k ∧ interpDay y1 y2 k ≤ y2 := by
  have p0 : 0 ≤ (y2 - y1) * k := Int.mul_nonneg (by omega) k0
  have p1 : (y2 - y1) * k ≤ (y2 - y1) * 30 := Int.mul_le_mul_of_nonneg_left k30 (by omega)
  unfold interpDay fdiv30
  generalize (y2 - y1) * k = p at *
  split <;> omega

/-- And on a falling stretch. -/
theorem interp_between_falling (y1 y2 k : Int) (h : y2 ≤ y1) (k0 : 0 ≤ k) (k30 : k ≤ 30) :
    y2 ≤ interpDay y1 y2 k ∧ interpDay y1 y2 k ≤ y1 := by
  have q0 : 0 ≤ (y1 - y2) * k := Int.mul_nonneg (by omega) k0
  have q1 : (y1 - y2) * k ≤ (y1 - y2) * 30 := Int.mul_le_mul_of_nonneg_left k30 (by omega)
  have e : (y2 - y1) * k = -((y1 - y2) * k) := by
    rw [← Int.neg_mul]
    congr 1
    omega
  unfold interpDay fdiv30
  rw [e]
  generalize (y1 - y2) * k = q at *
  split <;> omega

/-! ## The freezing period and the melt period (INFI 70-91)

```
      DO 150 I=1,360                                                    INFI 70
      IF(NDXDAY(I).GT.750) GO TO 160                                    INFI 71
  150 CONTINUE                                                          INFI 72
  160 MFREZ=I                                                           INFI 73
      DO 170 I=MFREZ,360                                                INFI 78
      IF(NDXDAY(I).LE.750) GO TO 175                                    INFI 79
  170 NTOT=NTOT+(NDXDAY(I)-750)                                         INFI 80
  175 NAREA1=NTOT                                                       INFI 81
      MLTBE=I                                                           INFI 82
      DO 180 I=MLTBE,360                                                INFI 85
      NTOT=NTOT+(750-NDXDAY(I))                                         INFI 86
      IF(NTOT.GE.NAREA1) GO TO 185                                      INFI 87
  180 CONTINUE                                                          INFI 88
C     IF EQUAL AREA NOT REACHED SET MLTEN=360                           INFI 89
  185 MLTEN=I                                                           INFI 90
```
`idx` is the daily table.  Each search takes the day it starts at and the number of days left to
day 360.  A DO loop that runs to its end leaves I one past the limit, 361, and the cards use it. -/

/-- INFI 70-73: the first day with more than 750. -/
def firstAbove (idx : Nat → Int) : Nat → Nat → Nat
  | 0, i => i
  | f + 1, i => if idx i > 750 then i else firstAbove idx f (i + 1)

theorem first_above_bounds (idx : Nat → Int) (f i : Nat) :
    i ≤ firstAbove idx f i ∧ firstAbove idx f i ≤ i + f := by
  induction f generalizing i with
  | zero => exact ⟨Nat.le_refl i, Nat.le_refl i⟩
  | succ k ih =>
    show i ≤ (if idx i > 750 then i else firstAbove idx k (i + 1))
      ∧ (if idx i > 750 then i else firstAbove idx k (i + 1)) ≤ i + (k + 1)
    have := ih (i + 1)
    split <;> omega

/-- When the search stops inside the year it stops on a day above 750. -/
theorem first_above_found (idx : Nat → Int) (f i : Nat) (h : firstAbove idx f i < i + f) :
    idx (firstAbove idx f i) > 750 := by
  induction f generalizing i with
  | zero => exact absurd h (Nat.lt_irrefl i)
  | succ k ih =>
    have e : firstAbove idx (k + 1) i = (if idx i > 750 then i else firstAbove idx k (i + 1)) := rfl
    rw [e] at h ⊢
    split
    · assumption
    · rename_i hn
      simp only [hn] at h
      exact ih (i + 1) (by simp at h; omega)

/-- A year that never goes above 750 gives MFREZ = 361, and INFI 75 then sets the melt to zero
for every storm day. -/
theorem mfrez_no_freezing (idx : Nat → Int) (h : ∀ i, idx i ≤ 750) (f i : Nat) :
    firstAbove idx f i = i + f := by
  induction f generalizing i with
  | zero => rfl
  | succ k ih =>
    show (if idx i > 750 then i else firstAbove idx k (i + 1)) = i + (k + 1)
    have := h i
    rw [ih (i + 1)]
    split <;> omega

/-- INFI 77-82: MLTBE and NAREA1, from MFREZ and a running total. -/
def freezeRun (idx : Nat → Int) : Nat → Nat → Int → Nat × Int
  | 0, i, acc => (i, acc)
  | f + 1, i, acc => if idx i ≤ 750 then (i, acc) else freezeRun idx f (i + 1) (acc + (idx i - 750))

theorem freeze_area_grows (idx : Nat → Int) (f i : Nat) (acc : Int) :
    acc ≤ (freezeRun idx f i acc).2 := by
  induction f generalizing i acc with
  | zero => exact Int.le_refl acc
  | succ k ih =>
    show acc ≤ (if idx i ≤ 750 then (i, acc) else freezeRun idx k (i + 1) (acc + (idx i - 750))).2
    split
    · exact Int.le_refl acc
    · have := ih (i + 1) (acc + (idx i - 750))
      omega

/-- Starting on a day above 750, the area NAREA1 is at least 1, so the melt search has something
to reach. -/
theorem freeze_area_positive (idx : Nat → Int) (f i : Nat) (h : idx i > 750) :
    1 ≤ (freezeRun idx (f + 1) i 0).2 := by
  show 1 ≤ (if idx i ≤ 750 then (i, (0 : Int)) else freezeRun idx f (i + 1) (0 + (idx i - 750))).2
  have := freeze_area_grows idx f (i + 1) (0 + (idx i - 750))
  split <;> omega

/-- INFI 83-90: MLTEN, from MLTBE and a running total. -/
def meltEnd (idx : Nat → Int) (narea : Int) : Nat → Nat → Int → Nat
  | 0, i, _ => i
  | f + 1, i, acc =>
    if acc + (750 - idx i) ≥ narea then i else meltEnd idx narea f (i + 1) (acc + (750 - idx i))

/-- MLTEN is never before MLTBE and never past day 361. -/
theorem melt_end_bounds (idx : Nat → Int) (narea : Int) (f i : Nat) (acc : Int) :
    i ≤ meltEnd idx narea f i acc ∧ meltEnd idx narea f i acc ≤ i + f := by
  induction f generalizing i acc with
  | zero => exact ⟨Nat.le_refl i, Nat.le_refl i⟩
  | succ k ih =>
    show i ≤ (if acc + (750 - idx i) ≥ narea then i else meltEnd idx narea k (i + 1) (acc + (750 - idx i)))
      ∧ (if acc + (750 - idx i) ≥ narea then i else meltEnd idx narea k (i + 1) (acc + (750 - idx i))) ≤ i + (k + 1)
    have := ih (i + 1) (acc + (750 - idx i))
    split <;> omega

/-! ## SINFIL (INFI 84, 91-97) and the total (INFI 20, 100-102)

```
      IF(NDYUD.LT.MLTBE) GO TO 200                                      INFI 84
      IF(NDYUD.GE.MLTEN) GO TO 200                                      INFI 91
      XXARG= ((XNDYUD-XMLTBE)/(XMLTEN-XMLTBE))*3.1416                   INFI 96
      SINFIL=RSMAX*SIN(XXARG)                                           INFI 97
      IF(GINFIL)10,10,50                                                INFI 20
   40 QINF=RINFIL+SINFIL+DINFIL                                         INFI100
   50 QINF=GINFIL                                                       INFI102
``` -/

/-- A storm day that gets past INFI 84 and INFI 91 lies inside the melt period, so INFI 96 does
not divide by zero and its fraction is at least 0 and below 1. -/
theorem melt_span_positive (b d e : Int) (h1 : ¬ d < b) (h2 : ¬ d ≥ e) :
    0 ≤ d - b ∧ d - b < e - b ∧ 0 < e - b := by
  omega

/-- SINFIL is between zero and RSMAX. -/
theorem sinfil_range (rsmax s : Rat) (hr : 0 ≤ rsmax) (h0 : 0 ≤ s) (h1 : s ≤ 1) :
    0 ≤ rsmax * s ∧ rsmax * s ≤ rsmax := by
  have a : 0 ≤ rsmax * s := Rat.mul_nonneg hr h0
  have b : 0 ≤ rsmax * (1 - s) := Rat.mul_nonneg hr (by grind)
  constructor <;> grind

/-- INFI 20, 100, 102. -/
def qinf (dinfil ginfil rinfil sinfil : Rat) : Rat :=
  if ginfil > 0 then ginfil else rinfil + sinfil + dinfil

/-- A groundwater figure replaces the other three; it is not added to them. -/
theorem groundwater_replaces (d g r s : Rat) (h : 0 < g) : qinf d g r s = g := by
  unfold qinf
  split <;> grind

/-! ## TSTCST: the cost summary of Transport's storage units

```
      GO TO (2100,2200, 906, 906, 906,2600, 906, 906,2900), K           TSTR150
      DO 9000  KSTOR=1,NSTOR                                            TSTC 31
      IF (ICOST(KSTOR) .LT.1)  GO TO 9000                               TSTC 32
      IF (IFLOOD(KSTOR) .EQ. 1)  GO TO 902                              TSTC 36
        CLAND(KSTOR)  = CPACRE(KSTOR)*APLAN(KSTOR)/43560.0              TSTC 38
        CSTOR(KSTOR)  = CPCUYD(KSTOR)*STORMX(KSTOR)/27.0                TSTC 39
        CTOTAL(KSTOR) = CLAND(KSTOR) + CSTOR(KSTOR) + CPS(KSTOR)        TSTC 40
        K = ISTOUT(KSTOR)                                               TSTC 44
      GO TO (8000,8000, 901, 901,4600,4600, 901, 901), K                TSTC 45
 4600   DTMORE(KSTOR) = STORF(KSTOR)/(QPUMP(KSTOR)*DT)                  TSTC 53
  902 WRITE(6,692)                                                      TSTC 90
 9999 RETURN                                                            TSTC 93
```
A computed GO TO whose index is outside its list goes on to the next statement. -/

/-- TSTR150: where the input routine sends an outlet type (nine labels; 2100 is the next
statement). -/
def tstrBranch (k : Nat) : Nat :=
  match k with
  | 1 => 2100 | 2 => 2200 | 3 => 906 | 4 => 906 | 5 => 906 | 6 => 2600 | 7 => 906 | 8 => 906
  | 9 => 2900 | _ => 2100

/-- TSTC 45: where the cost summary sends it (eight labels; 4600 is the next statement). -/
def tstcBranch (k : Nat) : Nat :=
  match k with
  | 1 => 8000 | 2 => 8000 | 3 => 901 | 4 => 901 | 5 => 4600 | 6 => 4600 | 7 => 901 | 8 => 901
  | _ => 4600

/-- Outlet type 9, weir and orifice, is read by the input routine as a type of its own and falls,
in the cost summary, into the cards for pumps. -/
theorem tstc_type9_falls_into_pumps : tstrBranch 9 = 2900 ∧ tstcBranch 9 = tstcBranch 6 := by
  decide

/-- TSTC 31-36 and 90-93: the units whose cost summary is printed, numbered from `k`.  Each unit
is (ICOST at least 1, IFLOOD equal to 1). -/
def tstcPrinted : Nat → List (Bool × Bool) → List Nat
  | _, [] => []
  | k, (cost, flood) :: rest =>
    if !cost then tstcPrinted (k + 1) rest else if flood then [] else k :: tstcPrinted (k + 1) rest

/-- A flooded unit ends the routine: no later unit gets a summary. -/
theorem flooded_unit_ends_the_summary (k : Nat) (rest : List (Bool × Bool)) :
    tstcPrinted k ((true, true) :: rest) = [] := rfl

/-- TSTC 38-40. -/
def tstcTotal (cpacre aplan cpcuyd stormx cps : Rat) : Rat :=
  cpacre * aplan / 43560 + cpcuyd * stormx / 27 + cps

/-- One acre of land and one cubic yard of storage cost the two unit prices: 43,560 sq ft to the
acre, 27 cu ft to the cubic yard. -/
theorem tstc_cost_units (cpacre cpcuyd cps : Rat) :
    tstcTotal cpacre 43560 cpcuyd 27 cps = cpacre + cpcuyd + cps := by
  unfold tstcTotal
  grind

/-! ## Examples -/

/-- 0 to 10 in thirty days: day 29 is 9. -/
example : interpDay 0 10 29 = 9 := by decide
/-- 10 to 0 in thirty days: day 1 is still 10, where the mirror image of the line above is 9. -/
example : interpDay 10 0 1 = 10 := by decide

/-- A year at 700 every day: no freezing, MFREZ = 361. -/
example : firstAbove (fun _ => 700) 360 1 = 361 := by decide +kernel

/-- Melt begins on day 300 with 1,000 to make up at 50 a day: it ends on day 319. -/
example : meltEnd (fun _ => 700) 1000 61 300 0 = 319 := by decide

/-- At 1 a day the 1,000 is not made up by day 360: MLTEN is 361, not the 360 of the comment. -/
example : meltEnd (fun _ => 749) 1000 61 300 0 = 361 := by decide

/-- Two units with costs asked for; the first is flooded.  Neither summary is printed. -/
example : tstcPrinted 1 [(true, true), (true, false)] = [] := by decide
/-- The second is flooded: the first is printed. -/
example : tstcPrinted 1 [(true, false), (true, true)] = [1] := by decide

end Swmm1
