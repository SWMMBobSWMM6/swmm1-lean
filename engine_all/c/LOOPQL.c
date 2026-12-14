/* LOOPQL.f -- translated by f2c (version 20200916).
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
    integer incnt, ioutct, jin[10], jout[10];
} tapes_;

#define tapes_1 tapes_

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
    real titel[40];
} st1_;

#define st1_1 st1_

/* Table of constant values */

static integer c__40 = 40;
static integer c__1 = 1;

/* Subroutine */ int loopql_(void)
{
    /* Format strings */
    static char fmt_7093[] = "(\0021\002,20a4)";
    static char fmt_7091[] = "(\0020\002,\002 DATA TRANSMITTED FROM INPUT FI"
	    "LE\002/\002 NUMBER OF STEPS            =\002i5/\002 NUMBER OF IN"
	    "PUT POINTS     =\002i5/\002 NUMBER OF CONSTITUENTS     =\002i5"
	    "/\002 TIME INCREMENT             =\002f8.0,\002 SECS\002/\002 IN"
	    "ITIAL TIME               =\002f10.2,\002 HRS\002/\002 TOTAL AREA"
	    "                 =\002f10.2,\002 ACREA\002)";
    static char fmt_6501[] = "(\0020\002,\002INPUT POINTS ARE LISTED BELO"
	    "W\002,/(10x,10i10))";
    static char fmt_6503[] = "(\0020\002,\002 LOADINGS FROM DATA FILE\002//7"
	    "x,\002TIME BOD LBS/MIN SS LBS/MIN\002)";
    static char fmt_6502[] = "(f12.2,10f11.3)";
    static char fmt_4320[] = "(8f10.0)";
    static char fmt_4380[] = "(\0020\00210x,\002 INPUT, POUNDS PER DAY, CONS"
	    "TITUENT NUMBER\002,i5,\002 AT  \002,f6.2,\002 HOURS FROM STAR"
	    "T\002/)";
    static char fmt_4340[] = "(\002 \00210x,i5,10e10.4)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4;
    real r__1, r__2;
    alist al__1;

    /* Builtin functions */
    integer f_rew(alist *), s_rsue(cilist *), do_uio(integer *, char *, 
	    ftnlen), e_rsue(void), s_wsfe(cilist *), do_fio(integer *, char *,
	     ftnlen), e_wsfe(void), s_rsfe(cilist *), e_rsfe(void);
    double r_sign(real *, real *);

    /* Local variables */
    static real d__;
    static integer j, k, l, n, i1, i2, ic, kc, n21;
    static real th;
    static integer jl, jh, nq;
    static real tz;
    static integer kcc;
    static real ttp;
    static integer iflg, icyc, ncon;
    static real time, sumq, tarea, ogain, tdelt;
    static integer itemp;
    static real closs, tzero;
    static integer ninrec, nsteps;
    extern /* Subroutine */ int qprint_(void);

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 0, 0, 0, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_7093, 0 };
    static cilist io___5 = { 0, 0, 0, 0, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_7091, 0 };
    static cilist io___13 = { 0, 0, 0, 0, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_6501, 0 };
    static cilist io___16 = { 0, 0, 0, 0, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_6503, 0 };
    static cilist io___21 = { 0, 6, 0, fmt_6502, 0 };
    static cilist io___22 = { 0, 0, 0, 0, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_6502, 0 };
    static cilist io___30 = { 0, 0, 0, 0, 0 };
    static cilist io___34 = { 0, 6, 0, fmt_6503, 0 };
    static cilist io___36 = { 0, 0, 0, 0, 0 };
    static cilist io___37 = { 0, 6, 0, fmt_6502, 0 };
    static cilist io___38 = { 0, 0, 0, fmt_4320, 0 };
    static cilist io___39 = { 0, 0, 0, fmt_4380, 0 };
    static cilist io___40 = { 0, 0, 0, fmt_4340, 0 };


