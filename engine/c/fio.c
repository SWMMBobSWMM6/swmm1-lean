/* fio.c -- Fortran-IV formatted/unformatted I/O for the SWMM1 Runoff port.
 * No libc dependence beyond what the math library needs; all buffers static.
 *
 * Format support: Iw, Fw.d, Ew.d, Aw, nX, 'literal', nHtext, /, repeat
 * counts, parenthesised groups, and format reversion to the last top-level
 * group when items remain.  Blanks in numeric input fields are ignored (BN).
 */
#include "fio.h"

FItem FL[FIO_MAXITEMS];
int   FN;
int   FIV[FIO_MAXITEMS];
float FRV[FIO_MAXITEMS];

/* ---------------- buffers ---------------- */
#define CARD_MAX   (512*1024)
#define PRINT_MAX  (12*1024*1024)
#define NUNITS     21
#define BIG_TAPE   (6*1024*1024)
#define SMALL_TAPE (64*1024)

static char  g_cards[CARD_MAX]; static int g_cards_len, g_cards_pos, g_cards_n;
static char  g_print[PRINT_MAX]; static int g_print_len;
/* units 8 (NOUT), 10 (NTQUAL) and 12 (IFPRNT) carry the per-step records; the rest are small */
static char  g_t8[BIG_TAPE], g_t10[BIG_TAPE], g_t12[BIG_TAPE], g_tsmall[NUNITS][SMALL_TAPE];
static char *g_tape[NUNITS]; static int g_tape_cap[NUNITS];
static int   g_tape_len[NUNITS], g_tape_pos[NUNITS];
static int   g_eof, g_stop, g_stop_where, g_overflow, g_prev_start=-1;   /* g_prev_start: previous printed line, for '+' overprint */
static void tapes_init(void){ for(int u=0;u<NUNITS;u++){ g_tape[u]=g_tsmall[u]; g_tape_cap[u]=SMALL_TAPE; } g_tape[8]=g_t8; g_tape[10]=g_t10; g_tape[12]=g_t12; g_tape_cap[8]=g_tape_cap[10]=g_tape_cap[12]=BIG_TAPE; }


void fio_reset(void){
    tapes_init();
    g_cards_len=g_cards_pos=g_cards_n=0; g_print_len=0; g_eof=g_stop=0; g_stop_where=0; g_overflow=0; g_prev_start=-1;
    for(int u=0;u<NUNITS;u++){ g_tape_len[u]=0; g_tape_pos[u]=0; }
}
void fio_set_cards(const char *text, int len){
    if(len>CARD_MAX-1) len=CARD_MAX-1;
    for(int i=0;i<len;i++) g_cards[i]=text[i];
    g_cards_len=len; g_cards_pos=0; g_cards_n=0;
}
int fio_eof(void){ return g_eof; }
void fio_stop(void){ g_stop=1; }
void fio_stop_at(int where){ g_stop=1; g_stop_where=where; }
int fio_stop_where(void){ return g_stop_where; }
int fio_stopped(void){ return g_stop; }
int fio_overflow(void){ return g_overflow; }
const char *fio_print_text(void){ return g_print; }
int fio_print_len(void){ return g_print_len; }
const char *fio_unit_data(int u){ return (u>0&&u<NUNITS)? g_tape[u] : ""; }
int fio_unit_len(int u){ return (u>0&&u<NUNITS)? g_tape_len[u] : 0; }
int fio_cards_read(void){ return g_cards_n; }
int fio_cards_remaining(void){ int n=0,blank=1; for(int i=g_cards_pos;i<g_cards_len;i++){ char c=g_cards[i]; if(c=='\n'){ if(!blank) n++; blank=1; } else if(c!=' '&&c!='\r'&&c!='\t') blank=0; } if(!blank) n++; return n; }

/* ---------------- card reader ---------------- */
static char g_card[81];
static int next_card(void){
    for(int i=0;i<80;i++) g_card[i]=' ';
    g_card[80]=0;
    if(g_cards_pos>=g_cards_len){ g_eof=1; return 0; }
    int i=0;
    while(g_cards_pos<g_cards_len){
        char c=g_cards[g_cards_pos++];
        if(c=='\n') break;
        if(c=='\r') continue;
        if(i<80) g_card[i++]=c;
    }
    g_cards_n++;
    return 1;
}

