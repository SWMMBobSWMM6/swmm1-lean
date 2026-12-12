      SUBROUTINE TREAT                                                  TREA  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TREA  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       TREA  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              TREA  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    TREA  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        TREA  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTOF,TRIBA,SEDA,   TREA  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, TREA  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    TREA  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     TREA 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          TREA 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  TREA 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      TREA 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      TREA 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      TREA 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         TREA 16
      COMMON  /TBLK/DT,NDT,KDT                                          TREA 17
      COMMON  /BLK1/NAME(4,21)                                          TREA 18
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          TREA 19
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    TREA 20
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 TREA 21
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      TREA 22
     *  DUMSTR(11),DUMDEP(11),                                          TREA 23
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       TREA 24
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             TREA 25
     *  ISTMOD,ISTTYP,ISTOUT,                                           TREA 26
     *  QPUMP,DSTART,DSTOP,                                             TREA 27
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          TREA 28
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           TREA 29
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         TREA 30
      DIMENSION  NM(11),MHOUR(11),MMIN(11),BDRD(11),SSRD(11),CORD(11),  TREA 31
     *           BDCIF(11),BDCRL(11),SSCIF(11),SSCRL(11),COCIF(11),     TREA 32
     *           COCRL(11),QAV(11)                                      TREA 33
C                                                                       TREA 34
      IF (KDT .GT. 1)  GO TO 10                                         TREA 35
C                                                                       TREA 36
C                   INITIALIZE                                          TREA 37
C                                                                       TREA 38
        BIG = 10.0**12                                                  TREA 39
        CORMT = 0.0                                                     TREA 40
        J1 = JM(1)                                                      TREA 41
        J3 = JM(3)                                                      TREA 42
        J4 = JM(4)                                                      TREA 43
        J5 = JM(5)                                                      TREA 44
        J7 = JM(7)                                                      TREA 45
      DO 5  K=1,7                                                       TREA 46
        BDINT(K) = 0.0                                                  TREA 47
        SSINT(K) = 0.0                                                  TREA 48
        WAINT(K) = 0.0                                                  TREA 49
        WARMT(K) = 0.0                                                  TREA 50
        BDRMT(K) = 0.0                                                  TREA 51
        SSRMT(K) = 0.0                                                  TREA 52
        BDOUT(K) = 0.0                                                  TREA 53
        SSOUT(K) = 0.0                                                  TREA 54
        WAOUT(K) = 0.0                                                  TREA 55
      IF (IRANGE .EQ. 0)  GO TO 5                                       TREA 56
        QQOUMX(K)= 0.0                                                  TREA 57
        BCOUMX(K)= 0.0                                                  TREA 58
        SCOUMX(K)= 0.0                                                  TREA 59
        QQRMMX(K)= 0.0                                                  TREA 60
        BCRMMX(K)= 0.0                                                  TREA 61
        SCRMMX(K)= 0.0                                                  TREA 62
        QQOUT(K) = 0.0                                                  TREA 63
        BCOUT(K) = 0.0                                                  TREA 64
        SCOUT(K) = 0.0                                                  TREA 65
        QQRMT(K) = 0.0                                                  TREA 66
        BCRMT(K) = 0.0                                                  TREA 67
        SCRMT(K) = 0.0                                                  TREA 68
        QQOUMN(K)= BIG                                                  TREA 69
        BCOUMN(K)= BIG                                                  TREA 70
        SCOUMN(K)= BIG                                                  TREA 71
        QQRMMN(K)= BIG                                                  TREA 72
        BCRMMN(K)= BIG                                                  TREA 73
        SCRMMN(K)= BIG                                                  TREA 74
        CL2UT(K) = 0.0                                                  TREA 75
    5   CHEMUT(K)= 0.0                                                  TREA 76
        CHEMUT(8)= 0.0                                                  TREA 77
        CL2UT(8) = 0.0                                                  TREA 78
        ALUMUT   = 0.0                                                  TREA 79
        IA=0                                                            TREA 80
        KNTOF = 0                                                       TREA 81
        SLOAD = 0.0                                                     TREA 82
        TCHEM = 0.0                                                     TREA 83
        CHCOST= 0.0                                                     TREA 84
        BDIFT = 0.0                                                     TREA 85
        SSIFT = 0.0                                                     TREA 86
        WAIFT = 0.0                                                     TREA 87
        BDOFT = 0.0                                                     TREA 88
        SSOFT = 0.0                                                     TREA 89
        WAOFT = 0.0                                                     TREA 90
        BDRLT = 0.0                                                     TREA 91
        SSRLT = 0.0                                                     TREA 92
        WARLT = 0.0                                                     TREA 93
        WARST = 0.0                                                     TREA 94
        BDRST = 0.0                                                     TREA 95
        SSRST = 0.0                                                     TREA 96
        COIFT = 0.0                                                     TREA 97
        COOFT = 0.0                                                     TREA 98
        COINT = 0.0                                                     TREA 99
        COOUT = 0.0                                                     TREA100
        CORLT = 0.0                                                     TREA101
C                                                                       TREA102
      IF (IRANGE .EQ. 0)  GO TO 7                                       TREA103
        QQIFMX = 0.0                                                    TREA104
        BCIFMX = 0.0                                                    TREA105
        SCIFMX = 0.0                                                    TREA106
        CCIFMX = 0.0                                                    TREA107
        QQOFMX = 0.0                                                    TREA108
        BCOFMX = 0.0                                                    TREA109
        SCOFMX = 0.0                                                    TREA110
        CCOFMX = 0.0                                                    TREA111
        QQINMX = 0.0                                                    TREA112
        BCINMX = 0.0                                                    TREA113
        SCINMX = 0.0                                                    TREA114
        CCINMX = 0.0                                                    TREA115
        QQRLMX = 0.0                                                    TREA116
        BCRLMX = 0.0                                                    TREA117
        SCRLMX = 0.0                                                    TREA118
        CCRLMX = 0.0                                                    TREA119
        CCOUMX = 0.0                                                    TREA120
        QQIFMN = BIG                                                    TREA121
        BCIFMN = BIG                                                    TREA122
        SCIFMN = BIG                                                    TREA123
        CCIFMN = BIG                                                    TREA124
        QQOFMN = BIG                                                    TREA125
        BCOFMN = BIG                                                    TREA126
        SCOFMN = BIG                                                    TREA127
        CCOFMN = BIG                                                    TREA128
        QQINMN = BIG                                                    TREA129
        BCINMN = BIG                                                    TREA130
        SCINMN = BIG                                                    TREA131
        CCINMN = BIG                                                    TREA132
        QQRLMN = BIG                                                    TREA133
        BCRLMN = BIG                                                    TREA134
        SCRLMN = BIG                                                    TREA135
        CCRLMN = BIG                                                    TREA136
        CCOUMN = BIG                                                    TREA137
        QQIFT  = 0.0                                                    TREA138
        BCIFT  = 0.0                                                    TREA139
        SCIFT  = 0.0                                                    TREA140
        CCIFT  = 0.0                                                    TREA141
        QQOFT  = 0.0                                                    TREA142
        BCOFT  = 0.0                                                    TREA143
        SCOFT  = 0.0                                                    TREA144
        CCOFT  = 0.0                                                    TREA145
        QQINT  = 0.0                                                    TREA146
        BCINT  = 0.0                                                    TREA147
        SCINT  = 0.0                                                    TREA148
        CCINT  = 0.0                                                    TREA149
        QQRLT  = 0.0                                                    TREA150
        BCRLT  = 0.0                                                    TREA151
        SCRLT  = 0.0                                                    TREA152
        CCRLT  = 0.0                                                    TREA153
        CCOUT  = 0.0                                                    TREA154
