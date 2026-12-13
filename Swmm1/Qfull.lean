import Swmm1.Tabular

/-!
# Stage 23. Transport Block: the iteration on QFULL (ROUT 55-82, TRAN423-438)

```
      ITER=NITER                                                        TRAN423
  115 CALL ROUTE(NITER)                                                 TRAN435
      ITER = ITER+1                                                     TRAN437
      IF(ITER.GT.NITER) GO TO 115                                       TRAN438
    5 IF (KFULL.EQ.1) GO TO 10                                          ROUT 55
      IF (SCF(M).EQ.GNO) GO TO 6                                        ROUT 56
    6 IF(ITER.GT.NITER) GO TO 7                                         ROUT 60
      QOLD=QFULL(M)                                                     ROUT 61
      A1 = A(M,1,1)/AFULL(M)                                            ROUT 62
      A2 = A(M,2,1)/AFULL(M)                                            ROUT 63
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66
    7 A1 = A(M,1,2)/AFULL(M)                                            ROUT 68
      A2 = A(M,2,2)/AFULL(M)                                            ROUT 69
    9 IF (WSLOPE.LT.SLOPE(M)) WSLOPE = SLOPE(M)                         ROUT 73
    8 QFULL(M) = P1(M)*SQRT(WSLOPE)                                     ROUT 74
      DELQ=ABS(QFULL(M)-QOLD)                                           ROUT 75
      IF(DELQ.LT..00002*QFULL(M)) ITER=0                                ROUT 76
      QFULL(M)=QOLD+(QFULL(M)-QOLD)/2.                                  ROUT 77
      QOLD=QFULL(M)                                                     ROUT 78
      IF (ITER-NITER.GE.NITER-1) ITER=0                                 ROUT 79
   10 C1(M) = AFULL(M)/QFULL(M)*DXDT(M)*WT/WD                           ROUT 80
      QMAX(M) = P4(M)*QFULL(M)                                          ROUT 81
  105 PS = Q(M,1,2)/QFULL(M)                                            ROUT144
      CALL FINDA(PS,A(M,1,2))                                           ROUT145
```
`target` is P1*SQRT(WSLOPE), the value ROUT 74 computes.  The square root is an unknown
non-decreasing function in these statements.
-/

namespace Swmm1

/-! ## Which time level a call reads -/

/-- TRAN423 starts ITER at NITER and TRAN437 adds one per call, so call number j+1 has
ITER = NITER + j.  ROUT 60 sends it to the new time level exactly when j > 0: the first call
reads the old level, every later call the level the call before it has just written. -/
theorem level_of_call (niter j : Nat) : niter + j > niter ↔ 0 < j := by omega

/-! ## One call moves QFULL half way (ROUT 77) -/

def qfullRelax (qold target : Rat) : Rat := qold + (target - qold) / 2

theorem relax_halves_gap (qold target : Rat) :
    target - qfullRelax qold target = (target - qold) / 2 := by
  unfold qfullRelax; grind

/-- The new QFULL lies between the old one and the target. -/
theorem relax_between (qold target : Rat) (h : qold ≤ target) :
    qold ≤ qfullRelax qold target ∧ qfullRelax qold target ≤ target := by
  have p := Rat.mul_nonneg (by grind : 0 ≤ target - qold) (by decide +kernel : (0 : Rat) ≤ 1 / 2)
  have e : qfullRelax qold target = qold + (target - qold) * (1 / 2) := by
    unfold qfullRelax; grind
  have e2 : target - (qold + (target - qold) * (1 / 2)) = (target - qold) * (1 / 2) := by grind
  rw [e]
  constructor <;> grind

/-- `k` calls against a target that stands still. -/
def relaxN (target : Rat) : Nat → Rat → Rat
  | 0, q => q
  | k + 1, q => relaxN target k (qfullRelax q target)

