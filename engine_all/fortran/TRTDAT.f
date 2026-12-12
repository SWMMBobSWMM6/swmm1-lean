      SUBROUTINE TRTDAT                                                 TRTD  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TRTD  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       TRTD  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              TRTD  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    TRTD  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        TRTD  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTDF,TRIBA,SEDA,   TRTD  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, TRTD  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    TRTD  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     TRTD 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          TRTD 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  TRTD 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      TRTD 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      TRTD 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      TRTD 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         TRTD 16
      COMMON  /TBLK/DT,NDT,KDT                                          TRTD 17
      COMMON  /BLK1/NAME(4,21)                                          TRTD 18
      COMMON  /BLK2/QQARR(150),BDARR(150)                               TRTD 19
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          TRTD 20
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    TRTD 21
     *  ISPRIN,IPOL,DEPMAX,QCMAX,DEPTH,                                 TRTD 22
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      TRTD 23
     *  DUMSTR(11),DUMDEP(11),                                          TRTD 24
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       TRTD 25
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             TRTD 26
     *  ISTMOD,ISTTYP,ISTOUT,                                           TRTD 27
     *  QPUMP,DSTART,DSTOP,                                             TRTD 28
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          TRTD 29
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           TRTD 30
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         TRTD 31
C                                                                       TRTD 32
      WRITE(6,601)                                                      TRTD 33
  601 FORMAT('0INPUT DATA FOR TREATMENT PACKAGE FOLLOWS')               TRTD 34
      READ(5,501)  ISTOR, (ITREAT(K), K=1,7)                            TRTD 35
  501 FORMAT(10I5)                                                      TRTD 36
