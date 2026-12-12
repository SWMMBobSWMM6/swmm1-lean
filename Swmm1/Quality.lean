import Swmm1.Sfqual
/-!
# Stage 11. Transport Block: quality routing (QUAL), the load units, the clock, infiltration

Compiled with Lean 4.24.0 (`lake build`). Statements also checked in `checks/` (see FINDINGS.md).

Source: `engine_all/fortran` (QUAL.f, TRANS.f, INFIL.f), the listing as printed.
-/
namespace Swmm1

/-! ## The mixing equation (QUAL139-142)

```
      P3=2./DT                                                          QUAL 39
      CPOLL(M,2,2,IP)=(CPOLL(M,2,1,IP)*(VOL1*(P3-D1-D2)-Q(M,2,1))+      QUAL139
     1CPOLL(M,1,1,IP)*Q(M,1,1)+CPOLL(M,1,2,IP)*Q(M,1,2)+D2*S*(VOL1      QUAL140
     2+VOL2))/(VOL2*(P3+D1+D2)+Q(M,2,2))                                QUAL141
      IF(CPOLL(M,2,2,IP).LE.0.0) CPOLL(M,2,2,IP) =0.0                   QUAL142
```

`c1` is the old outflow concentration `CPOLL(M,2,1)`, `cin1` and `cin2` the old and new inflow
concentrations, `v1` and `v2` the old and new mixing volumes, `q11`, `q12` the old and new
inflows `Q(M,1,·)`, `q21`, `q22` the old and new outflows `Q(M,2,·)`. `d1` is a decay rate,
`d2` a reaeration rate towards saturation `s`.
-/

/-- QUAL139-141, before the clip. -/
def qualMix (c1 cin1 cin2 v1 v2 q11 q12 q21 q22 p3 d1 d2 s : Rat) : Rat :=
  (c1 * (v1 * (p3 - d1 - d2) - q21) + cin1 * q11 + cin2 * q12 + d2 * s * (v1 + v2))
    / (v2 * (p3 + d1 + d2) + q22)

/-- **QUAL139-141 is the mass balance of a completely mixed volume, averaged over the step**
(the trapezoid rule): `P3` times the change in stored mass equals load in minus load out minus
decay plus reaeration, each summed over the old and new time levels. -/
theorem qual_mix_balance (c1 cin1 cin2 v1 v2 q11 q12 q21 q22 p3 d1 d2 s c2 : Rat)
    (hden : v2 * (p3 + d1 + d2) + q22 ≠ 0)
    (hc : c2 = qualMix c1 cin1 cin2 v1 v2 q11 q12 q21 q22 p3 d1 d2 s) :
    p3 * (v2 * c2 - v1 * c1)
      = cin1 * q11 + cin2 * q12 - c1 * q21 - c2 * q22
        - (d1 + d2) * (v1 * c1 + v2 * c2) + d2 * s * (v1 + v2) := by
  have h : c2 * (v2 * (p3 + d1 + d2) + q22)
      = c1 * (v1 * (p3 - d1 - d2) - q21) + cin1 * q11 + cin2 * q12 + d2 * s * (v1 + v2) := by
    rw [hc]
    unfold qualMix
    grind
  grind

/-- With `P3 = 2/DT` and no decay: the stored mass changes by `DT/2` times the sum of the old and
new net loads. A conservative pollutant is conserved exactly. -/
theorem qual_mix_conservative (c1 cin1 cin2 v1 v2 q11 q12 q21 q22 dt c2 : Rat) (hdt : dt ≠ 0)
    (hden : v2 * (2 / dt + 0 + 0) + q22 ≠ 0)
    (hc : c2 = qualMix c1 cin1 cin2 v1 v2 q11 q12 q21 q22 (2 / dt) 0 0 0) :
    v2 * c2 - v1 * c1 = dt / 2 * (cin1 * q11 + cin2 * q12 - c1 * q21 - c2 * q22) := by
  have hb := qual_mix_balance c1 cin1 cin2 v1 v2 q11 q12 q21 q22 (2 / dt) 0 0 0 c2 hden hc
  have e : v2 * c2 - v1 * c1 = dt / 2 * (2 / dt * (v2 * c2 - v1 * c1)) := by grind
  rw [e, hb]
  grind

