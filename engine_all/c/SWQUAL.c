/* SWQUAL.f -- translated by f2c (version 20200916).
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
    integer jgw, ntc, nqcyc;
    real deltq, qe, qf, alpha[30], titlsw[30];
    integer icol[10], iswch[10];
    real reaer[6], decay[6], xr[6], xme[6], xmf[6], xmeo[6];
    integer n5, n6, n10, n20, n30, n40, nstart;
    real xrqd;
    integer nj, nchan[800]	/* was [100][8] */;
    real qin[100], qou[100], vol[100], volo[100], as[100];
    integer nc, njunc[450]	/* was [225][2] */;
    real q[225], len[225], u[225];
    integer njsw, jsw[20], mjsw, isw[20];
    real tt[2], ct[240]	/* was [6][20][2] */;
    integer instm, kcon, kcono;
    real c2[6], cs[6];
    integer icon[6];
    real csat[6], c__[600]	/* was [100][6] */, sumc[600]	/* was [100][
	    6] */, cmax[600]	/* was [100][6] */, cmin[600]	/* was [100][
	    6] */, madd[600]	/* was [100][6] */, dcdt[600]	/* was [100][
	    6] */, ce[240]	/* was [6][20][2] */, te[6], tep[6], slope[20]
	    , cspin[600]	/* was [100][6] */, title[36]	/* was [6][6] 
	    */, teo[6];
    integer nqprt, itcprt, lqcprt, nstprt, nqctot, iskip, mstprt, nprt, kprt;
} _BLNK__;

#define _BLNK__1 _BLNK__

Extern struct {
    integer incnt, ioutct, jin[10], jout[10], nscrat[5];
} tapes_;

#define tapes_1 tapes_

/* Table of constant values */

static integer c__30 = 30;
static integer c__1 = 1;
static integer c__10 = 10;
static integer c__36 = 36;
static integer c__6 = 6;

/* Subroutine */ int swqual_(void)
{
    /* Format strings */
    static char fmt_3030[] = "(\002 KPRT IS ALWAYS GOING TO BE LESS THAN N"
	    "TAG\002)";
    static char fmt_4100[] = "(\0021\00215a4,15a4)";
    static char fmt_101[] = "(\0020\00215a4,36x,\002 WATER RESOURCES ENGINEE"
	    "RS, INC.\002/\002 \00215a4,36x,\002 WALNUT CREEK, CALIFORNIA\002/"
	    "\002 \00296x,\002 DYNAMIC STORM WATER QUALITY\002//)";
    static char fmt_321[] = "(\0020\00210x,\002AVERAGE JUNCTION CONCENTRATIO"
	    "NS DURING TIDAL OR TIME CYCLE\002i4,\002, CONSTITLENT NUMBER\002"
	    "i3,5x,6a4//9x,10i10/\002    JUNCTION\002)";
    static char fmt_111[] = "(i4,\002  TO \002,i3,1x,10e10.4)";
    static char fmt_112[] = "(\0020\00250x,\002MAXIMUMS\002/\002   JUNCTIO"
	    "N\002)";
    static char fmt_114[] = "(\0020\00250x,\002MINIMUMS\002/\002   JUNCTIO"
	    "N\002)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4;
    alist al__1, al__2;

    /* Builtin functions */
    integer f_rew(alist *), s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);
    integer do_fio(integer *, char *, ftnlen), s_rsue(cilist *), do_uio(
	    integer *, char *, ftnlen), e_rsue(void), s_wsue(cilist *), 
	    e_wsue(void), f_end(alist *);

    /* Local variables */
    static integer i__, j, k, l, n, kc, ii, nq, ntag;
    extern /* Subroutine */ int inqual_(void), loopql_(void);

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 0, 0, fmt_3030, 0 };
    static cilist io___5 = { 0, 0, 0, fmt_4100, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_101, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_321, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_111, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_112, 0 };
    static cilist io___13 = { 0, 6, 0, fmt_111, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_114, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_111, 0 };
    static cilist io___16 = { 0, 0, 0, 0, 0 };
    static cilist io___19 = { 0, 0, 0, 0, 0 };
    static cilist io___20 = { 0, 0, 0, 0, 0 };
    static cilist io___22 = { 0, 0, 0, 0, 0 };
    static cilist io___23 = { 0, 0, 0, 0, 0 };


