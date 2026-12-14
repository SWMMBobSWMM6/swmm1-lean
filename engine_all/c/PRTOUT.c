/* PRTOUT.f -- translated by f2c (version 20200916).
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

static integer c__30 = 30;
static integer c__1 = 1;

/* Subroutine */ int prtout_(void)
{
    /* Format strings */
    static char fmt_100[] = "(\0021\00215a4,20x,\002WATER RESOURCES ENGINEER"
	    "S, INC.\002/\002 \00215a4,20x,\002WALNUT CREEK, CALIFORNIA\002"
	    "/\002 \00280x,\002RECEIVING WATER HYDRODYNAMICS\002//)";
    static char fmt_102[] = "(\0020\002,30a4)";
    static char fmt_104[] = "(\0020DAY IS\002,i4)";
    static char fmt_106[] = "(\0020  * * * * * * * * * * * * * * * * * * * *"
	    "   T I M E  H I S T O R Y  O F  S T A G E   * * * * * * * * * * "
	    "* * * * * * * * * *\002)";
    static char fmt_108[] = "(\0020\002,23x,\002 JUNCTION\002,i5,\002     JU"
	    "NCTION\002,i5,\002     JUNCTION\002,i5,\002     JUNCTION\002,i5"
	    ",\002     JUNCTION\002,i5,\002     JUNCTION\002,i5/\002        H"
	    "OUR\002,11x,\002 HEAD(FEET)        HEAD(FEET)        HEAD(FEET) "
	    "       HEAD(FEET)        HEAD(FEET)        HEAD(FEET)\002/)";
    static char fmt_110[] = "(\002 \002,f10.2,8x,f14.4,5f18.4)";
    static char fmt_112[] = "(\0020  * * * * * * * * * * * * * * *  T I M E "
	    " H I S T O R Y  O F  F L O W  A N D  V E L O C I T Y  * * * * * "
	    "* * * * * * * * * *\002)";
    static char fmt_114[] = "(\0020\002,18x,6(\002   CHANNEL\002,i3,i4)/,6x"
	    ",\002 HOUR              FLOW  VEL.       FLOW  VEL.       FLOW  "
	    "VEL.       FLOW  VEL.       FLOW  VEL.       FLOW  VEL.\002,/,24"
	    "x,\002 (CFS) (FPS)      (CFS) (FPS)      (CFS) (FPS)      (CFS) "
	    "(FPS)      (CFS) (FPS)      (CFS) (FPS)\002,/)";
    static char fmt_116[] = "(\002 \002,f10.2,8x,6(f10.0,f7.2))";
    static char fmt_118[] = "(\0021HYDROGRAPH INPUT NODES TO SYSTEM\002,//(6"
	    "x,10i10))";

    /* System generated locals */
    integer i__1, i__2, i__3;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, k, l;
    static real t;
    static integer ic, jc, lt, nx;
    static real hour;
    static integer ntint;
    extern /* Subroutine */ int output_(integer *);

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 6, 0, fmt_100, 0 };
    static cilist io___3 = { 0, 0, 0, fmt_102, 0 };
    static cilist io___4 = { 0, 0, 0, fmt_104, 0 };
    static cilist io___5 = { 0, 6, 0, fmt_106, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_108, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_110, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_100, 0 };
    static cilist io___14 = { 0, 0, 0, fmt_102, 0 };
    static cilist io___15 = { 0, 0, 0, fmt_104, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_112, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_114, 0 };
    static cilist io___21 = { 0, 6, 0, fmt_116, 0 };
    static cilist io___23 = { 0, 0, 0, fmt_118, 0 };


/*                                                                       PRTO  2 */
/*                                       PRINTING OUTPUT ROUTINE         PRTO  3 */
/*                                                                       PRTO  4 */
/*                                       HYDRODYNAMICS PROGRAM           PRTO  5 */
/*                                       SPECIFICATION STATEMENTS        PRTO  6 */
/*                                                                       PRTO  7 */
/*                                                                       PRTO  8 */
/*                                       CONTROL                         PRTO  9 */
/*                                                                       PRTO 10 */
/*                                                                       PRTO 13 */
/*                                       GENERAL                         PRTO 14 */
/*                                                                       PRTO 15 */
/*                                                                       PRTO 18 */
/*                                       JUNCTIONS                       PRTO 19 */
/*                                                                       PRTO 20 */
/*                                                                       PRTO 25 */
/*                                       CHANNELS                        PRTO 26 */
/*                                                                       PRTO 27 */
/*                                                                       PRTO 32 */
/*                                       PRINTOUT AND PLOTTING           PRTO 33 */
/*                                                                       PRTO 34 */
/*                                                                       PRTO 38 */
/*                                       STAGE-TIME COEFFICIENTS         PRTO 39 */
/*                                                                       PRTO 40 */
/*                                                                       PRTO 43 */
/*                                       STORMWATER                      PRTO 44 */
/*                                                                       PRTO 45 */
/*                                                                       PRTO 48 */
/*                                       TAPES                           PRTO 49 */
/*                                                                       PRTO 50 */
/*                                                                       PRTO 52 */
/*                                       TYPE DESIGNATIONS               PRTO 53 */
/*                                                                       PRTO 54 */
/* L100: */
    i__1 = _BLNK__1.nhprt;
    for (i__ = 1; i__ <= i__1; i__ += 6) {
	s_wsfe(&io___2);
	do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
	e_wsfe();
	io___3.ciunit = contr_1.n6;
	s_wsfe(&io___3);
	do_fio(&c__30, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
	e_wsfe();
	io___4.ciunit = contr_1.n6;
	s_wsfe(&io___4);
	do_fio(&c__1, (char *)&contr_1.nt, (ftnlen)sizeof(integer));
	e_wsfe();
	s_wsfe(&io___5);
	e_wsfe();
	s_wsfe(&io___6);
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ - 1], (ftnlen)sizeof(integer)
		);
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ + 1], (ftnlen)sizeof(integer)
		);
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ + 2], (ftnlen)sizeof(integer)
		);
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ + 3], (ftnlen)sizeof(integer)
		);
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ + 4], (ftnlen)sizeof(integer)
		);
	e_wsfe();
	t = contr_1.tzero - contr_1.delt * (real) contr_1.nhcyc;
