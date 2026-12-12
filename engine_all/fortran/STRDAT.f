      SUBROUTINE STRDAT                                                 STRD  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           STRD  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       STRD  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              STRD  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    STRD  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        STRD  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTDF,TRIBA,SEDA,   STRD  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, STRD  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    STRD  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     STRD 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          STRD 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  STRD 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      STRD 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      STRD 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      STRD 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         STRD 16
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          STRD 17
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    STRD 18
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 STRD 19
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      STRD 20
     *  DUMSTR(11),DUMDEP(11),                                          STRD 21
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       STRD 22
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             STRD 23
     *  ISTMOD,ISTTYP,ISTOUT,                                           STRD 24
     *  QPUMP,DSTART,DSTOP,                                             STRD 25
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          STRD 26
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           STRD 27
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         STRD 28
      COMMON  /TBLK/DT,NDT,KDT                                          STRD 29
      DIMENSION  NUE(3)                                                 STRD 30
      DT=DT*60.0                                                        STRD 31
C                                                                       STRD 32
      READ(5,501)  ISTMOD, ISTTYP, ISTOUT                               STRD 33
  501 FORMAT(10I5)                                                      STRD 34
C                                                                       STRD 35
C                   NOTE..   OPERATIONAL OPTIONS INDICATED BY '*'       STRD 36
C                                                                       STRD 37
C                   ISTMOD = STORAGE MODE (ROUTING, HOLDING, ETC)       STRD 38
C               *          = 1 = IN-LINE                                STRD 39
C                          = 2 = OFF-LINE                               STRD 40
C                          = 3 = INTRASYSTEM                            STRD 41
C                          = 4 = REROUTING                              STRD 42
C                   ISTTYP = STORAGE STRUCTURE (NATURAL, TANK, BAG)     STRD 43
C               *          = 1 = IRREGULAR (NATURAL) RESERVOIR          STRD 44
C               *          = 2 = GEOMETRIC (REGULAR) RESERVOIR - COVEREDSTRD 45
C               *          = 3 = GEOMETRIC (REGULAR) RESERVOIR - UNCOVERSTRD 46
C                          = 4 = INTRASYSTEM                            STRD 47
C                          = 5 = RUBBER BAG                             STRD 48
C-EXCLUDED          ISTEXS = EXCESS FLOW HANDLING (BYPASS, BACK-UP, FLOOSTRD 49
C-EXCLUDED                 = 1 = BYPASS FRACTION CONTINUOUSLY, UNDER GRASTRD 50
C-EXCLUDED                 = 2 = BYPASS FRACTION CONTINUOUSLY, CONTROLLESTRD 51
C-EXCLUDED                 = 3 = BYPASS ALL, AFTER SURCHARGE BEGINS (CONSTRD 52
C-EXCLUDED                 = 4 = BACK UP                                STRD 53
C-EXCLUDED                 = 5 = PASS THROUGH (UNDER HEAD)              STRD 54
C-EXCLUDED      *          = 6 = FLOODS (AND SIMULATION TERMINATES)     STRD 55
C                   ISTOUT = OUTLET TYPE (GRAVITY, PUMP)                STRD 56
C               *          = 1 = GRAVITY WITH FIXED ORIFICE             STRD 57
C               *          = 2 = GRAVITY WITH FIXED WEIR                STRD 58
C                          = 3 = GRAVITY WITH FIXED SIDE-WEIR           STRD 59
C                          = 4 = GRAVITY WITH FIXED SIPHON              STRD 60
C                          = 5 = NEW PUMPS                              STRD 61
C               *          = 6 = EXISTING PUMPS                         STRD 62
C                          = 7 = ADJUSTABLE VALVE WITH GRAVITY          STRD 63
C                          = 8 = SLUICE GATE WITH GRAVITY               STRD 64
C-EXCLUDED          ISTBUP = BACK-UP EFFECTS (YES/NO)                   STRD 65
C-EXCLUDED                 = 1 = NO                                     STRD 66
C-EXCLUDED                 = 2 = YES, UPSTREAM OF INLET POINT           STRD 67
C-EXCLUDED                 = 3 = YES, UPSTREAM OF OUTLET POINT          STRD 68
C                                                                       STRD 69
      WRITE(6,602)  ISTOUT, ISTMOD, ISTTYP                              STRD 70
  602 FORMAT(' ', 20X, 'CHARACTERISTICS OF STORAGE UNIT ARE',           STRD 71
     *       /,  ' ', 25X, 'OUTLET TYPE  =',  I3,                       STRD 72
     *       /,  ' ', 25X, 'STORAGE MODE =', I3,                        STRD 73
     *       /,  ' ', 25X, 'STORAGE TYPE =',  I3)                       STRD 74
C                                                                       STRD 75
C                   IPOL   = 1 = SOLIDS PRESENT (100% EFFICIENT PLUG FLOSTRD 76
C                          = 2 = SOLIDS PRESENT (100% EFFICIENT MIXING) STRD 77
C                   IPRINT = 0 = NO PRINTOUT EACH TIME-STEP (SUMMARY POSSTRD 78
C                          = 1 = PRINTOUT ALL TIME-STEP SOLUTIONS (EACH STRD 79
C                   ICOST  = 0 = NO COST SUMMARY                        STRD 80
C                   ICOST  = 1 = COST SUMMARY INCLUDED                  STRD 81
C                                                                       STRD 82
      READ(5,502)  IPOL, ISPRIN                                         STRD 83
  502 FORMAT(2I10)                                                      STRD 84
      WRITE(6,603)  IPOL, ISPRIN                                        STRD 85
  603 FORMAT('0', 20X, 'IPOL =', I2, ', PRINT CONTROL (ISPRIN) =', I2)  STRD 86
C                                                                       STRD 87
C---------          READ RESERVOIR PARAMETERS                           STRD 88
C                                                                       STRD 89
C                                                                       STRD 90
C                   BRANCH TO STORAGE TYPE (ISTTYP)                     STRD 91
C                                                                       STRD 92
 1000 IF (ISTTYP .EQ. 1)  GO TO 1100                                    STRD 93
      IF (ISTTYP .EQ. 2)  GO TO 1200                                    STRD 94
      IF (ISTTYP .EQ. 3)  GO TO 1200                                    STRD 95
CC    IF (ISTTYP .EQ. 4)  GO TO                                         STRD 96
CC    IF (ISTTYP .EQ. 5)  GO TO                                         STRD 97
      GO TO 904                                                         STRD 98
C                                                                       STRD 99
C                   A)  FOR IRREGULAR (NATURAL) RESERVOIR               STRD100
C                                                                       STRD101
 1100 READ(5,511)  DEPMAX, ICL2                                         STRD102
  511 FORMAT(F10.2, I10)                                                STRD103
C                   DEPMAX = MAX. ALLOWABLE DEPTH IN RESERVOIR (FT.)    STRD104
      WRITE(6,611)  DEPMAX                                              STRD105
  611 FORMAT('0', 20X, 'NATURAL RESERVOIR, WITH MAX. DEPTH =', F7.2,    STRD106
     *' FT.',10X,  ' 11 DEPTH/AREA PARAMETERS ARE', /,                  STRD107
     *       ' ', 25X, 4('DEPTH(FT) AREA(SQ.FT)', 4X))                  STRD108
      READ(5,512)  (ADEPTH(I), AASURF(I),  I=1,11)                      STRD109
  512 FORMAT(4(F10.2, F10.0))                                           STRD110
C                   ADEPTH = DATA DEPTH (FT), 0 - DEPMAX.               STRD111
C                   AASURF = DATA SURF. AREA OF NAT. RESERVOIR (SQ. FT.)STRD112
      WRITE(6,612)  (ADEPTH(I), AASURF(I),  I=1,11)                     STRD113
  612 FORMAT(   ' ', 23X, F10.2, F10.0, 5X, F10.2, F10.0, 5X,           STRD114
     *                    F10.2, F10.0, 5X, F10.2, F10.0)               STRD115
      IF (ADEPTH(11) .LT. DEPMAX)  GO TO 903                            STRD116
C                                                                       STRD117
      CALL INTERP(ADEPTH,AASURF,11,DEPMAX,APLAN,KFLAG)                  STRD118
C                                                                       STRD119
      IF (KFLAG .NE. 0)  GO TO 901                                      STRD120
        APLAN = APLAN*1.25                                              STRD121
      GO TO 2000                                                        STRD122
C                                                                       STRD123
C                   B)  FOR REGULAR (MAN-MADE) RESERVOIR                STRD124
C                                                                       STRD125
 1200 READ(5,511)  DEPMAX, ICL2                                         STRD126
      READ(5,513)  BASEA, BASEC, COTSLO                                 STRD127
  513 FORMAT(2F10.0, F10.5)                                             STRD128
C                   BASEA  = BASE AREA OF RESERVOIR (SQ.FT.)            STRD129
C                   BASEC  = BASE CIRCUMF. OF RESERVOIR (FT.)           STRD130
C                   COTSLO = COTAN OF SIDESLOPE ANGLE (HORIZ/VERT)      STRD131
      ADEPTH(1)=0.0                                                     STRD132
      AASURF(1)=BASEA                                                   STRD133
      DO 1  MMM=2,11                                                    STRD134
      ADEPTH(MMM)=ADEPTH(MMM-1)+DEPMAX/10.0                             STRD135
      AASURF(MMM)=BASEA                                                 STRD136
    1 CONTINUE                                                          STRD137
        APLAN = (BASEA + BASEC*COTSLO*DEPMAX)*1.25                      STRD138
      WRITE(6,613)  DEPMAX, BASEA, BASEC, COTSLO                        STRD139
  613 FORMAT('0', 15X, 'MAN-MADE RESERVOIR, WITH MAX. DEPTH =', F7.2,   STRD140
     *   ' FT.,  AND CHARACTERISTICS',   /, ' ', 25X,                   STRD141
     *       'BASE AREA =', F10.0, ' SQ.FT.,', 7X,                      STRD142
     *       'BASE CIRCUMF. =', F10.0, ' FT.,', 6X,                     STRD143
     *       'COT(SIDESLOPE) =', F10.5)                                 STRD144
C                                                                       STRD145
C---------          READ OUTLET CONTROL DATA                            STRD146
C                                                                       STRD147
C                   BRANCH TO OUTLET TYPE (ISTOUT)                      STRD148
C                                                                       STRD149
 2000 IF (ISTOUT .EQ. 1)  GO TO 2100                                    STRD150
      IF (ISTOUT .EQ. 2)  GO TO 2200                                    STRD151
CC    IF (ISTOUT .EQ. 3)  GO TO                                         STRD152
CC    IF (ISTOUT .EQ. 4)  GO TO                                         STRD153
CC    IF (ISTOUT .EQ. 5)  GO TO                                         STRD154
      IF (ISTOUT .EQ. 6)  GO TO 2600                                    STRD155
CC    IF (ISTOUT .EQ. 7)  GO TO                                         STRD156
CC    IF (ISTOUT .EQ. 8)  GO TO                                         STRD157
      GO TO 906                                                         STRD158
C                                                                       STRD159
C                   A)  OUTLET BY GRAVITY WITH FIXED ORIFICE            STRD160
C                                                                       STRD161
 2100 READ(5,521)  CDAOUT                                               STRD162
  521 FORMAT(F10.3)                                                     STRD163
C                   CDAOUT = OUTLET ORIFICE AREA * DISCHARGE COEFFICIENTSTRD164
      WRITE(6,621)  CDAOUT, DT                                          STRD165
  621 FORMAT(' ', 20X, 'RESERVOIR OUTLET CONTROL BY GRAVITY WITH FIXED OSTRD166
     *RIFICE', /, ' ', 20X, 'ORIFICE AREA*CD =', F10.3, ' SQ.FT,  DT =',STRD167
     *F10.2, ' SEC. (FROM INPUT HYDROGRAPH)', /, ' ', 20X, 'NOTE..', /, STRD168
     *' ', 23X, 'ORIFICE CENTERLINE ASSUMED AT TANK DEPTH = 0, WHEN STORSTRD169
     *AGE = 0')                                                         STRD170
        QOMAX = CDAOUT*SQRT(64.4*DEPMAX)                                STRD171
C                                                                       STRD172
      GO TO 3000                                                        STRD173
C                                                                       STRD174
C                   B)  OUTLET BY GRAVITY WITH FIXED WEIR               STRD175
C                                                                       STRD176
 2200 READ(5,522)  WEIRHT, WEIRL                                        STRD177
  522 FORMAT(2F10.3)                                                    STRD178
C                   WEIRHT = RES. DEPTH (FT) WHEN SURF. AT WEIR ELEV.   STRD179
C                   WEIRL  = WEIR LENGTH (FT)                           STRD180
C                   WEIRQ  = 3.33*(DEPTH-WEIRHT)**1.5  (CFS/FT)         STRD181
      WRITE(6,622)  WEIRHT, WEIRL, DT                                   STRD182
  622 FORMAT(' ', 20X, 'RESERVOIR OUTLET CONTROL BY GRAVITY WITH FIXED WSTRD183
     *EIR', /, ' ', 20X, 'WEIR HEIGHT =', F6.2, ' FT, WEIR LENGTH =',   STRD184
     * F7.2, ' FT,  DT =', F10.2, ' SEC. (FROM INPUT HYDROGRAPH)')      STRD185
        QOMAX = WEIRL*3.33*(DEPMAX-WEIRHT)**1.5                         STRD186
C                                                                       STRD187
      GO TO 3000                                                        STRD188
C                                                                       STRD189
C                   F) OUTLET BY EXISTING PUMPS                         STRD190
C                                                                       STRD191
 2600 READ(5,526)  QPUMP,DSTART,DSTOP                                   STRD192
  526 FORMAT(3F10.3)                                                    STRD193
C                   QPUMP  = CONSTANT PUMPED OUTFLOW RATE (CFS)         STRD194
C                   DSTART = RESERVOIR DEPTH AT START OF PUMPING (FT)   STRD195
C                   DSTOP  = RESERVOIR DEPTH AT END   OF PUMPING (FT)   STRD196
      WRITE(6,626)  QPUMP,DSTART,DSTOP                                  STRD197
  626 FORMAT(' ', 20X, 'RESERVOIR OUTFLOW BY FIXED-RATE PUMPING', /,    STRD198
     *       ' ', 20X, 'PUMPING RATE =', F7.2, ' CFS, PUMPING START',   STRD199
     *       ' DEPTH =', F6.2, ' FT, PUMPING STOP DEPTH =', F6.2, ' FT')STRD200
        QOMAX = QPUMP                                                   STRD201
      IF (DSTART .GT. DSTOP)  GO TO 3000                                STRD202
C                                                                       STRD203
        DSTOP = DSTART - 0.5                                            STRD204
      WRITE(6,627)                                                      STRD205
  627 FORMAT('0****** WARNING. STOP DEPTH SHOULD BE LESS THAN START',   STRD206
     *       ' DEPTH', /, ' ', 10X, 'RESET STOP DEPTH TO', F6.2, ' FT') STRD207
      GO TO 3000                                                        STRD208
C                                                                       STRD209
C                   END OF INPUT PARAMETERS FOR STORAGE UNITS           STRD210
C                                                                       STRD211
C                                                                       STRD212
C------------------ COMPUTE DEPTH/STORAGE RELATION (ARRAY) -------------STRD213
C                                                                       STRD214
C                   NOTE                                                STRD215
C                    RUBBER BAG AND INTRASYSTEM DO NOT HAVE 'DEPTH'     STRD216
C                                                                       STRD217
C                   BRANCH TO STORAGE TYPE (ISTTYP)                     STRD218
C                                                                       STRD219
 3000 IF (ISTTYP .EQ. 1)  GO TO 3100                                    STRD220
      IF (ISTTYP .EQ. 2)  GO TO 3200                                    STRD221
      IF (ISTTYP .EQ. 3)  GO TO 3200                                    STRD222
CC    IF (ISTTYP .EQ. 4)  GO TO                                         STRD223
CC    IF (ISTTYP .EQ. 5)  GO TO                                         STRD224
      GO TO 904                                                         STRD225
C                                                                       STRD226
C---------          A)  FOR 'NATURAL' RESERVOIR                         STRD227
C                                                                       STRD228
 3100   DDEPTH = DEPMAX/10.0                                            STRD229
      IF (ISTOUT .EQ. 2 .OR. ISTOUT .EQ. 3)                             STRD230
     *  DDEPTH = WEIRHT/3.0                                             STRD231
        DUMDEP(1) = 0.0                                                 STRD232
        DEPTH  = 0.0                                                    STRD233
