/* STRDAT.f -- translated by f2c (version 20200916).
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
    real conver;
    integer khour, kmin, l, kmod, nflag;
    real big, head1, head2, qdesyn, qqif, waou[7], wain[7], qqou[7], qqin[7], 
	    warm[7], qqrl, bdif, qqrm[7], bdou[7], bdin[7], bcou[7], bcin[7], 
	    bdrl, ssif, ssin[7], ssou[7], scou[7], scin[7], ssrm[7], ssrl, 
	    coif, corl, adepth[11], aasurf[11];
    integer itreat[7], istor, iprint, icost;
    real hrfd;
    integer modsiz, ichem, icl2;
    real screen, qqifmx, desf;
    integer irange, kntdf;
    real triba, seda, sqm, sreffh, breffh;
    integer nunith;
    real uareah, oprama;
    integer ichemh;
    real hm, voldaf;
    integer itable, modcst;
    real totcst, recirc, ovrdaf, tsurfa, ovrsed;
    integer nsed, jm[7];
    real wtrmt5;
    integer nscrn;
    real scrcap, suarea, fareab;
    integer nms;
    real areams, volcon, volsed, alumut, bdint[7], ssint[7], waint[7], bdout[
	    7], ssout[7], waout[7], warmt[7], bdrmt[7], ssrmt[7], chemut[8], 
	    cl2ut[8], qmod[20], wtrmt1, qqrmt[7], qqout[7], qqrmmx[7], qqoumx[
	    7], qqrmmn[7], qqoumn[7], bcrmt[7], bcout[7], bcrmmx[7], bcoumx[7]
	    , bcrmmn[7], bcoumn[7], scrmt[7], scout[7], scrmmx[7], scoumx[7], 
	    scrmmn[7], scoumn[7], bdrm[7], bcrm[7], scrm[7];
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    real qin[150], bodin[150], susin[150], colin[150], qinst, qoust, qinstl, 
	    qoustl, storl, qouto, storo;
    integer isprin, ipol;
    real depmax, qomax, depth, aterm[11], ao2dt2[11], bdepth[11], bstor[11], 
	    dumstr[11], dumdep[11], volin[150], volout[150], stor, cumin, 
	    cumout, sbod, sss, scol, bodout, susout, colout;
    integer istmod, isttyp, istout;
    real qpump, dstart, dstop, dton, stormx, dtpump, dtmore, storf, aplan, 
	    cland, cstor, cps, ctotal, cpcuyd, cpacre;
    integer lp, jp, lprev, label;
    real detent[150], frac[150];
} stbk_;

#define stbk_1 stbk_

Extern struct {
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

/* Table of constant values */

static integer c__1 = 1;
static integer c__11 = 11;
static doublereal c_b80 = 1.5;

