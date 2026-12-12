      SUBROUTINE TSTORG                                                 TSTO  1
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         TSTO  2
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            TSTO  3
     2              DNORM(15,51),AFACT(15),RFACT(15)                    TSTO  4
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      TSTO  5X
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     TSTO  6
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   TSTO  7
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  TSTO  8
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           TSTO  9
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    TSTO 10
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    TSTO 11X
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              TSTO 12
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       TSTO 13X
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               TSTO 14
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     TSTO 15X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),TSTO 16
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),TSTO 17
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   TSTO 18X
     *  DUMSTR(11),DUMDEP(11),                                          TSTO 19
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  TSTO 20
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      TSTO 21X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               TSTO 22
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 TSTO 23
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  TSTO 24
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   TSTO 25
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        TSTO 26X
C                                                                       TSTO 27X
      DIMENSION  DEPTHL( 2)                                             TSTO 28
      DIMENSION QO1(150),QO2(150)                                       TSTO 29
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    TSTO 30
C                                                                       TSTO 31
      IF (KTSTEP .GT. 1 .OR. KSTOR .GT. 1)  GO TO 1300                  TSTO 32
C                                                                       TSTO 33
      DO 1050  KSTDUM=1,NSTOR                                           TSTO 34
      IF (IPRINT(KSTDUM) .GT. 0)  GO TO 1100                            TSTO 35
 1050 CONTINUE                                                          TSTO 36
      GO TO 1200                                                        TSTO 37
