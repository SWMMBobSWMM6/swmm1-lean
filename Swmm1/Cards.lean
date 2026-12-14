/-!
# Stage 32. The whole program: what a card field holds, and three things the whole run showed

Stage 32 built the whole 1971 program from the 67 C files on a runtime written for this repository and
ran the decks of the archive through it (checks/whole_check.py).  The runtime had to decide what a
numeric field of a card holds.  Two rules were in use for the blanks of such a field: skip them, or
count each as a zero.  The first part states what the two rules agree on.

The second and third parts are cards the whole run reached: the time-step test of TRCHEK, which no
single-routine stage could see fail, and the arithmetic that turns a treatment code into a label.
-/

namespace Swmm1

/-! ## A numeric field: columns that are blank or hold a digit

```
  102 FORMAT(20A4)                                                      MAIN 60
  400 FORMAT(I5,F10.1,F10.2,I5,F10.1,I5,F10.1)                          MAIN 16
```
A field is read left to right.  `readSkip` passes over a blank; `readZero` takes it for the digit 0. -/
inductive Col where
  | blank : Col
  | dig : Nat → Col

/-- Blanks skipped (the rule of the runtime the C translation was made for). -/
def readSkip : Nat → List Col → Nat
  | acc, [] => acc
  | acc, Col.blank :: cs => readSkip acc cs
  | acc, Col.dig d :: cs => readSkip (10 * acc + d) cs

/-- Blanks as zeros (the FORTRAN IV rule). -/
def readZero : Nat → List Col → Nat
  | acc, [] => acc
  | acc, Col.blank :: cs => readZero (10 * acc) cs
  | acc, Col.dig d :: cs => readZero (10 * acc + d) cs

/-- `t` blank columns. -/
def blanks : Nat → List Col
  | 0 => []
  | t + 1 => Col.blank :: blanks t

/-- Columns holding the digits `ds`. -/
def digits : List Nat → List Col
  | [] => []
  | d :: ds => Col.dig d :: digits ds

/-- Ten to the power `t`. -/
def p10 : Nat → Nat
  | 0 => 1
  | t + 1 => 10 * p10 t

theorem p10_pos (t : Nat) : 0 < p10 t := by
  induction t with
  | zero => decide
  | succ t ih => unfold p10; omega

/-- Blanks before the number change nothing under the skip rule. -/
theorem leading_blanks_skip (k : Nat) (acc : Nat) (cs : List Col) :
    readSkip acc (blanks k ++ cs) = readSkip acc cs := by
  induction k with
  | zero => simp [blanks]
  | succ k ih => simp [blanks, readSkip, ih]

/-- Blanks before the number change nothing under the zero rule either: zeros in front. -/
theorem leading_blanks_zero (k : Nat) (cs : List Col) :
    readZero 0 (blanks k ++ cs) = readZero 0 cs := by
  induction k with
  | zero => simp [blanks]
  | succ k ih => simp [blanks, readZero, ih]

/-- A run of digits reads the same under both rules. -/
theorem digits_same (ds : List Nat) : ∀ acc, readSkip acc (digits ds) = readZero acc (digits ds) := by
  induction ds with
  | nil => intro acc; rfl
  | cons d ds ih => intro acc; simp [digits, readSkip, readZero, ih]

/-- A number punched against the right edge of its field reads the same under both rules.  Every
numeric field of the ten decks is of this kind or all blank (check K6: 29,388 fields, none differ). -/
theorem right_justified_same (k : Nat) (ds : List Nat) :
    readSkip 0 (blanks k ++ digits ds) = readZero 0 (blanks k ++ digits ds) := by
  rw [leading_blanks_skip, leading_blanks_zero, digits_same]

theorem skip_only_blanks (t : Nat) (acc : Nat) : readSkip acc (blanks t) = acc := by
  induction t with
  | zero => rfl
  | succ t ih => simp [blanks, readSkip, ih]

theorem zero_only_blanks (t : Nat) : ∀ acc, readZero acc (blanks t) = acc * p10 t := by
  induction t with
  | zero => intro acc; simp [blanks, readZero, p10]
  | succ t ih =>
    intro acc
    simp only [blanks, readZero, p10]
    rw [ih, Nat.mul_assoc, Nat.mul_left_comm]

/-- An all-blank field is zero under both rules. -/
theorem all_blank_is_zero (w : Nat) : readSkip 0 (blanks w) = 0 ∧ readZero 0 (blanks w) = 0 := by
  constructor
  · exact skip_only_blanks w 0
  · rw [zero_only_blanks]; simp

