/* PSI.f -- translated by f2c (version 20200916).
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

static doublereal c_b7 = .6666667;
static doublereal c_b12 = 1.333333;

doublereal psi_(real *alpha)
{
    /* System generated locals */
    real ret_val;
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *);

    /* Local variables */
    static real rh;
    static integer nt;
    extern doublereal radh_(real *);
    static real dalpha;

/*     FINDS Q/QFULL (PSI) GIVEN A/AFULL (ALPHA) FOR FUNCTIONAL Q-A CURVEPSI   2 */
    ret_val = 0.f;
    if (*alpha <= 0.f) {
	return ret_val;
    }
    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
    if (nt == 2) {
	goto L20;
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
/*     INCLUDE TABULAR PSI CALC. IN CASE PSI IS CALLED BY KLASS=2 CONDUITPSI  36 */
    dalpha = tables_1.anorm[nt + 14] - tables_1.anorm[nt - 1];
    psidps_1.i__ = *alpha / dalpha + 1.f;
    ret_val = tables_1.qnorm[nt + psidps_1.i__ * 15 - 16] + (tables_1.qnorm[
	    nt + (psidps_1.i__ + 1) * 15 - 16] - tables_1.qnorm[nt + 
	    psidps_1.i__ * 15 - 16]) / dalpha * (*alpha - tables_1.anorm[nt + 
	    psidps_1.i__ * 15 - 16]);
    return ret_val;
/*     SPECIAL FUNCTIONAL FORM FOR RECTANGULAR CONDUITS.                 PSI  42 */
L20:
    psidps_1.r__ = _BLNK__1.p5[_BLNK__1.m - 1];
    if (*alpha > tables_1.alfmax[nt - 1]) {
	goto L25;
    }
    psidps_1.aaa = psidps_1.r__ * 2.f * *alpha + 1.f;
    d__1 = (doublereal) (*alpha * _BLNK__1.p7[_BLNK__1.m - 1] / psidps_1.aaa);
    psidps_1.cath = pow_dd(&d__1, &c_b7);
    ret_val = *alpha * psidps_1.cath;
    return ret_val;
L25:
    ret_val = _BLNK__1.p4[_BLNK__1.m - 1] + (*alpha - tables_1.alfmax[nt - 1])
	     * (1.f - _BLNK__1.p4[_BLNK__1.m - 1]) / (1.f - tables_1.alfmax[
	    nt - 1]);
    return ret_val;
/*     FUNCTIONAL FORM FOR MODIFIED BASKET-HANDLE.                       PSI  51 */
L100:
    psidps_1.aa = *alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    if (psidps_1.aa > _BLNK__1.geom3[_BLNK__1.m - 1]) {
	goto L105;
    }
    psidps_1.alf = psidps_1.aa / _BLNK__1.geom3[_BLNK__1.m - 1];
    psidps_1.r__ = _BLNK__1.geom1[_BLNK__1.m - 1] / _BLNK__1.geom2[_BLNK__1.m 
	    - 1];
    psidps_1.aaa = psidps_1.alf * 2.f * psidps_1.r__ + 1.f;
    d__1 = (doublereal) (psidps_1.alf * _BLNK__1.p7[_BLNK__1.m - 1] / 
	    psidps_1.aaa);
    psidps_1.cath = pow_dd(&d__1, &c_b7) * _BLNK__1.p6[_BLNK__1.m - 1];
    ret_val = psidps_1.alf * psidps_1.cath;
    return ret_val;
L105:
    rh = radh_(&psidps_1.aa);
    d__1 = (doublereal) rh;
    ret_val = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] * psidps_1.aa * pow_dd(&
	    d__1, &c_b7) / _BLNK__1.p1[_BLNK__1.m - 1];
    return ret_val;
/*     FUNCTIONAL FORM FOR RECTANGULAR, TRIANGULAR BOTTOM.               PSI  63 */
L110:
    psidps_1.ab = _BLNK__1.geom3[_BLNK__1.m - 1] * _BLNK__1.geom2[_BLNK__1.m 
	    - 1] / 2.f;
    psidps_1.aa = *alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    if (psidps_1.aa > psidps_1.ab) {
	goto L115;
    }
    d__1 = (doublereal) (*alpha);
    ret_val = _BLNK__1.p7[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b12);
    return ret_val;
L115:
    if (*alpha > tables_1.alfmax[nt - 1]) {
	goto L25;
    }
    psidps_1.aaa = _BLNK__1.geom3[_BLNK__1.m - 1] / _BLNK__1.p5[_BLNK__1.m - 
	    1] - _BLNK__1.geom3[_BLNK__1.m - 1] + (_BLNK__1.geom1[_BLNK__1.m 
	    - 1] * 2.f - _BLNK__1.geom3[_BLNK__1.m - 1]) * *alpha;
    d__1 = (doublereal) (*alpha * _BLNK__1.p6[_BLNK__1.m - 1] / psidps_1.aaa);
    psidps_1.cath = pow_dd(&d__1, &c_b7);
    ret_val = *alpha * psidps_1.cath;
    return ret_val;
/*     FUNCTIONAL FORM FOR RECTANGULAR, ROUND BOTTOM.                    PSI  74 */
L120:
    psidps_1.aa = *alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    if (psidps_1.aa > _BLNK__1.p6[_BLNK__1.m - 1]) {
	goto L125;
    }
    psidps_1.alf = *alpha * _BLNK__1.afull[_BLNK__1.m - 1] / (_BLNK__1.geom3[
	    _BLNK__1.m - 1] * 3.1415965f * _BLNK__1.geom3[_BLNK__1.m - 1]);
    psidps_1.i__ = psidps_1.alf / .02f + 1.f;
    ret_val = tables_1.qnorm[psidps_1.i__ * 15 - 15] + (tables_1.qnorm[(
	    psidps_1.i__ + 1) * 15 - 15] - tables_1.qnorm[psidps_1.i__ * 15 - 
	    15]) / .02f * (psidps_1.alf - tables_1.anorm[psidps_1.i__ * 15 - 
	    15]);
    ret_val *= _BLNK__1.p7[_BLNK__1.m - 1];
    return ret_val;
L125:
    if (*alpha > tables_1.alfmax[nt - 1]) {
	goto L25;
    }
    psidps_1.d1 = _BLNK__1.geom3[_BLNK__1.m - 1] * _BLNK__1.p5[_BLNK__1.m - 1]
	     + _BLNK__1.geom1[_BLNK__1.m - 1] * 2.f + _BLNK__1.geom2[
	    _BLNK__1.m - 1];
    psidps_1.d2 = _BLNK__1.geom3[_BLNK__1.m - 1] * _BLNK__1.p5[_BLNK__1.m - 1]
	     + 2.f / _BLNK__1.geom2[_BLNK__1.m - 1] * (_BLNK__1.afull[
	    _BLNK__1.m - 1] * *alpha - _BLNK__1.p6[_BLNK__1.m - 1]);
    d__1 = (doublereal) (*alpha * psidps_1.d1 / psidps_1.d2);
    psidps_1.cath = pow_dd(&d__1, &c_b7);
    ret_val = *alpha * psidps_1.cath;
    return ret_val;
} /* psi_ */

