      SUBROUTINE GUTTER                                                 GUTT  1
C                                                                       GUTT  2
C     THIS SUBROUTINE COMPUTES THE INSTANTANEOUS WATER DEPTH            GUTT  3
C          AND FLOW RATE FOR THE GUTTERS/PIPES                          GUTT  4
C                                                                       GUTT  5
C*************** SPECIFICATION STATEMENTS                               GUTT  6
C                                                                       GUTT  7
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            GUTT  8
      COMMON NW,NG,NIN,HISTOG,TRAIN,DELT,DELT2,NOW,NOG,NSTEP,TAREA,     GUTT  9
     1 TIME,TIME2,RI,RLOSS,SUMR,SUMI,SUMOFF,SUMST,TZERO,NING            GUTT 10
      COMMON WFLOW(160),WWIDTH(160),WAREA(160),WSLOPE(160),WN(160),     GUTT 11
     1 WSTORE(160,3),WLMAX (160),WLMIN(160),DECAY(160),WDEPTH(160,3),   GUTT 12
     2 WCON(160,3),NAMEW(160),PCIMP(160)                                GUTT 13
      COMMON GFLOW(160),GWIDTH(160),GLEN(160),GSLOPE(160),GS1(160),     GUTT 14
     1 GS2(160),GN(160),GDEPTH(160),GCON(160),NPG(160),DFULL(160),      GUTT 15
     2 NGUT(160),SUMQW(160),PCTZER                                      GUTT 16
      COMMON NWTOG(160,10),NGTOG(160,10),NWTOI(10),NGTOI(160)           GUTT 17
      COMMON RAIN(160,10),NHYET(160),NRAIN,NRGAG,NHISTO,THISTO          GUTT 18
      COMMON QSUR(160),DELD(160),QIN(160)                               GUTT 19
      COMMON IPRNT(160),ISAVE(160),NPRNT,NSAVE,OUTFLW(160),INTERV,      GUTT 20
     1 INTCNT                                                           GUTT 21
      NOUT=JOUT(IOUTCT)                                                 GUTT 22
      NTQUAL=NSCRAT(1)                                                  GUTT 23
C                                                                       GUTT 24
      DO 400 N=1,NOG                                                    GUTT 25
      J=NGUT(N)                                                         GUTT 26
C                                                                       GUTT 27
C******** INPUTS FROM ADJACENT WATERSHED AREAS                          GUTT 28
C                                                                       GUTT 29
      SUMQW(J)=0.                                                       GUTT 30
      DO 220 JK=1,NIN                                                   GUTT 31
      IF(NWTOG(J,JK).EQ.0) GO TO 240                                    GUTT 32
      NX=NWTOG(J,JK)                                                    GUTT 33
  220 SUMQW(J)=SUMQW(J)+WFLOW(NX)                                       GUTT 34
C                                                                       GUTT 35
C******** INPUTS FROM UPSTREAM GUTTERS                                  GUTT 36
C                                                                       GUTT 37
  240 QIN(J)=SUMQW(J)                                                   GUTT 38
      DO 260 JK=1,NIN                                                   GUTT 39
      IF(NGTOG(J,JK).EQ.0) GO TO 280                                    GUTT 40
      NX=NGTOG(J,JK)                                                    GUTT 41
  260 QIN(J)=QIN(J)+GFLOW(NX)                                           GUTT 42
C                                                                       GUTT 43
  280 D0=GDEPTH(J)                                                      GUTT 44
      IF(QIN(J).NE.0.) GO TO 290                                        GUTT 45
      IF(GDEPTH(J).EQ.0.) GO TO 391                                     GUTT 46
  290 IF(NPG(J).EQ.3) GO TO 391                                         GUTT 47
      IFLG=0                                                            GUTT 48
      DELD(J)=0.                                                        GUTT 49
      DO 360 I=1,30                                                     GUTT 50
C                                                                       GUTT 51
C******** COMPUTE CHANGE IN DEPTH (NEWTON-RAPHSON)                      GUTT 52
C                                                                       GUTT 53
C******** ESTIMATED FINAL DEPTH                                         GUTT 54
      D1=GDEPTH(J)+DELD(J)                                              GUTT 55
      IF(NPG(J).EQ.2) GO TO 295                                         GUTT 56
C                                                                       GUTT 57
C                  * * * * * * * * * * * * * * * * * * * *              GUTT 58
C                                                                       GUTT 59
C**** TRAPEZOIDAL GUTTER                                                GUTT 60
C                                                                       GUTT 61
      IF(D1.LT.0.) D1=0.                                                GUTT 62
C                                                                       GUTT 63
C******** VOLUME CHANGE (TRAPEZOIDAL SECTION)                           GUTT 64
      DELV=GLEN(J)*DELD(J)*((GS1(J)+GS2(J))*(D0+0.5*DELD(J))+GWIDTH(J)) GUTT 65
      DDELV=GLEN(J)*((GS1(J)+GS2(J))*D1+GWIDTH(J))                      GUTT 66
