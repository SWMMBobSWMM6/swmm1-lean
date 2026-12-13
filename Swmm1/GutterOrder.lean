/-!
# Stage 27. Runoff Block: the order in which the gutters are computed (HYDR 67-87)

```
      DO 2200 I=1,NING                                                  HYDR 67
      IF(NGTOI(I).EQ.0) GO TO 2220                                      HYDR 68
      NSPOT=NG+1-I                                                      HYDR 69
 2200 NGUT(NSPOT)=NGTOI(I)                                              HYDR 70
 2220 DO 2260 I=1,NG                                                    HYDR 72
      KSPOT=NG+1-I                                                      HYDR 73
      ISUB=NGUT(KSPOT)                                                  HYDR 74
      IF(ISUB.LE.0) GO TO 2260                                          HYDR 75
      DO 2240 J=1,NIN                                                   HYDR 76
      IF(NGTOG(ISUB,J).EQ.0) GO TO 2260                                 HYDR 77
      NSPOT=NSPOT-1                                                     HYDR 78
 2240 NGUT(NSPOT)=NGTOG(ISUB,J)                                         HYDR 79
 2260 CONTINUE                                                          HYDR 80
      NSPOT=0                                                           HYDR 82
      DO 2280 I=1,NG                                                    HYDR 83
      IF(NGUT(I).EQ.0) GO TO 2280                                       HYDR 84
      NSPOT=NSPOT+1                                                     HYDR 85
      NGUT(NSPOT)=NGUT(I)                                               HYDR 86
 2280 CONTINUE                                                          HYDR 87
```
The gutters that drain to the inlet go into the top of NGUT.  The second loop reads NGUT from
the top down and, for each gutter it reads, writes that gutter's upstream gutters below the last
entry written: a queue.  The third loop moves the entries to the front of the array.  GUTTER then
computes NGUT(1), NGUT(2), ..., NGUT(NOG), so the gutters are computed in the reverse of the
order in which the queue found them.

This file models the queue as a list (`gutBfs`), not the array.  `checks/gutter_order_check.py`
runs the array cards as written against it, and against the engine.
`up g` lists the gutters that drain into gutter `g` (row NGTOG(g, .)).
-/

namespace Swmm1

/-- HYDR 72-80: `fuel` passes of the DO 2260 loop over a queue.  The result lists the gutters in
the order found: those at the inlet first. -/
def gutBfs (up : Nat → List Nat) : Nat → List Nat → List Nat
  | 0, q => q
  | _ + 1, [] => []
  | f + 1, x :: q => x :: gutBfs up f (q ++ up x)

/-- Whatever is in the queue comes out in the list. -/
theorem gut_queue_kept (up : Nat → List Nat) (f : Nat) (q : List Nat) (y : Nat) (hy : y ∈ q) :
    y ∈ gutBfs up f q := by
  induction f generalizing q with
  | zero => exact hy
  | succ k ih =>
    cases q with
    | nil => cases hy
    | cons x q =>
      show y ∈ x :: gutBfs up k (q ++ up x)
      cases hy with
      | head => exact List.mem_cons_self
      | tail _ h => exact List.mem_cons_of_mem _ (ih (q ++ up x) (List.mem_append_left _ h))

/-- For each of the first `n` gutters of a list, its upstream gutters come later in the list. -/
def GutLater (up : Nat → List Nat) : Nat → List Nat → Prop
  | 0, _ => True
  | _ + 1, [] => True
  | n + 1, x :: rest => (∀ u, u ∈ up x → u ∈ rest) ∧ GutLater up n rest

/-- Every gutter the loop read has its upstream gutters later in the list found, so earlier in
the order of computation. -/
theorem gut_order_upstream_later (up : Nat → List Nat) (f : Nat) (q : List Nat) :
    GutLater up f (gutBfs up f q) := by
  induction f generalizing q with
  | zero => exact True.intro
  | succ k ih =>
    cases q with
    | nil => exact True.intro
    | cons x q =>
      show (∀ u, u ∈ up x → u ∈ gutBfs up k (q ++ up x)) ∧ GutLater up k (gutBfs up k (q ++ up x))
      exact ⟨fun u hu => gut_queue_kept up k _ u (List.mem_append_right _ hu), ih _⟩

