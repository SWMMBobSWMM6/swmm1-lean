      SUBROUTINE FILTH                                                  FILT  1
C     SUBROUTINE TO DETERMINE AVERAGE DAILY DWF QUAL AND QUAN           FILT  2
C     ***                                                               FILT  3
      COMMON/DRWF/ DVDWF(7),DVBOD(7),DVSS(7),HVDWF(24),HVBOD(24),       FILT  4
     1             HVSS(24),HVCOLI(24),KTNUM,KDAY,KHOUR,KMINS           FILT  5
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         FILT  6
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            FILT  7
     2              DNORM(15,51),AFACT(15),RFACT(15)                    FILT  8
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      FILT  9
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     FILT 10
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   FILT 11
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  FILT 12
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           FILT 13
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    FILT 14
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    FILT 15
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              FILT 16
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       FILT 17
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               FILT 18
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,                  FILT 19X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),FILT 20
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),FILT 21
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   FILT 22X
     *  DUMSTR(11),DUMDEP(11),                                          FILT 23
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  FILT 24
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      FILT 25X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               FILT 26
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 FILT 27
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  FILT 28
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   FILT 29
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        FILT 30X
C     ***                                                               FILT 31
C     ***************************************************************   FILT 32
C     READ DAILY AND HOURLY CORRECTION FACTORS FOR SEWAGE               FILT 33
      READ(5,501) DVDWF,DVBOD,DVSS                                      FILT 34
  501 FORMAT(7F10.0)                                                    FILT 35
      READ(5,502) HVDWF,HVBOD,HVSS,HVCOLI                               FILT 36
  502 FORMAT (8F10.0)                                                   FILT 37
C                                                                       FILT 38
C**********                                                             FILT 39
C                                                                       FILT 40
C     READ TOTAL NUMBER OF SUBAREAS, TYPE OF FLOW AND QUALITY DATA      FILT 41
C     AVAILABLE, NUMBER OF PROCESS FLOWS, TIME SIMULATION BEGINS( DAY,  FILT 42
C     HOUR, AND MINUTE), CURRENT VALUE OF THE CONSUMER PRICE INDEX,CPI,:FILT 43
C     CURRENT VALUE OF THE COMPOSITE CONSTRUCTION COST INDEX, CCCI      FILT 44
      READ(5,503) KTNUM,KASE,NPF,KDAY,KHOUR,KMINS,CPI,CCCI,POPULA       FILT 45
