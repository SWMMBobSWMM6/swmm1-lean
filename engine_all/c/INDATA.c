/* INDATA.f -- translated by f2c (version 20200916).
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
    real rain[100], intime[100];
    integer inrain, jbound[20], jjboun;
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    integer incnt, ioutct, jin[10], jout[10], nscrat[5];
} tapes_;

#define tapes_1 tapes_

/* Table of constant values */

static integer c__30 = 30;
static integer c__1 = 1;

/* Subroutine */ int indata_(void)
{
    /* Initialized data */

    static struct {
	char e_1[4];
	real e_2;
	} equiv_74 = { "****", 0.f };

#define asterk (*(real *)&equiv_74)

    static struct {
	char e_1[4];
	real e_2;
	} equiv_75 = { "    ", 0.f };

#define blank (*(real *)&equiv_75)


    /* Format strings */
    static char fmt_100[] = "(15a4)";
    static char fmt_102[] = "(\0021\00215a4,20x,\002WATER RESOURCES ENGINEER"
	    "S, INC.\002/\002 \00215a4,20x,\002WALNUT CREEK, CALIFORNIA\002"
	    "/\002 \00280x,\002RECEIVING WATER HYDRODYNAMICS\002//)";
    static char fmt_104[] = "(10i5)";
    static char fmt_106[] = "(i5,4f5.0,3i5,3f5.0,4i5)";
    static char fmt_110[] = "(8f10.0)";
    static char fmt_112[] = "(\0020DAYS SIMULATED\002,i4)";
    static char fmt_114[] = "(\0020WATER QUALITY CYCLES PER DAY\002,i4)";
    static char fmt_116[] = "(\0020INTEGRATION CYCLES PER WATER QUALITY CY"
	    "CLE\002,i4)";
    static char fmt_118[] = "(\0020LENGTH OF INTEGRATION STEP IS\002,f6.0"
	    ",\002 SECONDS\002)";
    static char fmt_120[] = "(\0020INITIAL TIME\002,f6.2,\002 HOURS\002)";
    static char fmt_122[] = "(\0020EVAPORATION RATE,\002f5.1,\002 INCHES PER"
	    " MONTH\002)";
    static char fmt_124[] = "(\0020WIND VELOCITY,\002f5.0,\002 MPH   WIND DI"
	    "RECTION,\002f5.0,\002 DEGREES FROM NORTH\002)";
    static char fmt_126[] = "(\0020ESTURIAL SYSTEM\002)";
    static char fmt_127[] = "(\0020STREAM/LAKE SYSTEM\002)";
    static char fmt_128[] = "(\0020WRITE CYCLE STARTS AT THE\002,i4,\002 TIM"
	    "E CYCLE\002//)";
    static char fmt_130[] = "(\0020RAIN IN INCHES PER HOUR, AND TIME IN MINU"
	    "TES, MEASURED FROM START OF STORM\002/)";
    static char fmt_131[] = "(15x,\002 IN./HR.\002,2x,\002 MINUTES\002,4x"
	    ",\002 IN./HR.\002,2x,\002 MINUTES\002,4x,\002 IN./HR.\002,2x,"
	    "\002 MINUTES\002,4x,\002 IN./HR.\002,2x,\002 MINUTES\002,4x,\002"
	    " IN./HR.\002,2x,\002 MINUTES\002/)";
    static char fmt_132[] = "(i4,\002 TO \002i3,10f11.3)";
    static char fmt_133[] = "(\0020NO PRECIPITATION INPUT\002)";
    static char fmt_134[] = "(8i10)";
    static char fmt_136[] = "(\0020PRINTED OUTPUT AT THE FOLLOWING\002,i3"
	    ",\002 JUNCTIONS\002,//(10x,16i6))";
    static char fmt_138[] = "(//15x,\002AND FOR THE FOLLOWING\002i3,\002 CHA"
	    "NNELS\002//(10x,8i10))";
    static char fmt_140[] = "(4i5)";
    static char fmt_142[] = "(8f10.0)";
    static char fmt_144[] = "(3f10.1)";
    static char fmt_166[] = "(i5,f5.0,-6pf10.0,0p2f5.0,2f10.0,20x,-3p2f5.0)";
    static char fmt_172[] = "(5i5,5f10.0)";
    static char fmt_170[] = "(\0021CHANNEL   LENGTH   WIDTH     AREA    MANN"
	    "ING   VELOCITY   HYD RADIUS           JUNCTIONS AT ENDS    MAX I"
	    "NT\002/\002  NUMBER     (FT)     (FT)    (SQ FT)   COEF.      (F"
	    "PS)       (FT)\002/)";
    static char fmt_168[] = "(\002 CHANNEL\002,i4,\002 JOINING\002,i4,\002 A"
	    "ND\002,i4,\002 DELETED DUE TO ZERO OR NEGATIVE WIDTH\002)";
    static char fmt_174[] = "(i5,f11.0,f8.0,-3pf10.0,0pf9.3,f10.2,f13.1,i19,"
	    "i6,f16.0,1x,a4)";
    static char fmt_182[] = "(\0021JUNCTION   INITIAL HEAD   SURFACE AREA   "
	    " INPUT    OUTPUT             CHANNELS ENTERING JUNCTION         "
	    "       COORDINATES\002/\002  NUMBER        (FT)       (10**6 SQ "
	    "FT)   (CFS)     (CFS)                                           "
	    "             X      Y\002/)";
    static char fmt_184[] = "(i7,f13.2,-6pf15.2,0p2f10.0,i10,7i6,-3pf10.1,f7"
	    ".1)";
    static char fmt_190[] = "(e20.6)";
    static char fmt_192[] = "(\0020\00215a4,15a4)";

    /* System generated locals */
    integer i__1, i__2;
    alist al__1;

    /* Builtin functions */
    integer f_rew(alist *), s_rsfe(cilist *), do_fio(integer *, char *, 
	    ftnlen), e_rsfe(void), s_wsfe(cilist *), e_wsfe(void);
    double sqrt(doublereal);
    integer s_wsue(cilist *), do_uio(integer *, char *, ftnlen), e_wsue(void);

    /* Local variables */
    static integer i__, j, k, l, m, n;
    static real x1, y1, cf;
    static integer ni, ko;
    static real dt, tf, qf1, qf2, rad, vel, xmk, head, coef;
    static integer idel;
    static real alen;
    static integer nint;
    static real qint, atot, surf;
    extern /* Subroutine */ int tidcf_(integer *, integer *, integer *, 
	    integer *);
    static integer idelt, iqint, maxit;
    static real width;
    extern /* Subroutine */ int trian_(integer *, integer *, integer *, 
	    integer *);
    static integer nchtid, iperid;

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 0, 0, fmt_100, 0 };
    static cilist io___4 = { 0, 0, 0, fmt_100, 0 };
    static cilist io___5 = { 0, 0, 0, fmt_102, 0 };
    static cilist io___6 = { 0, 0, 0, fmt_104, 0 };
    static cilist io___8 = { 0, 0, 0, fmt_106, 0 };
    static cilist io___15 = { 0, 0, 0, fmt_110, 0 };
    static cilist io___16 = { 0, 0, 0, fmt_112, 0 };
    static cilist io___17 = { 0, 0, 0, fmt_114, 0 };
    static cilist io___18 = { 0, 0, 0, fmt_116, 0 };
    static cilist io___19 = { 0, 6, 0, fmt_118, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_120, 0 };
    static cilist io___21 = { 0, 0, 0, fmt_122, 0 };
    static cilist io___22 = { 0, 0, 0, fmt_124, 0 };
    static cilist io___23 = { 0, 0, 0, fmt_126, 0 };
    static cilist io___24 = { 0, 0, 0, fmt_127, 0 };
    static cilist io___25 = { 0, 0, 0, fmt_128, 0 };
    static cilist io___26 = { 0, 0, 0, fmt_130, 0 };
    static cilist io___27 = { 0, 0, 0, fmt_131, 0 };
    static cilist io___29 = { 0, 0, 0, fmt_132, 0 };
    static cilist io___31 = { 0, 0, 0, fmt_133, 0 };
    static cilist io___32 = { 0, 0, 0, fmt_134, 0 };
    static cilist io___33 = { 0, 0, 0, fmt_136, 0 };
    static cilist io___34 = { 0, 0, 0, fmt_134, 0 };
    static cilist io___35 = { 0, 0, 0, fmt_138, 0 };
    static cilist io___36 = { 0, 0, 0, fmt_134, 0 };
    static cilist io___37 = { 0, 0, 0, fmt_140, 0 };
    static cilist io___42 = { 0, 0, 0, fmt_142, 0 };
    static cilist io___43 = { 0, 0, 0, fmt_142, 0 };
    static cilist io___44 = { 0, 0, 0, fmt_144, 0 };
    static cilist io___45 = { 0, 0, 0, fmt_166, 0 };
    static cilist io___54 = { 0, 0, 0, fmt_172, 0 };
    static cilist io___62 = { 0, 0, 0, fmt_170, 0 };
    static cilist io___64 = { 0, 0, 0, fmt_168, 0 };
    static cilist io___67 = { 0, 0, 0, fmt_174, 0 };
    static cilist io___68 = { 0, 0, 0, fmt_182, 0 };
    static cilist io___70 = { 0, 0, 0, fmt_184, 0 };
    static cilist io___71 = { 0, 6, 0, fmt_190, 0 };
    static cilist io___72 = { 0, 0, 0, fmt_192, 0 };
    static cilist io___73 = { 0, 0, 0, 0, 0 };


