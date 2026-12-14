/* SWFLOW.f -- translated by f2c (version 20200916).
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
    real qt[40]	/* was [20][2] */;
    integer isw[20];
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    integer incnt, ioutct, jin[10], jout[10], nscrat[5];
} tapes_;

#define tapes_1 tapes_

Extern struct {
    real titel2[40];
} st2_;

#define st2_1 st2_

/* Table of constant values */

static integer c__40 = 40;
static integer c__1 = 1;
static doublereal c_b127 = 1.3333333;

/* Subroutine */ int swflow_(void)
{
    /* Initialized data */

    static struct {
	char e_1[8];
	real e_2;
	} equiv_89 = { "ENDQUANT", 0.f };

#define ender ((real *)&equiv_89)


    /* Format strings */
    static char fmt_7097[] = "(20a4)";
    static char fmt_7091[] = "(3i10,3f10.2)";
    static char fmt_7092[] = "(5i15)";
    static char fmt_7093[] = "(f10.1,6f15.2)";
    static char fmt_100[] = "(16i5)";
    static char fmt_104[] = "(8f10.0)";
    static char fmt_102[] = "(\0021HYDROGRAPH INPUTS TO SYSTEM\002//(6x,10i1"
	    "0))";
    static char fmt_106[] = "(\002 \002f7.2,10f10.1/(8x,10f10.1))";
    static char fmt_7094[] = "(f10.1,f10.1,i10)";
    static char fmt_108[] = "(\0020 V OVER 20 FPS, TIDAL CYCLE\002,i4,\002 Q"
	    "UAL CYCLE\002,i4,\002 HYDRO CYCLE\002,i4,\002 DEPTH\002,e10.4"
	    ",\002   V\002,e10.4,\002 CHANNEL\002,i5)";
    static char fmt_110[] = "(2a4)";
    static char fmt_112[] = "(\0020QUALITY PROGRAM HAS READ MORE THAN 30 CAR"
	    "DS AFTER COMPPLETION\002)";
    static char fmt_114[] = "(\0020COMPLETION OF RECEIVING QUANTITY\002)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4, i__5;
    real r__1, r__2, r__3;
    doublereal d__1, d__2;
    alist al__1, al__2;

    /* Builtin functions */
    integer f_rew(alist *), s_rsue(cilist *), do_uio(integer *, char *, 
	    ftnlen), e_rsue(void), s_wsfe(cilist *), do_fio(integer *, char *,
	     ftnlen), e_wsfe(void), s_rsfe(cilist *), e_rsfe(void);
    double sin(doublereal), cos(doublereal), atan2(doublereal, doublereal);
    integer s_wsue(cilist *), e_wsue(void);
    double pow_dd(doublereal *, doublereal *), sqrt(doublereal), r_sign(real *
	    , real *);
    integer f_end(alist *);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, j, k, l, m, n;
    static real t, w;
    static integer i1, i2;
    static real t2, v2;
    static integer n22;
    static real te;
    static integer nl, nh, jj, ii, nq, nx, nhh, ict;
    static real tep, teo, rnt, ttp, area, card, delh, prec, told, time, temp, 
	    dvol;
    static integer ndry, mjsw;
    static real hour, sumq, delt2, delv1, delv2, weir1, weir2, weir3, delhh, 
	    final, tarea;
    static integer krain;
    static real depth;
    static integer nqual;
    static real tdelt;
    static integer mcprt, itemp;
    static real slope;
    static integer ntint, mjprt, ntims, nptot;
    extern /* Subroutine */ int indata_(void);
    static integer ninrec, mcount;
    static real volume;
    static integer nsteps;
    extern /* Subroutine */ int prtout_(void), output_(integer *);

    /* Fortran I/O blocks */
    static cilist io___23 = { 0, 0, 0, 0, 0 };
    static cilist io___24 = { 0, 0, 0, fmt_7097, 0 };
    static cilist io___25 = { 0, 0, 0, 0, 0 };
    static cilist io___27 = { 0, 0, 0, fmt_7091, 0 };
    static cilist io___28 = { 0, 0, 0, 0, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_7092, 0 };
    static cilist io___31 = { 0, 0, 0, 0, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_7093, 0 };
    static cilist io___33 = { 0, 0, 0, 0, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_7093, 0 };
    static cilist io___39 = { 0, 0, 0, fmt_100, 0 };
    static cilist io___40 = { 0, 0, 0, fmt_104, 0 };
    static cilist io___41 = { 0, 0, 0, fmt_102, 0 };
    static cilist io___42 = { 0, 0, 0, fmt_106, 0 };
    static cilist io___52 = { 0, 0, 0, 0, 0 };
    static cilist io___57 = { 0, 0, 0, 0, 0 };
    static cilist io___58 = { 0, 6, 0, fmt_7094, 0 };
    static cilist io___60 = { 0, 0, 0, fmt_104, 0 };
    static cilist io___62 = { 0, 0, 0, fmt_106, 0 };
    static cilist io___79 = { 0, 6, 0, fmt_108, 0 };
    static cilist io___81 = { 0, 0, 0, 0, 0 };
    static cilist io___82 = { 0, 0, 0, 0, 0 };
    static cilist io___84 = { 0, 0, 0, fmt_110, 0 };
    static cilist io___87 = { 0, 0, 0, fmt_112, 0 };
    static cilist io___88 = { 0, 0, 0, fmt_114, 0 };


/*                                       HYDRODYNAMICS PROGRAM           SWFL  2 */
/*                                       TIDAL OPTION                    SWFL  3 */
/*                                                                       SWFL  4 */
/*                                       SPECIFICATION STATEMENTS        SWFL  5 */
/*                                                                       SWFL  6 */
/*                                                                       SWFL  7 */
/*                                       CONTROL                         SWFL  8 */
/*                                                                       SWFL  9 */
/*                                                                       SWFL 12 */
/*                                       GENERAL                         SWFL 13 */
/*                                                                       SWFL 14 */
/*                                                                       SWFL 17 */
/*                                       JUNCTIONS                       SWFL 18 */
/*                                                                       SWFL 19 */
/*                                                                       SWFL 24 */
/*                                       CHANNELS                        SWFL 25 */
/*                                                                       SWFL 26 */
/*                                                                       SWFL 31 */
/*                                       PRINTOUT AND PLOTTING           SWFL 32 */
/*                                                                       SWFL 33 */
/*                                                                       SWFL 37 */
/*                                       STAGE-TIME COEFFICIENTS         SWFL 38 */
/*                                                                       SWFL 39 */
/*                                                                       SWFL 42 */
/*                                       STORMWATER                      SWFL 43 */
/*                                                                       SWFL 44 */
/*                                                                       SWFL 47 */
/*                                       TAPES                           SWFL 48 */
/*                                                                       SWFL 49 */
/*                                                                       SWFL 52 */
/*                                       TYPE DESIGNATIONS               SWFL 56 */
/*                                                                       SWFL 57 */
/*                                                                       SWFL 60 */
/*                                       INITIALIZATION                  SWFL 61 */
/*                                                                       SWFL 62 */
    contr_1.n20 = tapes_1.nscrat[0];
    _BLNK__1.nexit = 0;
    for (i__ = 1; i__ <= 100; ++i__) {
	_BLNK__1.dep[i__ - 1] = 0.f;
	_BLNK__1.as[i__ - 1] = 0.f;
	_BLNK__1.qin[i__ - 1] = 0.f;
	_BLNK__1.qou[i__ - 1] = 0.f;
	for (j = 1; j <= 8; ++j) {
	    _BLNK__1.ipoint[i__ + j * 100 - 101] = 0;
	    _BLNK__1.nchan[i__ + j * 100 - 101] = 0;
/* L204: */
	}
/* L205: */
    }
    for (i__ = 1; i__ <= 225; ++i__) {
	_BLNK__1.fwind[i__ - 1] = 0.f;
	for (j = 1; j <= 2; ++j) {
	    _BLNK__1.njunc[i__ + j * 225 - 226] = 0;
/* L209: */
	}
/* L210: */
    }
/*                                                                       SWFL 81 */
/*                                       SUBROUTINE INDATA CALLED TO     SWFL 82 */
/*                                       READ INPUT DATA                 SWFL 83 */
/*                                                                       SWFL 84 */
    indata_();
/*                                                                       SWFL 86 */
/*                                       FURTHER INITIALIZATION          SWFL 87 */
/*                                                                       SWFL 88 */
    ++tapes_1.ioutct;
    contr_1.n21 = tapes_1.jin[tapes_1.incnt - 1];
    n22 = tapes_1.jout[tapes_1.ioutct - 1];
    al__1.aerr = 0;
    al__1.aunit = n22;
    f_rew(&al__1);
    ntint = 0;
    _BLNK__1.tt[0] = 0.f;
    _BLNK__1.tt[1] = 0.f;
    nsteps = 0;
    mjsw = 0;
    nqual = 0;
    tdelt = 0.f;
    weir1 = _BLNK__1.a1;
    weir2 = _BLNK__1.a2;
    weir3 = _BLNK__1.a3;
    if (_BLNK__1.nplt > 0) {
	output_(&ntint);
    }
    for (i__ = 1; i__ <= 10; ++i__) {
/* L220: */
	_BLNK__1.icol[i__ - 1] = i__;
    }
    for (i__ = 1; i__ <= 20; ++i__) {
	_BLNK__1.isw[i__ - 1] = 0;
	_BLNK__1.qt[i__ - 1] = 0.f;
	_BLNK__1.qt[i__ + 19] = 0.f;
	_BLNK__1.qe[i__ - 1] = 0.f;
/* L222: */
	_BLNK__1.qe[i__ + 19] = 0.f;
    }
    te = 0.f;
    tep = 0.f;
    delt2 = contr_1.delt / 2.f;
    contr_1.tzero *= 3600.f;
    w = 6.2832f / (_BLNK__1.period * 3600.f);
    _BLNK__1.evap /= 3.1104e7f;
    told = 0.f;
    krain = 1;
    prec = 0.f;
    t = contr_1.tzero;
/* L223: */
    i__1 = _BLNK__1.nhprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	mjprt = _BLNK__1.jprt[i__ - 1];
	_BLNK__1.prth[i__ * 30 - 30] = _BLNK__1.h__[mjprt - 1];
/* L224: */
    }
    i__1 = _BLNK__1.nqprt;
    for (i__ = 1; i__ <= i__1; ++i__) {
	mcprt = _BLNK__1.cprt[i__ - 1];
	_BLNK__1.prtq[i__ * 30 - 30] = _BLNK__1.q[mcprt - 1];
	_BLNK__1.prtv[i__ * 30 - 30] = _BLNK__1.v[mcprt - 1];
/* L225: */
    }
