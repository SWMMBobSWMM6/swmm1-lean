/-!
# Stage 3. One plane, one time step: WSHED (WSHE 37-92) conserves water in every branch

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

Exact rational arithmetic stands in for the IBM 360 hexadecimal reals and for the C `float`.
The theorems say what the statements compute when the arithmetic is exact; rounding is measured
on the engine, not proved (`checks/engine_checks.py`: every plane-step record balances to
single-precision rounding).

The Fortran and the C have the same GO TO structure here (labels 201-310 against L201-L310), so
one transcription serves both. Each definition is a label; a call is a GO TO.

`del` is the `DEL` that the Newton loop (WSHE 63-73) leaves at label 280. The balance theorems
hold for EVERY value of `del`: WSHED conserves water whether or not Newton converged, because
WSHE 81 computes the outflow from the depth change it is about to store.

Lean defines `x / 0 = 0`. The engine does not: `DELT = 0` is a divide check on the 360 and
an infinity in C. Theorems that use a division carry `delt ≠ 0`.
-/
namespace Swmm1

/-- What one pass through WSHE 37-92 leaves for one plane. -/
structure PlaneOut where
  depth : Rat    -- WDEPTH(J,K) on leaving
  wflo : Rat     -- WFLO, added to WFLOW(J) at WSHE 92
  rloss : Rat    -- RLOSS as used in SUMI at WSHE 91

/-- Label 285, then 290 (WSHE 83-88): no outflow, the plane keeps all its net supply. -/
def at285 (d ri rloss delt : Rat) : PlaneOut :=
  { wflo := 0                               -- 285 WFLO=0.
    depth := d + (ri - rloss) * delt        --     DCORR=WDEPTH(J,K)+(RI-RLOSS)*DELT ; 290 WDEPTH(J,K)=DCORR
    rloss := rloss }

/-- Label 280 (WSHE 76-88), entered with the Newton result `del`.
`DCORR=WDEPTH(J,K)+DEL` ; `WFLO=(RI-RLOSS)*WAR-(DCORR-WDEPTH(J,K))*WAR/DELT` ;
`IF(WFLO.GT.0.) GO TO 290` ; otherwise fall into 285. -/
def at280 (d ri rloss delt war del : Rat) : PlaneOut :=
  if (ri - rloss) * war - (d + del - d) * war / delt > 0 then
    { depth := d + del
      wflo := (ri - rloss) * war - (d + del - d) * war / delt
      rloss := rloss }
  else at285 d ri rloss delt

/-- Label 220 (WSHE 62): `IF((RI-RLOSS)*DELT+WDEPTH(J,K).LE.WSTORE(J,K)) GO TO 285`. -/
def at220 (d s ri rloss delt war del : Rat) : PlaneOut :=
  if (ri - rloss) * delt + d ≤ s then at285 d ri rloss delt
  else at280 d ri rloss delt war del

/-- Label 215 after the Horton line, pervious plane only (WSHE 52-58):
`IF((RI-RLOSS)*DELT+WDEPTH(J,K).GT.0.) GO TO 220` ; else
`RLOSS=RI+WDEPTH(J,K)/DELT` ; `WDEPTH(J,K)=0.` ; `WFLO=0.` ; `GO TO 310`. -/
def at215 (d s ri rloss delt war del : Rat) : PlaneOut :=
  if (ri - rloss) * delt + d > 0 then at220 d s ri rloss delt war del
  else { rloss := ri + d / delt, depth := 0, wflo := 0 }

/-- Water balance of one plane over one step, in cubic feet:
storage change + outflow volume = (rain - loss) volume. -/
def balance (d war ri delt : Rat) (o : PlaneOut) : Prop :=
  war * (o.depth - d) + o.wflo * delt = (ri - o.rloss) * delt * war

theorem at285_balance (d ri rloss delt war : Rat) :
    balance d war ri delt (at285 d ri rloss delt) := by
  simp only [balance, at285]
  grind

/-- Label 280 conserves for every Newton result. -/
theorem at280_balance (d ri rloss delt war del : Rat) (hΔ : delt ≠ 0) :
    balance d war ri delt (at280 d ri rloss delt war del) := by
  unfold at280
  split
  · simp only [balance]
    grind
  · exact at285_balance d ri rloss delt war

theorem at220_balance (d s ri rloss delt war del : Rat) (hΔ : delt ≠ 0) :
    balance d war ri delt (at220 d s ri rloss delt war del) := by
  unfold at220
  split
  · exact at285_balance d ri rloss delt war
  · exact at280_balance d ri rloss delt war del hΔ

/-- **Every branch of a plane step conserves water**, pervious plane (planes 1 and 3 enter at
label 220 with `RLOSS = 0`, which is `at220_balance`). -/
theorem at215_balance (d s ri rloss delt war del : Rat) (hΔ : delt ≠ 0) :
    balance d war ri delt (at215 d s ri rloss delt war del) := by
  unfold at215
  split
  · exact at220_balance d s ri rloss delt war del hΔ
  · simp only [balance]
    grind

theorem at285_wflo (d ri rloss delt : Rat) : (at285 d ri rloss delt).wflo = 0 := rfl

