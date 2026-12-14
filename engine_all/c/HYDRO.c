/* HYDRO.f -- translated by f2c (version 20200916).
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
    real title[40], hgraph[160], htime[160];
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__1 = 1;
static integer c__2 = 2;

/* Subroutine */ int hydro_(void)
{
    /* Format strings */
    static char fmt_9000[] = "(\0021TOTAL RAINFALL (CU FT)                  "
	    "     \002,f10.0//\002 TOTAL INFILTRATION (CU FT)                "
	    "   \002,f10.0//\002 TOTAL GUTTER FLOW AT INLET (CU FT)           "
	    "\002,f10.0//\002 TOTAL SURFACE STORAGE AT END OF STORM (CU FT"
	    ")\002,f10.0//\002 ERROR IN CONTINUITY, PERCENTAGE OF RAINFALL,"
	    " \002,f10.5)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, j, m, n, ii, ij, jk, nx, isub, inlet;
    extern /* Subroutine */ int wshed_(void);
    static real error;
    static integer nspot, kspot;
    extern /* Subroutine */ int hcurve_(integer *, integer *);
    static integer nranvl;
    extern /* Subroutine */ int rhydro_(integer *), gutter_(void);

    /* Fortran I/O blocks */
    static cilist io___15 = { 0, 6, 0, fmt_9000, 0 };


/*                                                                       HYDR  2 */
/* ****************** SPECIFICATION STATEMENTS                            HYDR  3 */
/*                                                                       HYDR  4 */
/*                                                                       HYDR 20 */
/* ******** INITIALIZATION                                                HYDR 21 */
/*                                                                       HYDR 22 */
    _BLNK__1.nw = 160;
    _BLNK__1.ng = 160;
    _BLNK__1.ning = 160;
    nranvl = 200;
    _BLNK__1.nin = 10;
    _BLNK__1.intcnt = 0;
    i__1 = _BLNK__1.nw;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.wflow[i__ - 1] = 0.f;
	_BLNK__1.wwidth[i__ - 1] = 0.f;
	_BLNK__1.wdepth[i__ - 1] = 0.f;
	_BLNK__1.wdepth[i__ + 319] = 0.f;
/* L220: */
	_BLNK__1.wdepth[i__ + 159] = 0.f;
    }
    i__1 = _BLNK__1.ng;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.npg[i__ - 1] = 0;
	_BLNK__1.ngut[i__ - 1] = 0.f;
	_BLNK__1.qsur[i__ - 1] = 0.f;
	_BLNK__1.deld[i__ - 1] = 0.f;
	_BLNK__1.qin[i__ - 1] = 0.f;
	_BLNK__1.gflow[i__ - 1] = 0.f;
	_BLNK__1.gdepth[i__ - 1] = 0.f;
/* L240: */
	_BLNK__1.glen[i__ - 1] = 0.f;
    }
    i__1 = _BLNK__1.ning;
    for (j = 1; j <= i__1; ++j) {
/* L250: */
	_BLNK__1.ngtoi[j - 1] = 0;
    }
    i__1 = _BLNK__1.nin;
    for (j = 1; j <= i__1; ++j) {
	_BLNK__1.nwtoi[j - 1] = 0;
	i__2 = _BLNK__1.ng;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    _BLNK__1.nwtog[i__ + j * 160 - 161] = 0;
/* L260: */
	    _BLNK__1.ngtog[i__ + j * 160 - 161] = 0;
	}
    }
    i__2 = nranvl;
    for (i__ = 1; i__ <= i__2; ++i__) {
	_BLNK__1.hgraph[i__ - 1] = 0.f;
	_BLNK__1.htime[i__ - 1] = 0.f;
	for (j = 1; j <= 10; ++j) {
/* L280: */
	    _BLNK__1.rain[i__ + j * 160 - 161] = 0.f;
	}
    }
    _BLNK__1.sumr = 0.f;
    _BLNK__1.sumi = 0.f;
    _BLNK__1.sumoff = 0.f;
    _BLNK__1.sumst = 0.f;
/*                                                                       HYDR 60 */
/* ******** CALL INPUT SUBROUTINE                                         HYDR 61 */
/*                                                                       HYDR 62 */
    rhydro_(&inlet);
    _BLNK__1.time = _BLNK__1.tzero;
/*                                                                       HYDR 65 */
/* ******** SET UP ORDERING ARRAY                                         HYDR 66 */
    i__2 = _BLNK__1.ning;
    for (i__ = 1; i__ <= i__2; ++i__) {
	if (_BLNK__1.ngtoi[i__ - 1] == 0) {
	    goto L2220;
	}
	nspot = _BLNK__1.ng + 1 - i__;
/* L2200: */
	_BLNK__1.ngut[nspot - 1] = _BLNK__1.ngtoi[i__ - 1];
    }
