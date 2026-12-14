/* harness_swflow.c : runs engine_all/c/SWFLOW.c, unchanged, for checks/recv_check.py.
   SWFLOW calls INDATA to read the deck; here indata_ is a stand-in that takes the same quantities from
   standard input, already decoded (the Python side does what INDATA and TIDCF do with the cards).
   OUTPUT is a no-op, PRTOUT prints the stored stages, flows and velocities.  One case per run.

   Input, free format:
     NJ NC JGW ISWCH1
     NTCYC NQCYC NHCYC NQSWRT NPDEL
     DELT TZERO(hours) PERIOD EVAP(in/month) WIND WDIR
     A1 .. A7
     NJ lines   H AS DEP X Y QIN QOU
     NC lines   NL NH LEN B R AK V
     INRAIN, then INRAIN pairs RAIN(in/hr) INTIME(seconds)
     NHPRT and the junction numbers; NQPRT and the channel numbers; NPLT and the junction numbers
     NJSW and the junction numbers; NCARDS, then NCARDS lines TE QE(1..NJSW)
     TAPE (0 or 1); if 1: NSTEPS MJSW TDELT TZERO, the MJSW junction numbers, NSTEPS lines TT QT(1..MJSW)
   Output: P lines from PRTOUT, R20 lines (the records written for the quality program), R22 lines
   (the plot tape), FIN lines, and END, STOP, HANG, EOF or NO CARD. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <unistd.h>
#include "f2c.h"
#include "tapeio.h"
#include "../../engine_all/c/SWFLOW.c"

static int rmode, ncards, icard, njsw_in; static float cards[400][21]; static int jsw_in[20];
static int col;
integer s_rsfe(cilist *c) {
    col = 0;
    if (!strcmp(c->cifmt, "(16i5)")) rmode = 1;
    else if (!strcmp(c->cifmt, "(8f10.0)")) { rmode = 2; if (icard >= ncards) { printf("NO CARD\n"); siglongjmp(out_jmp, 6); } }
    else if (!strcmp(c->cifmt, "(2a4)")) rmode = 3;
    else { printf("UNEXPECTED READ %s\n", c->cifmt); exit(2); }
    return 0;
}
integer do_fio(integer *n, char *p, ftnlen sz) {
    if (rmode == 0) {
        if (wfirst && wfmt && strstr(wfmt, "V OVER 20")) printf("V20\n");
        wfirst = 0; return 0;
    }
    for (int k = 0; k < *n; k++, col++) {
        if (rmode == 1) ((integer *)p)[k] = jsw_in[col];
        else if (rmode == 2) ((real *)p)[k] = cards[icard][col];
        else if (rmode == 3) memcpy(p + 4 * k, col == 0 ? "ENDQ" : "UANT", 4);
    }
    return 0;
}
integer e_rsfe(void) { if (rmode == 2) icard++; rmode = 0; return 0; }                        /* a card is used up when its READ ends */

static int nj_in, nc_in, jgw_in, iswch1, ntcyc, nqcyc, nhcyc, nqswrt, npdel, inrain, nhprt, nqprt, nplt;
static float delt_in, tzero_h, period_in, evap_in, wind_in, wdir_in, aa[7];
static float jd[101][7], cd[226][7], rain_in[100], intime_in[100];
static int jprt_in[50], cprt_in[50], jplt_in[50];

int indata_(void) {
#define B _BLNK__1
    B.nj = nj_in; B.jgw = jgw_in; contr_1.iswch[0] = iswch1;
    contr_1.ntcyc = ntcyc; contr_1.nqcyc = nqcyc; contr_1.nhcyc = nhcyc; contr_1.nqswrt = nqswrt; B.npdel = npdel;
    contr_1.delt = delt_in; contr_1.tzero = tzero_h; B.period = period_in; B.evap = evap_in; B.wind = wind_in; B.wdir = wdir_in;
    contr_1.deltq = delt_in * (float)nhcyc;                                                    /* INDA131 */
    B.a1 = aa[0]; B.a2 = aa[1]; B.a3 = aa[2]; B.a4 = aa[3]; B.a5 = aa[4]; B.a6 = aa[5]; B.a7 = aa[6];
    for (int j = 1; j <= nj_in; j++) {                                                          /* INDA220-228 */
        B.h__[j - 1] = jd[j][0]; B.as[j - 1] = jd[j][1]; B.dep[j - 1] = jd[j][2]; B.x[j - 1] = jd[j][3]; B.y[j - 1] = jd[j][4];
        B.qin[j - 1] = jd[j][5]; B.qinst[j - 1] = jd[j][5]; B.qou[j - 1] = jd[j][6];
    }
    B.nc = nc_in;
    for (int n = 1; n <= nc_in; n++) {                                                          /* INDA243-257, 279, 297-304 */
        int lo = (int)cd[n][0], hi = (int)cd[n][1];
        B.njunc[n - 1] = lo; B.njunc[n + 224] = hi;
        B.len[n - 1] = cd[n][2]; B.b[n - 1] = cd[n][3]; B.r__[n - 1] = cd[n][4]; B.a[n - 1] = cd[n][4] * cd[n][3];
        B.ak[n - 1] = cd[n][5] > 0 ? cd[n][5] : 0.018f; B.v[n - 1] = cd[n][6];
        for (int e = 0; e < 2; e++) {
            int k = e ? hi : lo, other = e ? lo : hi, s = 0;
            while (s < 8 && B.ipoint[k - 1 + s * 100] != 0) s++;
            if (s == 8) { printf("MORE THAN 8 CHANNELS AT %d\n", k); exit(2); }
            B.ipoint[k - 1 + s * 100] = other; B.nchan[k - 1 + s * 100] = n;
        }
    }
    B.inrain = inrain;
    for (int i = 0; i < 100; i++) { B.rain[i] = i < inrain ? rain_in[i] : 0; B.intime[i] = i < inrain ? intime_in[i] : 0; }
    B.nhprt = nhprt; B.nqprt = nqprt; B.nplt = nplt;
    for (int i = 0; i < nhprt; i++) B.jprt[i] = jprt_in[i];
    for (int i = 0; i < nqprt; i++) B.cprt[i] = cprt_in[i];
    for (int i = 0; i < nplt; i++) B.jplt[i] = jplt_in[i];
    B.njsw = njsw_in;
    return 0;
}
int output_(integer *n) { return 0; }
int prtout_(void) {
    for (int lt = 1; lt <= B.ltime; lt++) {
        printf("PH %d %d", contr_1.nt, lt); for (int i = 0; i < B.nhprt; i++) printf(" %.9g", B.prth[lt - 1 + i * 30]); printf("\n");
        printf("PQ %d %d", contr_1.nt, lt); for (int i = 0; i < B.nqprt; i++) printf(" %.9g", B.prtq[lt - 1 + i * 30]); printf("\n");
    }
    return 0;
}