/-- **When the clip at QUAL142 cannot act.** If nothing is negative and the old outflow does
not exceed `VOL1*(P3-D1-D2)`, the new concentration is not negative. So the clip needs
`Q(M,2,1) > VOL1*(2/DT - D1 - D2)`: half a step of outflow larger than the stored volume. -/
theorem qual_mix_nonneg (c1 cin1 cin2 v1 v2 q11 q12 q21 q22 p3 d1 d2 s : Rat)
    (hc1 : 0 ≤ c1) (hi1 : 0 ≤ cin1) (hi2 : 0 ≤ cin2) (hq11 : 0 ≤ q11) (hq12 : 0 ≤ q12)
    (hv1 : 0 ≤ v1) (hv2 : 0 ≤ v2) (hd2 : 0 ≤ d2) (hs : 0 ≤ s)
    (hk : 0 ≤ v1 * (p3 - d1 - d2) - q21) (hden : 0 < v2 * (p3 + d1 + d2) + q22) :
    0 ≤ qualMix c1 cin1 cin2 v1 v2 q11 q12 q21 q22 p3 d1 d2 s := by
  have h1 := Rat.mul_nonneg hc1 hk
  have h2 := Rat.mul_nonneg hi1 hq11
  have h3 := Rat.mul_nonneg hi2 hq12
  have h4 := Rat.mul_nonneg (Rat.mul_nonneg hd2 hs) (by grind : 0 ≤ v1 + v2)
  have hn : 0 ≤ c1 * (v1 * (p3 - d1 - d2) - q21) + cin1 * q11 + cin2 * q12 + d2 * s * (v1 + v2) := by
    grind
  unfold qualMix
  rw [Rat.div_def]
  exact Rat.mul_nonneg hn (Rat.le_of_lt (Rat.inv_pos.mpr hden))

/-! ## The inflow concentration and the solids bed (QUAL105-114, 132, 136)

```
      SCOUR(M)=SCOUR(M)+PCT2*(TOTAL1+TOTAL2+TOTAL3)*DT                  QUAL105
      TOTAL4=(1.-PCT2)*(TOTAL1+TOTAL2+TOTAL3)+(1.-PCT1)*SCOUR(M)/DT     QUAL106
      CPOLL(M,1,2,2)=TOTAL4/QI(M)                                       QUAL107
      SCOUR(M)=PCT1*SCOUR(M)                                            QUAL108
      IF(SCOUR(M).GT.ULIMIT) GO TO 300                                  QUAL111
  300 CPOLL(M,1,2,2)=((SCOUR(M)-ULIMIT)/QI(M))/DT + CPOLL(M,1,2,2)      QUAL113
      SCOUR(M)=ULIMIT                                                   QUAL114
      IF(IP.NE.2) CPOLL(M,1,2,IP)=(TOTAL1+TOTAL2+TOTAL3)/Q(M,1,2)       QUAL136
```
-/

/-- QUAL136: concentration times flow gives back the load that came in, whenever there is flow. -/
theorem qual_inflow_load (t q : Rat) (hq : q ≠ 0) : t / q * q = t := by
  grind

/-- The solids step for one conduit: the bed `SCOUR(M)` afterwards and the load passed on
(`CPOLL(M,1,2,2)*QI(M)`). `pct` is `PCT1 = PCT2`, `t` the incoming load, pounds per second. -/
structure SsOut where
  scour : Rat
  load : Rat

def ssStep (pct t scour0 dt ulimit : Rat) : SsOut :=
  if pct * (scour0 + pct * t * dt) > ulimit then
    { scour := ulimit
      load := (1 - pct) * t + (1 - pct) * (scour0 + pct * t * dt) / dt
        + (pct * (scour0 + pct * t * dt) - ulimit) / dt }
  else
    { scour := pct * (scour0 + pct * t * dt)
      load := (1 - pct) * t + (1 - pct) * (scour0 + pct * t * dt) / dt }

