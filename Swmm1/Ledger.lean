import Swmm1.Wshed
/-!
# Stage 5. The continuity ledger: what HYDR133-139 prints and what it leaves out

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
      SUMST=SUMST+WDEPTH(J,1)*WAREA(J)*PCIMP(J)/10000.*(100.-PCTZER)    HYDR136
     1+WDEPTH(J,2)*(100.-PCIMP(J))/100.                                 HYDR137
      ERROR=(SUMR-SUMI-SUMOFF-SUMST)*100./SUMR                          HYDR139
```

Stage 3 showed that each plane step conserves water exactly. This file adds the steps up and
compares the result with the printed storage. The pervious term on HYDR137 has no `WAREA(J)`:
it is a depth times a fraction, in feet, added to cubic feet. Plane 3 (impervious, no detention)
is not there at all. The printed "ERROR IN CONTINUITY" is therefore not a solver error; with
subareas wired to the inlet it equals the storage the two cards leave out, to the last digit
of exact arithmetic.
-/
namespace Swmm1

/-- HYDR136-137 for one subarea, as punched. -/
def sumstPrinted (d1 d2 a p z : Rat) : Rat :=
  d1 * a * p / 10000 * (100 - z) + d2 * (100 - p) / 100

/-- Water standing on the three planes of one subarea, cubic feet. -/
def storageTrue (d1 d2 d3 a p z : Rat) : Rat :=
  d1 * war1 a p z + d2 * war2 a p + d3 * war3 a p z

/-- **What the printed storage leaves out**: the pervious depth is short by its area factor
(`WAREA - 1` square feet per unit fraction) and the zero-detention plane is missing. -/
theorem sumst_defect (d1 d2 d3 a p z : Rat) :
    storageTrue d1 d2 d3 a p z - sumstPrinted d1 d2 a p z
      = d2 * (100 - p) / 100 * (a - 1) + d3 * war3 a p z := by
  unfold storageTrue sumstPrinted war1 war2 war3
  grind

/-- Plane 1 is booked correctly. -/
theorem sumst_plane1_ok (d1 a p z : Rat) :
    sumstPrinted d1 0 a p z = storageTrue d1 0 0 a p z := by
  unfold storageTrue sumstPrinted war1 war2 war3
  grind

/-! ## Adding the steps up -/

/-- What one time step feeds a plane: rain rate, the Horton loss rate offered (0 on the
impervious planes), and the Newton result. -/
structure StepIn where
  ri : Rat
  rloss : Rat
  del : Rat

/-- The running totals of one plane: its depth and its share of `SUMR`, `SUMI`, `SUMOFF`. -/
structure Ledger where
  depth : Rat
  sumr : Rat
  sumi : Rat
  sumoff : Rat

/-- One plane step through label 215 (pervious) or label 220 (impervious). -/
def planeOut (perv : Bool) (s delt war : Rat) (d : Rat) (x : StepIn) : PlaneOut :=
  if perv = true then at215 d s x.ri x.rloss delt war x.del
  else at220 d s x.ri x.rloss delt war x.del

/-- WSHE 90-92 with HYDR118 and HYDR128, for a subarea wired to the inlet:
`SUMR=SUMR+RI*DELT*WAR` ; `SUMI=SUMI+RLOSS*DELT*WAR` ; `SUMOFF=SUMOFF+HGRAPH(I)*DELT`. -/
def stepLedger (perv : Bool) (s delt war : Rat) (L : Ledger) (x : StepIn) : Ledger :=
  { depth := (planeOut perv s delt war L.depth x).depth
    sumr := L.sumr + x.ri * delt * war
    sumi := L.sumi + (planeOut perv s delt war L.depth x).rloss * delt * war
    sumoff := L.sumoff + (planeOut perv s delt war L.depth x).wflo * delt }

/-- What is left when outflow, loss and storage are taken from the rain. -/
def unaccounted (war : Rat) (L : Ledger) : Rat := L.sumr - L.sumi - L.sumoff - war * L.depth

theorem planeOut_balance (perv : Bool) (s delt war d : Rat) (x : StepIn) (hΔ : delt ≠ 0) :
    balance d war x.ri delt (planeOut perv s delt war d x) := by
  unfold planeOut
  split
  · exact at215_balance d s x.ri x.rloss delt war x.del hΔ
  · exact at220_balance d s x.ri x.rloss delt war x.del hΔ

/-- One step leaves the unaccounted water unchanged. -/
theorem step_conserves (perv : Bool) (s delt war : Rat) (L : Ledger) (x : StepIn) (hΔ : delt ≠ 0) :
    unaccounted war (stepLedger perv s delt war L x) = unaccounted war L := by
  have hb := planeOut_balance perv s delt war L.depth x hΔ
  simp only [balance] at hb
  simp only [unaccounted, stepLedger]
  grind

/-- **A whole run of one plane closes exactly**: for any number of steps, any rain, any loss
rates and any Newton results, rain - loss - outflow - storage keeps its starting value. -/
theorem run_conserves (perv : Bool) (s delt war : Rat) (hΔ : delt ≠ 0) (xs : List StepIn) :
    ∀ L : Ledger, unaccounted war (xs.foldl (stepLedger perv s delt war) L) = unaccounted war L := by
  induction xs with
  | nil => intro L; rfl
  | cons x rest ih =>
    intro L
    show unaccounted war (rest.foldl (stepLedger perv s delt war) (stepLedger perv s delt war L x)) = _
    rw [ih (stepLedger perv s delt war L x), step_conserves perv s delt war L x hΔ]

/-- Starting dry with empty totals, the totals balance against the true storage. -/
theorem run_from_dry (perv : Bool) (s delt war : Rat) (hΔ : delt ≠ 0) (xs : List StepIn) :
    unaccounted war (xs.foldl (stepLedger perv s delt war) { depth := 0, sumr := 0, sumi := 0, sumoff := 0 })
      = 0 := by
  rw [run_conserves perv s delt war hΔ xs]
  show (0 : Rat) - 0 - 0 - war * 0 = 0
  grind

/-- **The printed error is the storage defect.** If the totals balance against the true storage
(which `run_from_dry` gives, summed over the planes of subareas wired to the inlet), then
`ERROR` of HYDR139 times `SUMR/100` is the water HYDR136-137 left out. -/
theorem error_is_defect (sumr sumi sumoff stTrue stPrinted : Rat) (hr : sumr ≠ 0)
    (hbal : sumr - sumi - sumoff = stTrue) :
    (sumr - sumi - sumoff - stPrinted) * 100 / sumr * (sumr / 100) = stTrue - stPrinted := by
  grind

end Swmm1
