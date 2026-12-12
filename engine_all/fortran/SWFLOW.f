      SUBROUTINE SWFLOW                                                 SWFL  1
C                                       HYDRODYNAMICS PROGRAM           SWFL  2
C                                       TIDAL OPTION                    SWFL  3
C                                                                       SWFL  4
C                                       SPECIFICATION STATEMENTS        SWFL  5
C                                                                       SWFL  6
C                                                                       SWFL  7
C                                       CONTROL                         SWFL  8
C                                                                       SWFL  9
      COMMON /CONTR/ N5,N6,N20,N21,  NTCYC,NQCYC,NHCYC,  NT,NQSWRT      SWFL 10
     1,  DELTQ,DELT,TZERO,   ISWCH(10)                                  SWFL 11
C                                                                       SWFL 12
C                                       GENERAL                         SWFL 13
C                                                                       SWFL 14
      COMMON  ALPHA(30),  NJ,NC,   ICYC,KCYC,NCYC,   WIND,WDIR,EVAP     SWFL 15
     1,  PRECP(50),NEXIT                                                SWFL 16
C                                                                       SWFL 17
C                                       JUNCTIONS                       SWFL 18
C                                                                       SWFL 19
      COMMON  H(100),HN(100),HT(100),HBAR(100),HAVE(100)                SWFL 20
     1,  NCHAN(100,8),IPOINT(100,8),AS(100),VOL(100),X(100),Y(100)      SWFL 21
     2,  DEP(100),COF(100),QIN(100),QOU(100),QINST(100)                 SWFL 22
     3,  QINBAR(100),QOUBAR(100)                                        SWFL 23
C                                                                       SWFL 24
C                                       CHANNELS                        SWFL 25
C                                                                       SWFL 26
      COMMON LEN(225),NJUNC(225,2),B(225),R(225),A(225),AT(225),AK(225) SWFL 27
     1,   Q(225),QBAR(225),QAVE(225), V(225),VT(225),VBAR(225)          SWFL 28
     2, FWIND(225),NUMCH(225),NTEMP(8)                                  SWFL 29
     3,NCLOS(225)                                                       SWFL 30
C                                                                       SWFL 31
C                                       PRINTOUT AND PLOTTING           SWFL 32
C                                                                       SWFL 33
      COMMON   NPRT,IPRT,   NHPRT,JPRT(50),PRTH(30,50)                  SWFL 34
     1,  NQPRT,CPRT(50),PRTV(30,50),PRTQ(30,50),  IDUM(12),ICOL(10)     SWFL 35
     2,  LTIME,  NPLT,NPDEL,JPLT(50),HPLT(50)                           SWFL 36
C                                                                       SWFL 37
C                                       STAGE-TIME COEFFICIENTS         SWFL 38
C                                                                       SWFL 39
      COMMON YY(50) ,TT(50) ,AA(10),XX(10),SXX(10,10),SXY(10)           SWFL 40
     1,A1,A2,A3,A4,A5,A6,A7,PERIOD,JGW                                  SWFL 41
C                                                                       SWFL 42
C                                       STORMWATER                      SWFL 43
C                                                                       SWFL 44
      COMMON  TITLE(30),NJSW,QE(20,2),JSW(20)                           SWFL 45
     2, RAIN(100),INTIME(100),INRAIN,JBOUND(20),JJBOUN                  SWFL 46
C                                                                       SWFL 47
C                                       TAPES                           SWFL 48
C                                                                       SWFL 49
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            SWFL 50
      COMMON/ST2/ TITEL2(40)                                            SWFL 51
C                                                                       SWFL 52
      DIMENSION ENDER(2)                                                SWFL 53
      COMMON       QT(20,2),ISW(20)                                     SWFL 54
C                                       TYPE DESIGNATIONS               SWFL 56
C                                                                       SWFL 57
      INTEGER CPRT                                                      SWFL 58
      REAL LEN,INTIME                                                   SWFL 59
      DATA ENDER / 4HENDQ, 4HUANT /                                     SWFL 55
C                                                                       SWFL 60
C                                       INITIALIZATION                  SWFL 61
C                                                                       SWFL 62
      N20 = NSCRAT(1)                                                   SWFL 63
      NEXIT=0                                                           SWFL 64
      DO 205 I=1,100                                                    SWFL 65
      DEP(I)=0.0                                                        SWFL 66
       AS(I)=0.                                                         SWFL 67
      QIN(I)=0.                                                         SWFL 68
      QOU(I)=0.                                                         SWFL 69
      DO 204 J=1,8                                                      SWFL 70
      IPOINT(I,J)=0                                                     SWFL 71
      NCHAN(I,J)=0                                                      SWFL 72
  204 CONTINUE                                                          SWFL 73
  205 CONTINUE                                                          SWFL 74
      DO 210 I=1,225                                                    SWFL 75
      FWIND(I) = 0.0                                                    SWFL 76
      DO 209 J=1,2                                                      SWFL 77
      NJUNC(I,J)=0                                                      SWFL 78
  209 CONTINUE                                                          SWFL 79
  210 CONTINUE                                                          SWFL 80
C                                                                       SWFL 81
C                                       SUBROUTINE INDATA CALLED TO     SWFL 82
C                                       READ INPUT DATA                 SWFL 83
C                                                                       SWFL 84
      CALL INDATA                                                       SWFL 85
