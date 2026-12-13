/* INFIL.f -- translated by f2c (version 20200916).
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
    integer name__[100]	/* was [4][25] */;
    real gno, yes, blank;
} names_;

#define names_1 names_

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
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int infil_(void)
{
    /* Format strings */
    static char fmt_500[] = "(10f8.1)";
    static char fmt_501[] = "(i5,6f8.1)";
    static char fmt_510[] = "(16i5)";
    static char fmt_600[] = "(\0021 NO FLOW ESTIMATES FOR DINFIL OR RINFIL W"
	    "ERE INCLUDED\002//)";
    static char fmt_615[] = "(\0020\002,20x,\002TOTAL AREA INFILTRATION(IN G"
	    "PM) DUE TO:\002//,10x,\002BASE FLOW\002,5x,\002GROUND WATER\002,"
	    "11x,\002MELT    \002,5x,\002  RAIN\002//)";
    static char fmt_620[] = "(10x,f10.4,5x,f10.4,9x,f10.4,9x,f10.4,//)";
    static char fmt_630[] = "(\0020\002,20x,\002APPORTIONED INFILTRATION\002"
	    "//,10x,\002ELEMENT NO.\002,5x,\002QINFIL(CFS)\002,15x,\002OPNFI"
	    "L\002//)";
    static char fmt_640[] = "(\002 \002,10x,i5,12x,f10.3,11x,f8.4)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void);
    double sin(doublereal), sqrt(doublereal);

    /* Local variables */
    static integer i__, k, ii;
    static real op;
    static integer nt, nx, ny, nx1, ny1, ny2, nx2, ndd[12];
    static real qinf, ulen;
    static integer ntot, ndday, mltbe;
    static real aterm, opinf;
    static integer ndyud, mfrez, mlten;
    static real xxarg, rsmax;
    static integer narea1;
    static real dinfil, ginfil, rinfil, sinfil;
    static integer ndxday[380];
    static real opnfil, xmltbe, suminf, xmlten, xndyud;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 5, 0, fmt_500, 0 };
    static cilist io___5 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___9 = { 0, 5, 0, fmt_510, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_600, 0 };
    static cilist io___39 = { 0, 6, 0, fmt_615, 0 };
    static cilist io___40 = { 0, 6, 0, fmt_620, 0 };
    static cilist io___41 = { 0, 6, 0, fmt_630, 0 };
    static cilist io___43 = { 0, 6, 0, fmt_640, 0 };


/*     SUBROUTINE TO ESTIMATE AND ALLOCATE SEWER INFILTRATION            INFI 16 */
    s_rsfe(&io___1);
    do_fio(&c__1, (char *)&dinfil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ginfil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rinfil, (ftnlen)sizeof(real));
    e_rsfe();
    s_rsfe(&io___5);
    do_fio(&c__1, (char *)&ndyud, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&rsmax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ulen, (ftnlen)sizeof(real));
    e_rsfe();
