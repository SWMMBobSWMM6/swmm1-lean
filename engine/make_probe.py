#!/usr/bin/env python3
"""Build engine/c/swmm1_probe.c from engine/c/swmm1.c by adding print statements only.

No statement of the engine is changed, moved or removed, and no engine variable is written. Each probe is appended to
the end of a line that is found by its card tag, so the stock source stays the reference.
The probe build must print the same .prt file as the stock build (checked by run_probe.sh).

Probe records go to stderr, values as %.9g (enough digits to recover every 4-byte float):
  S time                                              one per time step      (after HYDR 97)
  W time J K br d0 d1 wflo rloss ri war delt wstore wcon del     one per plane per step (WSHE 90-92)
      br: 1 = WSHE 55-58 (loss exceeds water)   10 = WSHE 62 -> 285 (below detention depth)
          2 = Newton, WFLO > 0                  12 = Newton, then WSHE 82 fell into 285
  G exit time J npg g0 g1 gflow qsur0 qsur1 qin flow flow0 flow1 F delv dtrial del df ddelv dflow1
      glen gwidth gs1 gs2 dfull                       one per gutter per step (exit = 380, 390, 391)
"""
import re, sys, pathlib
here = pathlib.Path(__file__).parent
src = (here / "c" / "swmm1.c").read_text().split("\n")
out, hits = [], {}
def tag(line, t):
    return re.search(r"/\*\s*" + re.escape(t) + r"(?![0-9])[^*]*\*/\s*$", line) is not None
ADD = [
 ("HYDR 97", ' fprintf(stderr,"S %.9g\\n",(double)TIME);'),
 ("WSHE 36", ' PRB_d = WDEPTH(J,K); PRB_br = 0;'),
 ("WSHE 55", ' PRB_br = 1;'),
 ("WSHE 76", ' PRB_br = 2;'),
 ("WSHE 83", ' PRB_br += 10;'),
 ("WSHE 92", ' fprintf(stderr,"W %.9g %d %d %d %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g\\n",'
             '(double)TIME,J,K,PRB_br,(double)PRB_d,(double)WDEPTH(J,K),(double)WFLO,(double)RLOSS,(double)RI,'
             '(double)WAR,(double)DELT,(double)WSTORE(J,K),(double)WCON(J,K),(PRB_br==2||PRB_br==12)?(double)DEL:0.0);'),
 ("GUTT 44", ' PRB_q = QSUR(J); PRB_F = PRB_delv = PRB_dd = PRB_df = PRB_ddelv = PRB_dflow = 0.f;'),
 ("GUTT126", ' PRB_F = F; PRB_delv = DELV; PRB_dd = DELD(J);'),
 ("GUTT127", ' PRB_df = DF; PRB_ddelv = DDELV; PRB_dflow = DFLOW1;'),
 ("GUTT157", ' PRB_G(380);'),
 ("GUTT164", ' PRB_G(390);'),
 ("GUTT166", ' PRB_G(391);'),
]
for line in src:
    for t, add in ADD:
        if tag(line, t):
            hits[t] = hits.get(t, 0) + 1
            line = line + add
    out.append(line)
    if line.startswith("#define POW("):
        out.append('#include <stdio.h>')
        out.append('static float PRB_d, PRB_q, PRB_F, PRB_delv, PRB_dd, PRB_df, PRB_ddelv, PRB_dflow; static int PRB_br;')
        out.append('#define PRB_G(x) fprintf(stderr,"G %d %.9g %d %d %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g\\n",'
                   'x,(double)TIME,J,NPG(J),(double)D0,(double)GDEPTH(J),(double)GFLOW(J),(double)PRB_q,(double)QSUR(J),(double)QIN(J),'
                   '(x==391?0.0:(double)FLOW),(x==391?0.0:(double)FLOW0),(x==391?0.0:(double)FLOW1),(double)PRB_F,(double)PRB_delv,(double)PRB_dd,(x==391?0.0:(double)DEL),(double)PRB_df,'
                   '(double)PRB_ddelv,(double)PRB_dflow,(double)GLEN(J),(double)GWIDTH(J),(double)GS1(J),(double)GS2(J),(double)DFULL(J))')
        hits["defs"] = 1
missing = [t for t, _ in ADD if hits.get(t, 0) != 1] + ([] if hits.get("defs") else ["defs"])
if missing:
    sys.exit("probe points not found exactly once: %s %s" % (missing, hits))
(here / "c" / "swmm1_probe.c").write_text("\n".join(out))
print("probe points:", len(ADD), "all found once")
