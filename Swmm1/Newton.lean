import Swmm1.Wshed
/-!
# Stage 4. The equation Newton solves in WSHED (WSHE 63-73)

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
      DO 260 I=1,11                                                     WSHE 63
      D0=WDEPTH(J,K)-WSTORE(J,K)+0.5*DELR                               WSHE 64
      IF(D0.LT.0.) D0=0.                                                WSHE 65
      F=DELR-DELT*(WCON(J,K)*D0**1.6666667+(RI-RLOSS))                  WSHE 66
      DF=1.-DELT*(0.83333333*WCON(J,K)*D0**0.6666667)                   WSHE 67
      DEL=DELR-F/DF                                                     WSHE 68
      IF(I.EQ.1) GO TO 240                                              WSHE 69
      IF((ABS(DEL-DELR)).LT.(ABS(0.01*DELR))) GO TO 280                 WSHE 70
  240 DELR=DEL                                                          WSHE 71
  260 CONTINUE                                                          WSHE 72
```

Lean's core library has no real powers, and this project uses no Mathlib (the house rule of
swmm5-xsect-lean). `D0**1.6666667` is therefore an unknown function `g` about which the theorems
assume only what they need: it does not decrease, it is not negative, `g 0 = 0`. The real power
has all three properties, and so does any other rating curve, so the results are about the
scheme and not about the exponent.

What is proved: the equation `F = 0` has at most one root; the root never asks for more water
than the step supplied (so the flow at the root is not negative); pass 1 from a dry plane
proposes exactly the net supply; and the exact condition under which the root drives the depth
below zero. What is NOT proved: that eleven passes reach the root. Convergence is measured on the
engine instead (`checks/engine_checks.py`).

`wcon` is `WCON(J,K)`, which RHYD105-106 make negative. `q` is `RI-RLOSS`.
-/
namespace Swmm1

/-- `IF(D0.LT.0.) D0=0.` -/
def clip0 (x : Rat) : Rat := if x < 0 then 0 else x

theorem clip0_nonneg (x : Rat) : 0 ≤ clip0 x := by
  unfold clip0
  split <;> grind

theorem clip0_mono (x y : Rat) (h : x ≤ y) : clip0 x ≤ clip0 y := by
  unfold clip0
  split <;> split <;> grind

/-- `F` of WSHE 66 at the trial `delr`, with `g` for `D0**1.6666667`. -/
def wF (g : Rat → Rat) (d s wcon q delt delr : Rat) : Rat :=
  delr - delt * (wcon * g (clip0 (d - s + 1 / 2 * delr)) + q)

/-- **`F` rises strictly with the trial depth change**, so Newton has a single target. -/
theorem wF_strict_mono (g : Rat → Rat) (hg : ∀ x y, x ≤ y → g x ≤ g y)
    (d s wcon q delt a b : Rat) (hw : wcon ≤ 0) (hΔ : 0 ≤ delt) (hab : a < b) :
    wF g d s wcon q delt a < wF g d s wcon q delt b := by
  have hh : (0 : Rat) ≤ 1 / 2 * (b - a) := Rat.mul_nonneg (by decide +kernel) (by grind)
  have hx : clip0 (d - s + 1 / 2 * a) ≤ clip0 (d - s + 1 / 2 * b) :=
    clip0_mono _ _ (by grind)
  have hgab := hg _ _ hx
  have hk : 0 ≤ delt * (-wcon) := Rat.mul_nonneg hΔ (by grind)
  unfold wF
  generalize g (clip0 (d - s + 1 / 2 * a)) = ga at *
  generalize g (clip0 (d - s + 1 / 2 * b)) = gb at *
  have hp : 0 ≤ delt * (-wcon) * (gb - ga) := Rat.mul_nonneg hk (by grind)
  grind

/-- At most one root. -/
theorem wF_root_unique (g : Rat → Rat) (hg : ∀ x y, x ≤ y → g x ≤ g y)
    (d s wcon q delt a b : Rat) (hw : wcon ≤ 0) (hΔ : 0 ≤ delt)
    (ha : wF g d s wcon q delt a = 0) (hb : wF g d s wcon q delt b = 0) : a = b := by
  by_cases h1 : a < b
  · have := wF_strict_mono g hg d s wcon q delt a b hw hΔ h1
    grind
  · by_cases h2 : b < a
    · have := wF_strict_mono g hg d s wcon q delt b a hw hΔ h2
      grind
    · grind

/-- At the trial "keep all the net supply" `F` is not negative. -/
theorem wF_at_supply (g : Rat → Rat) (hg0 : ∀ x, 0 ≤ x → 0 ≤ g x)
    (d s wcon q delt : Rat) (hw : wcon ≤ 0) (hΔ : 0 ≤ delt) :
    0 ≤ wF g d s wcon q delt (q * delt) := by
  have hG := hg0 _ (clip0_nonneg (d - s + 1 / 2 * (q * delt)))
  have hk : 0 ≤ delt * (-wcon) := Rat.mul_nonneg hΔ (by grind)
  unfold wF
  generalize g (clip0 (d - s + 1 / 2 * (q * delt))) = G at *
  have hp : 0 ≤ delt * (-wcon) * G := Rat.mul_nonneg hk hG
  grind

/-- **The root never takes more than the step supplied**: `DEL ≤ (RI-RLOSS)*DELT`. With WSHE 81
this makes the overland flow at the root zero or positive. -/
theorem root_le_supply (g : Rat → Rat) (hg : ∀ x y, x ≤ y → g x ≤ g y)
    (hg0 : ∀ x, 0 ≤ x → 0 ≤ g x) (d s wcon q delt r : Rat) (hw : wcon ≤ 0) (hΔ : 0 ≤ delt)
    (hr : wF g d s wcon q delt r = 0) : r ≤ q * delt := by
  apply Classical.byContradiction
  intro hc
  have hlt : q * delt < r := by grind
  have h1 := wF_strict_mono g hg d s wcon q delt (q * delt) r hw hΔ hlt
  have h2 := wF_at_supply g hg0 d s wcon q delt hw hΔ
  grind

/-- If the mean depth over the step is at or below the detention depth, the root is the whole
net supply and nothing flows. -/
theorem root_when_clipped (g : Rat → Rat) (hz : g 0 = 0) (d s wcon q delt r : Rat)
    (hclip : d - s + 1 / 2 * r ≤ 0) (hr : wF g d s wcon q delt r = 0) : r = q * delt := by
  have hc : clip0 (d - s + 1 / 2 * r) = 0 := by
    unfold clip0
    split <;> grind
  unfold wF at hr
  rw [hc, hz] at hr
  grind

/-- **When the root goes below zero depth.** If `F` is already positive at the trial that empties
the plane (`DEL = -WDEPTH`), the root lies below it: the exact solution of the scheme is a
negative depth. With `g = D**(5/3)`, no detention and no supply, `F(-d) > 0` reads
`DELT * |WCON| * (d/2)**(5/3) > d`, a limit on the time step. -/
theorem root_negative_depth (g : Rat → Rat) (hg : ∀ x y, x ≤ y → g x ≤ g y)
    (d s wcon q delt r : Rat) (hw : wcon ≤ 0) (hΔ : 0 ≤ delt)
    (hpos : 0 < wF g d s wcon q delt (-d)) (hr : wF g d s wcon q delt r = 0) : d + r < 0 := by
  apply Classical.byContradiction
  intro hc
  by_cases he : r = -d
  · rw [he] at hr
    grind
  · have hlt : -d < r := by grind
    have h1 := wF_strict_mono g hg d s wcon q delt (-d) r hw hΔ hlt
    grind

/-- And the other way: if `F` at the emptying trial is zero or negative, the root keeps the
depth at or above zero. -/
theorem root_nonneg_depth (g : Rat → Rat) (hg : ∀ x y, x ≤ y → g x ≤ g y)
    (d s wcon q delt r : Rat) (hw : wcon ≤ 0) (hΔ : 0 ≤ delt)
    (hle : wF g d s wcon q delt (-d) ≤ 0) (hr : wF g d s wcon q delt r = 0) : 0 ≤ d + r := by
  apply Classical.byContradiction
  intro hc
  have hlt : r < -d := by grind
  have h1 := wF_strict_mono g hg d s wcon q delt r (-d) hw hΔ hlt
  grind

/-! ## The Newton pass as punched -/

/-- Stand-ins for `**1.6666667` and `**0.6666667`. -/
structure Pow where
  p53 : Rat → Rat
  p23 : Rat → Rat

/-- `DF` of WSHE 67. The constant is the one on the card, not 5/6. -/
def wDF (pw : Pow) (d s wcon delt delr : Rat) : Rat :=
  1 - delt * (83333333 / 100000000 * wcon * pw.p23 (clip0 (d - s + 1 / 2 * delr)))

/-- `DEL=DELR-F/DF`, WSHE 68. -/
def wPass (pw : Pow) (d s wcon q delt delr : Rat) : Rat :=
  delr - wF pw.p53 d s wcon q delt delr / wDF pw d s wcon delt delr

/-- `ABS`. -/
def rabs (x : Rat) : Rat := if x < 0 then -x else x

/-- `DO 260 I=1,11` (WSHE 63-72). Returns the `DEL` held on reaching label 280: either the pass
that met WSHE 70, or the last `DEL` when the passes run out (WSHE 71 has copied it to `DELR`).
`left` counts the passes still to run, `i` is the DO index. -/
def do260 (pw : Pow) (d s wcon q delt : Rat) : Nat → Nat → Rat → Rat
  | 0, _, delr => delr
  | left + 1, i, delr =>
    if i ≠ 1 ∧ rabs (wPass pw d s wcon q delt delr - delr) < rabs (1 / 100 * delr) then
      wPass pw d s wcon q delt delr
    else do260 pw d s wcon q delt left (i + 1) (wPass pw d s wcon q delt delr)

/-- The whole solve. `DELR=0.` on entry (WSHE 33 and 77). -/
def wNewton (pw : Pow) (d s wcon q delt : Rat) : Rat := do260 pw d s wcon q delt 11 1 0

/-- **Pass 1 from a plane at or below its detention depth proposes the whole net supply**:
`DEL = (RI-RLOSS)*DELT`. -/
theorem pass1_dry (pw : Pow) (h53 : pw.p53 0 = 0) (h23 : pw.p23 0 = 0)
    (d s wcon q delt : Rat) (hds : d ≤ s) : wPass pw d s wcon q delt 0 = q * delt := by
  have hc : clip0 (d - s + 1 / 2 * 0) = 0 := by
    unfold clip0
    split <;> grind
  have hF : wF pw.p53 d s wcon q delt 0 = -(delt * q) := by
    unfold wF
    rw [hc, h53]
    grind
  have hD : wDF pw d s wcon delt 0 = 1 := by
    unfold wDF
    rw [hc, h23]
    grind
  unfold wPass
  rw [hF, hD]
  grind

/-- One plane step, impervious (label 220 with `RLOSS = 0`) and pervious (label 215), with the
Newton result fed to label 280. -/
def planeImperv (pw : Pow) (d s wcon ri delt war : Rat) : PlaneOut :=
  at220 d s ri 0 delt war (wNewton pw d s wcon (ri - 0) delt)

def planePerv (pw : Pow) (d s wcon ri rloss delt war : Rat) : PlaneOut :=
  at215 d s ri rloss delt war (wNewton pw d s wcon (ri - rloss) delt)

/-- **The plane step as a whole conserves water**, whatever the power functions are and whether
or not the eleven passes converged. -/
theorem planeImperv_balance (pw : Pow) (d s wcon ri delt war : Rat) (hΔ : delt ≠ 0) :
    balance d war ri delt (planeImperv pw d s wcon ri delt war) := by
  unfold planeImperv
  exact at220_balance d s ri 0 delt war _ hΔ

theorem planePerv_balance (pw : Pow) (d s wcon ri rloss delt war : Rat) (hΔ : delt ≠ 0) :
    balance d war ri delt (planePerv pw d s wcon ri rloss delt war) := by
  unfold planePerv
  exact at215_balance d s ri rloss delt war _ hΔ

end Swmm1