/* L15: */
    s_rsfe(&io___9);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&ndd[i__ - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    sinfil = 0.f;
    if (ginfil <= 0.f) {
	goto L10;
    } else {
	goto L50;
    }
L10:
    suminf = dinfil + rinfil;
    if (suminf == 0.f) {
	s_wsfe(&io___14);
	e_wsfe();
    }
    if (rsmax <= 0.f) {
	goto L200;
    }
    mfrez = 0;
    mltbe = 0;
    mlten = 0;
/*     PLACE MONTHLY VALUES AT MIDDLE OF MONTH                           INFI 29 */
    ii = 0;
    for (i__ = 1; i__ <= 12; ++i__) {
	ndday = ii + 15;
	ndxday[ndday - 1] = ndd[i__ - 1];
	ii += 30;
/* L100: */
    }
/*     INTERPOLATE FOR FIRST AND LAST 15 DAYS OF 'YEAR'                  INFI 36 */
    nx = 345;
    ny1 = ndxday[344];
    ny2 = ndxday[14];
    nx1 = 345;
    nx2 = 375;
    for (i__ = 1; i__ <= 30; ++i__) {
	++nx;
	ny = (ny2 - ny1) * (nx - nx1) / 30 + ny1;
	ndxday[nx - 1] = ny;
/* L110: */
    }
/*     CONVERT LAST 15 DAYS TO FIRST 15                                  INFI 47 */
    nx = 360;
    for (i__ = 1; i__ <= 15; ++i__) {
	++nx;
	ndxday[i__ - 1] = ndxday[nx - 1];
/* L120: */
    }
/*     INTERPOLATE FROM NDDAY=16 THRU NDDAY=344                          INFI 53 */
    k = 1;
    nx = 16;
    nx1 = 15;
    nx2 = 45;
L130:
    ny1 = ndxday[nx1 - 1];
    ny2 = ndxday[nx2 - 1];
    ny = (ny2 - ny1) * (nx - nx1) / 30 + ny1;
    ndxday[nx - 1] = ny;
    ++k;
    ++nx;
    if (k <= 30) {
	goto L130;
    }
    nx1 += 30;
    nx2 += 30;
    k = 1;
    if (nx2 <= 345) {
	goto L130;
    }
/*     DETERMINE BEGINNING OF FREEZING PERIOD(MFREZ)                     INFI 69 */
    for (i__ = 1; i__ <= 360; ++i__) {
	if (ndxday[i__ - 1] > 750) {
	    goto L160;
	}
/* L150: */
    }
L160:
    mfrez = i__;
/*     IF STORM DAY IS PRIOR TO FREEZING, SET SINFIL=0.0                 INFI 74 */
    if (ndyud <= mfrez) {
	goto L200;
    }
/*     STORM OCCURED AFTER FREEZING BEGAN                                INFI 76 */
    ntot = 0;
    for (i__ = mfrez; i__ <= 360; ++i__) {
	if (ndxday[i__ - 1] <= 750) {
	    goto L175;
	}
/* L170: */
	ntot += ndxday[i__ - 1] - 750;
    }
L175:
    narea1 = ntot;
    mltbe = i__;
    ntot = 0;
    if (ndyud < mltbe) {
	goto L200;
    }
    for (i__ = mltbe; i__ <= 360; ++i__) {
	ntot += 750 - ndxday[i__ - 1];
	if (ntot >= narea1) {
	    goto L185;
	}
/* L180: */
    }
/*     IF EQUAL AREA NOT REACHED SET MLTEN=360                           INFI 89 */
L185:
    mlten = i__;
    if (ndyud >= mlten) {
	goto L200;
    }
/*     CALCULATE SINFIL                                                  INFI 92 */
    xmltbe = (real) mltbe;
    xndyud = (real) ndyud;
    xmlten = (real) mlten;
    xxarg = (xndyud - xmltbe) / (xmlten - xmltbe) * 3.1416f;
    sinfil = rsmax * sin(xxarg);
    goto L40;
L200:
    sinfil = 0.f;
L40:
    qinf = rinfil + sinfil + dinfil;
    goto L60;
L50:
    qinf = ginfil;
L60:
    opinf = 0.f;
    if (ulen <= 0.f) {
	ulen = 6.f;
    }
    aterm = sqrt(12.5664f) / ulen;
    opnfil = 0.f;
    i__1 = _BLNK__1.ne;
    for (k = 1; k <= i__1; ++k) {
	_BLNK__1.m = _BLNK__1.jr[k - 1];
	nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	if (tables_1.klass[nt - 1] > 2) {
	    goto L70;
	}
	opinf = aterm * sqrt(_BLNK__1.afull[_BLNK__1.m - 1]) * _BLNK__1.dist[
		_BLNK__1.m - 1] + opinf;
L70:
	;
    }
    s_wsfe(&io___39);
    e_wsfe();
    s_wsfe(&io___40);
    do_fio(&c__1, (char *)&dinfil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ginfil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sinfil, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rinfil, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___41);
    e_wsfe();
    i__1 = _BLNK__1.ne;
    for (k = 1; k <= i__1; ++k) {
	_BLNK__1.m = _BLNK__1.jr[k - 1];
	nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	if (tables_1.klass[nt - 1] > 2) {
	    goto L80;
	}
	opnfil = aterm * sqrt(_BLNK__1.afull[_BLNK__1.m - 1]) * _BLNK__1.dist[
		_BLNK__1.m - 1];
	op = opnfil / opinf;
	_BLNK__1.qinfil[_BLNK__1.m - 1] = qinf * op / 448.8f;
	s_wsfe(&io___43);
	do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&_BLNK__1.qinfil[_BLNK__1.m - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&op, (ftnlen)sizeof(real));
	e_wsfe();
L80:
	;
    }
/* L660: */
    return 0;
} /* infil_ */