/*                                                                       INDA  2 */
/*                                                                       INDA  3 */
/*                                       INPUT DATA                      INDA  4 */
/*                                       HYDRODYNAMICS PROGRAM           INDA  5 */
/*                                       SPECIFICATION STATEMENTS        INDA  6 */
/*                                                                       INDA  7 */
/*                                                                       INDA  8 */
/*                                       CONTROL                         INDA  9 */
/*                                                                       INDA 10 */
/*                                                                       INDA 13 */
/*                                       GENERAL                         INDA 14 */
/*                                                                       INDA 15 */
/*                                                                       INDA 18 */
/*                                       JUNCTIONS                       INDA 19 */
/*                                                                       INDA 20 */
/*                                                                       INDA 25 */
/*                                       CHANNELS                        INDA 26 */
/*                                                                       INDA 27 */
/*                                                                       INDA 32 */
/*                                       PRINTOUT AND PLOTTING           INDA 33 */
/*                                                                       INDA 34 */
/*                                                                       INDA 39 */
/*                                       STAGE-TIME COEFFICIENTS         INDA 40 */
/*                                                                       INDA 41 */
/*                                                                       INDA 44 */
/*                                       STORMWATER                      INDA 45 */
/*                                                                       INDA 46 */
/*                                                                       INDA 49 */
/*                                       TAPES                           INDA 50 */
/*                                                                       INDA 52 */
/*                                       TYPE DESIGNATIONS               INDA 53 */
/*                                                                       INDA 54 */
/*                                                                       INDA 58 */
/*                                       OPTION SWITCH, ISWCH(I)         INDA 59 */
/*                                                                       INDA 60 */
/*                                       ISWCH(1)                        INDA 61 */
/*                                       IF 1, WILL CALL TIDAL           INDA 62 */
/*                                       COEFFICIENTS PROGRAM            INDA 63 */
/*                                       ISWCH(2)                        INDA 64 */
/*                                       IF 1, SUPPRESSES CHANNEL AND    INDA 65 */
/*                                       NODAL INFORMATION PRINT         INDA 66 */
/*                                                                       INDA 67 */
/*                                       STEP ONE                        INDA 68 */
/*                                       INITIALIZATION                  INDA 69 */
/*                                                                       INDA 70 */
    contr_1.n5 = 5;
    contr_1.n6 = 6;
