/* Stand-ins for the f2c runtime routines SWFLOW.c and LOOPQL.c call, written for checks/recv_check.py.
   Unformatted READ and WRITE move four-byte words to and from records held in memory, one list of
   records per unit number. Formatted WRITE is discarded. Formatted READ is served by the harness. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <unistd.h>
static sigjmp_buf out_jmp;
#define MAXT 8
#define MAXREC 60000
typedef struct { int unit, nrec, pos; int *len; unsigned int **w; } Tape;
static Tape tp[MAXT]; static int ntp;
static Tape *tape(int unit) {
    for (int i = 0; i < ntp; i++) if (tp[i].unit == unit) return &tp[i];
    if (ntp == MAXT) { printf("TOO MANY UNITS\n"); exit(2); }
    tp[ntp].unit = unit; tp[ntp].nrec = 0; tp[ntp].pos = 0;
    tp[ntp].len = calloc(MAXREC, sizeof(int)); tp[ntp].w = calloc(MAXREC, sizeof(unsigned int *));
    return &tp[ntp++];
}
static void tape_clear(void) { for (int i = 0; i < ntp; i++) { for (int r = 0; r < tp[i].nrec; r++) free(tp[i].w[r]); free(tp[i].len); free(tp[i].w); } ntp = 0; }
static void tape_put(int unit, int n, const unsigned int *words) {      /* the harness adds a record */
    Tape *t = tape(unit); t->w[t->nrec] = malloc(4 * (n > 0 ? n : 1)); memcpy(t->w[t->nrec], words, 4 * n); t->len[t->nrec++] = n;
}
static Tape *cur; static int curw, writing;
integer s_rsue(cilist *c) {
    cur = tape(c->ciunit); writing = 0; curw = 0;
    if (cur->pos >= cur->nrec) { printf("EOF unit %d\n", c->ciunit); siglongjmp(out_jmp, 3); }
    return 0;
}
integer s_wsue(cilist *c) {
    cur = tape(c->ciunit); writing = 1; curw = 0;
    if (cur->pos >= MAXREC) { printf("TAPE FULL %d\n", c->ciunit); siglongjmp(out_jmp, 4); }
    for (int r = cur->pos; r < cur->nrec; r++) { free(cur->w[r]); cur->w[r] = 0; }
    cur->nrec = cur->pos; cur->w[cur->pos] = malloc(4 * 4096); cur->len[cur->pos] = 0;
    return 0;
}
integer do_uio(integer *n, char *p, ftnlen sz) {
    int k = (*n) * sz / 4;
    if (writing) { if (curw + k > 4096) { printf("RECORD TOO LONG\n"); exit(2); } memcpy(cur->w[cur->pos] + curw, p, 4 * k); curw += k; cur->len[cur->pos] = curw; }
    else { if (curw + k > cur->len[cur->pos]) { printf("SHORT RECORD unit %d\n", cur->unit); siglongjmp(out_jmp, 5); } memcpy(p, cur->w[cur->pos] + curw, 4 * k); curw += k; }
    return 0;
}
integer e_rsue(void) { cur->pos++; return 0; }
integer e_wsue(void) { cur->pos++; cur->nrec = cur->pos; return 0; }
integer f_rew(alist *a) { tape(a->aunit)->pos = 0; return 0; }
integer f_end(alist *a) { return 0; }
static char *wfmt; static int wfirst;
integer s_wsfe(cilist *c) { wfmt = c->cifmt; wfirst = 1; return 0; }
integer e_wsfe(void) { return 0; }
int s_stop(char *s, ftnlen n) { printf("STOP\n"); siglongjmp(out_jmp, 1); return 0; }
double pow_dd(doublereal *a, doublereal *b) { return pow(*a, *b); }
double r_sign(real *a, real *b) { double x = (*a >= 0 ? *a : -*a); return *b >= 0 ? x : -x; }
static void on_alarm(int sig) { printf("HANG\n"); fflush(stdout); siglongjmp(out_jmp, 2); }
