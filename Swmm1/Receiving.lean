import Swmm1.Loops

/-!
# Stage 13. Receiving Water Block: SWFLOW

Cards: SWFL 238-253 (rain on the water surface), SWFL 347-351 and 432-436 (friction),
SWFL 358-382 (half-step stage and the dry check), SWFL 460-492 (full-step stage and volume).
US customary units: feet, seconds, cfs.  RAIN is inches per hour, INTIME is seconds
(INDA165 converts the minutes on the cards).
-/

namespace Swmm1

/-! ## Rain on the water surface (SWFL 244-253)

```
      PREC=0.                                                           SWFL244
  390 IF(KRAIN-INRAIN) 395,410,410                                      SWFL245
  395 IF(TIME-INTIME(KRAIN+1)) 405,400,400                              SWFL246
  400 PREC=PREC+RAIN(KRAIN)*(INTIME(KRAIN+1)-TOLD)/(12.*3600.)          SWFL247
      KRAIN=KRAIN+1                                                     SWFL248
      TOLD=INTIME(KRAIN)                                                SWFL249
      GO TO 390                                                         SWFL250
  405 PREC=(PREC+RAIN(KRAIN)*(TIME-TOLD)/(12.*3600.))/DELT              SWFL251
      TOLD=TIME                                                         SWFL252
  410 CONTINUE                                                          SWFL253
```
The list holds what is still ahead: `(RAIN(KRAIN), INTIME(KRAIN+1))`, then the same for
KRAIN+1, up to KRAIN = INRAIN-1.  An empty list is `KRAIN >= INRAIN`, the jump to 410. -/
def precStep (delt time : Rat) : Rat → Rat → List (Rat × Rat) → Rat
  | _, acc, [] => acc
  | told, acc, (r, tb) :: rest =>
      if time < tb then (acc + r * (time - told) / 43200) / delt
      else precStep delt time tb (acc + r * (tb - told) / 43200) rest

/-- After the last break every step gets PREC = 0. -/
theorem prec_after_storm (delt time told : Rat) : precStep delt time told 0 [] = 0 := rfl

/-- A step that lies inside one rain interval gets that interval's rate, in feet per second. -/
theorem prec_inside (delt time told r tb : Rat) (rest : List (Rat × Rat)) (h : time < tb)
    (hd : time - told = delt) (hne : delt ≠ 0) :
    precStep delt time told 0 ((r, tb) :: rest) = r / 43200 := by
  unfold precStep
  rw [if_pos h, hd]
  grind

/-- A step that crosses one break gets the exact depth of both pieces: label 405 divides the
sum by DELT, so PREC times DELT is the depth that fell. -/
theorem prec_one_break (delt time told r1 tb r2 tb2 : Rat) (rest : List (Rat × Rat))
    (h1 : ¬ time < tb) (h2 : time < tb2) (hne : delt ≠ 0) :
    precStep delt time told 0 ((r1, tb) :: (r2, tb2) :: rest) * delt
      = r1 * (tb - told) / 43200 + r2 * (time - tb) / 43200 := by
  unfold precStep
  rw [if_neg h1]
  unfold precStep
  rw [if_pos h2]
  grind

/-- The step that reaches the LAST break leaves the loop at 390 -> 410 and never passes label
405, so PREC is a depth in feet, not a rate. -/
theorem prec_last_break (delt time told r tb : Rat) (h : ¬ time < tb) :
    precStep delt time told 0 [(r, tb)] = r * (tb - told) / 43200 := by
  unfold precStep
  rw [if_neg h]
  unfold precStep
  grind

/-- SWFL 370 and 487 use PREC as a rate, so the depth put on the water in that step is DELT
times the depth that fell. -/
theorem prec_last_break_depth (delt time told r tb : Rat) (h : ¬ time < tb) :
    precStep delt time told 0 [(r, tb)] * delt = delt * (r * (tb - told) / 43200) := by
  rw [prec_last_break delt time told r tb h]
  grind

/-- The Volume III example deck (Table 6-3): DELT = 300 s, the last break at 225 minutes
= 13,500 s, the rate before it 0.21 in/hr.  PREC = 7/4800 = 0.0014583, used as feet per second. -/
example : precStep 300 13500 13200 0 [(21/100, 13500)] = 7/4800 := by decide +kernel
/-- That is 5.25 inches of rain in one five-minute step. -/
example : precStep 300 13500 13200 0 [(21/100, 13500)] * 300 * 12 = 21/4 := by decide +kernel
/-- With the division it would have been 0.0175 inch. -/
example : precStep 300 13500 13200 0 [(21/100, 13500)] / 300 * 300 * 12 = 7/400 := by decide +kernel

