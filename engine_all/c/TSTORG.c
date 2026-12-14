/* TSTORG.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int tstorg_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0021STORAGE SOLUTION FOR\002,i4,\002 TIME-STE"
	    "PS FOLLOWS\002,\002, ON A STEP-BY-STEP BASIS\002,//)";
    static char fmt_602[] = "(\0020U STP TIME INFLOW OUTFLOW  STORAGE DEPT"
	    "H\002,2x,\002IN: BOD\002,5x,\002SS STOR: BOD\002,7x,\002SS\002,4"
	    "x,\002BOD\002,5x,\002SS OUT: BOD\002,5x,\002SS\002,4x,\002BOD"
	    "\002,5x,\002SS\002,2x,\002 J   L\002,/,\002 N NO (MIN)  (CFS)  ("
	    "CFS)   (CU.FT) (FT.)\002,5x,\002(LB)   (LB)\002,6x,\002(LB)\002,"
	    "5x,\002(LB) (MG/L) (MG/L)\002,5x,\002(LB)   (LB) (MG/L) (MG/L"
	    ")\002,2x,\002 P   P\002,/)";
    static char fmt_603[] = "(\002 \002,i1,\002  0   0.0    0.0\002,f7.1,f10"
	    ".0,f6.2)";
    static char fmt_604[] = "(\002   \002)";
    static char fmt_605[] = "(\002 \002,60x,\002NEW DSTART =\002,f6.2,\002 F"
	    "T.\002,\002, IN UNIT NO.\002,i3)";
    static char fmt_606[] = "(\002 \002,i1,i3,f6.1,2f7.1,f10.0,f6.2,2x,2f7.1"
	    ",f10.1,f9.1,2f7.1,f9.1,3f7.1,2i4)";
    static char fmt_666[] = "(\002 \002,40x,\002COLIN= \002,1pe9.2,\002SCOL("
	    "MPN)=\002,e9.2,\002CONC=\002,e9.2,\002COLOUT=\002,e9.2,\002CONC"
	    "=\002,e9.2)";
    static char fmt_607[] = "(\0020\002,/,\002 \002,26x,\002FOR THESE\002,"
	    "i4,\002 TIME STEPS \002,\002IN STORAGE UNIT NO.\002,i3,/,\002"
	    " \002,36x,\002CUMULATIVE INFLOW  =\002,f12.0,\002 CU.FT.\002,/"
	    ",\002 \002,36x,\002CUMULATIVE OUTFLOW =\002,f12.0,\002 CU.FT."
	    "\002)";
    static char fmt_691[] = "(\002 \002,14x,\002UNIT HAS FLOODED - HYDROGRAP"
	    "H TERMINATED\002)";
    static char fmt_692[] = "(\002 \002,14x,\002BUFFER VOLUME BETWEEN LEVELS"
	    " DSTART AND DSTOP \002,\002IS TOO SMALL,\002,/,\002 \002,14x,"
	    "\002RESULTING IN NEGATIVE VOLOUT (AND FON).\002)";
    static char fmt_693[] = "(\0020 *** TERMINATE - INPUT TO TINTRP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. STORAG)\002)";
    static char fmt_694[] = "(\0020 *** TERMINATE - INPUT TO TINTRP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. STORAG)\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, k, ii, kp;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real fon, sssc;
    static integer kflag;
    static real sbodc, depth, scolc, storz, time2m, bodcot, depthl[2], colcot,
	     depthz;
    static integer kstdum;
    extern /* Subroutine */ int tplugs_(void), tintrp_(real *, real *, 
	    integer *, real *, real *, integer *);
    static real sscout, rktstp, volouz;
    extern /* Subroutine */ int tsrout_(void);

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___5 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___10 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___19 = { 0, 6, 0, fmt_605, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_606, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_666, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_606, 0 };
    static cilist io___31 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_607, 0 };
    static cilist io___33 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_692, 0 };
    static cilist io___35 = { 0, 6, 0, fmt_693, 0 };
    static cilist io___36 = { 0, 6, 0, fmt_694, 0 };


/*                                                                       TSTO 27X */
/*                                                                       TSTO 31 */
    if (_BLNK__1.ktstep > 1 || _BLNK__1.kstor > 1) {
	goto L1300;
    }
