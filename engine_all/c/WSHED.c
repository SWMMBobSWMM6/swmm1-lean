/* WSHED.f -- translated by f2c (version 20200916).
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

static doublereal c_b12 = 1.6666667;
static doublereal c_b13 = .6666667;
static integer c__1 = 1;

/* Subroutine */ int wshed_(void)
{
    /* Format strings */
    static char fmt_1000[] = "(\002 CHECK RESULTS.  NO CONVERGENCE IN *WSH"
	    "ED*\002f8.0,i6,2e12.5)";

    /* System generated locals */
    integer i__1, i__2;
    real r__1, r__2;
    doublereal d__1;

    /* Builtin functions */
    double exp(doublereal), pow_dd(doublereal *, doublereal *);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static real f;
    static integer i__, j, k, n;
    static real d0, df, del;
    static integer ind;
    static real war;
    static integer ngag;
    static real delr, wflo, dcorr, expon;

    /* Fortran I/O blocks */
    static cilist io___15 = { 0, 6, 0, fmt_1000, 0 };


/*                                                                       WSHE  2 */
/*     THIS SUBROUTINE COMPUTES THE INSTANTANEOUS WATER DEPTH            WSHE  3 */
/*          AND FLOW RATE FOR THE WATERSHED AREAS                        WSHE  4 */
/*                                                                       WSHE  5 */
/* *************** SPECIFICATION STATEMENTS                               WSHE  6 */
/*                                                                       WSHE  7 */
/*                                                                       WSHE 21 */
/* ******  SELECT AVERAGE RAINFALL DURING TIME INTERVAL                   WSHE 22 */
/*                                                                       WSHE 23 */
    ind = (_BLNK__1.time2 - _BLNK__1.tzero) / _BLNK__1.histog + 1.f;
/*                                                                       WSHE 25 */
/* ******  BEGIN MAJOR LOOP FOR WSHED                                     WSHE 26 */
/*                                                                       WSHE 27 */
    i__1 = _BLNK__1.now;
    for (n = 1; n <= i__1; ++n) {
	j = _BLNK__1.namew[n - 1];
	_BLNK__1.ri = 0.f;
	ngag = _BLNK__1.nhyet[j - 1];
	if (_BLNK__1.time2 <= _BLNK__1.train) {
	    _BLNK__1.ri = _BLNK__1.rain[ind + ngag * 160 - 161];
	}
	delr = 0.f;
	_BLNK__1.wflow[j - 1] = 0.f;
	if (_BLNK__1.warea[j - 1] == 0.f) {
	    goto L320;
	}
	for (k = 1; k <= 3; ++k) {
	    if ((i__2 = k - 2) < 0) {
		goto L201;
	    } else if (i__2 == 0) {
		goto L205;
	    } else {
		goto L210;
	    }
L201:
	    war = _BLNK__1.warea[j - 1] * _BLNK__1.pcimp[j - 1] / 1e4f * (
		    100.f - _BLNK__1.pctzer);
	    _BLNK__1.rloss = 0.f;
	    goto L220;
L205:
	    war = _BLNK__1.warea[j - 1] * (100.f - _BLNK__1.pcimp[j - 1]) / 
		    100.f;
	    _BLNK__1.rloss = _BLNK__1.wlmin[j - 1];
	    goto L215;
L210:
	    war = _BLNK__1.warea[j - 1] * _BLNK__1.pcimp[j - 1] / 1e4f * 
		    _BLNK__1.pctzer;
	    _BLNK__1.rloss = 0.f;
	    goto L220;
/*                                                                       WSHE 47 */
/* ******** COMPUTE AVERAGE INFILTRATION DURING TIME INTERVAL             WSHE 48 */
/*                                                                       WSHE 49 */
L215:
	    expon = _BLNK__1.decay[j - 1] * _BLNK__1.time2;
	    if (expon < 60.f) {
		_BLNK__1.rloss += (_BLNK__1.wlmax[j - 1] - _BLNK__1.wlmin[j - 
			1]) / exp(expon);
	    }
	    if ((_BLNK__1.ri - _BLNK__1.rloss) * _BLNK__1.delt + 
		    _BLNK__1.wdepth[j + k * 160 - 161] > 0.f) {
		goto L220;
	    }
/*                                                                       WSHE 53 */
/* ******** INFILTRATION LOSS EXCEEDS AVAILABLE WATER                     WSHE 54 */
	    _BLNK__1.rloss = _BLNK__1.ri + _BLNK__1.wdepth[j + k * 160 - 161] 
		    / _BLNK__1.delt;
	    _BLNK__1.wdepth[j + k * 160 - 161] = 0.f;
	    wflo = 0.f;
	    goto L310;
/*                                                                       WSHE 59 */
/* ******** COMPUTE CHANGE IN DEPTH (NEWTON-RAPHSON)                      WSHE 60 */
/*                                                                       WSHE 61 */
L220:
	    if ((_BLNK__1.ri - _BLNK__1.rloss) * _BLNK__1.delt + 
		    _BLNK__1.wdepth[j + k * 160 - 161] <= _BLNK__1.wstore[j + 
		    k * 160 - 161]) {
		goto L285;
	    }
	    for (i__ = 1; i__ <= 11; ++i__) {
		d0 = _BLNK__1.wdepth[j + k * 160 - 161] - _BLNK__1.wstore[j + 
			k * 160 - 161] + delr * .5f;
		if (d0 < 0.f) {
		    d0 = 0.f;
		}
		d__1 = (doublereal) d0;
		f = delr - _BLNK__1.delt * (_BLNK__1.wcon[j + k * 160 - 161] *
			 pow_dd(&d__1, &c_b12) + (_BLNK__1.ri - 
			_BLNK__1.rloss));
		d__1 = (doublereal) d0;
		df = 1.f - _BLNK__1.delt * (_BLNK__1.wcon[j + k * 160 - 161] *
			 .83333333f * pow_dd(&d__1, &c_b13));
		del = delr - f / df;
		if (i__ == 1) {
		    goto L240;
		}
		if ((r__1 = del - delr, dabs(r__1)) < (r__2 = delr * .01f, 
			dabs(r__2))) {
		    goto L280;
		}
L240:
		delr = del;
/* L260: */
	    }
	    if (delr < _BLNK__1.wdepth[j + k * 160 - 161] * 1e-4f) {
		goto L280;
	    }
	    s_wsfe(&io___15);
	    do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&_BLNK__1.wdepth[j + k * 160 - 161], (
		    ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&delr, (ftnlen)sizeof(real));
	    e_wsfe();
L280:
	    dcorr = _BLNK__1.wdepth[j + k * 160 - 161] + del;
	    delr = 0.f;
/*                                                                       WSHE 78 */
/* ******** AVERAGE FLOW DURING TIME INTERVAL                             WSHE 79 */
/*                                                                       WSHE 80 */
	    wflo = (_BLNK__1.ri - _BLNK__1.rloss) * war - (dcorr - 
		    _BLNK__1.wdepth[j + k * 160 - 161]) * war / _BLNK__1.delt;
	    if (wflo > 0.f) {
		goto L290;
	    }
L285:
	    wflo = 0.f;
	    dcorr = _BLNK__1.wdepth[j + k * 160 - 161] + (_BLNK__1.ri - 
		    _BLNK__1.rloss) * _BLNK__1.delt;
/*                                                                       WSHE 85 */
/* ******** TRANSFER DEPTH FOR NEXT TIME INTERVAL                         WSHE 86 */
/*                                                                       WSHE 87 */
L290:
	    _BLNK__1.wdepth[j + k * 160 - 161] = dcorr;
/* ******* SUM FOR CONTINUITY CHECK                                       WSHE 89 */
L310:
	    _BLNK__1.sumr += _BLNK__1.ri * _BLNK__1.delt * war;
	    _BLNK__1.sumi += _BLNK__1.rloss * _BLNK__1.delt * war;
	    _BLNK__1.wflow[j - 1] += wflo;
/* L315: */
	}
L320:
	;
    }
/*                                                                       WSHE 95 */
    return 0;
} /* wshed_ */

