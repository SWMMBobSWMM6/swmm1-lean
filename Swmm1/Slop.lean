/-!
# Stage 25. Transport Block: the order of computation (SLOP), and the Executive Block's tapes

```
      DO 30 N=1,NE                                                      SLOP 51
      I = 1                                                             SLOP 52
   17 IF(IR(I)) 20,20,18                                                SLOP 53
   18 I = I+1                                                           SLOP 54
      IF (I-NE) 17,17,30                                                SLOP 55
   20 DO 25 J=1,3                                                       SLOP 56
      IF (NUE(I,J)) 25,25,22                                            SLOP 57
   22 L = INUE(I,J)                                                     SLOP 58
      IF (IR(L)) 18,18,25                                               SLOP 59
   25 CONTINUE                                                          SLOP 60
      IR(I) = 1                                                         SLOP 61
      JR(N) = I                                                         SLOP 62
   30 CONTINUE                                                          SLOP 63
```
Each of the NE passes takes the first element not yet sequenced whose upstream elements all
are, and writes it to JR(N).  A pass that finds none leaves JR(N) at the zero SLOP 36 gave it.

`up i` lists the upstream elements of element `i` (the non-zero NUE(I,J), as internal
numbers).  `cands` is 1, 2, ..., NE in the order SLOP scans.  `done` is the elements sequenced
so far, newest first.
-/

namespace Swmm1

/-- SLOP 53-60 for one element: not yet sequenced, and every upstream element is. -/
def slopElig (up : Nat → List Nat) (done : List Nat) (i : Nat) : Bool :=
  !done.contains i && (up i).all (fun u => done.contains u)

/-- SLOP 52-62: one pass of the DO 30 loop. -/
def slopPass (up : Nat → List Nat) (cands done : List Nat) : List Nat :=
  match cands.find? (slopElig up done) with
  | some i => i :: done
  | none => done

/-- `n` passes. -/
def slopRun (up : Nat → List Nat) (cands : List Nat) : Nat → List Nat → List Nat
  | 0, d => d
  | n + 1, d => slopRun up cands n (slopPass up cands d)

/-- A list, newest first, in which every element comes after all its upstream elements and
none comes twice. -/
def SlopGood (up : Nat → List Nat) : List Nat → Prop
  | [] => True
  | i :: older => (∀ u, u ∈ up i → u ∈ older) ∧ i ∉ older ∧ SlopGood up older

theorem slop_elig_spec (up : Nat → List Nat) (done : List Nat) (i : Nat)
    (h : slopElig up done i = true) : i ∉ done ∧ ∀ u, u ∈ up i → u ∈ done := by
  unfold slopElig at h
  simp at h
  exact h

/-- A pass keeps the list good: what it appends was not there and has all its upstream
elements there. -/
theorem slop_pass_good (up : Nat → List Nat) (cands done : List Nat) (h : SlopGood up done) :
    SlopGood up (slopPass up cands done) := by
  unfold slopPass
  split
  · rename_i i hf
    have e := slop_elig_spec up done i (List.find?_some hf)
    exact ⟨e.2, e.1, h⟩
  · exact h

/-- The order SLOP hands to TRANS is good: in JR every element follows all of its upstream
elements, and no element appears twice. -/
theorem slop_order_good (up : Nat → List Nat) (cands : List Nat) (n : Nat) (done : List Nat)
    (h : SlopGood up done) : SlopGood up (slopRun up cands n done) := by
  induction n generalizing done with
  | zero => exact h
  | succ k ih => exact ih (slopPass up cands done) (slop_pass_good up cands done h)

/-- In a good list, an element that is present has all its upstream elements present. -/
theorem slop_upstream_present (up : Nat → List Nat) (l : List Nat) (h : SlopGood up l) (i : Nat)
    (hi : i ∈ l) : ∀ u, u ∈ up i → u ∈ l := by
  induction l with
  | nil => cases hi
  | cons x xs ih =>
    intro u hu
    cases hi with
    | head => exact List.mem_cons_of_mem _ (h.1 u hu)
    | tail _ hx => exact List.mem_cons_of_mem _ (ih h.2.2 hx u hu)

/-- A pass only ever adds elements of the scan list. -/
theorem slop_pass_subset (up : Nat → List Nat) (cands done : List Nat) (x : Nat)
    (hx : x ∈ slopPass up cands done) : x ∈ done ∨ x ∈ cands := by
  unfold slopPass at hx
  split at hx
  · rename_i i hf
    cases hx with
    | head => exact Or.inr (List.mem_of_find?_eq_some hf)
    | tail _ h => exact Or.inl h
  · exact Or.inl hx