/*                                                                       SWQU  2 */
/*                                       RECEIVING WATER QUALITY         SWQU  3 */
/*                                                                       SWQU  4 */
/*                                                                       SWQU  5 */
/*                                       SPECIFICATION STATEMENTS        SWQU  6 */
/*                                                                       SWQU  7 */
/*                                       GENERAL AND CONTROL             SWQU  8 */
/*                                                                       SWQU  9 */
/*                                                                       SWQU 13 */
/*                                       JUNCTIONS                       SWQU 14 */
/*                                                                       SWQU 15 */
/*                                                                       SWQU 18 */
/*                                       CHANNELS                        SWQU 19 */
/*                                                                       SWQU 20 */
/*                                                                       SWQU 22 */
/*                                       STORMWATER                      SWQU 23 */
/*                                                                       SWQU 24 */
/*                                                                       SWQU 27 */
/*                                       QUALITY                         SWQU 28 */
/*                                                                       SWQU 29 */
/*                                                                       SWQU 33 */
/*                                       PRINTING                        SWQU 34 */
/*                                                                       SWQU 35 */
/*                                                                       SWQU 37 */
/*                                                                       SWQU 38 */
/*                                       TAPES                           SWQU 39 */
/*                                                                       SWQU 40 */
/*                                                                       SWQU 42 */
/*                                       START PROGRAM                   SWQU 43 */
/*                                       INPUT ROUTINE                   SWQU 44 */
/*                                                                       SWQU 45 */
    _BLNK__1.n20 = tapes_1.nscrat[0];
    _BLNK__1.instm = 0;
/*                                                                       SWQU 49 */
/*                                       CALL TO SUBROUTINE INQUAL       SWQU 50 */
/*                                                                       SWQU 51 */
    inqual_();
/*                                                                       SWQU 53 */
/*                                       MAIN QUALITY LOOP               SWQU 54 */
/*                                                                       SWQU 55 */
    i__1 = _BLNK__1.ntc;
    for (ntag = _BLNK__1.nstart; ntag <= i__1; ++ntag) {
	al__1.aerr = 0;
	al__1.aunit = _BLNK__1.n10;
	f_rew(&al__1);
	_BLNK__1.nstprt = ntag;
/*                                                                       SWQU 59 */
/*                                                                       SWQU 60 */
/*                                       CALL TO QUALITY CYCLE SUBROUTINESWQU 61 */
/*                                                                       SWQU 62 */
	loopql_();
	++_BLNK__1.instm;
/*                                                                       SWQU 65 */
/*                                       PRINT DAY AVERAGE CONCENTRATIONSSWQU 66 */
/*                                                                       SWQU 67 */
	i__2 = _BLNK__1.nj;
	for (j = 1; j <= i__2; ++j) {
	    i__3 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__3; ++kc) {
/* L359: */
		_BLNK__1.sumc[j + kc * 100 - 101] = (_BLNK__1.sumc[j + kc * 
			100 - 101] - _BLNK__1.c__[j + kc * 100 - 101] * .5f) /
			 _BLNK__1.nqcyc;
	    }
	}
	if (ntag < _BLNK__1.kprt) {
	    goto L3220;
	}
	if (ntag > _BLNK__1.kprt && _BLNK__1.kprt == 1) {
	    goto L1600;
	}
	goto L4300;
L1600:
	io___4.ciunit = _BLNK__1.n6;
	s_wsfe(&io___4);
	e_wsfe();
	s_stop("5555", (ftnlen)4);
