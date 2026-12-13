/-!
# Stage 26. Storage Block: the high-rate filter (HIGHRF, treatment level 4, option 43)

HIGHRF keeps five states with an ASSIGNed GO TO: 4310 the first filter run, 4320 the first step of
a backwash, 4330 its later steps, 4340 the step after it, 4350 every later filter run.  This file
states what the cards of each state compute.  `S` is the solids held, in pounds per square foot of
filter; `SBOD` the same for BOD.

The power in the head loss, (OPRA/OPRAMA)**1.18, is an unknown function `pw` here.
-/

namespace Swmm1

/-! ## The design cards -/

/-- TRTD433-437.  `big` is QDESYN/4 > 62; `k` is QDESYN/62.0 + 1.0 as the integer NUNITH holds it.
```
        NUNITH = 4                                                      TRTD433
        QU     = QDESYN/NUNITH                                          TRTD434
      IF (QU .GT. 62.0)  NUNITH = QDESYN/62.0 + 1.0                     TRTD435
        NEVEN  = (NUNITH/2)*2                                           TRTD436
      IF (NUNITH .NE. NEVEN)  NUNITH = NUNITH + 1                       TRTD437
``` -/
def hrfUnits (big : Bool) (k : Nat) : Nat :=
  if big then (if k % 2 = 0 then k else k + 1) else 4

/-- The number of units is even. -/
theorem hrf_units_even (big : Bool) (k : Nat) : hrfUnits big k % 2 = 0 := by
  unfold hrfUnits
  split
  · split <;> omega
  · rfl

/-- And at least four (when QDESYN/4 > 62, QDESYN/62 + 1 is above 5). -/
theorem hrf_units_ge_four (big : Bool) (k : Nat) (h : big = true → 5 ≤ k) : 4 ≤ hrfUnits big k := by
  unfold hrfUnits
  split
  · rename_i hb
    have := h hb
    split <;> omega
  · omega

/-- With at least K units, K above QDESYN/62, no unit is given more than 62 cfs at the design flow. -/
theorem hrf_unit_flow (q k n : Rat) (hk : q < 62 * k) (hn : k ≤ n) : q < 62 * n := by
  grind

/-- TRTD438-439: `UAREAH = (QDESYN*449.0/NUNITH)/OPRAMA`, square feet per unit. -/
def hrfUarea (qdes n opm : Rat) : Rat := qdes * 449 / n / opm

/-- HIGH 40: `OPRA = 449.0*QQIN(4)/(NUNITH*UAREAH)`, gallons a minute per square foot. -/
def hrfOpra (qqin n ua : Rat) : Rat := 449 * qqin / (n * ua)

/-- At the design flow, with every unit in service, the filter runs at OPRAMA. -/
theorem design_rate_is_max (qdes n opm : Rat) (hq : qdes ≠ 0) (hn : n ≠ 0) (ho : opm ≠ 0) :
    hrfOpra qdes n (hrfUarea qdes n opm) = opm := by
  unfold hrfOpra hrfUarea
  have e : n * (qdes * 449 / n / opm) = qdes * 449 / opm := by
    rw [Rat.div_def, Rat.div_def, Rat.div_def]
    have : n * n⁻¹ = 1 := Rat.mul_inv_cancel n hn
    grind
  rw [e, Rat.div_def, Rat.div_def]
  have a : (qdes * 449 * opm⁻¹) * ((qdes * 449)⁻¹ * opm) = 1 := by
    have h1 : (qdes * 449) * (qdes * 449)⁻¹ = 1 := Rat.mul_inv_cancel _ (by grind)
    have h2 : opm * opm⁻¹ = 1 := Rat.mul_inv_cancel opm ho
    grind
  have b : (qdes * 449 * opm⁻¹) * (qdes * 449 * opm⁻¹)⁻¹ = 1 :=
    Rat.mul_inv_cancel _ (by intro z; rw [z] at a; grind)
  grind

/-! ## Head loss and the two thresholds -/

