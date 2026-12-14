/* GRAPH.f -- translated by f2c (version 20200916).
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
    real dummy[50], x[1005]	/* was [201][5] */, y[1005]	/* was [201][
	    5] */;
    integer nloc[100];
    real yt[24000]	/* was [160][150] */;
    integer npt[100], itab[101], iplot[200];
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    real titl[18], xlab[11], ylab[6], horiz[20], vert[42]	/* was [7][6] 
	    */;
    integer it;
} lab_;

#define lab_1 lab_

/* Table of constant values */

static integer c__1 = 1;
static integer c__18 = 18;
static integer c__20 = 20;

/* Subroutine */ int graph_(integer *ic)
{
    /* Format strings */
    static char fmt_100[] = "(16i5)";
    static char fmt_106[] = "(\0021HYDROGRAPHS WILL BE PLOTTED FOR THE FOLLO"
	    "WING\002,i5,\002 POINTS\002/(10i10))";
    static char fmt_102[] = "(\0021     OUTPUT WILL BE PLOTTED FOR TAPE\002,"
	    "i5,\002  IN BLOCKS OF \002,i5)";
    static char fmt_104[] = "(20a4)";
    static char fmt_7091[] = "(3i10,3f10.1)";
    static char fmt_400[] = "(\002 \002,\002THE GRAPH SUBROUTINE IS ASKING F"
	    "OR MORE OUTPUT FROM TAPE THAN THE DIMENSION OF  YT(160,150) ALLO"
	    "WS.\002/\002 \002,\002A VALUE OF \002,i4,\002HAS BEEN REQUESTED."
	    "  THIS ERROR RESULTED IN A SYSTEM BLOW-UP AT STANFORD ON FORTRAN"
	    " H, JUNE 1970. DAS\002////)";
    static char fmt_7090[] = "(10i10)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4, i__5;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void), f_rew(alist *), s_rsue(cilist *),
	     do_uio(integer *, char *, ftnlen), e_rsue(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer j, k, l, m, n, mc, ii, mm, nn, nr, lx, jjj, ncv, nlp, nqp, 
	    ilab, nval, npcv;
    static real tarea;
    static integer ntape;
    static real tdelt;
    static integer nqual;
    static real times;
    extern /* Subroutine */ int curve_(real *, real *, integer *, integer *, 
	    integer *);
    static integer nplot;
    static real tzero;
    static integer ncurve, nsteps;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 5, 0, fmt_100, 0 };
    static cilist io___6 = { 0, 5, 0, fmt_100, 0 };
    static cilist io___8 = { 0, 6, 0, fmt_106, 0 };
    static cilist io___10 = { 0, 5, 0, fmt_100, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_102, 0 };
    static cilist io___12 = { 0, 5, 0, fmt_100, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_106, 0 };
    static cilist io___14 = { 0, 5, 0, fmt_104, 0 };
    static cilist io___15 = { 0, 5, 0, fmt_104, 0 };
    static cilist io___17 = { 0, 5, 0, fmt_104, 0 };
    static cilist io___19 = { 0, 0, 0, 0, 0 };
    static cilist io___20 = { 0, 0, 0, 0, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_7091, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_400, 0 };
    static cilist io___30 = { 0, 0, 0, 0, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_7090, 0 };
    static cilist io___37 = { 0, 0, 0, 0, 0 };


    if (*ic - 1 >= 0) {
	goto L210;
    } else {
	goto L205;
    }
L205:
    s_rsfe(&io___1);
    do_fio(&c__1, (char *)&nplot, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&npcv, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nqp, (ftnlen)sizeof(integer));
    e_rsfe();
    if (nplot == 0) {
	return 0;
    }
    nlp = nqp + 1;
    s_rsfe(&io___6);
    i__1 = nplot;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.iplot[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsfe();
    s_wsfe(&io___8);
    do_fio(&c__1, (char *)&nplot, (ftnlen)sizeof(integer));
    i__1 = nplot;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.iplot[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_wsfe();
    if (npcv < 1) {
	npcv = 1;
    }
    ntape = tapes_1.jout[tapes_1.ioutct - 1];
    goto L220;
L210:
    s_rsfe(&io___10);
    do_fio(&c__1, (char *)&ntape, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&npcv, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nqp, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nplot, (ftnlen)sizeof(integer));
    e_rsfe();
    nlp = nqp + 1;
    if (npcv == 0) {
	npcv = 5;
    }
    s_wsfe(&io___11);
    do_fio(&c__1, (char *)&ntape, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&npcv, (ftnlen)sizeof(integer));
    e_wsfe();
    if (nplot < 1) {
	goto L212;
    }
    s_rsfe(&io___12);
    i__1 = nplot;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.iplot[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsfe();
    s_wsfe(&io___13);
    do_fio(&c__1, (char *)&nplot, (ftnlen)sizeof(integer));
    i__1 = nplot;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.iplot[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_wsfe();
L212:
    s_rsfe(&io___14);
    do_fio(&c__18, (char *)&lab_1.titl[0], (ftnlen)sizeof(real));
    e_rsfe();
    s_rsfe(&io___15);
    do_fio(&c__20, (char *)&lab_1.horiz[0], (ftnlen)sizeof(real));
    e_rsfe();
    i__1 = nlp;
    for (jjj = 1; jjj <= i__1; ++jjj) {
	s_rsfe(&io___17);
	for (ii = 1; ii <= 7; ++ii) {
	    do_fio(&c__1, (char *)&lab_1.vert[ii + jjj * 7 - 8], (ftnlen)
		    sizeof(real));
	}
	e_rsfe();
/* L1: */
    }
L220:
    al__1.aerr = 0;
    al__1.aunit = ntape;
    f_rew(&al__1);
    io___19.ciunit = ntape;
    s_rsue(&io___19);
    do_uio(&c__18, (char *)&lab_1.titl[0], (ftnlen)sizeof(real));
    e_rsue();
    io___20.ciunit = ntape;
    s_rsue(&io___20);
    do_uio(&c__1, (char *)&nsteps, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&ncurve, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nqual, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tdelt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_rsue();
    s_wsfe(&io___27);
    do_fio(&c__1, (char *)&nsteps, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ncurve, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nqual, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tdelt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_wsfe();
    nval = ncurve * (nqual + 1);
    if (nval <= 150) {
	goto L402;
    }
    s_wsfe(&io___29);
    do_fio(&c__1, (char *)&nval, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
L402:
    io___30.ciunit = ntape;
    s_rsue(&io___30);
    i__1 = ncurve;
    for (m = 1; m <= i__1; ++m) {
	do_uio(&c__1, (char *)&_BLNK__1.nloc[m - 1], (ftnlen)sizeof(integer));
    }
    e_rsue();
    s_wsfe(&io___32);
    i__1 = ncurve;
    for (m = 1; m <= i__1; ++m) {
	do_fio(&c__1, (char *)&_BLNK__1.nloc[m - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    if (nplot - 1 >= 0) {
	goto L225;
    } else {
	goto L245;
    }
L225:
    k = 1;
    i__1 = nplot;
    for (m = 1; m <= i__1; ++m) {
	i__2 = ncurve;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.iplot[m - 1] - _BLNK__1.nloc[j - 1] != 0) {
		goto L230;
	    } else {
		goto L235;
	    }
L230:
	    ;
	}
L235:
	_BLNK__1.itab[k - 1] = j;
	++k;
/* L240: */
    }
    _BLNK__1.itab[k - 1] = 0;
    goto L260;
L245:
    i__1 = ncurve;
    for (j = 1; j <= i__1; ++j) {
/* L250: */
	_BLNK__1.itab[j - 1] = j;
    }
    _BLNK__1.itab[ncurve] = 0;
L260:
    mc = nsteps / 100;
    if (mc * 100 != nsteps) {
	++mc;
    }
    n = 1;
    nr = 0;
    i__1 = nsteps;
    i__2 = mc;
    for (k = 1; i__2 < 0 ? k >= i__1 : k <= i__1; k += i__2) {
	++n;
	i__3 = mc;
	for (j = 1; j <= i__3; ++j) {
	    ++nr;
	    if (nr > nsteps) {
		goto L290;
	    }
	    io___37.ciunit = ntape;
	    s_rsue(&io___37);
	    do_uio(&c__1, (char *)&times, (ftnlen)sizeof(real));
	    i__4 = nval;
	    for (m = 1; m <= i__4; ++m) {
		do_uio(&c__1, (char *)&_BLNK__1.yt[n + m * 160 - 161], (
			ftnlen)sizeof(real));
	    }
	    e_rsue();
L290:
	    ;
	}
	for (m = 1; m <= 5; ++m) {
	    _BLNK__1.x[n + m * 201 - 202] = times / 3600.f;
/* L295: */
	}
/* L300: */
    }
    i__2 = nlp;
    for (j = 1; j <= i__2; ++j) {
	lab_1.it = j;
	k = 1;
	l = _BLNK__1.itab[0];
	i__1 = ncurve;
	i__3 = npcv;
	for (m = 1; i__3 < 0 ? m >= i__1 : m <= i__1; m += i__3) {
	    if (l == 0) {
		goto L330;
	    }
	    i__4 = npcv;
	    for (mm = 1; mm <= i__4; ++mm) {
		if (j - 1 <= 0) {
		    goto L301;
		} else {
		    goto L302;
		}
L301:
		lx = l;
		goto L303;
L302:
		lx = ncurve + (l - 1) * nqual + j - 1;
L303:
		_BLNK__1.npt[mm - 1] = n;
		_BLNK__1.x[mm * 201 - 201] = tzero / 3600.f;
		_BLNK__1.y[mm * 201 - 201] = 0.f;
		i__5 = n;
		for (nn = 2; nn <= i__5; ++nn) {
/* L305: */
		    _BLNK__1.y[nn + mm * 201 - 202] = _BLNK__1.yt[nn + lx * 
			    160 - 161];
		}
		++k;
		l = _BLNK__1.itab[k - 1];
		if (l <= 0) {
		    goto L315;
		} else {
		    goto L310;
		}
L310:
		;
	    }
	    ncv = npcv;
	    goto L318;
L315:
	    ncv = mm;
L318:
	    ilab = _BLNK__1.itab[k - 2];
	    curve_(_BLNK__1.x, _BLNK__1.y, _BLNK__1.npt, &ncv, &_BLNK__1.nloc[
		    ilab - 1]);
/* L320: */
	}
L330:
/* L350: */
	;
    }
    return 0;
} /* graph_ */