C                                                                       TRTD 37
C                   NOTE..   OPERATIONAL OPTIONS INDICATED BY '*'       TRTD 38
C                                                                       TRTD 39
C                   ISTOR     = INDICATOR TO SEPARATE STORAGE MODELING  TRTD 40
C               *             = 01 = NONE                               TRTD 41
C                             = 02 = FLOW THRU STORAGE MODELED SEPARATELTRTD 42
C                   ITREAT(1) = TREATMENT PARAMETER (LEVEL 1 = BAR RACKSTRTD 43
C               *             = 11 = NO BAR RACKS (BYPASS)              TRTD 44
C               *             = 12 = BAR RACKS                          TRTD 45
C                   ITREAT(2) = TREATMENT PARAMETER (LEVEL 2 = INLET PUMTRTD 46
C               *             = 21 = GRAVITY = NO PUMPING (BYPASS)      TRTD 47
C                             = 22 = PUMPING (STATION)                  TRTD 48
C                   ITREAT(3) = TREATMENT PARAMETER (LEVEL 3 = PRIMARY) TRTD 49
C               *             = 31 = NONE (BYPASS)                      TRTD 50
C               *             = 32 = DISSOLVED AIR FLOATATION           TRTD 51
C               *             = 33 = FINE SCREENS & DISS AIR FLOATATION TRTD 52
C               *             = 34 = FINE SCREENS (ONLY)                TRTD 53
C               *             = 35 = SEDIMENTATION                      TRTD 54
C                   ITREAT(4) = TREATMENT PARAMETER (LEVEL 4 = SECONDARYTRTD 55
C               *             = 41 = NONE (BYPASS)                      TRTD 56
C               *             = 42 = MICROSTRAINERS                     TRTD 57
C               *             = 43 = HIGH RATE FILTERS                  TRTD 58
C                   ITREAT(5) = TREATMENT PARAMETER (LEVEL 5 = EFFLUENT TRTD 59
C               *             = 51 = NO EFFLUENT SCREENS                TRTD 60
C               *             = 52 = EFFLUENT SCREENS                   TRTD 61
C                   ITREAT(6) = TREATMENT PARAMETER (LEVEL 6 = OUTLET PUTRTD 62
C               *             = 61 = GRAVITY = NO PUMPING (BYPASS)      TRTD 63
C                             = 62 = PUMPING (STATION)                  TRTD 64
C                   ITREAT(7) = TREATMENT PARAMETER (LEVEL 7 = CL2 CONTATRTD 65
C               *             = 71 = NO CONTACT TANK (BYPASS)           TRTD 66
C               *             = 72 = CONTACT TANK                       TRTD 67
C                                                                       TRTD 68
      WRITE(6,602)  ISTOR, (NAME(I,ISTOR), I=1,4)                       TRTD 69
  602 FORMAT('0',   ///,                                                TRTD 70
     *       '0', 27X,  'CHARACTISTICS OF THE TREATMENT PACKAGE ARE', /,TRTD 71
     *       '0', 32X, 'LEVEL', 5X, 'MODE', 10X, 'PROCESS', //,         TRTD 72
     *       '0', 34X,   '0',   8X,  '0',  I1, 8X, 4A4)                 TRTD 73
      DO 20  L=1,7                                                      TRTD 74
        LR  = ITREAT(L) - L*10                                          TRTD 75
C                                                                       TRTD 76
      GO TO (1,2,3,4,5,6,7), L                                          TRTD 77
C                                                                       TRTD 78
    1   J1    = LR + 2                                                  TRTD 79
        JM(1) = J1                                                      TRTD 80
      GO TO 8                                                           TRTD 81
    2   J2    = LR + 4                                                  TRTD 82
        JM(2) = J2                                                      TRTD 83
      GO TO 8                                                           TRTD 84
    3   J3    = LR + 6                                                  TRTD 85
      IF (LR .EQ. 5 .AND. ISTOR .EQ. 2)  J3 = 21                        TRTD 86
        JM(3) = J3                                                      TRTD 87
      GO TO 8                                                           TRTD 88
    4   J4    = LR + 11                                                 TRTD 89
        JM(4) = J4                                                      TRTD 90
      GO TO 8                                                           TRTD 91
    5   J5    = LR + 14                                                 TRTD 92
        JM(5) = J5                                                      TRTD 93
      GO TO 8                                                           TRTD 94
    6   J6    = LR + 16                                                 TRTD 95
        JM(6) = J6                                                      TRTD 96
      GO TO 8                                                           TRTD 97
    7   J7    = LR + 18                                                 TRTD 98
        JM(7) = J7                                                      TRTD 99
C                                                                       TRTD100
    8   J     = JM(L)                                                   TRTD101
C                                                                       TRTD102
      IF (LR .EQ. 1)  GO TO 10                                          TRTD103
      WRITE(6,603)  L, ITREAT(L), (NAME(I,J), I=1,4)                    TRTD104
  603 FORMAT(' ', 34X, I1, 8X, I2, 8X, 4A4)                             TRTD105
      GO TO 20                                                          TRTD106
   10 WRITE(6,604)  L,  ITREAT(L)                                       TRTD107
  604 FORMAT(' ', 34X, I1, 8X, I2, 29X, '(BYPASS)')                     TRTD108
   20 CONTINUE                                                          TRTD109
C                                                                       TRTD110
      CALL TRCHEK                                                       TRTD111
C                                                                       TRTD112
   30 IF (NFLAG .EQ. 0)  GO TO 9999                                     TRTD113
C                                                                       TRTD114
C                   IPRINT = 0 = NO PRINTOUT EACH TIME-STEP (SUMMARY POSTRTD115
C                          = 1 = PRINTOUT SOLUTION EACH TIME-STEP (QUANTTRTD116
C                          = 2 = PRINTOUT SOLUTION EACH TIME-STEP (QUALITRTD117
C                   ICOST  = 0 = NO COST COMPUTATIONS AND SUMMARY       TRTD118
C                          = 1 = COMPUTE COSTS AND SUMMARIZE            TRTD119
C                   IRANGE = 0 = QUANTITY RANGES (MAX,AV,MIN) NOT SUMMARTRTD120
C                          = 1 = QUANTITY RANGES (MAX,AV,MIN) SUMMARIZEDTRTD121
C                   ITABLE = 0 = INFLOWS,OUTFLOWS NOT SUMMARIZED IN FINATRTD122
C                          = 1 = INFLOWS AND OUTFLOWS SUMMARIZED IN FINATRTD123
C                                                                       TRTD124
      READ(5,502)   IPRINT, ICOST, IRANGE, ITABLE                       TRTD125
  502 FORMAT(4I10)                                                      TRTD126
      WRITE(6,605)   IPRINT, ICOST, IRANGE, ITABLE                      TRTD127
  605 FORMAT('0', 75X, ' IPRINT =', I2, ',  ICOST =', I2, ',  IRANGE =',TRTD128
     *       I2, ',   ITABLE =', I2)                                    TRTD129
        KPASS = 0                                                       TRTD130
      IF (DESF .LE. 0.0)  GO TO 50                                      TRTD131
        QDESYN = QQIFMX*DESF                                            TRTD132
      WRITE(6,608)  QDESYN, DESF, QQIFMX                                TRTD133
  608 FORMAT('0', //, '0',  5X, 'DESIGN STORM USED.',                   TRTD134
     *       '  TREATMENT CAPACITY WILL BE SELECTED TO SUIT.', //,      TRTD135
     *       '0', 15X, 'DESIGN FLOWRATE =', F10.2, ' CFS.', /,          TRTD136
     *       ' ', 20X, '(=' F6.3, ' TIMES MAXIMUM ARRIVAL RATE OF',     TRTD137
     *       F10.2, ' CFS.)')                                           TRTD138
      GO TO 60                                                          TRTD139
   50 READ(5,503)  QDESYN                                               TRTD140
  503 FORMAT(F10.2)                                                     TRTD141
   55 WRITE(6,609)  QDESYN                                              TRTD142
  609 FORMAT('0',  5X, 'SPECIFIED TREATMENT CAPACITY USED.',/,          TRTD143
     *       '0', 15X, 'DESIGN FLOWRATE =', F10.2, ' CFS.')             TRTD144
   60 IF (ITREAT(3) .GT. 31)  GO TO 70                                  TRTD145
      IF (ITREAT(4) .GT. 41)  GO TO 70                                  TRTD146
      IF (ITREAT(5) .GT. 51)  GO TO 70                                  TRTD147
        KMOD = 1                                                        TRTD148
        QMOD(1) = QDESYN/1.547                                          TRTD149
      GO TO 90                                                          TRTD150
   70   QDSMGD = QDESYN/1.547                                           TRTD151
C                                                                       TRTD152
C                   SEARCH FOR SMALLEST MODULE SIZE (MGD) .GT. QDSMGD   TRTD153
C                                                                       TRTD154
        QMOD(1)  =   5.0                                                TRTD155
        QMOD(2)  =  10.0                                                TRTD156
        QMOD(3)  =  15.0                                                TRTD157
        QMOD(4)  =  20.0                                                TRTD158
        QMOD(5)  =  25.0                                                TRTD159
        QMOD(6)  =  30.0                                                TRTD160
        QMOD(7)  =  35.0                                                TRTD161
        QMOD(8)  =  50.0                                                TRTD162
        QMOD(9)  =  75.0                                                TRTD163
        QMOD(10) = 100.0                                                TRTD164
        QMOD(11) = 125.0                                                TRTD165
        QMOD(12) = 150.0                                                TRTD166
        QMOD(13) = 200.0                                                TRTD167
        QMOD(14) = 250.0                                                TRTD168
        QMOD(15) = 300.0                                                TRTD169
        QMOD(16) = 350.0                                                TRTD170
        QMOD(17) = 400.0                                                TRTD171
        QMOD(18) = 450.0                                                TRTD172
        QMOD(19) = 500.0                                                TRTD173
      DO 75  K=1,19                                                     TRTD174
      IF (QMOD(K) - QDSMGD)  75,80,80                                   TRTD175
   75 CONTINUE                                                          TRTD176
      GO TO 903                                                         TRTD177
   80   QDESYN = 1.547*QMOD(K)                                          TRTD178
        KMOD   = K                                                      TRTD179
      IF (KMOD .LT.  8)  GO TO 49                                       TRTD180
      IF (KMOD .LT. 13)  GO TO 51                                       TRTD181
      IF (KMOD .LT. 20)  GO TO 52                                       TRTD182
      GO TO 903                                                         TRTD183
C                                                                       TRTD184
   49   MODSIZ = 5                                                      TRTD185
        NOUNIT = QMOD(KMOD)/5.0 + 0.1                                   TRTD186
      GO TO 53                                                          TRTD187
C                                                                       TRTD188
   51   MODSIZ = 25                                                     TRTD189
        NOUNIT = QMOD(KMOD)/25.0 + 0.1                                  TRTD190
      GO TO 53                                                          TRTD191
C                                                                       TRTD192
   52   MODSIZ = 50                                                     TRTD193
        NOUNIT = QMOD(KMOD)/50.0 + 0.1                                  TRTD194
C                                                                       TRTD195
   53   CONTINUE                                                        TRTD196
      WRITE(6,680)  QDESYN, QMOD(KMOD), KMOD                            TRTD197
  680 FORMAT(' ', 15X, 'TREATMENT SYSTEM INCLUDES MODULE UNITS', /,     TRTD198
     *       ' ', 20X, 'DESIGN FLOW IS THEREFORE INCREASED TO NEXT',    TRTD199
     *       ' LARGEST MODULE SIZE', /,                                 TRTD200
     *       ' ', 20X, 'ADJUSTED DESIGN FLOWRATE =', F10.2, ' CFS., =', TRTD201
     *       F10.2, ' MGD.', /, ' ', 20X, '(KMOD =', I3, ')')           TRTD202
   90 CONTINUE                                                          TRTD203
C                                                                       TRTD204
C                   FIND CHLORINATOR CAPACITY REQUIRED = PCL2MX (LB/DAY)TRTD205
C                                                                       TRTD206
        PCL2MX = 0.0                                                    TRTD207
      DO 96  KDT=1,NDT                                                  TRTD208
      IF (QQARR(KDT) .GT. 0.0)  GO TO 92                                TRTD209
        BCIF   = 0.0                                                    TRTD210
      GO TO 94                                                          TRTD211
   92   BCIF   = 16050.0*BDARR(KDT)/(QQARR(KDT)*DT*60.0)                TRTD212
   94   CL2DEM = BCIF/10.0                                              TRTD213
      IF (CL2DEM .LT.  6.0)  CL2DEM =  6.0                              TRTD214
      IF (CL2DEM .GT. 25.0)  CL2DEM = 25.0                              TRTD215
        PCL2DM = CL2DEM*QDESYN*0.646*8.35                               TRTD216
   96 IF (PCL2DM .GT. PCL2MX)  PCL2MX = PCL2DM                          TRTD217
C                                                                       TRTD218
C---------          READ TREATMENT PARAMETERS                           TRTD219
C                                                                       TRTD220
C---------          LEVEL 0 BRANCH (FOR ASSOCIATED STORAGE)             TRTD221
C                                                                       TRTD222
      IF (KPASS .EQ. 1)  GO TO 1000                                     TRTD223
      GO TO ( 800, 900), ISTOR                                          TRTD224
C                                                                       TRTD225
C                   01)  FOR NO ASSOCIATED STORAGE                      TRTD226
C                                                                       TRTD227
  800 WRITE(6,606)                                                      TRTD228
  606 FORMAT('0', 15X, 'NO STORAGE FROM A SEPARATE STORAGE MODEL',      TRTD229
     *       ' IS ASSOCIATED WITH THIS TREATMENT MODEL')                TRTD230
      GO TO 1000                                                        TRTD231
C                                                                       TRTD232
C                   02)  FOR ASSOCIATED STORAGE                         TRTD233
C                                                                       TRTD234
  900 CALL STRDAT                                                       TRTD235
C                                                                       TRTD236
        QRAT = QDESYN/QCMAX                                             TRTD237
      IF (QRAT .LT. 1.20)  GO TO 1000                                   TRTD238
      WRITE(6,681)  QCMAX                                               TRTD239
  681 FORMAT('0', 5X, 'DESIGN FLOW INPUT TO TREATMENT WIL BE '          TRTD240
     *       'CONSIDERABLY RESTRICTED BY MAXIMUM POSSIBLE OUTFLOW',     TRTD241
     *       ' FROM STORAGE =', F10.2, ' CFS', /,                       TRTD242
     *       ' ', 20X, 'THEREFORE REDUCE TREATMENT DESIGN FLOW')        TRTD243
        QDESYN = QCMAX                                                  TRTD244
        KPASS  = 1                                                      TRTD245
      GO TO 55                                                          TRTD246
C                                                                       TRTD247
C---------          LEVEL 1 BRANCH (FOR TREATMENT BY BAR RACKS)         TRTD248
C                                                                       TRTD249
 1000   K = ITREAT(1) - 10                                              TRTD250
        L = 1                                                           TRTD251
      GO TO (1100,1200), K                                              TRTD252
C                                                                       TRTD253
C                   11)  FOR NO BAR RACKS                               TRTD254
C                                                                       TRTD255
 1100 WRITE(6,611)                                                      TRTD256
  611 FORMAT('0', 15X, 'BAR RACKS NOT INCLUDED  (LEVEL 1)')             TRTD257
      GO TO 2000                                                        TRTD258
C                                                                       TRTD259
C                   12)  FOR BAR RACKS                                  TRTD260
C                                                                       TRTD261
 1200   NSCRN  = QDESYN/240.0                                           TRTD262
      IF (NSCRN .LT. 2)  NSCRN = 2                                      TRTD263
        SCRCAP = QDESYN/NSCRN                                           TRTD264
        SUAREA = SCRCAP/3.0                                             TRTD265
        FAREAB = 1.4*SUAREA                                             TRTD266
      WRITE(6,612)  NSCRN,SCRCAP,SUAREA,FAREAB                          TRTD267
  612 FORMAT('0', 15X, 'PRELIMINARY TREATMENT BY MECHANICALLY CLEANED ',TRTD268
     *            'BAR RACKS  (LEVEL 1)',                               TRTD269
     * /,' ',20X, 'NUMBER OF SCREENS   =', I7, /, ' ',                  TRTD270
     *       20X, 'CAPACITY PER SCREEN =', F10.2, ' CFS', /, ' ',       TRTD271
     *       20X, 'SUBMERGED AREA      =', F10.2,                       TRTD272
     *            ' SQ.FT. (PERPENDICULAR TO THE FLOW)', /,             TRTD273
     *  ' ', 20X, 'FACE AREA OF BARS   =', F10.2, ' SQ.FT.')            TRTD274
C                                                                       TRTD275
C---------          LEVEL 2 BRANCH (FOR INLET PUMPING)                  TRTD276
C                                                                       TRTD277
 2000   K = ITREAT(2) - 20                                              TRTD278
        L = 2                                                           TRTD279
      GO TO (2100,2200), K                                              TRTD280
C                                                                       TRTD281
C                   21)  FOR GRAVITY INLET (NO PUMPING, = BYPASS)       TRTD282
C                                                                       TRTD283
 2100 WRITE(6,621)                                                      TRTD284
  621 FORMAT('0', 15X, 'INFLOW BY GRAVITY (NO PUMPING)  (LEVEL 2)')     TRTD285
      GO TO 3000                                                        TRTD286
C                                                                       TRTD287
C                   22)  FOR INLET PUMPING (STATION)                    TRTD288
C                                                                       TRTD289
 2200 READ(5,522)  HEAD1                                                TRTD290
  522 FORMAT(F10.2)                                                     TRTD291
      WRITE(6,622)  HEAD1                                               TRTD292
  622 FORMAT('0', 15X, 'INFLOW BY INLET PUMPING (LEVEL 2)', /,          TRTD293
     *       ' ', 20X, 'PUMPED HEAD =', F7.2, ' FT. WATER')             TRTD294
C                                                                       TRTD295
C---------          LEVEL 3 BRANCH (FOR PRIMARY TREATMENT)              TRTD296
C                                                                       TRTD297
 3000   K = ITREAT(3) - 30                                              TRTD298
        L = 3                                                           TRTD299
      GO TO (3100,3200,3200,3400,3500), K                               TRTD300
C                                                                       TRTD301
C                   31)  FOR NO PRIMARY TREATMENT (BYPASS)              TRTD302
C                                                                       TRTD303
 3100 WRITE(6,631)                                                      TRTD304
  631 FORMAT('0', 15X, 'NO PRIMARY TREATMENT INCLUDED  (LEVEL 3)')      TRTD305
      GO TO 4000                                                        TRTD306
C                                                                       TRTD307
C                   32) & 33)  FOR DISSOLVED AIR FLOATATION             TRTD308
C                                                                       TRTD309
 3200 READ (5,450)  ICHEM, ICL2, OVRDAF, RECIRC, DEEP                   TRTD310
  450 FORMAT (2I5, 3F10.2)                                              TRTD311
        TSURFA = (1.0+0.01*RECIRC)*QDESYN*1000000.0/(1.547*OVRDAF)      TRTD312
