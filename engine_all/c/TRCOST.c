/* TRCOST.f -- translated by f2c (version 20200916).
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
static doublereal c_b49 = .625;
static doublereal c_b52 = .58;
static doublereal c_b53 = .73;
static doublereal c_b54 = 100.;
static doublereal c_b55 = .27;
static doublereal c_b62 = .91;
static doublereal c_b68 = .67;
static doublereal c_b72 = .7;
static doublereal c_b83 = .628;

/* Subroutine */ int trcost_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0021SUMMARY OF TREATMENT COSTS\002,/)";
    static char fmt_501[] = "(f10.2,2i10,f10.4)";
    static char fmt_502[] = "(8i10)";
    static char fmt_603[] = "(\0020\002,15x,\002ASSUMED FUTURE ENGINEERING N"
	    "EWS RECORD INDICES\002,/,\002 \002,15x,\002CONSTRUCTION  -  20 C"
	    "ITY AVERAGE\002,/,\0020\002,23x,\002YEAR\002,5x,\002ENR INDEX"
	    "\002,/)";
    static char fmt_605[] = "(\002 \002,21x,i6,5x,i6)";
    static char fmt_504[] = "(f10.0,f10.5,3f10.2)";
    static char fmt_602[] = "(\0020\002,15x,\002COST PARAMETERS . .\002,/"
	    ",\002 \002,20x,\002INTEREST RATE        =\002,f10.2,\002 PERCEN"
	    "T\002,/,\002 \002,20x,\002AMORTIZATION PERIOD  =\002,i10,\002 YE"
	    "ARS\002,/,\002 \002,20x,\002CAP. RECOVERY FACTOR =\002,f10.4,/"
	    ",\002 \002,20x,\002YEAR OF SIMULATION   =\002,i10,/,\002 \002,20"
	    "x,\002SITE LOCATION FACTOR =\002,f10.4)";
    static char fmt_604[] = "(\0020\002,15x,\002UNIT COSTS . .\002,/,\002"
	    " \002,20x,\002LAND     =\002,f10.2,\002  $/ACRE\002,/,\002 \002,"
	    "20x,\002POWER    =\002,f11.3,\002 $/KWH\002,/,\002 \002,20x,\002"
	    "CHLORINE =\002,f11.3,\002 $/LB\002,/,\002 \002,20x,\002POLYMERS ="
	    "\002,f11.3,\002 $/LB\002,/,\002 \002,20x,\002ALUM     =\002,f10."
	    "2,\002  $/LB\002)";
    static char fmt_681[] = "(\0020\002,39x,\002CAPITAL   COSTS\002,13x,\002"
	    "ANNUAL   COSTS\002,16x,\002STORM  EVENT  COSTS\002)";
    static char fmt_682[] = "(\002 \002,26x,\002_________  _________________"
	    "___  _____________\002,\002__________________  _________________"
	    "______________\002)";
    static char fmt_683[] = "(\002 \002,11x,\002TREATMENT\002,8x,\002LEVE"
	    "L\002,6x,\002INSTAL      \002,\002LAND      INSTAL      LAND    "
	    "MIN MAINT   CHLORINE   \002,\002  CHEM      OTHER\002)";
    static char fmt_684[] = "(\002 \002,24x,9(\002  _________\002))";
    static char fmt_685[] = "(\002 \002,8x,4a4,5x,i2,f14.0,7f11.0)";
    static char fmt_686[] = "(\002 \002,8x,\002( FINE SCREENS )\002,5x,\002("
	    "3A)  (\002,f9.0,4(\002)(\002,f9.0),\002)(\002,2(7x,\0020.)(\002)"
	    ",f9.0,\002)\002)";
    static char fmt_687[] = "(\0020\002,26x,\002SUBTOTAL\002,8(\002 $\002,f9"
	    ".0))";
    static char fmt_688[] = "(\0020\002,26x,\002TOTAL\002,9x,\002$\002,f10.0"
	    ",16x,\002$\002,f10.0,22x,\002$\002,f10.0)";
    static char fmt_680[] = "(\0020\002,26x,\002TOTAL PER\002,/,\002 \002,26"
	    "x,\002TRIB ACRE\002,5x,\002$\002,f10.0,16x,\002$\002,f10.0,22x"
	    ",\002$\002,f10.0)";
    static char fmt_689[] = "(\0020\002,/,\0020\002,26x,\002TOTAL LAND REQUI"
	    "REMENT =\002,f10.2,\002 ACRES.\002)";
    static char fmt_690[] = "(\0020*** ITREAT(\002,i1,\002) = \002,i2,\002 I"
	    "S OF A TYPE NOT PRESENTLY MODELED.  EXECUTION STOPPED\002)";
    static char fmt_691[] = "(\0020***  YEAR OF MODEL =\002,i6,\002 IS BEFOR"
	    "E 1970\002,\002, WHICH IS NOT ACCEPTABLE TO THIS PROGRAM.\002)";
    static char fmt_692[] = "(\0020***  YEAR OF MODEL =\002,i6,\002 IS AFTER"
	    " 1980\002,\002, WHICH IS NOT ACCEPTABLE TO THIS PROGRAM.\002)";

    /* System generated locals */
    real r__1;
    doublereal d__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), s_rsfe(cilist *), do_fio(integer *
	    , char *, ftnlen), e_rsfe(void);
    double pow_ri(real *, integer *), pow_dd(doublereal *, doublereal *), 
	    r_lg10(real *), exp(doublereal), sqrt(doublereal);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static real h__;
    static integer i__, j, k;
    static real q, crc, crf, enr[15];
    static integer ienr[15], kenr;
    static real qmgd, alsc, bmsc;
    static integer nyrs;
    static real uccl2, aland[7], alasc, clasc, capsc, annsc, sitef;
    static integer kyear;
    static real othsc;
    static integer modyr;
    static real cl2cst[7], c2cstt, basicm[7], alandt, capcst[7], clacst[7], 
	    anncst[7], alacst[7], chcost[7], othcst[7], ratepc, ucland, 
	    ucpowr, ucpoly, ucalum, rqland, cpcstt, clcstt, ancstt, alcstt, 
	    bsicmt, chcstt, otcstt, captot, anntot, stmtot;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___2 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___10 = { 0, 5, 0, fmt_502, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_605, 0 };
    static cilist io___17 = { 0, 5, 0, fmt_504, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___58 = { 0, 6, 0, fmt_681, 0 };
    static cilist io___59 = { 0, 6, 0, fmt_682, 0 };
    static cilist io___60 = { 0, 6, 0, fmt_683, 0 };
    static cilist io___61 = { 0, 6, 0, fmt_684, 0 };
    static cilist io___63 = { 0, 6, 0, fmt_685, 0 };
    static cilist io___64 = { 0, 6, 0, fmt_686, 0 };
    static cilist io___65 = { 0, 6, 0, fmt_684, 0 };
    static cilist io___66 = { 0, 6, 0, fmt_687, 0 };
    static cilist io___67 = { 0, 6, 0, fmt_682, 0 };
    static cilist io___68 = { 0, 6, 0, fmt_688, 0 };
    static cilist io___69 = { 0, 6, 0, fmt_682, 0 };
    static cilist io___70 = { 0, 6, 0, fmt_680, 0 };
    static cilist io___71 = { 0, 6, 0, fmt_682, 0 };
    static cilist io___72 = { 0, 6, 0, fmt_689, 0 };
    static cilist io___73 = { 0, 6, 0, fmt_690, 0 };
    static cilist io___74 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___75 = { 0, 6, 0, fmt_692, 0 };


/*                                                                       TRCO 33 */
    if (_BLNK__1.icost < 1) {
	goto L9999;
    }
/*                                                                       TRCO 35 */
    s_wsfe(&io___1);
    e_wsfe();
/*                                                                       TRCO 38 */
/*                    READ AND WRITE GENERAL COST PARAMETERS             TRCO 39 */
/*                                                                       TRCO 40 */
    s_rsfe(&io___2);
    do_fio(&c__1, (char *)&ratepc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nyrs, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&modyr, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&sitef, (ftnlen)sizeof(real));
    e_rsfe();
    if (modyr < 1970) {
	goto L9100;
    }
    if (modyr > 1980) {
	goto L9200;
    }
/*                   DEFAULT VALUES                                      TRCO 45 */
    if (ratepc == 0.f) {
	ratepc = 7.f;
    }
    if (nyrs == 0) {
	nyrs = 25;
    }
    if (sitef == 0.f) {
	sitef = 1.f;
    }
    r__1 = ratepc * .01f + 1.f;
    crc = pow_ri(&r__1, &nyrs);
    crf = ratepc * .01f * crc / (crc - 1.f);
    kenr = modyr - 1969;
    s_rsfe(&io___10);
    for (i__ = 1; i__ <= 11; ++i__) {
	do_fio(&c__1, (char *)&ienr[i__ - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    s_wsfe(&io___13);
    e_wsfe();
    for (i__ = 1; i__ <= 11; ++i__) {
	enr[i__ - 1] = (real) ienr[i__ - 1];
	kyear = i__ + 1969;
	s_wsfe(&io___16);
	do_fio(&c__1, (char *)&kyear, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ienr[i__ - 1], (ftnlen)sizeof(integer));
	e_wsfe();
/* L700: */
    }
/*                                                                       TRCO 64 */
/*                    READ GENERAL UNIT COSTS                            TRCO 65 */
/*                                                                       TRCO 66 */
    s_rsfe(&io___17);
    do_fio(&c__1, (char *)&ucland, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ucpowr, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&uccl2, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ucpoly, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ucalum, (ftnlen)sizeof(real));
    e_rsfe();
/*                                                                       TRCO 69 */
/*                    UCLAND = UNIT COST OF LAND,     $/ACRE             TRCO 70 */
/*                    UCPOWR = UNIT COST OF POWER,    $/KWH              TRCO 71 */
/*                    UCCL2  = UNIT COST OF CHLORINE, $/LB               TRCO 72 */
/*                    UCPOLY = UNIT COST OF POLYMERS, $/LB               TRCO 73 */
/*                    UCALUM = UNIT COST OF ALUM,     $/LB               TRCO 74 */
/*                    RATEPC = INTEREST RATE FOR AMORTIZATION, PERCENT   TRCO 75 */
/*                    NYRS   = AMORTIZATION PERIOD, YEARS                TRCO 76 */
/*                    MODYR  = YEAR OF MODEL, FOR COSTS                  TRCO 77 */
/*                    SITEF  = AN ENR FACTOR FOR GEOGRAPHIC LOCATION OF STRCO 78 */
/*                    L      = LEVEL NUMBER                              TRCO 79 */
/*                    ENR    = ENG. NEWS RECORD COST INDEX, FOR YEAR & LOTRCO 80 */
/*                                                                       TRCO 81 */
/*                   DEFAULT VALUES                                      TRCO 82 */
    if (ucland == 0.f) {
	ucland = 2e4f;
    }
    if (ucpowr == 0.f) {
	ucpowr = .02f;
    }
    if (uccl2 == 0.f) {
	uccl2 = .2f;
    }
    if (ucpoly == 0.f) {
	ucpoly = 1.25f;
    }
    if (ucalum == 0.f) {
	ucalum = .03f;
    }
    s_wsfe(&io___23);
    do_fio(&c__1, (char *)&ratepc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nyrs, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&crf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&modyr, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&sitef, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       TRCO 95 */
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&ucland, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ucpowr, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&uccl2, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ucpoly, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ucalum, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       TRCO103 */
/*                   INITIALIZE                                          TRCO104 */
/*                                                                       TRCO105 */
    for (_BLNK__1.l = 1; _BLNK__1.l <= 7; ++_BLNK__1.l) {
	capcst[_BLNK__1.l - 1] = 0.f;
	aland[_BLNK__1.l - 1] = 0.f;
	clacst[_BLNK__1.l - 1] = 0.f;
	anncst[_BLNK__1.l - 1] = 0.f;
	alacst[_BLNK__1.l - 1] = 0.f;
	basicm[_BLNK__1.l - 1] = 0.f;
	cl2cst[_BLNK__1.l - 1] = 0.f;
	chcost[_BLNK__1.l - 1] = 0.f;
/* L900: */
	othcst[_BLNK__1.l - 1] = 0.f;
    }
/*                                                                       TRCO116 */
/*                    CAPCST = CAPITAL COST OF INSTALLED EQUIPMENT, $    TRCO117 */
/*                    ALAND  = AREA OF LAND REQIRED FOR THIS EQUIP, ACRESTRCO118 */
/*                    CLACST = CAPITAL COST OF LAND REQUIRED, $          TRCO119 */
/*                    ANNCST = AMORTIZED COST OF INSTALLED EQUIPMENT, $/YTRCO120 */
/*                    ALACST = AMORTIZED COST OF LAND REQUIRED, $/YEAR   TRCO121 */
/*                    BASICM = COST OF MINIMUM MAINTENENCE (NO STORMS), $TRCO122 */
/*                    CL2CST = COST OF CHLORINE, $/STORM                 TRCO123 */
/*                    CHCOST = COST OF POLYMERS AND ALUM, $/STORM        TRCO124 */
/*                    OTHCST = ALL OTHER STORM COSTS, $/STORM            TRCO125 */
/*                                                                       TRCO126 */
    q = _BLNK__1.qmod[_BLNK__1.kmod - 1];
    qmgd = q;
    if (q < 12.f) {
	q = 12.f;
    }
/*                                                                       TRCO130 */
/* ---------          LEVEL 1 BRANCH (FOR TREATMENT BY BAR RACKS)         TRCO131 */
/*                                                                       TRCO132 */
/* L1000: */
    k = _BLNK__1.itreat[0] - 10;
    _BLNK__1.l = 1;
    switch (k) {
	case 1:  goto L2000;
	case 2:  goto L1200;
    }
/*                                                                       TRCO136 */
/*                   12)  FOR BAR RACKS                                  TRCO137 */
/*                                                                       TRCO138 */
L1200:
    if (_BLNK__1.scrcap < 120.f) {
	_BLNK__1.scrcap = 120.f;
    }
    capcst[0] = _BLNK__1.nscrn * ((_BLNK__1.scrcap - 120.f) * 1e3f / 240.f + 
	    1.1e4f) * enr[kenr - 1] / 1e3f;
/*                     BASED ON JACKSONVILLE, 1959  (ENR = 790),ADJ TO ENTRCO142 */
    if (qmgd <= 100.f) {
	d__1 = (doublereal) qmgd;
	capcst[0] += pow_dd(&d__1, &c_b49) * 1e4f * enr[kenr - 1] / 1034.f;
    }
    if (qmgd > 100.f) {
	capcst[0] += qmgd / 100.f * 1e3f * 178.f * enr[kenr - 1] / 1034.f;
    }
    capcst[0] *= sitef;
/*                    BASED ON 20 CITIES AV, ASSUMED 1966 (ENR = 1034)   TRCO150 */
    aland[0] = (_BLNK__1.qdesyn * 3.f + 2700.f) / 43560.f;
    clacst[0] = aland[0] * ucland * enr[kenr - 1] / enr[0];
    anncst[0] = capcst[0] * crf;
    alacst[0] = clacst[0] * .01f * ratepc;
    basicm[0] = capcst[0] * .01f;
    cl2cst[0] = 0.f;
    chcost[0] = 0.f;
    othcst[0] = _BLNK__1.wtrmt1 * .07f * enr[kenr - 1] / 250.f + 20.f;
/*                     BASED ON WORCESTER, 1940  (ENR = 250)             TRCO159 */
/*                                                                       TRCO160 */
/* ---------          LEVEL 2 BRANCH (FOR INLET PUMPING)                  TRCO161 */
/*                                                                       TRCO162 */
L2000:
    k = _BLNK__1.itreat[1] - 20;
    _BLNK__1.l = 2;
    switch (k) {
	case 1:  goto L3000;
	case 2:  goto L2200;
    }
/*                                                                       TRCO166 */
/*                   22)  FOR INLET PUMPING (STATION)                    TRCO167 */
/*                                                                       TRCO168 */
L2200:
    d__1 = (doublereal) qmgd;
    capcst[1] = pow_dd(&d__1, &c_b52) * 2.5e4f * sitef * enr[kenr - 1] / 
	    1314.f;
    if (qmgd > 20.f) {
	d__1 = (doublereal) qmgd;
	capcst[1] = pow_dd(&d__1, &c_b53) * 1.6e4f * sitef * enr[kenr - 1] / 
		1314.f;
    }
    if (qmgd > 100.f) {
	capcst[1] = qmgd * (1.6e4f / pow_dd(&c_b54, &c_b55)) * sitef * enr[
		kenr - 1] / 1314.f;
    }
    h__ = _BLNK__1.head1;
    if (h__ < 10.f) {
	h__ = 10.f;
    }
    capcst[1] += (h__ - 10.f) * ((r_lg10(&qmgd) - .778f) * 9.5e-4f / 1.824f + 
	    .0017f);
    aland[1] = qmgd * (975.f - qmgd) * 6.f / 2.0691e7f;
    clacst[1] = aland[1] * ucland * enr[kenr - 1] / enr[0];
    anncst[1] = capcst[1] * crf;
    alacst[1] = clacst[1] * .01f * ratepc;
    basicm[1] = capcst[1] * .02f;
    cl2cst[1] = 0.f;
    chcost[1] = 0.f;
    othcst[1] = ucpowr * 62.4f * _BLNK__1.qdesyn * h__ / 516.28499999999997f 
	    + 15.f;
/*                                                                       TRCO186 */
/* ---------          LEVEL 3 BRANCH (FOR PRIMARY TREATMENT)              TRCO187 */
/*                                                                       TRCO188 */
L3000:
    k = _BLNK__1.itreat[2] - 30;
    _BLNK__1.l = 3;
    switch (k) {
	case 1:  goto L4000;
	case 2:  goto L3200;
	case 3:  goto L3200;
	case 4:  goto L3400;
	case 5:  goto L3500;
    }
/*                                                                       TRCO192 */
/*                   32) & 33)  FOR DISSOLVED AIR FLOATATION             TRCO193 */
/*                                                                       TRCO194 */
/*                   BASED ON BAKER ST, SAN FRANCISCO, ADJUSTED          TRCO195 */
L3200:
    if (qmgd <= 15.f) {
	capcst[2] = qmgd * 1.35f * exp(2.3026f / (r_lg10(&qmgd) * .0114f + 
		.2075f));
    }
    if (qmgd > 15.f && qmgd <= 100.f) {
	capcst[2] = qmgd * 1.35f * exp((4.6032f - r_lg10(&qmgd) * .0559f) * 
		2.3026f);
    }
    if (qmgd > 100.f) {
	capcst[2] = qmgd * 37800.f;
    }
/*                     BASED ON 20 CITIES AV, 1967 (ENR = 1098)          TRCO202 */
    capcst[2] = capcst[2] * sitef * enr[kenr - 1] / 1098.f;
/*                   ADD FOR MECH. SCRAPERS IF NOT PRECEEDED BY FINE SCRETRCO204 */
    if (_BLNK__1.itreat[2] == 33) {
	capcst[2] += qmgd * 500.f;
    }
/*                   ADD FOR CHLORINATOR (GAS FEED ASS'D) IF CHLORINE ADDTRCO206 */
    if (_BLNK__1.icl2 > 0) {
	capcst[2] += qmgd * 500.f;
    }
/*                   ADD FOR DOSING EQUIP IF POLYMERS ADDED              TRCO208 */
/* ??   IF (ICHEM .GT. ))                                                 TRCO209 */
    aland[2] = qmgd * 1e4f / 1.089e6f;
    rqland = _BLNK__1.tsurfa * 2.f / 43560.f;
    if (aland[2] < rqland) {
	aland[2] = rqland;
    }
    clacst[2] = aland[2] * ucland * enr[kenr - 1] / enr[0];
    anncst[2] = capcst[2] * crf;
    alacst[2] = clacst[2] * .01f * ratepc;
    basicm[2] = capcst[2] * .02f;
    cl2cst[2] = _BLNK__1.cl2ut[2] * uccl2;
    chcost[2] = _BLNK__1.chemut[2] * ucpoly;
    othcst[2] = _BLNK__1.waint[2] * 1e3f * .004f + 15.f;
    if (_BLNK__1.itreat[2] == 33) {
	goto L3400;
    }
    goto L4000;
/*                                                                       TRCO222 */
/*                   33) & 34)  FOR FINE SCREENS                         TRCO223 */
/*                                                                       TRCO224 */
L3400:
    capsc = qmgd * 1.2e4f * sitef * enr[kenr - 1] / 1314.f;
    capcst[2] += capsc;
    alsc = q / 6.f * 3e3f / (sqrt(q / 6.f) * 43560.f);
    aland[2] += alsc;
    clasc = alsc * ucland;
    clacst[2] = aland[2] * ucland * enr[kenr - 1] / enr[0];
    anncst[2] = capcst[2] * crf;
    annsc = capsc * crf;
    alacst[2] = clacst[2] * .01f * ratepc;
    alasc = clasc * .01f * ratepc;
    bmsc = capsc * .02f;
    basicm[2] += bmsc;
    cl2cst[2] += 0.f;
    chcost[2] += 0.f;
    othsc = _BLNK__1.waint[2] * 1e3f * .006f + 15.f;
    othcst[2] += othsc;
    goto L4000;
/*                                                                       TRCO242 */
/*                   35)  FOR SEDIMENTATION                              TRCO243 */
/*                                                                       TRCO244 */
L3500:
    switch (_BLNK__1.istor) {
	case 1:  goto L3600;
	case 2:  goto L3700;
    }
/*                   IN NEW SED TANKS                                    TRCO246 */
L3600:
    d__1 = (doublereal) (qmgd * 700.f / _BLNK__1.ovrsed);
    capcst[2] = pow_dd(&d__1, &c_b62) * 4.3e4f;
    if (qmgd > 100.f) {
	d__1 = (doublereal) (7e4f / _BLNK__1.ovrsed);
	capcst[2] = qmgd * 430.f * pow_dd(&d__1, &c_b62);
    }
    capcst[2] = capcst[2] * sitef * enr[kenr - 1] / 1e3f;
/*                   BASED ON 20 CITIES AV, 1967 (ENR = 1098), ADJUSTED  TRCO250 */
    aland[2] = q * 1e6f * 2.f / (_BLNK__1.ovrsed * 43560.f);
    othcst[2] = _BLNK__1.waint[2] * 1e3f * .004f + 15.f;
    goto L3800;
/*                   IN STORAGE                                          TRCO254 */
L3700:
    capcst[2] = stbk_1.cpcuyd * (stbk_1.stormx / 27.f) * sitef * enr[kenr - 1]
	     / 1314.f;
    aland[2] = stbk_1.aplan / 43560.f;
    othcst[2] = _BLNK__1.waint[2] * 1e3f * .005f;
/*                   IN EITHER                                           TRCO258 */
L3800:
    clacst[2] = aland[2] * ucland * enr[kenr - 1] / enr[0];
    anncst[2] = capcst[2] * crf;
    alacst[2] = clacst[2] * .01f * ratepc;
    basicm[2] = capcst[2] * .01f;
    chcost[2] = 0.f;
    cl2cst[2] = _BLNK__1.cl2ut[2] * uccl2;
/*                                                                       TRCO265 */
/* ---------          LEVEL 4 BRANCH (FOR SECONDARY TREATMENT)            TRCO266 */
/*                                                                       TRCO267 */
L4000:
    k = _BLNK__1.itreat[3] - 40;
    _BLNK__1.l = 4;
    switch (k) {
	case 1:  goto L5000;
	case 2:  goto L4200;
	case 3:  goto L4300;
    }
/*                                                                       TRCO271 */
/*                   42)  FOR MICROSTRAINERS                             TRCO272 */
/*                                                                       TRCO273 */
L4200:
    capcst[3] = 2e4f;
    if (qmgd < 25.f) {
	capcst[3] = 3e4f;
    }
    capcst[3] = capcst[3] * qmgd * sitef * enr[kenr - 1] / 1314.f;
/*                   BASED ON 20 CITIES AV, 1970 (ENR = ENR(1))          TRCO277 */
    aland[3] = q * .5f * 3e3f / (sqrt(q / 12.f) * 43560.f);
    if (qmgd < 25.f) {
	aland[3] *= 1.333f;
    }
    clacst[3] = aland[3] * ucland * enr[kenr - 1] / enr[0];
    anncst[3] = capcst[3] * crf;
    alacst[3] = clacst[3] * .01f * ratepc;
    basicm[3] = capcst[3] * .02f;
    chcost[3] = 0.f;
    cl2cst[3] = 0.f;
/*                   BASED ON HANOVER PARK                               TRCO286 */
    othcst[3] = _BLNK__1.waint[3] * 1e3f * .006f + 15.f;
    goto L5000;
/*                                                                       TRCO289 */
/*                   43)  FOR HIGH RATE FILTERS                          TRCO290 */
/*                                                                       TRCO291 */
L4300:
    d__1 = (doublereal) qmgd;
    capcst[3] = pow_dd(&d__1, &c_b68) * 5.4e4f;
    capcst[3] = capcst[3] * sitef * enr[kenr - 1] / 1058.f;
/*                   BASED ON 20 CITIES AV, 1967  (ENR = 1058)           TRCO294 */
    aland[3] = q * 1e6f * 2.5f / 1.254528e9f;
    clacst[3] = aland[3] * ucland * enr[kenr - 1] / enr[0];
    anncst[3] = capcst[3] * crf;
    alacst[3] = clacst[3] * .01f * ratepc;
    basicm[3] = capcst[3] * .02f;
    chcost[3] = _BLNK__1.chemut[3] * ucpoly;
    cl2cst[3] = 0.f;
    othcst[3] = _BLNK__1.waint[3] * 1e3f * .01f + 15.f;
/*                                                                       TRCO303 */
/* ---------          LEVEL 5 BRANCH (FOR EFFLUENT SCREENS)               TRCO304 */
/*                                                                       TRCO305 */
L5000:
    k = _BLNK__1.itreat[4] - 50;
    _BLNK__1.l = 5;
    switch (k) {
	case 1:  goto L6000;
	case 2:  goto L5200;
    }
/*                                                                       TRCO309 */
/*                   52)  FOR EFFLUENT SCREENS                           TRCO310 */
/*                                                                       TRCO311 */
L5200:
    if (qmgd >= 100.f) {
	goto L5210;
    }
    d__1 = (doublereal) qmgd;
    capcst[4] = qmgd * (5e3f / pow_dd(&d__1, &c_b72)) * sitef * enr[kenr - 1] 
	    / 1314.f;
/*                   INSTALLATION BASED ON 20 CITIES AV, 1970            TRCO314 */
    d__1 = (doublereal) qmgd;
    capcst[4] += pow_dd(&d__1, &c_b49) * 7e3f * sitef * enr[kenr - 1] / 
	    1034.f;
/*                   CHANNEL WKS BASED ON 20 CITIES AV, ASSUMED 1966 (ENRTRCO317 */
    goto L5220;
L5210:
    capcst[4] = qmgd * 200.f * sitef * enr[kenr - 1] / 1314.f;
/*                   INSTALLATION BASED ON 20 CITIES AV, 1970            TRCO320 */
    capcst[4] += qmgd / 100.f * 700.f * 178.f * sitef * enr[kenr - 1] / 
	    1034.f;
/*                   CHANNEL WKS BASED ON 20 CITIES AV, ASSUMED 1966 (ENRTRCO323 */
L5220:
    aland[4] = (_BLNK__1.qdesyn * 3.f + 2700.f) / 43560.f;
    clacst[4] = aland[4] * ucland * enr[kenr - 1] / enr[0];
    anncst[4] = capcst[4] * crf;
    alacst[4] = clacst[4] * .01f * ratepc;
    basicm[4] = capcst[4] * .015f;
    chcost[4] = 0.f;
    cl2cst[4] = 0.f;
    othcst[4] = _BLNK__1.wtrmt5 * .3f * 1e3f / 250.f + 15.f;
/*                     BASED ON WORCESTER, 1940  (ENR = 250)             TRCO332 */
    goto L6000;
/*                                                                       TRCO334 */
/* ---------          LEVEL 6 BRANCH (FOR OUTLET PUMPING)                 TRCO335 */
/*                                                                       TRCO336 */
L6000:
    k = _BLNK__1.itreat[5] - 60;
    _BLNK__1.l = 6;
    switch (k) {
	case 1:  goto L7000;
	case 2:  goto L6200;
    }
/*                                                                       TRCO340 */
/*                   62)  FOR OUTLET PUMPING (STATION)                   TRCO341 */
/*                                                                       TRCO342 */
L6200:
    d__1 = (doublereal) qmgd;
    capcst[5] = pow_dd(&d__1, &c_b52) * 2.5e4f * sitef * enr[kenr - 1] / 
	    1314.f;
    if (qmgd > 20.f) {
	d__1 = (doublereal) qmgd;
	capcst[5] = pow_dd(&d__1, &c_b53) * 1.6e4f * sitef * enr[kenr - 1] / 
		1314.f;
    }
    if (qmgd > 100.f) {
	capcst[5] = qmgd * (1.6e4f / pow_dd(&c_b54, &c_b55)) * sitef * enr[
		kenr - 1] / 1314.f;
    }
    h__ = _BLNK__1.head2;
    if (h__ < 10.f) {
	h__ = 10.f;
    }
    capcst[5] += (h__ - 10.f) * ((r_lg10(&qmgd) - .778f) * 9.5e-4f / 1.824f + 
	    .0017f);
    aland[5] = qmgd * (975.f - qmgd) * 6.f / 2.0691e7f;
    clacst[5] = aland[5] * ucland * enr[kenr - 1] / enr[0];
    anncst[5] = capcst[5] * crf;
    alacst[5] = clacst[5] * .01f * ratepc;
    basicm[5] = capcst[5] * .02f;
    cl2cst[5] = 0.f;
    chcost[5] = 0.f;
    othcst[5] = ucpowr * 62.4f * _BLNK__1.qdesyn * h__ / 590.03999999999996f 
	    + 15.f;
/*                                                                       TRCO360 */
/* ---------          LEVEL 7 BRANCH (FOR CHLORINE CONTACT TIME)          TRCO361 */
/*                                                                       TRCO362 */
L7000:
    k = _BLNK__1.itreat[6] - 70;
    _BLNK__1.l = 7;
    switch (k) {
	case 1:  goto L8000;
	case 2:  goto L7200;
    }
/*                                                                       TRCO366 */
/*                   72)  FOR CHLORINE CONTACT TANK                      TRCO367 */
/*                                                                       TRCO368 */
L7200:
    d__1 = (doublereal) qmgd;
    capcst[6] = pow_dd(&d__1, &c_b83) * 18350.f * sitef * enr[kenr - 1] / 
	    1e3f;
/*                   ABOVE COSTS INCLUDE CHLORINATOR                     TRCO370T */
/*                   BASED ON AVERAGE B/T SMITH'S FIG. 16 AND M&E COST   TRCO371T */
/*                   CURVE BY RICH (ENR=1000)                            TRCO372T */
    aland[6] = _BLNK__1.volcon * 1.15f / 435600.f;
    clacst[6] = aland[6] * ucland * enr[kenr - 1] / enr[0];
    anncst[6] = capcst[6] * crf;
    alacst[6] = clacst[6] * .01f * ratepc;
    basicm[6] = capcst[6] * .02f;
    cl2cst[6] = _BLNK__1.cl2ut[6] * uccl2;
    chcost[6] = 0.f;
    othcst[6] = 15.f;
/*                                                                       TRCO382 */
/* ------------        PREPARE AND PRINT COST SUMMARY                     TRCO383 */
/*                                                                       TRCO384 */
L8000:
    cpcstt = 0.f;
    alandt = 0.f;
    clcstt = 0.f;
    ancstt = 0.f;
    alcstt = 0.f;
    bsicmt = 0.f;
    c2cstt = 0.f;
    chcstt = 0.f;
    otcstt = 0.f;
    for (_BLNK__1.l = 1; _BLNK__1.l <= 7; ++_BLNK__1.l) {
	cpcstt += capcst[_BLNK__1.l - 1];
	alandt += aland[_BLNK__1.l - 1];
	clcstt += clacst[_BLNK__1.l - 1];
	ancstt += anncst[_BLNK__1.l - 1];
	alcstt += alacst[_BLNK__1.l - 1];
	bsicmt += basicm[_BLNK__1.l - 1];
	c2cstt += cl2cst[_BLNK__1.l - 1];
	chcstt += chcost[_BLNK__1.l - 1];
/* L8100: */
	otcstt += othcst[_BLNK__1.l - 1];
    }
    captot = cpcstt + clcstt;
    anntot = ancstt + alcstt + bsicmt;
    stmtot = c2cstt + chcstt + otcstt;
    s_wsfe(&io___58);
    e_wsfe();
    s_wsfe(&io___59);
    e_wsfe();
    s_wsfe(&io___60);
    e_wsfe();
    s_wsfe(&io___61);
    e_wsfe();
    for (_BLNK__1.l = 1; _BLNK__1.l <= 7; ++_BLNK__1.l) {
	j = _BLNK__1.jm[_BLNK__1.l - 1];
/* L8200: */
	s_wsfe(&io___63);
	for (i__ = 1; i__ <= 4; ++i__) {
	    do_fio(&c__1, (char *)&blk1_1.name__[i__ + (j << 2) - 5], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&_BLNK__1.l, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&capcst[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&clacst[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&anncst[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&alacst[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&basicm[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&cl2cst[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&chcost[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&othcst[_BLNK__1.l - 1], (ftnlen)sizeof(real));
	e_wsfe();
    }
    if (_BLNK__1.itreat[2] == 33) {
	s_wsfe(&io___64);
	do_fio(&c__1, (char *)&capsc, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&clasc, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&annsc, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&alasc, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&bmsc, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&othsc, (ftnlen)sizeof(real));
	e_wsfe();
    }
    s_wsfe(&io___65);
    e_wsfe();
    s_wsfe(&io___66);
    do_fio(&c__1, (char *)&cpcstt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&clcstt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ancstt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&alcstt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bsicmt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&c2cstt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&chcstt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&otcstt, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___67);
    e_wsfe();
    s_wsfe(&io___68);
    do_fio(&c__1, (char *)&captot, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&anntot, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stmtot, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___69);
    e_wsfe();
/*                                                                       TRCO438 */
    captot /= _BLNK__1.triba;
    anntot /= _BLNK__1.triba;
    stmtot /= _BLNK__1.triba;
    s_wsfe(&io___70);
    do_fio(&c__1, (char *)&captot, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&anntot, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stmtot, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___71);
    e_wsfe();
    s_wsfe(&io___72);
    do_fio(&c__1, (char *)&alandt, (ftnlen)sizeof(real));
    e_wsfe();
    goto L9999;
/*                                                                       TRCO451 */
/* ------------------ ERROR MESSAGES -------------------------------------TRCO452 */
/*                                                                       TRCO453 */
/* L9000: */
    s_wsfe(&io___73);
    do_fio(&c__1, (char *)&_BLNK__1.l, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.itreat[_BLNK__1.l - 1], (ftnlen)sizeof(
	    integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TRCO458 */
L9100:
    s_wsfe(&io___74);
    do_fio(&c__1, (char *)&modyr, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TRCO463 */
L9200:
    s_wsfe(&io___75);
    do_fio(&c__1, (char *)&modyr, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TRCO468 */
/*                                                                       TRCO469 */
L9999:
    return 0;
} /* trcost_ */

