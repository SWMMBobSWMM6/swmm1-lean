import Swmm1.Transport
import Swmm1.ShapeData

/-!
# Stage 22. Transport Block: conduits with a tabulated flow-area curve (ROUT138-184)

Cards: ROUT138-184 (the solve), FIND 28-44 (area from flow), ROUT 60-81 with DEPT 42-44 (the
water-surface slope and the depth table), TRAN208 (IOLD), DATA 59-62 and 77-292 (the tables).

`KLASS(NT) = 2` sends a conduit here.  DATA 60 sets it for type 1, the circular pipe, and for
types 3 to 9 and 13 to 15.  NEWTON (stage 10) serves only types 2, 10, 11 and 12.
-/

namespace Swmm1

/-! ## The crossing with one line segment of the curve

```
  120 SLUPE=(QNORM(NT,I+1)-QNORM(NT,I))/DALPHA                          ROUT155
      IF(SLUPE+C1(M).EQ.0.0) GO TO 130                                  ROUT156
      ALPHA=(-QNORM(NT,I)-C2+SLUPE*ANORM(NT,I))/(SLUPE+C1(M))           ROUT159
      IF (ALPHA.GT.1.0.OR.ALPHA.LT.0) GO TO 125                         ROUT161
      L=  (ALPHA/DALPHA) + 1.0                                          ROUT162
      PS = QNORM(NT,L)+(ALPHA-ANORM(NT,L))/DALPHA *(QNORM(NT,L+1)       ROUT163
     1-QNORM(NT,L))                                                     ROUT164
      IF(ABS(PS+C1(M)*ALPHA+C2).LE.EPSIL) GO TO 150                     ROUT165
  150 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT182
      Q(M,2,2) = PS*QFULL(M)                                            ROUT183
```
`q0`, `q1` are the table flows at the two ends of segment I, `a0` its lower ALPHA, `da` the
table spacing. -/

/-- ROUT155. -/
def segSlope (q0 q1 da : Rat) : Rat := (q1 - q0) / da

/-- ROUT159. -/
def tabAlpha (q0 a0 s c1 c2 : Rat) : Rat := (-q0 - c2 + s * a0) / (s + c1)

/-- ROUT163-164: the table read at `alpha` on the segment that starts at `(aL, qL)`. -/
def tabPs (qL q1L aL da alpha : Rat) : Rat := qL + (alpha - aL) / da * (q1L - qL)

/-- The ALPHA of ROUT159 lies on the segment's line and on the line -C1*ALPHA - C2. -/
theorem tab_cross_on_line (q0 a0 s c1 c2 : Rat) (hs : s + c1 ≠ 0) :
    (q0 + s * (tabAlpha q0 a0 s c1 c2 - a0)) + c1 * tabAlpha q0 a0 s c1 c2 + c2 = 0 := by
  unfold tabAlpha
  rw [Rat.div_def]
  have e : (-q0 - c2 + s * a0) * (s + c1)⁻¹ * (s + c1) = -q0 - c2 + s * a0 := by grind
  grind

/-- When that ALPHA falls inside segment I itself, the PS of ROUT163 leaves no residual: the
test at ROUT165 passes with zero to spare. -/
theorem tab_same_segment_exact (q0 q1 a0 da c1 c2 : Rat)
    (hs : segSlope q0 q1 da + c1 ≠ 0) :
    tabPs q0 q1 a0 da (tabAlpha q0 a0 (segSlope q0 q1 da) c1 c2)
      + c1 * tabAlpha q0 a0 (segSlope q0 q1 da) c1 c2 + c2 = 0 := by
  have h := tab_cross_on_line q0 a0 (segSlope q0 q1 da) c1 c2 hs
  generalize tabAlpha q0 a0 (segSlope q0 q1 da) c1 c2 = al at *
  have e : tabPs q0 q1 a0 da al = q0 + segSlope q0 q1 da * (al - a0) := by
    unfold tabPs segSlope
    grind
  rw [e]; exact h

