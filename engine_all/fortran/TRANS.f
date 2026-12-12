      SUBROUTINE TRANS                                                  TRAN  1
C                                                                       TRAN  2
C************** UNIVERSITY OF FLORIDA TRANSPORT MODEL*****************  TRAN  3
C                                                                       TRAN  4
C********SPECIFICATION STATEMENTS                                       TRAN  5
C                                                                       TRAN  6
      DIMENSION QI(160),QO(160),SURGE1(160),SURGE2(160),WELL1(160),     TRAN  7
     1 WELL2(160),PUMP(160),G(400),QO1(160),QO2(160),OUTIN(10,5),       TRAN  8
     2 OUT(10,5),OUTTAP(5,5)                                            TRAN  9
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            TRAN 10
      COMMON/DRWF/ DVDWF(7),DVBOD(7),DVSS(7),HVDWF(24),HVBOD(24),       TRAN 11
     1             HVSS(24),HVCOLI(24),KTNUM,KDAY,KHOUR,KMINS           TRAN 12
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         TRAN 13
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            TRAN 14
     2              DNORM(15,51),AFACT(15),RFACT(15)                    TRAN 15
      COMMON/NAMES/ NAME(4,25),GNO,YES,BLANK                            TRAN 16
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      TRAN 17
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     TRAN 18
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   TRAN 19
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  TRAN 20
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           TRAN 21
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    TRAN 22
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    TRAN 23
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              TRAN 24
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       TRAN 25
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               TRAN 26
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     TRAN 27X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),TRAN 28
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),TRAN 29
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   TRAN 30X
     *  DUMSTR(11),DUMDEP(11),                                          TRAN 31
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  TRAN 32
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      TRAN 33X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               TRAN 34
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 TRAN 35
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  TRAN 36
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   TRAN 37
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        TRAN 38X
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     TRAN 39
      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) TRAN 40
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    TRAN 41
      EQUIVALENCE (WELL1(1),SLOPE(1)),(WELL2(1),ROUGH(1))               TRAN 42
      DIMENSION JN(5)                                                   TRAN 43
C     DIMENSION FLODEP(150)                                             KINGTEMP
C                                                                       TRAN 44
C********READ DATA DESCRIBING USER SUPPLIED CONDUITS, IF ANY.           TRAN 45
C                                                                       TRAN 46
      READ(5,901)NKLASS,KPRINT                                          TRAN 47
      NKLAS=NKLASS +12                                                  TRAN 48
      IF (NKLASS.LE.0)   GO TO 41                                       TRAN 49
      READ (5,903) ((NAME(J,I),J=1,4),I=13,NKLAS)                       TRAN 50
      READ (5,901) (NN(I),I=13,NKLAS)                                   TRAN 51
      READ (5,901) (MM(I),I=13,NKLAS)                                   TRAN 52
      READ (5,900) (ALFMAX(I),I=13,NKLAS)                               TRAN 53
      READ (5,900) (PSIMAX(I),I=13,NKLAS)                               TRAN 54
      READ (5,900) (AFACT(I),I=13,NKLAS)                                TRAN 55
      READ (5,900) (RFACT(I),I=13,NKLAS)                                TRAN 56
C     READ PARAMENTERS FOR DEPTH-AREA RELATIONSHIPS.                    TRAN 57
      DO 18 I=13,NKLAS                                                  TRAN 58
      KDEPTH(I) = 2                                                     TRAN 59
      NNN = NN(I)                                                       TRAN 60
      READ (5,900) (DNORM(I,J),J=1,NNN)                                 TRAN 61
      NNN = NNN+1                                                       TRAN 62
      IF (NNN.GT.51) GO TO 18                                           TRAN 63
      DO 17 J=NNN,51                                                    TRAN 64
   17 DNORM(I,J)=0.0                                                    TRAN 65
   18 CONTINUE                                                          TRAN 66
C     READ PARAMETERS AND PERFORM INITIALIZING CALCULATIONS ON Q-A CURVETRAN 67
      DO 40 I=13,NKLAS                                                  TRAN 68
      KLASS(I) = 2                                                      TRAN 69
C     CONDUIT WITH TABULAR Q-A RELATIONSHIP                             TRAN 70
      MMM = MM(I)                                                       TRAN 71
      DALPHA=1.0/FLOAT(MMM-1)                                           TRAN 72
      READ(5,900)(QNORM(I,J),J=1,MMM)                                   TRAN 73
      ANORM(I,1)=0.0                                                    TRAN 74
      DO 33 J=2,MMM                                                     TRAN 75
   33 ANORM(I,J)=ANORM(I,J-1)+DALPHA                                    TRAN 76
      MMM = MMM+1                                                       TRAN 77
      IF (MMM.GT.51) GO TO 40                                           TRAN 78
      DO 39 J=MMM,51                                                    TRAN 79
      ANORM(I,J) = 0.0                                                  TRAN 80
   39 QNORM(I,J)=0.0                                                    TRAN 81
   40 CONTINUE                                                          TRAN 82
