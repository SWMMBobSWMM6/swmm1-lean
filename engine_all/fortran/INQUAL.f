      SUBROUTINE INQUAL                                                 INQU  1
C                                                                       INQU  2
C                                       INPUT DATA SUBROUTINE           INQU  3
C                                                                       INQU  4
C                                                                       INQU  5
C                                       SPECIFICATION STATEMENTS        INQU  6
C                                                                       INQU  7
C                                       GENERAL AND CONTROL             INQU  8
C                                                                       INQU  9
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            INQU 10
C                                                                       INQU 11
C                                                                       INQU 12
      COMMON JGW,NTC,NQCYC,DELTQ,QE,QF,ALPHA(30),TITLSW(30),ICOL(10)    INQU 13
     1 ,ISWCH(10),REAER(6),DECAY(6),XR(6),XME(6),XMF(6),XMEO(6)         INQU 14
     2 ,N5,N6,N10,N20,N30,N40,NSTART,XRQD                               INQU 15
C                                                                       INQU 16
C                                       JUNCTIONS                       INQU 17
C                                                                       INQU 18
      COMMON NJ,NCHAN(100,8),QIN(100),QOU(100),VOL(100),VOLO(100)       INQU 19
     1 ,AS(100)                                                         INQU 20
C                                                                       INQU 21
C                                       CHANNELS                        INQU 22
C                                                                       INQU 23
      COMMON NC,NJUNC(225,2),Q(225),LEN(225),U(225)                     INQU 24
C                                                                       INQU 25
C                                       STORMWATER                      INQU 26
C                                                                       INQU 27
      COMMON NJSW,JSW(20)                                               INQU 28
     1,MJSW,ISW(20),TT(2),CT(6,20,2),INSTM                              INQU 29
C                                                                       INQU 30
C                                       QUALITY                         INQU 31
C                                                                       INQU 32
      COMMON KCON,KCONO,C2(6),CS(6),ICON(6),CSAT(6),C(100,6),SUMC(100,6)INQU 33
     1 ,CMAX(100,6),CMIN(100,6),MADD(100,6),DCDT(100,6),CE(6,20,2)      INQU 34
     2 ,TE( 6),TEP( 6),SLOPE(20),CSPIN(100,6),TITLE(6,6),TEO(6)         INQU 35
C                                                                       INQU 36
C                                       PRINTING                        INQU 37
C                                                                       INQU 38
      COMMON NQPRT,ITCPRT,LQCPRT,NSTPRT,NQCTOT,ISKIP,MSTPRT,NPRT,KPRT   INQU 39
C                                                                       INQU 40
C                                                                       INQU 42
      REAL MADD,LEN                                                     INQU 43
      DATA DISOXY /4H(DO) /                                             INQU 41
C                                                                       INQU 44
      N5=5                                                              INQU 45
      N6=6                                                              INQU 46
C                                                                       INQU 47
C                                       READ N10,N30,N40  N10 SHOULD BE INQU 48
C                                       DRUM OR DISC STORAGE, N30 AND   INQU 49
C                                       N40 SHOULD BE MAGNETIC TAPE     INQU 50
C                                       IF USED.                        INQU 51
C                                                                       INQU 52
      N10 = NSCRAT(2)                                                   INQU 53
      N30 = NSCRAT(3)                                                   INQU 54
      N40 = NSCRAT(4)                                                   INQU 55
      REWIND N10                                                        INQU 56
      REWIND N20                                                        INQU 57
C                                                                       INQU 58
C                                       READ - - ISWCH VALUES           INQU 59
C                                                                       INQU 60
C                                       IF THE SWITCH VALUE IS 1, THEN  INQU 61
C                                       THE STATEMENT OF ACTION         INQU 62
C                                       CONTROLLED BY THE SWITCH WILL   INQU 63
C                                       OCCUR.                          INQU 64
C                                                                       INQU 65
C                                       SWITCH 1 - INPUT INITIAL CONCEN-INQU 66
C                                       TRATIONS FROM TAPE N30.         INQU 67
C                                       SWITCH 2 - SKIP PRINTING MAXIMUMINQU 68
C                                       AND MINIMUM CONCENTRATIONS      INQU 69
C                                       SWITCH 3 - WRITE CONCENTRATIONS INQU 70
C                                       ON TAPE N40 FOR A RESTART.      INQU 71
C                                       (ALSO WRITES HYDRAULIC INFORMA- INQU 72
C                                       TION)                           INQU 73
C                                       SWITCH 4 - BOD/DO IS AT LEAST   INQU 74
C                                       ONE OF THE CONSTITUENTS.        INQU 75
C                                       SWITCH 5 - RECEIVING WATER IS   INQU 76
C                                       TIDALLY INFLUENCED.             INQU 77
C                                       SWITCH 10 - THIS SWITCH IS SET  INQU 78
C                                       BY N30 IF A RESTART TAPE IS USEDINQU 79
C                                       OR IT CAN BE READ IN IF THE     INQU 80
C                                       FIRST TIDAL CYCLE ONLY IS       INQU 81
C                                       REPEATED                        INQU 82
C                                                                       INQU 83
      READ(5,555) ISWCH                                                 INQU 84
  555 FORMAT (10I5)                                                     INQU 85
      IF(ISWCH(1).EQ.1) REWIND N30                                      INQU 86
      IF(ISWCH(3).EQ.1) REWIND N40                                      INQU 87
      DO 11 I=1,10                                                      INQU 88
   11 ICOL(I)=I                                                         INQU 89
      WRITE(6,6) ICOL,ISWCH                                             INQU 90
    6 FORMAT('1SWITCH SETTINGS'/(10I10))                                INQU 91
