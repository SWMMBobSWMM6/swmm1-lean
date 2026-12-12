import Swmm1.Wshed
/-!
# Stage 7. Scale laws: what the subarea card can and cannot tell apart

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
      WCON(N,1)=-(1.486/W5)*SQRT(W4)*W1*100./(WAREA(N)*PCIMP(N))        RHYD105
      WCON(N,2)=-(1.486/W6)*SQRT(W4)*W1*100./(WAREA(N)*(100.-PCIMP(N))) RHYD106
      EXPON=DECAY(J)*TIME2                                              WSHE 50
      IF(EXPON.LT.60.) RLOSS=RLOSS+(WLMAX(J)-WLMIN(J))/EXP(EXPON)       WSHE 51
```

`rootS` stands for `SQRT(W4)` and `E` for `EXP`; Lean's core has neither. The theorems assume
of `E` only `E (a + b) = E a * E b` and `E x ≠ 0`.

Lean's `x / 0 = 0` would hide the two divisions by zero on these cards: `PCIMP = 0` on RHYD105
and `PCIMP = 100` on RHYD106. Both are stated as hypotheses.
-/
namespace Swmm1

/-- RHYD105. `n` is `W5` (Manning n, impervious), `w` is `W1` (width), `a` is `WAREA(N)` in square feet. -/
def wcon1 (n rootS w a p : Rat) : Rat := -(1486 / 1000 / n) * rootS * w * 100 / (a * p)

/-- RHYD106. `n` is `W6` (Manning n, pervious). -/
def wcon2 (n rootS w a p : Rat) : Rat := -(1486 / 1000 / n) * rootS * w * 100 / (a * (100 - p))

/-- **Width and area enter only as their ratio.** Scale both by `k` and `WCON` is unchanged. -/
theorem wcon1_width_area (n rootS w a p k : Rat) (hk : k ≠ 0) (ha : a ≠ 0) (hp : p ≠ 0) :
    wcon1 n rootS (k * w) (k * a) p = wcon1 n rootS w a p := by
  unfold wcon1
  grind

theorem wcon2_width_area (n rootS w a p k : Rat) (hk : k ≠ 0) (ha : a ≠ 0) (hp : 100 - p ≠ 0) :
    wcon2 n rootS (k * w) (k * a) p = wcon2 n rootS w a p := by
  unfold wcon2
  grind

/-- **Roughness and slope enter only as `SQRT(slope)/n`.** -/
theorem wcon1_factor (n rootS w a p : Rat) :
    wcon1 n rootS w a p = rootS / n * (-(1486 / 1000) * w * 100 / (a * p)) := by
  unfold wcon1
  grind

theorem wcon1_n_slope (n n' rootS rootS' w a p : Rat) (h : rootS / n = rootS' / n') :
    wcon1 n rootS w a p = wcon1 n' rootS' w a p := by
  rw [wcon1_factor, wcon1_factor, h]

/-- With `WCON` fixed, the plane area only scales the flow: `k` times the area gives the same
depth and `k` times the flow. Label 280, for every Newton result. -/
theorem at280_area_scale (d ri rloss delt war del k : Rat) (hk : 0 < k) :
    (at280 d ri rloss delt (k * war) del).depth = (at280 d ri rloss delt war del).depth ∧
    (at280 d ri rloss delt (k * war) del).wflo = k * (at280 d ri rloss delt war del).wflo := by
  have e : (ri - rloss) * (k * war) - (d + del - d) * (k * war) / delt
      = k * ((ri - rloss) * war - (d + del - d) * war / delt) := by grind
  unfold at280
  rw [e]
  by_cases h : (ri - rloss) * war - (d + del - d) * war / delt > 0
  · have hk' : k * ((ri - rloss) * war - (d + del - d) * war / delt) > 0 := Rat.mul_pos hk h
    rw [if_pos hk', if_pos h]
    exact ⟨rfl, rfl⟩
  · have hk' : ¬ k * ((ri - rloss) * war - (d + del - d) * war / delt) > 0 := by
      intro hc
      apply h
      apply Classical.byContradiction
      intro hn
      have hle : (ri - rloss) * war - (d + del - d) * war / delt ≤ 0 := by grind
      have hp := Rat.mul_nonneg (Rat.le_of_lt hk) (by grind : 0 ≤ -((ri - rloss) * war - (d + del - d) * war / delt))
      grind
    rw [if_neg hk', if_neg h]
    constructor
    · rfl
    · show (0 : Rat) = k * 0
      grind

/-! ## Horton and the clock -/

/-- WSHE 42, 50-51 with `RLOSS=WLMIN(J)` first. `time2` is `TIME2`, seconds on the run clock,
which starts at `TZERO` (HYDR 64), the time of day of the storm start. -/
def horton (E : Rat → Rat) (wlmin wlmax decay time2 : Rat) : Rat :=
  if decay * time2 < 60 then wlmin + (wlmax - wlmin) / E (decay * time2) else wlmin

/-- With `WLMAX = WLMIN` the loss rate is constant and the clock does not matter. -/
theorem horton_flat (E : Rat → Rat) (w decay time2 : Rat) : horton E w w decay time2 = w := by
  unfold horton
  split <;> grind

/-- Past `DECAY*TIME2 = 60` the card switches the exponential off. -/
theorem horton_cutoff (E : Rat → Rat) (wlmin wlmax decay time2 : Rat) (h : 60 ≤ decay * time2) :
    horton E wlmin wlmax decay time2 = wlmin := by
  have hn : ¬ decay * time2 < 60 := by grind
  unfold horton
  rw [if_neg hn]

/-- **The Horton curve is read on the clock, not on time since the rain began.** Start the same
storm `t0` seconds later in the day and the excess over `WLMIN` is divided by `EXP(DECAY*t0)`
at every step. -/
theorem horton_clock (E : Rat → Rat) (hE : ∀ a b, E (a + b) = E a * E b) (hne : ∀ x, E x ≠ 0)
    (wlmin wlmax decay t t0 : Rat) (h1 : decay * (t + t0) < 60) (h2 : decay * t < 60) :
    horton E wlmin wlmax decay (t + t0) - wlmin
      = (horton E wlmin wlmax decay t - wlmin) / E (decay * t0) := by
  have e : decay * (t + t0) = decay * t + decay * t0 := by grind
  have ha := hne (decay * t)
  have hb := hne (decay * t0)
  unfold horton
  rw [if_pos h1, if_pos h2, e, hE]
  generalize E (decay * t) = Ea at *
  generalize E (decay * t0) = Eb at *
  grind

end Swmm1
