#!/bin/sh
# Build the four engines used by checks/engine_checks.py from Bob Dickinson's C source (engine/c).
#   swmm1_stock    the source as it is
#   swmm1_probe    + print-only probes            (make_probe.py)
#   swmm1_counted  + a counter on the quality print-back reads
#   swmm1_onetrip  + the FORTRAN IV one-trip rule at the single loop SFQU398  (make_onetrip.py)
set -e
cd "$(dirname "$0")"
python3 make_probe.py
python3 make_onetrip.py
cd c
CC="cc -O2 -w -DHAVE_SFQUAL"
$CC -o ../swmm1_stock   swmm1.c       sfqual.c         fio.c stubs.c main_native.c -lm
$CC -o ../swmm1_probe   swmm1_probe.c sfqual.c         fio.c stubs.c main_native.c -lm
$CC -o ../swmm1_counted swmm1.c       sfqual_counted.c fio.c stubs.c main_native.c -lm
$CC -o ../swmm1_onetrip swmm1.c       sfqual_onetrip.c fio.c stubs.c main_native.c -lm
cd ..
for d in decks/test1 decks/test2; do
  ./swmm1_stock $d.dat /tmp/_swmm1_check.prt 2>/dev/null
  cmp -s /tmp/_swmm1_check.prt $d.prt && echo "$d: stock build reproduces the reference printout" || { echo "$d: PRINTOUT DIFFERS"; exit 1; }
done
rm -f /tmp/_swmm1_check.prt