/* Computing MIN */
	i__2 = i__ + 5;
	lt = min(i__2,_BLNK__1.nhprt);
	i__2 = _BLNK__1.ltime;
	for (l = 1; l <= i__2; ++l) {
	    t += contr_1.delt * (real) contr_1.nhcyc;
	    hour = t / 3600.f;
/* L220: */
	    s_wsfe(&io___11);
	    do_fio(&c__1, (char *)&hour, (ftnlen)sizeof(real));
	    i__3 = lt;
	    for (k = i__; k <= i__3; ++k) {
		do_fio(&c__1, (char *)&_BLNK__1.prth[l + k * 30 - 31], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
    }
/*                                                                       PRTO 83 */
/*                                       PRINT FLOWS AND VELOCITIES      PRTO 84 */
/*                                                                       PRTO 85 */
    i__3 = _BLNK__1.nqprt;
    for (i__ = 1; i__ <= i__3; i__ += 6) {
	s_wsfe(&io___13);
	do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
	e_wsfe();
	io___14.ciunit = contr_1.n6;
	s_wsfe(&io___14);
	do_fio(&c__30, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
	e_wsfe();
	io___15.ciunit = contr_1.n6;
	s_wsfe(&io___15);
	do_fio(&c__1, (char *)&contr_1.nt, (ftnlen)sizeof(integer));
	e_wsfe();
	s_wsfe(&io___16);
	e_wsfe();
	for (ic = 1; ic <= 6; ++ic) {
	    jc = i__ - 1 + ic;
	    nx = _BLNK__1.cprt[jc - 1];
	    if (jc > _BLNK__1.nqprt) {
		nx = _BLNK__1.cprt[_BLNK__1.nqprt - 1];
	    }
	    _BLNK__1.idum[(ic << 1) - 2] = (i__2 = _BLNK__1.njunc[nx - 1], 
		    abs(i__2));
	    _BLNK__1.idum[(ic << 1) - 1] = (i__2 = _BLNK__1.njunc[nx + 224], 
		    abs(i__2));
/* L230: */
	}
	s_wsfe(&io___20);
	for (ic = 1; ic <= 12; ++ic) {
	    do_fio(&c__1, (char *)&_BLNK__1.idum[ic - 1], (ftnlen)sizeof(
		    integer));
	}
	e_wsfe();
	t = contr_1.tzero - contr_1.delt * (real) contr_1.nhcyc;
/* Computing MIN */
	i__2 = i__ + 5;
	lt = min(i__2,_BLNK__1.nqprt);
	i__2 = _BLNK__1.ltime;
	for (l = 1; l <= i__2; ++l) {
	    t += contr_1.delt * (real) contr_1.nhcyc;
	    hour = t / 3600.f;
/* L240: */
	    s_wsfe(&io___21);
	    do_fio(&c__1, (char *)&hour, (ftnlen)sizeof(real));
	    i__1 = lt;
	    for (k = i__; k <= i__1; ++k) {
		do_fio(&c__1, (char *)&_BLNK__1.prtq[l + k * 30 - 31], (
			ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&_BLNK__1.prtv[l + k * 30 - 31], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
    }
    if (_BLNK__1.nexit == 1) {
	s_stop("3333", (ftnlen)4);
    }
    i__1 = _BLNK__1.nhprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.prth[i__ * 30 - 30] = _BLNK__1.prth[_BLNK__1.ltime + i__ * 
		30 - 31];
/* L260: */
    }
    i__1 = _BLNK__1.nqprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.prtq[i__ * 30 - 30] = _BLNK__1.prtq[_BLNK__1.ltime + i__ * 
		30 - 31];
	_BLNK__1.prtv[i__ * 30 - 30] = _BLNK__1.prtv[_BLNK__1.ltime + i__ * 
		30 - 31];
/* L280: */
    }
    ntint = 1;
    output_(&ntint);
    if (_BLNK__1.njsw > 0) {
	io___23.ciunit = contr_1.n6;
	s_wsfe(&io___23);
	i__1 = _BLNK__1.njsw;
	for (l = 1; l <= i__1; ++l) {
	    do_fio(&c__1, (char *)&_BLNK__1.jsw[l - 1], (ftnlen)sizeof(
		    integer));
	}
	e_wsfe();
    }
    return 0;
} /* prtout_ */

