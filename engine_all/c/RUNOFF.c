/* RUNOFF.f -- translated by f2c (version 20200916).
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

static integer c__0 = 0;

/* Subroutine */ int runoff_(void)
{
    /* Format strings */
    static char fmt_102[] = "(\0021    ENTRY MADE TO RUNOFF MODEL\002)";

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void);

    /* Local variables */
    extern /* Subroutine */ int graph_(integer *), hydro_(void), sfqual_(void)
	    ;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 6, 0, fmt_102, 0 };


/*                                                                       RUNO  3 */
    s_wsfe(&io___1);
    e_wsfe();
    ++tapes_1.incnt;
    ++tapes_1.ioutct;
    hydro_();
    graph_(&c__0);
    sfqual_();
    return 0;
} /* runoff_ */

