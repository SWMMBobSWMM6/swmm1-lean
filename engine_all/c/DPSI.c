/* DPSI.f -- translated by f2c (version 20200916).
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
    real aa, ab, d1, d2, aaa, cath, alf;
    integer i__;
    real r__;
} psidps_;

#define psidps_1 psidps_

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

/* Table of constant values */

static doublereal c_b9 = .6666667;
static doublereal c_b14 = .3333333;

doublereal dpsi_(real *alpha)
{
    /* System generated locals */
    real ret_val, r__1, r__2;
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *);

    /* Local variables */
    static integer nt, mmm;
    extern doublereal psi_(real *);
    static real dalpha;

/*     FINDS DERIVATIVE OF FUNCTIONAL Q-A CURVE GIVEN A/AFULL (ALPHA).   DPSI  2 */
/* *****NOTE, FOR NT=2,10,11,12, SUB PSI MUST HAVE BEEN CALLED PRIOR TO   DPSI  3 */
/*     DPSI.                                                             DPSI  4 */
/*     THIS WILL ALWAYS BE THE CASE IF DPSI IS CALLED ONLY FROM NEWTON.  DPSI  5 */
    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
    if (nt == 2) {
	goto L30;
    }
    if (nt == 10) {
	goto L100;
    }
    if (nt == 11) {
	goto L110;
    }
    if (nt == 12) {
	goto L120;
    }
/*     INCLUDE TABULAR DPSI CALC. IN CASE DPSI IS CALLED BY KLASS=2      DPSI 37 */
/*     CONDUIT.                                                          DPSI 38 */
    mmm = tables_1.mm[nt - 1];
    dalpha = tables_1.anorm[nt + 14] - tables_1.anorm[nt - 1];
    psidps_1.i__ = *alpha / dalpha + 1.f;
    if (psidps_1.i__ == mmm) {
	--psidps_1.i__;
    }
    ret_val = (tables_1.qnorm[nt + (psidps_1.i__ + 1) * 15 - 16] - 
	    tables_1.qnorm[nt + psidps_1.i__ * 15 - 16]) / (tables_1.anorm[nt 
	    + (psidps_1.i__ + 1) * 15 - 16] - tables_1.anorm[nt + 
	    psidps_1.i__ * 15 - 16]);
    return ret_val;
/*     SPECIAL FUNCTIONAL FORM FOR RECTANGULAR CONDUITS.                 DPSI 45 */
L30:
    if (*alpha <= 0.f) {
	goto L45;
    }
    if (*alpha > tables_1.alfmax[nt - 1]) {
	goto L35;
    }
    if (*alpha < 1e-4f) {
	goto L40;
    }
    ret_val = psidps_1.cath * (_BLNK__1.p6[_BLNK__1.m - 1] * *alpha / 
	    psidps_1.aaa + 1.666667f);
    return ret_val;
L35:
    ret_val = (1.f - _BLNK__1.p4[_BLNK__1.m - 1]) / (1.f - tables_1.alfmax[nt 
	    - 1]);
    return ret_val;
L40:
    if (*alpha <= 1e-30f) {
	goto L45;
    }
    d__1 = (doublereal) (*alpha * _BLNK__1.p7[_BLNK__1.m - 1]);
    ret_val = pow_dd(&d__1, &c_b9) * 1.666667f;
    return ret_val;
L45:
    ret_val = 1e-30f;
    return ret_val;
/*     FUNCTIONAL FORM FOR MODIFIED BASKET-HANDLE.                       DPSI 59 */
L100:
    if (*alpha == 0.f) {
	goto L45;
    }
    if (psidps_1.aa > _BLNK__1.geom3[_BLNK__1.m - 1]) {
	goto L105;
    }
    if (psidps_1.alf < 1e-4f) {
	goto L103;
    }
    ret_val = psidps_1.cath * (psidps_1.r__ * -1.333333f * psidps_1.alf / 
	    psidps_1.aaa + 1.666667f) * _BLNK__1.afull[_BLNK__1.m - 1] / 
	    _BLNK__1.geom3[_BLNK__1.m - 1];
    return ret_val;
L103:
    d__1 = (doublereal) (psidps_1.alf * _BLNK__1.p7[_BLNK__1.m - 1]);
    ret_val = _BLNK__1.p6[_BLNK__1.m - 1] * 1.666667f * pow_dd(&d__1, &c_b9) *
	     _BLNK__1.afull[_BLNK__1.m - 1] / _BLNK__1.geom3[_BLNK__1.m - 1];
    return ret_val;
L105:
    r__1 = *alpha + 5e-4f;
    r__2 = *alpha - 5e-4f;
    ret_val = (psi_(&r__1) - psi_(&r__2)) / .01f;
    return ret_val;
/*     FUNCTIONAL FORM FOR RECTANGULAR, TRIANGULAR BOTTOM.               DPSI 69 */
L110:
    if (*alpha == 0.f) {
	goto L45;
    }
    if (psidps_1.aa > psidps_1.ab) {
	goto L115;
    }
    d__1 = (doublereal) (*alpha);
    ret_val = _BLNK__1.p7[_BLNK__1.m - 1] * 1.333333f * pow_dd(&d__1, &c_b14);
    return ret_val;
L115:
    if (*alpha > tables_1.alfmax[nt - 1]) {
	goto L35;
    }
    ret_val = psidps_1.cath * (*alpha * -.6666667f / psidps_1.aaa * (
	    _BLNK__1.geom1[_BLNK__1.m - 1] * 2.f - _BLNK__1.geom3[_BLNK__1.m 
	    - 1]) + 1.666667f);
    return ret_val;
/*     FUNCTIONAL FORM FOR RECTANGULAR, ROUND BOTTOM.                    DPSI 77 */
L120:
    if (*alpha == 0.f) {
	goto L45;
    }
    if (psidps_1.aa > _BLNK__1.p6[_BLNK__1.m - 1]) {
	goto L125;
    }
    ret_val = (tables_1.qnorm[(psidps_1.i__ + 1) * 15 - 15] - tables_1.qnorm[
	    psidps_1.i__ * 15 - 15]) / .02f * _BLNK__1.p7[_BLNK__1.m - 1];
    return ret_val;
L125:
    if (*alpha > tables_1.alfmax[nt - 1]) {
	goto L35;
    }
    ret_val = psidps_1.cath * (1.666667f - _BLNK__1.afull[_BLNK__1.m - 1] * 
	    1.333333f / _BLNK__1.geom2[_BLNK__1.m - 1] / psidps_1.d2);
    return ret_val;
} /* dpsi_ */

