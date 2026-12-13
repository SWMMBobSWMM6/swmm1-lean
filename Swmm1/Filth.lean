import Swmm1.Loops

/-!
# Stage 19. Transport Block: dry-weather flow and quality (FILTH)

Cards: FILT 84-142 (the study-area averages), FILT188-254 (flow from each subarea),
FILT264-303 (quality from each subarea), FILT325-341 (the correction factor CF2).
Flows are cfs; loads are pounds per day per cfs.
-/

namespace Swmm1

/-! ## The correction to a measured flow (FILT252-254, 297, 312, 327, 341)

```
      IF(ADWF.GT.0.0) QQF=AINFIL/ADWF                                   FILT252
      QQ=QQF*DWF                                                        FILT253
      SMMDWF=SMMDWF+ DWF                                                FILT293
      SMMQQ=SMMQQ+QQ                                                    FILT296
      SMTDWF=SMMQQ+SMMDWF                                               FILT297
      QDWF(INPUT)=QDWF(INPUT)+DWF                                       FILT312
      CF2= ADWF/SMTDWF                                                  FILT327
  432 QDWF(I)=QDWF(I)*CF2                                               FILT341
```
ADWF is the measured average flow of the whole study area, infiltration included.  AINFIL is
the infiltration INFIL has already shared out, which TRANS adds on its own (TRAN407A).
`s` is the sum of the subarea sewage flows DWF; `base` is what AINFIL is divided by to get
QQF.  The cards use `base = ADWF`. -/
def filthCF2 (adwf ainfil base s : Rat) : Rat := adwf / (ainfil / base * s + s)

/-- The algebra common to both bases: sewage total times (base + AINFIL) = ADWF times base. -/
theorem filth_sewage_total_base (adwf ainfil base s : Rat) (hb : base ≠ 0) (hs : s ≠ 0)
    (hsum : base + ainfil ≠ 0) :
    s * filthCF2 adwf ainfil base s * (base + ainfil) = adwf * base := by
  unfold filthCF2
  have c : base * (ainfil / base) = ainfil := by grind
  generalize ainfil / base = t at *
  have hd : t * s + s ≠ 0 := by
    intro h
    have h1 : s * (base + ainfil) = 0 := by
      have e : s * (base + ainfil) = base * (t * s + s) := by rw [← c]; grind
      rw [e, h]; grind
    rcases Rat.mul_eq_zero.mp h1 with h2 | h2
    · exact hs h2
    · exact hsum h2
  have c2 : (t * s + s) * (adwf / (t * s + s)) = adwf := by grind
  generalize adwf / (t * s + s) = x at *
  have e : s * x * (base + ainfil) = base * ((t * s + s) * x) := by rw [← c]; grind
  rw [e, c2]; grind

/-- As printed (QQF = AINFIL/ADWF): after the correction the sewage flows add up to
ADWF^2/(ADWF+AINFIL), whatever the subareas were. -/
theorem filth_sewage_total (adwf ainfil s : Rat) (ha : adwf ≠ 0) (hs : s ≠ 0)
    (hsum : adwf + ainfil ≠ 0) :
    s * filthCF2 adwf ainfil adwf s * (adwf + ainfil) = adwf * adwf :=
  filth_sewage_total_base adwf ainfil adwf s ha hs hsum

/-- Add the infiltration TRANS puts in and the system carries more than was measured: the
excess times (ADWF+AINFIL) is AINFIL squared. -/
theorem filth_exceeds_measured (adwf ainfil s : Rat) (ha : adwf ≠ 0) (hs : s ≠ 0)
    (hsum : adwf + ainfil ≠ 0) :
    (s * filthCF2 adwf ainfil adwf s + ainfil - adwf) * (adwf + ainfil) = ainfil * ainfil := by
  have e := filth_sewage_total adwf ainfil s ha hs hsum
  generalize s * filthCF2 adwf ainfil adwf s = q at *
  grind

/-- With any infiltration at all the total is above the measured flow. -/
theorem filth_excess_positive (adwf ainfil s : Rat) (ha : 0 < adwf) (hi : 0 < ainfil) (hs : s ≠ 0) :
    adwf < s * filthCF2 adwf ainfil adwf s + ainfil := by
  have hne : adwf ≠ 0 := by grind
  have hsum : adwf + ainfil ≠ 0 := by grind
  have e := filth_exceeds_measured adwf ainfil s hne hs hsum
  have p := Rat.mul_pos hi hi
  generalize s * filthCF2 adwf ainfil adwf s = q at *
  by_cases hc : adwf < q + ainfil
  · exact hc
  · have p2 := Rat.mul_nonneg (show 0 ≤ adwf - (q + ainfil) by grind) (show 0 ≤ adwf + ainfil by grind)
    grind

/-- Had the infiltration been taken as a share of the sewage alone (base ADWF-AINFIL), the
sewage flows plus the infiltration would add up to the measured flow exactly. -/
theorem filth_right_base (adwf ainfil s : Rat) (hb : adwf - ainfil ≠ 0) (ha : adwf ≠ 0) (hs : s ≠ 0) :
    s * filthCF2 adwf ainfil (adwf - ainfil) s + ainfil = adwf := by
  have hsum : adwf - ainfil + ainfil ≠ 0 := by
    have e : adwf - ainfil + ainfil = adwf := by grind
    rw [e]; exact ha
  have e := filth_sewage_total_base adwf ainfil (adwf - ainfil) s hb hs hsum
  generalize s * filthCF2 adwf ainfil (adwf - ainfil) s = q at *
  have e2 : adwf * (q - (adwf - ainfil)) = 0 := by grind
  rcases Rat.mul_eq_zero.mp e2 with h | h
  · exact absurd h ha
  · grind

