/* QUAL.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int qual_(real *dumy2, real *dumy3, real *dumy4, real *dumy5)
{
    /* System generated locals */
    integer i__1;

    /* Local variables */
    static real s, d1, d2, p3;
    static integer kk, ip;
#define qi ((real *)&_BLNK__1 + 960)
#define qo ((real *)&_BLNK__1 + 1120)
    static integer nt;
    static real qq;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real spg;
    static integer ntu;
    static real pct1, pct2, vol1, vol2;
    extern doublereal radh_(real *);
    static real kval, rhyd;
#define pump ((real *)&_BLNK__1 + 4160)
#define well1 ((real *)&_BLNK__1 + 4000)
#define well2 ((real *)&_BLNK__1 + 4480)
    static real areaf;
    static integer nneed;
    static real critd, total1, total2;
#define surge1 ((real *)&_BLNK__1 + 6413)
#define surge2 ((real *)&_BLNK__1 + 8013)
    static real total3, total4, ulimit;

/*     ROUTING SUBPROGRAM FOR POLLUTANTS MOVING THROUGH SEWER ELEMENTS   QUAL  2 */
/*     COMPLETE MIXING ASSUMED IN ALL ELEMENTS SURFACE AND SUB-          QUAL  3 */
/*     SURFACE INPUTS(PIPEFLOW,GROUNDWATER,SEWAGE, AND CATCHBASIN OUTFLOWQUAL  4 */
/*      MIXING VOLUME IS THE DIFFERENTIATING FACTOR THAT AFFECTS QUALITY QUAL  5 */
/*     CHANGE FROM ONE ELEMENT TO THE NEXT                               QUAL  6 */
    p3 = 2.f / _BLNK__1.dt;
    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
    switch (nt) {
	case 1:  goto L110;
	case 2:  goto L110;
	case 3:  goto L110;
	case 4:  goto L110;
	case 5:  goto L110;
	case 6:  goto L110;
	case 7:  goto L110;
	case 8:  goto L110;
	case 9:  goto L110;
	case 10:  goto L110;
	case 11:  goto L110;
	case 12:  goto L110;
	case 13:  goto L110;
	case 14:  goto L110;
	case 15:  goto L110;
	case 16:  goto L120;
	case 17:  goto L130;
	case 18:  goto L120;
	case 19:  goto L120;
	case 20:  goto L120;
	case 21:  goto L120;
	case 22:  goto L120;
	case 23:  goto L150;
    }
/*     PIPE***MIXING VOLUME FOUND BY AVERAGING UPSTREAM AND DOWNSTREAM   QUAL 43 */
/*     FLOW AREAS AND BY MULTIPLYING BY LENGTH OF PIPE                   QUAL 44 */
L110:
    vol1 = _BLNK__1.dist[_BLNK__1.m - 1] * (_BLNK__1.a[_BLNK__1.m - 1] + 
	    _BLNK__1.a[_BLNK__1.m + 159]) / 2.f * _BLNK__1.barrel[_BLNK__1.m 
	    - 1];
    vol2 = _BLNK__1.dist[_BLNK__1.m - 1] * (_BLNK__1.a[_BLNK__1.m + 319] + 
	    _BLNK__1.a[_BLNK__1.m + 479]) / 2.f * _BLNK__1.barrel[_BLNK__1.m 
	    - 1];
    areaf = (_BLNK__1.a[_BLNK__1.m + 319] + _BLNK__1.a[_BLNK__1.m + 479]) / 
	    2.f;
    rhyd = radh_(&areaf);
    goto L160;
/*     MANHOLE***MIXING VOLUME IS VOLUME CURRENTLY STORED AS SURCHARGING QUAL 50 */
L120:
    vol1 = surge1[_BLNK__1.m - 1];
    vol2 = surge2[_BLNK__1.m - 1];
    surge1[_BLNK__1.m - 1] = surge2[_BLNK__1.m - 1];
    goto L160;
