/* FIRST.f -- translated by f2c (version 20200916).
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
    integer name__[100]	/* was [4][25] */;
    real gno, yes, blank;
} names_;

#define names_1 names_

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
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static doublereal c_b11 = .6666667;
static doublereal c_b17 = .3333333;
static doublereal c_b21 = .1666667;

/* Subroutine */ int first_(void)
{
    /* System generated locals */
    integer i__1;
    real r__1;
    doublereal d__1, d__2;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *), atan(doublereal), sin(
	    doublereal), sqrt(doublereal), cos(doublereal);

    /* Local variables */
    static integer i__, k, l;
    static real aa;
#define qi ((real *)&_BLNK__1 + 960)
    static real rh;
#define qo ((real *)&_BLNK__1 + 1120)
    static integer nt;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real alm;
    extern doublereal psi_(real *);
#define pump ((real *)&_BLNK__1 + 4160)
#define well2 ((real *)&_BLNK__1 + 4480)
    extern doublereal arsin_(real *);
#define surge1 ((real *)&_BLNK__1 + 6413)
#define surge2 ((real *)&_BLNK__1 + 8013)

/*     ROUTINE PERFORMS INITIAL CALCULATIONS FOR EACH SEWER ELEMENT.     FIRS  2 */
/*     CALCULATE AREAS AND MAX. FLOWS USING MANNING EQN. AND GEOMETRY.   FIRS 23 */
/*     ALSO CALCULATE CERTAIN PARAMETERS USED IN ROUTING COMPUTATIONS.   FIRS 24 */
/*     NTYPE=1 DENOTES CIRCULAR CONDUIT.                                 FIRS 25 */
/*     NTYPE=2 DENOTES RECTANGULAR CONDUIT.                              FIRS 26 */
/*     NTYPE=3 DENOTES PHILLIPS STANDARD EGG-SHAPED CONDUIT.             FIRS 27 */
/*     NTYPE=4 DENOTES BOSTON HORSESHOE CONDUIT.                         FIRS 28 */
/*     NTYPE=5 DENOTES GOTHIC CONDUIT.                                   FIRS 29 */
/*     NTYPE=6 DENOTES CATENARY CONDUIT.                                 FIRS 30 */
/*     NTYPE=7 DENOTES LOUISVILLE SEMI-ELLIPTIC CONDUIT.                 FIRS 31 */
/*     NTYPE=8 DENOTES BASKET-HANDLE CONDUIT.                            FIRS 32 */
/*     NTYPE=9 DENOTES SEMI-CIRCULAR CONDUIT.                            FIRS 33 */
/*     NTYPE=10 DENOTES MODIFIED BASKET-HANDLE CONDUIT.                  FIRS 34 */
/*     NTYPE=11 DENOTES RECTANGULAR CONDUIT, TRIANGULAR BOTTOM.          FIRS 35 */
/*     NTYPE=12 DENOTES RECTANGULAR CONDUIT, ROUND BOTTOM.               FIRS 36 */
/*     NTYPE=13,14,15 ARE USER SUPPLIED CONDUIT SHAPES.                  FIRS 37 */
/*     NTYPE=16 DENOTES MANHOLE.                                         FIRS 38 */
/*     NTYPE=17 DENOTES LIFT STATION.                                    FIRS 39 */
/*     NTYPE=18 DENOTES TYPE 18 FLOW DIVIDER.                            FIRS 40 */
/*     NTYPE=19 DENOTES STORAGE UNIT.                                    FIRS 41 */
/*     NTYPE=20 DENOTES TYPE 20 FLOW DIVIDER.                            FIRS 42 */
/*     NTYPE=21 DENOTES TYPE 21 FLOW DIVIDER.                            FIRS 43 */
/*     NTYPE=22 DENOTES BACKWATER ELEMENT.                               FIRS 44 */
/*     NTYPE=23,24,25 ARE NOT YET PROGRAMMED.                            FIRS 45 */
    k = 0;
    i__1 = _BLNK__1.ne;
    for (_BLNK__1.m = 1; _BLNK__1.m <= i__1; ++_BLNK__1.m) {
	nt = _BLNK__1.ntype[_BLNK__1.m - 1];
	switch (nt) {
	    case 1:  goto L10;
	    case 2:  goto L20;
	    case 3:  goto L10;
	    case 4:  goto L10;
	    case 5:  goto L10;
	    case 6:  goto L10;
	    case 7:  goto L10;
	    case 8:  goto L10;
	    case 9:  goto L10;
	    case 10:  goto L100;
	    case 11:  goto L110;
	    case 12:  goto L120;
	    case 13:  goto L10;
	    case 14:  goto L10;
	    case 15:  goto L10;
	    case 16:  goto L190;
	    case 17:  goto L160;
	    case 18:  goto L190;
	    case 19:  goto L190;
	    case 20:  goto L190;
	    case 21:  goto L170;
	    case 22:  goto L190;
	    case 23:  goto L190;
	    case 24:  goto L190;
	    case 25:  goto L190;
	}
/*     CALCULATIONS FOR SHAPES DESCRIBED BY TABULAR Q-A RELATIONSHIPS.   FIRS 51 */
/*     GEOM1(M)=MAXIMUM VERTICAL DIMENSION FOR THESE SHAPES.             FIRS 52 */
/*     UNITS OF FEET AND SECONDS ARE USED THROUGHOUT.                    FIRS 53 */
L10:
	_BLNK__1.afull[_BLNK__1.m - 1] = tables_1.afact[nt - 1] * 
		_BLNK__1.geom1[_BLNK__1.m - 1] * _BLNK__1.geom1[_BLNK__1.m - 
		1];
	d__1 = (doublereal) (tables_1.rfact[nt - 1] * _BLNK__1.geom1[
		_BLNK__1.m - 1]);
	_BLNK__1.p1[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 _BLNK__1.afull[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b11);
	_BLNK__1.p2[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] / 
		_BLNK__1.dist[_BLNK__1.m - 1];
	_BLNK__1.p4[_BLNK__1.m - 1] = tables_1.psimax[nt - 1];
	goto L150;
/*     CALCULATIONS FOR RECTANGULAR CONDUIT.                             FIRS 59 */
L20:
	_BLNK__1.afull[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] * 
		_BLNK__1.geom2[_BLNK__1.m - 1];
	rh = _BLNK__1.afull[_BLNK__1.m - 1] / ((_BLNK__1.geom1[_BLNK__1.m - 1]
		 + _BLNK__1.geom2[_BLNK__1.m - 1]) * 2.f);
	d__1 = (doublereal) rh;
	_BLNK__1.p1[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 _BLNK__1.afull[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b11);
	_BLNK__1.p5[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] / 
		_BLNK__1.geom2[_BLNK__1.m - 1];
	_BLNK__1.p6[_BLNK__1.m - 1] = _BLNK__1.p5[_BLNK__1.m - 1] * 
		-1.333333f;
	_BLNK__1.p7[_BLNK__1.m - 1] = _BLNK__1.p5[_BLNK__1.m - 1] * 2.f + 2.f;
	_BLNK__1.p2[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] / 
		_BLNK__1.dist[_BLNK__1.m - 1];
	_BLNK__1.p4[_BLNK__1.m - 1] = psi_(&tables_1.alfmax[nt - 1]);
	goto L150;
/*     CALCULATIONS FOR MODIFIED BASKET-HANDLE CONDUIT.                  FIRS 69 */
L100:
	_BLNK__1.geom3[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] * 
		_BLNK__1.geom2[_BLNK__1.m - 1];
	_BLNK__1.p5[_BLNK__1.m - 1] = _BLNK__1.geom2[_BLNK__1.m - 1] * 
		.7853982f * _BLNK__1.geom2[_BLNK__1.m - 1];
	_BLNK__1.afull[_BLNK__1.m - 1] = _BLNK__1.geom3[_BLNK__1.m - 1] + 
		_BLNK__1.p5[_BLNK__1.m - 1] / 2.f;
	rh = _BLNK__1.afull[_BLNK__1.m - 1] / (_BLNK__1.geom2[_BLNK__1.m - 1] 
		* 2.570796f + _BLNK__1.geom1[_BLNK__1.m - 1] * 2.f);
	d__1 = (doublereal) rh;
	_BLNK__1.p1[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 _BLNK__1.afull[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b11);
	rh = _BLNK__1.geom3[_BLNK__1.m - 1] / ((_BLNK__1.geom1[_BLNK__1.m - 1]
		 + _BLNK__1.geom2[_BLNK__1.m - 1]) * 2.f);
	d__1 = (doublereal) rh;
	_BLNK__1.p6[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 _BLNK__1.geom3[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b11) / 
		_BLNK__1.p1[_BLNK__1.m - 1];
	alm = (_BLNK__1.geom3[_BLNK__1.m - 1] + _BLNK__1.p5[_BLNK__1.m - 1] * 
		(tables_1.alfmax[0] - .5f)) / _BLNK__1.afull[_BLNK__1.m - 1];
	_BLNK__1.p7[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] * 2.f / 
		_BLNK__1.geom2[_BLNK__1.m - 1] + 2.f;
	_BLNK__1.p2[_BLNK__1.m - 1] = (_BLNK__1.geom1[_BLNK__1.m - 1] + 
		_BLNK__1.geom2[_BLNK__1.m - 1] / 2.f) / _BLNK__1.dist[
		_BLNK__1.m - 1];
	_BLNK__1.p4[_BLNK__1.m - 1] = psi_(&alm);
	goto L150;
/*     CALCULATIONS FOR RECTANGULAR CONDUIT, TRIANGULAR BOTTOM.          FIRS 82 */
L110:
	_BLNK__1.afull[_BLNK__1.m - 1] = _BLNK__1.geom2[_BLNK__1.m - 1] * (
		_BLNK__1.geom1[_BLNK__1.m - 1] - _BLNK__1.geom3[_BLNK__1.m - 
		1] / 2.f);
	_BLNK__1.p5[_BLNK__1.m - 1] = sin(atan(_BLNK__1.geom3[_BLNK__1.m - 1] 
		* 2.f / _BLNK__1.geom2[_BLNK__1.m - 1])) * .5f;
	_BLNK__1.p6[_BLNK__1.m - 1] = _BLNK__1.geom3[_BLNK__1.m - 1] / 
		_BLNK__1.p5[_BLNK__1.m - 1] + (_BLNK__1.geom1[_BLNK__1.m - 1] 
		- _BLNK__1.geom3[_BLNK__1.m - 1]) * 2.f + _BLNK__1.geom2[
		_BLNK__1.m - 1];
	rh = _BLNK__1.p5[_BLNK__1.m - 1] / sqrt(_BLNK__1.geom3[_BLNK__1.m - 1]
		 * 2.f / _BLNK__1.geom2[_BLNK__1.m - 1]) * _BLNK__1.p6[
		_BLNK__1.m - 1];
	d__1 = (doublereal) rh;
	d__2 = (doublereal) _BLNK__1.afull[_BLNK__1.m - 1];
	_BLNK__1.p7[_BLNK__1.m - 1] = pow_dd(&d__1, &c_b11) / pow_dd(&d__2, &
		c_b17);
	d__1 = (doublereal) (_BLNK__1.afull[_BLNK__1.m - 1] / _BLNK__1.p6[
		_BLNK__1.m - 1]);
	_BLNK__1.p1[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 _BLNK__1.afull[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b11);
	_BLNK__1.p2[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] / 
		_BLNK__1.dist[_BLNK__1.m - 1];
	_BLNK__1.p4[_BLNK__1.m - 1] = psi_(&tables_1.alfmax[nt - 1]);
	goto L150;
/*     CALCULATIONS FOR RECTANGULAR CONDUIT, ROUND BOTTOM.               FIRS 92 */
L120:
	r__1 = _BLNK__1.geom2[_BLNK__1.m - 1] / 2.f / _BLNK__1.geom3[
		_BLNK__1.m - 1];
	_BLNK__1.p5[_BLNK__1.m - 1] = arsin_(&r__1) * 2.f;
	_BLNK__1.p6[_BLNK__1.m - 1] = _BLNK__1.geom3[_BLNK__1.m - 1] * 
		_BLNK__1.geom3[_BLNK__1.m - 1] / 2.f * (_BLNK__1.p5[
		_BLNK__1.m - 1] - sin(_BLNK__1.p5[_BLNK__1.m - 1]));
	_BLNK__1.afull[_BLNK__1.m - 1] = _BLNK__1.geom2[_BLNK__1.m - 1] * 
		_BLNK__1.geom1[_BLNK__1.m - 1] + _BLNK__1.p6[_BLNK__1.m - 1];
	rh = _BLNK__1.afull[_BLNK__1.m - 1] / (_BLNK__1.geom3[_BLNK__1.m - 1] 
		* _BLNK__1.p5[_BLNK__1.m - 1] + _BLNK__1.geom1[_BLNK__1.m - 1]
		 * 2.f + _BLNK__1.geom2[_BLNK__1.m - 1]);
	d__1 = (doublereal) rh;
	_BLNK__1.p1[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 _BLNK__1.afull[_BLNK__1.m - 1] * pow_dd(&d__1, &c_b11);
	aa = _BLNK__1.geom3[_BLNK__1.m - 1] * 3.1415965f * _BLNK__1.geom3[
		_BLNK__1.m - 1];
	d__1 = (doublereal) (_BLNK__1.geom3[_BLNK__1.m - 1] / 2.f);
	_BLNK__1.p7[_BLNK__1.m - 1] = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] *
		 aa * pow_dd(&d__1, &c_b11) / _BLNK__1.p1[_BLNK__1.m - 1];
	_BLNK__1.p2[_BLNK__1.m - 1] = (_BLNK__1.geom1[_BLNK__1.m - 1] + 
		_BLNK__1.geom3[_BLNK__1.m - 1] * (1.f - cos(_BLNK__1.p5[
		_BLNK__1.m - 1] / 2.f))) / _BLNK__1.dist[_BLNK__1.m - 1];
	_BLNK__1.p4[_BLNK__1.m - 1] = psi_(&tables_1.alfmax[nt - 1]);
/*     CALCULATIONS COMMON TO ALL CONDUITS.                              FIRS102 */
/*     CONVERT SLOPE FROM FT./100 FT. TO FT./FT.                         FIRS103 */
L150:
	_BLNK__1.slope[_BLNK__1.m - 1] *= .01f;
	_BLNK__1.qfull[_BLNK__1.m - 1] = _BLNK__1.p1[_BLNK__1.m - 1] * sqrt(
		_BLNK__1.slope[_BLNK__1.m - 1]);
	_BLNK__1.qmax[_BLNK__1.m - 1] = _BLNK__1.p4[_BLNK__1.m - 1] * 
		_BLNK__1.qfull[_BLNK__1.m - 1];
	_BLNK__1.dxdt[_BLNK__1.m - 1] = _BLNK__1.dist[_BLNK__1.m - 1] / 
		_BLNK__1.dt;
	_BLNK__1.c1[_BLNK__1.m - 1] = _BLNK__1.dxdt[_BLNK__1.m - 1] * 
		_BLNK__1.afull[_BLNK__1.m - 1] / _BLNK__1.qfull[_BLNK__1.m - 
		1];
/*     DETERMINE IF FLOW IN CONDUIT IS SUPER-CRITICAL MOST OF TIME.      FIRS109 */
/*     CRITERION IS DERIVED BY COMPARING NORMAL AND CRITICAL VELOCITIES. FIRS110 */
/*     BOTH VELOCITIES DEPEND UPON DEPTH OF FLOW.                        FIRS111 */
/*     FACTOR OF 0.3 CORRESPONDS TO CIRCULAR PIPE 95% FULL.              FIRS112 */
	d__1 = (doublereal) (_BLNK__1.p2[_BLNK__1.m - 1] * _BLNK__1.dist[
		_BLNK__1.m - 1]);
	aa = 1.49f / _BLNK__1.rough[_BLNK__1.m - 1] * sqrt(_BLNK__1.slope[
		_BLNK__1.m - 1] / 32.2f) * pow_dd(&d__1, &c_b21) * .3f;
	_BLNK__1.scf[_BLNK__1.m - 1] = names_1.gno;
	if (aa >= 1.f) {
	    _BLNK__1.scf[_BLNK__1.m - 1] = names_1.yes;
	}
	goto L200;
/*     CALCULATIONS FOR LIFT STATION.                                    FIRS117 */
/*     INITIAL VOLUME IN WET WELL IS HALF THE CAPACITY.                  FIRS118 */
L160:
	well2[_BLNK__1.m - 1] = _BLNK__1.geom1[_BLNK__1.m - 1] * .5f;
	goto L190;
/*     DETERMINE NUMBER AND ELEMENT NUMBERS OF FLOW DIVIDER TYPE 21'S.   FIRS121 */
L170:
	++k;
	_BLNK__1.ir[k - 1] = _BLNK__1.m;
	goto L190;
/*     INITIALIZE SURCHARGE VOLUME IN NON-CONDUITS.                      FIRS125 */
L190:
	surge1[_BLNK__1.m - 1] = 0.f;
	surge2[_BLNK__1.m - 1] = 0.f;
	_BLNK__1.scf[_BLNK__1.m - 1] = names_1.blank;
L200:
	;
    }
    if (k == 0) {
	return 0;
    }
/*     INITIALIZE FLOW SETTING FOR TYPE 21 FLOW DIVIDERS.                FIRS131 */
    i__1 = k;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.m = _BLNK__1.ir[i__ - 1];
	l = _BLNK__1.geom3[_BLNK__1.m - 1];
	l = _BLNK__1.nin[l - 1];
/* L220: */
	_BLNK__1.geom1[_BLNK__1.m - 1] = _BLNK__1.qfull[l - 1] / 2.f * 
		_BLNK__1.barrel[l - 1];
    }
    return 0;
} /* first_ */

#undef surge2
#undef surge1
#undef well2
#undef pump
#undef qo2
#undef qo1
#undef qo
#undef qi