C                                                                       INQU 92
C                                       INITIALIZATION                  INQU 93
C                                                                       INQU 94
      DO 5100 I=1,6                                                     INQU 95
      ICON(I)=0                                                         INQU 96
      DECAY(I)=0.0                                                      INQU 97
      CS(I)=0.0                                                         INQU 98
      CSAT(I)=0.0                                                       INQU 99
      REAER(I)=0.0                                                      INQU100
      DO 5090 J=1,100                                                   INQU101
      C(J,I)=0.0                                                        INQU102
      MADD(J,I) =0.0                                                    INQU103
 5090 CONTINUE                                                          INQU104
 5100 CONTINUE                                                          INQU105
      DO 5150 I=1,6                                                     INQU106
      TE(I) =0.0                                                        INQU107
      TEP(I)=0.0                                                        INQU108
      DO 5140 L=1,20                                                    INQU109
      CE(I,L,1)=0.0                                                     INQU110
      CE(I,L,2)=0.0                                                     INQU111
 5140 CONTINUE                                                          INQU112
 5150 CONTINUE                                                          INQU113
C                                                                       INQU114
C                                       SYSTEM DATA IS READ FROM        INQU115
C                                       RECEIVING WATER QUANTITY PROGRAMINQU116
C                                                                       INQU117
      READ (N20) TITLSW,ALPHA,NJ,NC,NQCYC,DELTQ,((NCHAN(J,K),K=1,8),    INQU118
     1 AS(J),J=1,NJ),(LEN(N),(NJUNC(N,K),K=1,2),N=1,NC)                 INQU119
C                                                                       INQU120
C                                                                       INQU121
C                                       FLOW INFORMATION IS TRANSFERRED INQU122
C                                       TO FAST STORAGE, DRUM OR DISC.  INQU123
C                                                                       INQU124
      DO 90 I=1,NQCYC                                                   INQU125
      READ(N20) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     INQU126
   90 WRITE(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)    INQU127
      REWIND N10                                                        INQU128
C                                                                       INQU129
C                                       RESTART OPTION - ALL DATA READ  INQU130
C                                       FROM TAPE N30.                  INQU131
C                                                                       INQU132
      IF(ISWCH(1).NE.1) GO TO 95                                        INQU133
      ISWCH(10) = 1                                                     INQU134
      READ  (N30) JGW,KCON,KCONO,NTC,NPRT,NJSW,TITLE,C2,CS,ICON,CSAT,   INQU135
     1 REAER,DECAY,XR,XME,XMF,XMEO,(VOLO(J),(C(J,K),SUMC(J,K),          INQU136
     2 MADD(J,K),           CMAX(J,K),CMIN(J,K),K=1,KCON),J=1,NJ)       INQU137
      DO 4285 I=1,NQCYC                                                 INQU138
      READ(N30) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     INQU139
 4285 WRITE(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)    INQU140
      REWIND N30                                                        INQU141
      REWIND N10                                                        INQU142
      KPRT=NTC                                                          INQU143
      NSTART=NTC+1                                                      INQU144
C                                                                       INQU145
C                                       THIS IS A READ ONLY ON RESTART  INQU146
C                                                                       INQU147
      READ (5,556) NTC                                                  INQU148
      WRITE (6,1105) NTC                                                INQU149
      GO TO 39                                                          INQU150
   95 CONTINUE                                                          INQU151
