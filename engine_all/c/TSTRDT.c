/* TSTRDT.f -- translated by f2c (version 20200916).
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
static integer c__11 = 11;

/* ========METCALF & EDDY, ENGINEERS' STORAGE MODEL=======================TSTR  1 */
/* Subroutine */ int tstrdt_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0021\002,//,\0020INPUT DATA FOR STORAGE  UNIT"
	    " NO.\002,i3,\002 FOLLOWS\002)";
    static char fmt_501[] = "(10i5)";
    static char fmt_604[] = "(\0020ELEMENT NO. TRACEBACK ERROR\002)";
    static char fmt_602[] = "(\0020\002,/,\002 \002,5x,\002CHARACTERISTICS O"
	    "F STORAGE  UNIT NUMBER\002,i4,\002 ARE\002/,\0020\002,10x,\002EL"
	    "EMENT NUMBER =\002,i4,24x,\002U/S ARE\002,i4,\002,\002,i4,\002"
	    ",\002,i4,23x,\002OUTLET TYPE  =\002,i3,12x,/,\002 \002,10x,\002S"
	    "TORAGE  MODE   =\002,i3,27x,\002STORAGE  TYPE =\002,i3)";
    static char fmt_502[] = "(3i10)";
    static char fmt_603[] = "(\0020\002,99x,\002IPOL =\002,i2,\002, IPRINT "
	    "=\002,i2,\002, ICOST =\002,i2)";
    static char fmt_511[] = "(f10.2)";
    static char fmt_611[] = "(\0020\002,15x,\002NATURAL RESERVOIR, WITH MAX."
	    " DEPTH =\002,f7.2,\002 FT.\002,10x,\002 11 DEPTH/AREA PARAMETERS"
	    " ARE\002,//,\002 \002,20x,4(\002DEPTH(FT) AREA(SQ.FT)\002,4x))";
    static char fmt_512[] = "(4(f10.2,f10.0))";
    static char fmt_612[] = "(\002 \002,18x,f10.2,f10.0,5x,f10.2,f10.0,5x,f1"
	    "0.2,f10.0,5x,f10.2,f10.0)";
    static char fmt_513[] = "(2f10.0,f10.5)";
    static char fmt_613[] = "(\0020\002,15x,\002MAN-MADE RESERVOIR, WITH MAX"
	    ". DEPTH =\002,f7.2,\002 FT.,  AND CHARACTERISTICS\002,/,\0020"
	    "\002,20x,\002BASE AREA =\002,f10.0,\002 SQ.FT.,\002,7x,\002BASE "
	    "CIRCUMF. =\002,f10.0,\002 FT.,\002,6x,\002COT(SIDESLOPE) =\002,f"
	    "10.5)";
    static char fmt_521[] = "(f10.3)";
    static char fmt_621[] = "(\0020\002,15x,\002RESERVOIR OUTLET CONTROL BY "
	    "GRAVITY WITH FIXED ORIFICE\002,/,\002 \002,15x,\002ORIFICE AREA*"
	    "CD =\002,f10.3,\002 SQ.FT,  DT =\002,f10.2,\002 SEC. (FROM INPUT"
	    " HYDROGRAPH)\002,/,\002 \002,15x,\002NOTE..\002,/,\002 \002,18x"
	    ",\002ORIFICE CENTERLINE ASSUMED AT TANK DEPTH = 0, WHEN STORAGE "
	    "= 0\002)";
    static char fmt_522[] = "(2f10.3)";
    static char fmt_622[] = "(\0020\002,15x,\002RESERVOIR OUTLET CONTROL BY "
	    "GRAVITY WITH FIXED WEIR\002,/,\002 \002,15x,\002WEIR HEIGHT ="
	    "\002,f6.2,\002 FT, WEIR LENGTH =\002,f7.2,\002 FT,  DT =\002,f10"
	    ".2,\002 SEC. (FROM INPUT HYDROGRAPH)\002)";
    static char fmt_526[] = "(3f10.3)";
    static char fmt_626[] = "(\0020\002,15x,\002RESERVOIR OUTFLOW BY FIXED-R"
	    "ATE PUMPING\002,/,\002 \002,15x,\002PUMPING RATE =\002,f7.2,\002"
	    " CFS, PUMPING START\002,\002 DEPTH =\002,f6.2,\002 FT, PUMPING S"
	    "TOP DEPTH =\002,f6.2,\002 FT\002)";
    static char fmt_627[] = "(\0020****** WARNING. STOP DEPTH SHOULD BE LESS"
	    " THAN START\002,\002 DEPTH\002,/,\002 \002,10x,\002RESET STOP DE"
	    "PTH TO\002,f6.2,\002 FT\002)";
    static char fmt_529[] = "(8f10.5)";
    static char fmt_629[] = "(/16x,\002RESERVOIR OUTLET CONTROL BY GRAVITY W"
	    "ITH FIXED ORIFICE AND FIXED WEIR\002/16x,\002WEIR HEIGHT=\002,f6"
	    ".2,\002 FT, WEIR LENGTH=\002f7.2,\002 FT, DT=\002,f10.2,\002 SEC"
	    ". (FROM INPUT HYDROGRAPH)\002/16x,\002ORIFICE AREA*CD=\002f10.3"
	    ",\002 SQ.FT, HEIGHT OF ORIFICE CENTERLINE ABOVE ZERO DEPTH=\002f"
	    "6.2,\002 FT\002)";
    static char fmt_630[] = "(16x,\002OUTFLOW FROM ORIFICE IS TO ELEMENT NUM"
	    "BER\002i5)";
    static char fmt_631[] = "(\0020\002,20x,4(\002DEPTH(FT) STOR(CU.FT)\002,"
	    "4x))";
    static char fmt_632[] = "(\002 \002,18x,f9.2,f11.0,5x,f9.2,f11.0,5x,f9.2"
	    ",f11.0,5x,f9.2,f11.0)";
    static char fmt_641[] = "(\0020\002,20x,\002THE TWO SETS OF 11 STORAGE P"
	    "ARAMETERS, FOR DT =\002,f10.3,\002 SEC., ARE..\002,/,\0020\002,1"
	    "1x,\002ATERM.. \002,11f10.0,/,\002 \002,11x,\002AO2DT2..\002,11f"
	    "10.0)";
    static char fmt_646[] = "(\0020\002,15x,\002STORAGE BETWEEN LEVELS DSTAR"
	    "T AND DSTOP =\002,f7.3,\002 TIMES (QPUMP*DT)\002)";
    static char fmt_647[] = "(\0020\002,20x,\002AT LEVEL DSTART, STORAGE  "
	    "  =\002,f10.0,\002 CU.FT\002,/,\002 \002,20x,\002AT LEVEL DSTOP,"
	    "  STORAGE    =\002,f10.0,\002 CU.FT\002,/,\002 \002,20x,\002DIFF"
	    "ERENCE = BUFFER STORAGE =\002,f10.0,\002 CU.FT\002,/,\0020\002,1"
	    "6x,\002CF. VOLUME PUMPED / TIME-STEP   =\002,f10.0,\002 CU.FT"
	    "\002,/,\0020\002,10x,\002A RELIABLE MODEL REQUIRES THE VOLUME PU"
	    "MPED / TIME-\002,\002STEP TO BE LESS THAN THE BUFFER STORAGE\002"
	    ",/,\002 \002,10x,\002THEREFORE ONE OF THE FOLLOWING AMENDMENTS S"
	    "HOULD \002,\002PROBABLY BE MADE TO THE INPUT DATA -\002,/,\002"
	    " \002,15x,\002A)  REDUCE QPUMP RATE\002,/,\002 \002,15x,\002B)  "
	    "REDUCE DSTOP LEVEL\002,/,\002 \002,15x,\002C)  INCREASE DSTART L"
	    "EVEL\002,/,\002 \002,15x,\002D)  INCREASE RESERVOIR PLAN AREA"
	    "S\002,/,\0020\002,2x,\002****    FOR THE ABOVE REASONS, THE FOLL"
	    "OWING OUTPUT\002,\002 IS NOT NECESSARILY RELIABLE\002)";
    static char fmt_551[] = "(2f10.2)";
    static char fmt_561[] = "(f10.2,2f10.0)";
    static char fmt_691[] = "(\0020 *** TERMINATE - INPUT TO TINTRP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. TSTRDT)\002)";
    static char fmt_692[] = "(\0020 *** TERMINATE - INPUT TO TINTRP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. TSTRDT)\002)";
    static char fmt_693[] = "(\0020 *** FOR RESERVOIR NO.\002,i4,\002, THE M"
	    "AX. DEPTH, DEPMAX =\002,f7.2,\002 FT, IS OUTSIDE DEPTH PARAMETER"
	    " RANGE.  LARGEST DEPTH PARAMETER, ADEPTH(11) =\002,f7.2)";
    static char fmt_694[] = "(\0020 *** ISTTYP =\002,i3,\002, IN RESERVOIR N"
	    "O.\002,i4,\002, IS OF A TYPE NOT PRESENTLY MODELED\002)";
    static char fmt_695[] = "(\0020 *** ISTMOD =\002,i3,\002, IN RESERVOIR N"
	    "O.\002,i4,\002, IS OF A TYPE NOT PRESENTLY MODELED\002)";
    static char fmt_696[] = "(\0020 *** ISTOUT =\002,i3,\002, IN RESERVOIR N"
	    "O.\002,i4,\002, IS OF A TYPE NOT PRESENTLY MODELED\002)";
    static char fmt_697[] = "(\0020 *** ISTINF =\002,i3,\002, IN RESERVOIR N"
	    "O.\002,i4,\002, IS OF A TYPE NOT PRESENTLY MODELED\002)";

    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    /* Subroutine */ int s_stop(char *, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void),
	     s_rsfe(cilist *), e_rsfe(void);
    double sqrt(doublereal);

    /* Local variables */
    static real h__;
    static integer j, k;
    static real dd;
    static integer ii, kk;
    static real dt2;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real dvr, area;
    static integer noed;
    static real dstp, qout, area1, area2, basea, basec;
    static integer kflag;
    static real depth, weirl, dstrt, adepth[11], ddepth, aasurf[11], cdaout, 
	    orifht;
    static integer istinf;
    static real cotslo, weirht, storhi, pumpdv;
    extern /* Subroutine */ int tintrp_(real *, real *, integer *, real *, 
	    real *, integer *);
    static real stordv, storlo;

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___4 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___9 = { 0, 5, 0, fmt_502, 0 };
    static cilist io___10 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___13 = { 0, 5, 0, fmt_511, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_611, 0 };
    static cilist io___15 = { 0, 5, 0, fmt_512, 0 };
    static cilist io___18 = { 0, 6, 0, fmt_612, 0 };
    static cilist io___19 = { 0, 5, 0, fmt_511, 0 };
    static cilist io___20 = { 0, 5, 0, fmt_513, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_613, 0 };
    static cilist io___25 = { 0, 5, 0, fmt_521, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_621, 0 };
    static cilist io___28 = { 0, 5, 0, fmt_522, 0 };
    static cilist io___31 = { 0, 6, 0, fmt_622, 0 };
    static cilist io___32 = { 0, 5, 0, fmt_526, 0 };
    static cilist io___33 = { 0, 6, 0, fmt_626, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_627, 0 };
    static cilist io___35 = { 0, 5, 0, fmt_529, 0 };
    static cilist io___37 = { 0, 6, 0, fmt_629, 0 };
    static cilist io___39 = { 0, 6, 0, fmt_630, 0 };
    static cilist io___46 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___47 = { 0, 6, 0, fmt_632, 0 };
    static cilist io___48 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___49 = { 0, 6, 0, fmt_632, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_641, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_641, 0 };
    static cilist io___62 = { 0, 6, 0, fmt_646, 0 };
    static cilist io___63 = { 0, 6, 0, fmt_647, 0 };
    static cilist io___65 = { 0, 6, 0, fmt_641, 0 };
    static cilist io___66 = { 0, 5, 0, fmt_551, 0 };
    static cilist io___67 = { 0, 5, 0, fmt_561, 0 };
    static cilist io___68 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___69 = { 0, 6, 0, fmt_692, 0 };
    static cilist io___70 = { 0, 6, 0, fmt_693, 0 };
    static cilist io___71 = { 0, 6, 0, fmt_694, 0 };
    static cilist io___72 = { 0, 6, 0, fmt_695, 0 };
    static cilist io___73 = { 0, 6, 0, fmt_696, 0 };
    static cilist io___74 = { 0, 6, 0, fmt_697, 0 };