/-- HIGH 43-45 (and HIGH110-112 with S1):
```
        HO      = ((OPRA/OPRAMA)**1.18)*0.40*HM                         HIGH 43
        HCL     = (OPRA/OPRAMA)*(S/SQM)*0.60*HM                         HIGH 44
        H       = HO + HCL                                              HIGH 45
``` -/
def hrfHead (pw : Rat → Rat) (opra opm s sqm hm : Rat) : Rat :=
  pw (opra / opm) * (2 / 5) * hm + (opra / opm) * (s / sqm) * (3 / 5) * hm

/-- At the maximum rate with the bed holding SQM the head loss is HM, as the comment on SQM says
("at max. head and max. flow rate"). -/
theorem head_at_design (pw : Rat → Rat) (opm sqm hm : Rat) (h1 : pw 1 = 1) (ho : opm ≠ 0)
    (hs : sqm ≠ 0) : hrfHead pw opm opm sqm sqm hm = hm := by
  unfold hrfHead
  have a : opm / opm = 1 := by rw [Rat.div_def]; exact Rat.mul_inv_cancel opm ho
  have b : sqm / sqm = 1 := by rw [Rat.div_def]; exact Rat.mul_inv_cancel sqm hs
  rw [a, b, h1]
  grind

/-- HIGH 47: `H1 = HM*0.90*(NUNITH - 1)/NUNITH`, the head at which the first backwash starts. -/
def hrfH1 (hm n : Rat) : Rat := hm * (9 / 10) * (n - 1) / n

/-- The first backwash starts below HM; HIGH113 makes every later one wait for HM itself. -/
theorem first_trigger_below_hm (hm n : Rat) (hh : 0 < hm) (hn : 1 ≤ n) : hrfH1 hm n < hm := by
  unfold hrfH1
  rw [Rat.div_def]
  have n0 : n ≠ 0 := by grind
  have i : n * n⁻¹ = 1 := Rat.mul_inv_cancel n n0
  have ip : 0 < n⁻¹ := Rat.inv_pos.mpr (by grind)
  have p : 0 < hm * ((n + 9) * n⁻¹) :=
    Rat.mul_pos hh (Rat.mul_pos (by grind) ip)
  have e : 10 * (hm - hm * (9 / 10) * (n - 1) * n⁻¹) = hm * ((n + 9) * n⁻¹) := by grind
  generalize hm * (9 / 10) * (n - 1) * n⁻¹ = X at *
  generalize hm * ((n + 9) * n⁻¹) = P at *
  grind

/-! ## Removal efficiency -/

/-- HIGH 32-33: `FACTOR = S*20.0/SQM`, not above 1. -/
def hrfFactor (s sqm : Rat) : Rat := if s * 20 / sqm > 1 then 1 else s * 20 / sqm

theorem factor_range (s sqm : Rat) (hs : 0 ≤ s) (hq : 0 < sqm) :
    0 ≤ hrfFactor s sqm ∧ hrfFactor s sqm ≤ 1 := by
  unfold hrfFactor
  have z : 0 ≤ s * 20 / sqm := by
    rw [Rat.div_def]
    exact Rat.mul_nonneg (by grind) (Rat.le_of_lt (Rat.inv_pos.mpr hq))
  split <;> grind

/-- HIGH 34: `SREFF = 0.5*SREFFH*(1.0 + FACTOR)`. -/
def hrfEff (e f : Rat) : Rat := 1 / 2 * e * (1 + f)

/-- A clean bed removes half of SREFFH, and the full SREFFH once it holds a twentieth of SQM. -/
theorem eff_range (e f : Rat) (he : 0 ≤ e) (hf0 : 0 ≤ f) (hf1 : f ≤ 1) :
    e / 2 ≤ hrfEff e f ∧ hrfEff e f ≤ e := by
  unfold hrfEff
  have a : 0 ≤ e * f := Rat.mul_nonneg he hf0
  have b : 0 ≤ e * (1 - f) := Rat.mul_nonneg he (by grind)
  have b' : 0 ≤ e - e * f := by grind
  have y : 2 * (1 / 2 * e * (1 + f)) = e + e * f := by grind
  have z : 2 * (e / 2) = e := by grind
  generalize 1 / 2 * e * (1 + f) = Y at *
  generalize e / 2 = Z at *
  generalize e * f = W at *
  constructor <;> grind

