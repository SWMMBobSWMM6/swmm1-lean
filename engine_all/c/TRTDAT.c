/* TRTDAT.f -- translated by f2c (version 20200916).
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
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

Extern struct {
    integer name__[84]	/* was [4][21] */;
} blk1_;

#define blk1_1 blk1_

Extern struct {
    real qqarr[150], bdarr[150];
} blk2_;

#define blk2_1 blk2_

Extern struct {
    real qin[150], bodin[150], susin[150], colin[150], qinst, qoust, qinstl, 
	    qoustl, storl, qouto, storo;
    integer isprin, ipol;
    real depmax, qcmax, depth, aterm[11], ao2dt2[11], bdepth[11], bstor[11], 
	    dumstr[11], dumdep[11], volin[150], volout[150], stor, cumin, 
	    cumout, sbod, sss, scol, bodout, susout, colout;
    integer istmod, isttyp, istout;
    real qpump, dstart, dstop, dton, stormx, dtpump, dtmore, storf, aplan, 
	    cland, cstor, cps, ctotal, cpcuyd, cpacre;
    integer lp, jp, lprev, label;
    real detent[150], frac[150];
} stbk_;

#define stbk_1 stbk_

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int trtdat_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0020INPUT DATA FOR TREATMENT PACKAGE FOLLOW"
	    "S\002)";
    static char fmt_501[] = "(10i5)";
    static char fmt_602[] = "(\0020\002,///,\0020\002,27x,\002CHARACTISTICS "
	    "OF THE TREATMENT PACKAGE ARE\002,/,\0020\002,32x,\002LEVEL\002,5"
	    "x,\002MODE\002,10x,\002PROCESS\002,//,\0020\002,34x,\0020\002,8x,"
	    "\0020\002,i1,8x,4a4)";
    static char fmt_603[] = "(\002 \002,34x,i1,8x,i2,8x,4a4)";
    static char fmt_604[] = "(\002 \002,34x,i1,8x,i2,29x,\002(BYPASS)\002)";
    static char fmt_502[] = "(4i10)";
    static char fmt_605[] = "(\0020\002,75x,\002 IPRINT =\002,i2,\002,  ICOS"
	    "T =\002,i2,\002,  IRANGE =\002,i2,\002,   ITABLE =\002,i2)";
    static char fmt_608[] = "(\0020\002,//,\0020\002,5x,\002DESIGN STORM USE"
	    "D.\002,\002  TREATMENT CAPACITY WILL BE SELECTED TO SUIT.\002,//,"
	    "\0020\002,15x,\002DESIGN FLOWRATE =\002,f10.2,\002 CFS.\002,/"
	    ",\002 \002,20x,\002(=\002f6.3,\002 TIMES MAXIMUM ARRIVAL RATE O"
	    "F\002,f10.2,\002 CFS.)\002)";
    static char fmt_503[] = "(f10.2)";
    static char fmt_609[] = "(\0020\002,5x,\002SPECIFIED TREATMENT CAPACITY "
	    "USED.\002,/,\0020\002,15x,\002DESIGN FLOWRATE =\002,f10.2,\002 C"
	    "FS.\002)";
    static char fmt_680[] = "(\002 \002,15x,\002TREATMENT SYSTEM INCLUDES MO"
	    "DULE UNITS\002,/,\002 \002,20x,\002DESIGN FLOW IS THEREFORE INCR"
	    "EASED TO NEXT\002,\002 LARGEST MODULE SIZE\002,/,\002 \002,20x"
	    ",\002ADJUSTED DESIGN FLOWRATE =\002,f10.2,\002 CFS., =\002,f10.2,"
	    "\002 MGD.\002,/,\002 \002,20x,\002(KMOD =\002,i3,\002)\002)";
    static char fmt_606[] = "(\0020\002,15x,\002NO STORAGE FROM A SEPARATE S"
	    "TORAGE MODEL\002,\002 IS ASSOCIATED WITH THIS TREATMENT MODEL"
	    "\002)";
    static char fmt_681[] = "(\0020\002,5x,\002DESIGN FLOW INPUT TO TREATMEN"
	    "T WIL BE CONSIDERABLY RESTRICTED BY MAXIMUM POSSIBLE OUTFLOW\002,"
	    "\002 FROM STORAGE =\002,f10.2,\002 CFS\002,/,\002 \002,20x,\002T"
	    "HEREFORE REDUCE TREATMENT DESIGN FLOW\002)";
    static char fmt_611[] = "(\0020\002,15x,\002BAR RACKS NOT INCLUDED  (LEV"
	    "EL 1)\002)";
    static char fmt_612[] = "(\0020\002,15x,\002PRELIMINARY TREATMENT BY MEC"
	    "HANICALLY CLEANED \002,\002BAR RACKS  (LEVEL 1)\002,/,\002 \002,"
	    "20x,\002NUMBER OF SCREENS   =\002,i7,/,\002 \002,20x,\002CAPACIT"
	    "Y PER SCREEN =\002,f10.2,\002 CFS\002,/,\002 \002,20x,\002SUBMER"
	    "GED AREA      =\002,f10.2,\002 SQ.FT. (PERPENDICULAR TO THE FLOW)"
	    "\002,/,\002 \002,20x,\002FACE AREA OF BARS   =\002,f10.2,\002 SQ"
	    ".FT.\002)";
    static char fmt_621[] = "(\0020\002,15x,\002INFLOW BY GRAVITY (NO PUMPIN"
	    "G)  (LEVEL 2)\002)";
    static char fmt_522[] = "(f10.2)";
    static char fmt_622[] = "(\0020\002,15x,\002INFLOW BY INLET PUMPING (LEV"
	    "EL 2)\002,/,\002 \002,20x,\002PUMPED HEAD =\002,f7.2,\002 FT. WA"
	    "TER\002)";
    static char fmt_631[] = "(\0020\002,15x,\002NO PRIMARY TREATMENT INCLUDE"
	    "D  (LEVEL 3)\002)";
    static char fmt_450[] = "(2i5,3f10.2)";
    static char fmt_453[] = "(\0020\002,15x,\002TREATMENT BY DISSOLVED AIR F"
	    "LOATATION  (LEVEL 3)\002,/21x,\002MODULE SIZE       =\002,i7,"
	    "\002 MGD\002/21x,\002NUMBER OF UNITS   =\002,i7/21x,\002TOTAL DE"
	    "SIGN FLOW =\002,f7.2,\002 MGD, =\002,f7.2,\002 CFS\002,/,\002"
	    " \002,20x,\002DESIGN OVERFLOW RATE =\002,f10.2,\002 GPD/SF,  (50"
	    "00 SUGGESTED)\002,/,\002 \002,20x,\002RECIRCULATION FLOW   =\002"
	    ",f10.2,\002 PERCENT  (15 SUGGESTED)\002,/,\002 \002,20x,\002TANK"
	    " DEPTH           =\002,f10.2,\002 FEET\002,/,\002 \002,20x,\002T"
	    "OTAL SURFACE AREA   =\002,f10.2,\002 SQ.FT.\002)";
    static char fmt_455[] = "(\002 \002,20x,\002CHEMICALS WILL BE ADDED\002)";
    static char fmt_456[] = "(\002 \002,20x,\002NO CHEMICALS ADDED\002)";
    static char fmt_457[] = "(\002 \002,20x,\002CHLORINE WILL BE ADDED\002)";
    static char fmt_458[] = "(\002 \002,20x,\002NO CHLORINE ADDED\002)";
    static char fmt_461[] = "(\0020\002,15x,\002TREATMENT BY FINE SCREENS"
	    "\002,\002 (AHEAD OF DISSOLVED AIR FLOATATION)  (LEVEL 3)\002)";
    static char fmt_462[] = "(\0020\002,15x,\002TREATMENT BY FINE SCREENS"
	    "\002)";
    static char fmt_460[] = "(\002 \002,20x,\002TOTAL SCREEN AREA =\002,f10."
	    "0,\002 SQUARE FEET\002)";
    static char fmt_535[] = "(2f10.2,i10)";
    static char fmt_635[] = "(\0020\002,15x,\002TREATMENT BY SEDIMENTATION ("
	    "LEVEL 3)\002,\002 - (NO ASSOCIATED STORAGE)\002,/,\002 \002,20x"
	    ",\002DESIGN OVERFLOW RATE =\002,f10.2,\002 GPD/SQ.FT.\002,\002  "
	    "(1600 SUGGESTED)\002,/,\002 \002,20x,\002SED TANK DEPTH       "
	    "=\002,f10.2,\002 FEET\002,4x,\002  (8 FEET SUGGESTED)\002,/,\002 "
	    "\002,20x,\002NUMBER OF SED TANKS  =\002,i10,/,\002 \002,20x,\002"
	    "SURFACE AREA         =\002,f10.2,\002 SQ.FT./TANK\002)";
    static char fmt_636[] = "(\0020\002,15x,\002TREATMENT BY SEDIMENTATION I"
	    "N ASSOCIATED\002,\002 STORAGE - SEE LEVEL 0 ABOVE\002)";
    static char fmt_641[] = "(\0020\002,15x,\002NO SECONDARY TREATMENT INCLU"
	    "DED  (LEVEL 4)\002)";
    static char fmt_642[] = "(\0020\002,15x,\002TREATMENT BY MICROSTRAINER"
	    "S\002,/,\002 \002,20x,\002NUMBER OF UNITS      =\002,i10,/,\002"
	    " \002,20x,\002CAPACITY PER UNIT    =\002,f10.2,\002 MGD\002,/"
	    ",\002 \002,20x,\002SUBMERGED SCREEN AREA=\002,f10.2,\002 SQ.FT. "
	    "PER UNIT\002)";
    static char fmt_543[] = "(f10.2,i10,2f10.2)";
    static char fmt_643[] = "(\0020\002,15x,\002TREATMENT BY HIGH RATE FILTE"
	    "RS (LEVEL 4)\002,/,\002 \002,20x,\002NUMBER OF UNITS           "
	    "=\002,i10,/,\002 \002,20x,\002FILTER AREA PER UNIT      =\002,f1"
	    "0.2,\002 SQ.FT\002,/,\002 \002,20x,\002MAX. OPERATING RATE      "
	    " =\002,f10.2,\002 GPM/SQ.FT.\002,/,\002 \002,20x,\002SOLIDS REMO"
	    "VAL EFFICIENCY =\002,f10.2,\002 PERCENT\002,/,\002 \002,20x,\002"
	    "BOD REMOVAL EFFICIENCY    =\002,f10.2,\002 PERCENT\002,/,\002"
	    " \002,20x,\002MAX. DESIGN HEAD LOSS     =\002,f10.2,\002 FT.\002"
	    ",/,\002 \002,20x,\002MAX. SOLIDS HOLDING CAP.  =\002,f10.2,\002 "
	    "LB/SQ.FT. (AT MAX H AND Q)\002)";
    static char fmt_651[] = "(\0020\002,15x,\002NO EFFLUENT SCREENS  (LEVEL "
	    "5)\002)";
    static char fmt_652[] = "(\0020\002,15x,\002TREATMENT BY EFFLUENT SCREEN"
	    "S (LEVEL 5)\002,\002 (FOR AESTHETIC IMPROVEMENTS)\002,/,\002 "
	    "\002,20x,\002MODULE SIZE =\002,f10.2,\002 MGD, (MAX = 64.6 MGD."
	    ")\002,/,\002 \002,20x,\002NO. UNITS   =\002,i7)";
    static char fmt_661[] = "(\0020\002,15x,\002OUTFLOW BY GRAVITY (NO PUMPI"
	    "NG)  (LEVEL 6)\002)";
    static char fmt_662[] = "(\0020\002,15x,\002OUTFLOW BY OUTLET PUMPING (L"
	    "EVEL 6)\002,/,\002 \002,20x,\002PUMPED HEAD =\002,f7.2,\002 FT. "
	    "WATER\002)";
    static char fmt_671[] = "(\0020\002,15x,\002NO CHLORINE CONTACT TANK FOR"
	    " OUTFLOW  (LEVEL 7)\002)";
    static char fmt_672[] = "(\0020\002,15x,\002TREATMENT BY CHLORINE CONTAC"
	    "T TANK (LEVEL 7)\002,/,\002 \002,20x,\002NUMBER OF DOSING UNITS ="
	    "\002,i10,/,\002 \002,20x,\002DOSING RATE PER UNIT   =\002,f10.2"
	    ",\002 LB/DAY\002,/,\002 \002,20x,\002MAXIMUM DEMAND RATE    ="
	    "\002,f10.2,\002 LB/DAY\002,/,\002 \002,20x,\002VOLUME OF CONTACT"
	    " TANK =\002,f10.0,\002 CU.FT, AT 15 MIN. DETENTION TIME\002)";
    static char fmt_570[] = "(2i5)";
    static char fmt_690[] = "(\0020*** ITREAT(\002,i1,\002) = \002,i2,\002 I"
	    "S OF A TYPE NOT PRESENTLY MODELED.  EXECUTION STOPPED\002)";
    static char fmt_691[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. TRTDAT)\002)";
    static char fmt_692[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. TRTDAT)\002)";
    static char fmt_693[] = "(\0020***\002,5x,\002QDESYN =\002,f10.2,\002 MG"
	    "D IS LARGER THAN MAXIMUM AVAILABLE COMBINATION OF MODULE SIZES "
	    "=\002,f10.2,\002 MGD.\002,/,\0020\002,8x,\002MODEL IS INADEQUATE"
	    ", SO TERMINATE EXECUTION.\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), s_rsfe(cilist *), do_fio(integer *
	    , char *, ftnlen), e_rsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, j, k, j1, j2, j3, j4, j5, j6, j7, lr;
    static real qu, bcif, deep, qrat;
    static integer kflag;
    static real sedep, capms;
    static integer neven, kpass;
    static real cl2dem, unesn, pcl2dm, pcl2mx;
    extern /* Subroutine */ int trchek_(void);
    static real qdsmgd;
    static integer nounit;
    extern /* Subroutine */ int strdat_(void);
    static real sednum;
    static integer noesun;
    static real unesno, qqesun, capucl;
    static integer nunitc;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___2 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___17 = { 0, 5, 0, fmt_502, 0 };
    static cilist io___18 = { 0, 6, 0, fmt_605, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_608, 0 };
    static cilist io___21 = { 0, 5, 0, fmt_503, 0 };
    static cilist io___22 = { 0, 6, 0, fmt_609, 0 };
    static cilist io___25 = { 0, 6, 0, fmt_680, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_606, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_681, 0 };
    static cilist io___33 = { 0, 6, 0, fmt_611, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_612, 0 };
    static cilist io___35 = { 0, 6, 0, fmt_621, 0 };
    static cilist io___36 = { 0, 5, 0, fmt_522, 0 };
    static cilist io___37 = { 0, 6, 0, fmt_622, 0 };
    static cilist io___38 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___39 = { 0, 5, 0, fmt_450, 0 };
    static cilist io___41 = { 0, 6, 0, fmt_453, 0 };
    static cilist io___42 = { 0, 6, 0, fmt_455, 0 };
    static cilist io___43 = { 0, 6, 0, fmt_456, 0 };
    static cilist io___44 = { 0, 6, 0, fmt_457, 0 };
    static cilist io___45 = { 0, 6, 0, fmt_458, 0 };
    static cilist io___46 = { 0, 6, 0, fmt_461, 0 };
    static cilist io___47 = { 0, 6, 0, fmt_462, 0 };
    static cilist io___48 = { 0, 6, 0, fmt_460, 0 };
    static cilist io___49 = { 0, 5, 0, fmt_535, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_635, 0 };
    static cilist io___53 = { 0, 6, 0, fmt_636, 0 };
    static cilist io___54 = { 0, 6, 0, fmt_457, 0 };
    static cilist io___55 = { 0, 6, 0, fmt_458, 0 };
    static cilist io___56 = { 0, 6, 0, fmt_641, 0 };
    static cilist io___58 = { 0, 6, 0, fmt_642, 0 };
    static cilist io___59 = { 0, 5, 0, fmt_543, 0 };
    static cilist io___62 = { 0, 6, 0, fmt_643, 0 };
    static cilist io___63 = { 0, 6, 0, fmt_456, 0 };
    static cilist io___64 = { 0, 6, 0, fmt_455, 0 };
    static cilist io___65 = { 0, 6, 0, fmt_651, 0 };
    static cilist io___70 = { 0, 6, 0, fmt_652, 0 };
    static cilist io___71 = { 0, 6, 0, fmt_661, 0 };
    static cilist io___72 = { 0, 5, 0, fmt_522, 0 };
    static cilist io___73 = { 0, 6, 0, fmt_662, 0 };
    static cilist io___74 = { 0, 6, 0, fmt_671, 0 };
    static cilist io___77 = { 0, 6, 0, fmt_672, 0 };
    static cilist io___78 = { 0, 5, 0, fmt_570, 0 };
    static cilist io___79 = { 0, 6, 0, fmt_690, 0 };
    static cilist io___81 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___82 = { 0, 6, 0, fmt_692, 0 };
    static cilist io___83 = { 0, 6, 0, fmt_693, 0 };


