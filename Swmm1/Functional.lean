import Swmm1.Transport

/-!
# Stage 24. Transport Block: conduits with a functional flow-area curve (PSI, DPSI, NEWTON)

Cards: PSI 43-87, DPSI 46-84, NEWT 31-55, FIRS 60-101.  Types 2 (rectangular), 10 (modified
basket-handle), 11 (rectangular, triangular bottom) and 12 (rectangular, round bottom) are
solved by NEWTON with PSI for the curve and DPSI for its slope.

Core Lean has no derivatives.  The slope statements here are the algebra that the product,
chain and power rules leave: for PSI = ALPHA*c with c = u**(2/3), the slope is
c + ALPHA*(2/3*c/u)*u'.  That the cards' PSI really has that slope is checked symbolically and
numerically in `checks/` (sympy, and a central difference on the port).
-/

namespace Swmm1

/-! ## The rectangular section (FIRS 60-65, PSI 43-47)

```
   20 AFULL(M) = GEOM1(M)*GEOM2(M)                                      FIRS 60
      RH = AFULL(M)/(2.0*(GEOM1(M)+GEOM2(M)))                           FIRS 61
      P5(M) = GEOM1(M)/GEOM2(M)                                         FIRS 63
      P6(M) = -1.333333*P5(M)                                           FIRS 64
      P7(M) = 2.0*P5(M)+2.0                                             FIRS 65
      AAA = 2.0*R*ALPHA+1.0                                             PSI  45
      CATH = (ALPHA*P7(M)/AAA)**0.6666667                               PSI  46
      PSI = ALPHA*CATH                                                  PSI  47
```
`d` is the height GEOM1, `w` the width GEOM2. -/

/-- The quantity under the power is the hydraulic radius at depth ALPHA*d over the hydraulic
radius of the full, closed section. -/
theorem rect_radius_ratio (alpha d w : Rat) (hd : 0 < d) (hw : 0 < w) (ha : 0 ≤ alpha) :
    (alpha * d * w / (w + 2 * alpha * d)) / (d * w / (2 * (d + w)))
      = alpha * (2 * (d / w) + 2) / (2 * (d / w) * alpha + 1) := by
  have h1 : w ≠ 0 := by grind
  have h2 : d ≠ 0 := by grind
  have p := Rat.mul_nonneg (Rat.mul_nonneg (by decide +kernel : (0 : Rat) ≤ 2) ha) (Rat.le_of_lt hd)
  have h3 : w + 2 * alpha * d ≠ 0 := by grind
  have q := Rat.mul_pos hd hw
  have h4 : d * w ≠ 0 := by grind
  have h5 : 2 * (d + w) ≠ 0 := by grind
  have r : 2 * (d / w) * alpha + 1 = (w + 2 * alpha * d) / w := by
    rw [Rat.div_def, Rat.div_def]; grind
  have h6 : 2 * (d / w) * alpha + 1 ≠ 0 := by
    rw [r, Rat.div_def]
    intro z
    rcases Rat.mul_eq_zero.mp z with a | b
    · exact h3 a
    · have : w * w⁻¹ = 1 := by grind
      grind
  rw [Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def]
  rw [Rat.div_def] at h6
  grind

/-! ## The slope of ALPHA*u**(2/3) when u = ALPHA*K/L and L is linear in ALPHA

`c` stands for u**(2/3), `k` for the slope of L. -/