/*                                       N20 ASSIGNED IN RECEIV          INDA 73 */
    al__1.aerr = 0;
    al__1.aunit = contr_1.n20;
    f_rew(&al__1);
/*                                                                       INDA 75 */
/*                                       STEP TWO                        INDA 76 */
/*                                       TITLES, GENERAL CONTROL DATA,   INDA 77 */
/*                                       AND JUNCTION AND CHANNEL INFOR- INDA 78 */
/*                                       MATION                          INDA 79 */
/*                                                                       INDA 80 */
/*                                                                       INDA 81 */
/*                                       READ TYPE A CARDS               INDA 82 */
/*                                       (FIRST TWO CARDS CONTAIN HEAD-  INDA 83 */
/*                                       INGS FOR HYDRODYNAMICS, SECOND  INDA 84 */
/*                                       TWO CARDS CONTAIN HEADINGS      INDA 85 */
/*                                       FOR IDENTIFICATION OF STORMWATERINDA 86 */
/*                                       INFORMATION)                    INDA 87 */
/*                                                                       INDA 88 */
    io___3.ciunit = contr_1.n5;
    s_rsfe(&io___3);
    do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
    e_rsfe();
    io___4.ciunit = contr_1.n5;
    s_rsfe(&io___4);
    do_fio(&c__30, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    e_rsfe();
    io___5.ciunit = contr_1.n6;
    s_wsfe(&io___5);
    do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       INDA 96 */
/*                                       READ TYPE B CARDS               INDA 97 */
/*                                       SWITCH INFORMATION              INDA 98 */
/*                                                                       INDA 99 */
    io___6.ciunit = contr_1.n5;
    s_rsfe(&io___6);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&contr_1.iswch[i__ - 1], (ftnlen)sizeof(integer)
		);
    }
    e_rsfe();
