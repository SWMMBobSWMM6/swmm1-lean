C========METCALF & EDDY, ENGINEERS' STORAGE MODEL=======================TSTR  1
      SUBROUTINE TSTRDT                                                 TSTR  2
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         TSTR  3
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            TSTR  4
     2              DNORM(15,51),AFACT(15),RFACT(15)                    TSTR  5
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      TSTR  6X
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     TSTR  7
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   TSTR  8
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  TSTR  9
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           TSTR 10
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    TSTR 11
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    TSTR 12X
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              TSTR 13
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       TSTR 14X
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               TSTR 15
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     TSTR 16X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),TSTR 17
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),TSTR 18
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   TSTR 19X
     *  DUMSTR(11),DUMDEP(11),                                          TSTR 20
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  TSTR 21
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      TSTR 22X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               TSTR 23
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 TSTR 24
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  TSTR 25
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   TSTR 26
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        TSTR 27X
C                                                                       TSTR 28X
      DIMENSION  ADEPTH(11),AASURF(11),NUED(3)                          TSTR 29
      DIMENSION QO1(150),QO2(150)                                       TSTR 30
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    TSTR 31
10000 IF ( NSTOR .EQ. 0)  STOP 10000                                    TSTR 32
C                                                                       TSTR 33
11111 DO 8888  KSTOR=1, NSTOR                                           TSTR 34
      WRITE(6,601)  KSTOR                                               TSTR 35
  601 FORMAT('1',//, '0INPUT DATA FOR STORAGE  UNIT NO.', I3, ' FOLLOWS'TSTR 36
     *)                                                                 TSTR 37
      READ(5,501)  ISTMOD(KSTOR), ISTTYP(KSTOR), ISTOUT(KSTOR)          TSTR 39X
  501 FORMAT(10I5)                                                      TSTR 40
