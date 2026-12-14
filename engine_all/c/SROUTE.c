/* SROUTE.f -- translated by f2c (version 20200916).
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
    real qin[150], bodin[150], susin[150], colin[150], qinst, qoust, qinstl, 
	    qoustl, storl, qouto, storo;
    integer isprin, ipol;
    real depmax, qomax, depth, aterm[11], ao2dt2[11], bdepth[11], bstor[11], 
	    dumstr[11], dumdep[11], volin[150], volout[150], stor, cumin, 
	    cumout, sbod, sss, scol, bodout, susout, colout;
    integer istmod, isttyp, istout;
    real qpump, dstart, dstop, dton, stormx, dtpump, dtmore, storf, aplan, 
	    cland, cstor, cps, ctotal, cpcuyd, cpacre;
    integer lp, jp, lprev, label;
    real detent[150], frac[150];
} stbk_;

#define stbk_1 stbk_

Extern struct {
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

/* Table of constant values */

static integer c__1 = 1;
static integer c__11 = 11;

/* Subroutine */ int sroute_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\002 \002,\002** RESET TERM =\002,f12.5,\002 T"
	    "O ZERO  \002,i10)";
    static char fmt_691[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. ROUTE)\002)";
    static char fmt_692[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. ROUTE)\002)";

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__;
    static real dt2, o2dt2, term;
    static integer kflag;
    static real dumao2[11];
    extern /* Subroutine */ int interp_(real *, real *, integer *, real *, 
	    real *, integer *);
    static real dumtrm[11];

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___9 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___10 = { 0, 6, 0, fmt_692, 0 };


/*                                                                       SROU 16 */
    tblk_1.dt *= 60.f;
/*                                                                       SROU 18 */
/*                   INPUTS ARE  DT, QINST, KDT, STORO,                  SROU 19 */
/*                               QOUTO, ATERM(11), AO2DT2(11)            SROU 20 */
/*                   OUTPUTS ARE QOUST, STORE(150)                       SROU 21 */
/*                   NOTE..  ALL FLOWS ARE IN CFS.                       SROU 22 */
/*                                                                       SROU 23 */
    if (tblk_1.kdt > 1) {
	goto L1000;
    }
/*                                                                       SROU 25 */
/*                   INITIALISE                                          SROU 26 */
/*                                                                       SROU 27 */
    stbk_1.qinstl = 0.f;
    stbk_1.qoustl = stbk_1.qouto;
    stbk_1.storl = stbk_1.storo;
    dt2 = tblk_1.dt / 2.f;
/*                                                                       SROU 32 */
L1000:
    term = (stbk_1.qinstl + stbk_1.qinst) * dt2 - (stbk_1.qoustl * dt2 - 
	    stbk_1.storl);
    if (term >= 0.f) {
	goto L2000;
    }
    s_wsfe(&io___3);
    do_fio(&c__1, (char *)&term, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tblk_1.kdt, (ftnlen)sizeof(integer));
    e_wsfe();
    term = 0.f;
/*                                                                       SROU 39 */
/*                   FIND 'O2DT2' CORRESPONDING TO 'TERM' ABOVE,         SROU 40 */
/*                   BY LINEAR INTERPOLATION.                            SROU 41 */
/*                                                                       SROU 42 */
L2000:
    for (i__ = 1; i__ <= 11; ++i__) {
	dumtrm[i__ - 1] = stbk_1.aterm[i__ - 1];
/* L2050: */
	dumao2[i__ - 1] = stbk_1.ao2dt2[i__ - 1];
    }
/*                                                                       SROU 46 */
    interp_(dumtrm, dumao2, &c__11, &term, &o2dt2, &kflag);
/*                                                                       SROU 48 */
    if (kflag != 0) {
	goto L901;
    }
    stbk_1.stor = term - o2dt2;
    stbk_1.qoust = o2dt2 / dt2;
/* C    WRITE(6,61)                                                       SROU 52 */
/*                                                                       SROU 53 */
/*                   INITIALISE FOR NEXT TIME-STEP                       SROU 54 */
/*                                                                       SROU 55 */
    stbk_1.qinstl = stbk_1.qinst;
    stbk_1.qoustl = stbk_1.qoust;
    stbk_1.storl = stbk_1.stor;
    goto L9999;
/*                                                                       SROU 60 */
/* ---------          ERROR MESSAGES                                      SROU 61 */
/*                                                                       SROU 62 */
L901:
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___9);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       SROU 68 */
L902:
    s_wsfe(&io___10);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       SROU 73 */
L9999:
    tblk_1.dt /= 60.f;
    return 0;
} /* sroute_ */