/*                                                                       INDA102 */
/*                                       READ TYPE C CARDS               INDA103 */
/*                                       CONTROL INFORMATION             INDA104 */
/*                                                                       INDA105 */
    io___8.ciunit = contr_1.n5;
    s_rsfe(&io___8);
    do_fio(&c__1, (char *)&contr_1.ntcyc, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.period, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qint, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&contr_1.delt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&contr_1.tzero, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.nhprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nqprt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nplt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.evap, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.wind, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.wdir, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&contr_1.nqswrt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.njsw, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.inrain, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.jgw, (ftnlen)sizeof(integer));
    e_rsfe();
    iperid = _BLNK__1.period + .1f;
    iqint = qint * 3600.f + .1f;
    idelt = contr_1.delt + .1f;
    contr_1.nqcyc = iperid * 3600 / iqint;
    contr_1.nhcyc = iqint / idelt;
    nint = iperid * 3600 / idelt;
    _BLNK__1.npdel = (nint + 50) / 100;
/*                                                                       INDA116 */
/*                                       READ TYPE D CARDS               INDA117 */
/*                                       PRECIPITATION IS READ AT THIS   INDA118 */
/*                                       POINT, RATE IS INCHES PER HOUR, INDA119 */
/*                                       TIME IS READ IN MINUTES FROM    INDA120 */
/*                                       START OF STORM                  INDA121 */
/*                                                                       INDA122 */
    for (n = 1; n <= 100; ++n) {
	_BLNK__1.rain[n - 1] = 0.f;
	_BLNK__1.intime[n - 1] = 0.f;
/* L210: */
    }
    if (_BLNK__1.inrain == 0) {
	goto L215;
    }
    io___15.ciunit = contr_1.n5;
    s_rsfe(&io___15);
    i__1 = _BLNK__1.inrain;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.rain[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.intime[i__ - 1], (ftnlen)sizeof(real))
		;
    }
    e_rsfe();
