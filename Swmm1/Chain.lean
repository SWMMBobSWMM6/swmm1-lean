import Swmm1.Boundary
import Swmm1.Receiving

/-!
# Stage 33. Blocks joined by tape: the clocks of the Receiving Water Block

Stage 33 ran three blocks in a row in the whole program, Runoff to Transport to Receiving Water, with
Transport's tape as the estuary's storm (checks/chain_check.py).  The tape brings its own start time,
and the estuary then has two clocks.  This file states what follows from that: the rain, and how long a run can
be.  The first tape step is in Boundary.lean (`tape_first_step`).
-/

namespace Swmm1

/-! ## Two clocks (SWFL112-118, 128X, 154, 239, 313)

```
      TZERO=TZERO*3600.0                                                SWFL112
      T=TZERO                                                           SWFL118
      READ (N21)      NSTEPS,MJSW,NQUAL,TDELT,TZERO,TAREA               SWFL128X
      TIME=TZERO                                                        SWFL154
      TIME=TIME+DELT                                                    SWFL239
      T=T+DELT                                                          SWFL313
```
T is the tide's clock and is set from the card before the tape is read.  The tape's header then
replaces TZERO, and TIME, the clock of the storm, the rain and the hour labels, starts from that. -/
def tideClock (tc d : Rat) (n : Nat) : Rat := tc + (n : Rat) * d

/-- The storm clock after `n` storm steps. -/
def stormClock (ts d : Rat) (n : Nat) : Rat := ts + (n : Rat) * d

/-- The two clocks stay apart by the difference of their starts. -/
theorem clocks_apart (tc ts d : Rat) (n : Nat) : stormClock ts d n - tideClock tc d n = ts - tc := by
  unfold stormClock tideClock; grind

/-- They agree only when the storm starts at the hour on the estuary's card. -/
theorem clocks_agree_iff (tc ts d : Rat) (n : Nat) : stormClock ts d n = tideClock tc d n ↔ ts = tc := by
  unfold stormClock tideClock
  constructor <;> intro h <;> grind

/-! ## The rain on the storm clock (SWFL244-253)

```
      PREC=0.                                                           SWFL244
  390 IF(KRAIN-INRAIN) 395,410,410                                      SWFL245
  395 IF(TIME-INTIME(KRAIN+1)) 405,400,400                              SWFL246
  400 PREC=PREC+RAIN(KRAIN)*(INTIME(KRAIN+1)-TOLD)/(12.*3600.)          SWFL247
      KRAIN=KRAIN+1                                                     SWFL248
      TOLD=INTIME(KRAIN)                                                SWFL249
      GO TO 390                                                         SWFL250
  405 PREC=(PREC+RAIN(KRAIN)*(TIME-TOLD)/(12.*3600.))/DELT              SWFL251
  410 CONTINUE                                                          SWFL253
```
Stage 13 wrote these cards as `precStep` (Receiving.lean): the list holds, for each rain card not yet
used up, its rate and the time at which its interval ends.  The rain times are minutes from the start
of the storm; TIME is the storm clock, which starts at the storm's hour of the day. -/
/-- The depth, in feet, of the rain on the cards from `told` on. -/
def rainDepth : Rat → List (Rat × Rat) → Rat
  | _, [] => 0
  | told, (r, t) :: bs => r * (t - told) / 43200 + rainDepth t bs

/-- When the clock is already past the last rain time, one pass uses up every card and leaves by
label 410: PREC is the whole depth of the storm, and DELT has not divided it. -/
theorem prec_all_at_once (delt time : Rat) : ∀ (bs : List (Rat × Rat)) (told prec : Rat),
    (∀ b ∈ bs, b.2 ≤ time) → precStep delt time told prec bs = prec + rainDepth told bs := by
  intro bs
  induction bs with
  | nil => intro told prec _; simp only [precStep, rainDepth]; grind
  | cons b bs ih =>
    intro told prec h
    obtain ⟨r, t⟩ := b
    have ht : t ≤ time := h (r, t) List.mem_cons_self
    have hn : ¬ time < t := by grind
    simp only [precStep, rainDepth]
    rw [if_neg hn, ih t _ (fun b hb => h b (List.mem_cons_of_mem _ hb))]
    grind