C                                                                       SWFL 86
C                                       FURTHER INITIALIZATION          SWFL 87
C                                                                       SWFL 88
      IOUTCT = IOUTCT + 1                                               SWFL 89
      N21=JIN(INCNT)                                                    SWFL 90
      N22 = JOUT(IOUTCT)                                                SWFL 91
      REWIND N22                                                        SWFL 92
      NTINT = 0                                                         SWFL 93
      TT(1) = 0.0                                                       SWFL 94
      TT(2) = 0.0                                                       SWFL 95
      NSTEPS = 0                                                        SWFL 96
      MJSW   = 0                                                        SWFL 97
      NQUAL = 0                                                         SWFL 98
      TDELT = 0                                                         SWFL 99
      WEIR1 = A1
      WEIR2 = A2
      WEIR3 = A3
      IF (NPLT.GT.0) CALL OUTPUT(NTINT)                                 SWFL100
      DO 220 I=1,10                                                     SWFL101
  220 ICOL(I)=I                                                         SWFL102
      DO 222 I=1,20                                                     SWFL103
      ISW(I) = 0                                                        SWFL104
      QT(I,1) = 0.0                                                     SWFL105
      QT(I,2) = 0.0                                                     SWFL106
      QE(I,1) = 0.0                                                     SWFL107
  222 QE(I,2) = 0.0                                                     SWFL108
      TE=0.                                                             SWFL109
      TEP=0.                                                            SWFL110
      DELT2=DELT/2.0                                                    SWFL111
      TZERO=TZERO*3600.0                                                SWFL112
      W=6.2832/(3600.*PERIOD)                                           SWFL113
      EVAP=EVAP/(12.*30.*86400.)                                        SWFL114
      TOLD=0.                                                           SWFL115
      KRAIN=1                                                           SWFL116
      PREC = 0.0                                                        SWFL117
      T=TZERO                                                           SWFL118
  223 DO  224 I = 1,NHPRT                                               SWFL118A
      MJPRT = JPRT(I)                                                   SWFL118B
      PRTH (1,I) = H(MJPRT)                                             SWFL118C
  224 CONTINUE                                                          SWFL118D
      DO  225 I = 1,NQPRT                                               SWFL118E
      MCPRT = CPRT(I)                                                   SWFL118F
      PRTQ(1,I) = Q(MCPRT)                                              SWFL118G
      PRTV(1,I) = V(MCPRT)                                              SWFL118H
  225 CONTINUE                                                          SWFL118I