C                                                                       STRD234
      CALL INTERP(ADEPTH, AASURF, 11, DEPTH, AREA, KFLAG)               STRD235
C                                                                       STRD236
      IF (KFLAG .NE. 0)  GO TO 901                                      STRD237
        AREA2  = AREA                                                   STRD238
        DUMSTR(1) = 0.0                                                 STRD239
      DO 3150  I=2,11                                                   STRD240
        AREA1  = AREA2                                                  STRD241
      IF ((ISTOUT .EQ. 2 .OR. ISTOUT .EQ. 3) .AND.                      STRD242
     *  (I .EQ. 5))  DDEPTH = (DEPMAX - WEIRHT)/7.0                     STRD243
        DUMDEP(I) = DUMDEP(I-1) + DDEPTH                                STRD244
        DEPTH  = DUMDEP(I)                                              STRD245
C                                                                       STRD246
      CALL INTERP(ADEPTH, AASURF, 11, DEPTH, AREA, KFLAG)               STRD247
C                                                                       STRD248
      IF (KFLAG .NE. 0)  GO TO 901                                      STRD249
        AREA2  = AREA                                                   STRD250
 3150   DUMSTR(I) = DUMSTR(I-1) + 0.5*DDEPTH*(AREA1+AREA2)              STRD251
      WRITE(6,631)                                                      STRD252
  631 FORMAT(' ', 20X, 4('DEPTH(FT) STOR(CU.FT)', 4X))                  STRD253
      WRITE(6,632)  (DUMDEP(I), DUMSTR(I),  I=1,11)                     STRD254
  632 FORMAT(   ' ', 18X, F9.2, F11.0, 5X, F9.2, F11.0, 5X,             STRD255
     *                    F9.2, F11.0, 5X, F9.2, F11.0)                 STRD256
      GO TO 3300                                                        STRD257
