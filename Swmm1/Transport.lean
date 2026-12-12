/-!
# Stage 10. Transport Block: the four-point continuity equation in ROUTE (ROUT 80-136)

Compiled with Lean 4.24.0 (`lake build`). Statements also checked in `checks/` (see FINDINGS.md).

```
      DATA WT/0.55/,WD/0.55/                                            ROUT 37
   10 C1(M) = AFULL(M)/QFULL(M)*DXDT(M)*WT/WD                           ROUT 80
   40 C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT 96
      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT 97
      C2 = C2/QFULL(M)/WD                                               ROUT 98
      ALPHA = A(M,2,1)/AFULL(M)                                         ROUT 99
      CALL NEWTON(ALPHA,PS,C1(M),C2,KFLAG)                              ROUT100
   45 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT103
      Q(M,2,2) = PS*QFULL(M)                                            ROUT104
      D=(PS+C11*ALPHA+C2)/(DPSI(ALPHA)+C11)                             NEWT 37
      IF (ABS(D).LE.EPSIL) GO TO 20                                     NEWT 38
```

`A(M,i,t)` and `Q(M,i,t)`: `i = 1` is the upstream end of conduit `M`, `i = 2` the downstream
end; `t = 1` is the old time level, `t = 2` the new one. `DXDT = DIST/DT` (FIRS107). NEWTON looks
for `ALPHA` with `PSI(ALPHA) + C1*ALPHA + C2 = 0`, where `PSI` is the tabulated normalised
flow-area curve of the conduit shape.

`PSI` is an unknown function here: the theorems hold for every shape table. Source: the
65-unit SWMM 1 archive (`engine_all/fortran`, the listing as printed); the C of that archive is
f2c output, statement for statement.
-/
namespace Swmm1

/-- One conduit at one time level: areas and flows at its two ends. -/
structure Lvl where
  a1 : Rat    -- A(M,1,t)  upstream area
  a2 : Rat    -- A(M,2,t)  downstream area
  q1 : Rat    -- Q(M,1,t)  upstream flow
  q2 : Rat    -- Q(M,2,t)  downstream flow

/-- The four-point continuity equation of the conduit between an old and a new time level,
divided by `DIST`: flow difference weighted `WD` to the new level, area change weighted `WT`
to the downstream end. Zero means the scheme is satisfied. -/
def box (wd wt dxdt : Rat) (o n : Lvl) : Rat :=
  wd * (n.q2 - n.q1) + (1 - wd) * (o.q2 - o.q1)
    + dxdt * (wt * (n.a2 - o.a2) + (1 - wt) * (n.a1 - o.a1))

/-- `C1`, ROUT 80. -/
def routC1 (wd wt dxdt afull qfull : Rat) : Rat := afull / qfull * dxdt * wt / wd

/-- `C2`, ROUT 96-98. `a1n` and `q1n` are the new upstream values `A(M,1,2)`, `Q(M,1,2)`,
already known when the conduit is routed. -/
def routC2 (wd wt dxdt qfull : Rat) (o : Lvl) (a1n q1n : Rat) : Rat :=
  ((1 - wd) * o.q2 - (1 - wd) * o.q1 - wd * q1n
    + dxdt * ((1 - wt) * a1n - (1 - wt) * o.a1 - wt * o.a2)) / qfull / wd

/-- ROUT103-104: the new level stored after NEWTON returns `alpha` and `ps`. -/
def routCommit (afull qfull a1n q1n alpha ps : Rat) : Lvl :=
  { a1 := a1n, q1 := q1n, a2 := alpha * afull, q2 := ps * qfull }

/-- **What ROUTE stores, measured against the continuity equation.** For ANY `alpha` and `ps`,
the four-point equation is off by `QFULL*WD` times the quantity NEWTON drives to zero. -/
theorem rout_box_residual (wd wt dxdt afull qfull a1n q1n alpha ps : Rat) (o : Lvl)
    (hq : qfull ≠ 0) (hw : wd ≠ 0) :
    box wd wt dxdt o (routCommit afull qfull a1n q1n alpha ps)
      = qfull * wd * (ps + routC1 wd wt dxdt afull qfull * alpha
          + routC2 wd wt dxdt qfull o a1n q1n) := by
  simp only [box, routCommit, routC1, routC2]
  grind