/-! ## Which days get the storm (SWFL 203, 222, 238)

```
      IF(NT.LT.NQSWRT) GO TO 350                                        SWFL203
      IF(NT.LE.NQSWRT) GO TO 520                                        SWFL238
```
Output starts on day NQSWRT (`.LT.`); rain and inflow hydrographs start the day after (`.LE.`). -/
def dayWritten (nt nqswrt : Nat) : Prop := ¬ nt < nqswrt
def dayHasStorm (nt nqswrt : Nat) : Prop := ¬ nt ≤ nqswrt

/-- The first day written has no storm input. -/
theorem first_written_day_no_storm (nqswrt : Nat) :
    dayWritten nqswrt nqswrt ∧ ¬ dayHasStorm nqswrt nqswrt := by
  unfold dayWritten dayHasStorm
  omega

/-- If the run ends on the day writing starts (NTCYC <= NQSWRT), no day gets the storm. -/
theorem storm_never_applied (ntcyc nqswrt nt : Nat) (h : ntcyc ≤ nqswrt) (hnt : nt ≤ ntcyc) :
    ¬ dayHasStorm nt nqswrt := by
  unfold dayHasStorm
  omega

/-! ## Friction (SWFL 347-351, 432-436)

```
      TEMP=DELT*AK(N)/RNT**1.3333333                                    SWFL432
      DELV1=0.5*((1./TEMP+2.*ABS(V2))-                                  SWFL433
     1SQRT((1./TEMP+2.*ABS(V2))**2-4.*V2**2))                           SWFL434
      DELV1=-SIGN(DELV1,V2)                                             SWFL435
      V(N)=V(N)+DELV1+DELV2                                             SWFL436
```
`u = 1/TEMP`, `a = |V2|`, `s` the square root (core Lean has none, so `s` is any
non-negative number with the right square). -/
def fricD (u a s : Rat) : Rat := ((u + 2 * a) - s) / 2

/-- SWFL 435-436 with `V2 = V(N)+DELV2`. -/
def fricV (v2 d : Rat) : Rat := if 0 ≤ v2 then v2 - d else v2 + d

/-- The new speed `a - D` solves `speed^2 = u * (a - speed)`, that is
`speed + TEMP * speed^2 = |V2|`: friction is taken at the NEW velocity (backward Euler). -/
theorem fric_implicit (u a s : Rat) (hs : s * s = (u + 2 * a) * (u + 2 * a) - 4 * (a * a)) :
    (a - fricD u a s) * (a - fricD u a s) = u * fricD u a s := by
  unfold fricD
  grind

/-- The friction step never takes more than the whole speed and never adds any. -/
theorem fric_bounds (u a s : Rat) (hu : 0 < u) (ha : 0 ≤ a) (hs0 : 0 ≤ s)
    (hs : s * s = (u + 2 * a) * (u + 2 * a) - 4 * (a * a)) :
    0 ≤ fricD u a s ∧ fricD u a s ≤ a := by
  have haa : 0 ≤ a * a := Rat.mul_nonneg ha ha
  have hau : 0 ≤ a * u := Rat.mul_nonneg ha (Rat.le_of_lt hu)
  have hle : s ≤ u + 2 * a := by
    by_cases hc : s ≤ u + 2 * a
    · exact hc
    · have p := Rat.mul_pos (a := s - (u + 2 * a)) (b := s + (u + 2 * a)) (by grind) (by grind)
      grind
  have hge : u ≤ s := by
    by_cases hc : u ≤ s
    · exact hc
    · have p := Rat.mul_pos (a := u - s) (b := u + s) (by grind) (by grind)
      grind
  have half : (0 : Rat) ≤ 1 / 2 := by decide +kernel
  have q1 : 0 ≤ ((u + 2 * a) - s) * (1 / 2) := Rat.mul_nonneg (by grind) half
  have q2 : 0 ≤ (s - u) * (1 / 2) := Rat.mul_nonneg (by grind) half
  have e1 : fricD u a s = ((u + 2 * a) - s) * (1 / 2) := by unfold fricD; grind
  have e2 : a - fricD u a s = (s - u) * (1 / 2) := by unfold fricD; grind
  constructor
  · rw [e1]; exact q1
  · have q3 : 0 ≤ a - fricD u a s := by rw [e2]; exact q2
    grind

