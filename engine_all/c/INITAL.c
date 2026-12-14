/* INITAL.f -- translated by f2c (version 20200916).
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
    real dvdwf[7], dvbod[7], dvss[7], hvdwf[24], hvbod[24], hvss[24], hvcoli[
	    24];
    integer ktnum, kday, khour, kmins;
} drwf_;

#define drwf_1 drwf_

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

/* Subroutine */ int inital_(void)
{
    /* Format strings */
    static char fmt_900[] = "(\0021ELEMENT FLOWS, AREAS, AND CONCENTRATIONS "
	    "ARE INITIALIZED TO DRY WEATHER FLOW AND INFILTRATION VALUES.\002)"
	    ;
    static char fmt_902[] = "(\002 ELE.NO.  TYPE  FLOW    AREA   CONC1   CON"
	    "C2      CONC3      CONC4      CONC5      CONC6\002)";
    static char fmt_901[] = "(i6,i8,2f8.3,2f8.4,3x,1pe8.2,0p3f11.4)";

    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static integer i__, j, k, l, kk;
#define qo ((real *)&_BLNK__1 + 1120)
#define qi ((real *)&_BLNK__1 + 960)
    static real qq;
    static integer nt;
    static real ps;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static integer ntu;
    static real sum1, sum2[6];
    extern /* Subroutine */ int finda_(real *, real *);

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 6, 0, fmt_900, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_902, 0 };
    static cilist io___18 = { 0, 6, 0, fmt_901, 0 };


/*     ROUTINE INITIALIZES FLOWS, AREAS, AND CONCENTRATIONS TO VALUES    INIT  2 */
/*        CORRESPONDING TO DRY WEATHER FLOW PLUS INFILTRATION.           INIT  3 */
/*     WHEN THERE ARE NO INITIAL VALUES OF DWF OR INFIL, VALUES REMAIN 0.INIT  4 */
    s_wsfe(&io___5);
    e_wsfe();
    s_wsfe(&io___6);
    e_wsfe();
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.m = _BLNK__1.jr[i__ - 1];
/*     SUM UPSTREAM FLOWS AND POLLUTANT INFLOWS.                         INIT 39 */
	sum1 = 0.f;
	i__2 = _BLNK__1.npoll;
	for (k = 1; k <= i__2; ++k) {
/* L10: */
	    sum2[k - 1] = 0.f;
	}
	for (j = 1; j <= 3; ++j) {
	    l = _BLNK__1.inue[_BLNK__1.m + j * 160 - 161];
	    ntu = _BLNK__1.ntype[l - 1];
	    if (ntu <= 17 || ntu >= 23) {
		goto L18;
	    }
	    kk = _BLNK__1.geom3[l - 1];
	    qq = qo2[l - 1];
	    if (_BLNK__1.noe[_BLNK__1.m - 1] == kk) {
		qq = qo1[l - 1];
	    }
	    goto L19;
L18:
	    qq = _BLNK__1.q[l + 159] * _BLNK__1.barrel[l - 1];
L19:
	    sum1 += qq;
	    i__2 = _BLNK__1.npoll;
	    for (k = 1; k <= i__2; ++k) {
/* L20: */
		sum2[k - 1] += _BLNK__1.cpoll[l + (((k << 1) + 1 << 1) + 2) * 
			160 - 1121] * qq;
	    }
	}
	sum1 = sum1 + _BLNK__1.qinfil[_BLNK__1.m - 1] + _BLNK__1.qdwf[
		_BLNK__1.m - 1] * drwf_1.dvdwf[drwf_1.kday - 1] * 
		drwf_1.hvdwf[drwf_1.khour - 1];
	_BLNK__1.q[_BLNK__1.m - 1] = sum1 / _BLNK__1.barrel[_BLNK__1.m - 1];
	_BLNK__1.q[_BLNK__1.m + 159] = _BLNK__1.q[_BLNK__1.m - 1];
	if (_BLNK__1.q[_BLNK__1.m - 1] < 0.f) {
	    _BLNK__1.q[_BLNK__1.m - 1] = 0.f;
	}
	if (_BLNK__1.q[_BLNK__1.m + 159] < 0.f) {
	    _BLNK__1.q[_BLNK__1.m + 159] = 0.f;
	}
	if (sum1 == 0.f) {
	    goto L40;
	}
	i__2 = _BLNK__1.npoll;
	for (k = 1; k <= i__2; ++k) {
	    if (k == 1) {
		sum2[k - 1] += _BLNK__1.wdwf[_BLNK__1.m + k * 160 - 161] * 
			drwf_1.dvbod[drwf_1.kday - 1] * drwf_1.hvbod[
			drwf_1.khour - 1] * drwf_1.dvdwf[drwf_1.kday - 1] * 
			drwf_1.hvdwf[drwf_1.khour - 1];
	    }
	    if (k == 2) {
		sum2[k - 1] += _BLNK__1.wdwf[_BLNK__1.m + k * 160 - 161] * 
			drwf_1.dvss[drwf_1.kday - 1] * drwf_1.hvss[
			drwf_1.khour - 1] * drwf_1.dvdwf[drwf_1.kday - 1] * 
			drwf_1.hvdwf[drwf_1.khour - 1];
	    }
	    if (k == 3) {
		sum2[k - 1] += _BLNK__1.wdwf[_BLNK__1.m + k * 160 - 161] * 
			1.f * drwf_1.hvcoli[drwf_1.khour - 1] * drwf_1.dvdwf[
			drwf_1.kday - 1] * drwf_1.hvdwf[drwf_1.khour - 1];
	    }
	    _BLNK__1.cpoll[_BLNK__1.m + (((k << 1) + 1 << 1) + 1) * 160 - 
		    1121] = sum2[k - 1] / sum1;
/* L30: */
	    _BLNK__1.cpoll[_BLNK__1.m + (((k << 1) + 1 << 1) + 2) * 160 - 
		    1121] = _BLNK__1.cpoll[_BLNK__1.m + (((k << 1) + 1 << 1) 
		    + 1) * 160 - 1121];
	}
