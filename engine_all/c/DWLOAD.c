/* DWLOAD.f -- translated by f2c (version 20200916).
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
    real dvdwf[7], dvbod[7], dvss[7], hvdwf[24], hvbod[24], hvss[24], hvcoli[
	    24];
    integer ktnum, kday, khour, kmins;
} drwf_;

#define drwf_1 drwf_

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

/* Subroutine */ int dwload_(real *dwdays)
{
    /* Format strings */
    static char fmt_900[] = "(\0021\002,28x,\002INITIAL BED OF SOLIDS (LBS) "
	    "IN SEWER DUE TO\002/,30x,f5.1,\002 DAYS OF DRY WEATHER PRIOR TO "
	    "STORM \002///)";
    static char fmt_910[] = "(\002 \002,31x,\002ELEMENT\002,20x,\002SOLIDS"
	    " IN\002,/,32x,\002NUMBER\002,23x,\002BOTTOM\002/,62x,\002(LBS"
	    ")\002///)";
    static char fmt_920[] = "(\002 \002,30x,i6,20x,f10.5)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, j, l, ik, kj, kk;
#define qi ((real *)&_BLNK__1 + 960)
#define qo ((real *)&_BLNK__1 + 1120)
    static real qq;
    static integer nt;
    static real ps;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real spg;
    static integer ntu;
    static real pct1, pct2, sum1, sum2, sum3;
    extern doublereal radh_(real *);
    static real kval, rhyd, areaf;
    extern /* Subroutine */ int finda_(real *, real *);
    static real critd, ulimit;

    /* Fortran I/O blocks */
    static cilist io___26 = { 0, 6, 0, fmt_900, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_910, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_920, 0 };


/*     THIS SUBROUTINE SETS UP INITIAL CONDITIONS OF SEDIMENTATION       DWLO  2 */
/*     BASED UPON  'DWDAYS' OF DRY WEATHER FLOW PRIOR TO THE STORM       DWLO  3 */
    i__1 = _BLNK__1.ne;
    for (ik = 1; ik <= i__1; ++ik) {
/* L10: */
	_BLNK__1.scour[ik - 1] = 0.f;
    }
/*     BEGIN DO LOOP ON HOUR OF DAY                                      DWLO 37 */
    for (kj = 1; kj <= 24; ++kj) {
/*     MODEL DWF FOR AN HOUR                                             DWLO 39 */
/*     START WITH EMPTY SEWER EACH HOUR(EXCEPT FOR ANY DEPOSITION FROM   DWLO 40 */
/*     PREVIOUS HOUR                                                     DWLO 41 */
	i__1 = _BLNK__1.ne;
	for (ik = 1; ik <= i__1; ++ik) {
	    _BLNK__1.q[ik - 1] = 0.f;
	    _BLNK__1.q[ik + 159] = 0.f;
	    _BLNK__1.cpoll[ik + 799] = 0.f;
	    _BLNK__1.cpoll[ik + 639] = 0.f;
/* L5: */
	}
	i__1 = _BLNK__1.ne;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    _BLNK__1.m = _BLNK__1.jr[i__ - 1];
	    sum1 = 0.f;
	    sum2 = 0.f;
/*     ADD UP UPSTREAM FLOWS AND CONVERT LOADS TO LBS/SEC                DWLO 52 */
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
/* L20: */
		sum2 += _BLNK__1.cpoll[l + 799] * qq;
	    }
/*     ADD DWF AND INFILTRATION FOR THIS HOUR                            DWLO 64 */
	    sum1 = sum1 + _BLNK__1.qdwf[_BLNK__1.m - 1] * drwf_1.hvdwf[kj - 1]
		     + _BLNK__1.qinfil[_BLNK__1.m - 1];
	    sum2 += _BLNK__1.wdwf[_BLNK__1.m + 159] * drwf_1.hvss[kj - 1] * 
		    drwf_1.hvdwf[kj - 1];
	    _BLNK__1.q[_BLNK__1.m - 1] = sum1 / _BLNK__1.barrel[_BLNK__1.m - 
		    1];
	    _BLNK__1.q[_BLNK__1.m + 159] = _BLNK__1.q[_BLNK__1.m - 1];
/*     CALCULATE LOADS IN LBS/CF                                         DWLO 69 */
	    if (sum1 <= 0.f) {
		goto L100;
	    }
	    _BLNK__1.cpoll[_BLNK__1.m + 639] = sum2 / sum1;
	    _BLNK__1.cpoll[_BLNK__1.m + 799] = sum2 / sum1;
	    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	    if (nt == 22) {
		goto L28;
	    }
	    if (nt < 18 || nt > 22) {
		goto L30;
	    }
/*     IN A FLOW DIVIDER TYPE ELEMENT, ASSUME ALL DWF IS NOT DIVERTED.   DWLO 76 */
	    qo1[_BLNK__1.m - 1] = sum1;
	    qo2[_BLNK__1.m - 1] = 0.f;
	    goto L30;
L28:
	    qo1[_BLNK__1.m - 1] = 0.f;
	    qo2[_BLNK__1.m - 1] = sum1;
/*     IF A NON-CONDUIT DO NOT CALCULATE ANY DEPOSITION                  DWLO 82 */
L30:
	    if (tables_1.klass[nt - 1] == 3) {
		goto L100;
	    }
/*     ASSUME UNIFORM AREA OF FLOW THROUGHOUT ELEMENT                    DWLO 84 */
	    ps = _BLNK__1.q[_BLNK__1.m - 1] / _BLNK__1.qfull[_BLNK__1.m - 1];
	    finda_(&ps, &_BLNK__1.a[_BLNK__1.m - 1]);
/*     FIND HYDRAULIC RADIUS GIVEN THE FLOW AREA.                        DWLO 87 */
	    areaf = _BLNK__1.a[_BLNK__1.m - 1];
	    rhyd = radh_(&areaf);
/*     DETERMINE AMOUNT OF DEPOSITION AND SCOUR                          DWLO 90 */
	    spg = 2.7f;
	    kval = .056f;
/*     FIND THE CRITICAL DIAMETER FOR MOTION OF SOLIDS.                  DWLO 93 */
	    critd = rhyd * _BLNK__1.slope[_BLNK__1.m - 1] / (kval * (spg - 
		    1.f));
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
	    _BLNK__1.scour[_BLNK__1.m - 1] += pct2 * sum2 * 3600.f;
	    sum3 = (1.f - pct2) * sum2 + (1.f - pct1) * _BLNK__1.scour[
		    _BLNK__1.m - 1] / 3600.f;
	    _BLNK__1.cpoll[_BLNK__1.m + 639] = sum3 / sum1;
	    _BLNK__1.cpoll[_BLNK__1.m + 799] = _BLNK__1.cpoll[_BLNK__1.m + 
		    639];
	    _BLNK__1.scour[_BLNK__1.m - 1] = pct1 * _BLNK__1.scour[_BLNK__1.m 
		    - 1];
L100:
	    ;
	}