/*     LIFT STATION***MIXING VOLUME IS VOLUME CURRENTLY IN WET WELL      QUAL 55 */
L130:
    vol1 = well1[_BLNK__1.m - 1];
    vol2 = well2[_BLNK__1.m - 1];
    well1[_BLNK__1.m - 1] = well2[_BLNK__1.m - 1];
    goto L160;
/*     ME FLOW CONTROL STRUCTURES***MIXING VOLUMES INITIALLY ZERO        QUAL 60 */
L150:
    vol1 = 0.f;
    vol2 = 0.f;
/*     QUALITY CONCENTRATIONS(LBS PER CU. FT.)***CPOLL(M,1,2)            QUAL 63 */
/*     POUNDS POLLUTANT IN SEWAGE                                        QUAL 64 */
L160:
    i__1 = _BLNK__1.npoll;
    for (ip = 1; ip <= i__1; ++ip) {
	total1 = 0.f;
	for (_BLNK__1.jp = 1; _BLNK__1.jp <= 3; ++_BLNK__1.jp) {
	    nneed = _BLNK__1.inue[_BLNK__1.m + _BLNK__1.jp * 160 - 161];
	    ntu = _BLNK__1.ntype[nneed - 1];
	    if (ntu <= 17 || ntu >= 23) {
		goto L168;
	    }
	    kk = _BLNK__1.geom3[nneed - 1];
	    qq = qo2[nneed - 1];
	    if (_BLNK__1.noe[_BLNK__1.m - 1] == kk) {
		qq = qo1[nneed - 1];
	    }
	    goto L170;
L168:
	    qq = _BLNK__1.q[nneed + 479];
L170:
	    total1 += _BLNK__1.cpoll[nneed + (((ip << 1) + 2 << 1) + 2) * 160 
		    - 1121] * qq;
	}
	nneed = _BLNK__1.ir[_BLNK__1.m - 1];
	total3 = _BLNK__1.pluto[nneed + ip * 160 - 161];
	switch (ip) {
	    case 1:  goto L210;
	    case 2:  goto L220;
	    case 3:  goto L240;
	    case 4:  goto L230;
	}
/*     PARAMETERS FOR B O D                                              QUAL 80 */
L210:
	total2 = *dumy2;
/*     THE NUMBER 0.2314815E-5 = 0.2/(24.0*60.0*60.0)                    QUAL 82 */
	d1 = 2.314815e-6f;
	d2 = 0.f;
	s = 0.f;
	goto L250;
/*     PARAMETERS FOR S S                                                QUAL 87 */
L220:
	total2 = *dumy3;
	d1 = 0.f;
	d2 = 0.f;
	s = 0.f;
	if (qi[_BLNK__1.m - 1] <= 0.f) {
	    goto L250;
	}
	if (tables_1.klass[nt - 1] > 2) {
	    goto L245;
	}
	spg = 2.7f;
	kval = .056f;
/*     DETERMINE CRITICAL DIAMETER OF SOLIDS FOR MOTION.                 QUAL 96 */
	critd = rhyd * _BLNK__1.slope[_BLNK__1.m - 1] / (kval * (spg - 1.f));
	critd *= 304.8f;
	if (critd <= .59f) {
	    pct1 = critd * -1.2471f + 1.f;
	}
	if (critd > .59f && critd <= 2.f) {
	    pct1 = critd * -.1501f + .3527f;
	}
	if (critd > 2.f && critd <= 10.f) {
	    pct1 = critd * -.00656f + .0656f;
	}
	if (critd > 10.f) {
	    pct1 = 0.f;
	}
	if (critd <= 0.f) {
	    pct1 = 1.f;
	}
	pct2 = pct1;
	_BLNK__1.scour[_BLNK__1.m - 1] += pct2 * (total1 + total2 + total3) * 
		_BLNK__1.dt;
	total4 = (1.f - pct2) * (total1 + total2 + total3) + (1.f - pct1) * 
		_BLNK__1.scour[_BLNK__1.m - 1] / _BLNK__1.dt;
	_BLNK__1.cpoll[_BLNK__1.m + 959] = total4 / qi[_BLNK__1.m - 1];
	_BLNK__1.scour[_BLNK__1.m - 1] = pct1 * _BLNK__1.scour[_BLNK__1.m - 1]
		;
/*     THE NUMBER 84.28 = 2.7*62.4/2.0                                   QUAL109 */
	ulimit = _BLNK__1.afull[_BLNK__1.m - 1] * 84.28f * _BLNK__1.dist[
		_BLNK__1.m - 1] * _BLNK__1.barrel[_BLNK__1.m - 1];
	if (_BLNK__1.scour[_BLNK__1.m - 1] > ulimit) {
	    goto L300;
	}
	goto L250;
L300:
	_BLNK__1.cpoll[_BLNK__1.m + 959] = (_BLNK__1.scour[_BLNK__1.m - 1] - 
		ulimit) / qi[_BLNK__1.m - 1] / _BLNK__1.dt + _BLNK__1.cpoll[
		_BLNK__1.m + 959];
	_BLNK__1.scour[_BLNK__1.m - 1] = ulimit;
	goto L250;
/*     PARAMETERS FOR D O                                                QUAL116 */
L230:
	total2 = *dumy4;
/*     THE NUMBER 0.2314815E-5 = 0.2/(24.0*60.0*60.0)                    QUAL118 */
/*     THE NUMBER 0.3472222E-5 = 0.3/(24.0*60.0*60.0)                    QUAL119 */
/*     THE NUMBER 0.4356716E-3 = 7.0*8.34/134000.0                       QUAL120 */
	d1 = 2.314815e-6f;
	d2 = 3.472222e-6f;
	s = 4.356716e-4f;
	goto L250;
/*     PARAMETERS FOR NONSETTLABLE, CONSERVATIVE POLLUTANT, (COLIFORM)   QUAL125 */
L240:
	total2 = *dumy5;
	d1 = 0.f;
	d2 = 0.f;
	s = 0.f;
	goto L250;
L245:
	if (_BLNK__1.q[_BLNK__1.m + 319] <= 1e-4f) {
	    goto L171;
	}
	_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 1) * 160 - 1121] =
		 (total1 + total2 + total3) / _BLNK__1.q[_BLNK__1.m + 319];