/-- **Solids are conserved between the bed and the flow**, with or without the cap: the change
in the bed plus what is passed on equals what came in. -/
theorem ss_conserves (pct t scour0 dt ulimit : Rat) (hdt : dt ≠ 0) :
    (ssStep pct t scour0 dt ulimit).scour - scour0 + (ssStep pct t scour0 dt ulimit).load * dt
      = t * dt := by
  unfold ssStep
  split
  · show ulimit - scour0 + ((1 - pct) * t + (1 - pct) * (scour0 + pct * t * dt) / dt
      + (pct * (scour0 + pct * t * dt) - ulimit) / dt) * dt = t * dt
    grind
  · show pct * (scour0 + pct * t * dt) - scour0
      + ((1 - pct) * t + (1 - pct) * (scour0 + pct * t * dt) / dt) * dt = t * dt
    grind

/-- The bed never exceeds `ULIMIT`. -/
theorem ss_bed_le_cap (pct t scour0 dt ulimit : Rat) :
    (ssStep pct t scour0 dt ulimit).scour ≤ ulimit := by
  unfold ssStep
  split
  · show ulimit ≤ ulimit
    grind
  · rename_i h
    show pct * (scour0 + pct * t * dt) ≤ ulimit
    grind

/-- `PCT1`, QUAL 99-103, as a function of `CRITD` (millimetres). The five cards are tests on
disjoint ranges, the last one (`CRITD ≤ 0`) overriding the first. -/
def pct1 (c : Rat) : Rat :=
  if c ≤ 0 then 1
  else if c ≤ 59 / 100 then 1 - 12471 / 10000 * c
  else if c ≤ 2 then 3527 / 10000 - 1501 / 10000 * c
  else if c ≤ 10 then 656 / 10000 - 656 / 100000 * c
  else 0

/-- A falling straight line stays between its end values. -/
theorem dec_piece (k m lo hi c : Rat) (hk : 0 ≤ k) (h1 : lo ≤ c) (h2 : c ≤ hi) :
    m - k * hi ≤ m - k * c ∧ m - k * c ≤ m - k * lo := by
  have p1 := Rat.mul_nonneg hk (by grind : 0 ≤ hi - c)
  have p2 := Rat.mul_nonneg hk (by grind : 0 ≤ c - lo)
  constructor <;> grind

/-- **The deposited fraction is always between 0 and 1.** -/
theorem pct1_range (c : Rat) : 0 ≤ pct1 c ∧ pct1 c ≤ 1 := by
  unfold pct1
  split
  · exact ⟨by decide +kernel, by decide +kernel⟩
  · rename_i h0
    split
    · rename_i h1
      have hb := dec_piece (12471 / 10000) 1 0 (59 / 100) c (by decide +kernel) (by grind) h1
      have e1 : (0 : Rat) ≤ 1 - 12471 / 10000 * (59 / 100) := by decide +kernel
      have e2 : (1 : Rat) - 12471 / 10000 * 0 ≤ 1 := by decide +kernel
      exact ⟨Rat.le_trans e1 hb.1, Rat.le_trans hb.2 e2⟩
    · rename_i h1
      split
      · rename_i h2
        have hb := dec_piece (1501 / 10000) (3527 / 10000) (59 / 100) 2 c (by decide +kernel) (by grind) h2
        have e1 : (0 : Rat) ≤ 3527 / 10000 - 1501 / 10000 * 2 := by decide +kernel
        have e2 : (3527 / 10000 : Rat) - 1501 / 10000 * (59 / 100) ≤ 1 := by decide +kernel
        exact ⟨Rat.le_trans e1 hb.1, Rat.le_trans hb.2 e2⟩
      · rename_i h2
        split
        · rename_i h3
          have hb := dec_piece (656 / 100000) (656 / 10000) 2 10 c (by decide +kernel) (by grind) h3
          have e1 : (0 : Rat) ≤ 656 / 10000 - 656 / 100000 * 10 := by decide +kernel
          have e2 : (656 / 10000 : Rat) - 656 / 100000 * 2 ≤ 1 := by decide +kernel
          exact ⟨Rat.le_trans e1 hb.1, Rat.le_trans hb.2 e2⟩
        · exact ⟨by decide +kernel, by decide +kernel⟩