/* ---------------- printer ---------------- */
static char g_line[160]; static int g_line_len, g_line_max; static int g_line_open;
static void print_putc(char c){ if(g_print_len<PRINT_MAX-1) g_print[g_print_len++]=c; else g_overflow|=1; }
static void line_begin(void){ for(int i=0;i<160;i++) g_line[i]=' '; g_line_len=0; g_line_max=0; g_line_open=1; }
static void line_put(char c){ if(g_line_len<159){ g_line[g_line_len++]=c; if(g_line_len>g_line_max) g_line_max=g_line_len; } }

static void line_flush(void){
    if(!g_line_open) return;
    int n=g_line_max; while(n>0 && g_line[n-1]==' ') n--;
    if(n>0 && g_line[0]=='+' && g_prev_start>=0){
        /* overprint: overlay non-blank characters onto the previous line */
        int pl = g_print_len-1 - g_prev_start;          /* previous line length without '\n' */
        g_print_len--;                                   /* drop its '\n' */
        for(int i=1;i<n;i++){
            if(g_line[i]==' ') continue;
            while(pl<=i){ print_putc(' '); pl++; }
            g_print[g_prev_start+i]=g_line[i];
        }
        print_putc('\n');
        g_line_open=0; g_line_len=0;
        return;
    }
    g_prev_start=g_print_len;
    if(n==0){ print_putc(' '); }  /* keep control column */
    for(int i=0;i<n;i++) print_putc(g_line[i]);
    print_putc('\n');
    g_line_open=0; g_line_len=0;
}

/* ---------------- format scanner ---------------- */
typedef struct { char k; int w, d, rep; const char *s; int slen; int p; } ED;  /* k: I F E A X S / T ; p: scale factor */
#define MAXED 512
static ED  g_ed[MAXED]; static int g_ned, g_revert, g_scale;

static int isdig(char c){ return c>='0'&&c<='9'; }

/* expand format string into flat list g_ed; returns 0 on error */
static int expand(const char *f, int *pos, int depth){
    /* assumes f[*pos] is just after '(' */
    int start_count = g_ned;
    while(f[*pos]){
        char c=f[*pos];
        if(c==' '||c==','){ (*pos)++; continue; }
        if(c==')'){ (*pos)++; return 1; }
        int rep=1;
        if(isdig(c)){ rep=0; while(isdig(f[*pos])){ rep=rep*10+(f[*pos]-'0'); (*pos)++; } c=f[*pos]; }
        if(c=='('){
            (*pos)++;
            int save=*pos; int first=g_ned;
            for(int r=0;r<rep;r++){ *pos=save; if(!expand(f,pos,depth+1)) return 0; }
            if(depth==0) g_revert=first;
            continue;
        }
        if(c=='\''){
            (*pos)++; const char *s=f+*pos; int n=0;
            while(f[*pos] && !(f[*pos]=='\'' && f[*pos+1]!='\'')){ if(f[*pos]=='\''&&f[*pos+1]=='\'') (*pos)++; (*pos)++; n++; }
            (*pos)++;
            if(g_ned<MAXED){ g_ed[g_ned++]=(ED){'S',0,0,1,s,(int)((f+*pos-1)-s),0}; }
            continue;
        }
        if(c=='H'){ /* rep is the Hollerith count */
            (*pos)++; const char *s=f+*pos; *pos+=rep;
            if(g_ned<MAXED) g_ed[g_ned++]=(ED){'S',0,0,1,s,rep,0};
            continue;
        }
        if(c=='P'){ (*pos)++; g_scale=rep; continue; }           /* nP scale factor, persists for the statement */
        if(c=='T'){ (*pos)++; int n=0; while(isdig(f[*pos])){ n=n*10+(f[*pos]-'0'); (*pos)++; } if(g_ned<MAXED) g_ed[g_ned++]=(ED){'T',n,0,1,0,0,0}; continue; }
        if(c=='X'){ (*pos)++; if(g_ned<MAXED) g_ed[g_ned++]=(ED){'X',rep,0,1,0,0,0}; continue; }
        if(c=='/'){ (*pos)++; for(int r=0;r<rep;r++) if(g_ned<MAXED) g_ed[g_ned++]=(ED){'/',0,0,1,0,0,0}; continue; }
        if(c=='I'||c=='F'||c=='E'||c=='A'||c=='D'||c=='G'){
            (*pos)++; int w=0,d=0;
            while(isdig(f[*pos])){ w=w*10+(f[*pos]-'0'); (*pos)++; }
            if(f[*pos]=='.'){ (*pos)++; while(isdig(f[*pos])){ d=d*10+(f[*pos]-'0'); (*pos)++; } }
            if(c=='D') c='E';
            if(c=='G') c='F';
            for(int r=0;r<rep;r++) if(g_ned<MAXED) g_ed[g_ned++]=(ED){c,w,d,1,0,0,g_scale};
            continue;
        }
        /* unknown char: skip */
        (*pos)++;
    }
    (void)start_count;
    return 1;
}
static void parse_format(const char *f){
    g_ned=0; g_revert=0; g_scale=0; int pos=0;
    while(f[pos]==' ') pos++;
    if(f[pos]=='(') pos++;
    expand(f,&pos,0);
}

