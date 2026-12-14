/* TREAT.f -- translated by f2c (version 20200916).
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
    integer irange, kntof;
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

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int treat_(void)
{
    /* Format strings */
    static char fmt_457[] = "(\0021PERFORMANCE PER TIME STEP\002,/,\0020\002"
	    ",10x,\002NOTE:  NO BOD OR SS ARE REMOVED IN LEVELS 2,\002,\002 5"
	    ", & 6, REGARDLESS OF THE OPTIONS SELECTED\002,/,\002 \002,17x"
	    ",\002NO SS REMOVALS IN LEVEL 7 (CHLORINE CONTACT TANK)\002,/,"
	    "\002 \002,17x,\002LEVEL 1 & 5 REMOVALS (AT BAR RACKS AND \002"
	    ",\002EFFLUENT SCREENS) ARE REPORTED IN SUMMARY ONLY\002)";
    static char fmt_458[] = "(\002 \002,17x,\002***** IN HIGH RATE FILTER RE"
	    "MOVALS INDICATES\002,\002 MATERIAL IN FILTER BED\002)";
    static char fmt_459[] = "(\0020 TIME\002,16x,\002INFLOWS\002,17x,4a4,3x,"
	    "4a4,5x,4a4,13x,\002OUTFLOWS\002,/,\002 \002,10x,\002 -----------"
	    "----------------\002,4x,3(\002  -----------------\002),\002---- "
	    " ------------------------\002,\002---\002,/,\002 \002,11x,\002WA"
	    "TER   BOD    SS COLIFORMS\002,4x,2(\002  TOTAL   BOD    SS\002)"
	    ",\002  TOTAL   BOD COLIFORMS\002,\002 TOTAL   BOD    SS COLIFORMS"
	    "\002)";
    static char fmt_460[] = "(\002 HR:MIN        CF    LB    LB       MPN"
	    "\002,4x,2(\002     CF    LB    LB\002),\002     CF    LB       M"
	    "PN\002,\002     CF    LB    LB      MPN\002,//)";
    static char fmt_461[] = "(\002 HR:MIN       CFS  MG/L  MG/L MPN/100ML"
	    "\002,4x,2(\002    CFS  MG/L  MG/L\002),\002    CFS  MG/L MPN/100"
	    "ML\002,\002    CFS  MG/L  MG/L MPN/100ML\002)";
    static char fmt_691[] = "(\0020\002,i2,\002:\002,i2,\002 ARR\002,f7.0,2f"
	    "6.1,e10.2,\002 OUT\002,2(f7.0,2f6.1),f7.0,f6.1,e10.2,f7.0,2f6.1,"
	    "e10.2,/,\002 \002,5x,\002 OVF\002,f7.0,2f6.1,e10.2,\002 REM\002,"
	    "2(f7.0,2f6.1),f7.0,f6.1,e10.2)";
    static char fmt_692[] = "(\0020\002,i2,\002:\002,i2,\002 ARR\002,f7.2,2f"
	    "6.0,e10.2,\002 OUT\002,2(f7.2,2f6.0),f7.2,f6.0,e10.2,f7.2,2f6.0,"
	    "e10.2,/,\002 \002,5x,\002 OVF\002,f7.2,2f6.0,e10.2,\002 REM\002,"
	    "2(f7.2,2f6.0),f7.2,f6.0)";
    static char fmt_697[] = "(\0021SUMMARY OF TREATMENT EFFECTIVENESS\002,"
	    "//,\0020\002,20x,\002TOTALS\002,15x,\002FLOW (M.G.)    BOD (LB) "
	    "    SS (LB) COLIF (MPN)\002,/,\002 \002,22x,\002INPUT\002,15x,f1"
	    "0.3,2f12.1,1pe12.2,/,\002 \002,22x,\002OVERFLOW (BYPASS)   \002,"
	    "0pf10.3,2f12.1,1pe12.2,/,\002 \002,22x,\002TREATED\002,13x,0pf10"
	    ".3,2f12.1,1pe12.2,/,\002 \002,22x,\002REMOVED\002,13x,0pf10.3,2f"
	    "12.1,1pe12.2,/,\002 \002,22x,\002RELEASED\002,12x,0pf10.3,2f12.1"
	    ",1pe12.2,//,\0020\002,20x,\002REMOVALS\002,14x,\002FLOW(M.G.)   "
	    " BOD (LB)     SS (LB)\002,/,\002 \002,22x,\002LEVEL 1\002,11x,0p"
	    "f12.3,2f12.1,18x,\002= \002,4a4,/,\002 \002,22x,\002LEVEL 3 (TOT"
	    "AL)   \002,f12.3,2f12.1,18x,\002= \002,4a4)";
    static char fmt_695[] = "(\002 \002,22x,\002FINE SCREENS (33) (\002,f11."
	    "3,2(\002)(\002,f10.1),\002)\002,17x,\002= ( FINE SCREENS )\002)";
    static char fmt_696[] = "(\002 \002,22x,\002LEVEL 4\002,11x,f12.3,2f12.1"
	    ",18x,\002= \002,4a4,/,\002 \002,22x,\002LEVEL 5\002,11x,f12.3,2f"
	    "12.1,18x,\002= \002,4a4,/,\002 \002,22x,\002LEVEL 7\002,11x,f12."
	    "3,2f12.1,18x,\002= \002,4a4,/,\002 \002,24x,\002TRASH:\002,/,"
	    "\002 \002,22x,\002BAR RACKS\002,9x,f12.3,\002 CU.FT (AT 50 LB/CU"
	    ".FT.)\002,/,\002 \002,22x,\002EFFLUENT SCREENS\002,2x,f12.3,\002"
	    " CU.FT (AT 50 LB/CU.FT.)\002,//,\0020\002,20x,\002REMOVAL PERCEN"
	    "TAGES\002,2x,\002 FLOW (VOL)    BOD (LB)     SS (LB) COLIF (MPN"
	    ")\002,/,\002 \002,22x,\002OF OVERALL INPUTS\002,1x,4f12.2,/,\002 "
	    "\002,22x,\002OF TREATED FRACTIONS\002,f10.2,3f12.2,//,\0020\002,"
	    "20x,\002CONSUMPTIONS (LB)\002,7x,\002CHLORINE\002,4x,\002POLYMERS"
	    "\002,/,\002 \002,22x,\002LEVEL 3\002,13x,f10.1,f12.1,30x,\002="
	    " \002,4a4,/,\002 \002,22x,\002LEVEL 4\002,13x,f10.1,f12.1,30x"
	    ",\002= \002,4a4,/,\002 \002,22x,\002LEVEL 7\002,13x,f10.1,f12.1,"
	    "30x,\002= \002,4a4,/,\002 \002,22x,\002TOTAL\002,15x,f10.1,f12.1)"
	    ;
    static char fmt_693[] = "(\0020\002,15x,\002REPRESENTATIVE VARIATION OF "
	    "TREATMENT PERFORM\002,\002ANCE WITH TIME (OVERALL).\002,/,\002"
	    "0\002,11x,\002TIME\002,15x,11(4x,i2,\002:\002,i2),/,\002 \002,11"
	    "x,\002WATER\002,/,\002 \002,14x,\002AV. FLOW (CFS)  \002,11f9.2,"
	    "/,\002 \002,11x,\002BOD\002,/,\002 \002,14x,\002ARRIVING (MG/L)"
	    " \002,11f9.2,/,\002 \002,14x,\002RELEASED (MG/L) \002,11f9.2,/"
	    ",\002 \002,14x,\002% REDUCTION (LB)\002,11f9.2,/,\002 \002,11x"
	    ",\002S. SOLIDS \002,/,\002 \002,14x,\002ARRIVING (MG/L) \002,11f"
	    "9.2,/,\002 \002,14x,\002RELEASED (MG/L) \002,11f9.2,/,\002 \002,"
	    "14x,\002% REDUCTION (LB)\002,11f9.2,/,\002 \002,11x,\002COLIFORM"
	    "S \002,/,\002 \002,14x,\002ARR (MPN/100ML) \002,1p11e9.2,/,\002"
	    " \002,14x,\002REL (MPN/100ML) \002,11e9.2,/,\002 \002,14x,\002% "
	    "REDUCTION (LB)\002,0p11f9.2)";
    static char fmt_698[] = "(\0021\002,15x,\002SUMMARY OF FLOWS - MAXIMA, A"
	    "VERAGES, AND \002,\002MINIMA\002,//,\0020\002,39x,\002TO\002,15x,"
	    "\002LEVEL 3\002,17x,\002LEVEL 4\002,17x,\002LEVEL 7\002,8x,\002R"
	    "ECOMBINED\002,/,\002 \002,13x,\002ARRIVING    OVERFLOW   TREATME"
	    "NT     REMOVAL\002,5x,\002OUTFLOW     REMOVAL     OUTFLOW     RE"
	    "MOVAL\002,5x,\002OUTFLOW     RELEASE\002,//,\0020\002,5x,\002FLO"
	    "W RATES (M.G.D.)\002,/,\0020MAXIMUM  \002,10f12.3,/,\002 AVERAGE"
	    "  \002,10f12.3,/,\002 MINIMUM  \002,10f12.3,///,\0020\002,5x,"
	    "\002BOD CONCENTRATIONS (MG/L)\002,/,\0020MAXIMUM  \002,10f12.1,/,"
	    "\002 AVERAGE  \002,10f12.1,/,\002 MINIMUM  \002,10f12.1,//)";
    static char fmt_694[] = "(\0020\002,5x,\002SUSPENDED SOLIDS CONCENTRATIO"
	    "NS (MG/L)\002,/,\0020MAXIMUM  \002,10f12.1,/,\002 AVERAGE  \002,"
	    "10f12.1,/,\002 MINIMUM  \002,10f12.1,///,\0020\002,5x,\002COLIFO"
	    "RM CONCENTRATIONS (MPN/100ML)\002,/,\0020MAXIMUM  \002,1p3e12.2,"
	    "60x,2e12.2,/,\002 AVERAGE  \002,3e12.2,60x,2e12.2)";
    static char fmt_688[] = "(\002 MINIMUM  \002,1pe12.2,0pe12.2,1pe12.2,60x"
	    ",2e12.2)";
    static char fmt_689[] = "(\002 MINIMUM  \002,3e12.2,60x,2e12.2)";

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);
    double sqrt(doublereal);

    /* Local variables */
    static integer i__, k, m, j1, j3, j4, j5, j7, ia, nd, nm[11], mm;
    static real rl, qav[11], fms, cl2u, bcif, ccif, bcof, bdof, bdrd[11], 
	    cord[11];
    static integer mmin[11];
    static real ssrd[11], qqof, ssof, coof, waof, scof, ccof, waif, scif, 
	    coin, ccin, ccou, qous, qqrs, bdrs, ssrs, wars, bcrm1, cl2uc, 
	    warl, coou, bcrl, scrl, ccrl, corm, scrm1, fr2st, bdcif[11], 
	    cocif[11], breff, bdcrl[11], bdift, bcift, ccift, bdoft, bcoft, 
	    cocrl[11], sload, tchem, sscif[11], waift, waoft, sscrl[11];
    static integer mhour[11];
    static real cormt, ssift, ssoft, bdrlt, ssrlt, warlt, warst, bdrst, ssrst,
	     coift, cooft, coint, coout, corlt, qqift, scift, qqoft, scoft, 
	    ccoft, qqint, bcint, scint, ccint, qqrlt, bcrlt, scrlt, ccrlt, 
	    ccout, qqofr, ofact, ovfra, sreff, chemu;
    extern /* Subroutine */ int skill_(real *, real *, real *, real *, real *,
	     real *);
    static real bdous, bcous, ssous, scous;
    extern /* Subroutine */ int sedim_(void);
    static real gpmsf, cfstr, cfsof, cfstr2, bcifmn, ccifmn, bcofmn, chcost, 
	    bcifmx, scifmx, ccifmx, qqofmx, bcofmx, scofmx, ccofmx, qqinmx, 
	    bcinmx, scinmx, ccinmx, qqrlmx, bcrlmx, scrlmx, ccrlmx, ccoumx, 
	    qqifmn, scifmn, qqofmn, scofmn, ccofmn, qqinmn, bcinmn, scinmn, 
	    ccinmn, qqrlmn, bcrlmn, scrlmn, ccrlmn, ccoumn;
    extern /* Subroutine */ int strage_(void), bypass_(void), trlink_(void);
    static real psstr, pssof, pbdtr, pbdof;
    extern /* Subroutine */ int highrf_(void);
    static real cl2dem, pcl2dm, bcredu, warmtt, bdrmtt, ssrmtt, waifrf, 
	    bdifrf, ssifrf, coifrf, wainrf, bdinrf, ssinrf, coinrf, cl2utt, 
	    chemtt;

    /* Fortran I/O blocks */
    static cilist io___84 = { 0, 6, 0, fmt_457, 0 };
    static cilist io___85 = { 0, 6, 0, fmt_458, 0 };
    static cilist io___86 = { 0, 6, 0, fmt_459, 0 };
    static cilist io___88 = { 0, 6, 0, fmt_460, 0 };
    static cilist io___89 = { 0, 6, 0, fmt_461, 0 };
    static cilist io___155 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___156 = { 0, 6, 0, fmt_692, 0 };
    static cilist io___170 = { 0, 6, 0, fmt_697, 0 };
    static cilist io___171 = { 0, 6, 0, fmt_695, 0 };
    static cilist io___172 = { 0, 6, 0, fmt_696, 0 };
    static cilist io___173 = { 0, 6, 0, fmt_693, 0 };
    static cilist io___174 = { 0, 6, 0, fmt_698, 0 };
    static cilist io___175 = { 0, 6, 0, fmt_694, 0 };
    static cilist io___176 = { 0, 6, 0, fmt_688, 0 };
    static cilist io___177 = { 0, 6, 0, fmt_689, 0 };


