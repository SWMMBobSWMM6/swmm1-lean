      SUBROUTINE STRAGE                                                 STRA  1
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          STRA  2
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    STRA  3
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 STRA  4
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      STRA  5
     *  DUMSTR(11),DUMDEP(11),                                          STRA  6
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       STRA  7
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             STRA  8
     *  ISTMOD,ISTTYP,ISTOUT,                                           STRA  9
     *  QPUMP,DSTART,DSTOP,                                             STRA 10
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          STRA 11
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           STRA 12
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         STRA 13
      COMMON  /TBLK/DT,NDT,KDT                                          STRA 14
C                                                                       STRA 15
      DT=DT*60.0                                                        STRA 16
      IF (KDT .GT. 1)  GO TO 1300                                       STRA 17
C                                                                       STRA 18
      IF (ISPRIN .GT. 0)  GO TO 1100                                    STRA 19
      GO TO 1200                                                        STRA 20
C                                                                       STRA 21
 1100 WRITE(6,601)  NDT                                                 STRA 22
  601 FORMAT('1STORAGE SOLUTION FOR', I4, ' TIME-STEPS FOLLOWS',        STRA 23
     *       ', ON A STEP-BY-STEP BASIS', //)                           STRA 24
      WRITE(6,602)                                                      STRA 25
  602 FORMAT('0U STP TIME INFLOW OUTFLOW  STORAGE DEPTH', 2X, 'IN: BOD',STRA 26
     *       5X, 'SS STOR: BOD', 7X, 'SS', 4X, 'BOD', 5X, 'SS OUT: BOD',STRA 27
     *       5X, 'SS', 4X, 'BOD', 5X, 'SS', 2X, ' J   L', /,            STRA 28
     *       ' N NO (MIN)  (CFS)  (CFS)   (CU.FT) (FT.)', 5X,           STRA 29
     *       '(LB)   (LB)', 6X, '(LB)', 5X, '(LB) (MG/L) (MG/L)', 5X,   STRA 30
     *       '(LB)   (LB) (MG/L) (MG/L)', 2X, ' P   P', /)              STRA 31
C                                                                       STRA 32
 1200   STORMX = 0.0                                                    STRA 33
        LPREV  = 1                                                      STRA 34
        SBOD   = 0.0                                                    STRA 35
        SSS    = 0.0                                                    STRA 36
        SCOL   = 0.0                                                    STRA 37
        STOR   = STORO                                                  STRA 38
      DO 1230  I=1,11                                                   STRA 39
        DUMSTR(I) = BSTOR(I)                                            STRA 40
 1230   DUMDEP(I) = BDEPTH(I)                                           STRA 41
C                                                                       STRA 42
      CALL INTERP(DUMSTR,DUMDEP,11,STOR,DEPTH,KFLAG)                    STRA 43
C                                                                       STRA 44
      IF (KFLAG .EQ. -10)  GO TO 901                                    STRA 45
      IF (KFLAG .EQ.  10)  GO TO 902                                    STRA 46
C                                                                       STRA 47
        DEPTHL = DEPTH                                                  STRA 48
      IF (ISPRIN .LT. 1)  GO TO 1250                                    STRA 49
      WRITE(6,603)  QOUTO, STORO, DEPTH                                 STRA 50
  603 FORMAT('    0   0.0    0.0', F7.1, F10.0, F6.2)                   STRA 51
 1250 CONTINUE                                                          STRA 52
      WRITE(6,604)                                                      STRA 53
  604 FORMAT('   ')                                                     STRA 54
C------------                                                           STRA 55
 1300 DO 1350  I=1,11                                                   STRA 56
        DUMSTR(I) = BSTOR(I)                                            STRA 57
 1350   DUMDEP(I) = BDEPTH(I)                                           STRA 58
        RKTSTP = KDT                                                    STRA 59
        TIME2M = DT*RKTSTP/60.0                                         STRA 60
        BODOUT = 0.0                                                    STRA 61
        SUSOUT = 0.0                                                    STRA 62
        COLOUT = 0.0                                                    STRA 63
C                                                                       STRA 64
      IF (ISTOUT .EQ. 5 .OR. ISTOUT .EQ. 6)  GO TO 2000                 STRA 65
      GO TO 3000                                                        STRA 66
C------------                                                           STRA 67
 2000 IF (KDT .GT. 1)  GO TO 2100                                       STRA 68
        QINSTL = 0.0                                                    STRA 69
        QOUSTL = QOUTO                                                  STRA 70
        STORL  = STORO                                                  STRA 71
        CUMIN  = 0.0                                                    STRA 72
        CUMOUT = 0.0                                                    STRA 73
        STOR   = STORO                                                  STRA 74
        LP     = 0                                                      STRA 75
        JP     = 0                                                      STRA 76
        DTON   = 0.0                                                    STRA 77
C                                                                       STRA 78
 2100   VOLIN(KDT) = 0.5*DT*(QINSTL + QINST)                            STRA 79
        VOLOUZ = DT*QOUSTL                                              STRA 80
        STORZ  = STORL + VOLIN(KDT) - VOLOUZ                            STRA 81
C                                                                       STRA 82
      CALL INTERP(DUMSTR,DUMDEP,11,STORZ,DEPTHZ,KFLAG)                  STRA 83
C                                                                       STRA 84
      IF (KFLAG .EQ. -10)  GO TO 901                                    STRA 85
      IF (KFLAG .EQ.  10)  GO TO 902                                    STRA 86
C                                                                       STRA 87
C   ***             THE FOLLOWING STATEMENTS, ABOVE 2150, ARE TEMPORARY STRA 88
C                                                                       STRA 89
                                                                        STRA 90
                                                                        STRA 91
      IF (QINST .GT. QPUMP .AND. QOUSTL .EQ. 0.0)                       STRA 92
     *  GO TO 2120                                                      STRA 93
      GO TO 2150                                                        STRA 94
 2120   FON    = (QINST-QPUMP)/(QINST-QINSTL)                           STRA 95
        DSTART = DEPTHZ*(1.0-FON) + FON*DEPTHL                          STRA 96
        DTON   = DTON + FON                                             STRA 97
      WRITE(6,605)  DSTART                                              STRA 98
  605 FORMAT(' ', 60X, 'NEW DSTART =', F6.2, ' FT.')                    STRA 99
C                                                                       STRA100
 2150 IF (QOUSTL .EQ. 0.0 .AND. DEPTHZ .GT. DSTART)                     STRA101
     *  GO TO 2200                                                      STRA102
      IF (QOUSTL .GT. 0.0 .AND. DEPTHZ .LT. DSTOP )                     STRA103
     *  GO TO 2300                                                      STRA104
        QOUST  = QOUSTL                                                 STRA105
        VOLOUT(KDT) = VOLOUZ                                            STRA106
        STOR   = STORZ                                                  STRA107
        DEPTH  = DEPTHZ                                                 STRA108
      GO TO 2500                                                        STRA109
C                                                                       STRA110
 2200   FON    = (DEPTHZ - DSTART)/(DEPTHZ - DEPTHL)                    STRA111
        QOUST  = QPUMP                                                  STRA112
      GO TO 2400                                                        STRA113
C                                                                       STRA114
 2300   FON    = (DEPTHL - DSTOP)/(DEPTHL - DEPTHZ)                     STRA115
        QOUST  = 0.0                                                    STRA116
C                                                                       STRA117
 2400 IF (FON .LT. 0.0)  GO TO 8100                                     STRA118
        VOLOUT(KDT) = FON*DT*QPUMP                                      STRA119
        STOR   = STORL + VOLIN(KDT)-VOLOUT(KDT)                         STRA120
C                                                                       STRA121
      CALL INTERP(DUMSTR,DUMDEP,11,STOR,DEPTH,KFLAG)                    STRA122
C                                                                       STRA123
      IF (KFLAG .EQ. -10)  GO TO 901                                    STRA124
      IF (KFLAG .EQ.  10)  GO TO 902                                    STRA125
C                                                                       STRA126
 2500   CUMIN  = CUMIN + VOLIN(KDT)                                     STRA127
        CUMOUT = CUMOUT + VOLOUT(KDT)                                   STRA128
        QINSTL = QINST                                                  STRA129
        QOUSTL = QOUST                                                  STRA130
        DEPTHL = DEPTH                                                  STRA131
        STORL  = STOR                                                   STRA132
      IF (KDT .EQ. NDT)  STORF = STOR                                   STRA133
      IF (STOR .GT. STORMX)  STORMX = STOR                              STRA134
      IF (QOUST .GT. 0.0)  DTON = DTON + 1.0                            STRA135
      GO TO 4000                                                        STRA136
C------------                                                           STRA137
C                                                                       STRA138
 3000 CALL SROUTE                                                       STRA139
C                                                                       STRA140
      CALL INTERP(DUMSTR,DUMDEP,11,STOR,DEPTH,KFLAG)                    STRA141
C                                                                       STRA142
      IF (KFLAG .EQ. -10)  GO TO 901                                    STRA143
      IF (KFLAG .EQ.  10)  GO TO 902                                    STRA144
C                                                                       STRA145
C                   COMPUTE SEDIMENT AND BOD OUTFLOW                    STRA146
C                                                                       STRA147
C                                                                       STRA148
C                   DETERMINE PLUG FRACTIONS AND DETENTION TIMES        STRA149
C                                                                       STRA150
C                   CUMIN  = CUMULATIVE INFLOW (CU.FT.) SINCE T = 0     STRA151
C                   CUMOUT = CUMULATIVE OUTFLOW (CU.FT.) SINCE T = 0    STRA152
C                   SSIN   = SS INFLOW (LB) IN THIS TIME-STEP           STRA153
C                   BODIN  = BOD INFLOW (LB) IN THIS TIME-STEP          STRA154
C                   SBOD   = BOD (LB) IN RESERVOIR                      STRA155
C                   SSS    = SS  (LB) IN RESERVOIR                      STRA156
C                   BODOUT = BOD OUTFLOW (LB)                           STRA157
C                   SUSOUT = SS  OUTFLOW (LB)                           STRA158
C                   BODCOT = BOD OUTFLOW CONC. (MG/L)                   STRA159
C                   SSCOUT = SS  OUTFLOW CONC. (MG/L)                   STRA160
C                   SBODC  = BOD CONC. (MG/L) AVG. IN RESERVOIR         STRA161
C                   SSSC   = SS  CONC. (MG/L) AVG. IN RESERVOIR         STRA162
C                   MG/L   = 16050*(LB/CU.FT.)                          STRA163
C                                                                       STRA164
 3100 IF(KDT .GT. 1)  GO TO 3200                                        STRA165
        VOLIN(1)  = 0.5*QINST*DT                                        STRA166
        VOLOUT(1) = 0.5*(QOUST+QOUTO)*DT                                STRA167
        CUMIN  = VOLIN(1)                                               STRA168
        CUMOUT = VOLOUT(1)                                              STRA169
        SBOD   = 0.0                                                    STRA170
        SSS    = 0.0                                                    STRA171
        SCOL   = 0.0                                                    STRA172
        LPREV  = 1                                                      STRA173
        JP            = 0                                               STRA174
        LP            = 0                                               STRA175
      GO TO 4000                                                        STRA176
 3200   VOLIN(KDT)  = 0.5*(QINST+QINSTL)*DT                             STRA177
        VOLOUT(KDT) = 0.5*(QOUST+QOUSTL)*DT                             STRA178
        CUMIN  = CUMIN  + VOLIN(KDT)                                    STRA179
        CUMOUT = CUMOUT + VOLOUT(KDT)                                   STRA180
C------------                                                           STRA181
 4000 IF(VOLOUT(KDT) .LE. 0.0)  GO TO 4200                              STRA182
C                                                                       STRA183
      CALL PLUGS                                                        STRA184
C                                                                       STRA185
      IF (LABEL .EQ. 5000)  GO TO 4200                                  STRA186
C                                                                       STRA187
C                   NOW HAVE, FOR EACH PLUG (FOR KP=JP,LP), ..          STRA188
C                        FRAC(KP),DETENT(KP)                            STRA189
C                                                                       STRA190
C                   MODEL ASSUMES..                                     STRA191
C                        NO SCOUR WITHIN BASIN                          STRA192
C                                                                       STRA193
C                   BRANCH FOR TYPE OF BASIN FLOW (IPOL)                STRA194
C                                                                       STRA195
        K = IPOL                                                        STRA196
      GO TO (4100,4180), K                                              STRA197
C                                                                       STRA198
C                   IPOL=1 ASSUMES 100% EFFICIENT PLUG FLOW             STRA199
C                                                                       STRA200
 4100 DO 4150  KP=JP,LP                                                 STRA201
        BODOUT = BODOUT + BODIN(KP)*FRAC(KP)                            STRA202
        COLOUT = COLOUT + COLIN(KP)*FRAC(KP)                            STRA203
 4150   SUSOUT = SUSOUT  +  SUSIN(KP)*FRAC(KP)                          STRA204
C                                                                       STRA205
        BODCOT = BODOUT*16050.0/VOLOUT(KDT)                             STRA206
        SSCOUT = SUSOUT *16050.0/VOLOUT(KDT)                            STRA207
        COLCOT = COLOUT/(VOLOUT(KDT)*283.2)                             STRA208
      GO TO 4300                                                        STRA209
C                                                                       STRA210
C                   IPOL=2 ASSUMES 100% MIXING                          STRA211
C                                                                       STRA212
C                                                                       STRA213
C                   FOR THIS CASE, DON'T REALLY NEED SUBROUTINE PLUGS,  STRA214
C                   OR (KDT) ON VOLIN, VOLOUT, SSIN, BODIN.             STRA215
C                                                                       STRA216
 4180   BODCOT = SBODC                                                  STRA217
        SSCOUT = SSSC                                                   STRA218
        COLCOT = SCOLC                                                  STRA219
        BODOUT = BODCOT*VOLOUT(KDT)/16050.0                             STRA220
        SUSOUT = SSCOUT*VOLOUT(KDT)/16050.0                             STRA221
        COLOUT = COLCOT*VOLOUT(KDT)*283.2                               STRA222
      GO TO 4300                                                        STRA223
C                                                                       STRA224
 4200   BODCOT = 0.0                                                    STRA225
        SSCOUT = 0.0                                                    STRA226
        COLCOT = 0.0                                                    STRA227
      IF (LPREV .GT. 1)  GO TO 4300                                     STRA228
        LP = 0                                                          STRA229
        JP = 0                                                          STRA230
C                                                                       STRA231
 4300   SBOD   = SBOD - BODOUT + BODIN(KDT)                             STRA232
        SSS    = SSS  - SUSOUT  +  SUSIN(KDT)                           STRA233
        SCOL   = SCOL - COLOUT + COLIN(KDT)                             STRA234
      IF (STOR .EQ. 0.0)  GO TO 4350                                    STRA235
        SBODC  = SBOD*16050.0/STOR                                      STRA236
        SSSC   = SSS *16050.0/STOR                                      STRA237
        SCOLC  = SCOL/(STOR*283.2)                                      STRA238
      GO TO 4400                                                        STRA239
 4350   SBODC  = 0.0                                                    STRA240
        SSSC   = 0.0                                                    STRA241
        SCOLC  = 0.0                                                    STRA242
C                                                                       STRA243
 4400 IF (ISPRIN .LT. 1)  GO TO 5300                                    STRA244
C                                                                       STRA245
C                   PRINT SOLUTION FOR THIS TIME-STEP                   STRA246
C                                                                       STRA247
 5000 WRITE(6,606)  KDT,TIME2M,QINST,QOUST,                             STRA248
     *              STOR,DEPTH,BODIN(KDT),SUSIN(KDT),                   STRA249
     *              SBOD,SSS,SBODC,SSSC,BODOUT,SUSOUT,                  STRA250
     *              BODCOT,SSCOUT,JP,LP                                 STRA251
  606 FORMAT(' ', I4, F6.1, 2F7.1, F10.0, F6.2, 2X, 2F7.1, F10.1,       STRA252
     *       F9.1, 2F7.1, F9.1, 3F7.1, 2I4)                             STRA253
      WRITE(6,666)  COLIN(KDT),SCOL,SCOLC,COLOUT,COLCOT                 STRA254
  666 FORMAT(' ', 40X, 'COLIN= ', 1PE9.2, 'SCOL(MPN)=', E9.2,           STRA255
     *       'CONC=', E9.2, 'COLOUT=', E9.2, 'CONC=', E9.2)             STRA256
      GO TO 5200                                                        STRA257
 5100 WRITE(6,606)  KDT,TIME2M,QINST,QOUST,                             STRA258
     *              STOR,DEPTH                                          STRA259
 5200 WRITE(6,604)                                                      STRA260
 5300 IF (KDT .LT. NDT)  GO TO 5400                                     STRA261
      IF (ISPRIN .LT. 1)  GO TO 5400                                    STRA262
      WRITE(6,607)  NDT, CUMIN, CUMOUT                                  STRA263
  607 FORMAT('0',  /, ' ', 26X, 'FOR THESE', I4, ' TIME STEPS ', /,     STRA264
     *       ' ', 36X, 'CUMULATIVE INFLOW  =', F12.0, ' CU.FT.', /,     STRA265
     *       ' ', 36X, 'CUMULATIVE OUTFLOW =', F12.0, ' CU.FT.')        STRA266
 5400 GO TO 9999                                                        STRA267
C                                                                       STRA268
C-----------------  ERROR MESSAGES -------------------------------------STRA269
C                                                                       STRA270
 8100 WRITE(6,692)                                                      STRA271
  692 FORMAT(' ', 14X, 'BUFFER VOLUME BETWEEN LEVELS DSTART AND DSTOP ',STRA272
     *       'IS TOO SMALL,', /,                                        STRA273
     *       ' ', 14X, 'RESULTING IN NEGATIVE VOLOUT (AND FON).')       STRA274
      GO TO 9999                                                        STRA275
C                                                                       STRA276
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     STRA277
      WRITE(6,693)                                                      STRA278
  693 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS LESS THAN LSTRA279
     *OWEST VALUE ON CURVE (IN SUBRT. STORAG)')                         STRA280
      STOP 901                                                          STRA281
C                                                                       STRA282
  902 WRITE(6,694)                                                      STRA283
  694 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS GREATER THASTRA284
     *N LARGEST VALUE ON CURVE (IN SUBRT. STORAG)')                     STRA285
      STOP 902                                                          STRA286
C                                                                       STRA287
 9999 DT=DT/60.0                                                        STRA288
      RETURN                                                            STRA289
      END                                                               STRA290
C=======================================================================STRA291
