/* ROUTE.f -- translated by f2c (version 20200916).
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

static real c_b14 = 0.f;
static integer c__1 = 1;

/* Subroutine */ int route_(integer *niter)
{
    /* Initialized data */

    static real wt = .55f;
    static real wd = .55f;

    /* Format strings */
    static char fmt_910[] = "(/\002 **WARNING: NEWTON UNABLE TO FIND AREA GI"
	    "VEN FLOW. TIME=\002f7.1,\002, TIME STEP=\002i3,\002, EXT. ELE. N"
	    "UM.=\002i4,\002, USE OLD UPSTREAM AREA=\002f6.2)";
    static char fmt_900[] = "(/\002 ITERATION FOR DOWNSTREAM FLOW HAS NOT CO"
	    "NVERGED.\002/3x\002TIME  ELEMENT  QFULL  AFULL  DXDT  Q(M,1,1) Q"
	    "(M,1,2) Q(M,2,1) A(M,1,1) A(M,1,2) A(M,2,1) ALPHA\002)";
    static char fmt_901[] = "(f8.1,i6,f9.1,f7.2,f7.1,3f9.2,3f9.3,f7.3)";
    static char fmt_902[] = "(\002 REASON FOR NON-CONVERGENCE UNDETERMINED. "
	    "USE Q,A VALUES AT PREVIOUS TIME STEP.\002//)";
    static char fmt_903[] = "(\002 CONTINUITY EQN TRIES TO FORCE Q.GT.QMAX. "
	    "USE QFULL UNLESS UPSTREAM Q.GT.QFULL - THEN USE UPSTREAM VALUE"
	    ".\002)";
    static char fmt_904[] = "(\002 CONTINUITY EQN TRIES TO FORCE Q.LT.ZERO. "
	    "USE ZERO.\002)";
    static char fmt_905[] = "(/\002 ERROR: CONDUITS SHOULD BE CLASS 1 OR 2. "
	    "M=\002i5)";

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, j, k, l;
    static real a1, a2, c2, dh;
    static integer ip;
#define qi ((real *)&_BLNK__1 + 960)
#define qo ((real *)&_BLNK__1 + 1120)
    static integer nt;
    static real dv, ps, qq;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    extern doublereal vel_(real *, real *);
    static integer mmm, ntu, ichk;
    static real delq, qold;
#define pump ((real *)&_BLNK__1 + 4160)
#define well1 ((real *)&_BLNK__1 + 4000)
#define well2 ((real *)&_BLNK__1 + 4480)
    extern /* Subroutine */ int finda_(real *, real *);
    static integer kflag;
    static real alpha;
    static integer nneed;
    extern doublereal depth_(real *);
    static integer isign;
    static real slupe;
    static integer ngoto;
#define surge1 ((real *)&_BLNK__1 + 6413)
#define surge2 ((real *)&_BLNK__1 + 8013)
    static real dalpha, wslope;
    extern /* Subroutine */ int newton_(real *, real *, real *, real *, 
	    integer *), tstorg_(void);

    /* Fortran I/O blocks */
    static cilist io___24 = { 0, 6, 0, fmt_910, 0 };
    static cilist io___25 = { 0, 6, 0, fmt_900, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_901, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_902, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_903, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_904, 0 };
    static cilist io___38 = { 0, 6, 0, fmt_905, 0 };


/*     ROUTING SUBPROGRAM FOR FLOW THROUGH SEWER ELEMENTS.               ROUT  2 */
/*     IN PROGRAM, ALPHA REPRESENTS NORMALIZED AREA, A/AFULL.            ROUT  3 */
/*     IN PROGRAM, PSI AND PS REPRESENT NORMALIZED FLOW, Q/QFULL.        ROUT  4 */
/*     USE GENERALIZED WEIGHTS OF TIME AND SPACE DERIVATIVES OF          ROUT 38 */
/*     CONTINUITY EQUATION.                                              ROUT 39 */
/*     WT=WEIGHT ON TIME DERIVATIVE.                                     ROUT 40 */
/*     WD=WEIGHT ON SPATIAL DERIVATIVE.                                  ROUT 41 */
/*     THESE CONSTANTS APPEAR IN DEFINITIONS OF C1(M) AND C2.            ROUT 42 */
/*     NOTE, WT=WD=0.5 CORRESPOND TO ORIGINAL VERSION OF TRANSPORT MODEL.ROUT 43 */
/*     WT=WD=0.55 APPEAR TO GIVE BEST ATTENUATION OF HYDROGRAPHS.        ROUT 44 */
    nt = _BLNK__1.ntype[(23040 + (0 + (_BLNK__1.m - 1 << 2)) - 23040) / 4];
/*     M = ELEMENT NUMBER                                                ROUT 46 */
/*     KLASS(NT)=1 FOR CONDUIT WITH FUNCTIONAL Q-A RELATIONSHIP.         ROUT 47 */
/*     KLASS(NT)=2 FOR CONDUIT WITH TABULAR Q-A RELATIONSHIP.            ROUT 48 */
/*     KLASS(NT)=3 FOR ELEMENT OTHER THAN CONDUIT.                       ROUT 49 */
    k = tables_1.klass[nt - 1];
    switch (k) {
	case 1:  goto L5;
	case 2:  goto L5;
	case 3:  goto L200;
    }
/*     COMPUTE TOTAL HEAD SLOPE AND ASSOCIATED PARAMETERS.               ROUT 52 */
/*     KFULL=1 IF CONDUIT IS FULL AT UPSTREAM END.                       ROUT 53 */
/*     KFULL=2 IF CONDUIT IS NOT FULL AT UPSTREAM END.                   ROUT 54 */
L5:
    if (_BLNK__1.kfull == 1) {
	goto L10;
    }
    if (_BLNK__1.scf[_BLNK__1.m - 1] == names_1.gno) {
	goto L6;
    }
/*     NO ITERATIONS REQUIRED FOR CONDUITS WITH SUPER-CRITICAL FLOW.     ROUT 57 */
    _BLNK__1.iter = 0;
    switch (k) {
	case 1:  goto L20;
	case 2:  goto L100;
    }
L6:
    if (_BLNK__1.iter > *niter) {
	goto L7;
    }
    qold = _BLNK__1.qfull[_BLNK__1.m - 1];
    a1 = _BLNK__1.a[_BLNK__1.m - 1] / _BLNK__1.afull[_BLNK__1.m - 1];
    a2 = _BLNK__1.a[_BLNK__1.m + 159] / _BLNK__1.afull[_BLNK__1.m - 1];
/* Computing 2nd power */
    r__1 = vel_(&_BLNK__1.q[_BLNK__1.m - 1], &_BLNK__1.a[_BLNK__1.m - 1]);
/* Computing 2nd power */
    r__2 = vel_(&_BLNK__1.q[_BLNK__1.m + 159], &_BLNK__1.a[_BLNK__1.m + 159]);
    dv = (r__1 * r__1 - r__2 * r__2) / _BLNK__1.dist[_BLNK__1.m - 1] / 64.4f;
    wslope = _BLNK__1.slope[_BLNK__1.m - 1] + _BLNK__1.p2[_BLNK__1.m - 1] * (
	    depth_(&a1) - depth_(&a2)) + dv;
    goto L9;
L7:
    a1 = _BLNK__1.a[_BLNK__1.m + 319] / _BLNK__1.afull[_BLNK__1.m - 1];
    a2 = _BLNK__1.a[_BLNK__1.m + 479] / _BLNK__1.afull[_BLNK__1.m - 1];
/* Computing 2nd power */
    r__1 = vel_(&_BLNK__1.q[_BLNK__1.m + 319], &_BLNK__1.a[_BLNK__1.m + 319]);
/* Computing 2nd power */
    r__2 = vel_(&_BLNK__1.q[_BLNK__1.m + 479], &_BLNK__1.a[_BLNK__1.m + 479]);
    dv = (r__1 * r__1 - r__2 * r__2) / _BLNK__1.dist[_BLNK__1.m - 1] / 64.4f;
    wslope = _BLNK__1.slope[_BLNK__1.m - 1] + _BLNK__1.p2[_BLNK__1.m - 1] * (
	    depth_(&a1) - depth_(&a2)) + dv;
L9:
    if (wslope < _BLNK__1.slope[_BLNK__1.m - 1]) {
	wslope = _BLNK__1.slope[_BLNK__1.m - 1];
    }
/* L8: */
    _BLNK__1.qfull[_BLNK__1.m - 1] = _BLNK__1.p1[_BLNK__1.m - 1] * sqrt(
	    wslope);
    delq = (r__1 = _BLNK__1.qfull[_BLNK__1.m - 1] - qold, dabs(r__1));
    if (delq < _BLNK__1.qfull[_BLNK__1.m - 1] * 2e-5f) {
	_BLNK__1.iter = 0;
    }
    _BLNK__1.qfull[_BLNK__1.m - 1] = qold + (_BLNK__1.qfull[_BLNK__1.m - 1] - 
	    qold) / 2.f;
    qold = _BLNK__1.qfull[_BLNK__1.m - 1];
    if (_BLNK__1.iter - *niter >= *niter - 1) {
	_BLNK__1.iter = 0;
    }
L10:
    _BLNK__1.c1[_BLNK__1.m - 1] = _BLNK__1.afull[_BLNK__1.m - 1] / 
	    _BLNK__1.qfull[_BLNK__1.m - 1] * _BLNK__1.dxdt[_BLNK__1.m - 1] * 
	    wt / wd;
    _BLNK__1.qmax[_BLNK__1.m - 1] = _BLNK__1.p4[_BLNK__1.m - 1] * 
	    _BLNK__1.qfull[_BLNK__1.m - 1];
    switch (k) {
	case 1:  goto L20;
	case 2:  goto L100;
    }
/*     ROUTINE FOR CONDUIT WITH FUNCTIONAL Q-A RELATIONSHIP.             ROUT 83 */
/*     FIND NEW UPSTREAM AREA.                                           ROUT 84 */
L20:
    switch (_BLNK__1.kfull) {
	case 1:  goto L25;
	case 2:  goto L30;
    }
L25:
    _BLNK__1.a[_BLNK__1.m + 319] = _BLNK__1.afull[_BLNK__1.m - 1];
    goto L40;
L30:
    c2 = -_BLNK__1.q[_BLNK__1.m + 319] / _BLNK__1.qfull[_BLNK__1.m - 1];
    alpha = _BLNK__1.a[_BLNK__1.m - 1] / _BLNK__1.afull[_BLNK__1.m - 1];
    newton_(&alpha, &ps, &c_b14, &c2, &kflag);
    if (kflag != 2) {
	goto L35;
    }
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.n, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.noe[_BLNK__1.m - 1], (ftnlen)sizeof(
	    integer));
    do_fio(&c__1, (char *)&_BLNK__1.a[_BLNK__1.m - 1], (ftnlen)sizeof(real));
    e_wsfe();
    alpha = _BLNK__1.a[_BLNK__1.m - 1] / _BLNK__1.afull[_BLNK__1.m - 1];