/-- Blanks after the number change nothing under the skip rule. -/
theorem trailing_blanks_skip (t : Nat) (cs : List Col) :
    ∀ acc, readSkip acc (cs ++ blanks t) = readSkip acc cs := by
  induction cs with
  | nil => intro acc; simp [readSkip, skip_only_blanks]
  | cons c cs ih =>
    intro acc
    cases c with
    | blank => simp [readSkip, ih]
    | dig d => simp [readSkip, ih]

/-- Under the zero rule each blank after the number multiplies it by ten. -/
theorem trailing_blanks_zero (t : Nat) (cs : List Col) :
    ∀ acc, readZero acc (cs ++ blanks t) = readZero acc cs * p10 t := by
  induction cs with
  | nil => intro acc; simp [readZero, zero_only_blanks]
  | cons c cs ih =>
    intro acc
    cases c with
    | blank => simp [readZero, ih]
    | dig d => simp [readZero, ih]

/-- A number punched `t` columns short of the right edge: the zero rule reads ten to the `t` times
what the skip rule reads.  Check K7: 25 years one column to the left reads 250. -/
theorem short_of_the_edge (k t : Nat) (ds : List Nat) :
    readZero 0 (blanks k ++ digits ds ++ blanks t) = readSkip 0 (blanks k ++ digits ds ++ blanks t) * p10 t := by
  rw [trailing_blanks_zero, trailing_blanks_skip, right_justified_same]

/-- So the two rules part exactly when a number other than zero stops short of the right edge. -/
theorem rules_part (k t : Nat) (ds : List Nat) (hn : 0 < readSkip 0 (blanks k ++ digits ds)) (ht : 0 < t) :
    readSkip 0 (blanks k ++ digits ds ++ blanks t) < readZero 0 (blanks k ++ digits ds ++ blanks t) := by
  rw [short_of_the_edge, trailing_blanks_skip]
  cases t with
  | zero => omega
  | succ t =>
    have h := p10_pos t
    unfold p10
    generalize readSkip 0 (blanks k ++ digits ds) = n at *
    generalize p10 t = p at *
    have h1 : n * 1 ≤ n * p := Nat.mul_le_mul_left n h
    have h2 : n * (10 * p) = 10 * (n * p) := Nat.mul_left_comm n 10 p
    omega

/-! ## F fields

```
  400 FORMAT(I5,F10.1,F10.2,I5,F10.1,I5,F10.1)                          MAIN 16
  106 FORMAT(I5,F5.0,-6PF10.0,0P2F5.0,2F10.0,20X,-3P2F5.0)              INDATA
```
With no point punched the last `d` digits of an Fw.d field are the fraction; a punched point is taken
as punched.  A scale factor `kP` divides what is read by ten to the `k`: `-6P` multiplies by a million. -/
def r10 : Nat → Rat
  | 0 => 1
  | t + 1 => 10 * r10 t

/-- The digits `n` of an Fw.d field with no point punched. -/
def fNoPoint (n d : Nat) : Rat := (n : Rat) / r10 d

/-- A number read under the scale factor `-kP`. -/
def scaleMinus (k : Nat) (x : Rat) : Rat := x * r10 k

/-- `-6PF10.0` on the junction card of Receiving Water: the surface area is punched in millions of
square feet. -/
theorem scale_minus_six (x : Rat) : scaleMinus 6 x = 1000000 * x := by
  unfold scaleMinus
  have e : r10 6 = 1000000 := by decide +kernel
  rw [e]; grind

/-- `-3P2F5.0`, the two coordinates of the same card, in thousands of feet. -/
theorem scale_minus_three (x : Rat) : scaleMinus 3 x = 1000 * x := by
  unfold scaleMinus
  have e : r10 3 = 1000 := by decide +kernel
  rw [e]; grind

/-- F10.0 with no point punched takes the digits as a whole number. -/
theorem f_point_zero (n : Nat) : fNoPoint n 0 = (n : Rat) := by
  unfold fNoPoint r10
  rw [Rat.div_def]
  have e : (1 : Rat)⁻¹ = 1 := by decide +kernel
  rw [e]; grind

/-! ## TRCHEK: the time step it tests is not the time step (TRCH 2-17, 99-112)