/* ******** BUILD TREE STRUCTURE                                          HYDR 71 */
L2220:
    i__2 = _BLNK__1.ng;
    for (i__ = 1; i__ <= i__2; ++i__) {
	kspot = _BLNK__1.ng + 1 - i__;
	isub = _BLNK__1.ngut[kspot - 1];
	if (isub <= 0) {
	    goto L2260;
	}
	i__1 = _BLNK__1.nin;
	for (j = 1; j <= i__1; ++j) {
	    if (_BLNK__1.ngtog[isub + j * 160 - 161] == 0) {
		goto L2260;
	    }
	    --nspot;
/* L2240: */
	    _BLNK__1.ngut[nspot - 1] = _BLNK__1.ngtog[isub + j * 160 - 161];
	}
L2260:
	;
    }
/* ******** SHIFT TO START OF ARRAY                                       HYDR 81 */
    nspot = 0;
    i__2 = _BLNK__1.ng;
    for (i__ = 1; i__ <= i__2; ++i__) {
	if (_BLNK__1.ngut[i__ - 1] == 0) {
	    goto L2280;
	}
	++nspot;
	_BLNK__1.ngut[nspot - 1] = _BLNK__1.ngut[i__ - 1];
L2280:
	;
    }
/*                                                                       HYDR 88 */
/* ******** CALCULATE INLET HYDROGRAPH                                    HYDR 89 */
/*                                                                       HYDR 90 */
    m = (_BLNK__1.nstep + 99) / 100;
    i__ = 1;
    _BLNK__1.htime[0] = _BLNK__1.tzero / 3600.f;
    i__2 = _BLNK__1.nstep;
    i__1 = m;
    for (ii = 1; i__1 < 0 ? ii >= i__2 : ii <= i__2; ii += i__1) {
	++i__;
	i__3 = m;
	for (ij = 1; ij <= i__3; ++ij) {
	    _BLNK__1.time += _BLNK__1.delt;
	    _BLNK__1.time2 = _BLNK__1.time - _BLNK__1.delt2;
	    _BLNK__1.htime[i__ - 1] = _BLNK__1.time / 3600.f;
/*                                                                       HYDR100 */
/* ******** WATERSHED ELEMENTS (OVERLAND FLOW)                            HYDR101 */
/*                                                                       HYDR102 */
	    wshed_();
/*                                                                       HYDR104 */
/* ******** GUTTER ELEMENTS                                               HYDR105 */
/*                                                                       HYDR106 */
	    if (_BLNK__1.nog == 0) {
		goto L340;
	    }
	    gutter_();
L340:
/*                                                                       HYDR110 */
/* ******** HYDROGRAPH CONSTRUCTION                                       HYDR111 */
/*                                                                       HYDR112 */
/* ******** WATERSHEDS CONNECTED DIRECTLY TO INLET                        HYDR113 */
	    _BLNK__1.hgraph[i__ - 1] = 0.f;
	    i__4 = _BLNK__1.nin;
	    for (jk = 1; jk <= i__4; ++jk) {
		if (_BLNK__1.nwtoi[jk - 1] == 0) {
		    goto L380;
		}
		nx = _BLNK__1.nwtoi[jk - 1];
/* L360: */
		_BLNK__1.hgraph[i__ - 1] += _BLNK__1.wflow[nx - 1];
	    }
/*                                                                       HYDR119 */
/* ******** GUTTERS CONNECTED TO INLET                                    HYDR120 */
L380:
	    if (_BLNK__1.nog == 0) {
		goto L420;
	    }
	    i__4 = _BLNK__1.ning;
	    for (jk = 1; jk <= i__4; ++jk) {
		if (_BLNK__1.ngtoi[jk - 1] == 0) {
		    goto L420;
		}
		nx = _BLNK__1.ngtoi[jk - 1];
/* L400: */
		_BLNK__1.hgraph[i__ - 1] += _BLNK__1.gflow[nx - 1];
	    }
L420:
/* ******** SUM FOR CONTINUITY CHECK                                      HYDR127 */
	    _BLNK__1.sumoff += _BLNK__1.hgraph[i__ - 1] * _BLNK__1.delt;
/*                                                                       HYDR129 */
/* L430: */
	}
/* L440: */
    }
/*                                                                       HYDR132 */
/* ******** CONTINUITY CHECK                                              HYDR133 */
    i__1 = _BLNK__1.now;
    for (n = 1; n <= i__1; ++n) {
	j = _BLNK__1.namew[n - 1];
	_BLNK__1.sumst = _BLNK__1.sumst + _BLNK__1.wdepth[j - 1] * 
		_BLNK__1.warea[j - 1] * _BLNK__1.pcimp[j - 1] / 1e4f * (100.f 
		- _BLNK__1.pctzer) + _BLNK__1.wdepth[j + 159] * (100.f - 
		_BLNK__1.pcimp[j - 1]) / 100.f;
/* L460: */
    }
    error = (_BLNK__1.sumr - _BLNK__1.sumi - _BLNK__1.sumoff - _BLNK__1.sumst)
	     * 100.f / _BLNK__1.sumr;
    s_wsfe(&io___15);
    do_fio(&c__1, (char *)&_BLNK__1.sumr, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sumi, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sumoff, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sumst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&error, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       HYDR146 */
/* ******** OUTPUT                                                        HYDR147 */
/*                                                                       HYDR148 */
    hcurve_(&c__1, &inlet);
    hcurve_(&c__2, &inlet);
    return 0;
} /* hydro_ */