/-- HIGH 72: `SREFF2 = (0.5 + NUNITH - 1.0)*SREFF/NUNITH`. -/
def hrfEff2 (e n : Rat) : Rat := (1 / 2 + n - 1) * e / n

/-- During a backwash the plant removes as N-1 units at SREFF and one at half of it. -/
theorem eff2_is_mean (e n : Rat) (hn : n ≠ 0) : hrfEff2 e n * n = (n - 1) * e + e / 2 := by
  unfold hrfEff2
  rw [Rat.div_def]
  have i : n⁻¹ * n = 1 := by rw [Rat.mul_comm]; exact Rat.mul_inv_cancel n hn
  grind

/-! ## Solids and BOD held in the bed -/

/-- HIGH 41, 58, 76, 81, 92, 105 and, for BOD, HIGH 65.  `k` is the 695.0 or 659.0 of the card,
`mins` its DT or 10.0.
```
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(DT/1440.0)           HIGH 41
        DBOD    = BCIN(4)*BREFF*(OPRA/659.0)*8.35*(10.0/1440.0)         HIGH 65
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(10.0/1440.0)         HIGH 76
``` -/
def hrfDs (c eff opra k mins : Rat) : Rat := c * eff * (opra / k) * (835 / 100) * (mins / 1440)

/-- HIGH 37, 39, 119-122 with no backwash: the pounds by which the effluent is short of the inflow. -/
def hrfFlowLoss (qqin c eff dt : Rat) : Rat :=
  qqin * c * (646 / 1000) * (835 / 100) * dt / 1440
    - qqin * (c * (1 - eff)) * (646 / 1000) * (835 / 100) * dt / 1440

/-- In the first filter run the bed is credited with what the flow loses, in the ratio
449/(695*0.646) = 1.00007: 695 is gallons a minute per million gallons a day. -/
theorem bed_matches_flow (qqin c eff dt n ua : Rat) (hn : n ≠ 0) (hu : ua ≠ 0) :
    hrfDs c eff (hrfOpra qqin n ua) 695 dt * (n * ua) * (695 * 646)
      = hrfFlowLoss qqin c eff dt * (449 * 1000) := by
  unfold hrfDs hrfOpra hrfFlowLoss
  have i : (n * ua)⁻¹ * (n * ua) = 1 := by
    rw [Rat.mul_comm]; exact Rat.mul_inv_cancel _ (by
      intro z
      rcases Rat.mul_eq_zero.mp z with a | a
      · exact hn a
      · exact hu a)
  rw [Rat.div_def (449 * qqin) (n * ua)]
  generalize (n * ua)⁻¹ = w at *
  generalize n * ua = v at *
  grind

/-- HIGH 65 against the six other cards: the same expression with 659 for 695. -/
theorem dbod_659 (c eff opra mins : Rat) :
    hrfDs c eff opra 659 mins * 659 = hrfDs c eff opra 695 mins * 695 := by
  unfold hrfDs
  rw [Rat.div_def opra 659, Rat.div_def opra 695]
  grind

/-- So the BOD credited on HIGH 65 is more than 5.4 percent above what 695.0 gives. -/
theorem dbod_659_high (c eff opra mins : Rat) (h : 0 ≤ hrfDs c eff opra 695 mins) :
    hrfDs c eff opra 695 mins * 1054 ≤ hrfDs c eff opra 659 mins * 1000 := by
  have e := dbod_659 c eff opra mins
  generalize hrfDs c eff opra 695 mins = b at *
  generalize hrfDs c eff opra 659 mins = a at *
  grind

/-- The cards with 10.0 minutes credit 10/DT times what the same card with DT credits. -/
theorem ten_minute_ratio (c eff opra k dt : Rat) :
    hrfDs c eff opra k 10 * dt = hrfDs c eff opra k dt * 10 := by
  unfold hrfDs
  grind

