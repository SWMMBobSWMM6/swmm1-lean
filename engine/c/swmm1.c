/* swmm1.c -- SWMM Version 1 (October 1971) Runoff Block, translated
 * statement-for-statement from the Volume IV Program Listing (EPA 11024 DOC 10/71,
 * Metcalf & Eddy / University of Florida / Water Resources Engineers).
 *
 * Fortran names, statement labels and statement order are preserved so each
 * C line can be checked against its card (RUNO/HYDR/RHYD/WSHE/GUTT/HCUR nn).
 * REAL is float (REAL*4), INTEGER is int, blank COMMON is the word array CM[]
 * (common.h), so the original aliasing and column-major storage are kept.
 * DO loops use zero-trip (modern) semantics; the listing never relies on the
 * one-trip rule with a zero count on a path that matters.
 */
#include <math.h>
#include "common.h"
#include "fio.h"

W CM[CM_WORDS];
static W CM_SNAP[CM_WORDS];
static void cm_snapshot(void){ for (int i = 0; i < CM_WORDS; i++) CM_SNAP[i] = CM[i]; }
W *swmm1_common_snap(void){ return CM_SNAP; }

/* COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5) */
int INCNT, IOUTCT, JIN_[10], JOUT_[10], NSCRAT_[5];
#define JIN(i)    JIN_[(i)-1]
#define JOUT(i)   JOUT_[(i)-1]
#define NSCRAT(i) NSCRAT_[(i)-1]

/* COMMON /LAB/ TITLE(18),XLAB(11),YLAB(6),HORIZ(20),VERT(7,6),IT  (HCURVE) */
static int LAB_TITLE[18], XLAB[11], YLAB[6], HORIZ_[20], VERT_[7*6], IT;
#define LTITLE(i) LAB_TITLE[(i)-1]
#define HORIZ(i)  HORIZ_[(i)-1]
#define VERT(i,j) VERT_[((i)-1)+((j)-1)*7]

static void HYDRO(void);
static void RHYDRO(int *INLET);
static void WSHED(void);
static void GUTTER(void);
static void HCURVE(int NTYPE, int INLET);
void CURVE(float *X, float *Y, int *NPT, int NCV, int NPLOT);
void GRAPH(int IC);
void SFQUAL(void);

#define SQRT(x)  sqrtf(x)
#define EXP(x)   expf(x)
#define SIN(x)   sinf(x)
#define COS(x)   cosf(x)
#define ABS(x)   fabsf(x)
#define FLOAT(x) ((float)(x))
#define POW(x,y) powf((x),(y))

/* ======================================================================= RUNO */
void RUNOFF(void)
{
    LB(); fio_write(6, "('1    ENTRY MADE TO RUNOFF MODEL')");              /* RUNO 4-5 */
    INCNT = INCNT + 1;                                                        /* RUNO 6 */
    IOUTCT = IOUTCT + 1;                                                      /* RUNO 7 */
    HYDRO();                                                                  /* RUNO 8 */
    if (fio_stopped()) return;
    GRAPH(0);                                                                 /* RUNO 9 */
    cm_snapshot();   /* host: keep the end-of-hydrology COMMON before SFQUAL overlays it */
    /* host guard (not in the listing): the 1971 job would hit end-of-file on unit 5
     * if no quality cards follow; here SFQUAL is simply not called in that case. */
    if (fio_cards_remaining() > 0) SFQUAL();                                  /* RUNO 10 */
    else { LB(); fio_write(6, "('0NO SURFACE QUALITY CARDS FOLLOW THE HYDROLOGY DECK -- SFQUAL NOT CALLED  (HOST NOTE, 2026)')"); }
}

