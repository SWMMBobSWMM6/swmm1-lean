import Swmm1.Sfqual

/-!
# Stage 14. Receiving Water Block: quality (SWQUAL, LOOPQL, INQUAL)

Cards: LOOP 100-133 and 155-160 (loads from tape and from cards), LOOP 195-233 (advection),
LOOP 238-242 (sources), LOOP 247-262 (decay and reaeration), SWQU 68-70 and 111-116 (the day
mean), SWQU 139-149 (the restart tape), INQU 346-352.
Concentrations are mg/l, volumes cubic feet, flows cfs, so a load is in (mg/l)*cfs.
-/

namespace Swmm1

/-! ## Loads: from cards, and from the interface tape

```
 2301 MADD(J,KC)=MADD(J,KC)*0.1857                                      INQU349
      CSPIN(J,KC)=MADD(J,KC)                                            INQU351
      MADD(J,K)=CSPIN(J,K)+(CE(K,L,1)+SLOPE(L)*(TIME-TEO(K)))*0.1857    LOOP159
 2010 MADD(J,K)=CSPIN(J,K)*DELTQ/.1857                                  LOOP106
 2020 MADD(J,K)=MADD(J,K)+CT(K,L,I1)*(TT(I2)-TTP)                       LOOP112
 2045 MADD(J,K)=(MADD(J,K)+CT(K,L,I1)*(TIME-TTP))/DELTQ *  267.408      LOOP132
```
0.1857 turns pounds per day into (mg/l)*cfs, and CSPIN, the junction's own steady load, is
stored after that conversion (INQU349-351). -/

/-- LOOP159: steady load plus a card load `ce` in pounds per day. -/
def cardLoad (cspin ce : Rat) : Rat := cspin + ce * (1857 / 10000)

/-- LOOP106, 112, 132: steady load plus tape loads; `ctsum` is the sum of CT*(time piece)
over the quality cycle, pounds per minute times seconds. -/
def tapeLoad (cspin deltq ctsum : Rat) : Rat :=
  (cspin * deltq / (1857 / 10000) + ctsum) / deltq * (267408 / 1000)

/-- 267.408 is 0.1857 times 1440: pounds per minute to pounds per day to (mg/l)*cfs. -/
theorem conv_267 : (1857 / 10000 : Rat) * 1440 = 267408 / 1000 := by decide +kernel

/-- On the card path the steady load goes through unchanged. -/
theorem card_load_steady (cspin : Rat) : cardLoad cspin 0 = cspin := by
  unfold cardLoad; grind

/-- On the tape path the tape part is converted correctly, and the steady load comes out
multiplied by 1440: LOOP106 turns it back into pounds per DAY, LOOP132 converts the sum as
pounds per MINUTE. -/
theorem tape_load_split (cspin deltq ctsum : Rat) (h : deltq ≠ 0) :
    tapeLoad cspin deltq ctsum = 1440 * cspin + ctsum / deltq * (267408 / 1000) := by
  unfold tapeLoad; grind

/-- With nothing on the tape, a junction's steady load is 1440 times what the card path gives. -/
theorem tape_load_steady_1440 (cspin deltq : Rat) (h : deltq ≠ 0) :
    tapeLoad cspin deltq 0 = 1440 * cardLoad cspin 0 := by
  unfold tapeLoad cardLoad; grind

/-! ## Sources (LOOP 241)

```
  288 C(J,KC) = C(J,KC)+(MADD(J,KC)/VOL(J))*DELTQ                       LOOP241
```
-/
def sourceStep (c madd vol deltq : Rat) : Rat := c + madd / vol * deltq

/-- The source step puts exactly MADD*DELTQ of mass into the junction. -/
theorem source_mass (c madd vol deltq : Rat) (h : vol ≠ 0) :
    vol * (sourceStep c madd vol deltq - c) = madd * deltq := by
  unfold sourceStep; grind

/-! ## Advection (LOOP 204-220, 230)

