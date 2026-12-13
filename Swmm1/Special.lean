import Swmm1.Loops

/-!
# Stage 20. Transport Block: the elements that are not conduits (ROUTE, label 200 on)

Cards: ROUT186-222 (manhole, lift station, flow dividers of types 18 and 21), ROUT264-271
(weir divider, type 20), ROUT276-285 (backwater element, type 22), TRAN386-397 and QUAL 66-76
(how the next element picks up a divider's two outflows), FIRS 98 and 119.
-/

namespace Swmm1

/-! ## Lift station (ROUT201-211, FIRS119)

```
  160 WELL2(M) = 0.5*GEOM1(M)                                           FIRS119
  230 WELL2(M) = WELL2(M)+QI(M)*DT                                      ROUT201
      IF (WELL2(M)-GEOM1(M))233,234,234                                 ROUT202
  233 QO(M) = 0.0                                                       ROUT203
  234 IF (WELL2(M).GE.PUMP(M)*DT) GO TO 236                             ROUT205
      QO(M) = WELL2(M)/DT                                               ROUT206
      WELL2(M) = 0.0                                                    ROUT207
  236 QO(M) = PUMP(M)                                                   ROUT209
      WELL2(M) = WELL2(M)-PUMP(M)*DT                                    ROUT210
```
-/
structure LiftOut where
  well : Rat
  qo : Rat

def liftStep (well qi dt geom1 pump : Rat) : LiftOut :=
  if well + qi * dt < geom1 then { well := well + qi * dt, qo := 0 }
  else if well + qi * dt ≥ pump * dt then { well := well + qi * dt - pump * dt, qo := pump }
  else { well := 0, qo := (well + qi * dt) / dt }

/-- Every step conserves: new well plus what is pumped is old well plus what came in. -/
theorem lift_conserves (well qi dt geom1 pump : Rat) (hdt : dt ≠ 0) :
    (liftStep well qi dt geom1 pump).well + (liftStep well qi dt geom1 pump).qo * dt
      = well + qi * dt := by
  unfold liftStep
  split
  · grind
  · split <;> grind

/-- The pump is idle until the wet well holds its capacity GEOM1. -/
theorem lift_idle_below_capacity (well qi dt geom1 pump : Rat) (h : well + qi * dt < geom1) :
    (liftStep well qi dt geom1 pump).qo = 0 := by
  unfold liftStep
  rw [if_pos h]

/-- The outflow is between nothing and the pump rate. -/
theorem lift_outflow_range (well qi dt geom1 pump : Rat) (hdt : 0 < dt) (hp : 0 ≤ pump)
    (hw : 0 ≤ well + qi * dt) :
    0 ≤ (liftStep well qi dt geom1 pump).qo ∧ (liftStep well qi dt geom1 pump).qo ≤ pump := by
  unfold liftStep
  generalize well + qi * dt = w at *
  split
  · constructor <;> grind
  · split
    · constructor <;> grind
    · rename_i h1 h2
      have hne : dt ≠ 0 := by grind
      have c : dt * (w / dt) = w := by grind
      show 0 ≤ w / dt ∧ w / dt ≤ pump
      generalize w / dt = t at *
      constructor
      · by_cases h0 : 0 ≤ t
        · exact h0
        · have p := Rat.mul_pos hdt (show 0 < -t by grind)
          grind
      · by_cases h3 : t ≤ pump
        · exact h3
        · have p := Rat.mul_pos hdt (show 0 < t - pump by grind)
          grind

/-- The wet well has no top.  With inflow above the pump rate, once the well is past both
GEOM1 and one step of pumping, it gains (QI-PUMP)*DT every step for ever. -/
def liftWell (qi dt geom1 pump : Rat) (w0 : Rat) : Nat → Rat
  | 0 => w0
  | n + 1 => (liftStep (liftWell qi dt geom1 pump w0 n) qi dt geom1 pump).well

theorem lift_no_top (qi dt geom1 pump w0 : Rat) (hdt : 0 < dt) (hp0 : 0 ≤ pump) (hq : pump < qi)
    (hg : geom1 ≤ w0) (hp : pump * dt ≤ w0) (n : Nat) :
    liftWell qi dt geom1 pump w0 n = w0 + n * ((qi - pump) * dt) := by
  have pos : 0 < (qi - pump) * dt := Rat.mul_pos (by grind) hdt
  have pd : 0 ≤ pump * dt := Rat.mul_nonneg hp0 (Rat.le_of_lt hdt)
  have e : (qi - pump) * dt = qi * dt - pump * dt := by grind
  induction n with
  | zero =>
    show w0 = w0 + ((0 : Nat) : Rat) * ((qi - pump) * dt)
    have z : ((0 : Nat) : Rat) = 0 := by simp
    rw [z]; grind
  | succ n ih =>
    show (liftStep (liftWell qi dt geom1 pump w0 n) qi dt geom1 pump).well
      = w0 + ((n + 1 : Nat) : Rat) * ((qi - pump) * dt)
    rw [ih]
    have cast : ((n + 1 : Nat) : Rat) = (n : Rat) + 1 := by simp
    have rhs : w0 + ((n + 1 : Nat) : Rat) * ((qi - pump) * dt)
        = w0 + (n : Rat) * ((qi - pump) * dt) + qi * dt - pump * dt := by rw [cast]; grind
    rw [rhs]
    have hn : (0 : Rat) ≤ (n : Rat) := Rat.natCast_nonneg
    have pn : 0 ≤ (n : Rat) * ((qi - pump) * dt) := Rat.mul_nonneg hn (Rat.le_of_lt pos)
    generalize (n : Rat) * ((qi - pump) * dt) = g at *
    unfold liftStep
    have h1 : ¬ (w0 + g + qi * dt < geom1) := by grind
    rw [if_neg h1]
    have h2 : w0 + g + qi * dt ≥ pump * dt := by grind
    rw [if_pos h2]

/-! ## Flow dividers of types 18 and 21 (ROUT215-222)

```
  250 QO(M) = QI(M)                                                     ROUT215
      IF (QI(M).GT.GEOM1(M)) GO TO 255                                  ROUT216
      QO1(M) = QI(M)                                                    ROUT217
      QO2(M) = 0.0                                                      ROUT218
  255 QO1(M) = GEOM1(M)                                                 ROUT220
      QO2(M) = QI(M)-GEOM1(M)                                           ROUT221
```
-/
structure Split where
  qo1 : Rat
  qo2 : Rat

def divider (qi geom1 : Rat) : Split :=
  if qi > geom1 then { qo1 := geom1, qo2 := qi - geom1 } else { qo1 := qi, qo2 := 0 }

/-- The two outflows add up to the inflow, the undiverted one never passes GEOM1, and
neither is negative. -/
theorem divider_conserves (qi geom1 : Rat) (hq : 0 ≤ qi) (hg : 0 ≤ geom1) :
    (divider qi geom1).qo1 + (divider qi geom1).qo2 = qi
      ∧ 0 ≤ (divider qi geom1).qo1 ∧ (divider qi geom1).qo1 ≤ geom1 ∧ 0 ≤ (divider qi geom1).qo2 := by
  unfold divider
  split <;> refine ⟨?_, ?_, ?_, ?_⟩ <;> grind

/-! ## Weir divider, type 20 (ROUT264-271)

```
  505 DH = (QI(M)-DIST(M))/(SLOPE(M)-DIST(M))*(GEOM2(M)-GEOM1(M))       ROUT269
      QO2(M) = ROUGH(M)*DH*SQRT(DH)                                     ROUT270
      QO1(M) = QI(M)-QO2(M)                                             ROUT271
```
DIST is the flow at which the weir starts to spill, SLOPE the largest flow through the
structure, GEOM2-GEOM1 the head on the weir at that flow. -/
def weirHead (qi dist slope geom1 geom2 : Rat) : Rat := (qi - dist) / (slope - dist) * (geom2 - geom1)

/-- The head is zero where the weir starts to spill and is the design head at the largest flow. -/
theorem weir_head_ends (dist slope geom1 geom2 : Rat) (h : slope - dist ≠ 0) :
    weirHead dist dist slope geom1 geom2 = 0 ∧ weirHead slope dist slope geom1 geom2 = geom2 - geom1 := by
  unfold weirHead
  constructor <;> grind

/-- QO1 is what is left after the weir flow, with no floor: if the weir formula gives more than
arrived, the undiverted flow is negative. -/
theorem weir_divider_no_floor (qi weir : Rat) (h : qi < weir) : qi - weir < 0 := by grind

/-! ## Backwater element, type 22 (ROUT284-285)

```
      QO1(M) = QI(M)*SQRT(STORL(KSTOR)/BSTOR(KSTOR,11))                 ROUT284
      QO2(M) = QI(M)-QO1(M)                                             ROUT285
```
`r` is the square root. -/
theorem backwater_split (qi r : Rat) (hq : 0 ≤ qi) (h0 : 0 ≤ r) (h1 : r ≤ 1) :
    qi * r + (qi - qi * r) = qi ∧ 0 ≤ qi * r ∧ 0 ≤ qi - qi * r := by
  have p1 := Rat.mul_nonneg hq h0
  have p2 := Rat.mul_nonneg hq (show 0 ≤ 1 - r by grind)
  refine ⟨?_, ?_, ?_⟩ <;> grind

/-! ## How the next element picks up the two outflows (TRAN388-397, QUAL 68-76)

```
      NNEED=INUE(M,J)                                                   TRAN388
      NTU = NTYPE(NNEED)                                                TRAN389
      IF (NTU.LE.17.OR.NTU.GE.23) GO TO 79                              TRAN390
      L = GEOM3(NNEED)                                                  TRAN392
      QQ = QO2(NNEED)                                                   TRAN393
      IF (NOE(M).EQ.L) QQ = QO1(NNEED)                                  TRAN394
      TOTAL = TOTAL+QQ                                                  TRAN395
```
Each element that names the divider as upstream takes QO1 if its own number is the divider's
GEOM3, and QO2 otherwise.  `downs` lists the numbers of the elements that name the divider. -/
def pickup (qo1 qo2 : Rat) (geom3 : Nat) : List Nat → Rat
  | [] => 0
  | d :: ds => (if d = geom3 then qo1 else qo2) + pickup qo1 qo2 geom3 ds

/-- With exactly two elements downstream, one of them GEOM3, the divider's water is all
picked up. -/
theorem pickup_exact (qo1 qo2 : Rat) (geom3 other : Nat) (h : other ≠ geom3) :
    pickup qo1 qo2 geom3 [geom3, other] = qo1 + qo2 := by
  show (if geom3 = geom3 then qo1 else qo2) + ((if other = geom3 then qo1 else qo2) + 0) = qo1 + qo2
  rw [if_pos rfl, if_neg h]; grind

/-- If GEOM3 names neither, both take QO2: the undiverted flow is lost and the diverted flow
is counted twice.  No card checks it. -/
theorem pickup_no_match (qo1 qo2 : Rat) (geom3 a b : Nat) (ha : a ≠ geom3) (hb : b ≠ geom3) :
    pickup qo1 qo2 geom3 [a, b] = 2 * qo2 := by
  show (if a = geom3 then qo1 else qo2) + ((if b = geom3 then qo1 else qo2) + 0) = 2 * qo2
  rw [if_neg ha, if_neg hb]; grind

/-- With one element downstream that is not GEOM3, the undiverted flow is lost. -/
theorem pickup_single (qo1 qo2 : Rat) (geom3 a : Nat) (ha : a ≠ geom3) :
    pickup qo1 qo2 geom3 [a] = qo2 := by
  show (if a = geom3 then qo1 else qo2) + 0 = qo2
  rw [if_neg ha]; grind

/-! ## A constant (FIRS 98)

```
      AA = 3.1415965*GEOM3(M)*GEOM3(M)                                  FIRS 98
```
-/
/-- The card has 3.1415965 where pi is 3.1415927: two digits changed, 3.8 parts in a million. -/
theorem pi_on_the_card : (31415965 : Rat) / 10000000 - 31415927 / 10000000 = 38 / 10000000 := by
  decide +kernel

end Swmm1
