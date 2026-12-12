      SUBROUTINE RHYDRO(INLET)                                          RHYD  1
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            RHYD  2
      COMMON NW,NG,NIN,HISTOG,TRAIN,DELT,DELT2,NOW,NOG,NSTEP,TAREA,     RHYD  3
     1 TIME,TIME2,RI,RLOSS,SUMR,SUMI,SUMOFF,SUMST,TZERO,NING            RHYD  4
      COMMON WFLOW(160),WWIDTH(160),WAREA(160),WSLOPE(160),WN(160),     RHYD  5
     1 WSTORE(160,3),WLMAX (160),WLMIN(160),DECAY(160),WDEPTH(160,3),   RHYD  6
     2 WCON(160,3),NAMEW(160),PCIMP(160)                                RHYD  7
      COMMON GFLOW(160),GWIDTH(160),GLEN(160),GSLOPE(160),GS1(160),     RHYD  8
     1 GS2(160),GN(160),GDEPTH(160),GCON(160),NPG(160),DFULL(160),      RHYD  9
     2 NGUT(160),SUMQW(160),PCTZER                                      RHYD 10
      COMMON NWTOG(160,10),NGTOG(160,10),NWTOI(10),NGTOI(160)           RHYD 11
      COMMON RAIN(160,10),NHYET(160),NRAIN,NRGAG,NHISTO,THISTO          RHYD 12
      COMMON QSUR(160),DELD(160),QIN(160)                               RHYD 13
      COMMON IPRNT(160),ISAVE(160),NPRNT,NSAVE,OUTFLW(160),INTERV,      RHYD 14
     1 INTCNT                                                           RHYD 15
     2,TITLE(40)                                                        RHYD 16