/* ======================================================================= HYDR */
static void HYDRO(void)
{
    int I, J, II, IJ, JK, M, N, NX, NSPOT, KSPOT, ISUB, NRANVL, INLET = 0;
    float ERROR;

    /* ******** INITIALIZATION                                                 HYDR 21 */
    NW = 160; NG = 160; NING = 160; NRANVL = 200; NIN = 10; INTCNT = 0;      /* HYDR 23-28 */
    for (I = 1; I <= NW; I++) {                                               /* HYDR 29 */
        WFLOW(I) = 0.0f; WWIDTH(I) = 0.f; WDEPTH(I,1) = 0.f; WDEPTH(I,3) = 0.f;
        WDEPTH(I,2) = 0.f;                                                    /* HYDR 34 */
    }
    for (I = 1; I <= NG; I++) {                                               /* HYDR 35 */
        NPG(I) = 0; NGUT(I) = 0; QSUR(I) = 0.0f; DELD(I) = 0.0f; QIN(I) = 0.0f;
        GFLOW(I) = 0.0f; GDEPTH(I) = 0.f; GLEN(I) = 0.f;                      /* HYDR 43 */
    }
    for (J = 1; J <= NING; J++) NGTOI(J) = 0;                                 /* HYDR 44-45 */
    for (J = 1; J <= NIN; J++) {                                              /* HYDR 46 */
        NWTOI(J) = 0;
        for (I = 1; I <= NG; I++) { NWTOG(I,J) = 0; NGTOG(I,J) = 0; }        /* HYDR 48-50 */
    }
    for (I = 1; I <= NRANVL; I++) {                                           /* HYDR 51 (runs past HGRAPH(160), as on the 360) */
        HGRAPH(I) = 0.f; HTIME(I) = 0.f;
        for (J = 1; J <= 10; J++) RAIN(I,J) = 0.f;                            /* HYDR 54-55 */
    }
    SUMR = 0.0f; SUMI = 0.0f; SUMOFF = 0.0f; SUMST = 0.0f;                    /* HYDR 56-59 */

    /* ******** CALL INPUT SUBROUTINE                                          HYDR 61 */
    RHYDRO(&INLET);                                                           /* HYDR 63 */
    if (fio_stopped()) return;
    TIME = TZERO;                                                             /* HYDR 64 */

    /* ******** SET UP ORDERING ARRAY                                          HYDR 66 */
    NSPOT = 0;
    for (I = 1; I <= NING; I++) {                                             /* HYDR 67 */
        if (NGTOI(I) == 0) goto L2220;                                        /* HYDR 68 */
        NSPOT = NG + 1 - I;                                                   /* HYDR 69 */
        NGUT(NSPOT) = NGTOI(I);                                               /* HYDR 70 */
    }
    /* ******** BUILD TREE STRUCTURE                                           HYDR 71 */
L2220:
    for (I = 1; I <= NG; I++) {                                               /* HYDR 72 */
        KSPOT = NG + 1 - I;                                                   /* HYDR 73 */
        ISUB = NGUT(KSPOT);                                                   /* HYDR 74 */
        if (ISUB <= 0) continue;                                              /* HYDR 75 */
        for (J = 1; J <= NIN; J++) {                                          /* HYDR 76 */
            if (NGTOG(ISUB,J) == 0) break;                                    /* HYDR 77 */
            NSPOT = NSPOT - 1;                                                /* HYDR 78 */
            NGUT(NSPOT) = NGTOG(ISUB,J);                                      /* HYDR 79 */
        }
    }                                                                         /* HYDR 80 */
    /* ******** SHIFT TO START OF ARRAY                                        HYDR 81 */
    NSPOT = 0;                                                                /* HYDR 82 */
    for (I = 1; I <= NG; I++) {                                               /* HYDR 83 */
        if (NGUT(I) == 0) continue;                                           /* HYDR 84 */
        NSPOT = NSPOT + 1;                                                    /* HYDR 85 */
        NGUT(NSPOT) = NGUT(I);                                                /* HYDR 86 */
    }                                                                         /* HYDR 87 */

    /* ******** CALCULATE INLET HYDROGRAPH                                     HYDR 89 */
    M = (NSTEP + 99) / 100;                                                   /* HYDR 91 */
    I = 1;                                                                    /* HYDR 92 */
    HTIME(1) = TZERO / 3600.f;                                                /* HYDR 93 */
    for (II = 1; II <= NSTEP; II += M) {                                      /* HYDR 94 */
        I = I + 1;                                                            /* HYDR 95 */
        for (IJ = 1; IJ <= M; IJ++) {                                         /* HYDR 96 */
            TIME = TIME + DELT;                                               /* HYDR 97 */
            TIME2 = TIME - DELT2;                                             /* HYDR 98 */
            HTIME(I) = TIME / 3600.f;                                         /* HYDR 99 */
            /* ******** WATERSHED ELEMENTS (OVERLAND FLOW)                     HYDR101 */
            WSHED();                                                          /* HYDR103 */
            /* ******** GUTTER ELEMENTS                                        HYDR105 */
            if (NOG == 0) goto L340;                                          /* HYDR107 */
            GUTTER();                                                         /* HYDR108 */
L340:                                                                         /* HYDR109 */
            /* ******** HYDROGRAPH CONSTRUCTION                                HYDR111 */
            /* ******** WATERSHEDS CONNECTED DIRECTLY TO INLET                 HYDR113 */
            HGRAPH(I) = 0.f;                                                  /* HYDR114 */
            for (JK = 1; JK <= NIN; JK++) {                                   /* HYDR115 */
                if (NWTOI(JK) == 0) goto L380;                                /* HYDR116 */
                NX = NWTOI(JK);                                               /* HYDR117 */
                HGRAPH(I) = HGRAPH(I) + WFLOW(NX);                            /* HYDR118 */
            }
            /* ******** GUTTERS CONNECTED TO INLET                             HYDR120 */
L380:       if (NOG == 0) goto L420;                                          /* HYDR121 */
            for (JK = 1; JK <= NING; JK++) {                                  /* HYDR122 */
                if (NGTOI(JK) == 0) goto L420;                                /* HYDR123 */
                NX = NGTOI(JK);                                               /* HYDR124 */
                HGRAPH(I) = HGRAPH(I) + GFLOW(NX);                            /* HYDR125 */
            }
L420:                                                                         /* HYDR126 */
            /* ******** SUM FOR CONTINUITY CHECK                               HYDR127 */
            SUMOFF = SUMOFF + HGRAPH(I) * DELT;                               /* HYDR128 */
        }                                                                     /* HYDR130 */
    }                                                                         /* HYDR131 */

    /* ******** CONTINUITY CHECK                                               HYDR133 */
    for (N = 1; N <= NOW; N++) {                                              /* HYDR134 */
        J = NAMEW(N);                                                         /* HYDR135 */
        SUMST = SUMST + WDEPTH(J,1) * WAREA(J) * PCIMP(J) / 10000.f * (100.f - PCTZER)
                      + WDEPTH(J,2) * (100.f - PCIMP(J)) / 100.f;            /* HYDR136-137 */
    }                                                                         /* HYDR138 */
    ERROR = (SUMR - SUMI - SUMOFF - SUMST) * 100.f / SUMR;                    /* HYDR139 */
    LB(); LR(SUMR); LR(SUMI); LR(SUMOFF); LR(SUMST); LR(ERROR);               /* HYDR140 */
    fio_write(6, "('1TOTAL RAINFALL (CU FT)                        ',F10.0//"
                 "' TOTAL INFILTRATION (CU FT)                    ',F10.0//"
                 "' TOTAL GUTTER FLOW AT INLET (CU FT)            ',F10.0//"
                 "' TOTAL SURFACE STORAGE AT END OF STORM (CU FT)',F10.0//"
                 "' ERROR IN CONTINUITY, PERCENTAGE OF RAINFALL, ',F10.5)");  /* HYDR141-145 */
    /* ******** OUTPUT                                                         HYDR147 */
    HCURVE(1, INLET);                                                         /* HYDR149 */
    HCURVE(2, INLET);                                                         /* HYDR150 */
}