C                                                                       TREA155
    7   RL    = NDT - 1                                                 TREA156
        ND    = RL/10.0                                                 TREA157
        NM(1) = 1                                                       TREA158
      DO 8  M=2,11                                                      TREA159
        MM    = M - 1                                                   TREA160
    8   NM(M) = ND*MM + 1                                               TREA161
        M     = 1                                                       TREA162
      IF (IPRINT .EQ. 0)  GO TO 10                                      TREA163
      WRITE(6,457)                                                      TREA164
      IF (ITREAT(4) .EQ. 43 .AND. IPRINT .EQ. 2)  WRITE(6,458)          TREA165
      WRITE (6,459)  (NAME(I,J3), I=1,4), (NAME(I,J4), I=1,4),          TREA166
     *               (NAME(I,J7), I=1,4)                                TREA167
  457 FORMAT('1PERFORMANCE PER TIME STEP', /,                           TREA168
     *       '0',10X,'NOTE:  NO BOD OR SS ARE REMOVED IN LEVELS 2,',    TREA169
     *       ' 5, & 6, REGARDLESS OF THE OPTIONS SELECTED', /, ' ', 17X,TREA170
     *       'NO SS REMOVALS IN LEVEL 7 (CHLORINE CONTACT TANK)', /,    TREA171
     *       ' ', 17X, 'LEVEL 1 & 5 REMOVALS (AT BAR RACKS AND ',       TREA172
     *       'EFFLUENT SCREENS) ARE REPORTED IN SUMMARY ONLY')          TREA173
  458 FORMAT(' ', 17X, '***** IN HIGH RATE FILTER REMOVALS INDICATES',  TREA174
     *       ' MATERIAL IN FILTER BED')                                 TREA175
  459 FORMAT('0 TIME', 16X, 'INFLOWS', 17X, 4A4, 3X, 4A4, 5X, 4A4,      TREA176
     *       13X, 'OUTFLOWS', /,                                        TREA177
     *       ' ',10X, ' ---------------------------', 4X,               TREA178
     *       3('  -----------------'), '----  ------------------------',TREA179
     *       '---', /, ' ', 11X, 'WATER   BOD    SS COLIFORMS', 4X,     TREA180
     *       2('  TOTAL   BOD    SS'), '  TOTAL   BOD COLIFORMS',       TREA181
     *        ' TOTAL   BOD    SS COLIFORMS')                           TREA182
      IF (IPRINT .EQ. 1)  WRITE(6,460)                                  TREA183
  460 FORMAT(' HR:MIN        CF    LB    LB       MPN', 4X,             TREA184
     *       2('     CF    LB    LB'), '     CF    LB       MPN',       TREA185
     *       '     CF    LB    LB      MPN', //)                        TREA186
      IF (IPRINT .EQ. 2)  WRITE(6,461)                                  TREA187
  461 FORMAT(' HR:MIN       CFS  MG/L  MG/L MPN/100ML', 4X,             TREA188
     *       2('    CFS  MG/L  MG/L'), '    CFS  MG/L MPN/100ML',       TREA189
     *       '    CFS  MG/L  MG/L MPN/100ML')                           TREA190
C                                                                       TREA191
C                   COMPUTE CLOCK TIME                                  TREA192
C                                                                       TREA193
   10   KMIN   = KMIN + DT                                              TREA194
   20 IF (KMIN .LT. 60)  GO TO 30                                       TREA195
        KMIN   = KMIN - 60                                              TREA196
        KHOUR  = KHOUR + 1                                              TREA197
      IF (KHOUR .GT. 23)  KHOUR = KHOUR - 24                            TREA198
      GO TO 20                                                          TREA199
   30 CONTINUE                                                          TREA200
C                                                                       TREA201
C                   QQ..   = WATER FLOWRATE (CFS)                       TREA202
C                   BD..   = BOD   FLOWRATE (LB/DT)                     TREA203
C                   SS..   = SS    FLOWRATE (LB/DT)                     TREA204
C                   CO..   = COLIFORM FLOW RATE (MPN/DT)                TREA205
C                   WA..   = WATER QUANTITY (CU.FT)                     TREA206
C                   BC..   = BOD CONCENTRATION (MG/L)                   TREA207
C                   SC..   = SS  CONCENTRATION (MG/L)                   TREA208
C                   CC..   = COLIFORMS CONCENTRATION (MPN/100ML)        TREA209
C                                                                       TREA210
C                   ..IF   = INFLOW (TO WHOLE MODEL, INCL OVERFLOW)     TREA211
C                   ..OF   = OVERFLOW                                   TREA212
C                   ..IN   = INFLOW (BY LEVEL)                          TREA213
C                   ..RM   = REMOVAL (BY LEVEL)    FROM EFFLUENT (OUTFLOTREA214
C                   ..OU   = OUTFLOW (BY LEVEL)                         TREA215
C                   ..RL   = RELEASE (OUTFLOW FROM WHOLE MODEL, INCL OVETREA216
C                                                                       TREA217
C                   ..RS   = REMOVAL BY SCREENS (SUBTOTALS FOR MODE 33 DTREA218
C                   ..RD   = REDUCTION (PERCENT, OF A QUANTITY)         TREA219
C                                                                       TREA220
C                   ....T  = TOTAL (CUMULATIVE)                         TREA221
C                   ....TT = OVERALL TOTAL (FOR ALL LEVELS)             TREA222
C                   ....RF = REMOVAL FRACTION                           TREA223
C                                                                       TREA224
C                   ....MX = MAXIMUM (THROUGHOUT STORM)                 TREA225
C                   ....MN = MINIMUM (THROUGHOUT STORM)                 TREA226
C                                                                       TREA227
C              NOTE:  INPUT TO TREATMENT IS INPUT TO LEVEL 1            TREA228
C                                                                       TREA229
C                   MG/L   = 16050*(LB/CU.FT.)                          TREA230
C                                                                       TREA231
C                   QDESYN = DESIGN THROUGH FLOWRATE FOR WHOLE TREATMENTTREA232
C                                                                       TREA233
C                   COMPUTE OVERFLOW                                    TREA234
C                                                                       TREA235
        QQOF  = 0.0                                                     TREA236
        BDOF  = 0.0                                                     TREA237
        SSOF  = 0.0                                                     TREA238
        COOF  = 0.0                                                     TREA239
        WAOF  = 0.0                                                     TREA240
        BCOF  = 0.0                                                     TREA241
        SCOF  = 0.0                                                     TREA242
        CCOF  = 0.0                                                     TREA243
      IF (ITREAT(3) .EQ. 35)  GO TO (40, 35), ISTOR                     TREA244
C                   FLOW FIRST THROUGH ASSOCIATED STORAGE               TREA245
C                                                                       TREA246
   35 IF(ISTOR.NE.02)GO TO 40                                           TREA247
        QIN(KDT) = QQIF                                                 TREA248
        BODIN(KDT) = BDIF                                               TREA249
        SUSIN(KDT) = SSIF                                               TREA250
        COLIN(KDT) = COIF                                               TREA251
C                   ABOVE MAY NEED TO BE REDUCED BY NO-FLOOD FLOW SPLITTTREA252
C                   TO PREVENT FLOODING IN STORAGE                      TREA253
      IF (DEPTH .LT. DEPMAX)  GO TO 39                                  TREA254
      IF (QQIF .LE. 0.0)  GO TO 39                                      TREA255
        FR2ST      = QOMAX/QQIF                                         TREA256
        QIN(KDT)   = FR2ST*QQIF                                         TREA257
        BODIN(KDT) = FR2ST*BDIF                                         TREA258
        SUSIN(KDT) = FR2ST*SSIF                                         TREA259
        COLIN(KDT) = FR2ST*COIF                                         TREA260
        QQOF = (1.0-FR2ST)*QQIF                                         TREA261
        BDOF = (1.0-FR2ST)*BDIF                                         TREA262
        SSOF = (1.0-FR2ST)*SSIF                                         TREA263
        COOF = (1.0-FR2ST)*COIF                                         TREA264
   39   QINST    = QIN(KDT)                                             TREA265
C                                                                       TREA266
      CALL STRAGE                                                       TREA267
C                                                                       TREA268
        QQIF = QOUST                                                    TREA269
        BDIF = BODOUT                                                   TREA270
        SSIF = SUSOUT                                                   TREA271
        COIF = COLOUT                                                   TREA272
C                   NO FLOW THROUGH ASSOCIATED STORAGE                  TREA273
   40 IF (QQIF .GT. 0.0)  GO TO 50                                      TREA274
        WAIF  = 0.0                                                     TREA275
        BCIF  = 0.0                                                     TREA276
        SCIF  = 0.0                                                     TREA277
        COIF = 0.0                                                      TREA278
        CCIF  = 0.0                                                     TREA279
        QQIN(1) = 0.0                                                   TREA280
        WAIN(1) = 0.0                                                   TREA281
        BDIN(1) = 0.0                                                   TREA282
        COIN  = 0.0                                                     TREA283
        SSIN(1) = 0.0                                                   TREA284
        BCIN(1) = 0.0                                                   TREA285
        SCIN(1) = 0.0                                                   TREA286
        CCIN  = 0.0                                                     TREA287
      GO TO 80                                                          TREA288
   50   QQIN(1) = QDESYN                                                TREA289
      IF (QQIF .LT. QDESYN)  QQIN(1) = QQIF                             TREA290
        QQOFR = QQIF - QQIN(1)                                          TREA291
        QQOF  = QQOF + QQOFR                                            TREA292
        OFACT = QQOFR/QQIF                                              TREA293
C                   ASSUMES BOD, SS & COLIFORMS ARE THOROUGHLY MIXED ON TREA294
        BDOF  = OFACT*BDIF + BDOF                                       TREA295
        SSOF  = OFACT*SSIF + SSOF                                       TREA296
        COOF  = OFACT*COIF + COOF                                       TREA297
        WAOF  = QQOF*DT*60.0                                            TREA298
        WAOFT = WAOFT + WAOF                                            TREA299
        WAIF  = QQIF*DT*60.0                                            TREA300
        BCIF  = 16050.0*BDIF/WAIF                                       TREA301
        SCIF  = 16050.0*SSIF/WAIF                                       TREA302
        CCIF  = COIF/(WAIF*28.32*10.0)                                  TREA303
      IF (QQOF .LT. 0.001)  GO TO 60                                    TREA304
        BCOF  = 16050.0*BDOF/WAOF                                       TREA305
        SCOF  = 16050.0*SSOF/WAOF                                       TREA306
        CCOF  = COOF/(WAOF*28.32*10.0)                                  TREA307
      KNTOF = KNTOF + 1                                                 TREA308
      GO TO 70                                                          TREA309
   60   BCOF  = 0.0                                                     TREA310
        SCOF  = 0.0                                                     TREA311
        CCOF  = 0.0                                                     TREA312
   70   BDOFT = BDOFT + BDOF                                            TREA313
        SSOFT = SSOFT + SSOF                                            TREA314
        COOFT = COOFT + COOF                                            TREA315
        BDIFT = BDIFT + BDIF                                            TREA316
        SSIFT = SSIFT + SSIF                                            TREA317
        WAIFT = WAIFT + WAIF                                            TREA318
        COIFT = COIFT + COIF                                            TREA319
        BDIN(1) = (1.0-OFACT)*BDIF                                      TREA320
        SSIN(1) = (1.0-OFACT)*SSIF                                      TREA321
        COIN    = (1.0-OFACT)*COIF                                      TREA322
        COINT   = COINT + COIN                                          TREA323
        WAIN(1) = QQIN(1)*DT*60.0                                       TREA324
        BCIN(1) = BCIF                                                  TREA325
        SCIN(1) = SCIF                                                  TREA326
        CCIN    = CCIF                                                  TREA327
C                                                                       TREA328
   80 IF (IRANGE .EQ. 0)  GO TO 1000                                    TREA329
      IF (QQIF .GT. QQIFMX)  QQIFMX = QQIF                              TREA330
      IF (QQOF .GT. QQOFMX)  QQOFMX = QQOF                              TREA331
      IF (QQIN(1) .GT. QQINMX)  QQINMX = QQIN(1)                        TREA332
      IF (BCIF .GT. BCIFMX)  BCIFMX = BCIF                              TREA333
      IF (BCOF .GT. BCOFMX)  BCOFMX = BCOF                              TREA334
      IF (BCIN(1) .GT. BCINMX)  BCINMX = BCIN(1)                        TREA335
      IF (SCIF .GT. SCIFMX)  SCIFMX = SCIF                              TREA336
      IF (SCOF .GT. SCOFMX)  SCOFMX = SCOF                              TREA337
      IF (SCIN(1) .GT. SCINMX)  SCINMX = SCIN(1)                        TREA338
      IF (CCIF .GT. CCIFMX)  CCIFMX = CCIF                              TREA339
      IF (CCOF .GT. CCOFMX)  CCOFMX = CCOF                              TREA340
      IF (CCIN .GT. CCINMX)  CCINMX = CCIN                              TREA341
      IF (QQIF .LT. QQIFMN)  QQIFMN = QQIF                              TREA342
      IF (QQOF .LT. QQOFMN)  QQOFMN = QQOF                              TREA343
      IF (QQIN(1) .LT. QQINMN)  QQINMN = QQIN(1)                        TREA344
      IF (BCIF .LT. BCIFMN)  BCIFMN = BCIF                              TREA345
      IF (BCOF .LT. BCOFMN)  BCOFMN = BCOF                              TREA346
      IF (BCIN(1) .LT. BCINMN)  BCINMN = BCIN(1)                        TREA347
      IF (SCIF .LT. SCIFMN)  SCIFMN = SCIF                              TREA348
      IF (SCOF .LT. SCOFMN)  SCOFMN = SCOF                              TREA349
      IF (SCIN(1) .LT. SCINMN)  SCINMN = SCIN(1)                        TREA350
      IF (CCIF .LT. CCIFMN)  CCIFMN = CCIF                              TREA351
      IF (CCOF .LT. CCOFMN)  CCOFMN = CCOF                              TREA352
      IF (CCIN .LT. CCINMN)  CCINMN = CCIN                              TREA353
        QQIFT = QQIFT + QQIF                                            TREA354
        QQOFT = QQOFT + QQOF                                            TREA355
        QQINT = QQINT + QQIN(1)                                         TREA356
        BCIFT = BCIFT + BCIF                                            TREA357
        BCOFT = BCOFT + BCOF                                            TREA358
        BCINT = BCINT + BCIN(1)                                         TREA359
        SCIFT = SCIFT + SCIF                                            TREA360
        SCOFT = SCOFT + SCOF                                            TREA361
        SCINT = SCINT + SCIN(1)                                         TREA362
        CCIFT = CCIFT + CCIF                                            TREA363
        CCOFT = CCOFT + CCOF                                            TREA364
        CCINT = CCINT + CCIN                                            TREA365
C                                                                       TREA366
      IF(ISTOR.NE.02)GO TO 1000                                         TREA367
      IF (QOUST .EQ. 0.0) GO TO 9998                                    TREA368
C-----------------  START REMOVALS, IN CASCADING LEVELS  ---------------TREA369
C                                                                       TREA370
C---------          LEVEL 1 BRANCH (FOR TREATMENT BY BAR RACKS)         TREA371
C                                                                       TREA372
 1000 IF(QQIF.LE.0.0)  GO TO 9998                                       TREA373
        K = ITREAT(1) - 10                                              TREA374
        L = 1                                                           TREA375
        BDINT(1) = BDINT(1) + BDIN(1)                                   TREA376
        SSINT(1) = SSINT(1) + SSIN(1)                                   TREA377
        WAINT(1) = WAINT(1) + WAIN(1)                                   TREA378
      GO TO (1100,1200), K                                              TREA379
C                                                                       TREA380
C                   11)  FOR NO BAR RACKS                               TREA381
C                                                                       TREA382
 1100 CALL BYPASS                                                       TREA383
      GO TO 1900                                                        TREA384
C                                                                       TREA385
C                   12)  FOR BAR RACKS                                  TREA386
C                                                                       TREA387
 1200   WARM(1) = 6.0*QQIN(1)*0.646*DT/1440.0                           TREA388
        QQRM(1) = WARM(1)/(DT*60.0)                                     TREA389
C                     SCREENINGS (85% MOISTURE) AT 6 CU.FT/MG, & 50 LB/CTREA390
        SSRM(1) = WARM(1)*50.0*0.15                                     TREA391
        BDRM(1) = 0.05*SSRM(1)                                          TREA392
        QQOU(1) = QQIN(1) - QQRM(1)                                     TREA393
        WAOU(1) = WAIN(1) - WARM(1)                                     TREA394
        BDOU(1) = BDIN(1) - BDRM(1)                                     TREA395
        SSOU(1) = SSIN(1) - SSRM(1)                                     TREA396
C                                                                       TREA397
 1220 IF (QQOU(1) .EQ. 0.0)  GO TO 1230                                 TREA398
        BCOU(1) = BDOU(1)*CONVER/QQOU(1)                                TREA399
        SCOU(1) = SSOU(1)*CONVER/QQOU(1)                                TREA400
      GO TO 1240                                                        TREA401
 1230   BCOU(1) = 0.0                                                   TREA402
        SCOU(1) = 0.0                                                   TREA403
 1240 IF (QQRM(1) .EQ. 0.0)  GO TO 1250                                 TREA404
        BCRM(1) = BDRM(1)*CONVER/QQRM(1)                                TREA405
        SCRM(1) = SSRM(1)*CONVER/QQRM(1)                                TREA406
      GO TO 1900                                                        TREA407
 1250   BCRM(1) = 0.0                                                   TREA408
        SCRM(1) = 0.0                                                   TREA409
C                                                                       TREA410
 1900 CALL TRLINK                                                       TREA411
C                                                                       TREA412
C---------          LEVEL 2 BRANCH (FOR INLET PUMPING)                  TREA413
C                                                                       TREA414
 2000   K = ITREAT(2) - 20                                              TREA415
        L = 2                                                           TREA416
        BDINT(2) = BDINT(2) + BDIN(2)                                   TREA417
        SSINT(2) = SSINT(2) + SSIN(2)                                   TREA418
        WAINT(2) = WAINT(2) + WAIN(2)                                   TREA419
      GO TO (2100,2200), K                                              TREA420
C                                                                       TREA421
C                   21)  FOR GRAVITY INLET (NO PUMPING, = BYPASS)       TREA422
C                                                                       TREA423
 2100 CALL BYPASS                                                       TREA424
      GO TO 2900                                                        TREA425
C                                                                       TREA426
C                   22)  FOR INLET PUMPING (STATION)                    TREA427
C                                                                       TREA428
 2200 CALL BYPASS                                                       TREA429