C                                                                       STRD258
C---------          B)  FOR MAN-MADE RESERVOIR                          STRD259
C                                                                       STRD260
 3200   DDEPTH = DEPMAX/10.0                                            STRD261
      IF (ISTOUT .EQ. 2 .OR. ISTOUT .EQ. 3)                             STRD262
     *  DDEPTH = WEIRHT/3.0                                             STRD263
        DUMDEP(1) = 0.0                                                 STRD264
      DEPTH = 0.0                                                       STRD265
        DUMSTR(1) = 0.0                                                 STRD266
      DO 3250  I=2,11                                                   STRD267
      IF ((ISTOUT .EQ. 2 .OR. ISTOUT .EQ. 3) .AND.                      STRD268
     *  (I .EQ. 5))  DDEPTH = (DEPMAX - WEIRHT)/7.0                     STRD269
        DUMDEP(I) = DUMDEP(I-1) + DDEPTH                                STRD270
 3250   DUMSTR(I) = (BASEA + 0.5*BASEC*DUMDEP(I)*COTSLO)*DUMDEP(I)      STRD271
      WRITE(6,631)                                                      STRD272
      WRITE(6,632)  (DUMDEP(I), DUMSTR(I),  I=1,11)                     STRD273
C                                                                       STRD274
 3300 DO 3350  I=1,11                                                   STRD275
        BSTOR(I)  = DUMSTR(I)                                           STRD276
 3350   BDEPTH(I) = DUMDEP(I)                                           STRD277
