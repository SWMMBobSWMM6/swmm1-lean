/* RHYDRO.f -- translated by f2c (version 20200916).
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
    real title[40];
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__40 = 40;
static integer c__1 = 1;

/* Subroutine */ int rhydro_(integer *inlet)
{
    /* Format strings */
    static char fmt_1005[] = "(20a4)";
    static char fmt_1000[] = "(2i5,i3,i2,f5.1,i5,f5.0)";
    static char fmt_1010[] = "(\002 \002,20a4/,\002 \002,20a4//,\0020INLET N"
	    "UMBER\002,i5/\0020NUMBER OF  TIME  STEPS\002,i5)";
    static char fmt_1041[] = "(\0020INTEGRATION TIME INTERVAL (MINUTES),\002"
	    ",f8.2)";
    static char fmt_1043[] = "(\0020\002,f4.1,\002 PERCENT OF IMPERVIOUS ARE"
	    "A HAS ZERO DETENTION DEPTH\002)";
    static char fmt_1020[] = "(i5,f5.0)";
    static char fmt_1040[] = "(\0020FOR\002,i6,\002 RAINFALL STEPS, THE TIME"
	    " INTERVAL IS\002,f7.2,\002 MINUTES\002)";
    static char fmt_1030[] = "(10f5.0)";
    static char fmt_1042[] = "(\0020FOR RAINGAGE NUMBER\002,i4,\002   RAINFA"
	    "LL HISTORY IS\002//(10f10.2))";
    static char fmt_1050[] = "(\0021SUBAREA   GUTTER    WIDTH    AREA   PERC"
	    "ENT    SLOPE    RSISTANCE FACTOR  SURFACE STORAGE(IN)    INFILTR"
	    "ATION RATE(IN/HR)  GAGE\002/\002NUMBER  OR MANHOLE   (FT)    (AC"
	    ")   IMPERV.   (FT/FT)    IMPER      PERV.     IMPERV.   PERV.   "
	    " MAXIMUM MINIMUM DECAY RATE   NO\002)";
    static char fmt_1060[] = "(3i5,3f5.0,7f5.3,f10.5)";
    static char fmt_1070[] = "(i5,i9,f11.0,f8.0,f9.1,5f10.3,f9.2,f8.2,f12.5,"
	    "i5)";
    static char fmt_1090[] = "(\002  FOR INLET \002,i4,5x,\002THE ASSIGNED W"
	    "ATERSHED NO\002,i10,5x,\002 IS LARGER THAN THE ALLOWED NO\002,i1"
	    "0)";
    static char fmt_1100[] = "(\0020TOTAL NUMBER OF SUBCATCHMENTS,\002,i4"
	    "/\0020TOTAL TRIBUTARY AREA (ACRES),\002,f8.2)";
    static char fmt_1110[] = "(\0021GUTTER      GUTTER       WIDTH     LENGT"
	    "H     SLOPE    SIDE SLOPES     MANNING     OVERFLOW\002/\002NUMB"
	    "ER    CONNECTION      (FT)       (FT)    (FT/FT)     L    R     "
	    "     N           (IN)\002/)";
    static char fmt_1115[] = "(4i5,7f8.0)";
    static char fmt_1120[] = "(i5,i12,f14.1,f10.0,f10.3,f9.1,f6.1,f11.3,f12."
	    "2)";
    static char fmt_1122[] = "(\002+    *\002)";
    static char fmt_1130[] = "(\002  FOR INLET\002,i5,5x,\002THE ASSIGNED GU"
	    "TTER NO\002,i10,5x,\002IS LARGER THAN ALLOWED NO\002,i10)";
    static char fmt_1150[] = "(\0020TOTAL NUMBER OF GUTTERS/PIPES,\002,i4)";
    static char fmt_1151[] = "(\0020ASTERISK (*) DENOTES CIRCULAR PIPE, DIAM"
	    "ETER=.WIDTH.\002)";
    static char fmt_1190[] = "(\0021ARRANGEMENT OF SUBCATCHMENTS AND GUTTERS"
	    "/PIPES\002//\002      GUTTER\002,5x,\002TRIBUTARY GUTTER/PIPE"
	    "\002,40x,\002TRIBUTARY SUBAREA\002)";
    static char fmt_1200[] = "(/i10,5x,10i5/(10i5))";
    static char fmt_1230[] = "(\002+\002,74x,10i5)";
    static char fmt_1240[] = "(\0020      INLET\002,6x,\002TRIBUTARY GUTTER-"
	    "PIPE-MANHOLE\002,32x,\002TRIBUTARY SUBAREA\002)";
    static char fmt_1205[] = "(16i5)";
    static char fmt_1210[] = "(\0020HYDROGRAPHS WILL BE  STORED FOR THE FOLL"
	    "OWING\002,i5,\002 POINTS\002/(10i10))";
    static char fmt_1220[] = "(\0021HYDROGRAPHS ARE LISTED FOR THE FOLLOWIN"
	    "G\002,i5,\002 POINTS\002//\002     TIME \002,10i10/(10x,10i10))";
    static char fmt_1225[] = "(\002 \002)";

    /* System generated locals */
    integer i__1, i__2;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void);
    double sqrt(doublereal);
    integer f_rew(alist *), s_wsue(cilist *), do_uio(integer *, char *, 
	    ftnlen), e_wsue(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, j, n;
    static real g1, g2, g3, g4, g5, g6, g7, w1, w2, w3, w4, w5, w6, w7, w8, 
	    w9;
    static integer jk;
    static real w10, w11;
    static integer np, nhr, nmn, nout, nqual, ngoto, nstop, ntqual;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 5, 0, fmt_1005, 0 };
    static cilist io___2 = { 0, 5, 0, fmt_1000, 0 };
    static cilist io___5 = { 0, 6, 0, fmt_1010, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_1041, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_1043, 0 };
    static cilist io___8 = { 0, 5, 0, fmt_1020, 0 };
    static cilist io___9 = { 0, 6, 0, fmt_1040, 0 };
    static cilist io___11 = { 0, 5, 0, fmt_1030, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_1042, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_1050, 0 };
    static cilist io___16 = { 0, 5, 0, fmt_1060, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_1070, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_1090, 0 };
    static cilist io___33 = { 0, 6, 0, fmt_1100, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_1110, 0 };
    static cilist io___35 = { 0, 5, 0, fmt_1115, 0 };
    static cilist io___44 = { 0, 6, 0, fmt_1120, 0 };
    static cilist io___45 = { 0, 6, 0, fmt_1122, 0 };
    static cilist io___46 = { 0, 6, 0, fmt_1130, 0 };
    static cilist io___47 = { 0, 6, 0, fmt_1150, 0 };
    static cilist io___48 = { 0, 6, 0, fmt_1151, 0 };
    static cilist io___49 = { 0, 6, 0, fmt_1190, 0 };
    static cilist io___50 = { 0, 6, 0, fmt_1200, 0 };
    static cilist io___51 = { 0, 6, 0, fmt_1200, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_1230, 0 };
    static cilist io___53 = { 0, 6, 0, fmt_1240, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_1200, 0 };
    static cilist io___55 = { 0, 6, 0, fmt_1200, 0 };
    static cilist io___56 = { 0, 6, 0, fmt_1230, 0 };
    static cilist io___58 = { 0, 5, 0, fmt_1205, 0 };
    static cilist io___59 = { 0, 5, 0, fmt_1205, 0 };
    static cilist io___60 = { 0, 6, 0, fmt_1210, 0 };
    static cilist io___62 = { 0, 0, 0, 0, 0 };
    static cilist io___64 = { 0, 0, 0, 0, 0 };
    static cilist io___65 = { 0, 0, 0, 0, 0 };
    static cilist io___66 = { 0, 0, 0, 0, 0 };
    static cilist io___67 = { 0, 5, 0, fmt_1205, 0 };
    static cilist io___68 = { 0, 5, 0, fmt_1205, 0 };
    static cilist io___69 = { 0, 6, 0, fmt_1220, 0 };
    static cilist io___70 = { 0, 6, 0, fmt_1225, 0 };


