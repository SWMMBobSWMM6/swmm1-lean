import Swmm1.Loops
/-!
# Stage 12. Storage Block: level-pool routing (SROUTE, INTERP), and the DO-loop reading list

Compiled with Lean 4.24.0 (`lake build`). Statements also checked in `checks/` (see FINDINGS.md).

```
        DT2    = DT/2.0                                                 SROU 31
 1000   TERM   = (QINSTL + QINST)*DT2 - (QOUSTL*DT2                     SROU 33
     *           - STORL)                                               SROU 34
      IF (TERM .GE. 0.0)  GO TO 2000                                    SROU 35
        TERM   = 0.0                                                    SROU 38
      CALL INTERP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)                    SROU 47
        STOR  = TERM - O2DT2                                            SROU 50
        QOUST = O2DT2/DT2                                               SROU 51
        AO2DT2(I) = QOUT*DT2                                            STRD318
 4150   ATERM(I)  = QOUT*DT2 + STOR                                     STRD319
 4000   YE = Y(J-1) + (Y(J)-Y(J-1))*(XE-X(J-1))/(X(J)-X(J-1))           INTE 30
```

`QINSTL`, `QOUSTL`, `STORL` are the inflow, outflow and storage of the last step, `QINST` the
new inflow. The table pairs `ATERM = O*DT/2 + S` with `AO2DT2 = O*DT/2`; INTERP reads
`O2DT2` off it at `TERM`. Source: `engine_all/fortran` (SROUTE.f, INTERP.f, STRDAT.f).
-/
namespace Swmm1

/-- `TERM`, SROU 33-34. -/
def srouteTerm (qinl qin qoul storl dt2 : Rat) : Rat := (qinl + qin) * dt2 - (qoul * dt2 - storl)

/-- SROU 35-38: a negative `TERM` is printed and reset to zero. -/
def srouteClip (term : Rat) : Rat := if term ≥ 0 then term else 0

/-- What SROUTE stores (SROU 50-51) for the value `o2dt2` that INTERP returned. -/
structure SOut where
  stor : Rat
  qout : Rat

def srouteStore (term o2dt2 dt2 : Rat) : SOut := { stor := term - o2dt2, qout := o2dt2 / dt2 }

/-- **Level-pool routing conserves for every table value.** While `TERM` is not negative, the
storage changes by exactly `DT/2` times (old plus new inflow minus old plus new outflow),
whatever INTERP read from the table. A wrong or coarse table changes the outflow, never the
water balance. -/
theorem sroute_balance (qinl qin qoul storl dt2 o2dt2 : Rat) (hdt : dt2 ≠ 0)
    (hpos : 0 ≤ srouteTerm qinl qin qoul storl dt2) :
    (srouteStore (srouteClip (srouteTerm qinl qin qoul storl dt2)) o2dt2 dt2).stor - storl
      = dt2 * (qinl + qin - qoul
          - (srouteStore (srouteClip (srouteTerm qinl qin qoul storl dt2)) o2dt2 dt2).qout) := by
  have hc : srouteClip (srouteTerm qinl qin qoul storl dt2) = srouteTerm qinl qin qoul storl dt2 := by
    unfold srouteClip
    rw [if_pos hpos]
  rw [hc]
  show srouteTerm qinl qin qoul storl dt2 - o2dt2 - storl = dt2 * (qinl + qin - qoul - o2dt2 / dt2)
  unfold srouteTerm
  grind

/-- **The reset makes water.** When `TERM` is negative and SROU 38 sets it to zero, the stored
state is ahead of the balance by exactly `-TERM` cubic feet. -/
theorem sroute_reset_makes_water (qinl qin qoul storl dt2 o2dt2 : Rat) (hdt : dt2 ≠ 0)
    (hneg : srouteTerm qinl qin qoul storl dt2 < 0) :
    (srouteStore (srouteClip (srouteTerm qinl qin qoul storl dt2)) o2dt2 dt2).stor - storl
      - dt2 * (qinl + qin - qoul
          - (srouteStore (srouteClip (srouteTerm qinl qin qoul storl dt2)) o2dt2 dt2).qout)
      = -(srouteTerm qinl qin qoul storl dt2) := by
  have hn : ¬ srouteTerm qinl qin qoul storl dt2 ≥ 0 := by grind
  have hc : srouteClip (srouteTerm qinl qin qoul storl dt2) = 0 := by
    unfold srouteClip
    rw [if_neg hn]
  rw [hc]
  show (0 : Rat) - o2dt2 - storl - dt2 * (qinl + qin - qoul - o2dt2 / dt2)
    = -(srouteTerm qinl qin qoul storl dt2)
  unfold srouteTerm
  grind

