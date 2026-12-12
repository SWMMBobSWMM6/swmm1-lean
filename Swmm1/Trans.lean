import Swmm1.Loops

/-!
# Stage 15. Transport Block: the element loop in TRANS, INITAL and DWLOAD

Cards: TRAN402-438 (surcharge and the iteration loop), TRAN442-443 and 480-481 (barrels),
INIT 55-56 (initial flows), DWLO 96-116 (dry-weather deposition), ROUT 56-82 (the iteration
counter), and the EQUIVALENCE at TRAN 40.
-/

namespace Swmm1

/-! ## Surcharge (TRAN407-429)

```
   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407
      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A
      IF(QI(M).LE.QMAX(M)) GO TO 95                                     TRAN408
      QFULL(M) = P1(M)*SQRT(SLOPE(M))                                   TRAN412
      NNEED=INUE(M,1)                                                   TRAN413
      SURGE2(NNEED) = (QI(M)-QFULL(M))*DT*BARREL(M)                     TRAN414
      QI(M)=QFULL(M)                                                    TRAN416
   95 NNEED=INUE(M,1)                                                   TRAN421
      SURGE2(NNEED)=0.0                                                 TRAN422
  110 NNEED= IR(M)                                                      TRAN428
      QI(M)=TOTAL+RNOFF(NNEED)+SURGE2(M)/DT+DUMY1                       TRAN429
```
`qi` is the flow offered to one barrel. -/
def accept (qi qmax qfull : Rat) : Rat := if qi ≤ qmax then qi else qfull

def surge (qi qmax qfull dt barrel : Rat) : Rat :=
  if qi ≤ qmax then 0 else (qi - qfull) * dt * barrel

/-- What the conduit does not take is stored, to the last cubic foot. -/
theorem surcharge_split_conserves (qi qmax qfull dt barrel : Rat) :
    barrel * qi * dt = barrel * accept qi qmax qfull * dt + surge qi qmax qfull dt barrel := by
  unfold accept surge
  split <;> grind

/-- TRAN429 gives the whole stored volume back to the manhole as flow in one time step. -/
theorem surge_returned_whole (s dt : Rat) (h : dt ≠ 0) : s / dt * dt = s := by grind

/-- The test is against QMAX but the surcharged conduit is given QFULL.  Where QMAX is above
QFULL (P4 > 1, as in a circular pipe) more offered flow means LESS accepted flow. -/
theorem accept_not_monotone (qmax qfull q : Rat) (h : qfull < qmax) (hq : qmax < q) :
    accept q qmax qfull < accept qmax qmax qfull := by
  unfold accept
  have h1 : ¬ q ≤ qmax := by grind
  have h2 : qmax ≤ qmax := by grind
  rw [if_neg h1, if_pos h2]; exact h

/-- So a conduit cannot surcharge a little: the first surcharged step stores more than
(QMAX-QFULL)*DT per barrel. -/
theorem surge_min (qmax qfull q dt barrel : Rat) (hq : qmax < q) (hdt : 0 < dt)
    (hb : 0 < barrel) : (qmax - qfull) * dt * barrel < surge q qmax qfull dt barrel := by
  unfold surge
  have h1 : ¬ q ≤ qmax := by grind
  rw [if_neg h1]
  have p := Rat.mul_pos (Rat.mul_pos (show 0 < q - qmax by grind) hdt) hb
  grind

/-! ## Infiltration and barrels (TRAN407-407A, 442; INIT 55-56)

```
      SUM1 = SUM1+QINFIL(M)+QDWF(M)*DVDWF(KDAY)*HVDWF(KHOUR)            INIT 55
      Q(M,1,1) = SUM1/BARREL(M)                                         INIT 56
   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407
      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A
  116 QI(M) = QI(M)*BARREL(M)                                           TRAN442
```
-/
def elemFlowInit (total qinfil barrel : Rat) : Rat := (total + qinfil) / barrel * barrel
def elemFlowStep (total qinfil barrel : Rat) : Rat := (total / barrel + qinfil) * barrel

/-- The initial condition counts a conduit's infiltration once. -/
theorem infil_initial_once (total qinfil barrel : Rat) (h : barrel ≠ 0) :
    elemFlowInit total qinfil barrel = total + qinfil := by
  unfold elemFlowInit; grind

/-- The time loop counts it once per barrel. -/
theorem infil_step_per_barrel (total qinfil barrel : Rat) (h : barrel ≠ 0) :
    elemFlowStep total qinfil barrel = total + barrel * qinfil := by
  unfold elemFlowStep; grind

/-- The two routines differ by (BARREL-1)*QINFIL; they agree for single-barrel conduits. -/
theorem infil_step_minus_initial (total qinfil barrel : Rat) (h : barrel ≠ 0) :
    elemFlowStep total qinfil barrel - elemFlowInit total qinfil barrel = (barrel - 1) * qinfil := by
  unfold elemFlowStep elemFlowInit; grind

/-! ## How many times ROUTE is called (TRAN423, 435-438; ROUT 60, 79)

