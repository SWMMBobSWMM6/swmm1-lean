/* rt.c : a stand-in FORTRAN runtime, written for this repository (it is not libf2c and holds none of its code).

   The 67 C files of SWMM 1 call a FORTRAN runtime for every READ, WRITE, REWIND, END FILE and STOP and
   for four arithmetic helpers. This file supplies those calls so that the whole program links and runs
   with no outside library:

     formatted READ and WRITE   s_rsfe do_fio e_rsfe s_wsfe e_wsfe   (FORMAT: I F E A X T P / and quoted text,
                                                                      groups, repeat counts, reversion)
     unformatted READ and WRITE s_rsue do_uio e_rsue s_wsue e_wsue   (the scratch tapes, kept in memory)
     REWIND, END FILE, STOP     f_rew f_end s_stop
     arithmetic                 pow_dd pow_ri r_lg10 r_sign

   Cards come from standard input (unit 5); the report goes to standard output (unit 6).

   One switch, the blank rule for numeric fields on a card (environment RT_BLANK):
     null (default)  blanks inside a numeric field are skipped, the rule libf2c applies and FORTRAN 77's default
     zero            blanks after the first punched column of a field count as zeros, the FORTRAN IV rule
   An all-blank field is zero under both.

   Logs, when asked for (environment):
     RT_FIELDLOG=path  every numeric field the two blank rules read differently, and every card with punches
                       in columns no FORMAT field read
     RT_ALARM=seconds  time limit (default 120); a run still going then stops with exit status 9
     RT_DUMP=unit:path[,unit:path]  when the run ends, write what those tapes hold to files: for each record
                       a four-byte length and then the record's bytes

   Exit status: 0 the program reached a STOP or the end of MAIN; 3 a READ ran out of cards or tape;
   4 a character a numeric field cannot hold; 5 other runtime refusals; 9 time limit.
   Runtime messages go to standard error, never into the report. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <signal.h>
#include <unistd.h>
#include "f2c.h"
#undef abs
#undef min
#undef max

extern int MAIN__(void);

/* ------------------------------------------------------------------ units */
#define NUNIT 100
typedef struct { unsigned char *p; size_t n; } Rec;
typedef struct { Rec *r; size_t nrec, cap, pos; } Unit;
static Unit U[NUNIT];
static int blank_zero = 0;
static FILE *flog = NULL;
static long n_fields = 0, n_differ = 0, n_unread = 0, n_cards_read = 0;
static long n_recs_written = 0, n_recs_read = 0, n_lines = 0;