/* ======================================================================= RHYD */
static void RHYDRO(int *INLET_)
{
    int I, J, N, JK, NGOTO, NP, NHR, NMN, NSTOP, NTQUAL, NOUT, NQUAL;
    float W1, W2, W3, W4, W5, W6, W7, W8, W9, W10, W11;
    float G1, G2, G3, G4, G5, G6, G7;
#define INLET (*INLET_)

    /* **** GENERAL INFORMATION                                                RHYD 18 */
    LB(); for (I = 1; I <= 40; I++) LA(TITLE(I));
    fio_read(5, "(20A4)");                                                    /* RHYD 20-21 */
    LB(); LI(INLET); LI(NSTEP); LI(NHR); LI(NMN); LR(DELT); LI(NRGAG); LR(PCTZER);
    fio_read(5, "(2I5,I3,I2,F5.1,I5,F5.0)");                                  /* RHYD 22-24 */
    if (PCTZER == 0.f) PCTZER = 25.f;                                         /* RHYD 25 */
    TZERO = 3600.f * FLOAT(NHR) + 60.f * FLOAT(NMN);                          /* RHYD 26 */
    LB(); for (I = 1; I <= 40; I++) LA(TITLE(I)); LI(INLET); LI(NSTEP);
    fio_write(6, "(1H ,20A4/,1H ,20A4//, '0INLET NUMBER',I5/'0NUMBER OF  TIME  STEPS',I5)"); /* RHYD 27-29 */
    LB(); LR(DELT);
    fio_write(6, "('0INTEGRATION TIME INTERVAL (MINUTES),',F8.2)");           /* RHYD 30, 1041 */
    LB(); LR(PCTZER);
    fio_write(6, "(1H0,F4.1,' PERCENT OF IMPERVIOUS AREA HAS ZERO DETENTION DEPTH')"); /* RHYD 31-33 */

    /* **** RAINFALL INTENSITY HISTOGRAM                                       RHYD 35 */
    LB(); LI(NHISTO); LR(THISTO);
    fio_read(5, "(I5,F5.0)");                                                 /* RHYD 37-38 */
    LB(); LI(NHISTO); LR(THISTO);
    fio_write(6, "( '0FOR',I6,' RAINFALL STEPS, THE TIME INTERVAL IS',F7.2,' MINUTES')"); /* RHYD 39-41 */
    TRAIN = FLOAT(NHISTO) * THISTO + TZERO / 60.f;                            /* RHYD 42 */
    for (N = 1; N <= NRGAG; N++) {                                            /* RHYD 43 */
        LB(); for (I = 1; I <= NHISTO; I++) LR(RAIN(I,N));
        fio_read(5, "(10F5.0)");                                              /* RHYD 44-45 */
        /* ******** PRINT RAINFALL HISTORY                                     RHYD 47 */
        LB(); LI(N); for (I = 1; I <= NHISTO; I++) LR(RAIN(I,N));
        fio_write(6, "( '0FOR RAINGAGE NUMBER',I4,'    RAINFALL HISTORY IS'//(10F10.2))"); /* RHYD 48-50 */
        for (I = 1; I <= NHISTO; I++) RAIN(I,N) = RAIN(I,N) / 43200.f;       /* RHYD 52-53 */
    }                                                                         /* RHYD 54 */
    TRAIN = TRAIN * 60.f;                                                     /* RHYD 55 */
    HISTOG = THISTO * 60.f;                                                   /* RHYD 56 */
    DELT = DELT * 60.f;                                                       /* RHYD 57 */
    DELT2 = DELT / 2.f;                                                       /* RHYD 58 */

    /* **** WATERSHED DATA                                                     RHYD 60 */
    NOW = 0; NSTOP = 0; TAREA = 0.f;                                          /* RHYD 62-64 */
    LB();
    fio_write(6, "('1SUBAREA   GUTTER    WIDTH    AREA   PERCENT    SLOPE    RE"
                 "SISTANCE FACTOR  SURFACE STORAGE(IN)    INFILTRATION RATE(IN/HR)  "
                 "GAGE'/' NUMBER  OR MANHOLE  (FT)     (AC)   IMPERV.   (FT/FT)      IMPERV."
                 "   PERV.     IMPERV.    PERV.   MAXIMUM MINIMUM DECAY RATE   NO')"); /* RHYD 65-70 */
    for (I = 1; I <= NW; I++) {                                               /* RHYD 71 */
        LB(); LI(JK); LI(N); LI(NGOTO); LR(W1); LR(W2); LR(W3); LR(W4); LR(W5); LR(W6); LR(W7); LR(W8);
        LR(W9); LR(W10); LR(W11);
        fio_read(5, "(3I5,3F5.0,7F5.3,F10.5)");                               /* RHYD 72-74 */
        if (W4 == 0.f) W4 = 0.03f;                                            /* RHYD 75 */
        if (W5 == 0.f) W5 = 0.013f;                                           /* RHYD 76 */
        if (W6 == 0.f) W6 = 0.25f;                                            /* RHYD 77 */
        if (W7 == 0.f) W7 = 0.062f;                                           /* RHYD 78 */
        if (W8 == 0.f) W8 = 0.184f;                                           /* RHYD 79 */
        if (W9 == 0.f) W9 = 3.0f;                                             /* RHYD 80 */
        if (W10 == 0.f) W10 = 0.52f;                                          /* RHYD 81 */
        if (W11 == 0.f) W11 = 0.00115f;                                       /* RHYD 82 */
        if (JK == 0) JK = 1;                                                  /* RHYD 83 */
        if (N == 0) goto L360;                                                /* RHYD 84 */
        NOW = NOW + 1;                                                        /* RHYD 85 */
        NAMEW(NOW) = N;                                                       /* RHYD 86 */
        /* ******** PRINT WATERSHED DATA                                       RHYD 88 */
        LB(); LI(N); LI(NGOTO); LR(W1); LR(W2); LR(W3); LR(W4); LR(W5); LR(W6); LR(W7); LR(W8);
        LR(W9); LR(W10); LR(W11); LI(JK);
        fio_write(6, "(I5,I9,F11.0,F8.0,F9.1,5F10.3,F9.2,F8.2,F12.5,I5)");    /* RHYD 89-91 */
        if (N > NW) goto L320;                                                /* RHYD 92 */
        /* ******** TRANSFER DATA AND CONVERT UNITS                            RHYD 94 */
        NHYET(N) = JK;                                                        /* RHYD 95 */
        WWIDTH(N) = W1;                                                       /* RHYD 96 */
        WAREA(N) = W2 * 43560.f;                                              /* RHYD 97 */
        PCIMP(N) = W3;                                                        /* RHYD 98 */
        WSLOPE(N) = W4;                                                       /* RHYD 99 */
        WSTORE(N,1) = W7 / 12.f;                                              /* RHYD100 */
        WSTORE(N,2) = W8 / 12.f;                                              /* RHYD101 */
        WLMAX(N) = W9 / 43200.f;                                              /* RHYD102 */
        WLMIN(N) = W10 / 43200.f;                                             /* RHYD103 */
        DECAY(N) = W11;                                                       /* RHYD104 */
        WCON(N,1) = -(1.486f / W5) * SQRT(W4) * W1 * 100.f / (WAREA(N) * PCIMP(N));           /* RHYD105 */
        WCON(N,2) = -(1.486f / W6) * SQRT(W4) * W1 * 100.f / (WAREA(N) * (100.f - PCIMP(N))); /* RHYD106 */
        WSTORE(N,3) = 0.f;                                                    /* RHYD107 */
        WCON(N,3) = WCON(N,1);                                                /* RHYD108 */
        TAREA = TAREA + W2;                                                   /* RHYD109 */
        /* ******** SET UP CONNECTIVITY TABLES                                 RHYD111 */
        if (NGOTO == 0) goto L260;                                            /* RHYD112 */
        /* ******** GUTTER CONNECTION                                          RHYD113 */
        for (J = 1; J <= NIN; J++) {                                          /* RHYD114 */
            if (NWTOG(NGOTO,J) > 0) continue;                                 /* RHYD115 */
            NWTOG(NGOTO,J) = N;                                               /* RHYD116 */
            goto L340;                                                        /* RHYD117 */
        }                                                                     /* RHYD118 */
        /* ******** DIRECT INLET CONNECTION                                    RHYD119 */
L260:   for (J = 1; J <= NIN; J++) {                                          /* RHYD120 */
            if (NWTOI(J) > 0) continue;                                       /* RHYD121 */
            NWTOI(J) = N;                                                     /* RHYD122 */
            goto L340;                                                        /* RHYD123 */
        }                                                                     /* RHYD124 */
        /* ******** ERROR IN DATA                                              RHYD126 */
L320:   NSTOP = 1;                                                            /* RHYD127 */
        LB(); LI(JK); LI(N); LI(NW);
        fio_write(6, "('  FOR INLET ',I4,5X,'THE ASSIGNED WATERSHED NO',I10,5X,' IS LARGER THAN THE ALLOWED NO',I10)"); /* RHYD128-130 */
L340:   ;                                                                     /* RHYD131 */
    }
L360:
    LB(); LI(NOW); LR(TAREA);
    fio_write(6, "('0TOTAL NUMBER OF SUBCATCHMENTS,',I4/ '0TOTAL TRIBUTARY AREA (ACRES),',F8.2)"); /* RHYD132-134 */

    /* ******** GUTTER AND PIPE DATA                                           RHYD136 */
    NOG = 0;                                                                  /* RHYD138 */
    LB();
    fio_write(6, "('1GUTTER         GUTTER         WIDTH      LENGTH     SLOPE   SI"
                 "DE SLOPES    MANNING     OVERFLOW'/"
                 "' NUMBER     CONNECTION      (FT)       (FT)      (FT/FT)   "
                 "L       R          N          (IN)'/)");                     /* RHYD139-143 */
    for (I = 1; I <= NG; I++) {                                               /* RHYD144 */
        LB(); LI(JK); LI(N); LI(NGOTO); LI(NP); LR(G1); LR(G2); LR(G3); LR(G4); LR(G5); LR(G6); LR(G7);
        fio_read(5, "(4I5,7F8.0)");                                           /* RHYD145-146 */
        if (N == 0) goto L500;                                                /* RHYD147 */
        NOG = NOG + 1;                                                        /* RHYD148 */
        /* ******** PRINT GUTTER/PIPE DATA                                     RHYD150 */
        LB(); LI(N); LI(NGOTO); LR(G1); LR(G2); LR(G3); LR(G4); LR(G5); LR(G6); LR(G7);
        fio_write(6, "(I5,I12,F14.1,F10.0,F10.3,F9.1,F6.1,F11.3,F12.2)");    /* RHYD151-152 */
        if (NP == 2) { LB(); fio_write(6, "('+    *')"); }                    /* RHYD153-154 */
        if (N > NG) goto L440;                                                /* RHYD155 */
        /* ******** TRANSFER DATA AND CONVERT UNITS                            RHYD157 */
        NPG(N) = NP;                                                          /* RHYD158 */
        GWIDTH(N) = G1;                                                       /* RHYD159 */
        GLEN(N) = G2;                                                         /* RHYD160 */
        GSLOPE(N) = G3;                                                       /* RHYD161 */
        GS1(N) = G4;                                                          /* RHYD162 */
        GS2(N) = G5;                                                          /* RHYD163 */
        GN(N) = G6;                                                           /* RHYD164 */
        DFULL(N) = G7;                                                        /* RHYD165 */
        if (NP == 2) DFULL(N) = 2.62f;                                        /* RHYD166 */
        if (DFULL(N) <= 0.f) DFULL(N) = 10.f;                                 /* RHYD167 */
        GCON(N) = (1.486f / GN(N)) * SQRT(GSLOPE(N));                         /* RHYD168 */
        /* ******** SET UP CONNECTIVITY TABLES                                 RHYD170 */
        if (NGOTO == 0) goto L400;                                            /* RHYD171 */
        /* ******** GUTTER CONNECTION                                          RHYD173 */
        for (J = 1; J <= NIN; J++) {                                          /* RHYD174 */
            if (NGTOG(NGOTO,J) > 0) continue;                                 /* RHYD175 */
            NGTOG(NGOTO,J) = N;                                               /* RHYD176 */
            goto L480;                                                        /* RHYD177 */
        }                                                                     /* RHYD178 */
        /* ******** INLET CONNECTION                                           RHYD180 */
L400:   for (J = 1; J <= NIN; J++) {                                          /* RHYD181 */
            if (NGTOI(J) > 0) continue;                                       /* RHYD182 */
            NGTOI(J) = N;                                                     /* RHYD183 */
            goto L480;                                                        /* RHYD184 */
        }                                                                     /* RHYD185 */
        /* ******** ERROR IN DATA                                              RHYD187 */
L440:   NSTOP = 1;                                                            /* RHYD188 */
        LB(); LI(JK); LI(N); LI(NG);
        fio_write(6, "('  FOR INLET',I5,5X,'THE ASSIGNED GUTTER NO',I10,5X,'IS LARGER THAN ALLOWED NO',I10)"); /* RHYD189-191 */
L480:   ;                                                                     /* RHYD192 */
    }
L500:
    LB(); LI(NOG);
    fio_write(6, "('0TOTAL NUMBER OF GUTTERS/PIPES,',I4)");                   /* RHYD193, 1150 */
    /*                                   CREATE DUMMY GUTTERS AS NEEDED        RHYD195 */
    for (N = 1; N <= NG; N++) {                                               /* RHYD197 */
        if (NWTOG(N,1) == 0 && NGTOG(N,1) == 0) continue;                     /* RHYD198 */
        if (NPG(N) != 0) continue;                                            /* RHYD199 */
        NPG(N) = 3;                                                           /* RHYD200 */
        NOG = NOG + 1;                                                        /* RHYD201 */
        for (J = 1; J <= NING; J++) {                                         /* RHYD202 */
            if (NGTOI(J) > 0) continue;                                       /* RHYD203 */
            NGTOI(J) = N;                                                     /* RHYD204 */
            break;                                                            /* RHYD205 (GO TO 540) */
        }                                                                     /* RHYD206 */
    }                                                                         /* RHYD207 */
    LB();
    fio_write(6, "('0ASTERISK (*) DENOTES CIRCULAR PIPE, DIAMETER=.WIDTH.')"); /* RHYD209-210 */

    /* **** PRINT CONNECTIVITY SUMMARY                                         RHYD213 */
    LB();
    fio_write(6, "('1ARRANGEMENT OF SUBCATCHMENTS AND GUTTERS/PIPES'//"
                 "'         GUTTER', 5X,'TRIBUTARY GUTTER/PIPE',40X,'TRIBUTARY SUBAREA')"); /* RHYD215-218 */
    for (J = 1; J <= NG; J++) {                                               /* RHYD219 */
        if (GLEN(J) <= 0.f) continue;                                         /* RHYD220 */
        for (N = 1; N <= NIN; N++) {                                          /* RHYD221 */
            if (NGTOG(J,N) == 0) break;                                       /* RHYD222: IF(NGTOG(J,N)) 605,606,605 */
        }                                                                     /* RHYD223 */
        N = N - 1;                                                            /* RHYD224 (606) */
        if (N <= 0) {                                                         /* RHYD225: IF(N) 607,607,608 */
            LB(); LI(J);
            fio_write(6, "(/I10,5X,10I5/(10I5))");                            /* RHYD226 (607) */
        } else {
            LB(); LI(J); for (I = 1; I <= N; I++) LI(NGTOG(J,I));
            fio_write(6, "(/I10,5X,10I5/(10I5))");                            /* RHYD228-229 (608) */
        }
        for (N = 1; N <= NIN; N++) {                                          /* RHYD230 (609) */
            if (NWTOG(J,N) == 0) break;                                       /* RHYD231 */
        }                                                                     /* RHYD232 */
        N = N - 1;                                                            /* RHYD233 (615) */
        if (N <= 0) continue;                                                 /* RHYD234 */
        LB(); for (I = 1; I <= N; I++) LI(NWTOG(J,I));
        fio_write(6, "(1H+,74X,10I5)");                                       /* RHYD235-236 (616) */
    }                                                                         /* RHYD237 */
    LB();
    fio_write(6, "('0     INLET',6X,'TRIBUTARY GUTTER-PIPE-MANHOLE',32X,'TRIBUTARY SUBAREA')"); /* RHYD238-240 */
    for (N = 1; N <= NING; N++) {                                             /* RHYD241 */
        if (NGTOI(N) == 0) break;                                             /* RHYD242 */
    }                                                                         /* RHYD243 */
    N = N - 1;                                                                /* RHYD244 (630) */
    if (N > 0) {                                                              /* RHYD245: IF(N) 634,634,633 */
        LB(); LI(INLET); for (I = 1; I <= N; I++) LI(NGTOI(I));
        fio_write(6, "(/I10,5X,10I5/(10I5))");                                /* RHYD246 (633) */
    } else {
        LB(); LI(INLET);
        fio_write(6, "(/I10,5X,10I5/(10I5))");                                /* RHYD248 (634) */
    }
    for (N = 1; N <= NIN; N++) {                                              /* RHYD249 (635) */
        if (NWTOI(N) == 0) break;                                             /* RHYD250 */
    }                                                                         /* RHYD251 */
    N = N - 1;                                                                /* RHYD252 (638) */
    if (N > 0) {                                                              /* RHYD253 */
        LB(); for (I = 1; I <= N; I++) LI(NWTOI(I));
        fio_write(6, "(1H+,74X,10I5)");                                       /* RHYD254 (639) */
    }
    /*                                   READ INFORMATION TO CONTROL           RHYD257 */
    /*                                   INLETS SAVED AND PRINTED              RHYD258 */
    NTQUAL = NSCRAT(1);                                                       /* RHYD260 */
    fio_rewind(NTQUAL);                                                       /* RHYD261 */
    LB(); LI(NSAVE);
    fio_read(5, "(16I5)");                                                    /* RHYD262 */
    if (NSAVE < 1) goto L660;                                                 /* RHYD263 */
    LB(); for (N = 1; N <= NSAVE; N++) LI(ISAVE(N));
    fio_read(5, "(16I5)");                                                    /* RHYD264-265 */
    LB(); LI(NSAVE); for (N = 1; N <= NSAVE; N++) LI(ISAVE(N));
    fio_write(6, "(  '0HYDROGRAPHS WILL BE  STORED FOR THE FOLLOWING',I5,' POINTS'/(10I10))"); /* RHYD266-268 */
    NOUT = JOUT(IOUTCT);                                                      /* RHYD269 */
    fio_rewind(NOUT);                                                         /* RHYD270 */
    LB(); for (I = 1; I <= 40; I++) LA(TITLE(I));
    fio_uwrite(NOUT);                                                         /* RHYD271 */
    NQUAL = 0;                                                                /* RHYD272 */
    LB(); LI(NSTEP); LI(NSAVE); LI(NQUAL); LR(DELT); LR(TZERO); LR(TAREA);
    fio_uwrite(NOUT);                                                         /* RHYD273X */
    LB(); for (N = 1; N <= NSAVE; N++) LI(ISAVE(N));
    fio_uwrite(NOUT);                                                         /* RHYD274 */
    LB(); LI(NSAVE); for (N = 1; N <= NSAVE; N++) LI(ISAVE(N));
    fio_uwrite(NTQUAL);                                                       /* RHYD275 */
L660:                                                                         /* RHYD276 */
    LB(); LI(NPRNT); LI(INTERV);
    fio_read(5, "(16I5)");                                                    /* RHYD277 */
    if (NPRNT < 1) goto L680;                                                 /* RHYD278 */
    LB(); for (N = 1; N <= NPRNT; N++) LI(IPRNT(N));
    fio_read(5, "(16I5)");                                                    /* RHYD279 */
    LB(); LI(NPRNT); for (N = 1; N <= NPRNT; N++) LI(IPRNT(N));
    fio_write(6, "(  '1HYDROGRAPHS ARE LISTED FOR THE FOLLOWING',I5,' POINTS'//'      TIME ',10I10/(10X,10I10))"); /* RHYD280-282 */
    LB(); fio_write(6, "(1H )");                                              /* RHYD283-284 */
L680:                                                                         /* RHYD285 */
    /* ******** EXIT IF ERROR HAS BEEN DETECTED                                RHYD287 */
    if (NSTOP == 1) { fio_stop_at(288); return; }                             /* RHYD288 */
#undef INLET
}