/-- After k calls the gap is the first gap over 2^k.  QFULL never arrives. -/
theorem relax_n_gap (target : Rat) (k : Nat) (q : Rat) :
    (target - relaxN target k q) * (2 : Rat) ^ k = target - q := by
  induction k generalizing q with
  | zero => show (target - q) * (2 : Rat) ^ 0 = target - q; simp
  | succ k ih =>
    show (target - relaxN target k (qfullRelax q target)) * (2 : Rat) ^ (k + 1) = target - q
    have h := ih (qfullRelax q target)
    have g := relax_halves_gap q target
    have e : (2 : Rat) ^ (k + 1) = (2 : Rat) ^ k * 2 := by
      rw [Rat.pow_succ]
    rw [e]
    generalize (2 : Rat) ^ k = p at *
    generalize relaxN target k (qfullRelax q target) = r at *
    have h2 : (target - r) * p * 2 = (target - qfullRelax q target) * 2 := by rw [h]
    rw [g] at h2
    grind

/-- With NITER = 4: from 10 toward 26 the four calls reach 25, one sixteenth short. -/
example : relaxN 26 4 10 = 25 := by decide +kernel

/-! ## The test at ROUT 75-76 -/

/-- The test compares the target with the QFULL of the call before, and the half step is
taken all the same.  When it passes, the stored QFULL is within half the tolerance. -/
theorem converged_within_half (qold target eps : Rat) (h1 : -(eps * target) < target - qold)
    (h2 : target - qold < eps * target) :
    -(eps * target) / 2 < target - qfullRelax qold target
      ∧ target - qfullRelax qold target < eps * target / 2 := by
  rw [relax_halves_gap]
  generalize eps * target = e at *
  generalize target - qold = g at *
  have hh : (0 : Rat) < 1 / 2 := by decide +kernel
  have p1 := Rat.mul_pos (by grind : 0 < g + e) hh
  have p2 := Rat.mul_pos (by grind : 0 < e - g) hh
  have e1 : g / 2 - -e / 2 = (g + e) * (1 / 2) := by grind
  have e2 : e / 2 - g / 2 = (e - g) * (1 / 2) := by grind
  constructor <;> grind

/-! ## QFULL never goes below the value FIRST gave it -/

/-- ROUT 73 and 74: the target is never below P1*SQRT(SLOPE). -/
theorem qfull_target_ge_base (r : Rat → Rat) (hr : ∀ x y, x ≤ y → r x ≤ r y)
    (p1 slope p2 d1 d2 dv : Rat) (hp : 0 ≤ p1) :
    p1 * r slope ≤ p1 * r (wslopeCard slope p2 d1 d2 dv) := by
  have h := hr slope (wslopeCard slope p2 d1 d2 dv) (wslope_ge_slope slope p2 d1 d2 dv)
  have k := Rat.mul_nonneg hp (by grind : 0 ≤ r (wslopeCard slope p2 d1 d2 dv) - r slope)
  grind

/-- One call keeps QFULL at or above the base value when the target is. -/
theorem relax_ge_base (base q t : Rat) (hq : base ≤ q) (ht : base ≤ t) : base ≤ qfullRelax q t := by
  have k := Rat.mul_nonneg (by grind : 0 ≤ (q - base) + (t - base)) (by decide +kernel : (0 : Rat) ≤ 1 / 2)
  have e : qfullRelax q t - base = ((q - base) + (t - base)) * (1 / 2) := by
    unfold qfullRelax; grind
  grind

/-- Any run of calls, each with its own target. -/
def relaxList : Rat → List Rat → Rat
  | q, [] => q
  | q, t :: ts => relaxList (qfullRelax q t) ts

/-- If every target is at or above the base value, so is QFULL after every call. -/
theorem qfull_ge_base (base : Rat) (ts : List Rat) (q : Rat) (hq : base ≤ q)
    (ht : ∀ t ∈ ts, base ≤ t) : base ≤ relaxList q ts := by
  induction ts generalizing q with
  | nil => exact hq
  | cons t ts ih =>
    show base ≤ relaxList (qfullRelax q t) ts
    apply ih
    · exact relax_ge_base base q t hq (ht t (by simp))
    · intro u hu
      exact ht u (by simp [hu])

/-! ## A uniform flow shows nothing -/

/-- With the same area and flow at both ends the two depths are the same entry of the table,
whatever it holds, and the velocity term is zero: the slope used is the conduit's own.  A
steady test cannot see a wrong depth table. -/
theorem wslope_uniform (d : Rat → Rat) (slope p2 a : Rat) :
    wslopeCard slope p2 (d a) (d a) 0 = slope := by
  unfold wslopeCard
  split <;> grind