C                                                                       TRAN 83
C********WRITE DATA DESCRIBING DIFFERENT TYPES OF SEWER ELEMENTS(IF     TRAN 84
C        DESIRED)                                                       TRAN 85
   41 CONTINUE                                                          TRAN 86
      IF(KPRINT.NE.1) GO TO 45                                          TRAN 87
      WRITE (6,970)                                                     TRAN 88
      DO 43 I=1,15                                                      TRAN 89
      MMM = MM(I)                                                       TRAN 90
      IF (MM(I).LT.NN(I)) MMM = NN(I)                                   TRAN 91
   43 WRITE (6,971) I,(NAME(J,I),J=1,4),ALFMAX(I),PSIMAX(I),AFACT(I),   TRAN 92
     1 RFACT(I),KDEPTH(I),KLASS(I),(J,ANORM(I,J),QNORM(I,J),DNORM(I,J), TRAN 93
     2 J=1,MMM)                                                         TRAN 94
      WRITE(6,972)                                                      TRAN 95
      WRITE(6,973)  (I,KDEPTH(I),KLASS(I),(NAME(K,I),K=1,4),I=16,25)    TRAN 96
C                                                                       TRAN 97
C********READ IN DATA FOR EACH SEWER SYSTEM                             TRAN 98
C                                                                       TRAN 99
C     READ IN TITLE FOR DATA.                                           TRAN100
C                                                                       TRAN101
   45 READ(5,903) (TITLE(I),I=1,20)                                     TRAN102
C                                                                       TRAN103
C     READ IN EXECUTION DATA.                                           TRAN104
C                                                                       TRAN105
      READ (5,901) NE,NDT,NINPUT,NNYN,NNPE,NOUTS,NPRINT,NPOLL,NITER     TRAN106
C                                                                       TRAN107
C             NE     = TOTAL NUMBER OF ELEMENTS                         TRAN108
C             NDT    = NUMBER OF TIME STEPS                             TRAN109
C             NINPUT = NUMBER OF INPUT ELEMENTS                         TRAN110
C             NNYN   = NUMBER OF ELEMENTS FOR WHICH INFLOW              TRAN111
C                      PRINTOUT IS DESIRED                              TRAN112
C             NNPE   = NUMBER OF ELEMENTS FOR WHICH OUTFLOW             TRAN113
C                      PRINTOUT IS DESIRED                              TRAN114
C             NOUTS  = NUMBER OF ELEMENTS FOR WHICH OUTFLOW             TRAN115
C                      HYDROGRAPHS AND POLLUTOGRAPHS ARE TO BE          TRAN116
C                      PROVIDED ON TAPE FOR INTERFACING                 TRAN117
C             NPRINT = 0 NO TRACING MESSAGES GENERATED                  TRAN118
C                      1 TRACING MESSAGES ARE GENERATED IN ROUTE        TRAN119
C                      2 TRACING MESSAGES ARE GENERATED IN ROUTE AND    TRAN120
C                        TRANS                                          TRAN121
C             NPOLL  = NUMBER OF POLLUTANTS TO BE ROUTED                TRAN122
C             NITER  = NUMBER OF ITERATIONS IN ROUTING SCHEME           TRAN123
C                                                                       TRAN124
      READ(5,900)DT,EPSIL,DWDAYS                                        TRAN125
C                                                                       TRAN126
C             DT     = LENGTH OF TIME STEP IN SECONDS                   TRAN127
C             EPSIL  = CONVERGENCE CRITERIA IN ROUTING                  TRAN128
C             DWDAYS = NUMBER OF DRY WEATHER DAYS PRIOR TO STORM        TRAN129
C                                                                       TRAN130
C     ASSIGN DEFAULT VALUES                                             TRAN131
      IF(NITER.LE.0) NITER=4                                            TRAN132
      IF (EPSIL.LE.0.0) EPSIL = 0.0001                                  TRAN133
C                                                                       TRAN134
      READ(5,901) NCNTRL,NINFIL,NFILTH,JPRINT,JPLOT                     TRAN135
C                                                                       TRAN136
C             NCNTRL = 1 IF INPUT INFORMATION IS ON TAPE                TRAN137
C                      0 IF INPUT INFORMATION IS NOT ON TAPE            TRAN138
C             NINFIL = 1 IF INFILTRATION ROUTINE IS TO BE CALLED        TRAN139
C                      0 IF INFITRATION ROUTINE IS NOT TO BE CALLED     TRAN140
C             NFILTH = 1 IF DRY WEATHER FLOW ROUTINE IS TO BE CALLED    TRAN141
C                      0 IF DRY WEATHER FLOW ROUTINE IS NOT TO BE CALLEDTRAN142
C             JPRINT = 1 IF PRINTING ROUTINE IS TO BE CALLED            TRAN143
C                      0 IF PRINTING ROUTINE IS NOT TO BE CALLED        TRAN144
C             JPLOT  = 1 IF PLOTTING ROUTINE IS TO BE CALLED FROM WITHINTRAN145
C                      0 IF PLOTTING ROUTINE NOT CALLED FROM WITHIN     TRAN146
C                                                                       TRAN147
C     READ IN ELEMENT DATA AND INITIALIZE VARIABLES.                    TRAN148
C                                                                       TRAN149
      I = 1                                                             TRAN150
        KSTOR = 0                                                       TRAN151
        NSTOR = 0                                                       TRAN152
      ICOST(1)=0                                                        TRAN152A
      ICOST(2)=0                                                        TRAN152B
      DO 47 K=1,NE                                                      TRAN153
      READ(5,902)NOE(K),(NUE(K,J),J=1,3),NTYPE(K),DIST(K),GEOM1(K),SLOPETRAN154
     1(K),ROUGH(K),GEOM2(K),BARREL(K),GEOM3(K)                          TRAN155