L250:
/*     CONCENTRATION OF INFLOW TO ELEMENT                                QUAL134 */
	if (_BLNK__1.q[_BLNK__1.m + 319] <= 1e-4f) {
	    goto L171;
	}
	if (ip != 2) {
	    _BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 1) * 160 - 
		    1121] = (total1 + total2 + total3) / _BLNK__1.q[
		    _BLNK__1.m + 319];
	}
/*     CONCENTRATION OF OUTFLOW FROM ELEMENT                             QUAL137 */
L171:
	if (_BLNK__1.q[_BLNK__1.m + 479] <= 1e-4f) {
	    goto L172;
	}
	_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 2) * 160 - 1121] =
		 (_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 1 << 1) + 2) * 
		160 - 1121] * (vol1 * (p3 - d1 - d2) - _BLNK__1.q[_BLNK__1.m 
		+ 159]) + _BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 1 << 1) + 
		1) * 160 - 1121] * _BLNK__1.q[_BLNK__1.m - 1] + 
		_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 1) * 160 
		- 1121] * _BLNK__1.q[_BLNK__1.m + 319] + d2 * s * (vol1 + 
		vol2)) / (vol2 * (p3 + d1 + d2) + _BLNK__1.q[_BLNK__1.m + 479]
		);
	if (_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 2) * 160 - 
		1121] <= 0.f) {
	    _BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 2) * 160 - 
		    1121] = 0.f;
	}
L172:
	;
    }
    return 0;
} /* qual_ */

#undef surge2
#undef surge1
#undef well2
#undef well1
#undef pump
#undef qo2
#undef qo1
#undef qo
#undef qi


