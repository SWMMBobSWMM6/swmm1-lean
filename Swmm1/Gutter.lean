/-!
# Stage 6. The three exits of GUTTER (GUTT151-166) and the water each one leaves unbooked

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
  380 DELD(J)=DEL                                                       GUTT151
      GDEPTH(J)=GDEPTH(J)+DELD(J)                                       GUTT152
      QSUR(J)=0.                                                        GUTT153
      GFLOW(J)=FLOW                                                     GUTT157
      GO TO 400                                                         GUTT158
  390 GDEPTH(J)=DFULL(J)                                                GUTT162
      GFLOW(J)=FLOW1                                                    GUTT163
      QSUR(J)=QSUR(J)+(QIN(J)-FLOW)*DELT                                GUTT164
      GO TO 400                                                         GUTT165
  391 GFLOW(J)=QIN(J)                                                   GUTT166
```

`V` is the volume of water in the element as a function of `GDEPTH` (for a pipe `GDEPTH` is the
half angle in radians). The exit theorems hold for any `V`, so they cover the trapezoid and the
pipe. The trapezoid section then gets its own closed form, where the arithmetic is rational.

Residual of one element over one step, cubic feet:

    inflow volume + surcharge released - outflow volume - storage change - surcharge kept

Zero means the step conserved water. Positive means water went missing, negative means water
was made.
-/
namespace Swmm1

/-- What GUTTER leaves for one element. -/
structure GOut where
  depth : Rat    -- GDEPTH(J)
  gflow : Rat    -- GFLOW(J)
  qsur : Rat     -- QSUR(J)

/-- Label 380: the ordinary exit. `del` is `DEL` (GUTT134), `flow` is `FLOW` (GUTT121). -/
def at380 (g0 del flow : Rat) : GOut :=
  { depth := g0 + del, gflow := flow, qsur := 0 }

/-- Label 390: pinned at `DFULL`. -/
def at390 (dfull flow flow1 qsur qin delt : Rat) : GOut :=
  { depth := dfull, gflow := flow1, qsur := qsur + (qin - flow) * delt }

/-- Label 391: dry with no inflow, or a dummy element (`NPG = 3`). -/
def at391 (g0 qin qsur : Rat) : GOut :=
  { depth := g0, gflow := qin, qsur := qsur }

def gResidual (V : Rat → Rat) (g0 qsur qin delt : Rat) (o : GOut) : Rat :=
  qin * delt + qsur - o.gflow * delt - (V o.depth - V g0) - o.qsur

/-- The pass-through exit conserves exactly. -/
theorem at391_exact (V : Rat → Rat) (g0 qsur qin delt : Rat) :
    gResidual V g0 qsur qin delt (at391 g0 qin qsur) = 0 := by
  simp only [gResidual, at391]
  grind

/-- **The surcharge exit.** `FLOW=0.5*(FLOW0+FLOW1)` goes into `QSUR` but `FLOW1` goes out as
`GFLOW`, and the volume gained on the way up to `DFULL` is not booked. -/
theorem at390_residual (V : Rat → Rat) (g0 dfull flow0 flow1 qsur qin delt : Rat) :
    gResidual V g0 qsur qin delt (at390 dfull (1 / 2 * (flow0 + flow1)) flow1 qsur qin delt)
      = -(V dfull - V g0) - 1 / 2 * (flow1 - flow0) * delt := by
  simp only [gResidual, at390]
  grind

/-- While the element stays pinned (`GDEPTH = DFULL` at both ends of the step, so
`FLOW0 = FLOW1`) the surcharge exit conserves exactly. The loss is booked once, on entry. -/
theorem at390_pinned_exact (V : Rat → Rat) (dfull flow1 qsur qin delt : Rat) :
    gResidual V dfull qsur qin delt (at390 dfull (1 / 2 * (flow1 + flow1)) flow1 qsur qin delt)
      = 0 := by
  rw [at390_residual]
  grind

/-- **The ordinary exit.** GUTT143 tests `F` at the trial `dtrial`; GUTT151-152 then store the
NEXT Newton value `del`, and GUTT157 reports the flow of the tested trial. The residual is the
tested `F` plus the volume of that last, untested correction. -/
theorem at380_residual (V : Rat → Rat) (g0 qsur qin delt dtrial del flow F : Rat)
    (hF : F = (V (g0 + dtrial) - V g0) + delt * (flow - qin) - qsur) :
    gResidual V g0 qsur qin delt (at380 g0 del flow) = -F - (V (g0 + del) - V (g0 + dtrial)) := by
  simp only [gResidual, at380]
  grind

/-! ## Trapezoid (GUTT 62-77), `s = GS1 + GS2`, `b = GWIDTH`, `L = GLEN` -/

/-- `AX=0.5*(GS1(J)+GS2(J))*D**2+GWIDTH(J)*D`, GUTT 69-70. -/
def trapA (s b d : Rat) : Rat := 1 / 2 * s * (d * d) + b * d

def trapV (L s b d : Rat) : Rat := L * trapA s b d

/-- `DELV=GLEN(J)*DELD(J)*((GS1(J)+GS2(J))*(D0+0.5*DELD(J))+GWIDTH(J))`, GUTT 65. -/
def trapDELV (L s b d0 deld : Rat) : Rat := L * deld * (s * (d0 + 1 / 2 * deld) + b)

/-- `DDELV=GLEN(J)*((GS1(J)+GS2(J))*D1+GWIDTH(J))`, GUTT 66. -/
def trapDDELV (L s b d1 : Rat) : Rat := L * (s * d1 + b)

/-- GUTT 65 is the exact volume change of the trapezoid, not an approximation. -/
theorem trapDELV_exact (L s b d0 deld : Rat) :
    trapDELV L s b d0 deld = trapV L s b (d0 + deld) - trapV L s b d0 := by
  unfold trapDELV trapV trapA
  grind

/-- GUTT 66 is its exact derivative: the change in `DELV` between two trials is
`DDELV` at the first times the step, plus the triangle `L*s/2*(step)**2`. -/
theorem trapDDELV_exact (L s b d0 x y : Rat) :
    trapDELV L s b d0 y - trapDELV L s b d0 x
      = trapDDELV L s b (d0 + x) * (y - x) + L * s / 2 * ((y - x) * (y - x)) := by
  unfold trapDELV trapDDELV
  grind

/-- **Closed form of the unbooked water at the ordinary exit, trapezoid.**
`DF = DDELV + DELT*DFLOW1` (GUTT127), `DEL = DELD - F/DF` (GUTT134). The residual is

    -F * (DELT*DFLOW1/DF)  -  L*s*F**2 / (2*DF**2)

The first term is the tested `F` scaled by the share of `DF` that comes from the flow; the
second is second order. A rectangle (`s = 0`) whose flow does not respond (`DFLOW1 = 0`)
conserves exactly. -/
theorem trap380_residual (L s b g0 qsur qin delt dtrial flow dflow1 F DF : Rat)
    (hF : F = trapDELV L s b g0 dtrial + delt * (flow - qin) - qsur)
    (hDF : DF = trapDDELV L s b (g0 + dtrial) + delt * dflow1) (hne : DF ≠ 0) :
    gResidual (trapV L s b) g0 qsur qin delt (at380 g0 (dtrial - F / DF) flow)
      = -F * (delt * dflow1) / DF - L * s * (F * F) / (2 * (DF * DF)) := by
  have h1 := trapDELV_exact L s b g0 dtrial
  have h2 := trapDELV_exact L s b g0 (dtrial - F / DF)
  have h3 := trapDDELV_exact L s b g0 dtrial (dtrial - F / DF)
  have hq : F / DF * DF = F := by grind
  rw [at380_residual (trapV L s b) g0 qsur qin delt dtrial (dtrial - F / DF) flow F (by rw [hF, h1])]
  generalize F / DF = c at *
  grind

end Swmm1