/*                                                                       TREA 34 */
    if (tblk_1.kdt > 1) {
	goto L10;
    }
/*                                                                       TREA 36 */
/*                   INITIALIZE                                          TREA 37 */
/*                                                                       TREA 38 */
    _BLNK__1.big = 1e12f;
    cormt = 0.f;
    j1 = _BLNK__1.jm[0];
    j3 = _BLNK__1.jm[2];
    j4 = _BLNK__1.jm[3];
    j5 = _BLNK__1.jm[4];
    j7 = _BLNK__1.jm[6];
    for (k = 1; k <= 7; ++k) {
	_BLNK__1.bdint[k - 1] = 0.f;
	_BLNK__1.ssint[k - 1] = 0.f;
	_BLNK__1.waint[k - 1] = 0.f;
	_BLNK__1.warmt[k - 1] = 0.f;
	_BLNK__1.bdrmt[k - 1] = 0.f;
	_BLNK__1.ssrmt[k - 1] = 0.f;
	_BLNK__1.bdout[k - 1] = 0.f;
	_BLNK__1.ssout[k - 1] = 0.f;
	_BLNK__1.waout[k - 1] = 0.f;
	if (_BLNK__1.irange == 0) {
	    goto L5;
	}
	_BLNK__1.qqoumx[k - 1] = 0.f;
	_BLNK__1.bcoumx[k - 1] = 0.f;
	_BLNK__1.scoumx[k - 1] = 0.f;
	_BLNK__1.qqrmmx[k - 1] = 0.f;
	_BLNK__1.bcrmmx[k - 1] = 0.f;
	_BLNK__1.scrmmx[k - 1] = 0.f;
	_BLNK__1.qqout[k - 1] = 0.f;
	_BLNK__1.bcout[k - 1] = 0.f;
	_BLNK__1.scout[k - 1] = 0.f;
	_BLNK__1.qqrmt[k - 1] = 0.f;
	_BLNK__1.bcrmt[k - 1] = 0.f;
	_BLNK__1.scrmt[k - 1] = 0.f;
	_BLNK__1.qqoumn[k - 1] = _BLNK__1.big;
	_BLNK__1.bcoumn[k - 1] = _BLNK__1.big;
	_BLNK__1.scoumn[k - 1] = _BLNK__1.big;
	_BLNK__1.qqrmmn[k - 1] = _BLNK__1.big;
	_BLNK__1.bcrmmn[k - 1] = _BLNK__1.big;
	_BLNK__1.scrmmn[k - 1] = _BLNK__1.big;
	_BLNK__1.cl2ut[k - 1] = 0.f;
L5:
	_BLNK__1.chemut[k - 1] = 0.f;
    }
    _BLNK__1.chemut[7] = 0.f;
    _BLNK__1.cl2ut[7] = 0.f;
    _BLNK__1.alumut = 0.f;
    ia = 0;
    _BLNK__1.kntof = 0;
    sload = 0.f;
    tchem = 0.f;
    chcost = 0.f;
    bdift = 0.f;
    ssift = 0.f;
    waift = 0.f;
    bdoft = 0.f;
    ssoft = 0.f;
    waoft = 0.f;
    bdrlt = 0.f;
    ssrlt = 0.f;
    warlt = 0.f;
    warst = 0.f;
    bdrst = 0.f;
    ssrst = 0.f;
    coift = 0.f;
    cooft = 0.f;
    coint = 0.f;
    coout = 0.f;
    corlt = 0.f;
/*                                                                       TREA102 */
    if (_BLNK__1.irange == 0) {
	goto L7;
    }
    _BLNK__1.qqifmx = 0.f;
    bcifmx = 0.f;
    scifmx = 0.f;
    ccifmx = 0.f;
    qqofmx = 0.f;
    bcofmx = 0.f;
    scofmx = 0.f;
    ccofmx = 0.f;
    qqinmx = 0.f;
    bcinmx = 0.f;
    scinmx = 0.f;
    ccinmx = 0.f;
    qqrlmx = 0.f;
    bcrlmx = 0.f;
    scrlmx = 0.f;
    ccrlmx = 0.f;
    ccoumx = 0.f;
    qqifmn = _BLNK__1.big;
    bcifmn = _BLNK__1.big;
    scifmn = _BLNK__1.big;
    ccifmn = _BLNK__1.big;
    qqofmn = _BLNK__1.big;
    bcofmn = _BLNK__1.big;
    scofmn = _BLNK__1.big;
    ccofmn = _BLNK__1.big;
    qqinmn = _BLNK__1.big;
    bcinmn = _BLNK__1.big;
    scinmn = _BLNK__1.big;
    ccinmn = _BLNK__1.big;
    qqrlmn = _BLNK__1.big;
    bcrlmn = _BLNK__1.big;
    scrlmn = _BLNK__1.big;
    ccrlmn = _BLNK__1.big;
    ccoumn = _BLNK__1.big;
    qqift = 0.f;
    bcift = 0.f;
    scift = 0.f;
    ccift = 0.f;
    qqoft = 0.f;
    bcoft = 0.f;
    scoft = 0.f;
    ccoft = 0.f;
    qqint = 0.f;
    bcint = 0.f;
    scint = 0.f;
    ccint = 0.f;
    qqrlt = 0.f;
    bcrlt = 0.f;
    scrlt = 0.f;
    ccrlt = 0.f;
    ccout = 0.f;
