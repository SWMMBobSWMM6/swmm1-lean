/* SLOP.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int slop_(void)
{
    /* Format strings */
    static char fmt_905[] = "(\0020EXTERNAL  TYPE  DESCRIPTION     UPSTREAM "
	    "ELEMENTS  INTERNAL\00210x,\002ELEMENT COMPUTATION SEQUENCE\002"
	    "/\002 ELEMENT\00229x,\0021    2    3    ELEMENT\0029x,\002EXTERN"
	    "AL  INTERNAL  INTERNAL UPSTREAM\002/\002 NUMBER\00245x,\002NUMBER"
	    "\00210x,\002NUMBER    NUMBER    ELEMENT NUMBERS\002)";
    static char fmt_906[] = "(i6,i8,3x,4a4,3i5,i9,i16,i10,i9,2i5)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static integer i__, j, l, nt, nep1;

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 6, 0, fmt_905, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_906, 0 };


/*     ROUTINE TO SEQUENCE ELEMENTS FOR COMPUTATION.                     SLOP  3 */
/*     THIS VERSION OF SLOP USES VECTOR 'NIN' TO POINT TO INTERNAL NUMBERSLOP  4 */
/*     EXTERNAL ELEMENT NUMBERS MUST BE NUMERIC AND LE 1000.             SLOP  5 */
    nep1 = _BLNK__1.ne + 1;
/*     ZERO OUT ARRAYS                                                   SLOP 33 */
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	_BLNK__1.ir[i__ - 1] = 0;
/* L10: */
	_BLNK__1.jr[i__ - 1] = 0;
    }
/*     COMPUTE INTERNAL UPSTREAM ELEMENT NUMBERS.                        SLOP 37 */
    i__1 = _BLNK__1.ne;
    for (_BLNK__1.n = 1; _BLNK__1.n <= i__1; ++_BLNK__1.n) {
	for (j = 1; j <= 3; ++j) {
	    if (_BLNK__1.nue[_BLNK__1.n + j * 160 - 161] <= 0) {
		goto L12;
	    } else {
		goto L13;
	    }
/*     IF THERE IS NO UPSTREAM ELEMENT, ASSIGN ARTIFICIAL VALUE.         SLOP 41 */
L12:
	    _BLNK__1.inue[_BLNK__1.n + j * 160 - 161] = nep1;
	    goto L15;
L13:
	    l = _BLNK__1.nue[_BLNK__1.n + j * 160 - 161];
/*     UPSTREAM ELEMENT NUMBERS NOW FOUND FROM POINTING VECTOR, 'NIN'.   SLOP 45 */
	    _BLNK__1.inue[_BLNK__1.n + j * 160 - 161] = _BLNK__1.nin[l - 1];
L15:
	    ;
	}
    }
/*     SEQUENCE ELEMENTS FOR COMPUTATION.                                SLOP 48 */
/*     FLOW MAY BE ROUTED IN ELEMENT I IF IT HAS BEEN ROUTED IN ALL      SLOP 49 */
/*        UPSTREAM ELEMENTS.                                             SLOP 50 */
    i__1 = _BLNK__1.ne;
    for (_BLNK__1.n = 1; _BLNK__1.n <= i__1; ++_BLNK__1.n) {
	i__ = 1;
L17:
	if (_BLNK__1.ir[i__ - 1] <= 0) {
	    goto L20;
	} else {
	    goto L18;
	}
L18:
	++i__;
	if (i__ - _BLNK__1.ne <= 0) {
	    goto L17;
	} else {
	    goto L30;
	}
L20:
	for (j = 1; j <= 3; ++j) {
	    if (_BLNK__1.nue[i__ + j * 160 - 161] <= 0) {
		goto L25;
	    } else {
		goto L22;
	    }
L22:
	    l = _BLNK__1.inue[i__ + j * 160 - 161];
	    if (_BLNK__1.ir[l - 1] <= 0) {
		goto L18;
	    } else {
		goto L25;
	    }
L25:
	    ;
	}
	_BLNK__1.ir[i__ - 1] = 1;
	_BLNK__1.jr[_BLNK__1.n - 1] = i__;
L30:
	;
    }
    s_wsfe(&io___5);
    e_wsfe();
    i__1 = _BLNK__1.ne;
    for (i__ = 1; i__ <= i__1; ++i__) {
	l = _BLNK__1.jr[i__ - 1];
	nt = _BLNK__1.ntype[i__ - 1];
/* L50: */
	s_wsfe(&io___7);
	do_fio(&c__1, (char *)&_BLNK__1.noe[i__ - 1], (ftnlen)sizeof(integer))
		;
	do_fio(&c__1, (char *)&nt, (ftnlen)sizeof(integer));
	for (j = 1; j <= 4; ++j) {
	    do_fio(&c__1, (char *)&names_1.name__[j + (nt << 2) - 5], (ftnlen)
		    sizeof(integer));
	}
	for (j = 1; j <= 3; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.nue[i__ + j * 160 - 161], (ftnlen)
		    sizeof(integer));
	}
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&_BLNK__1.noe[l - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
	for (j = 1; j <= 3; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.inue[l + j * 160 - 161], (ftnlen)
		    sizeof(integer));
	}
	e_wsfe();
    }
    return 0;
} /* slop_ */