C                                                                       SWFL119
C                                       READING OF INITIAL HYDROGRAPH   SWFL120
C                                       INFORMATION FROM INTERFACING    SWFL121
C                                                                       SWFL122
      IF(N21.EQ.0) GO TO 230                                            SWFL123
      REWIND N21                                                        SWFL124
      READ (N21)        TITEL2                                          SWFL125
      WRITE (N6,7097)   TITEL2                                          SWFL126
 7097 FORMAT (20A4)                                                     SWFL127
      READ (N21)      NSTEPS,MJSW,NQUAL,TDELT,TZERO,TAREA               SWFL128X
      WRITE (N6,7091) NSTEPS,MJSW,NQUAL,TDELT,TZERO,TAREA               SWFL129X
 7091 FORMAT (3I10,3F10.2)                                              SWFL130X
      READ(N21) (ISW(L),L=1,MJSW)                                       SWFL131
      WRITE(6,7092) (ISW(L),L=1,MJSW)                                   SWFL133
 7092 FORMAT(5I15)                                                      SWFL134
      READ(N21) TT(1),(QT(L,1),L=1,MJSW)                                SWFL135
      WRITE(6,7093) TT(1),(QT(L,1),L=1,MJSW)                            SWFL137
      READ(N21) TT(2),(QT(L,2),L=1,MJSW)                                SWFL138
      WRITE(6,7093) TT(2),(QT(L,2),L=1,MJSW)                            SWFL140
      NINREC=2                                                          SWFL141
      I1=1                                                              SWFL142
      I2=2                                                              SWFL143
      TTP=0.                                                            SWFL144
  230 IF(NJSW.EQ.0) GO TO 235                                           SWFL145
      READ(N5,100) (JSW(L),L=1,NJSW)                                    SWFL146
      READ(N5,104) TE,(QE(L,2),L=1,NJSW)                                SWFL147
      WRITE(N6,102) (JSW(L),L=1,NJSW)                                   SWFL148
      TEP=TE/3600.                                                      SWFL149
      WRITE(N6,106) TEP,(QE(L,2),L=1,NJSW)                              SWFL150
  100 FORMAT (16I5)                                                     SWFL151
  102 FORMAT('1HYDROGRAPH INPUTS TO SYSTEM'//(6X,10I10))                SWFL152
  235 CONTINUE                                                          SWFL153
      TIME=TZERO                                                        SWFL154
C                                                                       SWFL155
C                                       INITIAL TIME-STAGE RELATIONSHIP SWFL156
C                                       COMPUTED                        SWFL157
C                                                                       SWFL158
      IF (ISWCH(1).NE.1) GO TO 236                                      SWFL158A
      H(JGW)=A1+A2*SIN(W*T)+A3*SIN(2.*W*T)+A4*SIN(3.*W*T)               SWFL159
     1         +A5*COS(W*T)+A6*COS(2.*W*T)+A7*COS(3.*W*T)               SWFL160
  236 CONTINUE                                                          SWFL160A
C                                                                       SWFL161
C                                       CHANNEL CONSTANTS COMPUTED      SWFL162
C                                                                       SWFL163
  260 DO 280 N=1,NC                                                     SWFL164
      IF(NJUNC(N,1).LE.0)GO TO 280                                      SWFL165
      AK(N)=32.1739*AK(N)**2/2.208196                                   SWFL166
      NL=NJUNC(N,1)                                                     SWFL167
      NH=NJUNC(N,2)                                                     SWFL168
      R(N)=R(N)+(H(NL)+H(NH))/2.                                        SWFL169
      A(N)=B(N)*R(N)                                                    SWFL170
      IF (WIND.LE.0.0) GO TO 270                                        SWFL171
      FWIND(N)=-WIND**2*COS(WDIR/57.-ATAN2((X(NH)-X(NL)),(Y(NH)-Y(NL))))SWFL172
     1 *8.64E-6                                                         SWFL173
  270 CONTINUE                                                          SWFL174
      AT(N)=A(N)                                                        SWFL175
      QAVE(N)=0.                                                        SWFL176
  280 CONTINUE                                                          SWFL177
C                                                                       SWFL178
C                                       NDDAL VOLUMES COMPUTED          SWFL179
C                                                                       SWFL180
      DO 340 J=1,NJ                                                     SWFL181
      VOL(J)=0.                                                         SWFL182
      IF(AS(J).EQ.0.) GO TO 340                                         SWFL183
      AREA=0.                                                           SWFL184
      VOLUME=0.                                                         SWFL185
      DO 300 K=1,8                                                      SWFL186
      N=NCHAN(J,K)                                                      SWFL187
      IF(N.LE.0) GO TO 300                                              SWFL188
      AREA=AREA+B(N)*LEN(N)                                             SWFL189
      VOLUME=VOLUME+B(N)*LEN(N)*R(N)                                    SWFL190
  300 CONTINUE                                                          SWFL191
  320 DEPTH=VOLUME/AREA                                                 SWFL192
      VOL(J)=DEPTH*AS(J)                                                SWFL193
  340 CONTINUE                                                          SWFL194
C                                                                       SWFL195
C                                       START OF PROGRAM CORE, WITH     SWFL196
C                                       HAJOR HYDRAULID COMPUTATIONS    SWFL197
C                                                                       SWFL198
C                                       START OF DAY DO LOOP, OUTER DO  SWFL199
C                                       LOOP OF 3 NESTED DO LOOPS       SWFL200
C                                                                       SWFL201
      DO 1300 NT=1,NTCYC                                                SWFL202
      IF(NT.LT.NQSWRT) GO TO 350                                        SWFL203
      REWIND N22                                                        SWFL204
      DO 345 J=1,NPLT                                                   SWFL205
      I=IABS(JPLT(J))                                                   SWFL206
  345 HPLT(J)=H(I)                                                      SWFL207
      HOUR=TZERO/3600.                                                  SWFL208
      WRITE(N22) HOUR,(HPLT(J),J=1,NPLT)                                SWFL209
      NPTOT=1                                                           SWFL210
  350 CONTINUE                                                          SWFL211
      LTIME = 1                                                         SWFL212
C                                                                       SWFL213
C                                       START OF QUALITY DO LOOP        SWFL214
C                                                                       SWFL215
      DO 1240 NQ=1,NQCYC                                                SWFL216
C                                                                       SWFL217
C                                       INITIALIZATION OF ARRAYS USED   SWFL218
C                                       FOR HYDRAULIC OUTPUT TO BE USED SWFL219
C                                       BY THE SWQUAL SUBROUTINE        SWFL220
C                                                                       SWFL221
      IF (NT.LT.NQSWRT) GO TO 380                                       SWFL222
      DO 360 N=1,NC                                                     SWFL223
      VBAR(N)=0.                                                        SWFL224
  360 QBAR(N)=0.                                                        SWFL225
      DO 370 J=1,NJ                                                     SWFL226
      HBAR(J)=0.                                                        SWFL227
      QINBAR(J)=0.                                                      SWFL228
      QOUBAR(J)=0.                                                      SWFL229
  370 CONTINUE                                                          SWFL230
  380 CONTINUE                                                          SWFL231
C                                                                       SWFL232
C                                       START OF HYDRAULIC DO LOOP,     SWFL233
C                                       INNERMOST DO LOOP OF 3 NESTED   SWFL234
C                                       DO LOOPS                        SWFL235
C                                                                       SWFL236
      DO 1040 NHH=1,NHCYC                                               SWFL237
      IF(NT.LE.NQSWRT) GO TO 520                                        SWFL238
      TIME=TIME+DELT                                                    SWFL239
C                                                                       SWFL240
C                                       PRECIPITATION COMPUTATIONS FOR  SWFL241
C                                       EACH TIME STEP                  SWFL242
C                                                                       SWFL243
      PREC=0.                                                           SWFL244
  390 IF(KRAIN-INRAIN) 395,410,410                                      SWFL245
  395 IF(TIME-INTIME(KRAIN+1)) 405,400,400                              SWFL246
  400 PREC=PREC+RAIN(KRAIN)*(INTIME(KRAIN+1)-TOLD)/(12.*3600.)          SWFL247
      KRAIN=KRAIN+1                                                     SWFL248
      TOLD=INTIME(KRAIN)                                                SWFL249
      GO TO 390                                                         SWFL250
  405 PREC=(PREC+RAIN(KRAIN)*(TIME-TOLD)/(12.*3600.))/DELT              SWFL251
      TOLD=TIME                                                         SWFL252
  410 CONTINUE                                                          SWFL253
      IF(N21.EQ.0) GO TO 445                                            SWFL254
      DO 418 L=1,MJSW                                                   SWFL255
      J=ISW(L)                                                          SWFL256
  418 QIN(J)=QINST(J)*DELT                                              SWFL257
  420 IF(TIME-TT(I2)) 435,425,425                                       SWFL258
  425 DO 430 L=1,MJSW                                                   SWFL259
      J=ISW(L)                                                          SWFL260
  430 QIN(J)=QIN(J)+QT(L,I1)*(TT(I2)-TTP)                               SWFL261
      TTP=TT(I2)                                                        SWFL262
      ITEMP=I2                                                          SWFL263
      I2=I1                                                             SWFL264
      I1=ITEMP                                                          SWFL265
      IF(NINREC-NSTEPS) 431,432,432                                     SWFL266
  431 READ(N21) TT(I2),(QT(L,I2),L=1,MJSW)                              SWFL267
      NINREC=NINREC+1                                                   SWFL269
 7093 FORMAT(F10.1,6F15.2)                                              SWFL270
      WRITE(6,7094) TT(I2),(QT(L,I2),L=1,MJSW)   ,NINREC                SWFL271
 7094 FORMAT(F10.1,F10.1,I10)                                           SWFL272
      GO TO 420                                                         SWFL273
  432 TT(I2)=1000000.                                                   SWFL274
      DO 433 L=1,MJSW                                                   SWFL275
  433 QT(L,I2)=0.                                                       SWFL276
      GO TO 420                                                         SWFL277
  435 DO 440 L=1,MJSW                                                   SWFL278
      J=ISW(L)                                                          SWFL279
  440 QIN(J)=(QIN(J)+QT(L,I1)*(TIME-TTP))/DELT                          SWFL280
      TTP=TIME                                                          SWFL281
  445 CONTINUE                                                          SWFL282
      IF(NJSW.EQ.0) GO TO 520                                           SWFL283
C                                                                       SWFL284
C                                       READ HYDROGRAPH INPUT OR AVERAGESWFL285
C                                       OR INTERPOLATE FOR TIME STE     SWFL286
C                                                                       SWFL287
      IF(TIME.LE.TE) GO TO 480                                          SWFL288
      TEO=TE                                                            SWFL289
      DO 460 L=1,NJSW                                                   SWFL290
  460 QE(L,1)=QE(L,2)                                                   SWFL291
C                                                                       SWFL292
C                                       READ HYDROGRAPHS                SWFL293
C                                                                       SWFL294
      READ (N5,104) TE,(QE(JJ,2),JJ=1,NJSW)                             SWFL295
  104 FORMAT (8F10.0)                                                   SWFL296
  470 CONTINUE                                                          SWFL297
      TEP=TE/3600.                                                      SWFL298
      WRITE(N6,106) TEP,(QE(L,2),L=1,NJSW)                              SWFL299
  106 FORMAT(' 'F7.2,10F10.1/(8X,10F10.1))                              SWFL300
C                                                                       SWFL301
C                                       INTERPOLATE HYDROGRAPH          SWFL302
C                                                                       SWFL303
  480 DO 500 L=1,NJSW                                                   SWFL304
      J=JSW(L)                                                          SWFL305
      SLOPE=(QE(L,2)-QE(L,1))/(TE-TEO)                                  SWFL306
  500 QIN(J)=QINST(J)+QE(L,1)+SLOPE*(TIME-TEO)                          SWFL307
  520 CONTINUE                                                          SWFL308
C                                                                       SWFL309
C                                       INITIALIZATION                  SWFL310
C                                                                       SWFL311
      T2=T+DELT2                                                        SWFL312
      T=T+DELT                                                          SWFL313
      DO 525 N=1,NC                                                     SWFL314
      NCLOS(N)=0                                                        SWFL315
      DO 525 M=1,2                                                      SWFL316
  525 NJUNC(N,M)=IABS(NJUNC(N,M))                                       SWFL317
      DO 530 J=1,NJ                                                     SWFL318
      AS(J)=ABS(AS(J))                                                  SWFL319
      DO 530 K=1,8                                                      SWFL320
  530 NCHAN(J,K)=IABS(NCHAN(J,K))                                       SWFL321
      NTIMS=0                                                           SWFL322
C                                                                       SWFL323
C                                       COMPUTATIONS OF VELOCITIES AT   SWFL324
C                                       HALF TIME STEP, AND FLOWS AT    SWFL325
C                                       QUARTER TIME STEP               SWFL326
C                                                                       SWFL327
  540 CONTINUE                                                          SWFL328
      NDRY=0                                                            SWFL329
      NTIMS=NTIMS+1                                                     SWFL330
      DO 580 N=1,NC                                                     SWFL331
      IF(NJUNC(N,1).LE.0)GO TO 580                                      SWFL332
C                                                                       SWFL333
C                                       DRY CHANNEL CHECK (UNDER 0.1 FT)SWFL334
C                                                                       SWFL335
      IF(R(N).GT.0.1) GO TO 560                                         SWFL336
      VT(N)=0.0                                                         SWFL337
      Q(N)=0.0                                                          SWFL338
      GO TO 580                                                         SWFL339
  560 CONTINUE                                                          SWFL340
      NL=NJUNC(N,1)                                                     SWFL341
      NH=NJUNC(N,2)                                                     SWFL342
      DELV2=V(N)*(1.-AT(N)/A(N))                                        SWFL343
     1 +DELT2*((V(N)**2*B(N)/A(N))-32.1739)*(H(NH)-H(NL))/LEN(N)        SWFL344
     2+FWIND(N)/R(N)*DELT2                                              SWFL345
      V2=V(N)+DELV2                                                     SWFL346
      TEMP=DELT2*AK(N)/R(N)**1.3333333                                  SWFL347
      DELV1=0.5*((1./TEMP+2.*ABS(V2))-                                  SWFL348
     1SQRT((1./TEMP+ABS(2.*V2))**2-4.*V2**2))                           SWFL349
      DELV1=-SIGN(DELV1,V2)                                             SWFL350
      VT(N)=V(N)+DELV1+DELV2                                            SWFL351
      Q(N)=VT(N)*A(N)                                                   SWFL352
  580 CONTINUE                                                          SWFL353
C                                                                       SWFL354
C                                       COMPUTATION OF NODAL STAGE AT   SWFL355
C                                       HALF TIME STEP                  SWFL356
C                                                                       SWFL357
      DO 660 J=1,NJ                                                     SWFL358
      SUMQ=0.                                                           SWFL359
      DO 620 K=1,8                                                      SWFL360
      IF(NCHAN(J,K).LE.0) GO TO 620                                     SWFL361
      N=NCHAN(J,K)                                                      SWFL362
      IF(J.NE.NJUNC(N,1))GO TO 600                                      SWFL363
      SUMQ=SUMQ+Q(N)                                                    SWFL364
      GO TO 620                                                         SWFL365
  600 SUMQ=SUMQ-Q(N)                                                    SWFL366
  620 CONTINUE                                                          SWFL367
                                                                        SWFL368
  640 IF(AS(J).LE.0.) GO TO 660                                         SWFL369
      SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL370
      IF (J.EQ.JGW.AND.ISWCH(1).NE.1) GO TO 650                         SWFL370T
      HT(J)=H(J)-DELT2*SUMQ/AS(J)                                       SWFL371
      IF(HT(J)+DEP(J).GT.0.) GO TO 660                                  SWFL372
      HT(J)=-DEP(J)                                                     SWFL373
      VOL(J)=0.                                                         SWFL374
      AS(J)=-AS(J)                                                      SWFL375
      DO 645 K=1,8                                                      SWFL376
      NX=NCHAN(J,K)                                                     SWFL377
      IF(NX.LE.0) GO TO 645                                             SWFL378
      NCLOS(NX)=1                                                       SWFL379
  645 CONTINUE                                                          SWFL380
      NDRY=NDRY+1                                                       SWFL381
      GO TO 660
  650 CONTINUE
      DELHH=0.
      DO 655 ICT=1,3
      DELHH=DELT2/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)
  655 CONTINUE
      HT(J)=H(J)+DELHH
  660 CONTINUE                                                          SWFL382
      IF(NDRY.EQ.0) GO TO 675                                           SWFL383
      IF(NTIMS.GT.2) GO TO 675                                          SWFL384
      DO 670 N=1,NC                                                     SWFL385
      IF(NJUNC(N,1).LE.0) GO TO 670                                     SWFL386
      IF(NCLOS(N).NE.1) GO TO 670                                       SWFL387
      Q(N)=0.                                                           SWFL388
      V(N)=0.                                                           SWFL389
      DO 668 I=1,2                                                      SWFL390
      II=NJUNC(N,I)                                                     SWFL391
      DO 664 J=1,8                                                      SWFL392
      IF(NCHAN(II,J).EQ.N) GO TO 666                                    SWFL393
  664 CONTINUE                                                          SWFL394
      GO TO 668                                                         SWFL395
  666 NCHAN(II,J)=-N                                                    SWFL396
  668 NJUNC(N,I)=-II                                                    SWFL397T
  670 CONTINUE                                                          SWFL398
      GO TO 540                                                         SWFL399
  675 CONTINUE                                                          SWFL400
