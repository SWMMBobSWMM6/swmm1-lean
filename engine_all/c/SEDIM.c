/* SEDIM.f -- translated by f2c (version 20200916).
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

Extern struct {
    real qin[150], bodin[150], susin[150], colin[150], qinst, qoust, qinstl, 
	    qoustl, storl, qouto, storo;
    integer isprin, ipol;
    real depmax, qomax, depth, aterm[11], ao2dt2[11], bdepth[11], bstor[11], 
	    dumstr[11], dumdep[11], volin[150], volout[150], stor, cumin, 
	    cumout, sbod, sss, scol, bodout, susout, colout;
    integer istmod, isttyp, istout;
    real qpump, dstart, dstop, dton, stormx, dtpump, dtmore, storf, aplan, 
	    cland, cstor, cps, ctotal, cpcuyd, cpacre;
    integer lp, jp, lprev, label;
    real detent[150], frac[150];
} stbk_;

#define stbk_1 stbk_

/* Table of constant values */

static integer c__11 = 11;

/* Subroutine */ int sedim_(void)
{
    /* Format strings */
    static char fmt_691[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. SEDIM)\002)";
    static char fmt_692[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. SEDIM)\002)";

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static real area;
    static integer kflag;
    static real breff, sreff, ovfra;
    extern /* Subroutine */ int interp_(real *, real *, integer *, real *, 
	    real *, integer *);
    static real factor;

    /* Fortran I/O blocks */
    static cilist io___7 = { 0, 6, 0, fmt_691, 0 };
    static cilist io___8 = { 0, 6, 0, fmt_692, 0 };


/*                                                                       SEDI 30 */
    switch (_BLNK__1.istor) {
	case 1:  goto L3600;
	case 2:  goto L3700;
    }
/*                   SED TANKS TO BE INSTALLED (NO ASSOCIATED STORAGE)   SEDI 32 */
L3600:
    area = _BLNK__1.seda * _BLNK__1.nsed;
    goto L3800;
/*                   SEDIMENTATION IN ASSOCIATED STORAGE UNIT            SEDI 35 */
/*                                                                       SEDI 36 */
L3700:
    interp_(_BLNK__1.adepth, _BLNK__1.aasurf, &c__11, &stbk_1.depth, &area, &
	    kflag);
/*                                                                       SEDI 38 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L902;
    }
/*       VOLSED = ??                                                     SEDI 41 */
/*                                                                       SEDI 42 */
L3800:
    ovfra = _BLNK__1.qqin[2] * 6.46e5f / area;
    if (ovfra <= 300.f) {
	ovfra = 300.f;
    }
    sreff = _BLNK__1.scin[2] * .06f / 190.f + .656f - (ovfra - 300.f) * .4f / 
	    2e3f;
    if (sreff >= .76f) {
	sreff = .76f;
    }
    if (sreff <= .3f) {
	sreff = .3f;
    }
    factor = tblk_1.dt * 5.3940999999999999f / 1440.f;
    _BLNK__1.ssrm[2] = sreff * _BLNK__1.scin[2] * _BLNK__1.qqin[2] * factor;
    breff = sreff * .55f;
    if (_BLNK__1.icl2 != 1) {
	goto L3805;
    }
    breff *= 1.15f;
/* ?    CALL KILL(VOLSED,SCIF,SCIN(3),QQIN(3),CCIN,CCOU)                  SEDI 53 */
/* C                  SOME OF ABOVE ARGUMENTS ARE NEEDED IN COMMON        SEDI 54 */
L3805:
    _BLNK__1.bdrm[2] = breff * _BLNK__1.bcin[2] * _BLNK__1.qqin[2] * factor;
    _BLNK__1.ssou[2] = _BLNK__1.ssin[2] - _BLNK__1.ssrm[2];
    _BLNK__1.bdou[2] = _BLNK__1.bdin[2] - _BLNK__1.bdrm[2];
    _BLNK__1.qqrm[2] = _BLNK__1.ssrm[2] * 20.f / (tblk_1.dt * 8.35f * 449.f);
    switch (_BLNK__1.istor) {
	case 1:  goto L3810;
	case 2:  goto L3820;
    }
L3810:
    if (_BLNK__1.qqrm[2] < .1f) {
	_BLNK__1.qqrm[2] = .1f;
    }
    _BLNK__1.warm[2] = _BLNK__1.qqrm[2] * tblk_1.dt * 60.f;
    _BLNK__1.waou[2] = _BLNK__1.wain[2] - _BLNK__1.warm[2];
    _BLNK__1.qqou[2] = _BLNK__1.qqin[2] - _BLNK__1.qqrm[2];
    goto L3850;
L3820:
    if (_BLNK__1.qqrm[2] < .1f && stbk_1.depth != 0.f) {
	_BLNK__1.qqrm[2] = .1f;
    }
    if (stbk_1.depth == 0.f) {
	_BLNK__1.qqrm[2] = 0.f;
    }
    _BLNK__1.warm[2] = _BLNK__1.qqrm[2] * tblk_1.dt * 60.f;
    _BLNK__1.waou[2] = _BLNK__1.wain[2] - _BLNK__1.warm[2];
    _BLNK__1.qqou[2] = _BLNK__1.qqin[2] - _BLNK__1.qqrm[2];
    if (_BLNK__1.waou[2] < 0.f) {
	_BLNK__1.waou[2] = 0.f;
    }
    if (_BLNK__1.qqou[2] < 0.f) {
	_BLNK__1.qqou[2] = 0.f;
    }
/*                   MASS BALANCE INEXACT IN THIS CASE                   SEDI 72 */
L3850:
    _BLNK__1.scrm[2] = _BLNK__1.ssrm[2] / (_BLNK__1.qqrm[2] * factor);
    _BLNK__1.bcrm[2] = _BLNK__1.bdrm[2] / (_BLNK__1.qqrm[2] * factor);
    _BLNK__1.scou[2] = _BLNK__1.ssou[2] / (_BLNK__1.qqou[2] * factor);
    _BLNK__1.bcou[2] = _BLNK__1.bdou[2] / (_BLNK__1.qqou[2] * factor);
/* ?      CL2UT   =                                                       SEDI 77 */
    goto L9999;
/*                                                                       SEDI 79 */
/* ------------------ ERROR MESSAGES -------------------------------------SEDI 80 */
/*                                                                       SEDI 81 */
L901:
    s_wsfe(&io___7);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       SEDI 86 */
L902:
    s_wsfe(&io___8);
    e_wsfe();
    s_stop("", (ftnlen)0);
/*                                                                       SEDI 91 */
/*                                                                       SEDI 92 */
L9999:
    return 0;
} /* sedim_ */