theorem slop_run_subset (up : Nat → List Nat) (cands : List Nat) (n : Nat) (done : List Nat)
    (x : Nat) (hx : x ∈ slopRun up cands n done) : x ∈ done ∨ x ∈ cands := by
  induction n generalizing done with
  | zero => exact Or.inl hx
  | succ k ih =>
    rcases ih (slopPass up cands done) hx with a | b
    · exact slop_pass_subset up cands done x a
    · exact Or.inr b

/-- An element with an upstream number that is not an element of the network is never
sequenced, however many passes are made.  (On the cards that upstream number has NIN = 0.) -/
theorem slop_missing_upstream_never (up : Nat → List Nat) (cands : List Nat) (n i u : Nat)
    (hu : u ∈ up i) (hmiss : u ∉ cands) : i ∉ slopRun up cands n [] := by
  intro hi
  have g := slop_order_good up cands n [] True.intro
  have p := slop_upstream_present up _ g i hi u hu
  rcases slop_run_subset up cands n [] u p with a | b
  · cases a
  · exact hmiss b

/-- Nor is anything downstream of an element that is never sequenced. -/
theorem slop_unsequenced_blocks_downstream (up : Nat → List Nat) (cands : List Nat) (n i u : Nat)
    (hu : u ∈ up i) (hnot : u ∉ slopRun up cands n []) : i ∉ slopRun up cands n [] := by
  intro hi
  exact hnot (slop_upstream_present up _ (slop_order_good up cands n [] True.intro) i hi u hu)

/-- A pass that finds nothing changes nothing, so every later pass finds nothing too: the
unfilled entries of JR are all at its end. -/
theorem slop_stuck_stays (up : Nat → List Nat) (cands done : List Nat)
    (h : slopPass up cands done = done) (n : Nat) : slopRun up cands n done = done := by
  induction n with
  | zero => rfl
  | succ k ih =>
    show slopRun up cands k (slopPass up cands done) = done
    rw [h]; exact ih

/-- Progress.  If the upstream relation has no loops (some rank falls on every step upstream)
and upstream elements are elements of the network, then as long as one element is unsequenced
a pass finds one to sequence. -/
theorem slop_progress (up : Nat → List Nat) (cands done : List Nat) (rank : Nat → Nat)
    (hr : ∀ i, i ∈ cands → ∀ u, u ∈ up i → u ∈ cands ∧ rank u < rank i)
    (i : Nat) (hi : i ∈ cands) (hn : i ∉ done) :
    ∃ j, cands.find? (slopElig up done) = some j := by
  have key : ∀ r i, rank i ≤ r → i ∈ cands → i ∉ done → ∃ j, j ∈ cands ∧ slopElig up done j = true := by
    intro r
    induction r with
    | zero =>
      intro i hr0 hi hn
      refine ⟨i, hi, ?_⟩
      unfold slopElig
      simp
      refine ⟨hn, ?_⟩
      intro u hu
      have := (hr i hi u hu).2
      omega
    | succ k ih =>
      intro i hrk hi hn
      by_cases hall : ∀ u, u ∈ up i → u ∈ done
      · refine ⟨i, hi, ?_⟩
        unfold slopElig
        simp
        exact ⟨hn, hall⟩
      · have ⟨u, hu⟩ : ∃ u, u ∈ up i ∧ u ∉ done := by
          false_or_by_contra
          rename_i hc
          apply hall
          intro u hu
          false_or_by_contra
          rename_i hd
          exact hc ⟨u, hu, hd⟩
        have hh := hr i hi u hu.1
        exact ih u (by omega) hh.1 hu.2
  have ⟨j, hj, hej⟩ := key (rank i) i (Nat.le_refl _) hi hn
  cases hf : cands.find? (slopElig up done) with
  | some j' => exact ⟨j', rfl⟩
  | none =>
    have := List.find?_eq_none.mp hf j hj
    simp [hej] at this

/-- How many elements of the scan list are still unsequenced. -/
def slopLeft (cands done : List Nat) : Nat := (cands.filter (fun c => !done.contains c)).length