L215:
    contr_1.deltq = contr_1.delt * (real) contr_1.nhcyc;
    io___16.ciunit = contr_1.n6;
    s_wsfe(&io___16);
    do_fio(&c__1, (char *)&contr_1.ntcyc, (ftnlen)sizeof(integer));
    e_wsfe();
    io___17.ciunit = contr_1.n6;
    s_wsfe(&io___17);
    do_fio(&c__1, (char *)&contr_1.nqcyc, (ftnlen)sizeof(integer));
    e_wsfe();
    io___18.ciunit = contr_1.n6;
    s_wsfe(&io___18);
    do_fio(&c__1, (char *)&contr_1.nhcyc, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___19);
    do_fio(&c__1, (char *)&contr_1.delt, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___20);
    do_fio(&c__1, (char *)&contr_1.tzero, (ftnlen)sizeof(real));
    e_wsfe();
    io___21.ciunit = contr_1.n6;
    s_wsfe(&io___21);
    do_fio(&c__1, (char *)&_BLNK__1.evap, (ftnlen)sizeof(real));
    e_wsfe();
    io___22.ciunit = contr_1.n6;
    s_wsfe(&io___22);
    do_fio(&c__1, (char *)&_BLNK__1.wind, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.wdir, (ftnlen)sizeof(real));
    e_wsfe();
    if (contr_1.iswch[0] != 1) {
	goto L216;
    }
    io___23.ciunit = contr_1.n6;
    s_wsfe(&io___23);
    e_wsfe();
    goto L218;
L216:
    io___24.ciunit = contr_1.n6;
    s_wsfe(&io___24);
    e_wsfe();
L218:
    io___25.ciunit = contr_1.n6;
    s_wsfe(&io___25);
    do_fio(&c__1, (char *)&contr_1.nqswrt, (ftnlen)sizeof(integer));
    e_wsfe();
    if (_BLNK__1.inrain <= 0) {
	goto L225;
    }
    io___26.ciunit = contr_1.n6;
    s_wsfe(&io___26);
    e_wsfe();
    io___27.ciunit = contr_1.n6;
    s_wsfe(&io___27);
    e_wsfe();
    for (i__ = 1; i__ <= 100; i__ += 5) {
/* Computing MIN */
	i__1 = i__ + 4;
	l = min(i__1,100);
	io___29.ciunit = contr_1.n6;
	s_wsfe(&io___29);
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	i__1 = l;
	for (j = i__; j <= i__1; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.rain[j - 1], (ftnlen)sizeof(real))
		    ;
	    do_fio(&c__1, (char *)&_BLNK__1.intime[j - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
/* L220: */
    }
    for (i__ = 1; i__ <= 100; ++i__) {
/* L222: */
	_BLNK__1.intime[i__ - 1] *= 60.f;
    }
    goto L230;
L225:
    io___31.ciunit = contr_1.n6;
    s_wsfe(&io___31);
    e_wsfe();
L230:
/*                                                                       INDA171 */
/*                                       READ TYPE E CARDS               INDA172 */
/*                                       JUNCTION NUMBERS FOR DETAILED   INDA173 */
/*                                       PRINTOUT                        INDA174 */
/*                                                                       INDA175 */
    io___32.ciunit = contr_1.n5;
    s_rsfe(&io___32);
    i__1 = _BLNK__1.nhprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ - 1], (ftnlen)sizeof(integer)
		);
    }
    e_rsfe();
    io___33.ciunit = contr_1.n6;
    s_wsfe(&io___33);
    do_fio(&c__1, (char *)&_BLNK__1.nhprt, (ftnlen)sizeof(integer));
    i__1 = _BLNK__1.nhprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.jprt[i__ - 1], (ftnlen)sizeof(integer)
		);
    }
    e_wsfe();