/-! ## What a larger QFULL does -/

/-- ROUT 80: C1 times QFULL is a constant of the conduit and the time step. -/
theorem c1_times_qfull (wd wt dxdt afull qfull : Rat) (hq : qfull ≠ 0) :
    routC1 wd wt dxdt afull qfull * qfull = afull * dxdt * wt / wd := by
  unfold routC1
  rw [Rat.div_def, Rat.div_def, Rat.div_def]
  grind

/-- ROUT144: the same inflow is a smaller share of a larger QFULL. -/
theorem ps_falls_when_qfull_rises (q qf1 qf2 : Rat) (hq : 0 < q) (h1 : 0 < qf1) (h2 : qf1 < qf2) :
    q / qf2 < q / qf1 := by
  have hp2 : 0 < qf2 := by grind
  have i1 := Rat.inv_pos.mpr h1
  have i2 := Rat.inv_pos.mpr hp2
  have n1 : qf1 ≠ 0 := by grind
  have n2 : qf2 ≠ 0 := by grind
  rw [Rat.div_def, Rat.div_def]
  have e : q * qf1⁻¹ - q * qf2⁻¹ = q * (qf2 - qf1) * (qf1⁻¹ * qf2⁻¹) := by grind
  have k := Rat.mul_pos (Rat.mul_pos hq (by grind : 0 < qf2 - qf1)) (Rat.mul_pos i1 i2)
  grind

/-- And FINDA, which reads a curve that does not fall, gives it no more area: at the same
inflow the upstream end of the pipe holds less water.  `g` is the area FINDA returns for a
flow ratio. -/
theorem upstream_area_falls_when_qfull_rises (g : Rat → Rat) (hg : ∀ x y, x ≤ y → g x ≤ g y)
    (q qf1 qf2 : Rat) (hq : 0 < q) (h1 : 0 < qf1) (h2 : qf1 < qf2) :
    g (q / qf2) ≤ g (q / qf1) :=
  hg _ _ (Rat.le_of_lt (ps_falls_when_qfull_rises q qf1 qf2 hq h1 h2))

/-! ## The tolerance, the upward search, and a steady flow

```
      IF(ABS(PS+C1(M)*ALPHA+C2).LE.EPSIL) GO TO 150                     ROUT165
      IF (EPSIL.LE.0.0) EPSIL = 0.0001                                  TRAN133
```
The search runs upward from segment 1 (stage 22).  It reaches the segment below the right one
first.  That segment's line, carried past its end, crosses the line -C1*ALPHA - C2 a little
way into the right segment, and ROUT163 reads PS there on the true curve. -/

/-- The residual of such an answer is the change of slope between the two segments times the
distance of ALPHA past the table point they share, `(aL, qL)`. -/
theorem tab_neighbour_residual (qL aL si sL c1 c2 alpha : Rat)
    (h : qL + si * (alpha - aL) + c1 * alpha + c2 = 0) :
    (qL + sL * (alpha - aL)) + c1 * alpha + c2 = (sL - si) * (alpha - aL) := by
  grind

/-- In a steady state the four-point equation reduces to outflow minus inflow. -/
theorem steady_box (wd wt dxdt : Rat) (l : Lvl) : box wd wt dxdt l l = l.q2 - l.q1 := by
  unfold box; grind

/-- So a conduit that has settled on an answer with residual `r` passes on QFULL*WD*r more
than it receives, at every step. -/
theorem steady_gain (wd wt dxdt afull qfull alpha ps : Rat) (o : Lvl) (hq : qfull ≠ 0) (hw : wd ≠ 0)
    (hs : routCommit afull qfull o.a1 o.q1 alpha ps = o) :
    o.q2 - o.q1 = qfull * wd * (ps + routC1 wd wt dxdt afull qfull * alpha
        + routC2 wd wt dxdt qfull o o.a1 o.q1) := by
  have h := rout_box_residual wd wt dxdt afull qfull o.a1 o.q1 alpha ps o hq hw
  rw [hs, steady_box] at h
  exact h

end Swmm1
