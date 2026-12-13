/* harness.c : runs subroutine SLOP of the C translation (engine_all/c/SLOP.c, unchanged) on networks
   read from standard input.  Written for checks/slop_check.py.  The three I/O routines SLOP calls are
   replaced by ones that copy each integer SLOP hands to WRITE onto standard output, one row per WRITE.

   input, per case:   NE KEEP WORD          KEEP = 1 leaves NIN as the case before left it
                      NE lines  NOE NUE1 NUE2 NUE3      WORD is stored in PLUTO(160,3), the word before IR(1)
   output, per case:  JR  jr(1) ... jr(NE)
                      ROW ...   for each WRITE with a list
                      END */
#include <stdio.h>
#include <string.h>
#include "f2c.h"
static int row[64], nrow;
integer s_wsfe(cilist *c) { nrow = 0; return 0; }
integer do_fio(integer *n, char *p, ftnlen len) { if (nrow < 64) row[nrow++] = *(int *)p; return 0; }
integer e_wsfe(void) { int i; if (nrow) { printf("ROW"); for (i = 0; i < nrow; i++) printf(" %d", row[i]); printf("\n"); } return 0; }
#include "../../engine_all/c/SLOP.c"
int main(void) {
    int ne, keep, word, k, j, first = 1;
    if (sizeof(_BLNK__) > 13281 * sizeof(double) || sizeof(names_) > 64 * sizeof(double) || sizeof(tables_) > 1300 * sizeof(double)) { fprintf(stderr, "storage too small\n"); return 2; }
    /* the layout the findings rely on: PLUTO(160,3) is the word before IR(1); ROUGH(160) the word before NOE(1) */
    if ((char *)&_BLNK__1.ir[0] - (char *)&_BLNK__1.pluto[479] != 4 || (char *)&_BLNK__1.noe[0] - (char *)&_BLNK__1.rough[159] != 4
        || (char *)&_BLNK__1.ntype[0] - (char *)&_BLNK__1.inue[479] != 4) { fprintf(stderr, "layout\n"); return 3; }
    while (scanf("%d %d %d", &ne, &keep, &word) == 3) {
        static integer nin_keep[1000];
        if (!first && keep) memcpy(nin_keep, _BLNK__1.nin, sizeof nin_keep);
        memset(&_BLNK__, 0, sizeof _BLNK__);
        if (!first && keep) memcpy(_BLNK__1.nin, nin_keep, sizeof nin_keep);
        first = 0;
        _BLNK__1.ne = ne;
        memcpy(&_BLNK__1.pluto[479], &word, 4);
        for (k = 1; k <= ne; k++) {
            int noe, u[3];
            if (scanf("%d %d %d %d", &noe, &u[0], &u[1], &u[2]) != 4) return 4;
            _BLNK__1.noe[k - 1] = noe;
            for (j = 1; j <= 3; j++) _BLNK__1.nue[k + j * 160 - 161] = u[j - 1];
            _BLNK__1.ntype[k - 1] = 16;                 /* TRAN164X: manhole */
            _BLNK__1.nin[noe - 1] = k;                  /* TRAN175-176:  NNEED = NOE(K) ;  NIN(NNEED) = K */
        }
        slop_();
        printf("JR");
        for (k = 1; k <= ne; k++) printf(" %d", _BLNK__1.jr[k - 1]);
        printf("\nEND\n");
    }
    return 0;
}