/*                                                                       LOOP  2 */
/*                                       QUALITY CYCLE LOOP              LOOP  3 */
/*                                                                       LOOP  4 */
/*                                                                       LOOP  5 */
/*                                       SPECIFICATION STATEMENTS        LOOP  6 */
/*                                                                       LOOP  7 */
/*                                       GENERAL AND CONTROL             LOOP  8 */
/*                                                                       LOOP  9 */
/*                                                                       LOOP 14 */
/*                                       JUNCTIONS                       LOOP 15 */
/*                                                                       LOOP 16 */
/*                                                                       LOOP 19 */
/*                                       CHANNELS                        LOOP 20 */
/*                                                                       LOOP 21 */
/*                                                                       LOOP 23 */
/*                                       STORMWATER                      LOOP 24 */
/*                                                                       LOOP 25 */
/*                                                                       LOOP 28 */
/*                                       QUALITY                         LOOP 29 */
/*                                                                       LOOP 30 */
/*                                                                       LOOP 34 */
/*                                       PRINTING                        LOOP 35 */
/*                                                                       LOOP 36 */
/*                                                                       LOOP 39 */
/*                                                                       LOOP 40 */
/*                                                                       LOOP 42 */
/*                                                                       LOOP 43 */
    if (_BLNK__1.instm < 1) {
	iflg = 0;
    }
    if (_BLNK__1.instm != 1) {
	goto L190;
    }
    n21 = tapes_1.jin[tapes_1.incnt - 1];
    if (n21 == 0) {
	goto L190;
    }
    al__1.aerr = 0;
    al__1.aunit = n21;
    f_rew(&al__1);
    io___3.ciunit = n21;
    s_rsue(&io___3);
    do_uio(&c__40, (char *)&st1_1.titel[0], (ftnlen)sizeof(real));
    e_rsue();
    s_wsfe(&io___4);
    do_fio(&c__40, (char *)&st1_1.titel[0], (ftnlen)sizeof(real));
    e_wsfe();
    io___5.ciunit = n21;
    s_rsue(&io___5);
    do_uio(&c__1, (char *)&nsteps, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&_BLNK__1.mjsw, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&ncon, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tdelt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_rsue();
    tz = tzero / 3600.f;
    s_wsfe(&io___12);
    do_fio(&c__1, (char *)&nsteps, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.mjsw, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ncon, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tdelt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tz, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tarea, (ftnlen)sizeof(real));
    e_wsfe();
    io___13.ciunit = n21;
    s_rsue(&io___13);
    i__1 = _BLNK__1.mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_uio(&c__1, (char *)&_BLNK__1.isw[l - 1], (ftnlen)sizeof(integer));
    }
    e_rsue();
    s_wsfe(&io___15);
    i__1 = _BLNK__1.mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_fio(&c__1, (char *)&_BLNK__1.isw[l - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    io___16.ciunit = n21;
    s_rsue(&io___16);
    do_uio(&c__1, (char *)&_BLNK__1.tt[0], (ftnlen)sizeof(real));
    i__1 = _BLNK__1.mjsw;
    for (l = 1; l <= i__1; ++l) {
	do_uio(&c__1, (char *)&d__, (ftnlen)sizeof(real));
    }
    i__2 = _BLNK__1.mjsw;
    for (l = 1; l <= i__2; ++l) {
	i__3 = ncon;
	for (k = 1; k <= i__3; ++k) {
	    do_uio(&c__1, (char *)&_BLNK__1.ct[k + (l + 20) * 6 - 127], (
		    ftnlen)sizeof(real));
	}
    }
    e_rsue();
    th = _BLNK__1.tt[0] / 3600.f;
    s_wsfe(&io___20);
    e_wsfe();
    s_wsfe(&io___21);
    do_fio(&c__1, (char *)&th, (ftnlen)sizeof(real));
    i__1 = _BLNK__1.mjsw;
    for (l = 1; l <= i__1; ++l) {
	i__3 = ncon;
	for (k = 1; k <= i__3; ++k) {
	    do_fio(&c__1, (char *)&_BLNK__1.ct[k + (l + 20) * 6 - 127], (
		    ftnlen)sizeof(real));
	}
    }
    e_wsfe();
    io___22.ciunit = n21;
    s_rsue(&io___22);
    do_uio(&c__1, (char *)&_BLNK__1.tt[1], (ftnlen)sizeof(real));
    i__3 = _BLNK__1.mjsw;
    for (l = 1; l <= i__3; ++l) {
	do_uio(&c__1, (char *)&d__, (ftnlen)sizeof(real));
    }
    i__1 = _BLNK__1.mjsw;
    for (l = 1; l <= i__1; ++l) {
	i__2 = ncon;
	for (k = 1; k <= i__2; ++k) {
	    do_uio(&c__1, (char *)&_BLNK__1.ct[k + (l + 40) * 6 - 127], (
		    ftnlen)sizeof(real));
	}
    }
    e_rsue();
    th = _BLNK__1.tt[1] / 3600.f;
    s_wsfe(&io___23);
    do_fio(&c__1, (char *)&th, (ftnlen)sizeof(real));
    i__3 = _BLNK__1.mjsw;
    for (l = 1; l <= i__3; ++l) {
	i__2 = ncon;
	for (k = 1; k <= i__2; ++k) {
	    do_fio(&c__1, (char *)&_BLNK__1.ct[k + (l + 40) * 6 - 127], (
		    ftnlen)sizeof(real));
	}
    }
    e_wsfe();
    ninrec = 2;
    i1 = 1;
    i2 = 2;
    time = tzero;
    ttp = time;
L190:
/*                                       MAIN LOOP                       LOOP 83 */
/*                                                                       LOOP 84 */
    i__2 = _BLNK__1.nqcyc;
    for (icyc = 1; icyc <= i__2; ++icyc) {
	_BLNK__1.mstprt = icyc;
/*                                                                       LOOP 87 */
/*                                       READ HYDRAULIC INFORMATION FROM LOOP 88 */
/*                                       FAST DRUM(DISC)                 LOOP 89 */
/*                                                                       LOOP 90 */
	io___30.ciunit = _BLNK__1.n10;
	s_rsue(&io___30);
	do_uio(&c__1, (char *)&nq, (ftnlen)sizeof(integer));
	i__3 = _BLNK__1.nc;
	for (n = 1; n <= i__3; ++n) {
	    do_uio(&c__1, (char *)&_BLNK__1.q[n - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.u[n - 1], (ftnlen)sizeof(real));
	}
	i__1 = _BLNK__1.nj;
	for (j = 1; j <= i__1; ++j) {
	    do_uio(&c__1, (char *)&_BLNK__1.vol[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qin[j - 1], (ftnlen)sizeof(real));
	    do_uio(&c__1, (char *)&_BLNK__1.qou[j - 1], (ftnlen)sizeof(real));
	}
	e_rsue();
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    if (_BLNK__1.qin[j - 1] < 0.f) {
		_BLNK__1.qin[j - 1] = 0.f;
	    }
/* L200: */
	}
/*                                                                       LOOP 95 */
/*                                                                       LOOP 96 */
/*                                       VARIABLE FLOW INTERPOLATION     LOOP 97 */
/*                                       OR AVERAGING                    LOOP 98 */
/*                                                                       LOOP 99 */
	if (_BLNK__1.instm == 0) {
	    goto L4470;
	}
	time += _BLNK__1.deltq;
	if (n21 == 0) {
	    goto L2050;
	}
	i__3 = _BLNK__1.mjsw;
	for (l = 1; l <= i__3; ++l) {
	    j = _BLNK__1.isw[l - 1];
	    i__1 = ncon;
	    for (k = 1; k <= i__1; ++k) {
/* L2010: */
		_BLNK__1.madd[j + k * 100 - 101] = _BLNK__1.cspin[j + k * 100 
			- 101] * _BLNK__1.deltq / .1857f;
	    }
	}
	s_wsfe(&io___34);
	e_wsfe();
L2012:
	if (time - _BLNK__1.tt[i2 - 1] >= 0.f) {
	    goto L2015;
	} else {
	    goto L2040;
	}
L2015:
	i__1 = _BLNK__1.mjsw;
	for (l = 1; l <= i__1; ++l) {
	    j = _BLNK__1.isw[l - 1];
	    i__3 = ncon;
	    for (k = 1; k <= i__3; ++k) {
/* L2020: */
		_BLNK__1.madd[j + k * 100 - 101] += _BLNK__1.ct[k + (l + i1 * 
			20) * 6 - 127] * (_BLNK__1.tt[i2 - 1] - ttp);
	    }
	}
	ttp = _BLNK__1.tt[i2 - 1];
	itemp = i2;
	i2 = i1;
	i1 = itemp;
	if (ninrec - nsteps >= 0) {
	    goto L2030;
	} else {
	    goto L2025;
	}
L2025:
	io___36.ciunit = n21;
	s_rsue(&io___36);
	do_uio(&c__1, (char *)&_BLNK__1.tt[i2 - 1], (ftnlen)sizeof(real));
	i__3 = _BLNK__1.mjsw;
	for (l = 1; l <= i__3; ++l) {
	    do_uio(&c__1, (char *)&d__, (ftnlen)sizeof(real));
	}
	i__1 = _BLNK__1.mjsw;
	for (l = 1; l <= i__1; ++l) {
	    i__4 = ncon;
	    for (k = 1; k <= i__4; ++k) {
		do_uio(&c__1, (char *)&_BLNK__1.ct[k + (l + i2 * 20) * 6 - 
			127], (ftnlen)sizeof(real));
	    }
	}
	e_rsue();
	th = _BLNK__1.tt[i2 - 1] / 3600.f;
	s_wsfe(&io___37);
	do_fio(&c__1, (char *)&th, (ftnlen)sizeof(real));
	i__3 = _BLNK__1.mjsw;
	for (l = 1; l <= i__3; ++l) {
	    i__4 = ncon;
	    for (k = 1; k <= i__4; ++k) {
		do_fio(&c__1, (char *)&_BLNK__1.ct[k + (l + i2 * 20) * 6 - 
			127], (ftnlen)sizeof(real));
	    }
	}
	e_wsfe();
	++ninrec;
	goto L2012;
L2030:
	_BLNK__1.tt[i2 - 1] = _BLNK__1.tt[i1 - 1] + _BLNK__1.tt[i1 - 1] - 
		_BLNK__1.tt[i2 - 1];
	i__4 = _BLNK__1.mjsw;
	for (l = 1; l <= i__4; ++l) {
	    i__3 = ncon;
	    for (k = 1; k <= i__3; ++k) {
/* L2035: */
		_BLNK__1.ct[k + (l + i2 * 20) * 6 - 127] = 0.f;
	    }
	}
	goto L2012;
L2040:
	i__3 = _BLNK__1.mjsw;
	for (l = 1; l <= i__3; ++l) {
	    j = _BLNK__1.isw[l - 1];
	    i__4 = ncon;
	    for (k = 1; k <= i__4; ++k) {
/* L2045: */
		_BLNK__1.madd[j + k * 100 - 101] = (_BLNK__1.madd[j + k * 100 
			- 101] + _BLNK__1.ct[k + (l + i1 * 20) * 6 - 127] * (
			time - ttp)) / _BLNK__1.deltq * 267.408f;
	    }
	}
	ttp = time;
L2050:
	if (_BLNK__1.njsw == 0) {
	    goto L4470;
	}
	i__4 = _BLNK__1.kcono;
	for (k = 1; k <= i__4; ++k) {
	    if (time <= _BLNK__1.te[k - 1]) {
		goto L4400;
	    }
	    _BLNK__1.teo[k - 1] = _BLNK__1.te[k - 1];
	    i__3 = _BLNK__1.njsw;
	    for (l = 1; l <= i__3; ++l) {
		_BLNK__1.ce[k + (l + 20) * 6 - 127] = _BLNK__1.ce[k + (l + 40)
			 * 6 - 127];
/* L4440: */
	    }
/*                                                                       LOOP141 */
/*                                       READ TIME AND LOADING RATE      LOOP142 */
/*                                                                       LOOP143 */
	    io___38.ciunit = _BLNK__1.n5;
	    s_rsfe(&io___38);
	    do_fio(&c__1, (char *)&_BLNK__1.te[k - 1], (ftnlen)sizeof(real));
	    i__3 = _BLNK__1.njsw;
	    for (l = 1; l <= i__3; ++l) {
		do_fio(&c__1, (char *)&_BLNK__1.ce[k + (l + 40) * 6 - 127], (
			ftnlen)sizeof(real));
	    }
	    e_rsfe();
	    _BLNK__1.tep[k - 1] = _BLNK__1.te[k - 1] / 3600.f;
	    io___39.ciunit = _BLNK__1.n6;
	    s_wsfe(&io___39);
	    do_fio(&c__1, (char *)&k, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&_BLNK__1.tep[k - 1], (ftnlen)sizeof(real));
	    e_wsfe();
	    i__3 = _BLNK__1.njsw;
	    for (l = 1; l <= i__3; ++l) {
		io___40.ciunit = _BLNK__1.n6;
		s_wsfe(&io___40);
		do_fio(&c__1, (char *)&_BLNK__1.jsw[l - 1], (ftnlen)sizeof(
			integer));
		do_fio(&c__1, (char *)&_BLNK__1.ce[k + (l + 40) * 6 - 127], (
			ftnlen)sizeof(real));
		e_wsfe();
/* L4420: */
	    }
L4400:
	    ;
	}
	i__4 = _BLNK__1.kcono;
	for (k = 1; k <= i__4; ++k) {
	    i__3 = _BLNK__1.njsw;
	    for (l = 1; l <= i__3; ++l) {
		j = _BLNK__1.jsw[l - 1];
		_BLNK__1.slope[l - 1] = (_BLNK__1.ce[k + (l + 40) * 6 - 127] 
			- _BLNK__1.ce[k + (l + 20) * 6 - 127]) / (_BLNK__1.te[
			k - 1] - _BLNK__1.teo[k - 1]);
		_BLNK__1.madd[j + k * 100 - 101] = _BLNK__1.cspin[j + k * 100 
			- 101] + (_BLNK__1.ce[k + (l + 20) * 6 - 127] + 
			_BLNK__1.slope[l - 1] * (time - _BLNK__1.teo[k - 1])) 
			* .1857f;
/* L4460: */
	    }
	}
L4470:
/*                                                                       LOOP162 */
/*                                                                       LOOP163 */
/*                                       SET BOUNDARY CONCENTRATION      LOOP164 */
/*                                       CONDITIONS                      LOOP165 */
/*                                                                       LOOP166 */
	i__3 = _BLNK__1.kcono;
	for (kc = 1; kc <= i__3; ++kc) {
	    ic = _BLNK__1.icon[kc - 1];
	    if ((i__4 = iflg - 1) < 0) {
		goto L208;
	    } else if (i__4 == 0) {
		goto L210;
	    } else {
		goto L220;
	    }
L208:
	    i__4 = _BLNK__1.kcon;
	    for (kcc = 1; kcc <= i__4; ++kcc) {
		_BLNK__1.xme[kcc - 1] = 1.f;
/* L209: */
		_BLNK__1.xmeo[kcc - 1] = 0.f;
	    }
L210:
	    if (_BLNK__1.qin[_BLNK__1.jgw - 1] <= 0.f) {
		goto L211;
	    } else {
		goto L215;
	    }
L211:
	    if (_BLNK__1.qou[_BLNK__1.jgw - 1] <= 0.f) {
		goto L215;
	    } else {
		goto L221;
	    }
L215:
	    iflg = 1;
	    if (ic == 0) {
		goto L218;
	    }
	    _BLNK__1.madd[_BLNK__1.jgw + ic * 100 - 101] = (_BLNK__1.xrqd / 
		    _BLNK__1.xme[ic - 1] * _BLNK__1.xmeo[ic - 1] + 
		    _BLNK__1.csat[kc - 1]) * _BLNK__1.qin[_BLNK__1.jgw - 1] / 
		    _BLNK__1.deltq;
L218:
	    _BLNK__1.madd[_BLNK__1.jgw + kc * 100 - 101] = (_BLNK__1.xrqd / 
		    _BLNK__1.xme[kc - 1] * _BLNK__1.xmeo[kc - 1] + 
		    _BLNK__1.cs[kc - 1]) * _BLNK__1.qin[_BLNK__1.jgw - 1] / 
		    _BLNK__1.deltq;
	    goto L230;
L220:
	    if (_BLNK__1.qou[_BLNK__1.jgw - 1] <= 0.f) {
		goto L215;
	    } else {
		goto L226;
	    }
L221:
	    iflg = 2;
	    i__4 = _BLNK__1.kcon;
	    for (kcc = 1; kcc <= i__4; ++kcc) {
		_BLNK__1.xme[kcc - 1] = 1.f;
/* L223: */
		_BLNK__1.xmeo[kcc - 1] = 0.f;
	    }
L226:
	    if (ic == 0) {
		goto L227;
	    }
	    _BLNK__1.xme[ic - 1] += _BLNK__1.qou[_BLNK__1.jgw - 1];
	    _BLNK__1.xmeo[ic - 1] += _BLNK__1.qou[_BLNK__1.jgw - 1] * (
		    _BLNK__1.c__[_BLNK__1.jgw + ic * 100 - 101] - 
		    _BLNK__1.csat[kc - 1]);
L227:
	    _BLNK__1.xme[kc - 1] += _BLNK__1.qou[_BLNK__1.jgw - 1];
	    _BLNK__1.xmeo[kc - 1] += _BLNK__1.qou[_BLNK__1.jgw - 1] * (
		    _BLNK__1.c__[_BLNK__1.jgw + kc * 100 - 101] - _BLNK__1.cs[
		    kc - 1]);
L230:
	    ;
	}
/*                                                                       LOOP191 */
/*                                                                       LOOP192 */
/*                                       COMPUTE CONCENTRATION CHANGES   LOOP193 */
/*                                                                       LOOP194 */
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    if (_BLNK__1.nchan[j - 1] == 0) {
		goto L280;
	    }
	    sumq = 0.f;
	    i__4 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__4; ++kc) {
/* L245: */
		_BLNK__1.dcdt[j + kc * 100 - 101] = 0.f;
	    }
/*                                                                       LOOP200 */
/*                                                                       LOOP201 */
/*                                       ADVECTIVE MOVEMENT IN CHANNELS  LOOP202 */
/*                                                                       LOOP203 */
	    for (k = 1; k <= 8; ++k) {
		n = _BLNK__1.nchan[j + k * 100 - 101];
		if (n == 0) {
		    goto L260;
		}
		jl = _BLNK__1.njunc[n - 1];
		jh = _BLNK__1.njunc[n + 224];
		if (j == jl && _BLNK__1.q[n - 1] >= 0.f) {
		    goto L260;
		}
		if (j == jh && _BLNK__1.q[n - 1] <= 0.f) {
		    goto L260;
		}
		if ((r__1 = _BLNK__1.u[n - 1] * _BLNK__1.deltq, dabs(r__1)) > 
			_BLNK__1.len[n - 1]) {
		    r__2 = _BLNK__1.len[n - 1] / _BLNK__1.deltq;
		    _BLNK__1.u[n - 1] = r_sign(&r__2, &_BLNK__1.u[n - 1]);
		}
		sumq += (r__1 = _BLNK__1.q[n - 1], dabs(r__1));
		i__4 = _BLNK__1.kcon;
		for (kc = 1; kc <= i__4; ++kc) {
/* L250: */
		    _BLNK__1.dcdt[j + kc * 100 - 101] += (r__1 = _BLNK__1.q[n 
			    - 1], dabs(r__1)) * (_BLNK__1.u[n - 1] * (
			    _BLNK__1.c__[jl + kc * 100 - 101] - _BLNK__1.c__[
			    jh + kc * 100 - 101]) / _BLNK__1.len[n - 1]);
		}
L260:
		;
	    }
/* L265: */
	    i__4 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__4; ++kc) {
		if (sumq == 0.f) {
		    goto L270;
		}
		_BLNK__1.dcdt[j + kc * 100 - 101] = _BLNK__1.dcdt[j + kc * 
			100 - 101] / sumq * _BLNK__1.deltq;
L270:
		;
	    }
L280:
	    ;
	}
/*                                                                       LOOP222 */
/*                                                                       LOOP223 */
/*                                       UPDATE CONCENTRATION AND CHECK  LOOP224 */
/*                                       DEPLETION                       LOOP225 */
/*                                                                       LOOP226 */
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    if (_BLNK__1.nchan[j - 1] == 0) {
		goto L285;
	    }
	    i__4 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__4; ++kc) {
		_BLNK__1.c__[j + kc * 100 - 101] += _BLNK__1.dcdt[j + kc * 
			100 - 101];
		if (_BLNK__1.c__[j + kc * 100 - 101] < 0.f) {
		    _BLNK__1.c__[j + kc * 100 - 101] = 0.f;
		}
/* L284: */
	    }
