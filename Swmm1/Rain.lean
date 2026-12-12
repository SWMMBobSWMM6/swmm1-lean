/-!
# Stage 8. Reading the hyetograph (WSHE 24, 32): one sample per step, taken at mid-step

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
      TIME=TIME+DELT                                                    HYDR 97
      TIME2=TIME-DELT2                                                  HYDR 98
      IND=1.+(TIME2-TZERO)/HISTOG                                       WSHE 24
      IF(TIME2.LE.TRAIN) RI=RAIN(IND,NGAG)                              WSHE 32
```

with `DELT2 = DELT/2` (RHYD 58) and `TRAIN - TZERO = NHISTO*HISTOG` (RHYD 42, 55). At step `k`
the sample time is `(k - 1/2)*DELT` after the storm start, and that one cell value is applied
for the whole step. Times are whole seconds here (the cards carry minutes to one decimal), so
the truncation in `IND = 1. + x` is natural-number division. The Fortran assignment to an
INTEGER and the C cast `(int)` both truncate toward zero, and the value is never negative, so
the two languages agree.

Result: when `DELT` divides the cell width, every cell is sampled the same number of times and
the rain volume is exact. When it does not, cells are sampled unevenly and the storm is credited
with the wrong duration.
-/
namespace Swmm1

/-- `IND` at step `k`: `1 + trunc((k - 1/2)*DELT / HISTOG)`. -/
def ind (delt histog k : Nat) : Nat := 1 + (2 * k - 1) * delt / (2 * histog)

/-- Steps `1..n` that pass `IF(TIME2.LE.TRAIN)`. -/
def rainySteps (delt histog nhisto : Nat) : Nat → Nat
  | 0 => 0
  | k + 1 => rainySteps delt histog nhisto k
      + (if (2 * (k + 1) - 1) * delt ≤ 2 * (nhisto * histog) then 1 else 0)

/-- Steps `1..n` that rain AND read cell `c`. -/
def cellSteps (delt histog nhisto c : Nat) : Nat → Nat
  | 0 => 0
  | k + 1 => cellSteps delt histog nhisto c k
      + (if (2 * (k + 1) - 1) * delt ≤ 2 * (nhisto * histog) ∧ ind delt histog (k + 1) = c then 1 else 0)

/-- With `HISTOG = m*DELT`, step `k` reads cell `1 + (k-1)/m`. -/
theorem ind_aligned (k m delt : Nat) (hd : 0 < delt) :
    ind delt (m * delt) k = 1 + (k - 1) / m := by
  have h1 : (2 * k - 1) * delt / (2 * (m * delt)) = (2 * k - 1) / (2 * m) := by
    rw [← Nat.mul_assoc]
    exact Nat.mul_div_mul_right _ _ hd
  have h2 : (2 * k - 1) / (2 * m) = (2 * k - 1) / 2 / m := (Nat.div_div_eq_div_mul _ _ _).symm
  have h3 : (2 * k - 1) / 2 = k - 1 := by omega
  unfold ind
  rw [h1, h2, h3]

/-- **Each cell gets its own `m` steps**: step `(c-1)*m + j`, `j = 1..m`, reads cell `c`. -/
theorem ind_cell (c j m delt : Nat) (hc : 1 ≤ c) (hj : 1 ≤ j) (hjm : j ≤ m) (hd : 0 < delt) :
    ind delt (m * delt) ((c - 1) * m + j) = c := by
  have hm : 0 < m := by omega
  have e : (c - 1) * m + j - 1 = (j - 1) + (c - 1) * m := by omega
  rw [ind_aligned _ m delt hd, e, Nat.add_mul_div_right _ _ hm, Nat.div_eq_of_lt (by omega)]
  omega

/-- With `HISTOG = m*DELT`, step `k` rains exactly when `k ≤ NHISTO*m`. -/
theorem rains_aligned (k m delt nhisto : Nat) (hk : 1 ≤ k) (hd : 0 < delt) :
    (2 * k - 1) * delt ≤ 2 * (nhisto * (m * delt)) ↔ k ≤ nhisto * m := by
  have e : 2 * (nhisto * (m * delt)) = (2 * (nhisto * m)) * delt := by
    rw [← Nat.mul_assoc nhisto m delt, ← Nat.mul_assoc 2 (nhisto * m) delt]
  rw [e]
  constructor
  · intro h
    have h' := Nat.le_of_mul_le_mul_right h hd
    omega
  · intro h
    exact Nat.mul_le_mul_right delt (by omega)

/-- **Aligned steps credit the storm with exactly its own duration**: `NHISTO*m` steps of
`DELT` is `NHISTO*HISTOG`. -/
theorem rainySteps_aligned (m delt nhisto : Nat) (hd : 0 < delt) (n : Nat) :
    rainySteps delt (m * delt) nhisto n = min n (nhisto * m) := by
  induction n with
  | zero => simp [rainySteps]
  | succ k ih =>
    have hr := rains_aligned (k + 1) m delt nhisto (by omega) hd
    show rainySteps delt (m * delt) nhisto k
      + (if (2 * (k + 1) - 1) * delt ≤ 2 * (nhisto * (m * delt)) then 1 else 0) = _
    rw [ih]
    by_cases h : k + 1 ≤ nhisto * m
    · rw [if_pos (hr.mpr h)]
      omega
    · rw [if_neg (fun h' => h (hr.mp h'))]
      omega

/-- A rainy step never reads further than one cell past the end of the storm. -/
theorem ind_le_succ (delt histog nhisto k : Nat)
    (h : (2 * k - 1) * delt ≤ 2 * (nhisto * histog)) : ind delt histog k ≤ nhisto + 1 := by
  have e : 2 * (nhisto * histog) = 2 * histog * nhisto := by
    rw [Nat.mul_comm nhisto histog, Nat.mul_assoc]
  have h' : (2 * k - 1) * delt ≤ 2 * histog * nhisto := by
    rw [← e]
    exact h
  have h2 := Nat.div_le_of_le_mul h'
  unfold ind
  omega

/-- Aligned steps never read past the end: every rainy step reads one of the `NHISTO` cells. -/
theorem ind_in_range (k m delt nhisto : Nat) (hk : 1 ≤ k) (hd : 0 < delt)
    (h : k ≤ nhisto * m) : ind delt (m * delt) k ≤ nhisto := by
  have h1 : k - 1 < m * nhisto := by
    rw [Nat.mul_comm]
    omega
  have h2 := Nat.div_lt_of_lt_mul h1
  rw [ind_aligned k m delt hd]
  omega

/-! Worked values: six 5-minute cells (300 s), 60 steps. The rain a storm is credited with is
`DELT` times the number of rainy steps that read a real cell. Measured on the engine as `SUMR`
over a uniform storm (`checks/engine_checks.py`). -/
example : [1, 2, 3, 4, 5, 6].map (fun c => cellSteps 60 300 6 c 60) = [5, 5, 5, 5, 5, 5] := by decide +kernel
example : [1, 2, 3, 4, 5, 6].map (fun c => cellSteps 300 300 6 c 60) = [1, 1, 1, 1, 1, 1] := by decide +kernel
/-- 4-minute steps on 5-minute cells: cell 3 is read twice and the others once, 7 steps or
28 minutes of a 30-minute storm. -/
example : [1, 2, 3, 4, 5, 6].map (fun c => cellSteps 240 300 6 c 60) = [1, 1, 2, 1, 1, 1] := by decide +kernel
/-- The eighth step has its mid-point exactly at the end of the storm. It passes
`IF(TIME2.LE.TRAIN)` and reads cell 7, one past the last cell of the storm. -/
example : rainySteps 240 300 6 60 = 8 ∧ cellSteps 240 300 6 7 60 = 1 := by decide +kernel
/-- 8-minute steps: cells 2 and 4 are never read; 4 steps or 32 minutes are credited. -/
example : [1, 2, 3, 4, 5, 6].map (fun c => cellSteps 480 300 6 c 60) = [1, 0, 1, 0, 1, 1] := by decide +kernel
/-- 7-minute steps: cells 2 and 6 are never read; 4 steps or 28 minutes are credited. -/
example : [1, 2, 3, 4, 5, 6].map (fun c => cellSteps 420 300 6 c 60) = [1, 0, 1, 1, 1, 0] := by decide +kernel

end Swmm1