/* ---------------- number helpers ---------------- */
static double pow10d_(int n){ double r=1.0; if(n>=0){ while(n-->0) r*=10.0; } else { while(n++<0) r/=10.0; } return r; }

static int read_int(const char *s,int w){
    int v=0,neg=0;
    for(int i=0;i<w;i++){ char c=s[i]; if(c=='-') neg=1; else if(isdig(c)) v=v*10+(c-'0'); }
    return neg?-v:v;
}
static float read_real(const char *s,int w,int d){
    /* BN: blanks ignored. Accepts optional sign, digits, '.', optional E/D exponent */
    double mant=0; int neg=0, seen_pt=0, frac=0, i=0, ex=0, exneg=0, inexp=0, any=0;
    for(i=0;i<w;i++){
        char c=s[i];
        if(c==' ') continue;
        if(inexp){ if(c=='-') exneg=1; else if(c=='+'){} else if(isdig(c)) ex=ex*10+(c-'0'); continue; }
        if(c=='-'){ neg=1; continue; }
        if(c=='+') continue;
        if(c=='.'){ seen_pt=1; continue; }
        if(c=='E'||c=='D'||c=='e'||c=='d'){ inexp=1; continue; }
        if(isdig(c)){ any=1; mant=mant*10+(c-'0'); if(seen_pt) frac++; continue; }
    }
    if(!any) return 0.f;
    if(!seen_pt) frac=d;
    double v=mant*pow10d_(-frac);
    if(inexp) v*=pow10d_(exneg?-ex:ex);
    return (float)(neg?-v:v);
}
static void put_padded(const char *buf,int n,int w){ /* right-justify n chars in w */
    if(n>w){ for(int i=0;i<w;i++) line_put('*'); return; }
    for(int i=0;i<w-n;i++) line_put(' ');
    for(int i=0;i<n;i++) line_put(buf[i]);
}
static void write_int(int v,int w){
    char b[24]; int n=0; unsigned u = v<0 ? (unsigned)(-(long long)v) : (unsigned)v;
    if(u==0) b[n++]='0';
    while(u){ b[n++]='0'+u%10; u/=10; }
    if(v<0) b[n++]='-';
    char r[24]; for(int i=0;i<n;i++) r[i]=b[n-1-i];
    put_padded(r,n,w);
}
static int nonfinite(float v){ return !(v==v) || v>3.0e38f || v<-3.0e38f; }
static void write_real(float fv,int w,int d){
    if(nonfinite(fv)){ for(int i=0;i<w;i++) line_put('*'); return; }   /* overflow field, as the 360 runtime printed */
    /* Fw.d like IBM: no leading zero before '.' when it would not fit; we emit "0." when room */
    double v=fv; int neg=v<0; if(neg) v=-v;
    double scale=pow10d_(d);
    double r=v*scale+0.5;
    /* integer part of r as unsigned long long */
    unsigned long long iv=(unsigned long long)r;
    char digs[40]; int n=0;
    if(iv==0) digs[n++]='0';
    while(iv){ digs[n++]='0'+(int)(iv%10); iv/=10; }
    /* digs reversed; ensure at least d+1 digits */
    while(n<d+1) digs[n++]='0';
    char out[48]; int m=0;
    if(neg) out[m++]='-';
    int ip=n-d;
    if(ip==1 && digs[n-1]=='0' && d>0){
        /* value < 1: IBM printed leading zero if room; emit "0." then drop it if too wide */
        out[m++]='0';
    } else {
        for(int i=n-1;i>=d;i--) out[m++]=digs[i];
    }
    if(d>0 || 1){ out[m++]='.'; }
    for(int i=d-1;i>=0;i--) out[m++]=digs[i];
    if(m>w && out[neg?1:0]=='0' && ip==1 && d>0){ /* drop leading zero */
        for(int i=(neg?1:0); i<m-1;i++) out[i]=out[i+1];
        m--;
    }
    put_padded(out,m,w);
}
static void write_exp(float fv,int w,int d,int k){
    if(nonfinite(fv)){ for(int i=0;i<w;i++) line_put('*'); return; }
    /* Ew.d : 0.ddddE+ee ; with kPEw.d (k>0): k digits before the point, d-k+1 after */
    double v=fv; int neg=v<0; if(neg) v=-v;
    int ex=0; int lead = k>0 ? k : 0; int frac = k>0 ? d-k+1 : d; if(frac<0) frac=0;
    if(v!=0){ while(v>=1.0){ v/=10; ex++; } while(v<0.1){ v*=10; ex--; } }
    /* now 0.1 <= v < 1 ; shift mantissa by lead digits */
    double mant=v*pow10d_(lead); ex-=lead;
    double r=mant*pow10d_(frac)+0.5; unsigned long long iv=(unsigned long long)r;
    if(v!=0 && iv>=(unsigned long long)pow10d_(frac+lead)){ iv/=10; ex++; }
    char digs[40]; int n=0; if(iv==0) digs[n++]='0'; while(iv){ digs[n++]='0'+(int)(iv%10); iv/=10; }
    while(n<frac+lead) digs[n++]='0';
    char out[64]; int m=0;
    if(neg) out[m++]='-';
    if(lead==0) out[m++]='0';
    for(int i=n-1;i>=frac;i--) out[m++]=digs[i];
    out[m++]='.';
    for(int i=frac-1;i>=0;i--) out[m++]=digs[i];
    out[m++]='E'; out[m++]= ex<0?'-':'+'; int ae=ex<0?-ex:ex;
    out[m++]='0'+(ae/10)%10; out[m++]='0'+ae%10;
    put_padded(out,m,w);
}

