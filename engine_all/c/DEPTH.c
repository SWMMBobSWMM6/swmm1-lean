/* DEPTH.f -- translated by f2c (version 20200916).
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

doublereal depth_(real *alpha)
{
    /* System generated locals */
    real ret_val, r__1;

    /* Builtin functions */
    double sqrt(doublereal);

    /* Local variables */
    static integer i__;
    static real aa, ab, dd;
#define qi ((real *)&_BLNK__1 + 960)
#define qo ((real *)&_BLNK__1 + 1120)
    static integer nt;
    static real alf, dalpha;

/*     COMPUTES NORMALIZED DEPTH IN CONDUIT GIVEN NORMALIZED AREA, ALPHA.DEPT  2 */
    if (*alpha == 0.f) {
	goto L80;
    }
    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
/*     KDEPTH(NT) = 1 FOR CONDUIT WITH A FUNCTIONAL D-A RELATIONSHIP.    DEPT 32 */
/*     KDEPTH(NT) = 2 FOR CONDUIT WITH A TABULAR D-A RELATIONSHIP.       DEPT 33 */
/*     KDEPTH(NT) = 3 FOR ELEMENT OTHER THAN CONDUIT.                    DEPT 34 */
    if (tables_1.kdepth[nt - 1] == 2) {
	goto L50;
    }
    if (nt == 2) {
	goto L80;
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
/*     ROUTINE FOR TABULAR D-A CURVE.                                    DEPT 40 */
/*     LINEAR  INTRPOLATION BETWEEN TABULAR POINTS IS USED.              DEPT 41 */
L50:
    dalpha = tables_1.anorm[nt + 14] - tables_1.anorm[nt - 1];
    i__ = *alpha / dalpha + 1.f;
    ret_val = tables_1.dnorm[nt + i__ * 15 - 16] + (*alpha - tables_1.anorm[
	    nt + i__ * 15 - 16]) / dalpha * (tables_1.dnorm[nt + (i__ + 1) * 
	    15 - 16] - tables_1.dnorm[nt + i__ * 15 - 16]);
    return ret_val;
/*     IN RECTANGULAR CONDUIT, NORMALIZED DEPTH EQUALS NORMALIZED AREA.  DEPT 47 */
L80:
    ret_val = *alpha;
    return ret_val;
/*     FUNCTIONAL FORM FOR MODIFIED BASKET-HANDLE.                       DEPT 50 */
L100:
    aa = *alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    if (aa > _BLNK__1.geom3[_BLNK__1.m - 1]) {
	goto L105;
    }
    ret_val = aa / _BLNK__1.geom2[_BLNK__1.m - 1] / (_BLNK__1.geom1[
	    _BLNK__1.m - 1] + _BLNK__1.geom2[_BLNK__1.m - 1] / 2.f);
    return ret_val;
L105:
    alf = (aa - _BLNK__1.geom3[_BLNK__1.m - 1] + _BLNK__1.p5[_BLNK__1.m - 1] /
	     2.f) / _BLNK__1.p5[_BLNK__1.m - 1];
    i__ = alf / .02f + 1.f;
    dd = tables_1.dnorm[i__ * 15 - 15] + (alf - tables_1.anorm[i__ * 15 - 15])
	     / .02f * (tables_1.dnorm[(i__ + 1) * 15 - 15] - tables_1.dnorm[
	    i__ * 15 - 15]);
    ret_val = ((dd - .5f) * _BLNK__1.geom2[_BLNK__1.m - 1] + _BLNK__1.geom1[
	    _BLNK__1.m - 1]) / (_BLNK__1.geom1[_BLNK__1.m - 1] + 
	    _BLNK__1.geom2[_BLNK__1.m - 1] / 2.f);
    return ret_val;
/*     FUNCTIONAL FORM FOR RECTANGULAR, TRIANGULAR BOTTOM.               DEPT 60 */
L110:
    aa = *alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    ab = _BLNK__1.geom3[_BLNK__1.m - 1] * _BLNK__1.geom2[_BLNK__1.m - 1] / 
	    2.f;
    if ((r__1 = aa - ab) < 0.f) {
	goto L111;
    } else if (r__1 == 0) {
	goto L113;
    } else {
	goto L115;
    }
L111:
    ret_val = _BLNK__1.geom3[_BLNK__1.m - 1] / _BLNK__1.geom1[_BLNK__1.m - 1] 
	    * sqrt(aa / ab);
    return ret_val;
L113:
    ret_val = _BLNK__1.geom3[_BLNK__1.m - 1] / _BLNK__1.geom1[_BLNK__1.m - 1];
    return ret_val;
L115:
    ret_val = (_BLNK__1.geom3[_BLNK__1.m - 1] + (aa - ab) / _BLNK__1.geom2[
	    _BLNK__1.m - 1]) / _BLNK__1.geom1[_BLNK__1.m - 1];
    return ret_val;
/*     FUNCTIONAL FORM FOR RECTANGULAR, ROUND BOTTOM.                    DEPT 70 */
L120:
    aa = *alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    if (aa > _BLNK__1.p6[_BLNK__1.m - 1]) {
	goto L125;
    }
    alf = *alpha * _BLNK__1.afull[_BLNK__1.m - 1] / (_BLNK__1.geom3[
	    _BLNK__1.m - 1] * 3.1415965f * _BLNK__1.geom3[_BLNK__1.m - 1]);
    i__ = alf / .02f + 1.f;
    ret_val = tables_1.dnorm[i__ * 15 - 15] + (tables_1.dnorm[(i__ + 1) * 15 
	    - 15] - tables_1.dnorm[i__ * 15 - 15]) / .02f * (alf - 
	    tables_1.anorm[i__ * 15 - 15]);
    ret_val = ret_val * 2.f * _BLNK__1.geom3[_BLNK__1.m - 1] / (_BLNK__1.p2[
	    _BLNK__1.m - 1] * _BLNK__1.dist[_BLNK__1.m - 1]);
    return ret_val;
L125:
    dd = _BLNK__1.p2[_BLNK__1.m - 1] * _BLNK__1.dist[_BLNK__1.m - 1] - 
	    _BLNK__1.geom1[_BLNK__1.m - 1];
    ret_val = (dd + (aa - _BLNK__1.p6[_BLNK__1.m - 1]) / _BLNK__1.geom2[
	    _BLNK__1.m - 1]) / (_BLNK__1.p2[_BLNK__1.m - 1] * _BLNK__1.dist[
	    _BLNK__1.m - 1]);
    return ret_val;
} /* depth_ */

#undef qo
#undef qi