/*                                                                       TRTD 32 */
    s_wsfe(&io___1);
    e_wsfe();
    s_rsfe(&io___2);
    do_fio(&c__1, (char *)&_BLNK__1.istor, (ftnlen)sizeof(integer));
    for (k = 1; k <= 7; ++k) {
	do_fio(&c__1, (char *)&_BLNK__1.itreat[k - 1], (ftnlen)sizeof(integer)
		);
    }
    e_rsfe();
/*                                                                       TRTD 37 */
/*                   NOTE..   OPERATIONAL OPTIONS INDICATED BY '*'       TRTD 38 */
/*                                                                       TRTD 39 */
/*                   ISTOR     = INDICATOR TO SEPARATE STORAGE MODELING  TRTD 40 */
/*               *             = 01 = NONE                               TRTD 41 */
/*                             = 02 = FLOW THRU STORAGE MODELED SEPARATELTRTD 42 */
/*                   ITREAT(1) = TREATMENT PARAMETER (LEVEL 1 = BAR RACKSTRTD 43 */
/*               *             = 11 = NO BAR RACKS (BYPASS)              TRTD 44 */
/*               *             = 12 = BAR RACKS                          TRTD 45 */
/*                   ITREAT(2) = TREATMENT PARAMETER (LEVEL 2 = INLET PUMTRTD 46 */
/*               *             = 21 = GRAVITY = NO PUMPING (BYPASS)      TRTD 47 */
/*                             = 22 = PUMPING (STATION)                  TRTD 48 */
/*                   ITREAT(3) = TREATMENT PARAMETER (LEVEL 3 = PRIMARY) TRTD 49 */
/*               *             = 31 = NONE (BYPASS)                      TRTD 50 */
/*               *             = 32 = DISSOLVED AIR FLOATATION           TRTD 51 */
/*               *             = 33 = FINE SCREENS & DISS AIR FLOATATION TRTD 52 */
/*               *             = 34 = FINE SCREENS (ONLY)                TRTD 53 */
/*               *             = 35 = SEDIMENTATION                      TRTD 54 */
/*                   ITREAT(4) = TREATMENT PARAMETER (LEVEL 4 = SECONDARYTRTD 55 */
/*               *             = 41 = NONE (BYPASS)                      TRTD 56 */
/*               *             = 42 = MICROSTRAINERS                     TRTD 57 */
/*               *             = 43 = HIGH RATE FILTERS                  TRTD 58 */
/*                   ITREAT(5) = TREATMENT PARAMETER (LEVEL 5 = EFFLUENT TRTD 59 */
/*               *             = 51 = NO EFFLUENT SCREENS                TRTD 60 */
/*               *             = 52 = EFFLUENT SCREENS                   TRTD 61 */
/*                   ITREAT(6) = TREATMENT PARAMETER (LEVEL 6 = OUTLET PUTRTD 62 */
/*               *             = 61 = GRAVITY = NO PUMPING (BYPASS)      TRTD 63 */
/*                             = 62 = PUMPING (STATION)                  TRTD 64 */
/*                   ITREAT(7) = TREATMENT PARAMETER (LEVEL 7 = CL2 CONTATRTD 65 */
/*               *             = 71 = NO CONTACT TANK (BYPASS)           TRTD 66 */
/*               *             = 72 = CONTACT TANK                       TRTD 67 */
/*                                                                       TRTD 68 */
    s_wsfe(&io___4);
    do_fio(&c__1, (char *)&_BLNK__1.istor, (ftnlen)sizeof(integer));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (_BLNK__1.istor << 2) - 5],
		 (ftnlen)sizeof(integer));
    }
    e_wsfe();
    for (_BLNK__1.l = 1; _BLNK__1.l <= 7; ++_BLNK__1.l) {
	lr = _BLNK__1.itreat[_BLNK__1.l - 1] - _BLNK__1.l * 10;
/*                                                                       TRTD 76 */
	switch (_BLNK__1.l) {
	    case 1:  goto L1;
	    case 2:  goto L2;
	    case 3:  goto L3;
	    case 4:  goto L4;
	    case 5:  goto L5;
	    case 6:  goto L6;
	    case 7:  goto L7;
	}
/*                                                                       TRTD 78 */
L1:
	j1 = lr + 2;
	_BLNK__1.jm[0] = j1;
	goto L8;
L2:
	j2 = lr + 4;
	_BLNK__1.jm[1] = j2;
	goto L8;
L3:
	j3 = lr + 6;
	if (lr == 5 && _BLNK__1.istor == 2) {
	    j3 = 21;
	}
	_BLNK__1.jm[2] = j3;
	goto L8;
L4:
	j4 = lr + 11;
	_BLNK__1.jm[3] = j4;
	goto L8;
L5:
	j5 = lr + 14;
	_BLNK__1.jm[4] = j5;
	goto L8;
L6:
	j6 = lr + 16;
	_BLNK__1.jm[5] = j6;
	goto L8;
L7:
	j7 = lr + 18;
	_BLNK__1.jm[6] = j7;
/*                                                                       TRTD100 */
L8:
	j = _BLNK__1.jm[_BLNK__1.l - 1];
/*                                                                       TRTD102 */
	if (lr == 1) {
	    goto L10;
	}
	s_wsfe(&io___15);
	do_fio(&c__1, (char *)&_BLNK__1.l, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.itreat[_BLNK__1.l - 1], (ftnlen)
		sizeof(integer));
	for (i__ = 1; i__ <= 4; ++i__) {
	    do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j << 2) - 5], (ftnlen)
		    sizeof(integer));
	}
	e_wsfe();
	goto L20;
