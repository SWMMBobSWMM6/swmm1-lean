/* sfqual.c -- SWMM Version 1 (1971) Runoff Block, SUBROUTINE SFQUAL:
 * Metcalf & Eddy Engineers' surface quality model (dust and dirt, catch
 * basins, BOD, suspended solids, coliforms).  Statement-for-statement from
 * cards SFQU 1-472 of the Volume IV listing.  SFQUAL declares its own view
 * of blank COMMON (the _Q macros in common.h) over the same word array. */
#include <math.h>
#include "common.h"
#include "fio.h"

extern int INCNT, IOUTCT, JIN_[10], JOUT_[10], NSCRAT_[5];
#define JOUT(i)   JOUT_[(i)-1]
#define NSCRAT(i) NSCRAT_[(i)-1]
#define SQRT(x)  sqrtf(x)
#define EXP(x)   expf(x)
#define FLOAT(x) ((float)(x))
#define POW(x,y) powf((x),(y))

/* short names for the SFQUAL view of blank COMMON */
#define KNUM(i)     KNUM_Q(i)
#define INPUT(i)    INPUT_Q(i)
#define ASUB(i)     ASUB_Q(i)
#define GUTTERA(i)  GUTTER_Q(i)
#define KLAND(i)    KLAND_Q(i)
#define TOTDD(i)    TOTDD_Q(i)
#define REMDD(i)    REMDD_Q(i)
#define PO(i)       PO_Q(i)
#define RUNCFS(i,j) RUNCFS_Q(i,j)
#define AVGFLO(i)   AVGFLO_Q(i)
#define POP(i)      POP_Q(i)
#define POPSS(i)    POPSS_Q(i)
#define CBSUM(i)    CBSUM_Q(i)
#define CBLBS(i,j)  CBLBS_Q(i,j)
#define CBINC(i)    CBINC_Q(i)
#define CBASTM(i)   CBASTM_Q(i)
#define ATOT(i)     ATOT_Q(i)
#define CC(i)       C_Q(i)
#define SFCOLI(i)   SFCOLI_Q(i)
#define IKOUNT(i)   IKOUNT_Q(i)
#define CCOLI(i)    CCOLI_Q(i)
#define TCCOLI(i)   TCCOLI_Q(i)
#define JN(i)       JN_Q(i)
#define RUNTMP(i)   RUNTMP_Q(i)
#define IPOINT(i)   IPOINT_Q(i)
#define BOD(i)      BOD_Q(i)
#define SS(i)       SS_Q(i)
#define TITLEQ(i)   TITLE_Q(i)
#define TPOPSS(i)   TPOPSS_Q(i)
#define TCBINC(i)   TCBINC_Q(i)
#define TCBAST(i)   TCBAST_Q(i)
#define TPOP(i)     TPOP_Q(i)