/*                                                                       TSTR 28X */
/* L10000: */
    if (_BLNK__1.nstor == 0) {
	s_stop("10000", (ftnlen)5);
    }
/*                                                                       TSTR 33 */
/* L11111: */
    i__1 = _BLNK__1.nstor;
    for (_BLNK__1.kstor = 1; _BLNK__1.kstor <= i__1; ++_BLNK__1.kstor) {
	s_wsfe(&io___3);
	do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
	e_wsfe();
	s_rsfe(&io___4);
	do_fio(&c__1, (char *)&_BLNK__1.istmod[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.isttyp[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.istout[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	e_rsfe();
/*                                                                       TSTR 41 */
/*                   NOTE..   OPERATIONAL OPTIONS INDICATED BY '*'       TSTR 42 */
/*                                                                       TSTR 43 */
/*                   KSTOR  = STORAGE  UNIT NO.                          TSTR 44 */
/*                   NOED   = NO. OF ELEMENT                             TSTR 45 */
/*                   NUED   = NO. OF UPSTREAM ELEMENT                    TSTR 46 */
/*                                                                       TSTR 47 */
/*                   ISTMOD = STORAGE  MODE (ROUTING, HOLDING, ETC)      TSTR 48 */
/*               *          = 1 = IN-LINE                                TSTR 49 */
/*                          = 2 = OFF-LINE                               TSTR 50 */
/*                          = 3 = INTRASYSTEM                            TSTR 51 */
/*                          = 4 = REROUTING                              TSTR 52 */
/*                   ISTTYP = STORAGE  STRUCTURE (NATURAL, TANK, BAG)    TSTR 53 */
/*               *          = 1 = IRREGULAR (NATURAL) RESERVOIR          TSTR 54 */
/*               *          = 2 = GEOMETRIC (REGULAR) RESERVOIR - COVEREDTSTR 55 */
/*               *          = 3 = GEOMETRIC (REGULAR) RESERVOIR - UNCOVERTSTR 56 */
/*                          = 4 = INTRASYSTEM                            TSTR 57 */
/*                          = 5 = RUBBER BAG                             TSTR 58 */
/* -EXCLUDED          ISTEXS = EXCESS FLOW HANDLING (BYPASS, BACK-UP, FLOOTSTR 59 */
/* -EXCLUDED                 = 1 = BYPASS FRACTION CONTINUOUSLY, UNDER GRATSTR 60 */
/* -EXCLUDED                 = 2 = BYPASS FRACTION CONTINUOUSLY, CONTROLLETSTR 61 */
/* -EXCLUDED                 = 3 = BYPASS ALL, AFTER SURCHARGE BEGINS (CONTSTR 62 */
/* -EXCLUDED                 = 4 = BACK UP                                TSTR 63 */
/* -EXCLUDED                 = 5 = PASS THROUGH (UNDER HEAD)              TSTR 64 */
/* -EXCLUDED      *          = 6 = FLOODS (AND SIMULATION TERMINATES)     TSTR 65 */
/*                   ISTOUT = OUTLET TYPE (GRAVITY, PUMP)                TSTR 66 */
/*               *          = 1 = GRAVITY WITH FIXED ORIFICE             TSTR 67 */
/*               *          = 2 = GRAVITY WITH FIXED WEIR                TSTR 68 */
/*                          = 3 = GRAVITY WITH FIXED SIDE-WEIR           TSTR 69 */
/*                          = 4 = GRAVITY WITH FIXED SIPHON              TSTR 70 */
/*                          = 5 = NEW PUMPS                              TSTR 71 */
/*               *          = 6 = EXISTING PUMPS                         TSTR 72 */
/*                          = 7 = ADJUSTABLE VALVE WITH GRAVITY          TSTR 73 */
/*                          = 8 = SLUICE GATE WITH GRAVITY               TSTR 74 */
/*               *          = 9 = GRAVITY WITH FIXED WEIR AND ORIFICE    TSTR 75 */
/* -EXCLUDED          ISTBUP = BACK-UP EFFECTS (YES/NO)                   TSTR 76 */
/* -EXCLUDED                 = 1 = NO                                     TSTR 77 */
/* -EXCLUDED                 = 2 = YES, UPSTREAM OF INLET POINT           TSTR 78 */
/* -EXCLUDED                 = 3 = YES, UPSTREAM OF OUTLET POINT          TSTR 79 */
/*                                                                       TSTR 80 */
	i__2 = _BLNK__1.ne;
	for (kk = 1; kk <= i__2; ++kk) {
/* L950: */
	    if (_BLNK__1.kstore[kk - 1] == _BLNK__1.kstor) {
		goto L970;
	    }
	}
	s_wsfe(&io___6);
	e_wsfe();
	s_stop("", (ftnlen)0);
L970:
	s_wsfe(&io___7);
	do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.noe[kk - 1], (ftnlen)sizeof(integer));
	for (ii = 1; ii <= 3; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.nue[kk + ii * 160 - 161], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&_BLNK__1.istout[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.istmod[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.isttyp[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	e_wsfe();
/*                   IPOL   = 0 = HYDRAULICS ONLY (NO SOLIDS)            TSTR 90 */
/*                          = 1 = SOLIDS PRESENT                         TSTR 91 */
/*                   IPRINT = 0 = NO PRINTOUT EACH TIME-STEP (SUMMARY POSTSTR 92 */
/*                          = 1 = PRINTOUT ALL TIME-STEP SOLUTIONS (EACH TSTR 93 */
	s_rsfe(&io___9);
	do_fio(&c__1, (char *)&_BLNK__1.ipol[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.iprint[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.icost[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	e_rsfe();
	s_wsfe(&io___10);
	do_fio(&c__1, (char *)&_BLNK__1.ipol[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.iprint[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.icost[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(integer));
	e_wsfe();
	noed = _BLNK__1.noe[kk - 1];
/*                                                                       TSTR 98 */
/* ---------          READ RESERVOIR PARAMETERS                           TSTR 99 */
/*                                                                       TSTR100 */
/*                                                                       TSTR101 */
/*                   BRANCH TO STORAGE  TYPE (ISTTYP)                    TSTR102 */
/*                                                                       TSTR103 */
/* L1000: */
	k = _BLNK__1.isttyp[_BLNK__1.kstor - 1];
	switch (k) {
	    case 1:  goto L1100;
	    case 2:  goto L1200;
	    case 3:  goto L1200;
	    case 4:  goto L904;
	    case 5:  goto L904;
	}
/*                                                                       TSTR106 */
	switch (k) {
	    case 1:  goto L1100;
	    case 2:  goto L1200;
	    case 3:  goto L1200;
	    case 4:  goto L904;
	    case 5:  goto L904;
	}
/*                                                                       TSTR108 */
/*                   A)  FOR IRREGULAR (NATURAL) RESERVOIR               TSTR109 */
/*                                                                       TSTR110 */
L1100:
	s_rsfe(&io___13);
	do_fio(&c__1, (char *)&_BLNK__1.depmax[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_rsfe();
/*                   DEPMAX = MAX. ALLOWABLE DEPTH IN RESERVOIR (FT.)    TSTR113 */
	s_wsfe(&io___14);
	do_fio(&c__1, (char *)&_BLNK__1.depmax[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
	s_rsfe(&io___15);
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&adepth[ii - 1], (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&aasurf[ii - 1], (ftnlen)sizeof(real));
	}
	e_rsfe();
/*                   ADEPTH = DATA DEPTH (FT), 0 - DEPMAX.               TSTR120 */
/*                   AASURF = DATA SURF. AREA OF NAT. RESERVOIR (SQ. FT.)TSTR121 */
	s_wsfe(&io___18);
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&adepth[ii - 1], (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&aasurf[ii - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
	_BLNK__1.aplan[_BLNK__1.kstor - 1] = aasurf[10];
	if (adepth[10] < _BLNK__1.depmax[_BLNK__1.kstor - 1]) {
	    goto L903;
	}
	goto L2000;
/*                                                                       TSTR128 */
/*                   B)  FOR REGULAR (MAN-MADE) RESERVOIR                TSTR129 */
/*                                                                       TSTR130 */
L1200:
	s_rsfe(&io___19);
	do_fio(&c__1, (char *)&_BLNK__1.depmax[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_rsfe();
	s_rsfe(&io___20);
	do_fio(&c__1, (char *)&basea, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&basec, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&cotslo, (ftnlen)sizeof(real));
	e_rsfe();
/*                   BASEA  = BASE AREA OF RESERVOIR (SQ.FT.)            TSTR134 */
/*                   BASEC  = BASE CIRCUMF. OF RESERVOIR (FT.)           TSTR135 */
/*                   COTSLO = COTAN OF SIDESLOPE ANGLE (HORIZ/VERT)      TSTR136 */
	_BLNK__1.aplan[_BLNK__1.kstor - 1] = basea + basec * cotslo * 
		_BLNK__1.depmax[_BLNK__1.kstor - 1] * 1.1f;
	s_wsfe(&io___24);
	do_fio(&c__1, (char *)&_BLNK__1.depmax[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&basea, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&basec, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&cotslo, (ftnlen)sizeof(real));
	e_wsfe();
/*                                                                       TSTR144 */
/* ---------          READ OUTLET CONTROL DATA                            TSTR145 */
/*                                                                       TSTR146 */
/*                   BRANCH TO OUTLET TYPE (ISTOUT)                      TSTR147 */
/*                                                                       TSTR148 */
L2000:
	k = _BLNK__1.istout[_BLNK__1.kstor - 1];
	switch (k) {
	    case 1:  goto L2100;
	    case 2:  goto L2200;
	    case 3:  goto L906;
	    case 4:  goto L906;
	    case 5:  goto L906;
	    case 6:  goto L2600;
	    case 7:  goto L906;
	    case 8:  goto L906;
	    case 9:  goto L2900;
	}
/*                                                                       TSTR151 */
/*                   A)  OUTLET BY GRAVITY WITH FIXED ORIFICE            TSTR152 */
/*                                                                       TSTR153 */
L2100:
	s_rsfe(&io___25);
	do_fio(&c__1, (char *)&cdaout, (ftnlen)sizeof(real));
	e_rsfe();
/*                   CDAOUT = OUTLET ORIFICE AREA * DISCHARGE COEFFICIENTTSTR156 */
	s_wsfe(&io___27);
	do_fio(&c__1, (char *)&cdaout, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	e_wsfe();
/*                                                                       TSTR163 */
	goto L3000;
/*                                                                       TSTR165 */
/*                   B)  OUTLET BY GRAVITY WITH FIXED WEIR               TSTR166 */
/*                                                                       TSTR167 */
L2200:
	s_rsfe(&io___28);
	do_fio(&c__1, (char *)&weirht, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&weirl, (ftnlen)sizeof(real));
	e_rsfe();
/*                   WEIRHT = RES. DEPTH (FT) WHEN SURF. AT WEIR ELEV.   TSTR170 */
/*                   WEIRL  = WEIR LENGTH (FT)                           TSTR171 */
/*                   WEIRQ  = 3.33*(DEPTH-WEIRHT)**1.5  (CFS/FT)         TSTR172 */
	s_wsfe(&io___31);
	do_fio(&c__1, (char *)&weirht, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&weirl, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	e_wsfe();
/*                                                                       TSTR177 */
	goto L3000;
/*                                                                       TSTR179 */
/*                   F) OUTLET BY EXISTING PUMPS                         TSTR180 */
/*                                                                       TSTR181 */
L2600:
	s_rsfe(&io___32);
	do_fio(&c__1, (char *)&_BLNK__1.qpump[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dstart[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dstop[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_rsfe();
/*                   QPUMP  = CONSTANT PUMPED OUTFLOW RATE (CFS)         TSTR184 */
/*                   DSTART = RESERVOIR DEPTH AT START OF PUMPING (FT)   TSTR185 */
/*                   DSTOP  = RESERVOIR DEPTH AT END   OF PUMPING (FT)   TSTR186 */
	s_wsfe(&io___33);
	do_fio(&c__1, (char *)&_BLNK__1.qpump[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dstart[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dstop[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
	if (_BLNK__1.dstart[_BLNK__1.kstor - 1] > _BLNK__1.dstop[
		_BLNK__1.kstor - 1]) {
	    goto L3000;
	}
/*                                                                       TSTR192 */
	_BLNK__1.dstop[_BLNK__1.kstor - 1] = _BLNK__1.dstart[_BLNK__1.kstor - 
		1] - .5f;
	s_wsfe(&io___34);
	e_wsfe();
	goto L3000;
/*                                                                       TSTR198 */
/*                   I)   OUTLET BY GRAVITY WITH FIXED WEIR AND ORIFICE  TSTR199 */
/*                                                                       TSTR200 */
L2900:
	s_rsfe(&io___35);
	do_fio(&c__1, (char *)&weirht, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&weirl, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&cdaout, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&orifht, (ftnlen)sizeof(real));
	e_rsfe();
/*                   WEIRHT = RES.DEPTH (FT) WHEN SURF. AT WEIR ELEV.    TSTR203 */
/*                   WEIRL  = WEIR LENGTH (FT)                           TSTR204 */
/*                   CDAOUT = OUTLET ORIFICE AREA * DISCHARGE COEFFICIENTTSTR205 */
/*                   ORIFHT = ORIF. CENTERLINE ELEV. ABOVE ZERO DEPTH(FT)TSTR206 */
	s_wsfe(&io___37);
	do_fio(&c__1, (char *)&weirht, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&weirl, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&cdaout, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&orifht, (ftnlen)sizeof(real));
	e_wsfe();
	j = _BLNK__1.nin[noed - 1];
	j = _BLNK__1.geom3[j - 1];
	s_wsfe(&io___39);
	do_fio(&c__1, (char *)&j, (ftnlen)sizeof(integer));
	e_wsfe();
	goto L3000;
/*                                                                       TSTR218 */
/*                   END OF INPUT PARAMETERS FOR STORAGE UNITS           TSTR219 */
/*                                                                       TSTR220 */
/*                                                                       TSTR221 */
/* ------------------ COMPUTE DEPTH/STORAGE RELATION (ARRAY) -------------TSTR222 */
/*                                                                       TSTR223 */
/*                   NOTE                                                TSTR224 */
/*                    RUBBER BAG AND INTRASYSTEM DO NOT HAVE 'DEPTH'     TSTR225 */
/*                                                                       TSTR226 */
/*                   BRANCH TO STORAGE TYPE (ISTTYP)                     TSTR227 */
/*                                                                       TSTR228 */
L3000:
	k = _BLNK__1.isttyp[_BLNK__1.kstor - 1];
	switch (k) {
	    case 1:  goto L3100;
	    case 2:  goto L3200;
	    case 3:  goto L3200;
	    case 4:  goto L904;
	    case 5:  goto L904;
	}
/*                                                                       TSTR231 */
/* ---------          A)  FOR 'NATURAL' RESERVOIR                         TSTR232 */
/*                                                                       TSTR233 */
L3100:
	ddepth = _BLNK__1.depmax[_BLNK__1.kstor - 1] / 10.f;
	j = _BLNK__1.istout[_BLNK__1.kstor - 1];
	if (j == 2 || j == 3 || j == 9) {
	    ddepth = weirht / 3.f;
	}
	_BLNK__1.dumdep[0] = 0.f;
	depth = 0.f;
/*                                                                       TSTR239 */
	tintrp_(adepth, aasurf, &c__11, &depth, &area, &kflag);
/*                                                                       TSTR241 */
	if (kflag != 0) {
	    goto L901;
	}
	area2 = area;
	_BLNK__1.dumstr[0] = 0.f;
	for (ii = 2; ii <= 11; ++ii) {
	    area1 = area2;
	    if ((j == 2 || j == 3 || j == 9) && ii == 5) {
		ddepth = (_BLNK__1.depmax[_BLNK__1.kstor - 1] - weirht) / 7.f;
	    }
	    _BLNK__1.dumdep[ii - 1] = _BLNK__1.dumdep[ii - 2] + ddepth;
	    depth = _BLNK__1.dumdep[ii - 1];
/*                                                                       TSTR251 */
	    tintrp_(adepth, aasurf, &c__11, &depth, &area, &kflag);
/*                                                                       TSTR253 */
	    if (kflag != 0) {
		goto L901;
	    }
	    area2 = area;
/* L3150: */
	    _BLNK__1.dumstr[ii - 1] = _BLNK__1.dumstr[ii - 2] + ddepth * .5f *
		     (area1 + area2);
	}
	s_wsfe(&io___46);
	e_wsfe();
	s_wsfe(&io___47);
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.dumdep[ii - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&_BLNK__1.dumstr[ii - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	goto L3300;
/*                                                                       TSTR263 */
/* ---------          B)  FOR MAN-MADE RESERVOIR                          TSTR264 */
/*                                                                       TSTR265 */
L3200:
	ddepth = _BLNK__1.depmax[_BLNK__1.kstor - 1] / 10.f;
	j = _BLNK__1.istout[_BLNK__1.kstor - 1];
	if (j == 2 || j == 3 || j == 9) {
	    ddepth = weirht / 3.f;
	}
	_BLNK__1.dumdep[0] = 0.f;
	_BLNK__1.dumstr[0] = 0.f;
	for (ii = 2; ii <= 11; ++ii) {
	    if ((j == 2 || j == 3 || j == 9) && ii == 5) {
		ddepth = (_BLNK__1.depmax[_BLNK__1.kstor - 1] - weirht) / 7.f;
	    }
	    _BLNK__1.dumdep[ii - 1] = _BLNK__1.dumdep[ii - 2] + ddepth;
/* L3250: */
	    _BLNK__1.dumstr[ii - 1] = (basea + basec * .5f * _BLNK__1.dumdep[
		    ii - 1] * cotslo) * _BLNK__1.dumdep[ii - 1];
	}
	s_wsfe(&io___48);
	e_wsfe();
	s_wsfe(&io___49);
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.dumdep[ii - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&_BLNK__1.dumstr[ii - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
/*                                                                       TSTR278 */
L3300:
	for (ii = 1; ii <= 11; ++ii) {
	    _BLNK__1.bstor[_BLNK__1.kstor + (ii << 1) - 3] = _BLNK__1.dumstr[
		    ii - 1];
/* L3350: */
	    _BLNK__1.bdepth[_BLNK__1.kstor + (ii << 1) - 3] = _BLNK__1.dumdep[
		    ii - 1];
	}
/*                                                                       TSTR282 */
/*                   END OF DEPTH/STORAGE COMPUTATIONS                   TSTR283 */
/*                                                                       TSTR284 */
/* ------------------ BRANCH TO STORAGE MODE (ISTMOD) --------------------TSTR285 */
/*                                                                       TSTR286 */
	k = _BLNK__1.istmod[_BLNK__1.kstor - 1];
	switch (k) {
	    case 1:  goto L4000;
	    case 2:  goto L905;
	    case 3:  goto L905;
	    case 4:  goto L905;
	}
/*                                                                       TSTR289 */
/* ------------------ COMPUTE AND PRINT ROUTING PARAMETERS -------------- TSTR290 */
/*                                                                       TSTR291 */
/*                   BRANCH TO OUTLET TYPE (ISTOUT)                      TSTR292 */
/*                                                                       TSTR293 */
L4000:
	k = _BLNK__1.istout[_BLNK__1.kstor - 1];
	switch (k) {
	    case 1:  goto L4100;
	    case 2:  goto L4200;
	    case 3:  goto L906;
	    case 4:  goto L906;
	    case 5:  goto L8000;
	    case 6:  goto L4600;
	    case 7:  goto L906;
	    case 8:  goto L906;
	    case 9:  goto L4900;
	}
/*                                                                       TSTR296 */
/* -------------      COMPUTE AND PRINT ROUTING PARAMETERS      --------- TSTR297 */
/*                                                                       TSTR298 */
/* ---------          A)  FOR ORIFICE OUTLET                              TSTR299 */
/*                                                                       TSTR300 */
L4100:
	dt2 = _BLNK__1.dt * .5f;
	for (ii = 1; ii <= 11; ++ii) {
	    depth = _BLNK__1.dumdep[ii - 1];
	    _BLNK__1.stor = _BLNK__1.dumstr[ii - 1];
	    qout = cdaout * sqrt(depth * 64.4f);
/*                                                                       TSTR306 */
	    _BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) - 3] = qout * dt2;
/* L4150: */
	    _BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) - 3] = qout * dt2 + 
		    _BLNK__1.stor;
	}
	s_wsfe(&io___52);
	do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) 
		    - 3], (ftnlen)sizeof(real));
	}
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) 
		    - 3], (ftnlen)sizeof(real));
	}
	e_wsfe();
	goto L8000;
/*                                                                       TSTR315 */
/* ---------          B)  FOR WEIR OUTLET                                 TSTR316 */
/*                                                                       TSTR317 */
L4200:
	dt2 = _BLNK__1.dt * .5f;
	for (ii = 1; ii <= 11; ++ii) {
	    depth = _BLNK__1.dumdep[ii - 1];
	    _BLNK__1.stor = _BLNK__1.dumstr[ii - 1];
	    h__ = depth - weirht;
	    qout = 0.f;
	    if (h__ > 0.f) {
		qout = weirl * 3.33f * h__ * sqrt(h__);
	    }
/*                                                                       TSTR325 */
	    _BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) - 3] = qout * dt2;
/* L4250: */
	    _BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) - 3] = qout * dt2 + 
		    _BLNK__1.stor;
	}
	s_wsfe(&io___54);
	do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) 
		    - 3], (ftnlen)sizeof(real));
	}
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) 
		    - 3], (ftnlen)sizeof(real));
	}
	e_wsfe();
	goto L8000;
/*                                                                       TSTR331 */
/* --------------     CHECK BUFFER VOLUME FOR PUMPED OUTFLOW     ---------TSTR332 */
/*                                                                       TSTR333 */
L4600:
	dstrt = _BLNK__1.dstart[_BLNK__1.kstor - 1];
	tintrp_(_BLNK__1.dumdep, _BLNK__1.dumstr, &c__11, &dstrt, &storhi, &
		kflag);
/*                                                                       TSTR336 */
	if (kflag != 0) {
	    goto L901;
	}
/*                                                                       TSTR338 */
	dstp = _BLNK__1.dstop[_BLNK__1.kstor - 1];
	tintrp_(_BLNK__1.dumdep, _BLNK__1.dumstr, &c__11, &dstp, &storlo, &
		kflag);
/*                                                                       TSTR341 */
	if (kflag != 0) {
	    goto L901;
	}
	stordv = storhi - storlo;
	pumpdv = _BLNK__1.qpump[_BLNK__1.kstor - 1] * _BLNK__1.dt;
	dvr = stordv / pumpdv;
	if (dvr < 1.f) {
	    goto L4650;
	}
/*                                                                       TSTR347 */
	s_wsfe(&io___62);
	do_fio(&c__1, (char *)&dvr, (ftnlen)sizeof(real));
	e_wsfe();
	goto L8000;
/*                                                                       TSTR352 */
L4650:
	s_wsfe(&io___63);
	do_fio(&c__1, (char *)&storhi, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&storlo, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&stordv, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&pumpdv, (ftnlen)sizeof(real));
	e_wsfe();
	goto L8000;
/*                                                                       TSTR369 */
/* ---------          I)  FOR WEIR AND ORIFICE OUTLETS COMBINED           TSTR370 */
/*                                                                       TSTR371 */
L4900:
	dt2 = _BLNK__1.dt * .5f;
	for (ii = 1; ii <= 11; ++ii) {
	    depth = _BLNK__1.dumdep[ii - 1];
	    _BLNK__1.stor = _BLNK__1.dumstr[ii - 1];
	    qout = 0.f;
	    dd = depth - orifht;
	    if (dd > 0.f) {
		qout += cdaout * sqrt(dd * 64.4f);
	    }
	    _BLNK__1.out1[_BLNK__1.kstor + ii * 10 - 11] = qout * dt2;
	    h__ = depth - weirht;
	    if (h__ > 0.f) {
		qout += weirl * 3.33f * h__ * sqrt(h__);
	    }
	    _BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) - 3] = qout * dt2;
/* L4950: */
	    _BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) - 3] = qout * dt2 + 
		    _BLNK__1.stor;
	}
	s_wsfe(&io___65);
	do_fio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) 
		    - 3], (ftnlen)sizeof(real));
	}
	for (ii = 1; ii <= 11; ++ii) {
	    do_fio(&c__1, (char *)&_BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) 
		    - 3], (ftnlen)sizeof(real));
	}
	e_wsfe();
	goto L8000;
/*                                                                       TSTR387 */
/* ------------------ READ RESERVOIR INITIAL CONDITIONS ------------------TSTR388 */
/*                                                                       TSTR389 */
/*                   STORO  = STORAGE (CU.FT.) AT T = 0                  TSTR390 */
/*                   QOUTO  = OUTFLOW RATE (CFS) AT T = 0                TSTR391 */
L8000:
	s_rsfe(&io___66);
	do_fio(&c__1, (char *)&_BLNK__1.storo[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.qouto[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_rsfe();
	_BLNK__1.storl[_BLNK__1.kstor - 1] = _BLNK__1.storo[_BLNK__1.kstor - 
		1];
/*                                                                       TSTR395 */
/* ------------------ READ STORAGE UNIT UNIT COSTS -----------------------TSTR396 */
/*                                                                       TSTR397 */
	s_rsfe(&io___67);
	do_fio(&c__1, (char *)&_BLNK__1.cpcuyd[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cpacre[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cps[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_rsfe();
/*                                                                       TSTR400 */
	_BLNK__1.iflood[_BLNK__1.kstor - 1] = 0;
/*                                                                       TSTR402 */
/* L8888: */
    }
/*                                                                       TSTR404 */
    goto L9999;
/*                                                                       TSTR406 */
/* ------------------ ERROR MESSAGES -------------------------------------TSTR407 */
/*                                                                       TSTR408 */
L901:
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___68);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR414 */
L902:
    s_wsfe(&io___69);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR419 */
L903:
    s_wsfe(&io___70);
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.depmax[_BLNK__1.kstor - 1], (ftnlen)
	    sizeof(real));
    do_fio(&c__1, (char *)&adepth[10], (ftnlen)sizeof(real));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR426 */
L904:
    s_wsfe(&io___71);
    do_fio(&c__1, (char *)&_BLNK__1.isttyp[_BLNK__1.kstor - 1], (ftnlen)
	    sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR431 */
L905:
    s_wsfe(&io___72);
    do_fio(&c__1, (char *)&_BLNK__1.istmod[_BLNK__1.kstor - 1], (ftnlen)
	    sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR436 */
L906:
    s_wsfe(&io___73);
    do_fio(&c__1, (char *)&_BLNK__1.istout[_BLNK__1.kstor - 1], (ftnlen)
	    sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR441 */
/* L907: */
    s_wsfe(&io___74);
    do_fio(&c__1, (char *)&istinf, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTR446 */
/*                                                                       TSTR447 */
L9999:
    return 0;
} /* tstrdt_ */

#undef qo2
#undef qo1