/-- Product, chain and power rule, with the quotient rule for u, reduce to one formula. -/
theorem slope_general (c u alpha kk l k : Rat) (hu : u = alpha * kk / l) (ha : alpha ≠ 0)
    (hk : kk ≠ 0) (hl : l ≠ 0) :
    c + alpha * (2 / 3 * c / u) * (kk / l - alpha * kk * k / (l * l))
      = c * (5 / 3 - 2 / 3 * alpha * k / l) := by
  have hll : l * l ≠ 0 := by
    intro z
    rcases Rat.mul_eq_zero.mp z with a | b
    · exact hl a
    · exact hl b
  have hun : alpha * kk ≠ 0 := by
    intro z
    rcases Rat.mul_eq_zero.mp z with a | b
    · exact ha a
    · exact hk b
  have hx : alpha * kk / l ≠ 0 := by
    intro z
    rw [Rat.div_def] at z
    have z2 : alpha * kk * l⁻¹ * l = 0 := by rw [z]; grind
    have z3 : alpha * kk = 0 := by grind
    exact hun z3
  rw [hu]
  generalize hxe : alpha * kk / l = x at *
  rw [Rat.div_def] at hxe
  rw [Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def]
  have i1 : x * x⁻¹ = 1 := by grind
  have i2 : l * l⁻¹ = 1 := by grind
  have i3 : (l * l) * (l * l)⁻¹ = 1 := by grind
  have i4 : (l * l)⁻¹ = l⁻¹ * l⁻¹ := by grind
  rw [i4]
  have i5 : x⁻¹ * (alpha * kk) = l := by
    have t : x⁻¹ * (alpha * kk * l⁻¹) * l = x⁻¹ * (alpha * kk) := by grind
    rw [hxe] at t
    grind
  have main : alpha * (2 / 3 * c * x⁻¹) * (kk * l⁻¹ - alpha * kk * k * (l⁻¹ * l⁻¹))
      = 2 / 3 * c * (x⁻¹ * (alpha * kk)) * l⁻¹ * (1 - alpha * k * l⁻¹) := by grind
  rw [i5] at main
  have fin : 2 / 3 * c * l * l⁻¹ * (1 - alpha * k * l⁻¹) = 2 / 3 * c * (1 - alpha * k * l⁻¹) := by grind
  rw [fin] at main
  grind

/-- DPSI 50, the rectangular conduit: `CATH*(P6*ALPHA/AAA+1.666667)` with P6 = -4/3*R is that
slope (K = P7, L = AAA = 2*R*ALPHA+1). -/
theorem dpsi_rect_card_is_slope (c alpha r aaa : Rat) :
    c * (5 / 3 - 2 / 3 * alpha * (2 * r) / aaa) = c * ((-(4 / 3) * r) * alpha / aaa + 5 / 3) := by
  rw [Rat.div_def, Rat.div_def]; grind

/-- DPSI 75, rectangular with triangular bottom, above the triangle: the card is that slope
(L = AAA, of slope 2*GEOM1-GEOM3). -/
theorem dpsi_tri_card_is_slope (c alpha aaa g1 g3 : Rat) :
    c * (5 / 3 - 2 / 3 * alpha * (2 * g1 - g3) / aaa)
      = c * (-(2 / 3) * alpha / aaa * (2 * g1 - g3) + 5 / 3) := by
  rw [Rat.div_def, Rat.div_def]; grind

/-! ## Rectangular with round bottom, above the arc (PSI 83-86, DPSI 83)

```
  125 IF (ALPHA.GT.ALFMAX(NT)) GO TO 25                                 PSI  82
      D1 = GEOM3(M)*P5(M)+2.0*GEOM1(M)+GEOM2(M)                         PSI  83
      D2 = GEOM3(M)*P5(M)+2.0/GEOM2(M)*(AFULL(M)*ALPHA-P6(M))           PSI  84
      CATH = (ALPHA*D1/D2)**0.6666667                                   PSI  85
      PSI = ALPHA*CATH                                                  PSI  86
      DPSI = CATH*(1.666667-1.333333*AFULL(M)/GEOM2(M)/D2)              DPSI 83
```
Here L = D2, whose slope in ALPHA is 2*AFULL/GEOM2. -/

/-- The card leaves out a factor ALPHA in its second term.  It is below the slope by
CATH * 4/3 * AFULL/(GEOM2*D2) * (1 - ALPHA). -/
theorem dpsi_round_card_gap (c alpha afull w d2 : Rat) :
    c * (5 / 3 - 4 / 3 * afull / w / d2) - c * (5 / 3 - 2 / 3 * alpha * (2 * afull / w) / d2)
      = -(c * (4 / 3) * (afull / w / d2) * (1 - alpha)) := by
  rw [Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def]; grind