/* ======================================================================= WSHE */
static void WSHED(void)
{
    int IND, N, J, NGAG, K, I;
    float DELR, WAR, EXPON, D0, F, DF, DEL, DCORR, WFLO;

    /* ****** SELECT AVERAGE RAINFALL DURING TIME INTERVAL                     WSHE 22 */
    IND = (int)(1.f + (TIME2 - TZERO) / HISTOG);                              /* WSHE 24 */
    /* ****** BEGIN MAJOR LOOP FOR WSHED                                       WSHE 26 */
    for (N = 1; N <= NOW; N++) {                                              /* WSHE 28 */
        J = NAMEW(N);                                                         /* WSHE 29 */
        RI = 0.f;                                                             /* WSHE 30 */
        NGAG = NHYET(J);                                                      /* WSHE 31 */
        if (TIME2 <= TRAIN) RI = RAIN(IND,NGAG);                              /* WSHE 32 */
        DELR = 0.f;                                                           /* WSHE 33 */
        WFLOW(J) = 0.f;                                                       /* WSHE 34 */
        if (WAREA(J) == 0.f) continue;                                        /* WSHE 35 */
        for (K = 1; K <= 3; K++) {                                            /* WSHE 36 */
            if (K - 2 < 0) goto L201; else if (K - 2 == 0) goto L205; else goto L210; /* WSHE 37 */
L201:       WAR = WAREA(J) * PCIMP(J) / 10000.f * (100.f - PCTZER);          /* WSHE 38 */
            RLOSS = 0.f;                                                      /* WSHE 39 */
            goto L220;                                                        /* WSHE 40 */
L205:       WAR = WAREA(J) * (100.f - PCIMP(J)) / 100.f;                      /* WSHE 41 */
            RLOSS = WLMIN(J);                                                 /* WSHE 42 */
            goto L215;                                                        /* WSHE 43 */
L210:       WAR = WAREA(J) * PCIMP(J) / 10000.f * PCTZER;                     /* WSHE 44 */
            RLOSS = 0.f;                                                      /* WSHE 45 */
            goto L220;                                                        /* WSHE 46 */
            /* ******** COMPUTE AVERAGE INFILTRATION DURING TIME INTERVAL      WSHE 48 */
L215:       EXPON = DECAY(J) * TIME2;                                         /* WSHE 50 */
            if (EXPON < 60.f) RLOSS = RLOSS + (WLMAX(J) - WLMIN(J)) / EXP(EXPON); /* WSHE 51 */
            if ((RI - RLOSS) * DELT + WDEPTH(J,K) > 0.f) goto L220;           /* WSHE 52 */
            /* ******** INFILTRATION LOSS EXCEEDS AVAILABLE WATER              WSHE 54 */
            RLOSS = RI + WDEPTH(J,K) / DELT;                                  /* WSHE 55 */
            WDEPTH(J,K) = 0.f;                                                /* WSHE 56 */
            WFLO = 0.f;                                                       /* WSHE 57 */
            goto L310;                                                        /* WSHE 58 */
            /* ******** COMPUTE CHANGE IN DEPTH (NEWTON-RAPHSON)               WSHE 60 */
L220:       if ((RI - RLOSS) * DELT + WDEPTH(J,K) <= WSTORE(J,K)) goto L285;  /* WSHE 62 */
            for (I = 1; I <= 11; I++) {                                       /* WSHE 63 */
                D0 = WDEPTH(J,K) - WSTORE(J,K) + 0.5f * DELR;                 /* WSHE 64 */
                if (D0 < 0.f) D0 = 0.f;                                       /* WSHE 65 */
                F = DELR - DELT * (WCON(J,K) * POW(D0, 1.6666667f) + (RI - RLOSS)); /* WSHE 66 */
                DF = 1.f - DELT * (0.83333333f * WCON(J,K) * POW(D0, 0.6666667f));  /* WSHE 67 */
                DEL = DELR - F / DF;                                          /* WSHE 68 */
                if (I == 1) goto L240;                                        /* WSHE 69 */
                if ((ABS(DEL - DELR)) < (ABS(0.01f * DELR))) goto L280;       /* WSHE 70 */
L240:           DELR = DEL;                                                   /* WSHE 71 */
            }                                                                 /* WSHE 72 */
            if (DELR < .0001f * WDEPTH(J,K)) goto L280;                       /* WSHE 73 */
            LB(); LR(TIME); LI(J); LR(WDEPTH(J,K)); LR(DELR);
            fio_write(6, "(' CHECK RESULTS.  NO CONVERGENCE IN *WSHED*'F8.0,I6,2E12.5)"); /* WSHE 74-75 */
L280:       DCORR = WDEPTH(J,K) + DEL;                                        /* WSHE 76 */
            DELR = 0.f;                                                       /* WSHE 77 */
            /* ******** AVERAGE FLOW DURING TIME INTERVAL                      WSHE 79 */
            WFLO = (RI - RLOSS) * WAR - (DCORR - WDEPTH(J,K)) * WAR / DELT;   /* WSHE 81 */
            if (WFLO > 0.f) goto L290;                                        /* WSHE 82 */
L285:       WFLO = 0.f;                                                       /* WSHE 83 */
            DCORR = WDEPTH(J,K) + (RI - RLOSS) * DELT;                        /* WSHE 84 */
            /* ******** TRANSFER DEPTH FOR NEXT TIME INTERVAL                  WSHE 86 */
L290:       WDEPTH(J,K) = DCORR;                                              /* WSHE 88 */
            /* ******** SUM FOR CONTINUITY CHECK                               WSHE 89 */
L310:       SUMR = SUMR + RI * DELT * WAR;                                    /* WSHE 90 */
            SUMI = SUMI + RLOSS * DELT * WAR;                                 /* WSHE 91 */
            WFLOW(J) = WFLOW(J) + WFLO;                                       /* WSHE 92 */
        }                                                                     /* WSHE 93 */
    }                                                                         /* WSHE 94 */
}

