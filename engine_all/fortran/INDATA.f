      SUBROUTINE INDATA                                                 INDA  1
C                                                                       INDA  2
C                                                                       INDA  3
C                                       INPUT DATA                      INDA  4
C                                       HYDRODYNAMICS PROGRAM           INDA  5
C                                       SPECIFICATION STATEMENTS        INDA  6
C                                                                       INDA  7
C                                                                       INDA  8
C                                       CONTROL                         INDA  9
C                                                                       INDA 10
      COMMON /CONTR/ N5,N6,N20,N21,  NTCYC,NQCYC,NHCYC,  NT,NQSWRT      INDA 11
     1,  DELTQ,DELT,TZERO,   ISWCH(10)                                  INDA 12
C                                                                       INDA 13
C                                       GENERAL                         INDA 14
C                                                                       INDA 15
      COMMON  ALPHA(30),  NJ,NC,   ICYC,KCYC,NCYC,   WIND,WDIR,EVAP     INDA 16
     1,  PRECP(50),NEXIT                                                INDA 17
C                                                                       INDA 18
C                                       JUNCTIONS                       INDA 19
C                                                                       INDA 20
      COMMON  H(100),HN(100),HT(100),HBAR(100),HAVE(100)                INDA 21
     1,  NCHAN(100,8),IPOINT(100,8),AS(100),VOL(100),X(100),Y(100)      INDA 22
     2,  DEP(100),COF(100),QIN(100),QOU(100),QINST(100)                 INDA 23
     3,  QINBAR(100),QOUBAR(100)                                        INDA 24
C                                                                       INDA 25
C                                       CHANNELS                        INDA 26
C                                                                       INDA 27
      COMMON LEN(225),NJUNC(225,2),B(225),R(225),A(225),AT(225),AK(225) INDA 28
     1,   Q(225),QBAR(225),QAVE(225), V(225),VT(225),VBAR(225)          INDA 29
     2, FWIND(225),NUMCH(225),NTEMP(8)                                  INDA 30
     3,NCLOS(225)                                                       INDA 31
C                                                                       INDA 32
C                                       PRINTOUT AND PLOTTING           INDA 33
C                                                                       INDA 34
      COMMON   NPRT,IPRT,   NHPRT,JPRT(50),PRTH(30,50)                  INDA 35
     1,  NQPRT,CPRT(50),PRTV(30,50),PRTQ(30,50),  IDUM(12),ICOL(10)     INDA 36
     2,  LTIME,  NPLT,NPDEL,JPLT(50),HPLT(50)                           INDA 37
                                                                        INDA 38
C                                                                       INDA 39
C                                       STAGE-TIME COEFFICIENTS         INDA 40
C                                                                       INDA 41
      COMMON YY(50) ,TT(50) ,AA(10),XX(10),SXX(10,10),SXY(10)           INDA 42
     1,A1,A2,A3,A4,A5,A6,A7,PERIOD,JGW                                  INDA 43
C                                                                       INDA 44
C                                       STORMWATER                      INDA 45
C                                                                       INDA 46
      COMMON  TITLE(30),NJSW,QE(20,2),JSW(20)                           INDA 47
     2, RAIN(100),INTIME(100),INRAIN,JBOUND(20),JJBOUN                  INDA 48
C                                                                       INDA 49
C                                       TAPES                           INDA 50
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            INDA 51
C                                                                       INDA 52
C                                       TYPE DESIGNATIONS               INDA 53
C                                                                       INDA 54
      INTEGER CPRT                                                      INDA 56
      REAL LEN,INTIME                                                   INDA 57
      DATA ASTERK,BLANK /4H****,4H    /                                 INDA 55
C                                                                       INDA 58
C                                       OPTION SWITCH, ISWCH(I)         INDA 59
C                                                                       INDA 60
C                                       ISWCH(1)                        INDA 61
C                                       IF 1, WILL CALL TIDAL           INDA 62
C                                       COEFFICIENTS PROGRAM            INDA 63
C                                       ISWCH(2)                        INDA 64
C                                       IF 1, SUPPRESSES CHANNEL AND    INDA 65
C                                       NODAL INFORMATION PRINT         INDA 66
C                                                                       INDA 67
C                                       STEP ONE                        INDA 68
C                                       INITIALIZATION                  INDA 69
C                                                                       INDA 70
      N5=5                                                              INDA 71
      N6=6                                                              INDA 72
C                                       N20 ASSIGNED IN RECEIV          INDA 73
      REWIND N20                                                        INDA 74
