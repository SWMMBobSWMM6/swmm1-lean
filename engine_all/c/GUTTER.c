/* GUTTER.f -- translated by f2c (version 20200916).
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
    integer incnt, ioutct, jin[10], jout[10], nscrat[5];
} tapes_;

#define tapes_1 tapes_

Extern struct {
    integer nw, ng, nin;
    real histog, train, delt, delt2;
    integer now, nog, nstep;
    real tarea, time, time2, ri, rloss, sumr, sumi, sumoff, sumst, tzero;
    integer ning;
    real wflow[160], wwidth[160], warea[160], wslope[160], wn[160], wstore[
	    480]	/* was [160][3] */, wlmax[160], wlmin[160], decay[160]
	    , wdepth[480]	/* was [160][3] */, wcon[480]	/* was [160][
	    3] */;
    integer namew[160];
    real pcimp[160], gflow[160], gwidth[160], glen[160], gslope[160], gs1[160]
	    , gs2[160], gn[160], gdepth[160], gcon[160];
    integer npg[160];
    real dfull[160];
    integer ngut[160];
    real sumqw[160], pctzer;
    integer nwtog[1600]	/* was [160][10] */, ngtog[1600]	/* was [160][
	    10] */, nwtoi[10], ngtoi[160];
    real rain[1600]	/* was [160][10] */;
    integer nhyet[160], nrain, nrgag, nhisto;
    real thisto, qsur[160], deld[160], qin[160];
    integer iprnt[160], isave[160], nprnt, nsave;
    real outflw[160];
    integer interv, intcnt;
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static doublereal c_b15 = 1.6666667;
static doublereal c_b16 = .66666667;
static integer c__1 = 1;

/* Subroutine */ int gutter_(void)
{
    /* Format strings */
    static char fmt_1000[] = "(\002 CHECK RESULTS.  NOT CONVERGED IN *GUTT"
	    "ER*\002,f8.0,i6,2e12.5)";
    static char fmt_9010[] = "(i4,f6.2,10f10.2,/(10x,10f10.2))";
    static char fmt_9000[] = "(\002 GUTTER\002,i4,\002 SURCHARGED, SURCHAR"
	    "GE=\002f10.0,\002 CUFT,FLOW=\002f10.1,\002 CFS\002)";

    /* System generated locals */
    integer i__1, i__2;
    real r__1, r__2;
    doublereal d__1, d__2;

    /* Builtin functions */
    double sqrt(doublereal), sin(doublereal), cos(doublereal), pow_dd(
	    doublereal *, doublereal *);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void),
	     s_wsue(cilist *), do_uio(integer *, char *, ftnlen), e_wsue(void)
	    ;

    /* Local variables */
    static real f;
    static integer i__, j, n;
    static real d0, d1, df;
    static integer jk, nx;
    static real ax0, ax1, wp0, wp1, del, rad0, rad1, dax1, dwp1;
    static integer iflg;
    static real delv, flow;
    static integer nout;
    static real flow0, flow1, ddelv, timem, dflow1;
    static integer ntimeh, ntqual;

    /* Fortran I/O blocks */
    static cilist io___28 = { 0, 6, 0, fmt_1000, 0 };
    static cilist io___31 = { 0, 6, 0, fmt_9010, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_9000, 0 };
    static cilist io___33 = { 0, 0, 0, 0, 0 };
    static cilist io___34 = { 0, 0, 0, 0, 0 };


/*                                                                       GUTT  2 */
/*     THIS SUBROUTINE COMPUTES THE INSTANTANEOUS WATER DEPTH            GUTT  3 */
/*          AND FLOW RATE FOR THE GUTTERS/PIPES                          GUTT  4 */
/*                                                                       GUTT  5 */
/* *************** SPECIFICATION STATEMENTS                               GUTT  6 */
/*                                                                       GUTT  7 */
    nout = tapes_1.jout[tapes_1.ioutct - 1];
    ntqual = tapes_1.nscrat[0];