/* ======================================================================= GUTT */
static void GUTTER(void)
{
    int NOUT, NTQUAL, N, J, JK, NX, IFLG, I, NTIMEH;
    float D0, D1, DELV, DDELV, AX0, AX1, DAX1, WP0, WP1, DWP1, RAD0, RAD1;
    float FLOW0, FLOW1, FLOW, DFLOW1, F, DF, DEL, TIMEM;

    NOUT = JOUT(IOUTCT);                                                      /* GUTT 22 */
    NTQUAL = NSCRAT(1);                                                       /* GUTT 23 */
    for (N = 1; N <= NOG; N++) {                                              /* GUTT 25 */
        J = NGUT(N);                                                          /* GUTT 26 */
        /* ******** INPUTS FROM ADJACENT WATERSHED AREAS                       GUTT 28 */
        SUMQW(J) = 0.f;                                                       /* GUTT 30 */
        for (JK = 1; JK <= NIN; JK++) {                                       /* GUTT 31 */
            if (NWTOG(J,JK) == 0) goto L240;                                  /* GUTT 32 */
            NX = NWTOG(J,JK);                                                 /* GUTT 33 */
            SUMQW(J) = SUMQW(J) + WFLOW(NX);                                  /* GUTT 34 */
        }
        /* ******** INPUTS FROM UPSTREAM GUTTERS                               GUTT 36 */
L240:   QIN(J) = SUMQW(J);                                                    /* GUTT 38 */
        for (JK = 1; JK <= NIN; JK++) {                                       /* GUTT 39 */
            if (NGTOG(J,JK) == 0) goto L280;                                  /* GUTT 40 */
            NX = NGTOG(J,JK);                                                 /* GUTT 41 */
            QIN(J) = QIN(J) + GFLOW(NX);                                      /* GUTT 42 */
        }
L280:   D0 = GDEPTH(J);                                                       /* GUTT 44 */
        if (QIN(J) != 0.f) goto L290;                                         /* GUTT 45 */
        if (GDEPTH(J) == 0.f) goto L391;                                      /* GUTT 46 */
L290:   if (NPG(J) == 3) goto L391;                                           /* GUTT 47 */
        IFLG = 0;                                                             /* GUTT 48 */
        DELD(J) = 0.f;                                                        /* GUTT 49 */
        for (I = 1; I <= 30; I++) {                                           /* GUTT 50 */
            /* ******** COMPUTE CHANGE IN DEPTH (NEWTON-RAPHSON)               GUTT 52 */
            /* ******** ESTIMATED FINAL DEPTH                                  GUTT 54 */
            D1 = GDEPTH(J) + DELD(J);                                         /* GUTT 55 */
            if (NPG(J) == 2) goto L295;                                       /* GUTT 56 */
            /* **** TRAPEZOIDAL GUTTER                                         GUTT 60 */
            if (D1 < 0.f) D1 = 0.f;                                           /* GUTT 62 */
            /* ******** VOLUME CHANGE (TRAPEZOIDAL SECTION)                    GUTT 64 */
            DELV = GLEN(J) * DELD(J) * ((GS1(J) + GS2(J)) * (D0 + 0.5f * DELD(J)) + GWIDTH(J)); /* GUTT 65 */
            DDELV = GLEN(J) * ((GS1(J) + GS2(J)) * D1 + GWIDTH(J));           /* GUTT 66 */
            /* ******** CROSS-SECTIONAL AREA (TRAPEZOIDAL CROSS-SECTION)       GUTT 68 */
            AX0 = 0.5f * (GS1(J) + GS2(J)) * D0 * D0 + GWIDTH(J) * D0;        /* GUTT 69 */
            AX1 = 0.5f * (GS1(J) + GS2(J)) * D1 * D1 + GWIDTH(J) * D1;        /* GUTT 70 */
            DAX1 = (GS1(J) + GS2(J)) * D1 + GWIDTH(J);                        /* GUTT 71 */
            /* ******** WETTED PERIMETER (TRAPEZOIDAL CROSS-SECTION)           GUTT 73 */
            WP0 = SQRT(GS1(J) * GS1(J) + 1.f) * D0 + SQRT(GS2(J) * GS2(J) + 1.f) * D0 + GWIDTH(J); /* GUTT 74 */
            WP1 = SQRT(GS1(J) * GS1(J) + 1.f) * D1 + SQRT(GS2(J) * GS2(J) + 1.f) * D1 + GWIDTH(J); /* GUTT 75 */
            DWP1 = SQRT(GS1(J) * GS1(J) + 1.f) + SQRT(GS2(J) * GS2(J) + 1.f); /* GUTT 76 */
            goto L315;                                                        /* GUTT 77 */
            /* **** CIRCULAR PIPE                                              GUTT 81 */
L295:       if (I > 1) goto L307;                                             /* GUTT 83 */
            D1 = 1.5707963f;                                                  /* GUTT 84 */
            DELD(J) = D1 - GDEPTH(J);                                         /* GUTT 85 */
L307:       if (D1 > 0.f) goto L308;                                          /* GUTT 86 */
            D1 = 0.f;                                                         /* GUTT 87 */
            DELD(J) = -GDEPTH(J);                                             /* GUTT 88 */
L308:       if (D1 <= DFULL(J)) goto L310;                                    /* GUTT 89 */
            D1 = DFULL(J);                                                    /* GUTT 90 */
            DELD(J) = D1 - GDEPTH(J);                                         /* GUTT 91 */
            /* ******** VOLUME CHANGE (PIPE)                                   GUTT 93 */
L310:       DELV = GLEN(J) * (GWIDTH(J) * GWIDTH(J) / 4.f) * (DELD(J) - 0.5f * SIN(2.f * D1)
                   + 0.5f * SIN(2.f * D0));                                   /* GUTT 94-95 */
            DDELV = GLEN(J) * (GWIDTH(J) * GWIDTH(J) / 4.f) * (1.f - COS(2.f * D1)); /* GUTT 96 */
            /* ******** CROSS-SECTIONAL AREA (PIPE)                            GUTT 98 */
            AX0 = (GWIDTH(J) * GWIDTH(J) / 4.f) * (D0 - 0.5f * SIN(2.f * D0)); /* GUTT 99 */
            AX1 = (GWIDTH(J) * GWIDTH(J) / 4.f) * (D1 - 0.5f * SIN(2.f * D1)); /* GUTT100 */
            DAX1 = (GWIDTH(J) * GWIDTH(J) / 4.f) * (1.f - COS(2.f * D1));     /* GUTT101 */
            /* ******** WETTED PERIMETER (PIPE)                                GUTT103 */
            WP0 = GWIDTH(J) * D0;                                             /* GUTT104 */
            WP1 = GWIDTH(J) * D1;                                             /* GUTT105 */
            DWP1 = GWIDTH(J);                                                 /* GUTT106 */
            /* ******** HYDRAULIC RADIUS (ALL CROSS-SECTIONS)                  GUTT110 */
L315:       if (AX0 < 0.f) AX0 = 0.f;                                         /* GUTT111 */
            if (AX1 < 0.f) AX1 = 0.f;                                         /* GUTT112 */
            if (WP0 <= 0.f) WP0 = 0.001f;                                     /* GUTT113 */
            if (WP1 <= 0.f) WP1 = 0.001f;                                     /* GUTT114 */
            RAD0 = AX0 / WP0;                                                 /* GUTT115 */
            RAD1 = AX1 / WP1;                                                 /* GUTT116 */
            (void)RAD0;
            /* ******** FLOW                                                   GUTT118 */
            FLOW0 = GCON(J) * (POW(AX0, 1.6666667f)) / (POW(WP0, 0.66666667f)); /* GUTT119 */
            FLOW1 = GCON(J) * (POW(AX1, 1.6666667f)) / (POW(WP1, 0.66666667f)); /* GUTT120 */
            FLOW = 0.5f * (FLOW0 + FLOW1);                                    /* GUTT121 */
            DFLOW1 = 0.5f * GCON(J) * (1.6666667f * (POW(RAD1, 0.66666667f)) * DAX1
                     - 0.66666667f * (POW(RAD1, 1.6666667f)) * DWP1);         /* GUTT122-123 */
            /* ******** NEWTON-RAPHSON CORRECTION (ALL CROSS-SECTIONS)         GUTT125 */
            F = DELV + DELT * (FLOW - QIN(J)) - QSUR(J);                      /* GUTT126 */
            DF = DDELV + DELT * DFLOW1;                                       /* GUTT127 */
            if (DF > 0.f) goto L320;                                          /* GUTT129 */
            /* ******** ZERO SLOPE                                             GUTT130 */
            DEL = 0.01f;                                                      /* GUTT131 */
            goto L340;                                                        /* GUTT132 */
            /* ******** NON-ZERO SLOPE                                         GUTT133 */
L320:       DEL = DELD(J) - F / DF;                                           /* GUTT134 */
            /* ******** CONVERGENCE CHECK (INDIVIDUAL GUTTER)                  GUTT135 */
L340:       if (I == 1) goto L360;                                            /* GUTT136 */
            if (GDEPTH(J) + DEL < DFULL(J)) goto L355;                        /* GUTT137 */
            if (IFLG == 1) goto L390;                                         /* GUTT138 */
            DEL = DFULL(J) - GDEPTH(J);                                       /* GUTT139 */
            IFLG = 1;                                                         /* GUTT140 */
            goto L360;                                                        /* GUTT141 */
L355:       IFLG = 0;                                                         /* GUTT142 */
            if (ABS(F) < 0.1f) goto L380;                                     /* GUTT143 */
L360:       DELD(J) = DEL;                                                    /* GUTT144 */
        }
        LB(); LR(TIME); LI(J); LR(GDEPTH(J)); LR(DELD(J));
        fio_write(6, "(' CHECK RESULTS.  NOT CONVERGED IN *GUTTER*',F8.0,I6,2E12.5)"); /* GUTT145-147 */
        /* ******** NEW DEPTH AT END OF TIME INTERVAL                          GUTT149 */
L380:   DELD(J) = DEL;                                                        /* GUTT151 */
        GDEPTH(J) = GDEPTH(J) + DELD(J);                                      /* GUTT152 */
        QSUR(J) = 0.f;                                                        /* GUTT153 */
        /* ******** AVERAGE FLOW DURING TIME INTERVAL                          GUTT155 */
        GFLOW(J) = FLOW;                                                      /* GUTT157 */
        goto L400;                                                            /* GUTT158 */
        /* ******* SURCHARGE                                                   GUTT160 */
L390:   GDEPTH(J) = DFULL(J);                                                 /* GUTT162 */
        GFLOW(J) = FLOW1;                                                     /* GUTT163 */
        QSUR(J) = QSUR(J) + (QIN(J) - FLOW) * DELT;                           /* GUTT164 */
        goto L400;                                                            /* GUTT165 */
L391:   GFLOW(J) = QIN(J);                                                    /* GUTT166 */
L400:   ;                                                                     /* GUTT167 */
    }
    /*                                   PRINT SELECTED OUTPUT                 GUTT169 */
    if (NPRNT < 1) goto L510;                                                 /* GUTT171 */
    INTCNT = INTCNT + 1;                                                      /* GUTT172 */
    if (INTCNT < INTERV) goto L510;                                           /* GUTT173 */
    INTCNT = 0;                                                               /* GUTT174 */
    for (N = 1; N <= NPRNT; N++) {                                            /* GUTT175 */
        J = IPRNT(N);                                                         /* GUTT176 */
        OUTFLW(N) = QIN(J);                                                   /* GUTT177 */
    }
    NTIMEH = (int)(TIME / 3600.f);                                            /* GUTT178 */
    TIMEM = TIME / 60.f - FLOAT(NTIMEH) * 60.f;                               /* GUTT179 */
    LB(); LI(NTIMEH); LR(TIMEM); for (N = 1; N <= NPRNT; N++) LR(OUTFLW(N));
    fio_write(6, "(I4,F6.2,10F10.2,/(10X,10F10.2))");                         /* GUTT180-181 */
    for (N = 1; N <= NOG; N++) {                                              /* GUTT182 */
        J = NGUT(N);                                                          /* GUTT183 */
        if (QSUR(J) > 0) {                                                    /* GUTT184 */
            LB(); LI(J); LR(QSUR(J)); LR(GFLOW(J));
            fio_write(6, "(' GUTTER',I4,' SURCHARGED, SURCHARGE=',F10.0,' CUFT,FLOW=',F10.1,' CFS')"); /* GUTT185-186 */
        }
    }                                                                         /* GUTT187 */
    /*                                   WRITE INLETS TO BE SAVED              GUTT189 */
L510: if (NSAVE < 1) goto L610;                                               /* GUTT191 */
    for (N = 1; N <= NSAVE; N++) {                                            /* GUTT192 */
        J = ISAVE(N);                                                         /* GUTT193 */
        OUTFLW(N) = QIN(J);                                                   /* GUTT194 */
    }
    LB(); LR(TIME); for (N = 1; N <= NSAVE; N++) LR(OUTFLW(N));
    fio_uwrite(NOUT);                                                         /* GUTT195 */
    LB(); for (N = 1; N <= NSAVE; N++) LR(OUTFLW(N));
    fio_uwrite(NTQUAL);                                                       /* GUTT196 */
L610: ;                                                                       /* GUTT197 */
}