L4300:
	_BLNK__1.kprt += _BLNK__1.nprt;
/* L752: */
	i__3 = _BLNK__1.kcon;
	for (kc = 1; kc <= i__3; ++kc) {
	    io___5.ciunit = _BLNK__1.n6;
	    s_wsfe(&io___5);
	    do_fio(&c__30, (char *)&_BLNK__1.titlsw[0], (ftnlen)sizeof(real));
	    e_wsfe();
	    s_wsfe(&io___6);
	    do_fio(&c__30, (char *)&_BLNK__1.alpha[0], (ftnlen)sizeof(real));
	    e_wsfe();
	    s_wsfe(&io___7);
	    do_fio(&c__1, (char *)&ntag, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&kc, (ftnlen)sizeof(integer));
	    for (ii = 1; ii <= 6; ++ii) {
		do_fio(&c__1, (char *)&_BLNK__1.title[ii + kc * 6 - 7], (
			ftnlen)sizeof(real));
	    }
	    do_fio(&c__10, (char *)&_BLNK__1.icol[0], (ftnlen)sizeof(integer))
		    ;
	    e_wsfe();
	    i__2 = _BLNK__1.nj;
	    for (i__ = 1; i__ <= i__2; i__ += 10) {
/* Computing MIN */
		i__4 = i__ + 9;
		l = min(i__4,_BLNK__1.nj);
/* L110: */
		s_wsfe(&io___11);
		do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
		i__4 = l;
		for (j = i__; j <= i__4; ++j) {
		    do_fio(&c__1, (char *)&_BLNK__1.sumc[j + kc * 100 - 101], 
			    (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
	    if (_BLNK__1.iswch[1] == 1) {
		goto L322;
	    }
	    s_wsfe(&io___12);
	    e_wsfe();
	    i__4 = _BLNK__1.nj;
	    for (i__ = 1; i__ <= i__4; i__ += 10) {
/* Computing MIN */
		i__2 = i__ + 9;
		l = min(i__2,_BLNK__1.nj);
/* L113: */
		s_wsfe(&io___13);
		do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
		i__2 = l;
		for (j = i__; j <= i__2; ++j) {
		    do_fio(&c__1, (char *)&_BLNK__1.cmax[j + kc * 100 - 101], 
			    (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
	    s_wsfe(&io___14);
	    e_wsfe();
	    i__2 = _BLNK__1.nj;
	    for (i__ = 1; i__ <= i__2; i__ += 10) {
/* Computing MIN */
		i__4 = i__ + 9;
		l = min(i__4,_BLNK__1.nj);
/* L115: */
		s_wsfe(&io___15);
		do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&l, (ftnlen)sizeof(integer));
		i__4 = l;
		for (j = i__; j <= i__4; ++j) {
		    do_fio(&c__1, (char *)&_BLNK__1.cmin[j + kc * 100 - 101], 
			    (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
L322:
	    ;
	}
/*                                                                       SWQU107 */
/*                                       RESET SUMS FOR NEXT DAY CYCLE   SWQU108 */
/*                                                                       SWQU109 */
L3220:
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    _BLNK__1.volo[j - 1] = _BLNK__1.vol[j - 1];
	    i__4 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__4; ++kc) {
		_BLNK__1.cmax[j + kc * 100 - 101] = 0.f;
		_BLNK__1.cmin[j + kc * 100 - 101] = _BLNK__1.c__[j + kc * 100 
			- 101];
/* L323: */
		_BLNK__1.sumc[j + kc * 100 - 101] = _BLNK__1.c__[j + kc * 100 
			- 101] * .5f;
	    }
	}
	if (ntag == _BLNK__1.ntc) {
	    goto L4140;
	}
	al__1.aerr = 0;
	al__1.aunit = _BLNK__1.n10;
	f_rew(&al__1);
/*                                                                       SWQU119 */
/*                                       ISWCH 10 SET BY N30 READ-IN     SWQU120 */
/*                                                                       SWQU121 */
	if (_BLNK__1.iswch[9] == 1) {
	    goto L4140;
	}
	i__4 = _BLNK__1.nqcyc;
	for (i__ = 1; i__ <= i__4; ++i__) {
	    io___16.ciunit = _BLNK__1.n20;
	    s_rsue(&io___16);
	    do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	    i__3 = _BLNK__1.nc;
	    for (n = 1; n <= i__3; ++n) {
		do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real)
			);
		do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real)
			);
	    }
	    i__2 = _BLNK__1.nj;
	    for (j = 1; j <= i__2; ++j) {
		do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(
			real));
	    }
	    e_rsue();
	    io___19.ciunit = _BLNK__1.n10;
	    s_wsue(&io___19);
	    do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	    i__3 = _BLNK__1.nc;
	    for (n = 1; n <= i__3; ++n) {
		do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real)
			);
		do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real)
			);
	    }
	    i__2 = _BLNK__1.nj;
	    for (j = 1; j <= i__2; ++j) {
		do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(
			real));
		do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsue();
/* L4120: */
	}
	al__1.aerr = 0;
	al__1.aunit = _BLNK__1.n10;
	f_rew(&al__1);