C                                                                       TREA430
 2900 CALL TRLINK                                                       TREA431
C                                                                       TREA432
C---------          LEVEL 3 BRANCH (FOR PRIMARY TREATMENT)              TREA433
C                                                                       TREA434
 3000   K = ITREAT(3) - 30                                              TREA435
        L = 3                                                           TREA436
        BDINT(3) = BDINT(3) + BDIN(3)                                   TREA437
        SSINT(3) = SSINT(3) + SSIN(3)                                   TREA438
        WAINT(3) = WAINT(3) + WAIN(3)                                   TREA439
      GO TO (3100,3200,3400,3400,3500), K                               TREA440
C                                                                       TREA441
C                   31)  FOR NO PRIMARY TREATMENT (BYPASS)              TREA442
C                                                                       TREA443
 3100 CALL BYPASS                                                       TREA444
      GO TO 3900                                                        TREA445
C                                                                       TREA446
C                   32) & 33)  FOR DISSOLVED AIR FLOATATION             TREA447
C                              (WITH OR WITHOUT CHEMICALS)              TREA448
C                                                                       TREA449
C  SELECT CONTINUATION THRU PROGRAM DEPENDING ON USE OR NON-USE OF      TREA450
C     CHEMICAL COAGULANTS                                               TREA451
 3200   OVFRA  = QQIN(3)*1000000.0*(1.0+0.01*RECIRC)/(1.547*TSURFA)     TREA452
C                   OVFRA    OVERFLOW RATE, GPD/SF                      TREA453
C                                                                       TREA454
C *** COMPUTE REMOVALS IN FLOTATION CHAMBER ASSUMING NO FLOC. CHEMICALS TREA455
C                                                                       TREA456
      IF (OVFRA .LT. 1000.0)  OVFRA = 1000.0                            TREA457
        BREFF  = 0.59 + 0.05*BCIN(3)/100.0 - 0.36*(OVFRA-1000.0)/7000.0 TREA458
        SREFF  = 0.656 + 0.06*SCIN(3)/190.0 - 0.40*(OVFRA-1000.0)/7000.0TREA459
      IF (ICHEM .NE. 1)  GO TO 3205                                     TREA460
