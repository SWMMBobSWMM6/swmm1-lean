/* INQUAL.f -- translated by f2c (version 20200916).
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
    integer jgw, ntc, nqcyc;
    real deltq, qe, qf, alpha[30], titlsw[30];
    integer icol[10], iswch[10];
    real reaer[6], decay[6], xr[6], xme[6], xmf[6], xmeo[6];
    integer n5, n6, n10, n20, n30, n40, nstart;
    real xrqd;
    integer nj, nchan[800]	/* was [100][8] */;
    real qin[100], qou[100], vol[100], volo[100], as[100];
    integer nc, njunc[450]	/* was [225][2] */;
    real q[225], len[225], u[225];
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

static integer c__10 = 10;
static integer c__30 = 30;
static integer c__1 = 1;
static integer c__36 = 36;
static integer c__6 = 6;

/* Subroutine */ int inqual_(void)
{
    /* Initialized data */

    static struct {
	char e_1[4];
	real e_2;
	} equiv_61 = { "(DO)", 0.f };

#define disoxy (*(real *)&equiv_61)


    /* Format strings */
    static char fmt_555[] = "(10i5)";
    static char fmt_6[] = "(\0021SWITCH SETTINGS\002/(10i10))";
    static char fmt_556[] = "(3i5,f5.0)";
    static char fmt_1105[] = "(\0020NUMBER OF DAYS\002,i5)";
    static char fmt_4100[] = "(\0021\00215a4,15a4)";
    static char fmt_101[] = "(\0020\00215a4,36x,\002 WATER RESOURCES ENGINEE"
	    "RS, INC.\002/\002 \00215a4,36x,\002 WALNUT CREEK, CALIFORNIA\002/"
	    "\002 \00296x,\002 DYNAMIC STORM WATER QUALITY  \002//)";
    static char fmt_1100[] = "(\0020MAXIMUM JUNCTION NUMBER\002,i5)";
    static char fmt_1102[] = "(\0020MAXIMUM CHANNEL NUMBER\002,i5)";
    static char fmt_1104[] = "(\0020NUMBER OF QUALITY CYCLES PER DAY\002,i5)";
    static char fmt_1101[] = "(\0020NUMBER OF CONSTITUENTS\002,i4)";
    static char fmt_1106[] = "(\0020LENGTH OF QUALITY INTEGRATION STEP (SECO"
	    "NDS)\002,f7.0)";
    static char fmt_1110[] = "(\0020PRINT INTERVAL,\002,i4,\002 DAYS\002)";
    static char fmt_1112[] = "(\0020EXCHANGE REQUIREMENT AT OCEAN\002,f7.2)";
    static char fmt_4200[] = "(\0020THERE ARE\002,i3,\002 STORMWATER INPUT J"
	    "UNCTIONS\002)";
    static char fmt_5040[] = "(\0020QUALITY CYCLE CONCENTRATIONS, PRINTOUT S"
	    "TARTS IN TIME CYCLE\002,i3,\002 , PRINTED EVERY\002,i3,\002  HOU"
	    "R(S), FOR A TOTAL OF\002,i3,\002 HOURS\002)";
    static char fmt_9[] = "(i5,f10.0,3e5.0,5x,6a4)";
    static char fmt_14[] = "(\0021CONSTITUENT NUMBER\002,i2,20x,6a4//,\002 S"
	    "INK CONCENTRATION\002,f8.2)";
    static char fmt_1113[] = "(\0020OXYGEN SATURATION (MGL)\002,f6.2)";
    static char fmt_1114[] = "(\0020REAERATION COEFFICIENT (1/SQ FT/DAY)\002"
	    ",e10.3)";
    static char fmt_1115[] = "(\0020DECAY COEFFICIENT (1/DAY)\002,f6.2)";
    static char fmt_1116[] = "(\0020DISSOLVED OXYGEN FOR THIS CONSTITUENT IS"
	    " CONSTITUENT\002,i2)";
    static char fmt_1220[] = "(i5,4f10.0)";
    static char fmt_3050[] = "(\0020\002,34x,\002 INITIAL CONCENTRATIONS (MG"
	    "L), BY JUNCTION\002,//9x,10i10/,\002   JUNCTION\002)";
    static char fmt_111[] = "(i4,\002  TO \002,i3,1x,10e10.4)";
    static char fmt_3070[] = "(\0020\002,33x,\002 MASS LOADINGS (MILLIONS OF"
	    " LBS/DAY), BY JUNCTION\002,/9x,10i10/,\002   JUNCTION\002)";
    static char fmt_2111[] = "(i4,\002 TO \002i3,1x,-6p10f10.3)";
    static char fmt_3100[] = "(\0021\002,20x,\002 INITIAL DISSOLVED OXYGEN C"
	    "ONCENTRATIONS (MGL), BY JUNCTION\002,//9x,10i10/,\002   JUNCTIO"
	    "N\002)";
    static char fmt_3120[] = "(\0020\002,20x,\002 DISSOLVED OXYGEN CONCENTRA"
	    "TION OF INFLOW (MGL), JUNCTION\002,//9x,10i10/,\002   JUNCTIO"
	    "N\002)";
    static char fmt_4280[] = "(16i5)";
    static char fmt_4320[] = "(8f10.0)";
    static char fmt_4380[] = "(\0020\00210x,\002 CONSTITUENT NUMBER\002,i5"
	    ",\002 AT  \002,f5.2,\002 HOURS FROM START\002/)";
    static char fmt_4340[] = "(\002 \00210x,i5,10e10.4)";

    /* System generated locals */
    integer i__1, i__2, i__3;
    alist al__1;

    /* Builtin functions */
    integer f_rew(alist *), s_rsfe(cilist *), do_fio(integer *, char *, 
	    ftnlen), e_rsfe(void), s_wsfe(cilist *), e_wsfe(void), s_rsue(
	    cilist *), do_uio(integer *, char *, ftnlen), e_rsue(void), 
	    s_wsue(cilist *), e_wsue(void);

    /* Local variables */
    static integer i__, j, k, l, n, ic, kc, nq;
    static real cpp, ctt;
    static integer jtt;
    static real time, cppox, cttox;
    static integer mtotal, kstart;

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 5, 0, fmt_555, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_6, 0 };
    static cilist io___7 = { 0, 0, 0, 0, 0 };
    static cilist io___10 = { 0, 0, 0, 0, 0 };
    static cilist io___12 = { 0, 0, 0, 0, 0 };
    static cilist io___13 = { 0, 0, 0, 0, 0 };
    static cilist io___14 = { 0, 0, 0, 0, 0 };
    static cilist io___15 = { 0, 0, 0, 0, 0 };
    static cilist io___16 = { 0, 5, 0, fmt_556, 0 };
    static cilist io___17 = { 0, 6, 0, fmt_1105, 0 };
    static cilist io___18 = { 0, 0, 0, fmt_555, 0 };
    static cilist io___19 = { 0, 0, 0, fmt_4100, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_101, 0 };
    static cilist io___21 = { 0, 0, 0, fmt_556, 0 };
    static cilist io___22 = { 0, 6, 0, fmt_1100, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_1102, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_1104, 0 };
    static cilist io___25 = { 0, 6, 0, fmt_1105, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_1101, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_1106, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_1110, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_1112, 0 };
    static cilist io___30 = { 0, 0, 0, fmt_4200, 0 };
    static cilist io___32 = { 0, 0, 0, fmt_5040, 0 };
    static cilist io___34 = { 0, 5, 0, fmt_9, 0 };
    static cilist io___35 = { 0, 6, 0, fmt_14, 0 };
    static cilist io___37 = { 0, 6, 0, fmt_1113, 0 };
    static cilist io___38 = { 0, 6, 0, fmt_1114, 0 };
    static cilist io___39 = { 0, 6, 0, fmt_1115, 0 };
    static cilist io___40 = { 0, 6, 0, fmt_1116, 0 };
    static cilist io___41 = { 0, 5, 0, fmt_1220, 0 };
    static cilist io___47 = { 0, 6, 0, fmt_3050, 0 };
    static cilist io___48 = { 0, 6, 0, fmt_111, 0 };
    static cilist io___49 = { 0, 6, 0, fmt_3070, 0 };
    static cilist io___50 = { 0, 6, 0, fmt_2111, 0 };
    static cilist io___51 = { 0, 6, 0, fmt_3100, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_111, 0 };
    static cilist io___53 = { 0, 6, 0, fmt_3120, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_111, 0 };
    static cilist io___56 = { 0, 0, 0, fmt_4280, 0 };
    static cilist io___57 = { 0, 0, 0, fmt_4320, 0 };
    static cilist io___59 = { 0, 0, 0, fmt_4380, 0 };
    static cilist io___60 = { 0, 0, 0, fmt_4340, 0 };


