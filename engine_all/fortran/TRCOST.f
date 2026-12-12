      SUBROUTINE TRCOST                                                 TRCO  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TRCO  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       TRCO  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              TRCO  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    TRCO  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        TRCO  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTOF,TRIBA,SEDA,   TRCO  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, TRCO  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    TRCO  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     TRCO 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          TRCO 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  TRCO 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      TRCO 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      TRCO 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      TRCO 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         TRCO 16
      COMMON  /BLK1/NAME(4,21)                                          TRCO 17
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          TRCO 18
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    TRCO 19
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 TRCO 20
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      TRCO 21
     *  DUMSTR(11),DUMDEP(11),                                          TRCO 22
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       TRCO 23
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             TRCO 24
     *  ISTMOD,ISTTYP,ISTOUT,                                           TRCO 25
     *  QPUMP,DSTART,DSTOP,                                             TRCO 26
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          TRCO 27
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           TRCO 28
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         TRCO 29
      DIMENSION  ENR(15),NYEAR(7),ADJ(7),CAPCST(7),ALAND(7),CLACST(7),  TRCO 30
     *           ANNCST(7),ALACST(7),BASICM(7),CHCOST(7),OTHCST(7),     TRCO 31
     *           IENR(15),CL2CST(7)                                     TRCO 32
C                                                                       TRCO 33
      IF (ICOST .LT. 1)  GO TO 9999                                     TRCO 34
C                                                                       TRCO 35
      WRITE(6,601)                                                      TRCO 36
  601 FORMAT('1SUMMARY OF TREATMENT COSTS' ,/)                          TRCO 37
C                                                                       TRCO 38
C                    READ AND WRITE GENERAL COST PARAMETERS             TRCO 39
C                                                                       TRCO 40
      READ (5,501)  RATEPC, NYRS, MODYR, SITEF                          TRCO 41
  501 FORMAT(F10.2, 2I10, F10.4)                                        TRCO 42
      IF (MODYR .LT. 1970)  GO TO 9100                                  TRCO 43
      IF (MODYR .GT. 1980)  GO TO 9200                                  TRCO 44
C                   DEFAULT VALUES                                      TRCO 45
      IF (RATEPC .EQ. 0.0)  RATEPC = 7.00                               TRCO 46
      IF (NYRS   .EQ.   0)  NYRS   =   25                               TRCO 47
      IF (SITEF  .EQ. 0.0)  SITEF  = 1.00                               TRCO 48
        CRC = (1.0 + 0.01*RATEPC)**NYRS                                 TRCO 49
        CRF = 0.01*RATEPC*CRC/(CRC - 1.0)                               TRCO 50
        KENR= MODYR - 1969                                              TRCO 51
      READ(5,502)  (IENR(I), I=1,11)                                    TRCO 52
  502 FORMAT(8I10)                                                      TRCO 53
      WRITE(6,603)                                                      TRCO 54
  603 FORMAT('0', 15X, 'ASSUMED FUTURE ENGINEERING NEWS RECORD INDICES',TRCO 55
     *    /, ' ', 15X, 'CONSTRUCTION  -  20 CITY AVERAGE', /,           TRCO 56
     *       '0', 23X, 'YEAR', 5X, 'ENR INDEX', /)                      TRCO 57
      DO 700  I=1,11                                                    TRCO 58
        ENR(I) = IENR(I)                                                TRCO 59
        KYEAR = 1969 + I                                                TRCO 60
      WRITE(6,605)  KYEAR, IENR(I)                                      TRCO 61
  605 FORMAT(' ', 21X, I6, 5X, I6)                                      TRCO 62
  700 CONTINUE                                                          TRCO 63
C                                                                       TRCO 64
C                    READ GENERAL UNIT COSTS                            TRCO 65
C                                                                       TRCO 66
      READ(5,504)  UCLAND,UCPOWR,UCCL2,UCPOLY,UCALUM                    TRCO 67
  504 FORMAT(F10.0,F10.5,3F10.2)                                        TRCO 68