/-- So the four-point continuity equation of stage 10 holds exactly for what ROUT182-183
store. -/
theorem tab_box_exact (wd wt dxdt afull qfull a1n q1n q0 q1 a0 da : Rat) (o : Lvl)
    (hq : qfull ≠ 0) (hw : wd ≠ 0)
    (hs : segSlope q0 q1 da + routC1 wd wt dxdt afull qfull ≠ 0) :
    box wd wt dxdt o (routCommit afull qfull a1n q1n
        (tabAlpha q0 a0 (segSlope q0 q1 da) (routC1 wd wt dxdt afull qfull) (routC2 wd wt dxdt qfull o a1n q1n))
        (tabPs q0 q1 a0 da
          (tabAlpha q0 a0 (segSlope q0 q1 da) (routC1 wd wt dxdt afull qfull) (routC2 wd wt dxdt qfull o a1n q1n))))
      = 0 :=
  rout_box_exact wd wt dxdt afull qfull a1n q1n _ _ o hq hw
    (tab_same_segment_exact q0 q1 a0 da _ _ hs)

/-- An answer accepted from a neighbouring segment is within EPSIL of the line, and the
continuity equation is then off by at most QFULL*WD*EPSIL. -/
theorem tab_box_within_epsil (wd wt dxdt afull qfull a1n q1n alpha ps eps : Rat) (o : Lvl)
    (hq : 0 < qfull) (hw : 0 < wd)
    (hlo : -eps ≤ ps + routC1 wd wt dxdt afull qfull * alpha + routC2 wd wt dxdt qfull o a1n q1n)
    (hhi : ps + routC1 wd wt dxdt afull qfull * alpha + routC2 wd wt dxdt qfull o a1n q1n ≤ eps) :
    -(qfull * wd * eps) ≤ box wd wt dxdt o (routCommit afull qfull a1n q1n alpha ps)
      ∧ box wd wt dxdt o (routCommit afull qfull a1n q1n alpha ps) ≤ qfull * wd * eps := by
  rw [rout_box_residual wd wt dxdt afull qfull a1n q1n alpha ps o (by grind) (by grind)]
  generalize ps + routC1 wd wt dxdt afull qfull * alpha + routC2 wd wt dxdt qfull o a1n q1n = r at *
  have k : 0 < qfull * wd := Rat.mul_pos hq hw
  generalize qfull * wd = c at *
  have p1 := Rat.mul_nonneg (Rat.le_of_lt k) (by grind : 0 ≤ r + eps)
  have p2 := Rat.mul_nonneg (Rat.le_of_lt k) (by grind : 0 ≤ eps - r)
  constructor <;> grind

/-! ## The parallel case (ROUT156, 177-181)

```
  130 IF(ABS(C2+QNORM(NT,I)-SLUPE*ANORM(NT,I)).GT.EPSIL) GO TO 125      ROUT177
      ALPHA = ANORM(NT,I)+DALPHA/2.0                                    ROUT178
```
-/

/-- A segment that lies along the line has every point as a solution; the cards take its
middle, and the middle satisfies the equation. -/
theorem tab_parallel_midpoint (q0 q1 a0 da c1 c2 : Rat)
    (hpar : segSlope q0 q1 da + c1 = 0) (hcol : c2 + q0 - segSlope q0 q1 da * a0 = 0) :
    tabPs q0 q1 a0 da (a0 + da / 2) + c1 * (a0 + da / 2) + c2 = 0 := by
  have e : tabPs q0 q1 a0 da (a0 + da / 2) = q0 + segSlope q0 q1 da * (da / 2) := by
    unfold tabPs segSlope
    grind
  rw [e]
  generalize segSlope q0 q1 da = s at *
  have hc : c1 = -s := by grind
  rw [hc]
  grind

/-! ## The order in which segments are tried (ROUT147-150, 167-174; TRAN208)

```
      IOLD(K)=1                                                         TRAN208
  115 ISIGN = 1                                                         ROUT147
      IF (A(M,1,2).LT.A(M,1,1)) ISIGN = -1                              ROUT148
      I =IOLD(M)                                                        ROUT150
  125 I = I+ISIGN                                                       ROUT167
  126 IF (I.GT.0.AND.I.LT.MMM) GO TO 120                                ROUT168
      GO TO  (127,50),ICHK                                              ROUT169
  127 ISIGN = -ISIGN                                                    ROUT171
      I = IOLD(M)+ISIGN                                                 ROUT172
```
TRAN208 is the only card in the program that assigns IOLD. -/

/-- One pass: from `i` in steps of `step` while 0 < I < MMM. -/
def tabPass (step mmm : Int) : Nat → Int → List Int
  | 0, _ => []
  | f + 1, i => if 0 < i ∧ i < mmm then i :: tabPass step mmm f (i + step) else []

/-- The segments tried, in order, if none is accepted: one pass from IOLD in the direction
ISIGN, then one from IOLD - ISIGN the other way. -/
def tabVisit (iold isign mmm : Int) (fuel : Nat) : List Int :=
  tabPass isign mmm fuel iold ++ tabPass (-isign) mmm fuel (iold - isign)