C                                                                       TSTR 41
C                   NOTE..   OPERATIONAL OPTIONS INDICATED BY '*'       TSTR 42
C                                                                       TSTR 43
C                   KSTOR  = STORAGE  UNIT NO.                          TSTR 44
C                   NOED   = NO. OF ELEMENT                             TSTR 45
C                   NUED   = NO. OF UPSTREAM ELEMENT                    TSTR 46
C                                                                       TSTR 47
C                   ISTMOD = STORAGE  MODE (ROUTING, HOLDING, ETC)      TSTR 48
C               *          = 1 = IN-LINE                                TSTR 49
C                          = 2 = OFF-LINE                               TSTR 50
C                          = 3 = INTRASYSTEM                            TSTR 51
C                          = 4 = REROUTING                              TSTR 52
C                   ISTTYP = STORAGE  STRUCTURE (NATURAL, TANK, BAG)    TSTR 53
C               *          = 1 = IRREGULAR (NATURAL) RESERVOIR          TSTR 54
C               *          = 2 = GEOMETRIC (REGULAR) RESERVOIR - COVEREDTSTR 55
C               *          = 3 = GEOMETRIC (REGULAR) RESERVOIR - UNCOVERTSTR 56
C                          = 4 = INTRASYSTEM                            TSTR 57
C                          = 5 = RUBBER BAG                             TSTR 58
C-EXCLUDED          ISTEXS = EXCESS FLOW HANDLING (BYPASS, BACK-UP, FLOOTSTR 59
C-EXCLUDED                 = 1 = BYPASS FRACTION CONTINUOUSLY, UNDER GRATSTR 60
C-EXCLUDED                 = 2 = BYPASS FRACTION CONTINUOUSLY, CONTROLLETSTR 61
C-EXCLUDED                 = 3 = BYPASS ALL, AFTER SURCHARGE BEGINS (CONTSTR 62
C-EXCLUDED                 = 4 = BACK UP                                TSTR 63
C-EXCLUDED                 = 5 = PASS THROUGH (UNDER HEAD)              TSTR 64
C-EXCLUDED      *          = 6 = FLOODS (AND SIMULATION TERMINATES)     TSTR 65
C                   ISTOUT = OUTLET TYPE (GRAVITY, PUMP)                TSTR 66
C               *          = 1 = GRAVITY WITH FIXED ORIFICE             TSTR 67
C               *          = 2 = GRAVITY WITH FIXED WEIR                TSTR 68
C                          = 3 = GRAVITY WITH FIXED SIDE-WEIR           TSTR 69
C                          = 4 = GRAVITY WITH FIXED SIPHON              TSTR 70
C                          = 5 = NEW PUMPS                              TSTR 71
C               *          = 6 = EXISTING PUMPS                         TSTR 72
C                          = 7 = ADJUSTABLE VALVE WITH GRAVITY          TSTR 73
C                          = 8 = SLUICE GATE WITH GRAVITY               TSTR 74
C               *          = 9 = GRAVITY WITH FIXED WEIR AND ORIFICE    TSTR 75
C-EXCLUDED          ISTBUP = BACK-UP EFFECTS (YES/NO)                   TSTR 76
C-EXCLUDED                 = 1 = NO                                     TSTR 77
C-EXCLUDED                 = 2 = YES, UPSTREAM OF INLET POINT           TSTR 78
C-EXCLUDED                 = 3 = YES, UPSTREAM OF OUTLET POINT          TSTR 79
C                                                                       TSTR 80
      DO 950  KK=1,NE                                                   TSTR 80A
  950 IF(KSTORE(KK).EQ.KSTOR) GO TO 970                                 TSTR 80B
      WRITE(6,604)                                                      TSTR 80C
  604 FORMAT('0ELEMENT NO. TRACEBACK ERROR')                            TSTR 80D
      STOP                                                              TSTR 80E
  970 WRITE(6,602)  KSTOR, NOE(KK),(NUE(KK,II),II=1,3),                 TSTR 81X
     *              ISTOUT(KSTOR), ISTMOD(KSTOR), ISTTYP(KSTOR)         TSTR 82
  602 FORMAT('0', /, ' ', 5X,                                           TSTR 83
     *             'CHARACTERISTICS OF STORAGE  UNIT NUMBER', I4, ' ARE'TSTR 84
     *       /,  '0', 10X, 'ELEMENT NUMBER =', I4, 24X,                 TSTR 85
     *                     'U/S ARE', I4, ',', I4, ',', I4, 23X,        TSTR 86
     *                     'OUTLET TYPE  =',  I3, 12X,                  TSTR 87
     *       /,  ' ', 10X, 'STORAGE  MODE   =', I3, 27X,                TSTR 88
     *                     'STORAGE  TYPE =',  I3)                      TSTR 89
C                   IPOL   = 0 = HYDRAULICS ONLY (NO SOLIDS)            TSTR 90
C                          = 1 = SOLIDS PRESENT                         TSTR 91
C                   IPRINT = 0 = NO PRINTOUT EACH TIME-STEP (SUMMARY POSTSTR 92
C                          = 1 = PRINTOUT ALL TIME-STEP SOLUTIONS (EACH TSTR 93
      READ(5,502)  IPOL(KSTOR), IPRINT(KSTOR), ICOST(KSTOR)             TSTR 94
  502 FORMAT(3I10)                                                      TSTR 95
      WRITE(6,603)  IPOL(KSTOR), IPRINT(KSTOR), ICOST(KSTOR)            TSTR 96
  603 FORMAT('0', 99X, 'IPOL =', I2, ', IPRINT =', I2, ', ICOST =', I2) TSTR 97
      NOED=NOE(KK)                                                      TSTR 97A
C                                                                       TSTR 98
C---------          READ RESERVOIR PARAMETERS                           TSTR 99
C                                                                       TSTR100
C                                                                       TSTR101
C                   BRANCH TO STORAGE  TYPE (ISTTYP)                    TSTR102
C                                                                       TSTR103
 1000   K = ISTTYP(KSTOR)                                               TSTR104
      GO TO (1100,1200,1200, 904, 904), K                               TSTR105
C                                                                       TSTR106
      GO TO (1100,1200,1200, 904, 904), K                               TSTR107
C                                                                       TSTR108
C                   A)  FOR IRREGULAR (NATURAL) RESERVOIR               TSTR109
C                                                                       TSTR110
 1100 READ(5,511)  DEPMAX(KSTOR)                                        TSTR111
  511 FORMAT(F10.2)                                                     TSTR112
C                   DEPMAX = MAX. ALLOWABLE DEPTH IN RESERVOIR (FT.)    TSTR113
      WRITE(6,611)  DEPMAX(KSTOR)                                       TSTR114
  611 FORMAT('0', 15X, 'NATURAL RESERVOIR, WITH MAX. DEPTH =', F7.2,    TSTR115
     *' FT.',10X,  ' 11 DEPTH/AREA PARAMETERS ARE', //,                 TSTR116
     *       ' ', 20X, 4('DEPTH(FT) AREA(SQ.FT)', 4X))                  TSTR117
      READ(5,512)  (ADEPTH(II), AASURF(II),  II=1,11)                   TSTR118
  512 FORMAT(4(F10.2, F10.0))                                           TSTR119
C                   ADEPTH = DATA DEPTH (FT), 0 - DEPMAX.               TSTR120
C                   AASURF = DATA SURF. AREA OF NAT. RESERVOIR (SQ. FT.)TSTR121
      WRITE(6,612)  (ADEPTH(II), AASURF(II),  II=1,11)                  TSTR122
  612 FORMAT(   ' ', 18X, F10.2, F10.0, 5X, F10.2, F10.0, 5X,           TSTR123
     *                    F10.2, F10.0, 5X, F10.2, F10.0)               TSTR124
        APLAN(KSTOR) = AASURF(11)                                       TSTR125
      IF (ADEPTH(11) .LT. DEPMAX(KSTOR))  GO TO 903                     TSTR126
      GO TO 2000                                                        TSTR127
C                                                                       TSTR128
C                   B)  FOR REGULAR (MAN-MADE) RESERVOIR                TSTR129
C                                                                       TSTR130
 1200 READ(5,511)  DEPMAX(KSTOR)                                        TSTR131
      READ(5,513)  BASEA, BASEC, COTSLO                                 TSTR132
  513 FORMAT(2F10.0, F10.5)                                             TSTR133
C                   BASEA  = BASE AREA OF RESERVOIR (SQ.FT.)            TSTR134
C                   BASEC  = BASE CIRCUMF. OF RESERVOIR (FT.)           TSTR135
C                   COTSLO = COTAN OF SIDESLOPE ANGLE (HORIZ/VERT)      TSTR136
        APLAN(KSTOR) = BASEA + BASEC*COTSLO*DEPMAX(KSTOR)*1.1           TSTR137
      WRITE(6,613)  DEPMAX(KSTOR), BASEA, BASEC, COTSLO                 TSTR138
  613 FORMAT('0', 15X, 'MAN-MADE RESERVOIR, WITH MAX. DEPTH =', F7.2,   TSTR139
     *   ' FT.,  AND CHARACTERISTICS',   /, '0', 20X,                   TSTR140
     *       'BASE AREA =', F10.0, ' SQ.FT.,', 7X,                      TSTR141
     *       'BASE CIRCUMF. =', F10.0, ' FT.,', 6X,                     TSTR142
     *       'COT(SIDESLOPE) =', F10.5)                                 TSTR143
C                                                                       TSTR144
C---------          READ OUTLET CONTROL DATA                            TSTR145
C                                                                       TSTR146
C                   BRANCH TO OUTLET TYPE (ISTOUT)                      TSTR147
C                                                                       TSTR148
 2000   K = ISTOUT(KSTOR)                                               TSTR149
      GO TO (2100,2200, 906, 906, 906,2600, 906, 906,2900), K           TSTR150
C                                                                       TSTR151
C                   A)  OUTLET BY GRAVITY WITH FIXED ORIFICE            TSTR152
C                                                                       TSTR153
 2100 READ(5,521)  CDAOUT                                               TSTR154
  521 FORMAT(F10.3)                                                     TSTR155
C                   CDAOUT = OUTLET ORIFICE AREA * DISCHARGE COEFFICIENTTSTR156
      WRITE(6,621)  CDAOUT, DT                                          TSTR157
  621 FORMAT('0', 15X, 'RESERVOIR OUTLET CONTROL BY GRAVITY WITH FIXED OTSTR158
     *RIFICE', /, ' ', 15X, 'ORIFICE AREA*CD =', F10.3, ' SQ.FT,  DT =',TSTR159
     *F10.2, ' SEC. (FROM INPUT HYDROGRAPH)', /, ' ', 15X, 'NOTE..', /, TSTR160
     *' ', 18X, 'ORIFICE CENTERLINE ASSUMED AT TANK DEPTH = 0, WHEN STORTSTR161
     *AGE = 0')                                                         TSTR162
C                                                                       TSTR163
      GO TO 3000                                                        TSTR164
C                                                                       TSTR165
C                   B)  OUTLET BY GRAVITY WITH FIXED WEIR               TSTR166
C                                                                       TSTR167
 2200 READ(5,522)  WEIRHT, WEIRL                                        TSTR168
  522 FORMAT(2F10.3)                                                    TSTR169
C                   WEIRHT = RES. DEPTH (FT) WHEN SURF. AT WEIR ELEV.   TSTR170
C                   WEIRL  = WEIR LENGTH (FT)                           TSTR171
C                   WEIRQ  = 3.33*(DEPTH-WEIRHT)**1.5  (CFS/FT)         TSTR172
      WRITE(6,622)  WEIRHT, WEIRL, DT                                   TSTR173
  622 FORMAT('0', 15X, 'RESERVOIR OUTLET CONTROL BY GRAVITY WITH FIXED WTSTR174
     *EIR', /, ' ', 15X, 'WEIR HEIGHT =', F6.2, ' FT, WEIR LENGTH =',   TSTR175
     * F7.2, ' FT,  DT =', F10.2, ' SEC. (FROM INPUT HYDROGRAPH)')      TSTR176
C                                                                       TSTR177
      GO TO 3000                                                        TSTR178
C                                                                       TSTR179
C                   F) OUTLET BY EXISTING PUMPS                         TSTR180
C                                                                       TSTR181
 2600 READ(5,526)  QPUMP(KSTOR),DSTART(KSTOR),DSTOP(KSTOR)              TSTR182
  526 FORMAT(3F10.3)                                                    TSTR183