```
      IF((J.EQ.JL).AND.(Q(N).GE.0.)) GO TO 260                          LOOP209
      IF((J.EQ.JH).AND.(Q(N).LE.0.)) GO TO 260                          LOOP210
      IF((ABS(U(N)*DELTQ)).GT.LEN(N)) U(N)=SIGN(LEN(N)/DELTQ,U(N))      LOOP211
      SUMQ=SUMQ+ABS(Q(N))                                               LOOP212
  250 DCDT(J,KC)=DCDT(J,KC)+ABS(Q(N))*(U(N)*(C(JL,KC)-C(JH,KC))/LEN(N)) LOOP214
      DCDT(J,KC)=(DCDT(J,KC)/SUMQ)*DELTQ                                LOOP219
      C(J,KC)=C(J,KC)+DCDT(J,KC)                                        LOOP230
```
Only channels flowing INTO junction J are counted (LOOP 209-210).  For such a channel
`U*(C(JL)-C(JH))/LEN` is `|U|/LEN` times (upstream concentration minus C(J)). -/
structure Inflow where
  q : Rat      -- |Q(N)|
  ul : Rat     -- |U(N)|/LEN(N), after the clip at LOOP211
  cup : Rat    -- concentration at the upstream end

def advNum (c : Rat) : List Inflow → Rat
  | [] => 0
  | i :: is => i.q * (i.ul * (i.cup - c)) + advNum c is

def advDen : List Inflow → Rat
  | [] => 0
  | i :: is => i.q + advDen is

/-- LOOP 218-219 and 230. -/
def advect (c deltq : Rat) (ins : List Inflow) : Rat :=
  if advDen ins = 0 then c else c + advNum c ins / advDen ins * deltq

/-- LOOP211: the travel distance in one quality cycle is cut to the channel length, so
|U|*DELTQ/LEN, the fraction of the channel swept, is between 0 and 1. -/
def sweep (a deltq len : Rat) : Rat := if a * deltq > len then 1 else a * deltq / len

theorem sweep_range (a deltq len : Rat) (ha : 0 ≤ a) (hd : 0 ≤ deltq) (hl : 0 < len) :
    0 ≤ sweep a deltq len ∧ sweep a deltq len ≤ 1 := by
  have hp : 0 ≤ a * deltq := Rat.mul_nonneg ha hd
  unfold sweep
  by_cases hc : a * deltq > len
  · rw [if_pos hc]; constructor <;> decide +kernel
  · rw [if_neg hc]
    have hne : len ≠ 0 := by grind
    have c : len * (a * deltq / len) = a * deltq := by grind
    generalize a * deltq / len = t at *
    generalize a * deltq = x at *
    constructor
    · by_cases h0 : 0 ≤ t
      · exact h0
      · have p := Rat.mul_pos hl (show 0 < -t by grind)
        grind
    · by_cases h1 : t ≤ 1
      · exact h1
      · have p := Rat.mul_pos hl (show 0 < t - 1 by grind)
        grind

/-- One term of the sum: with the swept fraction between 0 and 1 it cannot pull the
concentration past `hi`. -/
theorem adv_term_le (q ul cup c deltq hi : Rat) (hq : 0 ≤ q) (h0 : 0 ≤ ul * deltq)
    (h1 : ul * deltq ≤ 1) (hc : c ≤ hi) (hu : cup ≤ hi) :
    q * (ul * (cup - c)) * deltq ≤ (hi - c) * q := by
  have e : q * (ul * (cup - c)) * deltq = q * ((ul * deltq) * (cup - c)) := by grind
  generalize ul * deltq = cr at *
  have hx : cr * (cup - c) ≤ hi - c := by
    by_cases hs : 0 ≤ cup - c
    · have p := Rat.mul_nonneg (show 0 ≤ 1 - cr by grind) hs
      grind
    · have p := Rat.mul_nonneg h0 (show 0 ≤ c - cup by grind)
      grind
  have p2 := Rat.mul_nonneg hq (show 0 ≤ (hi - c) - cr * (cup - c) by grind)
  rw [e]
  generalize cr * (cup - c) = y at *
  grind

