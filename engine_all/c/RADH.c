/* RADH.f -- translated by f2c (version 20200916).
   You must link the resulting object file with libf2c:
	on Microsoft Windows system, link with libf2c.lib;
	on Linux or Unix systems, link with .../path/to/libf2c.a -lm
	or, if you install libf2c.a in a standard place, with -lf2c -lm
	-- in that order, at the end of the command line, as in
		cc *.o -lf2c -lm
	Source for libf2c is in /netlib/f2c/libf2c.zip, e.g.,

		http://www.netlib.org/f2c/libf2c.zip
*/

#include "f2c.h"

/* Common Block Declarations */

Extern struct {
    integer kdepth[25], klass[25];
    real psimax[15], alfmax[15];
    integer nn[25], mm[25];
    real anorm[765]	/* was [15][51] */, qnorm[765]	/* was [15][51] */, 
	    dnorm[765]	/* was [15][51] */, afact[15], rfact[15];
} tables_;

#define tables_1 tables_

Extern struct {
    real a[640]	/* was [160][2][2] */, q[640]	/* was [160][2][2] */, cpoll[
	    1920]	/* was [160][2][2][3] */, qmax[160], qfull[160], 
	    afull[160], dxdt[160], c1[160], slope[160], dist[160], geom1[160],
	     rough[160];
    integer noe[160], nue[480]	/* was [160][3] */, inue[480]	/* was [160][
	    3] */, ntype[160], jr[160], nklass, ne, ndt;
    real epsil, time, dt;
    integer m, kfull, n, nos, npoll, nprint, iter;
    real qdwf[160];
    integer iold[160];
    real p1[160], rnoff[160], qinfil[160], wdwf[480]	/* was [160][3] */, 
	    pluto[480]	/* was [160][3] */;
    integer ir[160];
    real p2[160];
    integer nin[1000];
    real p5[160], p6[160], p7[160], scf[160], barrel[160], title[40];
    integer npe[20], nyn[20], norder[70];
    real geom2[160], geom3[160], p4[160], scour[160];
    integer kstore[160];
} _BLNK__;

#define _BLNK__1 _BLNK__

doublereal radh_(real *aa)
{
    /* System generated locals */
    real ret_val, r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal), atan(doublereal), atan2(doublereal, doublereal);

    /* Local variables */
    static integer i__;
    static real s, d1, d2, l1, af, dd;
    static integer nt;
    static real rr, xl, arg, per, diam, alpha;
    extern doublereal depth_(real *);
    static real theta, cathy;
    extern doublereal arsin_(real *);
    static real dalpha;

/*     FUNCTION TO COMPUTE THE HYDRAULIC RADIUS FOR A GIVEN FLOW AREA.   RADH  2 */
/*     PARAMETERS NEEDED ARE:                                            RADH 16 */
/*                                                                       RADH 17 */
/*        AA= AREA OF FLOW FOR WHICH RADH IS TO BE CALCULATED            RADH 18 */
/*                                                                       RADH 19 */
    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
    af = _BLNK__1.afull[_BLNK__1.m - 1];
    if (*aa <= 0.f) {
	goto L330;
    }
    switch (nt) {
	case 1:  goto L100;
	case 2:  goto L300;
	case 3:  goto L400;
	case 4:  goto L400;
	case 5:  goto L400;
	case 6:  goto L400;
	case 7:  goto L400;
	case 8:  goto L400;
	case 9:  goto L400;
	case 10:  goto L500;
	case 11:  goto L520;
	case 12:  goto L540;
	case 13:  goto L400;
	case 14:  goto L400;
	case 15:  goto L400;
	case 16:  goto L200;
	case 17:  goto L200;
	case 18:  goto L200;
	case 19:  goto L200;
	case 20:  goto L200;
	case 21:  goto L200;
	case 22:  goto L200;
	case 23:  goto L200;
	case 24:  goto L200;
	case 25:  goto L200;
    }
/*     CIRCULAR PIPE                                                     RADH 26 */
L100:
    diam = _BLNK__1.geom1[_BLNK__1.m - 1];
L105:
    alpha = *aa / af;
    dalpha = tables_1.anorm[15] - tables_1.anorm[0];
    i__ = alpha / dalpha + 1.f;
    d1 = tables_1.dnorm[i__ * 15 - 15] + (alpha - tables_1.anorm[i__ * 15 - 
	    15]) / dalpha * (tables_1.dnorm[(i__ + 1) * 15 - 15] - 
	    tables_1.dnorm[i__ * 15 - 15]);
    d1 *= diam;
    rr = diam / 2.f;
    if ((r__1 = d1 - rr) < 0.f) {
	goto L110;
    } else if (r__1 == 0) {
	goto L120;
    } else {
	goto L130;
    }
/*     HERE IF FLOW IS BELOW HALF WAY MARK                               RADH 35 */
L110:
    d2 = rr - d1;
