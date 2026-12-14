/* PRINT.f -- translated by f2c (version 20200916).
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

Extern struct {
    real out2[8000]	/* was [10][200][4] */, pp[4];
} xx_;

#define xx_1 xx_

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int print_(void)
{
    /* Format strings */
    static char fmt_921[] = "(//43x,\002SELECTED INLET HYDROGRAPHS - CFS\002)"
	    ;
    static char fmt_911[] = "(\002 EXTERNAL\002/\002 ELEMENT    TIME STEP"
	    "\002/\002 NUMBER\002,3x,10(i6,4x))";
    static char fmt_912[] = "(/i6,4x,10f10.3,/,(10x,10f10.3))";
    static char fmt_922[] = "(//43x,\002SELECTED INLET POLLUTOGRAPHS        "
	    "   \002)";
    static char fmt_960[] = "(\0020\002,40x,\002*** BOD IN LBS/MIN ***\002)";
    static char fmt_961[] = "(\0020\002,40x,\002** SUSPENDED SOLIDS IN LBS/M"
	    "IN **\002)";
    static char fmt_962[] = "(\0020\002,40x,\002*** DO ***\002)";
    static char fmt_963[] = "(\0020\002,40x,\002*** COLIFORM IN MPN/MIN **"
	    "*\002)";
    static char fmt_967[] = "(/i6,4x,1p10e10.2,/,(10x,10e10.2))";
    static char fmt_923[] = "(//42x,\002SELECTED OUTFLOW HYDROGRAPHS - CF"
	    "S\002)";
    static char fmt_924[] = "(//42x,\002SELECTED OUTFLOW POLLUTOGRAPHS      "
	    "     \002)";
    static char fmt_964[] = "(//42x,\002SELECTED OUTFLOW POLLUTOGRAPHS      "
	    "     \002)";
    static char fmt_968[] = "(\0020\002,40x,\002*** BOD IN MG/L ****\002)";
    static char fmt_969[] = "(\0020\002,40x,\002*** SUSPENDED SOLIDS IN MG/L"
	    " ***\002)";
    static char fmt_966[] = "(\0020\002,40x,\002***COLIFORM IN MPN/100ML **"
	    "*\002)";
    static char fmt_965[] = "(\0021\002/\0020\002,5x,\002TOTAL POUNDS OF SUS"
	    "PENDED SOLIDS OUTPUT FROM ELEMENT \002,i4,\002 =\002,f10.2//\002 "
	    "\002,5x,\002TOTAL POUNDS OF FIVE-DAY BOD OUTPUT FROM ELEMENT "
	    "\002,i4,\002 =\002,f10.2////)";

    /* System generated locals */
    integer i__1, i__2, i__3;
    alist al__1;

    /* Builtin functions */
    integer f_rew(alist *), s_rsue(cilist *), do_uio(integer *, char *, 
	    ftnlen), e_rsue(void), s_wsfe(cilist *), e_wsfe(void), do_fio(
	    integer *, char *, ftnlen);

    /* Local variables */
    static integer i__, j, ii, jj, ip;
    static real qq;
    static integer ntx, nnpe, nnyn, jplot;
    static real tbodot;
    static integer jprint;
    static real tssout;

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 0, 0, 0, 0 };
    static cilist io___10 = { 0, 0, 0, 0, 0 };
    static cilist io___11 = { 0, 0, 0, 0, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_921, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___17 = { 0, 6, 0, fmt_922, 0 };
    static cilist io___18 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_960, 0 };
    static cilist io___21 = { 0, 6, 0, fmt_961, 0 };
    static cilist io___22 = { 0, 6, 0, fmt_962, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_963, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___25 = { 0, 6, 0, fmt_967, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_923, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_924, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___31 = { 0, 6, 0, fmt_960, 0 };
    static cilist io___32 = { 0, 6, 0, fmt_961, 0 };
    static cilist io___33 = { 0, 6, 0, fmt_962, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_963, 0 };
    static cilist io___35 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___36 = { 0, 6, 0, fmt_967, 0 };
    static cilist io___39 = { 0, 6, 0, fmt_964, 0 };
    static cilist io___40 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___41 = { 0, 6, 0, fmt_968, 0 };
    static cilist io___42 = { 0, 6, 0, fmt_969, 0 };
    static cilist io___43 = { 0, 6, 0, fmt_962, 0 };
    static cilist io___44 = { 0, 6, 0, fmt_966, 0 };
    static cilist io___45 = { 0, 6, 0, fmt_912, 0 };
    static cilist io___46 = { 0, 6, 0, fmt_967, 0 };
    static cilist io___47 = { 0, 6, 0, fmt_965, 0 };


/*                                                                       PRIN  2 */
/* ********THIS IS A NEW SUBROUTINE WHICH WILL REPLACE THE OLD PRINT      PRIN  3 */
/*        WHICH EXISTED AT THE TIME OF THE MARCH MEETING                 PRIN  4 */
/*                                                                       PRIN  5 */
    ii = 0;
L5:
    ++ii;
    ntx = tapes_1.nscrat[ii - 1];
    al__1.aerr = 0;
    al__1.aunit = ntx;
    f_rew(&al__1);
    for (j = 1; j <= 10; ++j) {
	_BLNK__1.nyn[j - 1] = 0;
	for (_BLNK__1.n = 1; _BLNK__1.n <= 200; ++_BLNK__1.n) {
	    _BLNK__1.out1[j + _BLNK__1.n * 10 - 11] = 0.f;
	    for (i__ = 1; i__ <= 4; ++i__) {
		xx_1.out2[j + (_BLNK__1.n + i__ * 200) * 10 - 2011] = 0.f;
		xx_1.pp[i__ - 1] = 0.f;
/* L10: */
	    }
	}
    }
    io___5.ciunit = ntx;
    s_rsue(&io___5);
    do_uio(&c__1, (char *)&_BLNK__1.ndt, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nnyn, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.npoll, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nnpe, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.dt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&jprint, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&jplot, (ftnlen)sizeof(integer));
    e_rsue();
    io___10.ciunit = ntx;
    s_rsue(&io___10);
    i__1 = nnyn;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_uio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(integer))
		;
    }
    e_rsue();
