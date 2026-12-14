/* FILTH.f -- translated by f2c (version 20200916).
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
	    bodout, ssout, qinst, qoust, qinstl[2], qoustl[2], storl[2], 
	    qouto[2], storo[2];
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

static integer c__7 = 7;
static integer c__24 = 24;
static integer c__1 = 1;

/* Subroutine */ int filth_(void)
{
    /* Format strings */
    static char fmt_501[] = "(7f10.0)";
    static char fmt_502[] = "(8f10.0)";
    static char fmt_503[] = "(6i5,2f5.1,f10.3)";
    static char fmt_601[] = "(\0021\002,27x,\002QUANTITY AND QUALITY OF D W "
	    "F FOR EACH SUBAREA\002//)";
    static char fmt_504[] = "(3f10.0,e10.2)";
    static char fmt_505[] = "(8f8.0)";
    static char fmt_506[] = "(i5,6f10.3)";
    static char fmt_602[] = "(\0020\002,19x,\002A1BOD =\002,f10.2,\002LBSPER"
	    "DAY/CFS\002/21x,\002A1SS =\002,f10.2,\002 LBSPERDAY/CFS\002/19x"
	    ",\002A1COLI =\002,1pe11.2,\002 MPN/DAY PER CAPITA\002/21x,\002AD"
	    "WF =\002,0pf10.2,\002 CFS\002//)";
    static char fmt_603[] = "(\0020\002,\002KNUM\002,1x,\002INPUT\002,7x,"
	    "\002DWF\002,2x,\002+\002,2x,\002INFIL\002,2x,\002=\002,2x,\002QQ"
	    "DWF\002,1x,\002KLAND\002,5x,\002DWBOD\002,7x,\002DWSS\002,9x,"
	    "\002TOTPOP\002,3x,\002BODCONC\002,4x,\002SSCONC\002,4x,\002 COLI"
	    "FORMS\002)";
    static char fmt_604[] = "(\002 \002,17x,\002CFS\002,6x,\002CFS\002,7x"
	    ",\002CFS\002,11x,\002LBS/MIN\002,4x,\002LBS/MIN\002,7x,\002PERSO"
	    "NS\002,5x,\002MG/L\002,6x,\002MG/L\002,5x,\002 MPN/100ML\002//)";
    static char fmt_507[] = "(2i3,3i1,13f5.0,i2)";
    static char fmt_605[] = "(\002 \002,2i5,3f10.2,i6,1f11.2,1f11.2)";
    static char fmt_606[] = "(\0020\002,10x,\002SUBTOTALS\002//11x,3f10.2,6x"
	    ",1f11.2,\002 LBS\002,1f7.2,\002 LBS\002,3f10.0,3x,1pe10.2//)";
    static char fmt_607[] = "(\0020\002,10x,\002TOTALS\002//11x,3f10.2,6x,1f"
	    "11.2,\002 LBS\002,1f7.2,\002 LBS\002,3f10.0,3x,1pe10.2)";
    static char fmt_608[] = "(/\002 COMPARISON OF MEASURED AND CALCULATED TO"
	    "TAL SEWAGE       FLOW:   ADWF=\002,f6.2,\002 CFS  SMTDWF=\002,f6"
	    ".2,\002 CFS\002/\002 CORRECTION FACTOR (CF2) OF\002,f5.2,\002 AP"
	    "PLIED TO THE DWF (QUANTITY AND QUALITY) AT EACH INLET\002)";
    static char fmt_609[] = "(\0021\002,t40,\002DAILY AND HOURLY CORRECTION "
	    "FACTORS\002,/t51,\002FOR SEWAGE DATA\002//,t35,\002DAY\002,t50"
	    ",\002DVDWF\002,t60,\002DVBOD\002,t70,\002DVSS\002,t80,\002DVCOL"
	    "I\002/)";
    static char fmt_610[] = "(\002 \002,t30,i3,12x,3f10.3)";
    static char fmt_611[] = "(\0020\002,t35,\002HOUR\002/)";
    static char fmt_612[] = "(\002 \002,t30,i3,12x,4f10.3)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void);

    /* Local variables */
    static integer i__;
    static real cf;
    static integer jj, kk;
    static real qq, cf2, tca, cpi, dwf;
    static integer npf;
    static real qpf, qqf, pop, c1dt, a1ss, c1ss, c2ss, ccci, abod, pcgg, adwf;
    static integer kase;
    static real traa, tina, asub, trha, tota, trla, tpoa, tdtr;
    static integer knum;
    static real dwss, a1bod, c1bod, c2bod, c1dwf, c2dwf, dw1ss, acoli;
    static integer kland;
    static real bodpf, sabpf, dwbod, trgga, tdwfa, price, asuso, totss, tcoli,
	     sumss;
    static integer input;
    static real suspf, a1coli, smmss, smmqq, qqdwf;
    static integer kunit;
    static real water, value, saqpf, saspf;
    static integer msubt;
    static real dw1bod, d2coli, ainfil, bodcon, sewage, smmbod;
    static integer method;
    static real popden, totbod, sumbod, popula, wtdwfa, smmdwf, smtdwf, 
	    sumqpf, dwlngs, family, xincom, dwcoli, ssconc, totpop;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___2 = { 0, 5, 0, fmt_502, 0 };
    static cilist io___3 = { 0, 5, 0, fmt_503, 0 };
    static cilist io___9 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___13 = { 0, 5, 0, fmt_504, 0 };
    static cilist io___17 = { 0, 5, 0, fmt_505, 0 };
    static cilist io___34 = { 0, 5, 0, fmt_506, 0 };
    static cilist io___51 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___57 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___58 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___64 = { 0, 5, 0, fmt_507, 0 };
    static cilist io___90 = { 0, 6, 0, fmt_605, 0 };
    static cilist io___95 = { 0, 6, 0, fmt_606, 0 };
    static cilist io___96 = { 0, 6, 0, fmt_607, 0 };
    static cilist io___98 = { 0, 6, 0, fmt_608, 0 };
    static cilist io___99 = { 0, 6, 0, fmt_609, 0 };
    static cilist io___100 = { 0, 6, 0, fmt_610, 0 };
    static cilist io___101 = { 0, 6, 0, fmt_611, 0 };
    static cilist io___102 = { 0, 6, 0, fmt_612, 0 };


/*     SUBROUTINE TO DETERMINE AVERAGE DAILY DWF QUAL AND QUAN           FILT  2 */
/*     ***                                                               FILT  3 */
/*     ***                                                               FILT 31 */
/*     ***************************************************************   FILT 32 */
/*     READ DAILY AND HOURLY CORRECTION FACTORS FOR SEWAGE               FILT 33 */
    s_rsfe(&io___1);
    do_fio(&c__7, (char *)&drwf_1.dvdwf[0], (ftnlen)sizeof(real));
    do_fio(&c__7, (char *)&drwf_1.dvbod[0], (ftnlen)sizeof(real));
    do_fio(&c__7, (char *)&drwf_1.dvss[0], (ftnlen)sizeof(real));
    e_rsfe();
    s_rsfe(&io___2);
    do_fio(&c__24, (char *)&drwf_1.hvdwf[0], (ftnlen)sizeof(real));
    do_fio(&c__24, (char *)&drwf_1.hvbod[0], (ftnlen)sizeof(real));
    do_fio(&c__24, (char *)&drwf_1.hvss[0], (ftnlen)sizeof(real));
    do_fio(&c__24, (char *)&drwf_1.hvcoli[0], (ftnlen)sizeof(real));
    e_rsfe();
/*                                                                       FILT 38 */
/* **********                                                             FILT 39 */
/*                                                                       FILT 40 */
/*     READ TOTAL NUMBER OF SUBAREAS, TYPE OF FLOW AND QUALITY DATA      FILT 41 */
/*     AVAILABLE, NUMBER OF PROCESS FLOWS, TIME SIMULATION BEGINS( DAY,  FILT 42 */
/*     HOUR, AND MINUTE), CURRENT VALUE OF THE CONSUMER PRICE INDEX,CPI,:FILT 43 */
/*     CURRENT VALUE OF THE COMPOSITE CONSTRUCTION COST INDEX, CCCI      FILT 44 */
    s_rsfe(&io___3);
    do_fio(&c__1, (char *)&drwf_1.ktnum, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&kase, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&npf, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&drwf_1.kday, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&drwf_1.khour, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&drwf_1.kmins, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&cpi, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccci, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&popula, (ftnlen)sizeof(real));
    e_rsfe();
/*  POPULA IS THE TOTAL POP IN ALL AREAS IN THOUSANDS                    FILT 46 */
    s_wsfe(&io___9);
    e_wsfe();
/*                                                                       FILT 50 */
/* **********                                                             FILT 51 */
/*     COMPUTE TOTAL INFILTRATION WITHIN STUDY AREA                      FILT 52 */
    ainfil = 0.f;
    i__1 = _BLNK__1.ne;
    for (kk = 1; kk <= i__1; ++kk) {
/* L415: */
	ainfil += _BLNK__1.qinfil[kk - 1];
    }
/*     AINFIL=4.4                                                        KINGTEMP */
/*                                                                       FILT 56 */
    if (kase != 1) {
	adwf = 0.f;
    }
/*  IF KASE = 1 THE AVERAGE FLOW AND CHARACTERISTICS ARE KNOWN FOR THE   FILT 58 */
/*      ENTIRE AREA BUT NOT FOR THE INDIVIDUAL SUBAREAS (EG SEWAGE PLANT FILT 59 */
/*     DATA)                                                             FILT 60 */
/*  IF KASE = 2 NO SUCH DATA IS AVAILABLE                                FILT 61 */
    if (kase - 1 <= 0) {
	goto L411;
    } else {
	goto L412;
    }
/*                                                                       FILT 63 */
/* **********KASE 1 FOLLOWS                                               FILT 64 */
/*                                                                       FILT 65 */
/*  ADWF ETC. ARE THE AVE DAILY VALUES OF DRY WEATHER FLOW IN CFS, BOD INFILT 66 */
/*     MG/L, SUSP SOLIDS IN MG/L , RESPECTIVELY                          FILT 67 */
/*     (FOR EXAMPLE, FROM A TREATMENT PLANT SERVING THE ENTIRE STUDY AREAFILT 68 */
L411:
    s_rsfe(&io___13);
    do_fio(&c__1, (char *)&adwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&abod, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&asuso, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&acoli, (ftnlen)sizeof(real));
    e_rsfe();
/*  ACOLI IS THE VALUE OF TOTAL COLIFORMS IN MPN/100ML                   FILT 71 */
/*  READ TOTAL AREA TO PLANT, INDUSTRIAL AREA, COMMERCIAL, RESIDENTIAL   FILT 72 */
/*     HIGH INCOME, RESIDENTIAL AVE INCOME, RESIDENTIAL LOW INCOME, RESI-FILT 73 */
/*     DENTIAL WITH GARBAGE GRINDERS, PARKS AND OPEN AREA - ALL IN ACRES FILT 74 */
/*  AND TOTAL POPULATION                                                 FILT 75 */
    s_rsfe(&io___17);
    do_fio(&c__1, (char *)&tota, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tina, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tca, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&trha, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&traa, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&trla, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&trgga, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tpoa, (ftnlen)sizeof(real));
    e_rsfe();
/*  COMPUTE TOTAL BOD AND SUSPENDED SOLIDS IN POUNDS PER DAY             FILT 78 */
    totbod = adwf / 1.547f * abod * 8.34f;
    totss = adwf / 1.547f * asuso * 8.34f;
/*  COMPUTE TOTAL COLIFORMS IN MPN/DAY                                   FILT 81 */
    tcoli = acoli * adwf * 2.447e7f;
/*  MAKE DATA CORRECTION FOR INFILTRATION                                FILT 83 */
    c1dwf = adwf - ainfil;
/*  MAKE DATA CORRECTION FOR PROCESS FLOWS                               FILT 85 */
/*  FIRST INITIALIZE SUMATION QUANTITIES                                 FILT 86 */
    sumqpf = 0.f;
    sumbod = 0.f;
    sumss = 0.f;
/*     NPF IS NUMBER OF PROCESS FLOWS                                    FILT 90 */
    if (npf <= 0) {
	goto L416;
    }
    i__1 = npf;
    for (jj = 1; jj <= i__1; ++jj) {
/*  READ PROCESS FLOW CHARACTERISTICS AND LOCATIONS                      FILT 93 */
	s_rsfe(&io___34);
	do_fio(&c__1, (char *)&input, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&qpf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&bodpf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&suspf, (ftnlen)sizeof(real));
	e_rsfe();
	sumqpf += qpf;
	sumbod += qpf / 1.547f * bodpf * 8.34f;
	sumss += qpf / 1.547f * suspf * 8.34f;
/* L500: */
    }
L416:
    c2dwf = c1dwf - sumqpf;
    if (c2dwf <= 0.f) {
	goto L412;
    }
    c1bod = totbod - sumbod;
    c1ss = totss - sumss;
/*   ****                                                                FILT104 */
/*  MAKE FINAL CORRECTIONS TO ALLOW FOR INCOME VARIATIONS, COMMERCIAL    FILT105 */
/*     USE, GARBAGE GRINDERS, AND POPULATION                             FILT106 */
/*     COMPUTE RESIDENTIAL AND COMMERCIAL AREA CONTRIBUTING TO PLANT     FILT107 */
    tdwfa = tota - tina - tpoa;
/*  COMPUTE WEIGHTED DWFA BASED ON EXPECTED VARIATIONS IN SEWAGE         FILT109 */
/*     STRENGTH.                                                         FILT110 */
    wtdwfa = tca * .9f + trha * 1.2f + traa * 1.f + trla * .8f + trgga * 1.3f;
/*  COMPUTE CORRECTION FACTOR TO WEIGHT SEWAGE STRENGTH - NOTE BOD AND   FILT112 */
/*     SS ARE AFFECTED EQUALLY                                           FILT113 */
    tdtr = tdwfa + trgga;
    if (tdtr <= 0.f) {
	cf = 1.f;
    }
    if (tdtr <= 0.f) {
	goto L413;
    }
    cf = wtdwfa / tdwfa;
/*  MODIFY MEASURED STRENGTHS TO PERMIT WEIGHTING IN SUBAREA COMPS       FILT118 */
L413:
    c2bod = c1bod / cf;
    c2ss = c1ss / cf;
    if (c2bod <= 0.f) {
	c2bod = 0.f;
    }
    if (c2ss <= 0.f) {
	c2ss = 0.f;
    }
/*   ***                                                                 FILT123 */
/*  COMPUTE AVERAGE CORRECTED AND WEIGHTED DWF CHARACTERISTICS IN        FILT124 */
/*     LBS/DAY/CFS.                                                      FILT125 */
    a1bod = c2bod / c2dwf;
    a1ss = c2ss / c2dwf;
    a1coli = tcoli / (popula * 1e3f);
/*  A1COLI IS THE AVERAGE NUMBER OF COLI PER CAPITA PER DAY              FILT129 */
    goto L414;
/*                                                                       FILT131 */
/* **********KASE 2 FOLLOWS                                               FILT132 */
/*                                                                       FILT133 */
/*  IN THE EVENT MEASURED FLOW CHARACTERISTICS ARE NOT AVAILABLE ASSUME  FILT134 */
/*     FOR A1BOD,  A1SS, AND A1COLI                                      FILT135 */
L412:
    a1bod = 1300.f;
/*  THIS ASSUMES 85 GAL/CAP/DAY AND 0.20LBS/CAP/DAY FOR AVE INCOME       FILT137 */
    a1ss = 1420.f;
/*  THIS ASSUMES 85 GAL/CAP/DAY AND 0.22 LBS/CAP/DAY FOR AVE INCOME      FILT139 */
    a1coli = 2e11f;
/*  A1COLI,MPN/DAY/CAP, ASSUMES 200 BILLION COLIFORMS PER CAPITA PER DAY FILT141 */
    adwf = popula * 1e3f * 1.547f * 100.f / 1e6f;
/*  THIS ASSUMES 100 GAL/CAP/DAY INCLUDING INFILTRATION                  FILT143 */
/*                                                                       FILT144 */
/* **********                                                             FILT145 */
/*                                                                       FILT146 */
L414:
    s_wsfe(&io___51);
    do_fio(&c__1, (char *)&a1bod, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&a1ss, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&a1coli, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&adwf, (ftnlen)sizeof(real));
    e_wsfe();
/*   ***                                                                 FILT151 */
    smmdwf = 0.f;
    smmbod = 0.f;
    smmss = 0.f;
    totpop = 0.f;
    smmqq = 0.f;
    s_wsfe(&io___57);
    e_wsfe();
    s_wsfe(&io___58);
    e_wsfe();
    qq = 0.f;
    qqdwf = 0.f;
    smtdwf = 0.f;
/*                                                                       FILT167 */
/* **********TIMESTEP COMPUTATIONS FOLLOW                                 FILT168 */
/* **********FLOW                                                         FILT169 */
/*                                                                       FILT170 */
    i__1 = drwf_1.ktnum;
    for (i__ = 1; i__ <= i__1; ++i__) {
	dwf = 0.f;
/*     COMPUTE DWF FOR EACH SUBAREA                                      FILT173 */
/*     SUBAREAS IN A CITY ARE CHOSEN PRIMARILY ON LAND USE CRITERIA      FILT174 */
	s_rsfe(&io___64);
	do_fio(&c__1, (char *)&knum, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&input, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&kland, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&method, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&kunit, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&water, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&price, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&sewage, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&asub, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&popden, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&dwlngs, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&family, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&value, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&pcgg, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&saqpf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&sabpf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&saspf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&xincom, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&msubt, (ftnlen)sizeof(integer));
	e_rsfe();
/*     DATA CHECK AND ASSUMPTIONS NECESSARY TO OVERCOME MISSING DATA     FILT178 */
/*     IF HOUSE VALUATION(VALUE) IS UNDEFINED, ASSUME $20,000 HOMES      FILT179 */
/* L110: */
	if (value <= 0.f) {
	    goto L111;
	} else {
	    goto L112;
	}
L111:
	value = 20.f;
/*     CHECK ON WHETHER POPULATION DENSITY OR THE NUMBER OF DWELLINGS    FILT182 */
/*     FOR EACH SUBAREA ARE INCLUDED AS INPUT DATA                       FILT183 */
/*     CORRECT VALUE TO 1960 DOLLARS USING DEPARTMENT OF INTERIOR        FILT184 */
/*     COMPOSITE CONSTRUCTION COST INDEX(1960 VALUE OF CCCI=103.0)       FILT185 */
L112:
	if (ccci <= 0.f) {
	    ccci = 103.f;
	}
	value = value * 103.f / ccci;
	if (dwlngs <= 0.f) {
	    goto L113;
	} else {
	    goto L130;
	}
L113:
	if (popden <= 0.f) {
	    goto L114;
	} else {
	    goto L115;
	}
/*     IF BOTH POPULATION DENSITY AND NUMBER OF DWELLINGS PER SUBAREA    FILT190 */
/*     ARE NOT TABULATED, ASSUME 10 DWELLING UNITS PER ACRE              FILT191 */
L114:
	dwlngs = asub * 10.f;
	goto L130;
L115:
	if (family <= 0.f) {
	    goto L116;
	} else {
	    goto L117;
	}
/*     IF POPULATION DENSITY BUT NOT NUMBER PER HOUSEHOLD(FAMILY) IS     FILT195 */
/*     TABULATED, ASSUME FAMILY=3.0                                      FILT196 */
L116:
	family = 3.f;
L117:
	dwlngs = popden * asub / family;
/*     METHOD USED TO ESTIMATE D W F WITH MEASURED SEWAGE OR WATER FLOWS FILT199 */
L130:
	if (sewage <= 0.f) {
	    goto L131;
	} else {
	    goto L136;
	}
L131:
	if (water <= 0.f) {
	    goto L100;
	} else {
	    goto L133;
	}
/*     CHECK UNITS OF WATER DATA AND USE APPROPRIATE CONVERSION FACTOR   FILT202 */
L133:
	if (kunit <= 0) {
	    goto L135;
	} else {
	    goto L134;
	}
L134:
	dwf = water / 2626559.9999999995f * 1e3f;
	goto L200;
L135:
	dwf = water / 2626559.9999999995f * .134f * 1e3f;
	goto L200;
L136:
	dwf = sewage;
	goto L200;
/*     GO TO APPROPRIATE DWF ESTIMATE DEPENDING ON TYPE OF LAND USE      FILT210 */
/*     TYPE 1 SINGLE FAMILY RESIDENTIAL                                  FILT211 */
/*     TYPE 2 MULTI-FAMILY RESIDENTIAL                                   FILT212 */
/*     TYPE 3 COMMERCIAL                                                 FILT213 */
/*     TYPE 4 INDUSTRIAL                                                 FILT214 */
/*     TYPE 5 UNDEVELOPED OR PARKLANDS                                   FILT215 */
L100:
	switch (kland) {
	    case 1:  goto L10;
	    case 2:  goto L20;
	    case 3:  goto L30;
	    case 4:  goto L40;
	    case 5:  goto L50;
	}
/*     METHOD TO ESTIMATE DWF IN SINGLE FAMILY RESIDENTIAL SUBAREAS      FILT217 */
/*     CHECK ON WHETHER PRICE OF WATER IS INCLUDED AS INPUT DATA         FILT218 */
/*     THIS DETERMINES WHICH OF LINAWEAVER'S EQUATION TO USE             FILT219 */
/*     LINAWEAVER'S EQUATIONS ALSO DEPEND ON WHETHER WATER IS METERED    FILT220 */
/*     ASSUME FLAT RATE PRICING IF METERING IS NOT INDICATED IN DATA     FILT221 */
L10:
	if (method - 1 != 0) {
	    goto L20;
	} else {
	    goto L11;
	}
L11:
	if (price <= 0.f) {
	    goto L12;
	} else {
	    goto L13;
	}
/*     EQUATION 1 LINAWEAVER                                             FILT224 */
L12:
	dwf = (value * 3.28f + 178.f) * dwlngs * .134f / 86400.f;
	goto L200;
/*     EQUATION 2 METERED WITH PUBLIC SEWER LINAWEAVER AND HOWE          FILT227 */
/*     CORRECT PRICE TO 1965 DOLLARS USING THE CONSUMER PRICE INDEX(1965 FILT228 */
/*     CPI=109.0)                                                        FILT229 */
L13:
	if (cpi <= 0.f) {
	    cpi = 109.9f;
	}
	price = price * 109.9f / cpi;
	dwf = (value * 3.47f + 206.f - price * 1.3f) * dwlngs * .134f / 
		86400.f;
	goto L200;
/*     METHOD TO ESTIMATE DWF IN MULTI-FAMILY RESIDENTIAL SUBAREAS       FILT234 */
/*     CHECK ON WHETHER VALUE AND FAMILY ARE INCLUDED AS INPUT DATA      FILT235 */
L20:
	if (family <= 0.f) {
	    goto L21;
	} else {
	    goto L22;
	}
L21:
	family = 3.f;
/*     EQUATION 3 FLAT RATE AND APARTMENTS WITH PUBLIC SEWER L. AND H.   FILT238 */
L22:
	dwf = (value * 4.39f + 28.9f + family * 33.6f) * dwlngs * .134f / 
		86400.f;
	goto L200;
/*     DWF MODEL REQUIRES WATER OR SEWAGE INPUTS                         FILT241 */
/*     TO ESTIMATE DWF FOR COMMERCIAL OR INDUSTRIAL SUBAREAS             FILT242 */
L30:
	dwf += saqpf;
	goto L200;
L40:
	dwf += saqpf;
	goto L200;
L50:
	dwf = 0.f;
L200:
	pop = asub * popden;
	totpop += pop;
	if (adwf <= 0.f) {
	    qqf = 0.f;
	}
	if (adwf > 0.f) {
	    qqf = ainfil / adwf;
	}
	qq = qqf * dwf;
	if (kland != 4) {
	    qq = qqf * dwf;
	}
	if (kland == 4) {
	    qq = 0.f;
	}
	qqdwf = dwf + qq;
/*                                                                       FILT255 */
/* **********QUALITY                                                      FILT256 */
/*                                                                       FILT257 */
/*     COMPUTE DWF QUALITY FOR EACH SUBAREA                              FILT258 */
/*     DAILY QUALITY AVERAGES ARE CONVERTED TO SUBAREA QUALITY RATES     FILT261 */
/*     (LBS/SEC)                                                         FILT262 */
/* L201: */
	c1dt = _BLNK__1.dt / 86400.f;
	if (xincom <= 0.f) {
	    xincom = value / 2.5f;
	}
	if (kland <= 2) {
	    goto L421;
	}
	if (kland == 3) {
	    goto L422;
	}
	if (kland == 4) {
	    goto L423;
	}
/* L424: */
	dwbod = dwf * a1bod * c1dt;
	dwss = dwf * a1ss * c1dt;
	goto L25;
L422:
	dwbod = dwf * .9f * a1bod * c1dt;
	dwss = dwf * .9f * a1ss * c1dt;
	goto L25;
L423:
	dwbod = saqpf / 1.547f * sabpf * 8.34f * c1dt;
	dwss = saqpf / 1.547f * saspf * 8.34f * c1dt;
	goto L25;
/*  COMPUTE RESIDENTIAL STRENGTHS ON THE BASIS OF INCOME AND GARBAGE     FILT278 */
/*     GRINDERS.                                                         FILT279 */
L421:
	dwbod = dwf * a1bod * c1dt;
	dwss = dwf * a1ss * c1dt;
	if (xincom > 15.f) {
	    dwbod *= 1.2f;
	}
	if (xincom > 15.f) {
	    dwss *= 1.2f;
	}
	if (xincom < 7.f) {
	    dwbod *= .8f;
	}
	if (xincom < 7.f) {
	    dwss *= .8f;
	}
	dwbod += pcgg * .3f * dwbod / 100.f;
	dwss += pcgg * .3f * dwss / 100.f;
L25:
	dw1bod = dwbod * 60.f / _BLNK__1.dt;
	dw1ss = dwss * 60.f / _BLNK__1.dt;
	s_wsfe(&io___90);
	do_fio(&c__1, (char *)&knum, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&input, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&dwf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&qq, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&qqdwf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&kland, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&dw1bod, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&dw1ss, (ftnlen)sizeof(real));
	e_wsfe();
/*  COMPUTE TOTAL QUANTITIES IN SYSTEM                                   FILT292 */
	smmdwf += dwf;
	smmbod += dwbod;
	smmss += dwss;
	smmqq += qq;
	smtdwf = smmqq + smmdwf;
	if (smtdwf <= 0.f) {
	    dwcoli = 0.f;
	}
	if (smtdwf > 0.f) {
	    dwcoli = a1coli * totpop / (smtdwf * 2.447e7f);
	}
	d2coli = a1coli * pop / 86400.f;
/*  D2COLI  IS THE TOTAL DWF COLI FROM THE ASUB IN MPN/SEC               FILT299 */
	input = _BLNK__1.nin[input - 1];
	_BLNK__1.wdwf[input - 1] = dwbod / _BLNK__1.dt + _BLNK__1.wdwf[input 
		- 1];
	_BLNK__1.wdwf[input + 159] = dwss / _BLNK__1.dt + _BLNK__1.wdwf[input 
		+ 159];
	_BLNK__1.wdwf[input + 319] = d2coli + _BLNK__1.wdwf[input + 319];
	if (msubt <= 0) {
	    goto L800;
	} else {
	    goto L426;
	}
L426:
	bodcon = smmbod * 1e6f / (smtdwf * _BLNK__1.dt * 7.48f * 8.34f);
	ssconc = smmss * 1e6f / (smtdwf * _BLNK__1.dt * 7.48f * 8.34f);
	s_wsfe(&io___95);
	do_fio(&c__1, (char *)&smmdwf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&smmqq, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&smtdwf, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&smmbod, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&smmss, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&totpop, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&bodcon, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ssconc, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&dwcoli, (ftnlen)sizeof(real));
	e_wsfe();
L800:
	_BLNK__1.qdwf[input - 1] += dwf;
/* L300: */
    }
/*                                                                       FILT314 */
/* **********END OF TIMESTEP COMPUTATION                                  FILT315 */
/*                                                                       FILT316 */
    bodcon = smmbod * 1e6f / (smtdwf * _BLNK__1.dt * 7.48f * 8.34f);
    ssconc = smmss * 1e6f / (smtdwf * _BLNK__1.dt * 7.48f * 8.34f);
    s_wsfe(&io___96);
    do_fio(&c__1, (char *)&smmdwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&smmqq, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&smtdwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&smmbod, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&smmss, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&totpop, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bodcon, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssconc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&dwcoli, (ftnlen)sizeof(real));
    e_wsfe();
/* **********                                                             FILT323 */
/*                                                                       FILT324 */
    if (kase != 1) {
	goto L430;
    }
    if (adwf == 0.f) {
	goto L430;
    }
    cf2 = adwf / smtdwf;
    s_wsfe(&io___98);
    do_fio(&c__1, (char *)&adwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&smtdwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cf2, (ftnlen)sizeof(real));
    e_wsfe();
    goto L431;
L430:
    cf2 = 1.f;
/*     CORRECTION FACTOR (CF2) APPLIED TO THE DWF (QUANTITY AND QUALITY) FILT335 */
/*     WHEN ADWF IS MEASURED (KASE=1)                                    FILT336 */
L431:
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.wdwf[i__ - 1] *= cf2;
	_BLNK__1.wdwf[i__ + 159] *= cf2;
	_BLNK__1.wdwf[i__ + 319] *= cf2;
/* L432: */
	_BLNK__1.qdwf[i__ - 1] *= cf2;
    }
/*                                                                       FILT342 */
/* **********                                                             FILT343 */
/*                                                                       FILT344 */
/*     DAILY AND HOURLY CORRECTION FACTORS APPLIED WITHIN TRANSPORT MODELFILT345 */
    s_wsfe(&io___99);
    e_wsfe();
    s_wsfe(&io___100);
    for (i__ = 1; i__ <= 7; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&drwf_1.dvdwf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&drwf_1.dvbod[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&drwf_1.dvss[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    s_wsfe(&io___101);
    e_wsfe();
    s_wsfe(&io___102);
    for (i__ = 1; i__ <= 24; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&drwf_1.hvdwf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&drwf_1.hvbod[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&drwf_1.hvss[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&drwf_1.hvcoli[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    return 0;
} /* filth_ */

