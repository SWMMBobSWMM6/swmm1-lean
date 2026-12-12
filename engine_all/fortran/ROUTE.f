      SUBROUTINE ROUTE(NITER)                                           ROUT  1
C     ROUTING SUBPROGRAM FOR FLOW THROUGH SEWER ELEMENTS.               ROUT  2
C     IN PROGRAM, ALPHA REPRESENTS NORMALIZED AREA, A/AFULL.            ROUT  3
C     IN PROGRAM, PSI AND PS REPRESENT NORMALIZED FLOW, Q/QFULL.        ROUT  4
      DIMENSION QI(160),QO(160),SURGE1(160),SURGE2(160),WELL1(160),     ROUT  5
     1 WELL2(160),PUMP(160),G(400),QO1(160),QO2(160)                    ROUT  6
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         ROUT  7
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            ROUT  8
     2              DNORM(15,51),AFACT(15),RFACT(15)                    ROUT  9
      COMMON/NAMES/ NAME(4,25),GNO,YES,BLANK                            ROUT 10
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      ROUT 11
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     ROUT 12
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   ROUT 13
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  ROUT 14
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           ROUT 15
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    ROUT 16
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    ROUT 17
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              ROUT 18
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       ROUT 19
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               ROUT 20
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     ROUT 21X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),ROUT 22
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),ROUT 23
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   ROUT 24X
     *  DUMSTR(11),DUMDEP(11),                                          ROUT 25
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  ROUT 26
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      ROUT 27X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               ROUT 28
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 ROUT 29
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  ROUT 30
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   ROUT 31
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        ROUT 32X
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     ROUT 33
      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) ROUT 34
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    ROUT 35
      EQUIVALENCE (WELL1(1),SLOPE(1)),(WELL2(1),ROUGH(1))               ROUT 36
      DATA WT/0.55/,WD/0.55/                                            ROUT 37
C     USE GENERALIZED WEIGHTS OF TIME AND SPACE DERIVATIVES OF          ROUT 38
C     CONTINUITY EQUATION.                                              ROUT 39
C     WT=WEIGHT ON TIME DERIVATIVE.                                     ROUT 40
C     WD=WEIGHT ON SPATIAL DERIVATIVE.                                  ROUT 41
C     THESE CONSTANTS APPEAR IN DEFINITIONS OF C1(M) AND C2.            ROUT 42
C     NOTE, WT=WD=0.5 CORRESPOND TO ORIGINAL VERSION OF TRANSPORT MODEL.ROUT 43
C     WT=WD=0.55 APPEAR TO GIVE BEST ATTENUATION OF HYDROGRAPHS.        ROUT 44
      NT = NTYPE(M)                                                     ROUT 45
C     M = ELEMENT NUMBER                                                ROUT 46
C     KLASS(NT)=1 FOR CONDUIT WITH FUNCTIONAL Q-A RELATIONSHIP.         ROUT 47
C     KLASS(NT)=2 FOR CONDUIT WITH TABULAR Q-A RELATIONSHIP.            ROUT 48
C     KLASS(NT)=3 FOR ELEMENT OTHER THAN CONDUIT.                       ROUT 49
      K = KLASS(NT)                                                     ROUT 50
      GO TO (5,5,200), K                                                ROUT 51
C     COMPUTE TOTAL HEAD SLOPE AND ASSOCIATED PARAMETERS.               ROUT 52
C     KFULL=1 IF CONDUIT IS FULL AT UPSTREAM END.                       ROUT 53
C     KFULL=2 IF CONDUIT IS NOT FULL AT UPSTREAM END.                   ROUT 54
    5 IF (KFULL.EQ.1) GO TO 10                                          ROUT 55
      IF (SCF(M).EQ.GNO) GO TO 6                                        ROUT 56