C                                                                       TRAN156
C     ASSIGN DEFAULT VALUES                                             TRAN157
C                                                                       TRAN158
      IF(BARREL(K).LT.1.0) BARREL(K)=1.0                                TRAN159
      IF(GEOM1(K).LE.0.0) GEOM1(K)=0.0                                  TRAN160
      IF (NTYPE(K).LE.15.AND.SLOPE(K).LE.0.0) SLOPE(K)=0.1              TRAN161X
      IF(ROUGH(K).LE.0.0.AND.NTYPE(K).LE.15)  ROUGH(K)=0.0130           TRAN162
C     ASSUME MANHOLE IF TYPE NOT SPECIFIED                              TRAN163X
      IF(NTYPE(K).LE.0) NTYPE(K)=16                                     TRAN164X
C                                                                       TRAN165
        KSTORE(K) = 0                                                   TRAN166
      IF(NTYPE(K) .NE. 19) GO TO 54                                     TRAN167
        KSTOR     = KSTOR + 1                                           TRAN168
        KSTORE(K) = KSTOR                                               TRAN169
        NSTOR     = KSTOR                                               TRAN170
   54 CONTINUE                                                          TRAN171
      QFULL(K) = 0.0                                                    TRAN172
      QMAX(K)=0.0                                                       TRAN173
      AFULL(K)=0.0                                                      TRAN174
      NNEED = NOE(K)                                                    TRAN175
   47 NIN(NNEED) = K                                                    TRAN176
C                                                                       TRAN177
C********READ DATA FOR STORAGE ELEMENTS                                 TRAN178
C                                                                       TRAN179
      IF (NSTOR .GT. 2)  GO TO 9000                                     TRAN180
      IF (NSTOR .GT. 0)  CALL TSTRDT                                    TRAN181
C                                                                       TRAN182
C********SEQUENCE ELEMENT DATA                                          TRAN183
C                                                                       TRAN184
      WRITE(6,903)(TITLE(I),I=1,20)                                     TRAN185
      CALL SLOP                                                         TRAN186
C                                                                       TRAN187
C********CALCULATE CONSTANTS AND FLOW PARAMETERS FOR EACH ELEMENT       TRAN188
C                                                                       TRAN189
      CALL FIRST                                                        TRAN190
C                                                                       TRAN191
C********WRITE DESCRIPTION OF RUN AND SEWER SYSTEM                      TRAN192
C                                                                       TRAN193
      WRITE (6,903) (TITLE(I),I=1,20)                                   TRAN194
      WRITE(6,915)NE,NDT,DT                                             TRAN195
      WRITE (6,916)                                                     TRAN196
      DO 48 I=1,NE                                                      TRAN197
      NT = NTYPE(I)                                                     TRAN198
   48 WRITE (6,920) NOE(I),NT,(NAME(J,NT),J=1,4),SLOPE(I),DIST(I),      TRAN199
     1ROUGH(I),GEOM1(I),GEOM2(I),GEOM3(I),BARREL(I),AFULL(I),QFULL(I),  TRAN200
     2QMAX(I),SCF(I)                                                    TRAN201
      WRITE(6,913) EPSIL,NITER                                          TRAN202
C                                                                       TRAN203
C********INITIALIZATION                                                 TRAN204
C                                                                       TRAN205
      NEE=NE+1                                                          TRAN206
      DO 50 K=1,NEE                                                     TRAN207
      IOLD(K)=1                                                         TRAN208
      QINFIL(K)=0.0                                                     TRAN209
      QDWF(K)=0.0                                                       TRAN210
      SCOUR(K)=0.0                                                      TRAN211
      IR(K)=NINPUT+1                                                    TRAN212
      DO 50 L=1,NPOLL                                                   TRAN213
      WDWF(K,L)=0.0                                                     TRAN214
   49 PLUTO(K,L)=0.0                                                    TRAN215
      DO 50 I=1,2                                                       TRAN216
      DO 50 II=1,2                                                      TRAN217
      CPOLL(K,I,II,L)=0.0                                               TRAN218
      A(K,II,I)=0.0                                                     TRAN219
   50 Q(K,II,I)=0.0                                                     TRAN220
      QO(NE+1)=0.0                                                      TRAN221
      QI(NE+1)=0.0                                                      TRAN222
      NTYPE(NE+1)=16                                                    TRAN223
      NPOLS=NPOLL+1                                                     TRAN224
      KDAY=1                                                            TRAN225
      KHOUR=1                                                           TRAN226
      KMINS=0                                                           TRAN227
      TIME=0.0                                                          TRAN228
      RNOFF(NINPUT+1)=0.0                                               TRAN229
      DO 51 I=1,NPOLL                                                   TRAN230
      PLUTO(NINPUT+1,I)=0.0                                             TRAN231
   51 CPOLL(NE+1,2,2,I)=0.0                                             TRAN232
      DO 52 I=1,7                                                       TRAN233
      DVDWF(I)=1.0                                                      TRAN234
      DVBOD(I)=1.0                                                      TRAN235
   52 DVSS(I)=1.0                                                       TRAN236
      DO 53 I=1,24                                                      TRAN237
      HVDWF(I)=1.0                                                      TRAN238
      HVBOD(I)=1.0                                                      TRAN239
   53 HVSS(I)=1.0                                                       TRAN240