/-- PREC is used as feet a second for DELT seconds, so the water put on is DELT times the storm. -/
theorem prec_all_at_once_water (delt time : Rat) (bs : List (Rat × Rat)) (h : ∀ b ∈ bs, b.2 ≤ time) :
    precStep delt time 0 0 bs * delt = delt * rainDepth 0 bs := by
  rw [prec_all_at_once delt time bs 0 0 h]; grind

/-! ## How long a run with a tape can be (SWFL238, 258-277)

```
      IF(NT.LE.NQSWRT) GO TO 520                                        SWFL238
      TIME=TIME+DELT                                                    SWFL239
  432 TT(I2)=1000000.                                                   SWFL274
```
Stage 30 proved that once TIME reaches 1,000,000 the cards go round without end (`tape_end_loop`).
The storm clock stands still on day 1 (NQSWRT = 1) and starts at the storm's second of the day. -/
def stormAtDay (ts p n : Nat) : Nat := ts + (n - 1) * p

/-- Days of 25 hours, a storm from midnight: runs of up to 12 days stay below 1,000,000 seconds. -/
theorem twelve_days_end (n : Nat) (h : n ≤ 12) : stormAtDay 0 90000 n < 1000000 := by
  unfold stormAtDay; omega

/-- From 13 days on the clock reaches 1,000,000. -/
theorem thirteen_days_do_not (n : Nat) (h : 13 ≤ n) : 1000000 ≤ stormAtDay 0 90000 n := by
  unfold stormAtDay; omega

/-- A later start brings the limit nearer. -/
theorem later_start_sooner (ts p n : Nat) (ts' : Nat) (h : ts ≤ ts') : stormAtDay ts p n ≤ stormAtDay ts' p n := by
  unfold stormAtDay; omega

/-! ## Worked examples -/

/-- A storm at 23:00, a step of 300 s: the first tape flow counts 277 times. -/
example : tapeInside 50 300 (446 / 100) (82800 + 300) 0 = 50 + (446 / 100) * 277 := by decide +kernel

/-- The fourteen intervals of the rain cards in the manual's Table 6-3 (inches an hour, seconds). -/
def manualRain : List (Rat × Rat) :=
  [(3 / 100, 1800), (3 / 100, 2700), (15 / 100, 3600), (15 / 100, 4500), (15 / 100, 5400), (18 / 100, 6300), (18 / 100, 7200),
   (32 / 100, 8100), (21 / 100, 9000), (45 / 100, 9900), (63 / 100, 10800), (63 / 100, 11700), (21 / 100, 12600), (21 / 100, 13500)]

/-- The cards hold 0.89 inch, 89/1200 ft. -/
example : rainDepth 0 manualRain = 89 / 1200 := by decide +kernel

/-- A storm clock that starts at 03:40: the first step is at 13,500 s, PREC is 89/1200, and 300 s of it is 22.25 ft. -/
example : precStep 300 13500 0 0 manualRain = 89 / 1200 ∧ (89 / 1200 : Rat) * 300 = 89 / 4 := by decide +kernel

/-- A clock that starts at 03:35: the first step is at 13,200 s, inside the last interval, and DELT divides. -/
example : precStep 300 13200 0 0 manualRain = (rainDepth 0 manualRain - (21 / 100) * 300 / 43200) / 300 := by decide +kernel

/-- From midnight the first step is inside the first interval: 0.03 inch an hour as feet a second. -/
example : precStep 300 300 0 0 manualRain = (3 / 100) / 43200 := by decide +kernel

/-- Twelve days from midnight end at 990,000 s; a storm at 23:00 is past 1,000,000 by day 12. -/
example : stormAtDay 0 90000 12 = 990000 ∧ stormAtDay 82800 90000 12 = 1072800 ∧ stormAtDay 82800 90000 11 = 982800 := by decide

end Swmm1
