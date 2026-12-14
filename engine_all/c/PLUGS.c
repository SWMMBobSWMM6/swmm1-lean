/* PLUGS.f -- translated by f2c (version 20200916).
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

Extern struct {
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

/* Subroutine */ int plugs_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0020 A PART-PLUG = 0.  EXECUTION TERMINATED"
	    ".\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer l, m, nn;
    static real ril, sum, sum1, back, vikk, rijp, rilp, vokk, stot, sout, 
	    front;

    /* Fortran I/O blocks */
    static cilist io___6 = { 0, 6, 0, fmt_601, 0 };


/*                                                                       PLUG 15 */
/*                   GIVEN KDT, VOLIN, VOLOUT & STORE ARRAYS, KDT & LPREVPLUG 16 */
/*                   FINDS JP AND LP (NUMBERS OF FIRST AND LAST PART-PLUGPLUG 17 */
/*                   COMPUTES DETENT AND FRAC ARRAYS (KP=JP,LP)          PLUG 18 */
/*                   (SUBPROGRAM BY G.T.)                                PLUG 19 */
/*                                                                       PLUG 20 */
    tblk_1.dt *= 60.f;
    stbk_1.label = 0;
    stbk_1.lp = tblk_1.kdt;
    stbk_1.jp = stbk_1.lprev;
    vikk = stbk_1.volin[tblk_1.kdt - 1];
    vokk = stbk_1.volout[tblk_1.kdt - 1];
    sum1 = 0.f;
    sum = 0.f;
L1000:
    sum += stbk_1.volin[stbk_1.lp - 1];
    sum1 = sum + vokk - vikk;
    back = sum1 - stbk_1.stor;
    if (back > vokk) {
	goto L1100;
    }
    goto L1200;
L1100:
    back = vokk;
L1200:
    if (back < 0.f) {
	goto L1300;
    } else if (back == 0) {
	goto L1400;
    } else {
	goto L2000;
    }
L1300:
    --stbk_1.lp;
    if (stbk_1.lp - 1 >= 0) {
	goto L1000;
    } else {
	goto L5000;
    }
/*                                                                       PLUG 38 */
L1400:
    s_wsfe(&io___6);
    e_wsfe();
    s_stop("1400", (ftnlen)4);
/*                                                                       PLUG 42 */
L2000:
    if (vikk <= 0.f) {
	goto L4000;
    }
    if (stbk_1.lp == tblk_1.kdt) {
	goto L3000;
    }
/*                                                                       PLUG 45 */
/*                   GENERAL CASE                                        PLUG 46 */
/*                        A NUMBER OF PLUGS AND PART-PLUGS LEAVE         PLUG 47 */
/*                                                                       PLUG 48 */
    if (stbk_1.lp == 1) {
	goto L2500;
    }
    if (stbk_1.jp > 1) {
	goto L2800;
    }
    nn = stbk_1.jp + 1;
    if (nn == stbk_1.lp) {
	goto L2600;
    }
    sout = 0.f;
    m = stbk_1.lp - 1;
    nn = stbk_1.jp + 1;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
/* L2050: */
	sout += stbk_1.volin[l - 1];
    }
    sout += back;
    stot = sout + stbk_1.volin[stbk_1.jp - 1];
    if (stot >= vokk) {
	goto L2400;
    }
    stbk_1.frac[stbk_1.jp - 1] = 1.f;
L2100:
    rijp = (real) (tblk_1.kdt - stbk_1.jp);
    stbk_1.detent[stbk_1.jp - 1] = rijp * tblk_1.dt;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
	stbk_1.frac[l - 1] = 1.f;
	ril = (real) (tblk_1.kdt - l);
/* L2200: */
	stbk_1.detent[l - 1] = ril * tblk_1.dt;
    }
L2300:
    stbk_1.frac[stbk_1.lp - 1] = back / stbk_1.volin[stbk_1.lp - 1];
    rilp = (real) (tblk_1.kdt - stbk_1.lp);
    stbk_1.detent[stbk_1.lp - 1] = rilp * tblk_1.dt;
    stbk_1.lprev = stbk_1.lp;
    goto L9999;
/*                                                                       PLUG 73 */
L2400:
    front = vokk - sout;
    stbk_1.frac[stbk_1.jp - 1] = front / stbk_1.volin[stbk_1.jp - 1];
    goto L2100;
/*                                                                       PLUG 77 */
L2500:
    front = vokk - back;
    goto L2300;
/*                                                                       PLUG 80 */
L2600:
    sout = back + stbk_1.volin[stbk_1.jp - 1];
    if (sout >= vokk) {
	goto L2700;
    }
    stbk_1.frac[stbk_1.jp - 1] = 1.f;
    rijp = (real) (tblk_1.kdt - stbk_1.jp);
    stbk_1.detent[stbk_1.jp - 1] = rijp * tblk_1.dt;
    goto L2300;
/*                                                                       PLUG 87 */
L2700:
    front = vokk - back;
    stbk_1.frac[stbk_1.jp - 1] = front / stbk_1.volin[stbk_1.jp - 1];
    rijp = (real) (tblk_1.kdt - stbk_1.jp);
    stbk_1.detent[stbk_1.jp - 1] = rijp * tblk_1.dt;
    goto L2300;
/*                                                                       PLUG 93 */
L2800:
    if (stbk_1.lp == stbk_1.jp) {
	goto L4100;
    }
    nn = stbk_1.jp + 1;
    if (nn == stbk_1.lp) {
	goto L2700;
    }
    sout = 0.f;
    m = stbk_1.lp - 1;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
