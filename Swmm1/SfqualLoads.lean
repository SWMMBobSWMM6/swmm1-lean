import Swmm1.Sfqual
/-!
# Stage 28. SFQUAL: the inlet's area, BOD, catch basins and coliforms

Stage 9 covered the dust-and-dirt stock, the washoff cap and the tape.  This file takes the rest
of the time-step loop of SFQUAL (SFQU184-289).  Each quality subarea `JJ` names the inlet `J`
it drains to; subareas of one inlet are on consecutive cards.

`EXP` is not modelled: `ERT` and `CBCENT` appear as numbers between 0 and 1.
-/

namespace Swmm1

/-! ## The area of an inlet (SFQU188-196)

```
      IF(KTSTEP.GT.1) GO TO 224                                         SFQU188
      JK=JJ+1                                                           SFQU189
      DO 223 JKL=1,5                                                    SFQU190
      IF(ATOT(J).EQ.0.0) ATOT(J)=ASUB(JJ)                               SFQU191
      IF(JK.GT.KTNUM) GO TO 224                                         SFQU192X
      IF(INPUT(JK).NE.INPUT(JJ)) GO TO 224                              SFQU193
      ATOT(J)=ATOT(J)+ASUB(JK)                                          SFQU194
      JK=JK+1                                                           SFQU195
  223 CONTINUE                                                          SFQU196
  226 RUNOFF=AVGFLO(J)/ATOT(J)                                          SFQU200
```
In the first time step these cards run at every subarea `JJ`, and each time they add the areas
of the subareas that follow `JJ` on the same inlet, up to five of them. -/

/-- What one pass of SFQU190-196 adds: the areas of up to five following subareas. -/
def atotAdd (rest : List Rat) : Rat := sumRat (rest.take 5)

/-- What the passes at the subareas of a list add in all. -/
def atotMore : List Rat → Rat
  | [] => 0
  | _ :: rest => atotAdd rest + atotMore rest

/-- ATOT(J) after the first time step, for an inlet whose subareas have these areas, in card
order. -/
def atotInlet : List Rat → Rat
  | [] => 0
  | a :: rest => a + atotMore (a :: rest)

theorem atot_one (a : Rat) : atotInlet [a] = a := by
  show a + (sumRat ([] : List Rat) + 0) = a
  show a + ((0 : Rat) + 0) = a
  grind

/-- Two subareas: the sum. -/
theorem atot_two (a b : Rat) : atotInlet [a, b] = a + b := by
  show a + ((b + 0) + ((0 : Rat) + 0)) = a + b
  grind

/-- Three subareas: the third is counted twice. -/
theorem atot_three (a b c : Rat) : atotInlet [a, b, c] = a + b + 2 * c := by
  show a + ((b + (c + 0)) + ((c + 0) + ((0 : Rat) + 0))) = a + b + 2 * c
  grind

/-- Four: the third twice, the fourth three times. -/
theorem atot_four (a b c d : Rat) : atotInlet [a, b, c, d] = a + b + 2 * c + 3 * d := by
  show a + ((b + (c + (d + 0))) + ((c + (d + 0)) + ((d + 0) + ((0 : Rat) + 0))))
    = a + b + 2 * c + 3 * d
  grind

theorem sum_nonneg (l : List Rat) (h : ∀ x, x ∈ l → 0 ≤ x) : 0 ≤ sumRat l := by
  induction l with
  | nil => show (0 : Rat) ≤ 0; grind
  | cons x xs ih =>
    have a := h x List.mem_cons_self
    have b := ih (fun y hy => h y (List.mem_cons_of_mem _ hy))
    show 0 ≤ x + sumRat xs
    grind

theorem take_nonneg (l : List Rat) (n : Nat) (h : ∀ x, x ∈ l → 0 ≤ x) : 0 ≤ sumRat (l.take n) :=
  sum_nonneg _ (fun x hx => h x (List.mem_of_mem_take hx))

theorem atot_more_covers (l : List Rat) (h : ∀ x, x ∈ l → 0 ≤ x) :
    sumRat l ≤ atotAdd l + atotMore l := by
  induction l with
  | nil => show (0 : Rat) ≤ sumRat ([] : List Rat) + 0; show (0 : Rat) ≤ 0 + 0; grind
  | cons x r ih =>
    have hr : ∀ y, y ∈ r → 0 ≤ y := fun y hy => h y (List.mem_cons_of_mem _ hy)
    have i := ih hr
    have t4 := take_nonneg r 4 hr
    show x + sumRat r ≤ (x + sumRat (r.take 4)) + (atotAdd r + atotMore r)
    grind