/*                                                                       TSTO 33 */
    i__1 = _BLNK__1.nstor;
    for (kstdum = 1; kstdum <= i__1; ++kstdum) {
	if (_BLNK__1.iprint[kstdum - 1] > 0) {
	    goto L1100;
	}
/* L1050: */
    }
    goto L1200;
/*                                                                       TSTO 38 */
L1100:
    s_wsfe(&io___4);
    do_fio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___5);
    e_wsfe();
/*                                                                       TSTO 49 */
L1200:
    i__1 = _BLNK__1.nstor;
    for (kstdum = 1; kstdum <= i__1; ++kstdum) {
	_BLNK__1.stormx[kstdum - 1] = 0.f;
	_BLNK__1.lprev[kstdum - 1] = 1;
	_BLNK__1.sbod[kstdum - 1] = 0.f;
	_BLNK__1.sss[kstdum - 1] = 0.f;
	_BLNK__1.scol[kstdum - 1] = 0.f;
	_BLNK__1.stor = _BLNK__1.storo[kstdum - 1];
	for (i__ = 1; i__ <= 11; ++i__) {
	    _BLNK__1.dumstr[i__ - 1] = _BLNK__1.bstor[kstdum + (i__ << 1) - 3]
		    ;
/* L1230: */
	    _BLNK__1.dumdep[i__ - 1] = _BLNK__1.bdepth[kstdum + (i__ << 1) - 
		    3];
	}
/*                                                                       TSTO 59 */
	tintrp_(_BLNK__1.dumstr, _BLNK__1.dumdep, &c__11, &_BLNK__1.stor, &
		depth, &kflag);
/*                                                                       TSTO 61 */
	if (kflag == -10) {
	    goto L901;
	}
	if (kflag == 10) {
	    goto L8000;
	}
/*                                                                       TSTO 64 */
	depthl[kstdum - 1] = depth;
	if (depth > _BLNK__1.depmax[kstdum - 1]) {
	    goto L8000;
	}
	if (_BLNK__1.iprint[kstdum - 1] < 1) {
	    goto L1250;
	}
	s_wsfe(&io___10);
	do_fio(&c__1, (char *)&kstdum, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.qouto[kstdum - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&_BLNK__1.storo[kstdum - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&depth, (ftnlen)sizeof(real));
	e_wsfe();
L1250:
	;
    }
    s_wsfe(&io___11);
    e_wsfe();
/* -----------                                                            TSTO 73 */
L1300:
    for (ii = 1; ii <= 11; ++ii) {
	_BLNK__1.dumstr[ii - 1] = _BLNK__1.bstor[_BLNK__1.kstor + (ii << 1) - 
		3];
/* L1350: */
	_BLNK__1.dumdep[ii - 1] = _BLNK__1.bdepth[_BLNK__1.kstor + (ii << 1) 
		- 3];
    }
    rktstp = (real) _BLNK__1.ktstep;
    time2m = _BLNK__1.dt * rktstp / 60.f;
    _BLNK__1.bodout = 0.f;
    _BLNK__1.ssout = 0.f;
    _BLNK__1.colout = 0.f;
/*                                                                       TSTO 81 */
    if (_BLNK__1.istout[_BLNK__1.kstor - 1] == 5 || _BLNK__1.istout[
	    _BLNK__1.kstor - 1] == 6) {
	goto L2000;
    }
    goto L3000;
/* ------------                                                           TSTO 84 */
L2000:
    if (_BLNK__1.ktstep > 1) {
	goto L2100;
    }
    _BLNK__1.qinstl[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.qoustl[_BLNK__1.kstor - 1] = _BLNK__1.qouto[_BLNK__1.kstor - 1];
    _BLNK__1.storl[_BLNK__1.kstor - 1] = _BLNK__1.storo[_BLNK__1.kstor - 1];
    _BLNK__1.cumin[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.cumout[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.stor = _BLNK__1.storo[_BLNK__1.kstor - 1];
    _BLNK__1.lp = 0;
    _BLNK__1.jp = 0;
    _BLNK__1.dton[_BLNK__1.kstor - 1] = 0.f;
/*                                                                       TSTO 95 */
L2100:
    _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = _BLNK__1.dt 
	    * .5f * (_BLNK__1.qinstl[_BLNK__1.kstor - 1] + _BLNK__1.qinst);
    volouz = _BLNK__1.dt * _BLNK__1.qoustl[_BLNK__1.kstor - 1];
    storz = _BLNK__1.storl[_BLNK__1.kstor - 1] + _BLNK__1.volin[
	    _BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] - volouz;
/*                                                                       TSTO 99 */
    tintrp_(_BLNK__1.dumstr, _BLNK__1.dumdep, &c__11, &storz, &depthz, &kflag)
	    ;
/*                                                                       TSTO101 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L8000;
    }
/*                                                                       TSTO104 */
/*   ***             THE FOLLOWING STATEMENTS, ABOVE 2150, ARE TEMPORARY TSTO105 */
/*                                                                       TSTO106 */
    if (_BLNK__1.qinst > _BLNK__1.qpump[_BLNK__1.kstor - 1] && 
	    _BLNK__1.qoustl[_BLNK__1.kstor - 1] == 0.f) {
	goto L2120;
    }
    goto L2150;
L2120:
    fon = (_BLNK__1.qinst - _BLNK__1.qpump[_BLNK__1.kstor - 1]) / (
	    _BLNK__1.qinst - _BLNK__1.qinstl[_BLNK__1.kstor - 1]);
    _BLNK__1.dstart[_BLNK__1.kstor - 1] = depthz * (1.f - fon) + fon * depthl[
	    _BLNK__1.kstor - 1];
    _BLNK__1.dton[_BLNK__1.kstor - 1] += fon;
    s_wsfe(&io___19);
    do_fio(&c__1, (char *)&_BLNK__1.dstart[_BLNK__1.kstor - 1], (ftnlen)
	    sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    e_wsfe();
/*                                                                       TSTO118 */
L2150:
    if (_BLNK__1.qoustl[_BLNK__1.kstor - 1] == 0.f && depthz > 
	    _BLNK__1.dstart[_BLNK__1.kstor - 1]) {
	goto L2200;
    }
    if (_BLNK__1.qoustl[_BLNK__1.kstor - 1] > 0.f && depthz < _BLNK__1.dstop[
	    _BLNK__1.kstor - 1]) {
	goto L2300;
    }
    _BLNK__1.qoust = _BLNK__1.qoustl[_BLNK__1.kstor - 1];
    _BLNK__1.volout[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = volouz;
    _BLNK__1.stor = storz;
    depth = depthz;
    goto L2500;
/*                                                                       TSTO128 */
L2200:
    fon = (depthz - _BLNK__1.dstart[_BLNK__1.kstor - 1]) / (depthz - depthl[
	    _BLNK__1.kstor - 1]);
    _BLNK__1.qoust = _BLNK__1.qpump[_BLNK__1.kstor - 1];
    goto L2400;
/*                                                                       TSTO132 */
L2300:
    fon = (depthl[_BLNK__1.kstor - 1] - _BLNK__1.dstop[_BLNK__1.kstor - 1]) / 
	    (depthl[_BLNK__1.kstor - 1] - depthz);
    _BLNK__1.qoust = 0.f;
/*                                                                       TSTO135 */
L2400:
    if (fon < 0.f) {
	goto L8100;
    }
    _BLNK__1.volout[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = fon * 
	    _BLNK__1.dt * _BLNK__1.qpump[_BLNK__1.kstor - 1];
    _BLNK__1.stor = _BLNK__1.storl[_BLNK__1.kstor - 1] + _BLNK__1.volin[
	    _BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] - _BLNK__1.volout[
	    _BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3];
/*                                                                       TSTO139 */
    tintrp_(_BLNK__1.dumstr, _BLNK__1.dumdep, &c__11, &_BLNK__1.stor, &depth, 
	    &kflag);
/*                                                                       TSTO141 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L8000;
    }
/*                                                                       TSTO144 */
L2500:
    if (depth > _BLNK__1.depmax[_BLNK__1.kstor - 1]) {
	goto L8000;
    }
    _BLNK__1.cumin[_BLNK__1.kstor - 1] += _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    _BLNK__1.cumout[_BLNK__1.kstor - 1] += _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    _BLNK__1.qinstl[_BLNK__1.kstor - 1] = _BLNK__1.qinst;
    _BLNK__1.qoustl[_BLNK__1.kstor - 1] = _BLNK__1.qoust;
    depthl[_BLNK__1.kstor - 1] = depth;
    _BLNK__1.storl[_BLNK__1.kstor - 1] = _BLNK__1.stor;
    if (_BLNK__1.ktstep == _BLNK__1.ndt) {
	_BLNK__1.storf[_BLNK__1.kstor - 1] = _BLNK__1.stor;
    }
    if (_BLNK__1.stor > _BLNK__1.stormx[_BLNK__1.kstor - 1]) {
	_BLNK__1.stormx[_BLNK__1.kstor - 1] = _BLNK__1.stor;
    }
    if (_BLNK__1.qoust > 0.f) {
	_BLNK__1.dton[_BLNK__1.kstor - 1] += 1.f;
    }
    goto L4000;
/* ------------                                                           TSTO156 */
/*                                                                       TSTO157 */
L3000:
    tsrout_();
/*                                                                       TSTO159 */
    if (_BLNK__1.stor > _BLNK__1.stormx[_BLNK__1.kstor - 1]) {
	_BLNK__1.stormx[_BLNK__1.kstor - 1] = _BLNK__1.stor;
    }
/*                                                                       TSTO161 */
    tintrp_(_BLNK__1.dumstr, _BLNK__1.dumdep, &c__11, &_BLNK__1.stor, &depth, 
	    &kflag);
/*                                                                       TSTO163 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L8000;
    }
    if (depth > _BLNK__1.depmax[_BLNK__1.kstor - 1]) {
	goto L8000;
    }
/*                                                                       TSTO167 */
/*                   COMPUTE SEDIMENT AND BOD OUTFLOW                    TSTO168 */
/*                                                                       TSTO169 */
/*                                                                       TSTO170 */
/*                   DETERMINE PLUG FRACTIONS AND DETENTION TIMES        TSTO171 */
/*                                                                       TSTO172 */
/*                   CUMIN  = CUMULATIVE INFLOW (CU.FT.) SINCE T = 0     TSTO173 */
/*                   CUMOUT = CUMULATIVE OUTFLOW (CU.FT.) SINCE T = 0    TSTO174 */
/*                   SSIN   = SS INFLOW (LB) IN THIS TIME-STEP           TSTO175 */
/*                   BODIN  = BOD INFLOW (LB) IN THIS TIME-STEP          TSTO176 */
/*                   SBOD   = BOD (LB) IN RESERVOIR                      TSTO177 */
/*                   SSS    = SS  (LB) IN RESERVOIR                      TSTO178 */
/*                   BODOUT = BOD OUTFLOW (LB)                           TSTO179 */
/*                   SSOUT  = SS  OUTFLOW (LB)                           TSTO180 */
/*                   BODCOT = BOD OUTFLOW CONC. (MG/L)                   TSTO181 */
/*                   SSCOUT = SS  OUTFLOW CONC. (MG/L)                   TSTO182 */
/*                   SBODC  = BOD CONC. (MG/L) AVG. IN RESERVOIR         TSTO183 */
/*                   SSSC   = SS  CONC. (MG/L) AVG. IN RESERVOIR         TSTO184 */
/*                   MG/L   = 16050*(LB/CU.FT.)                          TSTO185 */
/*                                                                       TSTO186 */
/* L3100: */
    if (_BLNK__1.ktstep > 1) {
	goto L3200;
    }
    _BLNK__1.volin[_BLNK__1.kstor - 1] = _BLNK__1.qinst * .5f * _BLNK__1.dt;
    _BLNK__1.volout[_BLNK__1.kstor - 1] = (_BLNK__1.qoust + _BLNK__1.qouto[
	    _BLNK__1.kstor - 1]) * .5f * _BLNK__1.dt;
    _BLNK__1.cumin[_BLNK__1.kstor - 1] = _BLNK__1.volin[_BLNK__1.kstor - 1];
    _BLNK__1.cumout[_BLNK__1.kstor - 1] = _BLNK__1.volout[_BLNK__1.kstor - 1];
    _BLNK__1.sbod[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.sss[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.scol[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.lprev[_BLNK__1.kstor - 1] = 1;
    _BLNK__1.jp = 0;
    _BLNK__1.lp = 0;
    goto L4000;
L3200:
    _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = (
	    _BLNK__1.qinst + _BLNK__1.qinstl[_BLNK__1.kstor - 1]) * .5f * 
	    _BLNK__1.dt;
    _BLNK__1.volout[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = (
	    _BLNK__1.qoust + _BLNK__1.qoustl[_BLNK__1.kstor - 1]) * .5f * 
	    _BLNK__1.dt;
    _BLNK__1.cumin[_BLNK__1.kstor - 1] += _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    _BLNK__1.cumout[_BLNK__1.kstor - 1] += _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
/* ------------                                                           TSTO202 */
L4000:
    if (_BLNK__1.ipol[_BLNK__1.kstor - 1] == 0) {
	goto L4400;
    }
    if (_BLNK__1.volout[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] <= 0.f) {
	goto L4200;
    }
/*                                                                       TSTO205 */
    tplugs_();
/*                                                                       TSTO207 */
    if (_BLNK__1.label == 5000) {
	goto L4200;
    }
/*                                                                       TSTO209 */
/*                   NOW HAVE, FOR EACH PLUG (FOR KP=JP,LP), ..          TSTO210 */
/*                        FRAC(KP),DETENT(KP)                            TSTO211 */
/*                                                                       TSTO212 */
/*                   MODEL ASSUMES..                                     TSTO213 */
/*                        NO SCOUR WITHIN BASIN                          TSTO214 */
/*                                                                       TSTO215 */
/*                   BRANCH FOR TYPE OF BASIN FLOW (IPOL)                TSTO216 */
/*                                                                       TSTO217 */
    k = _BLNK__1.ipol[_BLNK__1.kstor - 1];
    switch (k) {
	case 1:  goto L4100;
	case 2:  goto L4180;
    }
/*                                                                       TSTO220 */
/*                   IPOL=1 ASSUMES 100% EFFICIENT PLUG FLOW             TSTO221 */
/*                                                                       TSTO222 */
L4100:
    i__1 = _BLNK__1.lp;
    for (kp = _BLNK__1.jp; kp <= i__1; ++kp) {
	_BLNK__1.bodout += _BLNK__1.bodin[_BLNK__1.kstor + (kp << 1) - 3] * 
		_BLNK__1.frac[kp - 1];
	_BLNK__1.colout += _BLNK__1.colin[_BLNK__1.kstor + (kp << 1) - 3] * 
		_BLNK__1.frac[kp - 1];
/* L4150: */
	_BLNK__1.ssout += _BLNK__1.ssin[_BLNK__1.kstor + (kp << 1) - 3] * 
		_BLNK__1.frac[kp - 1];
    }
/*                                                                       TSTO226 */
    bodcot = _BLNK__1.bodout * 16050.f / _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    sscout = _BLNK__1.ssout * 16050.f / _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    colcot = _BLNK__1.colout / (_BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3] * 283.2f);
    goto L4300;
/*                                                                       TSTO230 */
/*                   IPOL=2 ASSUMES 100% MIXING                          TSTO231 */
/*                                                                       TSTO232 */
/*                   FOR THIS CASE, DON'T REALLY NEED SUBROUTINE TPLUGS, TSTO233 */
/*                   OR (KTSTEP) ON VOLIN, VOLOUT, SSIN, BODIN           TSTO234 */
/*                                                                       TSTO235 */
L4180:
    bodcot = sbodc;
    sscout = sssc;
    colcot = scolc;
    _BLNK__1.bodout = bodcot * _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3] / 16050.f;
    _BLNK__1.ssout = sscout * _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3] / 16050.f;
    _BLNK__1.colout = colcot * _BLNK__1.volout[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3] * 283.2f;
    goto L4300;
/*                                                                       TSTO241 */
L4200:
    bodcot = 0.f;
    sscout = 0.f;
    colcot = 0.f;
    if (_BLNK__1.lprev[_BLNK__1.kstor - 1] > 1) {
	goto L4300;
    }
    _BLNK__1.lp = 0;
    _BLNK__1.jp = 0;
/*                                                                       TSTO247 */
L4300:
    _BLNK__1.sbod[_BLNK__1.kstor - 1] = _BLNK__1.sbod[_BLNK__1.kstor - 1] - 
	    _BLNK__1.bodout + _BLNK__1.bodin[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    _BLNK__1.sss[_BLNK__1.kstor - 1] = _BLNK__1.sss[_BLNK__1.kstor - 1] - 
	    _BLNK__1.ssout + _BLNK__1.ssin[_BLNK__1.kstor + (_BLNK__1.ktstep 
	    << 1) - 3];
    _BLNK__1.scol[_BLNK__1.kstor - 1] = _BLNK__1.scol[_BLNK__1.kstor - 1] - 
	    _BLNK__1.colout + _BLNK__1.colin[_BLNK__1.kstor + (
	    _BLNK__1.ktstep << 1) - 3];
    if (_BLNK__1.stor == 0.f) {
	goto L4350;
    }
    sbodc = _BLNK__1.sbod[_BLNK__1.kstor - 1] * 16050.f / _BLNK__1.stor;
    sssc = _BLNK__1.sss[_BLNK__1.kstor - 1] * 16050.f / _BLNK__1.stor;
    scolc = _BLNK__1.scol[_BLNK__1.kstor - 1] / (_BLNK__1.stor * 283.2f);
    goto L4400;
L4350:
    sbodc = 0.f;
    sssc = 0.f;
    scolc = 0.f;
/*                                                                       TSTO256 */
L4400:
    if (_BLNK__1.iprint[_BLNK__1.kstor - 1] < 1) {
	goto L5300;
    }
    if (_BLNK__1.ipol[_BLNK__1.kstor - 1] == 0) {
	goto L5100;
    }
/*                                                                       TSTO259 */
/*                   PRINT SOLUTION FOR THIS TIME-STEP                   TSTO260 */
/*                                                                       TSTO261 */
/* L5000: */
    s_wsfe(&io___28);
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.ktstep, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&time2m, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qinst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qoust, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.stor, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&depth, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bodin[_BLNK__1.kstor + (_BLNK__1.ktstep <<
	     1) - 3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssin[_BLNK__1.kstor + (_BLNK__1.ktstep << 
	    1) - 3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.sbod[_BLNK__1.kstor - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&_BLNK__1.sss[_BLNK__1.kstor - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&sbodc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sssc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.bodout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ssout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bodcot, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sscout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.jp, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.lp, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___29);
    do_fio(&c__1, (char *)&_BLNK__1.colin[_BLNK__1.kstor + (_BLNK__1.ktstep <<
	     1) - 3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.scol[_BLNK__1.kstor - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&scolc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.colout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&colcot, (ftnlen)sizeof(real));
    e_wsfe();
    goto L5200;
L5100:
    s_wsfe(&io___30);
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.ktstep, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&time2m, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qinst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.qoust, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.stor, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&depth, (ftnlen)sizeof(real));
    e_wsfe();
L5200:
    if (_BLNK__1.kstor == _BLNK__1.nstor) {
	s_wsfe(&io___31);
	e_wsfe();
    }
L5300:
    if (_BLNK__1.kstor < _BLNK__1.nstor) {
	goto L5400;
    }
    if (_BLNK__1.ktstep < _BLNK__1.ndt) {
	goto L5400;
    }
    i__1 = _BLNK__1.nstor;
    for (kstdum = 1; kstdum <= i__1; ++kstdum) {
	if (_BLNK__1.iflood[kstdum - 1] == 1) {
	    goto L5350;
	}
	if (_BLNK__1.iprint[kstdum - 1] < 1) {
	    goto L5350;
	}
	s_wsfe(&io___32);
	do_fio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&kstdum, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.cumin[kstdum - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&_BLNK__1.cumout[kstdum - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
L5350:
	;
    }
L5400:
    goto L9999;
/*                                                                       TSTO284 */
/* ------------------ ERROR MESSAGES -------------------------------------TSTO285 */
L8000:
    s_wsfe(&io___33);
    e_wsfe();
    _BLNK__1.iflood[_BLNK__1.kstor - 1] = 1;
    goto L9999;
/*                                                                       TSTO290 */
L8100:
    s_wsfe(&io___34);
    e_wsfe();
    _BLNK__1.iflood[_BLNK__1.kstor - 1] = 1;
    goto L9999;
/*                                                                       TSTO297 */
L901:
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___35);
    e_wsfe();
    s_stop("901", (ftnlen)3);
/*                                                                       TSTO303 */
L902:
    s_wsfe(&io___36);
    e_wsfe();
    s_stop("902", (ftnlen)3);
/*                                                                       TSTO308 */
L9999:
    return 0;
} /* tstorg_ */

#undef qo2
#undef qo1