/* L2850: */
	sout += stbk_1.volin[l - 1];
    }
    sout += back;
    goto L2400;
/*                                                                       PLUG103 */
/*                   SPECIAL CASE                                        PLUG104 */
/*                        INFLOW PLUG LARGER THAN BASIN VOLUME           PLUG105 */
/*                                                                       PLUG106 */
L3000:
    if (stbk_1.lp == 1) {
	goto L3700;
    }
    if (stbk_1.jp > 1) {
	goto L3800;
    }
    nn = stbk_1.jp + 1;
    if (nn == stbk_1.lp) {
	goto L3500;
    }
    sout = 0.f;
    m = stbk_1.lp - 1;
    nn = stbk_1.jp + 1;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
/* L3050: */
	sout += stbk_1.volin[l - 1];
    }
    sout += back;
    stot = sout + stbk_1.volin[stbk_1.jp - 1];
    if (stot >= vokk) {
	goto L3400;
    }
    stbk_1.frac[stbk_1.jp - 1] = 1.f;
L3100:
    rijp = (real) (tblk_1.kdt - stbk_1.jp);
    stbk_1.detent[stbk_1.jp - 1] = rijp * tblk_1.dt;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
	stbk_1.frac[l - 1] = 1.f;
	ril = (real) (tblk_1.kdt - l);
/* L3200: */
	stbk_1.detent[l - 1] = ril * tblk_1.dt;
    }
L3300:
    stbk_1.frac[stbk_1.lp - 1] = back / stbk_1.volin[stbk_1.lp - 1];
    stbk_1.detent[stbk_1.lp - 1] = tblk_1.dt * stbk_1.stor / vikk;
    stbk_1.lprev = stbk_1.lp;
    goto L9999;
/*                                                                       PLUG130 */
L3400:
    front = vokk - sout;
    stbk_1.frac[stbk_1.jp - 1] = front / stbk_1.volin[stbk_1.jp - 1];
    goto L3100;
/*                                                                       PLUG134 */
L3500:
    sout = back + stbk_1.volin[stbk_1.jp - 1];
    rijp = (real) (tblk_1.kdt - stbk_1.jp);
    stbk_1.detent[stbk_1.jp - 1] = rijp * tblk_1.dt;
    if (sout >= vokk) {
	goto L3600;
    }
    stbk_1.frac[stbk_1.jp - 1] = 1.f;
    goto L3300;
/*                                                                       PLUG141 */
L3600:
    front = vokk - back;
    stbk_1.frac[stbk_1.jp - 1] = front / stbk_1.volin[stbk_1.jp - 1];
    goto L3300;
/*                                                                       PLUG145 */
L3700:
    front = vokk - back;
    stbk_1.frac[stbk_1.lp - 1] = back / vikk;
    stbk_1.detent[stbk_1.lp - 1] = tblk_1.dt * stbk_1.stor / vikk;
    stbk_1.lprev = stbk_1.lp;
    goto L9999;
/*                                                                       PLUG151 */
L3800:
    if (stbk_1.lp == stbk_1.jp) {
	goto L4100;
    }
    nn = stbk_1.jp + 1;
    if (nn == stbk_1.lp) {
	goto L3600;
    }
    sout = 0.f;
    m = stbk_1.lp - 1;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
/* L3850: */
	sout += stbk_1.volin[l - 1];
    }
    sout += back;
    front = vokk - sout;
    stbk_1.frac[stbk_1.jp - 1] = front / stbk_1.volin[stbk_1.jp - 1];
    goto L3100;
/*                                                                       PLUG163 */
/*                   SPECIAL END CONDITION                               PLUG164 */
/*                        NO INFLOW, OUTFLOW FROM STORAGE                PLUG165 */
/*                                                                       PLUG166 */
L4000:
    if (stbk_1.lp == stbk_1.jp) {
	goto L4100;
    }
    nn = stbk_1.jp + 1;
    if (nn == stbk_1.lp) {
	goto L4200;
    }
    sout = 0.f;
    m = stbk_1.lp - 1;
    i__1 = m;
    for (l = nn; l <= i__1; ++l) {
/* L4050: */
	sout += stbk_1.volin[l - 1];
    }
    sout = sout + sum - stbk_1.stor;
    goto L2400;
/*                                                                       PLUG176 */
L4100:
    stbk_1.frac[stbk_1.lp - 1] = back / stbk_1.volin[stbk_1.lp - 1];
    rilp = (real) (tblk_1.kdt - stbk_1.lp);
    stbk_1.detent[stbk_1.lp - 1] = rilp * tblk_1.dt;
    stbk_1.lprev = stbk_1.lp;
    goto L9999;
/*                                                                       PLUG182 */
L4200:
    front = vokk - back;
    stbk_1.frac[stbk_1.jp - 1] = front / stbk_1.volin[stbk_1.jp - 1];
    rilp = (real) (tblk_1.kdt - stbk_1.lp);
    stbk_1.detent[stbk_1.jp - 1] = rilp * tblk_1.dt;
    goto L2300;
/*                                                                       PLUG188 */
L5000:
    stbk_1.label = 5000;
    goto L9999;
/*                                                                       PLUG191 */
L9999:
    tblk_1.dt /= 60.f;
    return 0;
} /* plugs_ */