C??     DETMIN = TSURFA*DEEP/((1.0+0.01*RECIRC)*QDESYN*60.0)            TRTD313
C                   OVRDAF = DESIGN OVERFLOW RATE, GPD/SF (5000.00 SUGGETRTD314
C                   RECIRC = RECIRCULATION FLOW, PERCENT (15.00 SUGGESTETRTD315
C                   TSURFA = TOTAL SURFACE AREA, SQ.FT                  TRTD316
C                   DETMIN = DETENTION TIME, MIN                        TRTD317
        VOLDAF = TSURFA*DEEP                                            TRTD318
      WRITE (6,453)  MODSIZ,NOUNIT,QMOD(KMOD),QDESYN,OVRDAF,RECIRC,     TRTD319
     *               DEEP,TSURFA                                        TRTD320
  453 FORMAT( '0',15X,'TREATMENT BY DISSOLVED AIR FLOATATION  (LEVEL 3)'TRTD321
     .,/21X,'MODULE SIZE       =', I7, ' MGD'/21X,'NUMBER OF UNITS   =',TRTD322
     .I7/21X,'TOTAL DESIGN FLOW =',F7.2,' MGD, =', F7.2,' CFS', /,      TRTD323
     *        ' ', 20X, 'DESIGN OVERFLOW RATE =', F10.2,                TRTD324
     *                  ' GPD/SF,  (5000 SUGGESTED)', /,                TRTD325
     *        ' ', 20X, 'RECIRCULATION FLOW   =', F10.2,                TRTD326
     *                  ' PERCENT  (15 SUGGESTED)',   /,                TRTD327
     *        ' ', 20X, 'TANK DEPTH           =', F10.2, ' FEET', /,    TRTD328
     *        ' ', 20X, 'TOTAL SURFACE AREA   =', F10.2, ' SQ.FT.')     TRTD329
      IF (ICHEM .GT. 0)  WRITE(6,455)                                   TRTD330
  455 FORMAT(' ', 20X, 'CHEMICALS WILL BE ADDED')                       TRTD331
      IF (ICHEM .EQ. 0)  WRITE(6,456)                                   TRTD332
  456 FORMAT(' ', 20X, 'NO CHEMICALS ADDED')                            TRTD333
      IF (ICL2 .GT. 0)  WRITE(6,457)                                    TRTD334
  457 FORMAT(' ', 20X, 'CHLORINE WILL BE ADDED')                        TRTD335
      IF (ICL2 .EQ. 0)  WRITE(6,458)                                    TRTD336
  458 FORMAT(' ', 20X, 'NO CHLORINE ADDED')                             TRTD337
      IF (ITREAT(3) .EQ. 33)  GO TO 3400                                TRTD338
      GO TO 4000                                                        TRTD339
C                                                                       TRTD340
C                   33) & 34)  FOR FINE SCREENS                         TRTD341
C                                                                       TRTD342
 3400   SCREEN=QDESYN*449./50.                                          TRTD343