/*                                                                       RHYD 17 */
/* **** GENERAL INFORMATION                                               RHYD 18 */
/*                                                                       RHYD 19 */
    s_rsfe(&io___1);
    do_fio(&c__40, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    e_rsfe();
    s_rsfe(&io___2);
    do_fio(&c__1, (char *)&(*inlet), (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nstep, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nhr, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nmn, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.delt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.nrgag, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.pctzer, (ftnlen)sizeof(real));
    e_rsfe();
    if (_BLNK__1.pctzer == 0.f) {
	_BLNK__1.pctzer = 25.f;
    }
    _BLNK__1.tzero = (real) nhr * 3600.f + (real) nmn * 60.f;
    s_wsfe(&io___5);
    do_fio(&c__40, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&(*inlet), (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nstep, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___6);
    do_fio(&c__1, (char *)&_BLNK__1.delt, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___7);
    do_fio(&c__1, (char *)&_BLNK__1.pctzer, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       RHYD 34 */
/* **** RAINFALL INTENSITY HISTOGRAM                                      RHYD 35 */
/*                                                                       RHYD 36 */
    s_rsfe(&io___8);
    do_fio(&c__1, (char *)&_BLNK__1.nhisto, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.thisto, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___9);
    do_fio(&c__1, (char *)&_BLNK__1.nhisto, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.thisto, (ftnlen)sizeof(real));
    e_wsfe();
    _BLNK__1.train = (real) _BLNK__1.nhisto * _BLNK__1.thisto + 
	    _BLNK__1.tzero / 60.f;
    i__1 = _BLNK__1.nrgag;
    for (n = 1; n <= i__1; ++n) {
	s_rsfe(&io___11);
	i__2 = _BLNK__1.nhisto;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_fio(&c__1, (char *)&_BLNK__1.rain[i__ + n * 160 - 161], (
		    ftnlen)sizeof(real));
	}
	e_rsfe();
/*                                                                       RHYD 46 */
/* ******** PRINT RAINFALL HISTORY                                        RHYD 47 */
	s_wsfe(&io___13);
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	i__2 = _BLNK__1.nhisto;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_fio(&c__1, (char *)&_BLNK__1.rain[i__ + n * 160 - 161], (
		    ftnlen)sizeof(real));
	}
	e_wsfe();
	i__2 = _BLNK__1.nhisto;
	for (i__ = 1; i__ <= i__2; ++i__) {
/* L220: */
	    _BLNK__1.rain[i__ + n * 160 - 161] /= 43200.f;
	}
/* L230: */
    }
    _BLNK__1.train *= 60.f;
    _BLNK__1.histog = _BLNK__1.thisto * 60.f;
    _BLNK__1.delt *= 60.f;
    _BLNK__1.delt2 = _BLNK__1.delt / 2.f;
/*                                                                       RHYD 59 */
/* **** WATERSHED DATA                                                    RHYD 60 */
/*                                                                       RHYD 61 */
    _BLNK__1.now = 0;
    nstop = 0;
    _BLNK__1.tarea = 0.f;
    s_wsfe(&io___15);
    e_wsfe();
    i__1 = _BLNK__1.nw;
    for (i__ = 1; i__ <= i__1; ++i__) {
	s_rsfe(&io___16);
	do_fio(&c__1, (char *)&jk, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ngoto, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&w1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w2, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w3, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w4, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w5, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w6, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w7, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w8, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w9, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w10, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w11, (ftnlen)sizeof(real));
	e_rsfe();
	if (w4 == 0.f) {
	    w4 = .03f;
	}
	if (w5 == 0.f) {
	    w5 = .013f;
	}
	if (w6 == 0.f) {
	    w6 = .25f;
	}
	if (w7 == 0.f) {
	    w7 = .062f;
	}
	if (w8 == 0.f) {
	    w8 = .184f;
	}
	if (w9 == 0.f) {
	    w9 = 3.f;
	}
	if (w10 == 0.f) {
	    w10 = .52f;
	}
	if (w11 == 0.f) {
	    w11 = .00115f;
	}
	if (jk == 0) {
	    jk = 1;
	}
	if (n == 0) {
	    goto L360;
	}
	++_BLNK__1.now;
	_BLNK__1.namew[_BLNK__1.now - 1] = n;
/*                                                                       RHYD 87 */
/* ******** PRINT WATERSHED DATA                                          RHYD 88 */
	s_wsfe(&io___30);
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ngoto, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&w1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w2, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w3, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w4, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w5, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w6, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w7, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w8, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w9, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w10, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&w11, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&jk, (ftnlen)sizeof(integer));
	e_wsfe();
	if (n > _BLNK__1.nw) {
	    goto L320;
	}
/*                                                                       RHYD 93 */
/* ******** TRANSFER DATA AND CONVERT UNITS                               RHYD 94 */
	_BLNK__1.nhyet[n - 1] = jk;
	_BLNK__1.wwidth[n - 1] = w1;
	_BLNK__1.warea[n - 1] = w2 * 43560.f;
	_BLNK__1.pcimp[n - 1] = w3;
	_BLNK__1.wslope[n - 1] = w4;
	_BLNK__1.wstore[n - 1] = w7 / 12.f;
	_BLNK__1.wstore[n + 159] = w8 / 12.f;
	_BLNK__1.wlmax[n - 1] = w9 / 43200.f;
	_BLNK__1.wlmin[n - 1] = w10 / 43200.f;
	_BLNK__1.decay[n - 1] = w11;
	_BLNK__1.wcon[n - 1] = -(1.486f / w5) * sqrt(w4) * w1 * 100.f / (
		_BLNK__1.warea[n - 1] * _BLNK__1.pcimp[n - 1]);
	_BLNK__1.wcon[n + 159] = -(1.486f / w6) * sqrt(w4) * w1 * 100.f / (
		_BLNK__1.warea[n - 1] * (100.f - _BLNK__1.pcimp[n - 1]));
	_BLNK__1.wstore[n + 319] = 0.f;
	_BLNK__1.wcon[n + 319] = _BLNK__1.wcon[n - 1];
	_BLNK__1.tarea += w2;
/*                                                                       RHYD110 */
/* ******** SET UP CONNECTIVITY TABLES                                    RHYD111 */
	if (ngoto == 0) {
	    goto L260;
	}
/* ******** GUTTER CONNECTION                                             RHYD113 */
	i__2 = _BLNK__1.nin;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.nwtog[ngoto + j * 160 - 161] > 0) {
		goto L240;
	    }
	    _BLNK__1.nwtog[ngoto + j * 160 - 161] = n;
	    goto L340;
L240:
	    ;
	}