/* counters, for changed copies of the C that count how often a card acts (checks/count_check.py) */
long rt_count[64]; double rt_sum[64];
double rt_trace[8192]; long rt_ntrace;          /* a series of values, for a copy that traces one quantity */
static void print_counts(void)
{
    int i;
    for (i = 0; i < 64; i++) if (rt_count[i] || rt_sum[i] != 0) fprintf(stderr, "RT: COUNT %d %ld %.9g\n", i, rt_count[i], rt_sum[i]);
    for (i = 0; i < rt_ntrace && i < 8192; i++) fprintf(stderr, "RT: TRACE %d %.9g\n", i, rt_trace[i]);
}
static void dump_tapes(void)
{
    const char *e = getenv("RT_DUMP"); char buf[1024], *t, *q;
    if (!e || !*e) return;
    snprintf(buf, sizeof buf, "%s", e);
    for (t = strtok(buf, ","); t; t = strtok(NULL, ",")) {
        int u = atoi(t); FILE *f; size_t i;
        if (!(q = strchr(t, ':')) || u < 0 || u >= NUNIT) continue;
        if (!(f = fopen(q + 1, "wb"))) continue;
        for (i = 0; i < U[u].nrec; i++) { unsigned int n = (unsigned int)U[u].r[i].n; fwrite(&n, 4, 1, f); fwrite(U[u].r[i].p, 1, n, f); }
        fclose(f);
    }
}
static void finish(int code, const char *why)
{
    fflush(stdout);
    dump_tapes();
    print_counts();
    fprintf(stderr, "RT: %s\n", why);
    fprintf(stderr, "RT: cards read %ld of %ld; numeric fields %ld; blank rules differ on %ld; cards with unread punches %ld; "
            "report lines %ld; tape records written %ld read %ld\n",
            n_cards_read, (long)U[5].nrec, n_fields, n_differ, n_unread, n_lines, n_recs_written, n_recs_read);
    if (flog) fclose(flog);
    exit(code);
}
static void die(int code, const char *fmt, long a, const char *s)
{
    char b[600];
    snprintf(b, sizeof b, fmt, a, s ? s : "");
    finish(code, b);
}
static Unit *unit(int u)
{
    if (u < 0 || u >= NUNIT) die(5, "unit number %ld out of range%s", u, "");
    return &U[u];
}
static void put_rec(Unit *t, const unsigned char *p, size_t n)
{
    size_t i;
    for (i = t->pos; i < t->nrec; i++) free(t->r[i].p);      /* a write ends the file at this record */
    t->nrec = t->pos;
    if (t->nrec == t->cap) { t->cap = t->cap ? 2 * t->cap : 64; t->r = realloc(t->r, t->cap * sizeof(Rec)); }
    t->r[t->nrec].p = malloc(n ? n : 1); memcpy(t->r[t->nrec].p, p, n); t->r[t->nrec].n = n;
    t->nrec++; t->pos++;
}

/* ------------------------------------------------------------------ FORMAT */
enum { K_GRP, K_I, K_F, K_E, K_A, K_X, K_T, K_SLASH, K_P, K_LIT };
typedef struct Node { int kind, rep, w, d; const char *lit; struct Node **kid; int nk; } Node;
typedef struct { Node *g; int idx, grep, leaf; } Frame;

static Node *node(int kind) { Node *n = calloc(1, sizeof(Node)); n->kind = kind; n->rep = 1; return n; }
static void add(Node *g, Node *k) { g->kid = realloc(g->kid, (g->nk + 1) * sizeof(Node *)); g->kid[g->nk++] = k; }
static const char *fmt_text = "";

