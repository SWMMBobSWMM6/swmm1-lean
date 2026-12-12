#!/usr/bin/env python3
"""Build engine/c/sfqual_onetrip.c: sfqual.c with ONE loop, `DO 553 N=1,ISKIP` (SFQU398-400),
changed from C's test-first `for` to FORTRAN IV's body-first rule (IBM 360 G and H compilers),
and a counter of the records the print-back reads from the scratch file IFPRNT.

This is an experiment about the 1971 compiler, not a fix. The stock engine is not touched.
"""
import pathlib, re, sys
here = pathlib.Path(__file__).parent
src = (here / "c" / "sfqual.c").read_text().split("\n")
out, n398, n400, n395, n399 = [], 0, 0, 0, 0
for line in src:
    if re.search(r"/\*\s*SFQU398\s*\*/", line):
        assert "for (N = 1; N <= ISKIP; N++) {" in line
        line = line.replace("for (N = 1; N <= ISKIP; N++) {", "N = 1; do { /* one trip at least: FORTRAN IV */"); n398 += 1
    elif re.search(r"/\*\s*SFQU400\s*\*/", line):
        assert line.strip().startswith("}")
        line = line.replace("}", "N = N + 1; } while (N <= ISKIP);", 1); n400 += 1
    elif re.search(r"/\*\s*SFQU395-396\s*\*/", line): line += ' fprintf(stderr, "R read\\n");'; n395 += 1
    elif re.search(r"/\*\s*SFQU399\s*\*/", line): line += ' fprintf(stderr, "R skip\\n");'; n399 += 1
    out.append(line)
if (n398, n400, n395, n399) != (1, 1, 1, 1): sys.exit("edit points not found exactly once: %s" % ((n398, n400, n395, n399),))
text = "\n".join(out)
(here / "c" / "sfqual_onetrip.c").write_text("#include <stdio.h>\n" + text)
# the same counters on the stock loop, for the comparison
stock = []
for line in src:
    if re.search(r"/\*\s*SFQU395-396\s*\*/", line): line += ' fprintf(stderr, "R read\\n");'
    elif re.search(r"/\*\s*SFQU399\s*\*/", line): line += ' fprintf(stderr, "R skip\\n");'
    stock.append(line)
(here / "c" / "sfqual_counted.c").write_text("#include <stdio.h>\n" + "\n".join(stock))
print("one-trip variant written; 2 loop lines changed, 2 counters added")