C                                                                       TRAN241
C********INTERFACING MECHANISM FOR QUANTITY AND QUALITY OF RUNOFF       TRAN242
C                                                                       TRAN243
      INCNT=INCNT+1                                                     TRAN244
      IOUTCT=IOUTCT+1                                                   TRAN245
      NTRIN=JIN(INCNT)                                                  TRAN246
      NTROUT=JOUT(IOUTCT)                                               TRAN247
C     BYPASS TAPE OPERATIONS IF DESIRED                                 TRAN248
      IF(NCNTRL.NE.1) GO TO 59                                          TRAN249
C                                                                       TRAN250
C********READ HEADING INFORMATION ON INPUT TAPE                         TRAN251
C                                                                       TRAN252
      REWIND NTRIN                                                      TRAN253
      READ(NTRIN)(TITLE(I),I=1,40)                                      TRAN254
      READ(NTRIN) NDUM1,NINPUT,NPOLL,NDUM2,TZERO,TAREA                  TRAN255X
C                                                                       TRAN256
C     READ ELEMENT NOS. AT WHICH HYDROGRAPHS AND POLLUTOGRAPHS ARE      TRAN257
C     ENTERED. THIS MUST ALSO BE THE ORDER IN WHICH HYDROGRAPH AND      TRAN258
C     POLLUTOGRAPH ORDINATES APPEAR AT EACH TIME STEP.                  TRAN259
C                                                                       TRAN260
      READ(NTRIN) (NORDER(I),I=1,NINPUT)                                TRAN261
C                                                                       TRAN262
C********WRITE HEADING INFORMATION ON OUTPUT TAPE                       TRAN263
C                                                                       TRAN264
   59 CONTINUE                                                          TRAN265
      REWIND NTROUT                                                     TRAN265A
      WRITE(NTROUT)(TITLE(I),I=1,40)                                    TRAN266
      WRITE(NTROUT) NDT,NOUTS,NPOLL,DT,TZERO,TAREA                      TRAN267X
C                                                                       TRAN268
C********READ ELEMENT NUMBERS FOR WHICH OUTPUT IS TO BE PROVIDED ON TAPETRAN269
C                                                                       TRAN270
      READ(5,901)(JN(I),I=1,NOUTS)                                      TRAN271
      WRITE(6,917) (JN(I),I=1,NOUTS)                                    TRAN272
      WRITE(NTROUT)(JN(N),N=1,NOUTS)                                    TRAN273
C                                                                       TRAN274
      DO 60 I=1,NINPUT                                                  TRAN275
      NNEED=NORDER(I)                                                   TRAN276
      NNEED=NIN(NNEED)                                                  TRAN277
   60 IR(NNEED)= I                                                      TRAN278
C                                                                       TRAN279
C********PERFORM SCRATCH TAPE OPERATIONS                                TRAN280
C                                                                       TRAN281
C     READ IN ELEMENT NUMBERS FOR WHICH INPUT POLLUTOGRAPHS AND         TRAN282
C     HYDROGRAPHS TO BE STORED AT ALL TIME STEPS.                       TRAN283
C                                                                       TRAN284
      READ(5,901)(NYN(I),I=1,NNYN)                                      TRAN285
C                                                                       TRAN286
C     READ IN ELEMENT NUMBERS FOR WHICH OUTPUT POLLUTOGRAPHS AND        TRAN287
C     HYDROGRAPHS TO BE STORED AT ALL TIME STEPS.                       TRAN288
C                                                                       TRAN289
      READ(5,901)(NPE(I),I=1,NNPE)                                      TRAN290
C                                                                       TRAN291
C********STORE PRINT INFORMATION ON SCRATCH TAPES                       TRAN292
C                                                                       TRAN293
      DO 62 III=1,2                                                     TRAN294
      NTX=NSCRAT(III)                                                   TRAN295
      REWIND NTX                                                        TRAN296
      IF(III.GT.1) GO TO 61                                             TRAN297
      WRITE(NTX) NDT,NNYN,NPOLL,NNPE,DT,JPRINT,JPLOT                    TRAN298
      WRITE(NTX) (NYN(I),I=1,NNYN)                                      TRAN299
      GO TO 62                                                          TRAN300
   61 WRITE(NTX) NDT,NNPE,NPOLL,NNPE,DT,JPRINT,JPLOT                    TRAN301
      WRITE(NTX) (NPE(I),I=1,NNPE)                                      TRAN302
   62 CONTINUE                                                          TRAN303
C                                                                       TRAN304
C********DETERMINE AVERAGE DAILY DWF AND INFILTRATION                   TRAN305
C                                                                       TRAN306
C     DATA IS READ FROM BOTH OF THESE SUROUTINES                        TRAN307
      IF(NINFIL.EQ.1) CALL INFIL                                        TRAN308
C                                                                       TRAN309
      IF(NFILTH.EQ.1) CALL FILTH                                        TRAN310
C                                                                       TRAN311
C********INITIALIZE FLOWS, AREAS, CONCENTRATIONS AND DEPOSITION         TRAN312
C                                                                       TRAN313
      N = 0                                                             TRAN314
      CALL DWLOAD(DWDAYS)                                               TRAN315
C                                                                       TRAN316
      CALL INITAL                                                       TRAN317
