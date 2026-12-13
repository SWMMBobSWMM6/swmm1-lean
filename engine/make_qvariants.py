#!/usr/bin/env python3
"""Build two changed copies of engine/c/sfqual.c for checks/sfqual_loads_check.py.  They measure the size of
two findings; they are not fixes, and the stock engine is not touched.

  sfqual_atot.c    SFQU188: the area of an inlet is added up once, at its first subarea, not again at each
                   later subarea of the same inlet
  sfqual_kland.c   SFQU221-224: the coliform factor is chosen by KLAND(JJ), the subarea, not KLAND(J)
"""
import pathlib, re, sys
here = pathlib.Path(__file__).parent
src = (here / "c" / "sfqual.c").read_text().split("\n")
a, na = [], 0
for line in src:
    if re.search(r"/\*\s*SFQU188\s*\*/", line):
        assert "if (KTSTEP > 1) goto L224;" in line
        line = line.replace("if (KTSTEP > 1) goto L224;", "if (KTSTEP > 1 || ATOT(J) != 0.0f) goto L224; /* changed for the check */"); na += 1
    a.append(line)
k, nk = [], 0
for line in src:
    if re.search(r"/\*\s*SFQU22[1-4]\s*\*/", line):
        assert "if (KLAND(J) " in line
        line = line.replace("if (KLAND(J) ", "if (KLAND(JJ) "); nk += 1
    k.append(line)
if (na, nk) != (1, 4): sys.exit("edit points not found: %s" % ((na, nk),))
(here / "c" / "sfqual_atot.c").write_text("\n".join(a))
(here / "c" / "sfqual_kland.c").write_text("\n".join(k))
print("wrote c/sfqual_atot.c (1 line changed) and c/sfqual_kland.c (4 lines changed)")
