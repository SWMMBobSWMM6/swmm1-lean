/* harness_loopql.c : runs engine_all/c/LOOPQL.c, unchanged, for checks/recv_check.py.
   The harness does what SWQUAL does around the call (SWQU 48-64: INSTM = 0, then for each day REWIND N10,
   CALL LOOPQL, INSTM = INSTM + 1) and puts each day's hydraulic records on unit 10, as SWQU123-127 do.
   QPRINT is a stand-in that prints the concentrations after each quality cycle.  One case per run.

   Input, free format:
     NJ NC JGW NQCYC NDAYS KCON KCONO ISWCH4
     DELTQ XRQD
     KCON lines   ICON CS CSAT DECAY REAER        (DECAY and REAER as INQUAL leaves them, per quality step)
     NJ lines     AS, C(J,1..KCON), MADD(J,1..KCON)   (MADD as INQUAL leaves it; CSPIN is set to it)
     NC lines     NL NH LEN
     NDAYS*NQCYC records, each: Q U for the NC channels, then VOL QIN QOU for the NJ junctions
   Output: one C line per quality cycle (day, cycle, C(J,K) for K = 1..KCON, J = 1..NJ), one M line
   (MADD at the boundary junction), then END. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <unistd.h>
#include "f2c.h"
#include "tapeio.h"
#include "../../engine_all/c/LOOPQL.c"
#define B _BLNK__1
integer s_rsfe(cilist *c) { printf("UNEXPECTED READ %s\n", c->cifmt); exit(2); return 0; }
integer e_rsfe(void) { return 0; }
integer do_fio(integer *n, char *p, ftnlen sz) { return 0; }
static int day;
int qprint_(void) {
    printf("C %d %d", day, B.mstprt);
    for (int k = 0; k < B.kcon; k++) for (int j = 0; j < B.nj; j++) printf(" %.9g", B.c__[j + k * 100]);
    printf("\nM %d %d", day, B.mstprt);
    for (int k = 0; k < B.kcon; k++) printf(" %.9g", B.madd[B.jgw - 1 + k * 100]);
    printf("\n");
    return 0;
}
int main(void) {
    int nj, nc, jgw, nqcyc, ndays, kcon, kcono, iswch4; float f;
    if (sizeof(_BLNK__) > 16000 * sizeof(double) || sizeof(tapes_) > 64 * sizeof(double) || sizeof(st1_) > 32 * sizeof(double)) { printf("STORAGE TOO SMALL\n"); return 2; }
    if (scanf("%d %d %d %d %d %d %d %d", &nj, &nc, &jgw, &nqcyc, &ndays, &kcon, &kcono, &iswch4) != 8) return 2;
    B.nj = nj; B.nc = nc; B.jgw = jgw; B.nqcyc = nqcyc; B.kcon = kcon; B.kcono = kcono; B.iswch[3] = iswch4;
    scanf("%f %f", &B.deltq, &B.xrqd);
    for (int k = 0; k < kcon; k++) scanf("%d %f %f %f %f", &B.icon[k], &B.cs[k], &B.csat[k], &B.decay[k], &B.reaer[k]);
    for (int j = 0; j < nj; j++) {
        scanf("%f", &B.as[j]);
        for (int k = 0; k < kcon; k++) scanf("%f", &B.c__[j + k * 100]);
        for (int k = 0; k < kcon; k++) { scanf("%f", &f); B.madd[j + k * 100] = f; B.cspin[j + k * 100] = f; }
    }
    for (int n = 1; n <= nc; n++) {
        int lo, hi; scanf("%d %d %f", &lo, &hi, &B.len[n - 1]);
        B.njunc[n - 1] = lo; B.njunc[n + 224] = hi;
        for (int e = 0; e < 2; e++) { int k = e ? hi : lo, s = 0; while (s < 8 && B.nchan[k - 1 + s * 100] != 0) s++; B.nchan[k - 1 + s * 100] = n; }
    }
    int nw = 1 + 2 * nc + 3 * nj; unsigned int *rec = malloc(4 * nw * ndays * nqcyc);
    for (int r = 0; r < ndays * nqcyc; r++) {
        int one = r % nqcyc + 1; memcpy(&rec[r * nw], &one, 4);
        for (int k = 1; k < nw; k++) { if (scanf("%f", &f) != 1) { printf("SHORT INPUT\n"); return 2; } memcpy(&rec[r * nw + k], &f, 4); }
    }
    B.n5 = 5; B.n6 = 6; B.n10 = 10; tapes_1.incnt = 1; tapes_1.jin[0] = 0;
    B.nqprt = 1; B.itcprt = 0; B.lqcprt = 1000000; B.nqctot = 1; B.njsw = 0;
    B.instm = 0;                                                                                 /* SWQU 48 */
    signal(SIGALRM, on_alarm); alarm(getenv("RECV_ALARM") ? atoi(getenv("RECV_ALARM")) : 20);
    int rc = sigsetjmp(out_jmp, 1);
    if (rc == 0)
        for (day = 1; day <= ndays; day++) {
            Tape *t = tape(10); for (int r = 0; r < t->nrec; r++) free(t->w[r]); t->nrec = 0; t->pos = 0;
            for (int r = 0; r < nqcyc; r++) tape_put(10, nw, &rec[((day - 1) * nqcyc + r) * nw]);
            B.nstprt = day;                                                                      /* SWQU 57-58 */
            loopql_();
            B.instm += 1;                                                                        /* SWQU 64 */
        }
    alarm(0);
    printf(rc == 0 ? "END\n" : "ENDED %d\n", rc);
    return 0;
}