```
      ITER=NITER                                                        TRAN423
  115 CALL ROUTE(NITER)                                                 TRAN435
      ITER = ITER+1                                                     TRAN437
      IF(ITER.GT.NITER) GO TO 115                                       TRAN438
      IF (ITER-NITER.GE.NITER-1) ITER=0                                 ROUT 79
```
ITER is in COMMON, so ROUTE can end the loop by setting it to zero.  `routeCalls` counts the
calls for a conduit that is not full, needs iterations (ROUT 56) and never meets the
convergence test at ROUT 76.  `ITER-NITER >= NITER-1` is written `2*NITER <= ITER+1`. -/
def routeCalls (niter : Nat) : Nat → Nat → Nat
  | 0, _ => 0
  | fuel + 1, iter =>
      if 2 * niter ≤ iter + 1 then (if 0 + 1 > niter then 1 + routeCalls niter fuel (0 + 1) else 1)
      else (if iter + 1 > niter then 1 + routeCalls niter fuel (iter + 1) else 1)

theorem route_calls_from (niter : Nat) (h1 : 1 ≤ niter) :
    ∀ (fuel j : Nat), j + 1 ≤ niter → niter ≤ fuel + j →
      routeCalls niter fuel (niter + j) = niter - j := by
  intro fuel
  induction fuel with
  | zero => intro j hj hf; omega
  | succ fuel ih =>
    intro j hj hf
    unfold routeCalls
    by_cases hc : 2 * niter ≤ niter + j + 1
    · rw [if_pos hc]
      have hn : ¬ (0 + 1 > niter) := by omega
      rw [if_neg hn]; omega
    · rw [if_neg hc]
      have hp : niter + j + 1 > niter := by omega
      rw [if_pos hp, show niter + j + 1 = niter + (j + 1) by omega, ih (j + 1) (by omega) (by omega)]
      omega

/-- The backward jump at TRAN438 always ends: without convergence ROUTE is called exactly
NITER times per conduit per time step. -/
theorem route_calls_exact (niter : Nat) (h1 : 1 ≤ niter) : routeCalls niter niter niter = niter := by
  have h := route_calls_from niter h1 niter 0 (by omega) (by omega)
  simpa using h

/-- With the default NITER = 4 that is four calls. -/
example : routeCalls 4 4 4 = 4 := by decide

/-! ## Dry-weather deposition (DWLO 102-116)

```
      SCOUR(M)=SCOUR(M)+PCT2*SUM2*3600.                                 DWLO102
      SUM3=(1.0-PCT2)*SUM2+(1.0-PCT1)*SCOUR(M)/3600.                    DWLO103
      SCOUR(M)=PCT1*SCOUR(M)                                            DWLO106
      SCOUR(M)=DWDAYS*SCOUR(M)                                          DWLO112
```
`p` is PCT1 = PCT2, `s` the bed in pounds, `l` the hour's solids load in pounds
(SUM2*3600). -/
structure Bed where
  scour : Rat
  out : Rat

def dwHour (p s l : Rat) : Bed :=
  { scour := p * (s + p * l), out := (1 - p) * l + (1 - p) * (s + p * l) }

/-- One hour conserves solids: bed plus outflow equals old bed plus load. -/
theorem dw_hour_conserves (p s l : Rat) : (dwHour p s l).scour + (dwHour p s l).out = s + l := by
  unfold dwHour; grind

/-- The hour's load is deposited at PCT and the bed, new deposit included, is then kept at
PCT, so the share of an hour's load still on the bed at the end of the hour is PCT squared. -/
theorem dw_hour_keeps_square (p l : Rat) : (dwHour p 0 l).scour = p * p * l := by
  unfold dwHour; grind

/-- The bed after `n` hours of a steady load. -/
def dwBed (p l : Rat) : Nat → Rat
  | 0 => 0
  | n + 1 => (dwHour p (dwBed p l n) l).scour

/-- Under the hourly rule the bed can never pass PCT^2*L/(1-PCT), however long it runs. -/
theorem dw_bed_bounded (p l : Rat) (hp : 0 ≤ p) (hl : 0 ≤ l) (n : Nat) :
    dwBed p l n * (1 - p) ≤ p * p * l := by
  induction n with
  | zero =>
    have q := Rat.mul_nonneg (Rat.mul_nonneg hp hp) hl
    show (0 : Rat) * (1 - p) ≤ p * p * l
    grind
  | succ n ih =>
    have q := Rat.mul_nonneg hp (show 0 ≤ p * p * l - dwBed p l n * (1 - p) by grind)
    show p * (dwBed p l n + p * l) * (1 - p) ≤ p * p * l
    generalize dwBed p l n = b at *
    grind

/-- DWLO112 multiplies one day's bed by DWDAYS.  With PCT = 1/2 and one pound an hour the
hourly rule holds the bed below half a pound for ever (here after 120 hours)... -/
example : dwBed (1/2) 1 120 ≤ 1/2 := by decide +kernel
/-- ...while five dry days by DWLO112 give almost five times that. -/
example : 5 * dwBed (1/2) 1 24 > 2 := by decide +kernel

/-! ## SURGE2 shares its storage with P2 (TRAN 40, TRAN413-422, ROUT 66)

```
      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) TRAN 40
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66
```
TRAN414 and TRAN422 write SURGE2 of the first upstream element.  If that element is itself a
conduit, the write lands on its P2. -/
theorem wslope_without_p2 (slope d1 d2 dv : Rat) : slope + 0 * (d1 - d2) + dv = slope + dv := by
  grind

end Swmm1
