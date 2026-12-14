/* SFQUAL.f -- translated by f2c (version 20200916).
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
    real tarea, time, time2, ri, rloss, sumr, sumi, sumoff, sumst;
    integer nshed, ning, knum[160], input[160];
    real asub[160], gutter[160];
    integer kland[160];
    real totdd[160], remdd[160], po[160], runcfs[320]	/* was [2][160] */, 
	    avgflo[160], pop[160], popss[160], cbsum[160], cblbs[320]	/* 
	    was [2][160] */, cbinc[160], cbastm[160], atot[160], c__[160], 
	    sfcoli[160];
    integer ikount[160];
    real ccoli[160], tccoli[160];
    integer jn[160];
    real runtmp[160];
    integer ipoint[160];
    real bod[160], ss[160], title[40], tpopss[160], tcbinc[160], tcbast[160], 
	    tpop[160];
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__1 = 1;
static integer c__40 = 40;
static doublereal c_b101 = .5;
static doublereal c_b102 = 1.1;

/* Subroutine */ int sfqual_(void)
{
    /* Initialized data */

    static integer nqual = 3;

    /* Format strings */
    static char fmt_200[] = "(2i5,f5.0,4i5)";
    static char fmt_601[] = "(\0021NUMBER OF SUBAREAS, KTNUM =\002,i4,/\002 "
	    "NUMBER OF INLETS,  NINLTS =\002,i4,/\002 TIME INTERVAL (MIN),   "
	    "DT =\002,f6.2,/\002 STORM START TIME (HR:MIN) =\002,i3,\002:\002"
	    ",i2)";
    static char fmt_201[] = "(2f10.0,i5)";
    static char fmt_602[] = "(\0020DRYDAY =\002,f10.0,\002, CLFREQ=\002,f10."
	    "0,\002, NOPASS =\002,i5)";
    static char fmt_210[] = "(3f10.0)";
    static char fmt_603[] = "(\0020AVERAGE NO.  CB/ACRE,    CBDEN=\002,f10.0"
	    ",/\002 CB CONTENTS BOD (MG/L), CBBOD =\002,f10.0,/\002 CB STORED"
	    " VOLUME (GAL), CBVOL =\002,f10.0)";
    static char fmt_778[] = "(\0020KNUM/INPUT/KLAND    ASUB    GUTTER\002)";
    static char fmt_202[] = "(3i5,2f10.2)";
    static char fmt_779[] = "(\0021  TIME\002,9x,\002RUNOFF IN CFS AT SELECT"
	    "ED POINTS          BOD AT SELECTED POINTS                SUSPEND"
	    "ED SOLIDS AT SELECTED POINTS\002)";
    static char fmt_780[] = "(\002 \002,6x,12i10)";
    static char fmt_7093[] = "(\002 \002,f8.0,12f10.2)";
    static char fmt_614[] = "(\0021\002,10x,\002TOTAL QUANTITIES TRANSFERRED"
	    " TO THE SEWER FROM THE INDICATED AREAS DURING\002,i4,\002 TIME S"
	    "TEPS\002,//)";
    static char fmt_630[] = "(\0020\002,t20,\002 KLAND\002,t38,\002TYPE OF L"
	    "AND USE\002/\002 \002,t20,\002--------\002,t32,\002-------------"
	    "--------------\002/\0020\002,t23,\0021\002,t33,\002SINGLE FAMILY"
	    " RESIDENTIAL\002/\0020\002,t23,\0022\002,t33,\002MULTI-FAMILY RE"
	    "SIDENTIAL\002/\0020\002,t23,\0023\002,t33,\002COMMERCIAL\002/"
	    "\0020\002,t23,\0024\002,t33,\002INDUSTRIAL\002/\0020\002,t23,"
	    "\0025\002,t33,\002UNDEVELOPED OR PARKLAND\002,////)";
    static char fmt_605[] = "(\002 \002,t89,\002A M O U N T    T R A N S F E"
	    " R R E D\002/\002 \002,t82,\002---------------------------------"
	    "-----------------\002/\002 \002,t124,\002AVERAGE\002/\002 \002,t"
	    "54,\002BOD PRIOR TO STORM, LBS.\002,t83,\002SUSPENDED\002,t123"
	    ",\002COLIFORM\002/\002 \002,t9,\002LAND\002,t40,\002DUST & DIR"
	    "T\002,t52,\002------------------------------\002,t84,\002SOLID"
	    "S\002,t95,\002F I V E  D A Y  B O D\002,t125,\002CONC.\002/\002"
	    " \002,t9,\002USE\002,t19,\002AREA\002,t26,\002GUTTER LENGTH  PRI"
	    "OR TO\002,t65,\002NON-\002,t76,\002IN\002,t84,\002(POPSS)   (CBI"
	    "NC) + (POP)  = (CBASTM)   (CCOLI)\002/\002 \002,t2,\002INPUT (KL"
	    "AND)  ACRES   HUNDRED FEET   STORM, LBS.   SOLUBLE   SOLUBLE CAT"
	    "CHBASIN  POUNDS   POUNDS    POUNDS    POUNDS    MPN/100ML\002"
	    "/\002 \002,\002-------------------------------------------------"
	    "----------------------------------------------------------------"
	    "------------------\002/)";
    static char fmt_209[] = "(\0021\002/10x,\002TOTAL QUANTITIES REMOVED FRO"
	    "M THE AREA SERVING INPUT NO. \002,i3,\002,\002/32x,\002DURING"
	    " \002,i3,\002 TIME STEPS\002//)";
    static char fmt_631[] = "(\002 \002,i5,i7,t17,f8.2,t25,f11.2,t39,f11.2,t"
	    "52,f8.2,t62,f8.2,t72,f8.2)";
    static char fmt_610[] = "(\0020\002,19x,\002SUSPENDED SOLIDS\002,6x,\002"
	    "FIVE-DAY BIOCHEMICAL OXYGEN DEMAND\002,5x,\002COLIFORM CONC.\002/"
	    "\002 \002,1x,\002TIME\002,4x,\002RUNCFS\002,3x,\002(POPSS)\002,2"
	    "x,\002(CONCSS)\002,3x,\002(CBINC)\002,1x,\002+\002,3x,\002(POP"
	    ")\002,1x,\002=  (CBASTM)   (CONBOD)\002,8x,\002(CCOLI)\002/\002"
	    " \002,12x,\002CFS\002,4x,\002LBS/DT\002,6x,\002MG/L\002,4x,\002L"
	    "BS/DT\002,4x,\002LBS/DT\002,4x,\002LBS/DT\002,6x,\002MG/L\002,7x,"
	    "\002MPN/100ML\002)";
    static char fmt_208[] = "(\002 \002,i2,\002:\002,i2,7f10.2,1pe10.2)";
    static char fmt_611[] = "(\0020\002,\002 POUNDS REMOVED\002,f10.2,10x,3f"
	    "10.2)";
    static char fmt_612[] = "(\002 \002,i5,i7,t17,f8.2,t25,f11.2,t39,f11.2,t"
	    "52,f8.2,t62,f8.2,t72,f8.2,t82,f9.2,t92,f8.2,t102,f8.2,t112,f8.2,"
	    "t122,1pe9.2/\002 \002,t82,0pf8.1,\002 %\002,f7.1,\002 % \002,f7."
	    "1,\002 % \002,f7.1,\002 % \002/)";
    static char fmt_616[] = "(\002 \002,\002--------------------------------"
	    "----------------------------------------------------------------"
	    "------------------------------------\002/\0020\002,5x,\002TOTAL "
	    "TRANSFERRED FROM ALL INLET AREAS DURING \002,i3,\002 TIMESTEP"
	    "S\002,t82,f9.2,t92,f8.2,t102,f8.2,t112,f8.2,/\002 \002,5x,\002EN"
	    "DING AT \002,f4.1,\002 HRS., \002,i1,\002 DAY(S) LATER\002,t82,f"
	    "8.1,\002 %\002,f7.1,\002 % \002,f7.1,\002 % \002,f7.1,\002 % "
	    "\002,///)";
    static char fmt_211[] = "(\0021\002)";

    /* System generated locals */
    integer i__1, i__2, i__3;
    real r__1;
    doublereal d__1, d__2;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     f_rew(alist *), s_wsfe(cilist *), e_wsfe(void);
    double sqrt(doublereal), pow_ri(real *, integer *);
    integer s_rsue(cilist *), do_uio(integer *, char *, ftnlen), e_rsue(void);
    /* Subroutine */ int s_stop(char *, ftnlen);
    integer s_wsue(cilist *), e_wsue(void);
    double exp(doublereal), pow_dd(doublereal *, doublereal *);

    /* Local variables */
    static real a, b, d__, e, f;
    static integer i__, j, k, n;
    static real p, t, dd;
    static integer ia, ik, kk, jj;
    static real dt, gs;
    static integer jk, ll, kl, mm, jkl, new__;
    static real ert, tgs, reff, pocb, tbod;
    static integer nold, imin, kmin;
    static real tsec;
    static integer inpt, nout;
    static real conv2, skip1, skip2, skip3, skip4, skip5, skip6, skip7, cbbod,
	     cbden, clean, sfbod, avail, drain, poocb, cbnum, cbvol, bodns, 
	    tsmbd, sumdd, sumcb, times;
    static integer kskip, iskip, ihour, khour;
    static real tmins;
    static integer ktnum, kount;
    static real tzero, ttpop, cbcent;
    static integer nclean;
    static real conbod, pcntcb, pctbod, clfreq, ttcbnc, tpcbod, tpctbd, 
	    tpctcb, endtim, concss, sumbod, dryday, conver, runoff;
    static integer ifprnt, nopass;
    static real ttcbst, tsumdd;
    static integer ninlts, nprint, ktstep, ntstep, mkount;
    static real tsumcb;
    static integer nustep;
    static real pcntss, tpctss, tptbod;
    static integer nexday;
    static real ttppss;

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 5, 0, fmt_200, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___12 = { 0, 5, 0, fmt_201, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___20 = { 0, 5, 0, fmt_210, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_778, 0 };
    static cilist io___28 = { 0, 5, 0, fmt_202, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_202, 0 };
    static cilist io___43 = { 0, 0, 0, 0, 0 };
    static cilist io___48 = { 0, 0, 0, 0, 0 };
    static cilist io___49 = { 0, 0, 0, 0, 0 };
    static cilist io___51 = { 0, 0, 0, 0, 0 };
    static cilist io___52 = { 0, 0, 0, 0, 0 };
    static cilist io___53 = { 0, 6, 0, fmt_779, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_780, 0 };
    static cilist io___62 = { 0, 0, 0, 0, 0 };
    static cilist io___78 = { 0, 0, 0, 0, 0 };
    static cilist io___79 = { 0, 0, 0, 0, 0 };
    static cilist io___80 = { 0, 6, 0, fmt_7093, 0 };
    static cilist io___92 = { 0, 6, 0, fmt_614, 0 };
    static cilist io___93 = { 0, 6, 0, fmt_630, 0 };
    static cilist io___94 = { 0, 6, 0, fmt_605, 0 };
    static cilist io___98 = { 0, 6, 0, fmt_209, 0 };
    static cilist io___100 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___101 = { 0, 6, 0, fmt_610, 0 };
    static cilist io___105 = { 0, 0, 0, 0, 0 };
    static cilist io___115 = { 0, 0, 0, 0, 0 };
    static cilist io___116 = { 0, 0, 0, 0, 0 };
    static cilist io___119 = { 0, 6, 0, fmt_208, 0 };
    static cilist io___120 = { 0, 6, 0, fmt_611, 0 };
    static cilist io___125 = { 0, 6, 0, fmt_612, 0 };
    static cilist io___132 = { 0, 6, 0, fmt_616, 0 };
    static cilist io___133 = { 0, 6, 0, fmt_211, 0 };


/* ===========METCALF & EDDY ENGINEERS' SURFACE QUALITY MODEL============ SFQU  2 */
/*                                                                       SFQU  3 */
/*  READ NUMBER OF SUBAREAS , TIME INTERVAL IN MINUTES, AND STARTING TIMESFQU 19 */
/*     OF STORM.                                                         SFQU 20 */
    s_rsfe(&io___2);
    do_fio(&c__1, (char *)&ktnum, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ninlts, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&dt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&khour, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&kmin, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ntstep, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nprint, (ftnlen)sizeof(integer));
    e_rsfe();
    ifprnt = tapes_1.nscrat[2];
    al__1.aerr = 0;
    al__1.aunit = ifprnt;
    f_rew(&al__1);
    s_wsfe(&io___11);
    do_fio(&c__1, (char *)&ktnum, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ninlts, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&dt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&khour, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&kmin, (ftnlen)sizeof(integer));
    e_wsfe();
/*  READ IN DATA FOR ESTIMATING AVAILABLE BOD AND DUST AND DIRT          SFQU 30 */
    s_rsfe(&io___12);
    do_fio(&c__1, (char *)&dryday, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&clfreq, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nopass, (ftnlen)sizeof(integer));
    e_rsfe();
    s_wsfe(&io___16);
    do_fio(&c__1, (char *)&dryday, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&clfreq, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nopass, (ftnlen)sizeof(integer));
    e_wsfe();
    if (dryday - clfreq <= 0.f) {
	goto L10;
    } else {
	goto L11;
    }
L11:
    clean = dryday / clfreq;
    nclean = clean;
    if ((i__1 = nopass - 2) < 0) {
	goto L13;
    } else if (i__1 == 0) {
	goto L14;
    } else {
	goto L15;
    }
L13:
    if (clfreq > 15.f) {
	reff = .6f;
    }
    if (clfreq <= 15.f) {
	reff = .7f;
    }
    if (clfreq <= 7.f) {
	reff = .75f;
    }
    goto L10;
L14:
    if (clfreq > 15.f) {
	reff = .88f;
    }
    if (clfreq <= 15.f) {
	reff = .92f;
    }
    if (clfreq <= 7.f) {
	reff = .95f;
    }
    goto L10;
L15:
    reff = .98f;
L10:
/*  CATCHBASIN CONTRIBUTIONS                                             SFQU 50 */
/*  READ CB DENSITY (AVE NO PER ACRE), CONCENTRATION OF BOD IN MG/L      SFQU 51 */
/*     AND STORED VOLUME OF LIQUID IN GALLONS                            SFQU 52 */
    s_rsfe(&io___20);
    do_fio(&c__1, (char *)&cbden, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cbbod, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cbvol, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&cbden, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cbbod, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cbvol, (ftnlen)sizeof(real));
    e_wsfe();
    if (cbden == 0.f) {
	goto L19;
    }
    poocb = cbvol * cbbod * 8.34f / 1e6f;
/*  POOCB=LBS BOD AVAIL IN EACH CB AT START OF STORM                     SFQU 61 */
/*  CB'S ARE EXPECTED TO HAVE A CONSTANT CONCENTRATION REGARDLESS OF     SFQU 62 */
/*  LAND USE                                                             SFQU 63 */
/*     IF DRYDAY IS GREATER THAN 1.0                                     SFQU 64 */
    if (dryday >= 1.f) {
	goto L19;
    }
    poocb = sqrt(dryday) * poocb;
L19:
/*                                                                       SFQU 68 */
/*                                                                       SFQU 69 */
    s_wsfe(&io___26);
    e_wsfe();
    i__1 = ktnum;
    for (k = 1; k <= i__1; ++k) {
	s_rsfe(&io___28);
	do_fio(&c__1, (char *)&_BLNK__1.knum[k - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.input[k - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&_BLNK__1.kland[k - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&_BLNK__1.asub[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.gutter[k - 1], (ftnlen)sizeof(real));
	e_rsfe();
	s_wsfe(&io___29);
	do_fio(&c__1, (char *)&_BLNK__1.knum[k - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.input[k - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&_BLNK__1.kland[k - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&_BLNK__1.asub[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.gutter[k - 1], (ftnlen)sizeof(real));
	e_wsfe();
/*  GUTTER EQUALS GUTTER LENGTH IN 100'S OF FEET. DD=DUST AND DIRT       SFQU 76 */
/*     ACCUMULATION PER DAY. FACTORS ARE FROM CHICAGO APWA STUDY.        SFQU 77 */
	if (_BLNK__1.kland[k - 1] == 1) {
	    dd = _BLNK__1.gutter[k - 1] * .7f;
	}
	if (_BLNK__1.kland[k - 1] == 2) {
	    dd = _BLNK__1.gutter[k - 1] * 2.3f;
	}
	if (_BLNK__1.kland[k - 1] == 3) {
	    dd = _BLNK__1.gutter[k - 1] * 3.3f;
	}
	if (_BLNK__1.kland[k - 1] == 4) {
	    dd = _BLNK__1.gutter[k - 1] * 4.6f;
	}
	if (_BLNK__1.kland[k - 1] == 5) {
	    dd = _BLNK__1.gutter[k - 1] * 1.5f;
	}
	if (dryday - clfreq <= 0.f) {
	    goto L16;
	} else {
	    goto L17;
	}
L16:
	_BLNK__1.totdd[k - 1] = dryday * dd;
	goto L18;
/*  GS IS A FACTOR IN A GEOMETRIC SERIES                                 SFQU 86 */
/*  TGS IS THE SUM OF THIS GEOMETRIC SERIES PLUS 1.0                     SFQU 87 */
L17:
	tgs = 1.f;
	i__2 = nclean;
	for (ik = 1; ik <= i__2; ++ik) {
	    r__1 = 1.f - reff;
	    gs = pow_ri(&r__1, &ik);
	    tgs += gs;
/* L99: */
	}
	_BLNK__1.totdd[k - 1] = clfreq * dd * tgs;
/*  DRYDAYS MUST BE ADJUSTED TO ALLOW FOR CARRYOVER FOR EARLIER STORMS   SFQU 94 */
/*  TOTDD IS AVAILABLE DUST AND DIRT AT START OF STORM IN POUNDS         SFQU 95 */
/*  AVAILABLE BOD COMPUTATION FOLLOWS                                    SFQU 96 */
L18:
	if (_BLNK__1.kland[k - 1] == 1) {
	    sfbod = _BLNK__1.totdd[k - 1] * 5.f / 1e3f;
	}
	if (_BLNK__1.kland[k - 1] == 2) {
	    sfbod = _BLNK__1.totdd[k - 1] * 3.6f / 1e3f;
	}
	if (_BLNK__1.kland[k - 1] == 3) {
	    sfbod = _BLNK__1.totdd[k - 1] * 7.7f / 1e3f;
	}
	if (_BLNK__1.kland[k - 1] == 4) {
	    sfbod = _BLNK__1.totdd[k - 1] * 3.f / 1e3f;
	}
	if (_BLNK__1.kland[k - 1] == 5) {
	    sfbod = _BLNK__1.totdd[k - 1] * 5.f / 1e3f;
	}
/*  SFBOD IS AVAILABLE SOLUABLE BOD CONTAINED IN THE DUST AND DIRT AT    SFQU102 */
/*  THE START OF THE STORM ON THE SURFACE IN POUNDS.                     SFQU103 */
	_BLNK__1.po[k - 1] = sfbod;
	_BLNK__1.remdd[k - 1] = _BLNK__1.totdd[k - 1];
/*  REMDD = REMAINING DUST AND DIRT FROM PREVIOUS TIME STEP              SFQU106 */
/* L300: */
    }
    a = dt * 4e-4f;
    b = dt * .0025f;
    tmins = dt;
/*            = TIME INTERVAL IN MINUTES                                 SFQU111 */
    tsec = tmins * 60.f;
    t = tmins / 60.f;
    conver = 1e6f / (t * 3600.f * 62.4f);
    conv2 = 16992.f;
/*  CONV2 CONVERTS FLOW IN CFS TO FLOW IN 100ML/MIN                      SFQU116 */
/*                                                                       SFQU117 */
/*                                                                       SFQU118 */
    inpt = tapes_1.nscrat[0];
    al__1.aerr = 0;
    al__1.aunit = inpt;
    f_rew(&al__1);
    io___43.ciunit = inpt;
    s_rsue(&io___43);
    do_uio(&c__1, (char *)&_BLNK__1.now, (ftnlen)sizeof(integer));
    i__1 = _BLNK__1.now;
    for (n = 1; n <= i__1; ++n) {
	do_uio(&c__1, (char *)&_BLNK__1.jn[n - 1], (ftnlen)sizeof(integer));
    }
    e_rsue();
    if (_BLNK__1.now != ninlts) {
	s_stop("", (ftnlen)0);
    }
    i__1 = ninlts;
    for (n = 1; n <= i__1; ++n) {
	_BLNK__1.tpop[n - 1] = 0.f;
	_BLNK__1.tpopss[n - 1] = 0.f;
	_BLNK__1.tcbast[n - 1] = 0.f;
	_BLNK__1.tcbinc[n - 1] = 0.f;
	j = 1;
	i__2 = ktnum;
	for (k = 1; k <= i__2; ++k) {
	    _BLNK__1.ccoli[k - 1] = 0.f;
	    _BLNK__1.tccoli[k - 1] = 0.f;
	    _BLNK__1.ikount[k - 1] = 0;
	    if (_BLNK__1.jn[n - 1] - _BLNK__1.input[k - 1] != 0) {
		goto L1240;
	    } else {
		goto L1250;
	    }
L1240:
	    if (k == ktnum) {
		goto L1245;
	    }
	    if (_BLNK__1.input[k] != _BLNK__1.input[k - 1]) {
		++j;
	    }
L1245:
	    ;
	}
L1250:
	_BLNK__1.ipoint[n - 1] = j;
/* L1260: */
    }
    j = 1;
    i__1 = ktnum;
    for (k = 1; k <= i__1; ++k) {
	_BLNK__1.jn[j - 1] = _BLNK__1.input[k - 1];
	if (k == ktnum) {
	    goto L1270;
	}
	if (_BLNK__1.input[k] != _BLNK__1.input[k - 1]) {
	    ++j;
	}
L1270:
	;
    }
    tzero = 0.f;
    tzero = (real) khour * 3600.f + (real) kmin * 60.f;
    nout = tapes_1.jout[tapes_1.ioutct - 1];
    al__1.aerr = 0;
    al__1.aunit = nout;
    f_rew(&al__1);
    _BLNK__1.time = tzero;
    io___48.ciunit = nout;
    s_rsue(&io___48);
    do_uio(&c__40, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    e_rsue();
    al__1.aerr = 0;
    al__1.aunit = nout;
    f_rew(&al__1);
    io___49.ciunit = nout;
    s_wsue(&io___49);
    for (i__ = 1; i__ <= 40; ++i__) {
	do_uio(&c__1, (char *)&_BLNK__1.title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsue();
    io___51.ciunit = nout;
    s_wsue(&io___51);
    do_uio(&c__1, (char *)&ntstep, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&ninlts, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nqual, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tsec, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.tarea, (ftnlen)sizeof(real));
    e_wsue();
    io___52.ciunit = nout;
    s_wsue(&io___52);
    i__1 = ninlts;
    for (k = 1; k <= i__1; ++k) {
	do_uio(&c__1, (char *)&_BLNK__1.jn[k - 1], (ftnlen)sizeof(integer));
    }
    e_wsue();
    s_wsfe(&io___53);
    e_wsfe();
    s_wsfe(&io___54);
    for (kk = 1; kk <= 3; ++kk) {
	for (ia = 1; ia <= 4; ++ia) {
	    do_fio(&c__1, (char *)&_BLNK__1.jn[ia - 1], (ftnlen)sizeof(
		    integer));
	}
    }
    e_wsfe();
    nold = 1;
    new__ = 2;
    times = tzero;
    mkount = 0;
    i__1 = ntstep;
    for (ktstep = 1; ktstep <= i__1; ++ktstep) {
	++mkount;
	if (mkount > nprint) {
	    mkount = 1;
	}
	times += tsec;
	j = 1;
/*  READ RUNOFF VALUES AT INCREMENTS =DT                                 SFQU170 */
	io___62.ciunit = inpt;
	s_rsue(&io___62);
	i__2 = ninlts;
	for (n = 1; n <= i__2; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.runtmp[n - 1], (ftnlen)sizeof(
		    real));
	}
	e_rsue();
	i__2 = ninlts;
	for (n = 1; n <= i__2; ++n) {
	    k = _BLNK__1.ipoint[n - 1];
/* L203: */
	    _BLNK__1.runcfs[new__ + (k << 1) - 3] = _BLNK__1.runtmp[n - 1];
	}
	i__2 = ninlts;
	for (i__ = 1; i__ <= i__2; ++i__) {
/*     CALCULATE AVERAGE RUNOFF IN TIME INTERVAL                         SFQU176 */
	    if (ktstep == 1) {
		_BLNK__1.avgflo[i__ - 1] = _BLNK__1.runcfs[new__ + (i__ << 1) 
			- 3] / 2.f;
	    }
	    if (ktstep > 1) {
		_BLNK__1.avgflo[i__ - 1] = (_BLNK__1.runcfs[nold + (i__ << 1) 
			- 3] + _BLNK__1.runcfs[new__ + (i__ << 1) - 3]) / 2.f;
	    }
	    if (ktstep == 1) {
		_BLNK__1.atot[i__ - 1] = 0.f;
	    }
	    _BLNK__1.popss[i__ - 1] = 0.f;
	    _BLNK__1.cbastm[i__ - 1] = 0.f;
	    _BLNK__1.runcfs[nold + (i__ << 1) - 3] = _BLNK__1.runcfs[new__ + (
		    i__ << 1) - 3];
/* L222: */
	}
	i__2 = ktnum;
	for (jj = 1; jj <= i__2; ++jj) {
	    _BLNK__1.sfcoli[jj - 1] = 0.f;
	    ++_BLNK__1.ikount[j - 1];
/*     ...CONVERT RUNOFF FROM CFS TO INCHES/HOUR...                      SFQU187 */
	    if (ktstep > 1) {
		goto L224;
	    }
	    jk = jj + 1;
	    for (jkl = 1; jkl <= 5; ++jkl) {
		if (_BLNK__1.atot[j - 1] == 0.f) {
		    _BLNK__1.atot[j - 1] = _BLNK__1.asub[jj - 1];
		}
		if (jk > ktnum) {
		    goto L224;
		}
		if (_BLNK__1.input[jk - 1] != _BLNK__1.input[jj - 1]) {
		    goto L224;
		}
		_BLNK__1.atot[j - 1] += _BLNK__1.asub[jk - 1];
		++jk;
/* L223: */
	    }
L224:
	    if (_BLNK__1.atot[j - 1] > 0.f) {
		goto L226;
	    }
	    runoff = 0.f;
	    goto L225;
L226:
	    runoff = _BLNK__1.avgflo[j - 1] / _BLNK__1.atot[j - 1];
L225:
	    if (ktstep == 1) {
		_BLNK__1.c__[jj - 1] = .9f;
	    }
	    if (ktstep == 1) {
		_BLNK__1.cbsum[jj - 1] = 0.f;
	    }
	    if (_BLNK__1.gutter[jj - 1] == 0.f) {
		goto L22;
	    }
	    ert = exp(runoff * -4.6f * t);
	    p = _BLNK__1.po[jj - 1] * ert;
	    if (runoff <= 0.f) {
		goto L22;
	    }
	    _BLNK__1.c__[jj - 1] -= dt * .0025f;
	    if (_BLNK__1.c__[jj - 1] < .25f) {
		_BLNK__1.c__[jj - 1] = .25f;
	    }
	    _BLNK__1.pop[jj - 1] = _BLNK__1.po[jj - 1] - p;
	    d__1 = (doublereal) runoff;
	    d__ = 2.6f - pow_dd(&d__1, &c_b101) * 1.25f;
	    if (runoff >= 1.f) {
		d__ = 1.f;
	    }
	    e = runoff * 100.f;
	    if (e > 300.f) {
		e = 300.f;
	    }
	    d__1 = (doublereal) runoff;
	    avail = pow_dd(&d__1, &c_b102) * 1.4f + .057f;
	    if (avail > .75f) {
		avail = .75f;
	    }
/*     POPSS(JJ)=AVAIL*REMDD(JJ)*(1.0-ERT)                               SFQU214 */
	    d__1 = (doublereal) e;
	    d__2 = (doublereal) d__;
	    _BLNK__1.popss[jj - 1] = _BLNK__1.asub[jj - 1] * (a * e + b * 
		    pow_dd(&d__1, &d__2)) * _BLNK__1.c__[jj - 1] * 
		    _BLNK__1.remdd[jj - 1] / _BLNK__1.totdd[jj - 1];
/*  POPSS(KTSTEP,JJ)=POUNDS OF SS REMOVED DURING TIME DT                 SFQU216 */
/*  SUBSCRIPT JJ IS SUBAREA (COMMON LAND USE) FROM WHICH SOLIDS ARE      SFQU217 */
/*  REMOVED.                                                             SFQU218 */
	    f = _BLNK__1.popss[jj - 1];
	    if (f >= _BLNK__1.c__[jj - 1] * _BLNK__1.remdd[jj - 1]) {
		_BLNK__1.popss[jj - 1] = _BLNK__1.c__[jj - 1] * 
			_BLNK__1.remdd[jj - 1];
	    }
	    if (_BLNK__1.kland[j - 1] == 1) {
		_BLNK__1.sfcoli[jj - 1] = _BLNK__1.popss[jj - 1] * 590000000 /
			 dt;
	    }
	    if (_BLNK__1.kland[j - 1] == 2) {
		_BLNK__1.sfcoli[jj - 1] = _BLNK__1.popss[jj - 1] * 1220000000 
			/ dt;
	    }
	    if (_BLNK__1.kland[j - 1] == 3) {
		_BLNK__1.sfcoli[jj - 1] = _BLNK__1.popss[jj - 1] * 770000000 /
			 dt;
	    }
	    if (_BLNK__1.kland[j - 1] >= 4) {
		_BLNK__1.sfcoli[jj - 1] = _BLNK__1.popss[jj - 1] * 454000000 /
			 dt;
	    }
/*  SFCOLI IS TOTAL COLIFORMS IN RUNOFF IN MPN/MIN                       SFQU225 */
	    _BLNK__1.ccoli[jj - 1] = _BLNK__1.sfcoli[jj - 1] / (
		    _BLNK__1.avgflo[j - 1] * conv2);
	    _BLNK__1.tccoli[jj - 1] += _BLNK__1.ccoli[jj - 1];
	    bodns = _BLNK__1.popss[jj - 1] * .05f;
	    _BLNK__1.pop[jj - 1] += bodns;
/*  CATCHBASIN CONTRIBUTIONS                                             SFQU230 */
	    if (cbden == 0.f) {
		goto L20;
	    }
	    cbnum = cbden * _BLNK__1.asub[jj - 1];
	    pocb = cbnum * poocb;
	    drain = runoff * _BLNK__1.asub[jj - 1] * tsec * 7.48f / cbnum;
/*  DRAIN = DRAINAGE IN GALLONS TO EACH CATCHBASIN                       SFQU235 */
	    _BLNK__1.cbsum[jj - 1] += drain;
	    cbcent = 1.f - exp(-_BLNK__1.cbsum[jj - 1] / (cbvol * 1.5f));
/*  CBCENT IS PERCENT OF POLLUTION REMOVED/100.                          SFQU238 */
	    _BLNK__1.cblbs[new__ + (jj << 1) - 3] = cbcent * pocb;
	    if (ktstep == 1) {
		_BLNK__1.cbinc[jj - 1] = _BLNK__1.cblbs[new__ + (jj << 1) - 3]
			;
	    }
	    if (ktstep > 1) {
		_BLNK__1.cbinc[jj - 1] = _BLNK__1.cblbs[new__ + (jj << 1) - 3]
			 - _BLNK__1.cblbs[nold + (jj << 1) - 3];
	    }
	    goto L21;
L20:
	    _BLNK__1.cbinc[jj - 1] = 0.f;
L21:
/*  PRESENT COMPUTATIONS ASSUME CBS EFFECT ONLY BOD                      SFQU245 */
/*                                                                       SFQU246 */
/*                                                                       SFQU247 */
	    goto L23;
L22:
	    _BLNK__1.pop[jj - 1] = 0.f;
	    if (ktstep > 1) {
		goto L98;
	    }
	    _BLNK__1.cblbs[new__ + (jj << 1) - 3] = 0.f;
L98:
	    _BLNK__1.popss[jj - 1] = 0.f;
	    _BLNK__1.cbinc[jj - 1] = 0.f;
	    if (ktstep == 1) {
		goto L505;
	    }
	    _BLNK__1.cblbs[new__ + (jj << 1) - 3] = _BLNK__1.cblbs[nold + (jj 
		    << 1) - 3];
L505:
	    _BLNK__1.cbsum[jj - 1] = _BLNK__1.cbsum[jj - 1];
	    goto L23;
/* L29: */
	    _BLNK__1.pop[jj - 1] = 0.f;
	    _BLNK__1.popss[jj - 1] = 0.f;
	    _BLNK__1.cbinc[jj - 1] = 0.f;
L23:
	    _BLNK__1.cblbs[nold + (jj << 1) - 3] = _BLNK__1.cblbs[new__ + (jj 
		    << 1) - 3];
	    _BLNK__1.po[jj - 1] = p;
	    _BLNK__1.remdd[jj - 1] -= _BLNK__1.popss[jj - 1];
	    _BLNK__1.cbastm[jj - 1] = _BLNK__1.cbinc[jj - 1] + _BLNK__1.pop[
		    jj - 1];
	    if (jj == 1) {
		goto L330;
	    }
	    if (_BLNK__1.input[jj - 2] == _BLNK__1.input[jj - 1]) {
		goto L332;
	    }
/*  THIS IS A NEW INLET                                                  SFQU268 */
	    _BLNK__1.popss[j - 1] = _BLNK__1.popss[jj - 1];
	    _BLNK__1.cbinc[j - 1] = _BLNK__1.cbinc[jj - 1];
	    _BLNK__1.pop[j - 1] = _BLNK__1.pop[jj - 1];
	    _BLNK__1.cbastm[j - 1] = _BLNK__1.cbastm[jj - 1];
	    _BLNK__1.sfcoli[j - 1] = _BLNK__1.sfcoli[jj - 1];
	    _BLNK__1.tccoli[j - 1] = _BLNK__1.tccoli[jj - 1];
	    _BLNK__1.ccoli[j - 1] = _BLNK__1.ccoli[jj - 1];
	    goto L330;
L332:
	    _BLNK__1.popss[j - 1] += _BLNK__1.popss[jj - 1];
	    _BLNK__1.cbinc[j - 1] += _BLNK__1.cbinc[jj - 1];
	    _BLNK__1.pop[j - 1] += _BLNK__1.pop[jj - 1];
	    _BLNK__1.cbastm[j - 1] += _BLNK__1.cbastm[jj - 1];
	    _BLNK__1.sfcoli[j - 1] += _BLNK__1.sfcoli[jj - 1];
	    _BLNK__1.tccoli[j - 1] += _BLNK__1.tccoli[jj - 1];
	    _BLNK__1.ccoli[j - 1] += _BLNK__1.ccoli[jj - 1];
L330:
	    if (ktstep == ntstep) {
		_BLNK__1.knum[j - 1] = _BLNK__1.input[jj - 1];
	    }
	    if (jj == ktnum) {
		goto L333;
	    }
	    if (_BLNK__1.input[jj] != _BLNK__1.input[jj - 1]) {
		++j;
	    }
L333:
	    ;
	}
	i__2 = ninlts;
	for (j = 1; j <= i__2; ++j) {
	    _BLNK__1.bod[j - 1] = _BLNK__1.cbastm[j - 1] / dt;
	    if (nprint == 0) {
		goto L440;
	    }
	    if (ktstep == 1) {
		goto L439;
	    }
	    if (mkount < nprint) {
		goto L440;
	    }
L439:
	    io___78.ciunit = ifprnt;
	    s_wsue(&io___78);
	    do_uio(&c__1, (char *)&_BLNK__1.runcfs[new__ + (j << 1) - 3], (
		    ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.avgflo[j - 1], (ftnlen)sizeof(
		    real));
	    do_uio(&c__1, (char *)&_BLNK__1.popss[j - 1], (ftnlen)sizeof(real)
		    );
	    do_uio(&c__1, (char *)&_BLNK__1.cbinc[j - 1], (ftnlen)sizeof(real)
		    );
	    do_uio(&c__1, (char *)&_BLNK__1.pop[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.cbastm[j - 1], (ftnlen)sizeof(
		    real));
	    do_uio(&c__1, (char *)&_BLNK__1.ccoli[j - 1], (ftnlen)sizeof(real)
		    );
	    e_wsue();
L440:
	    _BLNK__1.ss[j - 1] = _BLNK__1.popss[j - 1] / dt;
	}
	io___79.ciunit = nout;
	s_wsue(&io___79);
	do_uio(&c__1, (char *)&times, (ftnlen)sizeof(real));
	i__2 = ninlts;
	for (j = 1; j <= i__2; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.runcfs[new__ + (j << 1) - 3], (
		    ftnlen)sizeof(real));
	}
	i__3 = ninlts;
	for (j = 1; j <= i__3; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.bod[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.ss[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.sfcoli[j - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsue();
	i__2 = ninlts;
	for (j = 1; j <= i__2; ++j) {
	    _BLNK__1.tpop[j - 1] += _BLNK__1.pop[j - 1];
	    _BLNK__1.tpopss[j - 1] += _BLNK__1.popss[j - 1];
	    _BLNK__1.tcbast[j - 1] += _BLNK__1.cbastm[j - 1];
	    _BLNK__1.tcbinc[j - 1] += _BLNK__1.cbinc[j - 1];
	    _BLNK__1.bod[j - 1] *= dt;
/* L442: */
	    _BLNK__1.ss[j - 1] *= dt;
	}
	s_wsfe(&io___80);
	do_fio(&c__1, (char *)&times, (ftnlen)sizeof(real));
	for (ia = 1; ia <= 4; ++ia) {
	    do_fio(&c__1, (char *)&_BLNK__1.runcfs[new__ + (ia << 1) - 3], (
		    ftnlen)sizeof(real));
	}
	for (ia = 1; ia <= 4; ++ia) {
	    do_fio(&c__1, (char *)&_BLNK__1.bod[ia - 1], (ftnlen)sizeof(real))
		    ;
	}
	for (ia = 1; ia <= 4; ++ia) {
	    do_fio(&c__1, (char *)&_BLNK__1.ss[ia - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
/* L444: */
    }
    kskip = 0;
    ll = 1;
    kount = 0;
    ttppss = 0.f;
    ttcbnc = 0.f;
    ttpop = 0.f;
    ttcbst = 0.f;
    tsumdd = 0.f;
    tsmbd = 0.f;
    tsumcb = 0.f;
    tbod = 0.f;
    s_wsfe(&io___92);
    do_fio(&c__1, (char *)&ntstep, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___93);
    e_wsfe();
    s_wsfe(&io___94);
    e_wsfe();
    i__1 = ninlts;
    for (j = 1; j <= i__1; ++j) {
	sumdd = 0.f;
	sumbod = 0.f;
	sumcb = 0.f;
	if (nprint != 0) {
	    goto L613;
	}
	goto L615;
L613:
	s_wsfe(&io___98);
	do_fio(&c__1, (char *)&_BLNK__1.knum[j - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ntstep, (ftnlen)sizeof(integer));
	e_wsfe();
L615:
	i__2 = ktnum;
	for (kl = ll; kl <= i__2; ++kl) {
	    kk = kl;
/* L335: */
	    if (_BLNK__1.kland[kk - 1] == 1) {
		sfbod = _BLNK__1.totdd[kk - 1] * 5.f / 1e3f;
	    }
	    if (_BLNK__1.kland[kk - 1] == 2) {
		sfbod = _BLNK__1.totdd[kk - 1] * 3.6f / 1e3f;
	    }
	    if (_BLNK__1.kland[kk - 1] == 3) {
		sfbod = _BLNK__1.totdd[kk - 1] * 7.7f / 1e3f;
	    }
	    if (_BLNK__1.kland[kk - 1] == 4) {
		sfbod = _BLNK__1.totdd[kk - 1] * 3.f / 1e3f;
	    }
	    if (_BLNK__1.kland[kk - 1] == 5) {
		sfbod = _BLNK__1.totdd[kk - 1] * 5.f / 1e3f;
	    }
	    bodns = _BLNK__1.totdd[kk - 1] * .05f;
	    pocb = poocb * cbden * _BLNK__1.asub[kk - 1];
	    sumdd += _BLNK__1.totdd[kk - 1];
	    sumbod = sumbod + bodns + sfbod;
	    sumcb += pocb;
/* L341: */
	    if (kount != ktnum) {
		kount = kk + 1;
	    }
	    if (kk == ktnum) {
		goto L334;
	    }
	    if (_BLNK__1.input[kk] == _BLNK__1.input[kk - 1]) {
		s_wsfe(&io___100);
		do_fio(&c__1, (char *)&_BLNK__1.input[kk - 1], (ftnlen)sizeof(
			integer));
		do_fio(&c__1, (char *)&_BLNK__1.kland[kk - 1], (ftnlen)sizeof(
			integer));
		do_fio(&c__1, (char *)&_BLNK__1.asub[kk - 1], (ftnlen)sizeof(
			real));
		do_fio(&c__1, (char *)&_BLNK__1.gutter[kk - 1], (ftnlen)
			sizeof(real));
		do_fio(&c__1, (char *)&_BLNK__1.totdd[kk - 1], (ftnlen)sizeof(
			real));
		do_fio(&c__1, (char *)&sfbod, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&bodns, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&pocb, (ftnlen)sizeof(real));
		e_wsfe();
	    }
	    if (_BLNK__1.input[kk] != _BLNK__1.knum[j - 1]) {
		goto L340;
	    }
L334:
	    ;
	}
L340:
	ll = kount;
	if (nprint == 0) {
	    goto L660;
	}
	s_wsfe(&io___101);
	e_wsfe();
	ihour = khour;
	imin = kmin;
	al__1.aerr = 0;
	al__1.aunit = ifprnt;
	f_rew(&al__1);
	if (kskip == 0) {
	    goto L557;
	}
	i__2 = kskip;
	for (mm = 1; mm <= i__2; ++mm) {
	    io___105.ciunit = ifprnt;
	    s_rsue(&io___105);
	    do_uio(&c__1, (char *)&skip1, (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&skip2, (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&skip3, (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&skip4, (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&skip5, (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&skip6, (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&skip7, (ftnlen)sizeof(real));
	    e_rsue();
/* L556: */
	}
L557:
	iskip = ninlts - 1;
	nustep = ntstep / nprint;
	i__2 = nustep;
	for (ktstep = 1; ktstep <= i__2; ++ktstep) {
	    io___115.ciunit = ifprnt;
	    s_rsue(&io___115);
	    do_uio(&c__1, (char *)&_BLNK__1.runcfs[new__ + (j << 1) - 3], (
		    ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.avgflo[j - 1], (ftnlen)sizeof(
		    real));
	    do_uio(&c__1, (char *)&_BLNK__1.popss[j - 1], (ftnlen)sizeof(real)
		    );
	    do_uio(&c__1, (char *)&_BLNK__1.cbinc[j - 1], (ftnlen)sizeof(real)
		    );
	    do_uio(&c__1, (char *)&_BLNK__1.pop[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.cbastm[j - 1], (ftnlen)sizeof(
		    real));
	    do_uio(&c__1, (char *)&_BLNK__1.ccoli[j - 1], (ftnlen)sizeof(real)
		    );
	    e_rsue();
	    if (ktstep == nustep) {
		goto L554;
	    }
	    i__3 = iskip;
	    for (n = 1; n <= i__3; ++n) {
		io___116.ciunit = ifprnt;
		s_rsue(&io___116);
		do_uio(&c__1, (char *)&skip1, (ftnlen)sizeof(real));
		do_uio(&c__1, (char *)&skip2, (ftnlen)sizeof(real));
		do_uio(&c__1, (char *)&skip3, (ftnlen)sizeof(real));
		do_uio(&c__1, (char *)&skip4, (ftnlen)sizeof(real));
		do_uio(&c__1, (char *)&skip5, (ftnlen)sizeof(real));
		do_uio(&c__1, (char *)&skip6, (ftnlen)sizeof(real));
		do_uio(&c__1, (char *)&skip7, (ftnlen)sizeof(real));
		e_rsue();
/* L553: */
	    }
L554:
	    if (ktstep == 1) {
		goto L303;
	    }
	    imin += tmins * nprint;
	    if (imin >= 60) {
		++ihour;
	    }
	    if (imin >= 60) {
		imin += -60;
	    }
	    if (ihour >= 25) {
		ihour = 1;
	    }
L303:
	    if (_BLNK__1.avgflo[j - 1] > 0.f) {
		goto L301;
	    }
	    conbod = 0.f;
	    concss = 0.f;
	    goto L302;
L301:
	    conbod = conver * _BLNK__1.cbastm[j - 1] / _BLNK__1.avgflo[j - 1];
	    concss = conver * _BLNK__1.popss[j - 1] / _BLNK__1.avgflo[j - 1];
L302:
	    s_wsfe(&io___119);
	    do_fio(&c__1, (char *)&ihour, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&imin, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&_BLNK__1.runcfs[new__ + (j << 1) - 3], (
		    ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&_BLNK__1.popss[j - 1], (ftnlen)sizeof(real)
		    );
	    do_fio(&c__1, (char *)&concss, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&_BLNK__1.cbinc[j - 1], (ftnlen)sizeof(real)
		    );
	    do_fio(&c__1, (char *)&_BLNK__1.pop[j - 1], (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&_BLNK__1.cbastm[j - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&conbod, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&_BLNK__1.ccoli[j - 1], (ftnlen)sizeof(real)
		    );
	    e_wsfe();
	    if (ktstep != nustep) {
		goto L555;
	    }
	    s_wsfe(&io___120);
	    do_fio(&c__1, (char *)&_BLNK__1.tpopss[j - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&_BLNK__1.tcbinc[j - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&_BLNK__1.tpop[j - 1], (ftnlen)sizeof(real))
		    ;
	    do_fio(&c__1, (char *)&_BLNK__1.tcbast[j - 1], (ftnlen)sizeof(
		    real));
	    e_wsfe();
L555:
	    ;
	}
	++kskip;
	goto L665;
L660:
	pcntss = _BLNK__1.tpopss[j - 1] / sumdd * 100.f;
	pctbod = _BLNK__1.tpop[j - 1] / sumbod * 100.f;
	pcntcb = _BLNK__1.tcbinc[j - 1] / sumcb * 100.f;
	tpcbod = _BLNK__1.tcbast[j - 1] / (sumcb + sumbod) * 100.f;
	_BLNK__1.ccoli[j - 1] = _BLNK__1.tccoli[j - 1] / _BLNK__1.ikount[j - 
		1];
/*     SUM THE REMOVALS FOR ALL AREAS                                    SFQU429 */
	ttppss += _BLNK__1.tpopss[j - 1];
	ttcbnc += _BLNK__1.tcbinc[j - 1];
	ttpop += _BLNK__1.tpop[j - 1];
	ttcbst = _BLNK__1.tcbast[j - 1] + ttcbst;
/*     SUM THE ORIGINAL LOAD FOR ALL AREAS                               SFQU434 */
	tsumdd += sumdd;
	tsmbd += sumbod;
	tsumcb += sumcb;
	tbod = tbod + sumcb + sumbod;
	s_wsfe(&io___125);
	do_fio(&c__1, (char *)&_BLNK__1.input[kk - 1], (ftnlen)sizeof(integer)
		);
	do_fio(&c__1, (char *)&_BLNK__1.kland[kk - 1], (ftnlen)sizeof(integer)
		);
	do_fio(&c__1, (char *)&_BLNK__1.asub[kk - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.gutter[kk - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.totdd[kk - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&sfbod, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&bodns, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&pocb, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.tpopss[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.tcbinc[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.tpop[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.tcbast[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.ccoli[j - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&pcntss, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&pcntcb, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&pctbod, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&tpcbod, (ftnlen)sizeof(real));
	e_wsfe();
L665:
/* L666: */
	;
    }
/* L777: */
    if (nprint > 0) {
	goto L888;
    }
/*     FIND THE TOTAL REMOVALS FOR ALL AREAS, IN PERCENT                 SFQU449 */
    tpctss = ttppss / tsumdd * 100.f;
    tpctbd = ttpop / tsmbd * 100.f;
    tpctcb = ttcbnc / tsumcb * 100.f;
    tptbod = ttcbst / tbod * 100.f;
    nexday = 0;
    endtim = (real) khour + (real) kmin / 60.f + dt * (real) ntstep / 60.f;
    if (endtim >= 25.f) {
	++nexday;
    }
    if (endtim >= 25.f) {
	endtim += -24;
    }
    if (endtim >= 25.f) {
	++nexday;
    }
    if (endtim >= 25.f) {
	endtim += -24;
    }
    s_wsfe(&io___132);
    do_fio(&c__1, (char *)&ntstep, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ttppss, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ttcbnc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ttpop, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ttcbst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&endtim, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nexday, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tpctss, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tpctcb, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tpctbd, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tptbod, (ftnlen)sizeof(real));
    e_wsfe();
L888:
    s_wsfe(&io___133);
    e_wsfe();
    return 0;
} /* sfqual_ */