static Node *parse_group(const char **ps)
{
    const char *s = *ps; Node *g = node(K_GRP);
    for (;;) {
        int has = 0, neg = 0, n = 0; Node *k; char c;
        while (*s == ' ' || *s == ',') s++;
        if (*s == 0) die(5, "FORMAT ends inside a group%s: %s", 0, fmt_text);
        if (*s == ')') { s++; break; }
        if (*s == '/') { add(g, node(K_SLASH)); s++; continue; }
        if (*s == '\002') { k = node(K_LIT); k->lit = ++s; while (*s && *s != '\002') s++; k->w = (int)(s - k->lit); if (*s) s++; add(g, k); continue; }
        if (*s == '-' || *s == '+') { neg = (*s == '-'); s++; }
        while (isdigit((unsigned char)*s)) { n = 10 * n + (*s - '0'); s++; has = 1; }
        if (neg) n = -n;
        c = (char)tolower((unsigned char)*s);
        if (c == '(') { s++; k = parse_group(&s); k->rep = has ? n : 1; add(g, k); continue; }
        s++;
        switch (c) {
        case 'p': k = node(K_P); k->w = n; add(g, k); continue;
        case 'x': k = node(K_X); k->w = has ? n : 1; add(g, k); continue;
        case 'h': k = node(K_LIT); k->lit = s; k->w = n; s += n; add(g, k); continue;
        case 't': k = node(K_T); k->w = 0; while (isdigit((unsigned char)*s)) { k->w = 10 * k->w + (*s - '0'); s++; } add(g, k); continue;
        case 'i': k = node(K_I); break;
        case 'f': k = node(K_F); break;
        case 'e': case 'd': case 'g': k = node(K_E); break;
        case 'a': k = node(K_A); break;
        default: die(5, "FORMAT descriptor not handled (character code %ld): %s", (unsigned char)c, fmt_text); return 0;
        }
        k->rep = has ? n : 1;
        while (isdigit((unsigned char)*s)) { k->w = 10 * k->w + (*s - '0'); s++; }
        if (*s == '.') { s++; while (isdigit((unsigned char)*s)) { k->d = 10 * k->d + (*s - '0'); s++; } }
        add(g, k);
    }
    *ps = s; return g;
}
static int has_data(Node *g)
{
    int i;
    for (i = 0; i < g->nk; i++) {
        Node *k = g->kid[i];
        if (k->kind == K_I || k->kind == K_F || k->kind == K_E || k->kind == K_A) return 1;
        if (k->kind == K_GRP && has_data(k)) return 1;
    }
    return 0;
}
/* a FORMAT is parsed once and kept */
#define NCACHE 1024
static struct { const char *key; Node *top; } cache[NCACHE];
static int ncache = 0;
static Node *get_format(const char *f)
{
    int i; const char *s; Node *top;
    for (i = 0; i < ncache; i++) if (cache[i].key == f) return cache[i].top;
    fmt_text = f; s = f;
    while (*s == ' ') s++;
    if (*s != '(') die(5, "FORMAT does not open with a parenthesis%s: %s", 0, f);
    s++; top = parse_group(&s);
    if (ncache < NCACHE) { cache[ncache].key = f; cache[ncache].top = top; ncache++; }
    return top;
}

/* ------------------------------------------------------------------ the statement in progress */
static int reading, cur_unit, scale;
static Node *top; static Frame st[32]; static int sp;
#define LINE 2048
static char line[LINE]; static int pos, len;                 /* output record, or input card */
static char seen[LINE];                                      /* input: columns a field covered */
static long card_no;

static Node *next_node(void)
{
    for (;;) {
        Frame *f = &st[sp]; Node *n;
        if (f->idx >= f->g->nk) {
            if (--f->grep > 0) { f->idx = 0; f->leaf = 0; continue; }
            if (sp > 0) { sp--; st[sp].idx++; continue; }
            return NULL;
        }
        n = f->g->kid[f->idx];
        if (n->kind == K_GRP) {
            if (sp + 1 >= 32) die(5, "FORMAT nested too deep%s: %s", 0, fmt_text);
            sp++; st[sp].g = n; st[sp].idx = 0; st[sp].grep = n->rep; st[sp].leaf = 0; continue;
        }
        return n;
    }
}
static void advance(Node *n)
{
    Frame *f = &st[sp];
    if (++f->leaf >= n->rep) { f->leaf = 0; f->idx++; }
}
static void revert(void)
{
    int i, at = 0;
    for (i = 0; i < top->nk; i++) if (top->kid[i]->kind == K_GRP) at = i;   /* the last group at the first level */
    sp = 0; st[0].g = top; st[0].idx = at; st[0].grep = 1; st[0].leaf = 0;
}
static void emit(void)
{
    if (cur_unit == 6) { fwrite(line, 1, (size_t)len, stdout); fputc('\n', stdout); n_lines++; }
    else put_rec(unit(cur_unit), (unsigned char *)line, (size_t)len);
    pos = len = 0;
}
static void close_card(void)
{
    int i, bad = 0;
    if (card_no <= 0) return;
    for (i = 0; i < len; i++) if (line[i] != ' ' && !seen[i]) { bad = 1; break; }
    if (bad) {
        n_unread++;
        if (flog) {
            fprintf(flog, "UNREAD card %ld  format %s\n  card |%.*s|\n  read |", card_no, fmt_text, len, line);
            for (i = 0; i < len; i++) fputc(seen[i] ? '-' : (line[i] != ' ' ? '^' : ' '), flog);
            fprintf(flog, "|\n");
        }
    }
}
static void next_card(void)
{
    Unit *t = unit(cur_unit);
    close_card();
    if (t->pos >= t->nrec)
        die(3, cur_unit == 5 ? "END OF CARDS: a READ on unit %ld found no card left, FORMAT %s" : "END OF FILE: formatted READ on unit %ld, FORMAT %s", cur_unit, fmt_text);
    len = (int)t->r[t->pos].n; if (len > LINE - 1) len = LINE - 1;
    memcpy(line, t->r[t->pos].p, (size_t)len);
    memset(line + len, ' ', (size_t)(LINE - len));
    memset(seen, 0, LINE);
    t->pos++; pos = 0;
    if (cur_unit == 5) { card_no = (long)t->pos; n_cards_read++; } else card_no = 0;
}
static void put(char c)
{
    if (pos >= LINE - 1) return;
    while (len < pos) line[len++] = ' ';
    line[pos++] = c; if (pos > len) len = pos;
}
static void control(Node *n)
{
    int i;
    switch (n->kind) {
    case K_X: pos += n->w; break;
    case K_T: pos = n->w > 0 ? n->w - 1 : 0; break;
    case K_P: scale = n->w; break;
    case K_SLASH: if (reading) next_card(); else emit(); break;
    case K_LIT: if (reading) pos += n->w; else for (i = 0; i < n->w; i++) put(n->lit[i]); break;
    }
    if (pos > LINE - 1) pos = LINE - 1;
}
static void start(cilist *c, int rd)
{
    reading = rd; cur_unit = c->ciunit; scale = 0;
    top = get_format(c->cifmt); fmt_text = c->cifmt;
    sp = 0; st[0].g = top; st[0].idx = 0; st[0].grep = 1; st[0].leaf = 0;
    pos = len = 0;
    if (rd) next_card();
}