C                                                                       TRCO 69
C                    UCLAND = UNIT COST OF LAND,     $/ACRE             TRCO 70
C                    UCPOWR = UNIT COST OF POWER,    $/KWH              TRCO 71
C                    UCCL2  = UNIT COST OF CHLORINE, $/LB               TRCO 72
C                    UCPOLY = UNIT COST OF POLYMERS, $/LB               TRCO 73
C                    UCALUM = UNIT COST OF ALUM,     $/LB               TRCO 74
C                    RATEPC = INTEREST RATE FOR AMORTIZATION, PERCENT   TRCO 75
C                    NYRS   = AMORTIZATION PERIOD, YEARS                TRCO 76
C                    MODYR  = YEAR OF MODEL, FOR COSTS                  TRCO 77
C                    SITEF  = AN ENR FACTOR FOR GEOGRAPHIC LOCATION OF STRCO 78
C                    L      = LEVEL NUMBER                              TRCO 79
C                    ENR    = ENG. NEWS RECORD COST INDEX, FOR YEAR & LOTRCO 80
C                                                                       TRCO 81
C                   DEFAULT VALUES                                      TRCO 82
      IF (UCLAND .EQ. 0.0)  UCLAND = 20000.0                            TRCO 83
      IF (UCPOWR .EQ. 0.0)  UCPOWR =     0.02                           TRCO 84
      IF (UCCL2  .EQ. 0.0)  UCCL2  =     0.20                           TRCO 85
      IF (UCPOLY .EQ. 0.0)  UCPOLY =     1.25                           TRCO 86
      IF (UCALUM .EQ. 0.0)  UCALUM =     0.03                           TRCO 87
      WRITE(6,602)  RATEPC, NYRS, CRF, MODYR, SITEF                     TRCO 88
  602 FORMAT('0', 15X, 'COST PARAMETERS . .', /,                        TRCO 89
     *       ' ', 20X, 'INTEREST RATE        =', F10.2, ' PERCENT', /,  TRCO 90
     *       ' ', 20X, 'AMORTIZATION PERIOD  =',   I10, ' YEARS', /,    TRCO 91
     *       ' ', 20X, 'CAP. RECOVERY FACTOR =', F10.4, /,              TRCO 92
     *       ' ', 20X, 'YEAR OF SIMULATION   =',   I10, /,              TRCO 93
     *       ' ', 20X, 'SITE LOCATION FACTOR =', F10.4)                 TRCO 94
C                                                                       TRCO 95
      WRITE(6,604)  UCLAND,UCPOWR,UCCL2,UCPOLY,UCALUM                   TRCO 96
  604 FORMAT('0', 15X, 'UNIT COSTS . .', /,                             TRCO 97
     *       ' ', 20X, 'LAND     =', F10.2, '  $/ACRE', /,              TRCO 98
     *       ' ', 20X, 'POWER    =', F11.3,  ' $/KWH', /,               TRCO 99
     *       ' ', 20X, 'CHLORINE =', F11.3,  ' $/LB', /,                TRCO100
     *       ' ', 20X, 'POLYMERS =', F11.3,  ' $/LB', /,                TRCO101
     *       ' ', 20X, 'ALUM     =', F10.2, '  $/LB')                   TRCO102
C                                                                       TRCO103
C                   INITIALIZE                                          TRCO104
C                                                                       TRCO105
      DO 900  L=1,7                                                     TRCO106
        CAPCST(L) = 0.0                                                 TRCO107
        ALAND(L)  = 0.0                                                 TRCO108
        CLACST(L) = 0.0                                                 TRCO109
        ANNCST(L) = 0.0                                                 TRCO110
        ALACST(L) = 0.0                                                 TRCO111
        BASICM(L) = 0.0                                                 TRCO112
        CL2CST(L) = 0.0                                                 TRCO113
        CHCOST(L) = 0.0                                                 TRCO114
  900   OTHCST(L) = 0.0                                                 TRCO115
C                                                                       TRCO116
C                    CAPCST = CAPITAL COST OF INSTALLED EQUIPMENT, $    TRCO117
C                    ALAND  = AREA OF LAND REQIRED FOR THIS EQUIP, ACRESTRCO118
C                    CLACST = CAPITAL COST OF LAND REQUIRED, $          TRCO119
C                    ANNCST = AMORTIZED COST OF INSTALLED EQUIPMENT, $/YTRCO120
C                    ALACST = AMORTIZED COST OF LAND REQUIRED, $/YEAR   TRCO121
C                    BASICM = COST OF MINIMUM MAINTENENCE (NO STORMS), $TRCO122
C                    CL2CST = COST OF CHLORINE, $/STORM                 TRCO123
C                    CHCOST = COST OF POLYMERS AND ALUM, $/STORM        TRCO124
C                    OTHCST = ALL OTHER STORM COSTS, $/STORM            TRCO125
C                                                                       TRCO126
        Q    = QMOD(KMOD)                                               TRCO127
        QMGD = Q                                                        TRCO128
      IF (Q .LT. 12.0)  Q = 12.0                                        TRCO129