theorem gut_later_closed (up : Nat → List Nat) (n : Nat) (l : List Nat) (h : GutLater up n l)
    (hl : l.length ≤ n) : ∀ x, x ∈ l → ∀ u, u ∈ up x → u ∈ l := by
  induction n generalizing l with
  | zero =>
    intro x hx
    cases l with
    | nil => cases hx
    | cons y r => simp at hl
  | succ k ih =>
    cases l with
    | nil => intro x hx; cases hx
    | cons y r =>
      have h' : (∀ u, u ∈ up y → u ∈ r) ∧ GutLater up k r := h
      intro x hx u hu
      cases hx with
      | head => exact List.mem_cons_of_mem _ (h'.1 u hu)
      | tail _ hx' =>
        have hr : r.length ≤ k := by simp at hl; omega
        exact List.mem_cons_of_mem _ (ih r h'.2 hr x hx' u hu)

/-- If the loop made at least as many passes as it found gutters (NG = 160 passes, at most 160
gutters), the list is closed: every gutter draining into a listed gutter is listed. -/
theorem gut_order_closed (up : Nat → List Nat) (f : Nat) (q : List Nat)
    (hl : (gutBfs up f q).length ≤ f) :
    ∀ x, x ∈ gutBfs up f q → ∀ u, u ∈ up x → u ∈ gutBfs up f q :=
  gut_later_closed up f _ (gut_order_upstream_later up f q) hl

/-- A set of gutters none of which is at the inlet, and which holds the gutter each of its
members drains to, is never listed.  Two gutters that drain to each other are such a set, with
everything that drains into them. -/
theorem gut_off_tree_never_ordered (up : Nat → List Nat) (S : Nat → Prop)
    (hclosed : ∀ d u, u ∈ up d → S u → S d) (f : Nat) (q : List Nat)
    (hq : ∀ x, x ∈ q → ¬ S x) : ∀ x, x ∈ gutBfs up f q → ¬ S x := by
  induction f generalizing q with
  | zero => exact hq
  | succ k ih =>
    cases q with
    | nil => intro x hx; cases hx
    | cons y q =>
      intro x hx
      have hx' : x ∈ y :: gutBfs up k (q ++ up y) := hx
      cases hx' with
      | head => exact hq y List.mem_cons_self
      | tail _ h =>
        refine ih (q ++ up y) ?_ x h
        intro z hz
        rcases List.mem_append.mp hz with a | a
        · exact hq z (List.mem_cons_of_mem _ a)
        · exact fun hs => hq y List.mem_cons_self (hclosed y z a hs)

/-! ## The shift (HYDR 82-87) and what GUTTER reads

The shift copies the non-zero entries to the front, lowest index first.  It never writes above
the entry it is reading, and it clears nothing. -/

/-- NGUT after HYDR 82-87. -/
def gutShift (l : List Nat) : List Nat :=
  l.filter (fun x => x != 0) ++ l.drop (l.filter (fun x => x != 0)).length

theorem shift_length (l : List Nat) : (gutShift l).length = l.length := by
  unfold gutShift
  have h := List.length_filter_le (fun x => x != 0) l
  simp only [List.length_append, List.length_drop]
  omega

theorem filter_zeros (z : Nat) : (List.replicate z 0).filter (fun x => x != 0) = [] := by
  induction z with
  | zero => rfl
  | succ k ih =>
    show (0 :: List.replicate k 0).filter (fun x => x != 0) = []
    simp only [List.filter_cons]
    exact ih

/-- With `z` empty entries below an order of `m` gutters, the shift leaves the order in entries
1 to m and the array as it was above them. -/
theorem shift_order_then_old (z : Nat) (body : List Nat) (hb : ∀ x, x ∈ body → x ≠ 0) :
    gutShift (List.replicate z 0 ++ body)
      = body ++ (List.replicate z 0 ++ body).drop body.length := by
  unfold gutShift
  have fb : body.filter (fun x => x != 0) = body := by
    apply List.filter_eq_self.mpr
    intro a ha
    have := hb a ha
    simp [this]
  rw [List.filter_append, filter_zeros, fb]
  rfl

/-! ## Examples -/

/-- Gutter 1 at the inlet, 2 and 3 into 1, 4 into 2: found 1, 2, 3, 4, so computed 4, 3, 2, 1. -/
example : (gutBfs (fun g => if g = 1 then [2, 3] else if g = 2 then [4] else []) 160 [1]).reverse
    = [4, 3, 2, 1] := by decide

/-- Gutter 1 at the inlet; 5 and 6 drain to each other, 7 into 5.  Only gutter 1 is found. -/
example : gutBfs (fun g => if g = 5 then [6, 7] else if g = 6 then [5] else []) 160 [1] = [1] := by
  decide

/-- Six entries, two gutters ordered: entries 3 and 4 are zero.  With NOG = 4, GUTTER takes
gutter number 0 twice. -/
example : gutShift [0, 0, 0, 0, 2, 1] = [2, 1, 0, 0, 2, 1] := by decide

/-- Five entries, three gutters ordered: entries 4 and 5 still hold 2 and 1.  With NOG = 5,
GUTTER computes gutters 2 and 1 a second time. -/
example : gutShift [0, 0, 3, 2, 1] = [3, 2, 1, 2, 1] := by decide

end Swmm1
