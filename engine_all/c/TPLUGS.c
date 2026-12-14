/* TPLUGS.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int tplugs_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0020 A PART-PLUG = 0.  EXECUTION TERMINATED"
	    ".\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer l, nf, ml;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real ril, sum, sum1, back, vikk, vokk, rijp, rilp, stot, sout, 
	    front;

    /* Fortran I/O blocks */
    static cilist io___8 = { 0, 6, 0, fmt_601, 0 };


/*                                                                       TPLU 27X */
/*                                                                       TPLU 30 */
/*                   GIVEN KTSTEP, VOLIN, VOLOUT & STORE ARRAYS, KTSTEP &TPLU 31 */
/*                   FINDS LP AND JP (NUMBERS OF FIRST AND LAST PART-PLUGTPLU 32 */
/*                   COMPUTES DETENT AND FRAC ARRAYS (KP=JP,LP)          TPLU 33 */
/*                   (SUBPROGRAM BY G.T.)                                TPLU 34 */
/*                                                                       TPLU 35 */
    _BLNK__1.label = 0;
    _BLNK__1.lp = _BLNK__1.ktstep;
    _BLNK__1.jp = _BLNK__1.lprev[_BLNK__1.kstor - 1];
    vikk = _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3];
    vokk = _BLNK__1.volout[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3];
    sum1 = 0.f;
    sum = 0.f;
L1000:
    sum += _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.lp << 1) - 3];
    sum1 = sum + vokk - vikk;
    back = sum1 - _BLNK__1.stor;
    if (back > vokk) {
	goto L1100;
    }
    goto L1200;
L1100:
    back = vokk;
L1200:
    if (back < 0.f) {
	goto L1300;
    } else if (back == 0) {
	goto L1400;
    } else {
	goto L2000;
    }
L1300:
    --_BLNK__1.lp;
    if (_BLNK__1.lp - 1 >= 0) {
	goto L1000;
    } else {
	goto L5000;
    }
/*                                                                       TPLU 50 */
L1400:
    s_wsfe(&io___8);
    e_wsfe();
    s_stop("1400", (ftnlen)4);
/*                                                                       TPLU 54 */
L2000:
    if (vikk <= 0.f) {
	goto L4000;
    }
    if (_BLNK__1.lp == _BLNK__1.ktstep) {
	goto L3000;
    }
/*                                                                       TPLU 57 */
/*                   GENERAL CASE                                        TPLU 58 */
/*                        A NUMBER OF PLUGS AND PART-PLUGS LEAVE         TPLU 59 */
/*                                                                       TPLU 60 */
    if (_BLNK__1.lp == 1) {
	goto L2500;
    }
    if (_BLNK__1.jp > 1) {
	goto L2800;
    }
    nf = _BLNK__1.jp + 1;
    if (nf == _BLNK__1.lp) {
	goto L2600;
    }
    sout = 0.f;
    ml = _BLNK__1.lp - 1;
    nf = _BLNK__1.jp + 1;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
/* L2050: */
	sout += _BLNK__1.volin[_BLNK__1.kstor + (l << 1) - 3];
    }
    sout += back;
    stot = sout + _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.jp << 1) - 3];
    if (stot >= vokk) {
	goto L2400;
    }
    _BLNK__1.frac[_BLNK__1.jp - 1] = 1.f;
L2100:
    rijp = (real) (_BLNK__1.ktstep - _BLNK__1.jp);
    _BLNK__1.detent[_BLNK__1.jp - 1] = rijp * _BLNK__1.dt;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
	_BLNK__1.frac[l - 1] = 1.f;
	ril = (real) (_BLNK__1.ktstep - l);
/* L2200: */
	_BLNK__1.detent[l - 1] = ril * _BLNK__1.dt;
    }