C  SCREEN=AREA OF SCREENS ASSUMING DESIGN HYDRAULIC LOADING OF 50 GPM/SQTRTD344
      IF (ITREAT(3) .EQ. 33)  WRITE(6,461)                              TRTD345
  461 FORMAT('0',15X,'TREATMENT BY FINE SCREENS',                       TRTD346
     *       ' (AHEAD OF DISSOLVED AIR FLOATATION)  (LEVEL 3)')         TRTD347
      IF (ITREAT(3) .EQ. 34)  WRITE(6,462)                              TRTD348
  462 FORMAT('0',15X,'TREATMENT BY FINE SCREENS')                       TRTD349
      WRITE (6,460) SCREEN                                              TRTD350
  460 FORMAT (' ',20X,'TOTAL SCREEN AREA =', F10.0,' SQUARE FEET')      TRTD351
      GO TO 4000                                                        TRTD352
C                                                                       TRTD353
C                   35)  FOR SEDIMENTATION                              TRTD354
C                                                                       TRTD355
 3500 GO TO (3550,3600), ISTOR                                          TRTD356
C                   SED TANKS TO BE INSTALLED (NO ASSOCIATED STORAGE)   TRTD357
 3550 READ(5,535)  OVRSED, SEDEP, ICL2                                  TRTD358
  535 FORMAT(2F10.2, I10)                                               TRTD359
