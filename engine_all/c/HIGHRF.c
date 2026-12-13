/* HIGHRF.f -- translated by f2c (version 20200916).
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
    integer irange, kntof;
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

Extern struct {
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

/* Table of constant values */

static doublereal c_b8 = 1.18;

/* Subroutine */ int highrf_(void)
{
    /* Format strings */
    static char fmt_4310[] = "";
    static char fmt_4320[] = "";
    static char fmt_4330[] = "";
    static char fmt_4340[] = "";
    static char fmt_4350[] = "";

    /* System generated locals */
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *);

    /* Local variables */
    static real h__, s, h1, s1, ds, ho, ds1, hcl, dbod, sbod, opra;
    static integer label;
    static real breff, sreff;
    static integer kdtbw, ndtbw;
    static real breff2, factr1, sreff1, sreff2, factor, chemuh, alumuh;

    /* Assigned format variables */
    static char *label_fmt;

/*                                                                       HIGH 18 */
/* C                  ACCORDING TO AJB, THIS SUBROUTINE                   HIGH 19 */
/* C                  IS ONLY VALID FOR DT = 10 MIN.                      HIGH 20 */
/* C                  FIX UP FOR TIME GIVEN IN SUBRT. TRCHEK              HIGH 21 */
/* C                                                                      HIGH 22 */
    if (tblk_1.kdt > 1) {
	goto L4300;
    }
    label = 0;
    label_fmt = fmt_4310;
    ndtbw = _BLNK__1.hrfd * _BLNK__1.nunith - 1.f;
    sbod = 0.f;
    s = 0.f;
/*                   S      = SOLIDS HELD IN FILTER (LB/SQ.FT)           HIGH 28 */
/*                                                                       HIGH 29 */
L4300:
    switch (label) {
	case 0: goto L4310;
	case 1: goto L4320;
	case 2: goto L4330;
	case 3: goto L4340;
	case 4: goto L4350;
    }
/*                   INITIALLY, BEFORE ANY BACKWASH IS NECESSARY         HIGH 31 */
L4310:
    factor = s * 20.f / _BLNK__1.sqm;
    if (factor > 1.f) {
	factor = 1.f;
    }
    sreff = _BLNK__1.sreffh * .5f * (factor + 1.f);
    breff = _BLNK__1.breffh * .5f * (factor + 1.f);
/*                                                                       HIGH 36 */
    _BLNK__1.scou[3] = _BLNK__1.scin[3] * (1.f - sreff);
    _BLNK__1.bcou[3] = _BLNK__1.bcin[3] * (1.f - breff);
    _BLNK__1.qqou[3] = _BLNK__1.qqin[3];
    opra = _BLNK__1.qqin[3] * 449.f / (_BLNK__1.nunith * _BLNK__1.uareah);
    ds = _BLNK__1.scin[3] * sreff * (opra / 695.f) * 8.35f * (tblk_1.dt / 
	    1440.f);
    s += ds;
    d__1 = (doublereal) (opra / _BLNK__1.oprama);
    ho = pow_dd(&d__1, &c_b8) * .4f * _BLNK__1.hm;
    hcl = opra / _BLNK__1.oprama * (s / _BLNK__1.sqm) * .6f * _BLNK__1.hm;
    h__ = ho + hcl;
/*                                                                       HIGH 46 */
    h1 = _BLNK__1.hm * .9f * (_BLNK__1.nunith - 1) / _BLNK__1.nunith;
    if (h__ >= h1) {
	label = 1;
	label_fmt = fmt_4320;
    }
    _BLNK__1.qqrm[3] = 0.f;
    _BLNK__1.bcrm[3] = _BLNK__1.big;
    _BLNK__1.scrm[3] = _BLNK__1.big;
    goto L4390;
/*                   FIRST TIMESTEP OF BACKWASH                          HIGH 53 */
L4320:
    kdtbw = 0;
    label = 2;
    label_fmt = fmt_4330;
    s1 = 0.f;
    opra = _BLNK__1.qqin[3] * 449.f / (_BLNK__1.uareah * (_BLNK__1.nunith - 1)
	    );
    ds = _BLNK__1.scin[3] * sreff * (opra / 695.f) * 8.35f * (tblk_1.dt / 
	    1440.f);
    s += ds;
    _BLNK__1.scou[3] = _BLNK__1.scin[3] * (1.f - sreff);
    _BLNK__1.bcou[3] = _BLNK__1.bcin[3] * (1.f - breff);
L4325:
    _BLNK__1.qqrm[3] = _BLNK__1.uareah * 15.f / 449.f;
    _BLNK__1.qqou[3] = _BLNK__1.qqin[3] - _BLNK__1.qqrm[3];
    _BLNK__1.scrm[3] = _BLNK__1.uareah * s * 1440.f / (_BLNK__1.qqrm[3] * 
	    10.f * .646f * 8.35f);
    dbod = _BLNK__1.bcin[3] * breff * (opra / 659.f) * 8.35f * 
	    .0069444444444444441f;
    sbod += dbod;
    _BLNK__1.bcrm[3] = _BLNK__1.uareah * sbod * 1440.f / (_BLNK__1.qqrm[3] * 
	    10.f * .646f * 8.35f);
    goto L4390;