C                                                                       SWFL401
C                                       BOUNDARY STAGE CONDITION AT     SWFL402
C                                       HALF TIME STEP                  SWFL403
C                                                                       SWFL404
      IF (ISWCH(1).NE.1) GO TO 676                                      SWFL404T
      HT(JGW)=A1+A2*SIN(W*T2)+A3*SIN(2.*W*T2)+A4*SIN(3.*W*T2)           SWFL405
     1          +A5*COS(W*T2)+A6*COS(2.*W*T2)+A7*COS(3.*W*T2)           SWFL406
  676 CONTINUE                                                          SWFL406T
C                                                                       SWFL407
C                                       COMPUTATION OF CHANNEL CROSS-   SWFL408
C                                       SECTIONAL AREAS AT HALF TIME    SWFL409
C                                       STEP, FLOWS AT HALF TIME STEP,  SWFL410
C                                       AND VELOCITIES AT FULL TIME STEPSWFL411
C                                                                       SWFL412
      DO 740 N=1,NC                                                     SWFL413
      IF(NJUNC(N,1).LE.0)GO TO 740                                      SWFL414
      NL=NJUNC(N,1)                                                     SWFL415
      NH=NJUNC(N,2)                                                     SWFL416
      DELH=0.5*(HT(NH)-H(NH)+HT(NL)-H(NL))                              SWFL417
      RNT=R(N)+DELH                                                     SWFL418
      AT(N)=A(N)+B(N)*DELH                                              SWFL419