L285:
	    ;
	}
/*                                                                       LOOP234 */
/*                                                                       LOOP235 */
/*                                       SOURCE CONTRIBUTION             LOOP236 */
/*                                                                       LOOP237 */
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    if (_BLNK__1.vol[j - 1] <= 0.f) {
		goto L289;
	    }
	    i__4 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__4; ++kc) {
/* L288: */
		_BLNK__1.c__[j + kc * 100 - 101] += _BLNK__1.madd[j + kc * 
			100 - 101] / _BLNK__1.vol[j - 1] * _BLNK__1.deltq;
	    }
L289:
	    ;
	}
/*                                                                       LOOP243 */
/*                                                                       LOOP244 */
/*                                       DECAY AND REAERATION            LOOP245 */
/*                                                                       LOOP246 */
	if (_BLNK__1.iswch[3] != 1) {
	    goto L300;
	}
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    if (_BLNK__1.nchan[j - 1] == 0) {
		goto L295;
	    }
	    i__4 = _BLNK__1.kcono;
	    for (kc = 1; kc <= i__4; ++kc) {
		ic = _BLNK__1.icon[kc - 1];
		if (ic == 0) {
		    goto L290;
		}
		closs = _BLNK__1.c__[j + kc * 100 - 101] * _BLNK__1.decay[kc 
			- 1];
		if (closs > _BLNK__1.c__[j + ic * 100 - 101]) {
		    closs = _BLNK__1.c__[j + ic * 100 - 101];
		}
		ogain = (_BLNK__1.csat[kc - 1] - _BLNK__1.c__[j + ic * 100 - 
			101]) * _BLNK__1.as[j - 1] * _BLNK__1.reaer[kc - 1];
		if (ogain < 0.f) {
		    ogain = 0.f;
		}
		_BLNK__1.c__[j + kc * 100 - 101] -= closs;
		_BLNK__1.c__[j + ic * 100 - 101] = _BLNK__1.c__[j + ic * 100 
			- 101] - closs + ogain;
		if (_BLNK__1.c__[j + ic * 100 - 101] > _BLNK__1.csat[kc - 1]) 
			{
		    _BLNK__1.c__[j + ic * 100 - 101] = _BLNK__1.csat[kc - 1];
		}
		if (_BLNK__1.c__[j + ic * 100 - 101] < 0.f) {
		    _BLNK__1.c__[j + ic * 100 - 101] = 0.f;
		}
L290:
		;
	    }