```
      SUBROUTINE TRCHEK                                                 TRCH  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TRCH  2
      ...
     *  BDRM(7),BCRM(7),SCRM(7)                                         TRCH 16
      DIMENSION  NOCOMB(15), NOECON(10)                                 TRCH 17
        E = 0.0001                                                      TRCH 99
      IF (ABS(DT-0.5) .LT. E)  GO TO 8500                               TRCH100
      IF (ABS(DT-1.0) .LT. E)  GO TO 8500                               TRCH101
      IF (ABS(DT-2.0) .LT. E)  GO TO 8500                               TRCH102
      IF (ABS(DT-2.5) .LT. E)  GO TO 8500                               TRCH103
      IF (ABS(DT-5.0) .LT. E)  GO TO 8500                               TRCH104
      IF (ABS(DT-10.) .LT. E)  GO TO 8500                               TRCH105
      WRITE(6,650)  DT                                                  TRCH106
        NFLAG = 0                                                       TRCH111
 8500   HRFD  = 10.0/DT                                                 TRCH112
```
Ten Storage routines carry `COMMON /TBLK/DT,NDT,KDT`.  TRCHEK does not, so its DT is a variable of its
own that no card sets.  On the machine of the C translation that is 0. -/
def near (dt x : Rat) : Prop := (if dt - x < 0 then x - dt else dt - x) < 1 / 10000

instance (dt x : Rat) : Decidable (near dt x) := by unfold near; infer_instance

/-- The six tests of TRCH100-105. -/
def stepOk (dt : Rat) : Prop :=
  near dt (1 / 2) ∨ near dt 1 ∨ near dt 2 ∨ near dt (5 / 2) ∨ near dt 5 ∨ near dt 10

instance (dt : Rat) : Decidable (stepOk dt) := by unfold stepOk; infer_instance

/-- A time step of zero passes none of the six tests: with high-rate filters the plant is refused
(check K9, the Kingman deck: `DT =      0.00 MIN. IS AN UNACCEPTABLE VALUE`). -/
theorem unset_step_refused : ¬ stepOk 0 := by decide +kernel

/-- What the tests accept lies between 0.4999 and 10.0001 minutes, so a step that passes is never
zero and TRCH112 divides safely; a step that fails still goes on to TRCH112. -/
theorem accepted_step_range (dt : Rat) (h : stepOk dt) : 4999 / 10000 < dt ∧ dt < 100001 / 10000 := by
  unfold stepOk near at h
  rcases h with h | h | h | h | h | h <;> (split at h <;> constructor <;> grind)

/-- The six steps themselves pass. -/
theorem listed_steps_pass : stepOk (1 / 2) ∧ stepOk 1 ∧ stepOk 2 ∧ stepOk (5 / 2) ∧ stepOk 5 ∧ stepOk 10 := by
  decide +kernel

/-! ## From a treatment code to a label (TRTD 75-99, TRCO420-421)

```
        LR  = ITREAT(L) - L*10                                          TRTD 75
    1   J1    = LR + 2                                                  TRTD 79
    2   J2    = LR + 4                                                  TRTD 82
    3   J3    = LR + 6                                                  TRTD 85
    4   J4    = LR + 11                                                 TRTD 89
    5   J5    = LR + 14                                                 TRTD 92
    6   J6    = LR + 16                                                 TRTD 95
    7   J7    = LR + 18                                                 TRTD 98
        J = JM(L)                                                       TRCO420
 8200 WRITE(6,685)  (NAME(I,J), I=1,4), L, CAPCST(L), CLACST(L),        TRCO421
```
NAME holds 21 labels.  No card tests that the code is one of its level's. -/
def labelOff : Nat → Int
  | 1 => 2 | 2 => 4 | 3 => 6 | 4 => 11 | 5 => 14 | 6 => 16 | 7 => 18 | _ => 0

/-- The label number J of level `L` with code `c`. -/
def labelIx (L : Nat) (c : Int) : Int := c - 10 * (L : Int) + labelOff L

/-- The last code on the list of each level: 12, 22, 35, 43, 52, 62, 72. -/
def lastCode : Nat → Int
  | 1 => 12 | 2 => 22 | 3 => 35 | 4 => 43 | 5 => 52 | 6 => 62 | 7 => 72 | _ => 0

/-- A listed code takes a label inside the table of 21. -/
theorem listed_code_in_table (L : Nat) (c : Int) (hL : 1 ≤ L ∧ L ≤ 7)
    (hc : 10 * (L : Int) + 1 ≤ c ∧ c ≤ lastCode L) : 3 ≤ labelIx L c ∧ labelIx L c ≤ 20 := by
  have h : L = 1 ∨ L = 2 ∨ L = 3 ∨ L = 4 ∨ L = 5 ∨ L = 6 ∨ L = 7 := by omega
  rcases h with h | h | h | h | h | h | h <;> subst h <;> simp [labelIx, labelOff, lastCode] at * <;> omega

