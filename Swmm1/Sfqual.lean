import Swmm1.Loops
/-!
# Stage 9. SFQUAL: the dust-and-dirt stock, the washoff cap and the tape

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
      IF(DRYDAY-CLFREQ) 10,10,11                                        SFQU 35
   11 CLEAN=DRYDAY/CLFREQ                                               SFQU 36
      NCLEAN=CLEAN                                                      SFQU 37
      IF(DRYDAY-CLFREQ) 16,16,17                                        SFQU 83
   16 TOTDD(K)=DRYDAY*DD                                                SFQU 84
   17 TGS=1.00                                                          SFQU 88
      DO 99 IK=1,NCLEAN                                                 SFQU 89
      GS=(1.00-REFF)**IK                                                SFQU 90
      TGS=TGS+GS                                                        SFQU 91
      TOTDD(K)=CLFREQ*DD*TGS                                            SFQU 93
      IF(F.GE.C(JJ)*REMDD(JJ)) POPSS(JJ)=C(JJ)*REMDD(JJ)                SFQU220
      REMDD(JJ)=REMDD(JJ)-POPSS(JJ)                                     SFQU264
  440 SS(J)=POPSS(J) /DT                                                SFQU297
  442 SS(J)=SS(J)*DT                                                    SFQU306
```

`DRYDAY` and `CLFREQ` are whole days here (the card format is F10.0, and a fractional value is
allowed on the card; the theorems below cover whole days only). `NCLEAN=CLEAN` truncates, which
is natural-number division.
-/
namespace Swmm1

/-- `x**n` for a whole-number exponent, as repeated multiplication. -/
def rpow (x : Rat) : Nat → Rat
  | 0 => 1
  | n + 1 => rpow x n * x

theorem rpow_nonneg (x : Rat) (hx : 0 ≤ x) : ∀ n : Nat, 0 ≤ rpow x n := by
  intro n
  induction n with
  | zero => show (0 : Rat) ≤ 1; grind
  | succ k ih => exact Rat.mul_nonneg ih hx

/-- SFQU 88-92: `TGS = 1 + (1-REFF) + (1-REFF)**2 + ... + (1-REFF)**NCLEAN`. -/
def tgs (reff : Rat) : Nat → Rat
  | 0 => 1
  | n + 1 => tgs reff n + rpow (1 - reff) (n + 1)

/-- Closed form of the geometric sum, with no division. -/
theorem tgs_closed (reff : Rat) : ∀ n : Nat, reff * tgs reff n = 1 - rpow (1 - reff) (n + 1) := by
  intro n
  induction n with
  | zero =>
    show reff * 1 = 1 - 1 * (1 - reff)
    grind
  | succ k ih =>
    show reff * (tgs reff k + rpow (1 - reff) (k + 1)) = 1 - rpow (1 - reff) (k + 1) * (1 - reff)
    generalize tgs reff k = T at *
    generalize rpow (1 - reff) (k + 1) = P at *
    grind

/-- **Ceiling.** For a sweeper that removes anything at all (`0 ≤ REFF ≤ 1`),
`REFF * TGS ≤ 1`: the stock can never pass `CLFREQ*DD/REFF`, however long the dry spell. -/
theorem tgs_ceiling (reff : Rat) (h1 : reff ≤ 1) (n : Nat) : reff * tgs reff n ≤ 1 := by
  have hp := rpow_nonneg (1 - reff) (by grind) (n + 1)
  rw [tgs_closed]
  grind

/-- The loop at SFQU 89 runs at least once on the branch that reaches it, so the Fortran
(one trip minimum) and the C make the same trips. -/
theorem nclean_pos (dryday clfreq : Nat) (hc : 0 < clfreq) (h : clfreq < dryday) :
    1 ≤ dryday / clfreq := Nat.div_pos (Nat.le_of_lt h) hc

theorem sfqu89_F_eq_C (dryday clfreq : Nat) (hc : 0 < clfreq) (h : clfreq < dryday) :
    tripsF66 1 (dryday / clfreq) 1 = tripsC 1 (dryday / clfreq) 1 :=
  trips_agree 1 (dryday / clfreq) 1 (nclean_pos dryday clfreq hc h)

/-- `TOTDD(K)`, SFQU 83-93. `dd` is `DD`, pounds per day. -/
def totdd (dryday clfreq : Nat) (dd reff : Rat) : Rat :=
  if dryday ≤ clfreq then (dryday : Rat) * dd
  else (clfreq : Rat) * dd * tgs reff (dryday / clfreq)

/-- **The stock is a step function of whole sweeping cycles.** Two dry spells longer than
`CLFREQ` with the same whole number of cycles start with the same stock. -/
theorem totdd_flat (d1 d2 clfreq : Nat) (dd reff : Rat) (h1 : clfreq < d1) (h2 : clfreq < d2)
    (h : d1 / clfreq = d2 / clfreq) : totdd d1 clfreq dd reff = totdd d2 clfreq dd reff := by
  have n1 : ¬ d1 ≤ clfreq := by omega
  have n2 : ¬ d2 ≤ clfreq := by omega
  unfold totdd
  rw [if_neg n1, if_neg n2, h]

/-- In the first cycle after a sweep the stock is `CLFREQ*DD*(2 - REFF)`. -/
theorem totdd_first_cycle (dryday clfreq : Nat) (dd reff : Rat) (h1 : clfreq < dryday)
    (h : dryday / clfreq = 1) : totdd dryday clfreq dd reff = (clfreq : Rat) * dd * (2 - reff) := by
  have n1 : ¬ dryday ≤ clfreq := by omega
  unfold totdd
  rw [if_neg n1, h]
  show (clfreq : Rat) * dd * (1 + 1 * (1 - reff)) = _
  grind

/-- With `CLFREQ = 7`, dry spells of 8 to 13 days hold one whole cycle and 14 days hold two. -/
example : [8, 9, 10, 11, 12, 13, 14].map (fun d => d / 7) = [1, 1, 1, 1, 1, 1, 2] := by decide

/-- The stock stays under the ceiling (stated without division). -/
theorem totdd_ceiling (dryday clfreq : Nat) (dd reff : Rat) (hdd : 0 ≤ dd) (h1 : reff ≤ 1)
    (h : clfreq < dryday) : reff * totdd dryday clfreq dd reff ≤ (clfreq : Rat) * dd := by
  have n1 : ¬ dryday ≤ clfreq := by omega
  have hc : (0 : Rat) ≤ (clfreq : Rat) := Rat.natCast_nonneg
  have ht := tgs_ceiling reff h1 (dryday / clfreq)
  have hp := Rat.mul_nonneg (Rat.mul_nonneg hc hdd) (by grind : 0 ≤ 1 - reff * tgs reff (dryday / clfreq))
  unfold totdd
  rw [if_neg n1]
  generalize tgs reff (dryday / clfreq) = T at *
  grind

/-! ## Washoff -/

/-- SFQU215-220: the solids removed in a step, capped at `C*REMDD`. `raw` is the value SFQU215
computed. -/
def popss (raw c remdd : Rat) : Rat := if raw ≥ c * remdd then c * remdd else raw

theorem popss_le_cap (raw c remdd : Rat) : popss raw c remdd ≤ c * remdd := by
  unfold popss
  split <;> grind

/-- **A step never removes more than the stock**, and with `C ≤ 0.9` (SFQU201, 207-208) at
least a tenth of it is left: `REMDD` cannot reach zero or go negative. -/
theorem remdd_keeps_tenth (raw c remdd : Rat) (hc : c ≤ 9 / 10) (hr : 0 ≤ remdd) :
    1 / 10 * remdd ≤ remdd - popss raw c remdd := by
  have h1 := popss_le_cap raw c remdd
  have h2 := Rat.mul_nonneg (by grind : (0 : Rat) ≤ 9 / 10 - c) hr
  have e2 : (9 / 10 - c) * remdd = 9 * (1 / 10 * remdd) - c * remdd := by grind
  have e : remdd = 10 * (1 / 10 * remdd) := by grind
  rw [e2] at h2
  generalize popss raw c remdd = P at *
  generalize c * remdd = X at *
  generalize 1 / 10 * remdd = u at *
  grind

/-- SFQU207-208: `C(JJ)=C(JJ)-0.0025*DT` ; `IF(C(JJ).LT.0.25) C(JJ)=0.25`. -/
def cNext (c dt : Rat) : Rat := if c - 25 / 10000 * dt < 25 / 100 then 25 / 100 else c - 25 / 10000 * dt

/-- `C` stays between 0.25 and 0.90 once it starts at 0.90 (SFQU201). -/
theorem cNext_range (c dt : Rat) (hdt : 0 ≤ dt) (h : c ≤ 9 / 10) :
    25 / 100 ≤ cNext c dt ∧ cNext c dt ≤ 9 / 10 := by
  have hk : (0 : Rat) ≤ 25 / 10000 * dt := Rat.mul_nonneg (by decide +kernel) hdt
  unfold cNext
  generalize 25 / 10000 * dt = t at *
  split <;> constructor <;> grind

/-! ## The interface tape -/

/-- **The tape holds a rate; the load is rate times `DT`.** SFQU297 writes `POPSS/DT`
(pounds per minute) to the tape, SFQU306 multiplies it back for the printout. -/
theorem tape_rate_times_dt (popssV dt : Rat) (hdt : dt ≠ 0) : popssV / dt * dt = popssV := by
  grind

def sumRat : List Rat → Rat
  | [] => 0
  | x :: xs => x + sumRat xs

/-- Adding tape values without the factor `DT` gives the load divided by `DT`, not the load. -/
theorem tape_sum (dt : Rat) (hdt : dt ≠ 0) (loads : List Rat) :
    sumRat (loads.map (fun x => x / dt)) * dt = sumRat loads := by
  induction loads with
  | nil => show (0 : Rat) * dt = 0; grind
  | cons x xs ih =>
    show (x / dt + sumRat (xs.map (fun x => x / dt))) * dt = x + sumRat xs
    generalize sumRat (xs.map (fun x => x / dt)) = S at *
    grind

/-! ## The one loop where the Fortran and the C part company (SFQU392-400)

```
      ISKIP=NINLTS-1                                                    SFQU392
      DO 555 KTSTEP=1,NUSTEP                                            SFQU394
      READ(IFPRNT)RUNCFS(NEW,J),AVGFLO(J),POPSS(J),CBINC(J),POP(J),CBASTSFQU395
      IF(KTSTEP.EQ.NUSTEP) GO TO 554                                    SFQU397
      DO 553 N=1,ISKIP                                                  SFQU398
      READ(IFPRNT) SKIP1,SKIP2,SKIP3,SKIP4,SKIP5,SKIP6,SKIP7            SFQU399
  553 CONTINUE                                                          SFQU400