/-- ATOT is never below the area of the inlet. -/
theorem atot_ge_total (l : List Rat) (h : ∀ x, x ∈ l → 0 ≤ x) : sumRat l ≤ atotInlet l := by
  cases l with
  | nil => show (0 : Rat) ≤ 0; grind
  | cons a r =>
    have hr : ∀ y, y ∈ r → 0 ≤ y := fun y hy => h y (List.mem_cons_of_mem _ hy)
    have i := atot_more_covers r hr
    show a + sumRat r ≤ a + (atotAdd r + atotMore r)
    grind

/-- With a third subarea of any size ATOT is above the area of the inlet, so the runoff per acre
of SFQU200 is below the true one. -/
theorem atot_three_exceeds (a b c : Rat) (rest : List Rat) (hc : 0 < c)
    (h : ∀ x, x ∈ rest → 0 ≤ x) :
    sumRat (a :: b :: c :: rest) < atotInlet (a :: b :: c :: rest) := by
  have i := atot_more_covers rest h
  have t3 := take_nonneg rest 3 h
  have t4 := take_nonneg rest 4 h
  show a + (b + (c + sumRat rest))
    < a + ((b + (c + sumRat (rest.take 3))) + ((c + sumRat (rest.take 4)) + (atotAdd rest + atotMore rest)))
  grind

/-! ## BOD washed from the surface (SFQU204-209, 263)

```
      ERT=EXP(-4.6*RUNOFF*T)                                            SFQU204
      P=PO(JJ)*ERT                                                      SFQU205
      POP(JJ)=PO(JJ)-P                                                  SFQU209
      PO(JJ)=P                                                          SFQU263
``` -/

/-- BOD left on the surface after the steps whose `ERT` are listed. -/
def bodRemain : Rat → List Rat → Rat
  | po, [] => po
  | po, e :: es => bodRemain (po * e) es

/-- BOD washed off in those steps (the sum of SFQU209). -/
def bodWashed : Rat → List Rat → Rat
  | _, [] => 0
  | po, e :: es => (po - po * e) + bodWashed (po * e) es

/-- What is washed and what is left add up to what was there. -/
theorem bod_storm_balance (po : Rat) (es : List Rat) : bodWashed po es + bodRemain po es = po := by
  induction es generalizing po with
  | nil => show (0 : Rat) + po = po; grind
  | cons e es ih =>
    have i := ih (po * e)
    show (po - po * e) + bodWashed (po * e) es + bodRemain (po * e) es = po
    grind

theorem bod_remain_nonneg (po : Rat) (es : List Rat) (hp : 0 ≤ po) (h : ∀ e, e ∈ es → 0 ≤ e) :
    0 ≤ bodRemain po es := by
  induction es generalizing po with
  | nil => exact hp
  | cons e es ih =>
    exact ih (po * e) (Rat.mul_nonneg hp (h e List.mem_cons_self))
      (fun y hy => h y (List.mem_cons_of_mem _ hy))

/-- The soluble BOD washed off in a storm is never more than the BOD on the surface at its start. -/
theorem bod_storm_le (po : Rat) (es : List Rat) (hp : 0 ≤ po) (h : ∀ e, e ∈ es → 0 ≤ e) :
    bodWashed po es ≤ po := by
  have a := bod_storm_balance po es
  have b := bod_remain_nonneg po es hp h
  grind

/-! ## Catch basins (SFQU232-241, 262)

```
      CBNUM=CBDEN*ASUB(JJ)                                              SFQU232
      POCB=CBNUM*POOCB                                                  SFQU233
      DRAIN=(RUNOFF*ASUB(JJ) *TSEC*7.48)/CBNUM                          SFQU234
      CBLBS(NEW,JJ)=CBCENT*POCB                                         SFQU239
      IF(KTSTEP.EQ.1) CBINC(JJ)=CBLBS(NEW,JJ)                           SFQU240
      IF(KTSTEP.GT.1) CBINC(JJ)=CBLBS(NEW,JJ)-CBLBS(NOLD,JJ)            SFQU241
      CBLBS(NOLD,JJ)=CBLBS(NEW,JJ)                                      SFQU262
``` -/

/-- SFQU232 and 234: gallons to each catch basin in the step. -/
def cbDrain (runoff asub tsec cbden : Rat) : Rat :=
  (runoff * asub * tsec * (748 / 100)) / (cbden * asub)