/*                                                                       SWFL119 */
/*                                       READING OF INITIAL HYDROGRAPH   SWFL120 */
/*                                       INFORMATION FROM INTERFACING    SWFL121 */
/*                                                                       SWFL122 */
    if (contr_1.n21 == 0) {
	goto L230;
    }
    al__1.aerr = 0;
    al__1.aunit = contr_1.n21;
    f_rew(&al__1);
    io___23.ciunit = contr_1.n21;
    s_rsue(&io___23);
    do_uio(&c__40, (char *)&st2_1.titel2[0], (ftnlen)sizeof(real));
    e_rsue();
    io___24.ciunit = contr_1.n6;
    s_wsfe(&io___24);
    do_fio(&c__40, (char *)&st2_1.titel2[0], (ftnlen)sizeof(real));
    e_wsfe();
    io___25.ciunit = contr_1.n21;
    s_rsue(&io___25);
    do_uio(&c__1, (char *)&nsteps, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&mjsw, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nqual, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tdelt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&contr_1.tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_rsue();
    io___27.ciunit = contr_1.n6;
    s_wsfe(&io___27);
    do_fio(&c__1, (char *)&nsteps, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&mjsw, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nqual, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tdelt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&contr_1.tzero, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_wsfe();
    io___28.ciunit = contr_1.n21;
    s_rsue(&io___28);
    i__1 = mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_uio(&c__1, (char *)&_BLNK__1.isw[l - 1], (ftnlen)sizeof(integer));
    }
    e_rsue();
    s_wsfe(&io___30);
    i__1 = mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.isw[l - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    io___31.ciunit = contr_1.n21;
    s_rsue(&io___31);
    do_uio(&c__1, (char *)&_BLNK__1.tt[0], (ftnlen)sizeof(real));
    i__1 = mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_uio(&c__1, (char *)&_BLNK__1.qt[l - 1], (ftnlen)sizeof(real));
    }
    e_rsue();
    s_wsfe(&io___32);
    do_fio(&c__1, (char *)&_BLNK__1.tt[0], (ftnlen)sizeof(real));
    i__1 = mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.qt[l - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___33.ciunit = contr_1.n21;
    s_rsue(&io___33);
    do_uio(&c__1, (char *)&_BLNK__1.tt[1], (ftnlen)sizeof(real));
    i__1 = mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_uio(&c__1, (char *)&_BLNK__1.qt[l + 19], (ftnlen)sizeof(real));
    }
    e_rsue();
    s_wsfe(&io___34);
    do_fio(&c__1, (char *)&_BLNK__1.tt[1], (ftnlen)sizeof(real));
    i__1 = mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.qt[l + 19], (ftnlen)sizeof(real));
    }
    e_wsfe();
    ninrec = 2;
    i1 = 1;
    i2 = 2;
    ttp = 0.f;