C                                                                       GUTT 67
C******** CROSS-SECTIONAL AREA (TRAPEZOIDAL CROSS-SECTION)              GUTT 68
      AX0=0.5*(GS1(J)+GS2(J))*D0**2+GWIDTH(J)*D0                        GUTT 69
      AX1=0.5*(GS1(J)+GS2(J))*D1**2+GWIDTH(J)*D1                        GUTT 70
      DAX1=(GS1(J)+GS2(J))*D1+GWIDTH(J)                                 GUTT 71
C                                                                       GUTT 72
C******** WETTED PERIMETER (TRAPEZOIDAL CROSS-SECTION)                  GUTT 73
      WP0=SQRT(GS1(J)**2+1.)*D0+SQRT(GS2(J)**2+1.)*D0+GWIDTH(J)         GUTT 74
      WP1=SQRT(GS1(J)**2+1.)*D1+SQRT(GS2(J)**2+1.)*D1+GWIDTH(J)         GUTT 75
      DWP1=SQRT(GS1(J)**2+1.)+SQRT(GS2(J)**2+1.)                        GUTT 76
      GO TO 315                                                         GUTT 77
C                                                                       GUTT 78
C                  * * * * * * * * * * * * * * * * * * * *              GUTT 79
C                                                                       GUTT 80
C**** CIRCULAR PIPE                                                     GUTT 81
C                                                                       GUTT 82
  295 IF(I.GT.1) GO TO 307                                              GUTT 83
      D1=1.5707963                                                      GUTT 84
      DELD(J)=D1-GDEPTH(J)                                              GUTT 85
  307 IF(D1.GT.0.) GO TO 308                                            GUTT 86
      D1=0.                                                             GUTT 87
      DELD(J)=-GDEPTH(J)                                                GUTT 88
  308 IF(D1.LE.DFULL(J)) GO TO 310                                      GUTT 89
      D1=DFULL(J)                                                       GUTT 90
      DELD(J)=D1-GDEPTH(J)                                              GUTT 91
C                                                                       GUTT 92
C******** VOLUME CHANGE (PIPE)                                          GUTT 93
  310 DELV=GLEN(J)*(GWIDTH(J)**2/4.)*(DELD(J)-0.5*SIN(2.*D1)            GUTT 94
     1 +0.5*SIN(2.*D0))                                                 GUTT 95
      DDELV=GLEN(J)*(GWIDTH(J)**2/4.)*(1.-COS(2.*D1))                   GUTT 96
C                                                                       GUTT 97
C******** CROSS-SECTIONAL AREA (PIPE)                                   GUTT 98
      AX0=(GWIDTH(J)**2/4.)*(D0-0.5*SIN(2.*D0))                         GUTT 99
      AX1=(GWIDTH(J)**2/4.)*(D1-0.5*SIN(2.*D1))                         GUTT100
      DAX1=(GWIDTH(J)**2/4.)*(1.-COS(2.*D1))                            GUTT101
C                                                                       GUTT102
C******** WETTED PERIMETER (PIPE)                                       GUTT103
      WP0=GWIDTH(J)*D0                                                  GUTT104
      WP1=GWIDTH(J)*D1                                                  GUTT105
      DWP1=GWIDTH(J)                                                    GUTT106
C                                                                       GUTT107
C                  * * * * * * * * * * * * * * * * * * * *              GUTT108
C                                                                       GUTT109
C******** HYDRAULIC RADIUS (ALL CROSS-SECTIONS)                         GUTT110
  315 IF(AX0.LT.0.) AX0=0.                                              GUTT111
      IF(AX1.LT.0.) AX1=0.                                              GUTT112
      IF(WP0.LE.0.) WP0=0.001                                           GUTT113
      IF(WP1.LE.0.) WP1=0.001                                           GUTT114
      RAD0=AX0/WP0                                                      GUTT115
      RAD1=AX1/WP1                                                      GUTT116
C                                                                       GUTT117
C******** FLOW                                                          GUTT118
      FLOW0=GCON(J)*(AX0**1.6666667)/(WP0**0.66666667)                  GUTT119
      FLOW1=GCON(J)*(AX1**1.6666667)/(WP1**0.66666667)                  GUTT120
      FLOW=0.5*(FLOW0+FLOW1)                                            GUTT121
      DFLOW1=0.5*GCON(J)*(1.6666667*(RAD1**0.66666667)*DAX1             GUTT122
     1 -0.66666667*(RAD1**1.6666667)*DWP1)                              GUTT123
C                                                                       GUTT124
C******** NEWTON-RAPHSON CORRECTION (ALL CROSS-SECTIONS)                GUTT125
      F=DELV+DELT*(FLOW-QIN(J))-QSUR(J)                                 GUTT126
      DF=DDELV+DELT*DFLOW1                                              GUTT127