C                                                                       SWFL420
C                                       DRY CHANNEL CHECK (UNDER 0.1 FT)SWFL421
C                                                                       SWFL422
      IF(RNT.GT.0.1) GO TO 680                                          SWFL423
      V(N)=0.                                                           SWFL424
      Q(N)=0.                                                           SWFL425
      GO TO 700                                                         SWFL426
  680 CONTINUE                                                          SWFL427
      DELV2=2.*VT(N)*(1.-A(N)/AT(N))                                    SWFL428
     1 +DELT*((VT(N)**2*B(N)/AT(N))-32.1739)*(HT(NH)-HT(NL))/LEN(N)     SWFL429
     1+FWIND(N)/RNT*DELT                                                SWFL430
      V2= V(N)+DELV2                                                    SWFL431
      TEMP=DELT*AK(N)/RNT**1.3333333                                    SWFL432
      DELV1=0.5*((1./TEMP+2.*ABS(V2))-                                  SWFL433
     1SQRT((1./TEMP+2.*ABS(V2))**2-4.*V2**2))                           SWFL434
      DELV1=-SIGN(DELV1,V2)                                             SWFL435
      V(N)=V(N)+DELV1+DELV2                                             SWFL436
      Q(N)=0.5*(Q(N)+V(N)*AT(N))                                        SWFL437
  700 CONTINUE                                                          SWFL438