C                                                                       TRCO130
C---------          LEVEL 1 BRANCH (FOR TREATMENT BY BAR RACKS)         TRCO131
C                                                                       TRCO132
 1000   K = ITREAT(1) - 10                                              TRCO133
        L = 1                                                           TRCO134
      GO TO (2000,1200), K                                              TRCO135
C                                                                       TRCO136
C                   12)  FOR BAR RACKS                                  TRCO137
C                                                                       TRCO138
 1200 IF (SCRCAP .LT. 120.0)  SCRCAP = 120.0                            TRCO139
        CAPCST(1) = NSCRN*(11000.0 + 1000.0*(SCRCAP-120.0)/240.0)       TRCO140
     *                   *ENR(KENR)/1000.0                              TRCO141
C                     BASED ON JACKSONVILLE, 1959  (ENR = 790),ADJ TO ENTRCO142
      IF (QMGD .LE. 100.0)  CAPCST(1) = CAPCST(1) +                     TRCO143
     *              1000.0*10.0*QMGD**0.625                             TRCO144
     *                    *ENR(KENR)/1034.0                             TRCO145
      IF (QMGD .GT. 100.0)  CAPCST(1) = CAPCST(1) +                     TRCO146
     *              1000.0*(QMGD/100.0)*178.0                           TRCO147
     *                    *ENR(KENR)/1034.0                             TRCO148
        CAPCST(1) = CAPCST(1)*SITEF                                     TRCO149
C                    BASED ON 20 CITIES AV, ASSUMED 1966 (ENR = 1034)   TRCO150
        ALAND(1)  = (2700.0 + 3.0*QDESYN)/43560.0                       TRCO151
        CLACST(1) = ALAND(1)*UCLAND*ENR(KENR)/ENR(1)                    TRCO152
        ANNCST(1) = CAPCST(1)*CRF                                       TRCO153
        ALACST(1) = CLACST(1)*0.01*RATEPC                               TRCO154
        BASICM(1) = CAPCST(1)*0.01                                      TRCO155
        CL2CST(1) = 0.0                                                 TRCO156
        CHCOST(1) = 0.0                                                 TRCO157
        OTHCST(1) = 20.0 + 0.07*WTRMT1*ENR(KENR)/250.0                  TRCO158
C                     BASED ON WORCESTER, 1940  (ENR = 250)             TRCO159
C                                                                       TRCO160
C---------          LEVEL 2 BRANCH (FOR INLET PUMPING)                  TRCO161
C                                                                       TRCO162
 2000   K = ITREAT(2) - 20                                              TRCO163
        L = 2                                                           TRCO164
      GO TO (3000,2200), K                                              TRCO165
C                                                                       TRCO166
C                   22)  FOR INLET PUMPING (STATION)                    TRCO167
C                                                                       TRCO168
 2200   CAPCST(2) = 25000.0*(QMGD**0.58)*SITEF*ENR(KENR)/1314.0         TRCO169
      IF (QMGD .GT. 20.0)                                               TRCO170
     *  CAPCST(2) = 16000.0*(QMGD**0.73)*SITEF*ENR(KENR)/1314.0         TRCO171
      IF (QMGD .GT. 100.0)                                              TRCO172
     *  CAPCST(2) = QMGD*(16000.0/(100.0**0.27))*SITEF*ENR(KENR)/1314.0 TRCO173
        H = HEAD1                                                       TRCO174
      IF (H .LT. 10.0)  H = 10.0                                        TRCO175
        CAPCST(2) = CAPCST(2) + (H-10.0)*(0.0017 +                      TRCO176
     *              (ALOG10(QMGD)-0.778)*0.00095/1.824)                 TRCO177
        ALAND(2)  = QMGD*(975.0-QMGD)*6.0/(475.0*43560.0)               TRCO178
        CLACST(2) = ALAND(2)*UCLAND*ENR(KENR)/ENR(1)                    TRCO179
        ANNCST(2) = CAPCST(2)*CRF                                       TRCO180
        ALACST(2) = CLACST(2)*0.01*RATEPC                               TRCO181
        BASICM(2) = CAPCST(2)*0.02                                      TRCO182
        CL2CST(2) = 0.0                                                 TRCO183
        CHCOST(2) = 0.0                                                 TRCO184
        OTHCST(2) = 15.00 + UCPOWR*62.4*QDESYN*H/(550.0*1.341*0.7)      TRCO185
