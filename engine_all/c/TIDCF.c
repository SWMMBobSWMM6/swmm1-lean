/* TIDCF.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int tidcf_(integer *ko, integer *ni, integer *maxit, integer 
	*nchtid)
{
    /* Format strings */
    static char fmt_140[] = "(\0020 KO IS\002,i3,\002 NUMBER OF TERMS IS\002"
	    ",i4,\002 MAXIMUM NUMBER OF ITERATIONS IS\002,i4,\002 TIDE CHECK "
	    "SWITCH IS\002,i2)";
    static char fmt_146[] = "(\0020 NO.      TIME        VALUE \002)";
    static char fmt_148[] = "(i4,2f12.3)";
    static char fmt_150[] = "(\002CANNOT REACH DESIRED DELTA, INCREASE EITHE"
	    "R NI OR DELTA AND TRY AGAIN\002)";
    static char fmt_152[] = "(\0020      TIME    OBSERVED    COMPUTED      D"
	    "IFF \002)";
    static char fmt_154[] = "(4f12.4)";
    static char fmt_156[] = "(\0020TOTAL\002,30x,f12.4)";
    static char fmt_158[] = "(///\002 COEFFICIENTS FOR TIDAL INPUT WAVE AT J"
	    "UNCTION\002i6//\002      A1        A2        A3        A4       "
	    " A5        A6        A7      PERIOD(HRS)\002//7f10.3,f12.2///"
	    "\002 WHERE THE WAVEFORM IS GIVEN BY\002//\002 H(J) = A1 + A2.SIN"
	    "(WT) + A3.SIN(2WT) + A4.SIN(3WT) + A5.COS(WT) + A6.COS(2WT) + A7"
	    ".COS(3WT)\002)";

    /* System generated locals */
    integer i__1, i__2, i__3;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    double cos(doublereal), sin(doublereal);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, j, k;
    static real w;
    static integer it;
    static real fj1, fj3;
    static integer nj2;
    static real del, res;
    static integer ntt;
    static real sum, diff, delta, delmax;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 0, fmt_140, 0 };
    static cilist io___7 = { 0, 0, 0, fmt_146, 0 };
    static cilist io___8 = { 0, 0, 0, fmt_148, 0 };
    static cilist io___17 = { 0, 0, 0, fmt_150, 0 };
    static cilist io___18 = { 0, 0, 0, fmt_152, 0 };
    static cilist io___21 = { 0, 0, 0, fmt_154, 0 };
    static cilist io___22 = { 0, 0, 0, fmt_156, 0 };
    static cilist io___23 = { 0, 0, 0, fmt_158, 0 };