C                                                                       INDA 75
C                                       STEP TWO                        INDA 76
C                                       TITLES, GENERAL CONTROL DATA,   INDA 77
C                                       AND JUNCTION AND CHANNEL INFOR- INDA 78
C                                       MATION                          INDA 79
C                                                                       INDA 80
C                                                                       INDA 81
C                                       READ TYPE A CARDS               INDA 82
C                                       (FIRST TWO CARDS CONTAIN HEAD-  INDA 83
C                                       INGS FOR HYDRODYNAMICS, SECOND  INDA 84
C                                       TWO CARDS CONTAIN HEADINGS      INDA 85
C                                       FOR IDENTIFICATION OF STORMWATERINDA 86
C                                       INFORMATION)                    INDA 87
C                                                                       INDA 88
      READ(N5,100) ALPHA                                                INDA 89
      READ(N5,100) TITLE                                                INDA 90
  100 FORMAT(15A4)                                                      INDA 91
      WRITE(N6,102) ALPHA                                               INDA 92
  102 FORMAT(1H115A4,20X,31HWATER RESOURCES ENGINEERS, INC./1H 15A4,20X,INDA 93
     124HWALNUT CREEK, CALIFORNIA/1H  80X,29HRECEIVING WATER HYDRODYNAMIINDA 94
     2CS//)                                                             INDA 95
C                                                                       INDA 96
C                                       READ TYPE B CARDS               INDA 97
C                                       SWITCH INFORMATION              INDA 98
C                                                                       INDA 99
      READ (N5,104) (ISWCH(I),I=1,10)                                   INDA100
  104 FORMAT (10I5)                                                     INDA101
C                                                                       INDA102
C                                       READ TYPE C CARDS               INDA103
C                                       CONTROL INFORMATION             INDA104
C                                                                       INDA105
      READ (N5,106) NTCYC,PERIOD,QINT,DELT,TZERO,NHPRT,NQPRT,NPLT,EVAP  INDA106
     1,WIND,WDIR,NQSWRT,NJSW,INRAIN,JGW                                 INDA107
  106 FORMAT (I5,4F5.0,3I5,3F5.0,4I5)                                   INDA108
      IPERID = PERIOD + 0.1                                             INDA109
      IQINT=QINT*3600.+0.1                                              INDA110
      IDELT = DELT + 0.1                                                INDA111
      NQCYC=(IPERID *3600)/IQINT                                        INDA112
      NHCYC = IQINT/IDELT                                               INDA113
      NINT = (IPERID*3600)/IDELT                                        INDA114
      NPDEL = (NINT+50)/100                                             INDA115
C                                                                       INDA116
C                                       READ TYPE D CARDS               INDA117
C                                       PRECIPITATION IS READ AT THIS   INDA118
C                                       POINT, RATE IS INCHES PER HOUR, INDA119
C                                       TIME IS READ IN MINUTES FROM    INDA120
C                                       START OF STORM                  INDA121
C                                                                       INDA122
      DO 210 N=1,100                                                    INDA123
      RAIN(N)=0.0                                                       INDA124
      INTIME(N)=0.0                                                     INDA125
  210 CONTINUE                                                          INDA126
      IF (INRAIN.EQ.0) GO TO 215                                        INDA127
      READ(N5,110)(RAIN(I),INTIME(I),I=1,INRAIN)                        INDA128
  110 FORMAT (8F10.0)                                                   INDA129
  215 CONTINUE                                                          INDA130
      DELTQ=DELT*FLOAT(NHCYC)                                           INDA131
      WRITE(N6,112) NTCYC                                               INDA132
  112 FORMAT (15H0DAYS SIMULATED,I4)                                    INDA133
      WRITE(N6,114) NQCYC                                               INDA134
  114 FORMAT (29H0WATER QUALITY CYCLES PER DAY,I4)                      INDA135
      WRITE (N6,116) NHCYC                                              INDA136
  116 FORMAT (43H0INTEGRATION CYCLES PER WATER QUALITY CYCLE,I4)        INDA137
      WRITE (6,118) DELT                                                INDA138
  118 FORMAT (30H0LENGTH OF INTEGRATION STEP IS,F6.0,8H SECONDS)        INDA139
      WRITE (6,120) TZERO                                               INDA140
  120 FORMAT (13H0INITIAL TIME,F6.2,6H HOURS)                           INDA141
      WRITE(N6,122)EVAP                                                 INDA142
  122 FORMAT(18H0EVAPORATION RATE,F5.1,17H INCHES PER MONTH)            INDA143
      WRITE(N6,124)WIND,WDIR                                            INDA144
  124 FORMAT(15H0WIND VELOCITY,F5.0,22H MPH   WIND DIRECTION,F5.0,19H DEINDA145
     1GREES FROM NORTH)                                                 INDA146
      IF (ISWCH(1).NE.1) GO TO 216                                      INDA147T
      WRITE (N6,126)                                                    INDA148T
  126 FORMAT (16H0ESTURIAL SYSTEM)                                      INDA148A
      GO TO 218                                                         INDA148B
  216 CONTINUE                                                          INDA148C
      WRITE (N6,127)                                                    INDA148D
  127 FORMAT (19H0STREAM/LAKE SYSTEM)                                   INDA148E
  218 CONTINUE                                                          INDA148F
      WRITE (N6,128) NQSWRT                                             INDA149
  128 FORMAT (26H0WRITE CYCLE STARTS AT THE,I4,11H TIME CYCLE//)        INDA150
      IF (INRAIN.LE.0) GO TO 225                                        INDA151
      WRITE (N6,130)                                                    INDA152
  130 FORMAT(75H0RAIN IN INCHES PER HOUR, AND TIME IN MINUTES, MEASURED INDA153
     1FROM START OF STORM/)                                             INDA154
      WRITE (N6,131)                                                    INDA155
  131 FORMAT (15X,8H IN./HR.,2X,8H MINUTES,4X,8H IN./HR.,2X,8H MINUTES, INDA156
     14X,8H IN./HR.,2X,8H MINUTES,4X,8H IN./HR.,2X,8H MINUTES,4X,8H IN./INDA157
     2HR.,2X,8H MINUTES/)                                               INDA158
      DO 220 I = 1,100,5                                                INDA159
      L = MIN0(I + 4,100)                                               INDA160
      WRITE (N6,132) I, L, (RAIN(J),INTIME(J), J=I,L)                   INDA161
  132 FORMAT (I4,' TO 'I3, 10F11.3)                                     INDA162
  220 CONTINUE                                                          INDA163
      DO 222 I=1,100                                                    INDA164
  222 INTIME(I)=INTIME(I)*60.                                           INDA165
      GO TO 230                                                         INDA166
  225 CONTINUE                                                          INDA167
      WRITE (N6,133)                                                    INDA168
  133 FORMAT (23H0NO PRECIPITATION INPUT)                               INDA169
  230 CONTINUE                                                          INDA170
C                                                                       INDA171
C                                       READ TYPE E CARDS               INDA172
C                                       JUNCTION NUMBERS FOR DETAILED   INDA173
C                                       PRINTOUT                        INDA174
C                                                                       INDA175
      READ(N5,134)(JPRT(I),I=1,NHPRT)                                   INDA176
  134 FORMAT(8I10)                                                      INDA177
      WRITE(N6,136)NHPRT,(JPRT(I),I=1,NHPRT)                            INDA178
  136 FORMAT (32H0PRINTED OUTPUT AT THE FOLLOWING,I3,10H JUNCTIONS,//   INDA179
     1 (10X,16I6))                                                      INDA180
C                                                                       INDA181
C                                       READ TYPE F CARDS               INDA182
C                                       CHANNEL NUMBERS FOR DETAILED    INDA183
C                                       PRINTOUT                        INDA184
C                                                                       INDA185
      READ(N5,134)(CPRT(I),I=1,NQPRT)                                   INDA186
      WRITE(N6,138)NQPRT,(CPRT(I),I=1,NQPRT)                            INDA187
  138 FORMAT(//15X,21HAND FOR THE FOLLOWINGI3,9H CHANNELS//(10X,8I10))  INDA188
C                                                                       INDA189
C                                       READ TYPE G CARDS               INDA190
C                                       READ THE JUNCTION NUMBERS IF    INDA191
C                                       PLOTS ARE REQUESTED, OTHERWISE  INDA192
C                                       SKIP THIS READ                  INDA193
C                                                                       INDA194
      IF (NPLT.NE.0) READ(N5,134) (JPLT(N),N=1,NPLT)                    INDA195
C                                                                       INDA196
C                                       TIDAL OPTION AT THIS POINT      INDA197
C                                                                       INDA198
      IF (ISWCH(1).NE.1) GO TO 560                                      INDA199
      READ (N5,140) KO,NI,MAXIT,NCHTID                                  INDA200
  140 FORMAT (4I5)                                                      INDA201
      READ (N5,142) (TT(I),YY(I),I=1,NI)                                INDA202
  142 FORMAT (8F10.0)                                                   INDA203
      CALL TIDCF(KO,NI,MAXIT,NCHTID)                                    INDA204
      GO TO 580                                                         INDA205
  560 CONTINUE                                                          INDA206
      READ (N5,142) A1,A2,A3
      WRITE (N6,144) A1,A2,A3
  144 FORMAT (3F10.1)
  580 CONTINUE                                                          INDA209
      NJ=0                                                              INDA210
C                                                                       INDA211
C                                       READ CARDS FOR                  INDA212
C                                       NODAL INFORMATION               INDA213
C                                                                       INDA214
      DO 620 I=1,100                                                    INDA215
      READ(N5,166) J,HEAD,SURF,QF1,QF2,DT,CF,X1,Y1                      INDA216
  166 FORMAT(I5,F5.0,-6PF10.0,0P2F5.0,2F10.0,20X,-3P2F5.0)              INDA217
      IF(J.GT.100)GO TO 640                                             INDA218
      IF(J.GT.NJ)NJ=J                                                   INDA219
      H(J)=HEAD                                                         INDA220
      AS(J)=SURF                                                        INDA221
      QIN(J)=QF1                                                        INDA222
      QINST(J)=QF1                                                      INDA223
      QOU(J)=QF2                                                        INDA224
      X(J)=X1                                                           INDA225
      Y(J)=Y1                                                           INDA226
      DEP(J)=DT                                                         INDA227
      COF(J)=CF                                                         INDA228
  620 CONTINUE                                                          INDA229
  640 CONTINUE                                                          INDA230
      NC=0                                                              INDA231
C                                                                       INDA232
C                                       READ CARDS FOR                  INDA233
C                                       CHANNEL INFORMATION             INDA234
C                                                                       INDA235
      DO 660 I=1,225                                                    INDA236
      READ(N5,172)N,(NTEMP(K),K=1,4),ALEN,WIDTH,RAD,COEF,VEL            INDA237
  172 FORMAT(5I5,5F10.0)                                                INDA238
      IF (N.GT.225) GO TO 670                                           INDA239
      IF(NTEMP(3).NE.0) GO TO 655                                       INDA240
      NC=NC+1                                                           INDA241
      N=NC                                                              INDA242
      LEN(N)=ALEN                                                       INDA243
      B(N)=WIDTH                                                        INDA244
      A(N)=RAD*WIDTH                                                    INDA245
      R(N)=RAD                                                          INDA246
      AK(N)=COEF                                                        INDA247
      V(N)=VEL                                                          INDA248
      NJUNC(N,1)=MIN0(NTEMP(1),NTEMP(2))                                INDA249
      NJUNC(N,2)=MAX0(NTEMP(1),NTEMP(2))                                INDA250
      K=NJUNC(N,1)                                                      INDA251
      DO 643 J=1,8                                                      INDA252
      IF(IPOINT(K,J).EQ.NJUNC(N,2))GO TO 648                            INDA253
      IF(IPOINT(K,J).EQ.0) GO TO 646                                    INDA254
  643 CONTINUE                                                          INDA255
  646 IPOINT(K,J)=NJUNC(N,2)                                            INDA256
      NCHAN(K,J)=NC                                                     INDA257
      GO TO 660                                                         INDA258
  648 NC=NC-1                                                           INDA259
      M=NCHAN(K,J)                                                      INDA260
      LEN(M)=ALEN                                                       INDA261
      B(M)=B(M)+WIDTH                                                   INDA262
      R(M)=RAD                                                          INDA263
      A(M)=R(M)*B(M)                                                    INDA264
      AK(M)=COEF                                                        INDA265
      V(M)=VEL                                                          INDA266
      GO TO 660                                                         INDA267
  655 CALL TRIAN(NTEMP(1),NTEMP(2),NTEMP(3),NTEMP(4))                   INDA268
  660 CONTINUE                                                          INDA269
  670 CONTINUE                                                          INDA270
      IF (ISWCH(2).EQ.1) GO TO 674                                      INDA271
      WRITE(N6,170)                                                     INDA272
  170 FORMAT(108H1CHANNEL   LENGTH   WIDTH     AREA    MANNING   VELOCITINDA273
     1Y   HYD RADIUS           JUNCTIONS AT ENDS    MAX INT /       67H INDA274
     2 NUMBER     (FT)     (FT)    (SQ FT)   COEF.      (FPS)       (FT)INDA275
     3 /)                                                               INDA276
  674 CONTINUE                                                          INDA277
      DO 695 N=1,NC                                                     INDA278
      IF (AK(N).LE.0.0) AK(N)=0.018                                     INDA279
      IF(B(N).GT.0.) GO TO 683                                          INDA280
      K=NJUNC(N,1)                                                      INDA281
      NJUNC(N,1)=0                                                      INDA282
      IDEL=0                                                            INDA283
      DO 682 J=1,8                                                      INDA284
      IF(IPOINT(K,J).EQ.0) GO TO 682                                    INDA285
      IF(IPOINT(K,J).NE.NJUNC(N,2)) GO TO 681                           INDA286
      WRITE(N6,168) N,K,NJUNC(N,2)                                      INDA287
  168 FORMAT (8H CHANNEL,I4,8H JOINING,I4,4H AND,I4,38H DELETED DUE TO ZINDA288
     1ERO OR NEGATIVE WIDTH)                                            INDA289
      NCHAN(K,J)=0                                                      INDA290
      IPOINT(K,J)=0                                                     INDA291
      NJUNC(N,2)=0                                                      INDA292
      GO TO 695                                                         INDA293
  681 CONTINUE                                                          INDA294
  682 CONTINUE                                                          INDA295
  683 CONTINUE                                                          INDA296
      K=NJUNC(N,2)                                                      INDA297
      DO 684 J=1,8                                                      INDA298
      IF(IPOINT(K,J).EQ.NJUNC(N,1)) GO TO 687                           INDA299
      IF(IPOINT(K,J).EQ.0) GO TO 685                                    INDA300
  684 CONTINUE                                                          INDA301
  685 CONTINUE                                                          INDA302
      IPOINT(K,J)=NJUNC(N,1)                                            INDA303
      NCHAN(K,J)=N                                                      INDA304
  687 CONTINUE                                                          INDA305
      NUMCH(N)=NJUNC(N,2)+NJUNC(N,1)*1000                               INDA306
      DO 688 J=1,NQPRT                                                  INDA307
      IF(CPRT(J).NE.NUMCH(N)) GO TO 688                                 INDA308
      CPRT(J)=N                                                         INDA309
      GO TO 690                                                         INDA310
  688 CONTINUE                                                          INDA311
  690 CONTINUE                                                          INDA312
      TF=1000.                                                          INDA313
      IF (R(N).GT.-2.) TF=0.75*LEN(N)/SQRT(32.2*(R(N)+2.))              INDA314T
      XMK=BLANK                                                         INDA315
      IF(TF.LT.DELT) XMK=ASTERK                                         INDA316
      IF(ISWCH(2).EQ.1) GO TO 695                                       INDA317
      WRITE(N6,174)  N,LEN(N),B(N),A(N),AK(N),V(N),R(N),(NJUNC(N,K),    INDA318
     1 K=1,2),TF,XMK                                                    INDA319
  174 FORMAT(I5,F11.0,F8.0,-3PF10.0,0PF9.3,F10.2,F13.1,I19,I6,F16.0,1X, INDA320
     1A4)                                                               INDA321
  695 CONTINUE                                                          INDA322
      IF (ISWCH(2).EQ.1) GO TO 698                                      INDA323
      WRITE(N6,182)                                                     INDA324
  182 FORMAT(124H1JUNCTION   INITIAL HEAD   SURFACE AREA    INPUT    OUTINDA325
     1PUT             CHANNELS ENTERING JUNCTION                COORDINAINDA326
     2TES/122H  NUMBER        (FT)       (10**6 SQ FT)   (CFS)     (CFS)INDA327
     3                                                        X      Y/)INDA328
      ATOT=0.                                                           INDA329
      DO 696 J=1,NJ                                                     INDA330
      ATOT=ATOT+AS(J)                                                   INDA331
      WRITE(N6,184) J,HEAD,AS(J),QIN(J),QOU(J),(NCHAN(J,K),K=1,8),      INDA332
     1 X(J),Y(J)                                                        INDA333
  184 FORMAT(I7,F13.2,-6PF15.2,0P2F10.0,I10,7I6,-3PF10.1,F7.1)          INDA334
  696 CONTINUE                                                          INDA335
      WRITE(6,190) ATOT                                                 INDA336
  190 FORMAT(E20.6)                                                     INDA337
  698 CONTINUE                                                          INDA338
      WRITE (N6,192) TITLE                                              INDA339
  192 FORMAT (1H015A4,15A4)                                             INDA340
C                                                                       INDA341
C                                       STORE SYSTEM DATA ON QUALITY    INDA342
C                                       OUTPUT TAPE                     INDA343
C                                                                       INDA344
      WRITE (N20) TITLE,ALPHA,NJ,NC,NQCYC,DELTQ,((NCHAN(J,K),K=1,8),    INDA345
     1 AS(J),J=1,NJ),(LEN(N),(NJUNC(N,K),K=1,2),N=1,NC)                 INDA346
      RETURN                                                            INDA347
      END                                                               INDA348
