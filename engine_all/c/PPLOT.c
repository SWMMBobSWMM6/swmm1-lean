/* PPLOT.f -- translated by f2c (version 20200916).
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
    real title[18], xlab[11], ylab[6], horiz[20], vert[42]	/* was [7][6] 
	    */;
    integer it;
} lab_;

#define lab_1 lab_

/* Table of constant values */

static integer c__18 = 18;
static integer c__1 = 1;
static integer c__11 = 11;
static integer c__20 = 20;

/* Subroutine */ int pplot_(integer *ix, integer *iy, integer *k, integer *
	nct)
{
    /* Initialized data */

    static struct {
	char e_1[36];
	real e_2;
	} equiv_16 = { "****++++''''XXXX....2222    IIII----", 0.f };

#define sym ((real *)&equiv_16)


    /* Format strings */
    static char fmt_103[] = "(\0021\002,20x,18a4,i6/)";
    static char fmt_101[] = "(\002 \002,f16.3,1x,101a1)";
    static char fmt_107[] = "(\002 \002,1pe16.2,1x,101a1)";
    static char fmt_108[] = "(3x,3a4,3x,101a1)";
    static char fmt_106[] = "(3x,2a4,7x,101a1)";
    static char fmt_100[] = "(18x,101a1)";
    static char fmt_102[] = "(\002 \002,f19.1,10f10.1)";
    static char fmt_105[] = "(/30x,20a4)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static real a[5151]	/* was [51][101] */;
    static integer i__, j, ii, jj;

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 6, 0, fmt_103, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_101, 0 };
    static cilist io___8 = { 0, 6, 0, fmt_107, 0 };
    static cilist io___10 = { 0, 6, 0, fmt_108, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_106, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_106, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_100, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_102, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_105, 0 };


    if ((i__1 = *k - 99) < 0) {
	goto L200;
    } else if (i__1 == 0) {
	goto L220;
    } else {
	goto L230;
    }
L200:
    a[51 - *iy + (*ix + 1) * 51 - 52] = sym[*k - 1];
    return 0;
L220:
    i__ = 0;
    s_wsfe(&io___4);
    do_fio(&c__18, (char *)&lab_1.title[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&(*nct), (ftnlen)sizeof(integer));
    e_wsfe();
    for (ii = 1; ii <= 6; ++ii) {
	++i__;
	if (lab_1.ylab[0] <= 1e5f) {
	    s_wsfe(&io___6);
	    do_fio(&c__1, (char *)&lab_1.ylab[ii - 1], (ftnlen)sizeof(real));
	    for (j = 1; j <= 101; ++j) {
		do_fio(&c__1, (char *)&a[i__ + j * 51 - 52], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	}
	if (lab_1.ylab[0] > 1e5f) {
	    s_wsfe(&io___8);
	    do_fio(&c__1, (char *)&lab_1.ylab[ii - 1], (ftnlen)sizeof(real));
	    for (j = 1; j <= 101; ++j) {
		do_fio(&c__1, (char *)&a[i__ + j * 51 - 52], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	}
	if (ii == 6) {
	    goto L228;
	}
	for (jj = 1; jj <= 9; ++jj) {
	    ++i__;
	    if (i__ != 28) {
		goto L221;
	    }
	    s_wsfe(&io___10);
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 3], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 2], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 1], (ftnlen)
		    sizeof(real));
	    for (j = 1; j <= 101; ++j) {
		do_fio(&c__1, (char *)&a[i__ + j * 51 - 52], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	    goto L224;
L221:
	    if (i__ != 24) {
		goto L222;
	    }
	    s_wsfe(&io___11);
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 7], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 6], (ftnlen)
		    sizeof(real));
	    for (j = 1; j <= 101; ++j) {
		do_fio(&c__1, (char *)&a[i__ + j * 51 - 52], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	    goto L224;
L222:
	    if (i__ != 26) {
		goto L223;
	    }
	    s_wsfe(&io___12);
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 5], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&lab_1.vert[lab_1.it * 7 - 4], (ftnlen)
		    sizeof(real));
	    for (j = 1; j <= 101; ++j) {
		do_fio(&c__1, (char *)&a[i__ + j * 51 - 52], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	    goto L224;
L223:
	    s_wsfe(&io___13);
	    for (j = 1; j <= 101; ++j) {
		do_fio(&c__1, (char *)&a[i__ + j * 51 - 52], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
L224:
	    ;
	}
/* L225: */
    }
L228:
    s_wsfe(&io___14);
    do_fio(&c__11, (char *)&lab_1.xlab[0], (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___15);
    do_fio(&c__20, (char *)&lab_1.horiz[0], (ftnlen)sizeof(real));
    e_wsfe();
L230:
    for (i__ = 1; i__ <= 50; ++i__) {
	for (j = 1; j <= 101; ++j) {
/* L240: */
	    a[i__ + j * 51 - 52] = sym[6];
	}
	a[i__ - 1] = sym[7];
/* L250: */
    }
    for (j = 1; j <= 101; ++j) {
/* L260: */
	a[j * 51 - 1] = sym[8];
    }
    for (i__ = 1; i__ <= 101; i__ += 10) {
/* L270: */
	a[i__ * 51 - 1] = sym[7];
    }
    for (i__ = 11; i__ <= 41; i__ += 10) {
	a[i__ - 1] = sym[8];
/* L290: */
    }
    return 0;
} /* pplot_ */

#undef sym