/*                                                                       INQU  2 */
/*                                       INPUT DATA SUBROUTINE           INQU  3 */
/*                                                                       INQU  4 */
/*                                                                       INQU  5 */
/*                                       SPECIFICATION STATEMENTS        INQU  6 */
/*                                                                       INQU  7 */
/*                                       GENERAL AND CONTROL             INQU  8 */
/*                                                                       INQU  9 */
/*                                                                       INQU 11 */
/*                                                                       INQU 12 */
/*                                                                       INQU 16 */
/*                                       JUNCTIONS                       INQU 17 */
/*                                                                       INQU 18 */
/*                                                                       INQU 21 */
/*                                       CHANNELS                        INQU 22 */
/*                                                                       INQU 23 */
/*                                                                       INQU 25 */
/*                                       STORMWATER                      INQU 26 */
/*                                                                       INQU 27 */
/*                                                                       INQU 30 */
/*                                       QUALITY                         INQU 31 */
/*                                                                       INQU 32 */
/*                                                                       INQU 36 */
/*                                       PRINTING                        INQU 37 */
/*                                                                       INQU 38 */
/*                                                                       INQU 40 */
/*                                                                       INQU 42 */
/*                                                                       INQU 44 */
    _BLNK__1.n5 = 5;
    _BLNK__1.n6 = 6;