C                   NOTE:  SEDEP MAY VARY AS TANK FILLS                 TRTD360
C                   ASSUME 10000 SQ. FT. PER UNIT (70 BY 140 FT)        TRTD361
C                   OVRSED = OVERFLOW RATE IN SED TANK, (GPD/SF)        TRTD362
C                   NO MODULES REQUIRED HERE                            TRTD363
        SEDNUM = QMOD(KMOD)*1000000.0/(OVRSED*10000.0)                  TRTD364
        NSED   = SEDNUM + 1.0                                           TRTD365
        SEDA   = 10000.0*SEDNUM/NSED                                    TRTD366
        VOLSED = SEDA*SEDEP*NSED                                        TRTD367
      WRITE(6,635)  OVRSED, SEDEP, NSED, SEDA                           TRTD368
  635 FORMAT('0', 15X, 'TREATMENT BY SEDIMENTATION (LEVEL 3)',          TRTD369
     *       ' - (NO ASSOCIATED STORAGE)', /,                           TRTD370
     *       ' ', 20X, 'DESIGN OVERFLOW RATE =', F10.2, ' GPD/SQ.FT.',  TRTD371
     *       '  (1600 SUGGESTED)', /,                                   TRTD372
     *       ' ', 20X, 'SED TANK DEPTH       =', F10.2, ' FEET',        TRTD373
     *       4X, '  (8 FEET SUGGESTED)', /,                             TRTD374
     *       ' ', 20X, 'NUMBER OF SED TANKS  =',   I10, /,              TRTD375
     *       ' ', 20X, 'SURFACE AREA         =', F10.2, ' SQ.FT./TANK') TRTD376
      GO TO 3900                                                        TRTD377
