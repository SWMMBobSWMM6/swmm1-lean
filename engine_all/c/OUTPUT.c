/* OUTPUT.f -- translated by f2c (version 20200916).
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
	    100], qinst[100], qinbar[100], qoubar[100];
    integer len[225], njunc[450]	/* was [225][2] */;
    real b[225], r__[225], a[225], at[225], ak[225], q[225], qbar[225], qave[
	    225], v[225], vt[225], vbar[225], fwind[225];
    integer numch[225], ntemp[8], nclos[225], nprt, iprt, nhprt, jprt[50];
    real prth[1500]	/* was [30][50] */;
    integer nqprt;
    real cprt[50], prtv[1500]	/* was [30][50] */, prtq[1500]	/* was [30][
	    50] */;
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
    real titl[18], xlab[11], ylab[6], horiz[20], vert[42]	/* was [7][6] 
	    */;
    integer it;
} lab_;

#define lab_1 lab_

Extern struct {
    real t[5];
    integer nz[5];
    real ax[5050]	/* was [101][50] */, ay[5050]	/* was [101][50] */;
    integer npt[50];
} plot_;

#define plot_1 plot_

/* Table of constant values */

static integer c__18 = 18;
static integer c__20 = 20;
static integer c__1 = 1;

/* Subroutine */ int output_(integer *ntint)
{
    /* Format strings */
    static char fmt_102[] = "(20a4)";
    static char fmt_50[] = "(\0020\002,40x,\002       PLOT LEGEND  \002,i5"
	    ",\002 = *\002,i5,\002 = +\002,i5,\002 = '\002,i5,\002 = X\002,i5,"
	    "\002 = .\002)";

    /* System generated locals */
    integer i__1, i__2;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsue(cilist *), do_uio(integer *, char *, ftnlen), e_wsue(void)
	    , f_rew(alist *), s_rsue(cilist *), e_rsue(void), s_wsfe(cilist *)
	    , e_wsfe(void);

    /* Local variables */
    static integer i__, j, k, n, ii, n22, nx, ndc;
    static real tmax;
    static integer nptn;
    extern /* Subroutine */ int curve_(real *, real *, integer *, integer *, 
	    integer *);
    static real dummy;
    static integer ncurve;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 5, 0, fmt_102, 0 };
    static cilist io___2 = { 0, 5, 0, fmt_102, 0 };
    static cilist io___3 = { 0, 5, 0, fmt_102, 0 };
    static cilist io___8 = { 0, 0, 0, 0, 0 };
    static cilist io___11 = { 0, 0, 0, 0, 0 };
    static cilist io___18 = { 0, 6, 0, fmt_50, 0 };


/*                                       OUTPUT SUBROUTINE               OUTP  2 */
/*                                       HYDRODYNAMICS PROGRAM           OUTP  3 */
/*                                       SPECIFICATION STATEMENTS        OUTP  4 */
/*                                                                       OUTP  5 */
/*                                                                       OUTP  6 */
/*                                       CONTROL                         OUTP  7 */
/*                                                                       OUTP  8 */
/*                                                                       OUTP 11 */
/*                                       GENERAL                         OUTP 12 */
/*                                                                       OUTP 13 */
/*                                                                       OUTP 16 */
/*                                       JUNCTIONS                       OUTP 17 */
/*                                                                       OUTP 18 */
/*                                                                       OUTP 23 */
/*                                       CHANNELS                        OUTP 24 */
/*                                                                       OUTP 25 */
/*                                                                       OUTP 30 */
/*                                       PRINTOUT AND PLOTTING           OUTP 31 */
/*                                                                       OUTP 32 */
/*                                                                       OUTP 37 */
/*                                       STAGE-TIME COEFFICIENTS         OUTP 38 */
/*                                                                       OUTP 39 */
/*                                                                       OUTP 42 */
/*                                       STORMWATER                      OUTP 43 */
/*                                                                       OUTP 44 */
/*                                                                       OUTP 47 */
/*                                       TAPES                           OUTP 48 */
/*                                                                       OUTP 50 */
    if (*ntint == 1) {
	goto L210;
    }
    s_rsfe(&io___1);
    do_fio(&c__18, (char *)&lab_1.titl[0], (ftnlen)sizeof(real));
    e_rsfe();
    s_rsfe(&io___2);
    do_fio(&c__20, (char *)&lab_1.horiz[0], (ftnlen)sizeof(real));
    e_rsfe();
    lab_1.it = 1;
    s_rsfe(&io___3);
    for (ii = 1; ii <= 7; ++ii) {
	do_fio(&c__1, (char *)&lab_1.vert[ii + lab_1.it * 7 - 8], (ftnlen)
		sizeof(real));
    }
    e_rsfe();
    return 0;
L210:
    dummy = 0.f;
    tmax = 1e4f;
    n22 = tapes_1.jout[tapes_1.ioutct - 1];
    io___8.ciunit = n22;
    s_wsue(&io___8);
    do_uio(&c__1, (char *)&tmax, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.nplt;
    for (j = 1; j <= i__1; ++j) {
	do_uio(&c__1, (char *)&dummy, (ftnlen)sizeof(real));
    }
    e_wsue();
    n = 0;
    al__1.aerr = 0;
    al__1.aunit = n22;
    f_rew(&al__1);
L220:
    ++n;
    if (n > 101) {
	goto L225;
    }
    io___11.ciunit = n22;
    s_rsue(&io___11);
    do_uio(&c__1, (char *)&plot_1.ax[n - 1], (ftnlen)sizeof(real));
    i__1 = _BLNK__1.nplt;
    for (j = 1; j <= i__1; ++j) {
	do_uio(&c__1, (char *)&plot_1.ay[n + j * 101 - 102], (ftnlen)sizeof(
		real));
    }
    e_rsue();
    if (plot_1.ax[n - 1] < 1e3f) {
	goto L220;
    }
L225:
    ncurve = n - 1;
    nptn = 0;
    n = 0;
L240:
    ++n;
    ndc = n;
L250:
    if (_BLNK__1.jplt[ndc - 1] >= 0) {
	goto L270;
    }
    ++ndc;
    goto L250;
L270:
    i__1 = ndc;
    for (j = n; j <= i__1; ++j) {
	k = j - n + 1;
	plot_1.npt[k - 1] = ncurve;
	i__2 = ncurve;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    plot_1.ax[i__ + k * 101 - 102] = plot_1.ax[i__ - 1];
	    plot_1.ay[i__ + k * 101 - 102] = plot_1.ay[i__ + j * 101 - 102];
/* L290: */
	}
    }
    nx = ndc - n + 1;
    ++nptn;
    curve_(plot_1.ax, plot_1.ay, plot_1.npt, &nx, &nptn);
    i__2 = ndc;
    for (j = n; j <= i__2; ++j) {
	k = j - n + 1;
	plot_1.npt[k - 1] = (i__1 = _BLNK__1.jplt[j - 1], abs(i__1));
/* L300: */
    }
    s_wsfe(&io___18);
    i__2 = nx;
    for (k = 1; k <= i__2; ++k) {
	do_fio(&c__1, (char *)&plot_1.npt[k - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    n = ndc;
    if (n < _BLNK__1.nplt) {
	goto L240;
    }
    return 0;
} /* output_ */

