/* TRCHEK.f -- translated by f2c (version 20200916).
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
    real conver;
    integer khour, kmin, l, kmod, nflag;
    real big, head1, head2, qdesyn, qqif, waou[7], wain[7], qqou[7], qqin[7], 
	    warm[7], qqrl, bdif, qqrm[7], bdou[7], bdin[7], bcou[7], bcin[7], 
	    bdrl, ssif, ssin[7], ssou[7], scou[7], scin[7], ssrm[7], ssrl, 
	    coif, corl, adepth[11], aasurf[11];
    integer itreat[7], istor, iprint, icost;
    real hrfd;
    integer modsiz, ichem, icl2;
    real screen, qqifmx, desf;
    integer irange, kntdf;
    real triba, seda, sqm, sreffh, breffh;
    integer nunith;
    real uareah, oprama;
    integer ichemh;
    real hm, voldaf;
    integer itable, modcst;
    real totcst, recirc, ovrdaf, tsurfa, ovrsed;
    integer nsed, jm[7];
    real wtrmt5;
    integer nscrn;
    real scrcap, suarea, fareab;
    integer nms;
    real areams, volcon, volsed, alumut, bdint[7], ssint[7], waint[7], bdout[
	    7], ssout[7], waout[7], warmt[7], bdrmt[7], ssrmt[7], chemut[8], 
	    cl2ut[8], qmod[20], wtrmt1, qqrmt[7], qqout[7], qqrmmx[7], qqoumx[
	    7], qqrmmn[7], qqoumn[7], bcrmt[7], bcout[7], bcrmmx[7], bcoumx[7]
	    , bcrmmn[7], bcoumn[7], scrmt[7], scout[7], scrmmx[7], scoumx[7], 
	    scrmmn[7], scoumn[7], bdrm[7], bcrm[7], scrm[7];
} _BLNK__;

#define _BLNK__1 _BLNK__

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int trchek_(void)
{
    /* Format strings */
    static char fmt_630[] = "(\0020 THE FOLLOWING COMBINATIONS OF TREATMENT "
	    "OPTIONS HAVE \002,\002BEEN SPECIFIED AS INADMISSABLE\002,\002 * "
	    "SIMULATION WILL THEREFORE BE DISCONTINUED\002,/,\0020       ITRE"
	    "AT    WITH    ITREAT\002,/)";
    static char fmt_631[] = "(\002 \002,9x,i2,6x,\002WITH\002,6x,i2)";
    static char fmt_610[] = "(\0020ISTOR = 02 IN THE INPUT DATA REQUIRES THA"
	    "T ITREAT(3) \002,\002BE SET TO 35 * NOT SO, SO SIMULATION IS DIS"
	    "CONTINUED\002)";
    static char fmt_640[] = "(\0020**** WARNING ****\002,/,\0020        THE "
	    "FOLLOWING COMBINATIONS OF TREATMENT \002,\002OPTIONS ARE CONSIDE"
	    "RED ECONOMICALLY INADVISEABLE\002,\002 - SIMULATION CONTINUES"
	    "\002,/,\0020       ITREAT    WITH    ITREAT\002,/)";
    static char fmt_650[] = "(\0020\002,5x,\002DT =\002,f10.2,\002 MIN. IS A"
	    "N UNACCEPTABLE\002,\002 VALUE WITH HIGH RATE FILTERS\002,/,\002"
	    " \002,10x,\002(REQUIRED TO BE EITHER 0.5, 1.0, 2.0,\002,\002 2.5"
	    ", 5.0, OR 10.0 MIN.)\002)";

    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static real e;
    static integer i__, k, kk;
    static real dt;
    static integer itr, itr100, kncomb, nocomb[15], noecon[10], nncomb, 
	    knecon, nnecon;

    /* Fortran I/O blocks */
    static cilist io___9 = { 0, 6, 0, fmt_630, 0 };
    static cilist io___10 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_610, 0 };
    static cilist io___15 = { 0, 6, 0, fmt_640, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_631, 0 };
    static cilist io___19 = { 0, 6, 0, fmt_650, 0 };


/*                                                                       TRCH 18 */
/*                   NNCOMB = NO. OF ILLEGAL COMBINATIONS                TRCH 19 */
/*                   NOCOMB = AN ILLEGAL COMBINATION PAIR                TRCH 20 */
/*                                                                       TRCH 21 */
    _BLNK__1.nflag = 1;
    kncomb = 0;
    nncomb = 11;
    nocomb[0] = 2211;
    nocomb[1] = 3111;
    nocomb[2] = 3211;
    nocomb[3] = 3311;
    nocomb[4] = 3411;
    nocomb[5] = 4211;
    nocomb[6] = 4311;
    nocomb[7] = 7211;
    nocomb[8] = 5233;
    nocomb[9] = 5234;
    nocomb[10] = 5243;