/*                                                                       GUTT 24 */
    i__1 = _BLNK__1.nog;
    for (n = 1; n <= i__1; ++n) {
	j = _BLNK__1.ngut[n - 1];
/*                                                                       GUTT 27 */
/* ******** INPUTS FROM ADJACENT WATERSHED AREAS                          GUTT 28 */
/*                                                                       GUTT 29 */
	_BLNK__1.sumqw[j - 1] = 0.f;
	i__2 = _BLNK__1.nin;
	for (jk = 1; jk <= i__2; ++jk) {
	    if (_BLNK__1.nwtog[j + jk * 160 - 161] == 0) {
		goto L240;
	    }
	    nx = _BLNK__1.nwtog[j + jk * 160 - 161];
/* L220: */
	    _BLNK__1.sumqw[j - 1] += _BLNK__1.wflow[nx - 1];
	}
/*                                                                       GUTT 35 */
/* ******** INPUTS FROM UPSTREAM GUTTERS                                  GUTT 36 */
/*                                                                       GUTT 37 */
L240:
	_BLNK__1.qin[j - 1] = _BLNK__1.sumqw[j - 1];
	i__2 = _BLNK__1.nin;
	for (jk = 1; jk <= i__2; ++jk) {
	    if (_BLNK__1.ngtog[j + jk * 160 - 161] == 0) {
		goto L280;
	    }
	    nx = _BLNK__1.ngtog[j + jk * 160 - 161];
/* L260: */
	    _BLNK__1.qin[j - 1] += _BLNK__1.gflow[nx - 1];
	}
/*                                                                       GUTT 43 */
L280:
	d0 = _BLNK__1.gdepth[j - 1];
	if (_BLNK__1.qin[j - 1] != 0.f) {
	    goto L290;
	}
	if (_BLNK__1.gdepth[j - 1] == 0.f) {
	    goto L391;
	}
L290:
	if (_BLNK__1.npg[j - 1] == 3) {
	    goto L391;
	}
	iflg = 0;
	_BLNK__1.deld[j - 1] = 0.f;
	for (i__ = 1; i__ <= 30; ++i__) {
/*                                                                       GUTT 51 */
/* ******** COMPUTE CHANGE IN DEPTH (NEWTON-RAPHSON)                      GUTT 52 */
/*                                                                       GUTT 53 */
/* ******** ESTIMATED FINAL DEPTH                                         GUTT 54 */
	    d1 = _BLNK__1.gdepth[j - 1] + _BLNK__1.deld[j - 1];
	    if (_BLNK__1.npg[j - 1] == 2) {
		goto L295;
	    }
/*                                                                       GUTT 57 */
/*                  * * * * * * * * * * * * * * * * * * * *              GUTT 58 */
/*                                                                       GUTT 59 */
/* **** TRAPEZOIDAL GUTTER                                                GUTT 60 */
/*                                                                       GUTT 61 */
	    if (d1 < 0.f) {
		d1 = 0.f;
	    }
/*                                                                       GUTT 63 */
/* ******** VOLUME CHANGE (TRAPEZOIDAL SECTION)                           GUTT 64 */
	    delv = _BLNK__1.glen[j - 1] * _BLNK__1.deld[j - 1] * ((
		    _BLNK__1.gs1[j - 1] + _BLNK__1.gs2[j - 1]) * (d0 + 
		    _BLNK__1.deld[j - 1] * .5f) + _BLNK__1.gwidth[j - 1]);
	    ddelv = _BLNK__1.glen[j - 1] * ((_BLNK__1.gs1[j - 1] + 
		    _BLNK__1.gs2[j - 1]) * d1 + _BLNK__1.gwidth[j - 1]);
/*                                                                       GUTT 67 */
/* ******** CROSS-SECTIONAL AREA (TRAPEZOIDAL CROSS-SECTION)              GUTT 68 */
/* Computing 2nd power */
	    r__1 = d0;
	    ax0 = (_BLNK__1.gs1[j - 1] + _BLNK__1.gs2[j - 1]) * .5f * (r__1 * 
		    r__1) + _BLNK__1.gwidth[j - 1] * d0;
/* Computing 2nd power */
	    r__1 = d1;
	    ax1 = (_BLNK__1.gs1[j - 1] + _BLNK__1.gs2[j - 1]) * .5f * (r__1 * 
		    r__1) + _BLNK__1.gwidth[j - 1] * d1;
	    dax1 = (_BLNK__1.gs1[j - 1] + _BLNK__1.gs2[j - 1]) * d1 + 
		    _BLNK__1.gwidth[j - 1];
/*                                                                       GUTT 72 */
/* ******** WETTED PERIMETER (TRAPEZOIDAL CROSS-SECTION)                  GUTT 73 */
/* Computing 2nd power */
	    r__1 = _BLNK__1.gs1[j - 1];
/* Computing 2nd power */
	    r__2 = _BLNK__1.gs2[j - 1];
	    wp0 = sqrt(r__1 * r__1 + 1.f) * d0 + sqrt(r__2 * r__2 + 1.f) * d0 
		    + _BLNK__1.gwidth[j - 1];
/* Computing 2nd power */
	    r__1 = _BLNK__1.gs1[j - 1];
/* Computing 2nd power */
	    r__2 = _BLNK__1.gs2[j - 1];
	    wp1 = sqrt(r__1 * r__1 + 1.f) * d1 + sqrt(r__2 * r__2 + 1.f) * d1 
		    + _BLNK__1.gwidth[j - 1];
/* Computing 2nd power */
	    r__1 = _BLNK__1.gs1[j - 1];
/* Computing 2nd power */
	    r__2 = _BLNK__1.gs2[j - 1];
	    dwp1 = sqrt(r__1 * r__1 + 1.f) + sqrt(r__2 * r__2 + 1.f);
	    goto L315;
/*                                                                       GUTT 78 */
/*                  * * * * * * * * * * * * * * * * * * * *              GUTT 79 */
/*                                                                       GUTT 80 */
/* **** CIRCULAR PIPE                                                     GUTT 81 */
/*                                                                       GUTT 82 */
L295:
	    if (i__ > 1) {
		goto L307;
	    }
	    d1 = 1.5707963f;
	    _BLNK__1.deld[j - 1] = d1 - _BLNK__1.gdepth[j - 1];
L307:
	    if (d1 > 0.f) {
		goto L308;
	    }
	    d1 = 0.f;
	    _BLNK__1.deld[j - 1] = -_BLNK__1.gdepth[j - 1];
L308:
	    if (d1 <= _BLNK__1.dfull[j - 1]) {
		goto L310;
	    }
	    d1 = _BLNK__1.dfull[j - 1];
	    _BLNK__1.deld[j - 1] = d1 - _BLNK__1.gdepth[j - 1];
/*                                                                       GUTT 92 */
/* ******** VOLUME CHANGE (PIPE)                                          GUTT 93 */
L310:
/* Computing 2nd power */
	    r__1 = _BLNK__1.gwidth[j - 1];
	    delv = _BLNK__1.glen[j - 1] * (r__1 * r__1 / 4.f) * (
		    _BLNK__1.deld[j - 1] - sin(d1 * 2.f) * .5f + sin(d0 * 2.f)
		     * .5f);
/* Computing 2nd power */
	    r__1 = _BLNK__1.gwidth[j - 1];
	    ddelv = _BLNK__1.glen[j - 1] * (r__1 * r__1 / 4.f) * (1.f - cos(
		    d1 * 2.f));
/*                                                                       GUTT 97 */
/* ******** CROSS-SECTIONAL AREA (PIPE)                                   GUTT 98 */
/* Computing 2nd power */
	    r__1 = _BLNK__1.gwidth[j - 1];
	    ax0 = r__1 * r__1 / 4.f * (d0 - sin(d0 * 2.f) * .5f);
/* Computing 2nd power */
	    r__1 = _BLNK__1.gwidth[j - 1];
	    ax1 = r__1 * r__1 / 4.f * (d1 - sin(d1 * 2.f) * .5f);
/* Computing 2nd power */
	    r__1 = _BLNK__1.gwidth[j - 1];
	    dax1 = r__1 * r__1 / 4.f * (1.f - cos(d1 * 2.f));
/*                                                                       GUTT102 */
/* ******** WETTED PERIMETER (PIPE)                                       GUTT103 */
	    wp0 = _BLNK__1.gwidth[j - 1] * d0;
	    wp1 = _BLNK__1.gwidth[j - 1] * d1;
	    dwp1 = _BLNK__1.gwidth[j - 1];
/*                                                                       GUTT107 */
/*                  * * * * * * * * * * * * * * * * * * * *              GUTT108 */
/*                                                                       GUTT109 */
/* ******** HYDRAULIC RADIUS (ALL CROSS-SECTIONS)                         GUTT110 */
L315:
	    if (ax0 < 0.f) {
		ax0 = 0.f;
	    }
	    if (ax1 < 0.f) {
		ax1 = 0.f;
	    }
	    if (wp0 <= 0.f) {
		wp0 = .001f;
	    }
	    if (wp1 <= 0.f) {
		wp1 = .001f;
	    }
	    rad0 = ax0 / wp0;
	    rad1 = ax1 / wp1;
/*                                                                       GUTT117 */
/* ******** FLOW                                                          GUTT118 */
	    d__1 = (doublereal) ax0;
	    d__2 = (doublereal) wp0;
	    flow0 = _BLNK__1.gcon[j - 1] * pow_dd(&d__1, &c_b15) / pow_dd(&
		    d__2, &c_b16);
	    d__1 = (doublereal) ax1;
	    d__2 = (doublereal) wp1;
	    flow1 = _BLNK__1.gcon[j - 1] * pow_dd(&d__1, &c_b15) / pow_dd(&
		    d__2, &c_b16);
	    flow = (flow0 + flow1) * .5f;
	    d__1 = (doublereal) rad1;
	    d__2 = (doublereal) rad1;
	    dflow1 = _BLNK__1.gcon[j - 1] * .5f * (pow_dd(&d__1, &c_b16) * 
		    1.6666667f * dax1 - pow_dd(&d__2, &c_b15) * .66666667f * 
		    dwp1);
/*                                                                       GUTT124 */
/* ******** NEWTON-RAPHSON CORRECTION (ALL CROSS-SECTIONS)                GUTT125 */
	    f = delv + _BLNK__1.delt * (flow - _BLNK__1.qin[j - 1]) - 
		    _BLNK__1.qsur[j - 1];
	    df = ddelv + _BLNK__1.delt * dflow1;
/*                                                                       GUTT128 */
	    if (df > 0.f) {
		goto L320;
	    }
/* ******** ZERO SLOPE                                                    GUTT130 */
	    del = .01f;
	    goto L340;
/* ******** NON-ZERO SLOPE                                                GUTT133 */
L320:
	    del = _BLNK__1.deld[j - 1] - f / df;
/* ******** CONVERGENCE CHECK (INDIVIDUAL GUTTER)                         GUTT135 */
L340:
	    if (i__ == 1) {
		goto L360;
	    }
	    if (_BLNK__1.gdepth[j - 1] + del < _BLNK__1.dfull[j - 1]) {
		goto L355;
	    }
	    if (iflg == 1) {
		goto L390;
	    }
	    del = _BLNK__1.dfull[j - 1] - _BLNK__1.gdepth[j - 1];
	    iflg = 1;
	    goto L360;
L355:
	    iflg = 0;
	    if (dabs(f) < .1f) {
		goto L380;
	    }
L360:
	    _BLNK__1.deld[j - 1] = del;
	}
	s_wsfe(&io___28);
	do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.gdepth[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.deld[j - 1], (ftnlen)sizeof(real));
	e_wsfe();
/*                                                                       GUTT148 */
/* ******** NEW DEPTH AT END OF TIME INTERVAL                             GUTT149 */
/*                                                                       GUTT150 */
L380:
	_BLNK__1.deld[j - 1] = del;
	_BLNK__1.gdepth[j - 1] += _BLNK__1.deld[j - 1];
	_BLNK__1.qsur[j - 1] = 0.f;
/*                                                                       GUTT154 */
/* ******** AVERAGE FLOW DURING TIME INTERVAL                             GUTT155 */
/*                                                                       GUTT156 */
	_BLNK__1.gflow[j - 1] = flow;
	goto L400;
/*                                                                       GUTT159 */
/* ******* SURCHARGE                                                      GUTT160 */
/*                                                                       GUTT161 */
L390:
	_BLNK__1.gdepth[j - 1] = _BLNK__1.dfull[j - 1];
	_BLNK__1.gflow[j - 1] = flow1;
	_BLNK__1.qsur[j - 1] += (_BLNK__1.qin[j - 1] - flow) * _BLNK__1.delt;
	goto L400;
L391:
	_BLNK__1.gflow[j - 1] = _BLNK__1.qin[j - 1];
L400:
	;
    }