C                                                                       TREA461
C *** COMPUTE REMOVALS IN FLOTATION CHAMBER ASSUMING FLOC CHEMICALS ARE TREA462
C                                                                       TREA463
        BREFF  = BREFF + 0.02                                           TREA464
        SREFF  = SREFF + (20000.0-OVFRA)/100000.0                       TREA465
      CHEMU=QQIN(3)*DT*60.0*7.48*100.0/1000000.                         TREA466
        CHEMUT(3) = CHEMUT(3) + CHEMU                                   TREA467
 3205 IF (ICL2 .NE. 1)  GO TO 3210                                      TREA468
        BREFF  = BREFF + 0.15                                           TREA469
C                   ADDED CL2 REDUCES BOD & COLIFORMS BUT DOES NOT AFFECTREA470
      IF (BCIN(3) .GT. 130.0)  CL2U = QQIN(3)*15.0*8.34*DT/             TREA471
     *                                (1.547*60.0*24.0)                 TREA472
      IF (BCIN(3) .LE. 130.0)  CL2U = QQIN(3)*10.0*8.34*DT/             TREA473
     *                                (1.547*60.0*24.0)                 TREA474
        CL2UT(3) = CL2UT(3) + CL2U                                      TREA475
      CALL SKILL(VOLDAF,SCIF,SCIN(3),QQIN(3),CCIN,CCOU)                  TREA476
 3210 CONTINUE                                                          TREA477
      IF (BREFF .GE. 0.60)  BREFF = 0.60                                TREA478
      IF (BREFF .LE. 0.18)  BREFF = 0.18                                TREA479
      IF (SREFF .GE. 0.82)  SREFF = 0.82                                TREA480
      IF (SREFF .LE. 0.20)  SREFF = 0.20                                TREA481
        BDRM(3)  = BREFF*BDIN(3)                                        TREA482
        SSRM(3)  = SREFF*SSIN(3)                                        TREA483
        QQRM(3)  = 0.015*QQIN(3)                                        TREA484
C  QQRM(3) IS FLOATED SCUM VOLUME                                       TREA485
      GO TO 3220                                                        TREA486
C                                                                       TREA487
 3203   QOUS    = QQIN(3) - QQRS                                        TREA488
        OVFRA   = QOUS*1000000.0*(1.0+0.01*RECIRC)/(1.547*TSURFA)       TREA489
      IF (OVFRA .LT. 1000.0)  OVFRA = 1000.0                            TREA490
C                   NO CHEMICALS USED                                   TREA491
        BDOUS   = BDIN(3) - BDRS                                        TREA492
        BCOUS   = 0.0                                                   TREA493
      IF (QOUS .GT. 0.0)  BCOUS = BDOUS*CONVER/QOUS                     TREA494
        SSOUS   = SSIN(3) - SSRS                                        TREA495
        SCOUS   = 0.0                                                   TREA496
      IF (QOUS .GT. 0.0)  SCOUS = SSOUS*CONVER/QOUS                     TREA497
        SREFF   = 0.528 - 0.486*(OVFRA-1000.0)/7000.0 + 0.06*SCOUS/190.0TREA498
        BREFF   = 0.475 + 0.05*BCOUS/100.0 - 0.405*(OVFRA-1000.0)/7000.0TREA499
      IF (ICHEM .NE. 1)  GO TO 3215                                     TREA500
C                   CHEMICALS USED                                      TREA501
        SREFF   = SREFF + 1.37*(20000.0-OVFRA)/100000.0                 TREA502
        BREFF   = BREFF + 1.30*0.02                                     TREA503
        CHEMU   = QOUS*DT*60.0*7.48*100.0/1000000.0                     TREA504
C                                                                       TREA505
C          CHEMU IS CHEMICALS USED PER TIMESTEP BASED ON USE AT 12 MG/L TREA506
        CHEMUT(3) = CHEMUT(3) + CHEMU                                   TREA507
 3215 IF (ICL2 .NE. 1)  GO TO 3219                                      TREA508
        BREFF   = BREFF + 0.15*1.30                                     TREA509
C                   CL2 REDUCES BOD & COLIFORMS, BUT NOT SS             TREA510
      IF (BCOUS .GT. 130.0)  CL2U = QOUS*15.0*8.34*DT/                  TREA511
     *                                (1.547*60.0*24.0)                 TREA512
      IF (BCOUS .LE. 130.0)  CL2U = QOUS*10.0*8.34*DT/                  TREA513
     *                                (1.547*60.0*24.0)                 TREA514
        CL2UT(3) = CL2UT(3) + CL2U                                      TREA515
      CALL SKILL(VOLDAF,SCIF,SCIN(3),QQIN(3),CCIN,CCOU)                  TREA516
 3219 CONTINUE                                                          TREA517
      IF (BREFF .GT. 0.48)  BREFF = 0.48                                TREA518
      IF (BREFF .LT. 0.15)  BREFF = 0.15                                TREA519
      IF (SREFF .GT. 0.75)  SREFF = 0.75                                TREA520
      IF (SREFF .LT. 0.15)  SREFF = 0.15                                TREA521
        BDRM(3) = BDRS + BREFF*BDOUS                                    TREA522
        SSRM(3) = SSRS + SREFF*SSOUS                                    TREA523
        QQRM(3) = QQRS + QOUS*0.010                                     TREA524
 3220   QQOU(3) = QQIN(3) - QQRM(3)                                     TREA525
        WAOU(3) = QQOU(3)*DT*60.0                                       TREA526
        BDOU(3) = BDIN(3) - BDRM(3)                                     TREA527
        SSOU(3) = SSIN(3) - SSRM(3)                                     TREA528
        WARM(3) = WAIN(3) - WAOU(3)                                     TREA529
C                                                                       TREA530
      IF (QQOU(3) .EQ. 0.0)  GO TO 3230                                 TREA531
        BCOU(3) = BDOU(3)*CONVER/QQOU(3)                                TREA532
        SCOU(3) = SSOU(3)*CONVER/QQOU(3)                                TREA533
      GO TO 3240                                                        TREA534
 3230   BCOU(3) = 0.0                                                   TREA535
        SCOU(3) = 0.0                                                   TREA536
 3240 IF (QQRM(3) .EQ. 0.0)  GO TO 3250                                 TREA537
        BCRM(3) = BDRM(3)*CONVER/QQRM(3)                                TREA538
        SCRM(3) = SSRM(3)*CONVER/QQRM(3)                                TREA539
      GO TO 3900                                                        TREA540
 3250   BCRM(3) = 0.0                                                   TREA541
        SCRM(3) = 0.0                                                   TREA542
      GO TO 3900                                                        TREA543
C                                                                       TREA544
C                   33) & 34)  FOR FINE SCREENS                         TREA545
C                                                                       TREA546
 3400   BDRM(3) = 0.2200*BDIN(3)                                        TREA547
        SSRM(3) = 0.2700*SSIN(3)                                        TREA548
        QQRM(3) = 0.0075*QQIN(3)                                        TREA549
        WARM(3) = QQRM(3)*DT*60.0                                       TREA550
        WARS = WARM(3)                                                  TREA551
        BDRS = BDRM(3)                                                  TREA552
        SSRS = SSRM(3)                                                  TREA553
        QQRS = QQRM(3)                                                  TREA554
      IF (ITREAT(3) .EQ. 33)  GO TO 3440                                TREA555
        QQOU(3) = QQIN(3) - QQRM(3)                                     TREA556
        WAOU(3) = QQOU(3)*DT*60.0                                       TREA557
        BDOU(3) = BDIN(3) - BDRM(3)                                     TREA558
        SSOU(3) = SSIN(3) - SSRM(3)                                     TREA559
      IF (QQOU(3) .EQ. 0.0)  GO TO 3410                                 TREA560
        BCOU(3) = BDOU(3)*CONVER/QQOU(3)                                TREA561
        SCOU(3) = SSOU(3)*CONVER/QQOU(3)                                TREA562
      GO TO 3420                                                        TREA563
 3410   BCOU(3) = 0.0                                                   TREA564
        SCOU(3) = 0.0                                                   TREA565
C  BCRM(3) AND SCRM(3) ARE THE CONCENTRATION OF BOD & SS IN THE SCREENINTREA566
 3420 IF (QQRM(3) .EQ. 0.0)  GO TO 3430                                 TREA567
        BCRM(3) = BDRM(3)*CONVER/QQRM(3)                                TREA568
        SCRM(3) = SSRM(3)*CONVER/QQRM(3)                                TREA569
      GO TO 3440                                                        TREA570
 3430   BCRM(3) = 0.0                                                   TREA571
        SCRM(3) = 0.0                                                   TREA572
 3440   SLOAD   = SSIN(3)/(DT*SCREEN)                                   TREA573
C                    SLOAD  = SOLIDS LOADING ON SCREENS (LB/MIN/SQ.FT)  TREA574
      IF(SLOAD .GT. 0.14)  IA=1                                         TREA575
      IF (ITREAT(3) .NE. 33)  GO TO 3900                                TREA576
        WARST = WARST + WARS                                            TREA577
        BDRST = BDRST + BDRS                                            TREA578
        SSRST = SSRST + SSRS                                            TREA579
      GO TO 3203                                                        TREA580
C                                                                       TREA581
C                   35)  FOR SEDIMENTATION                              TREA582
C                                                                       TREA583
 3500 CALL SEDIM                                                        TREA584
C                                                                       TREA585
 3900 CALL TRLINK                                                       TREA586
C                                                                       TREA587
C---------          LEVEL 4 BRANCH (FOR SECONDARY TREATMENT)            TREA588
C                                                                       TREA589
 4000   K = ITREAT(4) - 40                                              TREA590
        L = 4                                                           TREA591
        BDINT(4) = BDINT(4) + BDIN(4)                                   TREA592
        SSINT(4) = SSINT(4) + SSIN(4)                                   TREA593
        WAINT(4) = WAINT(4) + WAIN(4)                                   TREA594
      GO TO (4100,4200,4300), K                                         TREA595
