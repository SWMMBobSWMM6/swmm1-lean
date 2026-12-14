/* STRAGE.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static integer c__1 = 1;
static integer c__11 = 11;

/* Subroutine */ int strage_(void)
{
    /* Format strings */
    static char fmt_601[] = "(\0021STORAGE SOLUTION FOR\002,i4,\002 TIME-STE"
	    "PS FOLLOWS\002,\002, ON A STEP-BY-STEP BASIS\002,//)";
    static char fmt_602[] = "(\0020U STP TIME INFLOW OUTFLOW  STORAGE DEPT"
	    "H\002,2x,\002IN: BOD\002,5x,\002SS STOR: BOD\002,7x,\002SS\002,4"
	    "x,\002BOD\002,5x,\002SS OUT: BOD\002,5x,\002SS\002,4x,\002BOD"
	    "\002,5x,\002SS\002,2x,\002 J   L\002,/,\002 N NO (MIN)  (CFS)  ("
	    "CFS)   (CU.FT) (FT.)\002,5x,\002(LB)   (LB)\002,6x,\002(LB)\002,"
	    "5x,\002(LB) (MG/L) (MG/L)\002,5x,\002(LB)   (LB) (MG/L) (MG/L"
	    ")\002,2x,\002 P   P\002,/)";
    static char fmt_603[] = "(\002    0   0.0    0.0\002,f7.1,f10.0,f6.2)";
    static char fmt_604[] = "(\002   \002)";
    static char fmt_605[] = "(\002 \002,60x,\002NEW DSTART =\002,f6.2,\002 F"
	    "T.\002)";
    static char fmt_606[] = "(\002 \002,i4,f6.1,2f7.1,f10.0,f6.2,2x,2f7.1,f1"
	    "0.1,f9.1,2f7.1,f9.1,3f7.1,2i4)";
    static char fmt_666[] = "(\002 \002,40x,\002COLIN= \002,1pe9.2,\002SCOL("
	    "MPN)=\002,e9.2,\002CONC=\002,e9.2,\002COLOUT=\002,e9.2,\002CONC"
	    "=\002,e9.2)";
    static char fmt_607[] = "(\0020\002,/,\002 \002,26x,\002FOR THESE\002,"
	    "i4,\002 TIME STEPS \002,/,\002 \002,36x,\002CUMULATIVE INFLOW  "
	    "=\002,f12.0,\002 CU.FT.\002,/,\002 \002,36x,\002CUMULATIVE OUTFL"
	    "OW =\002,f12.0,\002 CU.FT.\002)";
    static char fmt_692[] = "(\002 \002,14x,\002BUFFER VOLUME BETWEEN LEVELS"
	    " DSTART AND DSTOP \002,\002IS TOO SMALL,\002,/,\002 \002,14x,"
	    "\002RESULTING IN NEGATIVE VOLOUT (AND FON).\002)";
    static char fmt_693[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS LESS THAN LOWEST VALUE ON CURVE (IN SUBRT. STORAG)\002)";
    static char fmt_694[] = "(\0020 *** TERMINATE - INPUT TO INTERP PROCEDUR"
	    "E IS GREATER THAN LARGEST VALUE ON CURVE (IN SUBRT. STORAG)\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, k, kp;
    static real fon, sssc;
    static integer kflag;
    static real sbodc, scolc;
    extern /* Subroutine */ int plugs_(void);
    static real storz, time2m, bodcot, depthl, colcot, depthz;
    extern /* Subroutine */ int interp_(real *, real *, integer *, real *, 
	    real *, integer *);
    static real sscout;
    extern /* Subroutine */ int sroute_(void);
    static real rktstp, volouz;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___2 = { 0, 6, 0, fmt_602, 0 };
    static cilist io___6 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___14 = { 0, 6, 0, fmt_605, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_606, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_666, 0 };
    static cilist io___25 = { 0, 6, 0, fmt_606, 0 };
    static cilist io___26 = { 0, 6, 0, fmt_604, 0 };
    static cilist io___27 = { 0, 6, 0, fmt_607, 0 };
    static cilist io___28 = { 0, 6, 0, fmt_692, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_693, 0 };
    static cilist io___30 = { 0, 6, 0, fmt_694, 0 };


/*                                                                       STRA 15 */
    tblk_1.dt *= 60.f;
    if (tblk_1.kdt > 1) {
	goto L1300;
    }
/*                                                                       STRA 18 */
    if (stbk_1.isprin > 0) {
	goto L1100;
    }
    goto L1200;
/*                                                                       STRA 21 */
L1100:
    s_wsfe(&io___1);
    do_fio(&c__1, (char *)&tblk_1.ndt, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___2);
    e_wsfe();
/*                                                                       STRA 32 */
L1200:
    stbk_1.stormx = 0.f;
    stbk_1.lprev = 1;
    stbk_1.sbod = 0.f;
    stbk_1.sss = 0.f;
    stbk_1.scol = 0.f;
    stbk_1.stor = stbk_1.storo;
    for (i__ = 1; i__ <= 11; ++i__) {
	stbk_1.dumstr[i__ - 1] = stbk_1.bstor[i__ - 1];
/* L1230: */
	stbk_1.dumdep[i__ - 1] = stbk_1.bdepth[i__ - 1];
    }
/*                                                                       STRA 42 */
    interp_(stbk_1.dumstr, stbk_1.dumdep, &c__11, &stbk_1.stor, &stbk_1.depth,
	     &kflag);
/*                                                                       STRA 44 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L902;
    }
/*                                                                       STRA 47 */
    depthl = stbk_1.depth;
    if (stbk_1.isprin < 1) {
	goto L1250;
    }
    s_wsfe(&io___6);
    do_fio(&c__1, (char *)&stbk_1.qouto, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.storo, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.depth, (ftnlen)sizeof(real));
    e_wsfe();
L1250:
    s_wsfe(&io___7);
    e_wsfe();
/* ------------                                                           STRA 55 */
L1300:
    for (i__ = 1; i__ <= 11; ++i__) {
	stbk_1.dumstr[i__ - 1] = stbk_1.bstor[i__ - 1];
/* L1350: */
	stbk_1.dumdep[i__ - 1] = stbk_1.bdepth[i__ - 1];
    }
    rktstp = (real) tblk_1.kdt;
    time2m = tblk_1.dt * rktstp / 60.f;
    stbk_1.bodout = 0.f;
    stbk_1.susout = 0.f;
    stbk_1.colout = 0.f;
/*                                                                       STRA 64 */
    if (stbk_1.istout == 5 || stbk_1.istout == 6) {
	goto L2000;
    }
    goto L3000;
/* ------------                                                           STRA 67 */
L2000:
    if (tblk_1.kdt > 1) {
	goto L2100;
    }
    stbk_1.qinstl = 0.f;
    stbk_1.qoustl = stbk_1.qouto;
    stbk_1.storl = stbk_1.storo;
    stbk_1.cumin = 0.f;
    stbk_1.cumout = 0.f;
    stbk_1.stor = stbk_1.storo;
    stbk_1.lp = 0;
    stbk_1.jp = 0;
    stbk_1.dton = 0.f;
/*                                                                       STRA 78 */
L2100:
    stbk_1.volin[tblk_1.kdt - 1] = tblk_1.dt * .5f * (stbk_1.qinstl + 
	    stbk_1.qinst);
    volouz = tblk_1.dt * stbk_1.qoustl;
    storz = stbk_1.storl + stbk_1.volin[tblk_1.kdt - 1] - volouz;
/*                                                                       STRA 82 */
    interp_(stbk_1.dumstr, stbk_1.dumdep, &c__11, &storz, &depthz, &kflag);
/*                                                                       STRA 84 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L902;
    }
/*                                                                       STRA 87 */
/*   ***             THE FOLLOWING STATEMENTS, ABOVE 2150, ARE TEMPORARY STRA 88 */
/*                                                                       STRA 89 */
    if (stbk_1.qinst > stbk_1.qpump && stbk_1.qoustl == 0.f) {
	goto L2120;
    }
    goto L2150;
L2120:
    fon = (stbk_1.qinst - stbk_1.qpump) / (stbk_1.qinst - stbk_1.qinstl);
    stbk_1.dstart = depthz * (1.f - fon) + fon * depthl;
    stbk_1.dton += fon;
    s_wsfe(&io___14);
    do_fio(&c__1, (char *)&stbk_1.dstart, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       STRA100 */
L2150:
    if (stbk_1.qoustl == 0.f && depthz > stbk_1.dstart) {
	goto L2200;
    }
    if (stbk_1.qoustl > 0.f && depthz < stbk_1.dstop) {
	goto L2300;
    }
    stbk_1.qoust = stbk_1.qoustl;
    stbk_1.volout[tblk_1.kdt - 1] = volouz;
    stbk_1.stor = storz;
    stbk_1.depth = depthz;
    goto L2500;
/*                                                                       STRA110 */
L2200:
    fon = (depthz - stbk_1.dstart) / (depthz - depthl);
    stbk_1.qoust = stbk_1.qpump;
    goto L2400;
/*                                                                       STRA114 */
L2300:
    fon = (depthl - stbk_1.dstop) / (depthl - depthz);
    stbk_1.qoust = 0.f;
/*                                                                       STRA117 */
L2400:
    if (fon < 0.f) {
	goto L8100;
    }
    stbk_1.volout[tblk_1.kdt - 1] = fon * tblk_1.dt * stbk_1.qpump;
    stbk_1.stor = stbk_1.storl + stbk_1.volin[tblk_1.kdt - 1] - stbk_1.volout[
	    tblk_1.kdt - 1];
/*                                                                       STRA121 */
    interp_(stbk_1.dumstr, stbk_1.dumdep, &c__11, &stbk_1.stor, &stbk_1.depth,
	     &kflag);
/*                                                                       STRA123 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L902;
    }
/*                                                                       STRA126 */
L2500:
    stbk_1.cumin += stbk_1.volin[tblk_1.kdt - 1];
    stbk_1.cumout += stbk_1.volout[tblk_1.kdt - 1];
    stbk_1.qinstl = stbk_1.qinst;
    stbk_1.qoustl = stbk_1.qoust;
    depthl = stbk_1.depth;
    stbk_1.storl = stbk_1.stor;
    if (tblk_1.kdt == tblk_1.ndt) {
	stbk_1.storf = stbk_1.stor;
    }
    if (stbk_1.stor > stbk_1.stormx) {
	stbk_1.stormx = stbk_1.stor;
    }
    if (stbk_1.qoust > 0.f) {
	stbk_1.dton += 1.f;
    }
    goto L4000;
/* ------------                                                           STRA137 */
/*                                                                       STRA138 */
L3000:
    sroute_();
/*                                                                       STRA140 */
    interp_(stbk_1.dumstr, stbk_1.dumdep, &c__11, &stbk_1.stor, &stbk_1.depth,
	     &kflag);
/*                                                                       STRA142 */
    if (kflag == -10) {
	goto L901;
    }
    if (kflag == 10) {
	goto L902;
    }
/*                                                                       STRA145 */
/*                   COMPUTE SEDIMENT AND BOD OUTFLOW                    STRA146 */
/*                                                                       STRA147 */
/*                                                                       STRA148 */
/*                   DETERMINE PLUG FRACTIONS AND DETENTION TIMES        STRA149 */
/*                                                                       STRA150 */
/*                   CUMIN  = CUMULATIVE INFLOW (CU.FT.) SINCE T = 0     STRA151 */
/*                   CUMOUT = CUMULATIVE OUTFLOW (CU.FT.) SINCE T = 0    STRA152 */
/*                   SSIN   = SS INFLOW (LB) IN THIS TIME-STEP           STRA153 */
/*                   BODIN  = BOD INFLOW (LB) IN THIS TIME-STEP          STRA154 */
/*                   SBOD   = BOD (LB) IN RESERVOIR                      STRA155 */
/*                   SSS    = SS  (LB) IN RESERVOIR                      STRA156 */
/*                   BODOUT = BOD OUTFLOW (LB)                           STRA157 */
/*                   SUSOUT = SS  OUTFLOW (LB)                           STRA158 */
/*                   BODCOT = BOD OUTFLOW CONC. (MG/L)                   STRA159 */
/*                   SSCOUT = SS  OUTFLOW CONC. (MG/L)                   STRA160 */
/*                   SBODC  = BOD CONC. (MG/L) AVG. IN RESERVOIR         STRA161 */
/*                   SSSC   = SS  CONC. (MG/L) AVG. IN RESERVOIR         STRA162 */
/*                   MG/L   = 16050*(LB/CU.FT.)                          STRA163 */
/*                                                                       STRA164 */
/* L3100: */
    if (tblk_1.kdt > 1) {
	goto L3200;
    }
    stbk_1.volin[0] = stbk_1.qinst * .5f * tblk_1.dt;
    stbk_1.volout[0] = (stbk_1.qoust + stbk_1.qouto) * .5f * tblk_1.dt;
    stbk_1.cumin = stbk_1.volin[0];
    stbk_1.cumout = stbk_1.volout[0];
    stbk_1.sbod = 0.f;
    stbk_1.sss = 0.f;
    stbk_1.scol = 0.f;
    stbk_1.lprev = 1;
    stbk_1.jp = 0;
    stbk_1.lp = 0;
    goto L4000;
L3200:
    stbk_1.volin[tblk_1.kdt - 1] = (stbk_1.qinst + stbk_1.qinstl) * .5f * 
	    tblk_1.dt;
    stbk_1.volout[tblk_1.kdt - 1] = (stbk_1.qoust + stbk_1.qoustl) * .5f * 
	    tblk_1.dt;
    stbk_1.cumin += stbk_1.volin[tblk_1.kdt - 1];
    stbk_1.cumout += stbk_1.volout[tblk_1.kdt - 1];
/* ------------                                                           STRA181 */
L4000:
    if (stbk_1.volout[tblk_1.kdt - 1] <= 0.f) {
	goto L4200;
    }
/*                                                                       STRA183 */
    plugs_();
/*                                                                       STRA185 */
    if (stbk_1.label == 5000) {
	goto L4200;
    }
/*                                                                       STRA187 */
/*                   NOW HAVE, FOR EACH PLUG (FOR KP=JP,LP), ..          STRA188 */
/*                        FRAC(KP),DETENT(KP)                            STRA189 */
/*                                                                       STRA190 */
/*                   MODEL ASSUMES..                                     STRA191 */
/*                        NO SCOUR WITHIN BASIN                          STRA192 */
/*                                                                       STRA193 */
/*                   BRANCH FOR TYPE OF BASIN FLOW (IPOL)                STRA194 */
/*                                                                       STRA195 */
    k = stbk_1.ipol;
    switch (k) {
	case 1:  goto L4100;
	case 2:  goto L4180;
    }
/*                                                                       STRA198 */
/*                   IPOL=1 ASSUMES 100% EFFICIENT PLUG FLOW             STRA199 */
/*                                                                       STRA200 */
L4100:
    i__1 = stbk_1.lp;
    for (kp = stbk_1.jp; kp <= i__1; ++kp) {
	stbk_1.bodout += stbk_1.bodin[kp - 1] * stbk_1.frac[kp - 1];
	stbk_1.colout += stbk_1.colin[kp - 1] * stbk_1.frac[kp - 1];
/* L4150: */
	stbk_1.susout += stbk_1.susin[kp - 1] * stbk_1.frac[kp - 1];
    }
/*                                                                       STRA205 */
    bodcot = stbk_1.bodout * 16050.f / stbk_1.volout[tblk_1.kdt - 1];
    sscout = stbk_1.susout * 16050.f / stbk_1.volout[tblk_1.kdt - 1];
    colcot = stbk_1.colout / (stbk_1.volout[tblk_1.kdt - 1] * 283.2f);
    goto L4300;
/*                                                                       STRA210 */
/*                   IPOL=2 ASSUMES 100% MIXING                          STRA211 */
/*                                                                       STRA212 */
/*                                                                       STRA213 */
/*                   FOR THIS CASE, DON'T REALLY NEED SUBROUTINE PLUGS,  STRA214 */
/*                   OR (KDT) ON VOLIN, VOLOUT, SSIN, BODIN.             STRA215 */
/*                                                                       STRA216 */
L4180:
    bodcot = sbodc;
    sscout = sssc;
    colcot = scolc;
    stbk_1.bodout = bodcot * stbk_1.volout[tblk_1.kdt - 1] / 16050.f;
    stbk_1.susout = sscout * stbk_1.volout[tblk_1.kdt - 1] / 16050.f;
    stbk_1.colout = colcot * stbk_1.volout[tblk_1.kdt - 1] * 283.2f;
    goto L4300;
/*                                                                       STRA224 */
L4200:
    bodcot = 0.f;
    sscout = 0.f;
    colcot = 0.f;
    if (stbk_1.lprev > 1) {
	goto L4300;
    }
    stbk_1.lp = 0;
    stbk_1.jp = 0;
/*                                                                       STRA231 */
L4300:
    stbk_1.sbod = stbk_1.sbod - stbk_1.bodout + stbk_1.bodin[tblk_1.kdt - 1];
    stbk_1.sss = stbk_1.sss - stbk_1.susout + stbk_1.susin[tblk_1.kdt - 1];
    stbk_1.scol = stbk_1.scol - stbk_1.colout + stbk_1.colin[tblk_1.kdt - 1];
    if (stbk_1.stor == 0.f) {
	goto L4350;
    }
    sbodc = stbk_1.sbod * 16050.f / stbk_1.stor;
    sssc = stbk_1.sss * 16050.f / stbk_1.stor;
    scolc = stbk_1.scol / (stbk_1.stor * 283.2f);
    goto L4400;
L4350:
    sbodc = 0.f;
    sssc = 0.f;
    scolc = 0.f;
/*                                                                       STRA243 */
L4400:
    if (stbk_1.isprin < 1) {
	goto L5300;
    }
/*                                                                       STRA245 */
/*                   PRINT SOLUTION FOR THIS TIME-STEP                   STRA246 */
/*                                                                       STRA247 */
/* L5000: */
    s_wsfe(&io___23);
    do_fio(&c__1, (char *)&tblk_1.kdt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&time2m, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.qinst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.qoust, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.stor, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.depth, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.bodin[tblk_1.kdt - 1], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&stbk_1.susin[tblk_1.kdt - 1], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&stbk_1.sbod, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.sss, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sbodc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sssc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.bodout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.susout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&bodcot, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sscout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.jp, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.lp, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&stbk_1.colin[tblk_1.kdt - 1], (ftnlen)sizeof(real))
	    ;
    do_fio(&c__1, (char *)&stbk_1.scol, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&scolc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.colout, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&colcot, (ftnlen)sizeof(real));
    e_wsfe();
    goto L5200;
/* L5100: */
    s_wsfe(&io___25);
    do_fio(&c__1, (char *)&tblk_1.kdt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&time2m, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.qinst, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.qoust, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.stor, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.depth, (ftnlen)sizeof(real));
    e_wsfe();
L5200:
    s_wsfe(&io___26);
    e_wsfe();
L5300:
    if (tblk_1.kdt < tblk_1.ndt) {
	goto L5400;
    }
    if (stbk_1.isprin < 1) {
	goto L5400;
    }
    s_wsfe(&io___27);
    do_fio(&c__1, (char *)&tblk_1.ndt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&stbk_1.cumin, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&stbk_1.cumout, (ftnlen)sizeof(real));
    e_wsfe();
L5400:
    goto L9999;
/*                                                                       STRA268 */
/* -----------------  ERROR MESSAGES -------------------------------------STRA269 */
/*                                                                       STRA270 */
L8100:
    s_wsfe(&io___28);
    e_wsfe();
    goto L9999;
/*                                                                       STRA276 */
L901:
    if (kflag == 10) {
	goto L902;
    }
    s_wsfe(&io___29);
    e_wsfe();
    s_stop("901", (ftnlen)3);
/*                                                                       STRA282 */
L902:
    s_wsfe(&io___30);
    e_wsfe();
    s_stop("902", (ftnlen)3);
/*                                                                       STRA287 */
L9999:
    tblk_1.dt /= 60.f;
    return 0;
} /* strage_ */