C                                                                       GUTT128
      IF(DF.GT.0.) GO TO 320                                            GUTT129
C******** ZERO SLOPE                                                    GUTT130
      DEL=0.01                                                          GUTT131
      GO TO 340                                                         GUTT132
C******** NON-ZERO SLOPE                                                GUTT133
  320 DEL=DELD(J)-F/DF                                                  GUTT134
C******** CONVERGENCE CHECK (INDIVIDUAL GUTTER)                         GUTT135
  340 IF(I.EQ.1) GO TO 360                                              GUTT136
      IF(GDEPTH(J)+DEL.LT.DFULL(J)) GO TO 355                           GUTT137
      IF(IFLG.EQ.1) GO TO 390                                           GUTT138
      DEL=DFULL(J)-GDEPTH(J)                                            GUTT139
      IFLG=1                                                            GUTT140
      GO TO 360                                                         GUTT141
  355 IFLG=0                                                            GUTT142
      IF(ABS(F).LT.0.1) GO TO 380                                       GUTT143
  360 DELD(J)=DEL                                                       GUTT144
      WRITE(6,1000) TIME,J,GDEPTH(J),DELD(J)                            GUTT145
 1000 FORMAT(' CHECK RESULTS.  NOT CONVERGED IN *GUTTER*',              GUTT146
     1 F8.0,I6,2E12.5)                                                  GUTT147
C                                                                       GUTT148
C******** NEW DEPTH AT END OF TIME INTERVAL                             GUTT149
C                                                                       GUTT150
  380 DELD(J)=DEL                                                       GUTT151
      GDEPTH(J)=GDEPTH(J)+DELD(J)                                       GUTT152
      QSUR(J)=0.                                                        GUTT153
C                                                                       GUTT154
C******** AVERAGE FLOW DURING TIME INTERVAL                             GUTT155
C                                                                       GUTT156
      GFLOW(J)=FLOW                                                     GUTT157
      GO TO 400                                                         GUTT158
C                                                                       GUTT159
C******* SURCHARGE                                                      GUTT160
C                                                                       GUTT161
  390 GDEPTH(J)=DFULL(J)                                                GUTT162
      GFLOW(J)=FLOW1                                                    GUTT163
      QSUR(J)=QSUR(J)+(QIN(J)-FLOW)*DELT                                GUTT164
      GO TO 400                                                         GUTT165
  391 GFLOW(J)=QIN(J)                                                   GUTT166
  400 CONTINUE                                                          GUTT167
C                                                                       GUTT168
C                                       PRINT SELECTED OUTPUT           GUTT169
C                                                                       GUTT170
      IF(NPRNT.LT.1) GO TO 510                                          GUTT171
      INTCNT=INTCNT+1                                                   GUTT172
      IF(INTCNT.LT.INTERV) GO TO 510                                    GUTT173
      INTCNT=0                                                          GUTT174
      DO 500 N=1,NPRNT                                                  GUTT175
      J=IPRNT(N)                                                        GUTT176
  500 OUTFLW(N)=QIN(J)                                                  GUTT177
      NTIMEH=TIME/3600.                                                 GUTT178
      TIMEM=TIME/60.-FLOAT(NTIMEH)*60.                                  GUTT179
      WRITE(6,9010) NTIMEH,TIMEM,(OUTFLW(N),N=1,NPRNT)                  GUTT180
 9010 FORMAT(I4,F6.2,10F10.2,/(10X,10F10.2))                            GUTT181
      DO 505 N=1,NOG                                                    GUTT182
      J=NGUT(N)                                                         GUTT183
      IF(QSUR(J).GT.0) WRITE(6,9000) J,QSUR(J),GFLOW(J)                 GUTT184
 9000 FORMAT(' GUTTER',I4,' SURCHARGED, SURCHARGE='F10.0,' CUFT,FLOW='  GUTT185
     1F10.1,' CFS')                                                     GUTT186
  505 CONTINUE                                                          GUTT187
C                                                                       GUTT188
C                                        WRITE INLETS TO BE SAVED       GUTT189
C                                                                       GUTT190
  510 IF(NSAVE.LT.1) GO TO 610                                          GUTT191
      DO 600 N=1,NSAVE                                                  GUTT192
      J=ISAVE(N)                                                        GUTT193
  600 OUTFLW(N)=QIN(J)                                                  GUTT194
      WRITE(NOUT) TIME,(OUTFLW(N),N=1,NSAVE)                            GUTT195
      WRITE(NTQUAL)(OUTFLW(N),N=1,NSAVE)                                GUTT196
  610 CONTINUE                                                          GUTT197
C                                                                       GUTT198
      RETURN                                                            GUTT199
      END                                                               GUTT200