C                                                                       TRAN318
C********BEGIN MAIN LOOPS OF PROGRAM                                    TRAN319
C********OUTER LOOP ON TIME, INNER LOOP ON ELEMENT NUMBER               TRAN320
C                                                                       TRAN321
      DO 200 N=1,NDT                                                    TRAN322
C     UPDATE TIME OF DAY                                                TRAN323
      TIME=TIME+DT                                                      TRAN324
      KMINS=KMINS+INT(DT)/60                                            TRAN325
      IF(KMINS.GT.60) KHOUR=KHOUR+1                                     TRAN326
      IF(KMINS.GT.60) KMINS=KMINS-60                                    TRAN327
      IF(KHOUR.GT.24) KDAY=KDAY+1                                       TRAN328
      IF(KHOUR.GT.24) KHOUR=1                                           TRAN329
      IF(KDAY.GT.7) KDAY=1                                              TRAN330
C                                                                       TRAN331
C********READ INPUT TAPE AT EACH TIMESTEP                               TRAN332
C                                                                       TRAN333
      IF(NCNTRL.NE.1) GO TO 63                                          TRAN334
C     READ INPUT HYDROGRAPH AND POLLUTOGRAPH ORDINATES AT EACH TIME STEPTRAN335
C                                                                       TRAN336
      READ(NTRIN) DTIM,(RNOFF(I),I=1,NINPUT),((PLUTO(I,J),J=1,NPOLL),   TRAN337
     1I=1,NINPUT)                                                       TRAN338
C                                                                       TRAN339
   63 CONTINUE                                                          TRAN340
C                                                                       TRAN341
C********CONVERT INFLOW POLLUTOGRAPHS TO LBS/SEC OR MPN/SEC             TRAN342
C                                                                       TRAN343
      DO 68 ND=1,NINPUT                                                 TRAN344
      DO 68 NJ=1,NPOLL                                                  TRAN345
   68 PLUTO(ND,NJ)=PLUTO(ND,NJ)/60.                                     TRAN346
C                                                                       TRAN347
C********BEGIN INNER LOOP ON ELEMENT NUMBER                             TRAN348
C                                                                       TRAN349
      DO 150 I=1,NE                                                     TRAN350
C     M=CURRENT ELEMENT NUMBER,(INTERNAL NUMBER).                       TRAN351
      M=JR(I)                                                           TRAN352
C                                                                       TRAN353
C     STORE INPUT HYDROGRAPHS AND POLLUTOGRAPHS FOR DESIRED ELEMENTS    TRAN354
C                                                                       TRAN355
      DO 70 J=1,NNYN                                                    TRAN356
      IF(NOE(M)-NYN(J)) 70,69,70                                        TRAN357
   69 NNEED=IR(M)                                                       TRAN358
      OUTIN(J,1) = RNOFF(NNEED)                                         TRAN359
      DO 81 JJ=2,NPOLS                                                  TRAN360
C     CONVERT INLET POLLUTOGRAPH TO LBS/MIN OR MPN/MIN FOR PRINT ONLY   TRAN361
   81 OUTIN(J,JJ)= PLUTO(NNEED,JJ-1) * 60.                              TRAN362
      GO TO 71                                                          TRAN363
   70 CONTINUE                                                          TRAN364
C                                                                       TRAN365
   71 INPUT=M                                                           TRAN366
C                                                                       TRAN367
C********CORRECT DWF FOR TEMPORAL VARIATIONS                            TRAN368
C                                                                       TRAN369
C     CORRECT SEWAGE FOR DAILY VARIATION                                TRAN370
C     WDWF(INPUT,1) IS B O D IN LBS/SEC                                 TRAN371
C     WDWF(INPUT,2) IS SS IN LBS/SEC                                    TRAN372
C     WDWF(INPUT,3) IS COLIFORM IN MPN/SEC                              TRAN373
      DDWF=QDWF(INPUT)*DVDWF(KDAY)                                      TRAN374
      WDWF1=WDWF(INPUT,1)*DVBOD(KDAY)*DVDWF(KDAY)                       TRAN375
      WDWF2=WDWF(INPUT,2)*DVSS(KDAY)*DVDWF(KDAY)                        TRAN376
      WDWF3=WDWF(INPUT,3)*1.0*DVDWF(KDAY)                               TRAN377
C     CORRECT SEWAGE FOR HOURLY VARIATION                               TRAN378
      DUMY1=DDWF*HVDWF(KHOUR)                                           TRAN379
      DUMY2=WDWF1*HVBOD(KHOUR)*HVDWF(KHOUR)                             TRAN380
      DUMY3=WDWF2*HVSS(KHOUR)*HVDWF(KHOUR)                              TRAN381
      DUMY5=WDWF3*HVCOLI(KHOUR)*HVDWF(KHOUR)                            TRAN382
C                                                                       TRAN383
C********SUM UPSTREAM FLOWS                                             TRAN384
C                                                                       TRAN385
      TOTAL=0.0                                                         TRAN386
      DO 80 J=1,3                                                       TRAN387
      NNEED=INUE(M,J)                                                   TRAN388
      NTU = NTYPE(NNEED)                                                TRAN389
      IF (NTU.LE.17.OR.NTU.GE.23) GO TO 79                              TRAN390
