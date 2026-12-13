/* MAIN.f -- translated by f2c (version 20200916).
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

Extern struct {
    real cname[2];
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__10 = 10;
static integer c__1 = 1;
static integer c__4 = 4;
static integer c__2 = 2;

/*                                       STORMWATER MAIN PROGRAM         MAIN  1 */
/*                                                                       MAIN  2 */
/* Main program */ int MAIN__(void)
{
    /* Initialized data */

    static struct {
	char e_1[48];
	real e_2;
	} equiv_30 = { "WATETRANRECEENDPSTORGRAPRSHESPORIVINROGRAGE H   ", 
		0.f };

#define pname ((real *)&equiv_30)


    /* Format strings */
    static char fmt_399[] = "(10a4)";
    static char fmt_400[] = "(i5,f10.1,f10.2,i5,f10.1,i5,f10.1)";
    static char fmt_401[] = "(\0021\002/////26x,\002FEDERAL WATER QUALITY AD"
	    "MINISTRATION\002,10x,\002CONTRACTS 14-12-501\002/26x,\002STORMWA"
	    "TER MANAGEMENT PROJECT\002,27x,\00214-12-502\002,/82x,\00214-12-"
	    "503\002///26x,\002METCALF & EDDY, INC\002//26x,\002WATER RESOURC"
	    "ES ENGINEERS, INC\002//26x,\002UNIVERSITY OF\002,\002 FLORIDA"
	    "\002////31x,\002DEMONSTRATION SERIES NO.\002,i3/\0020\002,30x,10"
	    "a4/31x,\002COMBINED SEWER AREA OF\002,f8.2,\002ACRES\002/31x,"
	    "\002AVERAGE DAILY DRY WEATHER FLOW =\002,f8.2,\002CFS\002/31x,i2,"
	    "\002-YEAR DESIGN FLOW =\002,f10.2,\002CFS\002/31x,\002AVAILABLE "
	    "MAX. TRUNK CAPACITY =\002,f10.2,\002CFS\002//31x,\002STORMS STUD"
	    "IED:          TOTAL RAINFALL, INCHES\002)";
    static char fmt_402[] = "(4a4,4a4)";
    static char fmt_403[] = "(30x,4a4,16x,4a4)";
    static char fmt_106[] = "(\0021\002,2a4)";
    static char fmt_100[] = "(20i4)";
    static char fmt_108[] = "(\0020  TAPE ASSIGNMENTS\002/(10i10))";
    static char fmt_102[] = "(20a4)";
    static char fmt_110[] = "(\0020  CORRECT CNAME NOT FOUND - - \002,2a4)";
    static char fmt_104[] = "(\0021   STORMWATER SIMULATION ENDED\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, j, n5, n6;
    static real rain[4], addwf, acres;
    extern /* Subroutine */ int graph_(integer *), trans_(void);
    static real storm[4], title1[10], desflo;
    extern /* Subroutine */ int receiv_(void), runoff_(void), storag_(void);
    static integer ndesyr, nserys;
    static real qtrunk;
    static integer nstrms;

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 5, 0, fmt_399, 0 };
    static cilist io___6 = { 0, 5, 0, fmt_400, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_401, 0 };
    static cilist io___16 = { 0, 5, 0, fmt_402, 0 };
    static cilist io___19 = { 0, 6, 0, fmt_403, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_106, 0 };
    static cilist io___21 = { 0, 0, 0, fmt_100, 0 };
    static cilist io___22 = { 0, 0, 0, fmt_108, 0 };
    static cilist io___23 = { 0, 0, 0, fmt_100, 0 };
    static cilist io___25 = { 0, 0, 0, fmt_108, 0 };
    static cilist io___26 = { 0, 0, 0, fmt_102, 0 };
    static cilist io___27 = { 0, 0, 0, fmt_106, 0 };
    static cilist io___28 = { 0, 0, 0, fmt_110, 0 };
    static cilist io___29 = { 0, 0, 0, fmt_104, 0 };


    n5 = 5;
    n6 = 6;
    tapes_1.incnt = 0;
    tapes_1.ioutct = 0;
    s_rsfe(&io___4);
    do_fio(&c__10, (char *)&title1[0], (ftnlen)sizeof(real));
    e_rsfe();
    s_rsfe(&io___6);
    do_fio(&c__1, (char *)&nserys, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&acres, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&addwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ndesyr, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&desflo, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nstrms, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&qtrunk, (ftnlen)sizeof(real));
    e_rsfe();
    s_wsfe(&io___14);
    do_fio(&c__1, (char *)&nserys, (ftnlen)sizeof(integer));
    do_fio(&c__10, (char *)&title1[0], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&acres, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&addwf, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ndesyr, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&desflo, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&qtrunk, (ftnlen)sizeof(real));
    e_wsfe();
    i__1 = nstrms;
    for (j = 1; j <= i__1; ++j) {
	s_rsfe(&io___16);
	do_fio(&c__4, (char *)&storm[0], (ftnlen)sizeof(real));
	do_fio(&c__4, (char *)&rain[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_wsfe(&io___19);
	do_fio(&c__4, (char *)&storm[0], (ftnlen)sizeof(real));
	do_fio(&c__4, (char *)&rain[0], (ftnlen)sizeof(real));
	e_wsfe();
/* L500: */
    }
    s_wsfe(&io___20);
    e_wsfe();
    io___21.ciunit = n5;
    s_rsfe(&io___21);
    for (j = 1; j <= 10; ++j) {
	do_fio(&c__1, (char *)&tapes_1.jin[j - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&tapes_1.jout[j - 1], (ftnlen)sizeof(integer));
    }
    e_rsfe();
    io___22.ciunit = n6;
    s_wsfe(&io___22);
    do_fio(&c__10, (char *)&tapes_1.jin[0], (ftnlen)sizeof(integer));
    do_fio(&c__10, (char *)&tapes_1.jout[0], (ftnlen)sizeof(integer));
    e_wsfe();
    io___23.ciunit = n5;
    s_rsfe(&io___23);
    for (i__ = 1; i__ <= 5; ++i__) {
	do_fio(&c__1, (char *)&tapes_1.nscrat[i__ - 1], (ftnlen)sizeof(
		integer));
    }
    e_rsfe();
    io___25.ciunit = n6;
    s_wsfe(&io___25);
    for (i__ = 1; i__ <= 5; ++i__) {
	do_fio(&c__1, (char *)&tapes_1.nscrat[i__ - 1], (ftnlen)sizeof(
		integer));
    }
    e_wsfe();
L220:
    io___26.ciunit = n5;
    s_rsfe(&io___26);
    do_fio(&c__2, (char *)&_BLNK__1.cname[0], (ftnlen)sizeof(real));
    e_rsfe();
    io___27.ciunit = n6;
    s_wsfe(&io___27);
    do_fio(&c__2, (char *)&_BLNK__1.cname[0], (ftnlen)sizeof(real));
    e_wsfe();
    for (i__ = 1; i__ <= 6; ++i__) {
	if (_BLNK__1.cname[0] != pname[i__ - 1] || _BLNK__1.cname[1] != pname[
		i__ + 5]) {
	    goto L240;
	}
	switch (i__) {
	    case 1:  goto L260;
	    case 2:  goto L280;
	    case 3:  goto L300;
	    case 4:  goto L340;
	    case 5:  goto L360;
	    case 6:  goto L380;
	}
L240:
	;
    }
    io___28.ciunit = n6;
    s_wsfe(&io___28);
    do_fio(&c__2, (char *)&_BLNK__1.cname[0], (ftnlen)sizeof(real));
    e_wsfe();
    s_stop("1000", (ftnlen)4);
L260:
    runoff_();
    goto L220;
L280:
    trans_();
    goto L220;
L300:
    receiv_();
    goto L220;
L340:
    io___29.ciunit = n6;
    s_wsfe(&io___29);
    e_wsfe();
    s_stop("", (ftnlen)0);
L360:
    storag_();
    goto L220;
L380:
    graph_(&c__1);
    goto L220;
} /* MAIN__ */

#undef pname