/*                                                                       TREA155 */
L7:
    rl = (real) (tblk_1.ndt - 1);
    nd = rl / 10.f;
    nm[0] = 1;
    for (m = 2; m <= 11; ++m) {
	mm = m - 1;
/* L8: */
	nm[m - 1] = nd * mm + 1;
    }
    m = 1;
    if (_BLNK__1.iprint == 0) {
	goto L10;
    }
    s_wsfe(&io___84);
    e_wsfe();
    if (_BLNK__1.itreat[3] == 43 && _BLNK__1.iprint == 2) {
	s_wsfe(&io___85);
	e_wsfe();
    }
    s_wsfe(&io___86);
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j3 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j4 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j7 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    e_wsfe();
    if (_BLNK__1.iprint == 1) {
	s_wsfe(&io___88);
	e_wsfe();
    }
    if (_BLNK__1.iprint == 2) {
	s_wsfe(&io___89);
	e_wsfe();
    }
/*                                                                       TREA191 */
/*                   COMPUTE CLOCK TIME                                  TREA192 */
/*                                                                       TREA193 */
L10:
    _BLNK__1.kmin += tblk_1.dt;
L20:
    if (_BLNK__1.kmin < 60) {
	goto L30;
    }
    _BLNK__1.kmin += -60;
    ++_BLNK__1.khour;
    if (_BLNK__1.khour > 23) {
	_BLNK__1.khour += -24;
    }
    goto L20;
L30:
/*                                                                       TREA201 */
/*                   QQ..   = WATER FLOWRATE (CFS)                       TREA202 */
/*                   BD..   = BOD   FLOWRATE (LB/DT)                     TREA203 */
/*                   SS..   = SS    FLOWRATE (LB/DT)                     TREA204 */
/*                   CO..   = COLIFORM FLOW RATE (MPN/DT)                TREA205 */
/*                   WA..   = WATER QUANTITY (CU.FT)                     TREA206 */
/*                   BC..   = BOD CONCENTRATION (MG/L)                   TREA207 */
/*                   SC..   = SS  CONCENTRATION (MG/L)                   TREA208 */
/*                   CC..   = COLIFORMS CONCENTRATION (MPN/100ML)        TREA209 */
/*                                                                       TREA210 */
/*                   ..IF   = INFLOW (TO WHOLE MODEL, INCL OVERFLOW)     TREA211 */
/*                   ..OF   = OVERFLOW                                   TREA212 */
/*                   ..IN   = INFLOW (BY LEVEL)                          TREA213 */
/*                   ..RM   = REMOVAL (BY LEVEL)    FROM EFFLUENT (OUTFLOTREA214 */
/*                   ..OU   = OUTFLOW (BY LEVEL)                         TREA215 */
/*                   ..RL   = RELEASE (OUTFLOW FROM WHOLE MODEL, INCL OVETREA216 */
/*                                                                       TREA217 */
/*                   ..RS   = REMOVAL BY SCREENS (SUBTOTALS FOR MODE 33 DTREA218 */
/*                   ..RD   = REDUCTION (PERCENT, OF A QUANTITY)         TREA219 */
/*                                                                       TREA220 */
/*                   ....T  = TOTAL (CUMULATIVE)                         TREA221 */
/*                   ....TT = OVERALL TOTAL (FOR ALL LEVELS)             TREA222 */
/*                   ....RF = REMOVAL FRACTION                           TREA223 */
/*                                                                       TREA224 */
/*                   ....MX = MAXIMUM (THROUGHOUT STORM)                 TREA225 */
/*                   ....MN = MINIMUM (THROUGHOUT STORM)                 TREA226 */
/*                                                                       TREA227 */
/*              NOTE:  INPUT TO TREATMENT IS INPUT TO LEVEL 1            TREA228 */
/*                                                                       TREA229 */
/*                   MG/L   = 16050*(LB/CU.FT.)                          TREA230 */
/*                                                                       TREA231 */
/*                   QDESYN = DESIGN THROUGH FLOWRATE FOR WHOLE TREATMENTTREA232 */
/*                                                                       TREA233 */
/*                   COMPUTE OVERFLOW                                    TREA234 */
/*                                                                       TREA235 */
    qqof = 0.f;
    bdof = 0.f;
    ssof = 0.f;
    coof = 0.f;
    waof = 0.f;
    bcof = 0.f;
    scof = 0.f;
    ccof = 0.f;
    if (_BLNK__1.itreat[2] == 35) {
	switch (_BLNK__1.istor) {
	    case 1:  goto L40;
	    case 2:  goto L35;
	}
    }
/*                   FLOW FIRST THROUGH ASSOCIATED STORAGE               TREA245 */
/*                                                                       TREA246 */
L35:
    if (_BLNK__1.istor != 2) {
	goto L40;
    }
    stbk_1.qin[tblk_1.kdt - 1] = _BLNK__1.qqif;
    stbk_1.bodin[tblk_1.kdt - 1] = _BLNK__1.bdif;
    stbk_1.susin[tblk_1.kdt - 1] = _BLNK__1.ssif;
    stbk_1.colin[tblk_1.kdt - 1] = _BLNK__1.coif;
/*                   ABOVE MAY NEED TO BE REDUCED BY NO-FLOOD FLOW SPLITTTREA252 */
/*                   TO PREVENT FLOODING IN STORAGE                      TREA253 */
    if (stbk_1.depth < stbk_1.depmax) {
	goto L39;
    }
    if (_BLNK__1.qqif <= 0.f) {
	goto L39;
    }
    fr2st = stbk_1.qomax / _BLNK__1.qqif;
    stbk_1.qin[tblk_1.kdt - 1] = fr2st * _BLNK__1.qqif;
    stbk_1.bodin[tblk_1.kdt - 1] = fr2st * _BLNK__1.bdif;
    stbk_1.susin[tblk_1.kdt - 1] = fr2st * _BLNK__1.ssif;
    stbk_1.colin[tblk_1.kdt - 1] = fr2st * _BLNK__1.coif;
    qqof = (1.f - fr2st) * _BLNK__1.qqif;
    bdof = (1.f - fr2st) * _BLNK__1.bdif;
    ssof = (1.f - fr2st) * _BLNK__1.ssif;
    coof = (1.f - fr2st) * _BLNK__1.coif;
L39:
    stbk_1.qinst = stbk_1.qin[tblk_1.kdt - 1];
/*                                                                       TREA266 */
    strage_();
/*                                                                       TREA268 */
    _BLNK__1.qqif = stbk_1.qoust;
    _BLNK__1.bdif = stbk_1.bodout;
    _BLNK__1.ssif = stbk_1.susout;
    _BLNK__1.coif = stbk_1.colout;
/*                   NO FLOW THROUGH ASSOCIATED STORAGE                  TREA273 */
L40:
    if (_BLNK__1.qqif > 0.f) {
	goto L50;
    }
    waif = 0.f;
    bcif = 0.f;
    scif = 0.f;
    _BLNK__1.coif = 0.f;
    ccif = 0.f;
    _BLNK__1.qqin[0] = 0.f;
    _BLNK__1.wain[0] = 0.f;
    _BLNK__1.bdin[0] = 0.f;
    coin = 0.f;
    _BLNK__1.ssin[0] = 0.f;
    _BLNK__1.bcin[0] = 0.f;
    _BLNK__1.scin[0] = 0.f;
    ccin = 0.f;
    goto L80;
L50:
    _BLNK__1.qqin[0] = _BLNK__1.qdesyn;
    if (_BLNK__1.qqif < _BLNK__1.qdesyn) {
	_BLNK__1.qqin[0] = _BLNK__1.qqif;
    }
    qqofr = _BLNK__1.qqif - _BLNK__1.qqin[0];
    qqof += qqofr;
    ofact = qqofr / _BLNK__1.qqif;
/*                   ASSUMES BOD, SS & COLIFORMS ARE THOROUGHLY MIXED ON TREA294 */
    bdof = ofact * _BLNK__1.bdif + bdof;
    ssof = ofact * _BLNK__1.ssif + ssof;
    coof = ofact * _BLNK__1.coif + coof;
    waof = qqof * tblk_1.dt * 60.f;
    waoft += waof;
    waif = _BLNK__1.qqif * tblk_1.dt * 60.f;
    bcif = _BLNK__1.bdif * 16050.f / waif;
    scif = _BLNK__1.ssif * 16050.f / waif;
    ccif = _BLNK__1.coif / (waif * 28.32f * 10.f);
    if (qqof < .001f) {
	goto L60;
    }
    bcof = bdof * 16050.f / waof;
    scof = ssof * 16050.f / waof;
    ccof = coof / (waof * 28.32f * 10.f);
    ++_BLNK__1.kntof;
    goto L70;
L60:
    bcof = 0.f;
    scof = 0.f;
    ccof = 0.f;
L70:
    bdoft += bdof;
    ssoft += ssof;
    cooft += coof;
    bdift += _BLNK__1.bdif;
    ssift += _BLNK__1.ssif;
    waift += waif;
    coift += _BLNK__1.coif;
    _BLNK__1.bdin[0] = (1.f - ofact) * _BLNK__1.bdif;
    _BLNK__1.ssin[0] = (1.f - ofact) * _BLNK__1.ssif;
    coin = (1.f - ofact) * _BLNK__1.coif;
    coint += coin;
    _BLNK__1.wain[0] = _BLNK__1.qqin[0] * tblk_1.dt * 60.f;
    _BLNK__1.bcin[0] = bcif;
    _BLNK__1.scin[0] = scif;
    ccin = ccif;