/-- So friction cannot reverse a flow, whatever the time step: forward stays forward... -/
theorem fric_never_reverses_pos (v2 d : Rat) (h : 0 ≤ v2) (hd0 : 0 ≤ d) (hd : d ≤ v2) :
    0 ≤ fricV v2 d ∧ fricV v2 d ≤ v2 := by
  unfold fricV
  rw [if_pos h]
  constructor <;> grind

/-- ...and backward stays backward. -/
theorem fric_never_reverses_neg (v2 d : Rat) (h : v2 < 0) (hd0 : 0 ≤ d) (hd : d ≤ -v2) :
    v2 ≤ fricV v2 d ∧ fricV v2 d ≤ 0 := by
  have hn : ¬ 0 ≤ v2 := by grind
  unfold fricV
  rw [if_neg hn]
  constructor <;> grind

/-! ## Stage and volume at a junction (SWFL 487-489)

```
  820 SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL487
      HN(J)=H(J)-DELT*SUMQ/AS(J)                                        SWFL488
      VOL(J)=VOL(J)-DELT*SUMQ                                           SWFL489
```
-/
def nodeSumq (qou qin evap prec as chan : Rat) : Rat := qou - qin + (evap - prec) * as + chan
def nodeHN (h delt sumq as : Rat) : Rat := h - delt * sumq / as
def nodeVol (vol delt sumq : Rat) : Rat := vol - delt * sumq

/-- The stage ledger and the volume ledger move together: AS times the stage change is the
volume change (the junction has vertical sides). -/
theorem node_stage_volume (h vol delt sumq as : Rat) (has : as ≠ 0) :
    as * (nodeHN h delt sumq as - h) = nodeVol vol delt sumq - vol := by
  unfold nodeHN nodeVol
  grind

/-! ## The network: channel flows cancel

Each channel adds its flow at its low-numbered junction and subtracts it at the other
(SWFL 467-470), so over all junctions the channel flows sum to zero. -/
structure Chan where
  lo : Nat
  hi : Nat
  q : Rat

/-- SWFL 464-471 for junction `j`. -/
def chanSum (j : Nat) : List Chan → Rat
  | [] => 0
  | c :: cs => (if c.lo = j then c.q else 0) - (if c.hi = j then c.q else 0) + chanSum j cs

/-- Sum over junctions 1..n. -/
def sumJ (f : Nat → Rat) : Nat → Rat
  | 0 => 0
  | n + 1 => sumJ f n + f (n + 1)

theorem sumJ_add (f g : Nat → Rat) (n : Nat) :
    sumJ (fun j => f j + g j) n = sumJ f n + sumJ g n := by
  induction n with
  | zero => show (0 : Rat) = 0 + 0; grind
  | succ n ih =>
    show sumJ (fun j => f j + g j) n + (f (n + 1) + g (n + 1))
      = (sumJ f n + f (n + 1)) + (sumJ g n + g (n + 1))
    rw [ih]; grind

theorem sumJ_sub (f g : Nat → Rat) (n : Nat) :
    sumJ (fun j => f j - g j) n = sumJ f n - sumJ g n := by
  induction n with
  | zero => show (0 : Rat) = 0 - 0; grind
  | succ n ih =>
    show sumJ (fun j => f j - g j) n + (f (n + 1) - g (n + 1))
      = (sumJ f n + f (n + 1)) - (sumJ g n + g (n + 1))
    rw [ih]; grind

theorem sumJ_scale (c : Rat) (f : Nat → Rat) (n : Nat) :
    sumJ (fun j => c * f j) n = c * sumJ f n := by
  induction n with
  | zero => show (0 : Rat) = c * 0; grind
  | succ n ih =>
    show sumJ (fun j => c * f j) n + c * f (n + 1) = c * (sumJ f n + f (n + 1))
    rw [ih]; grind

theorem sumJ_pick_none (k : Nat) (q : Rat) (n : Nat) (h : n < k) :
    sumJ (fun j => if k = j then q else 0) n = 0 := by
  induction n with
  | zero => rfl
  | succ n ih =>
    show sumJ (fun j => if k = j then q else 0) n + (if k = n + 1 then q else 0) = 0
    have hne : ¬ k = n + 1 := by omega
    rw [ih (by omega), if_neg hne]; grind