C                   QPUMP  = CONSTANT PUMPED OUTFLOW RATE (CFS)         TSTR184
C                   DSTART = RESERVOIR DEPTH AT START OF PUMPING (FT)   TSTR185
C                   DSTOP  = RESERVOIR DEPTH AT END   OF PUMPING (FT)   TSTR186
      WRITE(6,626)  QPUMP(KSTOR),DSTART(KSTOR),DSTOP(KSTOR)             TSTR187
  626 FORMAT('0', 15X, 'RESERVOIR OUTFLOW BY FIXED-RATE PUMPING', /,    TSTR188
     *       ' ', 15X, 'PUMPING RATE =', F7.2, ' CFS, PUMPING START',   TSTR189
     *       ' DEPTH =', F6.2, ' FT, PUMPING STOP DEPTH =', F6.2, ' FT')TSTR190
      IF (DSTART(KSTOR) .GT. DSTOP(KSTOR))  GO TO 3000                  TSTR191
C                                                                       TSTR192
        DSTOP(KSTOR) = DSTART(KSTOR) - 0.5                              TSTR193
      WRITE(6,627)                                                      TSTR194
  627 FORMAT('0****** WARNING. STOP DEPTH SHOULD BE LESS THAN START',   TSTR195
     *       ' DEPTH', /, ' ', 10X, 'RESET STOP DEPTH TO', F6.2, ' FT') TSTR196
      GO TO 3000                                                        TSTR197