C     HERE IF UPSTREAM ELEMENT IS OF FLOW DIVIDER TYPE.                 TRAN391
      L = GEOM3(NNEED)                                                  TRAN392
      QQ = QO2(NNEED)                                                   TRAN393
      IF (NOE(M).EQ.L) QQ = QO1(NNEED)                                  TRAN394
      TOTAL = TOTAL+QQ                                                  TRAN395
      GO TO 80                                                          TRAN396
   79 TOTAL = TOTAL+QO(NNEED)                                           TRAN397
   80 CONTINUE                                                          TRAN398
C                                                                       TRAN399
C********SURCHARGE ROUTINE                                              TRAN400
C                                                                       TRAN401
      KFULL=2                                                           TRAN402
      NT = NTYPE(M)                                                     TRAN403
      K = KLASS(NT)                                                     TRAN404
      GO TO (90,90,110),K                                               TRAN405
C     IF ELEMENT IS A CONDUIT,CHECK FOR SURCHARGING.                    TRAN406
   90 QI(M) = TOTAL/BARREL(M)                                           TRAN407
      QI(M)=QI(M)+QINFIL(M)                                             TRAN407A
      IF(QI(M).LE.QMAX(M)) GO TO 95                                     TRAN408
C     STORE SURCHARGE IN UPSTREAM ELEMENT.                              TRAN409
C     SURCHARGING CONDUIT IS ASSUMED TO HAVE MANHOLE AT UPSTREAM END.   TRAN410
C     ASSUME ELEMENT WILL FLOW FULL AT UPSTREAM END.                    TRAN411
      QFULL(M) = P1(M)*SQRT(SLOPE(M))                                   TRAN412
      NNEED=INUE(M,1)                                                   TRAN413
      SURGE2(NNEED) = (QI(M)-QFULL(M))*DT*BARREL(M)                     TRAN414
      WRITE (6,960) TIME,N,NOE(M),SURGE2(NNEED),NUE(M,1)                TRAN415
      QI(M)=QFULL(M)                                                    TRAN416
      KFULL=  1                                                         TRAN417
      ITER = 0                                                          TRAN418
      GO TO 115                                                         TRAN419
C     NO LONGER UPSTREAM SURCHARGE.                                     TRAN420
   95 NNEED=INUE(M,1)                                                   TRAN421
      SURGE2(NNEED)=0.0                                                 TRAN422
      ITER=NITER                                                        TRAN423
      GO TO 115                                                         TRAN424
C                                                                       TRAN425
C********SUM INFLOWS TO NON-CONDUITS.                                   TRAN426
C                                                                       TRAN427
  110 NNEED= IR(M)                                                      TRAN428
      QI(M)=TOTAL+RNOFF(NNEED)+SURGE2(M)/DT+DUMY1                       TRAN429
      IF(QI(M).LT.0.0) QI(M)=0.0                                        TRAN430
      ITER = 0                                                          TRAN431
C                                                                       TRAN432
C********ROUTE FLOW THROUGH ELEMENT                                     TRAN433
C                                                                       TRAN434
  115 CALL ROUTE(NITER)                                                 TRAN435
      IF(NT.EQ.19) GO TO 116                                            TRAN436
      ITER = ITER+1                                                     TRAN437
      IF(ITER.GT.NITER) GO TO 115                                       TRAN438
C                                                                       TRAN439
C********MULTIPLY FLOW BY NUMBER OF BARRELS                             TRAN440
C                                                                       TRAN441
  116 QI(M) = QI(M)*BARREL(M)                                           TRAN442
      QO(M) = QO(M)*BARREL(M)                                           TRAN443
      IF (NT.EQ.19) GO TO 6600                                          TRAN444
C     IF(M.NE.115) GO TO 1010                                           KINGTEMP
C     RATIO=A(M,2,2)/AFULL(M)                                           KINGTEMP
C     FLODEP(N)=DEPTH(RATIO)*GEOM1(M)                                   KINGTEMP
C1010 CONTINUE                                                          KINGTEMP
C                                                                       TRAN445
C********ROUTE QUALITY PARAMETERS THROUGH ELEMENT                       TRAN446
C                                                                       TRAN447
      CALL QUAL(DUMY2,DUMY3,0.0,DUMY5)                                  TRAN448
C                                                                       TRAN449
C********STORE DESIRED OUTFLOWS TO BE GENERATED ONTO OUTPUT TAPE        TRAN450
C                                                                       TRAN451
 6600 DO 6666 J=1,NOUTS                                                 TRAN452
      IF(NOE(M)-JN(J)) 6666,6610,6666                                   TRAN453
 6610 OUTTAP(J,1)=QO(M)                                                 TRAN454
      DO 6620 JJ=2,NPOLS                                                TRAN455
C     CONVERT POLLUTOGRAPHS TO LBS/MIN OR MPN/MIN FOR INTERFACING       TRAN456
 6620 OUTTAP(J,JJ)=CPOLL(M,2,2,JJ-1) * QO(M)*60.                        TRAN457
      GO TO 117                                                         TRAN458
 6666 CONTINUE                                                          TRAN459
C                                                                       TRAN460
C********STORE DESIRED OUTFLOWS TO BE GENERATED ON SCRATCH TAPE         TRAN461
C        FOR PRINTING PURPOSES                                          TRAN462
C                                                                       TRAN463
  117 DO 124 J=1,NNPE                                                   TRAN464
      IF(NOE(M)-NPE(J))124,120,124                                      TRAN465
  120 OUT(J,1) = QO(M)                                                  TRAN466
      DO 118 JJ=2,NPOLS                                                 TRAN467