C     NO ITERATIONS REQUIRED FOR CONDUITS WITH SUPER-CRITICAL FLOW.     ROUT 57
      ITER = 0                                                          ROUT 58
      GO TO (20,100), K                                                 ROUT 59
    6 IF(ITER.GT.NITER) GO TO 7                                         ROUT 60
      QOLD=QFULL(M)                                                     ROUT 61
      A1 = A(M,1,1)/AFULL(M)                                            ROUT 62
      A2 = A(M,2,1)/AFULL(M)                                            ROUT 63
      DV =  (VEL(Q(M,1,1),A(M,1,1))**2- VEL(Q(M,2,1),A(M,2,1))**2)/     ROUT 64
     1DIST(M)/64.4                                                      ROUT 65
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 66
      GO TO 9                                                           ROUT 67
    7 A1 = A(M,1,2)/AFULL(M)                                            ROUT 68
      A2 = A(M,2,2)/AFULL(M)                                            ROUT 69
      DV =  (VEL(Q(M,1,2),A(M,1,2))**2- VEL(Q(M,2,2),A(M,2,2))**2)/     ROUT 70
     1DIST(M)/64.4                                                      ROUT 71
      WSLOPE = SLOPE(M)+P2(M)*(DEPTH(A1)-DEPTH(A2))+DV                  ROUT 72
    9 IF (WSLOPE.LT.SLOPE(M)) WSLOPE = SLOPE(M)                         ROUT 73
    8 QFULL(M) = P1(M)*SQRT(WSLOPE)                                     ROUT 74
      DELQ=ABS(QFULL(M)-QOLD)                                           ROUT 75
      IF(DELQ.LT..00002*QFULL(M)) ITER=0                                ROUT 76
      QFULL(M)=QOLD+(QFULL(M)-QOLD)/2.                                  ROUT 77
      QOLD=QFULL(M)                                                     ROUT 78
      IF (ITER-NITER.GE.NITER-1) ITER=0                                 ROUT 79
   10 C1(M) = AFULL(M)/QFULL(M)*DXDT(M)*WT/WD                           ROUT 80
      QMAX(M) = P4(M)*QFULL(M)                                          ROUT 81
      GO TO (20,100), K                                                 ROUT 82
C     ROUTINE FOR CONDUIT WITH FUNCTIONAL Q-A RELATIONSHIP.             ROUT 83
C     FIND NEW UPSTREAM AREA.                                           ROUT 84
   20 GO TO (25,30), KFULL                                              ROUT 85
   25 A(M,1,2)=AFULL(M)                                                 ROUT 86
      GO TO 40                                                          ROUT 87
   30 C2 = -Q(M,1,2)/QFULL(M)                                           ROUT 88
      ALPHA = A(M,1,1)/AFULL(M)                                         ROUT 89
      CALL NEWTON(ALPHA,PS,0.0,C2,KFLAG)                                ROUT 90
      IF (KFLAG.NE.2) GO TO 35                                          ROUT 91
      WRITE (6,910) TIME,N,NOE(M),A(M,1,1)                              ROUT 92
      ALPHA = A(M,1,1)/AFULL(M)                                         ROUT 93
   35 A(M,1,2) = ALPHA*AFULL(M)                                         ROUT 94
C     ASSIGN VALUES TO CONSTANTS AND SOLVE FOR DOWNSTREAM Q AND A.      ROUT 95
   40 C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT 96
      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT 97
      C2 = C2/QFULL(M)/WD                                               ROUT 98
      ALPHA = A(M,2,1)/AFULL(M)                                         ROUT 99
      CALL NEWTON(ALPHA,PS,C1(M),C2,KFLAG)                              ROUT100
      GO TO (45,50),KFLAG                                               ROUT101
C     DOWNSTREAM Q AND A MAY NOW BE CALCULATED.                         ROUT102
   45 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT103
      Q(M,2,2) = PS*QFULL(M)                                            ROUT104
      RETURN                                                            ROUT105
C     DETERMINE REASON FOR NON-CONVERGENCE.                             ROUT106
C     THEN USE DEFAULT OPTIONS TO DETERMINE Q AND A.                    ROUT107
   50 IF(NPRINT.LT.1) GO TO 52                                          ROUT108
      WRITE (6,900)                                                     ROUT109
      WRITE(6,901) TIME,M,QFULL(M),AFULL(M),DXDT(M),Q(M,1,1),Q(M,1,2),  ROUT110
     1Q(M,2,1),A(M,1,1),A(M,1,2),A(M,2,1),ALPHA                         ROUT111
