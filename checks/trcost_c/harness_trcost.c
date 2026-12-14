/* harness_trcost.c : runs subroutine TRCOST of the C translation (engine_all/c/TRCOST.c, unchanged) on one case
   read from standard input.  Written for checks/trcost_check.py.  The three cards TRCOST reads are served from
   the case; every WRITE is copied to standard output; s_stop prints STOP and returns to the harness.
   One case per run, because f2c makes the routine's local variables static.

   input:   RATEPC NYRS MODYR SITEF
            IENR(1..11)
            UCLAND UCPOWR UCCL2 UCPOLY UCALUM
            ITREAT(1..7) ISTOR ICL2
            QMOD QDESYN HEAD1 HEAD2 NSCRN SCRCAP TSURFA OVRSED VOLCON STORMX CPCUYD APLAN TRIBA WTRMT1 WTRMT5
            WAINT(3) WAINT(4) CL2UT(3) CL2UT(7) CHEMUT(3) CHEMUT(4) ALUMUT
   output:  W n item...  for each WRITE (n = 0 for a WRITE with no list; items as integer/real)
            STOP         if the routine stopped
            END */
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include <math.h>
#include "f2c.h"
static int nitem, reading, rcol; static char wbuf[8000]; static jmp_buf back; static char *rfmt;
static float card1[4]; static int card1i[4]; static int ienr_in[11]; static float card3[5];
integer s_wsfe(cilist *c) { nitem = 0; wbuf[0] = 0; reading = 0; return 0; }
integer e_wsfe(void) { printf("W %d%s\n", nitem, wbuf); return 0; }
integer s_rsfe(cilist *c) { reading = 1; rcol = 0; rfmt = c->cifmt; return 0; }
integer e_rsfe(void) { reading = 0; return 0; }
integer do_fio(integer *n, char *p, ftnlen len) {
    for (int k = 0; k < *n; k++, p += 4) {
        if (reading) {
            if (!strcmp(rfmt, "(f10.2,2i10,f10.4)")) { if (rcol == 1 || rcol == 2) memcpy(p, &card1i[rcol], 4); else memcpy(p, &card1[rcol], 4); }
            else if (!strcmp(rfmt, "(8i10)")) memcpy(p, &ienr_in[rcol], 4);
            else if (!strcmp(rfmt, "(f10.0,f10.5,3f10.2)")) memcpy(p, &card3[rcol], 4);
            else { printf("UNEXPECTED READ %s\n", rfmt); return 0; }
            rcol++;
        } else { int iv; float fv; memcpy(&iv, p, 4); memcpy(&fv, p, 4); sprintf(wbuf + strlen(wbuf), " %d/%.9g", iv, fv); nitem++; }
    }
    return 0;
}
int s_stop(char *s, ftnlen n) { printf("STOP\n"); longjmp(back, 1); return 0; }
double pow_ri(real *a, integer *n) { return pow((double)*a, (double)*n); }
double pow_dd(doublereal *a, doublereal *b) { return pow(*a, *b); }
double r_lg10(real *x) { return log10((double)*x); }
#include "../../engine_all/c/TRCOST.c"
#define B _BLNK__1
int main(void) {
    float q;
    if (sizeof(_BLNK__) > 4000 * sizeof(double) || sizeof(blk1_) > 64 * sizeof(double) || sizeof(stbk_) > 2000 * sizeof(double)) { fprintf(stderr, "storage too small\n"); return 2; }
    if (scanf("%f %d %d %f", &card1[0], &card1i[1], &card1i[2], &card1[3]) != 4) return 3;
    for (int i = 0; i < 11; i++) scanf("%d", &ienr_in[i]);
    for (int i = 0; i < 5; i++) scanf("%f", &card3[i]);
    for (int i = 0; i < 7; i++) scanf("%d", &B.itreat[i]);
    scanf("%d %d", &B.istor, &B.icl2);
    scanf("%f %f %f %f %d %f %f %f %f %f %f %f %f %f %f", &q, &B.qdesyn, &B.head1, &B.head2, &B.nscrn, &B.scrcap, &B.tsurfa, &B.ovrsed, &B.volcon,
          &stbk_1.stormx, &stbk_1.cpcuyd, &stbk_1.aplan, &B.triba, &B.wtrmt1, &B.wtrmt5);
    if (scanf("%f %f %f %f %f %f %f", &B.waint[2], &B.waint[3], &B.cl2ut[2], &B.cl2ut[6], &B.chemut[2], &B.chemut[3], &B.alumut) != 7) return 4;
    B.icost = 1; B.kmod = 1; B.qmod[0] = q;
    for (int i = 0; i < 7; i++) B.jm[i] = 1;
    if (setjmp(back) == 0) trcost_();
    printf("END\n");
    return 0;
}