C                   SEDIMENTATION IN ASSOCIATED STORAGE UNIT            TRTD378
C                   INPUT HANDLED IN LEVEL 0                            TRTD379
 3600 WRITE(6,636)                                                      TRTD380
  636 FORMAT('0', 15X, 'TREATMENT BY SEDIMENTATION IN ASSOCIATED',      TRTD381
     *       ' STORAGE - SEE LEVEL 0 ABOVE')                            TRTD382
 3900 IF (ICL2 .GT. 0)  WRITE(6,457)                                    TRTD383
      IF (ICL2 .EQ. 0)  WRITE(6,458)                                    TRTD384
C                                                                       TRTD385
C---------          LEVEL 4 BRANCH (FOR SECONDARY TREATMENT)            TRTD386
C                                                                       TRTD387
 4000   K = ITREAT(4) - 40                                              TRTD388
        L = 4                                                           TRTD389
      GO TO (4100,4200,4300), K                                         TRTD390
C                                                                       TRTD391
C                   41)  FOR NO SECONDARY TREATMENT (BYPASS)            TRTD392
C                                                                       TRTD393
 4100 WRITE(6,641)                                                      TRTD394
  641 FORMAT('0', 15X, 'NO SECONDARY TREATMENT INCLUDED  (LEVEL 4)')    TRTD395
      GO TO 5000                                                        TRTD396
C                                                                       TRTD397
C                   42)  FOR MICROSTRAINERS                             TRTD398
C                                                                       TRTD399
C                   DESIGN LOADING = 40 GPM/SQ.FT OF SUBMERGED AREA     TRTD400
 4200 IF (QMOD(KMOD) .GE. 25.0)  GO TO 4210                             TRTD401
C                   QDESYN .LT. 25 MGD                                  TRTD402
        NMS    = KMOD                                                   TRTD403
        CAPMS  = 5.0                                                    TRTD404
        AREAMS = QMOD(KMOD)*(1000000.0/1440.0)/(40.0*NMS)               TRTD405
C                   NMS    = NO. OF MICROSTRAINER UNITS                 TRTD406
C                   CAPMS  = CAPACITY PER UNIT (MGD)                    TRTD407
C                   AREAMS = SUBMERGED SCREEN AREA (SQ.FT/UNIT)         TRTD408
      GO TO 4220                                                        TRTD409
C                   QDESYN .GE. 25 MGD                                  TRTD410
 4210   NMS    = (QDESYN + 0.1)/19.34                                   TRTD411
        CAPMS  = 12.5                                                   TRTD412
        AREAMS = 12.5*(1000000.0/1440.0)/40.0                           TRTD413
 4220 CONTINUE                                                          TRTD414
      WRITE(6,642)  NMS, CAPMS, AREAMS                                  TRTD415
  642 FORMAT('0', 15X, 'TREATMENT BY MICROSTRAINERS', /,                TRTD416
     *       ' ', 20X, 'NUMBER OF UNITS      =', I10, /,                TRTD417
     *       ' ', 20X, 'CAPACITY PER UNIT    =', F10.2, ' MGD', /,      TRTD418
     *       ' ', 20X, 'SUBMERGED SCREEN AREA=', F10.2,                 TRTD419
     *       ' SQ.FT. PER UNIT')                                        TRTD420
      GO TO 5000                                                        TRTD421
C                                                                       TRTD422
C                   43)  FOR HIGH RATE FILTERS                          TRTD423
C                                                                       TRTD424
C                   ASSUME MIXED MEDIA, DOWNFLOW GRANULAR FILTERS.      TRTD425
C                   BASED ON EDISON, N.J. (DE FILLIPI)                  TRTD426
C                                                                       TRTD427
 4300 READ(5,543)  OPRAMA, ICHEMH, HM, SQM                              TRTD428
  543 FORMAT(F10.2,I10,2F10.2)                                          TRTD429
CCC                 TEST FOR U/S EQUIP.  IF ONLY BAR-RACKS, WARN RE SPACTRTD430
        SREFFH = (0.80 + 0.15*ICHEMH)*100.0                             TRTD431
        BREFFH = (0.50 + 0.30*ICHEMH)*100.0                             TRTD432
        NUNITH = 4                                                      TRTD433
        QU     = QDESYN/NUNITH                                          TRTD434
      IF (QU .GT. 62.0)  NUNITH = QDESYN/62.0 + 1.0                     TRTD435
        NEVEN  = (NUNITH/2)*2                                           TRTD436
      IF (NUNITH .NE. NEVEN)  NUNITH = NUNITH + 1                       TRTD437
        QU     = QDESYN*449.0/NUNITH                                    TRTD438
        UAREAH = QU/OPRAMA                                              TRTD439
