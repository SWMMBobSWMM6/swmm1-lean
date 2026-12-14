/* HCURVE.f -- translated by f2c (version 20200916).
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
    real dummy[40], hgraph[160], htime[160], x[1005]	/* was [201][5] */, y[
	    1005]	/* was [201][5] */;
    integer npt[5];
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    real title[18], xlab[11], ylab[6], horiz[20], vert[42]	/* was [7][6] 
	    */;
    integer it;
} lab_;

#define lab_1 lab_

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int hcurve_(integer *ntype, integer *inlet)
{
    /* Initialized data */

    static struct {
	char e_1[56];
	real e_2;
	} equiv_15 = { "RAINFALL HYETOGRAPH         INLET HYDROGRAPH        "
		"    ", 0.f };

#define titl ((real *)&equiv_15)

    static struct {
	char e_1[72];
	real e_2;
	} equiv_16 = { "                                                    "
		"            BASIN NO", 0.f };

#define titel ((real *)&equiv_16)

    static struct {
	char e_1[80];
	real e_2;
	} equiv_17 = { "                                TIME IN HOURS       "
		"                            ", 0.f };

#define oriz ((real *)&equiv_17)

    static struct {
	char e_1[56];
	real e_2;
	} equiv_18 = { "RAINFALL   IN   IN /  HR     RUNOFF    IN     CFS   "
		"    ", 0.f };

#define ver ((real *)&equiv_18)


    /* Format strings */
    static char fmt_9000[] = "(/30x,\002RAINGAGE LEGEND\002,i8,\002 = *\002,"
	    "i8,\002 = +\002,i8,\002 = '\002,i8,\002 = X\002,i8,\002 = .\002)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, j, k, l, m, n, jt;
    static real tmax;
    static integer ngagp;
    extern /* Subroutine */ int curve_(real *, real *, integer *, integer *, 
	    integer *);

    /* Fortran I/O blocks */
    static cilist io___13 = { 0, 6, 0, fmt_9000, 0 };


    for (i__ = 1; i__ <= 18; ++i__) {
/* L750: */
	lab_1.title[i__ - 1] = titel[i__ - 1];
    }
    for (i__ = 1; i__ <= 20; ++i__) {
/* L760: */
	lab_1.horiz[i__ - 1] = oriz[i__ - 1];
    }
/*      RAINFALL HYETOGRAPH OR INLET HYDROGRAPH                          HCUR 32 */
    lab_1.it = 1;
    for (i__ = 1; i__ <= 7; ++i__) {
	j = i__ + 2;
	lab_1.vert[i__ + lab_1.it * 7 - 8] = ver[i__ + *ntype * 7 - 8];
	lab_1.title[j - 1] = titl[i__ + *ntype * 7 - 8];
/* L5: */
    }
    if (*ntype > 1) {
	goto L380;
    }
    ngagp = 5;
    tmax = (real) _BLNK__1.nstep * _BLNK__1.delt + _BLNK__1.tzero;
    i__ = 0;
    i__1 = _BLNK__1.nrgag;
    i__2 = ngagp;
    for (j = 1; i__2 < 0 ? j >= i__1 : j <= i__1; j += i__2) {
	i__3 = ngagp;
	for (k = 1; k <= i__3; ++k) {
	    ++i__;
	    if (i__ > _BLNK__1.nrgag) {
		goto L320;
	    }
	    _BLNK__1.time = _BLNK__1.tzero;
	    n = 0;
	    i__4 = _BLNK__1.nhisto;
	    for (l = 1; l <= i__4; ++l) {
		++n;
		_BLNK__1.x[n + k * 201 - 202] = _BLNK__1.time / 3600.f;
		_BLNK__1.y[n + k * 201 - 202] = _BLNK__1.rain[l + i__ * 160 - 
			161] * 43200.f;
		_BLNK__1.time += _BLNK__1.histog;
		if (_BLNK__1.time > tmax) {
		    goto L300;
		}
		if (_BLNK__1.nhisto > 50) {
		    goto L250;
		}
		++n;
		_BLNK__1.x[n + k * 201 - 202] = _BLNK__1.time / 3600.f;
		_BLNK__1.y[n + k * 201 - 202] = _BLNK__1.rain[l + i__ * 160 - 
			161] * 43200.f;
L250:
		;
	    }
	    ++n;
	    _BLNK__1.x[n + k * 201 - 202] = tmax / 3600.f;
	    _BLNK__1.y[n + k * 201 - 202] = 0.f;
L300:
	    _BLNK__1.npt[k - 1] = n;
	}
	k = ngagp + 1;
L320:
	--k;
	curve_(_BLNK__1.x, _BLNK__1.y, _BLNK__1.npt, &k, inlet);
	jt = j + k - 1;
	s_wsfe(&io___13);
	i__3 = jt;
	for (k = j; k <= i__3; ++k) {
	    do_fio(&c__1, (char *)&k, (ftnlen)sizeof(integer));
	}
	e_wsfe();
/* L350: */
    }
    return 0;
L380:
    _BLNK__1.x[0] = _BLNK__1.htime[0];
    _BLNK__1.y[0] = _BLNK__1.hgraph[0];
/*     CHOOSE THE SCALE DOWN FACTOR                                      HCUR 74 */
    m = (_BLNK__1.nstep + 99) / 100;
    i__ = 1;
    i__2 = _BLNK__1.nstep;
    i__1 = m;
    for (j = m; i__1 < 0 ? j >= i__2 : j <= i__2; j += i__1) {
	++i__;
	_BLNK__1.x[i__ - 1] = _BLNK__1.htime[i__ - 1];
	_BLNK__1.y[i__ - 1] = _BLNK__1.hgraph[i__ - 1];
/* L10: */
    }
/* L48: */
    _BLNK__1.npt[0] = i__;
    curve_(_BLNK__1.x, _BLNK__1.y, _BLNK__1.npt, &c__1, inlet);
    return 0;
} /* hcurve_ */

#undef ver
#undef oriz
#undef titel
#undef titl