C                                                                       TSTR198
C                   I)   OUTLET BY GRAVITY WITH FIXED WEIR AND ORIFICE  TSTR199
C                                                                       TSTR200
 2900 READ (5,529) WEIRHT,WEIRL,CDAOUT,ORIFHT                           TSTR201
  529 FORMAT (8F10.5)                                                   TSTR202
C                   WEIRHT = RES.DEPTH (FT) WHEN SURF. AT WEIR ELEV.    TSTR203
C                   WEIRL  = WEIR LENGTH (FT)                           TSTR204
C                   CDAOUT = OUTLET ORIFICE AREA * DISCHARGE COEFFICIENTTSTR205
C                   ORIFHT = ORIF. CENTERLINE ELEV. ABOVE ZERO DEPTH(FT)TSTR206
      WRITE (6,629) WEIRHT,WEIRL,DT,CDAOUT,ORIFHT                       TSTR207
  629 FORMAT (/16X,'RESERVOIR OUTLET CONTROL BY GRAVITY WITH FIXED ORIFITSTR208
     1CE AND FIXED WEIR'/16X,'WEIR HEIGHT=',F6.2,' FT, WEIR LENGTH='    TSTR209
     2 F7.2,' FT, DT=',F10.2,' SEC. (FROM INPUT HYDROGRAPH)'/16X,       TSTR210
     3'ORIFICE AREA*CD='F10.3,' SQ.FT, HEIGHT OF ORIFICE CENTERLINE ABOVTSTR211
     4E ZERO DEPTH='F6.2,' FT')                                         TSTR212
      J = NIN(NOED)                                                     TSTR213
      J = GEOM3(J)                                                      TSTR214
      WRITE (6,630) J                                                   TSTR215
  630 FORMAT (16X,'OUTFLOW FROM ORIFICE IS TO ELEMENT NUMBER'I5)        TSTR216
      GO TO 3000                                                        TSTR217
C                                                                       TSTR218
C                   END OF INPUT PARAMETERS FOR STORAGE UNITS           TSTR219
C                                                                       TSTR220
C                                                                       TSTR221
C------------------ COMPUTE DEPTH/STORAGE RELATION (ARRAY) -------------TSTR222
C                                                                       TSTR223
C                   NOTE                                                TSTR224
C                    RUBBER BAG AND INTRASYSTEM DO NOT HAVE 'DEPTH'     TSTR225
C                                                                       TSTR226
C                   BRANCH TO STORAGE TYPE (ISTTYP)                     TSTR227
C                                                                       TSTR228
 3000   K = ISTTYP(KSTOR)                                               TSTR229
      GO TO (3100,3200,3200, 904, 904), K                               TSTR230
C                                                                       TSTR231
C---------          A)  FOR 'NATURAL' RESERVOIR                         TSTR232
C                                                                       TSTR233
 3100   DDEPTH = DEPMAX(KSTOR)/10.0                                     TSTR234
      J = ISTOUT(KSTOR)                                                 TSTR235
      IF (J.EQ.2.OR.J.EQ.3.OR.J.EQ.9) DDEPTH = WEIRHT/3.0               TSTR236
        DUMDEP(1) = 0.0                                                 TSTR237
        DEPTH  = 0.0                                                    TSTR238