/* ------------------------------------------------------------------ reading a numeric field */
/* The field is squeezed under one of the two blank rules, then read. Returns 0 if a character does not belong. */
static int squeeze(const char *f, int w, int zero, char *out)
{
    int i = 0, n = 0;
    while (i < w && f[i] == ' ') i++;
    for (; i < w; i++) {
        if (f[i] == ' ') { if (zero) out[n++] = '0'; }
        else out[n++] = f[i];
    }
    out[n] = 0; return n;
}
static int read_int(const char *s, long *v)
{
    long x = 0; int neg = 0;
    if (*s == '+' || *s == '-') { neg = (*s == '-'); s++; }
    for (; *s; s++) { if (!isdigit((unsigned char)*s)) return 0; x = 10 * x + (*s - '0'); }
    *v = neg ? -x : x; return 1;
}
static int read_real(const char *s, int d, int k, double *v)
{
    char m[80], b[120]; int n = 0, point = 0, frac = 0, ex = 0, hasexp = 0, neg = 0, eneg = 0;
    if (*s == '+' || *s == '-') { neg = (*s == '-'); s++; }
    for (; *s && (isdigit((unsigned char)*s) || *s == '.'); s++) {
        if (*s == '.') { if (point) return 0; point = 1; continue; }
        if (n < 60) m[n++] = *s; else if (!point) return 0;
        if (point) frac++;
    }
    m[n] = 0;
    if (*s) {
        hasexp = 1;
        if (*s == 'E' || *s == 'e' || *s == 'D' || *s == 'd') { s++; if (*s == '+' || *s == '-') { eneg = (*s == '-'); s++; } }
        else if (*s == '+' || *s == '-') { eneg = (*s == '-'); s++; }
        else return 0;
        for (; *s; s++) { if (!isdigit((unsigned char)*s)) return 0; if (ex < 100000) ex = 10 * ex + (*s - '0'); }
        if (eneg) ex = -ex;
    }
    if (!point) frac = d;                     /* no punched point: the last d digits are the fraction */
    if (!hasexp) ex -= k;                     /* a scale factor applies only where no exponent is punched */
    snprintf(b, sizeof b, "%s%se%d", neg ? "-" : "", n ? m : "0", ex - frac);
    *v = strtod(b, NULL); return 1;
}
static void get_field(Node *n, char *ptr, ftnlen L)
{
    char a[LINE], z[LINE]; const char *f = line + pos; int w = n->w, i;
    if (pos + w > LINE - 1) w = LINE - 1 - pos;
    for (i = 0; i < w; i++) seen[pos + i] = 1;
    if (n->kind == K_A) {
        if (w >= L) memcpy(ptr, f + (w - L), (size_t)L);
        else { memcpy(ptr, f, (size_t)w); memset(ptr + w, ' ', (size_t)(L - w)); }
        pos += n->w; return;
    }
    n_fields++;
    squeeze(f, w, 0, a); squeeze(f, w, 1, z);
    if (n->kind == K_I) {
        long va, vz; int oka = read_int(a, &va), okz = read_int(z, &vz);
        if (!(blank_zero ? okz : oka)) {
            char b[400]; snprintf(b, sizeof b, "card %ld columns %d-%d hold |%.*s|, not an integer; FORMAT %s", card_no, pos + 1, pos + w, w, f, fmt_text);
            finish(4, b);
        }
        if (oka && okz && va != vz) {
            n_differ++;
            if (flog) fprintf(flog, "DIFFER card %ld columns %d-%d I%d |%.*s| blanks skipped %ld, blanks as zeros %ld\n  card |%.*s|\n",
                              card_no, pos + 1, pos + w, n->w, w, f, va, vz, len, line);
        }
        if (L == (ftnlen)sizeof(short)) *(short *)ptr = (short)(blank_zero ? vz : va);
        else *(integer *)ptr = (integer)(blank_zero ? vz : va);
    } else {
        double va = 0, vz = 0; int oka = read_real(a, n->d, scale, &va), okz = read_real(z, n->d, scale, &vz);
        if (!(blank_zero ? okz : oka)) {
            char b[400]; snprintf(b, sizeof b, "card %ld columns %d-%d hold |%.*s|, not a number; FORMAT %s", card_no, pos + 1, pos + w, w, f, fmt_text);
            finish(4, b);
        }
        if (oka && okz && va != vz) {
            n_differ++;
            if (flog) fprintf(flog, "DIFFER card %ld columns %d-%d %c%d.%d |%.*s| blanks skipped %.9g, blanks as zeros %.9g\n  card |%.*s|\n",
                              card_no, pos + 1, pos + w, n->kind == K_F ? 'F' : 'E', n->w, n->d, w, f, va, vz, len, line);
        }
        if (L == (ftnlen)sizeof(double)) *(double *)ptr = blank_zero ? vz : va;
        else *(float *)ptr = (float)(blank_zero ? vz : va);
    }
    pos += n->w;
}