C                                                                       TREA596
C                   41)  FOR NO SECONDARY TREATMENT (BYPASS)            TREA597
C                                                                       TREA598
 4100 CALL BYPASS                                                       TREA599
      GO TO 4900                                                        TREA600
C                                                                       TREA601
C                   42)  FOR MICROSTRAINERS                             TREA602
C                                                                       TREA603
 4200   FMS    = SQRT(400.0/TRIBA)                                      TREA604
      IF (FMS .GT. 1.0)  FMS = 1.0                                      TREA605
C                                                                       TREA606
      IF (SCIN(4) .LE. 70.0)  SCRM1 = SCIN(4)*SCIN(4)/140.0             TREA607
      IF (SCIN(4) .GT. 70.0)  SCRM1 = SCIN(4) - 35.0                    TREA608
        GPMSF  = 10000.0*FMS/SCRM1                                      TREA609
      IF (GPMSF .GE. 40.0)  GPMSF = 40.0                                TREA610
        CFSTR  = GPMSF*AREAMS*NMS/449.0                                 TREA611
      IF (CFSTR .GT. QQIN(4))  CFSTR = QQIN(4)                          TREA612
        CFSOF  = QQIN(4) - CFSTR                                        TREA613
        QQRM(4)= 0.10*NMS                                               TREA614
        QQOU(4)= QQIN(4) - QQRM(4)                                      TREA615
        WARM(4)= QQRM(4)*DT*60.0                                        TREA616
        WAOU(4)= QQOU(4)*DT*60.0                                        TREA617
        CFSTR2 = CFSTR - QQRM(4)                                        TREA618
        PSSTR  = CFSTR2*(SCIN(4)-SCRM1)*0.646*8.35*DT/1440.0            TREA619
        PSSOF  = CFSOF*SCIN(4)*0.646*8.35*DT/1440.0                     TREA620
        SSOU(4)= PSSTR + PSSOF                                          TREA621
        SSRM(4)= SSIN(4) - SSOU(4)                                      TREA622
        SCOU(4)= SSOU(4)/(QQOU(4)*0.646*8.35*DT/1440.0)                 TREA623
        SCRM(4)= SSRM(4)/(0.10*NMS*0.646*8.35*DT/1440.0)                TREA624
C                                                                       TREA625
      IF (BCIN(4) .GE. 27.0)  BCRM1 = BCIN(4) - 10.0                    TREA626
      IF (BCIN(4) .LT. 27.0)  BCRM1 = BCIN(4)*17.0/27.0                 TREA627
        PBDTR  = CFSTR2*(BCIN(4)-BCRM1)*0.646*8.35*DT/1440.0            TREA628
        PBDOF  = CFSOF*BCIN(4)*0.646*8.35*DT/1440.0                     TREA629
        BDOU(4)= PBDTR + PBDOF                                          TREA630
        BDRM(4)= BDIN(4) - BDOU(4)                                      TREA631
        BCOU(4)= BDOU(4)/(QQOU(4)*0.646*8.35*DT/1440.0)                 TREA632
        BCRM(4)= BDRM(4)/(0.10*NMS*0.646*8.35*DT/1440.0)                TREA633
      GO TO 4900                                                        TREA634
C                                                                       TREA635
C                   43)  FOR HIGH RATE FILTERS                          TREA636
C                                                                       TREA637
 4300 CALL HIGHRF                                                       TREA638
C                                                                       TREA639
 4900 CALL TRLINK                                                       TREA640
C                                                                       TREA641
C---------          LEVEL 5 BRANCH FOR EFFLUENT SCREENS                 TREA642
C                                                                       TREA643
 5000   K = ITREAT(5) - 50                                              TREA644
        L = 5                                                           TREA645
        BDINT(5) = BDINT(5) + BDIN(5)                                   TREA646
        SSINT(5) = SSINT(5) + SSIN(5)                                   TREA647
        WAINT(5) = WAINT(5) + WAIN(5)                                   TREA648
      GO TO (5100,5200), K                                              TREA649
C                                                                       TREA650
C                   51)  FOR NO EFFLUENT SCREENS (BYPASS)               TREA651
C                                                                       TREA652
 5100 CALL BYPASS                                                       TREA653
      GO TO 5900                                                        TREA654
C                                                                       TREA655
C                   52)  FOR EFFLUENT SCREENS                           TREA656
C                                                                       TREA657
C                   SCREENINGS VOLUME AT 0.05 CU.FT/M.G.                TREA658
C                                                                       TREA659
 5200   WARM(5) = 0.000000374*WAIN(5)                                   TREA660
        SSRM(5) = WARM(5)*50.0*0.15                                     TREA661
        BDRM(5) = 0.05*SSRM(5)                                          TREA662
        QQRM(5) = WARM(5)/(DT*60.0)                                     TREA663
        WAOU(5) = WAIN(5) - WARM(5)                                     TREA664
        BDOU(5) = BDIN(5) - BDRM(5)                                     TREA665
        SSOU(5) = SSIN(5) - SSRM(5)                                     TREA666
        QQOU(5) = QQIN(5) - QQRM(5)                                     TREA667
 5220 IF (QQOU(5) .EQ. 0.0)  GO TO 5230                                 TREA668
        BCOU(5) = BDOU(5)*CONVER/QQOU(5)                                TREA669
        SCOU(5) = SSOU(5)*CONVER/QQOU(5)                                TREA670
      GO TO 5240                                                        TREA671
 5230   BCOU(5) = 0.0                                                   TREA672
        SCOU(5) = 0.0                                                   TREA673
 5240 IF (QQRM(5) .EQ. 0.0)  GO TO 5250                                 TREA674
        BCRM(5) = BDRM(5)*CONVER/QQRM(5)                                TREA675
        SCRM(5) = SSRM(5)*CONVER/QQRM(5)                                TREA676
      GO TO 5900                                                        TREA677
 5250   BCRM(5) = 0.0                                                   TREA678
        SCRM(5) = 0.0                                                   TREA679
C                                                                       TREA680
C                                                                       TREA681
 5900 CALL TRLINK                                                       TREA682
C                                                                       TREA683
C---------          LEVEL 6 BRANCH (FOR OUTLET PUMPING)                 TREA684
C                                                                       TREA685
 6000   K = ITREAT(6) - 60                                              TREA686
        L = 6                                                           TREA687
        BDINT(6) = BDINT(6) + BDIN(6)                                   TREA688
        SSINT(6) = SSINT(6) + SSIN(6)                                   TREA689
        WAINT(6) = WAINT(6) + WAIN(6)                                   TREA690
      GO TO (6100,6200), K                                              TREA691
C                                                                       TREA692
C                   61)  FOR GRAVITY OUTLET (NO PUMPING, = BYPASS)      TREA693
C                                                                       TREA694
 6100 CALL BYPASS                                                       TREA695
      GO TO 6900                                                        TREA696
C                                                                       TREA697
C                   62)  FOR OUTLET PUMPING (STATION)                   TREA698
C                                                                       TREA699
 6200 CALL BYPASS                                                       TREA700
C                                                                       TREA701
 6900 CALL TRLINK                                                       TREA702
C                                                                       TREA703
C---------          LEVEL 7 BRANCH (FOR CHLORINE CONTACT TIME)          TREA704
C                                                                       TREA705
 7000   K = ITREAT(7) - 70                                              TREA706
        L = 7                                                           TREA707
        BDINT(7) = BDINT(7) + BDIN(7)                                   TREA708
        SSINT(7) = SSINT(7) + SSIN(7)                                   TREA709
        WAINT(7) = WAINT(7) + WAIN(7)                                   TREA710
      GO TO (7100,7200), K                                              TREA711
C                                                                       TREA712
C                   71)  FOR NO CONTACT TANK (BYPASS)                   TREA713
C                                                                       TREA714
 7100 IF (ITREAT(3) .EQ. 32 .OR. ITREAT(3) .EQ. 33 .OR.                 TREA715
     *    ITREAT(3) .EQ. 35)  GO TO 7110                                TREA716
      GO TO 7120                                                        TREA717
 7110 IF (ICL2 .GT. 0)  GO TO 7150                                      TREA718
C                   IF NO CHLORINATION ELSEWHERE,REDUCE COLIFORMS BY SS TREA719
 7120 IF (SCIF .EQ. 0.0)  GO TO 7130                                    TREA720
        CCOU = CCIN*SCIN(7)/SCIF                                        TREA721
      GO TO 7150                                                        TREA722
 7130   CCOU = CCIN                                                     TREA723
C                                                                       TREA724
 7150 CALL BYPASS                                                       TREA725
      GO TO 7900                                                        TREA726
C                                                                       TREA727
C                   72)  FOR CHLORINE CONTACT TANK                      TREA728
C                                                                       TREA729
 7200   CL2DEM = BCIN(7)/10.0                                           TREA730
      IF (CL2DEM .LT.  6.0)  CL2DEM =  6.0                              TREA731
      IF (CL2DEM .GT. 25.0)  CL2DEM = 25.0                              TREA732
        PCL2DM = CL2DEM*QQIN(7)*0.646*8.35                              TREA733
        CL2UC  = PCL2DM*DT/1440.0                                       TREA734
        CL2UT(7) = CL2UT(7) + CL2UC                                     TREA735