C                                                                       SWFL439
C                                       CHANNEL FLOWS SUMMED            SWFL440
C                                                                       SWFL441
      IF (NT.LT.NQSWRT) GO TO 720                                       SWFL442
      QBAR(N)=QBAR(N)+Q(N)                                              SWFL443
      VBAR(N)=VBAR(N)+V(N)                                              SWFL444
  720 CONTINUE                                                          SWFL445
C                                                                       SWFL446
C                                       EXCESSIVE VELOCITY CHECK        SWFL447
C                                                                       SWFL448
      IF(ABS(V(N)).LE.20.0)GO TO 740                                    SWFL449
      WRITE(6,108) NT,NQ,NHH,R(N),V(N),N                                SWFL450
  108 FORMAT('0 V OVER 20 FPS, TIDAL CYCLE',I4,' QUAL CYCLE',I4,' HYDRO SWFL451
     1CYCLE',I4,' DEPTH',E10.4,'   V',E10.4,' CHANNEL',I5)              SWFL452
      NEXIT=1                                                           SWFL453
  740 CONTINUE                                                          SWFL454
      IF (NEXIT.EQ.1) GO TO 1260                                        SWFL455
C                                                                       SWFL456
C                                       COMPUTATION OF NDDAL STAGE AND  SWFL457
C                                       VOLUME AT FULL TIME STEP        SWFL458
C                                                                       SWFL459
  760 DO 900 J=1,NJ                                                     SWFL460
      SUMQ=0.                                                           SWFL461
      HN(J)=-DEP(J)                                                     SWFL462
      IF(AS(J).LE.0.) GO TO 900                                         SWFL463
      DO 800 K=1,8                                                      SWFL464
      IF(NCHAN(J,K).LE.0) GO TO 800                                     SWFL465
      N=NCHAN(J,K)                                                      SWFL466
      IF(J.NE.NJUNC(N,1))GO TO 780                                      SWFL467
      SUMQ=SUMQ+Q(N)                                                    SWFL468
      GO TO 800                                                         SWFL469
  780 SUMQ=SUMQ-Q(N)                                                    SWFL470
  800 CONTINUE                                                          SWFL471
      IF(J.NE.JGW) GO TO 820                                            SWFL472
      IF (ISWCH(1).NE.1) GO TO 802                                      SWFL472T
      HN(JGW)=A1+A2*SIN(W*T)+A3*SIN(2.*W*T)+A4*SIN(3.*W*T)              SWFL473
     1          +A5*COS(W*T)+A6*COS(2.*W*T)+A7*COS(3.*W*T)              SWFL474
      GO TO 814                                                         SWFL474T
  802 CONTINUE                                                          SWFL474A
      DELHH=DELHH*2.                                                    SWFL474B
      DO 808 ICT=1,3                                                    SWFL474C
      DELHH=DELT/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)     SWFL474D
  808 CONTINUE                                                          SWFL474E
      HN(J)=H(J)+DELHH                                                  SWFL474F
  814 CONTINUE                                                          SWFL474G
      DVOL=(HN(JGW)-H(JGW))*AS(JGW)                                     SWFL475
      QOU(JGW)=0.                                                       SWFL476
      QIN(JGW)=(DVOL/DELT)+SUMQ                                         SWFL477
      IF (QIN(JGW).GT.0.) GO TO 815                                     SWFL478
      QOU(JGW)=-QIN(JGW)                                                SWFL479
      QIN(JGW)=0.                                                       SWFL480
  815 VOL(JGW)=VOL(JGW)+DVOL                                            SWFL481
      GO TO 825                                                         SWFL482