/* ******** DIRECT INLET CONNECTION                                       RHYD119 */
L260:
	i__2 = _BLNK__1.nin;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.nwtoi[j - 1] > 0) {
		goto L280;
	    }
	    _BLNK__1.nwtoi[j - 1] = n;
	    goto L340;
L280:
	    ;
	}
/*                                                                       RHYD125 */
/* ******** ERROR IN DATA                                                 RHYD126 */
L320:
	nstop = 1;
	s_wsfe(&io___32);
	do_fio(&c__1, (char *)&jk, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.nw, (ftnlen)sizeof(integer));
	e_wsfe();
L340:
	;
    }
L360:
    s_wsfe(&io___33);
    do_fio(&c__1, (char *)&_BLNK__1.now, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.tarea, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       RHYD135 */
/* ******** GUTTER AND PIPE DATA                                          RHYD136 */
/*                                                                       RHYD137 */
    _BLNK__1.nog = 0;
    s_wsfe(&io___34);
    e_wsfe();
    i__1 = _BLNK__1.ng;
    for (i__ = 1; i__ <= i__1; ++i__) {
	s_rsfe(&io___35);
	do_fio(&c__1, (char *)&jk, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ngoto, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&np, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&g1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g2, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g3, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g4, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g5, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g6, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g7, (ftnlen)sizeof(real));
	e_rsfe();
	if (n == 0) {
	    goto L500;
	}
	++_BLNK__1.nog;
/*                                                                       RHYD149 */
/* ******** PRINT GUTTER/PIPE DATA                                        RHYD150 */
	s_wsfe(&io___44);
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ngoto, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&g1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g2, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g3, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g4, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g5, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g6, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&g7, (ftnlen)sizeof(real));
	e_wsfe();
	if (np == 2) {
	    s_wsfe(&io___45);
	    e_wsfe();
	}
	if (n > _BLNK__1.ng) {
	    goto L440;
	}
/*                                                                       RHYD156 */
/* ******** TRANSFER DATA AND CONVERT UNITS                               RHYD157 */
	_BLNK__1.npg[n - 1] = np;
	_BLNK__1.gwidth[n - 1] = g1;
	_BLNK__1.glen[n - 1] = g2;
	_BLNK__1.gslope[n - 1] = g3;
	_BLNK__1.gs1[n - 1] = g4;
	_BLNK__1.gs2[n - 1] = g5;
	_BLNK__1.gn[n - 1] = g6;
	_BLNK__1.dfull[n - 1] = g7;
	if (np == 2) {
	    _BLNK__1.dfull[n - 1] = 2.62f;
	}
	if (_BLNK__1.dfull[n - 1] <= 0.f) {
	    _BLNK__1.dfull[n - 1] = 10.f;
	}
	_BLNK__1.gcon[n - 1] = 1.486f / _BLNK__1.gn[n - 1] * sqrt(
		_BLNK__1.gslope[n - 1]);
/*                                                                       RHYD169 */
/* ******** SET UP CONNECTIVITY TABLES                                    RHYD170 */
	if (ngoto == 0) {
	    goto L400;
	}
/*                                                                       RHYD172 */
/* ******** GUTTER CONNECTION                                             RHYD173 */
	i__2 = _BLNK__1.nin;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.ngtog[ngoto + j * 160 - 161] > 0) {
		goto L380;
	    }
	    _BLNK__1.ngtog[ngoto + j * 160 - 161] = n;
	    goto L480;