/*                                                                       INQU 47 */
/*                                       READ N10,N30,N40  N10 SHOULD BE INQU 48 */
/*                                       DRUM OR DISC STORAGE, N30 AND   INQU 49 */
/*                                       N40 SHOULD BE MAGNETIC TAPE     INQU 50 */
/*                                       IF USED.                        INQU 51 */
/*                                                                       INQU 52 */
    _BLNK__1.n10 = tapes_1.nscrat[1];
    _BLNK__1.n30 = tapes_1.nscrat[2];
    _BLNK__1.n40 = tapes_1.nscrat[3];
    al__1.aerr = 0;
    al__1.aunit = _BLNK__1.n10;
    f_rew(&al__1);
    al__1.aerr = 0;
    al__1.aunit = _BLNK__1.n20;
    f_rew(&al__1);
/*                                                                       INQU 58 */
/*                                       READ - - ISWCH VALUES           INQU 59 */
/*                                                                       INQU 60 */
/*                                       IF THE SWITCH VALUE IS 1, THEN  INQU 61 */
/*                                       THE STATEMENT OF ACTION         INQU 62 */
/*                                       CONTROLLED BY THE SWITCH WILL   INQU 63 */
/*                                       OCCUR.                          INQU 64 */
/*                                                                       INQU 65 */
/*                                       SWITCH 1 - INPUT INITIAL CONCEN-INQU 66 */
/*                                       TRATIONS FROM TAPE N30.         INQU 67 */
/*                                       SWITCH 2 - SKIP PRINTING MAXIMUMINQU 68 */
/*                                       AND MINIMUM CONCENTRATIONS      INQU 69 */
/*                                       SWITCH 3 - WRITE CONCENTRATIONS INQU 70 */
/*                                       ON TAPE N40 FOR A RESTART.      INQU 71 */
/*                                       (ALSO WRITES HYDRAULIC INFORMA- INQU 72 */
/*                                       TION)                           INQU 73 */
/*                                       SWITCH 4 - BOD/DO IS AT LEAST   INQU 74 */
/*                                       ONE OF THE CONSTITUENTS.        INQU 75 */
/*                                       SWITCH 5 - RECEIVING WATER IS   INQU 76 */
/*                                       TIDALLY INFLUENCED.             INQU 77 */
/*                                       SWITCH 10 - THIS SWITCH IS SET  INQU 78 */
/*                                       BY N30 IF A RESTART TAPE IS USEDINQU 79 */
/*                                       OR IT CAN BE READ IN IF THE     INQU 80 */
/*                                       FIRST TIDAL CYCLE ONLY IS       INQU 81 */
/*                                       REPEATED                        INQU 82 */
/*                                                                       INQU 83 */
    s_rsfe(&io___2);
    do_fio(&c__10, (char *)&_BLNK__1.iswch[0], (ftnlen)sizeof(integer));
    e_rsfe();
    if (_BLNK__1.iswch[0] == 1) {
	al__1.aerr = 0;
	al__1.aunit = _BLNK__1.n30;
	f_rew(&al__1);
    }
    if (_BLNK__1.iswch[2] == 1) {
	al__1.aerr = 0;
	al__1.aunit = _BLNK__1.n40;
	f_rew(&al__1);
    }
    for (i__ = 1; i__ <= 10; ++i__) {
/* L11: */
	_BLNK__1.icol[i__ - 1] = i__;
    }
    s_wsfe(&io___4);
    do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer));
    do_fio(&c__10, (char *)&_BLNK__1.iswch[0], (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       INQU 92 */
/*                                       INITIALIZATION                  INQU 93 */
/*                                                                       INQU 94 */
    for (i__ = 1; i__ <= 6; ++i__) {
	_BLNK__1.icon[i__ - 1] = 0;
	_BLNK__1.decay[i__ - 1] = 0.f;
	_BLNK__1.cs[i__ - 1] = 0.f;
	_BLNK__1.csat[i__ - 1] = 0.f;
	_BLNK__1.reaer[i__ - 1] = 0.f;
	for (j = 1; j <= 100; ++j) {
	    _BLNK__1.c__[j + i__ * 100 - 101] = 0.f;
	    _BLNK__1.madd[j + i__ * 100 - 101] = 0.f;
/* L5090: */
	}
/* L5100: */
    }
    for (i__ = 1; i__ <= 6; ++i__) {
	_BLNK__1.te[i__ - 1] = 0.f;
	_BLNK__1.tep[i__ - 1] = 0.f;
	for (l = 1; l <= 20; ++l) {
	    _BLNK__1.ce[i__ + (l + 20) * 6 - 127] = 0.f;
	    _BLNK__1.ce[i__ + (l + 40) * 6 - 127] = 0.f;
/* L5140: */
	}
/* L5150: */
    }
/*                                                                       INQU114 */
/*                                       SYSTEM DATA IS READ FROM        INQU115 */
/*                                       RECEIVING WATER QUANTITY PROGRAMINQU116 */
/*                                                                       INQU117 */
    io___7.ciunit = _BLNK__1.n20;
    s_rsue(&io___7);
    do_uio(&c__30, (char *)&_BLNK__1.titlsw[0], (ftnlen)sizeof(real));
    do_uio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.nj, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.nc, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.nqcyc, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.deltq, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.nj;
    for (j = 1; j <= i__1; ++j) {
	for (k = 1; k <= 8; ++k) {
	    do_uio(&c__1, (char *)&_BLNK__1.nchan[j + k * 100 - 101], (ftnlen)
		    sizeof(integer));
	}
	do_uio(&c__1, (char *)&_BLNK__1.as[j - 1], (ftnlen)sizeof(real));
    }
    i__2 = _BLNK__1.nc;
    for (n = 1; n <= i__2; ++n) {
	do_uio(&c__1, (char *)&_BLNK__1.len[n - 1], (ftnlen)sizeof(real));
	for (k = 1; k <= 2; ++k) {
	    do_uio(&c__1, (char *)&_BLNK__1.njunc[n + k * 225 - 226], (ftnlen)
		    sizeof(integer));
	}
    }
    e_rsue();
/*                                                                       INQU120 */
/*                                                                       INQU121 */
/*                                       FLOW INFORMATION IS TRANSFERRED INQU122 */
/*                                       TO FAST STORAGE, DRUM OR DISC.  INQU123 */
/*                                                                       INQU124 */
    i__1 = _BLNK__1.nqcyc;
    for (i__ = 1; i__ <= i__1; ++i__) {
	io___10.ciunit = _BLNK__1.n20;
	s_rsue(&io___10);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__2 = _BLNK__1.nc;
	for (n = 1; n <= i__2; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_rsue();
/* L90: */
	io___12.ciunit = _BLNK__1.n10;
	s_wsue(&io___12);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__2 = _BLNK__1.nc;
	for (n = 1; n <= i__2; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_wsue();
    }
    al__1.aerr = 0;
    al__1.aunit = _BLNK__1.n10;
    f_rew(&al__1);
/*                                                                       INQU129 */
/*                                       RESTART OPTION - ALL DATA READ  INQU130 */
/*                                       FROM TAPE N30.                  INQU131 */
/*                                                                       INQU132 */
    if (_BLNK__1.iswch[0] != 1) {
	goto L95;
    }
    _BLNK__1.iswch[9] = 1;
    io___13.ciunit = _BLNK__1.n30;
    s_rsue(&io___13);
    do_uio(&c__1, (char *)&_BLNK__1.jgw, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.kcon, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.kcono, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.ntc, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.nprt, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.njsw, (ftnlen)sizeof(integer));
    do_uio(&c__36, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.c2[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.cs[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.icon[0], (ftnlen)sizeof(integer));
    do_uio(&c__6, (char *)&_BLNK__1.csat[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.reaer[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.decay[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xr[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xme[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xmf[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xmeo[0], (ftnlen)sizeof(real));
    i__2 = _BLNK__1.nj;
    for (j = 1; j <= i__2; ++j) {
	do_uio(&c__1, (char *)&_BLNK__1.volo[j - 1], (ftnlen)sizeof(real));
	i__3 = _BLNK__1.kcon;
	for (k = 1; k <= i__3; ++k) {
	    do_uio(&c__1, (char *)&_BLNK__1.c__[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.sumc[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.madd[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.cmax[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.cmin[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	}
    }
    e_rsue();
    i__3 = _BLNK__1.nqcyc;
    for (i__ = 1; i__ <= i__3; ++i__) {
	io___14.ciunit = _BLNK__1.n30;
	s_rsue(&io___14);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__2 = _BLNK__1.nc;
	for (n = 1; n <= i__2; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__1 = _BLNK__1.nj;
	for (j = 1; j <= i__1; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_rsue();
/* L4285: */
	io___15.ciunit = _BLNK__1.n10;
	s_wsue(&io___15);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__2 = _BLNK__1.nc;
	for (n = 1; n <= i__2; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__1 = _BLNK__1.nj;
	for (j = 1; j <= i__1; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_wsue();
    }
    al__1.aerr = 0;
    al__1.aunit = _BLNK__1.n30;
    f_rew(&al__1);
    al__1.aerr = 0;
    al__1.aunit = _BLNK__1.n10;
    f_rew(&al__1);
    _BLNK__1.kprt = _BLNK__1.ntc;
    _BLNK__1.nstart = _BLNK__1.ntc + 1;
/*                                                                       INQU145 */
/*                                       THIS IS A READ ONLY ON RESTART  INQU146 */
/*                                                                       INQU147 */
    s_rsfe(&io___16);
    do_fio(&c__1, (char *)&_BLNK__1.ntc, (ftnlen)sizeof(integer));
    e_rsfe();
    s_wsfe(&io___17);
    do_fio(&c__1, (char *)&_BLNK__1.ntc, (ftnlen)sizeof(integer));
    e_wsfe();
    goto L39;
L95:
/*                                                                       INQU152 */
/*                                       NJSW - NUMBER OF STORM WATER    INQU153 */
/*                                       INPUT JUNCTIONS.                INQU154 */
/*                                                                       INQU155 */
/*                                       ITCPRT - DAY CYCLE FOR START    INQU156 */
/*                                       OF DETAILED QUALITY CYCLE       INQU157 */
/*                                       PRINTED INFORMATION.            INQU158 */
/*                                                                       INQU159 */
/*                                       NQPRT - QUALITY CYCLE INCREMENT INQU160 */
/*                                       BETWEEN PRINTED CYCLES.         INQU161 */
/*                                                                       INQU162 */
/*                                       LQCPRT - TOTAL NUMBER OF QUALITYINQU163 */
/*                                       CYCLES PRINTED (PRESENTLY       INQU164 */
/*                                       LIMITED TO 50)                  INQU165 */
/*                                                                       INQU166 */
/*                                                                       INQU167 */
/*                                       READ PRINT INFORMATION FOR      INQU168 */
/*                                       DETAILED QUALITY PRINTING.      INQU169 */
/*                                                                       INQU170 */
    io___18.ciunit = _BLNK__1.n5;
    s_rsfe(&io___18);
    do_fio(&c__1, (char *)&_BLNK__1.njsw, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.itcprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nqprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.lqcprt, (ftnlen)sizeof(integer));
    e_rsfe();
    io___19.ciunit = _BLNK__1.n6;
    s_wsfe(&io___19);
    do_fio(&c__30, (char *)&_BLNK__1.titlsw[0], (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___20);
    do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       INQU178 */
/*                                       READ GENERAL CONTROL PARAMETERS INQU179 */
/*                                       AND DATA.                       INQU180 */
/*                                                                       INQU181 */
    io___21.ciunit = _BLNK__1.n5;
    s_rsfe(&io___21);
    do_fio(&c__1, (char *)&_BLNK__1.ntc, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kcon, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.xrqd, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___22);
    do_fio(&c__1, (char *)&_BLNK__1.nj, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___23);
    do_fio(&c__1, (char *)&_BLNK__1.nc, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&_BLNK__1.nqcyc, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___25);
    do_fio(&c__1, (char *)&_BLNK__1.ntc, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___26);
    do_fio(&c__1, (char *)&_BLNK__1.kcon, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___27);
    do_fio(&c__1, (char *)&_BLNK__1.deltq, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___28);
    do_fio(&c__1, (char *)&_BLNK__1.nprt, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___29);
    do_fio(&c__1, (char *)&_BLNK__1.xrqd, (ftnlen)sizeof(real));
    e_wsfe();
    io___30.ciunit = _BLNK__1.n6;
    s_wsfe(&io___30);
    do_fio(&c__1, (char *)&_BLNK__1.njsw, (ftnlen)sizeof(integer));
    e_wsfe();
    mtotal = _BLNK__1.lqcprt * _BLNK__1.nqprt;
    io___32.ciunit = _BLNK__1.n6;
    s_wsfe(&io___32);
    do_fio(&c__1, (char *)&_BLNK__1.itcprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nqprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&mtotal, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       INQU207 */
/*                                       READ QUALITY BOUNDARY DATA      INQU208 */
/*                                       KCONO IS NUMBER OF CONSTITUENTS INQU209 */
/*                                                                       INQU210 */
    _BLNK__1.kcono = _BLNK__1.kcon;
    i__2 = _BLNK__1.kcono;
    for (kc = 1; kc <= i__2; ++kc) {
	s_rsfe(&io___34);
	do_fio(&c__1, (char *)&_BLNK__1.jgw, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.cs[kc - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.csat[kc - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.reaer[kc - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.decay[kc - 1], (ftnlen)sizeof(real));
	for (i__ = 1; i__ <= 6; ++i__) {
	    do_fio(&c__1, (char *)&_BLNK__1.title[i__ + kc * 6 - 7], (ftnlen)
		    sizeof(real));
	}
	e_rsfe();
	s_wsfe(&io___35);
	do_fio(&c__1, (char *)&kc, (ftnlen)sizeof(integer));
	for (i__ = 1; i__ <= 6; ++i__) {
	    do_fio(&c__1, (char *)&_BLNK__1.title[i__ + kc * 6 - 7], (ftnlen)
		    sizeof(real));
	}
	do_fio(&c__1, (char *)&_BLNK__1.cs[kc - 1], (ftnlen)sizeof(real));
	e_wsfe();
/*                                                                       INQU219 */
/*                                                                       INQU220 */
/*                                       CONSERVATIVE/NONCONSERVATIVE    INQU221 */
/*                                       TAGS ARE SET UP.                INQU222 */
/*                                       KCON IS KCONO PLUS D.O. CONSTI- INQU223 */
/*                                       UENTS.                          INQU224 */
/*                                                                       INQU225 */
	if (_BLNK__1.decay[kc - 1] <= 0.f) {
	    goto L1130;
	}
	++_BLNK__1.kcon;
	_BLNK__1.icon[kc - 1] = _BLNK__1.kcon;
	ic = _BLNK__1.icon[kc - 1];
	s_wsfe(&io___37);
	do_fio(&c__1, (char *)&_BLNK__1.csat[kc - 1], (ftnlen)sizeof(real));
	e_wsfe();
	s_wsfe(&io___38);
	do_fio(&c__1, (char *)&_BLNK__1.reaer[kc - 1], (ftnlen)sizeof(real));
	e_wsfe();
	_BLNK__1.reaer[kc - 1] = _BLNK__1.reaer[kc - 1] * _BLNK__1.deltq / 
		86400.f;
	s_wsfe(&io___39);
	do_fio(&c__1, (char *)&_BLNK__1.decay[kc - 1], (ftnlen)sizeof(real));
	e_wsfe();
	_BLNK__1.decay[kc - 1] = _BLNK__1.decay[kc - 1] * _BLNK__1.deltq / 
		86400.f;
	s_wsfe(&io___40);
	do_fio(&c__1, (char *)&ic, (ftnlen)sizeof(integer));
	e_wsfe();
	for (i__ = 1; i__ <= 5; ++i__) {
/* L1117: */
	    _BLNK__1.title[i__ + ic * 6 - 7] = _BLNK__1.title[i__ + kc * 6 - 
		    7];
	}
	_BLNK__1.title[ic * 6 - 1] = disoxy;
	_BLNK__1.cs[ic - 1] = _BLNK__1.csat[kc - 1];
	_BLNK__1.c2[ic - 1] = _BLNK__1.csat[kc - 1];
	i__1 = _BLNK__1.nj;
	for (j = 1; j <= i__1; ++j) {
	    _BLNK__1.c__[j + ic * 100 - 101] = _BLNK__1.csat[kc - 1];
	    if (_BLNK__1.nchan[j - 1] == 0) {
		_BLNK__1.c__[j + ic * 100 - 101] = 0.f;
	    }
/* L1120: */
	    _BLNK__1.madd[j + ic * 100 - 101] = _BLNK__1.csat[kc - 1];
	}
L1130:
/*                                                                       INQU251 */
/*                                       READ IN JUNCTION DATA           INQU252 */
/*                                                                       INQU253 */
	for (j = 1; j <= 100; ++j) {
	    s_rsfe(&io___41);
	    do_fio(&c__1, (char *)&jtt, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&ctt, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&cpp, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&cttox, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&cppox, (ftnlen)sizeof(real));
	    e_rsfe();
	    if (jtt > 100) {
		goto L1021;
	    }
	    _BLNK__1.c__[jtt + kc * 100 - 101] = ctt;
	    _BLNK__1.madd[jtt + kc * 100 - 101] = cpp;
	    if (_BLNK__1.icon[kc - 1] == 0) {
		goto L102;
	    }
	    _BLNK__1.c__[jtt + ic * 100 - 101] = cttox;
	    _BLNK__1.madd[jtt + ic * 100 - 101] = cppox;
L102:
	    ;
	}
L1021:
/*                                                                       INQU265 */
/*                                       PRINT WATER QUALITY ARRAYS      INQU266 */
/*                                                                       INQU267 */
	s_wsfe(&io___47);
	do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer));
	e_wsfe();
	i__1 = _BLNK__1.nj;
	for (i__ = 1; i__ <= i__1; i__ += 10) {
/* Computing MIN */
	    i__3 = i__ + 9;
	    l = min(i__3,_BLNK__1.nj);
/* L3060: */
	    s_wsfe(&io___48);
	    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	    i__3 = l;
	    for (j = i__; j <= i__3; ++j) {
		do_fio(&c__1, (char *)&_BLNK__1.c__[j + kc * 100 - 101], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
	s_wsfe(&io___49);
	do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer));
	e_wsfe();
	i__3 = _BLNK__1.nj;
	for (i__ = 1; i__ <= i__3; i__ += 10) {
/* Computing MIN */
	    i__1 = i__ + 9;
	    l = min(i__1,_BLNK__1.nj);
/* L3080: */
	    s_wsfe(&io___50);
	    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	    i__1 = l;
	    for (j = i__; j <= i__1; ++j) {
		do_fio(&c__1, (char *)&_BLNK__1.madd[j + kc * 100 - 101], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
	if (_BLNK__1.icon[kc - 1] == 0) {
	    goto L1040;
	}
	s_wsfe(&io___51);
	do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer));
	e_wsfe();
	i__1 = _BLNK__1.nj;
	for (i__ = 1; i__ <= i__1; i__ += 10) {
/* Computing MIN */
	    i__3 = i__ + 9;
	    l = min(i__3,_BLNK__1.nj);
/* L3110: */
	    s_wsfe(&io___52);
	    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	    i__3 = l;
	    for (j = i__; j <= i__3; ++j) {
		do_fio(&c__1, (char *)&_BLNK__1.c__[j + ic * 100 - 101], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
	s_wsfe(&io___53);
	do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer));
	e_wsfe();
	i__3 = _BLNK__1.nj;
	for (i__ = 1; i__ <= i__3; i__ += 10) {
/* Computing MIN */
	    i__1 = i__ + 9;
	    l = min(i__1,_BLNK__1.nj);
/* L3130: */
	    s_wsfe(&io___54);
	    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	    i__1 = l;
	    for (j = i__; j <= i__1; ++j) {
		do_fio(&c__1, (char *)&_BLNK__1.madd[j + ic * 100 - 101], (
			ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
L1040:
	_BLNK__1.c2[kc - 1] = _BLNK__1.c__[kc * 100 - 100];
/* L103: */
    }
/*                                                                       INQU297 */
/*                                       INITIALIZATION AND EVALUATION   INQU298 */
/*                                       OF CONSTANTS                    INQU299 */
/*                                                                       INQU300 */
    if (_BLNK__1.iswch[3] != 1) {
	goto L2290;
    }
/*                                                                       INQU302 */
/*                                       THIS FOUR CARD SEGMENT IS       INQU303 */
/*                                       FOR BOD-DO                      INQU304 */
/*                                                                       INQU305 */
    kstart = _BLNK__1.kcono + 1;
    i__2 = _BLNK__1.kcon;
    for (kc = kstart; kc <= i__2; ++kc) {
	i__1 = _BLNK__1.nj;
	for (j = 1; j <= i__1; ++j) {
/* L229: */
	    _BLNK__1.madd[j + kc * 100 - 101] *= _BLNK__1.qin[j - 1];
	}
    }
L2290:
/*                                                                       INQU311 */
/*                                       READ AND INITIALIZE STORMWATER  INQU312 */
/*                                       INPUT CONCENTRATIONS.           INQU313 */
/*                                                                       INQU314 */
/*                                       READ STORMWATER JUNCTION NUMBERSINQU315 */
    if (_BLNK__1.njsw == 0) {
	goto L4370;
    }
    io___56.ciunit = _BLNK__1.n5;
    s_rsfe(&io___56);
    i__1 = _BLNK__1.njsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.jsw[l - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    i__1 = _BLNK__1.kcono;
    for (k = 1; k <= i__1; ++k) {
/*                                                                       INQU320 */
/*                                       READ TIME AND LOADING RATE      INQU321 */
/*                                                                       INQU322 */
	io___57.ciunit = _BLNK__1.n5;
	s_rsfe(&io___57);
	do_fio(&c__1, (char *)&_BLNK__1.te[k - 1], (ftnlen)sizeof(real));
	i__2 = _BLNK__1.njsw;
	for (l = 1; l <= i__2; ++l) {
	    do_fio(&c__1, (char *)&_BLNK__1.ce[k + (l + 40) * 6 - 127], (
		    ftnlen)sizeof(real));
	}
	e_rsfe();
	_BLNK__1.tep[k - 1] = _BLNK__1.te[k - 1] / 3600.f;
/* L4300: */
    }
    time = 0.f;
    i__1 = _BLNK__1.kcono;
    for (k = 1; k <= i__1; ++k) {
	io___59.ciunit = _BLNK__1.n6;
	s_wsfe(&io___59);
	do_fio(&c__1, (char *)&k, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.tep[k - 1], (ftnlen)sizeof(real));
	e_wsfe();
	i__2 = _BLNK__1.njsw;
	for (l = 1; l <= i__2; ++l) {
	    io___60.ciunit = _BLNK__1.n6;
	    s_wsfe(&io___60);
	    do_fio(&c__1, (char *)&_BLNK__1.jsw[l - 1], (ftnlen)sizeof(
		    integer));
	    do_fio(&c__1, (char *)&_BLNK__1.ce[k + (l + 40) * 6 - 127], (
		    ftnlen)sizeof(real));
	    e_wsfe();
/* L4360: */
	}
    }
L4370:
    _BLNK__1.nstart = 1;
    _BLNK__1.kprt = 1;
/*                                                                       INQU339 */
/*                                       NQCTOT AND ISKIP ARE COUNTERS   INQU340 */
/*                                       FOR QUALITY CYCLE, JUNCTION     INQU341 */
/*                                       CONCENTRATION PRINTOUT.         INQU342 */
/*                                                                       INQU343 */
    _BLNK__1.nqctot = 1;
    _BLNK__1.iskip = 1;
    i__2 = _BLNK__1.nj;
    for (j = 1; j <= i__2; ++j) {
	_BLNK__1.volo[j - 1] = _BLNK__1.vol[j - 1];
	i__1 = _BLNK__1.kcono;
	for (kc = 1; kc <= i__1; ++kc) {
/* L2301: */
	    _BLNK__1.madd[j + kc * 100 - 101] *= .1857f;
	}
	i__1 = _BLNK__1.kcon;
	for (kc = 1; kc <= i__1; ++kc) {
	    _BLNK__1.cspin[j + kc * 100 - 101] = _BLNK__1.madd[j + kc * 100 - 
		    101];
	    _BLNK__1.sumc[j + kc * 100 - 101] = _BLNK__1.c__[j + kc * 100 - 
		    101] * .5f;
	    _BLNK__1.cmax[j + kc * 100 - 101] = 0.f;
/* L230: */
	    _BLNK__1.cmin[j + kc * 100 - 101] = _BLNK__1.c__[j + kc * 100 - 
		    101];
	}
    }
L39:
    return 0;
} /* inqual_ */

#undef disoxy