theorem slop_left_le (c done : List Nat) (i : Nat) : slopLeft c (i :: done) ≤ slopLeft c done := by
  unfold slopLeft
  induction c with
  | nil => simp
  | cons x xs ih =>
    simp only [List.filter_cons]
    by_cases h1 : x ∈ done
    · have a : (!(i :: done).contains x) = false := by simp [h1]
      have b : (!done.contains x) = false := by simp [h1]
      simp only [a, b]
      exact ih
    · have b : (!done.contains x) = true := by simp [h1]
      by_cases h2 : x = i
      · have a : (!(i :: done).contains x) = false := by simp [h2]
        simp only [a, b, Bool.false_eq_true, if_false, if_true, List.length_cons]
        have := ih
        omega
      · have a : (!(i :: done).contains x) = true := by simp [h1, h2]
        simp only [a, b, if_true, List.length_cons]
        have := ih
        omega

theorem slop_left_lt (c done : List Nat) (i : Nat) (hi : i ∈ c) (hn : i ∉ done) :
    slopLeft c (i :: done) < slopLeft c done := by
  induction c with
  | nil => cases hi
  | cons x xs ih =>
    have le := slop_left_le xs done i
    unfold slopLeft at *
    simp only [List.filter_cons]
    by_cases hx : x = i
    · have a : (!(i :: done).contains x) = false := by simp [hx]
      have b : (!done.contains x) = true := by simp [hx, hn]
      simp only [a, b, Bool.false_eq_true, if_false, if_true, List.length_cons]
      omega
    · have hi' : i ∈ xs := by
        cases hi with
        | head => exact absurd rfl hx
        | tail _ h => exact h
      have hrec := ih hi'
      by_cases h1 : x ∈ done
      · have a : (!(i :: done).contains x) = false := by simp [h1]
        have b : (!done.contains x) = false := by simp [h1]
        simp only [a, b, Bool.false_eq_true, if_false]
        exact hrec
      · have a : (!(i :: done).contains x) = true := by simp [h1, hx]
        have b : (!done.contains x) = true := by simp [h1]
        simp only [a, b, if_true, List.length_cons]
        omega

/-- Under the conditions of `slop_progress`, a pass leaves one element fewer unsequenced,
until none is left. -/
theorem slop_pass_left (up : Nat → List Nat) (cands done : List Nat) (rank : Nat → Nat)
    (hr : ∀ i, i ∈ cands → ∀ u, u ∈ up i → u ∈ cands ∧ rank u < rank i) :
    slopLeft cands (slopPass up cands done) + 1 ≤ slopLeft cands done ∨ slopLeft cands done = 0 := by
  by_cases h0 : slopLeft cands done = 0
  · exact Or.inr h0
  · left
    have hex : ∃ i, i ∈ cands ∧ i ∉ done := by
      unfold slopLeft at h0
      cases hf : cands.filter (fun c => !done.contains c) with
      | nil => rw [hf] at h0; simp at h0
      | cons y ys =>
        have hy : y ∈ cands.filter (fun c => !done.contains c) := by rw [hf]; simp
        have := List.mem_filter.mp hy
        refine ⟨y, this.1, ?_⟩
        simpa using this.2
    have ⟨i, hi, hn⟩ := hex
    have ⟨j, hj⟩ := slop_progress up cands done rank hr i hi hn
    have e := slop_elig_spec up done j (List.find?_some hj)
    have hjc := List.mem_of_find?_eq_some hj
    have lt := slop_left_lt cands done j hjc e.1
    unfold slopPass
    rw [hj]
    show slopLeft cands (j :: done) + 1 ≤ slopLeft cands done
    omega

theorem slop_run_left (up : Nat → List Nat) (cands : List Nat) (rank : Nat → Nat)
    (hr : ∀ i, i ∈ cands → ∀ u, u ∈ up i → u ∈ cands ∧ rank u < rank i) (n : Nat) (done : List Nat) :
    slopLeft cands (slopRun up cands n done) + n ≤ slopLeft cands done
      ∨ slopLeft cands (slopRun up cands n done) = 0 := by
  induction n generalizing done with
  | zero => left; show slopLeft cands done + 0 ≤ slopLeft cands done; omega
  | succ k ih =>
    show slopLeft cands (slopRun up cands k (slopPass up cands done)) + (k + 1) ≤ slopLeft cands done
      ∨ slopLeft cands (slopRun up cands k (slopPass up cands done)) = 0
    rcases ih (slopPass up cands done) with a | b
    · rcases slop_pass_left up cands done rank hr with c | d
      · left; omega
      · have z := slop_left_le cands done
        have : slopLeft cands (slopPass up cands done) = 0 := by
          unfold slopPass
          split
          · rename_i i _
            have := slop_left_le cands done i
            omega
          · exact d
        right; omega
    · exact Or.inr b