C                                                                       STRD278
C     CALL INTERP(BDEPTH,BSTOR,11,DEPMAX,STORMX,KFLAG)                  STRD279
      STORMX=BSTOR(11)                                                  STRD280
C                                                                       STRD281
C     IF (KFLAG .NE. 0)  GO TO 901                                      STRD282
C                                                                       STRD283
C                   END OF DEPTH/STORAGE COMPUTATIONS                   STRD284
C                                                                       STRD285
C------------------ BRANCH TO STORAGE MODE (ISTMOD) --------------------STRD286
C                                                                       STRD287
      IF (ISTMOD .EQ. 1)  GO TO 4000                                    STRD288
CC    IF (ISTMOD .EQ. 2)  GO TO                                         STRD289
CC    IF (ISTMOD .EQ. 3)  GO TO                                         STRD290
CC    IF (ISTMOD .EQ. 4)  GO TO                                         STRD291
      GO TO 905                                                         STRD292
C                                                                       STRD293
C------------------ COMPUTE AND PRINT ROUTING PARAMETERS -------------- STRD294
C                                                                       STRD295
C                   BRANCH TO OUTLET TYPE (ISTOUT)                      STRD296
C                                                                       STRD297
 4000 IF (ISTOUT .EQ. 1)  GO TO 4100                                    STRD298
      IF (ISTOUT .EQ. 2)  GO TO 4200                                    STRD299