/-! ## Load units between Runoff and Transport (SFQU297, TRAN346, TRAN457)

```
  440 SS(J)=POPSS(J) /DT                                                SFQU297     (DT in minutes)
   68 PLUTO(ND,NJ)=PLUTO(ND,NJ)/60.                                     TRAN346
 6620 OUTTAP(J,JJ)=CPOLL(M,2,2,JJ-1) * QO(M)*60.                        TRAN457
```
-/

/-- **The pounds survive the trip.** Runoff writes pounds per minute; Transport divides by 60 to
get pounds per second; over a Runoff step of `dtMin` minutes (`60*dtMin` seconds) that rate
carries exactly the pounds Runoff removed. -/
theorem runoff_load_into_transport (popssV dtMin : Rat) (h : dtMin ≠ 0) :
    popssV / dtMin / 60 * (60 * dtMin) = popssV := by
  grind

/-- Transport's own tape is back in pounds per minute: `/60` on the way in, `*60` on the way out. -/
theorem transport_tape_units (x : Rat) : x / 60 * 60 = x := by
  grind

/-! ## The clock that picks the hourly dry-weather factors (TRAN325-327)

```
      KMINS=KMINS+INT(DT)/60                                            TRAN325
      IF(KMINS.GT.60) KHOUR=KHOUR+1                                     TRAN326
      IF(KMINS.GT.60) KMINS=KMINS-60                                    TRAN327
```

`m = INT(DT)/60` is whole minutes per step (integer division). `k0` is the starting `KMINS`:
0 from TRAN227, or the minute read at FILT 45 when FILTH is called. The state is `KMINS` and the
number of times the hour has turned.
-/

def clockStep (m : Nat) (s : Nat × Nat) : Nat × Nat :=
  if s.1 + m > 60 then (s.1 + m - 60, s.2 + 1) else (s.1 + m, s.2)

def clockRun (k0 m : Nat) : Nat → Nat × Nat
  | 0 => (k0, 0)
  | n + 1 => clockStep m (clockRun k0 m n)

/-- After `n` steps the minutes are all accounted for, and `KMINS` sits between 1 and 60. -/
theorem clock_invariant (k0 m : Nat) (hk : k0 ≤ 60) (hm : m ≤ 60) (n : Nat) :
    (clockRun k0 m n).1 + 60 * (clockRun k0 m n).2 = k0 + n * m ∧ (clockRun k0 m n).1 ≤ 60
      ∧ (1 ≤ k0 + n * m → 1 ≤ (clockRun k0 m n).1) := by
  induction n with
  | zero => exact ⟨by simp [clockRun], by simp [clockRun]; exact hk, by simp [clockRun]⟩
  | succ n ih =>
    have e : (n + 1) * m = n * m + m := Nat.succ_mul n m
    obtain ⟨h1, h2, h3⟩ := ih
    show (clockStep m (clockRun k0 m n)).1 + 60 * (clockStep m (clockRun k0 m n)).2 = k0 + (n + 1) * m
      ∧ (clockStep m (clockRun k0 m n)).1 ≤ 60
      ∧ (1 ≤ k0 + (n + 1) * m → 1 ≤ (clockStep m (clockRun k0 m n)).1)
    rw [e]
    generalize clockRun k0 m n = s at *
    obtain ⟨k, t⟩ := s
    unfold clockStep
    split <;> dsimp only at * <;> omega

/-- **The hour turns only after `KMINS` has passed 60.** With `p = k0 + n*m` minutes on the
clock, the hour has turned `(p - 1)/60` times, not `p/60`: `.GT.60` where `.GE.60` was needed. -/
theorem clock_hours (k0 m n : Nat) (hk : k0 ≤ 60) (hm : m ≤ 60) (hp : 1 ≤ k0 + n * m) :
    (clockRun k0 m n).2 = (k0 + n * m - 1) / 60 := by
  obtain ⟨h1, h2, h3⟩ := clock_invariant k0 m hk hm n
  have h3' := h3 hp
  omega