theorem adv_term_ge (q ul cup c deltq lo : Rat) (hq : 0 ≤ q) (h0 : 0 ≤ ul * deltq)
    (h1 : ul * deltq ≤ 1) (hc : lo ≤ c) (hu : lo ≤ cup) :
    (lo - c) * q ≤ q * (ul * (cup - c)) * deltq := by
  have e : q * (ul * (cup - c)) * deltq = q * ((ul * deltq) * (cup - c)) := by grind
  generalize ul * deltq = cr at *
  have hx : lo - c ≤ cr * (cup - c) := by
    by_cases hs : 0 ≤ cup - c
    · have p := Rat.mul_nonneg h0 hs
      grind
    · have p := Rat.mul_nonneg (show 0 ≤ 1 - cr by grind) (show 0 ≤ c - cup by grind)
      grind
  have p2 := Rat.mul_nonneg hq (show 0 ≤ cr * (cup - c) - (lo - c) by grind)
  rw [e]
  generalize cr * (cup - c) = y at *
  grind

/-- What every inflow channel must satisfy: a flow that is not negative, a swept fraction
between 0 and 1, and an upstream concentration inside [lo, hi]. -/
def InflowOk (deltq lo hi : Rat) (i : Inflow) : Prop :=
  0 ≤ i.q ∧ 0 ≤ i.ul * deltq ∧ i.ul * deltq ≤ 1 ∧ lo ≤ i.cup ∧ i.cup ≤ hi

theorem advDen_nonneg (deltq lo hi : Rat) (ins : List Inflow)
    (h : ∀ i ∈ ins, InflowOk deltq lo hi i) : 0 ≤ advDen ins := by
  induction ins with
  | nil => show (0 : Rat) ≤ 0; grind
  | cons i is ih =>
    have hi' := (h i (by simp)).1
    have ih' := ih (fun j hj => h j (by simp [hj]))
    show 0 ≤ i.q + advDen is
    grind

theorem advNum_le (c deltq lo hi : Rat) (ins : List Inflow) (hc : c ≤ hi)
    (h : ∀ i ∈ ins, InflowOk deltq lo hi i) : advNum c ins * deltq ≤ (hi - c) * advDen ins := by
  induction ins with
  | nil => show (0 : Rat) * deltq ≤ (hi - c) * 0; grind
  | cons i is ih =>
    have hi' := h i (by simp)
    have ih' := ih (fun j hj => h j (by simp [hj]))
    have t := adv_term_le i.q i.ul i.cup c deltq hi hi'.1 hi'.2.1 hi'.2.2.1 hc hi'.2.2.2.2
    show (i.q * (i.ul * (i.cup - c)) + advNum c is) * deltq ≤ (hi - c) * (i.q + advDen is)
    grind

theorem advNum_ge (c deltq lo hi : Rat) (ins : List Inflow) (hc : lo ≤ c)
    (h : ∀ i ∈ ins, InflowOk deltq lo hi i) : (lo - c) * advDen ins ≤ advNum c ins * deltq := by
  induction ins with
  | nil => show (lo - c) * 0 ≤ (0 : Rat) * deltq; grind
  | cons i is ih =>
    have hi' := h i (by simp)
    have ih' := ih (fun j hj => h j (by simp [hj]))
    have t := adv_term_ge i.q i.ul i.cup c deltq lo hi'.1 hi'.2.1 hi'.2.2.1 hc hi'.2.2.2.1
    show (lo - c) * (i.q + advDen is) ≤ (i.q * (i.ul * (i.cup - c)) + advNum c is) * deltq
    grind