CC    IF (ISTOUT .EQ. 3)  GO TO                                         STRD300
CC    IF (ISTOUT .EQ. 4)  GO TO                                         STRD301
      IF (ISTOUT .EQ. 5)  GO TO 8000                                    STRD302
      IF (ISTOUT .EQ. 6)  GO TO 4600                                    STRD303
CC    IF (ISTOUT .EQ. 7)  GO TO                                         STRD304
CC    IF (ISTOUT .EQ. 8)  GO TO                                         STRD305
      GO TO 906                                                         STRD306
C                                                                       STRD307
C------------       COMPUTE AND PRINT ROUTING PARAMETERS      --------- STRD308
C                                                                       STRD309
C---------          A)  FOR ORIFICE OUTLET                              STRD310
C                                                                       STRD311
 4100   DT2    = 0.5*DT                                                 STRD312
      DO 4150  I=1,11                                                   STRD313
        DEPTH  = DUMDEP(I)                                              STRD314
        STOR   = DUMSTR(I)                                              STRD315
        QOUT   = CDAOUT*SQRT(64.4*DEPTH)                                STRD316
C                                                                       STRD317
        AO2DT2(I) = QOUT*DT2                                            STRD318
 4150   ATERM(I)  = QOUT*DT2 + STOR                                     STRD319
      WRITE(6,641)  DT, (ATERM(I), I=1,11),                             STRD320
     *                  (AO2DT2(I), I=1,11)                             STRD321
  641 FORMAT(' ', 20X, 'THE TWO SETS OF 11 STORAGE PARAMETERS, FOR DT ='STRD322
     *       , F10.3, ' SEC., ARE..',  /, ' ', 11X, 'ATERM.. ',         STRD323
     *                11F10.0,  /, ' ', 11X, 'AO2DT2..', 11F10.0)       STRD324
      GO TO 8000                                                        STRD325
