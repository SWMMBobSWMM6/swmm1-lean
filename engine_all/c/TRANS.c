/* TRANS.f -- translated by f2c (version 20200916).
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
    real dvdwf[7], dvbod[7], dvss[7], hvdwf[24], hvbod[24], hvss[24], hvcoli[
	    24];
    integer ktnum, kday, khour, kmins;
} drwf_;

#define drwf_1 drwf_

Extern struct {
    integer kdepth[25], klass[25];
    real psimax[15], alfmax[15];
    integer nn[25], mm[25];
    real anorm[765]	/* was [15][51] */, qnorm[765]	/* was [15][51] */, 
	    dnorm[765]	/* was [15][51] */, afact[15], rfact[15];
} tables_;

#define tables_1 tables_

Extern struct {
    integer name__[100]	/* was [4][25] */;
    real gno, yes, blank;
} names_;

#define names_1 names_

Extern struct {
    real a[640]	/* was [160][2][2] */, q[640]	/* was [160][2][2] */, cpoll[
	    1920]	/* was [160][2][2][3] */, qmax[160], qfull[160], 
	    afull[160], dxdt[160], c1[160], slope[160], dist[160], geom1[160],
	     rough[160];
    integer noe[160], nue[480]	/* was [160][3] */, inue[480]	/* was [160][
	    3] */, ntype[160], jr[160], nklass, ne, ndt;
    real epsil, time, dt;
    integer m, kfull, n, nos, npoll, nprint, iter;
    real qdwf[160];
    integer iold[160];
    real p1[160], rnoff[160], qinfil[160], wdwf[480]	/* was [160][3] */, 
	    pluto[480]	/* was [160][3] */;
    integer ir[160];
    real p2[160];
    integer nin[1000];
    real p5[160], p6[160], p7[160], scf[160], barrel[160], title[40];
    integer npe[20], nyn[20], norder[70];
    real geom2[160], geom3[160], p4[160], scour[160];
    integer kstore[160];
    real bodin[300]	/* was [2][150] */, ssin[300]	/* was [2][150] */, 
	    bodout, ssout, colin[300]	/* was [2][150] */, qinst, qoust, 
	    qinstl[2], qoustl[2], storl[2], qouto[2], storo[2];
    integer nstor, kstor, iprint[2], ipol[2], iflood[2], icost[2];
    real depmax[2], aterm[22]	/* was [2][11] */, ao2dt2[22]	/* was [2][11]
	     */, bdepth[22]	/* was [2][11] */, bstor[22]	/* was [2][11]
	     */, colout, dumstr[11], dumdep[11];
    integer ktstep;
    real volin[300]	/* was [2][150] */, volout[300]	/* was [2][150] */, 
	    stor, cumin[2], cumout[2], sbod[2], sss[2], scol[2];
    integer istmod[2], isttyp[2], istout[2];
    real qpump[2], dstart[2], dstop[2], dton[2], stormx[2], dtpump[2], dtmore[
	    2], storf[2], aplan[2], cland[2], cstor[2], cps[2], ctotal[2], 
	    cpcuyd[2], cpacre[2];
    integer lp, jp, lprev[2], label;
    real detent[150], frac[150], out1[2000]	/* was [10][200] */;
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__1 = 1;
static real c_b219 = 0.f;

/* Subroutine */ int trans_(void)
{
    /* Format strings */
    static char fmt_901[] = "(16i5)";
    static char fmt_903[] = "(20a4)";
    static char fmt_900[] = "(8f10.5)";
    static char fmt_970[] = "(\0020NTYPE  DESCRIPTION      ALFMAX  PSIMAX  A"
	    "FACT   RFACT  KDEPTH  KLASS  INDEX  ANORM   QNORM    DNORM\002)";
    static char fmt_971[] = "(i4,4x,4a4,f7.4,3f8.4,i5,i7,i8,f8.3,2f9.5,/(67x"
	    ",i8,f8.3,2f9.5))";
    static char fmt_972[] = "(\0020 NON-CONDUITS\002//\002    NTYPE  KDEPTH "
	    " KLASS  DESCRIPTION\002)";
    static char fmt_973[] = "(\0020\002,i6,i7,i8,4x,4a4)";
    static char fmt_902[] = "(5i4,7f8.3)";
    static char fmt_915[] = "(t10,\002NUMBER OF ELEMENTS=\002,i5,/t10,\002NU"
	    "MBER OF TIME INT=\002,i5/15x,\002TIME INTERVAL=\002f7.1,\002 SEC"
	    "ONDS.\002)";
    static char fmt_916[] = "(\0020ELEMENT PARAMETERS\002/\002  EXT. TYPE  D"
	    "ESCRIPTION\0027x,\002SLOPE  DISTANCE  MANNING    GEOM1  GEOM2  G"
	    "EOM3  NUMBER   AFULL   QFULL    QMAX    SUPER-CRITICAL\002/\002 "
	    " ELE.\00224x,\002(FT/FT)   (FT)    ROUGHNESS   (FT)   (FT)   (FT"
	    ")    OF    (SQ.FT)  (CFS)    (CFS)   FLOW WHEN LESS\002/\002  NU"
	    "M.\00274x,\002BARRELS\00227x,\002THAN 95% FULL?\002)";
    static char fmt_920[] = "(2i5,3x,4a4,f8.5,f9.2,f9.4,f9.3,2f7.3,f6.1,3f9."
	    "3,5x,a4)";
    static char fmt_913[] = "(///\002  EPSILON=\002f8.6,5x,\002NO. OF ITERAT"
	    "IONS IN ROUTING ROUTINE =\002,i5)";
    static char fmt_917[] = "(\0020HYDROGRAPHS AND POLLUTOGRAPHS PROVIDED TO"
	    " SUBSEQUENT PROGRAMS FOR THE FOLLOWING ELEMENTS:\002/(10i5))";
    static char fmt_960[] = "(\0020TIME=\002f7.0,\002 SECONDS, TIME STEP="
	    "\002i5,\002, ELEMENT\002i4,\002 SURCHARGING. SURCHARGE OF\002,f1"
	    "1.2,\002CU. FT. STORED AT UPSTREAM ELEMENT\002i4)";
    static char fmt_980[] = "(\002    TIME     QFULLS FROM ELEMENT 1 TO NE"
	    ".\002)";
    static char fmt_981[] = "(f9.0,15f8.2/(9x,15f8.2))";
    static char fmt_940[] = "(\0021\002,30x,\002BED OF SOLIDS IN SEWER AT EN"
	    "D OF STORM\002///)";
    static char fmt_942[] = "(\002 \002,31x,\002ELEMENT\002,20x,\002SOLIDS"
	    " IN\002,/,32x,\002NUMBER\002,23x,\002BOTTOM\002/,62x,\002(LBS"
	    ")\002///)";
    static char fmt_944[] = "(\002 \002,30x,i6,20x,f10.5)";
    static char fmt_910[] = "(\002 TOTAL SIMULATION TIME=\002f7.1,\002 SECON"
	    "DS. TIME STEP=\002f6.1,\002 SECONDS.\002)";
    static char fmt_925[] = "(//\002 INFLOW POLLUTOGRAPHS AND HYDROGRAPHS AT"
	    " THE FOLLOWING  EXTERNAL ELEMENT NUMBERS:\002/(20i5))";
    static char fmt_690[] = "(\0020 *** THE NUMBER OF STORAGE UNITS,  NSTO"
	    "R =\002,i5,\002, MUST NOT EXCEED  2\002)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void), f_rew(alist *), s_rsue(cilist *),
	     do_uio(integer *, char *, ftnlen), e_rsue(void), s_wsue(cilist *)
	    , e_wsue(void);
    double sqrt(doublereal);

    /* Local variables */
    static integer i__, j, k, l, ii, nd, jj, kk, jn[5];
#define qi ((real *)&_BLNK__1 + 960)
#define qo ((real *)&_BLNK__1 + 1120)
    static integer nt, nj;
    static real qq;
    static integer ip;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static integer nee, iii, mmm, nnn, ntu;
    static real out[50]	/* was [10][5] */;
    static integer ntx;
    static real ddwf, dtim;
    static integer nnpe;
    extern /* Subroutine */ int qual_(real *, real *, real *, real *), slop_(
	    void);
#define pump ((real *)&_BLNK__1 + 4160)
    static integer nnyn;
    static real timx;
#define well1 ((real *)&_BLNK__1 + 4000)
#define well2 ((real *)&_BLNK__1 + 4480)
    static integer ndum1, ndum2;
    static real wdwf1, wdwf2, wdwf3, dumy1, dumy2, dumy3, dumy5;
    static integer nneed;
    static real tarea;
    extern /* Subroutine */ int infil_(void), filth_(void);
    static real outin[50]	/* was [10][5] */;
    static integer nklas, nouts, niter, jplot;
    extern /* Subroutine */ int first_(void);
    static integer npols, ntrin;
    static real tzero;
    static integer input;
    static real total;
    extern /* Subroutine */ int route_(integer *), print_(void);
#define surge1 ((real *)&_BLNK__1 + 6413)
#define surge2 ((real *)&_BLNK__1 + 8013)
    static real dalpha;
    extern /* Subroutine */ int dwload_(real *);
    static integer ninfil, nfilth;
    extern /* Subroutine */ int inital_(void);
    static real dwdays;
    static integer ncntrl;
    static real outtap[25]	/* was [5][5] */;
    static integer kprint, ninput, jprint;
    extern /* Subroutine */ int tstrdt_(void), tstcst_(void);
    static integer ntrout;

    /* Fortran I/O blocks */
    static cilist io___10 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___13 = { 0, 5, 0, fmt_903, 0 };
    static cilist io___16 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___17 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___18 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___19 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___20 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___21 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___23 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___26 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_970, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_971, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_972, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_973, 0 };
    static cilist io___32 = { 0, 5, 0, fmt_903, 0 };
    static cilist io___33 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___39 = { 0, 5, 0, fmt_900, 0 };
    static cilist io___41 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___47 = { 0, 5, 0, fmt_902, 0 };
    static cilist io___49 = { 0, 6, 0, fmt_903, 0 };
    static cilist io___50 = { 0, 6, 0, fmt_903, 0 };
    static cilist io___51 = { 0, 6, 0, fmt_915, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_916, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_920, 0 };
    static cilist io___55 = { 0, 6, 0, fmt_913, 0 };
    static cilist io___62 = { 0, 0, 0, 0, 0 };
    static cilist io___63 = { 0, 0, 0, 0, 0 };
    static cilist io___68 = { 0, 0, 0, 0, 0 };
    static cilist io___69 = { 0, 0, 0, 0, 0 };
    static cilist io___70 = { 0, 0, 0, 0, 0 };
    static cilist io___71 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___73 = { 0, 6, 0, fmt_917, 0 };
    static cilist io___74 = { 0, 0, 0, 0, 0 };
    static cilist io___75 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___76 = { 0, 5, 0, fmt_901, 0 };
    static cilist io___79 = { 0, 0, 0, 0, 0 };
    static cilist io___80 = { 0, 0, 0, 0, 0 };
    static cilist io___81 = { 0, 0, 0, 0, 0 };
    static cilist io___82 = { 0, 0, 0, 0, 0 };
    static cilist io___83 = { 0, 0, 0, 0, 0 };
    static cilist io___101 = { 0, 6, 0, fmt_960, 0 };
    static cilist io___105 = { 0, 0, 0, 0, 0 };
    static cilist io___106 = { 0, 0, 0, 0, 0 };
    static cilist io___108 = { 0, 0, 0, 0, 0 };
    static cilist io___110 = { 0, 6, 0, fmt_980, 0 };
    static cilist io___111 = { 0, 6, 0, fmt_981, 0 };
    static cilist io___112 = { 0, 6, 0, fmt_940, 0 };
    static cilist io___113 = { 0, 6, 0, fmt_942, 0 };
    static cilist io___114 = { 0, 6, 0, fmt_944, 0 };
    static cilist io___115 = { 0, 6, 0, fmt_903, 0 };
    static cilist io___116 = { 0, 6, 0, fmt_910, 0 };
    static cilist io___117 = { 0, 6, 0, fmt_925, 0 };
    static cilist io___118 = { 0, 6, 0, fmt_690, 0 };


/*                                                                       TRAN  2 */
/* ************** UNIVERSITY OF FLORIDA TRANSPORT MODEL*****************  TRAN  3 */
/*                                                                       TRAN  4 */
/* ********SPECIFICATION STATEMENTS                                       TRAN  5 */
/*                                                                       TRAN  6 */
/*     DIMENSION FLODEP(150)                                             KINGTEMP */
/*                                                                       TRAN 44 */
/* ********READ DATA DESCRIBING USER SUPPLIED CONDUITS, IF ANY.           TRAN 45 */
/*                                                                       TRAN 46 */
    s_rsfe(&io___10);
    do_fio(&c__1, (char *)&_BLNK__1.nklass, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&kprint, (ftnlen)sizeof(integer));
    e_rsfe();
    nklas = _BLNK__1.nklass + 12;
    if (_BLNK__1.nklass <= 0) {
	goto L41;
    }
    s_rsfe(&io___13);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	for (j = 1; j <= 4; ++j) {
	    do_fio(&c__1, (char *)&names_1.name__[j + (i__ << 2) - 5], (
		    ftnlen)sizeof(integer));
	}
    }
    e_rsfe();
    s_rsfe(&io___16);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&tables_1.nn[i__ - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    s_rsfe(&io___17);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&tables_1.mm[i__ - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    s_rsfe(&io___18);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&tables_1.alfmax[i__ - 1], (ftnlen)sizeof(real))
		;
    }
    e_rsfe();
    s_rsfe(&io___19);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&tables_1.psimax[i__ - 1], (ftnlen)sizeof(real))
		;
    }
    e_rsfe();
    s_rsfe(&io___20);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&tables_1.afact[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
    s_rsfe(&io___21);
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&tables_1.rfact[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
/*     READ PARAMENTERS FOR DEPTH-AREA RELATIONSHIPS.                    TRAN 57 */
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	tables_1.kdepth[i__ - 1] = 2;
	nnn = tables_1.nn[i__ - 1];
	s_rsfe(&io___23);
	i__2 = nnn;
	for (j = 1; j <= i__2; ++j) {
	    do_fio(&c__1, (char *)&tables_1.dnorm[i__ + j * 15 - 16], (ftnlen)
		    sizeof(real));
	}
	e_rsfe();
	++nnn;
	if (nnn > 51) {
	    goto L18;
	}
	for (j = nnn; j <= 51; ++j) {
/* L17: */
	    tables_1.dnorm[i__ + j * 15 - 16] = 0.f;
	}
L18:
	;
    }
/*     READ PARAMETERS AND PERFORM INITIALIZING CALCULATIONS ON Q-A CURVETRAN 67 */
    i__1 = nklas;
    for (i__ = 13; i__ <= i__1; ++i__) {
	tables_1.klass[i__ - 1] = 2;
/*     CONDUIT WITH TABULAR Q-A RELATIONSHIP                             TRAN 70 */
	mmm = tables_1.mm[i__ - 1];
	dalpha = 1.f / (real) (mmm - 1);
	s_rsfe(&io___26);
	i__2 = mmm;
	for (j = 1; j <= i__2; ++j) {
	    do_fio(&c__1, (char *)&tables_1.qnorm[i__ + j * 15 - 16], (ftnlen)
		    sizeof(real));
	}
	e_rsfe();
	tables_1.anorm[i__ - 1] = 0.f;
	i__2 = mmm;
	for (j = 2; j <= i__2; ++j) {
/* L33: */
	    tables_1.anorm[i__ + j * 15 - 16] = tables_1.anorm[i__ + (j - 1) *
		     15 - 16] + dalpha;
	}
	++mmm;
	if (mmm > 51) {
	    goto L40;
	}
	for (j = mmm; j <= 51; ++j) {
	    tables_1.anorm[i__ + j * 15 - 16] = 0.f;
/* L39: */
	    tables_1.qnorm[i__ + j * 15 - 16] = 0.f;
	}
L40:
	;
    }
/*                                                                       TRAN 83 */
/* ********WRITE DATA DESCRIBING DIFFERENT TYPES OF SEWER ELEMENTS(IF     TRAN 84 */
/*        DESIRED)                                                       TRAN 85 */
L41:
    if (kprint != 1) {
	goto L45;
    }
    s_wsfe(&io___27);
    e_wsfe();
    for (i__ = 1; i__ <= 15; ++i__) {
	mmm = tables_1.mm[i__ - 1];
	if (tables_1.mm[i__ - 1] < tables_1.nn[i__ - 1]) {
	    mmm = tables_1.nn[i__ - 1];
	}
/* L43: */
	s_wsfe(&io___28);
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	for (j = 1; j <= 4; ++j) {
	    do_fio(&c__1, (char *)&names_1.name__[j + (i__ << 2) - 5], (
		    ftnlen)sizeof(integer));
	}
	do_fio(&c__1, (char *)&tables_1.alfmax[i__ - 1], (ftnlen)sizeof(real))
		;
	do_fio(&c__1, (char *)&tables_1.psimax[i__ - 1], (ftnlen)sizeof(real))
		;
	do_fio(&c__1, (char *)&tables_1.afact[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&tables_1.rfact[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&tables_1.kdepth[i__ - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&tables_1.klass[i__ - 1], (ftnlen)sizeof(
		integer));
	i__1 = mmm;
	for (j = 1; j <= i__1; ++j) {
	    do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&tables_1.anorm[i__ + j * 15 - 16], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&tables_1.qnorm[i__ + j * 15 - 16], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&tables_1.dnorm[i__ + j * 15 - 16], (ftnlen)
		    sizeof(real));
	}
	e_wsfe();
    }
    s_wsfe(&io___29);
    e_wsfe();
    s_wsfe(&io___30);
    for (i__ = 16; i__ <= 25; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&tables_1.kdepth[i__ - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&tables_1.klass[i__ - 1], (ftnlen)sizeof(
		integer));
	for (k = 1; k <= 4; ++k) {
	    do_fio(&c__1, (char *)&names_1.name__[k + (i__ << 2) - 5], (
		    ftnlen)sizeof(integer));
	}
    }
    e_wsfe();
/*                                                                       TRAN 97 */
/* ********READ IN DATA FOR EACH SEWER SYSTEM                             TRAN 98 */
/*                                                                       TRAN 99 */
/*     READ IN TITLE FOR DATA.                                           TRAN100 */
/*                                                                       TRAN101 */
L45:
    s_rsfe(&io___32);
    for (i__ = 1; i__ <= 20; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
/*                                                                       TRAN103 */
/*     READ IN EXECUTION DATA.                                           TRAN104 */
/*                                                                       TRAN105 */
    s_rsfe(&io___33);
    do_fio(&c__1, (char *)&_BLNK__1.ne, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ninput, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nnyn, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nnpe, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nouts, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.nprint, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.npoll, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&niter, (ftnlen)sizeof(integer));
    e_rsfe();
/*                                                                       TRAN107 */
/*             NE     = TOTAL NUMBER OF ELEMENTS                         TRAN108 */
/*             NDT    = NUMBER OF TIME STEPS                             TRAN109 */
/*             NINPUT = NUMBER OF INPUT ELEMENTS                         TRAN110 */
/*             NNYN   = NUMBER OF ELEMENTS FOR WHICH INFLOW              TRAN111 */
/*                      PRINTOUT IS DESIRED                              TRAN112 */
/*             NNPE   = NUMBER OF ELEMENTS FOR WHICH OUTFLOW             TRAN113 */
/*                      PRINTOUT IS DESIRED                              TRAN114 */
/*             NOUTS  = NUMBER OF ELEMENTS FOR WHICH OUTFLOW             TRAN115 */
/*                      HYDROGRAPHS AND POLLUTOGRAPHS ARE TO BE          TRAN116 */
/*                      PROVIDED ON TAPE FOR INTERFACING                 TRAN117 */
/*             NPRINT = 0 NO TRACING MESSAGES GENERATED                  TRAN118 */
/*                      1 TRACING MESSAGES ARE GENERATED IN ROUTE        TRAN119 */
/*                      2 TRACING MESSAGES ARE GENERATED IN ROUTE AND    TRAN120 */
/*                        TRANS                                          TRAN121 */
/*             NPOLL  = NUMBER OF POLLUTANTS TO BE ROUTED                TRAN122 */
/*             NITER  = NUMBER OF ITERATIONS IN ROUTING SCHEME           TRAN123 */
/*                                                                       TRAN124 */
    s_rsfe(&io___39);
    do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.epsil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&dwdays, (ftnlen)sizeof(real));
    e_rsfe();
/*                                                                       TRAN126 */
/*             DT     = LENGTH OF TIME STEP IN SECONDS                   TRAN127 */
/*             EPSIL  = CONVERGENCE CRITERIA IN ROUTING                  TRAN128 */
/*             DWDAYS = NUMBER OF DRY WEATHER DAYS PRIOR TO STORM        TRAN129 */
/*                                                                       TRAN130 */
/*     ASSIGN DEFAULT VALUES                                             TRAN131 */
    if (niter <= 0) {
	niter = 4;
    }
    if (_BLNK__1.epsil <= 0.f) {
	_BLNK__1.epsil = 1e-4f;
    }
/*                                                                       TRAN134 */
    s_rsfe(&io___41);
    do_fio(&c__1, (char *)&ncntrl, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ninfil, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nfilth, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&jprint, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&jplot, (ftnlen)sizeof(integer));
    e_rsfe();
/*                                                                       TRAN136 */
/*             NCNTRL = 1 IF INPUT INFORMATION IS ON TAPE                TRAN137 */
/*                      0 IF INPUT INFORMATION IS NOT ON TAPE            TRAN138 */
/*             NINFIL = 1 IF INFILTRATION ROUTINE IS TO BE CALLED        TRAN139 */
/*                      0 IF INFITRATION ROUTINE IS NOT TO BE CALLED     TRAN140 */
/*             NFILTH = 1 IF DRY WEATHER FLOW ROUTINE IS TO BE CALLED    TRAN141 */
/*                      0 IF DRY WEATHER FLOW ROUTINE IS NOT TO BE CALLEDTRAN142 */
/*             JPRINT = 1 IF PRINTING ROUTINE IS TO BE CALLED            TRAN143 */
/*                      0 IF PRINTING ROUTINE IS NOT TO BE CALLED        TRAN144 */
/*             JPLOT  = 1 IF PLOTTING ROUTINE IS TO BE CALLED FROM WITHINTRAN145 */
/*                      0 IF PLOTTING ROUTINE NOT CALLED FROM WITHIN     TRAN146 */
/*                                                                       TRAN147 */
/*     READ IN ELEMENT DATA AND INITIALIZE VARIABLES.                    TRAN148 */
/*                                                                       TRAN149 */
    i__ = 1;
    _BLNK__1.kstor = 0;
    _BLNK__1.nstor = 0;
    _BLNK__1.icost[0] = 0;
    _BLNK__1.icost[1] = 0;
    i__1 = _BLNK__1.ne;
    for (k = 1; k <= i__1; ++k) {
	s_rsfe(&io___47);
	do_fio(&c__1, (char *)&_BLNK__1.noe[k - 1], (ftnlen)sizeof(integer));
	for (j = 1; j <= 3; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.nue[k + j * 160 - 161], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&_BLNK__1.ntype[k - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&_BLNK__1.dist[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.geom1[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.slope[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.rough[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.geom2[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.barrel[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.geom3[k - 1], (ftnlen)sizeof(real));
	e_rsfe();
/*                                                                       TRAN156 */
/*     ASSIGN DEFAULT VALUES                                             TRAN157 */
/*                                                                       TRAN158 */
	if (_BLNK__1.barrel[k - 1] < 1.f) {
	    _BLNK__1.barrel[k - 1] = 1.f;
	}
	if (_BLNK__1.geom1[k - 1] <= 0.f) {
	    _BLNK__1.geom1[k - 1] = 0.f;
	}
	if (_BLNK__1.ntype[k - 1] <= 15 && _BLNK__1.slope[k - 1] <= 0.f) {
	    _BLNK__1.slope[k - 1] = .1f;
	}
	if (_BLNK__1.rough[k - 1] <= 0.f && _BLNK__1.ntype[k - 1] <= 15) {
	    _BLNK__1.rough[k - 1] = .013f;
	}
/*     ASSUME MANHOLE IF TYPE NOT SPECIFIED                              TRAN163X */
	if (_BLNK__1.ntype[k - 1] <= 0) {
	    _BLNK__1.ntype[k - 1] = 16;
	}
/*                                                                       TRAN165 */
	_BLNK__1.kstore[k - 1] = 0;
	if (_BLNK__1.ntype[k - 1] != 19) {
	    goto L54;
	}
	++_BLNK__1.kstor;
	_BLNK__1.kstore[k - 1] = _BLNK__1.kstor;
	_BLNK__1.nstor = _BLNK__1.kstor;
L54:
	_BLNK__1.qfull[k - 1] = 0.f;
	_BLNK__1.qmax[k - 1] = 0.f;
	_BLNK__1.afull[k - 1] = 0.f;
	nneed = _BLNK__1.noe[k - 1];
/* L47: */
	_BLNK__1.nin[nneed - 1] = k;
    }
/*                                                                       TRAN177 */
/* ********READ DATA FOR STORAGE ELEMENTS                                 TRAN178 */
/*                                                                       TRAN179 */
    if (_BLNK__1.nstor > 2) {
	goto L9000;
    }
    if (_BLNK__1.nstor > 0) {
	tstrdt_();
    }
/*                                                                       TRAN182 */
/* ********SEQUENCE ELEMENT DATA                                          TRAN183 */
/*                                                                       TRAN184 */
    s_wsfe(&io___49);
    for (i__ = 1; i__ <= 20; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    slop_();
/*                                                                       TRAN187 */
/* ********CALCULATE CONSTANTS AND FLOW PARAMETERS FOR EACH ELEMENT       TRAN188 */
/*                                                                       TRAN189 */
    first_();
/*                                                                       TRAN191 */
/* ********WRITE DESCRIPTION OF RUN AND SEWER SYSTEM                      TRAN192 */
/*                                                                       TRAN193 */
    s_wsfe(&io___50);
    for (i__ = 1; i__ <= 20; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    s_wsfe(&io___51);
    do_fio(&c__1, (char *)&_BLNK__1.ne, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___52);
    e_wsfe();
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	nt = _BLNK__1.ntype[i__ - 1];
/* L48: */
	s_wsfe(&io___54);
	do_fio(&c__1, (char *)&_BLNK__1.noe[i__ - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&nt, (ftnlen)sizeof(integer));
	for (j = 1; j <= 4; ++j) {
	    do_fio(&c__1, (char *)&names_1.name__[j + (nt << 2) - 5], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&_BLNK__1.slope[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dist[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.rough[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.geom1[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.geom2[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.geom3[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.barrel[i__ - 1], (ftnlen)sizeof(real))
		;
	do_fio(&c__1, (char *)&_BLNK__1.afull[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.qfull[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.qmax[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.scf[i__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
    }
    s_wsfe(&io___55);
    do_fio(&c__1, (char *)&_BLNK__1.epsil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&niter, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       TRAN203 */
/* ********INITIALIZATION                                                 TRAN204 */
/*                                                                       TRAN205 */
    nee = _BLNK__1.ne + 1;
    i__1 = nee;
    for (k = 1; k <= i__1; ++k) {
	_BLNK__1.iold[k - 1] = 1;
	_BLNK__1.qinfil[k - 1] = 0.f;
	_BLNK__1.qdwf[k - 1] = 0.f;
	_BLNK__1.scour[k - 1] = 0.f;
	_BLNK__1.ir[k - 1] = ninput + 1;
	i__2 = _BLNK__1.npoll;
	for (l = 1; l <= i__2; ++l) {
	    _BLNK__1.wdwf[k + l * 160 - 161] = 0.f;
/* L49: */
	    _BLNK__1.pluto[k + l * 160 - 161] = 0.f;
	    for (i__ = 1; i__ <= 2; ++i__) {
		for (ii = 1; ii <= 2; ++ii) {
		    _BLNK__1.cpoll[k + (i__ + (ii + (l << 1) << 1)) * 160 - 
			    1121] = 0.f;
		    _BLNK__1.a[k + (ii + (i__ << 1)) * 160 - 481] = 0.f;
/* L50: */
		    _BLNK__1.q[k + (ii + (i__ << 1)) * 160 - 481] = 0.f;
		}
	    }
	}
    }
    qo[_BLNK__1.ne] = 0.f;
    qi[_BLNK__1.ne] = 0.f;
    _BLNK__1.ntype[_BLNK__1.ne] = 16;
    npols = _BLNK__1.npoll + 1;
    drwf_1.kday = 1;
    drwf_1.khour = 1;
    drwf_1.kmins = 0;
    _BLNK__1.time = 0.f;
    _BLNK__1.rnoff[ninput] = 0.f;
    i__2 = _BLNK__1.npoll;
    for (i__ = 1; i__ <= i__2; ++i__) {
	_BLNK__1.pluto[ninput + 1 + i__ * 160 - 161] = 0.f;
/* L51: */
	_BLNK__1.cpoll[_BLNK__1.ne + 1 + (((i__ << 1) + 2 << 1) + 2) * 160 - 
		1121] = 0.f;
    }
    for (i__ = 1; i__ <= 7; ++i__) {
	drwf_1.dvdwf[i__ - 1] = 1.f;
	drwf_1.dvbod[i__ - 1] = 1.f;
/* L52: */
	drwf_1.dvss[i__ - 1] = 1.f;
    }
    for (i__ = 1; i__ <= 24; ++i__) {
	drwf_1.hvdwf[i__ - 1] = 1.f;
	drwf_1.hvbod[i__ - 1] = 1.f;
/* L53: */
	drwf_1.hvss[i__ - 1] = 1.f;
    }
/*                                                                       TRAN241 */
/* ********INTERFACING MECHANISM FOR QUANTITY AND QUALITY OF RUNOFF       TRAN242 */
/*                                                                       TRAN243 */
    ++tapes_1.incnt;
    ++tapes_1.ioutct;
    ntrin = tapes_1.jin[tapes_1.incnt - 1];
    ntrout = tapes_1.jout[tapes_1.ioutct - 1];
/*     BYPASS TAPE OPERATIONS IF DESIRED                                 TRAN248 */
    if (ncntrl != 1) {
	goto L59;
    }
/*                                                                       TRAN250 */
/* ********READ HEADING INFORMATION ON INPUT TAPE                         TRAN251 */
/*                                                                       TRAN252 */
    al__1.aerr = 0;
    al__1.aunit = ntrin;
    f_rew(&al__1);
    io___62.ciunit = ntrin;
    s_rsue(&io___62);
    for (i__ = 1; i__ <= 40; ++i__) {
	do_uio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsue();
    io___63.ciunit = ntrin;
    s_rsue(&io___63);
    do_uio(&c__1, (char *)&ndum1, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&ninput, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.npoll, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&ndum2, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_rsue();
/*                                                                       TRAN256 */
/*     READ ELEMENT NOS. AT WHICH HYDROGRAPHS AND POLLUTOGRAPHS ARE      TRAN257 */
/*     ENTERED. THIS MUST ALSO BE THE ORDER IN WHICH HYDROGRAPH AND      TRAN258 */
/*     POLLUTOGRAPH ORDINATES APPEAR AT EACH TIME STEP.                  TRAN259 */
/*                                                                       TRAN260 */
    io___68.ciunit = ntrin;
    s_rsue(&io___68);
    i__2 = ninput;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_uio(&c__1, (char *)&_BLNK__1.norder[i__ - 1], (ftnlen)sizeof(
		integer));
    }
    e_rsue();
/*                                                                       TRAN262 */
/* ********WRITE HEADING INFORMATION ON OUTPUT TAPE                       TRAN263 */
/*                                                                       TRAN264 */
L59:
    al__1.aerr = 0;
    al__1.aunit = ntrout;
    f_rew(&al__1);
    io___69.ciunit = ntrout;
    s_wsue(&io___69);
    for (i__ = 1; i__ <= 40; ++i__) {
	do_uio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsue();
    io___70.ciunit = ntrout;
    s_wsue(&io___70);
    do_uio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nouts, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.npoll, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_wsue();
/*                                                                       TRAN268 */
/* ********READ ELEMENT NUMBERS FOR WHICH OUTPUT IS TO BE PROVIDED ON TAPETRAN269 */
/*                                                                       TRAN270 */
    s_rsfe(&io___71);
    i__2 = nouts;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_fio(&c__1, (char *)&jn[i__ - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    s_wsfe(&io___73);
    i__2 = nouts;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_fio(&c__1, (char *)&jn[i__ - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    io___74.ciunit = ntrout;
    s_wsue(&io___74);
    i__2 = nouts;
    for (_BLNK__1.n = 1; _BLNK__1.n <= i__2; ++_BLNK__1.n) {
	do_uio(&c__1, (char *)&jn[_BLNK__1.n - 1], (ftnlen)sizeof(integer));
    }
    e_wsue();
/*                                                                       TRAN274 */
    i__2 = ninput;
    for (i__ = 1; i__ <= i__2; ++i__) {
	nneed = _BLNK__1.norder[i__ - 1];
	nneed = _BLNK__1.nin[nneed - 1];
/* L60: */
	_BLNK__1.ir[nneed - 1] = i__;
    }
/*                                                                       TRAN279 */
/* ********PERFORM SCRATCH TAPE OPERATIONS                                TRAN280 */
/*                                                                       TRAN281 */
/*     READ IN ELEMENT NUMBERS FOR WHICH INPUT POLLUTOGRAPHS AND         TRAN282 */
/*     HYDROGRAPHS TO BE STORED AT ALL TIME STEPS.                       TRAN283 */
/*                                                                       TRAN284 */
    s_rsfe(&io___75);
    i__2 = nnyn;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsfe();
/*                                                                       TRAN286 */
/*     READ IN ELEMENT NUMBERS FOR WHICH OUTPUT POLLUTOGRAPHS AND        TRAN287 */
/*     HYDROGRAPHS TO BE STORED AT ALL TIME STEPS.                       TRAN288 */
/*                                                                       TRAN289 */
    s_rsfe(&io___76);
    i__2 = nnpe;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.npe[i__ - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsfe();
/*                                                                       TRAN291 */
/* ********STORE PRINT INFORMATION ON SCRATCH TAPES                       TRAN292 */
/*                                                                       TRAN293 */
    for (iii = 1; iii <= 2; ++iii) {
	ntx = tapes_1.nscrat[iii - 1];
	al__1.aerr = 0;
	al__1.aunit = ntx;
	f_rew(&al__1);
	if (iii > 1) {
	    goto L61;
	}
	io___79.ciunit = ntx;
	s_wsue(&io___79);
	do_uio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&nnyn, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&_BLNK__1.npoll, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&nnpe, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	do_uio(&c__1, (char *)&jprint, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&jplot, (ftnlen)sizeof(integer));
	e_wsue();
	io___80.ciunit = ntx;
	s_wsue(&io___80);
	i__2 = nnyn;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_uio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
		    integer));
	}
	e_wsue();
	goto L62;
L61:
	io___81.ciunit = ntx;
	s_wsue(&io___81);
	do_uio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&nnpe, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&_BLNK__1.npoll, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&nnpe, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	do_uio(&c__1, (char *)&jprint, (ftnlen)sizeof(integer));
	do_uio(&c__1, (char *)&jplot, (ftnlen)sizeof(integer));
	e_wsue();
	io___82.ciunit = ntx;
	s_wsue(&io___82);
	i__2 = nnpe;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_uio(&c__1, (char *)&_BLNK__1.npe[i__ - 1], (ftnlen)sizeof(
		    integer));
	}
	e_wsue();
L62:
	;
    }
/*                                                                       TRAN304 */
/* ********DETERMINE AVERAGE DAILY DWF AND INFILTRATION                   TRAN305 */
/*                                                                       TRAN306 */
/*     DATA IS READ FROM BOTH OF THESE SUROUTINES                        TRAN307 */
    if (ninfil == 1) {
	infil_();
    }
/*                                                                       TRAN309 */
    if (nfilth == 1) {
	filth_();
    }
/*                                                                       TRAN311 */
/* ********INITIALIZE FLOWS, AREAS, CONCENTRATIONS AND DEPOSITION         TRAN312 */
/*                                                                       TRAN313 */
    _BLNK__1.n = 0;
    dwload_(&dwdays);
/*                                                                       TRAN316 */
    inital_();
/*                                                                       TRAN318 */
/* ********BEGIN MAIN LOOPS OF PROGRAM                                    TRAN319 */
/* ********OUTER LOOP ON TIME, INNER LOOP ON ELEMENT NUMBER               TRAN320 */
/*                                                                       TRAN321 */
    i__2 = _BLNK__1.ndt;
    for (_BLNK__1.n = 1; _BLNK__1.n <= i__2; ++_BLNK__1.n) {
/*     UPDATE TIME OF DAY                                                TRAN323 */
	_BLNK__1.time += _BLNK__1.dt;
	drwf_1.kmins += (integer) _BLNK__1.dt / 60;
	if (drwf_1.kmins > 60) {
	    ++drwf_1.khour;
	}
	if (drwf_1.kmins > 60) {
	    drwf_1.kmins += -60;
	}
	if (drwf_1.khour > 24) {
	    ++drwf_1.kday;
	}
	if (drwf_1.khour > 24) {
	    drwf_1.khour = 1;
	}
	if (drwf_1.kday > 7) {
	    drwf_1.kday = 1;
	}
/*                                                                       TRAN331 */
/* ********READ INPUT TAPE AT EACH TIMESTEP                               TRAN332 */
/*                                                                       TRAN333 */
	if (ncntrl != 1) {
	    goto L63;
	}
/*     READ INPUT HYDROGRAPH AND POLLUTOGRAPH ORDINATES AT EACH TIME STEPTRAN335 */
/*                                                                       TRAN336 */
	io___83.ciunit = ntrin;
	s_rsue(&io___83);
	do_uio(&c__1, (char *)&dtim, (ftnlen)sizeof(real));
	i__1 = ninput;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    do_uio(&c__1, (char *)&_BLNK__1.rnoff[i__ - 1], (ftnlen)sizeof(
		    real));
	}
	i__3 = ninput;
	for (i__ = 1; i__ <= i__3; ++i__) {
	    i__4 = _BLNK__1.npoll;
	    for (j = 1; j <= i__4; ++j) {
		do_uio(&c__1, (char *)&_BLNK__1.pluto[i__ + j * 160 - 161], (
			ftnlen)sizeof(real));
	    }
	}
	e_rsue();
/*                                                                       TRAN339 */
L63:
/*                                                                       TRAN341 */
/* ********CONVERT INFLOW POLLUTOGRAPHS TO LBS/SEC OR MPN/SEC             TRAN342 */
/*                                                                       TRAN343 */
	i__1 = ninput;
	for (nd = 1; nd <= i__1; ++nd) {
	    i__4 = _BLNK__1.npoll;
	    for (nj = 1; nj <= i__4; ++nj) {
/* L68: */
		_BLNK__1.pluto[nd + nj * 160 - 161] /= 60.f;
	    }
	}
/*                                                                       TRAN347 */
/* ********BEGIN INNER LOOP ON ELEMENT NUMBER                             TRAN348 */
/*                                                                       TRAN349 */
	i__4 = _BLNK__1.ne;
	for (i__ = 1; i__ <= i__4; ++i__) {
/*     M=CURRENT ELEMENT NUMBER,(INTERNAL NUMBER).                       TRAN351 */
	    _BLNK__1.m = _BLNK__1.jr[i__ - 1];
/*                                                                       TRAN353 */
/*     STORE INPUT HYDROGRAPHS AND POLLUTOGRAPHS FOR DESIRED ELEMENTS    TRAN354 */
/*                                                                       TRAN355 */
	    i__1 = nnyn;
	    for (j = 1; j <= i__1; ++j) {
		if (_BLNK__1.noe[_BLNK__1.m - 1] - _BLNK__1.nyn[j - 1] != 0) {
		    goto L70;
		} else {
		    goto L69;
		}
L69:
		nneed = _BLNK__1.ir[_BLNK__1.m - 1];
		outin[j - 1] = _BLNK__1.rnoff[nneed - 1];
		i__3 = npols;
		for (jj = 2; jj <= i__3; ++jj) {
/*     CONVERT INLET POLLUTOGRAPH TO LBS/MIN OR MPN/MIN FOR PRINT ONLY   TRAN361 */
/* L81: */
		    outin[j + jj * 10 - 11] = _BLNK__1.pluto[nneed + (jj - 1) 
			    * 160 - 161] * 60.f;
		}
		goto L71;
L70:
		;
	    }
/*                                                                       TRAN365 */
L71:
	    input = _BLNK__1.m;
/*                                                                       TRAN367 */
/* ********CORRECT DWF FOR TEMPORAL VARIATIONS                            TRAN368 */
/*                                                                       TRAN369 */
/*     CORRECT SEWAGE FOR DAILY VARIATION                                TRAN370 */
/*     WDWF(INPUT,1) IS B O D IN LBS/SEC                                 TRAN371 */
/*     WDWF(INPUT,2) IS SS IN LBS/SEC                                    TRAN372 */
/*     WDWF(INPUT,3) IS COLIFORM IN MPN/SEC                              TRAN373 */
	    ddwf = _BLNK__1.qdwf[input - 1] * drwf_1.dvdwf[drwf_1.kday - 1];
	    wdwf1 = _BLNK__1.wdwf[input - 1] * drwf_1.dvbod[drwf_1.kday - 1] *
		     drwf_1.dvdwf[drwf_1.kday - 1];
	    wdwf2 = _BLNK__1.wdwf[input + 159] * drwf_1.dvss[drwf_1.kday - 1] 
		    * drwf_1.dvdwf[drwf_1.kday - 1];
	    wdwf3 = _BLNK__1.wdwf[input + 319] * 1.f * drwf_1.dvdwf[
		    drwf_1.kday - 1];
/*     CORRECT SEWAGE FOR HOURLY VARIATION                               TRAN378 */
	    dumy1 = ddwf * drwf_1.hvdwf[drwf_1.khour - 1];
	    dumy2 = wdwf1 * drwf_1.hvbod[drwf_1.khour - 1] * drwf_1.hvdwf[
		    drwf_1.khour - 1];
	    dumy3 = wdwf2 * drwf_1.hvss[drwf_1.khour - 1] * drwf_1.hvdwf[
		    drwf_1.khour - 1];
	    dumy5 = wdwf3 * drwf_1.hvcoli[drwf_1.khour - 1] * drwf_1.hvdwf[
		    drwf_1.khour - 1];
/*                                                                       TRAN383 */
/* ********SUM UPSTREAM FLOWS                                             TRAN384 */
/*                                                                       TRAN385 */
	    total = 0.f;
	    for (j = 1; j <= 3; ++j) {
		nneed = _BLNK__1.inue[_BLNK__1.m + j * 160 - 161];
		ntu = _BLNK__1.ntype[nneed - 1];
		if (ntu <= 17 || ntu >= 23) {
		    goto L79;
		}
/*     HERE IF UPSTREAM ELEMENT IS OF FLOW DIVIDER TYPE.                 TRAN391 */
		l = _BLNK__1.geom3[nneed - 1];
		qq = qo2[nneed - 1];
		if (_BLNK__1.noe[_BLNK__1.m - 1] == l) {
		    qq = qo1[nneed - 1];
		}
		total += qq;
		goto L80;
L79:
		total += qo[nneed - 1];
L80:
		;
	    }
/*                                                                       TRAN399 */
/* ********SURCHARGE ROUTINE                                              TRAN400 */
/*                                                                       TRAN401 */
	    _BLNK__1.kfull = 2;
	    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	    k = tables_1.klass[nt - 1];
	    switch (k) {
		case 1:  goto L90;
		case 2:  goto L90;
		case 3:  goto L110;
	    }
/*     IF ELEMENT IS A CONDUIT,CHECK FOR SURCHARGING.                    TRAN406 */
L90:
	    qi[_BLNK__1.m - 1] = total / _BLNK__1.barrel[_BLNK__1.m - 1];
	    qi[_BLNK__1.m - 1] += _BLNK__1.qinfil[_BLNK__1.m - 1];
	    if (qi[_BLNK__1.m - 1] <= _BLNK__1.qmax[_BLNK__1.m - 1]) {
		goto L95;
	    }
/*     STORE SURCHARGE IN UPSTREAM ELEMENT.                              TRAN409 */
/*     SURCHARGING CONDUIT IS ASSUMED TO HAVE MANHOLE AT UPSTREAM END.   TRAN410 */
/*     ASSUME ELEMENT WILL FLOW FULL AT UPSTREAM END.                    TRAN411 */
	    _BLNK__1.qfull[_BLNK__1.m - 1] = _BLNK__1.p1[_BLNK__1.m - 1] * 
		    sqrt(_BLNK__1.slope[_BLNK__1.m - 1]);
	    nneed = _BLNK__1.inue[_BLNK__1.m - 1];
	    surge2[nneed - 1] = (qi[_BLNK__1.m - 1] - _BLNK__1.qfull[
		    _BLNK__1.m - 1]) * _BLNK__1.dt * _BLNK__1.barrel[
		    _BLNK__1.m - 1];
	    s_wsfe(&io___101);
	    do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&_BLNK__1.n, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)
		    sizeof(integer));
	    do_fio(&c__1, (char *)&surge2[nneed - 1], (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&_BLNK__1.nue[_BLNK__1.m - 1], (ftnlen)
		    sizeof(integer));
	    e_wsfe();
	    qi[_BLNK__1.m - 1] = _BLNK__1.qfull[_BLNK__1.m - 1];
	    _BLNK__1.kfull = 1;
	    _BLNK__1.iter = 0;
	    goto L115;
/*     NO LONGER UPSTREAM SURCHARGE.                                     TRAN420 */
L95:
	    nneed = _BLNK__1.inue[_BLNK__1.m - 1];
	    surge2[nneed - 1] = 0.f;
	    _BLNK__1.iter = niter;
	    goto L115;
/*                                                                       TRAN425 */
/* ********SUM INFLOWS TO NON-CONDUITS.                                   TRAN426 */
/*                                                                       TRAN427 */
L110:
	    nneed = _BLNK__1.ir[_BLNK__1.m - 1];
	    qi[_BLNK__1.m - 1] = total + _BLNK__1.rnoff[nneed - 1] + surge2[
		    _BLNK__1.m - 1] / _BLNK__1.dt + dumy1;
	    if (qi[_BLNK__1.m - 1] < 0.f) {
		qi[_BLNK__1.m - 1] = 0.f;
	    }
	    _BLNK__1.iter = 0;
/*                                                                       TRAN432 */
/* ********ROUTE FLOW THROUGH ELEMENT                                     TRAN433 */
/*                                                                       TRAN434 */
L115:
	    route_(&niter);
	    if (nt == 19) {
		goto L116;
	    }
	    ++_BLNK__1.iter;
	    if (_BLNK__1.iter > niter) {
		goto L115;
	    }
/*                                                                       TRAN439 */
/* ********MULTIPLY FLOW BY NUMBER OF BARRELS                             TRAN440 */
/*                                                                       TRAN441 */
L116:
	    qi[_BLNK__1.m - 1] *= _BLNK__1.barrel[_BLNK__1.m - 1];
	    qo[_BLNK__1.m - 1] *= _BLNK__1.barrel[_BLNK__1.m - 1];
	    if (nt == 19) {
		goto L6600;
	    }
/*     IF(M.NE.115) GO TO 1010                                           KINGTEMP */
/*     RATIO=A(M,2,2)/AFULL(M)                                           KINGTEMP */
/*     FLODEP(N)=DEPTH(RATIO)*GEOM1(M)                                   KINGTEMP */
/* 1010 CONTINUE                                                          KINGTEMP */
/*                                                                       TRAN445 */
/* ********ROUTE QUALITY PARAMETERS THROUGH ELEMENT                       TRAN446 */
/*                                                                       TRAN447 */
	    qual_(&dumy2, &dumy3, &c_b219, &dumy5);
/*                                                                       TRAN449 */
/* ********STORE DESIRED OUTFLOWS TO BE GENERATED ONTO OUTPUT TAPE        TRAN450 */
/*                                                                       TRAN451 */
L6600:
	    i__1 = nouts;
	    for (j = 1; j <= i__1; ++j) {
		if (_BLNK__1.noe[_BLNK__1.m - 1] - jn[j - 1] != 0) {
		    goto L6666;
		} else {
		    goto L6610;
		}
L6610:
		outtap[j - 1] = qo[_BLNK__1.m - 1];
		i__3 = npols;
		for (jj = 2; jj <= i__3; ++jj) {
/*     CONVERT POLLUTOGRAPHS TO LBS/MIN OR MPN/MIN FOR INTERFACING       TRAN456 */
/* L6620: */
		    outtap[j + jj * 5 - 6] = _BLNK__1.cpoll[_BLNK__1.m + (((
			    jj - 1 << 1) + 2 << 1) + 2) * 160 - 1121] * qo[
			    _BLNK__1.m - 1] * 60.f;
		}
		goto L117;
L6666:
		;
	    }
/*                                                                       TRAN460 */
/* ********STORE DESIRED OUTFLOWS TO BE GENERATED ON SCRATCH TAPE         TRAN461 */
/*        FOR PRINTING PURPOSES                                          TRAN462 */
/*                                                                       TRAN463 */
L117:
	    i__1 = nnpe;
	    for (j = 1; j <= i__1; ++j) {
		if (_BLNK__1.noe[_BLNK__1.m - 1] - _BLNK__1.npe[j - 1] != 0) {
		    goto L124;
		} else {
		    goto L120;
		}
L120:
		out[j - 1] = qo[_BLNK__1.m - 1];
		i__3 = npols;
		for (jj = 2; jj <= i__3; ++jj) {
/*     CONVERT OUTFLOW POLLUTOGRAPH TO LBS/MIN OR MPN/MIN FOR PRINT ONLY TRAN468 */
/* L118: */
		    out[j + jj * 10 - 11] = _BLNK__1.cpoll[_BLNK__1.m + (((jj 
			    - 1 << 1) + 2 << 1) + 2) * 160 - 1121] * qo[
			    _BLNK__1.m - 1] * 60.f;
		}
		goto L125;
L124:
		;
	    }
/*                                                                       TRAN472 */
/* ********REPLACE VALUES AT OLD TIME STEP BY VALUES AT NEW ONE           TRAN473 */
/*                                                                       TRAN474 */
L125:
	    _BLNK__1.a[_BLNK__1.m - 1] = _BLNK__1.a[_BLNK__1.m + 319];
	    _BLNK__1.a[_BLNK__1.m + 159] = _BLNK__1.a[_BLNK__1.m + 479];
	    i__1 = _BLNK__1.npoll;
	    for (ip = 1; ip <= i__1; ++ip) {
		_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 1 << 1) + 1) * 160 
			- 1121] = _BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 
			<< 1) + 1) * 160 - 1121];
/* L126: */
		_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 1 << 1) + 2) * 160 
			- 1121] = _BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 
			<< 1) + 2) * 160 - 1121];
	    }
	    _BLNK__1.q[_BLNK__1.m - 1] = _BLNK__1.q[_BLNK__1.m + 319] / 
		    _BLNK__1.barrel[_BLNK__1.m - 1];
/* L150: */
	    _BLNK__1.q[_BLNK__1.m + 159] = _BLNK__1.q[_BLNK__1.m + 479] / 
		    _BLNK__1.barrel[_BLNK__1.m - 1];
	}
/*                                                                       TRAN482 */
/* ********STORE DESIRED INPUT HYDROGRAPHS AND POLLUTOGRAPHS ON SCRATCH   TRAN483 */
/*        TAPE.                                                          TRAN484 */
	ntx = tapes_1.nscrat[0];
	i__4 = nnyn;
	for (i__ = 1; i__ <= i__4; ++i__) {
/* L140: */
	    io___105.ciunit = ntx;
	    s_wsue(&io___105);
	    i__1 = npols;
	    for (j = 1; j <= i__1; ++j) {
		do_uio(&c__1, (char *)&outin[i__ + j * 10 - 11], (ftnlen)
			sizeof(real));
	    }
	    e_wsue();
	}
/*                                                                       TRAN488 */
/* ********STORE DESIRED OUTPUT HYROGRAPHS AND POLLUTOGRAPHS ON SCRATCH   TRAN489 */
/*        TAPE.                                                          TRAN490 */
	ntx = tapes_1.nscrat[1];
	i__1 = nnpe;
	for (i__ = 1; i__ <= i__1; ++i__) {
/* L155: */
	    io___106.ciunit = ntx;
	    s_wsue(&io___106);
	    i__4 = npols;
	    for (j = 1; j <= i__4; ++j) {
		do_uio(&c__1, (char *)&out[i__ + j * 10 - 11], (ftnlen)sizeof(
			real));
	    }
	    e_wsue();
	}
/*                                                                       TRAN494 */
/* ********GENERATE OUTPUT TAPE TO BE USED BY INTERFACING MODEL           TRAN495 */
/*                                                                       TRAN496 */
	timx = _BLNK__1.time + tzero;
	io___108.ciunit = ntrout;
	s_wsue(&io___108);
	do_uio(&c__1, (char *)&timx, (ftnlen)sizeof(real));
	i__4 = nouts;
	for (j = 1; j <= i__4; ++j) {
	    do_uio(&c__1, (char *)&outtap[j - 1], (ftnlen)sizeof(real));
	}
	i__1 = nouts;
	for (j = 1; j <= i__1; ++j) {
	    i__3 = npols;
	    for (kk = 2; kk <= i__3; ++kk) {
		do_uio(&c__1, (char *)&outtap[j + kk * 5 - 6], (ftnlen)sizeof(
			real));
	    }
	}
	e_wsue();
/*                                                                       TRAN499 */
	if (_BLNK__1.nprint < 2) {
	    goto L200;
	}
	s_wsfe(&io___110);
	e_wsfe();
	s_wsfe(&io___111);
	do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
	i__4 = _BLNK__1.ne;
	for (j = 1; j <= i__4; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.qfull[j - 1], (ftnlen)sizeof(real)
		    );
	}
	e_wsfe();
L200:
	;
    }
/*                                                                       TRAN504 */
/* ********PRINT FINAL SOLIDS DEPOSITION                                  TRAN505 */
/*                                                                       TRAN506 */
    s_wsfe(&io___112);
    e_wsfe();
    s_wsfe(&io___113);
    e_wsfe();
    i__2 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__2; ++i__) {
	_BLNK__1.m = _BLNK__1.jr[i__ - 1];
	nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	if (tables_1.klass[nt - 1] > 2) {
	    goto L333;
	}
	s_wsfe(&io___114);
	do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&_BLNK__1.scour[_BLNK__1.m - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
L333:
	;
    }
/*  THE FOLLOWING WRITE STATEMENTS ARE TO WRITE THE FLOW DEPTH FOR       KINGTEMP */
/*  ELEMENT 115 OF KINGMAN LAKE AREA.                                    KINGTEMP */
/*     WRITE(06,1000)                                                    KINGTEMP */
/* 1000 FORMAT('1','DEPTH OF FLOW FOR ELEMENT 115 (DOWNSTREAM) FOR EACH TIKINGTEMP */
/*    *MESTEP'//' ','STEP     1         2        3         4         5   KINGTEMP */
/*    *       6         7         8         9        10'//)              KINGTEMP */
/*     WRITE(06,1001)(FLODEP(I),I=1,NDT)                                 KINGTEMP */
/* 1001 FORMAT(' ',10F10.1)                                               KINGTEMP */
/*     WRITE(06,1002)                                                    KINGTEMP */
/* 1002 FORMAT('1')                                                       KINGTEMP */
/*                                                                       TRAN515 */
/* ********PRINT HEADINGS                                                 TRAN516 */
/*                                                                       TRAN517 */
    s_wsfe(&io___115);
    for (i__ = 1; i__ <= 20; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    s_wsfe(&io___116);
    do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___117);
    i__2 = ninput;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.norder[i__ - 1], (ftnlen)sizeof(
		integer));
    }
    e_wsfe();
/*                                                                       TRAN521 */
/* ********PRINT TOTAL HYDROGRAPHS AND POLLUTOGRAPHS FOR DESIRED ELEMENTS TRAN522 */
/*                                                                       TRAN523 */
    if (jprint != 1) {
	goto L170;
    }
    print_();
/*                                                                       TRAN526 */
L170:
/*                                                                       TRAN528 */
    tstcst_();
    goto L9999;
/* -------------------ERROR MESSAGES-----------------------------------   TRAN531 */
L9000:
    s_wsfe(&io___118);
    do_fio(&c__1, (char *)&_BLNK__1.nstor, (ftnlen)sizeof(integer));
    e_wsfe();
L9999:
    return 0;
/*                                                                       TRAN536 */
/* ********FORMAT STATEMENTS                                              TRAN537 */
/*                                                                       TRAN538 */
/* L911: */
/* L912: */
/* L921: */
/* L922: */
/* L923: */
/* L924: */
/* L926: */
/* L950: */
/* L955: */
/* L983: */
} /* trans_ */

#undef surge2
#undef surge1
#undef well2
#undef well1
#undef pump
#undef qo2
#undef qo1
#undef qo
#undef qi