/-- The advection step obeys a maximum principle: if the junction and everything flowing
into it lie in [lo, hi], so does the new concentration.  It holds for any number of inflow
channels and any quality time step, because of the clip at LOOP211. -/
theorem advect_bounds (c deltq lo hi : Rat) (ins : List Inflow) (hlo : lo ≤ c) (hhi : c ≤ hi)
    (h : ∀ i ∈ ins, InflowOk deltq lo hi i) :
    lo ≤ advect c deltq ins ∧ advect c deltq ins ≤ hi := by
  unfold advect
  by_cases hz : advDen ins = 0
  · rw [if_pos hz]; exact ⟨hlo, hhi⟩
  · rw [if_neg hz]
    have hd0 := advDen_nonneg deltq lo hi ins h
    have hd : 0 < advDen ins := by grind
    have up := advNum_le c deltq lo hi ins hhi h
    have dn := advNum_ge c deltq lo hi ins hlo h
    have cq : advDen ins * (advNum c ins / advDen ins * deltq) = advNum c ins * deltq := by grind
    generalize advNum c ins / advDen ins * deltq = s at *
    generalize advNum c ins * deltq = m at *
    generalize advDen ins = den at *
    constructor
    · by_cases hx : lo ≤ c + s
      · exact hx
      · have p := Rat.mul_pos hd (show 0 < lo - (c + s) by grind)
        grind
    · by_cases hx : c + s ≤ hi
      · exact hx
      · have p := Rat.mul_pos hd (show 0 < (c + s) - hi by grind)
        grind

/-- So advection never makes a concentration negative: the test at LOOP231 has nothing to do
in exact arithmetic. -/
theorem advect_nonneg (c deltq hi : Rat) (ins : List Inflow) (h0 : 0 ≤ c) (hhi : c ≤ hi)
    (h : ∀ i ∈ ins, InflowOk deltq 0 hi i) : 0 ≤ advect c deltq ins :=
  (advect_bounds c deltq 0 hi ins h0 hhi h).1

/-- The step is not in flux form.  For one inflow channel with velocity `u`, area `a`
(so Q = u*a) and length `len`, the mass the junction gains differs from the mass the
channel delivers by a factor that vanishes only when VOL(J) = a*len. -/
theorem advect_mass_one_channel (vol u a len cup c deltq : Rat) :
    vol * (u / len * (cup - c) * deltq) - (u * a) * deltq * (cup - c)
      = deltq * u * (cup - c) * (vol / len - a) := by
  grind

/-! ## Decay and reaeration (LOOP 253-260)

```
      CLOSS=C(J,KC)*DECAY(KC)                                           LOOP253
      IF(CLOSS.GT.C(J,IC)) CLOSS=C(J,IC)                                LOOP254
      OGAIN=(CSAT(KC)-C(J,IC))*AS(J)*REAER(KC)                          LOOP255
      IF(OGAIN.LT.0.) OGAIN=0.                                          LOOP256
      C(J,KC)=C(J,KC)-CLOSS                                             LOOP257
      C(J,IC)=C(J,IC)-CLOSS+OGAIN                                       LOOP258
      IF(C(J,IC).GT.CSAT(KC)) C(J,IC)=CSAT(KC)                          LOOP259
      IF(C(J,IC).LT.0.) C(J,IC)=0.                                      LOOP260
```
`k` is DECAY after INQU237 (per quality cycle); `r` is AS*REAER after INQU234. -/
def closs (bod dox k : Rat) : Rat := if bod * k > dox then dox else bod * k
def ogain (dox csat r : Rat) : Rat := if (csat - dox) * r < 0 then 0 else (csat - dox) * r
def bodNew (bod dox k : Rat) : Rat := bod - closs bod dox k
def clipHi (x csat : Rat) : Rat := if x > csat then csat else x
def clipLo (x : Rat) : Rat := if x < 0 then 0 else x
def doNew (bod dox k csat r : Rat) : Rat :=
  clipLo (clipHi (dox - closs bod dox k + ogain dox csat r) csat)

/-- Dissolved oxygen ends between zero and saturation. -/
theorem do_range (bod dox k csat r : Rat) (hcs : 0 ≤ csat) :
    0 ≤ doNew bod dox k csat r ∧ doNew bod dox k csat r ≤ csat := by
  unfold doNew
  generalize dox - closs bod dox k + ogain dox csat r = d
  unfold clipHi
  by_cases h1 : d > csat
  · rw [if_pos h1]; unfold clipLo
    have h2 : ¬ csat < 0 := by grind
    rw [if_neg h2]; constructor <;> grind
  · rw [if_neg h1]; unfold clipLo
    by_cases h2 : d < 0
    · rw [if_pos h2]; constructor <;> grind
    · rw [if_neg h2]; constructor <;> grind