/*                                                                       TREA328 */
L80:
    if (_BLNK__1.irange == 0) {
	goto L1000;
    }
    if (_BLNK__1.qqif > _BLNK__1.qqifmx) {
	_BLNK__1.qqifmx = _BLNK__1.qqif;
    }
    if (qqof > qqofmx) {
	qqofmx = qqof;
    }
    if (_BLNK__1.qqin[0] > qqinmx) {
	qqinmx = _BLNK__1.qqin[0];
    }
    if (bcif > bcifmx) {
	bcifmx = bcif;
    }
    if (bcof > bcofmx) {
	bcofmx = bcof;
    }
    if (_BLNK__1.bcin[0] > bcinmx) {
	bcinmx = _BLNK__1.bcin[0];
    }
    if (scif > scifmx) {
	scifmx = scif;
    }
    if (scof > scofmx) {
	scofmx = scof;
    }
    if (_BLNK__1.scin[0] > scinmx) {
	scinmx = _BLNK__1.scin[0];
    }
    if (ccif > ccifmx) {
	ccifmx = ccif;
    }
    if (ccof > ccofmx) {
	ccofmx = ccof;
    }
    if (ccin > ccinmx) {
	ccinmx = ccin;
    }
    if (_BLNK__1.qqif < qqifmn) {
	qqifmn = _BLNK__1.qqif;
    }
    if (qqof < qqofmn) {
	qqofmn = qqof;
    }
    if (_BLNK__1.qqin[0] < qqinmn) {
	qqinmn = _BLNK__1.qqin[0];
    }
    if (bcif < bcifmn) {
	bcifmn = bcif;
    }
    if (bcof < bcofmn) {
	bcofmn = bcof;
    }
    if (_BLNK__1.bcin[0] < bcinmn) {
	bcinmn = _BLNK__1.bcin[0];
    }
    if (scif < scifmn) {
	scifmn = scif;
    }
    if (scof < scofmn) {
	scofmn = scof;
    }
    if (_BLNK__1.scin[0] < scinmn) {
	scinmn = _BLNK__1.scin[0];
    }
    if (ccif < ccifmn) {
	ccifmn = ccif;
    }
    if (ccof < ccofmn) {
	ccofmn = ccof;
    }
    if (ccin < ccinmn) {
	ccinmn = ccin;
    }
    qqift += _BLNK__1.qqif;
    qqoft += qqof;
    qqint += _BLNK__1.qqin[0];
    bcift += bcif;
    bcoft += bcof;
    bcint += _BLNK__1.bcin[0];
    scift += scif;
    scoft += scof;
    scint += _BLNK__1.scin[0];
    ccift += ccif;
    ccoft += ccof;
    ccint += ccin;
/*                                                                       TREA366 */
    if (_BLNK__1.istor != 2) {
	goto L1000;
    }
    if (stbk_1.qoust == 0.f) {
	goto L9998;
    }
/* -----------------  START REMOVALS, IN CASCADING LEVELS  ---------------TREA369 */
/*                                                                       TREA370 */
/* ---------          LEVEL 1 BRANCH (FOR TREATMENT BY BAR RACKS)         TREA371 */
/*                                                                       TREA372 */
L1000:
    if (_BLNK__1.qqif <= 0.f) {
	goto L9998;
    }
    k = _BLNK__1.itreat[0] - 10;
    _BLNK__1.l = 1;
    _BLNK__1.bdint[0] += _BLNK__1.bdin[0];
    _BLNK__1.ssint[0] += _BLNK__1.ssin[0];
    _BLNK__1.waint[0] += _BLNK__1.wain[0];
    switch (k) {
	case 1:  goto L1100;
	case 2:  goto L1200;
    }
/*                                                                       TREA380 */
/*                   11)  FOR NO BAR RACKS                               TREA381 */
/*                                                                       TREA382 */
L1100:
    bypass_();
    goto L1900;
/*                                                                       TREA385 */
/*                   12)  FOR BAR RACKS                                  TREA386 */
/*                                                                       TREA387 */
L1200:
    _BLNK__1.warm[0] = _BLNK__1.qqin[0] * 6.f * .646f * tblk_1.dt / 1440.f;
    _BLNK__1.qqrm[0] = _BLNK__1.warm[0] / (tblk_1.dt * 60.f);
/*                     SCREENINGS (85% MOISTURE) AT 6 CU.FT/MG, & 50 LB/CTREA390 */
    _BLNK__1.ssrm[0] = _BLNK__1.warm[0] * 50.f * .15f;
    _BLNK__1.bdrm[0] = _BLNK__1.ssrm[0] * .05f;
    _BLNK__1.qqou[0] = _BLNK__1.qqin[0] - _BLNK__1.qqrm[0];
    _BLNK__1.waou[0] = _BLNK__1.wain[0] - _BLNK__1.warm[0];
    _BLNK__1.bdou[0] = _BLNK__1.bdin[0] - _BLNK__1.bdrm[0];
    _BLNK__1.ssou[0] = _BLNK__1.ssin[0] - _BLNK__1.ssrm[0];
/*                                                                       TREA397 */
/* L1220: */
    if (_BLNK__1.qqou[0] == 0.f) {
	goto L1230;
    }
    _BLNK__1.bcou[0] = _BLNK__1.bdou[0] * _BLNK__1.conver / _BLNK__1.qqou[0];
    _BLNK__1.scou[0] = _BLNK__1.ssou[0] * _BLNK__1.conver / _BLNK__1.qqou[0];
    goto L1240;
L1230:
    _BLNK__1.bcou[0] = 0.f;
    _BLNK__1.scou[0] = 0.f;
L1240:
    if (_BLNK__1.qqrm[0] == 0.f) {
	goto L1250;
    }
    _BLNK__1.bcrm[0] = _BLNK__1.bdrm[0] * _BLNK__1.conver / _BLNK__1.qqrm[0];
    _BLNK__1.scrm[0] = _BLNK__1.ssrm[0] * _BLNK__1.conver / _BLNK__1.qqrm[0];
    goto L1900;
L1250:
    _BLNK__1.bcrm[0] = 0.f;
    _BLNK__1.scrm[0] = 0.f;
/*                                                                       TREA410 */
L1900:
    trlink_();
/*                                                                       TREA412 */
/* ---------          LEVEL 2 BRANCH (FOR INLET PUMPING)                  TREA413 */
/*                                                                       TREA414 */
/* L2000: */
    k = _BLNK__1.itreat[1] - 20;
    _BLNK__1.l = 2;
    _BLNK__1.bdint[1] += _BLNK__1.bdin[1];
    _BLNK__1.ssint[1] += _BLNK__1.ssin[1];
    _BLNK__1.waint[1] += _BLNK__1.wain[1];
    switch (k) {
	case 1:  goto L2100;
	case 2:  goto L2200;
    }
/*                                                                       TREA421 */
/*                   21)  FOR GRAVITY INLET (NO PUMPING, = BYPASS)       TREA422 */
/*                                                                       TREA423 */
L2100:
    bypass_();
    goto L2900;
/*                                                                       TREA426 */
/*                   22)  FOR INLET PUMPING (STATION)                    TREA427 */
/*                                                                       TREA428 */
L2200:
    bypass_();
/*                                                                       TREA430 */
L2900:
    trlink_();
/*                                                                       TREA432 */
/* ---------          LEVEL 3 BRANCH (FOR PRIMARY TREATMENT)              TREA433 */
/*                                                                       TREA434 */
/* L3000: */
    k = _BLNK__1.itreat[2] - 30;
    _BLNK__1.l = 3;
    _BLNK__1.bdint[2] += _BLNK__1.bdin[2];
    _BLNK__1.ssint[2] += _BLNK__1.ssin[2];
    _BLNK__1.waint[2] += _BLNK__1.wain[2];
    switch (k) {
	case 1:  goto L3100;
	case 2:  goto L3200;
	case 3:  goto L3400;
	case 4:  goto L3400;
	case 5:  goto L3500;
    }
/*                                                                       TREA441 */
/*                   31)  FOR NO PRIMARY TREATMENT (BYPASS)              TREA442 */
/*                                                                       TREA443 */
L3100:
    bypass_();
    goto L3900;
/*                                                                       TREA446 */
/*                   32) & 33)  FOR DISSOLVED AIR FLOATATION             TREA447 */
/*                              (WITH OR WITHOUT CHEMICALS)              TREA448 */
/*                                                                       TREA449 */
/*  SELECT CONTINUATION THRU PROGRAM DEPENDING ON USE OR NON-USE OF      TREA450 */
/*     CHEMICAL COAGULANTS                                               TREA451 */
L3200:
    ovfra = _BLNK__1.qqin[2] * 1e6f * (_BLNK__1.recirc * .01f + 1.f) / (
	    _BLNK__1.tsurfa * 1.547f);
/*                   OVFRA    OVERFLOW RATE, GPD/SF                      TREA453 */
/*                                                                       TREA454 */
/* *** COMPUTE REMOVALS IN FLOTATION CHAMBER ASSUMING NO FLOC. CHEMICALS TREA455 */
/*                                                                       TREA456 */
    if (ovfra < 1e3f) {
	ovfra = 1e3f;
    }
    breff = _BLNK__1.bcin[2] * .05f / 100.f + .59f - (ovfra - 1e3f) * .36f / 
	    7e3f;
    sreff = _BLNK__1.scin[2] * .06f / 190.f + .656f - (ovfra - 1e3f) * .4f / 
	    7e3f;
    if (_BLNK__1.ichem != 1) {
	goto L3205;
    }
/*                                                                       TREA461 */
/* *** COMPUTE REMOVALS IN FLOTATION CHAMBER ASSUMING FLOC CHEMICALS ARE TREA462 */
/*                                                                       TREA463 */
    breff += .02f;
    sreff += (2e4f - ovfra) / 1e5f;
    chemu = _BLNK__1.qqin[2] * tblk_1.dt * 60.f * 7.48f * 100.f / 1e6f;
    _BLNK__1.chemut[2] += chemu;
