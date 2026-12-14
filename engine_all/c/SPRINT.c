/* SPRINT.f -- translated by f2c (version 20200916).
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
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

Extern struct {
    real qqarr[150], bdarr[150];
} blk2_;

#define blk2_1 blk2_

Extern struct {
    integer js, jns, npoll;
    real ssarr[150], coarr[150], poll[4000]	/* was [160][5][5] */, qo[800]
	    	/* was [160][5] */;
} blk3_;

#define blk3_1 blk3_

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int sprint_(void)
{
    /* Format strings */
    static char fmt_921[] = "(\0021\002,/,\002 \002,50x,\002INLET HYDROGRAPH"
	    " - CFS\002)";
    static char fmt_911[] = "(\002 EXTERNAL\002/\002 ELEMENT    TIME STEP"
	    "\002/\002 NUMBER\002,3x,10(i6,4x))";
    static char fmt_912[] = "(\0020\002,i6,4x,10f10.3,/\002 \002,(10x,10f10."
	    "3))";
    static char fmt_922[] = "(\0020\002,/,\002 \002,52x,\002INLET POLLUTOGRA"
	    "PHS\002)";
    static char fmt_960[] = "(\0020\002,50x,\002*** BOD IN LB/MIN ***\002)";
    static char fmt_961[] = "(\0020\002,44x,\002** SUSPENDED SOLIDS IN LB/MI"
	    "N **\002)";
    static char fmt_963[] = "(\0020\002,46x,\002*** COLIFORMS IN MPN/MIN **"
	    "*\002)";
    static char fmt_967[] = "(\0020\002,i6,4x,1p10e10.2,/,\002 \002,(10x,10e"
	    "10.2))";
    static char fmt_923[] = "(\0020\002,/,\002 \002,45x,\002TREATED OUTFLOW "
	    "HYDROGRAPH - CFS\002)";
    static char fmt_924[] = "(\0020\002,/,\002 \002,46x,\002TREATED OUTFLOW "
	    "POLLUTOGRAPHS\002)";
    static char fmt_968[] = "(\0020\002,50x,\002*** BOD IN MG/L ***\002)";
    static char fmt_969[] = "(\0020\002,44x,\002*** SUSPENDED SOLIDS IN MG/L"
	    " ***\002)";
    static char fmt_966[] = "(\0020\002,45x,\002***COLIFORMS IN MPN/100ML "
	    "***\002)";

    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static integer i__, k;
    static real dum[150];

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 6, 0, fmt_921, 0 };
    static cilist io___2 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___5 = { 0, 6, 0, fmt_922, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___8 = { 0, 6, 0, fmt_960, 0 };
    static cilist io___10 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_961, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_963, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_967, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_923, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___17 = { 0, 6, 0, fmt_924, 0 };
    static cilist io___18 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___19 = { 0, 6, 0, fmt_960, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_961, 0 };
    static cilist io___21 = { 0, 6, 0, fmt_963, 0 };
    static cilist io___22 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_967, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_924, 0 };
    static cilist io___25 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_968, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_969, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_966, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_967, 0 };


/*                  COPIED BY EJF FROM RUN.AND.TRAN OF 17 AUG 70         SPRI  2 */
/*                   PRINT INFLOWS                                       SPRI  8 */
    s_wsfe(&io___1);
    e_wsfe();
    s_wsfe(&io___2);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    s_wsfe(&io___4);
    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
    i__1 = tblk_1.ndt;
    for (tblk_1.kdt = 1; tblk_1.kdt <= i__1; ++tblk_1.kdt) {
	do_fio(&c__1, (char *)&blk2_1.qqarr[tblk_1.kdt - 1], (ftnlen)sizeof(
		real));
    }
    e_wsfe();
    s_wsfe(&io___5);
    e_wsfe();
    s_wsfe(&io___6);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__1 = blk3_1.npoll;
    for (k = 1; k <= i__1; ++k) {
	switch (k) {
	    case 1:  goto L30;
	    case 2:  goto L33;
	    case 3:  goto L36;
	}
L30:
	s_wsfe(&io___8);
	e_wsfe();
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
/* L31: */
	    dum[tblk_1.kdt - 1] = blk2_1.bdarr[tblk_1.kdt - 1] / tblk_1.dt;
	}
