import Swmm1.Storage

/-!
# Stage 16. Storage Block: plug flow (PLUGS, called from STRAGE)

Cards: PLUG 23-37 (finding the last part-plug), PLUG 58-75 (the outflow made up of plugs),
STRA139, 177-184 and 201-204 (the call and the use of FRAC).
A plug is the water that entered in one time step.  The basin holds the newest plugs; the
oldest of them, plug LP, is partly gone.
-/

namespace Swmm1

/-! ## Which storage PLUGS needs

```
        VIKK   = VOLIN(KDT)                                             PLUG 25
        VOKK   = VOLOUT(KDT)                                            PLUG 26
 1000   SUM    = SUM + VOLIN(LP)                                        PLUG 29
      SUM1 = SUM + VOKK - VIKK                                          PLUG 30
        BACK = SUM1  - STOR                                             PLUG 31
 3000 CALL SROUTE                                                       STRA139
        VOLIN(KDT)  = 0.5*(QINST+QINSTL)*DT                             STRA177
        VOLOUT(KDT) = 0.5*(QOUST+QOUSTL)*DT                             STRA178
      CALL PLUGS                                                        STRA184
```
`sumLP` is VOLIN(LP)+...+VOLIN(KDT).

Added in stage 21: on the gravity path STRA177-178 read QINSTL and QOUSTL after SROUTE has
replaced them (SROU 56-57), so VIKK and VOKK are the end-of-step rates times DT, not the
trapezoids.  The statements below take VIKK and VOKK as given and hold either way; the pumped
path (STRA 79, 120) books the trapezoid before the update. -/
def plugBack (sumLP vokk vikk stor : Rat) : Rat := sumLP + vokk - vikk - stor

/-- What has really left of plug LP by the end of the step: plugs LP..KDT, less what the
basin holds at the end of the step. -/
def plugGone (sumLP sEnd : Rat) : Rat := sumLP - sEnd

/-- SROUTE moves STOR to the end of the step before PLUGS is called, and the end value is the
start value plus the step's inflow volume minus its outflow volume (stage 12). -/
theorem strage_storage_step (qinl qin qoul storl dt o2dt2 : Rat) (hdt : dt ≠ 0)
    (hpos : 0 ≤ srouteTerm qinl qin qoul storl (dt / 2)) :
    (srouteStore (srouteClip (srouteTerm qinl qin qoul storl (dt / 2))) o2dt2 (dt / 2)).stor
      = storl + 1 / 2 * (qin + qinl) * dt
          - 1 / 2 * ((srouteStore (srouteClip (srouteTerm qinl qin qoul storl (dt / 2))) o2dt2 (dt / 2)).qout
              + qoul) * dt := by
  have h2 : dt / 2 ≠ 0 := by grind
  have b := sroute_balance qinl qin qoul storl (dt / 2) o2dt2 h2 hpos
  grind

/-- PLUG 30-31 is exact if STOR is the storage at the START of the time step. -/
theorem back_right_with_start_storage (sumLP vokk vikk sStart : Rat) :
    plugBack sumLP vokk vikk sStart = plugGone sumLP (sStart + vikk - vokk) := by
  unfold plugBack plugGone; grind

/-- With the storage at the END of the step, which is what STRAGE passes, BACK is too large
by VOLOUT(KDT) - VOLIN(KDT). -/
theorem back_off_with_end_storage (sumLP vokk vikk sEnd : Rat) :
    plugBack sumLP vokk vikk sEnd = plugGone sumLP sEnd + (vokk - vikk) := by
  unfold plugBack plugGone; grind

/-- It is right only on a step whose inflow volume equals its outflow volume. -/
theorem back_right_only_if_balanced (sumLP vokk vikk sEnd : Rat) :
    plugBack sumLP vokk vikk sEnd = plugGone sumLP sEnd ↔ vokk = vikk := by
  unfold plugBack plugGone
  constructor <;> intro h <;> grind

/-! ## The outflow as a sum of plugs (PLUG 58, 68, 74-75)

```
        SOUT   = SOUT + BACK                                            PLUG 58
 2300   FRAC(LP)= BACK/VOLIN(LP)                                        PLUG 68
 2400   FRONT  = VOKK - SOUT                                            PLUG 74
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG 75
```
-/
def plugFront (vokk mid back : Rat) : Rat := vokk - (mid + back)

/-- FRONT is a remainder, so the parts always add up to the step's outflow volume, whatever
BACK is.  The error in BACK does not show in the volume; it moves water between plug JP and
plug LP. -/
theorem outflow_composed (vokk mid back : Rat) : plugFront vokk mid back + mid + back = vokk := by
  unfold plugFront; grind

/-- An error `d` in BACK appears with the opposite sign in FRONT. -/
theorem front_offset (vokk mid bt d : Rat) : plugFront vokk mid (bt + d) = plugFront vokk mid bt - d := by
  unfold plugFront; grind

/-- A plug of volume `v` that is the last part-plug in one step (error `d1`) and the first in
the next (error `d2`) releases v + d1 - d2 in all, not v. -/
theorem plug_two_step_total (v bt d1 d2 : Rat) : (bt + d1) + ((v - bt) - d2) = v + d1 - d2 := by
  grind

/-! ## An exact zero stops the run (PLUG 32-41)

```
      IF (BACK .GT. VOKK)  GO TO 1100                                   PLUG 32
 1100   BACK = VOKK                                                     PLUG 34
 1200 IF(BACK) 1300,1400,2000                                           PLUG 35
 1400 WRITE(6,601)                                                      PLUG 39
  601 FORMAT('0 A PART-PLUG = 0.  EXECUTION TERMINATED.')               PLUG 40
      STOP 1400                                                         PLUG 41
```
-/
def plugCap (back vokk : Rat) : Rat := if back > vokk then vokk else back

/-- The label PLUG 35 jumps to. -/
def plugBranch (back : Rat) : Nat := if back < 0 then 1300 else if back = 0 then 1400 else 2000

/-- When the boundary between two plugs falls exactly at the outlet, the program stops. -/
theorem part_plug_zero_stops (sumLP vokk vikk stor : Rat) (hv : 0 ≤ vokk)
    (h : sumLP - stor = vikk - vokk) :
    plugBranch (plugCap (plugBack sumLP vokk vikk stor) vokk) = 1400 := by
  have hb : plugBack sumLP vokk vikk stor = 0 := by unfold plugBack; grind
  rw [hb]
  unfold plugCap
  have h1 : ¬ (0 : Rat) > vokk := by grind
  rw [if_neg h1]
  unfold plugBranch
  decide +kernel

/-- Steady flow of 600 cu ft a step through a basin holding 1200 cu ft: at the second plug
back BACK is exactly zero. -/
example : plugBranch (plugCap (plugBack (600 + 600) 600 600 1200) 600) = 1400 := by decide +kernel

end Swmm1