/*                                                                       TRCH 36 */
/* L1000: */
    i__1 = nncomb;
    for (i__ = 1; i__ <= i__1; ++i__) {
/* L2000: */
	for (k = 1; k <= 7; ++k) {
	    itr100 = _BLNK__1.itreat[k - 1] * 100;
	    itr = nocomb[i__ - 1] - itr100;
/* L3000: */
	    for (kk = 1; kk <= 7; ++kk) {
		if (_BLNK__1.itreat[kk - 1] != itr) {
		    goto L4000;
		}
		++kncomb;
		if (kncomb == 1) {
		    s_wsfe(&io___9);
		    e_wsfe();
		}
		s_wsfe(&io___10);
		do_fio(&c__1, (char *)&_BLNK__1.itreat[k - 1], (ftnlen)sizeof(
			integer));
		do_fio(&c__1, (char *)&itr, (ftnlen)sizeof(integer));
		e_wsfe();
L4000:
		;
	    }
/* L4100: */
	}
/* L4200: */
    }
/*                                                                       TRCH 54 */
    if (kncomb == 0) {
	goto L5000;
    }
    _BLNK__1.nflag = 0;
/*                                                                       TRCH 57 */
L5000:
    if (_BLNK__1.istor == 2 && _BLNK__1.itreat[2] != 35) {
	goto L25;
    }
    goto L6000;
L25:
    s_wsfe(&io___11);
    e_wsfe();
    _BLNK__1.nflag = 0;
/*                                                                       TRCH 64 */
/*                   NNECON = NO. OF UNECONOMIC COMBINATIONS             TRCH 65 */
/*                   NOECON = AN UNECONOMIC COMBINATION PAIR             TRCH 66 */
/*                                                                       TRCH 67 */
L6000:
    knecon = 0;
    nnecon = 8;
    noecon[0] = 4233;
    noecon[1] = 4234;
    noecon[2] = 5232;
    noecon[3] = 5235;
    noecon[4] = 5242;
    noecon[5] = 7232;
    noecon[6] = 7233;
    noecon[7] = 7235;
    i__1 = nnecon;
    for (i__ = 1; i__ <= i__1; ++i__) {
	for (k = 1; k <= 7; ++k) {
	    itr100 = _BLNK__1.itreat[k - 1] * 100;
	    itr = noecon[i__ - 1] - itr100;
	    for (kk = 1; kk <= 7; ++kk) {
		if (_BLNK__1.itreat[kk - 1] != itr) {
		    goto L8000;
		}
		++knecon;
		if (knecon == 1) {
		    s_wsfe(&io___15);
		    e_wsfe();
		}
		s_wsfe(&io___16);
		do_fio(&c__1, (char *)&_BLNK__1.itreat[k - 1], (ftnlen)sizeof(
			integer));
		do_fio(&c__1, (char *)&itr, (ftnlen)sizeof(integer));
		e_wsfe();
L8000:
		;
	    }
/* L8100: */
	}
/* L8200: */
    }
/*                                                                       TRCH 95 */
    if (_BLNK__1.itreat[3] != 43) {
	goto L9999;
    }
/*                                                                       TRCH 97 */
/*                   CHECK FOR DT-SIZE WITH HIGH RATE FILTERS            TRCH 98 */
    e = 1e-4f;
    if ((r__1 = dt - .5f, dabs(r__1)) < e) {
	goto L8500;
    }
    if ((r__1 = dt - 1.f, dabs(r__1)) < e) {
	goto L8500;
    }
    if ((r__1 = dt - 2.f, dabs(r__1)) < e) {
	goto L8500;
    }
    if ((r__1 = dt - 2.5f, dabs(r__1)) < e) {
	goto L8500;
    }
    if ((r__1 = dt - 5.f, dabs(r__1)) < e) {
	goto L8500;
    }
    if ((r__1 = dt - 10.f, dabs(r__1)) < e) {
	goto L8500;
    }
    s_wsfe(&io___19);
    do_fio(&c__1, (char *)&dt, (ftnlen)sizeof(real));
    e_wsfe();
    _BLNK__1.nflag = 0;
L8500:
    _BLNK__1.hrfd = 10.f / dt;
/*                   ADD CHECK FOR CL2 ADDED AT ONE LOCATION ONLY        TRCH113 */
/*                                                                       TRCH114 */
L9999:
    return 0;
} /* trchek_ */

