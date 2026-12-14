/* FINDA.f -- translated by f2c (version 20200916).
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

static real c_b7 = 0.f;
static integer c__1 = 1;

/* Subroutine */ int finda_(real *ps, real *aa)
{
    /* Format strings */
    static char fmt_910[] = "(/\002 **WARNING: NEWTON UNABLE TO FIND AREA GI"
	    "VEN FLOW. TIME=\002f7.1,\002, TIME STEP=\002i3,\002, EXT. ELE. N"
	    "UM.=\002i4,\002, USE OLD UPSTREAM AREA=\002f6.2)";

    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__;
    static real c2;
    static integer nt, mmm, kflag;
    static real alpha, dalpha;
    extern /* Subroutine */ int newton_(real *, real *, real *, real *, 
	    integer *);

    /* Fortran I/O blocks */
    static cilist io___8 = { 0, 6, 0, fmt_910, 0 };


/*     CALCULATES THE FLOW AREA IN CONDUITS GIVEN THE FLOW RATE.         FIND  2 */
    *aa = 0.f;
    if (*ps == 0.f) {
	return 0;
    }
    nt = _BLNK__1.ntype[_BLNK__1.m - 1];
    if (tables_1.klass[nt - 1] == 1) {
	goto L150;
    }
/*     CONDUITS WITH TABULAR Q-A RELATIONSHIP.                           FIND 32 */
    mmm = tables_1.mm[nt - 1];
    dalpha = tables_1.anorm[nt + 14] - tables_1.anorm[nt - 1];
    i__1 = mmm;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if ((r__1 = *ps - tables_1.qnorm[nt + (i__ + 1) * 15 - 16]) < 0.f) {
	    goto L107;
	} else if (r__1 == 0) {
	    goto L108;
	} else {
	    goto L110;
	}
L107:
	alpha = tables_1.anorm[nt + i__ * 15 - 16] + (*ps - tables_1.qnorm[nt 
		+ i__ * 15 - 16]) / (tables_1.qnorm[nt + (i__ + 1) * 15 - 16] 
		- tables_1.qnorm[nt + i__ * 15 - 16]) * dalpha;
	goto L111;
L108:
	alpha = tables_1.anorm[nt + (i__ + 1) * 15 - 16];
	goto L111;
L110:
	;
    }
L111:
    *aa = alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    return 0;
/*     CONDUITS WITH FUNCTIONAL Q-A RELATIONSHIP.                        FIND 45 */
L150:
    c2 = -(*ps);
    alpha = .2f;
    newton_(&alpha, ps, &c_b7, &c2, &kflag);
    if (kflag == 2) {
	goto L155;
    }
    *aa = alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    return 0;
L155:
    s_wsfe(&io___8);
    do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.n, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)sizeof(
	    integer));
    do_fio(&c__1, (char *)&_BLNK__1.a[_BLNK__1.m - 1], (ftnlen)sizeof(real));
    e_wsfe();
    *aa = _BLNK__1.a[_BLNK__1.m - 1];
    return 0;
} /* finda_ */