/-- BOD never goes negative and never rises, for a decay fraction between 0 and 1. -/
theorem bod_range (bod dox k : Rat) (hb : 0 ≤ bod) (hd : 0 ≤ dox) (hk0 : 0 ≤ k) (hk1 : k ≤ 1) :
    0 ≤ bodNew bod dox k ∧ bodNew bod dox k ≤ bod := by
  have p1 : 0 ≤ bod * k := Rat.mul_nonneg hb hk0
  have p2 : 0 ≤ bod - bod * k := by
    have q := Rat.mul_nonneg hb (show 0 ≤ 1 - k by grind)
    have e : bod * (1 - k) = bod - bod * k := by grind
    rw [e] at q; exact q
  unfold bodNew closs
  generalize bod * k = x at *
  split <;> constructor <;> grind

/-- With no oxygen in the junction the BOD does not decay at all (LOOP254). -/
theorem bod_stops_without_oxygen (bod k : Rat) (hb : 0 ≤ bod) (hk0 : 0 ≤ k) :
    bodNew bod 0 k = bod := by
  have p1 : 0 ≤ bod * k := Rat.mul_nonneg hb hk0
  unfold bodNew closs
  generalize bod * k = x at *
  split <;> grind

/-! ## The day mean (SWQU 70, 116; LOOP273)

```
  323 SUMC(J,KC)=0.5*C(J,KC)                                            SWQU116
  320 SUMC(J,KC)=SUMC(J,KC)+C(J,KC)                                     LOOP273
  359 SUMC(J,KC)=(SUMC(J,KC)-0.5*C(J,KC))/NQCYC                         SWQU 70
```
-/
def trapSum (c0 : Rat) : List Rat → Rat
  | [] => 0
  | c :: cs => (c0 + c) / 2 + trapSum c cs

def lastOr (c0 : Rat) : List Rat → Rat
  | [] => c0
  | c :: cs => lastOr c cs

/-- Half the starting value, plus every cycle's value, minus half the last one, is the
trapezoid sum: the printed day mean is the trapezoid-rule average over the day. -/
theorem day_mean_trapezoid (c0 : Rat) (cs : List Rat) :
    c0 / 2 + sumRat cs - lastOr c0 cs / 2 = trapSum c0 cs := by
  induction cs generalizing c0 with
  | nil => show c0 / 2 + 0 - c0 / 2 = 0; grind
  | cons c cs ih =>
    have e := ih c
    show c0 / 2 + (c + sumRat cs) - lastOr c cs / 2 = (c0 + c) / 2 + trapSum c cs
    grind

/-! ## The restart tape (SWQU 143-147)

```
      DO 4465 I=1,NQCYC                                                 SWQU143
      REWIND N10                                                        SWQU144
      READ(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU145
      WRITE(N40)NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU146
 4465 CONTINUE                                                          SWQU147
```
The REWIND is inside the loop. -/
def restartCopy {α : Type} (tape : List α) : Nat → List α
  | 0 => []
  | n + 1 => tape.head?.toList ++ restartCopy tape n

/-- The restart tape holds the FIRST hydraulic record, NQCYC times. -/
theorem restart_tape_repeats_first {α : Type} (r : α) (rest : List α) (n : Nat) :
    restartCopy (r :: rest) n = List.replicate n r := by
  induction n with
  | zero => rfl
  | succ n ih =>
    show [r] ++ restartCopy (r :: rest) n = List.replicate (n + 1) r
    rw [ih]; rfl

/-- A day of three hourly records comes back as the first hour three times. -/
example : restartCopy [1, 2, 3] 3 = [1, 1, 1] := by decide

end Swmm1