L380:
	    ;
	}
/*                                                                       RHYD179 */
/* ******** INLET CONNECTION                                              RHYD180 */
L400:
	i__2 = _BLNK__1.nin;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.ngtoi[j - 1] > 0) {
		goto L420;
	    }
	    _BLNK__1.ngtoi[j - 1] = n;
	    goto L480;
L420:
	    ;
	}
/*                                                                       RHYD186 */
/* ******** ERROR IN DATA                                                 RHYD187 */
L440:
	nstop = 1;
	s_wsfe(&io___46);
	do_fio(&c__1, (char *)&jk, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&n, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.ng, (ftnlen)sizeof(integer));
	e_wsfe();
L480:
	;
    }
L500:
    s_wsfe(&io___47);
    do_fio(&c__1, (char *)&_BLNK__1.nog, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       RHYD194 */
/*                                       CREATE  DUMMY GUTTERSAS NEEDED  RHYD195 */
/*                                                                       RHYD196 */
    i__1 = _BLNK__1.ng;
    for (n = 1; n <= i__1; ++n) {
	if (_BLNK__1.nwtog[n - 1] == 0 && _BLNK__1.ngtog[n - 1] == 0) {
	    goto L540;
	}
	if (_BLNK__1.npg[n - 1] != 0) {
	    goto L540;
	}
	_BLNK__1.npg[n - 1] = 3;
	++_BLNK__1.nog;
	i__2 = _BLNK__1.ning;
	for (j = 1; j <= i__2; ++j) {
	    if (_BLNK__1.ngtoi[j - 1] > 0) {
		goto L520;
	    }
	    _BLNK__1.ngtoi[j - 1] = n;
	    goto L540;
L520:
	    ;
	}
L540:
	;
    }
    s_wsfe(&io___48);
    e_wsfe();
/* L600: */
/*                                                                       RHYD212 */
/* **** PRINT CONNECTIVITY SUMMARY                                        RHYD213 */
/*                                                                       RHYD214 */
    s_wsfe(&io___49);
    e_wsfe();
    i__1 = _BLNK__1.ng;
    for (j = 1; j <= i__1; ++j) {
	if (_BLNK__1.glen[j - 1] <= 0.f) {
	    goto L620;
	}
	i__2 = _BLNK__1.nin;
	for (n = 1; n <= i__2; ++n) {
	    if (_BLNK__1.ngtog[j + n * 160 - 161] != 0) {
		goto L605;
	    } else {
		goto L606;
	    }
L605:
	    ;
	}
L606:
	--n;
	if (n <= 0) {
	    goto L607;
	} else {
	    goto L608;
	}
L607:
	s_wsfe(&io___50);
	do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	e_wsfe();
	goto L609;
L608:
	s_wsfe(&io___51);
	do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	i__2 = n;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_fio(&c__1, (char *)&_BLNK__1.ngtog[j + i__ * 160 - 161], (
		    ftnlen)sizeof(integer));
	}
	e_wsfe();
L609:
	i__2 = _BLNK__1.nin;
	for (n = 1; n <= i__2; ++n) {
	    if (_BLNK__1.nwtog[j + n * 160 - 161] != 0) {
		goto L610;
	    } else {
		goto L615;
	    }
L610:
	    ;
	}
L615:
	--n;
	if (n <= 0) {
	    goto L620;
	} else {
	    goto L616;
	}
L616:
	s_wsfe(&io___52);
	i__2 = n;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_fio(&c__1, (char *)&_BLNK__1.nwtog[j + i__ * 160 - 161], (
		    ftnlen)sizeof(integer));
	}
	e_wsfe();