C                                                                       TSTR239
      CALL TINTRP(ADEPTH, AASURF, 11, DEPTH, AREA, KFLAG)               TSTR240
C                                                                       TSTR241
      IF (KFLAG .NE. 0)  GO TO 901                                      TSTR242
        AREA2  = AREA                                                   TSTR243
        DUMSTR(1) = 0.0                                                 TSTR244
      DO 3150  II=2,11                                                  TSTR245
        AREA1  = AREA2                                                  TSTR246
      IF ((J.EQ.2.OR.J.EQ.3.OR.J.EQ.9).AND.II.EQ.5) DDEPTH =            TSTR247
     * (DEPMAX(KSTOR) - WEIRHT)/7.0                                     TSTR248
        DUMDEP(II) = DUMDEP(II-1) + DDEPTH                              TSTR249
        DEPTH  = DUMDEP(II)                                             TSTR250
C                                                                       TSTR251
      CALL TINTRP(ADEPTH, AASURF, 11, DEPTH, AREA, KFLAG)               TSTR252
C                                                                       TSTR253
      IF (KFLAG .NE. 0)  GO TO 901                                      TSTR254
        AREA2  = AREA                                                   TSTR255
 3150   DUMSTR(II) = DUMSTR(II-1) + 0.5*DDEPTH*(AREA1+AREA2)            TSTR256
      WRITE(6,631)                                                      TSTR257
  631 FORMAT('0', 20X, 4('DEPTH(FT) STOR(CU.FT)', 4X))                  TSTR258
      WRITE(6,632)  (DUMDEP(II), DUMSTR(II),  II=1,11)                  TSTR259
  632 FORMAT(   ' ', 18X, F9.2, F11.0, 5X, F9.2, F11.0, 5X,             TSTR260
     *                    F9.2, F11.0, 5X, F9.2, F11.0)                 TSTR261
      GO TO 3300                                                        TSTR262