/-- 1, 2, ..., MMM-1. -/
def upFromOne (mmm : Nat) : List Int := (List.range (mmm - 1)).map (fun (k : Nat) => (k : Int) + 1)

/-- With IOLD = 1 and a rising upstream area the search runs upward from segment 1, for every
table size the program allows. -/
theorem search_order_rising : ∀ m : Fin 52, tabVisit 1 1 m.val 60 = upFromOne m.val := by
  decide +kernel

/-- With IOLD = 1 and a falling upstream area it tries segment 1, turns round at once, and
runs upward from segment 2: the same order.  ISIGN changes nothing. -/
theorem search_order_falling : ∀ m : Fin 52, tabVisit 1 (-1) m.val 60 = upFromOne m.val := by
  decide +kernel

/-- Had IOLD held the segment of the last answer, say 30, a falling area would start there
and go down. -/
example : (tabVisit 30 (-1) 51 60).take 4 = [30, 29, 28, 27] := by decide +kernel

/-! ## Two crossings on the printed circular table

The flow table of every tabulated shape rises to a maximum near ALPHA = 0.96 and falls to 1 at
ALPHA = 1.  A line of gentle slope can cross it twice. -/

/-- 1-based positions I at which a table falls from entry I to entry I+1. -/
def fallsAux : List Rat → Nat → List Nat
  | a :: b :: t, i => if b < a then i :: fallsAux (b :: t) (i + 1) else fallsAux (b :: t) (i + 1)
  | _, _ => []

def falls (l : List Rat) : List Nat := fallsAux l 1

/-- The eight printed flow tables fall only in their last one or two segments. -/
theorem flow_tables_fall_only_near_full :
    falls circQ = [49, 50] ∧ falls eggQ = [49, 50] ∧ falls horseshoeQ = [49, 50]
      ∧ falls gothicQ = [49, 50] ∧ falls catenaryQ = [50] ∧ falls semiEllQ = [50]
      ∧ falls basketQ = [49, 50] ∧ falls semiCircQ = [49, 50] := by
  decide +kernel

/-- The crossing of ROUT159 with segment `i` (1-based) of the circular table. -/
def circCross (i : Nat) (c1 c2 : Rat) : Rat :=
  tabAlpha (circQ.getD (i - 1) 0) (((i : Rat) - 1) / 50)
    (segSlope (circQ.getD (i - 1) 0) (circQ.getD i 0) (1 / 50)) c1 c2

/-- With C1 = 1/5 and C2 = -5/4 the line crosses the circular curve in segment 48 (rising
limb, ALPHA about 0.9405) and again in segment 50 (falling limb, ALPHA about 0.9862).  Each
is an exact root by `tab_same_segment_exact`; the upward search takes the first. -/
theorem circular_two_crossings :
    (47 / 50 ≤ circCross 48 (1 / 5) (-5 / 4) ∧ circCross 48 (1 / 5) (-5 / 4) ≤ 48 / 50)
      ∧ (49 / 50 ≤ circCross 50 (1 / 5) (-5 / 4) ∧ circCross 50 (1 / 5) (-5 / 4) ≤ 1) := by
  decide +kernel

/-! ## The upstream area from the upstream flow (FIND 33-43)

```
      DO 110 I=1,MMM                                                    FIND 35
      IF (PS-QNORM(NT,I+1)) 107,108,110                                 FIND 36
  107 ALPHA = ANORM(NT,I)+(PS-QNORM(NT,I))/(QNORM(NT,I+1)-QNORM(NT,I))* FIND 37
     1DALPHA                                                            FIND 38
      GO TO 111                                                         FIND 39
  108 ALPHA = ANORM(NT,I+1)                                             FIND 40
      GO TO 111                                                         FIND 41
  110 CONTINUE                                                          FIND 42
  111 AA = ALPHA*AFULL(M)                                               FIND 43
```
-/

/-- FIND 35-42: the first I with PS ≤ QNORM(I+1).  `q` lists QNORM(i+1), QNORM(i+2), ... -/
def findaLoop (ps : Rat) : List Rat → Nat → Option Nat
  | [], _ => none
  | x :: xs, i => if ps ≤ x then some i else findaLoop ps xs (i + 1)

/-- FIND 37-38. -/
def findaAlpha (a0 q0 q1 da ps : Rat) : Rat := a0 + (ps - q0) / (q1 - q0) * da