/* ------------------------------------------------------------------ writing a field */
static void stars(int w) { while (w-- > 0) put('*'); }
static void put_right(const char *s, int w)
{
    int n = (int)strlen(s);
    if (n > w) { stars(w); return; }
    while (w-- > n) put(' ');
    while (*s) put(*s++);
}
static void put_field(Node *n, char *ptr, ftnlen L)
{
    char b[400]; int w = n->w, d = n->d, i;
    if (n->kind == K_A) {
        if (w > L) { for (i = 0; i < w - L; i++) put(' '); for (i = 0; i < L; i++) put(ptr[i]); }
        else for (i = 0; i < w; i++) put(ptr[i]);
        return;
    }
    if (n->kind == K_I) {
        long v = (L == (ftnlen)sizeof(short)) ? *(short *)ptr : *(integer *)ptr;
        snprintf(b, sizeof b, "%ld", v); put_right(b, w); return;
    }
    {
        double x = (L == (ftnlen)sizeof(double)) ? *(double *)ptr : (double)*(float *)ptr;
        if (isnan(x) || isinf(x)) { put_right(isnan(x) ? "NaN" : (x < 0 ? "-Inf" : "Inf"), w); return; }
        if (n->kind == K_F) {
            char *s = b + 1; int neg = x < 0, nz = 0;
            if (d > 300) d = 300;
            x = fabs(x) * pow(10.0, (double)scale);
            if (x >= 1e60) { stars(w); return; }
            snprintf(s, sizeof b - 1, "%.*f", d, x);
            for (i = 0; s[i]; i++) if (s[i] >= '1' && s[i] <= '9') nz = 1;
            if (!nz) neg = 0;                                        /* a value that prints as zero carries no sign */
            if (s[0] == '0' && s[1] == '.' && (int)strlen(s) + neg > w) s++;   /* the leading zero goes first when room is short */
            if (d == 0 && !strchr(s, '.')) strcat(s, ".");
            if (neg) *--s = '-';
            put_right(s, w); return;
        }
        {   /* E: with no scale factor, .ddddE+ee ; with kP, k digits before the point */
            int neg = x < 0, k = scale, e = 0, nd = (k > 0) ? d + 1 : d + k; char m[80], t[120], *q = t;
            if (nd < 1 || nd > 60) { stars(w); return; }
            x = fabs(x);
            if (x != 0) {
                snprintf(m, sizeof m, "%.*e", nd - 1, x);              /* d.ddd e+xx, nd significant digits */
                e = atoi(strchr(m, 'e') + 1) + 1;                       /* exponent for the form .ddd */
                memmove(m + 1, m + 2, strlen(m + 2) + 1);               /* drop the point: digits then e.. */
                m[nd] = 0;
            } else { memset(m, '0', (size_t)nd); m[nd] = 0; e = k > 0 ? k : 0; }
            if (neg) *q++ = '-';
            if (k > 0) { for (i = 0; i < k && i < nd; i++) *q++ = m[i]; *q++ = '.'; for (; i < nd; i++) *q++ = m[i]; e -= k; }
            else { *q++ = '.'; for (i = 0; i < -k; i++) *q++ = '0'; for (i = 0; i < nd; i++) *q++ = m[i]; e -= k; }
            if (x == 0) e = 0;
            if (abs(e) < 100) sprintf(q, "E%c%02d", e < 0 ? '-' : '+', abs(e)); else sprintf(q, "%c%03d", e < 0 ? '-' : '+', abs(e));
            put_right(t, w);
        }
    }
}