/-- The area of the subarea cancels. -/
theorem drain_area_free (runoff asub tsec cbden : Rat) (ha : asub ≠ 0) (hc : cbden ≠ 0) :
    cbDrain runoff asub tsec cbden = runoff * tsec * (748 / 100) / cbden := by
  unfold cbDrain
  rw [Rat.div_def, Rat.div_def]
  have i1 : asub * asub⁻¹ = 1 := Rat.mul_inv_cancel asub ha
  have i2 : cbden * cbden⁻¹ = 1 := Rat.mul_inv_cancel cbden hc
  have i3 : (cbden * asub) * (cbden * asub)⁻¹ = 1 := Rat.mul_inv_cancel _ (by
    intro z
    rcases Rat.mul_eq_zero.mp z with q | q
    · exact hc q
    · exact ha q)
  have k1 : (cbden * asub)⁻¹ = (cbden * asub)⁻¹ * (cbden * cbden⁻¹) * (asub * asub⁻¹) := by
    rw [i1, i2]; grind
  have k2 : (cbden * asub)⁻¹ * (cbden * cbden⁻¹) * (asub * asub⁻¹)
      = ((cbden * asub) * (cbden * asub)⁻¹) * (cbden⁻¹ * asub⁻¹) := by
    generalize (cbden * asub)⁻¹ = w
    generalize cbden⁻¹ = p
    generalize asub⁻¹ = q
    grind
  have k : (cbden * asub)⁻¹ = cbden⁻¹ * asub⁻¹ := by rw [k1, k2, i3]; grind
  rw [k]
  grind

/-- The increments CBINC over the steps whose CBCENT are listed; `prev` is CBLBS(NOLD). -/
def cbIncs (pocb : Rat) : Rat → List Rat → List Rat
  | _, [] => []
  | prev, c :: cs => (c * pocb - prev) :: cbIncs pocb (c * pocb) cs

/-- CBLBS after those steps. -/
def cbLast (pocb : Rat) : Rat → List Rat → Rat
  | prev, [] => prev
  | _, c :: cs => cbLast pocb (c * pocb) cs

/-- The increments add up to the last CBLBS less the first. -/
theorem cb_increments_sum (pocb prev : Rat) (cs : List Rat) :
    sumRat (cbIncs pocb prev cs) = cbLast pocb prev cs - prev := by
  induction cs generalizing prev with
  | nil => show (0 : Rat) = prev - prev; grind
  | cons c cs ih =>
    have i := ih (c * pocb)
    show (c * pocb - prev) + sumRat (cbIncs pocb (c * pocb) cs) = cbLast pocb (c * pocb) cs - prev
    grind

/-- So the BOD taken from the catch basins in a storm is never more than they held. -/
theorem cb_last_le (pocb prev : Rat) (cs : List Rat) (hp : 0 ≤ pocb) (h0 : prev ≤ pocb)
    (h : ∀ c, c ∈ cs → c ≤ 1) : cbLast pocb prev cs ≤ pocb := by
  induction cs generalizing prev with
  | nil => exact h0
  | cons c cs ih =>
    have hc := h c List.mem_cons_self
    have m : 0 ≤ (1 - c) * pocb := Rat.mul_nonneg (by grind) hp
    exact ih (c * pocb) (by grind) (fun y hy => h y (List.mem_cons_of_mem _ hy))

/-! ## Suspended solids and coliforms (SFQU215, 221-224)

```
      POPSS(JJ)=ASUB(JJ)*(A*E+B*E**D)*C(JJ)*REMDD(JJ)/TOTDD(JJ)         SFQU215
      IF(KLAND(J).EQ.1)SFCOLI(JJ)=590000000*POPSS(JJ)/DT                SFQU221
      IF(KLAND(J).EQ.2)SFCOLI(JJ)=1220000000*POPSS(JJ)/DT               SFQU222
      IF(KLAND(J).EQ.3)SFCOLI(JJ)=770000000*POPSS(JJ)/DT                SFQU223
      IF(KLAND(J).GE.4)SFCOLI(JJ)=454000000*POPSS(JJ)/DT                SFQU224
``` -/

/-- SFQU215; `rate` stands for A*E+B*E**D. -/
def washRaw (asub rate c remdd totdd : Rat) : Rat := asub * rate * c * remdd / totdd

/-- While nothing has been washed off, the pounds of SFQU215 do not depend on the pounds of dust
and dirt: they are area times a function of the runoff. -/
theorem wash_first_step_dust_free (asub rate c totdd : Rat) (h : totdd ≠ 0) :
    washRaw asub rate c totdd totdd = asub * rate * c := by
  unfold washRaw
  rw [Rat.div_def]
  have i : totdd * totdd⁻¹ = 1 := Rat.mul_inv_cancel totdd h
  grind

/-- The coliform factor of a land use. -/
def coliFactor (kland : Nat) : Rat :=
  if kland = 1 then 590000000 else if kland = 2 then 1220000000
  else if kland = 3 then 770000000 else if kland ≥ 4 then 454000000 else 0

/-- SFQU221-224 for one subarea, with the land use the cards look up. -/
def sfcoli (kland : Nat) (popss dt : Rat) : Rat := coliFactor kland * popss / dt