C     SEE IF LINE-C1*ALPHA-C2 INTERSECTS Q-A CURVE.                     ROUT112
   52 IF ((-C1(M)*ALFMAX(NT)-C2).GT.P4(M)) GO TO 60                     ROUT113
      IF(C2.GT.0) GO TO 65                                              ROUT114
C     REASON FOR NON-CONVERGENCE UNDETERMINED.                          ROUT115
C     LET NEW Q AND A EQUAL VALUES AT PREVIOUS TIME STEP.               ROUT116
      IF (NPRINT.GE.1) WRITE (6,902)                                    ROUT117
      A(M,2,2) = A(M,2,1)                                               ROUT118
      Q(M,2,2) = Q(M,2,1)                                               ROUT119
      RETURN                                                            ROUT120
C     CONTINUITY EQUATION TRIES TO FORCE Q.GT.QMAX.                     ROUT121
C     LET DOWNSTREAM FLOW BE QFULL UNLESS UPSTREAM Q IS GT QFULL.       ROUT122
   60 IF (NPRINT.GE.1) WRITE (6,903)                                    ROUT123
      IF(Q(M,1,2).GT.QFULL(M)) GO TO 75                                 ROUT124
      Q(M,2,2) = QFULL(M)                                               ROUT125
      A(M,2,2) = AFULL(M)                                               ROUT126
      RETURN                                                            ROUT127
C     CONTINUITY EQUATION TRIES TO FORCE Q. LT. ZERO.                   ROUT128
C     LET DOWNSTREAM FLOW BE ZERO.                                      ROUT129
   65 IF (NPRINT.GE.1) WRITE (6,904)                                    ROUT130
      Q(M,2,2) = 0.0                                                    ROUT131
      A(M,2,2)=0.0                                                      ROUT132
      RETURN                                                            ROUT133
   75 Q(M,2,2) = Q(M,1,2)                                               ROUT134
      A(M,2,2) = A(M,1,2)                                               ROUT135
      RETURN                                                            ROUT136
C     ROUTINE FOR CONDUIT WITH TABULAR Q-A RELATIONSHIP.                ROUT137
  100 DALPHA = ANORM(NT,2)-ANORM(NT,1)                                  ROUT138
      MMM = MM(NT)                                                      ROUT139
C     CALCULATE UPSTREAM AREA.                                          ROUT140
      GO TO (102,105),KFULL                                             ROUT141
  102 A(M,1,2) = AFULL(M)                                               ROUT142
      GO TO 115                                                         ROUT143
  105 PS = Q(M,1,2)/QFULL(M)                                            ROUT144
      CALL FINDA(PS,A(M,1,2))                                           ROUT145
C     CALCULATE DOWNSTREAM Q AND A.                                     ROUT146
  115 ISIGN = 1                                                         ROUT147
      IF (A(M,1,2).LT.A(M,1,1)) ISIGN = -1                              ROUT148
      ICHK = 1                                                          ROUT149
      I =IOLD(M)                                                        ROUT150
      C2 = (1.0-WD)*Q(M,2,1)-(1.0-WD)*Q(M,1,1)-WD*Q(M,1,2)              ROUT151
      C2 = C2+DXDT(M)*((1.0-WT)*A(M,1,2)-(1.0-WT)*A(M,1,1)-WT*A(M,2,1)) ROUT152
      C2 = C2/QFULL(M)/WD                                               ROUT153
C     CALCULATE SLOPE OF LINE SEGMENT I OF Q-A CURVE.                   ROUT154
  120 SLUPE=(QNORM(NT,I+1)-QNORM(NT,I))/DALPHA                          ROUT155
      IF(SLUPE+C1(M).EQ.0.0) GO TO 130                                  ROUT156
C     COMPUTE ALPHA CORRESPONDING TO INTERSECTION OF LINE SEGMENT I OF  ROUT157
C        Q-A CURVE WITH LINE -C1*ALPHA-C2.                              ROUT158
      ALPHA=(-QNORM(NT,I)-C2+SLUPE*ANORM(NT,I))/(SLUPE+C1(M))           ROUT159