/-- SBOD since it was last set to zero (HIGH 26, HIGH114), over a list of steps: `true` is a
backwash step, the only kind that reaches HIGH 66. -/
def hrfSbod (dbod : Rat) : List Bool → Rat
  | [] => 0
  | b :: rest => (if b then dbod else 0) + hrfSbod dbod rest

/-- The steps of the filter run add nothing to SBOD, however many there are. -/
theorem sbod_ignores_run (dbod : Rat) (m : Nat) (l : List Bool) :
    hrfSbod dbod (List.replicate m false ++ l) = hrfSbod dbod l := by
  induction m with
  | zero => rfl
  | succ k ih =>
    show (0 : Rat) + hrfSbod dbod (List.replicate k false ++ l) = hrfSbod dbod l
    rw [ih]; grind

/-- Each backwash step adds one DBOD. -/
theorem sbod_backwash_step (dbod : Rat) (l : List Bool) :
    hrfSbod dbod (true :: l) = dbod + hrfSbod dbod l := by
  show (if true then dbod else 0) + hrfSbod dbod l = dbod + hrfSbod dbod l
  simp

/-! ## The backwash -/

/-- HIGH 62: `QQRM(4) = (UAREAH*15.0)/449.0`, 15 gallons a minute per square foot of one unit. -/
def hrfQqrm (ua : Rat) : Rat := ua * 15 / 449

/-- HIGH 64 and 67: `UAREAH*S*1440.0/(10.0*QQRM(4)*0.646*8.35)`, mg/L in the backwash water. -/
def hrfCrm (ua s qqrm : Rat) : Rat := ua * s * 1440 / (10 * qqrm * (646 / 1000) * (835 / 100))

/-- Ten minutes of backwash water at that concentration carry the bed of one unit. -/
theorem backwash_mass_is_bed (ua s qqrm : Rat) (hq : qqrm ≠ 0) :
    hrfCrm ua s qqrm * qqrm * (646 / 1000) * (835 / 100) * 10 / 1440 = ua * s := by
  unfold hrfCrm
  have nz : 10 * qqrm * (646 / 1000) * (835 / 100) ≠ 0 := by
    intro z
    have : qqrm * (10 * (646 / 1000) * (835 / 100)) = 0 := by grind
    rcases Rat.mul_eq_zero.mp this with a | a
    · exact hq a
    · revert a; decide +kernel
  have i : (10 * qqrm * (646 / 1000) * (835 / 100))⁻¹ * (10 * qqrm * (646 / 1000) * (835 / 100)) = 1 := by
    rw [Rat.mul_comm]; exact Rat.mul_inv_cancel _ nz
  rw [Rat.div_def (ua * s * 1440)]
  generalize (10 * qqrm * (646 / 1000) * (835 / 100))⁻¹ = w at *
  grind

/-- With the design cards the backwash flow is 15*QDESYN/(NUNITH*OPRAMA). -/
theorem backwash_flow_at_design (qdes n opm : Rat) (hn : n ≠ 0) (ho : opm ≠ 0) :
    hrfQqrm (hrfUarea qdes n opm) = 15 * qdes / (n * opm) := by
  unfold hrfQqrm hrfUarea
  rw [Rat.div_def, Rat.div_def, Rat.div_def, Rat.div_def]
  have i1 : n * n⁻¹ = 1 := Rat.mul_inv_cancel n hn
  have i2 : opm * opm⁻¹ = 1 := Rat.mul_inv_cancel opm ho
  have i3 : (n * opm) * (n * opm)⁻¹ = 1 := Rat.mul_inv_cancel _ (by
    intro z
    rcases Rat.mul_eq_zero.mp z with a | a
    · exact hn a
    · exact ho a)
  have k1 : (n * opm)⁻¹ = (n * opm)⁻¹ * (n * n⁻¹) * (opm * opm⁻¹) := by rw [i1, i2]; grind
  have k2 : (n * opm)⁻¹ * (n * n⁻¹) * (opm * opm⁻¹) = ((n * opm) * (n * opm)⁻¹) * (n⁻¹ * opm⁻¹) := by
    generalize (n * opm)⁻¹ = w
    generalize n⁻¹ = a
    generalize opm⁻¹ = b
    grind
  have k : (n * opm)⁻¹ = n⁻¹ * opm⁻¹ := by rw [k1, k2, i3]; grind
  rw [k]
  grind