/* ======================================================================= HCUR */
/* A4 Hollerith words, big-endian character order as on the 360 (byte 0 = first char) */
#define A4(a,b,c,d) ((int)(((unsigned)(unsigned char)(a)) | ((unsigned)(unsigned char)(b)<<8) | ((unsigned)(unsigned char)(c)<<16) | ((unsigned)(unsigned char)(d)<<24)))
#define BL A4(' ',' ',' ',' ')

static void HCURVE(int NTYPE, int INLET)
{
    static const int TITL[7*2] = { A4('R','A','I','N'),A4('F','A','L','L'),A4(' ','H','Y','E'),A4('T','O','G','R'),A4('A','P','H',' '),BL,BL,
                                   A4('I','N','L','E'),A4('T',' ','H','Y'),A4('D','R','O','G'),A4('R','A','P','H'),BL,BL,BL };      /* HCUR 22-23 */
    static const int TITEL[18] = { BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,BL,A4('B','A','S','I'),A4('N',' ','N','O') }; /* HCUR 24 */
    static const int ORIZ[20]  = { BL,BL,BL,BL,BL,BL,BL,BL,A4('T','I','M','E'),A4(' ','I','N',' '),A4('H','O','U','R'),A4('S',' ',' ',' '),
                                   BL,BL,BL,BL,BL,BL,BL,BL };                                                                  /* HCUR 25 */
    static const int VER[7*2]  = { A4('R','A','I','N'),A4('F','A','L','L'),A4(' ',' ',' ','I'),A4('N',' ',' ',' '),A4('I','N',' ','/'),A4(' ','H','R',' '),BL,
                                   A4(' ','R','U','N'),A4('O','F','F',' '),A4(' ',' ',' ','I'),A4('N',' ',' ',' '),A4(' ','C','F',' '),A4('S',' ',' ',' '),BL }; /* HCUR 26-27 */
    int I, J, K, L, N, M, JT, NGAGP;
    float TMAX;
#define TITLv(i,j) TITL[((i)-1)+((j)-1)*7]
#define VERv(i,j)  VER[((i)-1)+((j)-1)*7]

    for (I = 1; I <= 18; I++) LTITLE(I) = TITEL[I-1];                         /* HCUR 28-29 */
    for (I = 1; I <= 20; I++) HORIZ(I) = ORIZ[I-1];                           /* HCUR 30-31 */
    /*      RAINFALL HYETOGRAPH OR INLET HYDROGRAPH                            HCUR 32 */
    IT = 1;                                                                   /* HCUR 32A */
    for (I = 1; I <= 7; I++) {                                                /* HCUR 33X */
        J = I + 2;                                                            /* HCUR 34 */
        VERT(I,IT) = VERv(I,NTYPE);                                           /* HCUR 35X */
        LTITLE(J) = TITLv(I,NTYPE);                                           /* HCUR 36 */
    }                                                                         /* HCUR 37 */
    if (NTYPE > 1) goto L380;                                                 /* HCUR 38 */
    NGAGP = 5;                                                                /* HCUR 39 */
    TMAX = FLOAT(NSTEP) * DELT + TZERO;                                       /* HCUR 40 */
    I = 0;                                                                    /* HCUR 41 */
    for (J = 1; J <= NRGAG; J += NGAGP) {                                     /* HCUR 42 */
        for (K = 1; K <= NGAGP; K++) {                                        /* HCUR 43 */
            I = I + 1;                                                        /* HCUR 44 */
            if (I > NRGAG) goto L320;                                         /* HCUR 45 */
            TIME = TZERO;                                                     /* HCUR 46 */
            N = 0;                                                            /* HCUR 47 */
            for (L = 1; L <= NHISTO; L++) {                                   /* HCUR 48 */
                N = N + 1;                                                    /* HCUR 49 */
                X(N,K) = TIME / 3600.f;                                       /* HCUR 50 */
                Y(N,K) = RAIN(L,I) * 43200.f;                                 /* HCUR 51 */
                TIME = TIME + HISTOG;                                         /* HCUR 52 */
                if (TIME > TMAX) goto L300;                                   /* HCUR 53 */
                if (NHISTO > 50) continue;                                    /* HCUR 54 */
                N = N + 1;                                                    /* HCUR 55 */
                X(N,K) = TIME / 3600.f;                                       /* HCUR 56 */
                Y(N,K) = RAIN(L,I) * 43200.f;                                 /* HCUR 57 */
            }                                                                 /* HCUR 58 */
            N = N + 1;                                                        /* HCUR 59 */
            X(N,K) = TMAX / 3600.f;                                           /* HCUR 60 */
            Y(N,K) = 0.f;                                                     /* HCUR 61 */
L300:       NPT(K) = N;                                                       /* HCUR 62 */
        }
        K = NGAGP + 1;                                                        /* HCUR 63 */
L320:   K = K - 1;                                                            /* HCUR 64 */
        CURVE(&X(1,1), &Y(1,1), &NPT(1), K, INLET);                           /* HCUR 65 */
        JT = J + K - 1;                                                       /* HCUR 66 */
        LB(); for (K = J; K <= JT; K++) LIV(K);
        fio_write(6, "(/30X,'RAINGAGE LEGEND',I8,4H = *,I8,4H = +,I8,4H = ',I8,4H = X,I8,4H = .)"); /* HCUR 67-69 */
    }                                                                         /* HCUR 70 */
    return;                                                                   /* HCUR 71 */
L380:
    X(1,1) = HTIME(1);                                                        /* HCUR 72 */
    Y(1,1) = HGRAPH(1);                                                       /* HCUR 73 */
    /*     CHOOSE THE SCALE DOWN FACTOR                                        HCUR 74 */
    M = (NSTEP + 99) / 100;                                                   /* HCUR 75 */
    I = 1;                                                                    /* HCUR 76 */
    for (J = M; J <= NSTEP; J += M) {                                         /* HCUR 77 */
        I = I + 1;                                                            /* HCUR 78 */
        X(I,1) = HTIME(I);                                                    /* HCUR 79 */
        Y(I,1) = HGRAPH(I);                                                   /* HCUR 80 */
    }                                                                         /* HCUR 81 */
    NPT(1) = I;                                                               /* HCUR 82 */
    CURVE(&X(1,1), &Y(1,1), &NPT(1), 1, INLET);                               /* HCUR 83 */
#undef TITLv
#undef VERv
}