C     CHECK TO SEE IF ALPHA IS IN PROPER RANGE.                         ROUT160
      IF (ALPHA.GT.1.0.OR.ALPHA.LT.0) GO TO 125                         ROUT161
      L=  (ALPHA/DALPHA) + 1.0                                          ROUT162
      PS = QNORM(NT,L)+(ALPHA-ANORM(NT,L))/DALPHA *(QNORM(NT,L+1)       ROUT163
     1-QNORM(NT,L))                                                     ROUT164
      IF(ABS(PS+C1(M)*ALPHA+C2).LE.EPSIL) GO TO 150                     ROUT165
C     TRY NEXT LINE SEGMENT.                                            ROUT166
  125 I = I+ISIGN                                                       ROUT167
  126 IF (I.GT.0.AND.I.LT.MMM) GO TO 120                                ROUT168
      GO TO  (127,50),ICHK                                              ROUT169
C     IF I HAS REACHED ZERO OR MMM START AT IOLD AND GO OTHER WAY       ROUT170
  127 ISIGN = -ISIGN                                                    ROUT171
      I = IOLD(M)+ISIGN                                                 ROUT172
      ICHK = 2                                                          ROUT173
      GO TO 126                                                         ROUT174
C     LINE-C1*ALPHA-C2 AND LINE SEGMENT ARE PARALLEL.                   ROUT175
C     CHECK TO SEE IF THEY ARE CO-LINEAR.                               ROUT176
  130 IF(ABS(C2+QNORM(NT,I)-SLUPE*ANORM(NT,I)).GT.EPSIL) GO TO 125      ROUT177
      ALPHA = ANORM(NT,I)+DALPHA/2.0                                    ROUT178
      L=  (ALPHA/DALPHA) + 1.0                                          ROUT179
      PS = QNORM(NT,L)+(ALPHA-ANORM(NT,L))/DALPHA *(QNORM(NT,L+1)       ROUT180
     1-QNORM(NT,L))                                                     ROUT181
  150 A(M,2,2) = ALPHA*AFULL(M)                                         ROUT182
      Q(M,2,2) = PS*QFULL(M)                                            ROUT183
      RETURN                                                            ROUT184
C     ELEMENT IS NOT A CONDUIT.                                         ROUT185
  200 NGOTO = NT-15                                                     ROUT186
      IF (NGOTO.LT.1) GO TO 210                                         ROUT187
      GO TO (220,230,250,400,500,250,520,220,220,220), NGOTO            ROUT188
C     ERROR***CONDUITS SHOULD BE KLASS 1 OR 2                           ROUT189
  210 QO(M)=QI(M)                                                       ROUT190
      WRITE (6,905) M                                                   ROUT191
      RETURN                                                            ROUT192
C     MANHOLE *** SIMPLY TRANSLATE FLOW WITH NO TIME DELAY              ROUT193
  220 QO(M)=QI(M)                                                       ROUT194
      RETURN                                                            ROUT195
C     LIFT STATION***PUMPS ASSUMED TO BE PUMPING AT CONSTANT RATE       ROUT196
C     (=PUMP(M)).                                                       ROUT197
C      VOLUME IN WET WELL INITIALLY IS HALF THE CAPACITY(GEOM1).        ROUT198
C     FORCE MAIN ASSUMED TO REMAIN FULL AT ALL TIMES RESULTING IN NO    ROUT199
C     TIME DELAY.                                                       ROUT200
  230 WELL2(M) = WELL2(M)+QI(M)*DT                                      ROUT201
      IF (WELL2(M)-GEOM1(M))233,234,234                                 ROUT202
  233 QO(M) = 0.0                                                       ROUT203
      RETURN                                                            ROUT204
  234 IF (WELL2(M).GE.PUMP(M)*DT) GO TO 236                             ROUT205
      QO(M) = WELL2(M)/DT                                               ROUT206
      WELL2(M) = 0.0                                                    ROUT207
      RETURN                                                            ROUT208
  236 QO(M) = PUMP(M)                                                   ROUT209
      WELL2(M) = WELL2(M)-PUMP(M)*DT                                    ROUT210
      RETURN                                                            ROUT211