C                                                                       STRD326
C---------          B)  FOR WEIR OUTLET                                 STRD327
C                                                                       STRD328
 4200   DT2    = 0.5*DT                                                 STRD329
      DO 4250  I=1,11                                                   STRD330
        DEPTH  = DUMDEP(I)                                              STRD331
        STOR   = DUMSTR(I)                                              STRD332
        H      = DEPTH - WEIRHT                                         STRD333
        QOUT   = 0.0                                                    STRD334
      IF (H .GT. 0.0)  QOUT = WEIRL*3.33*H*SQRT(H)                      STRD335
C                                                                       STRD336
        AO2DT2(I) = QOUT*DT2                                            STRD337
 4250   ATERM(I)  = QOUT*DT2 + STOR                                     STRD338
      WRITE(6,641)  DT, (ATERM(I), I=1,11),                             STRD339
     *                  (AO2DT2(I), I=1,11)                             STRD340
      GO TO 8000                                                        STRD341
C                                                                       STRD342
C--------------     CHECK BUFFER VOLUME FOR PUMPED OUTFLOW     ---------STRD343
C                                                                       STRD344
 4600   DSTRT = DSTART                                                  STRD345
      CALL INTERP(DUMDEP, DUMSTR, 11, DSTRT, STORHI, KFLAG)             STRD346