L40:
	nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	if (nt == 22) {
	    goto L44;
	}
	if (nt < 18 || nt > 22) {
	    goto L45;
	}
/*     ASSUME ALL DWF IS NON-DIVERTED IN A FLOW DIVIDER TYPE ELEMENT.    INIT 73 */
	qo1[_BLNK__1.m - 1] = sum1;
	qo2[_BLNK__1.m - 1] = 0.f;
	goto L45;
L44:
	qo1[_BLNK__1.m - 1] = 0.f;
	qo2[_BLNK__1.m - 1] = sum1;
L45:
	if (tables_1.klass[nt - 1] == 3) {
	    goto L100;
	}
/*     DETERMINE INITIAL FLOW AREA FOR CONDUITS.                         INIT 80 */
	ps = _BLNK__1.q[_BLNK__1.m - 1] / _BLNK__1.qfull[_BLNK__1.m - 1];
	finda_(&ps, &_BLNK__1.a[_BLNK__1.m - 1]);
	_BLNK__1.a[_BLNK__1.m + 159] = _BLNK__1.a[_BLNK__1.m - 1];
L100:
	s_wsfe(&io___18);
	do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&nt, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&sum1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.a[_BLNK__1.m - 1], (ftnlen)sizeof(
		real));
	i__2 = _BLNK__1.npoll;
	for (k = 1; k <= i__2; ++k) {
	    do_fio(&c__1, (char *)&_BLNK__1.cpoll[_BLNK__1.m + (((k << 1) + 1 
		    << 1) + 1) * 160 - 1121], (ftnlen)sizeof(real));
	}
	e_wsfe();
    }
    return 0;
} /* inital_ */

#undef qo2
#undef qo1
#undef qi
#undef qo