C                                                                       TSTR263
C---------          B)  FOR MAN-MADE RESERVOIR                          TSTR264
C                                                                       TSTR265
 3200   DDEPTH = DEPMAX(KSTOR)/10.0                                     TSTR266
      J = ISTOUT(KSTOR)                                                 TSTR267
      IF (J.EQ.2.OR.J.EQ.3.OR.J.EQ.9) DDEPTH = WEIRHT/3.0               TSTR268
        DUMDEP(1) = 0.0                                                 TSTR269
        DUMSTR(1) = 0.0                                                 TSTR270
      DO 3250  II=2,11                                                  TSTR271
      IF ((J.EQ.2.OR.J.EQ.3.OR.J.EQ.9).AND.II.EQ.5) DDEPTH =            TSTR272
     * (DEPMAX(KSTOR) - WEIRHT)/7.0                                     TSTR273
        DUMDEP(II) = DUMDEP(II-1) + DDEPTH                              TSTR274
 3250   DUMSTR(II) = (BASEA + 0.5*BASEC*DUMDEP(II)*COTSLO)*DUMDEP(II)   TSTR275
      WRITE(6,631)                                                      TSTR276
      WRITE(6,632)  (DUMDEP(II), DUMSTR(II),  II=1,11)                  TSTR277
C                                                                       TSTR278
 3300 DO 3350  II=1,11                                                  TSTR279
        BSTOR(KSTOR,II)  = DUMSTR(II)                                   TSTR280
 3350   BDEPTH(KSTOR,II) = DUMDEP(II)                                   TSTR281
C                                                                       TSTR282
C                   END OF DEPTH/STORAGE COMPUTATIONS                   TSTR283
C                                                                       TSTR284
C------------------ BRANCH TO STORAGE MODE (ISTMOD) --------------------TSTR285
C                                                                       TSTR286
        K = ISTMOD(KSTOR)                                               TSTR287
      GO TO (4000, 905, 905, 905), K                                    TSTR288
C                                                                       TSTR289
C------------------ COMPUTE AND PRINT ROUTING PARAMETERS -------------- TSTR290
C                                                                       TSTR291
C                   BRANCH TO OUTLET TYPE (ISTOUT)                      TSTR292
C                                                                       TSTR293
 4000   K = ISTOUT(KSTOR)                                               TSTR294
      GO TO (4100,4200, 906, 906, 8000,4600, 906, 906,4900), K          TSTR295
C                                                                       TSTR296
C-------------      COMPUTE AND PRINT ROUTING PARAMETERS      --------- TSTR297
C                                                                       TSTR298
C---------          A)  FOR ORIFICE OUTLET                              TSTR299
C                                                                       TSTR300
 4100   DT2    = 0.5*DT                                                 TSTR301
      DO 4150  II=1,11                                                  TSTR302
        DEPTH  = DUMDEP(II)                                             TSTR303
        STOR   = DUMSTR(II)                                             TSTR304
        QOUT   = CDAOUT*SQRT(64.4*DEPTH)                                TSTR305
C                                                                       TSTR306
        AO2DT2(KSTOR,II) = QOUT*DT2                                     TSTR307
 4150   ATERM(KSTOR,II)  = QOUT*DT2 + STOR                              TSTR308
      WRITE(6,641)  DT, (ATERM(KSTOR,II), II=1,11),                     TSTR309
     *                  (AO2DT2(KSTOR,II), II=1,11)                     TSTR310
  641 FORMAT('0', 20X, 'THE TWO SETS OF 11 STORAGE PARAMETERS, FOR DT ='TSTR311
     *       , F10.3, ' SEC., ARE..',  /, '0', 11X, 'ATERM.. ',         TSTR312
     *                11F10.0,  /, ' ', 11X, 'AO2DT2..', 11F10.0)       TSTR313
      GO TO 8000                                                        TSTR314
C                                                                       TSTR315
C---------          B)  FOR WEIR OUTLET                                 TSTR316
C                                                                       TSTR317
 4200   DT2    = 0.5*DT                                                 TSTR318
      DO 4250  II=1,11                                                  TSTR319
        DEPTH  = DUMDEP(II)                                             TSTR320
        STOR   = DUMSTR(II)                                             TSTR321
        H      = DEPTH - WEIRHT                                         TSTR322
        QOUT   = 0.0                                                    TSTR323
      IF (H .GT. 0.0)  QOUT = WEIRL*3.33*H*SQRT(H)                      TSTR324
C                                                                       TSTR325
        AO2DT2(KSTOR,II) = QOUT*DT2                                     TSTR326
 4250   ATERM(KSTOR,II)  = QOUT*DT2 + STOR                              TSTR327
      WRITE(6,641)  DT, (ATERM(KSTOR,II), II=1,11),                     TSTR328
     *                  (AO2DT2(KSTOR,II), II=1,11)                     TSTR329
      GO TO 8000                                                        TSTR330