C                                                                       TSTO 38
 1100 WRITE(6,601)  NDT                                                 TSTO 39
  601 FORMAT('1STORAGE SOLUTION FOR', I4, ' TIME-STEPS FOLLOWS',        TSTO 40
     *       ', ON A STEP-BY-STEP BASIS', //)                           TSTO 41
      WRITE(6,602)                                                      TSTO 42
  602 FORMAT('0U STP TIME INFLOW OUTFLOW  STORAGE DEPTH', 2X, 'IN: BOD',TSTO 43
     *       5X, 'SS STOR: BOD', 7X, 'SS', 4X, 'BOD', 5X, 'SS OUT: BOD',TSTO 44
     *       5X, 'SS', 4X, 'BOD', 5X, 'SS', 2X, ' J   L', /,            TSTO 45
     *       ' N NO (MIN)  (CFS)  (CFS)   (CU.FT) (FT.)', 5X,           TSTO 46
     *       '(LB)   (LB)', 6X, '(LB)', 5X, '(LB) (MG/L) (MG/L)', 5X,   TSTO 47
     *       '(LB)   (LB) (MG/L) (MG/L)', 2X, ' P   P', /)              TSTO 48
C                                                                       TSTO 49
 1200 DO 1250  KSTDUM=1,NSTOR                                           TSTO 50
        STORMX(KSTDUM) = 0.0                                            TSTO 51
        LPREV(KSTDUM)  = 1                                              TSTO 52
        SBOD(KSTDUM)   = 0.0                                            TSTO 53
        SSS(KSTDUM)    = 0.0                                            TSTO 54
        SCOL(KSTDUM)   = 0.0                                            TSTO 54A
        STOR = STORO(KSTDUM)                                            TSTO 55
      DO 1230  I=1,11                                                   TSTO 56
        DUMSTR(I) = BSTOR(KSTDUM,I)                                     TSTO 57
 1230   DUMDEP(I) = BDEPTH(KSTDUM,I)                                    TSTO 58
C                                                                       TSTO 59
      CALL TINTRP(DUMSTR,DUMDEP,11,STOR,DEPTH,KFLAG)                    TSTO 60
C                                                                       TSTO 61
      IF (KFLAG .EQ. -10)  GO TO 901                                    TSTO 62
      IF (KFLAG .EQ.  10)  GO TO 8000                                   TSTO 63
C                                                                       TSTO 64
        DEPTHL(KSTDUM) = DEPTH                                          TSTO 65
      IF (DEPTH .GT. DEPMAX(KSTDUM))  GO TO 8000                        TSTO 66
      IF (IPRINT(KSTDUM) .LT. 1)  GO TO 1250                            TSTO 67
      WRITE(6,603)  KSTDUM, QOUTO(KSTDUM), STORO(KSTDUM), DEPTH         TSTO 68
  603 FORMAT(' ', I1, '  0   0.0    0.0', F7.1, F10.0, F6.2)            TSTO 69
 1250 CONTINUE                                                          TSTO 70
      WRITE(6,604)                                                      TSTO 71
  604 FORMAT('   ')                                                     TSTO 72
C-----------                                                            TSTO 73
 1300 DO 1350  II=1,11                                                  TSTO 74
        DUMSTR(II) = BSTOR(KSTOR,II)                                    TSTO 75
 1350   DUMDEP(II) = BDEPTH(KSTOR,II)                                   TSTO 76
        RKTSTP = KTSTEP                                                 TSTO 77
        TIME2M = DT*RKTSTP/60.0                                         TSTO 78
        BODOUT = 0.0                                                    TSTO 79
        SSOUT  = 0.0                                                    TSTO 80
        COLOUT = 0.0                                                    TSTO 80A
C                                                                       TSTO 81
      IF (ISTOUT(KSTOR) .EQ. 5 .OR. ISTOUT(KSTOR) .EQ. 6)  GO TO 2000   TSTO 82
      GO TO 3000                                                        TSTO 83
C------------                                                           TSTO 84
 2000 IF (KTSTEP .GT. 1)  GO TO 2100                                    TSTO 85
        QINSTL(KSTOR) = 0.0                                             TSTO 86
        QOUSTL(KSTOR) = QOUTO(KSTOR)                                    TSTO 87
        STORL(KSTOR)  = STORO(KSTOR)                                    TSTO 88
        CUMIN(KSTOR)  = 0.0                                             TSTO 89
        CUMOUT(KSTOR) = 0.0                                             TSTO 90
        STOR   = STORO(KSTOR)                                           TSTO 91
        LP     = 0                                                      TSTO 92
        JP     = 0                                                      TSTO 93
        DTON(KSTOR)   = 0.0                                             TSTO 94
C                                                                       TSTO 95
 2100   VOLIN(KSTOR,KTSTEP) = 0.5*DT*(QINSTL(KSTOR) + QINST)            TSTO 96
        VOLOUZ = DT*QOUSTL(KSTOR)                                       TSTO 97
        STORZ  = STORL(KSTOR) + VOLIN(KSTOR,KTSTEP) - VOLOUZ            TSTO 98
C                                                                       TSTO 99
      CALL TINTRP(DUMSTR,DUMDEP,11,STORZ,DEPTHZ,KFLAG)                  TSTO100
C                                                                       TSTO101
      IF (KFLAG .EQ. -10)  GO TO 901                                    TSTO102
      IF (KFLAG .EQ.  10)  GO TO 8000                                   TSTO103
C                                                                       TSTO104
C   ***             THE FOLLOWING STATEMENTS, ABOVE 2150, ARE TEMPORARY TSTO105
C                                                                       TSTO106
                                                                        TSTO107
                                                                        TSTO108
      IF (QINST .GT. QPUMP(KSTOR) .AND. QOUSTL(KSTOR) .EQ. 0.0)         TSTO109
     *  GO TO 2120                                                      TSTO110
      GO TO 2150                                                        TSTO111
 2120   FON    = (QINST-QPUMP(KSTOR))/(QINST-QINSTL(KSTOR))             TSTO112
        DSTART(KSTOR) = DEPTHZ*(1.0-FON) + FON*DEPTHL(KSTOR)            TSTO113
        DTON(KSTOR)   = DTON(KSTOR) + FON                               TSTO114
      WRITE(6,605)  DSTART(KSTOR), KSTOR                                TSTO115
  605 FORMAT(' ', 60X, 'NEW DSTART =', F6.2, ' FT.',                    TSTO116
     *       ', IN UNIT NO.', I3)                                       TSTO117
C                                                                       TSTO118
 2150 IF (QOUSTL(KSTOR) .EQ. 0.0 .AND. DEPTHZ .GT. DSTART(KSTOR))       TSTO119
     *  GO TO 2200                                                      TSTO120
      IF (QOUSTL(KSTOR) .GT. 0.0 .AND. DEPTHZ .LT. DSTOP(KSTOR) )       TSTO121
     *  GO TO 2300                                                      TSTO122
        QOUST  = QOUSTL(KSTOR)                                          TSTO123
        VOLOUT(KSTOR,KTSTEP) = VOLOUZ                                   TSTO124
        STOR   = STORZ                                                  TSTO125
        DEPTH  = DEPTHZ                                                 TSTO126
      GO TO 2500                                                        TSTO127
C                                                                       TSTO128
 2200   FON    = (DEPTHZ - DSTART(KSTOR))/(DEPTHZ - DEPTHL(KSTOR))      TSTO129
        QOUST  = QPUMP(KSTOR)                                           TSTO130
      GO TO 2400                                                        TSTO131
C                                                                       TSTO132
 2300   FON    = (DEPTHL(KSTOR) - DSTOP(KSTOR))/(DEPTHL(KSTOR) - DEPTHZ)TSTO133
        QOUST  = 0.0                                                    TSTO134
C                                                                       TSTO135
 2400 IF (FON .LT. 0.0)  GO TO 8100                                     TSTO136
        VOLOUT(KSTOR,KTSTEP) = FON*DT*QPUMP(KSTOR)                      TSTO137
        STOR   = STORL(KSTOR) + VOLIN(KSTOR,KTSTEP)-VOLOUT(KSTOR,KTSTEP)TSTO138
C                                                                       TSTO139
      CALL TINTRP(DUMSTR,DUMDEP,11,STOR,DEPTH,KFLAG)                    TSTO140
C                                                                       TSTO141
      IF (KFLAG .EQ. -10)  GO TO 901                                    TSTO142
      IF (KFLAG .EQ.  10)  GO TO 8000                                   TSTO143
C                                                                       TSTO144
 2500 IF (DEPTH .GT. DEPMAX(KSTOR))  GO TO 8000                         TSTO145
        CUMIN(KSTOR)  = CUMIN(KSTOR) + VOLIN(KSTOR,KTSTEP)              TSTO146
        CUMOUT(KSTOR) = CUMOUT(KSTOR) + VOLOUT(KSTOR,KTSTEP)            TSTO147
        QINSTL(KSTOR) = QINST                                           TSTO148
        QOUSTL(KSTOR) = QOUST                                           TSTO149
        DEPTHL(KSTOR) = DEPTH                                           TSTO150
        STORL(KSTOR)  = STOR                                            TSTO151
      IF (KTSTEP .EQ. NDT)  STORF(KSTOR) = STOR                         TSTO152
      IF (STOR .GT. STORMX(KSTOR))  STORMX(KSTOR) = STOR                TSTO153
      IF (QOUST .GT. 0.0)  DTON(KSTOR) = DTON(KSTOR) + 1.0              TSTO154
      GO TO 4000                                                        TSTO155
C------------                                                           TSTO156
C                                                                       TSTO157
 3000 CALL TSROUT                                                       TSTO158
C                                                                       TSTO159
      IF (STOR .GT. STORMX(KSTOR))  STORMX(KSTOR) = STOR                TSTO160
C                                                                       TSTO161
      CALL TINTRP(DUMSTR,DUMDEP,11,STOR,DEPTH,KFLAG)                    TSTO162
C                                                                       TSTO163
      IF (KFLAG .EQ. -10)  GO TO 901                                    TSTO164
      IF (KFLAG .EQ.  10)  GO TO 8000                                   TSTO165
      IF (DEPTH .GT. DEPMAX(KSTOR))  GO TO 8000                         TSTO166
C                                                                       TSTO167
C                   COMPUTE SEDIMENT AND BOD OUTFLOW                    TSTO168
C                                                                       TSTO169
C                                                                       TSTO170
C                   DETERMINE PLUG FRACTIONS AND DETENTION TIMES        TSTO171
C                                                                       TSTO172
C                   CUMIN  = CUMULATIVE INFLOW (CU.FT.) SINCE T = 0     TSTO173
C                   CUMOUT = CUMULATIVE OUTFLOW (CU.FT.) SINCE T = 0    TSTO174
C                   SSIN   = SS INFLOW (LB) IN THIS TIME-STEP           TSTO175
C                   BODIN  = BOD INFLOW (LB) IN THIS TIME-STEP          TSTO176
C                   SBOD   = BOD (LB) IN RESERVOIR                      TSTO177
C                   SSS    = SS  (LB) IN RESERVOIR                      TSTO178
C                   BODOUT = BOD OUTFLOW (LB)                           TSTO179
C                   SSOUT  = SS  OUTFLOW (LB)                           TSTO180
C                   BODCOT = BOD OUTFLOW CONC. (MG/L)                   TSTO181
C                   SSCOUT = SS  OUTFLOW CONC. (MG/L)                   TSTO182
C                   SBODC  = BOD CONC. (MG/L) AVG. IN RESERVOIR         TSTO183
C                   SSSC   = SS  CONC. (MG/L) AVG. IN RESERVOIR         TSTO184
C                   MG/L   = 16050*(LB/CU.FT.)                          TSTO185
C                                                                       TSTO186
 3100 IF (KTSTEP .GT. 1)  GO TO 3200                                    TSTO187
        VOLIN(KSTOR,1)  = 0.5*QINST*DT                                  TSTO188
        VOLOUT(KSTOR,1) = 0.5*(QOUST+QOUTO(KSTOR))*DT                   TSTO189
        CUMIN(KSTOR)  = VOLIN(KSTOR,1)                                  TSTO190
        CUMOUT(KSTOR) = VOLOUT(KSTOR,1)                                 TSTO191
        SBOD(KSTOR)   = 0.0                                             TSTO192
        SSS(KSTOR)    = 0.0                                             TSTO193
        SCOL(KSTOR)   = 0.0                                             TSTO193A
        LPREV(KSTOR)  = 1                                               TSTO194
        JP            = 0                                               TSTO195
        LP            = 0                                               TSTO196
      GO TO 4000                                                        TSTO197
 3200   VOLIN(KSTOR,KTSTEP)  = 0.5*(QINST+QINSTL(KSTOR))*DT             TSTO198
        VOLOUT(KSTOR,KTSTEP) = 0.5*(QOUST+QOUSTL(KSTOR))*DT             TSTO199
        CUMIN(KSTOR)  = CUMIN(KSTOR)  + VOLIN(KSTOR,KTSTEP)             TSTO200
        CUMOUT(KSTOR) = CUMOUT(KSTOR) + VOLOUT(KSTOR,KTSTEP)            TSTO201
C------------                                                           TSTO202
 4000 IF (IPOL(KSTOR) .EQ. 0)  GO TO 4400                               TSTO203
      IF (VOLOUT(KSTOR,KTSTEP) .LE. 0.0)  GO TO 4200                    TSTO204
C                                                                       TSTO205
      CALL TPLUGS                                                       TSTO206
C                                                                       TSTO207
      IF (LABEL .EQ. 5000)  GO TO 4200                                  TSTO208
C                                                                       TSTO209
C                   NOW HAVE, FOR EACH PLUG (FOR KP=JP,LP), ..          TSTO210
C                        FRAC(KP),DETENT(KP)                            TSTO211
C                                                                       TSTO212
C                   MODEL ASSUMES..                                     TSTO213
C                        NO SCOUR WITHIN BASIN                          TSTO214
C                                                                       TSTO215
C                   BRANCH FOR TYPE OF BASIN FLOW (IPOL)                TSTO216
C                                                                       TSTO217
        K = IPOL(KSTOR)                                                 TSTO218
      GO TO (4100,4180), K                                              TSTO219
C                                                                       TSTO220
C                   IPOL=1 ASSUMES 100% EFFICIENT PLUG FLOW             TSTO221
C                                                                       TSTO222
 4100 DO 4150  KP=JP,LP                                                 TSTO223
        BODOUT = BODOUT + BODIN(KSTOR,KP)*FRAC(KP)                      TSTO224
        COLOUT = COLOUT + COLIN(KSTOR,KP)*FRAC(KP)                      TSTO224A
 4150   SSOUT  = SSOUT  +  SSIN(KSTOR,KP)*FRAC(KP)                      TSTO225
C                                                                       TSTO226
        BODCOT = BODOUT*16050.0/VOLOUT(KSTOR,KTSTEP)                    TSTO227
        SSCOUT = SSOUT *16050.0/VOLOUT(KSTOR,KTSTEP)                    TSTO228
        COLCOT = COLOUT/(VOLOUT(KSTOR,KTSTEP)*283.2)                    TSTO228A
      GO TO 4300                                                        TSTO229
C                                                                       TSTO230
C                   IPOL=2 ASSUMES 100% MIXING                          TSTO231
C                                                                       TSTO232
C                   FOR THIS CASE, DON'T REALLY NEED SUBROUTINE TPLUGS, TSTO233
C                   OR (KTSTEP) ON VOLIN, VOLOUT, SSIN, BODIN           TSTO234
C                                                                       TSTO235
 4180   BODCOT = SBODC                                                  TSTO236
        SSCOUT = SSSC                                                   TSTO237
        COLCOT = SCOLC                                                  TSTO237A
        BODOUT = BODCOT*VOLOUT(KSTOR,KTSTEP)/16050.0                    TSTO238
        SSOUT  = SSCOUT*VOLOUT(KSTOR,KTSTEP)/16050.0                    TSTO239
        COLOUT = COLCOT*VOLOUT(KSTOR,KTSTEP)*283.2                      TSTO239A
      GO TO 4300                                                        TSTO240
C                                                                       TSTO241
 4200   BODCOT = 0.0                                                    TSTO242
        SSCOUT = 0.0                                                    TSTO243
        COLCOT = 0.0                                                    TSTO243A
      IF (LPREV(KSTOR) .GT. 1)  GO TO 4300                              TSTO244
        LP = 0                                                          TSTO245
        JP = 0                                                          TSTO246
C                                                                       TSTO247
 4300   SBOD(KSTOR)   = SBOD(KSTOR) - BODOUT + BODIN(KSTOR,KTSTEP)      TSTO248
        SSS(KSTOR)    = SSS(KSTOR)  - SSOUT  +  SSIN(KSTOR,KTSTEP)      TSTO249
        SCOL(KSTOR)   = SCOL(KSTOR) - COLOUT +  COLIN(KSTOR,KTSTEP)     TSTO249A
      IF (STOR .EQ. 0.0)  GO TO 4350                                    TSTO250
        SBODC  = SBOD(KSTOR)*16050.0/STOR                               TSTO251
        SSSC   = SSS(KSTOR) *16050.0/STOR                               TSTO252
        SCOLC  = SCOL(KSTOR)/(STOR*283.2)                               TSTO252A
      GO TO 4400                                                        TSTO253
 4350   SBODC  = 0.0                                                    TSTO254
        SSSC   = 0.0                                                    TSTO255
        SCOLC  = 0.0                                                    TSTO255A
C                                                                       TSTO256
 4400 IF (IPRINT(KSTOR) .LT. 1)  GO TO 5300                             TSTO257
      IF (IPOL(KSTOR) .EQ. 0)  GO TO 5100                               TSTO258
C                                                                       TSTO259
C                   PRINT SOLUTION FOR THIS TIME-STEP                   TSTO260
C                                                                       TSTO261
 5000 WRITE(6,606)  KSTOR,KTSTEP,TIME2M,QINST,QOUST,                    TSTO262
     *              STOR,DEPTH,BODIN(KSTOR,KTSTEP),SSIN(KSTOR,KTSTEP),  TSTO263
     *              SBOD(KSTOR),SSS(KSTOR),SBODC,SSSC,BODOUT,SSOUT,     TSTO264
     *              BODCOT,SSCOUT,JP,LP                                 TSTO265
  606 FORMAT(' ', I1, I3, F6.1, 2F7.1, F10.0, F6.2, 2X, 2F7.1, F10.1,   TSTO266
     *       F9.1, 2F7.1, F9.1, 3F7.1, 2I4)                             TSTO267
      WRITE(6,666) COLIN(KSTOR,KTSTEP),SCOL(KSTOR),SCOLC,COLOUT,COLCOT  TSTO267A
  666 FORMAT(' ', 40X, 'COLIN= ', 1PE9.2, 'SCOL(MPN)=', E9.2,           TSTO267B
     *       'CONC=', E9.2, 'COLOUT=', E9.2, 'CONC=', E9.2)             TSTO267C
      GO TO 5200                                                        TSTO268
 5100 WRITE(6,606)  KSTOR,KTSTEP,TIME2M,QINST,QOUST,                    TSTO269
     *              STOR,DEPTH                                          TSTO270
 5200 IF (KSTOR .EQ. NSTOR)  WRITE(6,604)                               TSTO271
 5300 IF (KSTOR .LT. NSTOR)  GO TO 5400                                 TSTO272
      IF (KTSTEP .LT. NDT)  GO TO 5400                                  TSTO273
      DO 5350  KSTDUM=1,NSTOR                                           TSTO274
      IF (IFLOOD(KSTDUM) .EQ. 1)  GO TO 5350                            TSTO275
      IF (IPRINT(KSTDUM) .LT. 1)  GO TO 5350                            TSTO276
      WRITE(6,607)  NDT, KSTDUM, CUMIN(KSTDUM), CUMOUT(KSTDUM)          TSTO277
  607 FORMAT('0',  /, ' ', 26X, 'FOR THESE', I4, ' TIME STEPS ',        TSTO278
     *       'IN STORAGE UNIT NO.', I3, /,                              TSTO279
     *       ' ', 36X, 'CUMULATIVE INFLOW  =', F12.0, ' CU.FT.', /,     TSTO280
     *       ' ', 36X, 'CUMULATIVE OUTFLOW =', F12.0, ' CU.FT.')        TSTO281
 5350 CONTINUE                                                          TSTO282
 5400 GO TO 9999                                                        TSTO283
C                                                                       TSTO284
C------------------ ERROR MESSAGES -------------------------------------TSTO285
 8000 WRITE(6,691)                                                      TSTO286
  691 FORMAT(' ', 14X, 'UNIT HAS FLOODED - HYDROGRAPH TERMINATED')      TSTO287
        IFLOOD(KSTOR) = 1                                               TSTO288
      GO TO 9999                                                        TSTO289
C                                                                       TSTO290
 8100 WRITE(6,692)                                                      TSTO291
  692 FORMAT(' ', 14X, 'BUFFER VOLUME BETWEEN LEVELS DSTART AND DSTOP ',TSTO292
     *       'IS TOO SMALL,', /,                                        TSTO293
     *       ' ', 14X, 'RESULTING IN NEGATIVE VOLOUT (AND FON).')       TSTO294
        IFLOOD(KSTOR) = 1                                               TSTO295
      GO TO 9999                                                        TSTO296
C                                                                       TSTO297
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     TSTO298
      WRITE(6,693)                                                      TSTO299
  693 FORMAT('0 *** TERMINATE - INPUT TO TINTRP PROCEDURE IS LESS THAN LTSTO300
     *OWEST VALUE ON CURVE (IN SUBRT. STORAG)')                         TSTO301
      STOP 901                                                          TSTO302
C                                                                       TSTO303
  902 WRITE(6,694)                                                      TSTO304
  694 FORMAT('0 *** TERMINATE - INPUT TO TINTRP PROCEDURE IS GREATER THATSTO305
     *N LARGEST VALUE ON CURVE (IN SUBRT. STORAG)')                     TSTO306
      STOP 902                                                          TSTO307
C                                                                       TSTO308
 9999 RETURN                                                            TSTO309
      END                                                               TSTO310
C=======================================================================TSTO311