/-- Completeness.  For a network without loops whose upstream numbers are all elements, NE
passes sequence every element: JR has no zero. -/
theorem slop_complete (up : Nat → List Nat) (cands : List Nat) (rank : Nat → Nat)
    (hr : ∀ i, i ∈ cands → ∀ u, u ∈ up i → u ∈ cands ∧ rank u < rank i) (i : Nat) (hi : i ∈ cands) :
    i ∈ slopRun up cands cands.length [] := by
  have h := slop_run_left up cands rank hr cands.length []
  have hle : slopLeft cands [] ≤ cands.length := by
    unfold slopLeft
    exact List.length_filter_le _ _
  have h0 : slopLeft cands (slopRun up cands cands.length []) = 0 := by
    rcases h with a | b
    · omega
    · exact b
  false_or_by_contra
  rename_i hn
  have hm : i ∈ cands.filter (fun c => !(slopRun up cands cands.length []).contains c) := by
    apply List.mem_filter.mpr
    refine ⟨hi, ?_⟩
    simpa using hn
  unfold slopLeft at h0
  have := List.length_pos_of_mem hm
  omega

/-! ## Examples -/

/-- A line 1 → 2 → 3 entered backwards (3 has upstream 2, 2 has upstream 1): three passes
give JR = 1, 2, 3 (newest first here). -/
example : slopRun (fun i => if i = 3 then [2] else if i = 2 then [1] else []) [1, 2, 3] 3 []
    = [3, 2, 1] := by decide

/-- A loop: 2 is upstream of 3 and 3 is upstream of 2.  Element 1 is sequenced and the other
two never are: JR = 1, 0, 0, with no message. -/
example : slopRun (fun i => if i = 3 then [2] else if i = 2 then [3] else []) [1, 2, 3] 3 []
    = [1] := by decide

/-- A mistyped upstream number: element 2 names 7, which is no element.  2 is never sequenced,
and neither is 3 below it. -/
example : slopRun (fun i => if i = 3 then [2] else if i = 2 then [7] else []) [1, 2, 3] 3 []
    = [1] := by decide

/-! ## The Executive Block: which tape pair a block uses

```
      INCNT=INCNT+1                                                     RUNO  6
      IOUTCT=IOUTCT+1                                                   RUNO  7
      INCNT=INCNT+1                                                     TRAN244
      IOUTCT=IOUTCT+1                                                   TRAN245
      INCNT=INCNT+1                                                     RECE  8
      IOUTCT = IOUTCT + 1                                               SWFL 89
        NSTIN = 10                                                      STOR 36
        NSTOUT = 11                                                     STOR 37
      READ(5,100) NTAPE,NPCV,NQP,NPLOT                                  GRAP 19
```
Runoff, Transport and Receiving Water each step both counters and use JIN(INCNT),
JOUT(IOUTCT).  Storage reads unit 10 and writes unit 11 whatever the tape card says, and steps
nothing.  GRAPH called from the Executive Block reads its unit from its own card. -/

inductive ExecBlock where
  | runoff | transport | receiving | storage | graph
  deriving DecidableEq

/-- How far a block moves the two counters. -/
def ExecBlock.step : ExecBlock → Nat
  | .runoff => 1
  | .transport => 1
  | .receiving => 1
  | .storage => 0
  | .graph => 0

/-- INCNT (and IOUTCT) after a run of blocks. -/
def tapeCount : List ExecBlock → Nat
  | [] => 0
  | b :: bs => b.step + tapeCount bs

theorem tape_count_append (a b : List ExecBlock) : tapeCount (a ++ b) = tapeCount a + tapeCount b := by
  induction a with
  | nil => simp [tapeCount]
  | cons x xs ih => simp [tapeCount, ih]; omega

/-- Putting Storage into a run does not move the pair any other block uses. -/
theorem storage_does_not_count (pre post : List ExecBlock) :
    tapeCount (pre ++ [ExecBlock.storage] ++ post) = tapeCount (pre ++ post) := by
  rw [tape_count_append, tape_count_append, tape_count_append]
  simp [tapeCount, ExecBlock.step]

/-- Runoff, Transport, Storage, Receiving: Receiving Water uses the third pair. -/
example : tapeCount [ExecBlock.runoff, ExecBlock.transport, ExecBlock.storage, ExecBlock.receiving] = 3 := by
  decide

end Swmm1
