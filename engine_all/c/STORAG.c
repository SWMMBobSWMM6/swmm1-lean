/* STORAG.f -- translated by f2c (version 20200916).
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
    real hpfd;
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

Extern struct {
    real dt;
    integer ndt, kdt;
} tblk_;

#define tblk_1 tblk_

Extern struct {
    integer name__[84]	/* was [4][21] */;
} blk1_;

#define blk1_1 blk1_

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

/* Subroutine */ int storag_(void)
{
    /* Initialized data */

    static struct {
	char e_1[80];
	real e_2;
	} equiv_32 = { "OUTPUT FROM EXTERNAL STORAGE/TREATMENT MODELS       "
		"                            ", 0.f };

#define tytle ((real *)&equiv_32)


    /* Format strings */
    static char fmt_601[] = "(\002 \002,20a4)";
    static char fmt_603[] = "(\0020\002,20x,\002TRANSPORT MODEL OUTFALLS AT "
	    "THE FOLLOWING \002,\002ELEMENT NUMBERS:\002,/,\002 \002,25x,5i7)";
    static char fmt_500[] = "(i10)";
    static char fmt_699[] = "(\0020THE SELECTED EXTERNAL ELEMENT NUMBER,\002"
	    ",i3,\002, IS NOT AVAILABLE FROM THE TRANSPORT MODEL\002,\002 OUT"
	    "PUT.  EXECUTION TERMINATED.\002)";
    static char fmt_611[] = "(\0020\002,20x,\002INPUT TO TREATMENT MODEL SUP"
	    "PLIED FROM \002,\002TRANSPORT MODEL EXTERNAL ELEMENT NUMBER\002,"
	    "i3)";
    static char fmt_501[] = "(i10,f10.2)";
    static char fmt_600[] = "(\0020\002,//,\0020NUMBER OF RUNS            "
	    "=\002,i10,/,\0020TIME-STEP SIZE            =\002,f10.2,\002 MIN"
	    ",\002,/,\0020NO. TIME-STEPS MODELED    =\002,i10,/,\0020TRIBUTAR"
	    "Y AREA            =\002,f10.2,\002 ACRES\002,/,\0020NO. TRANSP. "
	    "MOD. OUTFALLS =\002,i10,/,\0020NO. OF POLLUTANTS         =\002,i"
	    "10,/,\0020TIME ZERO                 =\002,f10.1,\002 SEC\002)";
    static char fmt_677[] = "(\0021-------  RUN NO.\002,i2,\002  -------\002)"
	    ;
    static char fmt_900[] = "(\0021 \002)";

    /* System generated locals */
    integer i__1, i__2, i__3, i__4, i__5;
    alist al__1;

    /* Builtin functions */
    integer f_rew(alist *), s_rsue(cilist *), do_uio(integer *, char *, 
	    ftnlen), e_rsue(void), s_wsfe(cilist *), do_fio(integer *, char *,
	     ftnlen), e_wsfe(void), s_wsue(cilist *), e_wsue(void), s_rsfe(
	    cilist *), e_rsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, j, k, n, jn[5];
    static real time[160];
    static integer krun;
    extern /* Subroutine */ int treat_(void);
    static real title[40];
    static integer nstin;
    static real tzero;
    static integer nruns, nouts;
    extern /* Subroutine */ int trtdat_(void), sprint_(void), trcost_(void);
    static integer nstout;

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 0, 0, 0, 0 };
    static cilist io___7 = { 0, 6, 0, fmt_601, 0 };
    static cilist io___8 = { 0, 0, 0, 0, 0 };
    static cilist io___9 = { 0, 0, 0, 0, 0 };
    static cilist io___12 = { 0, 0, 0, 0, 0 };
    static cilist io___13 = { 0, 0, 0, 0, 0 };
    static cilist io___16 = { 0, 6, 0, fmt_603, 0 };
    static cilist io___18 = { 0, 0, 0, 0, 0 };
    static cilist io___19 = { 0, 5, 0, fmt_500, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_699, 0 };
    static cilist io___21 = { 0, 6, 0, fmt_611, 0 };
    static cilist io___22 = { 0, 5, 0, fmt_501, 0 };
    static cilist io___24 = { 0, 6, 0, fmt_600, 0 };
    static cilist io___25 = { 0, 0, 0, 0, 0 };
    static cilist io___29 = { 0, 6, 0, fmt_677, 0 };
    static cilist io___30 = { 0, 0, 0, 0, 0 };
    static cilist io___31 = { 0, 6, 0, fmt_900, 0 };