C     CONVERT OUTFLOW POLLUTOGRAPH TO LBS/MIN OR MPN/MIN FOR PRINT ONLY TRAN468
  118 OUT(J,JJ) = CPOLL(M,2,2,JJ-1) * QO(M) * 60.                       TRAN469
      GO TO 125                                                         TRAN470
  124 CONTINUE                                                          TRAN471
C                                                                       TRAN472
C********REPLACE VALUES AT OLD TIME STEP BY VALUES AT NEW ONE           TRAN473
C                                                                       TRAN474
  125 A(M,1,1)=A(M,1,2)                                                 TRAN475
      A(M,2,1)=A(M,2,2)                                                 TRAN476
      DO 126 IP=1,NPOLL                                                 TRAN477
      CPOLL(M,1,1,IP)=CPOLL(M,1,2,IP)                                   TRAN478
  126 CPOLL(M,2,1,IP)=CPOLL(M,2,2,IP)                                   TRAN479
      Q(M,1,1)=Q(M,1,2)/BARREL(M)                                       TRAN480
  150 Q(M,2,1)=Q(M,2,2)/BARREL(M)                                       TRAN481
C                                                                       TRAN482
C********STORE DESIRED INPUT HYDROGRAPHS AND POLLUTOGRAPHS ON SCRATCH   TRAN483
C        TAPE.                                                          TRAN484
      NTX=NSCRAT(1)                                                     TRAN485
      DO 140 I=1,NNYN                                                   TRAN486
  140 WRITE(NTX) (OUTIN(I,J),J=1,NPOLS)                                 TRAN487
C                                                                       TRAN488
C********STORE DESIRED OUTPUT HYROGRAPHS AND POLLUTOGRAPHS ON SCRATCH   TRAN489
C        TAPE.                                                          TRAN490
      NTX=NSCRAT(2)                                                     TRAN491
      DO 155 I=1,NNPE                                                   TRAN492
  155 WRITE(NTX) (OUT(I,J),J=1,NPOLS)                                   TRAN493
C                                                                       TRAN494
C********GENERATE OUTPUT TAPE TO BE USED BY INTERFACING MODEL           TRAN495
C                                                                       TRAN496
      TIMX=TIME+TZERO                                                   TRAN496T
      WRITE(NTROUT) TIMX, (OUTTAP(J,1),J=1,NOUTS),((OUTTAP(J,KK),KK=2,NPTRAN497T
     *OLS),J=1,NOUTS)                                                   TRAN498
C                                                                       TRAN499
      IF(NPRINT.LT.2) GO TO 200                                         TRAN500
      WRITE (6,980)                                                     TRAN501
      WRITE (6,981) TIME,(QFULL(J),J=1,NE)                              TRAN502
  200 CONTINUE                                                          TRAN503
C                                                                       TRAN504
C********PRINT FINAL SOLIDS DEPOSITION                                  TRAN505
C                                                                       TRAN506
      WRITE(6,940)                                                      TRAN507
      WRITE(6,942)                                                      TRAN508
      DO 333 I=1,NE                                                     TRAN509
      M=JR(I)                                                           TRAN510
      NT=NTYPE(M)                                                       TRAN511
      IF(KLASS(NT).GT.2) GO TO 333                                      TRAN512
      WRITE(6,944) NOE(M),SCOUR(M)                                      TRAN513
  333 CONTINUE                                                          TRAN514