/* ======================================================================= host API */
/* The Executive Block (MAIN) assigned the tape units; the host sets the same
 * COMMON /TAPES/ values before calling swmm1_run. */
int swmm1_run(const char *cards, int ncards_bytes)
{
    fio_reset();
    fio_set_cards(cards, ncards_bytes);
    for (int i = 0; i < CM_WORDS; i++) CM[i].i = 0;
    INCNT = 0; IOUTCT = 0;
    for (int i = 1; i <= 10; i++) { JIN(i) = 0; JOUT(i) = 0; }
    JOUT(1) = 8;           /* hydrograph interface tape (NOUT) */
    NSCRAT(1) = 10;        /* quality scratch tape (NTQUAL) */
    NSCRAT(2) = 11; NSCRAT(3) = 12; NSCRAT(4) = 13; NSCRAT(5) = 14;
    RUNOFF();
    if (fio_stopped()) return 2;
    if (fio_eof()) return 1;
    return 0;
}
/* accessors for the host (wasm exports) */
const char *swmm1_print_text(void){ return fio_print_text(); }
int swmm1_print_len(void){ return fio_print_len(); }
const char *swmm1_tape_data(int u){ return fio_unit_data(u); }
int swmm1_tape_len(int u){ return fio_unit_len(u); }
W *swmm1_common(void){ return CM; }
int swmm1_common_words(void){ return CM_WORDS; }
int swmm1_cards_read(void){ return fio_cards_read(); }
int swmm1_overflow(void){ return fio_overflow(); }
int swmm1_stop_where(void){ return fio_stop_where(); }