C                                                                       TRCO186
C---------          LEVEL 3 BRANCH (FOR PRIMARY TREATMENT)              TRCO187
C                                                                       TRCO188
 3000   K = ITREAT(3) - 30                                              TRCO189
        L = 3                                                           TRCO190
      GO TO (4000,3200,3200,3400,3500), K                               TRCO191
C                                                                       TRCO192
C                   32) & 33)  FOR DISSOLVED AIR FLOATATION             TRCO193
C                                                                       TRCO194
C                   BASED ON BAKER ST, SAN FRANCISCO, ADJUSTED          TRCO195
 3200 IF (QMGD .LE. 15.0) CAPCST(3) = 1.35*QMGD*                        TRCO196
     *    EXP(2.3026/(0.2075 + 0.0114*ALOG10(QMGD)))                    TRCO197
      IF (QMGD .GT. 15.0 .AND. QMGD .LE. 100.0)                         TRCO198
     *    CAPCST(3) = 1.35*QMGD*EXP(2.3026*(4.6032 -                    TRCO199
     *                0.0559*ALOG10(QMGD)))                             TRCO200
      IF (QMGD .GT. 100.0)  CAPCST(3) = 28000.0*1.35*QMGD               TRCO201
C                     BASED ON 20 CITIES AV, 1967 (ENR = 1098)          TRCO202
        CAPCST(3) = CAPCST(3)*SITEF*ENR(KENR)/1098.0                    TRCO203
C                   ADD FOR MECH. SCRAPERS IF NOT PRECEEDED BY FINE SCRETRCO204
      IF (ITREAT(3) .EQ. 33)  CAPCST(3) = CAPCST(3) + 500.0*QMGD        TRCO205
C                   ADD FOR CHLORINATOR (GAS FEED ASS'D) IF CHLORINE ADDTRCO206
      IF (ICL2 .GT. 0)  CAPCST(3) = CAPCST(3) + 500.0*QMGD              TRCO207
C                   ADD FOR DOSING EQUIP IF POLYMERS ADDED              TRCO208
C??   IF (ICHEM .GT. ))                                                 TRCO209
        ALAND(3)  = 10000.0*QMGD/(25.0*43560.0)                         TRCO210
        RQLAND = 2.0*TSURFA/43560.0                                     TRCO211
      IF (ALAND(3) .LT. RQLAND)  ALAND(3) = RQLAND                      TRCO212
        CLACST(3) = ALAND(3)*UCLAND*ENR(KENR)/ENR(1)                    TRCO213
        ANNCST(3) = CAPCST(3)*CRF                                       TRCO214
        ALACST(3) = CLACST(3)*0.01*RATEPC                               TRCO215
        BASICM(3) = CAPCST(3)*0.02                                      TRCO216
        CL2CST(3) = CL2UT(3)*UCCL2                                      TRCO217
        CHCOST(3) = CHEMUT(3)*UCPOLY                                    TRCO218
        OTHCST(3) = WAINT(3)*1000.0*0.004 + 15.00                       TRCO219
      IF (ITREAT(3) .EQ. 33)  GO TO 3400                                TRCO220
      GO TO 4000                                                        TRCO221
C                                                                       TRCO222
C                   33) & 34)  FOR FINE SCREENS                         TRCO223
C                                                                       TRCO224
 3400   CAPSC     = QMGD*12000.0*SITEF*ENR(KENR)/1314.0                 TRCO225
        CAPCST(3) = CAPCST(3) + CAPSC                                   TRCO226
        ALSC      = (Q/6.0)*3000.0/(43560.0*SQRT(Q/6.0))                TRCO227
        ALAND(3)  = ALAND(3) + ALSC                                     TRCO228
        CLASC     = ALSC*UCLAND                                         TRCO229
        CLACST(3) = ALAND(3)*UCLAND*ENR(KENR)/ENR(1)                    TRCO230
        ANNCST(3) = CAPCST(3)*CRF                                       TRCO231
        ANNSC     = CAPSC*CRF                                           TRCO232
        ALACST(3) = CLACST(3)*0.01*RATEPC                               TRCO233
        ALASC     = CLASC*0.01*RATEPC                                   TRCO234
        BMSC      = CAPSC*0.02                                          TRCO235
        BASICM(3) = BASICM(3) + BMSC                                    TRCO236
        CL2CST(3) = 0.0 + CL2CST(3)                                     TRCO237
        CHCOST(3) = 0.0 + CHCOST(3)                                     TRCO238
        OTHSC     = WAINT(3)*1000.0*0.006 + 15.00                       TRCO239
        OTHCST(3) = OTHCST(3) + OTHSC                                   TRCO240
      GO TO 4000                                                        TRCO241