/-- **An exact root of NEWTON's equation satisfies the four-point continuity equation exactly.** -/
theorem rout_box_exact (wd wt dxdt afull qfull a1n q1n alpha ps : Rat) (o : Lvl)
    (hq : qfull ≠ 0) (hw : wd ≠ 0)
    (hroot : ps + routC1 wd wt dxdt afull qfull * alpha + routC2 wd wt dxdt qfull o a1n q1n = 0) :
    box wd wt dxdt o (routCommit afull qfull a1n q1n alpha ps) = 0 := by
  rw [rout_box_residual wd wt dxdt afull qfull a1n q1n alpha ps o hq hw, hroot]
  grind

/-- **NEWTON's exit.** NEWT 37-38 return when `D = (PS + C1*ALPHA + C2)/(DPSI + C1)` is within
`EPSIL`. The continuity equation is then off by `QFULL*WD*D*(DPSI + C1)`: the tolerance is on
the step in `ALPHA`, and the flow imbalance it permits grows with the slope of the curve. -/
theorem rout_newton_exit (wd wt dxdt afull qfull a1n q1n alpha ps dpsi d : Rat) (o : Lvl)
    (hq : qfull ≠ 0) (hw : wd ≠ 0) (hden : dpsi + routC1 wd wt dxdt afull qfull ≠ 0)
    (hd : d = (ps + routC1 wd wt dxdt afull qfull * alpha + routC2 wd wt dxdt qfull o a1n q1n)
      / (dpsi + routC1 wd wt dxdt afull qfull)) :
    box wd wt dxdt o (routCommit afull qfull a1n q1n alpha ps)
      = qfull * wd * (d * (dpsi + routC1 wd wt dxdt afull qfull)) := by
  rw [rout_box_residual wd wt dxdt afull qfull a1n q1n alpha ps o hq hw]
  generalize routC1 wd wt dxdt afull qfull = c1 at *
  generalize routC2 wd wt dxdt qfull o a1n q1n = c2 at *
  have e : d * (dpsi + c1) = ps + c1 * alpha + c2 := by
    rw [hd]
    grind
  rw [e]

/-- **At most one root.** If the flow-area curve does not fall and `C1 > 0`, the equation
`PSI(ALPHA) + C1*ALPHA + C2 = 0` cannot have two solutions. -/
theorem rout_root_unique (psi : Rat → Rat) (hpsi : ∀ x y, x ≤ y → psi x ≤ psi y)
    (c1 c2 a b : Rat) (hc : 0 < c1)
    (ha : psi a + c1 * a + c2 = 0) (hb : psi b + c1 * b + c2 = 0) : a = b := by
  by_cases h1 : a < b
  · have hm := hpsi a b (Rat.le_of_lt h1)
    have hp : 0 < c1 * (b - a) := Rat.mul_pos hc (by grind)
    grind
  · by_cases h2 : b < a
    · have hm := hpsi b a (Rat.le_of_lt h2)
      have hp : 0 < c1 * (a - b) := Rat.mul_pos hc (by grind)
      grind
    · grind

/-! ## The four exits that give up (ROUT113-136)

When NEWTON reports no convergence (`KFLAG = 2`) ROUTE stores one of four substitutes. None of
them is tested against the continuity equation. Each theorem gives what is left of it. -/

/-- ROUT118-119: `A(M,2,2) = A(M,2,1)` ; `Q(M,2,2) = Q(M,2,1)`, the old downstream values. -/
theorem rout_keep_old (wd wt dxdt a1n q1n : Rat) (o : Lvl) :
    box wd wt dxdt o { a1 := a1n, q1 := q1n, a2 := o.a2, q2 := o.q2 }
      = o.q2 - wd * q1n - (1 - wd) * o.q1 + dxdt * (1 - wt) * (a1n - o.a1) := by
  simp only [box]
  grind

/-- ROUT125-126: `Q(M,2,2) = QFULL(M)` ; `A(M,2,2) = AFULL(M)`. -/
theorem rout_set_full (wd wt dxdt afull qfull a1n q1n : Rat) (o : Lvl) :
    box wd wt dxdt o { a1 := a1n, q1 := q1n, a2 := afull, q2 := qfull }
      = wd * (qfull - q1n) + (1 - wd) * (o.q2 - o.q1)
        + dxdt * (wt * (afull - o.a2) + (1 - wt) * (a1n - o.a1)) := by
  simp only [box]