L3205:
    if (_BLNK__1.icl2 != 1) {
	goto L3210;
    }
    breff += .15f;
/*                   ADDED CL2 REDUCES BOD & COLIFORMS BUT DOES NOT AFFECTREA470 */
    if (_BLNK__1.bcin[2] > 130.f) {
	cl2u = _BLNK__1.qqin[2] * 15.f * 8.34f * tblk_1.dt / 
		2227.6799999999998f;
    }
    if (_BLNK__1.bcin[2] <= 130.f) {
	cl2u = _BLNK__1.qqin[2] * 10.f * 8.34f * tblk_1.dt / 
		2227.6799999999998f;
    }
    _BLNK__1.cl2ut[2] += cl2u;
    skill_(&_BLNK__1.voldaf, &scif, &_BLNK__1.scin[2], &_BLNK__1.qqin[2], &
	    ccin, &ccou);
L3210:
    if (breff >= .6f) {
	breff = .6f;
    }
    if (breff <= .18f) {
	breff = .18f;
    }
    if (sreff >= .82f) {
	sreff = .82f;
    }
    if (sreff <= .2f) {
	sreff = .2f;
    }
    _BLNK__1.bdrm[2] = breff * _BLNK__1.bdin[2];
    _BLNK__1.ssrm[2] = sreff * _BLNK__1.ssin[2];
    _BLNK__1.qqrm[2] = _BLNK__1.qqin[2] * .015f;
/*  QQRM(3) IS FLOATED SCUM VOLUME                                       TREA485 */
    goto L3220;
/*                                                                       TREA487 */
L3203:
    qous = _BLNK__1.qqin[2] - qqrs;
    ovfra = qous * 1e6f * (_BLNK__1.recirc * .01f + 1.f) / (_BLNK__1.tsurfa * 
	    1.547f);
    if (ovfra < 1e3f) {
	ovfra = 1e3f;
    }
/*                   NO CHEMICALS USED                                   TREA491 */
    bdous = _BLNK__1.bdin[2] - bdrs;
    bcous = 0.f;
    if (qous > 0.f) {
	bcous = bdous * _BLNK__1.conver / qous;
    }
    ssous = _BLNK__1.ssin[2] - ssrs;
    scous = 0.f;
    if (qous > 0.f) {
	scous = ssous * _BLNK__1.conver / qous;
    }
    sreff = .528f - (ovfra - 1e3f) * .486f / 7e3f + scous * .06f / 190.f;
    breff = bcous * .05f / 100.f + .475f - (ovfra - 1e3f) * .405f / 7e3f;
    if (_BLNK__1.ichem != 1) {
	goto L3215;
    }
/*                   CHEMICALS USED                                      TREA501 */
    sreff += (2e4f - ovfra) * 1.37f / 1e5f;
    breff += .026000000000000002f;
    chemu = qous * tblk_1.dt * 60.f * 7.48f * 100.f / 1e6f;
/*                                                                       TREA505 */
/*          CHEMU IS CHEMICALS USED PER TIMESTEP BASED ON USE AT 12 MG/L TREA506 */
    _BLNK__1.chemut[2] += chemu;
L3215:
    if (_BLNK__1.icl2 != 1) {
	goto L3219;
    }
    breff += .19500000000000001f;
/*                   CL2 REDUCES BOD & COLIFORMS, BUT NOT SS             TREA510 */
    if (bcous > 130.f) {
	cl2u = qous * 15.f * 8.34f * tblk_1.dt / 2227.6799999999998f;
    }
    if (bcous <= 130.f) {
	cl2u = qous * 10.f * 8.34f * tblk_1.dt / 2227.6799999999998f;
    }
    _BLNK__1.cl2ut[2] += cl2u;
    skill_(&_BLNK__1.voldaf, &scif, &_BLNK__1.scin[2], &_BLNK__1.qqin[2], &
	    ccin, &ccou);
L3219:
    if (breff > .48f) {
	breff = .48f;
    }
    if (breff < .15f) {
	breff = .15f;
    }
    if (sreff > .75f) {
	sreff = .75f;
    }
    if (sreff < .15f) {
	sreff = .15f;
    }
    _BLNK__1.bdrm[2] = bdrs + breff * bdous;
    _BLNK__1.ssrm[2] = ssrs + sreff * ssous;
    _BLNK__1.qqrm[2] = qqrs + qous * .01f;
L3220:
    _BLNK__1.qqou[2] = _BLNK__1.qqin[2] - _BLNK__1.qqrm[2];
    _BLNK__1.waou[2] = _BLNK__1.qqou[2] * tblk_1.dt * 60.f;
    _BLNK__1.bdou[2] = _BLNK__1.bdin[2] - _BLNK__1.bdrm[2];
    _BLNK__1.ssou[2] = _BLNK__1.ssin[2] - _BLNK__1.ssrm[2];
    _BLNK__1.warm[2] = _BLNK__1.wain[2] - _BLNK__1.waou[2];
/*                                                                       TREA530 */
    if (_BLNK__1.qqou[2] == 0.f) {
	goto L3230;
    }
    _BLNK__1.bcou[2] = _BLNK__1.bdou[2] * _BLNK__1.conver / _BLNK__1.qqou[2];
    _BLNK__1.scou[2] = _BLNK__1.ssou[2] * _BLNK__1.conver / _BLNK__1.qqou[2];
    goto L3240;
L3230:
    _BLNK__1.bcou[2] = 0.f;
    _BLNK__1.scou[2] = 0.f;
L3240:
    if (_BLNK__1.qqrm[2] == 0.f) {
	goto L3250;
    }
    _BLNK__1.bcrm[2] = _BLNK__1.bdrm[2] * _BLNK__1.conver / _BLNK__1.qqrm[2];
    _BLNK__1.scrm[2] = _BLNK__1.ssrm[2] * _BLNK__1.conver / _BLNK__1.qqrm[2];
    goto L3900;
L3250:
    _BLNK__1.bcrm[2] = 0.f;
    _BLNK__1.scrm[2] = 0.f;
    goto L3900;
/*                                                                       TREA544 */
/*                   33) & 34)  FOR FINE SCREENS                         TREA545 */
/*                                                                       TREA546 */
L3400:
    _BLNK__1.bdrm[2] = _BLNK__1.bdin[2] * .22f;
    _BLNK__1.ssrm[2] = _BLNK__1.ssin[2] * .27f;
    _BLNK__1.qqrm[2] = _BLNK__1.qqin[2] * .0075f;
    _BLNK__1.warm[2] = _BLNK__1.qqrm[2] * tblk_1.dt * 60.f;
    wars = _BLNK__1.warm[2];
    bdrs = _BLNK__1.bdrm[2];
    ssrs = _BLNK__1.ssrm[2];
    qqrs = _BLNK__1.qqrm[2];
    if (_BLNK__1.itreat[2] == 33) {
	goto L3440;
    }
    _BLNK__1.qqou[2] = _BLNK__1.qqin[2] - _BLNK__1.qqrm[2];
    _BLNK__1.waou[2] = _BLNK__1.qqou[2] * tblk_1.dt * 60.f;
    _BLNK__1.bdou[2] = _BLNK__1.bdin[2] - _BLNK__1.bdrm[2];
    _BLNK__1.ssou[2] = _BLNK__1.ssin[2] - _BLNK__1.ssrm[2];
    if (_BLNK__1.qqou[2] == 0.f) {
	goto L3410;
    }
    _BLNK__1.bcou[2] = _BLNK__1.bdou[2] * _BLNK__1.conver / _BLNK__1.qqou[2];
    _BLNK__1.scou[2] = _BLNK__1.ssou[2] * _BLNK__1.conver / _BLNK__1.qqou[2];
    goto L3420;
L3410:
    _BLNK__1.bcou[2] = 0.f;
    _BLNK__1.scou[2] = 0.f;
/*  BCRM(3) AND SCRM(3) ARE THE CONCENTRATION OF BOD & SS IN THE SCREENINTREA566 */
L3420:
    if (_BLNK__1.qqrm[2] == 0.f) {
	goto L3430;
    }
    _BLNK__1.bcrm[2] = _BLNK__1.bdrm[2] * _BLNK__1.conver / _BLNK__1.qqrm[2];
    _BLNK__1.scrm[2] = _BLNK__1.ssrm[2] * _BLNK__1.conver / _BLNK__1.qqrm[2];
    goto L3440;
L3430:
    _BLNK__1.bcrm[2] = 0.f;
    _BLNK__1.scrm[2] = 0.f;
L3440:
    sload = _BLNK__1.ssin[2] / (tblk_1.dt * _BLNK__1.screen);
/*                    SLOAD  = SOLIDS LOADING ON SCREENS (LB/MIN/SQ.FT)  TREA574 */
    if (sload > .14f) {
	ia = 1;
    }
    if (_BLNK__1.itreat[2] != 33) {
	goto L3900;
    }
    warst += wars;
    bdrst += bdrs;
    ssrst += ssrs;
    goto L3203;
/*                                                                       TREA581 */
/*                   35)  FOR SEDIMENTATION                              TREA582 */
/*                                                                       TREA583 */
L3500:
    sedim_();
/*                                                                       TREA585 */
L3900:
    trlink_();