C                                                                       TRCO242
C                   35)  FOR SEDIMENTATION                              TRCO243
C                                                                       TRCO244
 3500 GO TO (3600,3700), ISTOR                                          TRCO245
C                   IN NEW SED TANKS                                    TRCO246
 3600   CAPCST(3) = 43000.0*(QMGD*700.0/OVRSED)**0.91                   TRCO247
      IF (QMGD .GT. 100.0)  CAPCST(3) = 430.0*QMGD*(70000./OVRSED)**0.91TRCO248
        CAPCST(3) = CAPCST(3)*SITEF*ENR(KENR)/1000.0                    TRCO249
C                   BASED ON 20 CITIES AV, 1967 (ENR = 1098), ADJUSTED  TRCO250
        ALAND(3)  = Q*1000000.0*2.0/(OVRSED*43560.0)                    TRCO251
        OTHCST(3) = WAINT(3)*1000.0*0.004 + 15.00                       TRCO252
      GO TO 3800                                                        TRCO253
C                   IN STORAGE                                          TRCO254
 3700   CAPCST(3) = CPCUYD*(STORMX/27.0)*SITEF*ENR(KENR)/1314.0         TRCO255
        ALAND(3)  = APLAN/43560.0                                       TRCO256
        OTHCST(3) = WAINT(3)*1000.0*0.005                               TRCO257
C                   IN EITHER                                           TRCO258
 3800   CLACST(3) = ALAND(3)*UCLAND*ENR(KENR)/ENR(1)                    TRCO259
        ANNCST(3) = CAPCST(3)*CRF                                       TRCO260
        ALACST(3) = CLACST(3)*0.01*RATEPC                               TRCO261
        BASICM(3) = CAPCST(3)*0.01                                      TRCO262
        CHCOST(3) = 0.0                                                 TRCO263
        CL2CST(3) = CL2UT(3)*UCCL2                                      TRCO264
C                                                                       TRCO265
C---------          LEVEL 4 BRANCH (FOR SECONDARY TREATMENT)            TRCO266
C                                                                       TRCO267
 4000   K = ITREAT(4) - 40                                              TRCO268
        L = 4                                                           TRCO269
      GO TO (5000,4200,4300), K                                         TRCO270
C                                                                       TRCO271
C                   42)  FOR MICROSTRAINERS                             TRCO272
C                                                                       TRCO273
 4200   CAPCST(4) = 20000.0                                             TRCO274
      IF (QMGD .LT. 25.0)  CAPCST(4) = 30000.0                          TRCO275
        CAPCST(4) = CAPCST(4)*QMGD*SITEF*ENR(KENR)/1314.0               TRCO276
C                   BASED ON 20 CITIES AV, 1970 (ENR = ENR(1))          TRCO277
        ALAND(4)  = 0.50*Q*3000.0/(43560.0*SQRT(Q/12.0))                TRCO278
      IF (QMGD .LT. 25.0)  ALAND(4) = ALAND(4)*1.333                    TRCO279
        CLACST(4) = ALAND(4)*UCLAND*ENR(KENR)/ENR(1)                    TRCO280
        ANNCST(4) = CAPCST(4)*CRF                                       TRCO281
        ALACST(4) = CLACST(4)*0.01*RATEPC                               TRCO282
        BASICM(4) = CAPCST(4)*0.02                                      TRCO283
        CHCOST(4) = 0.0                                                 TRCO284
        CL2CST(4) = 0.0                                                 TRCO285
C                   BASED ON HANOVER PARK                               TRCO286
        OTHCST(4) = WAINT(4)*1000.0*0.006 + 15.00                       TRCO287
      GO TO 5000                                                        TRCO288
C                                                                       TRCO289
C                   43)  FOR HIGH RATE FILTERS                          TRCO290
C                                                                       TRCO291
 4300   CAPCST(4) = 0.6*90000.0*QMGD**0.67                              TRCO292
        CAPCST(4) = CAPCST(4)*SITEF*ENR(KENR)/1058.0                    TRCO293