/* L900: */
    i__1 = _BLNK__1.ndt;
    for (_BLNK__1.n = 1; _BLNK__1.n <= i__1; ++_BLNK__1.n) {
	i__2 = nnyn;
	for (j = 1; j <= i__2; ++j) {
	    io___11.ciunit = ntx;
	    s_rsue(&io___11);
	    do_uio(&c__1, (char *)&qq, (ftnlen)sizeof(real));
	    i__3 = _BLNK__1.npoll;
	    for (i__ = 1; i__ <= i__3; ++i__) {
		do_uio(&c__1, (char *)&xx_1.pp[i__ - 1], (ftnlen)sizeof(real))
			;
	    }
	    e_rsue();
	    _BLNK__1.out1[j + _BLNK__1.n * 10 - 11] = qq;
	    i__3 = _BLNK__1.npoll;
	    for (jj = 1; jj <= i__3; ++jj) {
/* L15: */
		xx_1.out2[j + (_BLNK__1.n + jj * 200) * 10 - 2011] = xx_1.pp[
			jj - 1];
	    }
/* L20: */
	}
    }
    if (ii > 1) {
	goto L29;
    }
/*          PRINT INFLOWS                                                PRIN 30A */
    s_wsfe(&io___14);
    e_wsfe();
    s_wsfe(&io___15);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__2 = nnyn;
    for (i__ = 1; i__ <= i__2; ++i__) {
/* L216: */
	s_wsfe(&io___16);
	do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(integer))
		;
	i__1 = _BLNK__1.ndt;
	for (j = 1; j <= i__1; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.out1[i__ + j * 10 - 11], (ftnlen)
		    sizeof(real));
	}
	e_wsfe();
    }
    s_wsfe(&io___17);
    e_wsfe();
    s_wsfe(&io___18);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__1 = nnyn;
    for (i__ = 1; i__ <= i__1; ++i__) {
	i__2 = _BLNK__1.npoll;
	for (ip = 1; ip <= i__2; ++ip) {
	    switch (ip) {
		case 1:  goto L30;
		case 2:  goto L32;
		case 3:  goto L36;
		case 4:  goto L34;
	    }
L30:
	    s_wsfe(&io___20);
	    e_wsfe();
	    goto L160;
L32:
	    s_wsfe(&io___21);
	    e_wsfe();
	    goto L160;
L34:
	    s_wsfe(&io___22);
	    e_wsfe();
	    goto L160;
L36:
	    s_wsfe(&io___23);
	    e_wsfe();
L160:
	    if (ip != 3) {
		s_wsfe(&io___24);
		do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
			integer));
		i__3 = _BLNK__1.ndt;
		for (j = 1; j <= i__3; ++j) {
		    do_fio(&c__1, (char *)&xx_1.out2[i__ + (j + ip * 200) * 
			    10 - 2011], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
	    if (ip == 2) {
		s_wsfe(&io___25);
		do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
			integer));
		i__3 = _BLNK__1.ndt;
		for (j = 1; j <= i__3; ++j) {
		    do_fio(&c__1, (char *)&xx_1.out2[i__ + (j + ip * 200) * 
			    10 - 2011], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
/* L217: */
	}
    }
    if (ii <= 1) {
	goto L5;
    }
/*          PRINT OUTFLOWS                                               PRIN 51A */
L29:
    s_wsfe(&io___26);
    e_wsfe();
    s_wsfe(&io___27);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__2 = nnpe;
    for (i__ = 1; i__ <= i__2; ++i__) {
/* L218: */
	s_wsfe(&io___28);
	do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(integer))
		;
	i__1 = _BLNK__1.ndt;
	for (j = 1; j <= i__1; ++j) {
	    do_fio(&c__1, (char *)&_BLNK__1.out1[i__ + j * 10 - 11], (ftnlen)
		    sizeof(real));
	}
	e_wsfe();
    }
/* L300: */
    s_wsfe(&io___29);
    e_wsfe();
    s_wsfe(&io___30);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__1 = nnpe;
    for (i__ = 1; i__ <= i__1; ++i__) {
	i__2 = _BLNK__1.npoll;
	for (ip = 1; ip <= i__2; ++ip) {
	    switch (ip) {
		case 1:  goto L40;
		case 2:  goto L42;
		case 3:  goto L46;
		case 4:  goto L44;
	    }
L40:
	    s_wsfe(&io___31);
	    e_wsfe();
	    goto L161;
L42:
	    s_wsfe(&io___32);
	    e_wsfe();
	    goto L161;
L44:
	    s_wsfe(&io___33);
	    e_wsfe();
	    goto L161;
L46:
	    s_wsfe(&io___34);
	    e_wsfe();
L161:
	    if (ip != 3) {
		s_wsfe(&io___35);
		do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
			integer));
		i__3 = _BLNK__1.ndt;
		for (j = 1; j <= i__3; ++j) {
		    do_fio(&c__1, (char *)&xx_1.out2[i__ + (j + ip * 200) * 
			    10 - 2011], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
	    if (ip == 3) {
		s_wsfe(&io___36);
		do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
			integer));
		i__3 = _BLNK__1.ndt;
		for (j = 1; j <= i__3; ++j) {
		    do_fio(&c__1, (char *)&xx_1.out2[i__ + (j + ip * 200) * 
			    10 - 2011], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
/* L219: */
	}
    }
/*     FIND TOTAL OUTPUT OF SS AND BOD IN POUNDS                         PRIN 83 */
    tssout = 0.f;
    tbodot = 0.f;
    i__2 = _BLNK__1.ndt;
    for (j = 1; j <= i__2; ++j) {
	tssout += xx_1.out2[nnpe + (j + 400) * 10 - 2011] * _BLNK__1.dt / 
		60.f;
	tbodot += xx_1.out2[nnpe + (j + 200) * 10 - 2011] * _BLNK__1.dt / 
		60.f;
/* L1000: */
    }
    s_wsfe(&io___39);
    e_wsfe();
    s_wsfe(&io___40);
    for (i__ = 1; i__ <= 10; ++i__) {
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    }
    e_wsfe();
    i__2 = nnpe;
    for (i__ = 1; i__ <= i__2; ++i__) {
	i__1 = _BLNK__1.npoll;
	for (ip = 1; ip <= i__1; ++ip) {
	    switch (ip) {
		case 1:  goto L50;
		case 2:  goto L52;
		case 3:  goto L56;
		case 4:  goto L54;
	    }
L50:
	    s_wsfe(&io___41);
	    e_wsfe();
	    goto L234;
L52:
	    s_wsfe(&io___42);
	    e_wsfe();
	    goto L234;
L54:
	    s_wsfe(&io___43);
	    e_wsfe();
	    goto L234;
L56:
	    if (ip == 3) {
		s_wsfe(&io___44);
		e_wsfe();
	    }
L234:
	    i__3 = _BLNK__1.ndt;
	    for (j = 1; j <= i__3; ++j) {
		if (_BLNK__1.out1[i__ + j * 10 - 11] == 0.f) {
		    goto L237;
		}
		if (ip != 3) {
		    xx_1.out2[i__ + (j + ip * 200) * 10 - 2011] = xx_1.out2[
			    i__ + (j + ip * 200) * 10 - 2011] * 267.5f / 
			    _BLNK__1.out1[i__ + j * 10 - 11];
		}
		if (ip == 3) {
		    xx_1.out2[i__ + (j + ip * 200) * 10 - 2011] /= 
			    _BLNK__1.out1[i__ + j * 10 - 11] * 17040.f;
		}
		goto L238;
L237:
		xx_1.out2[i__ + (j + ip * 200) * 10 - 2011] = 0.f;
L238:
/* L235: */
		;
	    }
	    if (ip != 3) {
		s_wsfe(&io___45);
		do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
			integer));
		i__3 = _BLNK__1.ndt;
		for (j = 1; j <= i__3; ++j) {
		    do_fio(&c__1, (char *)&xx_1.out2[i__ + (j + ip * 200) * 
			    10 - 2011], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
	    if (ip == 3) {
		s_wsfe(&io___46);
		do_fio(&c__1, (char *)&_BLNK__1.nyn[i__ - 1], (ftnlen)sizeof(
			integer));
		i__3 = _BLNK__1.ndt;
		for (j = 1; j <= i__3; ++j) {
		    do_fio(&c__1, (char *)&xx_1.out2[i__ + (j + ip * 200) * 
			    10 - 2011], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
/* L236: */
	}
    }
    s_wsfe(&io___47);
    do_fio(&c__1, (char *)&_BLNK__1.nyn[nnpe - 1], (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tssout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&_BLNK__1.nyn[nnpe - 1], (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tbodot, (ftnlen)sizeof(real));
    e_wsfe();
/* L311: */
    return 0;
/* L955: */
} /* print_ */