/-- ROUT131-132: `Q(M,2,2) = 0.0` ; `A(M,2,2) = 0.0`. -/
theorem rout_set_zero (wd wt dxdt a1n q1n : Rat) (o : Lvl) :
    box wd wt dxdt o { a1 := a1n, q1 := q1n, a2 := 0, q2 := 0 }
      = -(wd * q1n) + (1 - wd) * (o.q2 - o.q1)
        + dxdt * ((1 - wt) * (a1n - o.a1) - wt * o.a2) := by
  simp only [box]
  grind

/-- ROUT134-135: `Q(M,2,2) = Q(M,1,2)` ; `A(M,2,2) = A(M,1,2)`, the new upstream values passed
straight through. -/
theorem rout_pass_upstream (wd wt dxdt a1n q1n : Rat) (o : Lvl) :
    box wd wt dxdt o { a1 := a1n, q1 := q1n, a2 := a1n, q2 := q1n }
      = (1 - wd) * (o.q2 - o.q1) + dxdt * (a1n - wt * o.a2 - (1 - wt) * o.a1) := by
  simp only [box]
  grind

/-- Steady uniform flow (old and new, upstream and downstream all equal) satisfies the equation,
so a substitute costs nothing only when the conduit was not changing anyway. -/
theorem rout_steady_exact (wd wt dxdt a q : Rat) :
    box wd wt dxdt { a1 := a, a2 := a, q1 := q, q2 := q } { a1 := a, a2 := a, q1 := q, q2 := q } = 0 := by
  simp only [box]
  grind

/-! ## What the scheme conserves over a run -/

/-- The volume the scheme keeps track of, per unit length: the two end areas weighted `WT`
downstream and `1 - WT` upstream. With `WT = 0.55` it is not the plain average. -/
def wvol (wt : Rat) (l : Lvl) : Rat := wt * l.a2 + (1 - wt) * l.a1

/-- Net outflow over one step, weighted `WD` to the new time level. -/
def netOut (wd : Rat) (o n : Lvl) : Rat := wd * (n.q2 - n.q1) + (1 - wd) * (o.q2 - o.q1)

theorem box_split (wd wt dxdt : Rat) (o n : Lvl) :
    box wd wt dxdt o n = netOut wd o n + dxdt * (wvol wt n - wvol wt o) := by
  simp only [box, netOut, wvol]
  grind

/-- Sum of the continuity residuals along a run of time levels. -/
def sumBox (wd wt dxdt : Rat) : Lvl → List Lvl → Rat
  | _, [] => 0
  | o, n :: rest => box wd wt dxdt o n + sumBox wd wt dxdt n rest

/-- Sum of the weighted net outflows along the run. -/
def sumNet (wd : Rat) : Lvl → List Lvl → Rat
  | _, [] => 0
  | o, n :: rest => netOut wd o n + sumNet wd n rest

/-- The last time level of the run. -/
def lastLvl : Lvl → List Lvl → Lvl
  | o, [] => o
  | _, n :: rest => lastLvl n rest

/-- **Ledger of a conduit over any number of steps**: the residuals add up to the weighted net
outflow plus `DXDT` times the change in the weighted volume. -/
theorem rout_run (wd wt dxdt : Rat) (ls : List Lvl) :
    ∀ o : Lvl, sumBox wd wt dxdt o ls
      = sumNet wd o ls + dxdt * (wvol wt (lastLvl o ls) - wvol wt o) := by
  induction ls with
  | nil =>
    intro o
    show (0 : Rat) = 0 + dxdt * (wvol wt o - wvol wt o)
    grind
  | cons n rest ih =>
    intro o
    show box wd wt dxdt o n + sumBox wd wt dxdt n rest
      = netOut wd o n + sumNet wd n rest + dxdt * (wvol wt (lastLvl n rest) - wvol wt o)
    rw [ih n, box_split]
    grind

/-- **If every step satisfies the four-point equation, the weighted volume changes by exactly
the weighted net inflow.** What is conserved is `WT*A_down + (1-WT)*A_up`, with flows weighted
`WD` in time. -/
theorem rout_run_conserves (wd wt dxdt : Rat) (ls : List Lvl) (o : Lvl)
    (h : sumBox wd wt dxdt o ls = 0) :
    dxdt * (wvol wt (lastLvl o ls) - wvol wt o) = -(sumNet wd o ls) := by
  have hr := rout_run wd wt dxdt ls o
  rw [h] at hr
  grind

end Swmm1