L10:
	s_wsfe(&io___16);
	do_fio(&c__1, (char *)&_BLNK__1.l, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.itreat[_BLNK__1.l - 1], (ftnlen)
		sizeof(integer));
	e_wsfe();
L20:
	;
    }
/*                                                                       TRTD110 */
    trchek_();
/*                                                                       TRTD112 */
/* L30: */
    if (_BLNK__1.nflag == 0) {
	goto L9999;
    }
/*                                                                       TRTD114 */
/*                   IPRINT = 0 = NO PRINTOUT EACH TIME-STEP (SUMMARY POSTRTD115 */
/*                          = 1 = PRINTOUT SOLUTION EACH TIME-STEP (QUANTTRTD116 */
/*                          = 2 = PRINTOUT SOLUTION EACH TIME-STEP (QUALITRTD117 */
/*                   ICOST  = 0 = NO COST COMPUTATIONS AND SUMMARY       TRTD118 */
/*                          = 1 = COMPUTE COSTS AND SUMMARIZE            TRTD119 */
/*                   IRANGE = 0 = QUANTITY RANGES (MAX,AV,MIN) NOT SUMMARTRTD120 */
/*                          = 1 = QUANTITY RANGES (MAX,AV,MIN) SUMMARIZEDTRTD121 */
/*                   ITABLE = 0 = INFLOWS,OUTFLOWS NOT SUMMARIZED IN FINATRTD122 */
/*                          = 1 = INFLOWS AND OUTFLOWS SUMMARIZED IN FINATRTD123 */
/*                                                                       TRTD124 */
    s_rsfe(&io___17);
    do_fio(&c__1, (char *)&_BLNK__1.iprint, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.icost, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.irange, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.itable, (ftnlen)sizeof(integer));
    e_rsfe();
    s_wsfe(&io___18);
    do_fio(&c__1, (char *)&_BLNK__1.iprint, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.icost, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.irange, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.itable, (ftnlen)sizeof(integer));
    e_wsfe();
    kpass = 0;
    if (_BLNK__1.desf <= 0.f) {
	goto L50;
    }
    _BLNK__1.qdesyn = _BLNK__1.qqifmx * _BLNK__1.desf;
    s_wsfe(&io___20);
    do_fio(&c__1, (char *)&_BLNK__1.qdesyn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.desf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqifmx, (ftnlen)sizeof(real));
    e_wsfe();
    goto L60;