C                                                                       TREA736
        BCREDU  = 2.0*CL2DEM                                            TREA737
      IF (BCREDU .GT. BCIN(7))  BCREDU = 0.50*BCIN(7)                   TREA738
        BCOU(7) = BCIN(7) - BCREDU                                      TREA739
        QQRM(7) = 0.0                                                   TREA740
        QQOU(7) = QQIN(7)                                               TREA741
        WARM(7) = 0.0                                                   TREA742
        WAOU(7) = WAIN(7)                                               TREA743
        SSOU(7) = SSIN(7)                                               TREA744
        SSRM(7) = 0.0                                                   TREA745
        SCOU(7) = SCIN(7)                                               TREA746
        SCRM(7) = 0.0                                                   TREA747
        BDOU(7) = WAOU(7)*BCOU(7)/16050.0                               TREA748
        BDRM(7) = BDIN(7) - BDOU(7)                                     TREA749
        BCRM(7) = 0.0                                                   TREA750
C                                                                       TREA751
      CALL SKILL(VOLCON,SCIF,SCIN(7),QQIN(7),CCIN,CCOU)                  TREA752
C                                                                       TREA753
 7900 CALL TRLINK                                                       TREA754
C                                                                       TREA755
      GO TO 8000                                                        TREA756
 9998 QQOU(7)=0.0                                                       TREA757
      SCRM(7)=0.0                                                       TREA758
      BCRM(7)=0.0                                                       TREA759
      SCOU(7)=0.0                                                       TREA760
      BCOU(7)=0.0                                                       TREA761
      WAOU(7)=0.0                                                       TREA762
      QQRM(7)=0.0                                                       TREA763
      WARM(7)=0.0                                                       TREA764
      SSOU(7)=0.0                                                       TREA765
      SSRM(7)=0.0                                                       TREA766
      BDOU(7)=0.0                                                       TREA767
      BDRM(7)=0.0                                                       TREA768
      CCOU=0.0                                                          TREA769
C---------          COMBINE LEVEL 7 OUTFLOW WITH OVERFLOW, TO COMPUTE RETREA770
C                                                                       TREA771
 8000   QQRL = QQOU(7) + QQOF                                           TREA772
        BDRL = BDOU(7) + BDOF                                           TREA773
        SSRL = SSOU(7) + SSOF                                           TREA774
        WARL = WAOU(7) + WAOF                                           TREA775
        COOU = CCOU*DT*60.0*QQOU(7)*28.3*10.0                           TREA776
        CORL = COOU + COOF                                              TREA777
      IF (QQRL .LE. 0.0)  GO TO 8100                                    TREA778
        BCRL = BDRL*CONVER/QQRL                                         TREA779
        SCRL = SSRL*CONVER/QQRL                                         TREA780
        CCRL = CORL/(DT*60.0*QQRL*28.32*10.0)                           TREA781
C??                                              CHLORINATE OVERFLOW ?? TREA782
      GO TO 8200                                                        TREA783
 8100   BCRL = 0.0                                                      TREA784
        SCRL = 0.0                                                      TREA785
        CCRL = 0.0                                                      TREA786
C                                                                       TREA787
 8200   WARLT = WARLT + WARL                                            TREA788
        BDRLT = BDRLT + BDRL                                            TREA789
        SSRLT = SSRLT + SSRL                                            TREA790
        CORLT = CORLT + CORL                                            TREA791
C                                                                       TREA792
        CORM  = COIF - CORL                                             TREA793
        CORMT = CORMT + CORM                                            TREA794
        COOUT = COOUT + COOU                                            TREA795
        CCOUT = CCOUT + CCOU                                            TREA796
 8240 IF (IRANGE .EQ. 0)  GO TO 8300                                    TREA797
      IF (QQRL .GT. QQRLMX)  QQRLMX = QQRL                              TREA798
      IF (BCRL .GT. BCRLMX)  BCRLMX = BCRL                              TREA799
      IF (SCRL .GT. SCRLMX)  SCRLMX = SCRL                              TREA800
      IF (CCRL .GT. CCRLMX)  CCRLMX = CCRL                              TREA801
      IF (QQRL .LT. QQRLMN)  QQRLMN = QQRL                              TREA802
      IF (BCRL .LT. BCRLMN)  BCRLMN = BCRL                              TREA803
      IF (SCRL .LT. SCRLMN)  SCRLMN = SCRL                              TREA804
      IF (CCRL .LT. CCRLMN)  CCRLMN = CCRL                              TREA805
      IF (CCOU .GT. CCOUMX)  CCOUMX = CCOU                              TREA806
      IF (CCOU .LT. CCOUMN)  CCOUMN = CCOU                              TREA807
        QQRLT = QQRLT + QQRL                                            TREA808
        BCRLT = BCRLT + BCRL                                            TREA809
        SCRLT = SCRLT + SCRL                                            TREA810
        CCRLT = CCRLT + CCRL                                            TREA811
C                                                                       TREA812
C                   COMPUTE POLLUTION REDUCTION AT 11 SELECTED TIMESTEPSTREA813
C                                                                       TREA814
 8300 IF (KDT .EQ. NM(M))  GO TO 8400                                   TREA815
      GO TO 9000                                                        TREA816
 8400   MHOUR(M) = KHOUR                                                TREA817
        MMIN(M)  = KMIN                                                 TREA818
C                   WATER                                               TREA819
        QAV(M)   = 0.5*(QQIF+QQRL)                                      TREA820
C                   BOD                                                 TREA821
        BDCIF(M) = BCIF                                                 TREA822
        BDCRL(M) = BCRL                                                 TREA823
      IF (BDIF .LE. 0.0)  GO TO 8500                                    TREA824
        BDRD(M)  = 100.0*(BDIF - BDRL)/BDIF                             TREA825
      GO TO 8600                                                        TREA826
 8500   BDRD(M)  = 0.0                                                  TREA827
C                   SUSP. SOLIDS                                        TREA828
 8600   SSCIF(M) = SCIF                                                 TREA829
        SSCRL(M) = SCRL                                                 TREA830
      IF (SSIF .LE. 0.0)  GO TO 8700                                    TREA831
        SSRD(M)  = 100.0*(SSIF - SSRL)/SSIF                             TREA832
      GO TO 8800                                                        TREA833
 8700   SSRD(M)  = 0.0                                                  TREA834
C                   COLIFORMS                                           TREA835
 8800   COCIF(M) = CCIF                                                 TREA836
        COCRL(M) = CCRL                                                 TREA837
      IF (COIF .LE. 0.0)  GO TO 8900                                    TREA838
        CORD(M) = 100.0*(COIF-CORL)/COIF                                TREA839
      GO TO 8999                                                        TREA840
 8900   CORD(M) = 0.0                                                   TREA841
 8999 IF (M .LT. 11)  M = M + 1                                         TREA842
C                                                                       TREA843
C------------       PRINT SOLUTION FOR THIS TIME-STEP       ----------- TREA844
C                                                                       TREA845
 9000 IF (IPRINT .EQ. 0)  GO TO 9500                                    TREA846
      GO TO (9100,9200),IPRINT                                          TREA847
C                                                                       TREA848
C                   A)  ON A QUANTITY BASIS (IPRINT = 1)                TREA849
C                                                                       TREA850
 9100 WRITE(6,691)  KHOUR,KMIN,WAIF,BDIF,SSIF,                          TREA851
     *              COIF,WAOU(3),BDOU(3),SSOU(3),                       TREA852
     *              WAOU(4),BDOU(4),SSOU(4),                            TREA853
     *              WAOU(7),BDOU(7),COOU,                               TREA854
     *              WARL,BDRL,SSRL,CORL,                                TREA855
     *              WAOF,BDOF,SSOF,COOF,                                TREA856
     *              WARM(3),BDRM(3),SSRM(3),                            TREA857
     *              WARM(4),BDRM(4),SSRM(4),                            TREA858
     *              WARM(7),BDRM(7),CORM                                TREA859
  691 FORMAT('0', I2, ':', I2, ' ARR', F7.0, 2F6.1, E10.2, ' OUT',      TREA860
     *       2(F7.0, 2F6.1), F7.0, F6.1, E10.2, F7.0, 2F6.1, E10.2, /,  TREA861
     *       ' ', 5X,' OVF', F7.0, 2F6.1, E10.2, ' REM', 2(F7.0, 2F6.1),TREA862
     *       F7.0, F6.1, E10.2)                                         TREA863
      GO TO 9500                                                        TREA864
C                                                                       TREA865
C                   B)  ON A CONCENTRATION BASIS (IPRINT = 2)           TREA866
C                                                                       TREA867
 9200 WRITE(6,692)  KHOUR,KMIN,QQIF,BCIF,SCIF,CCIF,                     TREA868
     *              QQOU(3),BCOU(3),SCOU(3),                            TREA869
     *              QQOU(4),BCOU(4),SCOU(4),                            TREA870
     *              QQOU(7),BCOU(7),CCOU,                               TREA871
     *              QQRL,BCRL,SCRL,CCRL,                                TREA872
     *              QQOF,BCOF,SCOF,CCOF,                                TREA873
     *              QQRM(3),BCRM(3),SCRM(3),                            TREA874
     *              QQRM(4),BCRM(4),SCRM(4),                            TREA875
     *              QQRM(7),BCRM(7)                                     TREA876
  692 FORMAT('0', I2, ':', I2, ' ARR', F7.2, 2F6.0, E10.2, ' OUT',      TREA877
     *      2(F7.2, 2F6.0), F7.2, F6.0, E10.2, F7.2, 2F6.0, E10.2, /,   TREA878
     *       ' ', 5X,' OVF', F7.2, 2F6.0, E10.2, ' REM', 2(F7.2, 2F6.0),TREA879
     *       F7.2, F6.0)                                                TREA880
 9500 CONTINUE                                                          TREA881
        IA=0                                                            TREA882
      IF (KDT .LT. NDT) GO TO 9999                                      TREA883