L35:
    _BLNK__1.a[_BLNK__1.m + 319] = alpha * _BLNK__1.afull[_BLNK__1.m - 1];
/*     ASSIGN VALUES TO CONSTANTS AND SOLVE FOR DOWNSTREAM Q AND A.      ROUT 95 */
L40:
    c2 = (1.f - wd) * _BLNK__1.q[_BLNK__1.m + 159] - (1.f - wd) * _BLNK__1.q[
	    _BLNK__1.m - 1] - wd * _BLNK__1.q[_BLNK__1.m + 319];
    c2 += _BLNK__1.dxdt[_BLNK__1.m - 1] * ((1.f - wt) * _BLNK__1.a[_BLNK__1.m 
	    + 319] - (1.f - wt) * _BLNK__1.a[_BLNK__1.m - 1] - wt * 
	    _BLNK__1.a[_BLNK__1.m + 159]);
    c2 = c2 / _BLNK__1.qfull[_BLNK__1.m - 1] / wd;
    alpha = _BLNK__1.a[_BLNK__1.m + 159] / _BLNK__1.afull[_BLNK__1.m - 1];
    newton_(&alpha, &ps, &_BLNK__1.c1[_BLNK__1.m - 1], &c2, &kflag);
    switch (kflag) {
	case 1:  goto L45;
	case 2:  goto L50;
    }
