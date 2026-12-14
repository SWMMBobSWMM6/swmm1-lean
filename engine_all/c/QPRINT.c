/* QPRINT.f -- translated by f2c (version 20200916).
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
    integer jgw, ntc, nqcyc;
    real deltq, qe, qf, alpha[30], titlsw[30];
    integer icol[10], iswch[10];
    real reaer[6], decay[6], xr[6], xme[6], xmf[6], xmeo[6];
    integer n5, n6, n10, n20, n30, n40, nstart;
    real xrqd;
    integer nj, nchan[800]	/* was [100][8] */;
    real qin[100], qou[100], vol[100], volo[100], as[100];
    integer nc, njunc[450]	/* was [225][2] */;
    real q[225];
    integer len[225];
    real u[225];
    integer njsw, jsw[20], mjsw, isw[20];
    real tt[2], ct[240]	/* was [6][20][2] */;
    integer instm, kcon, kcono;
    real c2[6], cs[6];
    integer icon[6];
    real csat[6], c__[600]	/* was [100][6] */, sumc[600]	/* was [100][
	    6] */, cmax[600]	/* was [100][6] */, cmin[600]	/* was [100][
	    6] */, madd[600]	/* was [100][6] */, dcdt[600]	/* was [100][
	    6] */, ce[240]	/* was [6][20][2] */, te[6], tep[6], slope[20]
	    , cspin[600]	/* was [100][6] */, title[36]	/* was [6][6] 
	    */, teo[6];
    integer nqprt, itcprt, lqcprt, nstprt, nqctot, iskip, mstprt, nprt, kprt;
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__30 = 30;
static integer c__1 = 1;
static integer c__10 = 10;

/* Subroutine */ int qprint_(void)
{
    /* Format strings */
    static char fmt_4100[] = "(\0020\00215a4,15a4)";
    static char fmt_101[] = "(\0021\00215a4,36x,\002 FWQA STORMWATER MODEL  "
	    "        \002/\002 \00215a4,36x,\002                         \002/"
	    "\002 \00296x,\002 RECEIVING WATER QUALITY    \002//)";
    static char fmt_321[] = "(\0020JUNCTION CONCENTRATIONS, DURING TIME CY"
	    "CLE\002,i4,\002 ,QUALITY CYCLE\002,i4//)";
    static char fmt_325[] = "(//15x,\002  CONSTITUENT NUMBER\002,i3,6a4/9x,1"
	    "0i10/\002    JUNCTION\002)";
    static char fmt_111[] = "(i4,\002 TO \002,i3,1x,10f10.2)";

    /* System generated locals */
    integer i__1, i__2, i__3;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, j, l, kc, ii;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 0, fmt_101, 0 };
    static cilist io___2 = { 0, 0, 0, fmt_4100, 0 };
    static cilist io___3 = { 0, 0, 0, fmt_321, 0 };
    static cilist io___5 = { 0, 0, 0, fmt_325, 0 };
    static cilist io___9 = { 0, 0, 0, fmt_111, 0 };


/*                                                                       QPRI  2 */
/*                                                                       QPRI  3 */
/*                                       PRINT ROUTINE FOR QUALITY       QPRI  4 */
/*                                       CYCLE OUTPUT.                   QPRI  5 */
/*                                                                       QPRI  6 */
/*                                       SPECIFICATION STATEMENTS        QPRI  7 */
/*                                                                       QPRI  8 */
/*                                       GENERAL AND CONTROL             QPRI  9 */
/*                                                                       QPRI 10 */
/*                                                                       QPRI 14 */
/*                                       JUNCTIONS                       QPRI 15 */
/*                                                                       QPRI 16 */
/*                                                                       QPRI 19 */
/*                                       CHANNELS                        QPRI 20 */
/*                                                                       QPRI 21 */
/*                                                                       QPRI 23 */
/*                                       STORMWATER                      QPRI 24 */
/*                                                                       QPRI 25 */
/*                                                                       QPRI 28 */
/*                                       QUALITY                         QPRI 29 */
/*                                                                       QPRI 30 */
/*                                                                       QPRI 34 */
/*                                       PRINTING                        QPRI 35 */
/*                                                                       QPRI 36 */
/*                                                                       QPRI 38 */
/*                                                                       QPRI 39 */
    if (_BLNK__1.iskip != _BLNK__1.nqprt) {
	goto L5020;
    }
    ++_BLNK__1.nqctot;
/* L4100: */
    io___1.ciunit = _BLNK__1.n6;
    s_wsfe(&io___1);
    do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
    e_wsfe();
    io___2.ciunit = _BLNK__1.n6;
    s_wsfe(&io___2);
    do_fio(&c__30, (char *)&_BLNK__1.titlsw[0], (ftnlen)sizeof(real));
    e_wsfe();
    io___3.ciunit = _BLNK__1.n6;
    s_wsfe(&io___3);
    do_fio(&c__1, (char *)&_BLNK__1.nstprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.mstprt, (ftnlen)sizeof(integer));
    e_wsfe();
    i__1 = _BLNK__1.kcon;
    for (kc = 1; kc <= i__1; ++kc) {
	io___5.ciunit = _BLNK__1.n6;
	s_wsfe(&io___5);
	do_fio(&c__1, (char *)&kc, (ftnlen)sizeof(integer));
	for (ii = 1; ii <= 6; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.title[ii + kc * 6 - 7], (ftnlen)
		    sizeof(real));
	}
	do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer));
	e_wsfe();
	i__2 = _BLNK__1.nj;
	for (i__ = 1; i__ <= i__2; i__ += 10) {
/* Computing MIN */
	    i__3 = i__ + 9;
	    l = min(i__3,_BLNK__1.nj);
/* L110: */
	    io___9.ciunit = _BLNK__1.n6;
	    s_wsfe(&io___9);
	    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	    i__3 = l;
	    for (j = i__; j <= i__3; ++j) {
		do_fio(&c__1, (char *)&_BLNK__1.c__[j + kc * 100 - 101], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
/* L322: */
    }
    _BLNK__1.iskip = 1;
    goto L5010;
L5020:
    ++_BLNK__1.iskip;
L5010:
    return 0;
} /* qprint_ */