C                                                                       STRD347
      IF (KFLAG .NE. 0)  GO TO 901                                      STRD348
C                                                                       STRD349
        DSTP = DSTOP                                                    STRD350
      CALL INTERP(DUMDEP, DUMSTR, 11, DSTP, STORLO, KFLAG)              STRD351
C                                                                       STRD352
      IF (KFLAG .NE. 0)  GO TO 901                                      STRD353
        STORDV = STORHI - STORLO                                        STRD354
        PUMPDV = QPUMP*DT                                               STRD355
        DVR    = STORDV/PUMPDV                                          STRD356
      IF (DVR .LT. 1.0)  GO TO 4650                                     STRD357
C                                                                       STRD358
      WRITE(6,646)  DVR                                                 STRD359
  646 FORMAT(' ', 20X, 'STORAGE BETWEEN PUMP START AND STOP LEVELS =',  STRD360
     *       F12.2, ' TIMES (QPUMP*DT)')                                STRD361
      GO TO 8000                                                        STRD362
C                                                                       STRD363
 4650 WRITE(6,647)  STORHI, STORLO, STORDV, PUMPDV                      STRD364
  647 FORMAT('0',20X, 'AT LEVEL DSTART, STORAGE    =', F10.0,' CU.FT',/,STRD365
     *       ' ',20X, 'AT LEVEL DSTOP,  STORAGE    =', F10.0,' CU.FT',/,STRD366
     *       ' ',20X, 'DIFFERENCE = BUFFER STORAGE =', F10.0,' CU.FT',/,STRD367
     *   '0',16X, 'CF. VOLUME PUMPED / TIME-STEP   =', F10.0,' CU.FT',/,STRD368
     *   '0',10X, 'A RELIABLE MODEL REQUIRES THE VOLUME PUMPED / TIME-',STRD369
     *   'STEP TO BE LESS THAN THE BUFFER STORAGE', /,                  STRD370
     *   ' ',10X, 'THEREFORE ONE OF THE FOLLOWING AMENDMENTS SHOULD ',  STRD371
     *   'PROBABLY BE MADE TO THE INPUT DATA -', /,                     STRD372
     *   ' ',15X, 'A)  REDUCE QPUMP RATE', /,                           STRD373
     *   ' ',15X, 'B)  REDUCE DSTOP LEVEL', /,                          STRD374
     *   ' ',15X, 'C)  INCREASE DSTART LEVEL', /,                       STRD375
     *   ' ',15X, 'D)  INCREASE RESERVOIR PLAN AREAS', /,               STRD376
     *   '0', 2X, '****    FOR THE ABOVE REASONS, THE FOLLOWING OUTPUT',STRD377
     *   ' IS NOT NECESSARILY RELIABLE')                                STRD378
      GO TO 8000                                                        STRD379