L50:
    s_rsfe(&io___21);
    do_fio(&c__1, (char *)&_BLNK__1.qdesyn, (ftnlen)sizeof(real));
    e_rsfe();
L55:
    s_wsfe(&io___22);
    do_fio(&c__1, (char *)&_BLNK__1.qdesyn, (ftnlen)sizeof(real));
    e_wsfe();
L60:
    if (_BLNK__1.itreat[2] > 31) {
	goto L70;
    }
    if (_BLNK__1.itreat[3] > 41) {
	goto L70;
    }
    if (_BLNK__1.itreat[4] > 51) {
	goto L70;
    }
    _BLNK__1.kmod = 1;
    _BLNK__1.qmod[0] = _BLNK__1.qdesyn / 1.547f;
    goto L90;
L70:
    qdsmgd = _BLNK__1.qdesyn / 1.547f;
/*                                                                       TRTD152 */
/*                   SEARCH FOR SMALLEST MODULE SIZE (MGD) .GT. QDSMGD   TRTD153 */
/*                                                                       TRTD154 */
    _BLNK__1.qmod[0] = 5.f;
    _BLNK__1.qmod[1] = 10.f;
    _BLNK__1.qmod[2] = 15.f;
    _BLNK__1.qmod[3] = 20.f;
    _BLNK__1.qmod[4] = 25.f;
    _BLNK__1.qmod[5] = 30.f;
    _BLNK__1.qmod[6] = 35.f;
    _BLNK__1.qmod[7] = 50.f;
    _BLNK__1.qmod[8] = 75.f;
    _BLNK__1.qmod[9] = 100.f;
    _BLNK__1.qmod[10] = 125.f;
    _BLNK__1.qmod[11] = 150.f;
    _BLNK__1.qmod[12] = 200.f;
    _BLNK__1.qmod[13] = 250.f;
    _BLNK__1.qmod[14] = 300.f;
    _BLNK__1.qmod[15] = 350.f;
    _BLNK__1.qmod[16] = 400.f;
    _BLNK__1.qmod[17] = 450.f;
    _BLNK__1.qmod[18] = 500.f;
    for (k = 1; k <= 19; ++k) {
	if (_BLNK__1.qmod[k - 1] - qdsmgd >= 0.f) {
	    goto L80;
	} else {
	    goto L75;
	}
L75:
	;
    }
    goto L903;