L620:
	;
    }
    s_wsfe(&io___53);
    e_wsfe();
    i__1 = _BLNK__1.ning;
    for (n = 1; n <= i__1; ++n) {
	if (_BLNK__1.ngtoi[n - 1] != 0) {
	    goto L628;
	} else {
	    goto L630;
	}
L628:
	;
    }
L630:
    --n;
    if (n <= 0) {
	goto L634;
    } else {
	goto L633;
    }
L633:
    s_wsfe(&io___54);
    do_fio(&c__1, (char *)&(*inlet), (ftnlen)sizeof(integer));
    i__1 = n;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.ngtoi[i__ - 1], (ftnlen)sizeof(
		integer));
    }
    e_wsfe();
    goto L635;
L634:
    s_wsfe(&io___55);
    do_fio(&c__1, (char *)&(*inlet), (ftnlen)sizeof(integer));
    e_wsfe();
L635:
    i__1 = _BLNK__1.nin;
    for (n = 1; n <= i__1; ++n) {
	if (_BLNK__1.nwtoi[n - 1] != 0) {
	    goto L636;
	} else {
	    goto L638;
	}
L636:
	;
    }
L638:
    --n;
    if (n <= 0) {
	goto L640;
    } else {
	goto L639;
    }
L639:
    s_wsfe(&io___56);
    i__1 = n;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.nwtoi[i__ - 1], (ftnlen)sizeof(
		integer));
    }
    e_wsfe();