/* Subroutine */ int strdat_(void)
{
    /* Format strings */
    static char fmt_501[] = "(10i5)";
    static char fmt_602[] = "(\002 \002,20x,\002CHARACTERISTICS OF STORAGE U"
	    "NIT ARE\002,/,\002 \002,25x,\002OUTLET TYPE  =\002,i3,/,\002 "
	    "\002,25x,\002STORAGE MODE =\002,i3,/,\002 \002,25x,\002STORAGE T"
	    "YPE =\002,i3)";
    static char fmt_502[] = "(2i10)";
    static char fmt_603[] = "(\0020\002,20x,\002IPOL =\002,i2,\002, PRINT CO"
	    "NTROL (ISPRIN) =\002,i2)";
    static char fmt_511[] = "(f10.2,i10)";
    static char fmt_611[] = "(\0020\002,20x,\002NATURAL RESERVOIR, WITH MAX."
	    " DEPTH =\002,f7.2,\002 FT.\002,10x,\002 11 DEPTH/AREA PARAMETERS"
	    " ARE\002,/,\002 \002,25x,4(\002DEPTH(FT) AREA(SQ.FT)\002,4x))";
    static char fmt_512[] = "(4(f10.2,f10.0))";
    static char fmt_612[] = "(\002 \002,23x,f10.2,f10.0,5x,f10.2,f10.0,5x,f1"
	    "0.2,f10.0,5x,f10.2,f10.0)";
    static char fmt_513[] = "(2f10.0,f10.5)";
    static char fmt_613[] = "(\0020\002,15x,\002MAN-MADE RESERVOIR, WITH MAX"
	    ". DEPTH =\002,f7.2,\002 FT.,  AND CHARACTERISTICS\002,/,\002 "
	    "\002,25x,\002BASE AREA =\002,f10.0,\002 SQ.FT.,\002,7x,\002BASE "
	    "CIRCUMF. =\002,f10.0,\002 FT.,\002,6x,\002COT(SIDESLOPE) =\002,f"
	    "10.5)";
    static char fmt_521[] = "(f10.3)";
    static char fmt_621[] = "(\002 \002,20x,\002RESERVOIR OUTLET CONTROL BY "
	    "GRAVITY WITH FIXED ORIFICE\002,/,\002 \002,20x,\002ORIFICE AREA*"
	    "CD =\002,f10.3,\002 SQ.FT,  DT =\002,f10.2,\002 SEC. (FROM INPUT"
	    " HYDROGRAPH)\002,/,\002 \002,20x,\002NOTE..\002,/,\002 \002,23x"
	    ",\002ORIFICE CENTERLINE ASSUMED AT TANK DEPTH = 0, WHEN STORAGE "
	    "= 0\002)";
    static char fmt_522[] = "(2f10.3)";
    static char fmt_622[] = "(\002 \002,20x,\002RESERVOIR OUTLET CONTROL BY "
	    "GRAVITY WITH FIXED WEIR\002,/,\002 \002,20x,\002WEIR HEIGHT ="
	    "\002,f6.2,\002 FT, WEIR LENGTH =\002,f7.2,\002 FT,  DT =\002,f10"
	    ".2,\002 SEC. (FROM INPUT HYDROGRAPH)\002)";
    static char fmt_526[] = "(3f10.3)";
    static char fmt_626[] = "(\002 \002,20x,\002RESERVOIR OUTFLOW BY FIXED-R"
	    "ATE PUMPING\002,/,\002 \002,20x,\002PUMPING RATE =\002,f7.2,\002"
	    " CFS, PUMPING START\002,\002 DEPTH =\002,f6.2,\002 FT, PUMPING S"
	    "TOP DEPTH =\002,f6.2,\002 FT\002)";
    static char fmt_627[] = "(\0020****** WARNING. STOP DEPTH SHOULD BE LESS"
	    " THAN START\002,\002 DEPTH\002,/,\002 \002,10x,\002RESET STOP DE"
	    "PTH TO\002,f6.2,\002 FT\002)";
    static char fmt_631[] = "(\002 \002,20x,4(\002DEPTH(FT) STOR(CU.FT)\002,"
	    "4x))";
    static char fmt_632[] = "(\002 \002,18x,f9.2,f11.0,5x,f9.2,f11.0,5x,f9.2"
	    ",f11.0,5x,f9.2,f11.0)";
    static char fmt_641[] = "(\002 \002,20x,\002THE TWO SETS OF 11 STORAGE P"
	    "ARAMETERS, FOR DT =\002,f10.3,\002 SEC., ARE..\002,/,\002 \002,1"
	    "1x,\002ATERM.. \002,11f10.0,/,\002 \002,11x,\002AO2DT2..\002,11f"
	    "10.0)";
    static char fmt_646[] = "(\002 \002,20x,\002STORAGE BETWEEN PUMP START A"
	    "ND STOP LEVELS =\002,f12.2,\002 TIMES (QPUMP*DT)\002)";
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
    static char fmt_561[] = "(f10.2)";
    static char fmt_661[] = "(\002 \002,20x,\002ASSUMED UNIT COST (EXCAVATIO"
	    "N, LINING, ETC.) =\002,f5.2,\002 $/CU.YD.\002)";
    static char fmt_691[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. STRDAT)\002)";
    static char fmt_692[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. STRDAT)\002)";
    static char fmt_693[] = "(\0020THE MAX. DEPTH, DEPMAX =\002,f7.2,\002 FT"
	    ", IS OUTSIDE DEPTH PARAMETER RANGE.  LARGEST DEPTH PARAMETER, AD"
	    "EPTH(11) =\002,f7.2)";
    static char fmt_694[] = "(\0020 *** ISTTYP =\002,i3,\002, IS OF A TYPE N"
	    "OT PRESENTLY MODELED\002)";
    static char fmt_695[] = "(\0020 *** ISTMOD =\002,i3,\002, IS OF A TYPE N"
	    "OT PRESENTLY MODELED\002)";
    static char fmt_696[] = "(\0020 *** ISTOUT =\002,i3,\002, IS OF A TYPE N"
	    "OT PRESENTLY MODELED\002)";
    static char fmt_697[] = "(\0020 *** ISTINF =\002,i3,\002, IS OF A TYPE N"
	    "OT PRESENTLY MODELED\002)";

    /* System generated locals */
    doublereal d__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void);
    double sqrt(doublereal), pow_dd(doublereal *, doublereal *);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static real h__;
    static integer i__;
    static real dt2;
    static integer mmm;
    static real dvr, area, dstp, qout, area2, area1, basea, basec;
    static integer kflag;
    static real weirl, dstrt;
    extern /* Subroutine */ int interp_(real *, real *, integer *, real *, 
	    real *, integer *);
    static real cotslo, cdaout, weirht, ddepth, storhi, storlo, stordv, 
	    pumpdv;
    static integer istinf;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___2 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___3 = { 0, 5, 0, fmt_502, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___5 = { 0, 5, 0, fmt_511, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_611, 0 };
    static cilist io___7 = { 0, 5, 0, fmt_512, 0 };
    static cilist io___9 = { 0, 6, 0, fmt_612, 0 };
    static cilist io___11 = { 0, 5, 0, fmt_511, 0 };
    static cilist io___12 = { 0, 5, 0, fmt_513, 0 };
    static cilist io___17 = { 0, 6, 0, fmt_613, 0 };
    static cilist io___18 = { 0, 5, 0, fmt_521, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_621, 0 };
    static cilist io___21 = { 0, 5, 0, fmt_522, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_622, 0 };
    static cilist io___25 = { 0, 5, 0, fmt_526, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_626, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_627, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___33 = { 0, 6, 0, fmt_632, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___35 = { 0, 6, 0, fmt_632, 0 };
    static cilist io___38 = { 0, 6, 0, fmt_641, 0 };
    static cilist io___40 = { 0, 6, 0, fmt_641, 0 };
    static cilist io___48 = { 0, 6, 0, fmt_646, 0 };
    static cilist io___49 = { 0, 6, 0, fmt_647, 0 };
    static cilist io___50 = { 0, 5, 0, fmt_551, 0 };
    static cilist io___51 = { 0, 5, 0, fmt_561, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_661, 0 };
    static cilist io___53 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_692, 0 };
    static cilist io___55 = { 0, 6, 0, fmt_693, 0 };
    static cilist io___56 = { 0, 6, 0, fmt_694, 0 };
    static cilist io___57 = { 0, 6, 0, fmt_695, 0 };
    static cilist io___58 = { 0, 6, 0, fmt_696, 0 };
    static cilist io___59 = { 0, 6, 0, fmt_697, 0 };


    tblk_1.dt *= 60.f;
/*                                                                       STRD 32 */
    s_rsfe(&io___1);
    do_fio(&c__1, (char *)&stbk_1.istmod, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.isttyp, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.istout, (ftnlen)sizeof(integer));
    e_rsfe();
/*                                                                       STRD 35 */
/*                   NOTE..   OPERATIONAL OPTIONS INDICATED BY '*'       STRD 36 */
/*                                                                       STRD 37 */
/*                   ISTMOD = STORAGE MODE (ROUTING, HOLDING, ETC)       STRD 38 */
/*               *          = 1 = IN-LINE                                STRD 39 */
/*                          = 2 = OFF-LINE                               STRD 40 */
/*                          = 3 = INTRASYSTEM                            STRD 41 */
/*                          = 4 = REROUTING                              STRD 42 */
/*                   ISTTYP = STORAGE STRUCTURE (NATURAL, TANK, BAG)     STRD 43 */
/*               *          = 1 = IRREGULAR (NATURAL) RESERVOIR          STRD 44 */
/*               *          = 2 = GEOMETRIC (REGULAR) RESERVOIR - COVEREDSTRD 45 */
/*               *          = 3 = GEOMETRIC (REGULAR) RESERVOIR - UNCOVERSTRD 46 */
/*                          = 4 = INTRASYSTEM                            STRD 47 */
/*                          = 5 = RUBBER BAG                             STRD 48 */
/* -EXCLUDED          ISTEXS = EXCESS FLOW HANDLING (BYPASS, BACK-UP, FLOOSTRD 49 */
/* -EXCLUDED                 = 1 = BYPASS FRACTION CONTINUOUSLY, UNDER GRASTRD 50 */
/* -EXCLUDED                 = 2 = BYPASS FRACTION CONTINUOUSLY, CONTROLLESTRD 51 */
/* -EXCLUDED                 = 3 = BYPASS ALL, AFTER SURCHARGE BEGINS (CONSTRD 52 */
/* -EXCLUDED                 = 4 = BACK UP                                STRD 53 */
/* -EXCLUDED                 = 5 = PASS THROUGH (UNDER HEAD)              STRD 54 */
/* -EXCLUDED      *          = 6 = FLOODS (AND SIMULATION TERMINATES)     STRD 55 */
/*                   ISTOUT = OUTLET TYPE (GRAVITY, PUMP)                STRD 56 */
/*               *          = 1 = GRAVITY WITH FIXED ORIFICE             STRD 57 */
/*               *          = 2 = GRAVITY WITH FIXED WEIR                STRD 58 */
/*                          = 3 = GRAVITY WITH FIXED SIDE-WEIR           STRD 59 */
/*                          = 4 = GRAVITY WITH FIXED SIPHON              STRD 60 */
/*                          = 5 = NEW PUMPS                              STRD 61 */
/*               *          = 6 = EXISTING PUMPS                         STRD 62 */
/*                          = 7 = ADJUSTABLE VALVE WITH GRAVITY          STRD 63 */
/*                          = 8 = SLUICE GATE WITH GRAVITY               STRD 64 */
/* -EXCLUDED          ISTBUP = BACK-UP EFFECTS (YES/NO)                   STRD 65 */
/* -EXCLUDED                 = 1 = NO                                     STRD 66 */
/* -EXCLUDED                 = 2 = YES, UPSTREAM OF INLET POINT           STRD 67 */
/* -EXCLUDED                 = 3 = YES, UPSTREAM OF OUTLET POINT          STRD 68 */
/*                                                                       STRD 69 */
    s_wsfe(&io___2);
    do_fio(&c__1, (char *)&stbk_1.istout, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.istmod, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.isttyp, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       STRD 75 */
/*                   IPOL   = 1 = SOLIDS PRESENT (100% EFFICIENT PLUG FLOSTRD 76 */
/*                          = 2 = SOLIDS PRESENT (100% EFFICIENT MIXING) STRD 77 */
/*                   IPRINT = 0 = NO PRINTOUT EACH TIME-STEP (SUMMARY POSSTRD 78 */
/*                          = 1 = PRINTOUT ALL TIME-STEP SOLUTIONS (EACH STRD 79 */
/*                   ICOST  = 0 = NO COST SUMMARY                        STRD 80 */
/*                   ICOST  = 1 = COST SUMMARY INCLUDED                  STRD 81 */
/*                                                                       STRD 82 */
    s_rsfe(&io___3);
    do_fio(&c__1, (char *)&stbk_1.ipol, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.isprin, (ftnlen)sizeof(integer));
    e_rsfe();
    s_wsfe(&io___4);
    do_fio(&c__1, (char *)&stbk_1.ipol, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.isprin, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       STRD 87 */
/* ---------          READ RESERVOIR PARAMETERS                           STRD 88 */
/*                                                                       STRD 89 */
/*                                                                       STRD 90 */
/*                   BRANCH TO STORAGE TYPE (ISTTYP)                     STRD 91 */
/*                                                                       STRD 92 */
/* L1000: */
    if (stbk_1.isttyp == 1) {
	goto L1100;
    }
    if (stbk_1.isttyp == 2) {
	goto L1200;
    }
    if (stbk_1.isttyp == 3) {
	goto L1200;
    }
/* C    IF (ISTTYP .EQ. 4)  GO TO                                         STRD 96 */
/* C    IF (ISTTYP .EQ. 5)  GO TO                                         STRD 97 */
    goto L904;
/*                                                                       STRD 99 */
/*                   A)  FOR IRREGULAR (NATURAL) RESERVOIR               STRD100 */
/*                                                                       STRD101 */
L1100:
    s_rsfe(&io___5);
    do_fio(&c__1, (char *)&stbk_1.depmax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.icl2, (ftnlen)sizeof(integer));
    e_rsfe();
/*                   DEPMAX = MAX. ALLOWABLE DEPTH IN RESERVOIR (FT.)    STRD104 */
    s_wsfe(&io___6);
    do_fio(&c__1, (char *)&stbk_1.depmax, (ftnlen)sizeof(real));
    e_wsfe();
    s_rsfe(&io___7);
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.adepth[i__ - 1], (ftnlen)sizeof(real))
		;
	do_fio(&c__1, (char *)&_BLNK__1.aasurf[i__ - 1], (ftnlen)sizeof(real))
		;
    }
    e_rsfe();
/*                   ADEPTH = DATA DEPTH (FT), 0 - DEPMAX.               STRD111 */
/*                   AASURF = DATA SURF. AREA OF NAT. RESERVOIR (SQ. FT.)STRD112 */
    s_wsfe(&io___9);
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&_BLNK__1.adepth[i__ - 1], (ftnlen)sizeof(real))
		;
	do_fio(&c__1, (char *)&_BLNK__1.aasurf[i__ - 1], (ftnlen)sizeof(real))
		;
    }
    e_wsfe();
    if (_BLNK__1.adepth[10] < stbk_1.depmax) {
	goto L903;
    }