/*                                                                       TREA587 */
/* ---------          LEVEL 4 BRANCH (FOR SECONDARY TREATMENT)            TREA588 */
/*                                                                       TREA589 */
/* L4000: */
    k = _BLNK__1.itreat[3] - 40;
    _BLNK__1.l = 4;
    _BLNK__1.bdint[3] += _BLNK__1.bdin[3];
    _BLNK__1.ssint[3] += _BLNK__1.ssin[3];
    _BLNK__1.waint[3] += _BLNK__1.wain[3];
    switch (k) {
	case 1:  goto L4100;
	case 2:  goto L4200;
	case 3:  goto L4300;
    }
/*                                                                       TREA596 */
/*                   41)  FOR NO SECONDARY TREATMENT (BYPASS)            TREA597 */
/*                                                                       TREA598 */
L4100:
    bypass_();
    goto L4900;
/*                                                                       TREA601 */
/*                   42)  FOR MICROSTRAINERS                             TREA602 */
/*                                                                       TREA603 */
L4200:
    fms = sqrt(400.f / _BLNK__1.triba);
    if (fms > 1.f) {
	fms = 1.f;
    }
/*                                                                       TREA606 */
    if (_BLNK__1.scin[3] <= 70.f) {
	scrm1 = _BLNK__1.scin[3] * _BLNK__1.scin[3] / 140.f;
    }
    if (_BLNK__1.scin[3] > 70.f) {
	scrm1 = _BLNK__1.scin[3] - 35.f;
    }
    gpmsf = fms * 1e4f / scrm1;
    if (gpmsf >= 40.f) {
	gpmsf = 40.f;
    }
    cfstr = gpmsf * _BLNK__1.areams * _BLNK__1.nms / 449.f;
    if (cfstr > _BLNK__1.qqin[3]) {
	cfstr = _BLNK__1.qqin[3];
    }
    cfsof = _BLNK__1.qqin[3] - cfstr;
    _BLNK__1.qqrm[3] = _BLNK__1.nms * .1f;
    _BLNK__1.qqou[3] = _BLNK__1.qqin[3] - _BLNK__1.qqrm[3];
    _BLNK__1.warm[3] = _BLNK__1.qqrm[3] * tblk_1.dt * 60.f;
    _BLNK__1.waou[3] = _BLNK__1.qqou[3] * tblk_1.dt * 60.f;
    cfstr2 = cfstr - _BLNK__1.qqrm[3];
    psstr = cfstr2 * (_BLNK__1.scin[3] - scrm1) * .646f * 8.35f * tblk_1.dt / 
	    1440.f;
    pssof = cfsof * _BLNK__1.scin[3] * .646f * 8.35f * tblk_1.dt / 1440.f;
    _BLNK__1.ssou[3] = psstr + pssof;
    _BLNK__1.ssrm[3] = _BLNK__1.ssin[3] - _BLNK__1.ssou[3];
    _BLNK__1.scou[3] = _BLNK__1.ssou[3] / (_BLNK__1.qqou[3] * .646f * 8.35f * 
	    tblk_1.dt / 1440.f);
    _BLNK__1.scrm[3] = _BLNK__1.ssrm[3] / (_BLNK__1.nms * .1f * .646f * 8.35f 
	    * tblk_1.dt / 1440.f);
/*                                                                       TREA625 */
    if (_BLNK__1.bcin[3] >= 27.f) {
	bcrm1 = _BLNK__1.bcin[3] - 10.f;
    }
    if (_BLNK__1.bcin[3] < 27.f) {
	bcrm1 = _BLNK__1.bcin[3] * 17.f / 27.f;
    }
    pbdtr = cfstr2 * (_BLNK__1.bcin[3] - bcrm1) * .646f * 8.35f * tblk_1.dt / 
	    1440.f;
    pbdof = cfsof * _BLNK__1.bcin[3] * .646f * 8.35f * tblk_1.dt / 1440.f;
    _BLNK__1.bdou[3] = pbdtr + pbdof;
    _BLNK__1.bdrm[3] = _BLNK__1.bdin[3] - _BLNK__1.bdou[3];
    _BLNK__1.bcou[3] = _BLNK__1.bdou[3] / (_BLNK__1.qqou[3] * .646f * 8.35f * 
	    tblk_1.dt / 1440.f);
    _BLNK__1.bcrm[3] = _BLNK__1.bdrm[3] / (_BLNK__1.nms * .1f * .646f * 8.35f 
	    * tblk_1.dt / 1440.f);
    goto L4900;
/*                                                                       TREA635 */
/*                   43)  FOR HIGH RATE FILTERS                          TREA636 */
/*                                                                       TREA637 */
L4300:
    highrf_();
/*                                                                       TREA639 */
L4900:
    trlink_();
/*                                                                       TREA641 */
/* ---------          LEVEL 5 BRANCH FOR EFFLUENT SCREENS                 TREA642 */
/*                                                                       TREA643 */
/* L5000: */
    k = _BLNK__1.itreat[4] - 50;
    _BLNK__1.l = 5;
    _BLNK__1.bdint[4] += _BLNK__1.bdin[4];
    _BLNK__1.ssint[4] += _BLNK__1.ssin[4];
    _BLNK__1.waint[4] += _BLNK__1.wain[4];
    switch (k) {
	case 1:  goto L5100;
	case 2:  goto L5200;
    }
/*                                                                       TREA650 */
/*                   51)  FOR NO EFFLUENT SCREENS (BYPASS)               TREA651 */
/*                                                                       TREA652 */
L5100:
    bypass_();
    goto L5900;
/*                                                                       TREA655 */
/*                   52)  FOR EFFLUENT SCREENS                           TREA656 */
/*                                                                       TREA657 */
/*                   SCREENINGS VOLUME AT 0.05 CU.FT/M.G.                TREA658 */
/*                                                                       TREA659 */
L5200:
    _BLNK__1.warm[4] = _BLNK__1.wain[4] * 3.74e-7f;
    _BLNK__1.ssrm[4] = _BLNK__1.warm[4] * 50.f * .15f;
    _BLNK__1.bdrm[4] = _BLNK__1.ssrm[4] * .05f;
    _BLNK__1.qqrm[4] = _BLNK__1.warm[4] / (tblk_1.dt * 60.f);
    _BLNK__1.waou[4] = _BLNK__1.wain[4] - _BLNK__1.warm[4];
    _BLNK__1.bdou[4] = _BLNK__1.bdin[4] - _BLNK__1.bdrm[4];
    _BLNK__1.ssou[4] = _BLNK__1.ssin[4] - _BLNK__1.ssrm[4];
    _BLNK__1.qqou[4] = _BLNK__1.qqin[4] - _BLNK__1.qqrm[4];
/* L5220: */
    if (_BLNK__1.qqou[4] == 0.f) {
	goto L5230;
    }
    _BLNK__1.bcou[4] = _BLNK__1.bdou[4] * _BLNK__1.conver / _BLNK__1.qqou[4];
    _BLNK__1.scou[4] = _BLNK__1.ssou[4] * _BLNK__1.conver / _BLNK__1.qqou[4];
    goto L5240;
L5230:
    _BLNK__1.bcou[4] = 0.f;
    _BLNK__1.scou[4] = 0.f;
L5240:
    if (_BLNK__1.qqrm[4] == 0.f) {
	goto L5250;
    }
    _BLNK__1.bcrm[4] = _BLNK__1.bdrm[4] * _BLNK__1.conver / _BLNK__1.qqrm[4];
    _BLNK__1.scrm[4] = _BLNK__1.ssrm[4] * _BLNK__1.conver / _BLNK__1.qqrm[4];
    goto L5900;
L5250:
    _BLNK__1.bcrm[4] = 0.f;
    _BLNK__1.scrm[4] = 0.f;
/*                                                                       TREA680 */
/*                                                                       TREA681 */
L5900:
    trlink_();
/*                                                                       TREA683 */
/* ---------          LEVEL 6 BRANCH (FOR OUTLET PUMPING)                 TREA684 */
/*                                                                       TREA685 */
/* L6000: */
    k = _BLNK__1.itreat[5] - 60;
    _BLNK__1.l = 6;
    _BLNK__1.bdint[5] += _BLNK__1.bdin[5];
    _BLNK__1.ssint[5] += _BLNK__1.ssin[5];
    _BLNK__1.waint[5] += _BLNK__1.wain[5];
    switch (k) {
	case 1:  goto L6100;
	case 2:  goto L6200;
    }
/*                                                                       TREA692 */
/*                   61)  FOR GRAVITY OUTLET (NO PUMPING, = BYPASS)      TREA693 */
/*                                                                       TREA694 */
L6100:
    bypass_();
    goto L6900;
/*                                                                       TREA697 */
/*                   62)  FOR OUTLET PUMPING (STATION)                   TREA698 */
/*                                                                       TREA699 */
L6200:
    bypass_();
/*                                                                       TREA701 */
L6900:
    trlink_();
/*                                                                       TREA703 */
/* ---------          LEVEL 7 BRANCH (FOR CHLORINE CONTACT TIME)          TREA704 */
/*                                                                       TREA705 */
/* L7000: */
    k = _BLNK__1.itreat[6] - 70;
    _BLNK__1.l = 7;
    _BLNK__1.bdint[6] += _BLNK__1.bdin[6];
    _BLNK__1.ssint[6] += _BLNK__1.ssin[6];
    _BLNK__1.waint[6] += _BLNK__1.wain[6];
    switch (k) {
	case 1:  goto L7100;
	case 2:  goto L7200;
    }
/*                                                                       TREA712 */
/*                   71)  FOR NO CONTACT TANK (BYPASS)                   TREA713 */
/*                                                                       TREA714 */
L7100:
    if (_BLNK__1.itreat[2] == 32 || _BLNK__1.itreat[2] == 33 || 
	    _BLNK__1.itreat[2] == 35) {
	goto L7110;
    }
    goto L7120;
L7110:
    if (_BLNK__1.icl2 > 0) {
	goto L7150;
    }