/*                                                                       TIDC  2 */
/*                                       STAGE TIME COEFFICIENTS         TIDC  3 */
/*                                       HYDRODYNAMICS PROGRAM           TIDC  4 */
/*                                       SPECIFICATION STATEMENTS        TIDC  5 */
/*                                                                       TIDC  6 */
/*                                                                       TIDC  7 */
/*                                       CONTROL                         TIDC  8 */
/*                                                                       TIDC  9 */
/*                                                                       TIDC 12 */
/*                                       GENERAL                         TIDC 13 */
/*                                                                       TIDC 14 */
/*                                                                       TIDC 17 */
/*                                       JUNCTIONS                       TIDC 18 */
/*                                                                       TIDC 19 */
/*                                                                       TIDC 24 */
/*                                       CHANNELS                        TIDC 25 */
/*                                                                       TIDC 26 */
/*                                                                       TIDC 31 */
/*                                       PRINTOUT AND PLOTTING           TIDC 32 */
/*                                                                       TIDC 33 */
/*                                                                       TIDC 37 */
/*                                       STAGE-TIME COEFFICIENTS         TIDC 38 */
/*                                                                       TIDC 39 */
/*                                                                       TIDC 42 */
/*                                       STORMWATER                      TIDC 43 */
/*                                                                       TIDC 44 */
/*                                                                       TIDC 47 */
/*                                       TAPES                           TIDC 48 */
/*                                                                       TIDC 49 */
/*                                                                       TIDC 51 */
/*                                                                       TIDC 52 */
/*                                       TIDE COEFFICIENTS               TIDC 53 */
/*                                                                       TIDC 54 */
/*                                                                       TIDC 55 */
/*                                       TYPE DESIGNATION                TIDC 56 */
/*                                                                       TIDC 57 */
/*                                                                       TIDC 60 */
/*                                       TIDAL CURVE FIT, 7 TERM         TIDC 61 */
/*                                       SINUSOIDAL EQUATION             TIDC 62 */
/*                                                                       TIDC 63 */
    io___1.ciunit = contr_1.n6;
    s_wsfe(&io___1);
    do_fio(&c__1, (char *)&(*ko), (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&(*ni), (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&(*maxit), (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&(*nchtid), (ftnlen)sizeof(integer));
    e_wsfe();
/*                                       IF KO EQUALS ONE, PROGRAM WILL  TIDC 67 */
/*                                       READ FOUR POINTS OF INFORMATION TIDC 68 */
/*                                       AND EXPAND THEM FOR A FULL TIDE TIDC 69 */
/*                                                                       TIDC 70 */
/*                                       NT IS THE NUMBER OF INFORMATION TIDC 71 */
/*                                       POINTS                          TIDC 72 */
/*                                       MAXIT IS THE MAXIMUM NUMBER OF  TIDC 73 */
/*                                       ITERATIONS                      TIDC 74 */
/*                                       IF NCHTID EQUALS ONE, TIDAL     TIDC 75 */
/*                                       INPUT-OUTPUT WILL BE PRINTED    TIDC 76 */
/*                                                                       TIDC 77 */
/*                                       DELTA IS THE ACCURACY           TIDC 78 */
/*                                       LIMIT IN FEET                   TIDC 79 */
/*                                                                       TIDC 80 */
    delta = .005f;
    ntt = 7;
    w = 6.2831799999999998f / _BLNK__1.period;
    if (*ko == 0) {
	goto L225;
    }
    _BLNK__1.tt[49] = _BLNK__1.tt[0] + _BLNK__1.period;
    _BLNK__1.yy[49] = _BLNK__1.yy[0];
    for (i__ = 1; i__ <= 4; ++i__) {
	j = i__ + 1;
	if (j > 4) {
	    j = 50;
	}
	++(*ni);
	_BLNK__1.tt[*ni - 1] = (_BLNK__1.tt[i__ - 1] * 3.f + _BLNK__1.tt[j - 
		1]) / 4.f;
	_BLNK__1.yy[*ni - 1] = _BLNK__1.yy[i__ - 1] * .8535f + _BLNK__1.yy[j 
		- 1] * .1465f;
	++(*ni);
	_BLNK__1.tt[*ni - 1] = (_BLNK__1.tt[i__ - 1] + _BLNK__1.tt[j - 1]) / 
		2.f;
	_BLNK__1.yy[*ni - 1] = (_BLNK__1.yy[i__ - 1] + _BLNK__1.yy[j - 1]) / 
		2.f;
	++(*ni);
	_BLNK__1.tt[*ni - 1] = (_BLNK__1.tt[i__ - 1] + _BLNK__1.tt[j - 1] * 
		3.f) / 4.f;
	_BLNK__1.yy[*ni - 1] = _BLNK__1.yy[i__ - 1] * .1465f + _BLNK__1.yy[j 
		- 1] * .8535f;
/* L220: */
    }
L225:
    if (*nchtid != 1) {
	goto L240;
    }
    io___7.ciunit = contr_1.n6;
    s_wsfe(&io___7);
    e_wsfe();
    io___8.ciunit = contr_1.n6;
    s_wsfe(&io___8);
    i__1 = *ni;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.tt[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.yy[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
L240:
    i__1 = ntt;
    for (j = 1; j <= i__1; ++j) {
	i__2 = ntt;
	for (k = 1; k <= i__2; ++k) {
/* L260: */
	    _BLNK__1.sxx[k + j * 10 - 11] = 0.f;
	}
	_BLNK__1.aa[j - 1] = 0.f;
/* L280: */
	_BLNK__1.sxy[j - 1] = 0.f;
    }
    nj2 = ntt / 2 + 1;
    i__1 = *ni;
    for (i__ = 1; i__ <= i__1; ++i__) {
	i__2 = ntt;
	for (j = 1; j <= i__2; ++j) {
	    fj1 = (real) (j - 1);
	    fj3 = (real) (j - nj2);
	    if (j <= nj2) {
		goto L300;
	    }
	    _BLNK__1.xx[j - 1] = cos(fj3 * w * _BLNK__1.tt[i__ - 1]);
	    goto L320;
L300:
	    _BLNK__1.xx[j - 1] = sin(fj1 * w * _BLNK__1.tt[i__ - 1]);
	    if (j == 1) {
		_BLNK__1.xx[j - 1] = 1.f;
	    }
L320:
	    _BLNK__1.sxy[j - 1] += _BLNK__1.xx[j - 1] * _BLNK__1.yy[i__ - 1];
	}
	i__2 = ntt;
	for (j = 1; j <= i__2; ++j) {
	    i__3 = ntt;
	    for (k = 1; k <= i__3; ++k) {
/* L340: */
		_BLNK__1.sxx[k + j * 10 - 11] += _BLNK__1.xx[k - 1] * 
			_BLNK__1.xx[j - 1];
	    }
	}
/* L360: */
    }
    it = 0;
L380:
    ++it;
    delmax = 0.f;
    i__1 = ntt;
    for (k = 1; k <= i__1; ++k) {
	sum = 0.f;
	i__3 = ntt;
	for (j = 1; j <= i__3; ++j) {
	    if (j == k) {
		goto L400;
	    }
	    sum -= _BLNK__1.aa[j - 1] * _BLNK__1.sxx[k + j * 10 - 11];
L400:
	    ;
	}
	sum = (sum + _BLNK__1.sxy[k - 1]) / _BLNK__1.sxx[k + k * 10 - 11];
	del = (r__1 = sum - _BLNK__1.aa[k - 1], dabs(r__1));
	if (del > delmax) {
	    delmax = del;
	}
/* L420: */
	_BLNK__1.aa[k - 1] = sum;
    }
    if (it >= *maxit) {
	goto L440;
    }
    if (delmax > delta) {
	goto L380;
    }
    goto L460;
L440:
    io___17.ciunit = contr_1.n6;
    s_wsfe(&io___17);
    e_wsfe();
    s_stop("6666", (ftnlen)4);
L460:
    _BLNK__1.a1 = _BLNK__1.aa[0];
    _BLNK__1.a2 = _BLNK__1.aa[1];
    _BLNK__1.a3 = _BLNK__1.aa[2];
    _BLNK__1.a4 = _BLNK__1.aa[3];
    _BLNK__1.a5 = _BLNK__1.aa[4];
    _BLNK__1.a6 = _BLNK__1.aa[5];
    _BLNK__1.a7 = _BLNK__1.aa[6];
    if (*nchtid != 1) {
	goto L540;
    }
    io___18.ciunit = contr_1.n6;
    s_wsfe(&io___18);
    e_wsfe();
    res = 0.f;
    i__1 = *ni;
    for (i__ = 1; i__ <= i__1; ++i__) {
	sum = 0.f;
	i__3 = ntt;
	for (j = 2; j <= i__3; ++j) {
	    fj1 = (real) (j - 1);
	    fj3 = (real) (j - nj2);
	    if (j <= nj2) {
		goto L480;
	    }
	    sum += _BLNK__1.aa[j - 1] * cos(fj3 * w * _BLNK__1.tt[i__ - 1]);
	    goto L500;
L480:
	    sum += _BLNK__1.aa[j - 1] * sin(fj1 * w * _BLNK__1.tt[i__ - 1]);
L500:
	    ;
	}
	sum += _BLNK__1.aa[0];
	diff = sum - _BLNK__1.yy[i__ - 1];
	res += dabs(diff);
/* L520: */
	io___21.ciunit = contr_1.n6;
	s_wsfe(&io___21);
	do_fio(&c__1, (char *)&_BLNK__1.tt[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.yy[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&sum, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&diff, (ftnlen)sizeof(real));
	e_wsfe();
    }
    io___22.ciunit = contr_1.n6;
    s_wsfe(&io___22);
    do_fio(&c__1, (char *)&res, (ftnlen)sizeof(real));
    e_wsfe();
L540:
/*                                                                       TIDC177 */
/*                                       CONSTANTS FOR INPUT WAVE FORM   TIDC178 */
/*                                                                       TIDC179 */
    io___23.ciunit = contr_1.n6;
    s_wsfe(&io___23);
    do_fio(&c__1, (char *)&_BLNK__1.jgw, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.a1, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a2, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a3, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a4, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a5, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a6, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a7, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.period, (ftnlen)sizeof(real));
    e_wsfe();
    return 0;
} /* tidcf_ */