L4140:
/*                                                                       SWQU129 */
/*                                                                       SWQU130 */
/*                                       END OF MAIN DO-LOOP             SWQU131 */
/*                                                                       SWQU132 */
/* L751: */
	;
    }
    if (_BLNK__1.iswch[2] == 1) {
	goto L4160;
    }
    return 0;
/*                                                                       SWQU136 */
/*                                       WRITE A RESTART TAPE            SWQU137 */
/*                                                                       SWQU138 */
L4160:
    io___20.ciunit = _BLNK__1.n40;
    s_wsue(&io___20);
    do_uio(&c__1, (char *)&_BLNK__1.jgw, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.kcon, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.kcono, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.ntc, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.nprt, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.njsw, (ftnlen)sizeof(integer));
    do_uio(&c__36, (char *)&_BLNK__1.title[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.c2[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.cs[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.icon[0], (ftnlen)sizeof(integer));
    do_uio(&c__6, (char *)&_BLNK__1.csat[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.reaer[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.decay[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xr[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xme[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xmf[0], (ftnlen)sizeof(real));
    do_uio(&c__6, (char *)&_BLNK__1.xmeo[0], (ftnlen)sizeof(real));
    i__1 = _BLNK__1.nj;
    for (j = 1; j <= i__1; ++j) {
	do_uio(&c__1, (char *)&_BLNK__1.volo[j - 1], (ftnlen)sizeof(real));
	i__4 = _BLNK__1.kcon;
	for (k = 1; k <= i__4; ++k) {
	    do_uio(&c__1, (char *)&_BLNK__1.c__[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.sumc[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.madd[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.cmax[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.cmin[j + k * 100 - 101], (ftnlen)
		    sizeof(real));
	}
    }
    e_wsue();
    i__4 = _BLNK__1.nqcyc;
    for (i__ = 1; i__ <= i__4; ++i__) {
	al__1.aerr = 0;
	al__1.aunit = _BLNK__1.n10;
	f_rew(&al__1);
	io___22.ciunit = _BLNK__1.n10;
	s_rsue(&io___22);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__1 = _BLNK__1.nc;
	for (n = 1; n <= i__1; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_rsue();
	io___23.ciunit = _BLNK__1.n40;
	s_wsue(&io___23);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__1 = _BLNK__1.nc;
	for (n = 1; n <= i__1; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_wsue();
/* L4465: */
    }
    al__2.aerr = 0;
    al__2.aunit = _BLNK__1.n40;
    f_end(&al__2);
    al__1.aerr = 0;
    al__1.aunit = _BLNK__1.n40;
    f_rew(&al__1);
    return 0;
} /* swqual_ */

