/* NEWTON.f -- translated by f2c (version 20200916).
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
    real bodin[300]	/* was [2][150] */, ssin[300]	/* was [2][150] */, 
	    bodout, ssout, colin[300]	/* was [2][150] */, qinst, qoust, 
	    qinstl[2], qoustl[2], storl[2], qouto[2], storo[2];
    integer nstor, kstor, iprint[2], ipol[2], iflood[2], icost[2];
    real depmax[2], aterm[22]	/* was [2][11] */, ao2dt2[22]	/* was [2][11]
	     */, bdepth[22]	/* was [2][11] */, bstor[22]	/* was [2][11]
	     */, colout, dumstr[11], dumdep[11];
    integer ktstep;
    real volin[300]	/* was [2][150] */, volout[300]	/* was [2][150] */, 
	    stor, cumin[2], cumout[2], sbod[2], sss[2], scol[2];
    integer istmod[2], isttyp[2], istout[2];
    real qpump[2], dstart[2], dstop[2], dton[2], stormx[2], dtpump[2], dtmore[
	    2], storf[2], aplan[2], cland[2], cstor[2], cps[2], ctotal[2], 
	    cpcuyd[2], cpacre[2];
    integer lp, jp, lprev[2], label;
    real detent[150], frac[150], out1[2000]	/* was [10][200] */;
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Subroutine */ int newton_(real *alpha, real *ps, real *c11, real *c2, 
	integer *kflag)
{
    /* Local variables */
    static real d__;
    static integer i__;
#define qi ((real *)&_BLNK__1 + 960)
#define qo ((real *)&_BLNK__1 + 1120)
    extern doublereal psi_(real *);
    static integer ichk;
    static real help;
    extern doublereal dpsi_(real *);

/*     NEWTON-RAPHSON ITERATION ASSUMING FUNCTIONAL FORM FOR Q-A CURVE.  NEWT  2 */
/*     FIRST GUESS FOR ALPHA ASSIGNED IN CALLING PROGRAM.                NEWT 30 */
    *kflag = 1;
    help = 0.f;
    ichk = 0;
    i__ = 0;
L10:
    ++i__;
    *ps = psi_(alpha);
    d__ = (*ps + *c11 * *alpha + *c2) / (dpsi_(alpha) + *c11);
    if (dabs(d__) <= _BLNK__1.epsil) {
	goto L20;
    }
    *alpha -= d__;
    if (*alpha < 0.f || *alpha > 1.f || ichk == 1) {
	goto L15;
    }
    if (i__ <= 20) {
	goto L10;
    }
    *alpha += d__ / 2.f;
    ichk = 1;
    goto L10;
/*     IF NEED BE, ASSIGN NEW VALUES TO ALPHA BY MARCHING ALONG ABSCISSA.NEWT 45 */
L15:
    *alpha = help;
    help += .05f;
    i__ = 0;
    ichk = 0;
    if (help <= 1.05f) {
	goto L10;
    }
/*     ITERATION DOES NOT CONVERGE. RETURN TO MAIN FOR ERROR MESSAGE.    NEWT 51 */
    *kflag = 2;
    return 0;
L20:
    if (*alpha >= 0.f && *alpha <= 1.f) {
	return 0;
    }
    goto L15;
} /* newton_ */

#undef qo
#undef qi


