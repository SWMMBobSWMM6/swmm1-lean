import Swmm1.Swqual

/-!
# Stages 34 and 35. What the counted exits do to the water, and the steady load once the tape is read

Stage 34 counted, on the 1971 decks, how often the cards behind earlier findings act
(checks/count_check.py).  Two of ROUTE's exits set the downstream flow outright.  This file states
by how much the routing equation is then out.  Stage 35 traced the load of a junction through the
quality cycles (checks/tapequal_check.py); the last part restates finding 29 for one junction and one day.
-/

namespace Swmm1

/-! ## The routing equation and two of its exits (ROUT 96-98, 113-114, 124-133)

```
   40 C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT 96
      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT 97
      C2 = C2/QFULL(M)/WD                                               ROUT 98
   52 IF ((-C1(M)*ALFMAX(NT)-C2).GT.P4(M)) GO TO 60                     ROUT113
      IF(C2.GT.0) GO TO 65                                              ROUT114
      IF(Q(M,1,2).GT.QFULL(M)) GO TO 75                                 ROUT124
      Q(M,2,2) = QFULL(M)                                               ROUT125
      A(M,2,2) = AFULL(M)                                               ROUT126
   65 IF (NPRINT.GE.1) WRITE (6,904)                                    ROUT130
      Q(M,2,2) = 0.0                                                    ROUT131
      A(M,2,2)=0.0                                                      ROUT132
```
In the units NEWTON works in, the downstream flow PS and area ALPHA solve PS + C1*ALPHA + C2 = 0.
Multiplied by QFULL*WD*DT that is the continuity of the conduit over the step in cubic feet: what
leaves and what is stored, less what came in.  A positive residual is water made. -/
def routeResid (ps alpha c1 c2 : Rat) : Rat := ps + c1 * alpha + c2

/-- The cubic feet by which the step is out. -/
def routeShort (ps alpha c1 c2 qfull wd dt : Rat) : Rat := routeResid ps alpha c1 c2 * qfull * wd * dt

/-- The exit of ROUT130-133 is taken with C2 positive (ROUT114); setting Q and A to zero makes water. -/
theorem zero_exit_makes_water (c1 c2 qfull wd dt : Rat) (h : 0 < c2) (hq : 0 < qfull) (hw : 0 < wd) (hd : 0 < dt) :
    0 < routeShort 0 0 c1 c2 qfull wd dt := by
  unfold routeShort routeResid
  have e : (0 + c1 * 0 + c2) = c2 := by grind
  rw [e]
  exact Rat.mul_pos (Rat.mul_pos (Rat.mul_pos h hq) hw) hd

/-- And it makes exactly C2 times QFULL*WD*DT, whatever C1. -/
theorem zero_exit_amount (c1 c2 qfull wd dt : Rat) : routeShort 0 0 c1 c2 qfull wd dt = c2 * qfull * wd * dt := by
  unfold routeShort routeResid; grind

/-- The exit of ROUT125-127 sets the flow and area full.  When the equation's line passes above the
full point (more than full flow needed), setting them full loses water. -/
theorem qfull_exit_loses_water (c1 c2 qfull wd dt : Rat) (h : 1 + c1 + c2 < 0) (hq : 0 < qfull) (hw : 0 < wd) (hd : 0 < dt) :
    routeShort 1 1 c1 c2 qfull wd dt < 0 := by
  unfold routeShort routeResid
  have e : (1 + c1 * 1 + c2) = 1 + c1 + c2 := by grind
  rw [e]
  have p : 0 < qfull * wd * dt := Rat.mul_pos (Rat.mul_pos hq hw) hd
  have q : 0 < -(1 + c1 + c2) * (qfull * wd * dt) := Rat.mul_pos (by grind) p
  have e2 : (1 + c1 + c2) * qfull * wd * dt = (1 + c1 + c2) * (qfull * wd * dt) := by grind
  rw [e2]
  generalize qfull * wd * dt = x at *
  grind

/-- A solution of the equation leaves nothing out. -/
theorem solution_exact (ps alpha c1 c2 qfull wd dt : Rat) (h : routeResid ps alpha c1 c2 = 0) :
    routeShort ps alpha c1 c2 qfull wd dt = 0 := by
  unfold routeShort; rw [h]; grind

/-! ## QUAL's clip makes pollutant (QUAL142)

```
      IF(CPOLL(M,2,2,IP).LE.0.0) CPOLL(M,2,2,IP) =0.0                   QUAL142
```
-/
/-- What the clip adds, as concentration times the volume it sits in. -/
def clipAdds (c vol : Rat) : Rat := (clipLo c - c) * vol

theorem clip_adds_when_negative (c vol : Rat) (h : c < 0) (hv : 0 < vol) : clipAdds c vol = -c * vol ∧ 0 < clipAdds c vol := by
  unfold clipAdds clipLo
  rw [if_pos h]
  constructor
  · grind
  · have p : 0 < -c * vol := Rat.mul_pos (by grind) hv
    have e : (0 - c) * vol = -c * vol := by grind
    rw [e]; exact p

theorem clip_adds_nothing_otherwise (c vol : Rat) (h : 0 ≤ c) : clipAdds c vol = 0 := by
  unfold clipAdds clipLo
  have hn : ¬ c < 0 := by grind
  rw [if_neg hn]; grind

/-! ## One junction's steady load on the two days (INQU349-351, LOOP106, 132)

Stage 14 wrote the tape path as `tapeLoad` and proved `tape_load_split`.  For a junction whose storm
loads on the tape are zero, the source step on a day with the tape uses 1440 times what it uses on a
day without. -/
def steadyLoad (w : Rat) : Rat := w * (1857 / 10000)

theorem steady_load_1440 (w deltq : Rat) (h : deltq ≠ 0) : tapeLoad (steadyLoad w) deltq 0 = 1440 * steadyLoad w := by
  rw [tape_load_split _ _ _ h]
  unfold steadyLoad
  grind

/-! ## Worked examples -/

/-- Kingman Lake: what the zero-flow exit made, in the units of the check, is C2*QFULL*WD*DT. -/
example : routeShort 0 0 (1 / 2) (1 / 100) 200 (55 / 100) 300 = 330 := by decide +kernel

/-- A step that needs 1.3 times full flow and gets full flow loses (1 + C1 + C2)*QFULL*WD*DT. -/
example : routeShort 1 1 (1 / 5) (-3 / 2) 100 (55 / 100) 300 = -4950 := by decide +kernel

/-- A concentration of -0.2 mg/l in 5,000 cu ft clipped to zero: 1,000 (mg/l)(cu ft) made. -/
example : clipAdds (-1 / 5) 5000 = 1000 := by decide +kernel

/-- 10 lb/day: 1.857 on a day without the tape, 2,674.08 on a day with it (check N1). -/
example : steadyLoad 10 = 1857 / 1000 ∧ tapeLoad (steadyLoad 10) 3600 0 = 267408 / 100 := by decide +kernel

end Swmm1