C                                                                       INQU152
C                                       NJSW - NUMBER OF STORM WATER    INQU153
C                                       INPUT JUNCTIONS.                INQU154
C                                                                       INQU155
C                                       ITCPRT - DAY CYCLE FOR START    INQU156
C                                       OF DETAILED QUALITY CYCLE       INQU157
C                                       PRINTED INFORMATION.            INQU158
C                                                                       INQU159
C                                       NQPRT - QUALITY CYCLE INCREMENT INQU160
C                                       BETWEEN PRINTED CYCLES.         INQU161
C                                                                       INQU162
C                                       LQCPRT - TOTAL NUMBER OF QUALITYINQU163
C                                       CYCLES PRINTED (PRESENTLY       INQU164
C                                       LIMITED TO 50)                  INQU165
C                                                                       INQU166
C                                                                       INQU167
C                                       READ PRINT INFORMATION FOR      INQU168
C                                       DETAILED QUALITY PRINTING.      INQU169
C                                                                       INQU170
      READ (N5,555) NJSW,ITCPRT,NQPRT,LQCPRT                            INQU171
      WRITE (N6,4100) TITLSW                                            INQU172
 4100 FORMAT(1H115A4,15A4)                                              INQU173
      WRITE (6,101) ALPHA                                               INQU174
  101 FORMAT(1H015A4,36X,32H WATER RESOURCES ENGINEERS, INC./           INQU175
     1       1H 15A4,36X,25H WALNUT CREEK, CALIFORNIA/                  INQU176
     2       1H      96X,' DYNAMIC STORM WATER QUALITY  '//)            INQU177
C                                                                       INQU178
C                                       READ GENERAL CONTROL PARAMETERS INQU179
C                                       AND DATA.                       INQU180
C                                                                       INQU181
      READ (N5,556) NTC,KCON,NPRT,XRQD                                  INQU182
  556 FORMAT (3I5,F5.0)                                                 INQU183
      WRITE (6,1100) NJ                                                 INQU184
 1100 FORMAT (24H0MAXIMUM JUNCTION NUMBER,I5)                           INQU185
      WRITE (6,1102) NC                                                 INQU186
 1102 FORMAT (23H0MAXIMUM CHANNEL NUMBER,I5)                            INQU187
      WRITE (6,1104) NQCYC                                              INQU188
 1104 FORMAT (33H0NUMBER OF QUALITY CYCLES PER DAY,I5)                  INQU189
      WRITE (6,1105) NTC                                                INQU190
 1105 FORMAT(15H0NUMBER OF DAYS,I5)                                     INQU191
      WRITE (6,1101) KCON                                               INQU192
 1101 FORMAT(23H0NUMBER OF CONSTITUENTS,I4)                             INQU193
      WRITE (6,1106) DELTQ                                              INQU194
 1106 FORMAT(45H0LENGTH OF QUALITY INTEGRATION STEP (SECONDS),F7.0)     INQU195
      WRITE (6,1110) NPRT                                               INQU196
 1110 FORMAT (16H0PRINT INTERVAL,,I4,5H DAYS)                           INQU197
      WRITE (6,1112) XRQD                                               INQU198
 1112 FORMAT(30H0EXCHANGE REQUIREMENT AT OCEAN,F7.2)                    INQU199
      WRITE (N6,4200) NJSW                                              INQU200
 4200 FORMAT(10H0THERE ARE,I3,27H STORMWATER INPUT JUNCTIONS)           INQU201
      MTOTAL = LQCPRT*NQPRT                                             INQU202
      WRITE (N6,5040) ITCPRT,NQPRT,MTOTAL                               INQU203
 5040 FORMAT (60H0QUALITY CYCLE CONCENTRATIONS, PRINTOUT STARTS IN TIME INQU204
     1CYCLE,I3,16H , PRINTED EVERY,I3,25H  HOUR(S), FOR A TOTAL OF,I3,6HINQU205
     2 HOURS)                                                           INQU206
C                                                                       INQU207
C                                       READ QUALITY BOUNDARY DATA      INQU208
C                                       KCONO IS NUMBER OF CONSTITUENTS INQU209
C                                                                       INQU210
      KCONO=KCON                                                        INQU211
      DO 103 KC=1,KCONO                                                 INQU212
      READ (5,9) JGW,CS(KC),CSAT(KC),REAER(KC),DECAY(KC),               INQU213
     1 (TITLE(I,KC),I=1,6)                                              INQU214
    9 FORMAT(I5,F10.0,3E5.0,5X,6A4)                                     INQU215
      WRITE (6,14) KC,(TITLE(I,KC),I=1,6),CS(KC)                        INQU216
   14 FORMAT(19H1CONSTITUENT NUMBER,I2,20X,6A4//,19H SINK CONCENTRATION,INQU217
     1F8.2)                                                             INQU218
C                                                                       INQU219
C                                                                       INQU220
C                                       CONSERVATIVE/NONCONSERVATIVE    INQU221
C                                       TAGS ARE SET UP.                INQU222
C                                       KCON IS KCONO PLUS D.O. CONSTI- INQU223
C                                       UENTS.                          INQU224
C                                                                       INQU225
      IF(DECAY(KC).LE.0.) GO TO 1130                                    INQU226
      KCON=KCON+1                                                       INQU227
      ICON(KC)=KCON                                                     INQU228
      IC=ICON(KC)                                                       INQU229
      WRITE (6,1113) CSAT(KC)                                           INQU230
 1113 FORMAT(24H0OXYGEN SATURATION (MGL),F6.2)                          INQU231
      WRITE (6,1114) REAER(KC)                                          INQU232
 1114 FORMAT(37H0REAERATION COEFFICIENT (1/SQ FT/DAY),E10.3)            INQU233
      REAER(KC)=REAER(KC)*DELTQ/86400.                                  INQU234
      WRITE (6,1115) DECAY(KC)                                          INQU235
 1115 FORMAT(26H0DECAY COEFFICIENT (1/DAY),F6.2)                        INQU236
      DECAY(KC)=DECAY(KC)*DELTQ/86400.                                  INQU237
      WRITE (6,1116) IC                                                 INQU238
 1116 FORMAT(53H0DISSOLVED OXYGEN FOR THIS CONSTITUENT IS CONSTITUENT,  INQU239
     1 I2)                                                              INQU240
      DO 1117 I=1,5                                                     INQU241
 1117 TITLE(I,IC)=TITLE(I,KC)                                           INQU242
      TITLE(6,IC) = DISOXY                                              INQU243
      CS(IC)=CSAT(KC)                                                   INQU244
      C2(IC)=CSAT(KC)                                                   INQU245
      DO 1120 J=1,NJ                                                    INQU246
      C(J,IC)=CSAT(KC)                                                  INQU247
      IF(NCHAN(J,1).EQ.0) C(J,IC)=0.                                    INQU248
 1120 MADD(J,IC)=CSAT(KC)                                               INQU249
 1130 CONTINUE                                                          INQU250
C                                                                       INQU251
C                                       READ IN JUNCTION DATA           INQU252
C                                                                       INQU253
      DO 102 J=1,100                                                    INQU254
      READ (5,1220) JTT,CTT,CPP,CTTOX,CPPOX                             INQU255
 1220 FORMAT(I5,4F10.0)                                                 INQU256
      IF (JTT.GT.100) GO TO 1021                                        INQU257
      C(JTT,KC)=CTT                                                     INQU258
      MADD(JTT,KC)=CPP                                                  INQU259
      IF(ICON(KC).EQ.0) GO TO 102                                       INQU260
      C(JTT,IC)=CTTOX                                                   INQU261
      MADD(JTT,IC)=CPPOX                                                INQU262
  102 CONTINUE                                                          INQU263
 1021 CONTINUE                                                          INQU264
C                                                                       INQU265
C                                       PRINT WATER QUALITY ARRAYS      INQU266
C                                                                       INQU267
      WRITE (6,3050) ICOL                                               INQU268
 3050 FORMAT(1H0,34X,42H INITIAL CONCENTRATIONS (MGL), BY JUNCTION,//   INQU269
     1 9X,10I10/,11H   JUNCTION)                                        INQU270
      DO 3060 I=1,NJ,10                                                 INQU271
      L=MIN0(I+9,NJ)                                                    INQU272
 3060 WRITE (6,111) I,L,(C(J,KC),J=I,L)                                 INQU273
  111 FORMAT(I4,5H  TO ,I3,1X,10E10.4)                                  INQU274
      WRITE (6,3070) ICOL                                               INQU275
 3070 FORMAT(1H0,33X,49H MASS LOADINGS (MILLIONS OF LBS/DAY), BY JUNCTIOINQU276
     1N,/9X,10I10/,11H   JUNCTION)                                      INQU277
      DO 3080 I=1,NJ,10                                                 INQU278
      L=MIN0(I+9,NJ)                                                    INQU279
 3080 WRITE (6,2111) I,L,(MADD(J,KC),J=I,L)                             INQU280
 2111 FORMAT (I4,' TO 'I3,1X,-6P10F10.3)                                INQU281
      IF(ICON(KC).EQ.0) GO TO 1040                                      INQU282
      WRITE (6,3100) ICOL                                               INQU283
 3100 FORMAT(1H1,20X,59H INITIAL DISSOLVED OXYGEN CONCENTRATIONS (MGL), INQU284
     1BY JUNCTION,//9X,10I10/,11H   JUNCTION)                           INQU285
      DO 3110 I=1,NJ,10                                                 INQU286
      L=MIN0(I+9,NJ)                                                    INQU287
 3110 WRITE (6,111) I,L,(C(J,IC),J=I,L)                                 INQU288
      WRITE (6,3120) ICOL                                               INQU289
 3120 FORMAT(1H0,20X,57H DISSOLVED OXYGEN CONCENTRATION OF INFLOW (MGL),INQU290
     1 JUNCTION,//9X,10I10/,11H   JUNCTION)                             INQU291
      DO 3130 I=1,NJ,10                                                 INQU292
      L=MIN0(I+9,NJ)                                                    INQU293
 3130 WRITE (6,111) I,L,(MADD(J,IC),J=I,L)                              INQU294
 1040 C2(KC)=C(1,KC)                                                    INQU295
  103 CONTINUE                                                          INQU296
C                                                                       INQU297
C                                       INITIALIZATION AND EVALUATION   INQU298
C                                       OF CONSTANTS                    INQU299
C                                                                       INQU300
      IF(ISWCH(4).NE.1) GO TO 2290                                      INQU301
C                                                                       INQU302
C                                       THIS FOUR CARD SEGMENT IS       INQU303
C                                       FOR BOD-DO                      INQU304
C                                                                       INQU305
      KSTART=KCONO+1                                                    INQU306
      DO 229 KC=KSTART,KCON                                             INQU307
      DO 229 J=1,NJ                                                     INQU308
  229 MADD(J,KC)=MADD(J,KC)*QIN(J)                                      INQU309
 2290 CONTINUE                                                          INQU310
C                                                                       INQU311
C                                       READ AND INITIALIZE STORMWATER  INQU312
C                                       INPUT CONCENTRATIONS.           INQU313
C                                                                       INQU314
C                                       READ STORMWATER JUNCTION NUMBERSINQU315
      IF(NJSW.EQ.0) GO TO 4370                                          INQU316
      READ (N5,4280) (JSW(L),L=1,NJSW)                                  INQU317
 4280 FORMAT (16I5)                                                     INQU318
      DO 4300 K=1,KCONO                                                 INQU319
C                                                                       INQU320
C                                       READ TIME AND LOADING RATE      INQU321
C                                                                       INQU322
      READ (N5,4320) TE(K),(CE(K,L,2), L=1,NJSW)                        INQU323
 4320 FORMAT (8F10.0)                                                   INQU324
      TEP(K) = TE(K)/3600.                                              INQU325
 4300 CONTINUE                                                          INQU326
      TIME = 0.0                                                        INQU327
      DO 4360 K =1,KCONO                                                INQU328
      WRITE (N6,4380) K, TEP(K)                                         INQU329
      DO 4360 L =1,NJSW                                                 INQU330
      WRITE (N6,4340) JSW(L),CE(K,L,2)                                  INQU331
 4380 FORMAT(1H010X,19H CONSTITUENT NUMBER,I5,5H AT  ,F5.2,17H HOURS FROINQU332
     1M START/)                                                         INQU333
 4340 FORMAT(1H 10X,I5,10E10.4)                                         INQU334
 4360 CONTINUE                                                          INQU335
 4370 CONTINUE                                                          INQU336
      NSTART = 1                                                        INQU337
      KPRT = 1                                                          INQU338
C                                                                       INQU339
C                                       NQCTOT AND ISKIP ARE COUNTERS   INQU340
C                                       FOR QUALITY CYCLE, JUNCTION     INQU341
C                                       CONCENTRATION PRINTOUT.         INQU342
C                                                                       INQU343
      NQCTOT = 1                                                        INQU344
      ISKIP = 1                                                         INQU345
      DO 230 J=1,NJ                                                     INQU346
      VOLO(J)=VOL(J)                                                    INQU347
      DO 2301 KC = 1,KCONO                                              INQU348
 2301 MADD(J,KC)=MADD(J,KC)*0.1857                                      INQU349
      DO 230 KC = 1,KCON                                                INQU350
      CSPIN(J,KC)=MADD(J,KC)                                            INQU351
      SUMC(J,KC)=0.5*C(J,KC)                                            INQU352
      CMAX(J,KC)=0.                                                     INQU353
  230 CMIN(J,KC)=C(J,KC)                                                INQU354
   39 CONTINUE                                                          INQU355
      RETURN                                                            INQU356
      END                                                               INQU357