/-- **When the reset cannot happen.** If the basin holds at least half a time step of its own
outflow (`S ≥ O*DT/2`) and the inflows are not negative, `TERM` is not negative. The limit on the
time step is `DT ≤ 2*S/O`, twice the detention time. -/
theorem sroute_no_reset (qinl qin qoul storl dt2 : Rat) (h1 : qoul * dt2 ≤ storl)
    (h2 : 0 ≤ qinl + qin) (h3 : 0 ≤ dt2) : 0 ≤ srouteTerm qinl qin qoul storl dt2 := by
  have p := Rat.mul_nonneg h2 h3
  unfold srouteTerm
  grind

/-- On a table point SROUTE returns that point's storage and outflow (STRD318-319). -/
theorem sroute_on_node (qout stor dt2 : Rat) (hdt : dt2 ≠ 0) :
    (srouteStore (qout * dt2 + stor) (qout * dt2) dt2).stor = stor
      ∧ (srouteStore (qout * dt2 + stor) (qout * dt2) dt2).qout = qout := by
  constructor
  · show qout * dt2 + stor - qout * dt2 = stor
    grind
  · show qout * dt2 / dt2 = qout
    grind

/-! ## INTERP between two table points (INTE 30) -/

def lerp (x0 y0 x1 y1 xe : Rat) : Rat := y0 + (y1 - y0) * (xe - x0) / (x1 - x0)

theorem lerp_at_nodes (x0 y0 x1 y1 : Rat) (hx : x0 ≠ x1) :
    lerp x0 y0 x1 y1 x0 = y0 ∧ lerp x0 y0 x1 y1 x1 = y1 := by
  have hne : x1 - x0 ≠ 0 := by grind
  unfold lerp
  constructor <;> grind

/-- Between two points of a rising table the interpolated value stays between the two table
values. -/
theorem lerp_between (x0 y0 x1 y1 xe : Rat) (hx : x0 < x1) (h0 : x0 ≤ xe) (h1 : xe ≤ x1)
    (hy : y0 ≤ y1) : y0 ≤ lerp x0 y0 x1 y1 xe ∧ lerp x0 y0 x1 y1 xe ≤ y1 := by
  have hd : 0 < x1 - x0 := by grind
  have hne : x1 - x0 ≠ 0 := by grind
  have hθ0 : 0 ≤ (xe - x0) / (x1 - x0) := by
    rw [Rat.div_def]
    exact Rat.mul_nonneg (by grind) (Rat.le_of_lt (Rat.inv_pos.mpr hd))
  have hφ0 : 0 ≤ (x1 - xe) / (x1 - x0) := by
    rw [Rat.div_def]
    exact Rat.mul_nonneg (by grind) (Rat.le_of_lt (Rat.inv_pos.mpr hd))
  have hsum : (xe - x0) / (x1 - x0) + (x1 - xe) / (x1 - x0) = 1 := by grind
  have e : lerp x0 y0 x1 y1 xe = y0 + (y1 - y0) * ((xe - x0) / (x1 - x0)) := by
    unfold lerp
    grind
  rw [e]
  generalize (xe - x0) / (x1 - x0) = θ at *
  generalize (x1 - xe) / (x1 - x0) = φ at *
  have hφ : 0 ≤ 1 - θ := by grind
  have p1 := Rat.mul_nonneg (by grind : 0 ≤ y1 - y0) hθ0
  have p2 := Rat.mul_nonneg (by grind : 0 ≤ y1 - y0) hφ
  constructor <;> grind