C                                                                       RHYD 17
C**** GENERAL INFORMATION                                               RHYD 18
C                                                                       RHYD 19
      READ(5,1005) TITLE                                                RHYD 20
 1005 FORMAT(20A4)                                                      RHYD 21
      READ(5,1000) INLET,NSTEP, NHR,NMN,DELT,NRGAG                      RHYD 22
     1,PCTZER                                                           RHYD 23
 1000 FORMAT(2I5,I3,I2,F5.1,I5,F5.0)                                    RHYD 24
      IF(PCTZER.EQ.0.)  PCTZER=25.                                      RHYD 25
      TZERO=3600.*FLOAT(NHR)+60.*FLOAT(NMN)                             RHYD 26
      WRITE(6,1010) TITLE,INLET,NSTEP                                   RHYD 27
 1010 FORMAT(1H ,20A4/,1H ,20A4//                                       RHYD 28
     1, '0INLET NUMBER',I5/'0NUMBER OF  TIME  STEPS',I5)                RHYD 29
      WRITE(6,1041) DELT                                                RHYD 30
      WRITE(6,1043) PCTZER                                              RHYD 31
 1043 FORMAT(1H0,F4.1,' PERCENT OF IMPERVIOUS AREA HAS ZERO DETENTION DERHYD 32
     1PTH')                                                             RHYD 33
C                                                                       RHYD 34
C**** RAINFALL INTENSITY HISTOGRAM                                      RHYD 35
C                                                                       RHYD 36
      READ(5,1020) NHISTO,THISTO                                        RHYD 37
 1020 FORMAT(I5,F5.0)                                                   RHYD 38
      WRITE(6,1040) NHISTO,THISTO                                       RHYD 39
 1040 FORMAT( '0FOR',I6,' RAINFALL STEPS, THE TIME INTERVAL IS'         RHYD 40
     1,F7.2,' MINUTES')                                                 RHYD 41
      TRAIN=FLOAT(NHISTO)*THISTO+TZERO/60.                              RHYD 42
      DO 230 N=1,NRGAG                                                  RHYD 43
      READ(5,1030) (RAIN(I,N),I=1,NHISTO)                               RHYD 44
 1030 FORMAT(10F5.0)                                                    RHYD 45
C                                                                       RHYD 46
C******** PRINT RAINFALL HISTORY                                        RHYD 47
      WRITE(6,1042) N,(RAIN(I,N),I=1,NHISTO)                            RHYD 48
 1042 FORMAT( '0FOR RAINGAGE NUMBER',I4,'   RAINFALL HISTORY IS'        RHYD 49
     1//(10F10.2))                                                      RHYD 50
 1041 FORMAT('0INTEGRATION TIME INTERVAL (MINUTES),',F8.2)              RHYD 51
      DO 220 I=1,NHISTO                                                 RHYD 52
  220 RAIN(I,N)=RAIN(I,N)/43200.                                        RHYD 53
  230 CONTINUE                                                          RHYD 54
      TRAIN = TRAIN*60.                                                 RHYD 55
      HISTOG = THISTO*60.                                               RHYD 56
      DELT = DELT*60.                                                   RHYD 57
      DELT2 = DELT/2.                                                   RHYD 58
C                                                                       RHYD 59
C**** WATERSHED DATA                                                    RHYD 60
C                                                                       RHYD 61
      NOW=0                                                             RHYD 62
      NSTOP=0                                                           RHYD 63
      TAREA=0.                                                          RHYD 64
      WRITE(6,1050)                                                     RHYD 65
 1050 FORMAT('1SUBAREA   GUTTER    WIDTH    AREA   PERCENT    SLOPE    RERHYD 66
     1SISTANCE FACTOR  SURFACE STORAGE(IN)    INFILTRATION RATE(IN/HR)  RHYD 67
     1GAGE'/                                                            RHYD 68
     2'NUMBER  OR MANHOLE   (FT)    (AC)   IMPERV.   (FT/FT)    IMPER   V.RHYD 69
     3   PERV.     IMPERV.   PERV.    MAXIMUM MINIMUM DECAY RATE   NO')  RHYD 70
      DO 340 I=1,NW                                                     RHYD 71
      READ(5,1060) JK,N,NGOTO,W1,W2,W3,W4,W5,W6,W7,W8                   RHYD 72
     1,W9,W10,W11                                                       RHYD 73
 1060 FORMAT(3I5,3F5.0,7F5.3,F10.5)                                     RHYD 74
      IF(W4.EQ.0.) W4=0.03                                              RHYD 75
      IF(W5.EQ.0.) W5=0.013                                             RHYD 76
      IF(W6.EQ.0.) W6=0.25                                              RHYD 77
      IF(W7.EQ.0.) W7=0.062                                             RHYD 78
      IF(W8.EQ.0.) W8=0.184                                             RHYD 79
      IF(W9.EQ.0.) W9=3.0                                               RHYD 80
      IF(W10.EQ.0.) W10=0.52                                            RHYD 81
      IF(W11.EQ.0.) W11=0.00115                                         RHYD 82
      IF(JK.EQ.0) JK=1                                                  RHYD 83
      IF(N.EQ.0) GO TO 360                                              RHYD 84
      NOW=NOW+1                                                         RHYD 85
      NAMEW(NOW)=N                                                      RHYD 86
C                                                                       RHYD 87
C******** PRINT WATERSHED DATA                                          RHYD 88
      WRITE(6,1070) N,NGOTO,W1,W2,W3,W4,W5,W6,W7,W8                     RHYD 89
     1,W9,W10,W11,JK                                                    RHYD 90
 1070 FORMAT(I5,I9,F11.0,F8.0,F9.1,5F10.3,F9.2,F8.2,F12.5,I5)           RHYD 91
      IF(N.GT.NW) GO TO 320                                             RHYD 92
C                                                                       RHYD 93
C******** TRANSFER DATA AND CONVERT UNITS                               RHYD 94
      NHYET(N)=JK                                                       RHYD 95
      WWIDTH(N)=W1                                                      RHYD 96
      WAREA(N)=W2*43560.                                                RHYD 97
      PCIMP(N)=W3                                                       RHYD 98
      WSLOPE(N)=W4                                                      RHYD 99
      WSTORE(N,1)=W7/12.                                                RHYD100
      WSTORE(N, 2)=W8/12.                                               RHYD101
      WLMAX(N)=W9/43200.                                                RHYD102
      WLMIN(N)=W10/43200.                                               RHYD103
      DECAY(N)=W11                                                      RHYD104
      WCON(N,1)=-(1.486/W5)*SQRT(W4)*W1*100./(WAREA(N)*PCIMP(N))        RHYD105
      WCON(N,2)=-(1.486/W6)*SQRT(W4)*W1*100./(WAREA(N)*(100.-PCIMP(N))) RHYD106
      WSTORE(N,3)=0.                                                    RHYD107
      WCON(N,3)=WCON(N,1)                                               RHYD108
      TAREA=TAREA+W2                                                    RHYD109
C                                                                       RHYD110
C******** SET UP CONNECTIVITY TABLES                                    RHYD111
      IF(NGOTO.EQ.0) GO TO 260                                          RHYD112
C******** GUTTER CONNECTION                                             RHYD113
      DO 240 J=1,NIN                                                    RHYD114
      IF(NWTOG(NGOTO,J).GT.0) GO TO 240                                 RHYD115
      NWTOG(NGOTO,J)=N                                                  RHYD116
      GO TO 340                                                         RHYD117
  240 CONTINUE                                                          RHYD118
C******** DIRECT INLET CONNECTION                                       RHYD119
  260 DO 280 J=1,NIN                                                    RHYD120
      IF(NWTOI(J).GT.0) GO TO 280                                       RHYD121
      NWTOI(J)=N                                                        RHYD122
      GO TO 340                                                         RHYD123
  280 CONTINUE                                                          RHYD124
C                                                                       RHYD125
C******** ERROR IN DATA                                                 RHYD126
  320 NSTOP=1                                                           RHYD127
      WRITE(6,1090) JK,N,NW                                             RHYD128
 1090 FORMAT('  FOR INLET ',I4,5X,'THE ASSIGNED WATERSHED NO',I10,5X,   RHYD129
     1' IS LARGER THAN THE ALLOWED NO',I10)                             RHYD130
  340 CONTINUE                                                          RHYD131
  360 WRITE(6,1100)NOW,TAREA                                            RHYD132
 1100 FORMAT('0TOTAL NUMBER OF SUBCATCHMENTS,',I4/                      RHYD133
     1 '0TOTAL TRIBUTARY AREA (ACRES),',F8.2)                           RHYD134
C                                                                       RHYD135
C******** GUTTER AND PIPE DATA                                          RHYD136
C                                                                       RHYD137
      NOG=0                                                             RHYD138
      WRITE(6,1110)                                                     RHYD139
 1110 FORMAT('1GUTTER      GUTTER       WIDTH     LENGTH     SLOPE    SI RHYD140
     1DE SLOPES     MANNING     OVERFLOW'/                              RHYD141
     2        'NUMBER    CONNECTION      (FT)       (FT)    (FT/FT)      RHYD142
     3L    R          N           (IN)'/)                               RHYD143
      DO 480 I=1,NG                                                     RHYD144
      READ(5,1115)JK,N,NGOTO,NP,G1,G2,G3,G4,G5,G6,G7                    RHYD145
 1115 FORMAT(4I5,7F8.0)                                                 RHYD146
      IF(N.EQ.0) GO TO 500                                              RHYD147
      NOG=NOG+1                                                         RHYD148
C                                                                       RHYD149
C******** PRINT GUTTER/PIPE DATA                                        RHYD150
      WRITE(6,1120) N,NGOTO,   G1,G2,G3,G4,G5,G6,G7                     RHYD151
 1120 FORMAT(I5,I12,F14.1,F10.0,F10.3,F9.1,F6.1,F11.3,F12.2)            RHYD152
      IF(NP.EQ.2) WRITE(6,1122)                                         RHYD153
 1122 FORMAT('+    *')                                                  RHYD154
      IF(N.GT.NG) GO TO 440                                             RHYD155
C                                                                       RHYD156
C******** TRANSFER DATA AND CONVERT UNITS                               RHYD157
      NPG(N)=NP                                                         RHYD158
      GWIDTH(N)=G1                                                      RHYD159
      GLEN(N)=G2                                                        RHYD160
      GSLOPE(N)=G3                                                      RHYD161
      GS1(N)=G4                                                         RHYD162
      GS2(N)=G5                                                         RHYD163
      GN(N)=G6                                                          RHYD164
      DFULL(N)=G7                                                       RHYD165
      IF(NP.EQ.2) DFULL(N)=2.62                                         RHYD166
      IF(DFULL(N).LE.0.) DFULL(N)=10.                                   RHYD167
      GCON(N)=(1.486/GN(N))*SQRT(GSLOPE(N))                             RHYD168
C                                                                       RHYD169
C******** SET UP CONNECTIVITY TABLES                                    RHYD170
      IF(NGOTO.EQ.0) GO TO 400                                          RHYD171
C                                                                       RHYD172
C******** GUTTER CONNECTION                                             RHYD173
      DO 380 J=1,NIN                                                    RHYD174
      IF(NGTOG(NGOTO,J).GT.0) GO TO 380                                 RHYD175
      NGTOG(NGOTO,J)=N                                                  RHYD176
      GO TO 480                                                         RHYD177
  380 CONTINUE                                                          RHYD178
C                                                                       RHYD179
C******** INLET CONNECTION                                              RHYD180
  400 DO 420 J=1,NIN                                                    RHYD181
      IF(NGTOI(J).GT.0) GO TO 420                                       RHYD182
      NGTOI(J)=N                                                        RHYD183
      GO TO 480                                                         RHYD184
  420 CONTINUE                                                          RHYD185
C                                                                       RHYD186
C******** ERROR IN DATA                                                 RHYD187
  440 NSTOP=1                                                           RHYD188
      WRITE(6,1130) JK,N,NG                                             RHYD189
 1130 FORMAT('  FOR INLET',I5,5X,'THE ASSIGNED GUTTER NO',I10,5X,       RHYD190
     1'IS LARGER THAN ALLOWED NO',I10)                                  RHYD191
  480 CONTINUE                                                          RHYD192
  500 WRITE(6,1150) NOG                                                 RHYD193
C                                                                       RHYD194
C                                       CREATE  DUMMY GUTTERSAS NEEDED  RHYD195
C                                                                       RHYD196
      DO 540 N=1,NG                                                     RHYD197
      IF(NWTOG(N,1).EQ.0.AND.NGTOG(N,1).EQ.0) GO TO 540                 RHYD198
      IF(NPG(N).NE.0) GO TO 540                                         RHYD199
      NPG(N)=3                                                          RHYD200
      NOG=NOG+1                                                         RHYD201
      DO 520 J=1,NING                                                   RHYD202
      IF(NGTOI(J).GT.0) GO TO 520                                       RHYD203
      NGTOI(J)=N                                                        RHYD204
      GO TO 540                                                         RHYD205
  520 CONTINUE                                                          RHYD206
  540 CONTINUE                                                          RHYD207
 1150 FORMAT('0TOTAL NUMBER OF GUTTERS/PIPES,',I4)                      RHYD208
      WRITE(6,1151)                                                     RHYD209
 1151 FORMAT('0ASTERISK (*) DENOTES CIRCULAR PIPE, DIAMETER=.WIDTH.')   RHYD210
  600 CONTINUE                                                          RHYD211
C                                                                       RHYD212
C**** PRINT CONNECTIVITY SUMMARY                                        RHYD213
C                                                                       RHYD214
      WRITE(6,1190)                                                     RHYD215
 1190 FORMAT('1ARRANGEMENT OF SUBCATCHMENTS AND GUTTERS/PIPES'//        RHYD216
     1'      GUTTER',  5X,'TRIBUTARY GUTTER/PIPE',40X,                  RHYD217
     2'TRIBUTARY SUBAREA')                                              RHYD218
      DO 620 J=1,NG                                                     RHYD219
      IF(GLEN(J).LE.0.) GO TO 620                                       RHYD220
      DO 605 N=1,NIN                                                    RHYD221
      IF(NGTOG(J,N)) 605,606,605                                        RHYD222
  605 CONTINUE                                                          RHYD223
  606 N=N-1                                                             RHYD224
      IF(N) 607,607,608                                                 RHYD225
  607 WRITE(6,1200) J                                                   RHYD226
      GO TO 609                                                         RHYD227
  608 WRITE(6,1200) J,(NGTOG(J,I),I=1,N)                                RHYD228
 1200 FORMAT(/I10,5X,10I5/(10I5))                                       RHYD229
  609 DO 610 N=1,NIN                                                    RHYD230
      IF(NWTOG(J,N)) 610,615,610                                        RHYD231
  610 CONTINUE                                                          RHYD232
  615 N=N-1                                                             RHYD233
      IF(N) 620,620,616                                                 RHYD234
  616 WRITE(6,1230)  (NWTOG(J,I),I=1,N)                                 RHYD235
 1230 FORMAT(1H+,74X,10I5)                                              RHYD236
  620 CONTINUE                                                          RHYD237
      WRITE(6,1240)                                                     RHYD238
 1240 FORMAT('0      INLET',6X,'TRIBUTARY GUTTER-PIPE-MANHOLE',          RHYD239
     132X,'TRIBUTARY SUBAREA')                                          RHYD240
      DO 628 N=1,NING                                                   RHYD241
      IF(NGTOI(N)) 628,630,628                                          RHYD242
  628 CONTINUE                                                          RHYD243
  630 N=N-1                                                             RHYD244
      IF(N) 634,634,633                                                 RHYD245
  633 WRITE(6,1200) INLET,(NGTOI(I),I=1,N)                              RHYD246
      GO TO 635                                                         RHYD247
  634 WRITE(6,1200) INLET                                               RHYD248
  635 DO 636 N=1,NIN                                                    RHYD249
      IF(NWTOI(N)) 636,638,636                                          RHYD250
  636 CONTINUE                                                          RHYD251
  638 N=N-1                                                             RHYD252
      IF(N) 640,640,639                                                 RHYD253
  639 WRITE(6,1230) (NWTOI(I),I=1,N)                                    RHYD254
  640 CONTINUE                                                          RHYD255
C                                                                       RHYD256
C                                       READ INFORMATION TO CONTROL     RHYD257
C                                       INLETS SAVED AND PRINTED        RHYD258
C                                                                       RHYD259
      NTQUAL=NSCRAT(1)                                                  RHYD260
      REWIND NTQUAL                                                     RHYD261
      READ(5,1205) NSAVE                                                RHYD262
      IF(NSAVE.LT.1) GO TO 660                                          RHYD263
      READ(5,1205) (ISAVE(N),N=1,NSAVE)                                 RHYD264
 1205 FORMAT(16I5)                                                      RHYD265
      WRITE(6,1210) NSAVE,(ISAVE(N),N=1,NSAVE)                          RHYD266
 1210 FORMAT(  '0HYDROGRAPHS WILL BE  STORED FOR THE FOLLOWING',I5,     RHYD267
     1' POINTS'/(10I10))                                                RHYD268
      NOUT=JOUT(IOUTCT)                                                 RHYD269
      REWIND NOUT                                                       RHYD270
      WRITE(NOUT) TITLE                                                 RHYD271
      NQUAL=0                                                           RHYD272
      WRITE(NOUT) NSTEP,NSAVE,NQUAL,DELT,TZERO,TAREA                    RHYD273X
      WRITE(NOUT) (ISAVE(N),N=1,NSAVE)                                  RHYD274
      WRITE(NTQUAL) NSAVE,(ISAVE(N),N=1,NSAVE)                          RHYD275
  660 CONTINUE                                                          RHYD276
      READ(5,1205) NPRNT,INTERV                                         RHYD277
      IF(NPRNT.LT.1) GO TO 680                                          RHYD278
      READ(5,1205) (IPRNT(N),N=1,NPRNT)                                 RHYD279
      WRITE(6,1220)  NPRNT,(IPRNT(N),N=1,NPRNT)                         RHYD280
 1220 FORMAT(  '1HYDROGRAPHS ARE LISTED FOR THE FOLLOWING',I5,' POINTS'/RHYD281
     1/'     TIME ',10I10/(10X,10I10))                                  RHYD282
      WRITE(6,1225)                                                     RHYD283
 1225 FORMAT(1H )                                                       RHYD284
  680 CONTINUE                                                          RHYD285
C                                                                       RHYD286
C******** EXIT IF ERROR HAS BEEN DETECTED                               RHYD287
      IF(NSTOP.EQ.1) STOP                                               RHYD288
      RETURN                                                            RHYD289
      END                                                               RHYD290