C     ROUTINE FOR TYPE 18 AND TYPE 21 FLOW DIVIDERS.                    ROUT212
C     TYPE 18 MAY BE USED FOR A SIMPLE OVERFLOW STRUCTURE.              ROUT213
C     TYPE 21 MAY BE USED WITH A CUNNETTE SECTION DOWNSTREAM.           ROUT214
  250 QO(M) = QI(M)                                                     ROUT215
      IF (QI(M).GT.GEOM1(M)) GO TO 255                                  ROUT216
      QO1(M) = QI(M)                                                    ROUT217
      QO2(M) = 0.0                                                      ROUT218
      RETURN                                                            ROUT219
  255 QO1(M) = GEOM1(M)                                                 ROUT220
      QO2(M) = QI(M)-GEOM1(M)                                           ROUT221
      RETURN                                                            ROUT222
C     STORAGE UNIT. ADAPTED FROM M&E ROUTINE.                           ROUT223
  400   KSTOR = KSTORE(M)                                               ROUT224
      IF (IFLOOD(KSTOR) .EQ. 1)  GO TO 450                              ROUT225
        KTSTEP= N                                                       ROUT226
        QINST = QI(M)                                                   ROUT227
      DO 420 IP=1,NPOLL                                                 ROUT228
        CPOLL(M,1,2,IP)=0.0                                             ROUT229
      IF(QI(M).LE.0.0) GO TO 420                                        ROUT230
      DO 415 J=1,3                                                      ROUT231
      NNEED = INUE(M,J)                                                 ROUT232
      NTU = NTYPE(NNEED)                                                ROUT233
      IF (NTU.LE.17.OR.NTU.GE.23) GO TO 413                             ROUT234
      L = GEOM3(NNEED)                                                  ROUT235
      QQ = QO2(NNEED)                                                   ROUT236
      IF (NOE(M).EQ.L) QQ=QO1(NNEED)                                    ROUT237
      GO TO 415                                                         ROUT238
  413 QQ = QO(NNEED)                                                    ROUT239
  415 CPOLL(M,1,2,IP) = CPOLL(M,1,2,IP)+CPOLL(NNEED,2,2,IP)*QQ          ROUT240
      CPOLL(M,1,2,IP) = CPOLL(M,1,2,IP)/QI(M)                           ROUT241
  420 CONTINUE                                                          ROUT242
        BODIN(KSTOR,KTSTEP) = CPOLL(M,1,2,1)*QI(M)*DT                   ROUT243
        SSIN( KSTOR,KTSTEP) = CPOLL(M,1,2,2)*QI(M)*DT                   ROUT244
        COLIN(KSTOR,KTSTEP) = CPOLL(M,1,2,3)*QI(M)*DT                   ROUT244A
      CALL TSTORG                                                       ROUT245
      IF (ISTOUT(KSTOR).NE.9) QO2(M)=QOUST                              ROUT246
        QO(M) = QOUST                                                   ROUT247
      IF(QO(M).GT.0.0) GO TO 440                                        ROUT248
      CPOLL(M,2,2,1)=0.0                                                ROUT249
      CPOLL(M,2,2,2)=0.0                                                ROUT250
      CPOLL(M,2,2,3)=0.0                                                ROUT250A
      GO TO 450                                                         ROUT251
  440   CPOLL(M,2,2,1) = BODOUT/(QO(M)*DT)                              ROUT252
        CPOLL(M,2,2,2) =  SSOUT/(QO(M)*DT)                              ROUT253
        CPOLL(M,2,2,3) = COLOUT/(QO(M)*DT)                              ROUT253A
  450 RETURN                                                            ROUT254
