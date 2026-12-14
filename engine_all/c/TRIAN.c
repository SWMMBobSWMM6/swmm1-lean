/* TRIAN.f -- translated by f2c (version 20200916).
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
    integer n5, n6, n20, n21, ntcyc, nqcyc, nhcyc, nt, nqswrt;
    real deltq, delt, tzero;
    integer iswch[10];
} contr_;

#define contr_1 contr_

Extern struct {
    real alpha[30];
    integer nj, nc, icyc, kcyc, ncyc;
    real wind, wdir, evap, precp[50];
    integer nexit;
    real h__[100], hn[100], ht[100], hbar[100], have[100];
    integer nchan[800]	/* was [100][8] */, ipoint[800]	/* was [100][8] */;
    real as[100], vol[100], x[100], y[100], dep[100], cof[100], qin[100], qou[
	    100], qinst[100], qinbar[100], qoubar[100], len[225];
    integer njunc[450]	/* was [225][2] */;
    real b[225], r__[225], a[225], at[225], ak[225], q[225], qbar[225], qave[
	    225], v[225], vt[225], vbar[225], fwind[225];
    integer numch[225], ntemp[8], nclos[225], nprt, iprt, nhprt, jprt[50];
    real prth[1500]	/* was [30][50] */;
    integer nqprt, cprt[50];
    real prtv[1500]	/* was [30][50] */, prtq[1500]	/* was [30][50] */;
    integer idum[12], icol[10], ltime, nplt, npdel, jplt[50];
    real hplt[50], yy[50], tt[50], aa[10], xx[10], sxx[100]	/* was [10][
	    10] */, sxy[10], a1, a2, a3, a4, a5, a6, a7, period;
    integer jgw;
    real title[30];
    integer njsw;
    real qe[40]	/* was [20][2] */;
    integer jsw[20];
    real rain[100];
    integer intime[100], inrain, jbound[20], jjboun;
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    integer incnt, ioutct, jin[10], jout[10], nscrat[5];
} tapes_;

#define tapes_1 tapes_

Extern struct {
    real t[5];
    integer nx[5];
} tri_;