/*                   IF NO CHLORINATION ELSEWHERE,REDUCE COLIFORMS BY SS TREA719 */
L7120:
    if (scif == 0.f) {
	goto L7130;
    }
    ccou = ccin * _BLNK__1.scin[6] / scif;
    goto L7150;
L7130:
    ccou = ccin;
/*                                                                       TREA724 */
L7150:
    bypass_();
    goto L7900;
/*                                                                       TREA727 */
/*                   72)  FOR CHLORINE CONTACT TANK                      TREA728 */
/*                                                                       TREA729 */
L7200:
    cl2dem = _BLNK__1.bcin[6] / 10.f;
    if (cl2dem < 6.f) {
	cl2dem = 6.f;
    }
    if (cl2dem > 25.f) {
	cl2dem = 25.f;
    }
    pcl2dm = cl2dem * _BLNK__1.qqin[6] * .646f * 8.35f;
    cl2uc = pcl2dm * tblk_1.dt / 1440.f;
    _BLNK__1.cl2ut[6] += cl2uc;
/*                                                                       TREA736 */
    bcredu = cl2dem * 2.f;
    if (bcredu > _BLNK__1.bcin[6]) {
	bcredu = _BLNK__1.bcin[6] * .5f;
    }
    _BLNK__1.bcou[6] = _BLNK__1.bcin[6] - bcredu;
    _BLNK__1.qqrm[6] = 0.f;
    _BLNK__1.qqou[6] = _BLNK__1.qqin[6];
    _BLNK__1.warm[6] = 0.f;
    _BLNK__1.waou[6] = _BLNK__1.wain[6];
    _BLNK__1.ssou[6] = _BLNK__1.ssin[6];
    _BLNK__1.ssrm[6] = 0.f;
    _BLNK__1.scou[6] = _BLNK__1.scin[6];
    _BLNK__1.scrm[6] = 0.f;
    _BLNK__1.bdou[6] = _BLNK__1.waou[6] * _BLNK__1.bcou[6] / 16050.f;
    _BLNK__1.bdrm[6] = _BLNK__1.bdin[6] - _BLNK__1.bdou[6];
    _BLNK__1.bcrm[6] = 0.f;
/*                                                                       TREA751 */
    skill_(&_BLNK__1.volcon, &scif, &_BLNK__1.scin[6], &_BLNK__1.qqin[6], &
	    ccin, &ccou);
/*                                                                       TREA753 */
L7900:
    trlink_();
/*                                                                       TREA755 */
    goto L8000;
L9998:
    _BLNK__1.qqou[6] = 0.f;
    _BLNK__1.scrm[6] = 0.f;
    _BLNK__1.bcrm[6] = 0.f;
    _BLNK__1.scou[6] = 0.f;
    _BLNK__1.bcou[6] = 0.f;
    _BLNK__1.waou[6] = 0.f;
    _BLNK__1.qqrm[6] = 0.f;
    _BLNK__1.warm[6] = 0.f;
    _BLNK__1.ssou[6] = 0.f;
    _BLNK__1.ssrm[6] = 0.f;
    _BLNK__1.bdou[6] = 0.f;
    _BLNK__1.bdrm[6] = 0.f;
    ccou = 0.f;
/* ---------          COMBINE LEVEL 7 OUTFLOW WITH OVERFLOW, TO COMPUTE RETREA770 */
/*                                                                       TREA771 */
L8000:
    _BLNK__1.qqrl = _BLNK__1.qqou[6] + qqof;
    _BLNK__1.bdrl = _BLNK__1.bdou[6] + bdof;
    _BLNK__1.ssrl = _BLNK__1.ssou[6] + ssof;
    warl = _BLNK__1.waou[6] + waof;
    coou = ccou * tblk_1.dt * 60.f * _BLNK__1.qqou[6] * 28.3f * 10.f;
    _BLNK__1.corl = coou + coof;
    if (_BLNK__1.qqrl <= 0.f) {
	goto L8100;
    }
    bcrl = _BLNK__1.bdrl * _BLNK__1.conver / _BLNK__1.qqrl;
    scrl = _BLNK__1.ssrl * _BLNK__1.conver / _BLNK__1.qqrl;
    ccrl = _BLNK__1.corl / (tblk_1.dt * 60.f * _BLNK__1.qqrl * 28.32f * 10.f);
/* ??                                              CHLORINATE OVERFLOW ?? TREA782 */
    goto L8200;
L8100:
    bcrl = 0.f;
    scrl = 0.f;
    ccrl = 0.f;
/*                                                                       TREA787 */
L8200:
    warlt += warl;
    bdrlt += _BLNK__1.bdrl;
    ssrlt += _BLNK__1.ssrl;
    corlt += _BLNK__1.corl;
/*                                                                       TREA792 */
    corm = _BLNK__1.coif - _BLNK__1.corl;
    cormt += corm;
    coout += coou;
    ccout += ccou;
/* L8240: */
    if (_BLNK__1.irange == 0) {
	goto L8300;
    }
    if (_BLNK__1.qqrl > qqrlmx) {
	qqrlmx = _BLNK__1.qqrl;
    }
    if (bcrl > bcrlmx) {
	bcrlmx = bcrl;
    }
    if (scrl > scrlmx) {
	scrlmx = scrl;
    }
    if (ccrl > ccrlmx) {
	ccrlmx = ccrl;
    }
    if (_BLNK__1.qqrl < qqrlmn) {
	qqrlmn = _BLNK__1.qqrl;
    }
    if (bcrl < bcrlmn) {
	bcrlmn = bcrl;
    }
    if (scrl < scrlmn) {
	scrlmn = scrl;
    }
    if (ccrl < ccrlmn) {
	ccrlmn = ccrl;
    }
    if (ccou > ccoumx) {
	ccoumx = ccou;
    }
    if (ccou < ccoumn) {
	ccoumn = ccou;
    }
    qqrlt += _BLNK__1.qqrl;
    bcrlt += bcrl;
    scrlt += scrl;
    ccrlt += ccrl;
/*                                                                       TREA812 */
/*                   COMPUTE POLLUTION REDUCTION AT 11 SELECTED TIMESTEPSTREA813 */
/*                                                                       TREA814 */
L8300:
    if (tblk_1.kdt == nm[m - 1]) {
	goto L8400;
    }
    goto L9000;
L8400:
    mhour[m - 1] = _BLNK__1.khour;
    mmin[m - 1] = _BLNK__1.kmin;
/*                   WATER                                               TREA819 */
    qav[m - 1] = (_BLNK__1.qqif + _BLNK__1.qqrl) * .5f;
/*                   BOD                                                 TREA821 */
    bdcif[m - 1] = bcif;
    bdcrl[m - 1] = bcrl;
    if (_BLNK__1.bdif <= 0.f) {
	goto L8500;
    }
    bdrd[m - 1] = (_BLNK__1.bdif - _BLNK__1.bdrl) * 100.f / _BLNK__1.bdif;
    goto L8600;
L8500:
    bdrd[m - 1] = 0.f;
/*                   SUSP. SOLIDS                                        TREA828 */
L8600:
    sscif[m - 1] = scif;
    sscrl[m - 1] = scrl;
    if (_BLNK__1.ssif <= 0.f) {
	goto L8700;
    }
    ssrd[m - 1] = (_BLNK__1.ssif - _BLNK__1.ssrl) * 100.f / _BLNK__1.ssif;
    goto L8800;
L8700:
    ssrd[m - 1] = 0.f;
/*                   COLIFORMS                                           TREA835 */
L8800:
    cocif[m - 1] = ccif;
    cocrl[m - 1] = ccrl;
    if (_BLNK__1.coif <= 0.f) {
	goto L8900;
    }
    cord[m - 1] = (_BLNK__1.coif - _BLNK__1.corl) * 100.f / _BLNK__1.coif;
    goto L8999;
L8900:
    cord[m - 1] = 0.f;
L8999:
    if (m < 11) {
	++m;
    }
/*                                                                       TREA843 */
/* ------------       PRINT SOLUTION FOR THIS TIME-STEP       ----------- TREA844 */
/*                                                                       TREA845 */
L9000:
    if (_BLNK__1.iprint == 0) {
	goto L9500;
    }
    switch (_BLNK__1.iprint) {
	case 1:  goto L9100;
	case 2:  goto L9200;
    }