C                                                                       TREA884
C ------------        SUMMARIZE                                         TREA885
C                                                                       TREA886
      IF (KNTOF .LT.1)  KNTOF = 10**12                                  TREA887
        WAIFT  = WAIFT*7.48/1000000.0                                   TREA888
        WAOFT  = WAOFT*7.48/1000000.0                                   TREA889
        WARMTT = 0.0                                                    TREA890
        BDRMTT = 0.0                                                    TREA891
        SSRMTT = 0.0                                                    TREA892
      DO 9600  L=1,7                                                    TREA893
        WAINT(L) = WAINT(L)*7.48/1000000.0                              TREA894
        WARMT(L) = WARMT(L)*7.48/1000000.0                              TREA895
        WARMTT = WARMTT + WARMT(L)                                      TREA896
        BDRMTT = BDRMTT + BDRMT(L)                                      TREA897
 9600   SSRMTT = SSRMTT + SSRMT(L)                                      TREA898
        WARLT  = WARLT*7.48/1000000.0                                   TREA899
        WTRMT1 = WARMT(1)*1000000.0/7.48                                TREA900
        WTRMT5 = WARMT(5)*1000000.0/7.48                                TREA901
        WAIFRF = 100.0*WARMTT/WAIFT                                     TREA902
        BDIFRF = 100.0*BDRMTT/BDIFT                                     TREA903
        SSIFRF = 100.0*SSRMTT/SSIFT                                     TREA904
        COIFRF = 100.0*CORMT/COIFT                                      TREA905
        WAINRF = 100.0*WARMTT/WAINT(1)                                  TREA906
        BDINRF = 100.0*BDRMTT/BDINT(1)                                  TREA907
        SSINRF = 100.0*SSRMTT/SSINT(1)                                  TREA908
        COINRF = 100.0*CORMT/COINT                                      TREA909
        CL2UTT = 0.0                                                    TREA910
        CHEMTT = 0.0                                                    TREA911
      DO 9700  L=1,8                                                    TREA912
        CL2UTT = CL2UTT + CL2UT(L)                                      TREA913
 9700   CHEMTT = CHEMTT + CHEMUT(L)                                     TREA914
      WRITE(6,697)  WAIFT,BDIFT,SSIFT,COIFT,WAOFT,BDOFT,SSOFT,COOFT,    TREA915
     *              WAINT(1),BDINT(1),SSINT(1),COINT,                   TREA916
     *              WARMTT,BDRMTT,SSRMTT,CORMT,WARLT,BDRLT,SSRLT,CORLT, TREA917
     *              WARMT(1),BDRMT(1),SSRMT(1),(NAME(I,J1), I=1,4),     TREA918
     *              WARMT(3),BDRMT(3),SSRMT(3),(NAME(I,J3), I=1,4)      TREA919
  697 FORMAT('1SUMMARY OF TREATMENT EFFECTIVENESS', //,                 TREA920
     *       '0', 20X, 'TOTALS', 15X,                                   TREA921
     *             'FLOW (M.G.)    BOD (LB)     SS (LB) COLIF (MPN)', /,TREA922
     *       ' ', 22X, 'INPUT', 15X, F10.3, 2F12.1, 1PE12.2, /,         TREA923
     *       ' ', 22X, 'OVERFLOW (BYPASS)   ',0PF10.3,2F12.1,1PE12.2, /,TREA924
     *       ' ', 22X, 'TREATED', 13X, 0PF10.3, 2F12.1, 1PE12.2, /,     TREA925
     *       ' ', 22X, 'REMOVED', 13X, 0PF10.3, 2F12.1, 1PE12.2, /,     TREA926
     *       ' ', 22X, 'RELEASED',12X, 0PF10.3, 2F12.1, 1PE12.2, //,    TREA927
     *       '0', 20X, 'REMOVALS', 14X,                                 TREA928
     *                 'FLOW(M.G.)    BOD (LB)     SS (LB)', /,         TREA929
     *       ' ', 22X, 'LEVEL 1', 11X, 0PF12.3, 2F12.1, 18X, '= ',4A4,/,TREA930
     *       ' ', 22X, 'LEVEL 3 (TOTAL)   ', F12.3, 2F12.1,18X,'= ',4A4)TREA931
      IF (ITREAT(3) .NE. 33)  GO TO 9800                                TREA932
        WARST = WARST*7.48/1000000.0                                    TREA933
      WRITE(6,695)  WARST, BDRST, SSRST                                 TREA934
  695 FORMAT(' ', 22X, 'FINE SCREENS (33) (',F11.3,2(')(', F10.1), ')' ,TREA935
     *            17X, '= ( FINE SCREENS )' )                           TREA936
 9800 WRITE(6,696)  WARMT(4),BDRMT(4),SSRMT(4),(NAME(I,J4), I=1,4),     TREA937
     *              WARMT(5),BDRMT(5),SSRMT(5),(NAME(I,J5), I=1,4),     TREA938
     *              WARMT(7),BDRMT(7),SSRMT(7),(NAME(I,J7), I=1,4),     TREA939
     *              WTRMT1,WTRMT5,                                      TREA940
     *              WAIFRF,BDIFRF,SSIFRF,COIFRF,WAINRF,BDINRF,SSINRF,   TREA941
     *              COINRF,CL2UT(3),CHEMUT(3),(NAME(I,J3), I=1,4),      TREA942
     *              CL2UT(4),CHEMUT(4),(NAME(I,J4), I=1,4),             TREA943
     *              CL2UT(7),CHEMUT(7),(NAME(I,J7), I=1,4),             TREA944
     *              CL2UTT,CHEMTT                                       TREA945
  696 FORMAT(' ', 22X, 'LEVEL 4', 11X, F12.3, 2F12.1, 18X, '= ', 4A4, /,TREA946
     *       ' ', 22X, 'LEVEL 5', 11X, F12.3, 2F12.1, 18X, '= ', 4A4, /,TREA947
     *       ' ', 22X, 'LEVEL 7', 11X, F12.3, 2F12.1, 18X, '= ', 4A4, /,TREA948
     *       ' ', 24X, 'TRASH:', /,                                     TREA949
     *       ' ', 22X, 'BAR RACKS', 9X, F12.3,                          TREA950
     *                 ' CU.FT (AT 50 LB/CU.FT.)', /,                   TREA951
     *       ' ', 22X, 'EFFLUENT SCREENS', 2X, F12.3,                   TREA952
     *                 ' CU.FT (AT 50 LB/CU.FT.)', //,                  TREA953
     *       '0', 20X, 'REMOVAL PERCENTAGES', 2X,                       TREA954
     *       ' FLOW (VOL)    BOD (LB)     SS (LB) COLIF (MPN)',  /,     TREA955
     *       ' ', 22X, 'OF OVERALL INPUTS', 1X, 4F12.2, /,              TREA956
     *       ' ', 22X, 'OF TREATED FRACTIONS', F10.2, 3F12.2, //,       TREA957
     *       '0', 20X, 'CONSUMPTIONS (LB)', 7X, 'CHLORINE', 4X,         TREA958
     *       'POLYMERS', /,                                             TREA959
     *       ' ', 22X, 'LEVEL 3', 13X, F10.1, F12.1, 30X, '= ', 4A4, /, TREA960
     *       ' ', 22X, 'LEVEL 4', 13X, F10.1, F12.1, 30X, '= ', 4A4, /, TREA961
     *       ' ', 22X, 'LEVEL 7', 13X, F10.1, F12.1, 30X, '= ', 4A4, /, TREA962
     *       ' ', 22X, 'TOTAL',    15X, F10.1, F12.1)                   TREA963
      WRITE(6,693)  (MHOUR(M),MMIN(M), M=1,11), (QAV(M), M=1,11),       TREA964
     *              (BDCIF(M), M=1,11),                                 TREA965
     *              (BDCRL(M), M=1,11), (BDRD(M), M=1,11),              TREA966
     *              (SSCIF(M), M=1,11), (SSCRL(M), M=1,11),             TREA967
     *              (SSRD(M), M=1,11), (COCIF(M), M=1,11),              TREA968
     *              (COCRL(M), M=1,11), (CORD(M), M=1,11)               TREA969
  693 FORMAT('0', 15X, 'REPRESENTATIVE VARIATION OF TREATMENT PERFORM', TREA970
     *       'ANCE WITH TIME (OVERALL).', /,                            TREA971
     *       '0', 11X, 'TIME', 15X, 11(4X, I2, ':', I2), /,             TREA972
     *       ' ', 11X, 'WATER', /,                                      TREA973
     *       ' ', 14X, 'AV. FLOW (CFS)  ', 11F9.2, /,                   TREA974
     *       ' ', 11X, 'BOD', /,                                        TREA975
     *       ' ', 14X, 'ARRIVING (MG/L) ', 11F9.2, /,                   TREA976
     *       ' ', 14X, 'RELEASED (MG/L) ', 11F9.2, /,                   TREA977
     *       ' ', 14X, '% REDUCTION (LB)', 11F9.2, /,                   TREA978
     *       ' ', 11X, 'S. SOLIDS ', /,                                 TREA979
     *       ' ', 14X, 'ARRIVING (MG/L) ', 11F9.2, /,                   TREA980
     *       ' ', 14X, 'RELEASED (MG/L) ', 11F9.2, /,                   TREA981
     *       ' ', 14X, '% REDUCTION (LB)', 11F9.2, /,                   TREA982
     *       ' ', 11X, 'COLIFORMS ', /,                                 TREA983
     *       ' ', 14X, 'ARR (MPN/100ML) ', 1P11E9.2, /,                 TREA984
     *       ' ', 14X, 'REL (MPN/100ML) ',   11E9.2, /,                 TREA985
     *       ' ', 14X, '% REDUCTION (LB)', 0P11F9.2)                    TREA986
      IF (IRANGE .EQ. 0)  GO TO 9999                                    TREA987
        QQIFMX = QQIFMX/1.547                                           TREA988
        QQOFMX = QQOFMX/1.547                                           TREA989
        QQINMX = QQINMX/1.547                                           TREA990
        QQRLMX = QQRLMX/1.547                                           TREA991
        QQIFT  = QQIFT/(1.547*NDT)                                      TREA992
        QQOFT  = QQOFT/(1.547*KNTOF)                                    TREA993
        QQINT  = QQINT/(1.547*NDT)                                      TREA994
        QQRLT  = QQRLT/(1.547*NDT)                                      TREA995
        QQIFMN = QQIFMN/1.547                                           TREA996
        QQOFMN = QQOFMN/1.547                                           TREA997
        QQINMN = QQINMN/1.547                                           TREA998
        QQRLMN = QQRLMN/1.547                                           TREA999
        QQRMMX(3) = QQRMMX(3)/1.547                                     TREA001
        QQRMMX(4) = QQRMMX(4)/1.547                                     TREA002
        QQRMMX(7) = QQRMMX(7)/1.547                                     TREA003
        QQOUMX(3) = QQOUMX(3)/1.547                                     TREA004
        QQOUMX(4) = QQOUMX(4)/1.547                                     TREA005
        QQOUMX(7) = QQOUMX(7)/1.547                                     TREA006
        QQRMT(3)  = QQRMT(3)/(1.547*NDT)                                TREA007
        QQRMT(4)  = QQRMT(4)/(1.547*NDT)                                TREA008
        QQRMT(7)  = QQRMT(7)/(1.547*NDT)                                TREA009
        QQOUT(3)  = QQOUT(3)/(1.547*NDT)                                TREA010
        QQOUT(4)  = QQOUT(4)/(1.547*NDT)                                TREA011
        QQOUT(7)  = QQOUT(7)/(1.547*NDT)                                TREA012
        QQRMMN(3) = QQRMMN(3)/1.547                                     TREA013
        QQRMMN(4) = QQRMMN(4)/1.547                                     TREA014
        QQRMMN(7) = QQRMMN(7)/1.547                                     TREA015
        QQOUMN(3) = QQOUMN(3)/1.547                                     TREA016
        QQOUMN(4) = QQOUMN(4)/1.547                                     TREA017
        QQOUMN(7) = QQOUMN(7)/1.547                                     TREA018