/-- The overland flow leaving a plane is never negative, for every Newton result. -/
theorem at280_wflo_nonneg (d ri rloss delt war del : Rat) :
    0 ≤ (at280 d ri rloss delt war del).wflo := by
  unfold at280
  split
  · rename_i h
    show 0 ≤ (ri - rloss) * war - (d + del - d) * war / delt
    exact Rat.le_of_lt h
  · show (0 : Rat) ≤ 0
    grind

theorem at220_wflo_nonneg (d s ri rloss delt war del : Rat) :
    0 ≤ (at220 d s ri rloss delt war del).wflo := by
  unfold at220
  split
  · show (0 : Rat) ≤ 0
    grind
  · exact at280_wflo_nonneg d ri rloss delt war del

theorem at215_wflo_nonneg (d s ri rloss delt war del : Rat) :
    0 ≤ (at215 d s ri rloss delt war del).wflo := by
  unfold at215
  split
  · exact at220_wflo_nonneg d s ri rloss delt war del
  · show (0 : Rat) ≤ 0
    grind

theorem at285_rloss (d ri rloss delt : Rat) : (at285 d ri rloss delt).rloss = rloss := rfl

theorem at280_rloss (d ri rloss delt war del : Rat) :
    (at280 d ri rloss delt war del).rloss = rloss := by
  unfold at280
  split <;> rfl

theorem at220_rloss (d s ri rloss delt war del : Rat) :
    (at220 d s ri rloss delt war del).rloss = rloss := by
  unfold at220
  split
  · rfl
  · exact at280_rloss d ri rloss delt war del

/-- Infiltration is limited to the water there is: the loss booked at WSHE 91 never exceeds the
Horton rate, and WSHE 55 cuts it back only when the plane would otherwise go dry. -/
theorem at215_loss_limited (d s ri rloss delt war del : Rat) (hΔ : 0 < delt) :
    (at215 d s ri rloss delt war del).rloss ≤ rloss := by
  unfold at215
  split
  · rw [at220_rloss]
    grind
  · rename_i h
    show ri + d / delt ≤ rloss
    have hne : delt ≠ 0 := by grind
    have hq : d / delt * delt = d := by grind
    have hle : (ri - rloss) * delt + d ≤ 0 := by grind
    apply Classical.byContradiction
    intro hc
    have hpos : 0 < ri + d / delt - rloss := by grind
    have hp := Rat.mul_pos hpos hΔ
    grind

/-- The two exits that do not go through Newton leave a depth that is not negative
(pervious plane: label 215). -/
theorem at215_depth_nonneg_no_newton (d s ri rloss delt war del : Rat)
    (h : (ri - rloss) * delt + d ≤ s) :
    0 ≤ (at215 d s ri rloss delt war del).depth := by
  unfold at215
  split
  · rename_i hpos
    unfold at220
    rw [if_pos h]
    show 0 ≤ d + (ri - rloss) * delt
    grind
  · show (0 : Rat) ≤ 0
    grind

/-- The Newton exit stores `WDEPTH + DEL` with no test on its sign. The depth is not negative
exactly when `DEL ≥ -WDEPTH`. Stage 4 gives the condition on the time step under which the
exact root breaks this. -/
theorem at280_depth (d ri rloss delt war del : Rat)
    (h : (ri - rloss) * war - (d + del - d) * war / delt > 0) :
    (at280 d ri rloss delt war del).depth = d + del := by
  unfold at280
  rw [if_pos h]

/-! ## The three planes of a subarea (WSHE 38, 41, 44) -/

/-- `WAR=WAREA(J)*PCIMP(J)/10000. *(100.-PCTZER)`, impervious with detention. -/
def war1 (a p z : Rat) : Rat := a * p / 10000 * (100 - z)
/-- `WAR=WAREA(J)*(100.-PCIMP(J))/100.`, pervious. -/
def war2 (a p : Rat) : Rat := a * (100 - p) / 100
/-- `WAR=WAREA(J)*PCIMP(J)/10000.*PCTZER`, impervious with zero detention. -/
def war3 (a p z : Rat) : Rat := a * p / 10000 * z

/-- The three planes tile the subarea: no area is lost or counted twice. -/
theorem war_tile (a p z : Rat) : war1 a p z + war2 a p + war3 a p z = a := by
  unfold war1 war2 war3
  grind

/-! ## Arithmetic IF -/

/-- `IF (e) n, z, p` in FORTRAN IV; in the C, `if (e < 0) goto n; else if (e == 0) goto z; else goto p;`. -/
def aif {α : Type} (e : Rat) (n z p : α) : α := if e < 0 then n else if e = 0 then z else p

/-- `IF(A-B) 16,16,17` is `if A ≤ B` (SFQU 35 and 83; exact arithmetic). -/
theorem aif_two_way {α : Type} (a b : Rat) (x y : α) :
    aif (a - b) x x y = if a ≤ b then x else y := by
  unfold aif
  by_cases h1 : a - b < 0
  · have h : a ≤ b := by grind
    rw [if_pos h1, if_pos h]
  · by_cases h2 : a - b = 0
    · have h : a ≤ b := by grind
      rw [if_neg h1, if_pos h2, if_pos h]
    · have h : ¬ a ≤ b := by grind
      rw [if_neg h1, if_neg h2, if_neg h]

end Swmm1