L295:
	    ;
	}
L300:
/*                                                                       LOOP264 */
/*                                                                       LOOP265 */
/*                                       ACCUMULATE MINIMUM, MAXIMUM,    LOOP266 */
/*                                       AND MEAN CONCENTRATIONS         LOOP267 */
/*                                                                       LOOP268 */
	i__3 = _BLNK__1.nj;
	for (j = 1; j <= i__3; ++j) {
	    i__4 = _BLNK__1.kcon;
	    for (kc = 1; kc <= i__4; ++kc) {
		if (_BLNK__1.cmin[j + kc * 100 - 101] > _BLNK__1.c__[j + kc * 
			100 - 101]) {
		    _BLNK__1.cmin[j + kc * 100 - 101] = _BLNK__1.c__[j + kc * 
			    100 - 101];
		}
		if (_BLNK__1.cmax[j + kc * 100 - 101] < _BLNK__1.c__[j + kc * 
			100 - 101]) {
		    _BLNK__1.cmax[j + kc * 100 - 101] = _BLNK__1.c__[j + kc * 
			    100 - 101];
		}
/* L320: */
		_BLNK__1.sumc[j + kc * 100 - 101] += _BLNK__1.c__[j + kc * 
			100 - 101];
	    }
	}
	if (_BLNK__1.nqprt == 0) {
	    goto L4500;
	}
	if (_BLNK__1.nstprt < _BLNK__1.itcprt) {
	    goto L4500;
	}
	if (_BLNK__1.lqcprt < _BLNK__1.nqctot) {
	    goto L4500;
	}
	qprint_();
L4500:
/*                                                                       LOOP279 */
/*                                                                       LOOP280 */
/*                                       END QUALITY CYCLE LOOP          LOOP281 */
/*                                                                       LOOP282 */
/* L548: */
	;
    }
    return 0;
} /* loopql_ */