C                                                                       TRTD440
C                   NUNITH = NO. OF HIGH RATE FILTER UNITS              TRTD441
C                   UAREAH = FILTER AREA PER UNIT (SQ.FT.)              TRTD442
C                   OPRA   = OPERATING RATE (GPM/SQ.FT.)                TRTD443
C                   OPRAMA = MAX. OPERATING RATE (GPM/SQ.FT)            TRTD444
C                   ICHEMH = ADDITION-OF-CHEMICALS INDICATOR            TRTD445
C                          = 0 = NONE ADDED                             TRTD446
C                          = 1 = CHEMICALS ADDED                        TRTD447
C                   SREFFH = SOLIDS REMOVAL EFFICIENCY  (PERCENT)       TRTD448
C                   BREFFH = BOD    REMOVAL EFFICIENCY  (PERCENT)       TRTD449
C                   HM     = MAX. DESIGN HEAD LOSS (FT)                 TRTD450
C                   SQM    = MAX. SOLIDS HOLDING CAPACITY, AT MAX. HEAD TRTD451
C                            AND MAX. FLOW RATE (LB/SQ.FT.)             TRTD452
C                                                                       TRTD453
      WRITE(6,643)  NUNITH,UAREAH,OPRAMA,SREFFH,BREFFH,HM,SQM           TRTD454
  643 FORMAT('0', 15X, 'TREATMENT BY HIGH RATE FILTERS (LEVEL 4)', /,   TRTD455
     *       ' ', 20X, 'NUMBER OF UNITS           =',   I10, /,         TRTD456
     *       ' ', 20X, 'FILTER AREA PER UNIT      =', F10.2, ' SQ.FT',/,TRTD457
     *       ' ', 20X, 'MAX. OPERATING RATE       =', F10.2,            TRTD458
     *                 ' GPM/SQ.FT.', /,                                TRTD459
     *       ' ', 20X, 'SOLIDS REMOVAL EFFICIENCY =',F10.2,' PERCENT',/,TRTD460
     *       ' ', 20X, 'BOD REMOVAL EFFICIENCY    =',F10.2,' PERCENT',/,TRTD461
     *       ' ', 20X, 'MAX. DESIGN HEAD LOSS     =', F10.2, ' FT.', /, TRTD462
     *       ' ', 20X, 'MAX. SOLIDS HOLDING CAP.  =', F10.2,            TRTD463
     *                 ' LB/SQ.FT. (AT MAX H AND Q)' )                  TRTD464
      IF (ICHEMH .EQ. 0)  WRITE(6,456)                                  TRTD465
      IF (ICHEMH .EQ. 1)  WRITE(6,455)                                  TRTD466
        SREFFH = SREFFH/100.0                                           TRTD467
        BREFFH = BREFFH/100.0                                           TRTD468
      GO TO 5000                                                        TRTD469
C                                                                       TRTD470
C---------          LEVEL 5 BRANCH (FOR EFFLUENT SCREENS)               TRTD471
C                                                                       TRTD472
 5000   K = ITREAT(5) - 50                                              TRTD473
        L = 5                                                           TRTD474
      GO TO (5100,5200), K                                              TRTD475
C                                                                       TRTD476
C                   51)  FOR NO EFFLUENT SCREENS                        TRTD477
C                                                                       TRTD478
 5100 WRITE(6,651)                                                      TRTD479
  651 FORMAT('0', 15X, 'NO EFFLUENT SCREENS  (LEVEL 5)')                TRTD480
      GO TO 6000                                                        TRTD481
C                                                                       TRTD482
C                   52)  FOR EFFLUENT SCREENS                           TRTD483
C                                                                       TRTD484
C                   ASSUME WATERWORKS TRAVELLING BASKET TYPE SCREENS,   TRTD485
C                        6 MESH WIRE,                                   TRTD486
C                        450 GPM/SQ.FT GROSS SUBMERGED AREA RATING      TRTD487
C                   ASSUME MAX SUBMERGED AREA PER UNIT = 100 SQ.FT (SAY)TRTD488
C                                                                       TRTD489
 5200   UNESN  = QDESYN/100.0                                           TRTD490
        NOESUN = INT(UNESN)                                             TRTD491
        UNESNO = FLOAT(NOESUN)                                          TRTD492
      IF (UNESNO .GE. UNESN)  GO TO 5210                                TRTD493
        UNESNO = UNESNO + 1.0                                           TRTD494
        NOESUN = NOESUN + 1                                             TRTD495
 5210 IF (NOESUN .GT. 1)  GO TO 5220                                    TRTD496
        UNESNO = 2.0                                                    TRTD497
        NOESUN = 2                                                      TRTD498
 5220   QQESUN = QDESYN*0.646/UNESNO                                    TRTD499
      WRITE(6,652)  QQESUN,NOESUN                                       TRTD500
  652 FORMAT('0', 15X, 'TREATMENT BY EFFLUENT SCREENS (LEVEL 5)',       TRTD501
     *                 ' (FOR AESTHETIC IMPROVEMENTS)', /,              TRTD502
     *       ' ', 20X, 'MODULE SIZE =', F10.2,                          TRTD503
     *       ' MGD, (MAX = 64.6 MGD.)', /,                              TRTD504
     *       ' ', 20X, 'NO. UNITS   =', I7)                             TRTD505