/*                                                                       TREA848 */
/*                   A)  ON A QUANTITY BASIS (IPRINT = 1)                TREA849 */
/*                                                                       TREA850 */
L9100:
    s_wsfe(&io___155);
    do_fio(&c__1, (char *)&_BLNK__1.khour, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kmin, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&waif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.coif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.waou[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdou[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssou[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.waou[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdou[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssou[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.waou[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdou[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&coou, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&warl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.corl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&waof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&coof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.warm[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrm[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrm[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.warm[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrm[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrm[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.warm[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrm[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&corm, (ftnlen)sizeof(real));
    e_wsfe();
    goto L9500;
/*                                                                       TREA865 */
/*                   B)  ON A CONCENTRATION BASIS (IPRINT = 2)           TREA866 */
/*                                                                       TREA867 */
L9200:
    s_wsfe(&io___156);
    do_fio(&c__1, (char *)&_BLNK__1.khour, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kmin, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.qqif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccif, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqou[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcou[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scou[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqou[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcou[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scou[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqou[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcou[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccou, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcrl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scrl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccrl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccof, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrm[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrm[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrm[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrm[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrm[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrm[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrm[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrm[6], (ftnlen)sizeof(real));
    e_wsfe();
L9500:
    ia = 0;
    if (tblk_1.kdt < tblk_1.ndt) {
	goto L9999;
    }
/*                                                                       TREA884 */
/* ------------        SUMMARIZE                                         TREA885 */
/*                                                                       TREA886 */
    if (_BLNK__1.kntof < 1) {
	_BLNK__1.kntof = 1000000000000;
    }
    waift = waift * 7.48f / 1e6f;
    waoft = waoft * 7.48f / 1e6f;
    warmtt = 0.f;
    bdrmtt = 0.f;
    ssrmtt = 0.f;
    for (_BLNK__1.l = 1; _BLNK__1.l <= 7; ++_BLNK__1.l) {
	_BLNK__1.waint[_BLNK__1.l - 1] = _BLNK__1.waint[_BLNK__1.l - 1] * 
		7.48f / 1e6f;
	_BLNK__1.warmt[_BLNK__1.l - 1] = _BLNK__1.warmt[_BLNK__1.l - 1] * 
		7.48f / 1e6f;
	warmtt += _BLNK__1.warmt[_BLNK__1.l - 1];
	bdrmtt += _BLNK__1.bdrmt[_BLNK__1.l - 1];
/* L9600: */
	ssrmtt += _BLNK__1.ssrmt[_BLNK__1.l - 1];
    }
    warlt = warlt * 7.48f / 1e6f;
    _BLNK__1.wtrmt1 = _BLNK__1.warmt[0] * 1e6f / 7.48f;
    _BLNK__1.wtrmt5 = _BLNK__1.warmt[4] * 1e6f / 7.48f;
    waifrf = warmtt * 100.f / waift;
    bdifrf = bdrmtt * 100.f / bdift;
    ssifrf = ssrmtt * 100.f / ssift;
    coifrf = cormt * 100.f / coift;
    wainrf = warmtt * 100.f / _BLNK__1.waint[0];
    bdinrf = bdrmtt * 100.f / _BLNK__1.bdint[0];
    ssinrf = ssrmtt * 100.f / _BLNK__1.ssint[0];
    coinrf = cormt * 100.f / coint;
    cl2utt = 0.f;
    chemtt = 0.f;
    for (_BLNK__1.l = 1; _BLNK__1.l <= 8; ++_BLNK__1.l) {
	cl2utt += _BLNK__1.cl2ut[_BLNK__1.l - 1];
/* L9700: */
	chemtt += _BLNK__1.chemut[_BLNK__1.l - 1];
    }
    s_wsfe(&io___170);
    do_fio(&c__1, (char *)&waift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&coift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&waoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cooft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.waint[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdint[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssint[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&coint, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&warmtt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdrmtt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssrmtt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cormt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&warlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdrlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssrlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&corlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.warmt[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrmt[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrmt[0], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j1 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&_BLNK__1.warmt[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrmt[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrmt[2], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j3 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    e_wsfe();
    if (_BLNK__1.itreat[2] != 33) {
	goto L9800;
    }
    warst = warst * 7.48f / 1e6f;
    s_wsfe(&io___171);
    do_fio(&c__1, (char *)&warst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdrst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssrst, (ftnlen)sizeof(real));
    e_wsfe();
L9800:
    s_wsfe(&io___172);
    do_fio(&c__1, (char *)&_BLNK__1.warmt[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrmt[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrmt[3], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j4 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&_BLNK__1.warmt[4], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrmt[4], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrmt[4], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j5 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&_BLNK__1.warmt[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bdrmt[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssrmt[6], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j7 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&_BLNK__1.wtrmt1, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.wtrmt5, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&waifrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdifrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssifrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&coifrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&wainrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bdinrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ssinrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&coinrf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.cl2ut[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.chemut[2], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j3 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&_BLNK__1.cl2ut[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.chemut[3], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j4 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&_BLNK__1.cl2ut[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.chemut[6], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j7 << 2) - 5], (ftnlen)
		sizeof(integer));
    }
    do_fio(&c__1, (char *)&cl2utt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&chemtt, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___173);
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&mhour[m - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&mmin[m - 1], (ftnlen)sizeof(integer));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&qav[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&bdcif[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&bdcrl[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&bdrd[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&sscif[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&sscrl[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&ssrd[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&cocif[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&cocrl[m - 1], (ftnlen)sizeof(real));
    }
    for (m = 1; m <= 11; ++m) {
	do_fio(&c__1, (char *)&cord[m - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    if (_BLNK__1.irange == 0) {
	goto L9999;
    }
    _BLNK__1.qqifmx /= 1.547f;
    qqofmx /= 1.547f;
    qqinmx /= 1.547f;
    qqrlmx /= 1.547f;
    qqift /= tblk_1.ndt * 1.547f;
    qqoft /= _BLNK__1.kntof * 1.547f;
    qqint /= tblk_1.ndt * 1.547f;
    qqrlt /= tblk_1.ndt * 1.547f;
    qqifmn /= 1.547f;
    qqofmn /= 1.547f;
    qqinmn /= 1.547f;
    qqrlmn /= 1.547f;
    _BLNK__1.qqrmmx[2] /= 1.547f;
    _BLNK__1.qqrmmx[3] /= 1.547f;
    _BLNK__1.qqrmmx[6] /= 1.547f;
    _BLNK__1.qqoumx[2] /= 1.547f;
    _BLNK__1.qqoumx[3] /= 1.547f;
    _BLNK__1.qqoumx[6] /= 1.547f;
    _BLNK__1.qqrmt[2] /= tblk_1.ndt * 1.547f;
    _BLNK__1.qqrmt[3] /= tblk_1.ndt * 1.547f;
    _BLNK__1.qqrmt[6] /= tblk_1.ndt * 1.547f;
    _BLNK__1.qqout[2] /= tblk_1.ndt * 1.547f;
    _BLNK__1.qqout[3] /= tblk_1.ndt * 1.547f;
    _BLNK__1.qqout[6] /= tblk_1.ndt * 1.547f;
    _BLNK__1.qqrmmn[2] /= 1.547f;
    _BLNK__1.qqrmmn[3] /= 1.547f;
    _BLNK__1.qqrmmn[6] /= 1.547f;
    _BLNK__1.qqoumn[2] /= 1.547f;
    _BLNK__1.qqoumn[3] /= 1.547f;
    _BLNK__1.qqoumn[6] /= 1.547f;
/*                                                                       TREA019 */
    bcift /= tblk_1.ndt;
    bcoft /= _BLNK__1.kntof;
    bcint /= tblk_1.ndt;
    bcrlt /= tblk_1.ndt;
    scift /= tblk_1.ndt;
    scoft /= _BLNK__1.kntof;
    scint /= tblk_1.ndt;
    scrlt /= tblk_1.ndt;
    ccift /= tblk_1.ndt;
    ccoft /= _BLNK__1.kntof;
    ccint /= tblk_1.ndt;
    ccrlt /= tblk_1.ndt;
    _BLNK__1.bcrmt[2] /= tblk_1.ndt;
    _BLNK__1.bcrmt[3] /= tblk_1.ndt;
    _BLNK__1.bcrmt[6] /= tblk_1.ndt;
    _BLNK__1.scrmt[2] /= tblk_1.ndt;
    _BLNK__1.scrmt[3] /= tblk_1.ndt;
    _BLNK__1.scrmt[6] /= tblk_1.ndt;
    _BLNK__1.bcout[2] /= tblk_1.ndt;
    _BLNK__1.bcout[3] /= tblk_1.ndt;
    _BLNK__1.bcout[6] /= tblk_1.ndt;
    _BLNK__1.scout[2] /= tblk_1.ndt;
    _BLNK__1.scout[3] /= tblk_1.ndt;
    _BLNK__1.scout[6] /= tblk_1.ndt;
    ccout /= tblk_1.ndt;
/*                                                                       TREA045 */
    s_wsfe(&io___174);
    do_fio(&c__1, (char *)&_BLNK__1.qqifmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqofmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqinmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmmx[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqoumx[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmmx[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqoumx[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmmx[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqoumx[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqrlmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqint, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmt[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqout[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmt[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqout[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmt[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqout[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqrlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqifmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqofmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqinmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmmn[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqoumn[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmmn[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqoumn[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqrmmn[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qqoumn[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qqrlmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcifmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcofmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcinmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmmx[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcoumx[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmmx[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcoumx[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmmx[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcoumx[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcrlmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcint, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmt[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcout[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmt[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcout[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmt[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcout[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcrlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcifmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcofmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcinmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmmn[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcoumn[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmmn[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcoumn[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcrmmn[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bcoumn[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bcrlmn, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___175);
    do_fio(&c__1, (char *)&scifmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scofmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scinmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmmx[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scoumx[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmmx[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scoumx[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmmx[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scoumx[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scrlmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scint, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmt[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scout[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmt[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scout[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmt[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scout[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scrlt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scifmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scofmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scinmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmmn[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scoumn[2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmmn[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scoumn[3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scrmmn[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scoumn[6], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scrlmn, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccifmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccofmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccinmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccoumx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccrlmx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccift, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccoft, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccint, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ccrlt, (ftnlen)sizeof(real));
    e_wsfe();
    if (ccofmn <= 0.f) {
	s_wsfe(&io___176);
	do_fio(&c__1, (char *)&ccifmn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccofmn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccinmn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccoumn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccrlmn, (ftnlen)sizeof(real));
	e_wsfe();
    }
    if (ccofmn > 0.f) {
	s_wsfe(&io___177);
	do_fio(&c__1, (char *)&ccifmn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccofmn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccinmn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccoumn, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccrlmn, (ftnlen)sizeof(real));
	e_wsfe();
    }
    _BLNK__1.qqifmx *= 1.547f;
/*                                                                       TREA095 */
L9999:
    return 0;
} /* treat_ */