/-- HIGH 63: `QQOU(4) = QQIN(4) - QQRM(4)`, with no test.  An inflow below the backwash flow
gives a negative effluent. -/
theorem effluent_negative_iff (qqin ua : Rat) : qqin - hrfQqrm ua < 0 ↔ qqin < hrfQqrm ua := by
  constructor <;> intro h <;> grind

/-- And HIGH119-120 then send out negative pounds. -/
theorem effluent_load_negative (qqou c k : Rat) (hq : qqou < 0) (hc : 0 < c) (hk : 0 < k) :
    qqou * c * k < 0 := by
  have p : 0 < (-qqou) * c * k := Rat.mul_pos (Rat.mul_pos (by grind) hc) hk
  grind

/-- HIGH123-124 agree with HIGH 63: the water sent on is QQOU for DT minutes. -/
theorem hrf_water_consistent (qqin ua dt : Rat) :
    qqin * dt * 60 - hrfQqrm ua * dt * 60 = (qqin - hrfQqrm ua) * dt * 60 := by
  grind

/-- HIGH 70-71 and 83: the passes through 4330, counted.  `k` is KDTBW before the pass.
```
 4330   KDTBW   = KDTBW + 1                                             HIGH 70
      IF (KDTBW .GE. NDTBW)  ASSIGN 4340 TO LABEL                       HIGH 71
``` -/
def hrfLoop (ndtbw : Nat) : Nat → Nat → Nat
  | 0, _ => 0
  | fuel + 1, k => if k + 1 ≥ ndtbw then 1 else 1 + hrfLoop ndtbw fuel (k + 1)

theorem backwash_loop_count (ndtbw fuel k : Nat) (h1 : k < ndtbw) (hf : ndtbw - k ≤ fuel) :
    hrfLoop ndtbw fuel k = ndtbw - k := by
  induction fuel generalizing k with
  | zero => omega
  | succ f ih =>
    show (if k + 1 ≥ ndtbw then 1 else 1 + hrfLoop ndtbw f (k + 1)) = ndtbw - k
    split
    · omega
    · rename_i hlt
      rw [ih (k + 1) (by omega) (by omega)]
      omega

/-- A backwash is the 4320 step and NDTBW passes of 4330: NDTBW + 1 = HRFD*NUNITH steps, ten
minutes for each unit. -/
theorem backwash_steps_total (ndtbw fuel : Nat) (h : 1 ≤ ndtbw) (hf : ndtbw ≤ fuel) :
    1 + hrfLoop ndtbw fuel 0 = ndtbw + 1 := by
  rw [backwash_loop_count ndtbw fuel 0 (by omega) (by omega)]
  omega

/-! ## What TRLINK makes of BIG

```
        BCRM(4) = BIG                                                   HIGH 50
      IF (BCRM(L) .GT. BCRMMX(L))  BCRMMX(L) = BCRM(L)                  TRLI 26
      IF (BCRM(L) .LT. BCRMMN(L))  BCRMMN(L) = BCRM(L)                  TRLI 32
        BCRMT(L) = BCRMT(L) + BCRM(L)                                   TRLI 38
```
On a step with no backwash HIGHRF stores BIG = 10**12 as the concentration of the removed
stream. -/

/-- TRLI 26. -/
def trMax (mx x : Rat) : Rat := if x > mx then x else mx
/-- TRLI 32. -/
def trMin (mn x : Rat) : Rat := if x < mn then x else mn
/-- TRLI 26 over the steps of a run. -/
def trMaxRun : Rat → List Rat → Rat
  | mx, [] => mx
  | mx, x :: xs => trMaxRun (trMax mx x) xs
/-- TRLI 38 over the steps of a run. -/
def trSum : List Rat → Rat
  | [] => 0
  | x :: xs => x + trSum xs