int main(void) {
    int tapeflag;
    if (sizeof(_BLNK__) > 16000 * sizeof(double) || sizeof(contr_) > 64 * sizeof(double) || sizeof(tapes_) > 64 * sizeof(double)) { printf("STORAGE TOO SMALL\n"); return 2; }
    if (scanf("%d %d %d %d", &nj_in, &nc_in, &jgw_in, &iswch1) != 4) return 2;
    scanf("%d %d %d %d %d", &ntcyc, &nqcyc, &nhcyc, &nqswrt, &npdel);
    scanf("%f %f %f %f %f %f", &delt_in, &tzero_h, &period_in, &evap_in, &wind_in, &wdir_in);
    for (int i = 0; i < 7; i++) scanf("%f", &aa[i]);
    for (int j = 1; j <= nj_in; j++) for (int k = 0; k < 7; k++) scanf("%f", &jd[j][k]);
    for (int n = 1; n <= nc_in; n++) for (int k = 0; k < 7; k++) scanf("%f", &cd[n][k]);
    scanf("%d", &inrain); for (int i = 0; i < inrain; i++) scanf("%f %f", &rain_in[i], &intime_in[i]);
    scanf("%d", &nhprt); for (int i = 0; i < nhprt; i++) scanf("%d", &jprt_in[i]);
    scanf("%d", &nqprt); for (int i = 0; i < nqprt; i++) scanf("%d", &cprt_in[i]);
    scanf("%d", &nplt); for (int i = 0; i < nplt; i++) scanf("%d", &jplt_in[i]);
    scanf("%d", &njsw_in); for (int i = 0; i < njsw_in; i++) scanf("%d", &jsw_in[i]);
    scanf("%d", &ncards); for (int i = 0; i < ncards; i++) for (int k = 0; k <= njsw_in; k++) scanf("%f", &cards[i][k]);
    if (scanf("%d", &tapeflag) != 1) return 2;
    contr_1.n5 = 5; contr_1.n6 = 6; tapes_1.incnt = 1; tapes_1.ioutct = 0; tapes_1.jout[0] = 22; tapes_1.nscrat[0] = 20; tapes_1.jin[0] = 0;
    if (tapeflag) {
        int nsteps, mjsw; float tdelt, tz; unsigned int w[64]; float f; int isw[20];
        scanf("%d %d %f %f", &nsteps, &mjsw, &tdelt, &tz);
        tapes_1.jin[0] = 21;
        memset(w, 0, sizeof w); tape_put(21, 40, w);                                           /* the title */
        memcpy(&w[0], &nsteps, 4); memcpy(&w[1], &mjsw, 4); w[2] = 0; memcpy(&w[3], &tdelt, 4); memcpy(&w[4], &tz, 4); f = 0; memcpy(&w[5], &f, 4);
        tape_put(21, 6, w);
        for (int i = 0; i < mjsw; i++) { scanf("%d", &isw[i]); memcpy(&w[i], &isw[i], 4); }
        tape_put(21, mjsw, w);
        for (int s = 0; s < nsteps; s++) { for (int k = 0; k <= mjsw; k++) { scanf("%f", &f); memcpy(&w[k], &f, 4); } tape_put(21, mjsw + 1, w); }
    }
    signal(SIGALRM, on_alarm); alarm(getenv("RECV_ALARM") ? atoi(getenv("RECV_ALARM")) : 20);
    int rc = sigsetjmp(out_jmp, 1);
    if (rc == 0) swflow_();
    alarm(0);
    Tape *t = tape(20);
    for (int r = 0; r < t->nrec; r++) {
        float *f = (float *)t->w[r]; printf("R20 %d", (int)t->w[r][0]);
        for (int k = 1; k < t->len[r]; k++) printf(" %.9g", f[k]); printf("\n");
    }
    t = tape(22);
    for (int r = 0; r < t->nrec; r++) { float *f = (float *)t->w[r]; printf("R22"); for (int k = 0; k < t->len[r]; k++) printf(" %.9g", f[k]); printf("\n"); }
    printf("FINH"); for (int j = 0; j < nj_in; j++) printf(" %.9g", B.h__[j]); printf("\n");
    printf("FINQ"); for (int n = 0; n < nc_in; n++) printf(" %.9g", B.q[n]); printf("\n");
    printf("FINW"); for (int n = 0; n < nc_in; n++) printf(" %.9g", B.fwind[n]); printf("\n");
    printf(rc == 0 ? "END\n" : "ENDED %d\n", rc);
    return 0;
}