/* Computing 2nd power */
    r__1 = rr;
/* Computing 2nd power */
    r__2 = d2;
    l1 = sqrt(r__1 * r__1 - r__2 * r__2);
    arg = l1 / d2;
    theta = atan(arg) * 2.f;
    s = rr * theta;
    ret_val = *aa / s;
    return ret_val;
/*     HERE IF FLOW IS AT HALF WAY MARK                                  RADH 43 */
L120:
    ret_val = *aa / (rr * 3.14159f);
    return ret_val;
/*     HERE IF FLOW IS OVER HALF WAY MARK                                RADH 46 */
L130:
    d2 = d1 - rr;
/* Computing 2nd power */
    r__1 = rr;
/* Computing 2nd power */
    r__2 = d2;
    l1 = sqrt(r__1 * r__1 - r__2 * r__2);
    theta = atan2(l1, d2) * 2.f;
    s = rr * theta;
    s = rr * 6.2831799999999998f - s;
    ret_val = *aa / s;
    return ret_val;
/*     NO CALCULATIONS FOR NON CONDUITS                                  RADH 54 */
L200:
    ret_val = 0.f;
    return ret_val;
/*     RECTANGULAR PIPE                                                  RADH 57 */
L300:
    xl = _BLNK__1.geom2[_BLNK__1.m - 1];
    diam = _BLNK__1.geom1[_BLNK__1.m - 1];
    ret_val = *aa / (xl + *aa / af * 2.f * diam);
    return ret_val;
/*     HERE IF NO FLOW IN PIPE                                           RADH 62 */
L330:
    ret_val = 0.f;
    return ret_val;
/*     ASSUME EQUIVALENT CIRCULAR PIPE FOR ODD SHAPES                    RADH 65 */
L400:
    diam = sqrt(af * 4.f / 3.1417f);
    goto L105;
/*     HYDRAULIC RADIUS FOR MODIFIED BASKET HANDLE CONDUIT.              RADH 68 */
L500:
    r__1 = *aa / _BLNK__1.afull[_BLNK__1.m - 1];
    dd = (_BLNK__1.geom1[_BLNK__1.m - 1] + _BLNK__1.geom2[_BLNK__1.m - 1] / 
	    2.f) * depth_(&r__1);
    if (dd > _BLNK__1.geom1[_BLNK__1.m - 1]) {
	goto L505;
    }
    ret_val = *aa / (_BLNK__1.geom2[_BLNK__1.m - 1] + dd * 2.f);
    return ret_val;
L505:
    cathy = dd - _BLNK__1.geom1[_BLNK__1.m - 1];
    r__1 = cathy * 2.f / _BLNK__1.geom2[_BLNK__1.m - 1];
    theta = arsin_(&r__1);
    per = _BLNK__1.geom1[_BLNK__1.m - 1] * 2.f + _BLNK__1.geom2[_BLNK__1.m - 
	    1] * (theta + 1.f);
    ret_val = *aa / per;
    return ret_val;
/*     HYDRAULIC RADIUS FOR RECTANGULAR, TRIANGULAR BOTTOM.              RADH 78 */
L520:
    r__1 = *aa / _BLNK__1.afull[_BLNK__1.m - 1];
    dd = _BLNK__1.geom1[_BLNK__1.m - 1] * depth_(&r__1);
    if (dd > _BLNK__1.geom3[_BLNK__1.m - 1]) {
	goto L525;
    }
    per = dd / _BLNK__1.p5[_BLNK__1.m - 1];
    ret_val = *aa / per;
    return ret_val;
L525:
    cathy = dd - _BLNK__1.geom3[_BLNK__1.m - 1];
    per = cathy * 2.f + _BLNK__1.geom3[_BLNK__1.m - 1] / _BLNK__1.p5[
	    _BLNK__1.m - 1];
    ret_val = *aa / per;
    return ret_val;
/*     HYDRAULIC RADIUS FOR RECTANGULAR, ROUND BOTTOM.                   RADH 88 */
L540:
    if (*aa > _BLNK__1.p6[_BLNK__1.m - 1]) {
	goto L545;
    }
    diam = _BLNK__1.geom3[_BLNK__1.m - 1] * 2.f;
    af = _BLNK__1.geom3[_BLNK__1.m - 1] * 3.141597f * _BLNK__1.geom3[
	    _BLNK__1.m - 1];
    goto L105;
L545:
    cathy = *aa - _BLNK__1.p6[_BLNK__1.m - 1];
    per = cathy * 2.f / _BLNK__1.geom2[_BLNK__1.m - 1] + _BLNK__1.geom3[
	    _BLNK__1.m - 1] * _BLNK__1.p5[_BLNK__1.m - 1];
    ret_val = *aa / per;
    return ret_val;
} /* radh_ */