/* ---------------- formatted READ ---------------- */
void fio_read(int unit, const char *fmt){
    (void)unit;
    parse_format(fmt);
    int item=0, col=0, e=0;
    if(!next_card()) { return; }
    for(;;){
        if(e>=g_ned){
            if(item>=FN) break;
            /* reversion: new record, continue at g_revert */
            if(!next_card()) return;
            col=0; e=g_revert;
            if(e>=g_ned) break;
        }
        ED *d=&g_ed[e++];
        switch(d->k){
        case '/': if(!next_card()) return; col=0; break;
        case 'X': col+=d->w; break;
        case 'T': col=d->w-1; if(col<0) col=0; break;
        case 'S': col+=d->slen; break;
        case 'I': case 'F': case 'E': case 'A':
            if(item>=FN) { e=g_ned; break; }   /* no more items: stop at next data descriptor */
            {
                char fld[81]; int w=d->w; if(w>80) w=80;
                for(int i=0;i<w;i++) fld[i]= (col+i<80)? g_card[col+i] : ' ';
                FItem *it=&FL[item++];
                if(d->k=='I'){ int v=read_int(fld,w); if(it->t=='i') *(int*)it->p=v; else *(float*)it->p=(float)v; }
                else if(d->k=='A'){ unsigned char *bp=(unsigned char*)it->p; int off = w>4? w-4:0; for(int i=0;i<4;i++) bp[i]= (i < w) ? (unsigned char)fld[off+i] : ' '; }
                else { float v=read_real(fld,w,d->d); if(it->t=='r') *(float*)it->p=v; else *(int*)it->p=(int)v; }
                col+=d->w;
            }
            break;
        }
        if(item>=FN){
            /* consume trailing non-data descriptors only if they come before the next data descriptor? standard: stop at next data descriptor */
            int stop=0;
            while(e<g_ned){ char k=g_ed[e].k; if(k=='I'||k=='F'||k=='E'||k=='A'){ stop=1; break; } if(k=='/'){ e++; continue; } e++; }
            (void)stop;
            break;
        }
    }
}