C                                                                       STRD380
C------------------ READ RESERVOIR INITIAL CONDITIONS ------------------STRD381
C                                                                       STRD382
C                   STORO  = STORAGE (CU.FT.) AT T = 0                  STRD383
C                   QOUTO  = OUTFLOW RATE (CFS) AT T = 0                STRD384
 8000 READ(5,551)  STORO, QOUTO                                         STRD385
  551 FORMAT(2F10.2)                                                    STRD386
C                                                                       STRD387
C------------------ READ STORAGE UNIT UNIT COSTS -----------------------STRD388
C                                                                       STRD389
      READ(5,561)  CPCUYD                                               STRD390
  561 FORMAT(F10.2)                                                     STRD391
      WRITE(6,661)  CPCUYD                                              STRD392
  661 FORMAT(' ', 20X, 'ASSUMED UNIT COST (EXCAVATION, LINING, ETC.) =',STRD393
     *       F5.2, ' $/CU.YD.')                                         STRD394
C                                                                       STRD395
 8888 CONTINUE                                                          STRD396
C                                                                       STRD397
      GO TO 9999                                                        STRD398
C                                                                       STRD399
C------------------ ERROR MESSAGES -------------------------------------STRD400
C                                                                       STRD401
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     STRD402
      WRITE(6,691)                                                      STRD403
  691 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS LESS THAN LSTRD404
     *OWEST VALUE ON CURVE (IN SUBRT. STRDAT)')                         STRD405
      STOP                                                              STRD406
C                                                                       STRD407
  902 WRITE(6,692)                                                      STRD408
  692 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS GREATER THASTRD409
     *N LARGEST VALUE ON CURVE (IN SUBRT. STRDAT)')                     STRD410
      STOP                                                              STRD411
C                                                                       STRD412
  903 WRITE(6,693)   DEPMAX, ADEPTH(11)                                 STRD413
  693 FORMAT('0THE MAX. DEPTH, DEPMAX =',                               STRD414
     * F7.2, ' FT, IS OUTSIDE DEPTH PARAMETER RANGE.  LARGEST DEPTH PARASTRD415
     *METER, ADEPTH(11) =', F7.2)                                       STRD416
      STOP                                                              STRD417
C                                                                       STRD418
  904 WRITE(6,694)  ISTTYP                                              STRD419
  694 FORMAT('0 *** ISTTYP =', I3,                                      STRD420
     * ', IS OF A TYPE NOT PRESENTLY MODELED')                          STRD421
      STOP                                                              STRD422
C                                                                       STRD423
  905 WRITE(6,695)  ISTMOD                                              STRD424
  695 FORMAT('0 *** ISTMOD =', I3,                                      STRD425
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    STRD426
      STOP                                                              STRD427
C                                                                       STRD428
  906 WRITE(6,696)  ISTOUT                                              STRD429
  696 FORMAT('0 *** ISTOUT =', I3,                                      STRD430
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    STRD431
      STOP                                                              STRD432
C                                                                       STRD433
  907 WRITE(6,697)  ISTINF                                              STRD434
  697 FORMAT('0 *** ISTINF =', I3,                                      STRD435
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    STRD436
      STOP                                                              STRD437
C                                                                       STRD438
C                                                                       STRD439
 9999 DT=DT/60.0                                                        STRD440
      RETURN                                                            STRD441
      END                                                               STRD442
C=======================================================================STRD443
