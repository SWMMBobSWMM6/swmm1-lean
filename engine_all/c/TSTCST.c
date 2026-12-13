/* TSTCST.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int tstcst_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0021\002,10x,\002SUMMARY OF STORAGE AND COSTS"
	    " FOR UNIT NO.\002,i3,/)";
    static char fmt_602[] = "(\0020\002,15x,\002NO. TIMESTEPS PUMPED AFTER S"
	    "TORM, TO EMPTY, =\002,f12.2,/,\002 \002,15x,\002TOTAL NO. TIMEST"
	    "EPS OUTFLOW WAS PUMPED      =\002,f12.2)";
    static char fmt_603[] = "(\002 \002,15x,\002PLAN AREA OF RESERVOIR (LAND"
	    " REQUIREMENT)   =\002,f12.2,\002 SQ.FT.\002,/,\002 \002,15x,\002"
	    "MAX. STORAGE VOLUME USED (CONSTRUC. REQT.)  =\002,f12.2,\002 CU."
	    "FT.\002,/,\0020\002,15x,\002COST OF LAND, AT $\002,f7.0,\002/ACR"
	    "E . . . . . .= $\002,f12.2,/,\002 \002,15x,\002COST OF RESERVOIR"
	    ", AT $\002,f5.2,\002 /CU.YD. . . .= $\002,f12.2,/,\002 \002,15x"
	    ",\002COST OF PUMP STN. & SPECIAL STRUCTURES . .= $\002,f12.2,/"
	    ",\0020\002,15x,\002TOTAL COST\002,32x,\002= $\002,f12.2)";
    static char fmt_691[] = "(\0020 *** ISTOUT =\002,i3,\002, IN RESERVOIR N"
	    "O.\002,i4,\002, IS OF A TYPE NOT PRESENTLY MODELED\002)";
    static char fmt_692[] = "(\0020\002,10x,\002***  UNIT FLOODED, SO SUMMAR"
	    "Y IS INVALID\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer k;
#define qo1 ((real *)&_BLNK__1 + 3200)
#define qo2 ((real *)&_BLNK__1 + 3360)

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___5 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___8 = { 0, 6, 0, fmt_692, 0 };


/*                                                                       TSTC 27X */
/*                                                                       TSTC 30 */
    i__1 = _BLNK__1.nstor;
    for (_BLNK__1.kstor = 1; _BLNK__1.kstor <= i__1; ++_BLNK__1.kstor) {
	if (_BLNK__1.icost[_BLNK__1.kstor - 1] < 1) {
	    goto L9000;
	}
/*                                                                       TSTC 33 */
	s_wsfe(&io___3);
	do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
	e_wsfe();
	if (_BLNK__1.iflood[_BLNK__1.kstor - 1] == 1) {
	    goto L902;
	}
/*                                                                       TSTC 37 */
	_BLNK__1.cland[_BLNK__1.kstor - 1] = _BLNK__1.cpacre[_BLNK__1.kstor - 
		1] * _BLNK__1.aplan[_BLNK__1.kstor - 1] / 43560.f;
	_BLNK__1.cstor[_BLNK__1.kstor - 1] = _BLNK__1.cpcuyd[_BLNK__1.kstor - 
		1] * _BLNK__1.stormx[_BLNK__1.kstor - 1] / 27.f;
	_BLNK__1.ctotal[_BLNK__1.kstor - 1] = _BLNK__1.cland[_BLNK__1.kstor - 
		1] + _BLNK__1.cstor[_BLNK__1.kstor - 1] + _BLNK__1.cps[
		_BLNK__1.kstor - 1];
/*                                                                       TSTC 41 */
/*                   BRANCH TO OUTLET TYPE (ISTOUT)                      TSTC 42 */
/*                                                                       TSTC 43 */
	k = _BLNK__1.istout[_BLNK__1.kstor - 1];
	switch (k) {
	    case 1:  goto L8000;
	    case 2:  goto L8000;
	    case 3:  goto L901;
	    case 4:  goto L901;
	    case 5:  goto L4600;
	    case 6:  goto L4600;
	    case 7:  goto L901;
	    case 8:  goto L901;
	}
/*                                                                       TSTC 46 */
/* ------------------ COMPUTE AND PRINT STORAGE UNIT COSTS ---------------TSTC 47 */
/*                                                                       TSTC 48 */
/*                   F) OUTLET BY EXISTING PUMPS                         TSTC 49 */
/*                                                                       TSTC 50 */
/*                   FOLLOWING IS TEMPORARY, DOWN TO 8000                TSTC 51 */
/*                                                                       TSTC 52 */
L4600:
	_BLNK__1.dtmore[_BLNK__1.kstor - 1] = _BLNK__1.storf[_BLNK__1.kstor - 
		1] / (_BLNK__1.qpump[_BLNK__1.kstor - 1] * _BLNK__1.dt);
	_BLNK__1.dtpump[_BLNK__1.kstor - 1] = _BLNK__1.dton[_BLNK__1.kstor - 
		1] - 1.f + _BLNK__1.dtmore[_BLNK__1.kstor - 1];
	s_wsfe(&io___5);
	do_fio(&c__1, (char *)&_BLNK__1.dtmore[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.dtpump[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
/*                                                                       TSTC 60 */
/*                   Z) ALL OUTLETS                                      TSTC 61 */
/*                                                                       TSTC 62 */
L8000:
	s_wsfe(&io___6);
	do_fio(&c__1, (char *)&_BLNK__1.aplan[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.stormx[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cpacre[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cland[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cpcuyd[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cstor[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.cps[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&_BLNK__1.ctotal[_BLNK__1.kstor - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
/*                                                                       TSTC 78 */
L9000:
	;
    }
    goto L9999;
/*                                                                       TSTC 81 */
/* ------------------ ERROR MESSAGES -------------------------------------TSTC 82 */
/*                                                                       TSTC 83 */
/*                                                                       TSTC 84 */
L901:
    s_wsfe(&io___7);
    do_fio(&c__1, (char *)&_BLNK__1.istout[_BLNK__1.kstor - 1], (ftnlen)
	    sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.kstor, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       TSTC 89 */
L902:
    s_wsfe(&io___8);
    e_wsfe();
/*                                                                       TSTC 92 */
L9999:
    return 0;
} /* tstcst_ */

#undef qo2
#undef qo1