/*                                                                       STOR  2 */
/*     ME TREATMENT MODEL 3, 23 AUG. 1970.     (EJF)     (T-STEP BASIS)  STOR  3 */
/*                                                                       STOR  4 */
/*                        AVAILABLE SYSVOLS:   WATFOR = 08-12,14-16      STOR  5 */
/*                                             FORTH  = 08-12,14-15,17-99STOR  6 */
/*                                                                       STOR  7 */
/*                   THIS M/PROG TO BE CALLED SUBROUTINE STORAG BY EXEC MSTOR  8 */
/*                                                                       STOR  9 */
    nstin = 10;
    nstout = 11;
/*                   READ FROM DISK                                      STOR 38 */
    al__1.aerr = 0;
    al__1.aunit = nstin;
    f_rew(&al__1);
    io___4.ciunit = nstin;
    s_rsue(&io___4);
    for (i__ = 1; i__ <= 40; ++i__) {
	do_uio(&c__1, (char *)&title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsue();
    for (i__ = 21; i__ <= 40; ++i__) {
/* L50: */
	title[i__ - 1] = tytle[i__ - 21];
    }
    s_wsfe(&io___7);
    for (i__ = 1; i__ <= 40; ++i__) {
	do_fio(&c__1, (char *)&title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___8.ciunit = nstout;
    s_wsue(&io___8);
    for (i__ = 1; i__ <= 40; ++i__) {
	do_uio(&c__1, (char *)&title[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsue();
    io___9.ciunit = nstin;
    s_rsue(&io___9);
    do_uio(&c__1, (char *)&tblk_1.ndt, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nouts, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&blk3_1.npoll, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.triba, (ftnlen)sizeof(real));
    e_rsue();
    io___12.ciunit = nstout;
    s_wsue(&io___12);
    do_uio(&c__1, (char *)&tblk_1.ndt, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&nouts, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&blk3_1.npoll, (ftnlen)sizeof(integer));
    do_uio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    do_uio(&c__1, (char *)&_BLNK__1.triba, (ftnlen)sizeof(real));
    e_wsue();
    io___13.ciunit = nstin;
    s_rsue(&io___13);
    i__1 = nouts;
    for (n = 1; n <= i__1; ++n) {
	do_uio(&c__1, (char *)&jn[n - 1], (ftnlen)sizeof(integer));
    }
    e_rsue();
    s_wsfe(&io___16);
    i__1 = nouts;
    for (j = 1; j <= i__1; ++j) {
	do_fio(&c__1, (char *)&jn[j - 1], (ftnlen)sizeof(integer));
    }
    e_wsfe();
    io___18.ciunit = nstout;
    s_wsue(&io___18);
    i__1 = nouts;
    for (j = 1; j <= i__1; ++j) {
	do_uio(&c__1, (char *)&jn[j - 1], (ftnlen)sizeof(integer));
    }
    e_wsue();
/*                   READ FROM CARD                                      STOR 53 */
    s_rsfe(&io___19);
    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
    e_rsfe();
/*                   FIND OUTFLOW DATA FOR SELECTED EXT. ELEM. OF TRANSP.STOR 56 */
    i__1 = nouts;
    for (j = 1; j <= i__1; ++j) {
/* L1000: */
	if (jn[j - 1] == blk3_1.jns) {
	    goto L2000;
	}
    }
    s_wsfe(&io___20);
    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
    e_wsfe();
    s_stop("", (ftnlen)0);
L2000:
    blk3_1.js = j;
    s_wsfe(&io___21);
    do_fio(&c__1, (char *)&blk3_1.jns, (ftnlen)sizeof(integer));
    e_wsfe();
/*                   JN    = EXT. ELEM. NOS. OF TRANSPORT MODEL OUTFALLS STOR 68 */
/*                   NOUTS = NO. OF OUTFALLS FROM TRANSPORT MODEL        STOR 69 */
/*                   JNS   = JN OF OUTFALL TO BE TREATED                 STOR 70 */
/*                   JS    = NO. OF OUTFALL FROM TRANS. MOD. TO BE TREATESTOR 71 */
/*                   NPOLL = NO. OF POLLUTANTS                           STOR 72 */
/*                   TRIBA = TOTAL TRIBUTARY AREA (ACRES)                STOR 73 */
    s_rsfe(&io___22);
    do_fio(&c__1, (char *)&nruns, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.desf, (ftnlen)sizeof(real));
    e_rsfe();
    tblk_1.dt /= 60.f;
    _BLNK__1.conver = 1e6f / (tblk_1.dt * 60.f * 62.4f);
    _BLNK__1.qqifmx = 0.f;
/*                   NRUNS = NO. OF DIFF. TREATMENT EXECS. TO BE RUN     STOR 79 */
/*                           WITH TRANSPORT OUTPUT DATA                  STOR 80 */
/*                   DESF = QDESYN/QQIFMX                                STOR 81 */
/*                      FOR DESIGN STORM, SPECIFY DESF (PROGRAM FINDS QDESTOR 82 */
/*                      FOR OTHER STORMS, READ IN QDESYN (SET DESF .LE. 0STOR 83 */
/*                                                                       STOR 84 */
    s_wsfe(&io___24);
    do_fio(&c__1, (char *)&nruns, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tblk_1.dt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&tblk_1.ndt, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&_BLNK__1.triba, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&nouts, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&blk3_1.npoll, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&tzero, (ftnlen)sizeof(real));
    e_wsfe();
/*                                                                       STOR 93 */
/*                   NRUNS  = NO. OF TREATMENT SIMULATION RUNS MADE, THISSTOR 94 */
/*                   DT     = TIME-STEP SIZE (MIN)                       STOR 95 */
/*                   NDT    = NO. OF TIME-STEPS TO BE MODELED            STOR 96 */
/*                   KDT = TIME-STEP NUMBER                              STOR 97 */
/*                                                                       STOR 98 */
/* ------------------ READ INPUT HYDROGRAPHS AND POLLUTOGRAPHS -----------STOR 99 */
/*                                                                       STOR100 */
/*                   STANDARD UNITS FOR INPUT ARE CFS, LB/MIN & MPN/MIN  STOR101 */
/* L1100: */
    i__1 = tblk_1.ndt;
    for (tblk_1.kdt = 1; tblk_1.kdt <= i__1; ++tblk_1.kdt) {
	io___25.ciunit = nstin;
	s_rsue(&io___25);
	do_uio(&c__1, (char *)&time[tblk_1.kdt - 1], (ftnlen)sizeof(real));
	i__2 = nouts;
	for (j = 1; j <= i__2; ++j) {
	    do_uio(&c__1, (char *)&blk3_1.qo[tblk_1.kdt + j * 160 - 161], (
		    ftnlen)sizeof(real));
	}
	i__3 = blk3_1.npoll;
	for (k = 1; k <= i__3; ++k) {
	    i__4 = nouts;
	    for (j = 1; j <= i__4; ++j) {
		do_uio(&c__1, (char *)&blk3_1.poll[tblk_1.kdt + (k + j * 5) * 
			160 - 961], (ftnlen)sizeof(real));
	    }
	}
	e_rsue();
/*                   STANDARD UNITS FOR INTERNAL COMPUTATIONS ARE        STOR105 */
/*                       CFS, MG/L, CU.FT/DT, LB/DT, MPN/100ML, MPN/DT   STOR106 */
	blk2_1.qqarr[tblk_1.kdt - 1] = blk3_1.qo[tblk_1.kdt + blk3_1.js * 160 
		- 161];
	blk2_1.bdarr[tblk_1.kdt - 1] = blk3_1.poll[tblk_1.kdt + (blk3_1.js * 
		5 + 1) * 160 - 961] * tblk_1.dt;
	blk3_1.ssarr[tblk_1.kdt - 1] = blk3_1.poll[tblk_1.kdt + (blk3_1.js * 
		5 + 2) * 160 - 961] * tblk_1.dt;
	blk3_1.coarr[tblk_1.kdt - 1] = blk3_1.poll[tblk_1.kdt + (blk3_1.js * 
		5 + 3) * 160 - 961] * tblk_1.dt;
	if (blk2_1.qqarr[tblk_1.kdt - 1] > _BLNK__1.qqifmx) {
	    _BLNK__1.qqifmx = blk2_1.qqarr[tblk_1.kdt - 1];
	}
/* L2222: */
    }
/* L3000: */
    i__1 = nruns;
    for (krun = 1; krun <= i__1; ++krun) {
	s_wsfe(&io___29);
	do_fio(&c__1, (char *)&krun, (ftnlen)sizeof(integer));
	e_wsfe();
/*                                                                       STOR116 */
/* ------------------ READ, CALC. AND WRITE ALL TREATMENT UNIT CHARACTERISSTOR117 */
/*                                                                       STOR118 */
	trtdat_();
/*                                                                       STOR120 */
	if (_BLNK__1.nflag == 0) {
	    goto L9999;
	}
/*                                                                       STOR122 */
/* ------------------ FEED HYDROGRAPH(S) TO STORAGE UNIT(S) --------------STOR123 */
/*                                                                       STOR124 */
/*                                                                       STOR125 */
/*                   4000-6666 IS MAIN DRIVING LOOP                      STOR126 */
/*                                                                       STOR127 */
/* L4000: */
	i__2 = tblk_1.ndt;
	for (tblk_1.kdt = 1; tblk_1.kdt <= i__2; ++tblk_1.kdt) {
/*                                                                       STOR129 */
/* CC                 IF STORAGE UNIT HAS FLOODED, TREAT SHOULDN'T BE CALLSTOR130 */
	    _BLNK__1.qqif = blk2_1.qqarr[tblk_1.kdt - 1];
	    _BLNK__1.bdif = blk2_1.bdarr[tblk_1.kdt - 1];
	    _BLNK__1.ssif = blk3_1.ssarr[tblk_1.kdt - 1];
	    _BLNK__1.coif = blk3_1.coarr[tblk_1.kdt - 1];
/*                                                                       STOR135 */
	    treat_();
/*                                                                       STOR137 */
	    blk3_1.qo[tblk_1.kdt + blk3_1.js * 160 - 161] = _BLNK__1.qqrl;
	    blk3_1.poll[tblk_1.kdt + (blk3_1.js * 5 + 1) * 160 - 961] = 
		    _BLNK__1.bdrl / tblk_1.dt;
	    blk3_1.poll[tblk_1.kdt + (blk3_1.js * 5 + 2) * 160 - 961] = 
		    _BLNK__1.ssrl / tblk_1.dt;
	    blk3_1.poll[tblk_1.kdt + (blk3_1.js * 5 + 3) * 160 - 961] = 
		    _BLNK__1.corl / tblk_1.dt;
/* CC                 PRINT TABLES & WRITE OUTPUTS ON TAPE (DISC - IN ORIGSTOR142 */
/*                   ***  -  PRESENTLY ONLY FOR RUN 1                    STOR143 */
	    if (krun == 1) {
		io___30.ciunit = nstout;
		s_wsue(&io___30);
		do_uio(&c__1, (char *)&time[tblk_1.kdt - 1], (ftnlen)sizeof(
			real));
		i__4 = nouts;
		for (j = 1; j <= i__4; ++j) {
		    do_uio(&c__1, (char *)&blk3_1.qo[tblk_1.kdt + j * 160 - 
			    161], (ftnlen)sizeof(real));
		}
		i__3 = blk3_1.npoll;
		for (k = 1; k <= i__3; ++k) {
		    i__5 = nouts;
		    for (j = 1; j <= i__5; ++j) {
			do_uio(&c__1, (char *)&blk3_1.poll[tblk_1.kdt + (k + 
				j * 5) * 160 - 961], (ftnlen)sizeof(real));
		    }
		}
		e_wsue();
	    }
/* L6666: */
	}
	if (_BLNK__1.itable == 1) {
	    sprint_();
	}
/*                                                                       STOR148 */
	trcost_();
/*                                                                       STOR150 */
/* L7777: */
    }
/*                                                                       STOR152 */
/* L8000: */
    s_wsfe(&io___31);
    e_wsfe();
/*                                                                       STOR155 */
    goto L9999;
/*                                                                       STOR157 */
/* ------------------ ERROR MESSAGES -------------------------------------STOR158 */
/*                                                                       STOR159 */
/* C    GO TO 9999                                                        STOR160 */
/*                                                                       STOR161 */
L9999:
    return 0;
} /* storag_ */

#undef tytle