```

The print-back of the quality table reads one record per printed step for inlet `J` and skips
the other inlets' records in between. With a single inlet `ISKIP = 0`. FORTRAN IV runs the
skip loop once all the same; the C does not run it. The cards guard the same hazard two lines
earlier (`IF(KSKIP.EQ.0) GO TO 557`, SFQU387) and at GUTT171, GUTT191 and HYDR107, but not here.
-/

/-- Records one inlet's print-back reads under FORTRAN IV. -/
def printbackF (nustep ninlts : Nat) : Nat := nustep + (nustep - 1) * tripsF66 1 (ninlts - 1) 1

/-- Records one inlet's print-back reads in the C. -/
def printbackC (nustep ninlts : Nat) : Nat := nustep + (nustep - 1) * tripsC 1 (ninlts - 1) 1

/-- With two or more inlets the Fortran and the C read the same records. -/
theorem printback_agree (nustep ninlts : Nat) (h : 2 ≤ ninlts) :
    printbackF nustep ninlts = printbackC nustep ninlts := by
  unfold printbackF printbackC
  rw [trips_agree 1 (ninlts - 1) 1 (by omega)]

/-- **With one inlet they do not.** The C reads `NUSTEP` records, the Fortran `2*NUSTEP - 1`:
every second record is thrown away and the reads run off the end of the scratch file. -/
theorem printback_one_inlet (nustep : Nat) :
    printbackC nustep 1 = nustep ∧ printbackF nustep 1 = nustep + (nustep - 1) := by
  have hd := trips_differ 1 0 1 (by omega)
  show nustep + (nustep - 1) * tripsC 1 0 1 = nustep
    ∧ nustep + (nustep - 1) * tripsF66 1 0 1 = nustep + (nustep - 1)
  rw [hd.1, hd.2]
  omega

/-- Six printed steps, one inlet: the C reads 6 records and the Fortran 11. Measured on the
engine with the loop at SFQU398 switched to the one-trip rule (`checks/engine_checks.py`, E10). -/
example : printbackC 6 1 = 6 ∧ printbackF 6 1 = 11 := by decide

end Swmm1