#define tri_1 tri_

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int trian_(integer *ii, integer *jj, integer *kk, integer *
	ll)
{
    /* Format strings */
    static char fmt_102[] = "(\002 NEGATIVE WIDTH CHANNEL NO.\002,i5,\002   "
	    "WIDTH =\002,e12.4)";

    /* System generated locals */
    integer i__1, i__2, i__3;
    real r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static real c__, g;
    static integer i__, j, k, m, n, nb, nn;
    static real sub;

    /* Fortran I/O blocks */
    static cilist io___10 = { 0, 6, 0, fmt_102, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_102, 0 };


/*                                       SUBROUTINE TRIAN                TRIA  2 */
/*                                       HYDRODYNAMICS PROGRAM           TRIA  3 */
/*                                       SPECIFICATION STATEMENTS        TRIA  4 */
/*                                                                       TRIA  5 */
/*                                                                       TRIA  6 */
/*                                       CONTROL                         TRIA  7 */
/*                                                                       TRIA  8 */
/*                                                                       TRIA 11 */
/*                                       GENERAL                         TRIA 12 */
/*                                                                       TRIA 13 */
/*                                                                       TRIA 16 */
/*                                       JUNCTIONS                       TRIA 17 */
/*                                                                       TRIA 18 */
/*                                                                       TRIA 23 */
/*                                       CHANNELS                        TRIA 24 */
/*                                                                       TRIA 25 */
/*                                                                       TRIA 30 */
/*                                       PRINTOUT AND PLOTTING           TRIA 31 */
/*                                                                       TRIA 32 */
/*                                                                       TRIA 36 */
/*                                       STAGE-TIME COEFFICIENTS         TRIA 37 */
/*                                                                       TRIA 38 */
/*                                                                       TRIA 41 */
/*                                       STORMWATER                      TRIA 42 */
/*                                                                       TRIA 43 */
/*                                                                       TRIA 46 */
/*                                       TAPES                           TRIA 47 */
/*                                                                       TRIA 48 */
/*                                                                       TRIA 50 */
/*                                                                       TRIA 51 */
/*                                                                       TRIA 53 */
/*                                                                       TRIA 54 */
/*                                       TYPE DESIGNATIONS               TRIA 55 */
/*                                                                       TRIA 56 */
    if (*ii != 0) {
	goto L300;
    }
/*                                                                       TRIA 60 */
/*                                       ZERO POINTER ARRAY              TRIA 61 */
    i__1 = _BLNK__1.nj;
    for (i__ = 1; i__ <= i__1; ++i__) {
	for (j = 1; j <= 8; ++j) {
	    _BLNK__1.ipoint[i__ + j * 100 - 101] = 0;
	    _BLNK__1.nchan[i__ + j * 100 - 101] = 0;
/* L250: */
	}
    }
    return 0;
/*                                                                       TRIA 68 */
/*                                       SET UP TRIANGLE PARAMETERS      TRIA 69 */
/*                                                                       TRIA 70 */
L300:
    tri_1.nx[0] = *ii;
    tri_1.nx[1] = *jj;
    tri_1.nx[2] = *kk;
    tri_1.nx[3] = *ii;
    tri_1.nx[4] = *jj;
/* Computing 2nd power */
    r__1 = _BLNK__1.x[*jj - 1] - _BLNK__1.x[*kk - 1];
/* Computing 2nd power */
    r__2 = _BLNK__1.y[*jj - 1] - _BLNK__1.y[*kk - 1];
    tri_1.t[0] = r__1 * r__1 + r__2 * r__2;
/* Computing 2nd power */
    r__1 = _BLNK__1.x[*kk - 1] - _BLNK__1.x[*ii - 1];
/* Computing 2nd power */
    r__2 = _BLNK__1.y[*kk - 1] - _BLNK__1.y[*ii - 1];
    tri_1.t[1] = r__1 * r__1 + r__2 * r__2;
/* Computing 2nd power */
    r__1 = _BLNK__1.x[*ii - 1] - _BLNK__1.x[*jj - 1];
/* Computing 2nd power */
    r__2 = _BLNK__1.y[*ii - 1] - _BLNK__1.y[*jj - 1];
    tri_1.t[2] = r__1 * r__1 + r__2 * r__2;
    tri_1.t[3] = tri_1.t[0];
    tri_1.t[4] = tri_1.t[1];
/*                                                                       TRIA 82 */
/*                                       DO ALL THREE SIDES              TRIA 83 */
/*                                                                       TRIA 84 */
    nb = 2;
    if (*ll == 0) {
	nb = 1;
    }
    i__1 = nb;
    for (n = 1; i__1 < 0 ? n >= 3 : n <= 3; n += i__1) {
/*                                                                       TRIA 88 */
/*                                       LOCATE CHANNELS ON POINTER ARRAYTRIA 89 */
/*                                                                       TRIA 90 */
/* Computing MIN */
	i__2 = tri_1.nx[n], i__3 = tri_1.nx[n + 1];
	i__ = min(i__2,i__3);
/* Computing MAX */
	i__2 = tri_1.nx[n], i__3 = tri_1.nx[n + 1];
	j = max(i__2,i__3);
	for (k = 1; k <= 8; ++k) {
	    if (_BLNK__1.ipoint[i__ + k * 100 - 101] == j) {
		goto L370;
	    }
	    if (_BLNK__1.ipoint[i__ + k * 100 - 101] == 0) {
		goto L360;
	    }
/* L350: */
	}
L360:
	_BLNK__1.ipoint[i__ + k * 100 - 101] = j;
	++_BLNK__1.nc;
	_BLNK__1.nchan[i__ + k * 100 - 101] = _BLNK__1.nc;
L370:
	m = _BLNK__1.nchan[i__ + k * 100 - 101];
/*                                                                       TRIA101 */
/*                                       M IS CHANNEL NUMBER JUST        TRIA102 */
/*                                       ASSIGNED                        TRIA103 */
/*                                                                       TRIA104 */
	_BLNK__1.njunc[m - 1] = i__;
	_BLNK__1.njunc[m + 224] = j;
	sub = tri_1.t[n] + tri_1.t[n + 1] - tri_1.t[n - 1];
	g = sqrt(tri_1.t[n - 1]) / 2.f;
	_BLNK__1.len[m - 1] = g * 2.f;
/* Computing 2nd power */
	r__1 = sub;
	c__ = g / sqrt(tri_1.t[n + 1] * 4.f * tri_1.t[n] - r__1 * r__1) * sub;
	g = g / 2.f * c__;
	_BLNK__1.as[i__ - 1] += g;
	_BLNK__1.as[j - 1] += g;
	if (c__ <= 0.f) {
	    s_wsfe(&io___10);
	    do_fio(&c__1, (char *)&m, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&c__, (ftnlen)sizeof(real));
	    e_wsfe();
	}
	_BLNK__1.b[m - 1] += c__;
	_BLNK__1.r__[m - 1] = (_BLNK__1.dep[i__ - 1] + _BLNK__1.dep[j - 1]) / 
		2.f;
	_BLNK__1.a[m - 1] = _BLNK__1.b[m - 1] * _BLNK__1.r__[m - 1];
	_BLNK__1.ak[m - 1] = (_BLNK__1.cof[i__ - 1] + _BLNK__1.cof[j - 1]) / 
		2.f;
	_BLNK__1.v[m - 1] = 0.f;
/* L600: */
    }
    if (*ll == 0) {
	return 0;
    }
    for (nn = 3; nn <= 4; ++nn) {
/* Computing MIN */
	i__1 = tri_1.nx[nn - 1];
	i__ = min(i__1,*ll);
/* Computing MAX */
	i__1 = tri_1.nx[nn - 1];
	j = max(i__1,*ll);
	for (k = 1; k <= 8; ++k) {
	    if (_BLNK__1.ipoint[i__ + k * 100 - 101] == j) {
		goto L640;
	    }
	    if (_BLNK__1.ipoint[i__ + k * 100 - 101] == 0) {
		goto L630;
	    }
/* L620: */
	}
L630:
	_BLNK__1.ipoint[i__ + k * 100 - 101] = j;
	++_BLNK__1.nc;
	_BLNK__1.nchan[i__ + k * 100 - 101] = _BLNK__1.nc;
L640:
	m = _BLNK__1.nchan[i__ + k * 100 - 101];
	_BLNK__1.njunc[m - 1] = i__;
	_BLNK__1.njunc[m + 224] = j;
	sub = tri_1.t[2] + tri_1.t[3] - tri_1.t[1];
	g = sqrt(tri_1.t[1]) / 2.f;
	_BLNK__1.len[m - 1] = g;
/* Computing 2nd power */
	r__1 = sub;
	c__ = g / sqrt(tri_1.t[2] * 4.f * tri_1.t[3] - r__1 * r__1) * sub;
	g = g / 2.f * c__;
	_BLNK__1.as[i__ - 1] += g / 2.f;
	_BLNK__1.as[j - 1] += g / 2.f;
	if (c__ <= 0.f) {
	    s_wsfe(&io___12);
	    do_fio(&c__1, (char *)&m, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&c__, (ftnlen)sizeof(real));
	    e_wsfe();
	}
	_BLNK__1.b[m - 1] += c__;
	_BLNK__1.r__[m - 1] = (_BLNK__1.dep[i__ - 1] + _BLNK__1.dep[j - 1]) / 
		2.f;
	_BLNK__1.a[m - 1] = _BLNK__1.b[m - 1] * _BLNK__1.r__[m - 1];
	_BLNK__1.ak[m - 1] = (_BLNK__1.cof[i__ - 1] + _BLNK__1.cof[j - 1]) / 
		2.f;
	_BLNK__1.v[m - 1] = 0.f;
/* L750: */
    }
    return 0;
} /* trian_ */