/*                                                                       INDA181 */
/*                                       READ TYPE F CARDS               INDA182 */
/*                                       CHANNEL NUMBERS FOR DETAILED    INDA183 */
/*                                       PRINTOUT                        INDA184 */
/*                                                                       INDA185 */
    io___34.ciunit = contr_1.n5;
    s_rsfe(&io___34);
    i__1 = _BLNK__1.nqprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.cprt[i__ - 1], (ftnlen)sizeof(integer)
		);
    }
    e_rsfe();
    io___35.ciunit = contr_1.n6;
    s_wsfe(&io___35);
    do_fio(&c__1, (char *)&_BLNK__1.nqprt, (ftnlen)sizeof(integer));
    i__1 = _BLNK__1.nqprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.cprt[i__ - 1], (ftnlen)sizeof(integer)
		);
    }
    e_wsfe();
/*                                                                       INDA189 */
/*                                       READ TYPE G CARDS               INDA190 */
/*                                       READ THE JUNCTION NUMBERS IF    INDA191 */
/*                                       PLOTS ARE REQUESTED, OTHERWISE  INDA192 */
/*                                       SKIP THIS READ                  INDA193 */
/*                                                                       INDA194 */
    if (_BLNK__1.nplt != 0) {
	io___36.ciunit = contr_1.n5;
	s_rsfe(&io___36);
	i__1 = _BLNK__1.nplt;
	for (n = 1; n <= i__1; ++n) {
	    do_fio(&c__1, (char *)&_BLNK__1.jplt[n - 1], (ftnlen)sizeof(
		    integer));
	}
	e_rsfe();
    }