/*                   SUBSEQUENT TIMESTEPS OF BACKWASH                    HIGH 69 */
L4330:
    ++kdtbw;
    if (kdtbw >= ndtbw) {
	label = 3;
	label_fmt = fmt_4340;
    }
    sreff2 = (_BLNK__1.nunith + .5f - 1.f) * sreff / _BLNK__1.nunith;
    breff2 = (_BLNK__1.nunith + .5f - 1.f) * breff / _BLNK__1.nunith;
    _BLNK__1.scou[3] = _BLNK__1.scin[3] * (1.f - sreff2);
    _BLNK__1.bcou[3] = _BLNK__1.bcin[3] * (1.f - breff2);
    ds = _BLNK__1.scin[3] * sreff * (opra / 695.f) * 8.35f * 
	    .0069444444444444441f;
    s += ds;
    factr1 = s1 * 20.f / _BLNK__1.sqm;
    if (factr1 >= 1.f) {
	factr1 = 1.f;
    }
    sreff1 = sreff * .5f * (factr1 + 1.f);
    ds1 = _BLNK__1.scin[3] * sreff1 * (opra / 695.f) * 8.35f * 
	    .0069444444444444441f;
    s1 += ds1;
    goto L4325;
/*                   FIRST TIMESTEP AFTER BACKWASH COMPLETED             HIGH 84 */
L4340:
    label = 4;
    label_fmt = fmt_4350;
    sreff2 = (_BLNK__1.nunith + .5f - 1.f) * sreff / _BLNK__1.nunith;
    breff2 = (_BLNK__1.nunith + .5f - 1.f) * breff / _BLNK__1.nunith;
    _BLNK__1.scou[3] = _BLNK__1.scin[3] * (1.f - sreff2);
    _BLNK__1.bcou[3] = _BLNK__1.bcin[3] * (1.f - breff2);
    _BLNK__1.qqrm[3] = 0.f;
    _BLNK__1.qqou[3] = _BLNK__1.qqin[3];
    ds1 = _BLNK__1.scin[3] * sreff1 * (opra / 695.f) * 8.35f * 
	    .0069444444444444441f;
    s1 += ds1;
    _BLNK__1.scrm[3] = _BLNK__1.big;
    _BLNK__1.bcrm[3] = _BLNK__1.big;
    goto L4390;
/*                   SUBSEQUENT TIMESTEPS AFTER BACKWASH COMPLETION      HIGH 97 */
L4350:
    factor = 1.f;
    sreff = _BLNK__1.sreffh * .5f * (factor + 1.f);
    breff = _BLNK__1.breffh * .5f * (factor + 1.f);
    _BLNK__1.scou[3] = _BLNK__1.scin[3] * (1.f - sreff);
    _BLNK__1.bcou[3] = _BLNK__1.bcin[3] * (1.f - breff);
    _BLNK__1.qqou[3] = _BLNK__1.qqin[3];
    opra = _BLNK__1.qqin[3] * 449.f / (_BLNK__1.nunith * _BLNK__1.uareah);
    ds1 = _BLNK__1.scin[3] * sreff1 * (opra / 695.f) * 8.35f * 
	    .0069444444444444441f;
    s1 += ds1;
    _BLNK__1.qqrm[3] = 0.f;
    _BLNK__1.scrm[3] = _BLNK__1.big;
    _BLNK__1.bcrm[3] = _BLNK__1.big;
    d__1 = (doublereal) (opra / _BLNK__1.oprama);
    ho = pow_dd(&d__1, &c_b8) * .4f * _BLNK__1.hm;
    hcl = opra / _BLNK__1.oprama * (s1 / _BLNK__1.sqm) * .6f * _BLNK__1.hm;
    h__ = ho + hcl;
    if (h__ < _BLNK__1.hm) {
	goto L4390;
    }
    sbod = 0.f;
    s = s1;
    label = 1;
/*                                                                       HIGH117 */
/*                   ALL TIMESTEPS                                       HIGH118 */
L4390:
    _BLNK__1.bdou[3] = _BLNK__1.qqou[3] * _BLNK__1.bcou[3] * .646f * 8.35f * 
	    tblk_1.dt / 1440.f;
    _BLNK__1.ssou[3] = _BLNK__1.qqou[3] * _BLNK__1.scou[3] * .646f * 8.35f * 
	    tblk_1.dt / 1440.f;
    _BLNK__1.bdrm[3] = _BLNK__1.bdin[3] - _BLNK__1.bdou[3];
    _BLNK__1.ssrm[3] = _BLNK__1.ssin[3] - _BLNK__1.ssou[3];
    _BLNK__1.warm[3] = _BLNK__1.qqrm[3] * tblk_1.dt * 60.f;
    _BLNK__1.waou[3] = _BLNK__1.wain[3] - _BLNK__1.warm[3];
/*                  DOSE POLYMERS AT 4 MG/L AND ALUM AT 150 MG/L         HIGH125 */
    chemuh = _BLNK__1.qqin[3] * .646f * 8.35f * 4.f * tblk_1.dt / 1440.f;
    alumuh = _BLNK__1.qqin[3] * .646f * 8.35f * 150.f * tblk_1.dt / 1440.f;
    _BLNK__1.chemut[3] += chemuh;
    _BLNK__1.alumut += alumuh;
/*                                                                       HIGH130 */
    return 0;
} /* highrf_ */

