/-!
# Stage 1. DO loops and the step count of the SWMM 1 Runoff Block (1971)

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026); axioms in `checks/axioms.txt`. Every
statement was also proved by a second prover or by exhaustive evaluation in `checks/` (see FINDINGS.md).

The C translation (`c/swmm1.c`) repeats the Fortran card for card, GO TO for GO TO, so one Lean
transcription serves both. What the two languages do NOT share is the meaning of a counted loop:

* FORTRAN IV on the IBM 360 (G and H compilers): `DO 10 I = a, b, s` runs the body, then steps
  `I` and tests it. The body always runs at least once.
* C: `for (I = a; I <= b; I += s)` tests first. The body may run zero times.

`tripsF66` and `tripsC` are those two rules. They agree when `a ≤ b` and differ by exactly one
trip when `b < a`. Every theorem about a loop in this project carries the hypothesis that makes
the two agree, so it holds for the Fortran and for the C.

Cards: HYDR 91-96 (`hydro.f`), lines 126-131 of `c/swmm1.c`.
-/
namespace Swmm1

/-- Trips of `DO L I = a, b, s` under FORTRAN IV: body first, test after. Natural-number
subtraction stops at zero, so `b < a` gives one trip. -/
def tripsF66 (a b s : Nat) : Nat := (b - a) / s + 1

/-- Trips of `for (I = a; I <= b; I += s)`. -/
def tripsC (a b s : Nat) : Nat := if a ≤ b then (b - a) / s + 1 else 0

/-- The two languages run a loop the same number of times when the range is not empty. -/
theorem trips_agree (a b s : Nat) (h : a ≤ b) : tripsF66 a b s = tripsC a b s := by
  unfold tripsF66 tripsC
  rw [if_pos h]

/-- On an empty range the Fortran runs the body once and the C not at all. -/
theorem trips_differ (a b s : Nat) (h : b < a) : tripsF66 a b s = 1 ∧ tripsC a b s = 0 := by
  have h0 : b - a = 0 := by omega
  have hn : ¬ a ≤ b := by omega
  unfold tripsF66 tripsC
  rw [h0, if_neg hn, Nat.zero_div]
  exact ⟨rfl, rfl⟩

/-- `M=(NSTEP+99)/100`, HYDR 91. Integer division. -/
def blockM (nstep : Nat) : Nat := (nstep + 99) / 100

/-- Time steps the Fortran runs: `DO 440 II=1,NSTEP,M` around `DO 430 IJ=1,M` (HYDR 94, 96). -/
def stepsF (nstep : Nat) : Nat := tripsF66 1 nstep (blockM nstep) * tripsF66 1 (blockM nstep) 1

/-- Time steps the C runs: `for (II = 1; II <= NSTEP; II += M)` around `for (IJ = 1; IJ <= M; IJ++)`. -/
def stepsC (nstep : Nat) : Nat := tripsC 1 nstep (blockM nstep) * tripsC 1 (blockM nstep) 1

theorem blockM_pos (n : Nat) (h : 1 ≤ n) : 1 ≤ blockM n := by
  unfold blockM; omega

/-- With at least one step asked for, Fortran and C run the same number of steps. -/
theorem steps_F_eq_C (n : Nat) (h : 1 ≤ n) : stepsF n = stepsC n := by
  have hM := blockM_pos n h
  unfold stepsF stepsC
  rw [trips_agree 1 n (blockM n) h, trips_agree 1 (blockM n) 1 hM]

/-- Closed form: the engine runs `((NSTEP-1)/M + 1) * M` steps. -/
theorem stepsC_eq (n : Nat) (h : 1 ≤ n) : stepsC n = ((n - 1) / blockM n + 1) * blockM n := by
  have hM := blockM_pos n h
  have e : blockM n - 1 + 1 = blockM n := by omega
  unfold stepsC tripsC
  rw [if_pos h, if_pos hM, Nat.div_one, e]

/-- Rounding up to a whole number of blocks of `M`. -/
theorem block_bounds (n M : Nat) (h : 1 ≤ n) (hM : 1 ≤ M) :
    n ≤ ((n - 1) / M + 1) * M ∧ ((n - 1) / M + 1) * M < n + M := by
  have h1 := Nat.div_add_mod (n - 1) M
  have h2 := Nat.mod_lt (n - 1) hM
  have h3 : ((n - 1) / M + 1) * M = M * ((n - 1) / M) + M := by
    rw [Nat.add_mul, Nat.one_mul, Nat.mul_comm]
  rw [h3]
  omega

/-- **Step count.** The run never stops short of `NSTEP` and overshoots by less than `M`. -/
theorem steps_bounds (n : Nat) (h : 1 ≤ n) : n ≤ stepsC n ∧ stepsC n < n + blockM n := by
  rw [stepsC_eq n h]
  exact block_bounds n (blockM n) h (blockM_pos n h)

/-- Up to 100 steps `M = 1` and the run is exactly `NSTEP` steps long. -/
theorem steps_exact_small (n : Nat) (h : 1 ≤ n) (h100 : n ≤ 100) : stepsC n = n := by
  have hM : blockM n = 1 := by unfold blockM; omega
  rw [stepsC_eq n h, hM, Nat.div_one, Nat.mul_one]
  omega

/-! Worked values, computed by the kernel from the definitions above. The first three were
measured on the engine (probe records `S`, `checks/engine_checks.py`). -/
example : stepsC 101 = 102 := by decide
example : stepsC 250 = 252 := by decide
example : stepsC 350 = 352 := by decide
example : stepsF 101 = 102 := by decide
example : stepsC 100 = 100 := by decide
example : stepsC 1000 = 1000 := by decide
example : stepsC 1002 = 1012 := by decide

end Swmm1
