/* harness.c : runs subroutines HIGHRF and TRLINK of the C translation (engine_all/c/HIGHRF.c and TRLINK.c,
   unchanged) on a series of time steps read from standard input.  Written for checks/highrf_check.py.
   pow_dd is the one library routine HIGHRF calls; libf2c defines it as pow(*a, *b), and so does this file.
   The harness does what TREAT does around the call: it sets level 4's inflow, and before the first step the
   starting values of TREA 57-74.  Loads in are flow times concentration, as card HIGH119 has them going out.

   input, per case:   NUNITH UAREAH OPRAMA HM SQM SREFFH BREFFH HRFD DT NDT
                      NDT lines  QQIN SCIN BCIN
   output, per case:  STEP kdt qqou scou bcou qqrm scrm bcrm bdou ssou bdrm ssrm warm waou qqin5 bcin5 scin5
                      END qqrmmx bcrmmx scrmmx qqrmt bcrmt scrmt qqrmmn bcrmmn scrmmn */
#include <stdio.h>
#include <math.h>
#include "f2c.h"
double pow_dd(doublereal *a, doublereal *b) { return pow(*a, *b); }
#include "../../engine_all/c/HIGHRF.c"
extern int trlink_(void);
int main(void) {
    int n, ndt, k; float ua, opm, hm, sqm, se, be, hrfd, dt, q, sc, bc;
    if (sizeof(_BLNK__) > 400 * sizeof(double) || sizeof(tblk_) > 2 * sizeof(double)) { fprintf(stderr, "storage too small\n"); return 2; }
    while (scanf("%d %f %f %f %f %f %f %f %f %d", &n, &ua, &opm, &hm, &sqm, &se, &be, &hrfd, &dt, &ndt) == 10) {
        _BLNK__1.big = 1e12f;                                   /* TREA 39 */
        _BLNK__1.nunith = n; _BLNK__1.uareah = ua; _BLNK__1.oprama = opm; _BLNK__1.hm = hm; _BLNK__1.sqm = sqm;
        _BLNK__1.sreffh = se; _BLNK__1.breffh = be; _BLNK__1.hrfd = hrfd; _BLNK__1.irange = 1; _BLNK__1.l = 4;
        tblk_1.dt = dt; tblk_1.ndt = ndt;
        _BLNK__1.qqrmmx[3] = _BLNK__1.bcrmmx[3] = _BLNK__1.scrmmx[3] = 0.f;                 /* TREA 60-62 */
        _BLNK__1.qqrmt[3] = _BLNK__1.bcrmt[3] = _BLNK__1.scrmt[3] = 0.f;                    /* TREA 66-68 */
        _BLNK__1.qqrmmn[3] = _BLNK__1.bcrmmn[3] = _BLNK__1.scrmmn[3] = _BLNK__1.big;        /* TREA 72-74 */
        for (k = 1; k <= ndt; k++) {
            if (scanf("%f %f %f", &q, &sc, &bc) != 3) return 4;
            tblk_1.kdt = k;
            _BLNK__1.qqin[3] = q; _BLNK__1.scin[3] = sc; _BLNK__1.bcin[3] = bc;
            _BLNK__1.wain[3] = q * dt * 60.f;
            _BLNK__1.bdin[3] = q * bc * .646f * 8.35f * dt / 1440.f;
            _BLNK__1.ssin[3] = q * sc * .646f * 8.35f * dt / 1440.f;
            highrf_();
            printf("STEP %d %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g", k, _BLNK__1.qqou[3], _BLNK__1.scou[3], _BLNK__1.bcou[3],
                   _BLNK__1.qqrm[3], _BLNK__1.scrm[3], _BLNK__1.bcrm[3], _BLNK__1.bdou[3], _BLNK__1.ssou[3], _BLNK__1.bdrm[3], _BLNK__1.ssrm[3],
                   _BLNK__1.warm[3], _BLNK__1.waou[3]);
            trlink_();
            printf(" %.9g %.9g %.9g\n", _BLNK__1.qqin[4], _BLNK__1.bcin[4], _BLNK__1.scin[4]);
        }
        printf("END %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g\n", _BLNK__1.qqrmmx[3], _BLNK__1.bcrmmx[3], _BLNK__1.scrmmx[3],
               _BLNK__1.qqrmt[3], _BLNK__1.bcrmt[3], _BLNK__1.scrmt[3], _BLNK__1.qqrmmn[3], _BLNK__1.bcrmmn[3], _BLNK__1.scrmmn[3]);
    }
    return 0;
}