/*                                                                       INDA196 */
/*                                       TIDAL OPTION AT THIS POINT      INDA197 */
/*                                                                       INDA198 */
    if (contr_1.iswch[0] != 1) {
	goto L560;
    }
    io___37.ciunit = contr_1.n5;
    s_rsfe(&io___37);
    do_fio(&c__1, (char *)&ko, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ni, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&maxit, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nchtid, (ftnlen)sizeof(integer));
    e_rsfe();
    io___42.ciunit = contr_1.n5;
    s_rsfe(&io___42);
    i__1 = ni;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.tt[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.yy[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
    tidcf_(&ko, &ni, &maxit, &nchtid);
    goto L580;
L560:
    io___43.ciunit = contr_1.n5;
    s_rsfe(&io___43);
    do_fio(&c__1, (char *)&_BLNK__1.a1, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a2, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a3, (ftnlen)sizeof(real));
    e_rsfe();
    io___44.ciunit = contr_1.n6;
    s_wsfe(&io___44);
    do_fio(&c__1, (char *)&_BLNK__1.a1, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a2, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a3, (ftnlen)sizeof(real));
    e_wsfe();
L580:
    _BLNK__1.nj = 0;
/*                                                                       INDA211 */
/*                                       READ CARDS FOR                  INDA212 */
/*                                       NODAL INFORMATION               INDA213 */
/*                                                                       INDA214 */
    for (i__ = 1; i__ <= 100; ++i__) {
	io___45.ciunit = contr_1.n5;
	s_rsfe(&io___45);
	do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&head, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&surf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&qf1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&qf2, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&dt, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&cf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&x1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&y1, (ftnlen)sizeof(real));
	e_rsfe();
	if (j > 100) {
	    goto L640;
	}
	if (j > _BLNK__1.nj) {
	    _BLNK__1.nj = j;
	}
	_BLNK__1.h__[j - 1] = head;
	_BLNK__1.as[j - 1] = surf;
	_BLNK__1.qin[j - 1] = qf1;
	_BLNK__1.qinst[j - 1] = qf1;
	_BLNK__1.qou[j - 1] = qf2;
	_BLNK__1.x[j - 1] = x1;
	_BLNK__1.y[j - 1] = y1;
	_BLNK__1.dep[j - 1] = dt;
	_BLNK__1.cof[j - 1] = cf;
/* L620: */
    }
L640:
    _BLNK__1.nc = 0;
/*                                                                       INDA232 */
/*                                       READ CARDS FOR                  INDA233 */
/*                                       CHANNEL INFORMATION             INDA234 */
/*                                                                       INDA235 */
    for (i__ = 1; i__ <= 225; ++i__) {
	io___54.ciunit = contr_1.n5;
	s_rsfe(&io___54);
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	for (k = 1; k <= 4; ++k) {
	    do_fio(&c__1, (char *)&_BLNK__1.ntemp[k - 1], (ftnlen)sizeof(
		    integer));
	}
	do_fio(&c__1, (char *)&alen, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&width, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&rad, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&coef, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&vel, (ftnlen)sizeof(real));
	e_rsfe();
	if (n > 225) {
	    goto L670;
	}
	if (_BLNK__1.ntemp[2] != 0) {
	    goto L655;
	}
	++_BLNK__1.nc;
	n = _BLNK__1.nc;
	_BLNK__1.len[n - 1] = alen;
	_BLNK__1.b[n - 1] = width;
	_BLNK__1.a[n - 1] = rad * width;
	_BLNK__1.r__[n - 1] = rad;
	_BLNK__1.ak[n - 1] = coef;
	_BLNK__1.v[n - 1] = vel;
	_BLNK__1.njunc[n - 1] = min(_BLNK__1.ntemp[0],_BLNK__1.ntemp[1]);
	_BLNK__1.njunc[n + 224] = max(_BLNK__1.ntemp[0],_BLNK__1.ntemp[1]);
	k = _BLNK__1.njunc[n - 1];
	for (j = 1; j <= 8; ++j) {
	    if (_BLNK__1.ipoint[k + j * 100 - 101] == _BLNK__1.njunc[n + 224])
		     {
		goto L648;
	    }
	    if (_BLNK__1.ipoint[k + j * 100 - 101] == 0) {
		goto L646;
	    }
/* L643: */
	}
L646:
	_BLNK__1.ipoint[k + j * 100 - 101] = _BLNK__1.njunc[n + 224];
	_BLNK__1.nchan[k + j * 100 - 101] = _BLNK__1.nc;
	goto L660;
L648:
	--_BLNK__1.nc;
	m = _BLNK__1.nchan[k + j * 100 - 101];
	_BLNK__1.len[m - 1] = alen;
	_BLNK__1.b[m - 1] += width;
	_BLNK__1.r__[m - 1] = rad;
	_BLNK__1.a[m - 1] = _BLNK__1.r__[m - 1] * _BLNK__1.b[m - 1];
	_BLNK__1.ak[m - 1] = coef;
	_BLNK__1.v[m - 1] = vel;
	goto L660;
L655:
	trian_(_BLNK__1.ntemp, &_BLNK__1.ntemp[1], &_BLNK__1.ntemp[2], &
		_BLNK__1.ntemp[3]);
L660:
	;
    }
L670:
    if (contr_1.iswch[1] == 1) {
	goto L674;
    }
    io___62.ciunit = contr_1.n6;
    s_wsfe(&io___62);
    e_wsfe();
L674:
    i__1 = _BLNK__1.nc;
    for (n = 1; n <= i__1; ++n) {
	if (_BLNK__1.ak[n - 1] <= 0.f) {
	    _BLNK__1.ak[n - 1] = .018f;
	}
	if (_BLNK__1.b[n - 1] > 0.f) {
	    goto L683;
	}
	k = _BLNK__1.njunc[n - 1];
	_BLNK__1.njunc[n - 1] = 0;
	idel = 0;
	for (j = 1; j <= 8; ++j) {
	    if (_BLNK__1.ipoint[k + j * 100 - 101] == 0) {
		goto L682;
	    }
	    if (_BLNK__1.ipoint[k + j * 100 - 101] != _BLNK__1.njunc[n + 224])
		     {
		goto L681;
	    }
	    io___64.ciunit = contr_1.n6;
	    s_wsfe(&io___64);
	    do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&k, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&_BLNK__1.njunc[n + 224], (ftnlen)sizeof(
		    integer));
	    e_wsfe();
	    _BLNK__1.nchan[k + j * 100 - 101] = 0;
	    _BLNK__1.ipoint[k + j * 100 - 101] = 0;
	    _BLNK__1.njunc[n + 224] = 0;
	    goto L695;
L681:
L682:
	    ;
	}
L683:
	k = _BLNK__1.njunc[n + 224];
	for (j = 1; j <= 8; ++j) {
	    if (_BLNK__1.ipoint[k + j * 100 - 101] == _BLNK__1.njunc[n - 1]) {
		goto L687;
	    }
	    if (_BLNK__1.ipoint[k + j * 100 - 101] == 0) {
		goto L685;
	    }
/* L684: */
	}
L685:
	_BLNK__1.ipoint[k + j * 100 - 101] = _BLNK__1.njunc[n - 1];
	_BLNK__1.nchan[k + j * 100 - 101] = n;
L687:
	_BLNK__1.numch[n - 1] = _BLNK__1.njunc[n + 224] + _BLNK__1.njunc[n - 
		1] * 1000;
	i__2 = _BLNK__1.nqprt;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.cprt[j - 1] != _BLNK__1.numch[n - 1]) {
		goto L688;
	    }
	    _BLNK__1.cprt[j - 1] = n;
	    goto L690;