/* ------------------------------------------------------------------ the calls the C files make: formatted */
integer s_rsfe(cilist *c) { start(c, 1); return 0; }
integer s_wsfe(cilist *c) { start(c, 0); return 0; }
integer do_fio(integer *number, char *ptr, ftnlen L)
{
    int i;
    for (i = 0; i < *number; i++, ptr += L) {
        for (;;) {
            Node *n = next_node();
            if (!n) {
                if (!has_data(top)) die(5, "a list item is left and the FORMAT has no field for it%s: %s", 0, fmt_text);
                if (reading) next_card(); else emit();
                revert(); continue;
            }
            if (n->kind == K_I || n->kind == K_F || n->kind == K_E || n->kind == K_A) {
                if (reading) get_field(n, ptr, L); else put_field(n, ptr, L);
                advance(n); break;
            }
            control(n); advance(n);
        }
    }
    return 0;
}
static void run_out(void)
{
    for (;;) {
        Node *n = next_node();
        if (!n || n->kind == K_I || n->kind == K_F || n->kind == K_E || n->kind == K_A) return;
        control(n); advance(n);
    }
}
integer e_rsfe(void) { run_out(); close_card(); card_no = 0; return 0; }
integer e_wsfe(void) { run_out(); emit(); return 0; }

/* ------------------------------------------------------------------ unformatted (the scratch tapes) */
static int ureading, uunit; static unsigned char *ubuf; static size_t ulen, ucap, upos;
integer s_wsue(cilist *c) { ureading = 0; uunit = c->ciunit; ulen = 0; unit(uunit); return 0; }
integer s_rsue(cilist *c)
{
    Unit *t = unit(c->ciunit);
    ureading = 1; uunit = c->ciunit; upos = 0;
    if (t->pos >= t->nrec) die(3, "END OF FILE: unformatted READ on unit %ld found no record left%s", uunit, "");
    return 0;
}
integer do_uio(integer *number, char *ptr, ftnlen L)
{
    size_t n = (size_t)*number * (size_t)L;
    if (ureading) {
        Unit *t = unit(uunit); Rec *r = &t->r[t->pos];
        if (upos + n > r->n) die(5, "unformatted READ on unit %ld asks for more than the record holds%s", uunit, "");
        memcpy(ptr, r->p + upos, n); upos += n;
    } else {
        if (ulen + n > ucap) { ucap = 2 * (ulen + n) + 256; ubuf = realloc(ubuf, ucap); }
        memcpy(ubuf + ulen, ptr, n); ulen += n;
    }
    return 0;
}
integer e_rsue(void) { unit(uunit)->pos++; n_recs_read++; return 0; }
integer e_wsue(void) { put_rec(unit(uunit), ubuf, ulen); n_recs_written++; return 0; }
integer f_rew(alist *a) { unit(a->aunit)->pos = 0; return 0; }
integer f_end(alist *a)
{
    Unit *t = unit(a->aunit); size_t i;
    for (i = t->pos; i < t->nrec; i++) free(t->r[i].p);
    t->nrec = t->pos; return 0;
}
int s_stop(char *s, ftnlen n)
{
    char b[80];
    if (n > 0) snprintf(b, sizeof b, "STOP %.*s", (int)n, s); else snprintf(b, sizeof b, "STOP");
    finish(0, b); return 0;
}
void f_init(void) {}
void f_exit(void) {}