C                                                                       SWFL483
C                                       COMPUTATION OF 'ORDINARY' NODES SWFL484
C                                       VOLUME AND STAGE                SWFL485
C                                                                       SWFL486
  820 SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ                         SWFL487
      HN(J)=H(J)-DELT*SUMQ/AS(J)                                        SWFL488
      VOL(J)=VOL(J)-DELT*SUMQ                                           SWFL489
C                                                                       SWFL490
  825 CONTINUE                                                          SWFL491
  900 CONTINUE                                                          SWFL492
C                                                                       SWFL493
C                                       NODAL VOLUMES AND FLOWS SUMMED  SWFL494
C                                                                       SWFL495
      IF (NT.LT.NQSWRT) GO TO 940                                       SWFL496
      DO 920 J=1,NJ                                                     SWFL497
      HBAR(J)=HBAR(J)+HN(J)                                             SWFL498
      QINBAR(J)=QINBAR(J)+QIN(J)                                        SWFL499
      QOUBAR(J)=QOUBAR(J)+QOU(J)                                        SWFL500
  920 CONTINUE                                                          SWFL501
  940 CONTINUE                                                          SWFL502
C                                                                       SWFL503
C                                       FULL TIME STEP COMPUTATION OF   SWFL504
C                                       HYDRAULIC RADIUS AND CHANNEL    SWFL505
C                                       CROSS-SECTIONAL AREAS           SWFL506
C                                                                       SWFL507
  960 DO 980 N=1,NC                                                     SWFL508
      IF(NJUNC(N,1).EQ.0) GO TO 980                                     SWFL509
      NL=IABS(NJUNC(N,1))                                               SWFL510
      NH=IABS(NJUNC(N,2))                                               SWFL511
      DELH=0.5*(HN(NH)-H(NH)+HN(NL)-H(NL))                              SWFL512
      R(N)=R(N)+DELH                                                    SWFL513
      A(N)=A(N)+B(N)*DELH                                               SWFL514
  980 CONTINUE                                                          SWFL515
C                                                                       SWFL516
C                                       NDDAL STAGE ARRAYS SHIFTED      SWFL517
C                                                                       SWFL518
 1000 DO 1020 J=1,NJ                                                    SWFL519
 1020 H(J)=HN(J)                                                        SWFL520
      IF(NT.LT.NQSWRT) GO TO 1040                                       SWFL521
      IF(NPTOT.NE.NPDEL) GO TO 1030                                     SWFL522
      DO 1025 J=1,NPLT                                                  SWFL523
      I=IABS(JPLT(J))                                                   SWFL524
 1025 HPLT(J)=H(I)                                                      SWFL525
      HOUR=HOUR+DELT/3600.*NPDEL                                        SWFL526
      WRITE(N22) HOUR,(HPLT(J),J=1,NPLT)                                SWFL527
      NPTOT=0                                                           SWFL528
 1030 NPTOT=NPTOT+1                                                     SWFL529
C                                                                       SWFL530
C                                       END OF HYDRAULIC OR INNER DO    SWFL531
C                                       LOOP                            SWFL532
C                                                                       SWFL533
 1040 CONTINUE                                                          SWFL534
C                                                                       SWFL535
C                                       AVERAGING OF FLOWS AND          SWFL536
C                                       VELOCITIES                      SWFL537
C                                                                       SWFL538
      IF (NT.LT.NQSWRT) GO TO 1100                                      SWFL539
      DO 1060 N=1,NC                                                    SWFL540
      IF(NJUNC(N,1).LE.0) GO TO 1060                                    SWFL541
      QBAR(N)=QBAR(N)/FLOAT(NHCYC)                                      SWFL542
      VBAR(N)=VBAR(N)/FLOAT(NHCYC)                                      SWFL543
      QAVE(N)=QAVE(N)+QBAR(N)/FLOAT(NQCYC)                              SWFL544
 1060 CONTINUE                                                          SWFL545
      DO 1080 J=1,NJ                                                    SWFL546
      QINBAR(J)=QINBAR(J)/FLOAT(NHCYC)                                  SWFL547
      QOUBAR(J)=QOUBAR(J)/FLOAT(NHCYC)                                  SWFL548
      HBAR(J)=HBAR(J)/FLOAT(NHCYC)                                      SWFL549
      IF(QINBAR(J).EQ.0.) GOTO 1080                                     SWFL550
      IF(QOUBAR(J).EQ.0.) GOTO 1080                                     SWFL551
      QINBAR(J)=QINBAR(J)-QOUBAR(J)                                     SWFL552
      QOUBAR(J)=0.                                                      SWFL553
      IF(QINBAR(J).GT.0.) GO TO 1080                                    SWFL554
      QOUBAR(J)=-QINBAR(J)                                              SWFL555
      QINBAR(J)=0.                                                      SWFL556
 1080 CONTINUE                                                          SWFL557