C                                                                       TSTR331
C--------------     CHECK BUFFER VOLUME FOR PUMPED OUTFLOW     ---------TSTR332
C                                                                       TSTR333
 4600   DSTRT = DSTART(KSTOR)                                           TSTR334
      CALL TINTRP(DUMDEP, DUMSTR, 11, DSTRT, STORHI, KFLAG)             TSTR335
C                                                                       TSTR336
      IF (KFLAG .NE. 0)  GO TO 901                                      TSTR337
C                                                                       TSTR338
        DSTP = DSTOP(KSTOR)                                             TSTR339
      CALL TINTRP(DUMDEP, DUMSTR, 11, DSTP, STORLO, KFLAG)              TSTR340
C                                                                       TSTR341
      IF (KFLAG .NE. 0)  GO TO 901                                      TSTR342
        STORDV = STORHI - STORLO                                        TSTR343
        PUMPDV = QPUMP(KSTOR)*DT                                        TSTR344
        DVR    = STORDV/PUMPDV                                          TSTR345
      IF (DVR .LT. 1.0)  GO TO 4650                                     TSTR346
C                                                                       TSTR347
      WRITE(6,646)  DVR                                                 TSTR348
  646 FORMAT('0', 15X, 'STORAGE BETWEEN LEVELS DSTART AND DSTOP =',     TSTR349
     *       F7.3, ' TIMES (QPUMP*DT)')                                 TSTR350
      GO TO 8000                                                        TSTR351
C                                                                       TSTR352
 4650 WRITE(6,647)  STORHI, STORLO, STORDV, PUMPDV                      TSTR353
  647 FORMAT('0',20X, 'AT LEVEL DSTART, STORAGE    =', F10.0,' CU.FT',/,TSTR354
     *       ' ',20X, 'AT LEVEL DSTOP,  STORAGE    =', F10.0,' CU.FT',/,TSTR355
     *       ' ',20X, 'DIFFERENCE = BUFFER STORAGE =', F10.0,' CU.FT',/,TSTR356
     *   '0',16X, 'CF. VOLUME PUMPED / TIME-STEP   =', F10.0,' CU.FT',/,TSTR357
     *   '0',10X, 'A RELIABLE MODEL REQUIRES THE VOLUME PUMPED / TIME-',TSTR358
     *   'STEP TO BE LESS THAN THE BUFFER STORAGE', /,                  TSTR359
     *   ' ',10X, 'THEREFORE ONE OF THE FOLLOWING AMENDMENTS SHOULD ',  TSTR360
     *   'PROBABLY BE MADE TO THE INPUT DATA -', /,                     TSTR361
     *   ' ',15X, 'A)  REDUCE QPUMP RATE', /,                           TSTR362
     *   ' ',15X, 'B)  REDUCE DSTOP LEVEL', /,                          TSTR363
     *   ' ',15X, 'C)  INCREASE DSTART LEVEL', /,                       TSTR364
     *   ' ',15X, 'D)  INCREASE RESERVOIR PLAN AREAS', /,               TSTR365
     *   '0', 2X, '****    FOR THE ABOVE REASONS, THE FOLLOWING OUTPUT',TSTR366
     *   ' IS NOT NECESSARILY RELIABLE')                                TSTR367
      GO TO 8000                                                        TSTR368
C                                                                       TSTR369
C---------          I)  FOR WEIR AND ORIFICE OUTLETS COMBINED           TSTR370
C                                                                       TSTR371
 4900 DT2 = 0.5*DT                                                      TSTR372
      DO 4950 II=1,11                                                   TSTR373
      DEPTH = DUMDEP(II)                                                TSTR374
      STOR = DUMSTR(II)                                                 TSTR375
      QOUT = 0.0                                                        TSTR376
      DD = DEPTH-ORIFHT                                                 TSTR377
      IF (DD.GT.0.0) QOUT=QOUT+CDAOUT*SQRT(64.4*DD)                     TSTR378
      OUT1(KSTOR,II) = QOUT*DT2                                         TSTR379
      H = DEPTH-WEIRHT                                                  TSTR380
      IF (H.GT.0.0) QOUT=QOUT+WEIRL*3.33*H*SQRT(H)                      TSTR381
      AO2DT2(KSTOR,II) = QOUT*DT2                                       TSTR382
 4950 ATERM(KSTOR,II) = QOUT*DT2+STOR                                   TSTR383
      WRITE (6,641) DT,(ATERM(KSTOR,II),II=1,11),                       TSTR384
     1 (AO2DT2(KSTOR,II),II=1,11)                                       TSTR385
      GO TO 8000                                                        TSTR386