C  THE FOLLOWING WRITE STATEMENTS ARE TO WRITE THE FLOW DEPTH FOR       KINGTEMP
C  ELEMENT 115 OF KINGMAN LAKE AREA.                                    KINGTEMP
C     WRITE(06,1000)                                                    KINGTEMP
C1000 FORMAT('1','DEPTH OF FLOW FOR ELEMENT 115 (DOWNSTREAM) FOR EACH TIKINGTEMP
C    *MESTEP'//' ','STEP     1         2        3         4         5   KINGTEMP
C    *       6         7         8         9        10'//)              KINGTEMP
C     WRITE(06,1001)(FLODEP(I),I=1,NDT)                                 KINGTEMP
C1001 FORMAT(' ',10F10.1)                                               KINGTEMP
C     WRITE(06,1002)                                                    KINGTEMP
C1002 FORMAT('1')                                                       KINGTEMP
C                                                                       TRAN515
C********PRINT HEADINGS                                                 TRAN516
C                                                                       TRAN517
      WRITE(6,903)(TITLE(I),I=1,20)                                     TRAN518
      WRITE(6,910)TIME,DT                                               TRAN519
      WRITE(6,925) (NORDER(I),I=1,NINPUT)                               TRAN520
C                                                                       TRAN521
C********PRINT TOTAL HYDROGRAPHS AND POLLUTOGRAPHS FOR DESIRED ELEMENTS TRAN522
C                                                                       TRAN523
      IF(JPRINT.NE.1) GO TO 170                                         TRAN524
      CALL PRINT                                                        TRAN525
C                                                                       TRAN526
  170 CONTINUE                                                          TRAN527
C                                                                       TRAN528
      CALL TSTCST                                                       TRAN529
      GO TO 9999                                                        TRAN530
C-------------------ERROR MESSAGES-----------------------------------   TRAN531
 9000 WRITE(6,690) NSTOR                                                TRAN532
  690 FORMAT('0 *** THE NUMBER OF STORAGE UNITS,  NSTOR =', I5,         TRAN533
     *       ', MUST NOT EXCEED  2')                                    TRAN534
 9999 RETURN                                                            TRAN535
C                                                                       TRAN536
C********FORMAT STATEMENTS                                              TRAN537
C                                                                       TRAN538
  900 FORMAT(8F10.5)                                                    TRAN539
  901 FORMAT(16I5)                                                      TRAN540
  902 FORMAT(5I4,7F8.3)                                                 TRAN541
  903 FORMAT(20A4)                                                      TRAN542
  910 FORMAT (' TOTAL SIMULATION TIME='F7.1,' SECONDS. TIME STEP='F6.1, TRAN543
     1 ' SECONDS.')                                                     TRAN544
  911 FORMAT(' EXTERNAL'/' ELEMENT    TIME STEP'/' NUMBER',3X,10(I6,4X))TRAN545
  912 FORMAT (/I6,4X,10F10.3,/,(10X,10F10.3))                           TRAN546
  913 FORMAT (///'  EPSILON='F8.6,5X,'NO. OF ITERATIONS IN ROUTING ROUTITRAN547
     1NE =',I5)                                                         TRAN548
  915 FORMAT(T10,'NUMBER OF ELEMENTS=',I5,/T10,'NUMBER OF TIME INT=',   TRAN549
     1I5/15X,'TIME INTERVAL='F7.1,' SECONDS.')                          TRAN550
  916 FORMAT ('0ELEMENT PARAMETERS'/'  EXT. TYPE  DESCRIPTION'7X,'SLOPE TRAN551
     1 DISTANCE  MANNING    GEOM1  GEOM2  GEOM3  NUMBER   AFULL   QFULL TRAN552
     2   QMAX    SUPER-CRITICAL'/'  ELE.'24X,'(FT/FT)   (FT)    ROUGHNESTRAN553
     3S   (FT)   (FT)   (FT)    OF    (SQ.FT)  (CFS)    (CFS)   FLOW WHETRAN554
     4N LESS'/'  NUM.'74X,'BARRELS'27X,'THAN 95% FULL?')                TRAN555
  917 FORMAT ('0HYDROGRAPHS AND POLLUTOGRAPHS PROVIDED TO SUBSEQUENT PROTRAN556
     1GRAMS FOR THE FOLLOWING ELEMENTS:'/(10I5))                        TRAN557
  920 FORMAT (2I5,3X,4A4,F8.5,F9.2,F9.4,F9.3,2F7.3,F6.1,3F9.3,5X,A4)    TRAN558
  921 FORMAT(//43X,'SELECTED INLET HYDROGRAPHS - CFS')                  TRAN559
  922 FORMAT(//43X,'SELECTED INLET POLLUTOGRAPHS - LBS/DT  ')           TRAN560
  923 FORMAT(//42X,'SELECTED OUTFLOW HYDROGRAPHS - CFS')                TRAN561
  924 FORMAT(//42X,'SELECTED OUTFLOW POLLUTOGRAPHS - LBS/DT  ')         TRAN562
  925 FORMAT(//' INFLOW POLLUTOGRAPHS AND HYDROGRAPHS AT THE FOLLOWING  TRAN563
     1EXTERNAL ELEMENT NUMBERS:'/(20I5))                                TRAN564
  926 FORMAT (//40X,'OVERFLOWS FROM OVERFLOW STRUCTURES')               TRAN565
  940 FORMAT('1',30X,'BED OF SOLIDS IN SEWER AT END OF STORM'///)       TRAN566
  942 FORMAT(' ',31X,'ELEMENT',20X,'SOLIDS IN',/,32X,'NUMBER',23X,'BOTTOTRAN567
     1M'/,62X,'(LBS)'///)                                               TRAN568
  944 FORMAT(' ',30X,I6,20X,F10.5)                                      TRAN569
  950 FORMAT(16F5.2)                                                    TRAN570
  955 FORMAT('0',40X,'POLLUTANT',I5)                                    TRAN571
  960 FORMAT ('0TIME='F7.0,' SECONDS, TIME STEP='I5,', ELEMENT'I4,' SURCTRAN572
     1HARGING. SURCHARGE OF',F11.2, 'CU. FT. STORED AT UPSTREAM ELEMENT'TRAN573
     2 I4)                                                              TRAN574
  970 FORMAT ('0NTYPE  DESCRIPTION      ALFMAX  PSIMAX  AFACT   RFACT  KTRAN575
     1DEPTH  KLASS  INDEX  ANORM   QNORM    DNORM')                     TRAN576
  971 FORMAT (I4,4X,4A4,F7.4,3F8.4,I5,I7,I8,F8.3,2F9.5,/(67X,I8,F8.3,   TRAN577
     1 2F9.5))                                                          TRAN578
  972 FORMAT ('0 NON-CONDUITS'//'    NTYPE  KDEPTH  KLASS  DESCRIPTION')TRAN579
  973 FORMAT('0',I6,I7,I8,4X,4A4)                                       TRAN580
  980 FORMAT ('    TIME     QFULLS FROM ELEMENT 1 TO NE.')              TRAN581
  981 FORMAT (F9.0,15F8.2/(9X,15F8.2))                                  TRAN582X
  983 FORMAT(//43X,'SELECTD VELOCITIES - FT./SEC.')                     TRAN583
      END                                                               TRAN584