L32:
	s_wsfe(&io___10);
	do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
	    do_fio(&c__1, (char *)&dum[tblk_1.kdt - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
	goto L217;
L33:
	s_wsfe(&io___11);
	e_wsfe();
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
/* L34: */
	    dum[tblk_1.kdt - 1] = blk3_1.ssarr[tblk_1.kdt - 1] / tblk_1.dt;
	}
	goto L32;
L36:
	s_wsfe(&io___12);
	e_wsfe();
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
/* L37: */
	    dum[tblk_1.kdt - 1] = blk3_1.coarr[tblk_1.kdt - 1] / tblk_1.dt;
	}
	s_wsfe(&io___13);
	do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
	    do_fio(&c__1, (char *)&dum[tblk_1.kdt - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
L217:
	;
    }
/*                   PRINT OUTFLOWS                                      SPRI 30 */
/* L29: */
    s_wsfe(&io___14);
    e_wsfe();
    s_wsfe(&io___15);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    s_wsfe(&io___16);
    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
    i__1 = tblk_1.ndt;
    for (tblk_1.kdt = 1; tblk_1.kdt <= i__1; ++tblk_1.kdt) {
	do_fio(&c__1, (char *)&blk3_1.qo[tblk_1.kdt + blk3_1.js * 160 - 161], 
		(ftnlen)sizeof(real));
    }
    e_wsfe();
/* L300: */
    s_wsfe(&io___17);
    e_wsfe();
    s_wsfe(&io___18);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__1 = blk3_1.npoll;
    for (k = 1; k <= i__1; ++k) {
	switch (k) {
	    case 1:  goto L40;
	    case 2:  goto L42;
	    case 3:  goto L46;
	}
L40:
	s_wsfe(&io___19);
	e_wsfe();
	goto L161;
L42:
	s_wsfe(&io___20);
	e_wsfe();
	goto L161;
L46:
	s_wsfe(&io___21);
	e_wsfe();
L161:
	if (k != 3) {
	    s_wsfe(&io___22);
	    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
	    i__2 = tblk_1.ndt;
	    for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
		do_fio(&c__1, (char *)&blk3_1.poll[tblk_1.kdt + (k + 
			blk3_1.js * 5) * 160 - 961], (ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
	if (k == 3) {
	    s_wsfe(&io___23);
	    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
	    i__2 = tblk_1.ndt;
	    for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
		do_fio(&c__1, (char *)&blk3_1.poll[tblk_1.kdt + (k + 
			blk3_1.js * 5) * 160 - 961], (ftnlen)sizeof(real));
	    }
	    e_wsfe();
	}
/* L219: */
    }
/*                    FIND TOTAL OUTPUT OF SS AND BOD IN POUNDS          SPRI 47 */
/* C    TSSOUT=0.0                                                        SPRI 48 */
/* C    TBODOT=0.0                                                        SPRI 49 */
/* C    DO 1000 J=1,NDT                                                   SPRI 50 */
/* C    TSSOUT=TSSOUT+OUT2(NNPE,J,2)*DT/60.                               SPRI 51 */
/* C    TBODOT=TBODOT+OUT2(NNPE,J,1)*DT/60.                               SPRI 52 */
/* 1000 CONTINUE                                                          SPRI 53 */
    s_wsfe(&io___24);
    e_wsfe();
    s_wsfe(&io___25);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__1 = blk3_1.npoll;
    for (k = 1; k <= i__1; ++k) {
	switch (k) {
	    case 1:  goto L50;
	    case 2:  goto L52;
	    case 3:  goto L56;
	}
L50:
	s_wsfe(&io___26);
	e_wsfe();
	goto L234;
L52:
	s_wsfe(&io___27);
	e_wsfe();
	goto L234;
L56:
	s_wsfe(&io___28);
	e_wsfe();
L234:
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
	    if (blk3_1.qo[tblk_1.kdt + blk3_1.js * 160 - 161] == 0.f) {
		goto L237;
	    }
	    if (k != 3) {
		dum[tblk_1.kdt - 1] = blk3_1.poll[tblk_1.kdt + (k + blk3_1.js 
			* 5) * 160 - 961] * 267.5f / blk3_1.qo[tblk_1.kdt + 
			blk3_1.js * 160 - 161];
	    }
	    if (k == 3) {
		dum[tblk_1.kdt - 1] = blk3_1.poll[tblk_1.kdt + (k + blk3_1.js 
			* 5) * 160 - 961] / (blk3_1.qo[tblk_1.kdt + blk3_1.js 
			* 160 - 161] * 17040.f);
	    }
	    goto L238;
L237:
	    dum[tblk_1.kdt - 1] = 0.f;
L238:
/* L235: */
	    ;
	}
	if (k != 3) {
	    s_wsfe(&io___29);
	    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
	    i__2 = tblk_1.ndt;
	    for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
		do_fio(&c__1, (char *)&dum[tblk_1.kdt - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	}
	if (k == 3) {
	    s_wsfe(&io___30);
	    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
	    i__2 = tblk_1.ndt;
	    for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
		do_fio(&c__1, (char *)&dum[tblk_1.kdt - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	}
/* L236: */
    }
/* C    WRITE(06,965) JNS,TSSOUT,JNS,TBODOT                               SPRI 75 */
/* C965 FORMAT('1'/'0',5X,'TOTAL POUNDS OF SUSPENDED SOLIDS OUTPUT FROM ELSPRI 76 */
/* C   *EMENT ',I4,' =',F10.2//' ',5X,'TOTAL POUNDS OF FIVE-DAY BOD OUTPUTSPRI 77 */
/* C   * FROM ELEMENT ',I4,' =',F10.2////)                                SPRI 78 */
/* L311: */
    return 0;
} /* sprint_ */