C                   BASED ON 20 CITIES AV, 1967  (ENR = 1058)           TRCO294
        ALAND(4)  = Q*1000000.0*2.5/(1440.0*20.0*43560.0)               TRCO295
        CLACST(4) = ALAND(4)*UCLAND*ENR(KENR)/ENR(1)                    TRCO296
        ANNCST(4) = CAPCST(4)*CRF                                       TRCO297
        ALACST(4) = CLACST(4)*0.01*RATEPC                               TRCO298
        BASICM(4) = CAPCST(4)*0.02                                      TRCO299
        CHCOST(4) = CHEMUT(4)*UCPOLY                                    TRCO300
        CL2CST(4) = 0.0                                                 TRCO301
        OTHCST(4) = WAINT(4)*1000.0*0.010 + 15.00                       TRCO302
C                                                                       TRCO303
C---------          LEVEL 5 BRANCH (FOR EFFLUENT SCREENS)               TRCO304
C                                                                       TRCO305
 5000   K = ITREAT(5) - 50                                              TRCO306
        L = 5                                                           TRCO307
      GO TO (6000,5200), K                                              TRCO308
C                                                                       TRCO309
C                   52)  FOR EFFLUENT SCREENS                           TRCO310
C                                                                       TRCO311
 5200 IF (QMGD .GE. 100.0)  GO TO 5210                                  TRCO312
        CAPCST(5) = QMGD*(5000.0/QMGD**0.7)*SITEF*ENR(KENR)/1314.0      TRCO313T
C                   INSTALLATION BASED ON 20 CITIES AV, 1970            TRCO314
        CAPCST(5) = CAPCST(5) + 0.7*1000.0*10.0*(QMGD**0.625)*          TRCO315
     *                          SITEF*ENR(KENR)/1034.0                  TRCO316
C                   CHANNEL WKS BASED ON 20 CITIES AV, ASSUMED 1966 (ENRTRCO317
      GO TO 5220                                                        TRCO318
 5210   CAPCST(5) = QMGD*200.0*SITEF*ENR(KENR)/1314.0                   TRCO319
C                   INSTALLATION BASED ON 20 CITIES AV, 1970            TRCO320
        CAPCST(5) = CAPCST(5) + 0.7*1000.0*(QMGD/100.0)*178.0*          TRCO321
     *                          SITEF*ENR(KENR)/1034.0                  TRCO322
C                   CHANNEL WKS BASED ON 20 CITIES AV, ASSUMED 1966 (ENRTRCO323
 5220   ALAND(5)  = (2700.0 + 3.0*QDESYN)/43560.0                       TRCO324
        CLACST(5) = ALAND(5)*UCLAND*ENR(KENR)/ENR(1)                    TRCO325
        ANNCST(5) = CAPCST(5)*CRF                                       TRCO326
        ALACST(5) = CLACST(5)*0.01*RATEPC                               TRCO327
        BASICM(5) = CAPCST(5)*0.015                                     TRCO328
        CHCOST(5) = 0.0                                                 TRCO329
        CL2CST(5) = 0.0                                                 TRCO330
        OTHCST(5) = 15.0 + 0.30*WTRMT5*1000.0/250.0                     TRCO331
C                     BASED ON WORCESTER, 1940  (ENR = 250)             TRCO332
      GO TO 6000                                                        TRCO333
C                                                                       TRCO334
C---------          LEVEL 6 BRANCH (FOR OUTLET PUMPING)                 TRCO335
C                                                                       TRCO336
 6000   K = ITREAT(6) - 60                                              TRCO337
        L = 6                                                           TRCO338
      GO TO (7000,6200), K                                              TRCO339
C                                                                       TRCO340
C                   62)  FOR OUTLET PUMPING (STATION)                   TRCO341
C                                                                       TRCO342
 6200   CAPCST(6) = 25000.0*(QMGD**0.58)*SITEF*ENR(KENR)/1314.0         TRCO343
      IF (QMGD .GT. 20.0)                                               TRCO344
     *  CAPCST(6) = 16000.0*(QMGD**0.73)*SITEF*ENR(KENR)/1314.0         TRCO345
      IF (QMGD .GT. 100.0)                                              TRCO346
     *  CAPCST(6) = QMGD*(16000.0/(100.0**0.27))*SITEF*ENR(KENR)/1314.0 TRCO347
        H = HEAD2                                                       TRCO348
      IF (H .LT. 10.0)  H = 10.0                                        TRCO349
        CAPCST(6) = CAPCST(6) + (H-10.0)*(0.0017 +                      TRCO350
     *              (ALOG10(QMGD)-0.778)*0.00095/1.824)                 TRCO351
        ALAND(6)  = QMGD*(975.0-QMGD)*6.0/(475.0*43560.0)               TRCO352
        CLACST(6) = ALAND(6)*UCLAND*ENR(KENR)/ENR(1)                    TRCO353
        ANNCST(6) = CAPCST(6)*CRF                                       TRCO354
        ALACST(6) = CLACST(6)*0.01*RATEPC                               TRCO355
        BASICM(6) = CAPCST(6)*0.02                                      TRCO356
        CL2CST(6) = 0.0                                                 TRCO357
        CHCOST(6) = 0.0                                                 TRCO358
        OTHCST(6) = 15.00 + UCPOWR*62.4*QDESYN*H/(550.0*1.341*0.8)      TRCO359
C                                                                       TRCO360
C---------          LEVEL 7 BRANCH (FOR CHLORINE CONTACT TIME)          TRCO361
C                                                                       TRCO362
 7000   K = ITREAT(7) - 70                                              TRCO363
        L = 7                                                           TRCO364
      GO TO (8000,7200), K                                              TRCO365
C                                                                       TRCO366
C                   72)  FOR CHLORINE CONTACT TANK                      TRCO367
C                                                                       TRCO368
 7200   CAPCST(7) = 18350.0*QMGD**0.628*SITEF*ENR(KENR)/1000.0          TRCO369T