/* ------------------------------------------------------------------ arithmetic */
double pow_dd(doublereal *a, doublereal *b) { return pow(*a, *b); }
double pow_ri(real *a, integer *b)
{
    double p = 1, x = *a; long n = *b; unsigned long u;
    if (n != 0) {
        if (n < 0) { n = -n; x = 1 / x; }
        for (u = (unsigned long)n;;) { if (u & 1) p *= x; if (u >>= 1) x *= x; else break; }
    }
    return p;
}
double r_lg10(real *x) { return log10((double)*x); }
double r_sign(real *a, real *b) { double x = *a >= 0 ? *a : -*a; return *b >= 0 ? x : -x; }

/* ------------------------------------------------------------------ main */
static void on_alarm(int sig) { (void)sig; finish(9, "TIME LIMIT: the run was still going when the time limit came"); }
int main(void)
{
    char buf[LINE]; const char *e; Unit *t = &U[5]; int secs = 120;
    if ((e = getenv("RT_BLANK")) && !strcmp(e, "zero")) blank_zero = 1;
    if ((e = getenv("RT_FIELDLOG")) && *e) flog = fopen(e, "w");
    if ((e = getenv("RT_ALARM")) && atoi(e) > 0) secs = atoi(e);
    while (fgets(buf, sizeof buf, stdin)) {
        size_t n = strlen(buf);
        while (n && (buf[n - 1] == '\n' || buf[n - 1] == '\r')) n--;
        t->pos = t->nrec; put_rec(t, (unsigned char *)buf, n);
    }
    t->pos = 0;
    signal(SIGALRM, on_alarm); alarm((unsigned)secs);
    MAIN__();
    finish(0, "END OF MAIN");
    return 0;
}