/-- A measured 10 cfs with 2 cfs of infiltration: the cards carry 10 1/3 cfs. -/
example : (7 : Rat) * filthCF2 10 2 10 7 + 2 = 31 / 3 := by decide +kernel

/-! ## The assumed sewage strength (FILT136-143)

```
  412 A1BOD=1300.                                                       FILT136
C  THIS ASSUMES 85 GAL/CAP/DAY AND 0.20LBS/CAP/DAY FOR AVE INCOME       FILT137
      A1SS=1420.                                                        FILT138
C  THIS ASSUMES 85 GAL/CAP/DAY AND 0.22 LBS/CAP/DAY FOR AVE INCOME      FILT139
      ADWF=POPULA*1000.*1.547*100./1000000.                             FILT142
C  THIS ASSUMES 100 GAL/CAP/DAY INCLUDING INFILTRATION                  FILT143
```
`strength lb gpcd` is pounds per day per cfs for `lb` pounds and `gpcd` gallons per person
per day (1 mgd = 1.547 cfs). -/
def strength (lb gpcd : Rat) : Rat := lb / (gpcd * (1547 / 1000) / 1000000)

/-- 1300 and 1420 are the strengths at 100 gallons per person per day, the figure FILT142
uses, to the nearest ten. -/
theorem strength_at_100 :
    1290 < strength (20 / 100) 100 ∧ strength (20 / 100) 100 < 1300
      ∧ 1420 < strength (22 / 100) 100 ∧ strength (22 / 100) 100 < 1430 := by decide +kernel

/-- At the 85 gallons the two comments name they would be about 1521 and 1673. -/
theorem strength_at_85 :
    1520 < strength (20 / 100) 85 ∧ strength (20 / 100) 85 < 1522
      ∧ 1672 < strength (22 / 100) 85 ∧ strength (22 / 100) 85 < 1674 := by decide +kernel

/-! ## Linaweaver's metered equation (FILT230-232)

```
      PRICE= PRICE*109.9/CPI                                            FILT231
      DWF=(206.+3.47*VALUE-1.30*PRICE)*DWLNGS*0.134/(24.*3600.)         FILT232
```
-/
def linaweaver2 (value price dwlngs : Rat) : Rat :=
  (206 + 347 / 100 * value - 130 / 100 * price) * dwlngs * (134 / 1000) / 86400

/-- The equation has no floor: a high enough water price gives a negative sewage flow. -/
theorem linaweaver2_negative (value price dwlngs : Rat) (hd : 0 < dwlngs)
    (hp : 206 + 347 / 100 * value < 130 / 100 * price) : linaweaver2 value price dwlngs < 0 := by
  have p := Rat.mul_pos (Rat.mul_pos (show 0 < 130 / 100 * price - (206 + 347 / 100 * value) by grind) hd)
    (show (0 : Rat) < 134 / 1000 / 86400 by decide +kernel)
  have e : linaweaver2 value price dwlngs
      = -((130 / 100 * price - (206 + 347 / 100 * value)) * dwlngs * (134 / 1000 / 86400)) := by
    unfold linaweaver2; grind
  rw [e]
  generalize (130 / 100 * price - (206 + 347 / 100 * value)) * dwlngs * (134 / 1000 / 86400) = a at *
  grind

/-! ## People, dwellings and coliforms (FILT188-198, 249, 298)

```
  114 DWLNGS=10.0*ASUB                                                  FILT192
  117 DWLNGS=POPDEN*ASUB/FAMILY                                         FILT198
      POP=ASUB*POPDEN                                                   FILT249
      D2COLI=A1COLI*POP/(60.*24.*60.)                                   FILT298
```
Dwellings are worked out from people when only people are given.  People are never worked out
from dwellings. -/
def filthColi (a1coli asub popden : Rat) : Rat := a1coli * (asub * popden) / 86400

/-- A subarea described by its dwellings alone (POPDEN blank) sends sewage and no coliforms. -/
theorem dwellings_only_no_coliforms (a1coli asub : Rat) : filthColi a1coli asub 0 = 0 := by
  unfold filthColi; grind

/-! ## The strength weighting (FILT108-117)

```
      TDWFA=TOTA-TINA-TPOA                                              FILT108
      TDTR=TDWFA+TRGGA                                                  FILT114
      IF(TDTR.LE.0.0) GO TO 413                                         FILT116
      CF=WTDWFA/TDWFA                                                   FILT117
```
The test is on TDTR; the division is by TDWFA. -/
theorem cf_guard_misses (tdwfa trgga : Rat) (h0 : tdwfa = 0) (hg : 0 < trgga) :
    ¬ (tdwfa + trgga ≤ 0) ∧ tdwfa = 0 := by
  constructor
  · grind
  · exact h0

end Swmm1