L230:
    if (_BLNK__1.njsw == 0) {
	goto L235;
    }
    io___39.ciunit = contr_1.n5;
    s_rsfe(&io___39);
    i__1 = _BLNK__1.njsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.jsw[l - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    io___40.ciunit = contr_1.n5;
    s_rsfe(&io___40);
    do_fio(&c__1, (char *)&te, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.njsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.qe[l + 19], (ftnlen)sizeof(real));
    }
    e_rsfe();
    io___41.ciunit = contr_1.n6;
    s_wsfe(&io___41);
    i__1 = _BLNK__1.njsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.jsw[l - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    tep = te / 3600.f;
    io___42.ciunit = contr_1.n6;
    s_wsfe(&io___42);
    do_fio(&c__1, (char *)&tep, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.njsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.qe[l + 19], (ftnlen)sizeof(real));
    }
    e_wsfe();
L235:
    time = contr_1.tzero;
/*                                                                       SWFL155 */
/*                                       INITIAL TIME-STAGE RELATIONSHIP SWFL156 */
/*                                       COMPUTED                        SWFL157 */
/*                                                                       SWFL158 */
    if (contr_1.iswch[0] != 1) {
	goto L236;
    }
    _BLNK__1.h__[_BLNK__1.jgw - 1] = _BLNK__1.a1 + _BLNK__1.a2 * sin(w * t) + 
	    _BLNK__1.a3 * sin(w * 2.f * t) + _BLNK__1.a4 * sin(w * 3.f * t) + 
	    _BLNK__1.a5 * cos(w * t) + _BLNK__1.a6 * cos(w * 2.f * t) + 
	    _BLNK__1.a7 * cos(w * 3.f * t);
L236:
/*                                                                       SWFL161 */
/*                                       CHANNEL CONSTANTS COMPUTED      SWFL162 */
/*                                                                       SWFL163 */
/* L260: */
    i__1 = _BLNK__1.nc;
    for (n = 1; n <= i__1; ++n) {
	if (_BLNK__1.njunc[n - 1] <= 0) {
	    goto L280;
	}
/* Computing 2nd power */
	r__1 = _BLNK__1.ak[n - 1];
	_BLNK__1.ak[n - 1] = r__1 * r__1 * 32.1739f / 2.208196f;
	nl = _BLNK__1.njunc[n - 1];
	nh = _BLNK__1.njunc[n + 224];
	_BLNK__1.r__[n - 1] += (_BLNK__1.h__[nl - 1] + _BLNK__1.h__[nh - 1]) /
		 2.f;
	_BLNK__1.a[n - 1] = _BLNK__1.b[n - 1] * _BLNK__1.r__[n - 1];
	if (_BLNK__1.wind <= 0.f) {
	    goto L270;
	}
/* Computing 2nd power */
	r__1 = _BLNK__1.wind;
	_BLNK__1.fwind[n - 1] = -(r__1 * r__1) * cos(_BLNK__1.wdir / 57.f - 
		atan2(_BLNK__1.x[nh - 1] - _BLNK__1.x[nl - 1], _BLNK__1.y[nh 
		- 1] - _BLNK__1.y[nl - 1])) * 8.64e-6f;
L270:
	_BLNK__1.at[n - 1] = _BLNK__1.a[n - 1];
	_BLNK__1.qave[n - 1] = 0.f;
L280:
	;
    }
/*                                                                       SWFL178 */
/*                                       NDDAL VOLUMES COMPUTED          SWFL179 */
/*                                                                       SWFL180 */
    i__1 = _BLNK__1.nj;
    for (j = 1; j <= i__1; ++j) {
	_BLNK__1.vol[j - 1] = 0.f;
	if (_BLNK__1.as[j - 1] == 0.f) {
	    goto L340;
	}
	area = 0.f;
	volume = 0.f;
	for (k = 1; k <= 8; ++k) {
	    n = _BLNK__1.nchan[j + k * 100 - 101];
	    if (n <= 0) {
		goto L300;
	    }
	    area += _BLNK__1.b[n - 1] * _BLNK__1.len[n - 1];
	    volume += _BLNK__1.b[n - 1] * _BLNK__1.len[n - 1] * _BLNK__1.r__[
		    n - 1];
L300:
	    ;
	}
/* L320: */
	depth = volume / area;
	_BLNK__1.vol[j - 1] = depth * _BLNK__1.as[j - 1];
L340:
	;
    }
/*                                                                       SWFL195 */
/*                                       START OF PROGRAM CORE, WITH     SWFL196 */
/*                                       HAJOR HYDRAULID COMPUTATIONS    SWFL197 */
/*                                                                       SWFL198 */
/*                                       START OF DAY DO LOOP, OUTER DO  SWFL199 */
/*                                       LOOP OF 3 NESTED DO LOOPS       SWFL200 */
/*                                                                       SWFL201 */
    i__1 = contr_1.ntcyc;
    for (contr_1.nt = 1; contr_1.nt <= i__1; ++contr_1.nt) {
	if (contr_1.nt < contr_1.nqswrt) {
	    goto L350;
	}
	al__1.aerr = 0;
	al__1.aunit = n22;
	f_rew(&al__1);
	i__2 = _BLNK__1.nplt;
	for (j = 1; j <= i__2; ++j) {
	    i__ = (i__3 = _BLNK__1.jplt[j - 1], abs(i__3));
/* L345: */
	    _BLNK__1.hplt[j - 1] = _BLNK__1.h__[i__ - 1];
	}
	hour = contr_1.tzero / 3600.f;
	io___52.ciunit = n22;
	s_wsue(&io___52);
	do_uio(&c__1, (char *)&hour, (ftnlen)sizeof(real));
	i__2 = _BLNK__1.nplt;
	for (j = 1; j <= i__2; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.hplt[j - 1], (ftnlen)sizeof(real))
		    ;
	}
	e_wsue();
	nptot = 1;
L350:
	_BLNK__1.ltime = 1;