L80:
    _BLNK__1.qdesyn = _BLNK__1.qmod[k - 1] * 1.547f;
    _BLNK__1.kmod = k;
    if (_BLNK__1.kmod < 8) {
	goto L49;
    }
    if (_BLNK__1.kmod < 13) {
	goto L51;
    }
    if (_BLNK__1.kmod < 20) {
	goto L52;
    }
    goto L903;
/*                                                                       TRTD184 */
L49:
    _BLNK__1.modsiz = 5;
    nounit = _BLNK__1.qmod[_BLNK__1.kmod - 1] / 5.f + .1f;
    goto L53;
/*                                                                       TRTD188 */
L51:
    _BLNK__1.modsiz = 25;
    nounit = _BLNK__1.qmod[_BLNK__1.kmod - 1] / 25.f + .1f;
    goto L53;
/*                                                                       TRTD192 */
L52:
    _BLNK__1.modsiz = 50;
    nounit = _BLNK__1.qmod[_BLNK__1.kmod - 1] / 50.f + .1f;
/*                                                                       TRTD195 */
L53:
    s_wsfe(&io___25);
    do_fio(&c__1, (char *)&_BLNK__1.qdesyn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qmod[_BLNK__1.kmod - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&_BLNK__1.kmod, (ftnlen)sizeof(integer));
    e_wsfe();
L90:
/*                                                                       TRTD204 */
/*                   FIND CHLORINATOR CAPACITY REQUIRED = PCL2MX (LB/DAY)TRTD205 */
/*                                                                       TRTD206 */
    pcl2mx = 0.f;
    i__1 = tblk_1.ndt;
    for (tblk_1.kdt = 1; tblk_1.kdt <= i__1; ++tblk_1.kdt) {
	if (blk2_1.qqarr[tblk_1.kdt - 1] > 0.f) {
	    goto L92;
	}
	bcif = 0.f;
	goto L94;
L92:
	bcif = blk2_1.bdarr[tblk_1.kdt - 1] * 16050.f / (blk2_1.qqarr[
		tblk_1.kdt - 1] * tblk_1.dt * 60.f);
L94:
	cl2dem = bcif / 10.f;
	if (cl2dem < 6.f) {
	    cl2dem = 6.f;
	}
	if (cl2dem > 25.f) {
	    cl2dem = 25.f;
	}
	pcl2dm = cl2dem * _BLNK__1.qdesyn * .646f * 8.35f;
/* L96: */
	if (pcl2dm > pcl2mx) {
	    pcl2mx = pcl2dm;
	}
    }
/*                                                                       TRTD218 */
/* ---------          READ TREATMENT PARAMETERS                           TRTD219 */
/*                                                                       TRTD220 */
/* ---------          LEVEL 0 BRANCH (FOR ASSOCIATED STORAGE)             TRTD221 */
/*                                                                       TRTD222 */
    if (kpass == 1) {
	goto L1000;
    }
    switch (_BLNK__1.istor) {
	case 1:  goto L800;
	case 2:  goto L900;
    }
/*                                                                       TRTD225 */
/*                   01)  FOR NO ASSOCIATED STORAGE                      TRTD226 */
/*                                                                       TRTD227 */
L800:
    s_wsfe(&io___30);
    e_wsfe();
    goto L1000;
/*                                                                       TRTD232 */
/*                   02)  FOR ASSOCIATED STORAGE                         TRTD233 */
/*                                                                       TRTD234 */
L900:
    strdat_();
/*                                                                       TRTD236 */
    qrat = _BLNK__1.qdesyn / stbk_1.qcmax;
    if (qrat < 1.2f) {
	goto L1000;
    }
    s_wsfe(&io___32);
    do_fio(&c__1, (char *)&stbk_1.qcmax, (ftnlen)sizeof(real));
    e_wsfe();
    _BLNK__1.qdesyn = stbk_1.qcmax;
    kpass = 1;
    goto L55;
/*                                                                       TRTD247 */
/* ---------          LEVEL 1 BRANCH (FOR TREATMENT BY BAR RACKS)         TRTD248 */
/*                                                                       TRTD249 */
L1000:
    k = _BLNK__1.itreat[0] - 10;
    _BLNK__1.l = 1;
    switch (k) {
	case 1:  goto L1100;
	case 2:  goto L1200;
    }
/*                                                                       TRTD253 */
/*                   11)  FOR NO BAR RACKS                               TRTD254 */
/*                                                                       TRTD255 */
L1100:
    s_wsfe(&io___33);
    e_wsfe();
    goto L2000;
/*                                                                       TRTD259 */
/*                   12)  FOR BAR RACKS                                  TRTD260 */
/*                                                                       TRTD261 */
L1200:
    _BLNK__1.nscrn = _BLNK__1.qdesyn / 240.f;
    if (_BLNK__1.nscrn < 2) {
	_BLNK__1.nscrn = 2;
    }
    _BLNK__1.scrcap = _BLNK__1.qdesyn / _BLNK__1.nscrn;
    _BLNK__1.suarea = _BLNK__1.scrcap / 3.f;
    _BLNK__1.fareab = _BLNK__1.suarea * 1.4f;
    s_wsfe(&io___34);
    do_fio(&c__1, (char *)&_BLNK__1.nscrn, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.scrcap, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.suarea, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.fareab, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       TRTD275 */
/* ---------          LEVEL 2 BRANCH (FOR INLET PUMPING)                  TRTD276 */
/*                                                                       TRTD277 */
L2000:
    k = _BLNK__1.itreat[1] - 20;
    _BLNK__1.l = 2;
    switch (k) {
	case 1:  goto L2100;
	case 2:  goto L2200;
    }
/*                                                                       TRTD281 */
/*                   21)  FOR GRAVITY INLET (NO PUMPING, = BYPASS)       TRTD282 */
/*                                                                       TRTD283 */
L2100:
    s_wsfe(&io___35);
    e_wsfe();
    goto L3000;
/*                                                                       TRTD287 */
/*                   22)  FOR INLET PUMPING (STATION)                    TRTD288 */
/*                                                                       TRTD289 */
L2200:
    s_rsfe(&io___36);
    do_fio(&c__1, (char *)&_BLNK__1.head1, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___37);
    do_fio(&c__1, (char *)&_BLNK__1.head1, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       TRTD295 */
/* ---------          LEVEL 3 BRANCH (FOR PRIMARY TREATMENT)              TRTD296 */
/*                                                                       TRTD297 */
L3000:
    k = _BLNK__1.itreat[2] - 30;
    _BLNK__1.l = 3;
    switch (k) {
	case 1:  goto L3100;
	case 2:  goto L3200;
	case 3:  goto L3200;
	case 4:  goto L3400;
	case 5:  goto L3500;
    }
/*                                                                       TRTD301 */
/*                   31)  FOR NO PRIMARY TREATMENT (BYPASS)              TRTD302 */
/*                                                                       TRTD303 */
L3100:
    s_wsfe(&io___38);
    e_wsfe();
    goto L4000;
/*                                                                       TRTD307 */
/*                   32) & 33)  FOR DISSOLVED AIR FLOATATION             TRTD308 */
/*                                                                       TRTD309 */
L3200:
    s_rsfe(&io___39);
    do_fio(&c__1, (char *)&_BLNK__1.ichem, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.icl2, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.ovrdaf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.recirc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&deep, (ftnlen)sizeof(real));
    e_rsfe();
    _BLNK__1.tsurfa = (_BLNK__1.recirc * .01f + 1.f) * _BLNK__1.qdesyn * 1e6f 
	    / (_BLNK__1.ovrdaf * 1.547f);
/* ??     DETMIN = TSURFA*DEEP/((1.0+0.01*RECIRC)*QDESYN*60.0)            TRTD313 */
/*                   OVRDAF = DESIGN OVERFLOW RATE, GPD/SF (5000.00 SUGGETRTD314 */
/*                   RECIRC = RECIRCULATION FLOW, PERCENT (15.00 SUGGESTETRTD315 */
/*                   TSURFA = TOTAL SURFACE AREA, SQ.FT                  TRTD316 */
/*                   DETMIN = DETENTION TIME, MIN                        TRTD317 */
    _BLNK__1.voldaf = _BLNK__1.tsurfa * deep;
    s_wsfe(&io___41);
    do_fio(&c__1, (char *)&_BLNK__1.modsiz, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&nounit, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.qmod[_BLNK__1.kmod - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&_BLNK__1.qdesyn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ovrdaf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.recirc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&deep, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.tsurfa, (ftnlen)sizeof(real));
    e_wsfe();
    if (_BLNK__1.ichem > 0) {
	s_wsfe(&io___42);
	e_wsfe();
    }
    if (_BLNK__1.ichem == 0) {
	s_wsfe(&io___43);
	e_wsfe();
    }
    if (_BLNK__1.icl2 > 0) {
	s_wsfe(&io___44);
	e_wsfe();
    }
    if (_BLNK__1.icl2 == 0) {
	s_wsfe(&io___45);
	e_wsfe();
    }
    if (_BLNK__1.itreat[2] == 33) {
	goto L3400;
    }
    goto L4000;
/*                                                                       TRTD340 */
/*                   33) & 34)  FOR FINE SCREENS                         TRTD341 */
/*                                                                       TRTD342 */
L3400:
    _BLNK__1.screen = _BLNK__1.qdesyn * 449.f / 50.f;
/*  SCREEN=AREA OF SCREENS ASSUMING DESIGN HYDRAULIC LOADING OF 50 GPM/SQTRTD344 */
    if (_BLNK__1.itreat[2] == 33) {
	s_wsfe(&io___46);
	e_wsfe();
    }
    if (_BLNK__1.itreat[2] == 34) {
	s_wsfe(&io___47);
	e_wsfe();
    }
    s_wsfe(&io___48);
    do_fio(&c__1, (char *)&_BLNK__1.screen, (ftnlen)sizeof(real));
    e_wsfe();
    goto L4000;
/*                                                                       TRTD353 */
/*                   35)  FOR SEDIMENTATION                              TRTD354 */
/*                                                                       TRTD355 */
L3500:
    switch (_BLNK__1.istor) {
	case 1:  goto L3550;
	case 2:  goto L3600;
    }
/*                   SED TANKS TO BE INSTALLED (NO ASSOCIATED STORAGE)   TRTD357 */
L3550:
    s_rsfe(&io___49);
    do_fio(&c__1, (char *)&_BLNK__1.ovrsed, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sedep, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.icl2, (ftnlen)sizeof(integer));
    e_rsfe();
/*                   NOTE:  SEDEP MAY VARY AS TANK FILLS                 TRTD360 */
/*                   ASSUME 10000 SQ. FT. PER UNIT (70 BY 140 FT)        TRTD361 */
/*                   OVRSED = OVERFLOW RATE IN SED TANK, (GPD/SF)        TRTD362 */
/*                   NO MODULES REQUIRED HERE                            TRTD363 */
    sednum = _BLNK__1.qmod[_BLNK__1.kmod - 1] * 1e6f / (_BLNK__1.ovrsed * 
	    1e4f);
    _BLNK__1.nsed = sednum + 1.f;
    _BLNK__1.seda = sednum * 1e4f / _BLNK__1.nsed;
    _BLNK__1.volsed = _BLNK__1.seda * sedep * _BLNK__1.nsed;
    s_wsfe(&io___52);
    do_fio(&c__1, (char *)&_BLNK__1.ovrsed, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sedep, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.nsed, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.seda, (ftnlen)sizeof(real));
    e_wsfe();
    goto L3900;
/*                   SEDIMENTATION IN ASSOCIATED STORAGE UNIT            TRTD378 */
/*                   INPUT HANDLED IN LEVEL 0                            TRTD379 */
L3600:
    s_wsfe(&io___53);
    e_wsfe();
L3900:
    if (_BLNK__1.icl2 > 0) {
	s_wsfe(&io___54);
	e_wsfe();
    }
    if (_BLNK__1.icl2 == 0) {
	s_wsfe(&io___55);
	e_wsfe();
    }
/*                                                                       TRTD385 */
/* ---------          LEVEL 4 BRANCH (FOR SECONDARY TREATMENT)            TRTD386 */
/*                                                                       TRTD387 */
L4000:
    k = _BLNK__1.itreat[3] - 40;
    _BLNK__1.l = 4;
    switch (k) {
	case 1:  goto L4100;
	case 2:  goto L4200;
	case 3:  goto L4300;
    }
/*                                                                       TRTD391 */
/*                   41)  FOR NO SECONDARY TREATMENT (BYPASS)            TRTD392 */
/*                                                                       TRTD393 */
L4100:
    s_wsfe(&io___56);
    e_wsfe();
    goto L5000;
/*                                                                       TRTD397 */
/*                   42)  FOR MICROSTRAINERS                             TRTD398 */
/*                                                                       TRTD399 */
/*                   DESIGN LOADING = 40 GPM/SQ.FT OF SUBMERGED AREA     TRTD400 */
L4200:
    if (_BLNK__1.qmod[_BLNK__1.kmod - 1] >= 25.f) {
	goto L4210;
    }
/*                   QDESYN .LT. 25 MGD                                  TRTD402 */
    _BLNK__1.nms = _BLNK__1.kmod;
    capms = 5.f;
    _BLNK__1.areams = _BLNK__1.qmod[_BLNK__1.kmod - 1] * 694.44444444444446f /
	     (_BLNK__1.nms * 40.f);
/*                   NMS    = NO. OF MICROSTRAINER UNITS                 TRTD406 */
/*                   CAPMS  = CAPACITY PER UNIT (MGD)                    TRTD407 */
/*                   AREAMS = SUBMERGED SCREEN AREA (SQ.FT/UNIT)         TRTD408 */
    goto L4220;
/*                   QDESYN .GE. 25 MGD                                  TRTD410 */
L4210:
    _BLNK__1.nms = (_BLNK__1.qdesyn + .1f) / 19.34f;
    capms = 12.5f;
    _BLNK__1.areams = 217.01388888888891f;
L4220:
    s_wsfe(&io___58);
    do_fio(&c__1, (char *)&_BLNK__1.nms, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&capms, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.areams, (ftnlen)sizeof(real));
    e_wsfe();
    goto L5000;
/*                                                                       TRTD422 */
/*                   43)  FOR HIGH RATE FILTERS                          TRTD423 */
/*                                                                       TRTD424 */
/*                   ASSUME MIXED MEDIA, DOWNFLOW GRANULAR FILTERS.      TRTD425 */
/*                   BASED ON EDISON, N.J. (DE FILLIPI)                  TRTD426 */
/*                                                                       TRTD427 */
L4300:
    s_rsfe(&io___59);
    do_fio(&c__1, (char *)&_BLNK__1.oprama, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ichemh, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.hm, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sqm, (ftnlen)sizeof(real));
    e_rsfe();
/* CC                 TEST FOR U/S EQUIP.  IF ONLY BAR-RACKS, WARN RE SPACTRTD430 */
    _BLNK__1.sreffh = (_BLNK__1.ichemh * .15f + .8f) * 100.f;
    _BLNK__1.breffh = (_BLNK__1.ichemh * .3f + .5f) * 100.f;
    _BLNK__1.nunith = 4;
    qu = _BLNK__1.qdesyn / _BLNK__1.nunith;
    if (qu > 62.f) {
	_BLNK__1.nunith = _BLNK__1.qdesyn / 62.f + 1.f;
    }
    neven = _BLNK__1.nunith / 2 << 1;
    if (_BLNK__1.nunith != neven) {
	++_BLNK__1.nunith;
    }
    qu = _BLNK__1.qdesyn * 449.f / _BLNK__1.nunith;
    _BLNK__1.uareah = qu / _BLNK__1.oprama;
/*                                                                       TRTD440 */
/*                   NUNITH = NO. OF HIGH RATE FILTER UNITS              TRTD441 */
/*                   UAREAH = FILTER AREA PER UNIT (SQ.FT.)              TRTD442 */
/*                   OPRA   = OPERATING RATE (GPM/SQ.FT.)                TRTD443 */
/*                   OPRAMA = MAX. OPERATING RATE (GPM/SQ.FT)            TRTD444 */
/*                   ICHEMH = ADDITION-OF-CHEMICALS INDICATOR            TRTD445 */
/*                          = 0 = NONE ADDED                             TRTD446 */
/*                          = 1 = CHEMICALS ADDED                        TRTD447 */
/*                   SREFFH = SOLIDS REMOVAL EFFICIENCY  (PERCENT)       TRTD448 */
/*                   BREFFH = BOD    REMOVAL EFFICIENCY  (PERCENT)       TRTD449 */
/*                   HM     = MAX. DESIGN HEAD LOSS (FT)                 TRTD450 */
/*                   SQM    = MAX. SOLIDS HOLDING CAPACITY, AT MAX. HEAD TRTD451 */
/*                            AND MAX. FLOW RATE (LB/SQ.FT.)             TRTD452 */
/*                                                                       TRTD453 */
    s_wsfe(&io___62);
    do_fio(&c__1, (char *)&_BLNK__1.nunith, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.uareah, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.oprama, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sreffh, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.breffh, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.hm, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sqm, (ftnlen)sizeof(real));
    e_wsfe();
    if (_BLNK__1.ichemh == 0) {
	s_wsfe(&io___63);
	e_wsfe();
    }
    if (_BLNK__1.ichemh == 1) {
	s_wsfe(&io___64);
	e_wsfe();
    }
    _BLNK__1.sreffh /= 100.f;
    _BLNK__1.breffh /= 100.f;
    goto L5000;
/*                                                                       TRTD470 */
/* ---------          LEVEL 5 BRANCH (FOR EFFLUENT SCREENS)               TRTD471 */
/*                                                                       TRTD472 */
L5000:
    k = _BLNK__1.itreat[4] - 50;
    _BLNK__1.l = 5;
    switch (k) {
	case 1:  goto L5100;
	case 2:  goto L5200;
    }
/*                                                                       TRTD476 */
/*                   51)  FOR NO EFFLUENT SCREENS                        TRTD477 */
/*                                                                       TRTD478 */
L5100:
    s_wsfe(&io___65);
    e_wsfe();
    goto L6000;
/*                                                                       TRTD482 */
/*                   52)  FOR EFFLUENT SCREENS                           TRTD483 */
/*                                                                       TRTD484 */
/*                   ASSUME WATERWORKS TRAVELLING BASKET TYPE SCREENS,   TRTD485 */
/*                        6 MESH WIRE,                                   TRTD486 */
/*                        450 GPM/SQ.FT GROSS SUBMERGED AREA RATING      TRTD487 */
/*                   ASSUME MAX SUBMERGED AREA PER UNIT = 100 SQ.FT (SAY)TRTD488 */
/*                                                                       TRTD489 */
L5200:
    unesn = _BLNK__1.qdesyn / 100.f;
    noesun = (integer) unesn;
    unesno = (real) noesun;
    if (unesno >= unesn) {
	goto L5210;
    }
    unesno += 1.f;
    ++noesun;
L5210:
    if (noesun > 1) {
	goto L5220;
    }
    unesno = 2.f;
    noesun = 2;
L5220:
    qqesun = _BLNK__1.qdesyn * .646f / unesno;
    s_wsfe(&io___70);
    do_fio(&c__1, (char *)&qqesun, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&noesun, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       TRTD506 */
/* ---------          LEVEL 6 BRANCH (FOR OUTLET PUMPING)                 TRTD507 */
/*                                                                       TRTD508 */
L6000:
    k = _BLNK__1.itreat[5] - 60;
    _BLNK__1.l = 6;
    switch (k) {
	case 1:  goto L6100;
	case 2:  goto L6200;
    }
/*                                                                       TRTD512 */
/*                   61)  FOR GRAVITY OUTLET (NO PUMPING, = BYPASS)      TRTD513 */
/*                                                                       TRTD514 */
L6100:
    s_wsfe(&io___71);
    e_wsfe();
    goto L7000;
/*                                                                       TRTD518 */
/*                   62)  FOR OUTLET PUMPING (STATION)                   TRTD519 */
/*                                                                       TRTD520 */
L6200:
    s_rsfe(&io___72);
    do_fio(&c__1, (char *)&_BLNK__1.head2, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___73);
    do_fio(&c__1, (char *)&_BLNK__1.head2, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       TRTD525 */
/* ---------          LEVEL 7 BRANCH (FOR CHLORINE CONTACT TIME)          TRTD526 */
/*                                                                       TRTD527 */
L7000:
    k = _BLNK__1.itreat[6] - 70;
    _BLNK__1.l = 7;
    switch (k) {
	case 1:  goto L7100;
	case 2:  goto L7200;
    }
/*                                                                       TRTD531 */
/*                   71)  FOR NO CONTACT TANK (BYPASS)                   TRTD532 */
/*                                                                       TRTD533 */
L7100:
    s_wsfe(&io___74);
    e_wsfe();
    goto L8000;
/*                                                                       TRTD537 */
/*                   72)  FOR CHLORINE CONTACT TANK                      TRTD538 */
/*                                                                       TRTD539 */
L7200:
    capucl = 2e3f;
    if (pcl2mx > 8e3f) {
	capucl = 8e3f;
    }
    nunitc = pcl2mx / capucl + 1.f;
    _BLNK__1.volcon = _BLNK__1.qdesyn * 60.f * 15.f;
    s_wsfe(&io___77);
    do_fio(&c__1, (char *)&nunitc, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&capucl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&pcl2mx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.volcon, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       TRTD551 */
/* ------------------ READ INITIAL CONDITIONS-----------------------------TRTD552 */
/*                                                                       TRTD553 */
L8000:
    s_rsfe(&io___78);
    do_fio(&c__1, (char *)&_BLNK__1.khour, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kmin, (ftnlen)sizeof(integer));
    e_rsfe();
/* &&&                                                                    TRTD556 */
    goto L9999;
/*                                                                       TRTD558 */
/* ------------------ ERROR MESSAGES -------------------------------------TRTD559 */
/*                                                                       TRTD560 */
/* L9000: */
    s_wsfe(&io___79);
    do_fio(&c__1, (char *)&_BLNK__1.l, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.itreat[_BLNK__1.l - 1], (ftnlen)sizeof(
	    integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TRTD565 */
/* L901: */
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___81);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TRTD571 */
L902:
    s_wsfe(&io___82);
    e_wsfe();
    s_stop("", (ftnlen)0);
L903:
    s_wsfe(&io___83);
    do_fio(&c__1, (char *)&qdsmgd, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qmod[18], (ftnlen)sizeof(real));
    e_wsfe();
    s_stop("693", (ftnlen)3);
/*                                                                       TRTD581 */
/*                                                                       TRTD582 */
L9999:
    return 0;
} /* trtdat_ */