C                                                                       SWFL558
C                                       WRITE HYDRAULIC INFORMATION FOR SWFL559
C                                       USE IN QUALITY PROGRAM          SWFL560
C                                                                       SWFL561
      WRITE(N20) NQ,(QBAR(N),VBAR(N),N=1,NC),                           SWFL562
     1 (VOL(J),QINBAR(J),QOUBAR(J),J=1,NJ)                              SWFL563
C                                                                       SWFL564
C                                       STORE OUTPUT FOR SUBSEQUENT     SWFL565
C                                       PRINTOUT                        SWFL566
C                                                                       SWFL567
 1100 IF (NT.EQ.(NQSWRT-1).AND.NQ.EQ.NQCYC) GO TO 1120                  SWFL568
      GO TO 1180                                                        SWFL569
 1120 DO 1140 I = 1,NHPRT                                               SWFL570
      MJPRT = JPRT(I)                                                   SWFL571
      PRTH (1,I) = H(MJPRT)                                             SWFL572
 1140 CONTINUE                                                          SWFL573
      DO 1160 I = 1,NQPRT                                               SWFL574
      MCPRT = CPRT(I)                                                   SWFL575
      PRTQ(1,I) = Q(MCPRT)                                              SWFL576
      PRTV(1,I) = V(MCPRT)                                              SWFL577
 1160 CONTINUE                                                          SWFL578
      GO TO 1240                                                        SWFL579
 1180 IF(NT.LT.NQSWRT) GO TO 1240                                       SWFL580
      LTIME = LTIME + 1                                                 SWFL581
C                                                                       SWFL582
C                                       STORE STAGE INFORMATION         SWFL583
C                                                                       SWFL584
      DO 1200 I=1,NHPRT                                                 SWFL585
      MJPRT=JPRT(I)                                                     SWFL586
 1200 PRTH(LTIME,I)=H(MJPRT)                                            SWFL587
C                                                                       SWFL588
C                                       STORE FLOWS AND VELOCITIES      SWFL589
C                                                                       SWFL590
      DO 1220 I=1,NQPRT                                                 SWFL591
      MCPRT=CPRT(I)                                                     SWFL592
      PRTQ(LTIME,I)=Q(MCPRT)                                            SWFL593
 1220 PRTV(LTIME,I)=V(MCPRT)                                            SWFL594
C                                                                       SWFL595
C                                       END DF QUALITY DD LOOP          SWFL596
C                                                                       SWFL597
 1240 CONTINUE                                                          SWFL598
      IF(ISWCH(1).NE.1) GO TO 1280                                      SWFL599
      IF (NT.NE.NQSWRT) GO TO 1280                                      SWFL600
 1260 CONTINUE                                                          SWFL601
 1280 CONTINUE                                                          SWFL602
C                                                                       SWFL603
C                                       SUBROUTINE PRTOUT CALLED FOR    SWFL604
C                                       HYDRAULIC INFORMATION PRINTOUT  SWFL605
C                                       FOR A ONE DAY CYCLE             SWFL606
C                                                                       SWFL607
      IF (NT.LT.NQSWRT) GO TO 1300                                      SWFL608
      CALL PRTOUT                                                       SWFL609
C                                                                       SWFL610
C                                       END OF SUBROUTINE SWFLOW        SWFL611
C                                                                       SWFL612
 1300 CONTINUE                                                          SWFL613
      END FILE N20                                                      SWFL614
      REWIND N20                                                        SWFL615
 1320 CONTINUE                                                          SWFL616
      MCOUNT = 0                                                        SWFL617
 1340 READ (N5,110) FINAL,CARD                                          SWFL618
  110 FORMAT (2A4)                                                      SWFL619
      IF (FINAL.EQ.ENDER(1)) GO TO 1360                                 SWFL620
      MCOUNT = MCOUNT + 1                                               SWFL621
      IF (MCOUNT.GT.30) GO TO 1380                                      SWFL622
      GO TO 1340                                                        SWFL623
 1360 IF (CARD.EQ.ENDER(2)) GO TO 1400                                  SWFL624
      MCOUNT = MCOUNT + 1                                               SWFL625
      IF (MCOUNT.GT.30) GO TO 1380                                      SWFL626
      GO TO 1340                                                        SWFL627
 1380 WRITE (N6,112)                                                    SWFL628
  112 FORMAT (62H0QUALITY PROGRAM HAS READ MORE THAN 30 CARDS AFTER COMPSWFL629
     1PLETION)                                                          SWFL630
      STOP 4444                                                         SWFL631X
 1400 WRITE (N6,114)                                                    SWFL632
  114 FORMAT (33H0COMPLETION OF RECEIVING QUANTITY)                     SWFL633
 1420 CONTINUE                                                          SWFL634
C                                                                       SWFL635
C                                       RETURN TO SUBROUTINE RECEIV     SWFL636
C                                                                       SWFL637
      RETURN                                                            SWFL638
      END                                                               SWFL639