C  POPULA IS THE TOTAL POP IN ALL AREAS IN THOUSANDS                    FILT 46
  503 FORMAT (6I5,2F5.1,F10.3)                                          FILT 47
      WRITE(6,601)                                                      FILT 48
  601 FORMAT('1',27X,'QUANTITY AND QUALITY OF D W F FOR EACH SUBAREA'//)FILT 49
C                                                                       FILT 50
C**********                                                             FILT 51
C     COMPUTE TOTAL INFILTRATION WITHIN STUDY AREA                      FILT 52
      AINFIL=0.0                                                        FILT 53
      DO 415 KK=1,NE                                                    FILT 54
  415 AINFIL= AINFIL+QINFIL(KK)                                         FILT 55
C     AINFIL=4.4                                                        KINGTEMP
C                                                                       FILT 56
      IF(KASE.NE.1) ADWF=0.0                                            FILT 57
C  IF KASE = 1 THE AVERAGE FLOW AND CHARACTERISTICS ARE KNOWN FOR THE   FILT 58
C      ENTIRE AREA BUT NOT FOR THE INDIVIDUAL SUBAREAS (EG SEWAGE PLANT FILT 59
C     DATA)                                                             FILT 60
C  IF KASE = 2 NO SUCH DATA IS AVAILABLE                                FILT 61
      IF (KASE - 1) 411,411,412                                         FILT 62
C                                                                       FILT 63
C**********KASE 1 FOLLOWS                                               FILT 64
C                                                                       FILT 65
C  ADWF ETC. ARE THE AVE DAILY VALUES OF DRY WEATHER FLOW IN CFS, BOD INFILT 66
C     MG/L, SUSP SOLIDS IN MG/L , RESPECTIVELY                          FILT 67
C     (FOR EXAMPLE, FROM A TREATMENT PLANT SERVING THE ENTIRE STUDY AREAFILT 68
  411 READ(5,504) ADWF,ABOD,ASUSO,ACOLI                                 FILT 69
  504 FORMAT (3F10.0,E10.2)                                             FILT 70
C  ACOLI IS THE VALUE OF TOTAL COLIFORMS IN MPN/100ML                   FILT 71
C  READ TOTAL AREA TO PLANT, INDUSTRIAL AREA, COMMERCIAL, RESIDENTIAL   FILT 72
C     HIGH INCOME, RESIDENTIAL AVE INCOME, RESIDENTIAL LOW INCOME, RESI-FILT 73
C     DENTIAL WITH GARBAGE GRINDERS, PARKS AND OPEN AREA - ALL IN ACRES FILT 74
C  AND TOTAL POPULATION                                                 FILT 75
      READ (5,505) TOTA, TINA, TCA, TRHA, TRAA, TRLA, TRGGA, TPOA       FILT 76
  505 FORMAT (8F8.0)                                                    FILT 77
C  COMPUTE TOTAL BOD AND SUSPENDED SOLIDS IN POUNDS PER DAY             FILT 78
      TOTBOD= (ADWF/1.547)*ABOD*8.34                                    FILT 79
      TOTSS=(ADWF/1.547)*ASUSO*8.34                                     FILT 80
C  COMPUTE TOTAL COLIFORMS IN MPN/DAY                                   FILT 81
      TCOLI=ACOLI*ADWF*2.447E+7                                         FILT 82
C  MAKE DATA CORRECTION FOR INFILTRATION                                FILT 83
      C1DWF= ADWF- AINFIL                                               FILT 84
C  MAKE DATA CORRECTION FOR PROCESS FLOWS                               FILT 85
C  FIRST INITIALIZE SUMATION QUANTITIES                                 FILT 86
      SUMQPF=0.0                                                        FILT 87
      SUMBOD=0.0                                                        FILT 88
      SUMSS=0.0                                                         FILT 89
C     NPF IS NUMBER OF PROCESS FLOWS                                    FILT 90
      IF(NPF.LE.0) GO TO 416                                            FILT 91
      DO 500 JJ=1,NPF                                                   FILT 92
C  READ PROCESS FLOW CHARACTERISTICS AND LOCATIONS                      FILT 93
      READ(5,506) INPUT, QPF, BODPF, SUSPF                              FILT 94
  506 FORMAT(I5,6F10.3)                                                 FILT 95
      SUMQPF=SUMQPF + QPF                                               FILT 96
      SUMBOD=SUMBOD +(QPF/1.547)*BODPF*8.34                             FILT 97
      SUMSS=SUMSS + (QPF/1.547)*SUSPF*8.34                              FILT 98
  500 CONTINUE                                                          FILT 99
  416 C2DWF=C1DWF-SUMQPF                                                FILT100
      IF(C2DWF.LE.0.0) GO TO 412                                        FILT101
      C1BOD=TOTBOD-SUMBOD                                               FILT102
      C1SS=TOTSS-SUMSS                                                  FILT103
C   ****                                                                FILT104
C  MAKE FINAL CORRECTIONS TO ALLOW FOR INCOME VARIATIONS, COMMERCIAL    FILT105
C     USE, GARBAGE GRINDERS, AND POPULATION                             FILT106
C     COMPUTE RESIDENTIAL AND COMMERCIAL AREA CONTRIBUTING TO PLANT     FILT107
      TDWFA=TOTA-TINA-TPOA                                              FILT108
C  COMPUTE WEIGHTED DWFA BASED ON EXPECTED VARIATIONS IN SEWAGE         FILT109
C     STRENGTH.                                                         FILT110
      WTDWFA= 0.9*TCA+1.2*TRHA+1.0*TRAA+0.8*TRLA+1.3*TRGGA              FILT111
C  COMPUTE CORRECTION FACTOR TO WEIGHT SEWAGE STRENGTH - NOTE BOD AND   FILT112
C     SS ARE AFFECTED EQUALLY                                           FILT113
      TDTR=TDWFA+TRGGA                                                  FILT114
      IF(TDTR.LE.0.0) CF=1.0                                            FILT115
      IF(TDTR.LE.0.0) GO TO 413                                         FILT116
      CF=WTDWFA/TDWFA                                                   FILT117
C  MODIFY MEASURED STRENGTHS TO PERMIT WEIGHTING IN SUBAREA COMPS       FILT118
  413 C2BOD=C1BOD/CF                                                    FILT119
      C2SS=C1SS/CF                                                      FILT120
      IF(C2BOD.LE.0.0) C2BOD=0.0                                        FILT121
      IF(C2SS.LE.0.0) C2SS= 0.0                                         FILT122
C   ***                                                                 FILT123
C  COMPUTE AVERAGE CORRECTED AND WEIGHTED DWF CHARACTERISTICS IN        FILT124
C     LBS/DAY/CFS.                                                      FILT125
      A1BOD=C2BOD/C2DWF                                                 FILT126
      A1SS=C2SS/C2DWF                                                   FILT127
      A1COLI=TCOLI/(POPULA*1000.)                                       FILT128
C  A1COLI IS THE AVERAGE NUMBER OF COLI PER CAPITA PER DAY              FILT129
      GO TO 414                                                         FILT130
C                                                                       FILT131
C**********KASE 2 FOLLOWS                                               FILT132
C                                                                       FILT133
C  IN THE EVENT MEASURED FLOW CHARACTERISTICS ARE NOT AVAILABLE ASSUME  FILT134
C     FOR A1BOD,  A1SS, AND A1COLI                                      FILT135
  412 A1BOD=1300.                                                       FILT136
C  THIS ASSUMES 85 GAL/CAP/DAY AND 0.20LBS/CAP/DAY FOR AVE INCOME       FILT137
      A1SS=1420.                                                        FILT138
C  THIS ASSUMES 85 GAL/CAP/DAY AND 0.22 LBS/CAP/DAY FOR AVE INCOME      FILT139
      A1COLI=2.00E+11                                                   FILT140
C  A1COLI,MPN/DAY/CAP, ASSUMES 200 BILLION COLIFORMS PER CAPITA PER DAY FILT141
      ADWF=POPULA*1000.*1.547*100./1000000.                             FILT142
C  THIS ASSUMES 100 GAL/CAP/DAY INCLUDING INFILTRATION                  FILT143
C                                                                       FILT144
C**********                                                             FILT145
C                                                                       FILT146
  414 WRITE (6,602) A1BOD, A1SS, A1COLI, ADWF                           FILT147
  602 FORMAT ('0',19X,'A1BOD =', F10.2,'LBSPERDAY/CFS'/21X,             FILT148
     . 'A1SS =', F10.2,' LBSPERDAY/CFS'/19X,'A1COLI =',1PE11.2,         FILT149
     .' MPN/DAY PER CAPITA'/21X,'ADWF =',0PF10.2,' CFS'//)              FILT150
C   ***                                                                 FILT151
      SMMDWF=0.00                                                       FILT152
      SMMBOD=0.00                                                       FILT153
      SMMSS=0.00                                                        FILT154
      TOTPOP=0.0                                                        FILT155
      SMMQQ=0.0                                                         FILT156
      WRITE(6,603)                                                      FILT157
  603 FORMAT ('0','KNUM',1X,'INPUT',7X,'DWF',2X,'+',2X,'INFIL',2X,'=',2XFILT158
     *,'QQDWF',1X,'KLAND',5X,'DWBOD',7X,'DWSS',9X,'TOTPOP',3X,'BODCONC' FILT159
     .,4X,'SSCONC',4X,' COLIFORMS')                                     FILT160
      WRITE (6,604)                                                     FILT161
  604 FORMAT (' ',17X,'CFS',6X,'CFS',7X,'CFS',11X,'LBS/MIN',4X,'LBS/MIN'FILT162
     . ,7X,'PERSONS',5X,'MG/L',6X,'MG/L',5X,' MPN/100ML'//)             FILT163
      QQ=0.0                                                            FILT164
      QQDWF=0.0                                                         FILT165
      SMTDWF=0.0                                                        FILT166
C                                                                       FILT167
C**********TIMESTEP COMPUTATIONS FOLLOW                                 FILT168
C**********FLOW                                                         FILT169
C                                                                       FILT170
      DO 300 I=1,KTNUM                                                  FILT171
      DWF=0.0                                                           FILT172
C     COMPUTE DWF FOR EACH SUBAREA                                      FILT173
C     SUBAREAS IN A CITY ARE CHOSEN PRIMARILY ON LAND USE CRITERIA      FILT174
      READ(5,507)KNUM,INPUT,KLAND,METHOD,KUNIT,WATER,PRICE,SEWAGE,ASUB, FILT175
     1POPDEN,DWLNGS,FAMILY,VALUE,PCGG,SAQPF,SABPF,SASPF,XINCOM,MSUBT    FILT176
  507 FORMAT(2I3,3I1,13F5.0,I2)                                         FILT177X
C     DATA CHECK AND ASSUMPTIONS NECESSARY TO OVERCOME MISSING DATA     FILT178
C     IF HOUSE VALUATION(VALUE) IS UNDEFINED, ASSUME $20,000 HOMES      FILT179
  110 IF(VALUE)111,111,112                                              FILT180
  111 VALUE=20.0                                                        FILT181
C     CHECK ON WHETHER POPULATION DENSITY OR THE NUMBER OF DWELLINGS    FILT182
C     FOR EACH SUBAREA ARE INCLUDED AS INPUT DATA                       FILT183
C     CORRECT VALUE TO 1960 DOLLARS USING DEPARTMENT OF INTERIOR        FILT184
C     COMPOSITE CONSTRUCTION COST INDEX(1960 VALUE OF CCCI=103.0)       FILT185
  112 IF(CCCI.LE.0.0) CCCI= 103.0                                       FILT186
      VALUE= VALUE*103.0/CCCI                                           FILT187
      IF(DWLNGS)113,113,130                                             FILT188
  113 IF(POPDEN)114,114,115                                             FILT189
C     IF BOTH POPULATION DENSITY AND NUMBER OF DWELLINGS PER SUBAREA    FILT190
C     ARE NOT TABULATED, ASSUME 10 DWELLING UNITS PER ACRE              FILT191
  114 DWLNGS=10.0*ASUB                                                  FILT192
      GO TO 130                                                         FILT193
  115 IF(FAMILY)116,116,117                                             FILT194
C     IF POPULATION DENSITY BUT NOT NUMBER PER HOUSEHOLD(FAMILY) IS     FILT195
C     TABULATED, ASSUME FAMILY=3.0                                      FILT196
  116 FAMILY=3.0                                                        FILT197
  117 DWLNGS=POPDEN*ASUB/FAMILY                                         FILT198
C     METHOD USED TO ESTIMATE D W F WITH MEASURED SEWAGE OR WATER FLOWS FILT199
  130 IF(SEWAGE)131,131,136                                             FILT200
  131 IF(WATER)100,100,133                                              FILT201
C     CHECK UNITS OF WATER DATA AND USE APPROPRIATE CONVERSION FACTOR   FILT202
  133 IF(KUNIT)135,135,134                                              FILT203
  134 DWF=WATER/(30.4*24.*3600.)*1000.                                  FILT204
      GO TO 200                                                         FILT205
  135 DWF=WATER/(30.4*24.*3600.)*0.134*1000.                            FILT206
      GO TO 200                                                         FILT207
  136 DWF=SEWAGE                                                        FILT208
      GO TO 200                                                         FILT209
C     GO TO APPROPRIATE DWF ESTIMATE DEPENDING ON TYPE OF LAND USE      FILT210
C     TYPE 1 SINGLE FAMILY RESIDENTIAL                                  FILT211
C     TYPE 2 MULTI-FAMILY RESIDENTIAL                                   FILT212
C     TYPE 3 COMMERCIAL                                                 FILT213
C     TYPE 4 INDUSTRIAL                                                 FILT214
C     TYPE 5 UNDEVELOPED OR PARKLANDS                                   FILT215
  100 GO TO(10,20,30,40,50),KLAND                                       FILT216
C     METHOD TO ESTIMATE DWF IN SINGLE FAMILY RESIDENTIAL SUBAREAS      FILT217
C     CHECK ON WHETHER PRICE OF WATER IS INCLUDED AS INPUT DATA         FILT218
C     THIS DETERMINES WHICH OF LINAWEAVER'S EQUATION TO USE             FILT219
C     LINAWEAVER'S EQUATIONS ALSO DEPEND ON WHETHER WATER IS METERED    FILT220
C     ASSUME FLAT RATE PRICING IF METERING IS NOT INDICATED IN DATA     FILT221
   10 IF(METHOD-1)20,11,20                                              FILT222
   11 IF(PRICE)12,12,13                                                 FILT223
C     EQUATION 1 LINAWEAVER                                             FILT224
   12 DWF=(178.+3.28*VALUE)*DWLNGS*0.134/(24.*3600.)                    FILT225
      GO TO 200                                                         FILT226
C     EQUATION 2 METERED WITH PUBLIC SEWER LINAWEAVER AND HOWE          FILT227
C     CORRECT PRICE TO 1965 DOLLARS USING THE CONSUMER PRICE INDEX(1965 FILT228
C     CPI=109.0)                                                        FILT229
   13 IF (CPI.LE.0.0) CPI= 109.9                                        FILT230
      PRICE= PRICE*109.9/CPI                                            FILT231
      DWF=(206.+3.47*VALUE-1.30*PRICE)*DWLNGS*0.134/(24.*3600.)         FILT232
      GO TO 200                                                         FILT233
C     METHOD TO ESTIMATE DWF IN MULTI-FAMILY RESIDENTIAL SUBAREAS       FILT234
C     CHECK ON WHETHER VALUE AND FAMILY ARE INCLUDED AS INPUT DATA      FILT235
   20 IF(FAMILY)21,21,22                                                FILT236
   21 FAMILY=3.0                                                        FILT237
C     EQUATION 3 FLAT RATE AND APARTMENTS WITH PUBLIC SEWER L. AND H.   FILT238
   22 DWF=(28.9+4.39*VALUE+33.6*FAMILY)*DWLNGS*0.134/(24.*3600.)        FILT239
      GO TO 200                                                         FILT240
C     DWF MODEL REQUIRES WATER OR SEWAGE INPUTS                         FILT241
C     TO ESTIMATE DWF FOR COMMERCIAL OR INDUSTRIAL SUBAREAS             FILT242
   30 DWF=DWF+SAQPF                                                     FILT243
      GO TO 200                                                         FILT244
   40 DWF=DWF+SAQPF                                                     FILT245
      GO TO 200                                                         FILT246
   50 DWF=0.0                                                           FILT247
  200 CONTINUE                                                          FILT248
      POP=ASUB*POPDEN                                                   FILT249
      TOTPOP=TOTPOP+POP                                                 FILT250
      IF(ADWF.LE.0.0) QQF=0.0                                           FILT251
      IF(ADWF.GT.0.0) QQF=AINFIL/ADWF                                   FILT252
      QQ=QQF*DWF                                                        FILT253
      IF(KLAND.NE.4) QQ=QQF*DWF                                         FILT253A
      IF(KLAND.EQ.4) QQ=0.0                                             FILT253B
      QQDWF=DWF+QQ                                                      FILT254
C                                                                       FILT255
C**********QUALITY                                                      FILT256
C                                                                       FILT257
C     COMPUTE DWF QUALITY FOR EACH SUBAREA                              FILT258
C     DAILY QUALITY AVERAGES ARE CONVERTED TO SUBAREA QUALITY RATES     FILT261
C     (LBS/SEC)                                                         FILT262
  201 CONTINUE                                                          FILT263
      C1DT=DT/(24.0*60.0*60.0)                                          FILT264
      IF(XINCOM.LE.0.0) XINCOM=VALUE/2.5                                FILT265
      IF (KLAND.LE.2) GO TO 421                                         FILT266
      IF(KLAND.EQ.3) GO TO 422                                          FILT267
      IF (KLAND.EQ.4) GO TO 423                                         FILT268
  424 DWBOD=DWF*A1BOD*C1DT                                              FILT269
      DWSS=DWF*A1SS*C1DT                                                FILT270
      GO TO 25                                                          FILT271
  422 DWBOD=DWF*0.9*A1BOD*C1DT                                          FILT272
      DWSS=DWF*0.9*A1SS*C1DT                                            FILT273
      GO TO 25                                                          FILT274
  423 DWBOD=(SAQPF/1.547)*SABPF*8.34*C1DT                               FILT275
      DWSS=(SAQPF/1.547)*SASPF*8.34*C1DT                                FILT276
      GO TO 25                                                          FILT277
C  COMPUTE RESIDENTIAL STRENGTHS ON THE BASIS OF INCOME AND GARBAGE     FILT278
C     GRINDERS.                                                         FILT279
  421 DWBOD=DWF*A1BOD*C1DT                                              FILT280
      DWSS=DWF*A1SS*C1DT                                                FILT281
      IF(XINCOM.GT.15.) DWBOD=1.2*DWBOD                                 FILT282
      IF (XINCOM.GT.15.)DWSS=1.2*DWSS                                   FILT283
      IF(XINCOM.LT.7.)DWBOD =0.8*DWBOD                                  FILT284
      IF(XINCOM.LT.7.) DWSS=0.8*DWSS                                    FILT285
      DWBOD=DWBOD+(0.3*PCGG*DWBOD)/100.                                 FILT286
      DWSS=DWSS+(0.3*PCGG*DWSS)/100.                                    FILT287
   25 DW1BOD=DWBOD*60./DT                                               FILT288
      DW1SS=DWSS*60./DT                                                 FILT289
      WRITE(6,605) KNUM,INPUT,DWF,QQ,QQDWF,KLAND,DW1BOD,DW1SS           FILT290
  605 FORMAT(' ',2I5,3F10.2,I6,1F11.2,1F11.2)                           FILT291
C  COMPUTE TOTAL QUANTITIES IN SYSTEM                                   FILT292
      SMMDWF=SMMDWF+ DWF                                                FILT293
      SMMBOD=SMMBOD + DWBOD                                             FILT294
      SMMSS=SMMSS + DWSS                                                FILT295
      SMMQQ=SMMQQ+QQ                                                    FILT296
      SMTDWF=SMMQQ+SMMDWF                                               FILT297
      IF(SMTDWF.LE.0.0) DWCOLI=0.0                                      FILT259X
      IF(SMTDWF.GT.0.0) DWCOLI=A1COLI*TOTPOP/(SMTDWF*2.447E+7)          FILT260X
      D2COLI=A1COLI*POP/(60.*24.*60.)                                   FILT298
C  D2COLI  IS THE TOTAL DWF COLI FROM THE ASUB IN MPN/SEC               FILT299
      INPUT=NIN(INPUT)                                                  FILT300
      WDWF(INPUT,1)=(DWBOD/DT)+WDWF(INPUT,1)                            FILT301
      WDWF(INPUT,2)=(DWSS/DT)+WDWF(INPUT,2)                             FILT302
       WDWF(INPUT,3)=D2COLI+WDWF(INPUT,3)                               FILT303
      IF(MSUBT)800,800,426                                              FILT304
  426 BODCON=(SMMBOD*1000000.)/(SMTDWF*DT*7.48*8.34)                    FILT305
      SSCONC=(SMMSS*1000000.)/(SMTDWF*DT*7.48*8.34)                     FILT306
      WRITE(6,606) SMMDWF,SMMQQ,SMTDWF,SMMBOD,SMMSS,TOTPOP,BODCON,SSCONCFILT307
     .,DWCOLI                                                           FILT308
  606 FORMAT('0',10X,'SUBTOTALS'//11X,3F10.2,6X,1F11.2,' LBS', 1F7.2,' LFILT309
     *BS',3F10.0,3X,1PE10.2//)                                          FILT310
  800 CONTINUE                                                          FILT311
      QDWF(INPUT)=QDWF(INPUT)+DWF                                       FILT312
  300 CONTINUE                                                          FILT313
C                                                                       FILT314
C**********END OF TIMESTEP COMPUTATION                                  FILT315
C                                                                       FILT316
      BODCON=(SMMBOD*1000000.)/(SMTDWF*DT*7.48*8.34)                    FILT317
      SSCONC=(SMMSS*1000000.)/(SMTDWF*DT*7.48*8.34)                     FILT318
      WRITE (6,607) SMMDWF,SMMQQ,SMTDWF,SMMBOD,SMMSS,TOTPOP,BODCON,     FILT319
     .SSCONC, DWCOLI                                                    FILT320
  607 FORMAT ('0',10X,'TOTALS'//11X,3F10.2,6X,1F11.2,' LBS', 1F7.2,' LBSFILT321
     *',3F10.0,3X,1PE10.2)                                              FILT322
C**********                                                             FILT323
C                                                                       FILT324
      IF(KASE.NE.1) GO TO 430                                           FILT325
      IF(ADWF.EQ.0.) GO TO 430                                          FILT326
      CF2= ADWF/SMTDWF                                                  FILT327
      WRITE(6,608) ADWF,SMTDWF,CF2                                      FILT328
  608 FORMAT(/' COMPARISON OF MEASURED AND CALCULATED TOTAL SEWAGE      FILT329
     1 FLOW:   ADWF=',F6.2,' CFS  SMTDWF=',F6.2,' CFS'/' CORRECTION FACTFILT330
     *OR (CF2) OF',F5.2,' APPLIED TO THE DWF (QUANTITY AND QUALITY) AT EFILT331
     *ACH INLET')                                                       FILT332
      GO TO 431                                                         FILT333
  430 CF2=1.                                                            FILT334
C     CORRECTION FACTOR (CF2) APPLIED TO THE DWF (QUANTITY AND QUALITY) FILT335
C     WHEN ADWF IS MEASURED (KASE=1)                                    FILT336
  431 DO 432 I=1,NE                                                     FILT337
      WDWF(I,1)=WDWF(I,1)*CF2                                           FILT338
      WDWF(I,2)=WDWF(I,2)*CF2                                           FILT339
      WDWF(I,3)=WDWF(I,3)*CF2                                           FILT340
  432 QDWF(I)=QDWF(I)*CF2                                               FILT341
C                                                                       FILT342
C**********                                                             FILT343
C                                                                       FILT344
C     DAILY AND HOURLY CORRECTION FACTORS APPLIED WITHIN TRANSPORT MODELFILT345
      WRITE(6,609)                                                      FILT346
  609 FORMAT('1',T40,'DAILY AND HOURLY CORRECTION FACTORS',/T51         FILT347
     1,'FOR SEWAGE DATA'//,T35,'DAY',T50,'DVDWF',T60,'DVBOD',           FILT348
     2T70,'DVSS',T80,'DVCOLI'/)                                         FILT349
      WRITE(6,610) (I,DVDWF(I),DVBOD(I),DVSS(I),I=1,7)                  FILT350
  610 FORMAT(' ',T30,I3,12X,3F10.3)                                     FILT351
      WRITE(6,611)                                                      FILT352
  611 FORMAT('0',T35,'HOUR'/)                                           FILT353
      WRITE(6,612) (I,HVDWF(I),HVBOD(I),HVSS(I),HVCOLI(I),I=1,24)       FILT354
  612 FORMAT(' ',T30,I3,12X,4F10.3)                                     FILT355
      RETURN                                                            FILT356
      END                                                               FILT357