C                   ABOVE COSTS INCLUDE CHLORINATOR                     TRCO370T
C                   BASED ON AVERAGE B/T SMITH'S FIG. 16 AND M&E COST   TRCO371T
C                   CURVE BY RICH (ENR=1000)                            TRCO372T
        ALAND(7)  = 1.15*VOLCON/(10.0*43560.0)                          TRCO374
        CLACST(7) = ALAND(7)*UCLAND*ENR(KENR)/ENR(1)                    TRCO375
        ANNCST(7) = CAPCST(7)*CRF                                       TRCO376
        ALACST(7) = CLACST(7)*0.01*RATEPC                               TRCO377
        BASICM(7) = CAPCST(7)*0.02                                      TRCO378
        CL2CST(7) = CL2UT(7)*UCCL2                                      TRCO379
        CHCOST(7) = 0.0                                                 TRCO380
        OTHCST(7) = 15.00                                               TRCO381
C                                                                       TRCO382
C------------        PREPARE AND PRINT COST SUMMARY                     TRCO383
C                                                                       TRCO384
 8000   CPCSTT = 0.0                                                    TRCO385
        ALANDT = 0.0                                                    TRCO386
        CLCSTT = 0.0                                                    TRCO387
        ANCSTT = 0.0                                                    TRCO388
        ALCSTT = 0.0                                                    TRCO389
        BSICMT = 0.0                                                    TRCO390
        C2CSTT = 0.0                                                    TRCO391
        CHCSTT = 0.0                                                    TRCO392
        OTCSTT = 0.0                                                    TRCO393
      DO 8100  L=1,7                                                    TRCO394
        CPCSTT = CPCSTT + CAPCST(L)                                     TRCO395
        ALANDT = ALANDT + ALAND(L)                                      TRCO396
        CLCSTT = CLCSTT + CLACST(L)                                     TRCO397
        ANCSTT = ANCSTT + ANNCST(L)                                     TRCO398
        ALCSTT = ALCSTT + ALACST(L)                                     TRCO399
        BSICMT = BSICMT + BASICM(L)                                     TRCO400
        C2CSTT = C2CSTT + CL2CST(L)                                     TRCO401
        CHCSTT = CHCSTT + CHCOST(L)                                     TRCO402
 8100   OTCSTT = OTCSTT + OTHCST(L)                                     TRCO403
        CAPTOT = CPCSTT + CLCSTT                                        TRCO404
        ANNTOT = ANCSTT + ALCSTT + BSICMT                               TRCO405
        STMTOT = C2CSTT + CHCSTT + OTCSTT                               TRCO406
      WRITE(6,681)                                                      TRCO407
  681 FORMAT('0', 39X, 'CAPITAL   COSTS', 13X, 'ANNUAL   COSTS', 16X,   TRCO408
     *       'STORM  EVENT  COSTS')                                     TRCO409
      WRITE(6,682)                                                      TRCO410
  682 FORMAT(' ', 26X, '_________  ____________________  _____________',TRCO411
     *       '__________________  _______________________________')     TRCO412
      WRITE(6,683)                                                      TRCO413
  683 FORMAT(' ', 11X, 'TREATMENT', 8X, 'LEVEL', 6X, 'INSTAL      ',    TRCO414
     *       'LAND      INSTAL      LAND    MIN MAINT   CHLORINE   ',   TRCO415
     *       '  CHEM      OTHER')                                       TRCO416
      WRITE(6,684)                                                      TRCO417
  684 FORMAT(' ', 24X, 9('  _________') )                               TRCO418
      DO 8200  L=1,7                                                    TRCO419
        J = JM(L)                                                       TRCO420
 8200 WRITE(6,685)  (NAME(I,J), I=1,4), L, CAPCST(L), CLACST(L),        TRCO421
     *              ANNCST(L), ALACST(L), BASICM(L), CL2CST(L),         TRCO422
     *              CHCOST(L), OTHCST(L)                                TRCO423
  685 FORMAT(' ', 8X, 4A4, 5X, I2, F14.0, 7F11.0)                       TRCO424
      IF (ITREAT(3) .EQ. 33)  WRITE(6,686)  CAPSC, CLASC, ANNSC, ALASC, TRCO425
     *                                      BMSC, OTHSC                 TRCO426
  686 FORMAT(' ', 8X, '( FINE SCREENS )', 5X, '(3A)  (', F9.0,          TRCO427
     *       4(')(', F9.0), ')(', 2(7X, '0.)('), F9.0, ')' )            TRCO428
      WRITE(6,684)                                                      TRCO429
      WRITE(6,687)  CPCSTT, CLCSTT, ANCSTT, ALCSTT, BSICMT, C2CSTT,     TRCO430
     *              CHCSTT, OTCSTT                                      TRCO431
  687 FORMAT('0', 26X, 'SUBTOTAL', 8(' $', F9.0))                       TRCO432
      WRITE(6,682)                                                      TRCO433
      WRITE(6,688)  CAPTOT, ANNTOT, STMTOT                              TRCO434
  688 FORMAT('0', 26X, 'TOTAL', 9X, '$', F10.0, 16X, '$', F10.0, 22X,   TRCO435
     *       '$', F10.0)                                                TRCO436
      WRITE(6,682)                                                      TRCO437