C                                                                       TSTR387
C------------------ READ RESERVOIR INITIAL CONDITIONS ------------------TSTR388
C                                                                       TSTR389
C                   STORO  = STORAGE (CU.FT.) AT T = 0                  TSTR390
C                   QOUTO  = OUTFLOW RATE (CFS) AT T = 0                TSTR391
 8000 READ(5,551)  STORO(KSTOR), QOUTO(KSTOR)                           TSTR392
  551 FORMAT(2F10.2)                                                    TSTR393
      STORL(KSTOR)=STORO(KSTOR)                                         TSTR394
C                                                                       TSTR395
C------------------ READ STORAGE UNIT UNIT COSTS -----------------------TSTR396
C                                                                       TSTR397
      READ(5,561)  CPCUYD(KSTOR), CPACRE(KSTOR), CPS(KSTOR)             TSTR398
  561 FORMAT(F10.2, 2F10.0)                                             TSTR399
C                                                                       TSTR400
        IFLOOD(KSTOR) = 0                                               TSTR401
C                                                                       TSTR402
 8888 CONTINUE                                                          TSTR403
C                                                                       TSTR404
      GO TO 9999                                                        TSTR405
C                                                                       TSTR406
C------------------ ERROR MESSAGES -------------------------------------TSTR407
C                                                                       TSTR408
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     TSTR409
      WRITE(6,691)                                                      TSTR410
  691 FORMAT('0 *** TERMINATE - INPUT TO TINTRP PROCEDURE IS LESS THAN LTSTR411
     *OWEST VALUE ON CURVE (IN SUBRT. TSTRDT)')                         TSTR412
      STOP                                                              TSTR413
C                                                                       TSTR414
  902 WRITE(6,692)                                                      TSTR415
  692 FORMAT('0 *** TERMINATE - INPUT TO TINTRP PROCEDURE IS GREATER THATSTR416
     *N LARGEST VALUE ON CURVE (IN SUBRT. TSTRDT)')                     TSTR417
      STOP                                                              TSTR418
C                                                                       TSTR419
  903 WRITE(6,693)  KSTOR, DEPMAX(KSTOR), ADEPTH(11)                    TSTR420
  693 FORMAT('0 *** FOR RESERVOIR NO.', I4,                             TSTR421
     *                                  ', THE MAX. DEPTH, DEPMAX =',   TSTR422
     * F7.2, ' FT, IS OUTSIDE DEPTH PARAMETER RANGE.  LARGEST DEPTH PARATSTR423
     *METER, ADEPTH(11) =', F7.2)                                       TSTR424
      STOP                                                              TSTR425
C                                                                       TSTR426
  904 WRITE(6,694)  ISTTYP(KSTOR), KSTOR                                TSTR427
  694 FORMAT('0 *** ISTTYP =', I3, ', IN RESERVOIR NO.', I4,            TSTR428
     * ', IS OF A TYPE NOT PRESENTLY MODELED')                          TSTR429
      STOP                                                              TSTR430
C                                                                       TSTR431
  905 WRITE(6,695)  ISTMOD(KSTOR), KSTOR                                TSTR432
  695 FORMAT('0 *** ISTMOD =', I3, ', IN RESERVOIR NO.', I4,            TSTR433
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    TSTR434
      STOP                                                              TSTR435
C                                                                       TSTR436
  906 WRITE(6,696)  ISTOUT(KSTOR), KSTOR                                TSTR437
  696 FORMAT('0 *** ISTOUT =', I3, ', IN RESERVOIR NO.', I4,            TSTR438
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    TSTR439
      STOP                                                              TSTR440
C                                                                       TSTR441
  907 WRITE(6,697)  ISTINF, KSTOR                                       TSTR442
  697 FORMAT('0 *** ISTINF =', I3, ', IN RESERVOIR NO.', I4,            TSTR443
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    TSTR444
      STOP                                                              TSTR445
C                                                                       TSTR446
C                                                                       TSTR447
 9999 RETURN                                                            TSTR448
      END                                                               TSTR449
C=======================================================================TSTR450