/-- BIG leaves the minimum alone: that is what it is for. -/
theorem big_leaves_minimum (big mn : Rat) (h : mn ≤ big) : trMin mn big = mn := by
  unfold trMin
  split <;> grind

theorem big_stays_maximum (big : Rat) (xs : List Rat) (hall : ∀ x, x ∈ xs → x ≤ big) :
    trMaxRun big xs = big := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    have hx : x ≤ big := hall x (List.mem_cons_self)
    have e : trMax big x = big := by unfold trMax; split <;> grind
    show trMaxRun (trMax big x) xs = big
    rw [e]
    exact ih (fun y hy => hall y (List.mem_cons_of_mem _ hy))

/-- But one step with BIG makes BIG the maximum of the run. -/
theorem big_is_the_maximum (big mx : Rat) (xs : List Rat) (hmx : mx ≤ big)
    (hall : ∀ x, x ∈ xs → x ≤ big) (hin : big ∈ xs) : trMaxRun mx xs = big := by
  induction xs generalizing mx with
  | nil => cases hin
  | cons x xs ih =>
    have hx : x ≤ big := hall x (List.mem_cons_self)
    have hrest : ∀ y, y ∈ xs → y ≤ big := fun y hy => hall y (List.mem_cons_of_mem _ hy)
    show trMaxRun (trMax mx x) xs = big
    cases hin with
    | head =>
      have e : trMax mx big = big := by unfold trMax; split <;> grind
      rw [e]
      exact big_stays_maximum big xs hrest
    | tail _ h =>
      have le : trMax mx x ≤ big := by unfold trMax; split <;> grind
      exact ih (trMax mx x) le hrest h

/-- And puts the total, from which the average is taken, above BIG. -/
theorem big_in_sum (big : Rat) (xs : List Rat) (hall : ∀ x, x ∈ xs → 0 ≤ x) (hin : big ∈ xs) :
    big ≤ trSum xs := by
  have nn : ∀ ys : List Rat, (∀ y, y ∈ ys → 0 ≤ y) → 0 ≤ trSum ys := by
    intro ys
    induction ys with
    | nil => intro _; show (0 : Rat) ≤ 0; grind
    | cons y ys ih =>
      intro h
      have a := h y (List.mem_cons_self)
      have b := ih (fun z hz => h z (List.mem_cons_of_mem _ hz))
      show 0 ≤ y + trSum ys
      grind
  induction xs with
  | nil => cases hin
  | cons x xs ih =>
    have hrest : ∀ y, y ∈ xs → 0 ≤ y := fun y hy => hall y (List.mem_cons_of_mem _ hy)
    show big ≤ x + trSum xs
    cases hin with
    | head => have := nn xs hrest; grind
    | tail _ h =>
      have := ih hrest h
      have := hall x (List.mem_cons_self)
      grind

/-! ## Examples -/

/-- Four units: the first backwash starts at 0.675 of HM. -/
example (hm : Rat) : hrfH1 hm 4 = 27 / 40 * hm := by
  unfold hrfH1
  rw [Rat.div_def]
  have : (4 : Rat)⁻¹ = 1 / 4 := by decide +kernel
  rw [this]
  grind

/-- Four units, DT = 10 minutes (HRFD = 1, NDTBW = 3): a backwash is four steps. -/
example : 1 + hrfLoop 3 10 0 = 4 := by decide

/-- Four units, DT = 0.5 minute (HRFD = 20, NDTBW = 79): eighty steps, still forty minutes. -/
example : 1 + hrfLoop 79 100 0 = 80 := by decide

/-- 100 mg/L, efficiency 1/2, 24 gpm/sq ft: HIGH 65 with 10.0 minutes at DT = 1/2 minute credits
twenty times what DT gives. -/
example : hrfDs 100 (1 / 2) 24 695 10 = 20 * hrfDs 100 (1 / 2) 24 695 (1 / 2) := by decide +kernel

/-- A run of nine steps before backwash and a run of none leave the same SBOD after two
backwash steps. -/
example : hrfSbod 3 (List.replicate 9 false ++ [true, true]) = hrfSbod 3 [true, true] := by
  decide +kernel

end Swmm1