theorem sumJ_pick (k : Nat) (q : Rat) (n : Nat) (h1 : 1 ≤ k) (h2 : k ≤ n) :
    sumJ (fun j => if k = j then q else 0) n = q := by
  induction n with
  | zero => omega
  | succ n ih =>
    show sumJ (fun j => if k = j then q else 0) n + (if k = n + 1 then q else 0) = q
    by_cases hk : k = n + 1
    · rw [if_pos hk, sumJ_pick_none k q n (by omega)]; grind
    · rw [if_neg hk, ih (by omega)]; grind

/-- Over a network whose channels all join junctions 1..n, the channel terms of SUMQ add to
zero: what leaves one junction through a channel arrives at the other. -/
theorem channels_cancel (n : Nat) (cs : List Chan)
    (h : ∀ c ∈ cs, 1 ≤ c.lo ∧ c.lo ≤ n ∧ 1 ≤ c.hi ∧ c.hi ≤ n) :
    sumJ (fun j => chanSum j cs) n = 0 := by
  induction cs with
  | nil =>
    have e := sumJ_scale 0 (fun _ => 0) n
    show sumJ (fun _ => (0 : Rat)) n = 0
    have e2 : sumJ (fun _ : Nat => (0 : Rat) * 0) n = sumJ (fun _ => (0 : Rat)) n := by
      congr 1; funext j; grind
    grind
  | cons c cs ih =>
    have hc := h c (by simp)
    have hcs : ∀ d ∈ cs, 1 ≤ d.lo ∧ d.lo ≤ n ∧ 1 ≤ d.hi ∧ d.hi ≤ n :=
      fun d hd => h d (by simp [hd])
    have e1 : sumJ (fun j => chanSum j (c :: cs)) n
        = sumJ (fun j => (if c.lo = j then c.q else 0) - (if c.hi = j then c.q else 0)) n
          + sumJ (fun j => chanSum j cs) n :=
      sumJ_add (fun j => (if c.lo = j then c.q else 0) - (if c.hi = j then c.q else 0))
        (fun j => chanSum j cs) n
    have e2 : sumJ (fun j => (if c.lo = j then c.q else 0) - (if c.hi = j then c.q else 0)) n
        = sumJ (fun j => if c.lo = j then c.q else 0) n - sumJ (fun j => if c.hi = j then c.q else 0) n :=
      sumJ_sub (fun j => if c.lo = j then c.q else 0) (fun j => if c.hi = j then c.q else 0) n
    have e3 := sumJ_pick c.lo c.q n hc.1 hc.2.1
    have e4 := sumJ_pick c.hi c.q n hc.2.2.1 hc.2.2.2
    rw [e1, e2, e3, e4, ih hcs]; grind

/-- One full step over the whole network: the volume changes of all junctions add up to DELT
times the outside terms only (`ext j` = QOU - QIN + (EVAP-PREC)*AS at junction j). -/
theorem network_step_conserves (n : Nat) (cs : List Chan)
    (h : ∀ c ∈ cs, 1 ≤ c.lo ∧ c.lo ≤ n ∧ 1 ≤ c.hi ∧ c.hi ≤ n) (delt : Rat) (ext : Nat → Rat) :
    sumJ (fun j => nodeVol 0 delt (ext j + chanSum j cs)) n = -(delt * sumJ ext n) := by
  have e0 : (fun j => nodeVol 0 delt (ext j + chanSum j cs))
      = (fun j => (-delt) * ext j + (-delt) * chanSum j cs) := by
    funext j; unfold nodeVol; grind
  have e1 : sumJ (fun j => (-delt) * ext j + (-delt) * chanSum j cs) n
      = sumJ (fun j => (-delt) * ext j) n + sumJ (fun j => (-delt) * chanSum j cs) n :=
    sumJ_add (fun j => (-delt) * ext j) (fun j => (-delt) * chanSum j cs) n
  have e2 : sumJ (fun j => (-delt) * ext j) n = (-delt) * sumJ ext n := sumJ_scale (-delt) ext n
  have e3 : sumJ (fun j => (-delt) * chanSum j cs) n = (-delt) * sumJ (fun j => chanSum j cs) n :=
    sumJ_scale (-delt) (fun j => chanSum j cs) n
  rw [e0, e1, e2, e3, channels_cancel n cs h]; grind

/-! ## A junction that dries (SWFL 371-375, 462-463)