void SFQUAL(void)
{
    int NQUAL = 3;                                                            /* SFQU 18 */
    int KTNUM, NINLTS, KHOUR, KMIN, NTSTEP, NPRINT, IFPRNT, NOPASS, NCLEAN = 0, K, IK, N, J, I, INPT, NOUT;
    int NOLD, NEW, MKOUNT, KTSTEP, JJ, JK, JKL, IA, KK, KSKIP, LL, KOUNT, KL, IHOUR, IMIN, MM, ISKIP, NUSTEP, NEXDAY;
    float DT, DRYDAY, CLFREQ, CLEAN, REFF = 0.f, CBDEN, CBBOD, CBVOL, POOCB = 0.f, DD = 0.f, TGS, GS, SFBOD = 0.f;
    float A, B, TMINS, TSEC, T, CONVER, CONV2, TZEROQ, TIMES, RUNOFF_, ERT, P = 0.f, D, E, AVAIL, F, BODNS = 0.f;
    float CBNUM, POCB = 0.f, DRAIN, CBCENT, TTPPSS, TTCBNC, TTPOP, TTCBST, TSUMDD, TSMBD, TSUMCB, TBOD;
    float SUMDD, SUMBOD, SUMCB, SKIP1, SKIP2, SKIP3, SKIP4, SKIP5, SKIP6, SKIP7, CONBOD, CONCSS;
    float PCNTSS, PCTBOD, PCNTCB, TPCBOD, TPCTSS, TPCTBD, TPCTCB, TPTBOD, ENDTIM;

    /*  READ NUMBER OF SUBAREAS , TIME INTERVAL IN MINUTES, AND STARTING TIME SFQU 19 */
    LB(); LI(KTNUM); LI(NINLTS); LR(DT); LI(KHOUR); LI(KMIN); LI(NTSTEP); LI(NPRINT);
    fio_read(5, "(2I5,F5.0,4I5)");                                            /* SFQU 21-22 */
    IFPRNT = NSCRAT(3);                                                       /* SFQU 23 */
    fio_rewind(IFPRNT);                                                       /* SFQU 24 */
    LB(); LI(KTNUM); LI(NINLTS); LR(DT); LI(KHOUR); LI(KMIN);
    fio_write(6, "('1NUMBER OF SUBAREAS, KTNUM =', I4, /' NUMBER OF INLETS,  NINLTS =', I4,/"
                 "' TIME INTERVAL (MIN),   DT =', F6.2, /' STORM START TIME (HR:MIN) =', I3, ':', I2)"); /* SFQU 25-29 */
    /*  READ IN DATA FOR ESTIMATING AVAILABLE BOD AND DUST AND DIRT           SFQU 30 */
    LB(); LR(DRYDAY); LR(CLFREQ); LI(NOPASS);
    fio_read(5, "(2F10.0,I5)");                                               /* SFQU 31-32 */
    LB(); LR(DRYDAY); LR(CLFREQ); LI(NOPASS);
    fio_write(6, "('0DRYDAY =', F10.0, ', CLFREQ=', F10.0, ', NOPASS =', I5)"); /* SFQU 33-34 */
    if (DRYDAY - CLFREQ <= 0.f) goto L10;                                     /* SFQU 35 */
    CLEAN = DRYDAY / CLFREQ;                                                  /* SFQU 36 */
    NCLEAN = (int)CLEAN;                                                      /* SFQU 37 */
    if (NOPASS - 2 < 0) goto L13; else if (NOPASS - 2 == 0) goto L14; else goto L15; /* SFQU 38 */
L13: if (CLFREQ > 15.f) REFF = 0.60f;                                         /* SFQU 39 */
    if (CLFREQ <= 15.f) REFF = 0.70f;                                         /* SFQU 40 */
    if (CLFREQ <= 7.f) REFF = 0.75f;                                          /* SFQU 41 */
    goto L10;                                                                 /* SFQU 42 */
L14: if (CLFREQ > 15.f) REFF = 0.88f;                                         /* SFQU 43 */
    if (CLFREQ <= 15.f) REFF = 0.92f;                                         /* SFQU 44 */
    if (CLFREQ <= 7.f) REFF = 0.95f;                                          /* SFQU 45 */
    goto L10;                                                                 /* SFQU 46 */
L15: REFF = 0.98f;                                                            /* SFQU 47 */
L10: ;                                                                        /* SFQU 48 */
    /*  CATCHBASIN CONTRIBUTIONS                                              SFQU 50 */
    LB(); LR(CBDEN); LR(CBBOD); LR(CBVOL);
    fio_read(5, "(3F10.0)");                                                  /* SFQU 53-54 */
    LB(); LR(CBDEN); LR(CBBOD); LR(CBVOL);
    fio_write(6, "('0AVERAGE NO. CB/ACRE,     CBDEN =', F10.0,/' CB CONTENTS BOD (MG/L), CBBOD =', F10.0, /"
                 "' CB STORED VOLUME (GAL), CBVOL =', F10.0 )");              /* SFQU 55-58 */
    if (CBDEN == 0.0f) goto L19;                                              /* SFQU 59 */
    POOCB = CBVOL * CBBOD * 8.34f / 1000000.f;                                /* SFQU 60 */
    if (DRYDAY >= 1) goto L19;                                                /* SFQU 65 */
    POOCB = SQRT(DRYDAY) * POOCB;                                             /* SFQU 66 */
L19: ;                                                                        /* SFQU 67 */
    LB(); fio_write(6, "('0KNUM/INPUT/KLAND     ASUB     GUTTER')");          /* SFQU 70-71 */
    for (K = 1; K <= KTNUM; K++) {                                            /* SFQU 72 */
        LB(); LI(KNUM(K)); LI(INPUT(K)); LI(KLAND(K)); LR(ASUB(K)); LR(GUTTERA(K));
        fio_read(5, "(3I5,2F10.2)");                                          /* SFQU 73 */
        LB(); LI(KNUM(K)); LI(INPUT(K)); LI(KLAND(K)); LR(ASUB(K)); LR(GUTTERA(K));
        fio_write(6, "(3I5,2F10.2)");                                         /* SFQU 74-75 */
        if (KLAND(K) == 1) DD = 0.7f * GUTTERA(K);                            /* SFQU 78 */
        if (KLAND(K) == 2) DD = 2.3f * GUTTERA(K);                            /* SFQU 79 */
        if (KLAND(K) == 3) DD = 3.3f * GUTTERA(K);                            /* SFQU 80 */
        if (KLAND(K) == 4) DD = 4.6f * GUTTERA(K);                            /* SFQU 81 */
        if (KLAND(K) == 5) DD = 1.5f * GUTTERA(K);                            /* SFQU 82 */
        if (DRYDAY - CLFREQ <= 0.f) goto L16; else goto L17;                  /* SFQU 83 */
L16:    TOTDD(K) = DRYDAY * DD;                                               /* SFQU 84 */
        goto L18;                                                             /* SFQU 85 */
L17:    TGS = 1.00f;                                                          /* SFQU 88 */
        for (IK = 1; IK <= NCLEAN; IK++) {                                    /* SFQU 89 */
            GS = POW(1.00f - REFF, (float)IK);                                /* SFQU 90 */
            TGS = TGS + GS;                                                   /* SFQU 91 */
        }                                                                     /* SFQU 92 */
        TOTDD(K) = CLFREQ * DD * TGS;                                         /* SFQU 93 */
L18:    if (KLAND(K) == 1) SFBOD = 5.0f * TOTDD(K) / 1000.f;                  /* SFQU 97 */
        if (KLAND(K) == 2) SFBOD = 3.6f * TOTDD(K) / 1000.f;                  /* SFQU 98 */
        if (KLAND(K) == 3) SFBOD = 7.7f * TOTDD(K) / 1000.f;                  /* SFQU 99 */
        if (KLAND(K) == 4) SFBOD = 3.0f * TOTDD(K) / 1000.f;                  /* SFQU100 */
        if (KLAND(K) == 5) SFBOD = 5.0f * TOTDD(K) / 1000.f;                  /* SFQU101 */
        PO(K) = SFBOD;                                                        /* SFQU104 */
        REMDD(K) = TOTDD(K);                                                  /* SFQU105 */
    }                                                                         /* SFQU107 */
    A = 0.0004f * DT;                                                         /* SFQU108 */
    B = 0.0025f * DT;                                                         /* SFQU109 */
    TMINS = DT;                                                               /* SFQU110 */
    TSEC = TMINS * 60.0f;                                                     /* SFQU112 */
    T = TMINS / 60.0f;                                                        /* SFQU113 */
    CONVER = 1000000.0f / (3600.0f * T * 62.4f);                              /* SFQU114 */
    CONV2 = 60.0f * 283.2f;                                                   /* SFQU115 */
    INPT = NSCRAT(1);                                                         /* SFQU119 */
    fio_rewind(INPT);                                                         /* SFQU120 */
    LB(); LI(NOW); for (N = 1; N <= 160; N++) LI(JN(N));                      /* list length unknown until read: NOW arrives first */
    fio_uread(INPT);                                                          /* SFQU121: READ(INPT) NOW,(JN(N),N=1,NOW) */
    if (NOW != NINLTS) { fio_stop_at(122); return; }                          /* SFQU122 */
    for (N = 1; N <= NINLTS; N++) {                                           /* SFQU123 */
        TPOP(N) = 0.0f; TPOPSS(N) = 0.0f; TCBAST(N) = 0.0f; TCBINC(N) = 0.0f; /* SFQU124-127 */
        J = 1;                                                                /* SFQU128 */
        for (K = 1; K <= KTNUM; K++) {                                        /* SFQU129 */
            CCOLI(K) = 0.0f; TCCOLI(K) = 0.0f; IKOUNT(K) = 0;                 /* SFQU130-132 */
            if (JN(N) - INPUT(K) == 0) goto L1250;                            /* SFQU133 */
            if (K == KTNUM) continue;                                         /* SFQU134 */
            if (INPUT(K+1) != INPUT(K)) J = J + 1;                            /* SFQU135 */
        }                                                                     /* SFQU136 */
L1250:  IPOINT(N) = J;                                                        /* SFQU137 */
    }                                                                         /* SFQU138 */
    J = 1;                                                                    /* SFQU139 */
    for (K = 1; K <= KTNUM; K++) {                                            /* SFQU140 */
        JN(J) = INPUT(K);                                                     /* SFQU141 */
        if (K == KTNUM) continue;                                             /* SFQU142 */
        if (INPUT(K+1) != INPUT(K)) J = J + 1;                                /* SFQU143 */
    }                                                                         /* SFQU144 */
    TZEROQ = 0.f;                                                             /* SFQU145 */
    TZEROQ = 3600.f * FLOAT(KHOUR) + 60.f * FLOAT(KMIN);                      /* SFQU146 */
    NOUT = JOUT(IOUTCT);                                                      /* SFQU147 */
    fio_rewind(NOUT);                                                         /* SFQU148 */
    TIME = TZEROQ;                                                            /* SFQU149 */
    LB(); for (I = 1; I <= 40; I++) LA(TITLEQ(I));
    fio_uread(NOUT);                                                          /* SFQU150 */
    fio_rewind(NOUT);                                                         /* SFQU151 */
    LB(); for (I = 1; I <= 40; I++) LA(TITLEQ(I));
    fio_uwrite(NOUT);                                                         /* SFQU152 */
    LB(); LI(NTSTEP); LI(NINLTS); LI(NQUAL); LR(TSEC); LR(TZEROQ); LR(TAREA);
    fio_uwrite(NOUT);                                                         /* SFQU153X */
    LB(); for (K = 1; K <= NINLTS; K++) LI(JN(K));
    fio_uwrite(NOUT);                                                         /* SFQU154 */
    LB(); fio_write(6, "('1  TIME',9X,'RUNOFF IN CFS AT SELECTED POINTS          BOD AT SELECTED POINTS                  SUSPENDED SOLIDS AT SELECTED POINTS')"); /* SFQU155-158 */
    LB(); for (KK = 1; KK <= 3; KK++) for (IA = 1; IA <= 4; IA++) LI(JN(IA));
    fio_write(6, "(' ',6X,12I10)");                                           /* SFQU159-160 */
    NOLD = 1;                                                                 /* SFQU161 */
    NEW = 2;                                                                  /* SFQU162 */
    TIMES = TZEROQ;                                                           /* SFQU163 */
    MKOUNT = 0;                                                               /* SFQU164 */
    for (KTSTEP = 1; KTSTEP <= NTSTEP; KTSTEP++) {                            /* SFQU165 */
        MKOUNT = MKOUNT + 1;                                                  /* SFQU166 */
        if (MKOUNT > NPRINT) MKOUNT = 1;                                      /* SFQU167 */
        TIMES = TIMES + TSEC;                                                 /* SFQU168 */
        J = 1;                                                                /* SFQU169 */
        /*  READ RUNOFF VALUES AT INCREMENTS =DT                              SFQU170 */
        LB(); for (N = 1; N <= NINLTS; N++) LR(RUNTMP(N));
        fio_uread(INPT);                                                      /* SFQU171 */
        for (N = 1; N <= NINLTS; N++) {                                       /* SFQU172 */
            K = IPOINT(N);                                                    /* SFQU173 */
            RUNCFS(NEW,K) = RUNTMP(N);                                        /* SFQU174 */
        }
        for (I = 1; I <= NINLTS; I++) {                                       /* SFQU175 */
            if (KTSTEP == 1) AVGFLO(I) = RUNCFS(NEW,I) / 2.0f;                /* SFQU177 */
            if (KTSTEP > 1) AVGFLO(I) = (RUNCFS(NOLD,I) + RUNCFS(NEW,I)) / 2.0f; /* SFQU178 */
            if (KTSTEP == 1) ATOT(I) = 0.0f;                                  /* SFQU179 */
            POPSS(I) = 0.0f;                                                  /* SFQU180 */
            CBASTM(I) = 0.0f;                                                 /* SFQU181 */
            RUNCFS(NOLD,I) = RUNCFS(NEW,I);                                   /* SFQU182 */
        }                                                                     /* SFQU183 */
        for (JJ = 1; JJ <= KTNUM; JJ++) {                                     /* SFQU184 */
            SFCOLI(JJ) = 0.0f;                                                /* SFQU185 */
            IKOUNT(J) = IKOUNT(J) + 1;                                        /* SFQU186 */
            /*     ...CONVERT RUNOFF FROM CFS TO INCHES/HOUR...               SFQU187 */
            if (KTSTEP > 1) goto L224;                                        /* SFQU188 */
            JK = JJ + 1;                                                      /* SFQU189 */
            for (JKL = 1; JKL <= 5; JKL++) {                                  /* SFQU190 */
                if (ATOT(J) == 0.0f) ATOT(J) = ASUB(JJ);                      /* SFQU191 */
                if (JK > KTNUM) goto L224;                                    /* SFQU192X */
                if (INPUT(JK) != INPUT(JJ)) goto L224;                        /* SFQU193 */
                ATOT(J) = ATOT(J) + ASUB(JK);                                 /* SFQU194 */
                JK = JK + 1;                                                  /* SFQU195 */
            }                                                                 /* SFQU196 */
L224:       if (ATOT(J) > 0.0f) goto L226;                                    /* SFQU197 */
            RUNOFF_ = 0.0f;                                                   /* SFQU198 */
            goto L225;                                                        /* SFQU199 */
L226:       RUNOFF_ = AVGFLO(J) / ATOT(J);                                    /* SFQU200 */
L225:       if (KTSTEP == 1) CC(JJ) = 0.90f;                                  /* SFQU201 */
            if (KTSTEP == 1) CBSUM(JJ) = 0.0f;                                /* SFQU202 */
            if (GUTTERA(JJ) == 0.0f) goto L22;                                /* SFQU203 */
            ERT = EXP(-4.6f * RUNOFF_ * T);                                   /* SFQU204 */
            P = PO(JJ) * ERT;                                                 /* SFQU205 */
            if (RUNOFF_ <= 0.0f) goto L22;                                    /* SFQU206 */
            CC(JJ) = CC(JJ) - 0.0025f * DT;                                   /* SFQU207 */
            if (CC(JJ) < 0.25f) CC(JJ) = 0.25f;                               /* SFQU208 */
            POP(JJ) = PO(JJ) - P;                                             /* SFQU209 */
            D = 2.60f - 1.25f * POW(RUNOFF_, 0.5f);                           /* SFQU210 */
            if (RUNOFF_ >= 1.0f) D = 1.0f;                                    /* SFQU211 */
            E = 100.0f * RUNOFF_;                                             /* SFQU212 */
            if (E > 300.0f) E = 300.0f;                                       /* SFQU212A */
            AVAIL = 0.057f + 1.4f * POW(RUNOFF_, 1.1f);                       /* SFQU213 */
            if (AVAIL > 0.75f) AVAIL = 0.75f;                                 /* SFQU213A */
            (void)AVAIL;
            POPSS(JJ) = ASUB(JJ) * (A * E + B * POW(E, D)) * CC(JJ) * REMDD(JJ) / TOTDD(JJ); /* SFQU215 */
            F = POPSS(JJ);                                                    /* SFQU219 */
            if (F >= CC(JJ) * REMDD(JJ)) POPSS(JJ) = CC(JJ) * REMDD(JJ);      /* SFQU220 */
            if (KLAND(J) == 1) SFCOLI(JJ) = 590000000.f * POPSS(JJ) / DT;     /* SFQU221 */
            if (KLAND(J) == 2) SFCOLI(JJ) = 1220000000.f * POPSS(JJ) / DT;    /* SFQU222 */
            if (KLAND(J) == 3) SFCOLI(JJ) = 770000000.f * POPSS(JJ) / DT;     /* SFQU223 */
            if (KLAND(J) >= 4) SFCOLI(JJ) = 454000000.f * POPSS(JJ) / DT;     /* SFQU224 */
            CCOLI(JJ) = SFCOLI(JJ) / (AVGFLO(J) * CONV2);                     /* SFQU226 */
            TCCOLI(JJ) = TCCOLI(JJ) + CCOLI(JJ);                              /* SFQU227 */
            BODNS = 0.05f * POPSS(JJ);                                        /* SFQU228 */
            POP(JJ) = POP(JJ) + BODNS;                                        /* SFQU229 */
            /*  CATCHBASIN CONTRIBUTIONS                                      SFQU230 */
            if (CBDEN == 0.0f) goto L20;                                      /* SFQU231 */
            CBNUM = CBDEN * ASUB(JJ);                                         /* SFQU232 */
            POCB = CBNUM * POOCB;                                             /* SFQU233 */
            DRAIN = (RUNOFF_ * ASUB(JJ) * TSEC * 7.48f) / CBNUM;              /* SFQU234 */
            CBSUM(JJ) = CBSUM(JJ) + DRAIN;                                    /* SFQU236 */
            CBCENT = (1.0f - EXP(-CBSUM(JJ) / (1.5f * CBVOL)));               /* SFQU237 */
            CBLBS(NEW,JJ) = CBCENT * POCB;                                    /* SFQU239 */
            if (KTSTEP == 1) CBINC(JJ) = CBLBS(NEW,JJ);                       /* SFQU240 */
            if (KTSTEP > 1) CBINC(JJ) = CBLBS(NEW,JJ) - CBLBS(NOLD,JJ);       /* SFQU241 */
            goto L21;                                                         /* SFQU242 */
L20:        CBINC(JJ) = 0.0f;                                                 /* SFQU243 */
L21:        ;                                                                 /* SFQU244 */
            goto L23;                                                         /* SFQU248 */
L22:        POP(JJ) = 0.0f;                                                   /* SFQU249 */
            if (KTSTEP > 1) goto L98;                                         /* SFQU250 */
            CBLBS(NEW,JJ) = 0.0f;                                             /* SFQU251 */
L98:        POPSS(JJ) = 0.0f;                                                 /* SFQU252 */
            CBINC(JJ) = 0.0f;                                                 /* SFQU253 */
            if (KTSTEP == 1) goto L505;                                       /* SFQU254 */
            CBLBS(NEW,JJ) = CBLBS(NOLD,JJ);                                   /* SFQU255 */
L505:       CBSUM(JJ) = CBSUM(JJ);                                            /* SFQU256 */
            goto L23;                                                         /* SFQU257 */
            /* 29 POP(JJ)=0.0 ... (SFQU258-260) is unreachable in the listing */
L23:        ;                                                                 /* SFQU261 */
            CBLBS(NOLD,JJ) = CBLBS(NEW,JJ);                                   /* SFQU262 */
            PO(JJ) = P;                                                       /* SFQU263 */
            REMDD(JJ) = REMDD(JJ) - POPSS(JJ);                                /* SFQU264 */
            CBASTM(JJ) = CBINC(JJ) + POP(JJ);                                 /* SFQU265 */
            if (JJ == 1) goto L330;                                           /* SFQU266 */
            if (INPUT(JJ-1) == INPUT(JJ)) goto L332;                          /* SFQU267 */
            /*  THIS IS A NEW INLET                                           SFQU268 */
            POPSS(J) = POPSS(JJ);                                             /* SFQU269 */
            CBINC(J) = CBINC(JJ);                                             /* SFQU270 */
            POP(J) = POP(JJ);                                                 /* SFQU271 */
            CBASTM(J) = CBASTM(JJ);                                           /* SFQU272 */
            SFCOLI(J) = SFCOLI(JJ);                                           /* SFQU273 */
            TCCOLI(J) = TCCOLI(JJ);                                           /* SFQU274 */
            CCOLI(J) = CCOLI(JJ);                                             /* SFQU275 */
            goto L330;                                                        /* SFQU276 */
L332:       ;                                                                 /* SFQU277 */
            POPSS(J) = POPSS(J) + POPSS(JJ);                                  /* SFQU278 */
            CBINC(J) = CBINC(J) + CBINC(JJ);                                  /* SFQU279 */
            POP(J) = POP(J) + POP(JJ);                                        /* SFQU280 */
            CBASTM(J) = CBASTM(J) + CBASTM(JJ);                               /* SFQU281 */
            SFCOLI(J) = SFCOLI(J) + SFCOLI(JJ);                               /* SFQU282 */
            TCCOLI(J) = TCCOLI(J) + TCCOLI(JJ);                               /* SFQU283 */
            CCOLI(J) = CCOLI(J) + CCOLI(JJ);                                  /* SFQU284 */
L330:       ;                                                                 /* SFQU285 */
            if (KTSTEP == NTSTEP) KNUM(J) = INPUT(JJ);                        /* SFQU286 */
            if (JJ == KTNUM) continue;                                        /* SFQU287 */
            if (INPUT(JJ+1) != INPUT(JJ)) J = J + 1;                          /* SFQU288 */
        }                                                                     /* SFQU289 */
        for (J = 1; J <= NINLTS; J++) {                                       /* SFQU290 */
            BOD(J) = CBASTM(J) / DT;                                          /* SFQU291 */
            if (NPRINT == 0) goto L440;                                       /* SFQU292 */
            if (KTSTEP == 1) goto L439;                                       /* SFQU293 */
            if (MKOUNT < NPRINT) goto L440;                                   /* SFQU294 */
L439:       LB(); LR(RUNCFS(NEW,J)); LR(AVGFLO(J)); LR(POPSS(J)); LR(CBINC(J)); LR(POP(J)); LR(CBASTM(J)); LR(CCOLI(J));
            fio_uwrite(IFPRNT);                                               /* SFQU295-296 */
L440:       SS(J) = POPSS(J) / DT;                                            /* SFQU297 */
        }
        LB(); LR(TIMES); for (J = 1; J <= NINLTS; J++) LR(RUNCFS(NEW,J));
        for (J = 1; J <= NINLTS; J++) { LR(BOD(J)); LR(SS(J)); LR(SFCOLI(J)); }
        fio_uwrite(NOUT);                                                     /* SFQU298-299 */
        for (J = 1; J <= NINLTS; J++) {                                       /* SFQU300 */
            TPOP(J) = TPOP(J) + POP(J);                                       /* SFQU301 */
            TPOPSS(J) = TPOPSS(J) + POPSS(J);                                 /* SFQU302 */
            TCBAST(J) = TCBAST(J) + CBASTM(J);                                /* SFQU303 */
            TCBINC(J) = TCBINC(J) + CBINC(J);                                 /* SFQU304 */
            BOD(J) = BOD(J) * DT;                                             /* SFQU305 */
            SS(J) = SS(J) * DT;                                               /* SFQU306 */
        }
        LB(); LR(TIMES); for (IA = 1; IA <= 4; IA++) LR(RUNCFS(NEW,IA)); for (IA = 1; IA <= 4; IA++) LR(BOD(IA)); for (IA = 1; IA <= 4; IA++) LR(SS(IA));
        fio_write(6, "(' ',F8.0,12F10.2)");                                   /* SFQU307-309 */
    }                                                                         /* SFQU310 */
    KSKIP = 0; LL = 1; KOUNT = 0;                                             /* SFQU311-313 */
    TTPPSS = 0.0f; TTCBNC = 0.0f; TTPOP = 0.0f; TTCBST = 0.0f;                /* SFQU314-317 */
    TSUMDD = 0.0f; TSMBD = 0.0f; TSUMCB = 0.0f; TBOD = 0.0f;                  /* SFQU318-321 */
    LB(); LI(NTSTEP);
    fio_write(6, "('1',10X,'TOTAL QUANTITIES TRANSFERRED TO THE SEWER FROM THE INDICATED AREAS DURING',I4,' TIME STEPS',//)"); /* SFQU322-324 */
    LB();
    fio_write(6, "('0',T20,' KLAND',T38,'TYPE OF LAND USE'/' ',T20,'--------',T32,'---------------------------'/"
                 "'0',T23,'1',T33,'SINGLE FAMILY RESIDENTIAL'/'0',T23,'2',T33,'MULTI-FAMILY RESIDENTIAL'/'0',T23,'3',T33,'COMMERCIAL'/"
                 "'0',T23,'4',T33,'INDUSTRIAL'/'0',T23,'5',T33,'UNDEVELOPED OR PARKLAND',////)"); /* SFQU325-330 */
    LB();
    fio_write(6, "(' ',T89,'A M O U N T     T R A N S F E R R E D'/' ',T82,'--------------------------------------------------'/"
                 "' ',T124,'AVERAGE'/' ',T54,'BOD PRIOR TO STORM, LBS.',T83,'SUSPENDED',T123,'COLIFORM'/"
                 "' ',T9,'LAND',T40,'DUST & DIRT',T52,'---------------------------------',T84,'SOLIDS',T95,'F I V E  D A Y  B O D',T125,'CONC.'/"
                 "' ',T9,'USE',T19,'AREA',T26,'GUTTER LENGTH  PRIOR TO',T65,'NON-',T76,'IN',T84,'(POPSS)    (CBINC) + (POP)  = (CBASTM)   (CCOLI)'/"
                 "' ',T2,'INPUT (KLAND)   ACRES   HUNDRED FEET   STORM, LBS.    SOLUBLE    SOLUBLE CATCHBASIN  POUNDS    POUNDS     POUNDS     POUNDS    MPN/100ML'/"
                 "' ','-----------------------------------------------------------------------------------------------------------------------------------'/)"); /* SFQU331-343 */
    for (J = 1; J <= NINLTS; J++) {                                           /* SFQU344 */
        SUMDD = 0.0f; SUMBOD = 0.0f; SUMCB = 0.0f;                            /* SFQU345-347 */
        if (NPRINT != 0) goto L613;                                           /* SFQU348 */
        goto L615;                                                            /* SFQU349 */
L613:   LB(); LI(KNUM(J)); LI(NTSTEP);
        fio_write(6, "('1'/10X,'TOTAL QUANTITIES REMOVED FROM THE AREA SERVING INPUT NO. ',I3,','/32X,'DURING ',I3,' TIME STEPS'//)"); /* SFQU350-352 */
L615:   ;                                                                     /* SFQU353 */
        KK = LL;
        for (KL = LL; KL <= KTNUM; KL++) {                                    /* SFQU354 */
            KK = KL;                                                          /* SFQU355 */
            if (KLAND(KK) == 1) SFBOD = 5.0f * TOTDD(KK) / 1000.f;            /* SFQU356 */
            if (KLAND(KK) == 2) SFBOD = 3.6f * TOTDD(KK) / 1000.f;            /* SFQU357 */
            if (KLAND(KK) == 3) SFBOD = 7.7f * TOTDD(KK) / 1000.f;            /* SFQU358 */
            if (KLAND(KK) == 4) SFBOD = 3.0f * TOTDD(KK) / 1000.f;            /* SFQU359 */
            if (KLAND(KK) == 5) SFBOD = 5.0f * TOTDD(KK) / 1000.f;            /* SFQU360 */
            BODNS = TOTDD(KK) * 0.05f;                                        /* SFQU361 */
            POCB = POOCB * CBDEN * ASUB(KK);                                  /* SFQU362 */
            SUMDD = SUMDD + TOTDD(KK);                                        /* SFQU363 */
            SUMBOD = SUMBOD + BODNS + SFBOD;                                  /* SFQU364 */
            SUMCB = SUMCB + POCB;                                             /* SFQU365 */
            if (KOUNT != KTNUM) KOUNT = KK + 1;                               /* SFQU367 */
            if (KK == KTNUM) continue;                                        /* SFQU368 */
            if (INPUT(KK+1) == INPUT(KK)) {                                   /* SFQU369 */
                LB(); LI(INPUT(KK)); LI(KLAND(KK)); LR(ASUB(KK)); LR(GUTTERA(KK)); LR(TOTDD(KK)); LR(SFBOD); LR(BODNS); LR(POCB);
                fio_write(6, "(' ',I5,I7,T17,F8.2,T25,F11.2,T39,F11.2,T52,F8.2,T62,F8.2,T72,F8.2)"); /* SFQU369-372 */
            }
            if (INPUT(KK+1) != KNUM(J)) goto L340;                            /* SFQU373 */
        }                                                                     /* SFQU374 */
L340:   ;                                                                     /* SFQU375 */
        LL = KOUNT;                                                           /* SFQU376 */
        if (NPRINT == 0) goto L660;                                           /* SFQU377 */
        LB();
        fio_write(6, "('0',19X,'SUSPENDED SOLIDS',6X,'FIVE-DAY BIOCHEMICAL OXYGEN DEMAND',5X,'COLIFORM CONC.'/"
                     "' ',1X,'TIME',4X,'RUNCFS',3X,'(POPSS)',2X,'(CONCSS)',3X,'(CBINC)',1X,'+',3X,'(POP)',1X,'=  (CBASTM)   (CONBOD)',8X,'(CCOLI)'/"
                     "' ',12X,'CFS',4X,'LBS/DT',6X,'MG/L',4X,'LBS/DT',4X,'LBS/DT',4X,'LBS/DT',6X,'MG/L',7X,'MPN/100ML')"); /* SFQU378-383 */
        IHOUR = KHOUR;                                                        /* SFQU384 */
        IMIN = KMIN;                                                          /* SFQU385 */
        fio_rewind(IFPRNT);                                                   /* SFQU386 */
        if (KSKIP == 0) goto L557;                                            /* SFQU387 */
        for (MM = 1; MM <= KSKIP; MM++) {                                     /* SFQU388 */
            LB(); LR(SKIP1); LR(SKIP2); LR(SKIP3); LR(SKIP4); LR(SKIP5); LR(SKIP6); LR(SKIP7);
            fio_uread(IFPRNT);                                                /* SFQU389 */
        }                                                                     /* SFQU390 */
L557:   ;                                                                     /* SFQU391 */
        ISKIP = NINLTS - 1;                                                   /* SFQU392 */
        NUSTEP = NTSTEP / NPRINT;                                             /* SFQU393 */
        for (KTSTEP = 1; KTSTEP <= NUSTEP; KTSTEP++) {                        /* SFQU394 */
            LB(); LR(RUNCFS(NEW,J)); LR(AVGFLO(J)); LR(POPSS(J)); LR(CBINC(J)); LR(POP(J)); LR(CBASTM(J)); LR(CCOLI(J));
            fio_uread(IFPRNT);                                                /* SFQU395-396 */
            if (KTSTEP == NUSTEP) goto L554;                                  /* SFQU397 */
            for (N = 1; N <= ISKIP; N++) {                                    /* SFQU398 */
                LB(); LR(SKIP1); LR(SKIP2); LR(SKIP3); LR(SKIP4); LR(SKIP5); LR(SKIP6); LR(SKIP7);
                fio_uread(IFPRNT);                                            /* SFQU399 */
            }                                                                 /* SFQU400 */
L554:       ;                                                                 /* SFQU401 */
            if (KTSTEP == 1) goto L303;                                       /* SFQU402 */
            IMIN = IMIN + (int)(TMINS * NPRINT);                              /* SFQU403 */
            if (IMIN >= 60) IHOUR = IHOUR + 1;                                /* SFQU404 */
            if (IMIN >= 60) IMIN = IMIN - 60;                                 /* SFQU405 */
            if (IHOUR >= 25) IHOUR = 1;                                       /* SFQU406 */
L303:       if (AVGFLO(J) > 0.0f) goto L301;                                  /* SFQU407 */
            CONBOD = 0.0f;                                                    /* SFQU408 */
            CONCSS = 0.0f;                                                    /* SFQU409 */
            goto L302;                                                        /* SFQU410 */
L301:       ;                                                                 /* SFQU411 */
            CONBOD = CONVER * CBASTM(J) / AVGFLO(J);                          /* SFQU412 */
            CONCSS = CONVER * POPSS(J) / AVGFLO(J);                           /* SFQU413 */
L302:       ;                                                                 /* SFQU414 */
            LB(); LI(IHOUR); LI(IMIN); LR(RUNCFS(NEW,J)); LR(POPSS(J)); LR(CONCSS); LR(CBINC(J)); LR(POP(J)); LR(CBASTM(J)); LR(CONBOD); LR(CCOLI(J));
            fio_write(6, "(' ',I2,1H:,I2,7F10.2,1PE10.2)");                   /* SFQU415-417 */
            if (KTSTEP != NUSTEP) continue;                                   /* SFQU418 */
            LB(); LR(TPOPSS(J)); LR(TCBINC(J)); LR(TPOP(J)); LR(TCBAST(J));
            fio_write(6, "('0',' POUNDS REMOVED',F10.2,10X,3F10.2)");         /* SFQU419-420 */
        }                                                                     /* SFQU421 */
        KSKIP = KSKIP + 1;                                                    /* SFQU422 */
        goto L665;                                                            /* SFQU423 */
L660:   PCNTSS = TPOPSS(J) / SUMDD * 100.0f;                                  /* SFQU424 */
        PCTBOD = TPOP(J) / SUMBOD * 100.0f;                                   /* SFQU425 */
        PCNTCB = TCBINC(J) / SUMCB * 100.0f;                                  /* SFQU426 */
        TPCBOD = TCBAST(J) / (SUMCB + SUMBOD) * 100.0f;                       /* SFQU427 */
        CCOLI(J) = TCCOLI(J) / IKOUNT(J);                                     /* SFQU428 */
        TTPPSS = TTPPSS + TPOPSS(J);                                          /* SFQU430 */
        TTCBNC = TTCBNC + TCBINC(J);                                          /* SFQU431 */
        TTPOP = TTPOP + TPOP(J);                                              /* SFQU432 */
        TTCBST = TCBAST(J) + TTCBST;                                          /* SFQU433 */
        TSUMDD = TSUMDD + SUMDD;                                              /* SFQU435 */
        TSMBD = TSMBD + SUMBOD;                                               /* SFQU436 */
        TSUMCB = TSUMCB + SUMCB;                                              /* SFQU437 */
        TBOD = TBOD + SUMCB + SUMBOD;                                         /* SFQU438 */
        LB(); LI(INPUT(KK)); LI(KLAND(KK)); LR(ASUB(KK)); LR(GUTTERA(KK)); LR(TOTDD(KK)); LR(SFBOD); LR(BODNS); LR(POCB);
        LR(TPOPSS(J)); LR(TCBINC(J)); LR(TPOP(J)); LR(TCBAST(J)); LR(CCOLI(J)); LR(PCNTSS); LR(PCNTCB); LR(PCTBOD); LR(TPCBOD);
        fio_write(6, "(' ',I5,I7,T17,F8.2,T25,F11.2,T39,F11.2,T52,F8.2,T62,F8.2,T72,F8.2,T82,F9.2,T92,F8.2,T102,F8.2,T112,F8.2,T122,1PE9.2/"
                     "' ',T82,0PF8.1,' %',F7.1,' % ',F7.1,' % ',F7.1,' % '/)"); /* SFQU439-444 */
L665:   ;                                                                     /* SFQU445 */
    }                                                                         /* SFQU446 */
    if (NPRINT > 0) goto L888;                                                /* SFQU448 */
    TPCTSS = TTPPSS / TSUMDD * 100.0f;                                        /* SFQU450 */
    TPCTBD = TTPOP / TSMBD * 100.0f;                                          /* SFQU451 */
    TPCTCB = TTCBNC / TSUMCB * 100.0f;                                        /* SFQU452 */
    TPTBOD = TTCBST / TBOD * 100.0f;                                          /* SFQU453 */
    NEXDAY = 0;                                                               /* SFQU454 */
    ENDTIM = (FLOAT(KHOUR) + (FLOAT(KMIN)) / 60.f) + (DT * FLOAT(NTSTEP)) / 60.f; /* SFQU455 */
    if (ENDTIM >= 25) NEXDAY = NEXDAY + 1;                                    /* SFQU456 */
    if (ENDTIM >= 25) ENDTIM = ENDTIM - 24;                                   /* SFQU457 */
    if (ENDTIM >= 25) NEXDAY = NEXDAY + 1;                                    /* SFQU458 */
    if (ENDTIM >= 25) ENDTIM = ENDTIM - 24;                                   /* SFQU459 */
    LB(); LI(NTSTEP); LR(TTPPSS); LR(TTCBNC); LR(TTPOP); LR(TTCBST); LR(ENDTIM); LI(NEXDAY); LR(TPCTSS); LR(TPCTCB); LR(TPCTBD); LR(TPTBOD);
    fio_write(6, "(' ','-----------------------------------------------------------------------------------------------------------------------------------'/"
                 "'0',5X,'TOTAL TRANSFERRED FROM ALL INLET AREAS DURING ',I3,' TIMESTEPS',T82,F9.2,T92,F8.2,T102,F8.2,T112,F8.2,/"
                 "' ',5X,'ENDING AT ',F4.1,' HRS., ',I1,' DAY(S) LATER',T82,F8.1,' %',F7.1,' % ',F7.1,' % ',F7.1,' % ',///)"); /* SFQU460-467 */
L888:   ;                                                                     /* SFQU468 */
    LB(); fio_write(6, "(1H1)");                                              /* SFQU469-470 */
}