/*                                                                       GUTT168 */
/*                                       PRINT SELECTED OUTPUT           GUTT169 */
/*                                                                       GUTT170 */
    if (_BLNK__1.nprnt < 1) {
	goto L510;
    }
    ++_BLNK__1.intcnt;
    if (_BLNK__1.intcnt < _BLNK__1.interv) {
	goto L510;
    }
    _BLNK__1.intcnt = 0;
    i__1 = _BLNK__1.nprnt;
    for (n = 1; n <= i__1; ++n) {
	j = _BLNK__1.iprnt[n - 1];
/* L500: */
	_BLNK__1.outflw[n - 1] = _BLNK__1.qin[j - 1];
    }
    ntimeh = _BLNK__1.time / 3600.f;
    timem = _BLNK__1.time / 60.f - (real) ntimeh * 60.f;
    s_wsfe(&io___31);
    do_fio(&c__1, (char *)&ntimeh, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&timem, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.nprnt;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.outflw[n - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    i__1 = _BLNK__1.nog;
    for (n = 1; n <= i__1; ++n) {
	j = _BLNK__1.ngut[n - 1];
	if (_BLNK__1.qsur[j - 1] > 0.f) {
	    s_wsfe(&io___32);
	    do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&_BLNK__1.qsur[j - 1], (ftnlen)sizeof(real))
		    ;
	    do_fio(&c__1, (char *)&_BLNK__1.gflow[j - 1], (ftnlen)sizeof(real)
		    );
	    e_wsfe();
	}
/* L505: */
    }
/*                                                                       GUTT188 */
/*                                        WRITE INLETS TO BE SAVED       GUTT189 */
/*                                                                       GUTT190 */
L510:
    if (_BLNK__1.nsave < 1) {
	goto L610;
    }
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	j = _BLNK__1.isave[n - 1];
/* L600: */
	_BLNK__1.outflw[n - 1] = _BLNK__1.qin[j - 1];
    }
    io___33.ciunit = nout;
    s_wsue(&io___33);
    do_uio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	do_uio(&c__1, (char *)&_BLNK__1.outflw[n - 1], (ftnlen)sizeof(real));
    }
    e_wsue();
    io___34.ciunit = ntqual;
    s_wsue(&io___34);
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	do_uio(&c__1, (char *)&_BLNK__1.outflw[n - 1], (ftnlen)sizeof(real));
    }
    e_wsue();
L610:
/*                                                                       GUTT198 */
    return 0;
} /* gutter_ */