/* ---------------- formatted WRITE ---------------- */
void fio_write(int unit, const char *fmt){
    (void)unit;
    parse_format(fmt);
    int item=0, e=0;
    line_begin();
    for(;;){
        if(e>=g_ned){
            if(item>=FN) break;
            line_flush(); line_begin(); e=g_revert;
            if(e>=g_ned) break;
        }
        ED *d=&g_ed[e++];
        switch(d->k){
        case '/': line_flush(); line_begin(); break;
        case 'X': for(int i=0;i<d->w;i++) line_put(' '); break;
        case 'T': { int n=d->w-1; if(n<0) n=0; if(n>159) n=159; while(g_line_len<n) line_put(' '); g_line_len=n; } break;
        case 'S': for(int i=0;i<d->slen;i++) line_put(d->s[i]); break;
        case 'I': case 'F': case 'E': case 'A':
            if(item>=FN){ e=g_ned; break; }
            {
                FItem *it=&FL[item++];
                if(d->k=='I'){ int v; if(it->t=='i') v=*(int*)it->p; else { float f=*(float*)it->p; if(nonfinite(f)){ for(int i=0;i<d->w;i++) line_put('*'); break; } v=(int)f; } write_int(v,d->w); }
                else if(d->k=='A'){ unsigned char *bp=(unsigned char*)it->p; int w=d->w; for(int i=0;i<w-4;i++) line_put(' '); for(int i=0;i<(w<4?w:4);i++) line_put((char)bp[i]); }
                else { float v = it->t=='r'? *(float*)it->p : (float)*(int*)it->p; if(d->k=='F'){ if(d->p) v=(float)(v*pow10d_(d->p)); write_real(v,d->w,d->d); } else write_exp(v,d->w,d->d,d->p); }
            }
            break;
        }
        if(item>=FN){
            /* emit remaining literal/X descriptors up to the next data descriptor */
            while(e<g_ned){ ED *q=&g_ed[e]; if(q->k=='I'||q->k=='F'||q->k=='E'||q->k=='A') break;
                if(q->k=='/'){ line_flush(); line_begin(); }
                else if(q->k=='X'){ for(int i=0;i<q->w;i++) line_put(' '); }
                else if(q->k=='T'){ int n=q->w-1; if(n<0) n=0; if(n>159) n=159; while(g_line_len<n) line_put(' '); g_line_len=n; }
                else if(q->k=='S'){ for(int i=0;i<q->slen;i++) line_put(q->s[i]); }
                e++; }
            break;
        }
    }
    line_flush();
}

/* ---------------- unformatted tapes ---------------- */
/* write at the current position; a WRITE after REWIND truncates, as on tape */
static void tape_put(int u,const void *p,int n){ const char *c=p; for(int i=0;i<n;i++){ if(g_tape_pos[u]<g_tape_cap[u]) g_tape[u][g_tape_pos[u]++]=c[i]; else g_overflow|=2; } g_tape_len[u]=g_tape_pos[u]; }
void fio_uwrite(int unit){
    if(unit<=0||unit>=NUNITS) return;
    int n=FN*4;
    tape_put(unit,&n,4);
    for(int i=0;i<FN;i++) tape_put(unit,FL[i].p,4);
    tape_put(unit,&n,4);
}
void fio_uread(int unit){
    if(unit<=0||unit>=NUNITS) return;
    int u=unit; int pos=g_tape_pos[u];
    if(pos+4>g_tape_len[u]){ g_eof=1; return; }
    int n; { char *c=(char*)&n; for(int i=0;i<4;i++) c[i]=g_tape[u][pos+i]; } pos+=4;
    int words=n/4;
    for(int i=0;i<FN && i<words;i++){ char *dst=FL[i].p; for(int k=0;k<4;k++) dst[k]=g_tape[u][pos+i*4+k]; }
    pos+=n+4; g_tape_pos[u]=pos;
}
void fio_rewind(int unit){ if(unit>0&&unit<NUNITS){ g_tape_pos[unit]=0; } }