/*                                                                       SWFL213 */
/*                                       START OF QUALITY DO LOOP        SWFL214 */
/*                                                                       SWFL215 */
	i__2 = contr_1.nqcyc;
	for (nq = 1; nq <= i__2; ++nq) {
/*                                                                       SWFL217 */
/*                                       INITIALIZATION OF ARRAYS USED   SWFL218 */
/*                                       FOR HYDRAULIC OUTPUT TO BE USED SWFL219 */
/*                                       BY THE SWQUAL SUBROUTINE        SWFL220 */
/*                                                                       SWFL221 */
	    if (contr_1.nt < contr_1.nqswrt) {
		goto L380;
	    }
	    i__3 = _BLNK__1.nc;
	    for (n = 1; n <= i__3; ++n) {
		_BLNK__1.vbar[n - 1] = 0.f;
/* L360: */
		_BLNK__1.qbar[n - 1] = 0.f;
	    }
	    i__3 = _BLNK__1.nj;
	    for (j = 1; j <= i__3; ++j) {
		_BLNK__1.hbar[j - 1] = 0.f;
		_BLNK__1.qinbar[j - 1] = 0.f;
		_BLNK__1.qoubar[j - 1] = 0.f;
/* L370: */
	    }
L380:
/*                                                                       SWFL232 */
/*                                       START OF HYDRAULIC DO LOOP,     SWFL233 */
/*                                       INNERMOST DO LOOP OF 3 NESTED   SWFL234 */
/*                                       DO LOOPS                        SWFL235 */
/*                                                                       SWFL236 */
	    i__3 = contr_1.nhcyc;
	    for (nhh = 1; nhh <= i__3; ++nhh) {
		if (contr_1.nt <= contr_1.nqswrt) {
		    goto L520;
		}
		time += contr_1.delt;
/*                                                                       SWFL240 */
/*                                       PRECIPITATION COMPUTATIONS FOR  SWFL241 */
/*                                       EACH TIME STEP                  SWFL242 */
/*                                                                       SWFL243 */
		prec = 0.f;
L390:
		if (krain - _BLNK__1.inrain >= 0) {
		    goto L410;
		} else {
		    goto L395;
		}
L395:
		if (time - _BLNK__1.intime[krain] >= 0.f) {
		    goto L400;
		} else {
		    goto L405;
		}
L400:
		prec += _BLNK__1.rain[krain - 1] * (_BLNK__1.intime[krain] - 
			told) / 43200.f;
		++krain;
		told = _BLNK__1.intime[krain - 1];
		goto L390;
L405:
		prec = (prec + _BLNK__1.rain[krain - 1] * (time - told) / 
			43200.f) / contr_1.delt;
		told = time;
L410:
		if (contr_1.n21 == 0) {
		    goto L445;
		}
		i__4 = mjsw;
		for (l = 1; l <= i__4; ++l) {
		    j = _BLNK__1.isw[l - 1];
/* L418: */
		    _BLNK__1.qin[j - 1] = _BLNK__1.qinst[j - 1] * 
			    contr_1.delt;
		}
L420:
		if (time - _BLNK__1.tt[i2 - 1] >= 0.f) {
		    goto L425;
		} else {
		    goto L435;
		}
L425:
		i__4 = mjsw;
		for (l = 1; l <= i__4; ++l) {
		    j = _BLNK__1.isw[l - 1];
/* L430: */
		    _BLNK__1.qin[j - 1] += _BLNK__1.qt[l + i1 * 20 - 21] * (
			    _BLNK__1.tt[i2 - 1] - ttp);
		}
		ttp = _BLNK__1.tt[i2 - 1];
		itemp = i2;
		i2 = i1;
		i1 = itemp;
		if (ninrec - nsteps >= 0) {
		    goto L432;
		} else {
		    goto L431;
		}
L431:
		io___57.ciunit = contr_1.n21;
		s_rsue(&io___57);
		do_uio(&c__1, (char *)&_BLNK__1.tt[i2 - 1], (ftnlen)sizeof(
			real));
		i__4 = mjsw;
		for (l = 1; l <= i__4; ++l) {
		    do_uio(&c__1, (char *)&_BLNK__1.qt[l + i2 * 20 - 21], (
			    ftnlen)sizeof(real));
		}
		e_rsue();
		++ninrec;
		s_wsfe(&io___58);
		do_fio(&c__1, (char *)&_BLNK__1.tt[i2 - 1], (ftnlen)sizeof(
			real));
		i__4 = mjsw;
		for (l = 1; l <= i__4; ++l) {
		    do_fio(&c__1, (char *)&_BLNK__1.qt[l + i2 * 20 - 21], (
			    ftnlen)sizeof(real));
		}
		do_fio(&c__1, (char *)&ninrec, (ftnlen)sizeof(integer));
		e_wsfe();
		goto L420;
L432:
		_BLNK__1.tt[i2 - 1] = 1e6f;
		i__4 = mjsw;
		for (l = 1; l <= i__4; ++l) {
/* L433: */
		    _BLNK__1.qt[l + i2 * 20 - 21] = 0.f;
		}
		goto L420;
L435:
		i__4 = mjsw;
		for (l = 1; l <= i__4; ++l) {
		    j = _BLNK__1.isw[l - 1];
/* L440: */
		    _BLNK__1.qin[j - 1] = (_BLNK__1.qin[j - 1] + _BLNK__1.qt[
			    l + i1 * 20 - 21] * (time - ttp)) / contr_1.delt;
		}
		ttp = time;
L445:
		if (_BLNK__1.njsw == 0) {
		    goto L520;
		}
/*                                                                       SWFL284 */
/*                                       READ HYDROGRAPH INPUT OR AVERAGESWFL285 */
/*                                       OR INTERPOLATE FOR TIME STE     SWFL286 */
/*                                                                       SWFL287 */
		if (time <= te) {
		    goto L480;
		}
		teo = te;
		i__4 = _BLNK__1.njsw;
		for (l = 1; l <= i__4; ++l) {
/* L460: */
		    _BLNK__1.qe[l - 1] = _BLNK__1.qe[l + 19];
		}
/*                                                                       SWFL292 */
/*                                       READ HYDROGRAPHS                SWFL293 */
/*                                                                       SWFL294 */
		io___60.ciunit = contr_1.n5;
		s_rsfe(&io___60);
		do_fio(&c__1, (char *)&te, (ftnlen)sizeof(real));
		i__4 = _BLNK__1.njsw;
		for (jj = 1; jj <= i__4; ++jj) {
		    do_fio(&c__1, (char *)&_BLNK__1.qe[jj + 19], (ftnlen)
			    sizeof(real));
		}
		e_rsfe();
/* L470: */
		tep = te / 3600.f;
		io___62.ciunit = contr_1.n6;
		s_wsfe(&io___62);
		do_fio(&c__1, (char *)&tep, (ftnlen)sizeof(real));
		i__4 = _BLNK__1.njsw;
		for (l = 1; l <= i__4; ++l) {
		    do_fio(&c__1, (char *)&_BLNK__1.qe[l + 19], (ftnlen)
			    sizeof(real));
		}
		e_wsfe();
/*                                                                       SWFL301 */
/*                                       INTERPOLATE HYDROGRAPH          SWFL302 */
/*                                                                       SWFL303 */
L480:
		i__4 = _BLNK__1.njsw;
		for (l = 1; l <= i__4; ++l) {
		    j = _BLNK__1.jsw[l - 1];
		    slope = (_BLNK__1.qe[l + 19] - _BLNK__1.qe[l - 1]) / (te 
			    - teo);
/* L500: */
		    _BLNK__1.qin[j - 1] = _BLNK__1.qinst[j - 1] + _BLNK__1.qe[
			    l - 1] + slope * (time - teo);
		}
L520:
/*                                                                       SWFL309 */
/*                                       INITIALIZATION                  SWFL310 */
/*                                                                       SWFL311 */
		t2 = t + delt2;
		t += contr_1.delt;
		i__4 = _BLNK__1.nc;
		for (n = 1; n <= i__4; ++n) {
		    _BLNK__1.nclos[n - 1] = 0;
		    for (m = 1; m <= 2; ++m) {
/* L525: */
			_BLNK__1.njunc[n + m * 225 - 226] = (i__5 = 
				_BLNK__1.njunc[n + m * 225 - 226], abs(i__5));
		    }
		}
		i__5 = _BLNK__1.nj;
		for (j = 1; j <= i__5; ++j) {
		    _BLNK__1.as[j - 1] = (r__1 = _BLNK__1.as[j - 1], dabs(
			    r__1));
		    for (k = 1; k <= 8; ++k) {
/* L530: */
			_BLNK__1.nchan[j + k * 100 - 101] = (i__4 = 
				_BLNK__1.nchan[j + k * 100 - 101], abs(i__4));
		    }
		}
		ntims = 0;
/*                                                                       SWFL323 */
/*                                       COMPUTATIONS OF VELOCITIES AT   SWFL324 */
/*                                       HALF TIME STEP, AND FLOWS AT    SWFL325 */
/*                                       QUARTER TIME STEP               SWFL326 */
/*                                                                       SWFL327 */
L540:
		ndry = 0;
		++ntims;
		i__4 = _BLNK__1.nc;
		for (n = 1; n <= i__4; ++n) {
		    if (_BLNK__1.njunc[n - 1] <= 0) {
			goto L580;
		    }
/*                                                                       SWFL333 */
/*                                       DRY CHANNEL CHECK (UNDER 0.1 FT)SWFL334 */
/*                                                                       SWFL335 */
		    if (_BLNK__1.r__[n - 1] > .1f) {
			goto L560;
		    }
		    _BLNK__1.vt[n - 1] = 0.f;
		    _BLNK__1.q[n - 1] = 0.f;
		    goto L580;
L560:
		    nl = _BLNK__1.njunc[n - 1];
		    nh = _BLNK__1.njunc[n + 224];
/* Computing 2nd power */
		    r__1 = _BLNK__1.v[n - 1];
		    delv2 = _BLNK__1.v[n - 1] * (1.f - _BLNK__1.at[n - 1] / 
			    _BLNK__1.a[n - 1]) + delt2 * (r__1 * r__1 * 
			    _BLNK__1.b[n - 1] / _BLNK__1.a[n - 1] - 32.1739f) 
			    * (_BLNK__1.h__[nh - 1] - _BLNK__1.h__[nl - 1]) / 
			    _BLNK__1.len[n - 1] + _BLNK__1.fwind[n - 1] / 
			    _BLNK__1.r__[n - 1] * delt2;
		    v2 = _BLNK__1.v[n - 1] + delv2;
		    d__1 = (doublereal) _BLNK__1.r__[n - 1];
		    temp = delt2 * _BLNK__1.ak[n - 1] / pow_dd(&d__1, &c_b127)
			    ;
/* Computing 2nd power */
		    r__2 = 1.f / temp + (r__1 = v2 * 2.f, dabs(r__1));
/* Computing 2nd power */
		    r__3 = v2;
		    delv1 = (1.f / temp + dabs(v2) * 2.f - sqrt(r__2 * r__2 - 
			    r__3 * r__3 * 4.f)) * .5f;
		    delv1 = -r_sign(&delv1, &v2);
		    _BLNK__1.vt[n - 1] = _BLNK__1.v[n - 1] + delv1 + delv2;
		    _BLNK__1.q[n - 1] = _BLNK__1.vt[n - 1] * _BLNK__1.a[n - 1]
			    ;
L580:
		    ;
		}
/*                                                                       SWFL354 */
/*                                       COMPUTATION OF NODAL STAGE AT   SWFL355 */
/*                                       HALF TIME STEP                  SWFL356 */
/*                                                                       SWFL357 */
		i__4 = _BLNK__1.nj;
		for (j = 1; j <= i__4; ++j) {
		    sumq = 0.f;
		    for (k = 1; k <= 8; ++k) {
			if (_BLNK__1.nchan[j + k * 100 - 101] <= 0) {
			    goto L620;
			}
			n = _BLNK__1.nchan[j + k * 100 - 101];
			if (j != _BLNK__1.njunc[n - 1]) {
			    goto L600;
			}
			sumq += _BLNK__1.q[n - 1];
			goto L620;
L600:
			sumq -= _BLNK__1.q[n - 1];
L620:
			;
		    }
/* L640: */
		    if (_BLNK__1.as[j - 1] <= 0.f) {
			goto L660;
		    }
		    sumq = _BLNK__1.qou[j - 1] - _BLNK__1.qin[j - 1] + (
			    _BLNK__1.evap - prec) * _BLNK__1.as[j - 1] + sumq;
		    if (j == _BLNK__1.jgw && contr_1.iswch[0] != 1) {
			goto L650;
		    }
		    _BLNK__1.ht[j - 1] = _BLNK__1.h__[j - 1] - delt2 * sumq / 
			    _BLNK__1.as[j - 1];
		    if (_BLNK__1.ht[j - 1] + _BLNK__1.dep[j - 1] > 0.f) {
			goto L660;
		    }
		    _BLNK__1.ht[j - 1] = -_BLNK__1.dep[j - 1];
		    _BLNK__1.vol[j - 1] = 0.f;
		    _BLNK__1.as[j - 1] = -_BLNK__1.as[j - 1];
		    for (k = 1; k <= 8; ++k) {
			nx = _BLNK__1.nchan[j + k * 100 - 101];
			if (nx <= 0) {
			    goto L645;
			}
			_BLNK__1.nclos[nx - 1] = 1;
L645:
			;
		    }
		    ++ndry;
		    goto L660;
L650:
		    delhh = 0.f;
		    for (ict = 1; ict <= 3; ++ict) {
			d__1 = (doublereal) (_BLNK__1.h__[_BLNK__1.jgw - 1] - 
				weir2 + delhh / 2.f);
			d__2 = (doublereal) weir3;
			delhh = delt2 / _BLNK__1.as[j - 1] * (-sumq - weir1 * 
				pow_dd(&d__1, &d__2));
/* L655: */
		    }
		    _BLNK__1.ht[j - 1] = _BLNK__1.h__[j - 1] + delhh;
L660:
		    ;
		}
		if (ndry == 0) {
		    goto L675;
		}
		if (ntims > 2) {
		    goto L675;
		}
		i__4 = _BLNK__1.nc;
		for (n = 1; n <= i__4; ++n) {
		    if (_BLNK__1.njunc[n - 1] <= 0) {
			goto L670;
		    }
		    if (_BLNK__1.nclos[n - 1] != 1) {
			goto L670;
		    }
		    _BLNK__1.q[n - 1] = 0.f;
		    _BLNK__1.v[n - 1] = 0.f;
		    for (i__ = 1; i__ <= 2; ++i__) {
			ii = _BLNK__1.njunc[n + i__ * 225 - 226];
			for (j = 1; j <= 8; ++j) {
			    if (_BLNK__1.nchan[ii + j * 100 - 101] == n) {
				goto L666;
			    }
/* L664: */
			}
			goto L668;
L666:
			_BLNK__1.nchan[ii + j * 100 - 101] = -n;
L668:
			_BLNK__1.njunc[n + i__ * 225 - 226] = -ii;
		    }
L670:
		    ;
		}
		goto L540;
L675:
/*                                                                       SWFL401 */
/*                                       BOUNDARY STAGE CONDITION AT     SWFL402 */
/*                                       HALF TIME STEP                  SWFL403 */
/*                                                                       SWFL404 */
		if (contr_1.iswch[0] != 1) {
		    goto L676;
		}
		_BLNK__1.ht[_BLNK__1.jgw - 1] = _BLNK__1.a1 + _BLNK__1.a2 * 
			sin(w * t2) + _BLNK__1.a3 * sin(w * 2.f * t2) + 
			_BLNK__1.a4 * sin(w * 3.f * t2) + _BLNK__1.a5 * cos(w 
			* t2) + _BLNK__1.a6 * cos(w * 2.f * t2) + _BLNK__1.a7 
			* cos(w * 3.f * t2);
L676:
/*                                                                       SWFL407 */
/*                                       COMPUTATION OF CHANNEL CROSS-   SWFL408 */
/*                                       SECTIONAL AREAS AT HALF TIME    SWFL409 */
/*                                       STEP, FLOWS AT HALF TIME STEP,  SWFL410 */
/*                                       AND VELOCITIES AT FULL TIME STEPSWFL411 */
/*                                                                       SWFL412 */
		i__4 = _BLNK__1.nc;
		for (n = 1; n <= i__4; ++n) {
		    if (_BLNK__1.njunc[n - 1] <= 0) {
			goto L740;
		    }
		    nl = _BLNK__1.njunc[n - 1];
		    nh = _BLNK__1.njunc[n + 224];
		    delh = (_BLNK__1.ht[nh - 1] - _BLNK__1.h__[nh - 1] + 
			    _BLNK__1.ht[nl - 1] - _BLNK__1.h__[nl - 1]) * .5f;
		    rnt = _BLNK__1.r__[n - 1] + delh;
		    _BLNK__1.at[n - 1] = _BLNK__1.a[n - 1] + _BLNK__1.b[n - 1]
			     * delh;
/*                                                                       SWFL420 */
/*                                       DRY CHANNEL CHECK (UNDER 0.1 FT)SWFL421 */
/*                                                                       SWFL422 */
		    if (rnt > .1f) {
			goto L680;
		    }
		    _BLNK__1.v[n - 1] = 0.f;
		    _BLNK__1.q[n - 1] = 0.f;
		    goto L700;
L680:
/* Computing 2nd power */
		    r__1 = _BLNK__1.vt[n - 1];
		    delv2 = _BLNK__1.vt[n - 1] * 2.f * (1.f - _BLNK__1.a[n - 
			    1] / _BLNK__1.at[n - 1]) + contr_1.delt * (r__1 * 
			    r__1 * _BLNK__1.b[n - 1] / _BLNK__1.at[n - 1] - 
			    32.1739f) * (_BLNK__1.ht[nh - 1] - _BLNK__1.ht[nl 
			    - 1]) / _BLNK__1.len[n - 1] + _BLNK__1.fwind[n - 
			    1] / rnt * contr_1.delt;
		    v2 = _BLNK__1.v[n - 1] + delv2;
		    d__1 = (doublereal) rnt;
		    temp = contr_1.delt * _BLNK__1.ak[n - 1] / pow_dd(&d__1, &
			    c_b127);
/* Computing 2nd power */
		    r__1 = 1.f / temp + dabs(v2) * 2.f;
/* Computing 2nd power */
		    r__2 = v2;
		    delv1 = (1.f / temp + dabs(v2) * 2.f - sqrt(r__1 * r__1 - 
			    r__2 * r__2 * 4.f)) * .5f;
		    delv1 = -r_sign(&delv1, &v2);
		    _BLNK__1.v[n - 1] = _BLNK__1.v[n - 1] + delv1 + delv2;
		    _BLNK__1.q[n - 1] = (_BLNK__1.q[n - 1] + _BLNK__1.v[n - 1]
			     * _BLNK__1.at[n - 1]) * .5f;
L700:
/*                                                                       SWFL439 */
/*                                       CHANNEL FLOWS SUMMED            SWFL440 */
/*                                                                       SWFL441 */
		    if (contr_1.nt < contr_1.nqswrt) {
			goto L720;
		    }
		    _BLNK__1.qbar[n - 1] += _BLNK__1.q[n - 1];
		    _BLNK__1.vbar[n - 1] += _BLNK__1.v[n - 1];
L720:
/*                                                                       SWFL446 */
/*                                       EXCESSIVE VELOCITY CHECK        SWFL447 */
/*                                                                       SWFL448 */
		    if ((r__1 = _BLNK__1.v[n - 1], dabs(r__1)) <= 20.f) {
			goto L740;
		    }
		    s_wsfe(&io___79);
		    do_fio(&c__1, (char *)&contr_1.nt, (ftnlen)sizeof(integer)
			    );
		    do_fio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
		    do_fio(&c__1, (char *)&nhh, (ftnlen)sizeof(integer));
		    do_fio(&c__1, (char *)&_BLNK__1.r__[n - 1], (ftnlen)
			    sizeof(real));
		    do_fio(&c__1, (char *)&_BLNK__1.v[n - 1], (ftnlen)sizeof(
			    real));
		    do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
		    e_wsfe();
		    _BLNK__1.nexit = 1;
L740:
		    ;
		}
		if (_BLNK__1.nexit == 1) {
		    goto L1260;
		}
/*                                                                       SWFL456 */
/*                                       COMPUTATION OF NDDAL STAGE AND  SWFL457 */
/*                                       VOLUME AT FULL TIME STEP        SWFL458 */
/*                                                                       SWFL459 */
/* L760: */
		i__4 = _BLNK__1.nj;
		for (j = 1; j <= i__4; ++j) {
		    sumq = 0.f;
		    _BLNK__1.hn[j - 1] = -_BLNK__1.dep[j - 1];
		    if (_BLNK__1.as[j - 1] <= 0.f) {
			goto L900;
		    }
		    for (k = 1; k <= 8; ++k) {
			if (_BLNK__1.nchan[j + k * 100 - 101] <= 0) {
			    goto L800;
			}
			n = _BLNK__1.nchan[j + k * 100 - 101];
			if (j != _BLNK__1.njunc[n - 1]) {
			    goto L780;
			}
			sumq += _BLNK__1.q[n - 1];
			goto L800;
L780:
			sumq -= _BLNK__1.q[n - 1];
L800:
			;
		    }
		    if (j != _BLNK__1.jgw) {
			goto L820;
		    }
		    if (contr_1.iswch[0] != 1) {
			goto L802;
		    }
		    _BLNK__1.hn[_BLNK__1.jgw - 1] = _BLNK__1.a1 + _BLNK__1.a2 
			    * sin(w * t) + _BLNK__1.a3 * sin(w * 2.f * t) + 
			    _BLNK__1.a4 * sin(w * 3.f * t) + _BLNK__1.a5 * 
			    cos(w * t) + _BLNK__1.a6 * cos(w * 2.f * t) + 
			    _BLNK__1.a7 * cos(w * 3.f * t);
		    goto L814;
L802:
		    delhh *= 2.f;
		    for (ict = 1; ict <= 3; ++ict) {
			d__1 = (doublereal) (_BLNK__1.h__[_BLNK__1.jgw - 1] - 
				weir2 + delhh / 2.f);
			d__2 = (doublereal) weir3;
			delhh = contr_1.delt / _BLNK__1.as[j - 1] * (-sumq - 
				weir1 * pow_dd(&d__1, &d__2));
/* L808: */
		    }
		    _BLNK__1.hn[j - 1] = _BLNK__1.h__[j - 1] + delhh;
L814:
		    dvol = (_BLNK__1.hn[_BLNK__1.jgw - 1] - _BLNK__1.h__[
			    _BLNK__1.jgw - 1]) * _BLNK__1.as[_BLNK__1.jgw - 1]
			    ;
		    _BLNK__1.qou[_BLNK__1.jgw - 1] = 0.f;
		    _BLNK__1.qin[_BLNK__1.jgw - 1] = dvol / contr_1.delt + 
			    sumq;
		    if (_BLNK__1.qin[_BLNK__1.jgw - 1] > 0.f) {
			goto L815;
		    }
		    _BLNK__1.qou[_BLNK__1.jgw - 1] = -_BLNK__1.qin[
			    _BLNK__1.jgw - 1];
		    _BLNK__1.qin[_BLNK__1.jgw - 1] = 0.f;
L815:
		    _BLNK__1.vol[_BLNK__1.jgw - 1] += dvol;
		    goto L825;
/*                                                                       SWFL483 */
/*                                       COMPUTATION OF 'ORDINARY' NODES SWFL484 */
/*                                       VOLUME AND STAGE                SWFL485 */
/*                                                                       SWFL486 */
L820:
		    sumq = _BLNK__1.qou[j - 1] - _BLNK__1.qin[j - 1] + (
			    _BLNK__1.evap - prec) * _BLNK__1.as[j - 1] + sumq;
		    _BLNK__1.hn[j - 1] = _BLNK__1.h__[j - 1] - contr_1.delt * 
			    sumq / _BLNK__1.as[j - 1];
		    _BLNK__1.vol[j - 1] -= contr_1.delt * sumq;
/*                                                                       SWFL490 */
L825:
L900:
		    ;
		}
/*                                                                       SWFL493 */
/*                                       NODAL VOLUMES AND FLOWS SUMMED  SWFL494 */
/*                                                                       SWFL495 */
		if (contr_1.nt < contr_1.nqswrt) {
		    goto L940;
		}
		i__4 = _BLNK__1.nj;
		for (j = 1; j <= i__4; ++j) {
		    _BLNK__1.hbar[j - 1] += _BLNK__1.hn[j - 1];
		    _BLNK__1.qinbar[j - 1] += _BLNK__1.qin[j - 1];
		    _BLNK__1.qoubar[j - 1] += _BLNK__1.qou[j - 1];
/* L920: */
		}
L940:
/*                                                                       SWFL503 */
/*                                       FULL TIME STEP COMPUTATION OF   SWFL504 */
/*                                       HYDRAULIC RADIUS AND CHANNEL    SWFL505 */
/*                                       CROSS-SECTIONAL AREAS           SWFL506 */
/*                                                                       SWFL507 */
/* L960: */
		i__4 = _BLNK__1.nc;
		for (n = 1; n <= i__4; ++n) {
		    if (_BLNK__1.njunc[n - 1] == 0) {
			goto L980;
		    }
		    nl = (i__5 = _BLNK__1.njunc[n - 1], abs(i__5));
		    nh = (i__5 = _BLNK__1.njunc[n + 224], abs(i__5));
		    delh = (_BLNK__1.hn[nh - 1] - _BLNK__1.h__[nh - 1] + 
			    _BLNK__1.hn[nl - 1] - _BLNK__1.h__[nl - 1]) * .5f;
		    _BLNK__1.r__[n - 1] += delh;
		    _BLNK__1.a[n - 1] += _BLNK__1.b[n - 1] * delh;
L980:
		    ;
		}
/*                                                                       SWFL516 */
/*                                       NDDAL STAGE ARRAYS SHIFTED      SWFL517 */
/*                                                                       SWFL518 */
/* L1000: */
		i__4 = _BLNK__1.nj;
		for (j = 1; j <= i__4; ++j) {
/* L1020: */
		    _BLNK__1.h__[j - 1] = _BLNK__1.hn[j - 1];
		}
		if (contr_1.nt < contr_1.nqswrt) {
		    goto L1040;
		}
		if (nptot != _BLNK__1.npdel) {
		    goto L1030;
		}
		i__4 = _BLNK__1.nplt;
		for (j = 1; j <= i__4; ++j) {
		    i__ = (i__5 = _BLNK__1.jplt[j - 1], abs(i__5));
/* L1025: */
		    _BLNK__1.hplt[j - 1] = _BLNK__1.h__[i__ - 1];
		}
		hour += contr_1.delt / 3600.f * _BLNK__1.npdel;
		io___81.ciunit = n22;
		s_wsue(&io___81);
		do_uio(&c__1, (char *)&hour, (ftnlen)sizeof(real));
		i__4 = _BLNK__1.nplt;
		for (j = 1; j <= i__4; ++j) {
		    do_uio(&c__1, (char *)&_BLNK__1.hplt[j - 1], (ftnlen)
			    sizeof(real));
		}
		e_wsue();
		nptot = 0;
L1030:
		++nptot;
/*                                                                       SWFL530 */
/*                                       END OF HYDRAULIC OR INNER DO    SWFL531 */
/*                                       LOOP                            SWFL532 */
/*                                                                       SWFL533 */
L1040:
		;
	    }
/*                                                                       SWFL535 */
/*                                       AVERAGING OF FLOWS AND          SWFL536 */
/*                                       VELOCITIES                      SWFL537 */
/*                                                                       SWFL538 */
	    if (contr_1.nt < contr_1.nqswrt) {
		goto L1100;
	    }
	    i__3 = _BLNK__1.nc;
	    for (n = 1; n <= i__3; ++n) {
		if (_BLNK__1.njunc[n - 1] <= 0) {
		    goto L1060;
		}
		_BLNK__1.qbar[n - 1] /= (real) contr_1.nhcyc;
		_BLNK__1.vbar[n - 1] /= (real) contr_1.nhcyc;
		_BLNK__1.qave[n - 1] += _BLNK__1.qbar[n - 1] / (real) 
			contr_1.nqcyc;
L1060:
		;
	    }
	    i__3 = _BLNK__1.nj;
	    for (j = 1; j <= i__3; ++j) {
		_BLNK__1.qinbar[j - 1] /= (real) contr_1.nhcyc;
		_BLNK__1.qoubar[j - 1] /= (real) contr_1.nhcyc;
		_BLNK__1.hbar[j - 1] /= (real) contr_1.nhcyc;
		if (_BLNK__1.qinbar[j - 1] == 0.f) {
		    goto L1080;
		}
		if (_BLNK__1.qoubar[j - 1] == 0.f) {
		    goto L1080;
		}
		_BLNK__1.qinbar[j - 1] -= _BLNK__1.qoubar[j - 1];
		_BLNK__1.qoubar[j - 1] = 0.f;
		if (_BLNK__1.qinbar[j - 1] > 0.f) {
		    goto L1080;
		}
		_BLNK__1.qoubar[j - 1] = -_BLNK__1.qinbar[j - 1];
		_BLNK__1.qinbar[j - 1] = 0.f;
L1080:
		;
	    }
/*                                                                       SWFL558 */
/*                                       WRITE HYDRAULIC INFORMATION FOR SWFL559 */
/*                                       USE IN QUALITY PROGRAM          SWFL560 */
/*                                                                       SWFL561 */
	    io___82.ciunit = contr_1.n20;
	    s_wsue(&io___82);
	    do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	    i__3 = _BLNK__1.nc;
	    for (n = 1; n <= i__3; ++n) {
		do_uio(&c__1, (char *)&_BLNK__1.qbar[n - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.vbar[n - 1], (ftnlen)sizeof(
			real));
	    }
	    i__4 = _BLNK__1.nj;
	    for (j = 1; j <= i__4; ++j) {
		do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.qinbar[j - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.qoubar[j - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsue();
/*                                                                       SWFL564 */
/*                                       STORE OUTPUT FOR SUBSEQUENT     SWFL565 */
/*                                       PRINTOUT                        SWFL566 */
/*                                                                       SWFL567 */
L1100:
	    if (contr_1.nt == contr_1.nqswrt - 1 && nq == contr_1.nqcyc) {
		goto L1120;
	    }
	    goto L1180;
L1120:
	    i__3 = _BLNK__1.nhprt;
	    for (i__ = 1; i__ <= i__3; ++i__) {
		mjprt = _BLNK__1.jprt[i__ - 1];
		_BLNK__1.prth[i__ * 30 - 30] = _BLNK__1.h__[mjprt - 1];
/* L1140: */
	    }
	    i__3 = _BLNK__1.nqprt;
	    for (i__ = 1; i__ <= i__3; ++i__) {
		mcprt = _BLNK__1.cprt[i__ - 1];
		_BLNK__1.prtq[i__ * 30 - 30] = _BLNK__1.q[mcprt - 1];
		_BLNK__1.prtv[i__ * 30 - 30] = _BLNK__1.v[mcprt - 1];
/* L1160: */
	    }
	    goto L1240;
L1180:
	    if (contr_1.nt < contr_1.nqswrt) {
		goto L1240;
	    }
	    ++_BLNK__1.ltime;
/*                                                                       SWFL582 */
/*                                       STORE STAGE INFORMATION         SWFL583 */
/*                                                                       SWFL584 */
	    i__3 = _BLNK__1.nhprt;
	    for (i__ = 1; i__ <= i__3; ++i__) {
		mjprt = _BLNK__1.jprt[i__ - 1];
/* L1200: */
		_BLNK__1.prth[_BLNK__1.ltime + i__ * 30 - 31] = _BLNK__1.h__[
			mjprt - 1];
	    }
/*                                                                       SWFL588 */
/*                                       STORE FLOWS AND VELOCITIES      SWFL589 */
/*                                                                       SWFL590 */
	    i__3 = _BLNK__1.nqprt;
	    for (i__ = 1; i__ <= i__3; ++i__) {
		mcprt = _BLNK__1.cprt[i__ - 1];
		_BLNK__1.prtq[_BLNK__1.ltime + i__ * 30 - 31] = _BLNK__1.q[
			mcprt - 1];
/* L1220: */
		_BLNK__1.prtv[_BLNK__1.ltime + i__ * 30 - 31] = _BLNK__1.v[
			mcprt - 1];
	    }
/*                                                                       SWFL595 */
/*                                       END DF QUALITY DD LOOP          SWFL596 */
/*                                                                       SWFL597 */
L1240:
	    ;
	}
	if (contr_1.iswch[0] != 1) {
	    goto L1280;
	}
	if (contr_1.nt != contr_1.nqswrt) {
	    goto L1280;
	}
L1260:
L1280:
/*                                                                       SWFL603 */
/*                                       SUBROUTINE PRTOUT CALLED FOR    SWFL604 */
/*                                       HYDRAULIC INFORMATION PRINTOUT  SWFL605 */
/*                                       FOR A ONE DAY CYCLE             SWFL606 */
/*                                                                       SWFL607 */
	if (contr_1.nt < contr_1.nqswrt) {
	    goto L1300;
	}
	prtout_();
/*                                                                       SWFL610 */
/*                                       END OF SUBROUTINE SWFLOW        SWFL611 */
/*                                                                       SWFL612 */
L1300:
	;
    }
    al__2.aerr = 0;
    al__2.aunit = contr_1.n20;
    f_end(&al__2);
    al__1.aerr = 0;
    al__1.aunit = contr_1.n20;
    f_rew(&al__1);
/* L1320: */
    mcount = 0;
L1340:
    io___84.ciunit = contr_1.n5;
    s_rsfe(&io___84);
    do_fio(&c__1, (char *)&final, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&card, (ftnlen)sizeof(real));
    e_rsfe();
    if (final == ender[0]) {
	goto L1360;
    }
    ++mcount;
    if (mcount > 30) {
	goto L1380;
    }
    goto L1340;
L1360:
    if (card == ender[1]) {
	goto L1400;
    }
    ++mcount;
    if (mcount > 30) {
	goto L1380;
    }
    goto L1340;
L1380:
    io___87.ciunit = contr_1.n6;
    s_wsfe(&io___87);
    e_wsfe();
    s_stop("4444", (ftnlen)4);
L1400:
    io___88.ciunit = contr_1.n6;
    s_wsfe(&io___88);
    e_wsfe();
/* L1420: */
/*                                                                       SWFL635 */
/*                                       RETURN TO SUBROUTINE RECEIV     SWFL636 */
/*                                                                       SWFL637 */
    return 0;
} /* swflow_ */

#undef ender