/-- The coliforms of the subareas of an inlet, all with the land use `k` = KLAND(J). -/
def coliSum (k : Nat) (dt : Rat) : List Rat → Rat
  | [] => 0
  | p :: ps => sfcoli k p dt + coliSum k dt ps

/-- The subscript of KLAND is J, the inlet's place in the list, and J stays the same for all the
subareas of an inlet.  So an inlet's coliforms are one factor times its suspended solids, whatever
the land uses of its subareas. -/
theorem coli_inlet_one_factor (k : Nat) (dt : Rat) (ps : List Rat) :
    coliSum k dt ps = coliFactor k * sumRat ps / dt := by
  induction ps with
  | nil =>
    show (0 : Rat) = coliFactor k * 0 / dt
    rw [Rat.div_def]; grind
  | cons p ps ih =>
    show coliFactor k * p / dt + coliSum k dt ps = coliFactor k * (p + sumRat ps) / dt
    rw [ih, Rat.div_def, Rat.div_def, Rat.div_def]
    grind

/-! ## The average coliform concentration (SFQU227, 274, 283, 428)

```
      IKOUNT(J)=IKOUNT(J)+1                                             SFQU186
      TCCOLI(JJ)=TCCOLI(JJ)+CCOLI(JJ)                                   SFQU227
      TCCOLI(J)=TCCOLI(J)+TCCOLI(JJ)                                    SFQU283
      CCOLI(J)=TCCOLI(J)/IKOUNT(J)                                      SFQU428
```
TCCOLI is one array used with both subscripts.  For an inlet with two subareas, cards 1 and 2,
entry 1 is the running total of subarea 1 and also the inlet's, and SFQU283 adds the whole
running total of subarea 2 to it at every step. -/

/-- A step count as a rational. -/
def qcnt : Nat → Rat
  | 0 => 0
  | n + 1 => qcnt n + 1

/-- TCCOLI(2) after `n` steps with the concentration `c2` from subarea 2. -/
def tcSecond (c2 : Rat) : Nat → Rat
  | 0 => 0
  | n + 1 => tcSecond c2 n + c2

/-- TCCOLI(1) after `n` steps: SFQU227 at subarea 1, then SFQU283 at subarea 2. -/
def tcInlet (c1 c2 : Rat) : Nat → Rat
  | 0 => 0
  | n + 1 => tcInlet c1 c2 n + c1 + tcSecond c2 (n + 1)

theorem tc_second (c2 : Rat) (n : Nat) : tcSecond c2 n = qcnt n * c2 := by
  induction n with
  | zero => show (0 : Rat) = 0 * c2; grind
  | succ k ih =>
    show tcSecond c2 k + c2 = (qcnt k + 1) * c2
    rw [ih]; grind

/-- After n steps TCCOLI(1) holds n*c1 + n(n+1)/2*c2, not n*(c1+c2). -/
theorem tc_inlet_closed (c1 c2 : Rat) (n : Nat) :
    2 * tcInlet c1 c2 n = 2 * qcnt n * c1 + qcnt n * (qcnt n + 1) * c2 := by
  induction n with
  | zero => show 2 * (0 : Rat) = 2 * 0 * c1 + 0 * (0 + 1) * c2; grind
  | succ k ih =>
    have s := tc_second c2 (k + 1)
    have q : qcnt (k + 1) = qcnt k + 1 := rfl
    show 2 * (tcInlet c1 c2 k + c1 + tcSecond c2 (k + 1))
      = 2 * qcnt (k + 1) * c1 + qcnt (k + 1) * (qcnt (k + 1) + 1) * c2
    rw [s, q]
    generalize qcnt k = m at *
    generalize tcInlet c1 c2 k = t at *
    grind

/-! ## Examples -/

/-- Three equal subareas of 10 acres: ATOT is 40, not 30. -/
example : atotInlet [10, 10, 10] = 40 := by decide +kernel

/-- Six equal subareas of 5 acres: ATOT is 80, not 30. -/
example : atotInlet [5, 5, 5, 5, 5, 5] = 80 := by decide +kernel

/-- Eight subareas of one acre: the eighth is counted five times, and ATOT is 26. -/
example : atotInlet [1, 1, 1, 1, 1, 1, 1, 1] = 26 := by decide +kernel

/-- Land uses 4 (industrial) and 5 (parkland) share one coliform factor. -/
example : coliFactor 4 = coliFactor 5 := by decide +kernel

/-- 36 steps, concentration 1 from each of two subareas: TCCOLI(1) is 702, where the 36 sums of
the two would be 72. -/
example : tcInlet 1 1 36 = 702 := by decide +kernel

end Swmm1