/* L200: */
    }
/*     ASSUME SAME BED LOAD ACCUMULATION FOR EACH DWDAY                  DWLO109 */
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.m = _BLNK__1.jr[i__ - 1];
	_BLNK__1.scour[_BLNK__1.m - 1] = *dwdays * _BLNK__1.scour[_BLNK__1.m 
		- 1];
/*     SET UPPER LIMIT OF BED LOAD AS HALF OF PIPE VOLUME                DWLO113 */
/*     THE NUMBER 84.28=2.7*62.4/2.0                                     DWLO114 */
	ulimit = _BLNK__1.afull[_BLNK__1.m - 1] * 84.28f * _BLNK__1.dist[
		_BLNK__1.m - 1] * _BLNK__1.barrel[_BLNK__1.m - 1];
	if (_BLNK__1.scour[_BLNK__1.m - 1] > ulimit) {
	    _BLNK__1.scour[_BLNK__1.m - 1] = ulimit;
	}
/* L210: */
    }
/*     PRINT OUT INITIAL DWLOAD CONDITIONS                               DWLO118 */
    s_wsfe(&io___26);
    do_fio(&c__1, (char *)&(*dwdays), (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___27);
    e_wsfe();
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.m = _BLNK__1.jr[i__ - 1];
	nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	if (tables_1.klass[nt - 1] > 2) {
	    goto L220;
	}
	s_wsfe(&io___28);
	do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&_BLNK__1.scour[_BLNK__1.m - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
L220:
	;
    }
    return 0;
} /* dwload_ */

#undef qo2
#undef qo1
#undef qo
#undef qi