L640:
/*                                                                       RHYD256 */
/*                                       READ INFORMATION TO CONTROL     RHYD257 */
/*                                       INLETS SAVED AND PRINTED        RHYD258 */
/*                                                                       RHYD259 */
    ntqual = tapes_1.nscrat[0];
    al__1.aerr = 0;
    al__1.aunit = ntqual;
    f_rew(&al__1);
    s_rsfe(&io___58);
    do_fio(&c__1, (char *)&_BLNK__1.nsave, (ftnlen)sizeof(integer));
    e_rsfe();
    if (_BLNK__1.nsave < 1) {
	goto L660;
    }
    s_rsfe(&io___59);
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.isave[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsfe();
    s_wsfe(&io___60);
    do_fio(&c__1, (char *)&_BLNK__1.nsave, (ftnlen)sizeof(integer));
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.isave[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_wsfe();
    nout = tapes_1.jout[tapes_1.ioutct - 1];
    al__1.aerr = 0;
    al__1.aunit = nout;
    f_rew(&al__1);
    io___62.ciunit = nout;
    s_wsue(&io___62);
    do_uio(&c__40, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    e_wsue();
    nqual = 0;
    io___64.ciunit = nout;
    s_wsue(&io___64);
    do_uio(&c__1, (char *)&_BLNK__1.nstep, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.nsave, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nqual, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.delt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.tarea, (ftnlen)sizeof(real));
    e_wsue();
    io___65.ciunit = nout;
    s_wsue(&io___65);
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	do_uio(&c__1, (char *)&_BLNK__1.isave[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_wsue();
    io___66.ciunit = ntqual;
    s_wsue(&io___66);
    do_uio(&c__1, (char *)&_BLNK__1.nsave, (ftnlen)sizeof(integer));
    i__1 = _BLNK__1.nsave;
    for (n = 1; n <= i__1; ++n) {
	do_uio(&c__1, (char *)&_BLNK__1.isave[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_wsue();
L660:
    s_rsfe(&io___67);
    do_fio(&c__1, (char *)&_BLNK__1.nprnt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.interv, (ftnlen)sizeof(integer));
    e_rsfe();
    if (_BLNK__1.nprnt < 1) {
	goto L680;
    }
    s_rsfe(&io___68);
    i__1 = _BLNK__1.nprnt;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.iprnt[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsfe();
    s_wsfe(&io___69);
    do_fio(&c__1, (char *)&_BLNK__1.nprnt, (ftnlen)sizeof(integer));
    i__1 = _BLNK__1.nprnt;
    for (n = 1; n <= i__1; ++n) {
	do_fio(&c__1, (char *)&_BLNK__1.iprnt[n - 1], (ftnlen)sizeof(integer))
		;
    }
    e_wsfe();
    s_wsfe(&io___70);
    e_wsfe();
L680:
/*                                                                       RHYD286 */
/* ******** EXIT IF ERROR HAS BEEN DETECTED                               RHYD287 */
    if (nstop == 1) {
	s_stop("", (ftnlen)0);
    }
    return 0;
} /* rhydro_ */

