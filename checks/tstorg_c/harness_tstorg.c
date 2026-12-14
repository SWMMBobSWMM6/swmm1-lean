/* harness_tstorg.c : runs subroutine TSTORG of the C translation (engine_all/c/TSTORG.c, unchanged), with
   TINTRP.c, TPLUGS.c and TSROUT.c compiled unchanged beside it, for one storage unit with a pumped outlet.
   Written for checks/trcost_check.py.  The harness does what TRANS does around the call: for each time step
   it sets KTSTEP and the inflow QINST (and the BOD that came in) and calls TSTORG.  It stops calling when the
   unit is marked flooded.  One case per run.

   input:   NDT DT ISTOUT IPOL
            BDEPTH(1..11)
            BSTOR(1..11)
            DEPMAX STORO QOUTO QPUMP DSTART DSTOP
            NDT lines  QINST BODIN
   output:  W n item...  for each WRITE (items as integer/real)
            S k QOUST STOR DEPTH VOLOUT DSTART DTON IFLOOD BODOUT SBOD   after each call
            STOP, FLOOD k, END */
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include <math.h>
#include "f2c.h"
static int nitem; static char wbuf[8000]; static jmp_buf back;
integer s_wsfe(cilist *c) { nitem = 0; wbuf[0] = 0; return 0; }
integer e_wsfe(void) { printf("W %d%s\n", nitem, wbuf); return 0; }
integer do_fio(integer *n, char *p, ftnlen len) {
    for (int k = 0; k < *n; k++, p += 4) { int iv; float fv; memcpy(&iv, p, 4); memcpy(&fv, p, 4); sprintf(wbuf + strlen(wbuf), " %d/%.9g", iv, fv); nitem++; }
    return 0;
}
int s_stop(char *s, ftnlen n) { printf("STOP %.*s\n", (int)n, s); longjmp(back, 1); return 0; }
#include "../../engine_all/c/TSTORG.c"
#define B _BLNK__1
int main(void) {
    int ndt, istout, ipol; float dt, qin[151], bod[151];
    if (sizeof(_BLNK__) > 16000 * sizeof(double) || sizeof(tables_) > 1300 * sizeof(double)) { fprintf(stderr, "storage too small\n"); return 2; }
    if (scanf("%d %f %d %d", &ndt, &dt, &istout, &ipol) != 4 || ndt > 150) return 3;
    B.ndt = ndt; B.dt = dt; B.nstor = 1; B.kstor = 1; B.istout[0] = istout; B.ipol[0] = ipol; B.iprint[0] = 0;
    for (int i = 0; i < 11; i++) scanf("%f", &B.bdepth[i * 2]);
    for (int i = 0; i < 11; i++) scanf("%f", &B.bstor[i * 2]);
    scanf("%f %f %f %f %f %f", &B.depmax[0], &B.storo[0], &B.qouto[0], &B.qpump[0], &B.dstart[0], &B.dstop[0]);
    for (int k = 1; k <= ndt; k++) if (scanf("%f %f", &qin[k], &bod[k]) != 2) return 4;
    if (setjmp(back) == 0)
        for (int k = 1; k <= ndt; k++) {
            B.ktstep = k; B.qinst = qin[k]; B.bodin[(k - 1) * 2] = bod[k];
            tstorg_();
            { real dep = 0.f; integer kf = 0, eleven = 11; tintrp_(B.dumstr, B.dumdep, &eleven, &B.stor, &dep, &kf);        /* DEPTH is local to TSTORG: read it off the same table */
              printf("S %d %.9g %.9g %.9g %.9g %.9g %.9g %d %.9g %.9g\n", k, B.qoust, B.stor, kf == 0 ? dep : NAN, B.volout[(k - 1) * 2], B.dstart[0], B.dton[0], B.iflood[0], B.bodout, B.sbod[0]); }
            if (B.iflood[0] == 1) { printf("FLOOD %d\n", k); break; }
        }
    printf("END\n");
    return 0;
}