/-- The clock is never ahead, and it is an hour behind exactly when a step lands on the top of
an hour. -/
theorem clock_lags (p : Nat) (hp : 1 ≤ p) :
    (p - 1) / 60 ≤ p / 60 ∧ (p % 60 = 0 → (p - 1) / 60 + 1 = p / 60) := by
  omega

/-- **With a time step under one minute the clock never moves**: `INT(DT)/60 = 0`. -/
theorem clock_frozen (k0 : Nat) (hk : k0 ≤ 60) (n : Nat) : clockRun k0 0 n = (k0, 0) := by
  induction n with
  | zero => rfl
  | succ n ih =>
    show clockStep 0 (clockRun k0 0 n) = (k0, 0)
    rw [ih]
    unfold clockStep
    have hn : ¬ k0 + 0 > 60 := by omega
    show (if k0 + 0 > 60 then (k0 + 0 - 60, 0 + 1) else (k0 + 0, 0)) = (k0, 0)
    rw [if_neg hn]
    rfl

theorem minutes_under_a_minute (dtSec : Nat) (h : dtSec < 60) : dtSec / 60 = 0 :=
  Nat.div_eq_of_lt h

/-! Starting on the hour with 5-minute steps, the hour turns at step 13, not step 12; with hourly
steps at step 2. Starting at minute 2 no step lands on the hour, and it turns on time. -/
example : (clockRun 0 5 12).2 = 0 ∧ (clockRun 0 5 13).2 = 1 ∧ (clockRun 0 5 25).2 = 2 := by decide +kernel
example : (clockRun 0 60 1).2 = 0 ∧ (clockRun 0 60 2).2 = 1 := by decide +kernel
example : (clockRun 2 5 11).2 = 0 ∧ (clockRun 2 5 12).2 = 1 := by decide +kernel

/-! ## Infiltration shared out among the conduits (INFI105-123)

```
      IF(ULEN.LE.0.0)ULEN=6.0                                           INFI105
      ATERM=SQRT(4.0*3.1416)/ULEN                                       INFI106
      OPINF=ATERM*SQRT(AFULL(M))*DIST(M)+OPINF                          INFI112
      OPNFIL=ATERM*SQRT(AFULL(M))*DIST(M)                               INFI121
      OP=OPNFIL/OPINF                                                   INFI122
      QINFIL(M)=QINF*OP/448.8                                           INFI123
```
-/

/-- INFI122-123 for one conduit: `w` is its `OPNFIL`, `wsum` is `OPINF`. -/
def qinfil (qinf w wsum : Rat) : Rat := qinf * (w / wsum) / (4488 / 10)

theorem infil_total (qinf wsum : Rat) (ws : List Rat) :
    sumRat (ws.map (fun w => qinfil qinf w wsum)) = qinf * (sumRat ws / wsum) / (4488 / 10) := by
  induction ws with
  | nil =>
    show (0 : Rat) = qinf * (0 / wsum) / (4488 / 10)
    grind
  | cons x xs ih =>
    show qinfil qinf x wsum + sumRat (xs.map (fun w => qinfil qinf w wsum))
      = qinf * ((x + sumRat xs) / wsum) / (4488 / 10)
    rw [ih]
    unfold qinfil
    grind

/-- **The shares add up to the whole**: the conduits together receive `QINF/448.8` cfs. -/
theorem infil_conserves (qinf : Rat) (ws : List Rat) (hw : sumRat ws ≠ 0) :
    sumRat (ws.map (fun w => qinfil qinf w (sumRat ws))) = qinf / (4488 / 10) := by
  rw [infil_total]
  grind

/-- **`ULEN` cancels.** `ATERM` multiplies every conduit's weight and their sum alike, so the
joint length read at INFI 23 and defaulted at INFI105 changes no share. -/
theorem infil_ulen_cancels (qinf w wsum k : Rat) (hk : k ≠ 0) (hw : wsum ≠ 0) :
    qinfil qinf (k * w) (k * wsum) = qinfil qinf w wsum := by
  unfold qinfil
  grind

end Swmm1