C     ROUTINE FOR TYPE 20 FLOW DIVIDER.                                 ROUT255
C     USE WITH SIDE WEIR OR OTHER WEIR TYPE DIVERSION.                  ROUT256
C     DIST=MAX FLOW WITHOUT FLOW OVER WEIR.                             ROUT257
C     SLOPE=MAXIMUM FLOW THROUGH WHOLE STRUCTURE.                       ROUT258
C     ROUGH=WEIR CONSTANT TIMES WEIR LENGTH.                            ROUT259
C     GEOM1 = WEIR HEIGHT.                                              ROUT260
C     GEOM2 = DEPTH IN STRUCTURE AT TIME OF MAXIMUM FLOW.               ROUT261
C     GEOM3 = DOWNSTREAM EXT. ELE. NUM. INTO WHICH GOES UNDIVERTED FLOW.ROUT262
C     FLOW OVER WEIR IS THE DIVERTED FLOW.                              ROUT263
  500 QO(M) = QI(M)                                                     ROUT264
      IF (QI(M).GT.DIST(M)) GO TO 505                                   ROUT265
      QO2(M) = 0.0                                                      ROUT266
      QO1(M) = QI(M)                                                    ROUT267
      RETURN                                                            ROUT268
  505 DH = (QI(M)-DIST(M))/(SLOPE(M)-DIST(M))*(GEOM2(M)-GEOM1(M))       ROUT269
      QO2(M) = ROUGH(M)*DH*SQRT(DH)                                     ROUT270
      QO1(M) = QI(M)-QO2(M)                                             ROUT271
      RETURN                                                            ROUT272
C     ROUTINE FOR BACKWATER ELEMENT.                                    ROUT273
C     ELEMENT ACTS AS FLOW DIVIDER.                                     ROUT274
C     GEOM3=ELEMENT NUMBER OF DOWNSTREAM STORAGE UNIT.                  ROUT275
  520 QO(M) = QI(M)                                                     ROUT276
      L = GEOM3(M)                                                      ROUT277
      L = NIN(L)                                                        ROUT278
      KSTOR = KSTORE(L)                                                 ROUT279
C     IF BACKWATER EXTENDS ALL THE WAY UP TO ELEMENT,                   ROUT280
C     THEN WHOLE FLOW IS DIVERTED TO STORAGE ELEMENT.                   ROUT281
C     ASSUME LENGTH OF BACKWATER IS PROPORTIONAL TO SQRT OF STORAGE     ROUT282
C     VOLUME.                                                           ROUT283
      QO1(M) = QI(M)*SQRT(STORL(KSTOR)/BSTOR(KSTOR,11))                 ROUT284
      QO2(M) = QI(M)-QO1(M)                                             ROUT285
      RETURN                                                            ROUT286
  900 FORMAT (/' ITERATION FOR DOWNSTREAM FLOW HAS NOT CONVERGED.'/     ROUT287
     13X'TIME  ELEMENT  QFULL  AFULL  DXDT  Q(M,1,1) Q(M,1,2) Q(M,2,1) AROUT288
     2(M,1,1) A(M,1,2) A(M,2,1) ALPHA')                                 ROUT289
  901 FORMAT (F8.1,I6,F9.1,F7.2,F7.1,3F9.2,3F9.3,F7.3)                  ROUT290
  902 FORMAT (' REASON FOR NON-CONVERGENCE UNDETERMINED. USE Q,A VALUES ROUT291
     1AT PREVIOUS TIME STEP.'//)                                        ROUT292
  903 FORMAT (' CONTINUITY EQN TRIES TO FORCE Q.GT.QMAX. USE QFULL UNLESROUT293
     1S UPSTREAM Q.GT.QFULL - THEN USE UPSTREAM VALUE.')                ROUT294
  904 FORMAT (' CONTINUITY EQN TRIES TO FORCE Q.LT.ZERO. USE ZERO.')    ROUT295
  905 FORMAT (/' ERROR: CONDUITS SHOULD BE CLASS 1 OR 2. M='I5)         ROUT296
  910 FORMAT (/' **WARNING: NEWTON UNABLE TO FIND AREA GIVEN FLOW. TIME=ROUT297
     1'F7.1,', TIME STEP='I3,', EXT. ELE. NUM.='I4,', USE OLD UPSTREAM AROUT298
     2REA='F6.2)                                                        ROUT299
      END                                                               ROUT300
