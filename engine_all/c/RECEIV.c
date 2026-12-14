/* RECEIV.f -- translated by f2c (version 20200916).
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
    integer incnt, ioutct, jin[10], jout[10], nscrat[5];
} tapes_;

#define tapes_1 tapes_

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int receiv_(void)
{
    /* Initialized data */

    static struct {
	char e_1[8];
	real e_2;
	} equiv_9 = { "QUANTITY", 0.f };

#define quan ((real *)&equiv_9)

    static struct {
	char e_1[8];
	real e_2;
	} equiv_10 = { "QUALITY ", 0.f };

#define qual ((real *)&equiv_10)


    /* Format strings */
    static char fmt_100[] = "(4a4,i4)";
    static char fmt_500[] = "(\0020RECEIVING SIMULATION COMPLETED\002)";

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void);

    /* Local variables */
    static integer i__, n5, n6;
    static real aname[4];
    extern /* Subroutine */ int swqual_(void), swflow_(void);

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 0, 0, fmt_100, 0 };
    static cilist io___8 = { 0, 0, 0, fmt_500, 0 };


    n5 = 5;
    n6 = 6;
    ++tapes_1.incnt;
    io___5.ciunit = n5;
    s_rsfe(&io___5);
    for (i__ = 1; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&aname[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
    if (aname[0] == quan[0] && aname[1] == quan[1]) {
	goto L200;
    }
L150:
    if (aname[2] == qual[0] && aname[3] == qual[1]) {
	goto L300;
    }
    goto L400;
L200:
    swflow_();
    goto L150;
L300:
    swqual_();
L400:
    io___8.ciunit = n6;
    s_wsfe(&io___8);
    e_wsfe();
    return 0;
} /* receiv_ */

#undef qual
#undef quan


