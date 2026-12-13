/* harness_infil.c : runs subroutine INFIL of the C translation (engine_all/c/INFIL.c, unchanged) on cases read
   from standard input.  Written for checks/melt_check.py.  INFIL reads three cards and writes a table; the
   five formatted-I/O routines it calls are replaced here: the reads hand it the values of the case in the
   order the cards have them, and the writes copy each item to standard output.  The network is one circular
   conduit, so the whole of QINF goes to it.

   input, per case:   DINFIL GINFIL RINFIL NDYUD RSMAX ULEN  NDD(1..12)
   output, per case:  W n item...   for each WRITE with a list (each item as integer/real)
                      Q qinfil(1)
                      END */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "f2c.h"
static float fin[5]; static int ndyud, ndd[12]; static int nread, nitem, wcount; static char wbuf[4000];
integer s_rsfe(cilist *c) { nread++; nitem = 0; return 0; }
integer e_rsfe(void) { return 0; }
integer s_wsfe(cilist *c) { nitem = 0; wbuf[0] = 0; return 0; }
integer e_wsfe(void) { if (nitem) printf("W %d%s\n", nitem, wbuf); return 0; }
integer do_fio(integer *n, char *p, ftnlen len) {
    if (nread == 1 && nitem < 3) { memcpy(p, &fin[nitem == 0 ? 0 : nitem == 1 ? 1 : 2], 4); }                   /* DINFIL GINFIL RINFIL */
    else if (nread == 2 && nitem < 3) { if (nitem == 0) memcpy(p, &ndyud, 4); else memcpy(p, &fin[2 + nitem], 4); }  /* NDYUD RSMAX ULEN */
    else if (nread == 3 && nitem < 12) { memcpy(p, &ndd[nitem], 4); }
    else { int iv; float fv; memcpy(&iv, p, 4); memcpy(&fv, p, 4); sprintf(wbuf + strlen(wbuf), " %d/%.9g", iv, fv); }
    nitem++;
    if (nread == 3 && nitem == 12) nread = 4;                                                                     /* the reads are done */
    return 0;
}
#include "../../engine_all/c/INFIL.c"
int main(void) {
    int k;
    if (sizeof(_BLNK__) > 8000 * sizeof(double) || sizeof(tables_) > 1300 * sizeof(double) || sizeof(names_) > 64 * sizeof(double)) { fprintf(stderr, "storage too small\n"); return 2; }
    while (scanf("%f %f %f %d %f %f", &fin[0], &fin[1], &fin[2], &ndyud, &fin[3], &fin[4]) == 6) {
        for (k = 0; k < 12; k++) if (scanf("%d", &ndd[k]) != 1) return 4;
        memset(&_BLNK__, 0, sizeof _BLNK__);
        _BLNK__1.ne = 1; _BLNK__1.jr[0] = 1; _BLNK__1.ntype[0] = 1; _BLNK__1.noe[0] = 7; tables_1.klass[0] = 1;
        _BLNK__1.afull[0] = 3.1416f; _BLNK__1.dist[0] = 100.f;
        nread = 0;
        infil_();
        printf("Q %.9g\nEND\n", _BLNK__1.qinfil[0]);
    }
    return 0;
}
