/* TSROUT.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int tsrout_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\002 \002,\002** RESET TERM =\002,f12.5,\002 T"
	    "O ZERO  \002,i10)";
    static char fmt_691[] = "(\0020 *** TERMINATE - INPUT TO TINTRP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. ROUTE)\002)";
    static char fmt_692[] = "(\0020 *** TERMINATE - INPUT TO TINTRP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. ROUTE)\002)";

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer ii;
    static real dt2;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)
    static real o2dt2, term;
    static integer kflag;
    static real dumao2[11], dumtrm[11];
    extern /* Subroutine */ int tintrp_(real *, real *, integer *, real *, 
	    real *, integer *);

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_692, 0 };


/*                                                                       TSRO 27X */
/*                                                                       TSRO 31 */
/*                                                                       TSRO 32 */
/*                           ONLY WORKS FOR ONE UNIT (KSTOR) AT A TIME   TSRO 33 */
/*                   INPUTS ARE  DT, QINST, KSTOR, KTSTEP, STORO( 2),    TSRO 34 */
/*                               QOUTO( 2), ATERM( 2,11), AO2DT2( 2,11)  TSRO 35 */
/*                   OUTPUTS ARE QOUST, STORE(100)                       TSRO 36 */
/*                   NOTE..  ALL FLOWS ARE IN CFS.                       TSRO 37 */
/*                                                                       TSRO 38 */
    if (_BLNK__1.ktstep > 1) {
	goto L1000;
    }
/*                                                                       TSRO 40 */
/*                   INITIALISE                                          TSRO 41 */
/*                                                                       TSRO 42 */
    _BLNK__1.qinstl[_BLNK__1.kstor - 1] = 0.f;
    _BLNK__1.qoustl[_BLNK__1.kstor - 1] = _BLNK__1.qouto[_BLNK__1.kstor - 1];
    _BLNK__1.storl[_BLNK__1.kstor - 1] = _BLNK__1.storo[_BLNK__1.kstor - 1];
    dt2 = _BLNK__1.dt / 2.f;
/*                                                                       TSRO 47 */
L1000:
    term = (_BLNK__1.qinstl[_BLNK__1.kstor - 1] + _BLNK__1.qinst) * dt2 - (
	    _BLNK__1.qoustl[_BLNK__1.kstor - 1] * dt2 - _BLNK__1.storl[
	    _BLNK__1.kstor - 1]);
    if (term >= 0.f) {
	goto L2000;
    }
    s_wsfe(&io___5);
    do_fio(&c__1, (char *)&term, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.ktstep, (ftnlen)sizeof(integer));
    e_wsfe();
    term = 0.f;
/*                                                                       TSRO 54 */
/*                   FIND 'O2DT2' CORRESPONDING TO 'TERM' ABOVE,         TSRO 55 */
/*                   BY LINEAR  INTRPOLATION.                            TSRO 56 */
/*                                                                       TSRO 57 */
L2000:
    for (ii = 1; ii <= 11; ++ii) {
	dumtrm[ii - 1] = _BLNK__1.aterm[_BLNK__1.kstor + (ii << 1) - 3];
/* L2050: */
	dumao2[ii - 1] = _BLNK__1.ao2dt2[_BLNK__1.kstor + (ii << 1) - 3];
    }
/*                                                                       TSRO 61 */
    tintrp_(dumtrm, dumao2, &c__11, &term, &o2dt2, &kflag);
/*                                                                       TSRO 63 */
    if (kflag != 0) {
	goto L901;
    }
    _BLNK__1.stor = term - o2dt2;
    _BLNK__1.qoust = o2dt2 / dt2;
/* C    WRITE(6,61)                                                       TSRO 67 */
    if (_BLNK__1.istout[_BLNK__1.kstor - 1] != 9) {
	goto L2200;
    }
/*                                                                       TSRO 69 */
/*                   COMPUTE OUTFLOW THROUGH ORIFICE.                    TSRO 70 */
/*                                                                       TSRO 71 */
    for (ii = 1; ii <= 11; ++ii) {
/* L2100: */
	dumao2[ii - 1] = _BLNK__1.out1[_BLNK__1.kstor + ii * 10 - 11];
    }
    tintrp_(dumtrm, dumao2, &c__11, &term, &o2dt2, &kflag);
    if (kflag != 0) {
	goto L901;
    }
    qo1[_BLNK__1.m - 1] = o2dt2 / dt2;
    qo2[_BLNK__1.m - 1] = _BLNK__1.qoust - qo1[_BLNK__1.m - 1];
/*                                                                       TSRO 78 */
/*                   INITIALISE FOR NEXT TIME-STEP                       TSRO 79 */
/*                                                                       TSRO 80 */
L2200:
    _BLNK__1.qinstl[_BLNK__1.kstor - 1] = _BLNK__1.qinst;
    _BLNK__1.qoustl[_BLNK__1.kstor - 1] = _BLNK__1.qoust;
    _BLNK__1.storl[_BLNK__1.kstor - 1] = _BLNK__1.stor;
    goto L9999;
/*                                                                       TSRO 85 */
/* ---------          ERROR MESSAGES                                      TSRO 86 */
/*                                                                       TSRO 87 */
L901:
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___11);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSRO 93 */
L902:
    s_wsfe(&io___12);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSRO 98 */
L9999:
    return 0;
} /* tsrout_ */

#undef qo2
#undef qo1