L688:
	    ;
	}
L690:
	tf = 1e3f;
	if (_BLNK__1.r__[n - 1] > -2.f) {
	    tf = _BLNK__1.len[n - 1] * .75f / sqrt((_BLNK__1.r__[n - 1] + 2.f)
		     * 32.2f);
	}
	xmk = blank;
	if (tf < contr_1.delt) {
	    xmk = asterk;
	}
	if (contr_1.iswch[1] == 1) {
	    goto L695;
	}
	io___67.ciunit = contr_1.n6;
	s_wsfe(&io___67);
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.len[n - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.b[n - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.a[n - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.ak[n - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.v[n - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.r__[n - 1], (ftnlen)sizeof(real));
	for (k = 1; k <= 2; ++k) {
	    do_fio(&c__1, (char *)&_BLNK__1.njunc[n + k * 225 - 226], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&tf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&xmk, (ftnlen)sizeof(real));
	e_wsfe();
L695:
	;
    }
    if (contr_1.iswch[1] == 1) {
	goto L698;
    }
    io___68.ciunit = contr_1.n6;
    s_wsfe(&io___68);
    e_wsfe();
    atot = 0.f;
    i__1 = _BLNK__1.nj;
    for (j = 1; j <= i__1; ++j) {
	atot += _BLNK__1.as[j - 1];
	io___70.ciunit = contr_1.n6;
	s_wsfe(&io___70);
	do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&head, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.as[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	for (k = 1; k <= 8; ++k) {
	    do_fio(&c__1, (char *)&_BLNK__1.nchan[j + k * 100 - 101], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&_BLNK__1.x[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.y[j - 1], (ftnlen)sizeof(real));
	e_wsfe();
/* L696: */
    }
    s_wsfe(&io___71);
    do_fio(&c__1, (char *)&atot, (ftnlen)sizeof(real));
    e_wsfe();
L698:
    io___72.ciunit = contr_1.n6;
    s_wsfe(&io___72);
    do_fio(&c__30, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       INDA341 */
/*                                       STORE SYSTEM DATA ON QUALITY    INDA342 */
/*                                       OUTPUT TAPE                     INDA343 */
/*                                                                       INDA344 */
    io___73.ciunit = contr_1.n20;
    s_wsue(&io___73);
    do_uio(&c__30, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    do_uio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.nj, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.nc, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&contr_1.nqcyc, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&contr_1.deltq, (ftnlen)sizeof(real));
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
    e_wsue();
    return 0;
} /* indata_ */

#undef blank
#undef asterk