C                                                                       TREA019
        BCIFT = BCIFT/NDT                                               TREA020
        BCOFT = BCOFT/KNTOF                                             TREA021
        BCINT = BCINT/NDT                                               TREA022
        BCRLT = BCRLT/NDT                                               TREA023
        SCIFT = SCIFT/NDT                                               TREA024
        SCOFT = SCOFT/KNTOF                                             TREA025
        SCINT = SCINT/NDT                                               TREA026
        SCRLT = SCRLT/NDT                                               TREA027
        CCIFT = CCIFT/NDT                                               TREA028
        CCOFT = CCOFT/KNTOF                                             TREA029
        CCINT = CCINT/NDT                                               TREA030
        CCRLT = CCRLT/NDT                                               TREA031
        BCRMT(3) = BCRMT(3)/NDT                                         TREA032
        BCRMT(4) = BCRMT(4)/NDT                                         TREA033
        BCRMT(7) = BCRMT(7)/NDT                                         TREA034
        SCRMT(3) = SCRMT(3)/NDT                                         TREA035
        SCRMT(4) = SCRMT(4)/NDT                                         TREA036
        SCRMT(7) = SCRMT(7)/NDT                                         TREA037
        BCOUT(3) = BCOUT(3)/NDT                                         TREA038
        BCOUT(4) = BCOUT(4)/NDT                                         TREA039
        BCOUT(7) = BCOUT(7)/NDT                                         TREA040
        SCOUT(3) = SCOUT(3)/NDT                                         TREA041
        SCOUT(4) = SCOUT(4)/NDT                                         TREA042
        SCOUT(7) = SCOUT(7)/NDT                                         TREA043
      CCOUT    = CCOUT/NDT                                              TREA044
C                                                                       TREA045
      WRITE(6,698)  QQIFMX,QQOFMX,QQINMX,QQRMMX(3),QQOUMX(3),QQRMMX(4), TREA046
     *              QQOUMX(4),QQRMMX(7),QQOUMX(7),QQRLMX,               TREA047
     *              QQIFT,QQOFT,QQINT,QQRMT(3),QQOUT(3),QQRMT(4),       TREA048
     *              QQOUT(4),QQRMT(7),QQOUT(7),QQRLT,                   TREA049
     *              QQIFMN,QQOFMN,QQINMN,QQRMMN(3),QQOUMN(3),QQRMMN(4), TREA050
     *              QQOUMN(4),QQRMMN(7),QQOUMN(7),QQRLMN,               TREA051
     *              BCIFMX,BCOFMX,BCINMX,BCRMMX(3),BCOUMX(3),BCRMMX(4), TREA052
     *              BCOUMX(4),BCRMMX(7),BCOUMX(7),BCRLMX,               TREA053
     *              BCIFT,BCOFT,BCINT,BCRMT(3),BCOUT(3),BCRMT(4),       TREA054
     *              BCOUT(4),BCRMT(7),BCOUT(7),BCRLT,                   TREA055
     *              BCIFMN,BCOFMN,BCINMN,BCRMMN(3),BCOUMN(3),BCRMMN(4), TREA056
     *              BCOUMN(4),BCRMMN(7),BCOUMN(7),BCRLMN                TREA057
      WRITE(6,694)  SCIFMX,SCOFMX,SCINMX,SCRMMX(3),SCOUMX(3),SCRMMX(4), TREA058
     *              SCOUMX(4),SCRMMX(7),SCOUMX(7),SCRLMX,               TREA059
     *              SCIFT,SCOFT,SCINT,SCRMT(3),SCOUT(3),SCRMT(4),       TREA060
     *              SCOUT(4),SCRMT(7),SCOUT(7),SCRLT,                   TREA061
     *              SCIFMN,SCOFMN,SCINMN,SCRMMN(3),SCOUMN(3),SCRMMN(4), TREA062
     *              SCOUMN(4),SCRMMN(7),SCOUMN(7),SCRLMN,               TREA063
     *              CCIFMX,CCOFMX,CCINMX,CCOUMX,CCRLMX,                 TREA064
     *              CCIFT,CCOFT,CCINT,CCOUT,CCRLT                       TREA065
      IF (CCOFMN .LE. 0.0)  WRITE(6,688)  CCIFMN,CCOFMN,CCINMN,CCOUMN,  TREA066
     *                                    CCRLMN                        TREA067
  688 FORMAT(' MINIMUM  ', 1PE12.2, 0PE12.2, 1PE12.2, 60X, 2E12.2)      TREA068
      IF (CCOFMN .GT. 0.0)  WRITE(6,689)  CCIFMN,CCOFMN,CCINMN,CCOUMN,  TREA069
     *                                    CCRLMN                        TREA070
  689 FORMAT(' MINIMUM  ',   3E12.2, 60X, 2E12.2)                       TREA071
  698 FORMAT('1', 15X, 'SUMMARY OF FLOWS - MAXIMA, AVERAGES, AND ',     TREA072
     *       'MINIMA', //,                                              TREA073
     *       '0', 39X, 'TO',15X, 'LEVEL 3',17X, 'LEVEL 4',17X,'LEVEL 7',TREA074
     *       8X, 'RECOMBINED', /,                                       TREA075
     *       ' ', 13X, 'ARRIVING    OVERFLOW   TREATMENT     REMOVAL',  TREA076
     *       5X, 'OUTFLOW     REMOVAL     OUTFLOW     REMOVAL',         TREA077
     *       5X, 'OUTFLOW     RELEASE', //,                             TREA078
     *       '0',  5X, 'FLOW RATES (M.G.D.)', /,                        TREA079
     *       '0MAXIMUM  ', 10F12.3, /,                                  TREA080
     *       ' AVERAGE  ', 10F12.3, /,                                  TREA081
     *       ' MINIMUM  ', 10F12.3, ///,                                TREA082
     *       '0',  5X, 'BOD CONCENTRATIONS (MG/L)', /,                  TREA083
     *       '0MAXIMUM  ', 10F12.1, /,                                  TREA084
     *       ' AVERAGE  ', 10F12.1, /,                                  TREA085
     *       ' MINIMUM  ', 10F12.1, //)                                 TREA086
  694 FORMAT('0',  5X, 'SUSPENDED SOLIDS CONCENTRATIONS (MG/L)', /,     TREA087
     *       '0MAXIMUM  ', 10F12.1, /,                                  TREA088
     *       ' AVERAGE  ', 10F12.1, /,                                  TREA089
     *       ' MINIMUM  ', 10F12.1, ///,                                TREA090
     *       '0', 5X, 'COLIFORM CONCENTRATIONS (MPN/100ML)', /,         TREA091
     *       '0MAXIMUM  ', 1P3E12.2, 60X, 2E12.2, /,                    TREA092
     *       ' AVERAGE  ',   3E12.2, 60X, 2E12.2)                       TREA093
        QQIFMX = QQIFMX*1.547                                           TREA094
C                                                                       TREA095
 9999 RETURN                                                            TREA096
      END                                                               TREA097
C=======================================================================TREA098