/-- One past the end of a level's list is the first label of the next level.  Check K12: 53 at level 5
prints NO OUTLET PUMPS, the label of code 61. -/
theorem one_past_is_next_level (L : Nat) (hL : 1 ≤ L ∧ L ≤ 6) :
    labelIx L (lastCode L + 1) = labelIx (L + 1) (10 * ((L : Int) + 1) + 1) := by
  have h : L = 1 ∨ L = 2 ∨ L = 3 ∨ L = 4 ∨ L = 5 ∨ L = 6 := by omega
  rcases h with h | h | h | h | h | h <;> subst h <;> decide

/-- A blank code is 0, and its label number is below 1: before the start of the table. -/
theorem blank_code_before_table (L : Nat) (hL : 1 ≤ L ∧ L ≤ 7) : labelIx L 0 < 1 := by
  have h : L = 1 ∨ L = 2 ∨ L = 3 ∨ L = 4 ∨ L = 5 ∨ L = 6 ∨ L = 7 := by omega
  rcases h with h | h | h | h | h | h | h <;> subst h <;> decide

/-- Two levels never share a label while both codes are listed. -/
theorem listed_levels_apart (L M : Nat) (c e : Int) (hL : 1 ≤ L) (hLM : L < M) (hM : M ≤ 7)
    (hc : 10 * (L : Int) + 1 ≤ c ∧ c ≤ lastCode L) (he : 10 * (M : Int) + 1 ≤ e ∧ e ≤ lastCode M) :
    labelIx L c < labelIx M e := by
  have h : L = 1 ∨ L = 2 ∨ L = 3 ∨ L = 4 ∨ L = 5 ∨ L = 6 := by omega
  have h' : M = 2 ∨ M = 3 ∨ M = 4 ∨ M = 5 ∨ M = 6 ∨ M = 7 := by omega
  rcases h with h | h | h | h | h | h <;> subst h <;>
    rcases h' with h' | h' | h' | h' | h' | h' <;> subst h' <;>
      simp [labelIx, labelOff, lastCode] at * <;> omega

/-! ## Worked examples -/

/-- `   25` and `  25 ` in a five-column field: 25 and 25 under the skip rule, 25 and 250 under the zero rule. -/
example : readSkip 0 (blanks 3 ++ digits [2, 5]) = 25 ∧ readZero 0 (blanks 3 ++ digits [2, 5]) = 25
    ∧ readSkip 0 (blanks 2 ++ digits [2, 5] ++ blanks 1) = 25 ∧ readZero 0 (blanks 2 ++ digits [2, 5] ++ blanks 1) = 250 := by decide

/-- A blank inside a number: `1 5` is 15 skipped and 105 as zeros. -/
example : readSkip 0 [Col.dig 1, Col.blank, Col.dig 5] = 15 ∧ readZero 0 [Col.dig 1, Col.blank, Col.dig 5] = 105 := by decide

/-- F10.2 holding the digits 1250 with no point is 12.5; F10.0 holding 1314 is 1314. -/
example : fNoPoint 1250 2 = 25 / 2 ∧ fNoPoint 1314 0 = 1314 := by decide +kernel

/-- The surface area 5.8 on the junction card is 5,800,000 square feet. -/
example : scaleMinus 6 (58 / 10) = 5800000 := by decide +kernel

/-- Half a minute and ten minutes pass; zero, three minutes and a quarter of a minute do not. -/
example : stepOk (1 / 2) ∧ stepOk 10 ∧ ¬ stepOk 0 ∧ ¬ stepOk 3 ∧ ¬ stepOk (1 / 4) := by decide +kernel

/-- Level 5: 51 and 52 are labels 15 and 16; 53 is label 17, the label of 61; a blank is label -36. -/
example : labelIx 5 51 = 15 ∧ labelIx 5 52 = 16 ∧ labelIx 5 53 = 17 ∧ labelIx 6 61 = 17 ∧ labelIx 5 0 = -36 := by decide

/-- Level 1 with code 19 takes label 11, SEDIMENTATION, the label of code 35 at level 3. -/
example : labelIx 1 19 = 11 ∧ labelIx 3 35 = 11 := by decide

end Swmm1