L2300:
    _BLNK__1.frac[_BLNK__1.lp - 1] = back / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.lp << 1) - 3];
    rilp = (real) (_BLNK__1.ktstep - _BLNK__1.lp);
    _BLNK__1.detent[_BLNK__1.lp - 1] = rilp * _BLNK__1.dt;
    _BLNK__1.lprev[_BLNK__1.kstor - 1] = _BLNK__1.lp;
    goto L9999;
/*                                                                       TPLU 85 */
L2400:
    front = vokk - sout;
    _BLNK__1.frac[_BLNK__1.jp - 1] = front / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.jp << 1) - 3];
    goto L2100;
/*                                                                       TPLU 89 */
L2500:
    front = vokk - back;
    goto L2300;
/*                                                                       TPLU 92 */
L2600:
    sout = back + _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.jp << 1) - 3];
    if (sout >= vokk) {
	goto L2700;
    }
    _BLNK__1.frac[_BLNK__1.jp - 1] = 1.f;
    rijp = (real) (_BLNK__1.ktstep - _BLNK__1.jp);
    _BLNK__1.detent[_BLNK__1.jp - 1] = rijp * _BLNK__1.dt;
    goto L2300;
/*                                                                       TPLU 99 */
L2700:
    front = vokk - back;
    _BLNK__1.frac[_BLNK__1.jp - 1] = front / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.jp << 1) - 3];
    rijp = (real) (_BLNK__1.ktstep - _BLNK__1.jp);
    _BLNK__1.detent[_BLNK__1.jp - 1] = rijp * _BLNK__1.dt;
    goto L2300;
/*                                                                       TPLU105 */
L2800:
    if (_BLNK__1.lp == _BLNK__1.jp) {
	goto L4100;
    }
    nf = _BLNK__1.jp + 1;
    if (nf == _BLNK__1.lp) {
	goto L2700;
    }
    sout = 0.f;
    ml = _BLNK__1.lp - 1;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
/* L2850: */
	sout += _BLNK__1.volin[_BLNK__1.kstor + (l << 1) - 3];
    }
    sout += back;
    goto L2400;
/*                                                                       TPLU115 */
/*                   SPECIAL CASE                                        TPLU116 */
/*                        INFLOW PLUG LARGER THAN BASIN VOLUME           TPLU117 */
/*                                                                       TPLU118 */
L3000:
    if (_BLNK__1.lp == 1) {
	goto L3700;
    }
    if (_BLNK__1.jp > 1) {
	goto L3800;
    }
    nf = _BLNK__1.jp + 1;
    if (nf == _BLNK__1.lp) {
	goto L3500;
    }
    sout = 0.f;
    ml = _BLNK__1.lp - 1;
    nf = _BLNK__1.jp + 1;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
/* L3050: */
	sout += _BLNK__1.volin[_BLNK__1.kstor + (l << 1) - 3];
    }
    sout += back;
    stot = sout + _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.jp << 1) - 3];
    if (stot >= vokk) {
	goto L3400;
    }
    _BLNK__1.frac[_BLNK__1.jp - 1] = 1.f;
L3100:
    rijp = (real) (_BLNK__1.ktstep - _BLNK__1.jp);
    _BLNK__1.detent[_BLNK__1.jp - 1] = rijp * _BLNK__1.dt;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
	_BLNK__1.frac[l - 1] = 1.f;
	ril = (real) (_BLNK__1.ktstep - l);
/* L3200: */
	_BLNK__1.detent[l - 1] = ril * _BLNK__1.dt;
    }
L3300:
    _BLNK__1.frac[_BLNK__1.lp - 1] = back / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.lp << 1) - 3];
    _BLNK__1.detent[_BLNK__1.lp - 1] = _BLNK__1.dt * _BLNK__1.stor / vikk;
    _BLNK__1.lprev[_BLNK__1.kstor - 1] = _BLNK__1.lp;
    goto L9999;
/*                                                                       TPLU142 */
L3400:
    front = vokk - sout;
    _BLNK__1.frac[_BLNK__1.jp - 1] = front / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.jp << 1) - 3];
    goto L3100;