C                                                                       TRCO438
        CAPTOT = CAPTOT/TRIBA                                           TRCO439
        ANNTOT = ANNTOT/TRIBA                                           TRCO440
        STMTOT = STMTOT/TRIBA                                           TRCO441
      WRITE(6,680)  CAPTOT, ANNTOT, STMTOT                              TRCO442
  680 FORMAT('0', 26X, 'TOTAL PER', /,                                  TRCO443
     *       ' ', 26X, 'TRIB ACRE', 5X, '$', F10.0, 16X, '$', F10.0,    TRCO444
     *       22X, '$', F10.0)                                           TRCO445
      WRITE(6,682)                                                      TRCO446
      WRITE(6,689)  ALANDT                                              TRCO447
  689 FORMAT('0', /, '0', 26X, 'TOTAL LAND REQUIREMENT =',              TRCO448
     *       F10.2, ' ACRES.')                                          TRCO449
      GO TO 9999                                                        TRCO450
C                                                                       TRCO451
C------------------ ERROR MESSAGES -------------------------------------TRCO452
C                                                                       TRCO453
 9000 WRITE(6,690)  L, ITREAT(L)                                        TRCO454
  690 FORMAT('0*** ITREAT(', I1, ') = ', I2,                            TRCO455
     *       ' IS OF A TYPE NOT PRESENTLY MODELED.  EXECUTION STOPPED') TRCO456
      STOP                                                              TRCO457
C                                                                       TRCO458
 9100 WRITE(6,691)  MODYR                                               TRCO459
  691 FORMAT('0***  YEAR OF MODEL =', I6, ' IS BEFORE 1970',            TRCO460
     *       ', WHICH IS NOT ACCEPTABLE TO THIS PROGRAM.')              TRCO461
      STOP                                                              TRCO462
C                                                                       TRCO463
 9200 WRITE(6,692)  MODYR                                               TRCO464
  692 FORMAT('0***  YEAR OF MODEL =', I6, ' IS AFTER 1980',             TRCO465
     *       ', WHICH IS NOT ACCEPTABLE TO THIS PROGRAM.')              TRCO466
      STOP                                                              TRCO467
C                                                                       TRCO468
C                                                                       TRCO469
 9999 RETURN                                                            TRCO470
      END                                                               TRCO471
C=======================================================================TRCO472
