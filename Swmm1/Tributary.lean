/-!
# Stage 2. Where a subarea card lands: the tributary tables (RHYD112-131)

Compiled with Lean 4.24.0 (`lake build`, 12 December 2026). Statements also checked in `checks/` (see FINDINGS.md).

```
      IF(NGOTO.EQ.0) GO TO 260                                          RHYD112
      DO 240 J=1,NIN                                                    RHYD114
      IF(NWTOG(NGOTO,J).GT.0) GO TO 240                                 RHYD115
      NWTOG(NGOTO,J)=N                                                  RHYD116
      GO TO 340                                                         RHYD117
  240 CONTINUE                                                          RHYD118
  260 DO 280 J=1,NIN                                                    RHYD120
      IF(NWTOI(J).GT.0) GO TO 280                                       RHYD121
      NWTOI(J)=N                                                        RHYD122
      GO TO 340                                                         RHYD123
  280 CONTINUE                                                          RHYD124
  320 NSTOP=1                                                           RHYD127
      WRITE(6,1090) JK,N,NW                                             RHYD128
```

There is no statement between label 240 and label 260. A subarea aimed at a gutter whose `NIN`
slots are taken does not stop the run: control falls into the inlet loop and the subarea is wired
straight to the inlet. The message at RHYD128 prints only when the inlet row is full as well.
The gutter cards (RHYD171-188) have the same shape with `NGTOG` and `NGTOI`, so the same
theorems cover them. `NIN = 10` in the engine; the theorems hold for a row of any length.
The loops run `J=1,NIN` with `NIN ≥ 1`, so Fortran and C make the same trips (`trips_agree`).
-/
namespace Swmm1

/-- One table row scanned by `DO .. J=1,NIN`: the first slot holding 0 takes `n`.
`none` means the loop ran off the end, every slot taken. -/
def place (n : Nat) : List Nat → Option (List Nat)
  | [] => none
  | s :: rest =>
    if s > 0 then (place n rest).map (fun r => s :: r)   -- IF(TABLE(J).GT.0) GO TO 240
    else some (n :: rest)                                -- TABLE(J)=N ; GO TO 340

/-- Where the card ended up. -/
inductive Wired where
  | gutter   -- RHYD116
  | inlet    -- RHYD122
  | error    -- RHYD127-128, `NSTOP=1` and the message
  deriving DecidableEq, Repr

/-- RHYD112-131 for one subarea card: `ngoto` is `NGOTO`, `toG` is row `NWTOG(NGOTO, 1..NIN)`,
`toI` is `NWTOI(1..NIN)`. -/
def wire (ngoto n : Nat) (toG toI : List Nat) : Wired :=
  if ngoto ≠ 0 ∧ (place n toG).isSome = true then Wired.gutter   -- RHYD112-117
  else if (place n toI).isSome = true then Wired.inlet           -- 260: RHYD120-123
  else Wired.error                                               -- 320: RHYD127

/-- The two rows after the card. -/
def wireTables (ngoto n : Nat) (toG toI : List Nat) : List Nat × List Nat :=
  if ngoto ≠ 0 ∧ (place n toG).isSome = true then ((place n toG).getD toG, toI)
  else (toG, (place n toI).getD toI)

/-- A full row takes nothing. -/
theorem place_full (n : Nat) (row : List Nat) (h : ∀ s ∈ row, s > 0) : place n row = none := by
  induction row with
  | nil => rfl
  | cons s rest ih =>
    have hs : s > 0 := h s (by simp)
    have hr : place n rest = none := ih (fun x hx => h x (by simp [hx]))
    simp [place, hs, hr]

/-- A row with a free slot takes the card. -/
theorem place_free (n : Nat) (row : List Nat) (h : ∃ s ∈ row, s = 0) :
    (place n row).isSome = true := by
  induction row with
  | nil => simp at h
  | cons s rest ih =>
    by_cases hs : s > 0
    · have h' : ∃ x ∈ rest, x = 0 := by
        obtain ⟨x, hx, hx0⟩ := h
        simp at hx
        cases hx with
        | inl e => omega
        | inr m => exact ⟨x, m, hx0⟩
      have hr := ih h'
      simp [place, hs, hr]
    · simp [place, hs]

/-- **Fall-through.** Gutter row full, inlet row not full: the subarea is wired to the inlet and
no message prints, whatever `NGOTO` says. -/
theorem wire_fallthrough (ngoto n : Nat) (toG toI : List Nat)
    (hfull : ∀ s ∈ toG, s > 0) (hfree : ∃ s ∈ toI, s = 0) :
    wire ngoto n toG toI = Wired.inlet := by
  have h1 := place_full n toG hfull
  have h2 := place_free n toI hfree
  simp [wire, h1, h2]

/-- The message at RHYD128 needs both rows full. -/
theorem wire_error (ngoto n : Nat) (toG toI : List Nat)
    (hG : ∀ s ∈ toG, s > 0) (hI : ∀ s ∈ toI, s > 0) :
    wire ngoto n toG toI = Wired.error := by
  simp [wire, place_full n toG hG, place_full n toI hI]

/-- A free slot in the inlet row means no message, for any card. -/
theorem wire_no_error (ngoto n : Nat) (toG toI : List Nat) (hfree : ∃ s ∈ toI, s = 0) :
    wire ngoto n toG toI ≠ Wired.error := by
  have h2 := place_free n toI hfree
  unfold wire
  rw [if_pos h2]
  split
  · exact fun h => Wired.noConfusion h
  · exact fun h => Wired.noConfusion h

/-- The ordinary case: a named gutter with a free slot takes the subarea. -/
theorem wire_gutter (ngoto n : Nat) (toG toI : List Nat) (hg : ngoto ≠ 0)
    (hfree : ∃ s ∈ toG, s = 0) : wire ngoto n toG toI = Wired.gutter := by
  have h1 := place_free n toG hfree
  simp [wire, hg, h1]

/-- Feed subarea cards `n₁, n₂, ...`, all aimed at the same gutter, into the tables. -/
def feed : List Nat → List Nat → List Nat → List Wired
  | [], _, _ => []
  | n :: cards, toG, toI =>
    wire 1 n toG toI :: feed cards (wireTables 1 n toG toI).1 (wireTables 1 n toG toI).2

def code : Wired → Nat
  | Wired.gutter => 0
  | Wired.inlet => 1
  | Wired.error => 2

/-- `NIN = 10`: twenty-one subareas aimed at one gutter. Ten reach the gutter, the next ten are
wired to the inlet without a word, and the twenty-first prints the message. Measured on the
engine with 11, 20 and 21 cards (`checks/engine_checks.py`). -/
example : (feed (List.range' 1 21) (List.replicate 10 0) (List.replicate 10 0)).map code
    = List.replicate 10 0 ++ List.replicate 10 1 ++ [2] := by decide +kernel

end Swmm1