/-- Inside the table FINDA inverts the curve: reading the table at its ALPHA returns PS. -/
theorem finda_inverts (a0 q0 q1 da ps : Rat) (hq : q0 < q1) (hda : da ≠ 0) :
    tabPs q0 q1 a0 da (findaAlpha a0 q0 q1 da ps) = ps := by
  have hne : q1 - q0 ≠ 0 := by grind
  unfold tabPs findaAlpha
  rw [Rat.div_def, Rat.div_def]
  have e : (a0 + (ps - q0) * (q1 - q0)⁻¹ * da - a0) * da⁻¹ * (q1 - q0) = ps - q0 := by grind
  grind

/-- The first segment that reaches PS brackets it, so the division is safe and ALPHA lies in
that segment. -/
theorem finda_in_segment (a0 q0 q1 da ps : Rat) (h0 : q0 < ps) (h1 : ps ≤ q1) (hda : 0 < da) :
    a0 < findaAlpha a0 q0 q1 da ps ∧ findaAlpha a0 q0 q1 da ps ≤ a0 + da := by
  have hd : 0 < q1 - q0 := by grind
  have hi := Rat.inv_pos.mpr hd
  have hne : q1 - q0 ≠ 0 := by grind
  have t0 : 0 < (ps - q0) * (q1 - q0)⁻¹ := Rat.mul_pos (by grind) hi
  have t1 : 0 ≤ (q1 - ps) * (q1 - q0)⁻¹ := Rat.mul_nonneg (by grind) (Rat.le_of_lt hi)
  have s : (ps - q0) * (q1 - q0)⁻¹ + (q1 - ps) * (q1 - q0)⁻¹ = 1 := by grind
  unfold findaAlpha
  rw [Rat.div_def]
  generalize (ps - q0) * (q1 - q0)⁻¹ = th at *
  generalize (q1 - ps) * (q1 - q0)⁻¹ = ph at *
  have p0 := Rat.mul_pos t0 hda
  have p1 := Rat.mul_nonneg t1 (Rat.le_of_lt hda)
  have e : th * da + ph * da = da := by
    have e1 : th * da + ph * da = (th + ph) * da := by grind
    rw [e1, s]; grind
  constructor <;> grind

/-- When PS is above every table entry the loop ends without an answer. -/
theorem finda_none_above (ps : Rat) (q : List Rat) (i : Nat) (h : ∀ x ∈ q, x < ps) :
    findaLoop ps q i = none := by
  induction q generalizing i with
  | nil => rfl
  | cons x xs ih =>
    have hx : ¬ ps ≤ x := by
      have := h x (by simp)
      grind
    show (if ps ≤ x then some i else findaLoop ps xs (i + 1)) = none
    rw [if_neg hx]
    exact ih (i + 1) (fun y hy => h y (by simp [hy]))

/-- FIND 43 after the loop.  No card sets ALPHA when the loop falls through, so the area is
built from the ALPHA an earlier call left behind (`stale`). -/
def findaArea (ps : Rat) (q : List Rat) (found : Nat → Rat) (stale afull : Rat) : Rat :=
  match findaLoop ps q 1 with
  | some i => found i * afull
  | none => stale * afull

theorem finda_stale_above_table (ps : Rat) (q : List Rat) (found : Nat → Rat) (stale afull : Rat)
    (h : ∀ x ∈ q, x < ps) : findaArea ps q found stale afull = stale * afull := by
  unfold findaArea
  rw [finda_none_above ps q 1 h]

/-- The circular table as FINDA walks it: QNORM(1,2) to QNORM(1,51), then the entry past the
end that the loop reads at I = MMM (in COMMON that is DNORM(1,1) = 0). -/
def circFinda : List Rat := circQ.drop 1 ++ [0]

/-- PS = 1.08, the largest flow TRANS lets into a circular pipe, is found in segment 48. -/
example : findaLoop (27 / 25) circFinda 1 = some 48 := by decide +kernel

/-- PS = 1.10 is above the printed table (maximum 1.08208) and gets no answer. -/
example : findaLoop (11 / 10) circFinda 1 = none := by decide +kernel

