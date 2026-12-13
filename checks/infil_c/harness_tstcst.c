/* harness_tstcst.c : runs subroutine TSTCST of the C translation (engine_all/c/TSTCST.c, unchanged) on cases
   read from standard input.  Written for checks/melt_check.py.  The three output routines TSTCST calls copy
   each item to standard output; s_stop prints STOP and returns to the harness.

   input, per case:   NSTOR DT, then per unit  ICOST IFLOOD ISTOUT APLAN STORMX CPACRE CPCUYD CPS STORF QPUMP DTON
   output, per case:  W n item...  for each WRITE (n = 0 for a WRITE with no list; items as integer/real)
                      STOP         if the routine stopped
                      END */
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include "f2c.h"
static int nitem; static char wbuf[4000]; static jmp_buf back;
integer s_wsfe(cilist *c) { nitem = 0; wbuf[0] = 0; return 0; }
integer e_wsfe(void) { printf("W %d%s\n", nitem, wbuf); return 0; }
integer do_fio(integer *n, char *p, ftnlen len) { int iv; float fv; memcpy(&iv, p, 4); memcpy(&fv, p, 4); sprintf(wbuf + strlen(wbuf), " %d/%.9g", iv, fv); nitem++; return 0; }
int s_stop(char *s, ftnlen n) { printf("STOP\n"); longjmp(back, 1); return 0; }
#include "../../engine_all/c/TSTCST.c"
int main(void) {
    int ns, k; float dt;
    if (sizeof(_BLNK__) > 8000 * sizeof(double) || sizeof(tables_) > 1300 * sizeof(double)) { fprintf(stderr, "storage too small\n"); return 2; }
    while (scanf("%d %f", &ns, &dt) == 2) {
        memset(&_BLNK__, 0, sizeof _BLNK__);
        _BLNK__1.nstor = ns; _BLNK__1.dt = dt;
        for (k = 0; k < ns; k++)
            if (scanf("%d %d %d %f %f %f %f %f %f %f %f", &_BLNK__1.icost[k], &_BLNK__1.iflood[k], &_BLNK__1.istout[k], &_BLNK__1.aplan[k], &_BLNK__1.stormx[k],
                      &_BLNK__1.cpacre[k], &_BLNK__1.cpcuyd[k], &_BLNK__1.cps[k], &_BLNK__1.storf[k], &_BLNK__1.qpump[k], &_BLNK__1.dton[k]) != 11) return 4;
        if (setjmp(back) == 0) tstcst_();
        printf("END\n");
    }
    return 0;
}