/*     DOWNSTREAM Q AND A MAY NOW BE CALCULATED.                         ROUT102 */
L45:
    _BLNK__1.a[_BLNK__1.m + 479] = alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    _BLNK__1.q[_BLNK__1.m + 479] = ps * _BLNK__1.qfull[_BLNK__1.m - 1];
    return 0;
/*     DETERMINE REASON FOR NON-CONVERGENCE.                             ROUT106 */
/*     THEN USE DEFAULT OPTIONS TO DETERMINE Q AND A.                    ROUT107 */
L50:
    if (_BLNK__1.nprint < 1) {
	goto L52;
    }
    s_wsfe(&io___25);
    e_wsfe();
    s_wsfe(&io___26);
    do_fio(&c__1, (char *)&_BLNK__1.time, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.m, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.qfull[_BLNK__1.m - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&_BLNK__1.afull[_BLNK__1.m - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&_BLNK__1.dxdt[_BLNK__1.m - 1], (ftnlen)sizeof(real)
	    );
    do_fio(&c__1, (char *)&_BLNK__1.q[_BLNK__1.m - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.q[_BLNK__1.m + 319], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&_BLNK__1.q[_BLNK__1.m + 159], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&_BLNK__1.a[_BLNK__1.m - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.a[_BLNK__1.m + 319], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&_BLNK__1.a[_BLNK__1.m + 159], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&alpha, (ftnlen)sizeof(real));
    e_wsfe();
/*     SEE IF LINE-C1*ALPHA-C2 INTERSECTS Q-A CURVE.                     ROUT112 */
L52:
    if (-_BLNK__1.c1[_BLNK__1.m - 1] * tables_1.alfmax[nt - 1] - c2 > 
	    _BLNK__1.p4[_BLNK__1.m - 1]) {
	goto L60;
    }
    if (c2 > 0.f) {
	goto L65;
    }
/*     REASON FOR NON-CONVERGENCE UNDETERMINED.                          ROUT115 */
/*     LET NEW Q AND A EQUAL VALUES AT PREVIOUS TIME STEP.               ROUT116 */
    if (_BLNK__1.nprint >= 1) {
	s_wsfe(&io___27);
	e_wsfe();
    }
    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.a[_BLNK__1.m + 159];
    _BLNK__1.q[_BLNK__1.m + 479] = _BLNK__1.q[_BLNK__1.m + 159];
    return 0;
/*     CONTINUITY EQUATION TRIES TO FORCE Q.GT.QMAX.                     ROUT121 */
/*     LET DOWNSTREAM FLOW BE QFULL UNLESS UPSTREAM Q IS GT QFULL.       ROUT122 */
L60:
    if (_BLNK__1.nprint >= 1) {
	s_wsfe(&io___28);
	e_wsfe();
    }
    if (_BLNK__1.q[_BLNK__1.m + 319] > _BLNK__1.qfull[_BLNK__1.m - 1]) {
	goto L75;
    }
    _BLNK__1.q[_BLNK__1.m + 479] = _BLNK__1.qfull[_BLNK__1.m - 1];
    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.afull[_BLNK__1.m - 1];
    return 0;
/*     CONTINUITY EQUATION TRIES TO FORCE Q. LT. ZERO.                   ROUT128 */
/*     LET DOWNSTREAM FLOW BE ZERO.                                      ROUT129 */
L65:
    if (_BLNK__1.nprint >= 1) {
	s_wsfe(&io___29);
	e_wsfe();
    }
    _BLNK__1.q[_BLNK__1.m + 479] = 0.f;
    _BLNK__1.a[_BLNK__1.m + 479] = 0.f;
    return 0;
L75:
    _BLNK__1.q[_BLNK__1.m + 479] = _BLNK__1.q[_BLNK__1.m + 319];
    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.a[_BLNK__1.m + 319];
    return 0;
/*     ROUTINE FOR CONDUIT WITH TABULAR Q-A RELATIONSHIP.                ROUT137 */
L100:
    dalpha = tables_1.anorm[nt + 14] - tables_1.anorm[nt - 1];
    mmm = tables_1.mm[nt - 1];
/*     CALCULATE UPSTREAM AREA.                                          ROUT140 */
    switch (_BLNK__1.kfull) {
	case 1:  goto L102;
	case 2:  goto L105;
    }
L102:
    _BLNK__1.a[_BLNK__1.m + 319] = _BLNK__1.afull[_BLNK__1.m - 1];
    goto L115;
L105:
    ps = _BLNK__1.q[_BLNK__1.m + 319] / _BLNK__1.qfull[_BLNK__1.m - 1];
    finda_(&ps, &_BLNK__1.a[_BLNK__1.m + 319]);
/*     CALCULATE DOWNSTREAM Q AND A.                                     ROUT146 */
L115:
    isign = 1;
    if (_BLNK__1.a[_BLNK__1.m + 319] < _BLNK__1.a[_BLNK__1.m - 1]) {
	isign = -1;
    }
    ichk = 1;
    i__ = _BLNK__1.iold[_BLNK__1.m - 1];
    c2 = (1.f - wd) * _BLNK__1.q[_BLNK__1.m + 159] - (1.f - wd) * _BLNK__1.q[
	    _BLNK__1.m - 1] - wd * _BLNK__1.q[_BLNK__1.m + 319];
    c2 += _BLNK__1.dxdt[_BLNK__1.m - 1] * ((1.f - wt) * _BLNK__1.a[_BLNK__1.m 
	    + 319] - (1.f - wt) * _BLNK__1.a[_BLNK__1.m - 1] - wt * 
	    _BLNK__1.a[_BLNK__1.m + 159]);
    c2 = c2 / _BLNK__1.qfull[_BLNK__1.m - 1] / wd;
/*     CALCULATE SLOPE OF LINE SEGMENT I OF Q-A CURVE.                   ROUT154 */
L120:
    slupe = (tables_1.qnorm[nt + (i__ + 1) * 15 - 16] - tables_1.qnorm[nt + 
	    i__ * 15 - 16]) / dalpha;
    if (slupe + _BLNK__1.c1[_BLNK__1.m - 1] == 0.f) {
	goto L130;
    }
/*     COMPUTE ALPHA CORRESPONDING TO INTERSECTION OF LINE SEGMENT I OF  ROUT157 */
/*        Q-A CURVE WITH LINE -C1*ALPHA-C2.                              ROUT158 */
    alpha = (-tables_1.qnorm[nt + i__ * 15 - 16] - c2 + slupe * 
	    tables_1.anorm[nt + i__ * 15 - 16]) / (slupe + _BLNK__1.c1[
	    _BLNK__1.m - 1]);
/*     CHECK TO SEE IF ALPHA IS IN PROPER RANGE.                         ROUT160 */
    if (alpha > 1.f || alpha < 0.f) {
	goto L125;
    }
    l = alpha / dalpha + 1.f;
    ps = tables_1.qnorm[nt + l * 15 - 16] + (alpha - tables_1.anorm[nt + l * 
	    15 - 16]) / dalpha * (tables_1.qnorm[nt + (l + 1) * 15 - 16] - 
	    tables_1.qnorm[nt + l * 15 - 16]);
    if ((r__1 = ps + _BLNK__1.c1[_BLNK__1.m - 1] * alpha + c2, dabs(r__1)) <= 
	    _BLNK__1.epsil) {
	goto L150;
    }
/*     TRY NEXT LINE SEGMENT.                                            ROUT166 */
L125:
    i__ += isign;
L126:
    if (i__ > 0 && i__ < mmm) {
	goto L120;
    }
    switch (ichk) {
	case 1:  goto L127;
	case 2:  goto L50;
    }
/*     IF I HAS REACHED ZERO OR MMM START AT IOLD AND GO OTHER WAY       ROUT170 */
L127:
    isign = -isign;
    i__ = _BLNK__1.iold[_BLNK__1.m - 1] + isign;
    ichk = 2;
    goto L126;
/*     LINE-C1*ALPHA-C2 AND LINE SEGMENT ARE PARALLEL.                   ROUT175 */
/*     CHECK TO SEE IF THEY ARE CO-LINEAR.                               ROUT176 */
L130:
    if ((r__1 = c2 + tables_1.qnorm[nt + i__ * 15 - 16] - slupe * 
	    tables_1.anorm[nt + i__ * 15 - 16], dabs(r__1)) > _BLNK__1.epsil) 
	    {
	goto L125;
    }
    alpha = tables_1.anorm[nt + i__ * 15 - 16] + dalpha / 2.f;
    l = alpha / dalpha + 1.f;
    ps = tables_1.qnorm[nt + l * 15 - 16] + (alpha - tables_1.anorm[nt + l * 
	    15 - 16]) / dalpha * (tables_1.qnorm[nt + (l + 1) * 15 - 16] - 
	    tables_1.qnorm[nt + l * 15 - 16]);
L150:
    _BLNK__1.a[_BLNK__1.m + 479] = alpha * _BLNK__1.afull[_BLNK__1.m - 1];
    _BLNK__1.q[_BLNK__1.m + 479] = ps * _BLNK__1.qfull[_BLNK__1.m - 1];
    return 0;
/*     ELEMENT IS NOT A CONDUIT.                                         ROUT185 */
L200:
    ngoto = nt - 15;
    if (ngoto < 1) {
	goto L210;
    }
    switch (ngoto) {
	case 1:  goto L220;
	case 2:  goto L230;
	case 3:  goto L250;
	case 4:  goto L400;
	case 5:  goto L500;
	case 6:  goto L250;
	case 7:  goto L520;
	case 8:  goto L220;
	case 9:  goto L220;
	case 10:  goto L220;
    }
/*     ERROR***CONDUITS SHOULD BE KLASS 1 OR 2                           ROUT189 */
L210:
    qo[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    s_wsfe(&io___38);
    do_fio(&c__1, (char *)&_BLNK__1.m, (ftnlen)sizeof(integer));
    e_wsfe();
    return 0;
/*     MANHOLE *** SIMPLY TRANSLATE FLOW WITH NO TIME DELAY              ROUT193 */
L220:
    qo[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    return 0;
/*     LIFT STATION***PUMPS ASSUMED TO BE PUMPING AT CONSTANT RATE       ROUT196 */
/*     (=PUMP(M)).                                                       ROUT197 */
/*      VOLUME IN WET WELL INITIALLY IS HALF THE CAPACITY(GEOM1).        ROUT198 */
/*     FORCE MAIN ASSUMED TO REMAIN FULL AT ALL TIMES RESULTING IN NO    ROUT199 */
/*     TIME DELAY.                                                       ROUT200 */
L230:
    well2[_BLNK__1.m - 1] += qi[_BLNK__1.m - 1] * _BLNK__1.dt;
    if (well2[_BLNK__1.m - 1] - _BLNK__1.geom1[_BLNK__1.m - 1] >= 0.f) {
	goto L234;
    } else {
	goto L233;
    }
L233:
    qo[_BLNK__1.m - 1] = 0.f;
    return 0;
L234:
    if (well2[_BLNK__1.m - 1] >= pump[_BLNK__1.m - 1] * _BLNK__1.dt) {
	goto L236;
    }
    qo[_BLNK__1.m - 1] = well2[_BLNK__1.m - 1] / _BLNK__1.dt;
    well2[_BLNK__1.m - 1] = 0.f;
    return 0;
L236:
    qo[_BLNK__1.m - 1] = pump[_BLNK__1.m - 1];
    well2[_BLNK__1.m - 1] -= pump[_BLNK__1.m - 1] * _BLNK__1.dt;
    return 0;
/*     ROUTINE FOR TYPE 18 AND TYPE 21 FLOW DIVIDERS.                    ROUT212 */
/*     TYPE 18 MAY BE USED FOR A SIMPLE OVERFLOW STRUCTURE.              ROUT213 */
/*     TYPE 21 MAY BE USED WITH A CUNNETTE SECTION DOWNSTREAM.           ROUT214 */
L250:
    qo[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    if (qi[_BLNK__1.m - 1] > _BLNK__1.geom1[_BLNK__1.m - 1]) {
	goto L255;
    }
    qo1[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    qo2[_BLNK__1.m - 1] = 0.f;
    return 0;
L255:
    qo1[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1];
    qo2[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1] - _BLNK__1.geom1[_BLNK__1.m - 1];
    return 0;
/*     STORAGE UNIT. ADAPTED FROM M&E ROUTINE.                           ROUT223 */
L400:
    _BLNK__1.kstor = _BLNK__1.kstore[_BLNK__1.m - 1];
    if (_BLNK__1.iflood[_BLNK__1.kstor - 1] == 1) {
	goto L450;
    }
    _BLNK__1.ktstep = _BLNK__1.n;
    _BLNK__1.qinst = qi[_BLNK__1.m - 1];
    i__1 = _BLNK__1.npoll;
    for (ip = 1; ip <= i__1; ++ip) {
	_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 1) * 160 - 1121] =
		 0.f;
	if (qi[_BLNK__1.m - 1] <= 0.f) {
	    goto L420;
	}
	for (j = 1; j <= 3; ++j) {
	    nneed = _BLNK__1.inue[_BLNK__1.m + j * 160 - 161];
	    ntu = _BLNK__1.ntype[nneed - 1];
	    if (ntu <= 17 || ntu >= 23) {
		goto L413;
	    }
	    l = _BLNK__1.geom3[nneed - 1];
	    qq = qo2[nneed - 1];
	    if (_BLNK__1.noe[_BLNK__1.m - 1] == l) {
		qq = qo1[nneed - 1];
	    }
	    goto L415;
L413:
	    qq = qo[nneed - 1];
L415:
	    _BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 1) * 160 - 
		    1121] += _BLNK__1.cpoll[nneed + (((ip << 1) + 2 << 1) + 2)
		     * 160 - 1121] * qq;
	}
	_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 1) * 160 - 1121] 
		/= qi[_BLNK__1.m - 1];
L420:
	;
    }
    _BLNK__1.bodin[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = 
	    _BLNK__1.cpoll[_BLNK__1.m + 319] * qi[_BLNK__1.m - 1] * 
	    _BLNK__1.dt;
    _BLNK__1.ssin[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = 
	    _BLNK__1.cpoll[_BLNK__1.m + 959] * qi[_BLNK__1.m - 1] * 
	    _BLNK__1.dt;
    _BLNK__1.colin[_BLNK__1.kstor + (_BLNK__1.ktstep << 1) - 3] = 
	    _BLNK__1.cpoll[_BLNK__1.m + 1599] * qi[_BLNK__1.m - 1] * 
	    _BLNK__1.dt;
    tstorg_();
    if (_BLNK__1.istout[_BLNK__1.kstor - 1] != 9) {
	qo2[_BLNK__1.m - 1] = _BLNK__1.qoust;
    }
    qo[_BLNK__1.m - 1] = _BLNK__1.qoust;
    if (qo[_BLNK__1.m - 1] > 0.f) {
	goto L440;
    }
    _BLNK__1.cpoll[_BLNK__1.m + 479] = 0.f;
    _BLNK__1.cpoll[_BLNK__1.m + 1119] = 0.f;
    _BLNK__1.cpoll[_BLNK__1.m + 1759] = 0.f;
    goto L450;
L440:
    _BLNK__1.cpoll[_BLNK__1.m + 479] = _BLNK__1.bodout / (qo[_BLNK__1.m - 1] *
	     _BLNK__1.dt);
    _BLNK__1.cpoll[_BLNK__1.m + 1119] = _BLNK__1.ssout / (qo[_BLNK__1.m - 1] *
	     _BLNK__1.dt);
    _BLNK__1.cpoll[_BLNK__1.m + 1759] = _BLNK__1.colout / (qo[_BLNK__1.m - 1] 
	    * _BLNK__1.dt);
L450:
    return 0;
/*     ROUTINE FOR TYPE 20 FLOW DIVIDER.                                 ROUT255 */
/*     USE WITH SIDE WEIR OR OTHER WEIR TYPE DIVERSION.                  ROUT256 */
/*     DIST=MAX FLOW WITHOUT FLOW OVER WEIR.                             ROUT257 */
/*     SLOPE=MAXIMUM FLOW THROUGH WHOLE STRUCTURE.                       ROUT258 */
/*     ROUGH=WEIR CONSTANT TIMES WEIR LENGTH.                            ROUT259 */
/*     GEOM1 = WEIR HEIGHT.                                              ROUT260 */
/*     GEOM2 = DEPTH IN STRUCTURE AT TIME OF MAXIMUM FLOW.               ROUT261 */
/*     GEOM3 = DOWNSTREAM EXT. ELE. NUM. INTO WHICH GOES UNDIVERTED FLOW.ROUT262 */
/*     FLOW OVER WEIR IS THE DIVERTED FLOW.                              ROUT263 */
L500:
    qo[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    if (qi[_BLNK__1.m - 1] > _BLNK__1.dist[_BLNK__1.m - 1]) {
	goto L505;
    }
    qo2[_BLNK__1.m - 1] = 0.f;
    qo1[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    return 0;
L505:
    dh = (qi[_BLNK__1.m - 1] - _BLNK__1.dist[_BLNK__1.m - 1]) / (
	    _BLNK__1.slope[_BLNK__1.m - 1] - _BLNK__1.dist[_BLNK__1.m - 1]) * 
	    (_BLNK__1.geom2[_BLNK__1.m - 1] - _BLNK__1.geom1[_BLNK__1.m - 1]);
    qo2[_BLNK__1.m - 1] = _BLNK__1.rough[_BLNK__1.m - 1] * dh * sqrt(dh);
    qo1[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1] - qo2[_BLNK__1.m - 1];
    return 0;
/*     ROUTINE FOR BACKWATER ELEMENT.                                    ROUT273 */
/*     ELEMENT ACTS AS FLOW DIVIDER.                                     ROUT274 */
/*     GEOM3=ELEMENT NUMBER OF DOWNSTREAM STORAGE UNIT.                  ROUT275 */
L520:
    qo[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1];
    l = _BLNK__1.geom3[_BLNK__1.m - 1];
    l = _BLNK__1.nin[l - 1];
    _BLNK__1.kstor = _BLNK__1.kstore[l - 1];
/*     IF BACKWATER EXTENDS ALL THE WAY UP TO ELEMENT,                   ROUT280 */
/*     THEN WHOLE FLOW IS DIVERTED TO STORAGE ELEMENT.                   ROUT281 */
/*     ASSUME LENGTH OF BACKWATER IS PROPORTIONAL TO SQRT OF STORAGE     ROUT282 */
/*     VOLUME.                                                           ROUT283 */
    qo1[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1] * sqrt(_BLNK__1.storl[
	    _BLNK__1.kstor - 1] / _BLNK__1.bstor[_BLNK__1.kstor + 19]);
    qo2[_BLNK__1.m - 1] = qi[_BLNK__1.m - 1] - qo1[_BLNK__1.m - 1];
    return 0;
} /* route_ */

#undef surge2
#undef surge1
#undef well2
#undef well1
#undef pump
#undef qo2
#undef qo1
#undef qo
#undef qi