/-- How PS gets there.  TRANS admits the inflow against QMAX = P4*QFULL of the last call
(TRAN408); ROUTE then lowers QFULL (ROUT 74-77) before it divides (ROUT144).  If QFULL drops
far enough the ratio is above P4. -/
theorem finda_ratio_above_p4 (q p4 qold qnew : Rat) (hp : 0 < p4) (h1 : q ≤ p4 * qold)
    (h2 : p4 * qnew < q) (hpos : 0 < qnew) : qnew < qold ∧ p4 < q / qnew := by
  have hi := Rat.inv_pos.mpr hpos
  have hne : qnew ≠ 0 := by grind
  constructor
  · by_cases c : qnew < qold
    · exact c
    · have k := Rat.mul_nonneg (Rat.le_of_lt hp) (by grind : 0 ≤ qnew - qold)
      grind
  · rw [Rat.div_def]
    have k := Rat.mul_pos (by grind : 0 < q - p4 * qnew) hi
    have e : (q - p4 * qnew) * qnew⁻¹ = q * qnew⁻¹ - p4 := by grind
    grind

/-! ## The depth tables and the water-surface slope (ROUT 62-73, DEPT 42-44)

```
      A1 = A(M,1,1)/AFULL(M)                                            ROUT 62
      A2 = A(M,2,1)/AFULL(M)                                            ROUT 63
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66
    9 IF (WSLOPE.LT.SLOPE(M)) WSLOPE = SLOPE(M)                         ROUT 73
    8 QFULL(M) = P1(M)*SQRT(WSLOPE)                                     ROUT 74
       DATA DN1/0.0    ,0.0    ,0.0    ,0.0    ,0.0    ,0.0    ,0.0    ,DATA179
     *          0.05273,0.0    ,0.05584,0.04146,0.05112,0.04500,0.04808,DATA181
     *          0.08574,0.0    ,0.01952,0.07033,0.02896,0.04686,0.05584,DATA183
     *          0.24194,0.0    ,0.05590,0.09098,0.02312,0.02576,0.04056,DATA185
     *          0.41581,0.0    ,0.16479,0.10962,0.07904,0.01584,0.01952,DATA187
     *          0.15280,0.0    ,0.19490,0.12921,0.15000,0.05192,0.01000,DATA189
```
The first column is the circular pipe; each row is one ALPHA, 0 to 0.10. -/

/-- Five of the eight printed depth tables fall as the area grows, all below ALPHA = 0.12. -/
theorem depth_tables_fall :
    falls circD = [5] ∧ falls eggD = [2] ∧ falls horseshoeD = [] ∧ falls gothicD = [2, 3]
      ∧ falls catenaryD = [3, 4] ∧ falls semiEllD = [3, 4, 5] ∧ falls basketD = []
      ∧ falls semiCircD = [] := by
  decide +kernel

/-- The circular entries at ALPHA = 0.04 to 0.10 as printed. -/
example : circD.getD 2 0 = 8574 / 100000 ∧ circD.getD 3 0 = 24194 / 100000
    ∧ circD.getD 4 0 = 41581 / 100000 ∧ circD.getD 5 0 = 1528 / 10000 := by decide +kernel

/-- ROUT 66 and 73. -/
def wslopeCard (slope p2 d1 d2 dv : Rat) : Rat :=
  if slope + p2 * (d1 - d2) + dv < slope then slope else slope + p2 * (d1 - d2) + dv

/-- The slope used is never below the conduit's own slope. -/
theorem wslope_ge_slope (slope p2 d1 d2 dv : Rat) : slope ≤ wslopeCard slope p2 d1 d2 dv := by
  unfold wslopeCard
  split <;> grind

/-- With a depth that does not fall as the area grows, a conduit that is shallower upstream
than downstream and not slowing down keeps its own slope. -/
theorem wslope_flat_when_deeper_downstream (slope p2 d1 d2 dv : Rat) (hp : 0 ≤ p2) (hd : d1 ≤ d2)
    (hv : dv ≤ 0) : wslopeCard slope p2 d1 d2 dv = slope := by
  have k := Rat.mul_nonneg hp (by grind : 0 ≤ d2 - d1)
  have e : p2 * (d1 - d2) = -(p2 * (d2 - d1)) := by grind
  unfold wslopeCard
  split <;> grind

/-- With the printed circular table it does not.  Upstream ALPHA = 0.08 (table depth 0.41581),
downstream ALPHA = 0.10 (table depth 0.15280), P2 = 0.01, slope 0.001: the slope used is
0.0036301, 3.63 times the conduit's own. -/
theorem wslope_printed_circular :
    wslopeCard (1 / 1000) (1 / 100) (circD.getD 4 0) (circD.getD 5 0) 0 = 36301 / 10000000 := by
  decide +kernel

end Swmm1