/-- So everywhere below ALPHA = 1 the card gives NEWTON too small a slope. -/
theorem dpsi_round_card_low (c alpha afull w d2 : Rat) (hc : 0 < c) (ha : alpha < 1)
    (hf : 0 < afull) (hw : 0 < w) (hd : 0 < d2) :
    c * (5 / 3 - 4 / 3 * afull / w / d2) < c * (5 / 3 - 2 / 3 * alpha * (2 * afull / w) / d2) := by
  have g := dpsi_round_card_gap c alpha afull w d2
  have p1 : 0 < afull / w / d2 := by
    rw [Rat.div_def, Rat.div_def]
    exact Rat.mul_pos (Rat.mul_pos hf (Rat.inv_pos.mpr hw)) (Rat.inv_pos.mpr hd)
  have p2 := Rat.mul_pos (Rat.mul_pos (Rat.mul_pos hc (by decide +kernel : (0 : Rat) < 4 / 3)) p1)
    (by grind : 0 < 1 - alpha)
  grind

/-! ## Rectangular with round bottom, in the arc (PSI 77-80, DPSI 80)

```
      ALF = ALPHA*AFULL(M)/(3.1415965*GEOM3(M)*GEOM3(M))                PSI  77
      PSI = QNORM(1,I)+(QNORM(1,I+1)-QNORM(1,I))/0.02*(ALF-ANORM(1,I))  PSI  79
      PSI = PSI*P7(M)                                                   PSI  80
      DPSI = (QNORM(1,I+1)-QNORM(1,I))/0.02*P7(M)                       DPSI 80
      DPSI = CATH*(-1.333333*R*ALF/AAA+1.666667)*AFULL(M)/GEOM3(M)      DPSI 63X
```
PSI is read from the circular table at ALF = k*ALPHA, k = AFULL/(pi*GEOM3**2).  On one table
segment it is (s*ALF + b)*P7. -/

/-- The slope in ALPHA is s*P7*k.  DPSI 80 gives s*P7: the factor k is missing.  DPSI 63X, the
same situation for the basket-handle, carries its factor AFULL/GEOM3. -/
theorem round_bottom_chain_factor (s b p7 k a h : Rat) (hh : h ≠ 0) :
    ((s * (k * (a + h)) + b) * p7 - (s * (k * a) + b) * p7) / h = s * p7 * k := by
  rw [Rat.div_def]
  have e : (s * (k * (a + h)) + b) * p7 - (s * (k * a) + b) * p7 = s * p7 * k * h := by grind
  rw [e]; grind

/-! ## The modified basket-handle, in the arch (DPSI 67)

```
  105 DPSI = (PSI(ALPHA+0.0005)-PSI(ALPHA-0.0005))/0.01                 DPSI 67
```
-/

/-- The two points are 0.001 apart and the difference is divided by 0.01: the card returns one
tenth of the central difference. -/
theorem central_difference_tenth (fp fm : Rat) :
    (fp - fm) / (1 / 100) = 1 / 10 * ((fp - fm) / (1 / 1000)) := by
  have e1 : ((1 : Rat) / 100)⁻¹ = 100 := by decide +kernel
  have e2 : ((1 : Rat) / 1000)⁻¹ = 1000 := by decide +kernel
  rw [Rat.div_def (fp - fm) (1 / 100), Rat.div_def (fp - fm) (1 / 1000), e1, e2]; grind

/-- On a straight stretch of slope m the card returns m/10. -/
theorem basket_slope_tenth (m b a : Rat) :
    ((m * (a + 1 / 2000) + b) - (m * (a - 1 / 2000) + b)) / (1 / 100) = m / 10 := by
  have e1 : ((1 : Rat) / 100)⁻¹ = 100 := by decide +kernel
  rw [Rat.div_def _ (1 / 100), e1]; grind

/-! ## What a wrong slope does to NEWTON (NEWT 36-39)

