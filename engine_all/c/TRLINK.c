/* TRLINK.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int trlink_(void)
{
/*                                                                       TRLI 17 */
    _BLNK__1.bdrmt[_BLNK__1.l - 1] += _BLNK__1.bdrm[_BLNK__1.l - 1];
    _BLNK__1.ssrmt[_BLNK__1.l - 1] += _BLNK__1.ssrm[_BLNK__1.l - 1];
    _BLNK__1.warmt[_BLNK__1.l - 1] += _BLNK__1.warm[_BLNK__1.l - 1];
    _BLNK__1.bdout[_BLNK__1.l - 1] += _BLNK__1.bdou[_BLNK__1.l - 1];
    _BLNK__1.ssout[_BLNK__1.l - 1] += _BLNK__1.ssou[_BLNK__1.l - 1];
    _BLNK__1.waout[_BLNK__1.l - 1] += _BLNK__1.waou[_BLNK__1.l - 1];
    if (_BLNK__1.irange == 0) {
	goto L5000;
    }
    if (_BLNK__1.qqrm[_BLNK__1.l - 1] > _BLNK__1.qqrmmx[_BLNK__1.l - 1]) {
	_BLNK__1.qqrmmx[_BLNK__1.l - 1] = _BLNK__1.qqrm[_BLNK__1.l - 1];
    }
    if (_BLNK__1.bcrm[_BLNK__1.l - 1] > _BLNK__1.bcrmmx[_BLNK__1.l - 1]) {
	_BLNK__1.bcrmmx[_BLNK__1.l - 1] = _BLNK__1.bcrm[_BLNK__1.l - 1];
    }
    if (_BLNK__1.scrm[_BLNK__1.l - 1] > _BLNK__1.scrmmx[_BLNK__1.l - 1]) {
	_BLNK__1.scrmmx[_BLNK__1.l - 1] = _BLNK__1.scrm[_BLNK__1.l - 1];
    }
    if (_BLNK__1.qqou[_BLNK__1.l - 1] > _BLNK__1.qqoumx[_BLNK__1.l - 1]) {
	_BLNK__1.qqoumx[_BLNK__1.l - 1] = _BLNK__1.qqou[_BLNK__1.l - 1];
    }
    if (_BLNK__1.bcou[_BLNK__1.l - 1] > _BLNK__1.bcoumx[_BLNK__1.l - 1]) {
	_BLNK__1.bcoumx[_BLNK__1.l - 1] = _BLNK__1.bcou[_BLNK__1.l - 1];
    }
    if (_BLNK__1.scou[_BLNK__1.l - 1] > _BLNK__1.scoumx[_BLNK__1.l - 1]) {
	_BLNK__1.scoumx[_BLNK__1.l - 1] = _BLNK__1.scou[_BLNK__1.l - 1];
    }
    if (_BLNK__1.qqrm[_BLNK__1.l - 1] < _BLNK__1.qqrmmn[_BLNK__1.l - 1]) {
	_BLNK__1.qqrmmn[_BLNK__1.l - 1] = _BLNK__1.qqrm[_BLNK__1.l - 1];
    }
    if (_BLNK__1.bcrm[_BLNK__1.l - 1] < _BLNK__1.bcrmmn[_BLNK__1.l - 1]) {
	_BLNK__1.bcrmmn[_BLNK__1.l - 1] = _BLNK__1.bcrm[_BLNK__1.l - 1];
    }
    if (_BLNK__1.scrm[_BLNK__1.l - 1] < _BLNK__1.scrmmn[_BLNK__1.l - 1]) {
	_BLNK__1.scrmmn[_BLNK__1.l - 1] = _BLNK__1.scrm[_BLNK__1.l - 1];
    }
    if (_BLNK__1.qqou[_BLNK__1.l - 1] < _BLNK__1.qqoumn[_BLNK__1.l - 1]) {
	_BLNK__1.qqoumn[_BLNK__1.l - 1] = _BLNK__1.qqou[_BLNK__1.l - 1];
    }
    if (_BLNK__1.bcou[_BLNK__1.l - 1] < _BLNK__1.bcoumn[_BLNK__1.l - 1]) {
	_BLNK__1.bcoumn[_BLNK__1.l - 1] = _BLNK__1.bcou[_BLNK__1.l - 1];
    }
    if (_BLNK__1.scou[_BLNK__1.l - 1] < _BLNK__1.scoumn[_BLNK__1.l - 1]) {
	_BLNK__1.scoumn[_BLNK__1.l - 1] = _BLNK__1.scou[_BLNK__1.l - 1];
    }
    _BLNK__1.qqrmt[_BLNK__1.l - 1] += _BLNK__1.qqrm[_BLNK__1.l - 1];
    _BLNK__1.bcrmt[_BLNK__1.l - 1] += _BLNK__1.bcrm[_BLNK__1.l - 1];
    _BLNK__1.scrmt[_BLNK__1.l - 1] += _BLNK__1.scrm[_BLNK__1.l - 1];
    _BLNK__1.qqout[_BLNK__1.l - 1] += _BLNK__1.qqou[_BLNK__1.l - 1];
    _BLNK__1.bcout[_BLNK__1.l - 1] += _BLNK__1.bcou[_BLNK__1.l - 1];
    _BLNK__1.scout[_BLNK__1.l - 1] += _BLNK__1.scou[_BLNK__1.l - 1];
L5000:
    if (_BLNK__1.l == 7) {
	goto L9999;
    }
/*                                                                       TRLI 44 */
    _BLNK__1.wain[_BLNK__1.l] = _BLNK__1.waou[_BLNK__1.l - 1];
    _BLNK__1.qqin[_BLNK__1.l] = _BLNK__1.qqou[_BLNK__1.l - 1];
    _BLNK__1.bdin[_BLNK__1.l] = _BLNK__1.bdou[_BLNK__1.l - 1];
    _BLNK__1.bcin[_BLNK__1.l] = _BLNK__1.bcou[_BLNK__1.l - 1];
    _BLNK__1.ssin[_BLNK__1.l] = _BLNK__1.ssou[_BLNK__1.l - 1];
    _BLNK__1.scin[_BLNK__1.l] = _BLNK__1.scou[_BLNK__1.l - 1];
/*                                                                       TRLI 51 */
L9999:
    return 0;
} /* trlink_ */