/-- **Interpolation cannot make the storage negative.** If both table points have
`AO2DT2 ≤ ATERM` (storage not negative), the value read between them is no more than `TERM`, so
`STOR = TERM - O2DT2 ≥ 0`. -/
theorem lerp_storage_nonneg (x0 y0 x1 y1 xe : Rat) (hx : x0 < x1) (h0 : x0 ≤ xe) (h1 : xe ≤ x1)
    (hs0 : y0 ≤ x0) (hs1 : y1 ≤ x1) : lerp x0 y0 x1 y1 xe ≤ xe := by
  have hd : 0 < x1 - x0 := by grind
  have hne : x1 - x0 ≠ 0 := by grind
  have hθ0 : 0 ≤ (xe - x0) / (x1 - x0) := by
    rw [Rat.div_def]
    exact Rat.mul_nonneg (by grind) (Rat.le_of_lt (Rat.inv_pos.mpr hd))
  have hφ0 : 0 ≤ (x1 - xe) / (x1 - x0) := by
    rw [Rat.div_def]
    exact Rat.mul_nonneg (by grind) (Rat.le_of_lt (Rat.inv_pos.mpr hd))
  have hsum : (xe - x0) / (x1 - x0) + (x1 - xe) / (x1 - x0) = 1 := by grind
  have hxe : (xe - x0) / (x1 - x0) * (x1 - x0) = xe - x0 := by grind
  have e : lerp x0 y0 x1 y1 xe = y0 + (y1 - y0) * ((xe - x0) / (x1 - x0)) := by
    unfold lerp
    grind
  rw [e]
  generalize (xe - x0) / (x1 - x0) = θ at *
  generalize (x1 - xe) / (x1 - x0) = φ at *
  have hφ : 0 ≤ 1 - θ := by grind
  have p1 := Rat.mul_nonneg (by grind : 0 ≤ x0 - y0) hφ
  have p2 := Rat.mul_nonneg (by grind : 0 ≤ x1 - y1) hθ0
  grind

/-! ## The DO-loop reading list of finding 14, read

```
      MC=NSTEPS/100                                                     GRAP 65
      IF(MC*100.NE.NSTEPS) MC=MC+1                                      GRAP 66
      DO 290 J=1,MC                                                     GRAP 71
        NN     = JP + 1                                                 PLUG 51
      IF(NN .EQ. LP)  GO TO 2600                                        PLUG 52
        M      = LP - 1                                                 PLUG 54
      DO 2050  L=NN,M                                                   PLUG 56
```
-/

/-- `MC` after GRAP 65-66. -/
def graphMC (nsteps : Nat) : Nat := if nsteps / 100 * 100 ≠ nsteps then nsteps / 100 + 1 else nsteps / 100

/-- GRAPH's block size is HYDRO's `M` (HYDR 91), computed another way. -/
theorem graphMC_eq_blockM (n : Nat) : graphMC n = blockM n := by
  unfold graphMC blockM
  split <;> omega

/-- So `DO 290 J=1,MC` runs at least once for any run of one step or more: GRAP 66 is its guard,
and Fortran and C agree there. -/
theorem graph_loop_F_eq_C (n : Nat) (h : 1 ≤ n) : tripsF66 1 (graphMC n) 1 = tripsC 1 (graphMC n) 1 := by
  rw [graphMC_eq_blockM]
  exact trips_agree 1 (blockM n) 1 (blockM_pos n h)

/-- The seven `DO L=NN,M` loops of PLUGS (and the seven of TPLUGS) are reached only past the
tests `LP = JP` and `JP+1 = LP`. If the plug pointer has not moved backwards (`JP ≤ LP`), the
range is not empty and Fortran and C agree. -/
theorem plugs_loop_F_eq_C (jp lp : Nat) (h : jp ≤ lp) (h1 : lp ≠ jp) (h2 : jp + 1 ≠ lp) :
    tripsF66 (jp + 1) (lp - 1) 1 = tripsC (jp + 1) (lp - 1) 1 :=
  trips_agree (jp + 1) (lp - 1) 1 (by omega)

end Swmm1