```
      PS = PSI(ALPHA)                                                   NEWT 36
      D=(PS+C11*ALPHA+C2)/(DPSI(ALPHA)+C11)                             NEWT 37
      IF (ABS(D).LE.EPSIL) GO TO 20                                     NEWT 38
      ALPHA = ALPHA-D                                                   NEWT 39
```
Near the root the function is (m + C1)*e, with m the true slope of PSI and e the error in
ALPHA.  `g` is what DPSI returns. -/

/-- One pass turns the error e into e*(g - m)/(g + C1). -/
theorem newton_error_step (m g c1 e : Rat) (h : g + c1 ≠ 0) :
    e - (m + c1) * e / (g + c1) = e * (g - m) / (g + c1) := by
  rw [Rat.div_def, Rat.div_def]
  have k : (g + c1) * (g + c1)⁻¹ = 1 := by grind
  grind

/-- With g = m/10 and C1 = 0, which is how FINDA calls NEWTON, each pass multiplies the error
by -9. -/
theorem newton_tenth_c1_zero (m e : Rat) (hm : m ≠ 0) : e - (m + 0) * e / (m / 10 + 0) = -9 * e := by
  have hx : m / 10 + 0 ≠ 0 := by
    intro z
    have : m = 0 := by grind
    exact hm this
  generalize hxe : m / 10 + 0 = x at *
  rw [Rat.div_def]
  have i1 : x * x⁻¹ = 1 := by grind
  have i2 : m = 10 * x := by grind
  rw [i2]
  have main : e - (10 * x + 0) * e * x⁻¹ = e - 10 * e * (x * x⁻¹) := by grind
  rw [main, i1]; grind

/-- With g = m/10 the passes close in on the root only when C1 is more than four fifths of
the true slope. -/
theorem newton_tenth_contracts_iff (m c1 : Rat) : 9 / 10 * m < m / 10 + c1 ↔ 4 / 5 * m < c1 := by
  have e : 9 / 10 * m - m / 10 = 4 / 5 * m := by grind
  generalize 9 / 10 * m = x at *
  generalize m / 10 = y at *
  generalize 4 / 5 * m = z at *
  constructor <;> intro h <;> grind

/-- Whatever DPSI returns, a pass that moves ALPHA by nothing is on the root: a wrong slope can
stop NEWTON from arriving, but cannot make it arrive somewhere else. -/
theorem newton_fixed_point (f g c1 : Rat) (h : g + c1 ≠ 0) (hd : f / (g + c1) = 0) : f = 0 := by
  rw [Rat.div_def] at hd
  rcases Rat.mul_eq_zero.mp hd with a | b
  · exact a
  · have k : (g + c1) * (g + c1)⁻¹ = 1 := by grind
    rw [b] at k
    grind

/-! ## Above ALFMAX (PSI 49, DPSI 52)

```
   25 PSI = P4(M)+(ALPHA-ALFMAX(NT))*(1.0-P4(M))/(1.0-ALFMAX(NT))       PSI  49
   35 DPSI = (1.0-P4(M))/(1.0-ALFMAX(NT))                               DPSI 52
```
-/

def psiExt (p4 am alpha : Rat) : Rat := p4 + (alpha - am) * (1 - p4) / (1 - am)

/-- The straight line joins the curve at ALFMAX and reaches 1 at ALPHA = 1. -/
theorem psi_extension_ends (p4 am : Rat) (h : am ≠ 1) : psiExt p4 am am = p4 ∧ psiExt p4 am 1 = 1 := by
  have hne : 1 - am ≠ 0 := by grind
  unfold psiExt
  constructor
  · rw [Rat.div_def]; grind
  · rw [Rat.div_def]
    have k : (1 - am) * (1 - am)⁻¹ = 1 := by grind
    grind

/-- And DPSI 52 is its slope. -/
theorem psi_extension_slope (p4 am a1 a2 : Rat) :
    psiExt p4 am a2 - psiExt p4 am a1 = (1 - p4) / (1 - am) * (a2 - a1) := by
  unfold psiExt
  rw [Rat.div_def, Rat.div_def, Rat.div_def]; grind

end Swmm1