C                                                                       TRTD506
C---------          LEVEL 6 BRANCH (FOR OUTLET PUMPING)                 TRTD507
C                                                                       TRTD508
 6000   K = ITREAT(6) - 60                                              TRTD509
        L = 6                                                           TRTD510
      GO TO (6100,6200), K                                              TRTD511
C                                                                       TRTD512
C                   61)  FOR GRAVITY OUTLET (NO PUMPING, = BYPASS)      TRTD513
C                                                                       TRTD514
 6100 WRITE(6,661)                                                      TRTD515
  661 FORMAT('0', 15X, 'OUTFLOW BY GRAVITY (NO PUMPING)  (LEVEL 6)')    TRTD516
      GO TO 7000                                                        TRTD517
C                                                                       TRTD518
C                   62)  FOR OUTLET PUMPING (STATION)                   TRTD519
C                                                                       TRTD520
 6200 READ(5,522)  HEAD2                                                TRTD521
      WRITE(6,662)  HEAD2                                               TRTD522
  662 FORMAT('0', 15X, 'OUTFLOW BY OUTLET PUMPING (LEVEL 6)', /,        TRTD523
     *       ' ', 20X, 'PUMPED HEAD =', F7.2, ' FT. WATER')             TRTD524
C                                                                       TRTD525
C---------          LEVEL 7 BRANCH (FOR CHLORINE CONTACT TIME)          TRTD526
C                                                                       TRTD527
 7000   K = ITREAT(7) - 70                                              TRTD528
        L = 7                                                           TRTD529
      GO TO (7100,7200), K                                              TRTD530
C                                                                       TRTD531
C                   71)  FOR NO CONTACT TANK (BYPASS)                   TRTD532
C                                                                       TRTD533
 7100 WRITE(6,671)                                                      TRTD534
  671 FORMAT('0',15X, 'NO CHLORINE CONTACT TANK FOR OUTFLOW  (LEVEL 7)')TRTD535
      GO TO 8000                                                        TRTD536
C                                                                       TRTD537
C                   72)  FOR CHLORINE CONTACT TANK                      TRTD538
C                                                                       TRTD539
 7200   CAPUCL = 2000.0                                                 TRTD540
      IF (PCL2MX .GT. 8000.0)  CAPUCL = 8000.0                          TRTD541
        NUNITC = PCL2MX/CAPUCL + 1.0                                    TRTD542
        VOLCON = QDESYN*60.0*15.0                                       TRTD543
      WRITE(6,672)  NUNITC,CAPUCL,PCL2MX,VOLCON                         TRTD544
  672 FORMAT('0', 15X, 'TREATMENT BY CHLORINE CONTACT TANK (LEVEL 7)',/,TRTD545
     *       ' ', 20X, 'NUMBER OF DOSING UNITS =', I10,   /,            TRTD546
     *       ' ', 20X, 'DOSING RATE PER UNIT   =', F10.2, ' LB/DAY', /, TRTD547
     *       ' ', 20X, 'MAXIMUM DEMAND RATE    =', F10.2, ' LB/DAY', /, TRTD548
     *       ' ', 20X, 'VOLUME OF CONTACT TANK =', F10.0,               TRTD549
     *                 ' CU.FT, AT 15 MIN. DETENTION TIME')             TRTD550
C                                                                       TRTD551
C------------------ READ INITIAL CONDITIONS-----------------------------TRTD552
C                                                                       TRTD553
 8000 READ (5,570) KHOUR,KMIN                                           TRTD554
  570 FORMAT (2I5)                                                      TRTD555
C&&&                                                                    TRTD556
      GO TO 9999                                                        TRTD557
C                                                                       TRTD558
C------------------ ERROR MESSAGES -------------------------------------TRTD559
C                                                                       TRTD560
 9000 WRITE(6,690)  L, ITREAT(L)                                        TRTD561
  690 FORMAT('0*** ITREAT(', I1, ') = ', I2,                            TRTD562
     *       ' IS OF A TYPE NOT PRESENTLY MODELED.  EXECUTION STOPPED') TRTD563
      STOP                                                              TRTD564
C                                                                       TRTD565
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     TRTD566
      WRITE(6,691)                                                      TRTD567
  691 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS LESS THAN LTRTD568
     *OWEST VALUE ON CURVE (IN SUBRT. TRTDAT)')                         TRTD569
      STOP                                                              TRTD570
C                                                                       TRTD571
  902 WRITE(6,692)                                                      TRTD572
  692 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS GREATER THATRTD573
     *N LARGEST VALUE ON CURVE (IN SUBRT. TRTDAT)')                     TRTD574
      STOP                                                              TRTD575
  903 WRITE(6,693)  QDSMGD, QMOD(19)                                    TRTD576
  693 FORMAT('0***', 5X, 'QDESYN =', F10.2, ' MGD IS LARGER THAN MAXIMUMTRTD577
     * AVAILABLE COMBINATION OF MODULE SIZES =', F10.2, ' MGD.', /,     TRTD578
     * '0', 8X, 'MODEL IS INADEQUATE, SO TERMINATE EXECUTION.')         TRTD579
      STOP 693                                                          TRTD580
C                                                                       TRTD581
C                                                                       TRTD582
 9999 RETURN                                                            TRTD583
      END                                                               TRTD584
C=======================================================================TRTD585