```
      HT(J)=H(J)-DELT2*SUMQ/AS(J)                                       SWFL371
      IF(HT(J)+DEP(J).GT.0.) GO TO 660                                  SWFL372
      HT(J)=-DEP(J)                                                     SWFL373
      VOL(J)=0.                                                         SWFL374
      AS(J)=-AS(J)                                                      SWFL375
      HN(J)=-DEP(J)                                                     SWFL462
      IF(AS(J).LE.0.) GO TO 900                                         SWFL463
```
The stage is set to the bed and the junction's channels are closed for the step (SWFL 385-398),
so the water it still held, AS*(H+DEP), leaves the model without flowing anywhere. -/
theorem dry_node_ledger (as h dep : Rat) : as * ((-dep) - h) = -(as * (h + dep)) := by grind

/-- What is removed is less than half a step of the junction's net outflow. -/
theorem dry_node_loss_bound (as h dep delt2 sumq : Rat) (has : 0 < as)
    (hdry : h - delt2 * sumq / as + dep ≤ 0) : as * (h + dep) ≤ delt2 * sumq := by
  have hne : as ≠ 0 := by grind
  have c : as * (delt2 * sumq / as) = delt2 * sumq := by grind
  generalize delt2 * sumq / as = t at *
  have p := Rat.mul_nonneg (Rat.le_of_lt has) (show 0 ≤ -(h - t + dep) by grind)
  grind

/-! ## The full step has no such test (SWFL 488) -/

/-- If the full-step outflow exceeds what the junction holds, HN goes below the bed. No card
between SWFL 488 and SWFL 520 looks. -/
theorem full_step_below_bed (as h dep delt sumq : Rat) (has : 0 < as)
    (hq : as * (h + dep) < delt * sumq) : nodeHN h delt sumq as + dep < 0 := by
  unfold nodeHN
  have hne : as ≠ 0 := by grind
  have c : as * (delt * sumq / as) = delt * sumq := by grind
  generalize delt * sumq / as = t at *
  by_cases hc : h - t + dep < 0
  · exact hc
  · have p := Rat.mul_nonneg (Rat.le_of_lt has) (show 0 ≤ h - t + dep by grind)
    grind

/-- With the same net outflow at the half step and the full step, a junction holding between
half a step and a whole step of it passes the dry check and then ends below the bed. -/
theorem half_check_passes_full_goes_below (as h dep delt sumq : Rat) (has : 0 < as)
    (h1 : delt / 2 * sumq < as * (h + dep)) (h2 : as * (h + dep) < delt * sumq) :
    0 < nodeHN h (delt / 2) sumq as + dep ∧ nodeHN h delt sumq as + dep < 0 := by
  refine ⟨?_, full_step_below_bed as h dep delt sumq has h2⟩
  unfold nodeHN
  have hne : as ≠ 0 := by grind
  have c : as * (delt / 2 * sumq / as) = delt / 2 * sumq := by grind
  generalize delt / 2 * sumq / as = t at *
  by_cases hc : 0 < h - t + dep
  · exact hc
  · have p := Rat.mul_nonneg (Rat.le_of_lt has) (show 0 ≤ -(h - t + dep) by grind)
    grind

/-! ## The tide junction (SWFL 475-481)

```
      DVOL=(HN(JGW)-H(JGW))*AS(JGW)                                     SWFL475
      QOU(JGW)=0.                                                       SWFL476
      QIN(JGW)=(DVOL/DELT)+SUMQ                                         SWFL477
      IF (QIN(JGW).GT.0.) GO TO 815                                     SWFL478
      QOU(JGW)=-QIN(JGW)                                                SWFL479
      QIN(JGW)=0.                                                       SWFL480
```
-/
def tideQin (dvol delt sumq : Rat) : Rat := if 0 < dvol / delt + sumq then dvol / delt + sumq else 0
def tideQou (dvol delt sumq : Rat) : Rat := if 0 < dvol / delt + sumq then 0 else -(dvol / delt + sumq)

/-- The ocean flow is defined as whatever closes the balance at the tide junction, so that
junction balances exactly by construction and neither flow is negative. -/
theorem tide_node_balance (dvol delt sumq : Rat) (hd : delt ≠ 0) :
    dvol = delt * (tideQin dvol delt sumq - tideQou dvol delt sumq - sumq)
      ∧ 0 ≤ tideQin dvol delt sumq ∧ 0 ≤ tideQou dvol delt sumq := by
  unfold tideQin tideQou
  by_cases hc : 0 < dvol / delt + sumq
  · rw [if_pos hc, if_pos hc]
    refine ⟨?_, ?_, ?_⟩ <;> grind
  · rw [if_neg hc, if_neg hc]
    refine ⟨?_, ?_, ?_⟩ <;> grind

end Swmm1