/*                                                                       TPLU146 */
L3500:
    sout = back + _BLNK__1.volin[_BLNK__1.kstor + (_BLNK__1.jp << 1) - 3];
    rijp = (real) (_BLNK__1.ktstep - _BLNK__1.jp);
    _BLNK__1.detent[_BLNK__1.jp - 1] = rijp * _BLNK__1.dt;
    if (sout >= vokk) {
	goto L3600;
    }
    _BLNK__1.frac[_BLNK__1.jp - 1] = 1.f;
    goto L3300;
/*                                                                       TPLU153 */
L3600:
    front = vokk - back;
    _BLNK__1.frac[_BLNK__1.jp - 1] = front / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.jp << 1) - 3];
    goto L3300;
/*                                                                       TPLU157 */
L3700:
    front = vokk - back;
    _BLNK__1.frac[_BLNK__1.lp - 1] = back / vikk;
    _BLNK__1.detent[_BLNK__1.lp - 1] = _BLNK__1.dt * _BLNK__1.stor / vikk;
    _BLNK__1.lprev[_BLNK__1.kstor - 1] = _BLNK__1.lp;
    goto L9999;
/*                                                                       TPLU163 */
L3800:
    if (_BLNK__1.lp == _BLNK__1.jp) {
	goto L4100;
    }
    nf = _BLNK__1.jp + 1;
    if (nf == _BLNK__1.lp) {
	goto L3600;
    }
    sout = 0.f;
    ml = _BLNK__1.lp - 1;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
/* L3850: */
	sout += _BLNK__1.volin[_BLNK__1.kstor + (l << 1) - 3];
    }
    sout += back;
    front = vokk - sout;
    _BLNK__1.frac[_BLNK__1.jp - 1] = front / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.jp << 1) - 3];
    goto L3100;
/*                                                                       TPLU175 */
/*                   SPECIAL END CONDITION                               TPLU176 */
/*                        NO INFLOW, OUTFLOW FROM STORAGE                TPLU177 */
/*                                                                       TPLU178 */
L4000:
    if (_BLNK__1.lp == _BLNK__1.jp) {
	goto L4100;
    }
    nf = _BLNK__1.jp + 1;
    if (nf == _BLNK__1.lp) {
	goto L4200;
    }
    sout = 0.f;
    ml = _BLNK__1.lp - 1;
    i__1 = ml;
    for (l = nf; l <= i__1; ++l) {
/* L4050: */
	sout += _BLNK__1.volin[_BLNK__1.kstor + (l << 1) - 3];
    }
    sout = sout + sum - _BLNK__1.stor;
    goto L2400;
/*                                                                       TPLU188 */
L4100:
    _BLNK__1.frac[_BLNK__1.lp - 1] = back / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.lp << 1) - 3];
    rilp = (real) (_BLNK__1.ktstep - _BLNK__1.lp);
    _BLNK__1.detent[_BLNK__1.lp - 1] = rilp * _BLNK__1.dt;
    _BLNK__1.lprev[_BLNK__1.kstor - 1] = _BLNK__1.lp;
    goto L9999;
/*                                                                       TPLU194 */
L4200:
    front = vokk - back;
    _BLNK__1.frac[_BLNK__1.jp - 1] = front / _BLNK__1.volin[_BLNK__1.kstor + (
	    _BLNK__1.jp << 1) - 3];
    rilp = (real) (_BLNK__1.ktstep - _BLNK__1.lp);
    _BLNK__1.detent[_BLNK__1.jp - 1] = rilp * _BLNK__1.dt;
    goto L2300;
/*                                                                       TPLU200 */
L5000:
    _BLNK__1.label = 5000;
    goto L9999;
/*                                                                       TPLU203 */
L9999:
    return 0;
} /* tplugs_ */

#undef qo2
#undef qo1