/*                                                                       STRD117 */
    interp_(_BLNK__1.adepth, _BLNK__1.aasurf, &c__11, &stbk_1.depmax, &
	    stbk_1.aplan, &kflag);
/*                                                                       STRD119 */
    if (kflag != 0) {
	goto L901;
    }
    stbk_1.aplan *= 1.25f;
    goto L2000;
/*                                                                       STRD123 */
/*                   B)  FOR REGULAR (MAN-MADE) RESERVOIR                STRD124 */
/*                                                                       STRD125 */
L1200:
    s_rsfe(&io___11);
    do_fio(&c__1, (char *)&stbk_1.depmax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.icl2, (ftnlen)sizeof(integer));
    e_rsfe();
    s_rsfe(&io___12);
    do_fio(&c__1, (char *)&basea, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&basec, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cotslo, (ftnlen)sizeof(real));
    e_rsfe();
/*                   BASEA  = BASE AREA OF RESERVOIR (SQ.FT.)            STRD129 */
/*                   BASEC  = BASE CIRCUMF. OF RESERVOIR (FT.)           STRD130 */
/*                   COTSLO = COTAN OF SIDESLOPE ANGLE (HORIZ/VERT)      STRD131 */
    _BLNK__1.adepth[0] = 0.f;
    _BLNK__1.aasurf[0] = basea;
    for (mmm = 2; mmm <= 11; ++mmm) {
	_BLNK__1.adepth[mmm - 1] = _BLNK__1.adepth[mmm - 2] + stbk_1.depmax / 
		10.f;
	_BLNK__1.aasurf[mmm - 1] = basea;
/* L1: */
    }
    stbk_1.aplan = (basea + basec * cotslo * stbk_1.depmax) * 1.25f;
    s_wsfe(&io___17);
    do_fio(&c__1, (char *)&stbk_1.depmax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&basea, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&basec, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cotslo, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       STRD145 */
/* ---------          READ OUTLET CONTROL DATA                            STRD146 */
/*                                                                       STRD147 */
/*                   BRANCH TO OUTLET TYPE (ISTOUT)                      STRD148 */
/*                                                                       STRD149 */
L2000:
    if (stbk_1.istout == 1) {
	goto L2100;
    }
    if (stbk_1.istout == 2) {
	goto L2200;
    }
/* C    IF (ISTOUT .EQ. 3)  GO TO                                         STRD152 */
/* C    IF (ISTOUT .EQ. 4)  GO TO                                         STRD153 */
/* C    IF (ISTOUT .EQ. 5)  GO TO                                         STRD154 */
    if (stbk_1.istout == 6) {
	goto L2600;
    }
/* C    IF (ISTOUT .EQ. 7)  GO TO                                         STRD156 */
/* C    IF (ISTOUT .EQ. 8)  GO TO                                         STRD157 */
    goto L906;
/*                                                                       STRD159 */
/*                   A)  OUTLET BY GRAVITY WITH FIXED ORIFICE            STRD160 */
/*                                                                       STRD161 */
L2100:
    s_rsfe(&io___18);
    do_fio(&c__1, (char *)&cdaout, (ftnlen)sizeof(real));
    e_rsfe();
/*                   CDAOUT = OUTLET ORIFICE AREA * DISCHARGE COEFFICIENTSTRD164 */
    s_wsfe(&io___20);
    do_fio(&c__1, (char *)&cdaout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    e_wsfe();
    stbk_1.qomax = cdaout * sqrt(stbk_1.depmax * 64.4f);
/*                                                                       STRD172 */
    goto L3000;
/*                                                                       STRD174 */
/*                   B)  OUTLET BY GRAVITY WITH FIXED WEIR               STRD175 */
/*                                                                       STRD176 */
L2200:
    s_rsfe(&io___21);
    do_fio(&c__1, (char *)&weirht, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&weirl, (ftnlen)sizeof(real));
    e_rsfe();
/*                   WEIRHT = RES. DEPTH (FT) WHEN SURF. AT WEIR ELEV.   STRD179 */
/*                   WEIRL  = WEIR LENGTH (FT)                           STRD180 */
/*                   WEIRQ  = 3.33*(DEPTH-WEIRHT)**1.5  (CFS/FT)         STRD181 */
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&weirht, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&weirl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    e_wsfe();
    d__1 = (doublereal) (stbk_1.depmax - weirht);
    stbk_1.qomax = weirl * 3.33f * pow_dd(&d__1, &c_b80);
/*                                                                       STRD187 */
    goto L3000;
/*                                                                       STRD189 */
/*                   F) OUTLET BY EXISTING PUMPS                         STRD190 */
/*                                                                       STRD191 */
L2600:
    s_rsfe(&io___25);
    do_fio(&c__1, (char *)&stbk_1.qpump, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.dstart, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.dstop, (ftnlen)sizeof(real));
    e_rsfe();
/*                   QPUMP  = CONSTANT PUMPED OUTFLOW RATE (CFS)         STRD194 */
/*                   DSTART = RESERVOIR DEPTH AT START OF PUMPING (FT)   STRD195 */
/*                   DSTOP  = RESERVOIR DEPTH AT END   OF PUMPING (FT)   STRD196 */
    s_wsfe(&io___26);
    do_fio(&c__1, (char *)&stbk_1.qpump, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.dstart, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.dstop, (ftnlen)sizeof(real));
    e_wsfe();
    stbk_1.qomax = stbk_1.qpump;
    if (stbk_1.dstart > stbk_1.dstop) {
	goto L3000;
    }
/*                                                                       STRD203 */
    stbk_1.dstop = stbk_1.dstart - .5f;
    s_wsfe(&io___27);
    e_wsfe();
    goto L3000;
/*                                                                       STRD209 */
/*                   END OF INPUT PARAMETERS FOR STORAGE UNITS           STRD210 */
/*                                                                       STRD211 */
/*                                                                       STRD212 */
/* ------------------ COMPUTE DEPTH/STORAGE RELATION (ARRAY) -------------STRD213 */
/*                                                                       STRD214 */
/*                   NOTE                                                STRD215 */
/*                    RUBBER BAG AND INTRASYSTEM DO NOT HAVE 'DEPTH'     STRD216 */
/*                                                                       STRD217 */
/*                   BRANCH TO STORAGE TYPE (ISTTYP)                     STRD218 */
/*                                                                       STRD219 */
L3000:
    if (stbk_1.isttyp == 1) {
	goto L3100;
    }
    if (stbk_1.isttyp == 2) {
	goto L3200;
    }
    if (stbk_1.isttyp == 3) {
	goto L3200;
    }
/* C    IF (ISTTYP .EQ. 4)  GO TO                                         STRD223 */
/* C    IF (ISTTYP .EQ. 5)  GO TO                                         STRD224 */
    goto L904;
/*                                                                       STRD226 */
/* ---------          A)  FOR 'NATURAL' RESERVOIR                         STRD227 */
/*                                                                       STRD228 */
L3100:
    ddepth = stbk_1.depmax / 10.f;
    if (stbk_1.istout == 2 || stbk_1.istout == 3) {
	ddepth = weirht / 3.f;
    }
    stbk_1.dumdep[0] = 0.f;
    stbk_1.depth = 0.f;
/*                                                                       STRD234 */
    interp_(_BLNK__1.adepth, _BLNK__1.aasurf, &c__11, &stbk_1.depth, &area, &
	    kflag);
/*                                                                       STRD236 */
    if (kflag != 0) {
	goto L901;
    }
    area2 = area;
    stbk_1.dumstr[0] = 0.f;
    for (i__ = 2; i__ <= 11; ++i__) {
	area1 = area2;
	if ((stbk_1.istout == 2 || stbk_1.istout == 3) && i__ == 5) {
	    ddepth = (stbk_1.depmax - weirht) / 7.f;
	}
	stbk_1.dumdep[i__ - 1] = stbk_1.dumdep[i__ - 2] + ddepth;
	stbk_1.depth = stbk_1.dumdep[i__ - 1];
/*                                                                       STRD246 */
	interp_(_BLNK__1.adepth, _BLNK__1.aasurf, &c__11, &stbk_1.depth, &
		area, &kflag);
/*                                                                       STRD248 */
	if (kflag != 0) {
	    goto L901;
	}
	area2 = area;
/* L3150: */
	stbk_1.dumstr[i__ - 1] = stbk_1.dumstr[i__ - 2] + ddepth * .5f * (
		area1 + area2);
    }
    s_wsfe(&io___32);
    e_wsfe();
    s_wsfe(&io___33);
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&stbk_1.dumdep[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&stbk_1.dumstr[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    goto L3300;
/*                                                                       STRD258 */
/* ---------          B)  FOR MAN-MADE RESERVOIR                          STRD259 */
/*                                                                       STRD260 */
L3200:
    ddepth = stbk_1.depmax / 10.f;
    if (stbk_1.istout == 2 || stbk_1.istout == 3) {
	ddepth = weirht / 3.f;
    }
    stbk_1.dumdep[0] = 0.f;
    stbk_1.depth = 0.f;
    stbk_1.dumstr[0] = 0.f;
    for (i__ = 2; i__ <= 11; ++i__) {
	if ((stbk_1.istout == 2 || stbk_1.istout == 3) && i__ == 5) {
	    ddepth = (stbk_1.depmax - weirht) / 7.f;
	}
	stbk_1.dumdep[i__ - 1] = stbk_1.dumdep[i__ - 2] + ddepth;
/* L3250: */
	stbk_1.dumstr[i__ - 1] = (basea + basec * .5f * stbk_1.dumdep[i__ - 1]
		 * cotslo) * stbk_1.dumdep[i__ - 1];
    }
    s_wsfe(&io___34);
    e_wsfe();
    s_wsfe(&io___35);
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&stbk_1.dumdep[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&stbk_1.dumstr[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
/*                                                                       STRD274 */
L3300:
    for (i__ = 1; i__ <= 11; ++i__) {
	stbk_1.bstor[i__ - 1] = stbk_1.dumstr[i__ - 1];
/* L3350: */
	stbk_1.bdepth[i__ - 1] = stbk_1.dumdep[i__ - 1];
    }
/*                                                                       STRD278 */
/*     CALL INTERP(BDEPTH,BSTOR,11,DEPMAX,STORMX,KFLAG)                  STRD279 */
    stbk_1.stormx = stbk_1.bstor[10];
/*                                                                       STRD281 */
/*     IF (KFLAG .NE. 0)  GO TO 901                                      STRD282 */
/*                                                                       STRD283 */
/*                   END OF DEPTH/STORAGE COMPUTATIONS                   STRD284 */
/*                                                                       STRD285 */
/* ------------------ BRANCH TO STORAGE MODE (ISTMOD) --------------------STRD286 */
/*                                                                       STRD287 */
    if (stbk_1.istmod == 1) {
	goto L4000;
    }
/* C    IF (ISTMOD .EQ. 2)  GO TO                                         STRD289 */
/* C    IF (ISTMOD .EQ. 3)  GO TO                                         STRD290 */
/* C    IF (ISTMOD .EQ. 4)  GO TO                                         STRD291 */
    goto L905;
/*                                                                       STRD293 */
/* ------------------ COMPUTE AND PRINT ROUTING PARAMETERS -------------- STRD294 */
/*                                                                       STRD295 */
/*                   BRANCH TO OUTLET TYPE (ISTOUT)                      STRD296 */
/*                                                                       STRD297 */
L4000:
    if (stbk_1.istout == 1) {
	goto L4100;
    }
    if (stbk_1.istout == 2) {
	goto L4200;
    }
/* C    IF (ISTOUT .EQ. 3)  GO TO                                         STRD300 */
/* C    IF (ISTOUT .EQ. 4)  GO TO                                         STRD301 */
    if (stbk_1.istout == 5) {
	goto L8000;
    }
    if (stbk_1.istout == 6) {
	goto L4600;
    }
/* C    IF (ISTOUT .EQ. 7)  GO TO                                         STRD304 */
/* C    IF (ISTOUT .EQ. 8)  GO TO                                         STRD305 */
    goto L906;
/*                                                                       STRD307 */
/* ------------       COMPUTE AND PRINT ROUTING PARAMETERS      --------- STRD308 */
/*                                                                       STRD309 */
/* ---------          A)  FOR ORIFICE OUTLET                              STRD310 */
/*                                                                       STRD311 */
L4100:
    dt2 = tblk_1.dt * .5f;
    for (i__ = 1; i__ <= 11; ++i__) {
	stbk_1.depth = stbk_1.dumdep[i__ - 1];
	stbk_1.stor = stbk_1.dumstr[i__ - 1];
	qout = cdaout * sqrt(stbk_1.depth * 64.4f);
/*                                                                       STRD317 */
	stbk_1.ao2dt2[i__ - 1] = qout * dt2;
/* L4150: */
	stbk_1.aterm[i__ - 1] = qout * dt2 + stbk_1.stor;
    }
    s_wsfe(&io___38);
    do_fio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&stbk_1.aterm[i__ - 1], (ftnlen)sizeof(real));
    }
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&stbk_1.ao2dt2[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    goto L8000;
/*                                                                       STRD326 */
/* ---------          B)  FOR WEIR OUTLET                                 STRD327 */
/*                                                                       STRD328 */
L4200:
    dt2 = tblk_1.dt * .5f;
    for (i__ = 1; i__ <= 11; ++i__) {
	stbk_1.depth = stbk_1.dumdep[i__ - 1];
	stbk_1.stor = stbk_1.dumstr[i__ - 1];
	h__ = stbk_1.depth - weirht;
	qout = 0.f;
	if (h__ > 0.f) {
	    qout = weirl * 3.33f * h__ * sqrt(h__);
	}
/*                                                                       STRD336 */
	stbk_1.ao2dt2[i__ - 1] = qout * dt2;
/* L4250: */
	stbk_1.aterm[i__ - 1] = qout * dt2 + stbk_1.stor;
    }
    s_wsfe(&io___40);
    do_fio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&stbk_1.aterm[i__ - 1], (ftnlen)sizeof(real));
    }
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&stbk_1.ao2dt2[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    goto L8000;
/*                                                                       STRD342 */
/* --------------     CHECK BUFFER VOLUME FOR PUMPED OUTFLOW     ---------STRD343 */
/*                                                                       STRD344 */
L4600:
    dstrt = stbk_1.dstart;
    interp_(stbk_1.dumdep, stbk_1.dumstr, &c__11, &dstrt, &storhi, &kflag);
/*                                                                       STRD347 */
    if (kflag != 0) {
	goto L901;
    }
/*                                                                       STRD349 */
    dstp = stbk_1.dstop;
    interp_(stbk_1.dumdep, stbk_1.dumstr, &c__11, &dstp, &storlo, &kflag);
/*                                                                       STRD352 */
    if (kflag != 0) {
	goto L901;
    }
    stordv = storhi - storlo;
    pumpdv = stbk_1.qpump * tblk_1.dt;
    dvr = stordv / pumpdv;
    if (dvr < 1.f) {
	goto L4650;
    }
/*                                                                       STRD358 */
    s_wsfe(&io___48);
    do_fio(&c__1, (char *)&dvr, (ftnlen)sizeof(real));
    e_wsfe();
    goto L8000;
/*                                                                       STRD363 */
L4650:
    s_wsfe(&io___49);
    do_fio(&c__1, (char *)&storhi, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&storlo, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stordv, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&pumpdv, (ftnlen)sizeof(real));
    e_wsfe();
    goto L8000;
/*                                                                       STRD380 */
/* ------------------ READ RESERVOIR INITIAL CONDITIONS ------------------STRD381 */
/*                                                                       STRD382 */
/*                   STORO  = STORAGE (CU.FT.) AT T = 0                  STRD383 */
/*                   QOUTO  = OUTFLOW RATE (CFS) AT T = 0                STRD384 */
L8000:
    s_rsfe(&io___50);
    do_fio(&c__1, (char *)&stbk_1.storo, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.qouto, (ftnlen)sizeof(real));
    e_rsfe();
/*                                                                       STRD387 */
/* ------------------ READ STORAGE UNIT UNIT COSTS -----------------------STRD388 */
/*                                                                       STRD389 */
    s_rsfe(&io___51);
    do_fio(&c__1, (char *)&stbk_1.cpcuyd, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___52);
    do_fio(&c__1, (char *)&stbk_1.cpcuyd, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       STRD395 */
/* L8888: */
/*                                                                       STRD397 */
    goto L9999;
/*                                                                       STRD399 */
/* ------------------ ERROR MESSAGES -------------------------------------STRD400 */
/*                                                                       STRD401 */
L901:
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___53);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD407 */
L902:
    s_wsfe(&io___54);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD412 */
L903:
    s_wsfe(&io___55);
    do_fio(&c__1, (char *)&stbk_1.depmax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.adepth[10], (ftnlen)sizeof(real));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD418 */
L904:
    s_wsfe(&io___56);
    do_fio(&c__1, (char *)&stbk_1.isttyp, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD423 */
L905:
    s_wsfe(&io___57);
    do_fio(&c__1, (char *)&stbk_1.istmod, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD428 */
L906:
    s_wsfe(&io___58);
    do_fio(&c__1, (char *)&stbk_1.istout, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD433 */
/* L907: */
    s_wsfe(&io___59);
    do_fio(&c__1, (char *)&istinf, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       STRD438 */
/*                                                                       STRD439 */
L9999:
    tblk_1.dt /= 60.f;
    return 0;
} /* strdat_ */

