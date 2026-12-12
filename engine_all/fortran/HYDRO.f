      SUBROUTINE HYDRO                                                  HYDR  1
C                                                                       HYDR  2
C****************** SPECIFICATION STATEMENTS                            HYDR  3
C                                                                       HYDR  4
      COMMON NW,NG,NIN,HISTOG,TRAIN,DELT,DELT2,NOW,NOG,NSTEP,TAREA,     HYDR  5
     1 TIME,TIME2,RI,RLOSS,SUMR,SUMI,SUMOFF,SUMST,TZERO,NING            HYDR  6
      COMMON WFLOW(160),WWIDTH(160),WAREA(160),WSLOPE(160),WN(160),     HYDR  7
     1 WSTORE(160,3),WLMAX (160),WLMIN(160),DECAY(160),WDEPTH(160,3),   HYDR  8
     2 WCON(160,3),NAMEW(160),PCIMP(160)                                HYDR  9
      COMMON GFLOW(160),GWIDTH(160),GLEN(160),GSLOPE(160),GS1(160),     HYDR 10
     1 GS2(160),GN(160),GDEPTH(160),GCON(160),NPG(160),DFULL(160),      HYDR 11
     2 NGUT(160),SUMQW(160),PCTZER                                      HYDR 12
      COMMON NWTOG(160,10),NGTOG(160,10),NWTOI(10),NGTOI(160)           HYDR 13
      COMMON RAIN(160,10),NHYET(160),NRAIN,NRGAG,NHISTO,THISTO          HYDR 14
      COMMON QSUR(160),DELD(160),QIN(160)                               HYDR 15
      COMMON IPRNT(160),ISAVE(160),NPRNT,NSAVE,OUTFLW(160),INTERV,      HYDR 16
     1 INTCNT                                                           HYDR 17
      COMMON TITLE(40)                                                  HYDR 18
      COMMON HGRAPH(160),HTIME(160)                                     HYDR 19
C                                                                       HYDR 20
C******** INITIALIZATION                                                HYDR 21
C                                                                       HYDR 22
      NW=160                                                            HYDR 23
      NG=160                                                            HYDR 24
      NING=160                                                          HYDR 25
      NRANVL=200                                                        HYDR 26
      NIN=10                                                            HYDR 27
      INTCNT=0                                                          HYDR 28
      DO 220 I=1,NW                                                     HYDR 29
      WFLOW(I)=0.0                                                      HYDR 30
      WWIDTH(I)=0.                                                      HYDR 31
      WDEPTH(I,1)=0.                                                    HYDR 32
      WDEPTH(I,3)=0.                                                    HYDR 33
  220 WDEPTH(I,2)=0.                                                    HYDR 34
      DO 240 I=1,NG                                                     HYDR 35
      NPG(I)=0                                                          HYDR 36
      NGUT(I)=0.                                                        HYDR 37
      QSUR(I)=0.0                                                       HYDR 38
      DELD(I)=0.0                                                       HYDR 39
      QIN(I)=0.0                                                        HYDR 40
      GFLOW(I)=0.0                                                      HYDR 41
      GDEPTH(I)=0.                                                      HYDR 42
  240 GLEN(I)=0.                                                        HYDR 43
      DO 250 J=1,NING                                                   HYDR 44
  250 NGTOI(J)=0                                                        HYDR 45
      DO 260 J=1,NIN                                                    HYDR 46
      NWTOI(J)=0                                                        HYDR 47
      DO 260 I=1,NG                                                     HYDR 48
      NWTOG(I,J)=0                                                      HYDR 49
  260 NGTOG(I,J)=0                                                      HYDR 50
      DO 280 I=1,NRANVL                                                 HYDR 51
      HGRAPH(I)=0.                                                      HYDR 52
      HTIME(I)=0.                                                       HYDR 53
      DO 280 J=1,10                                                     HYDR 54
  280 RAIN(I,J)=0.                                                      HYDR 55
      SUMR = 0.0                                                        HYDR 56
      SUMI = 0.0                                                        HYDR 57
      SUMOFF = 0.0                                                      HYDR 58
      SUMST = 0.0                                                       HYDR 59
C                                                                       HYDR 60
C******** CALL INPUT SUBROUTINE                                         HYDR 61
C                                                                       HYDR 62
      CALL RHYDRO(INLET)                                                HYDR 63
      TIME=TZERO                                                        HYDR 64
C                                                                       HYDR 65
C******** SET UP ORDERING ARRAY                                         HYDR 66
      DO 2200 I=1,NING                                                  HYDR 67
      IF(NGTOI(I).EQ.0) GO TO 2220                                      HYDR 68
      NSPOT=NG+1-I                                                      HYDR 69
 2200 NGUT(NSPOT)=NGTOI(I)                                              HYDR 70
C******** BUILD TREE STRUCTURE                                          HYDR 71
 2220 DO 2260 I=1,NG                                                    HYDR 72
      KSPOT=NG+1-I                                                      HYDR 73
      ISUB=NGUT(KSPOT)                                                  HYDR 74
      IF(ISUB.LE.0) GO TO 2260                                          HYDR 75
      DO 2240 J=1,NIN                                                   HYDR 76
      IF(NGTOG(ISUB,J).EQ.0) GO TO 2260                                 HYDR 77
      NSPOT=NSPOT-1                                                     HYDR 78
 2240 NGUT(NSPOT)=NGTOG(ISUB,J)                                         HYDR 79
 2260 CONTINUE                                                          HYDR 80
C******** SHIFT TO START OF ARRAY                                       HYDR 81
      NSPOT=0                                                           HYDR 82
      DO 2280 I=1,NG                                                    HYDR 83
      IF(NGUT(I).EQ.0) GO TO 2280                                       HYDR 84
      NSPOT=NSPOT+1                                                     HYDR 85
      NGUT(NSPOT)=NGUT(I)                                               HYDR 86
 2280 CONTINUE                                                          HYDR 87
C                                                                       HYDR 88
C******** CALCULATE INLET HYDROGRAPH                                    HYDR 89
C                                                                       HYDR 90
      M=(NSTEP+99)/100                                                  HYDR 91
      I=1                                                               HYDR 92
      HTIME(1)=TZERO/3600.                                              HYDR 93
      DO 440 II=1,NSTEP,M                                               HYDR 94
      I=I+1                                                             HYDR 95
      DO 430 IJ=1,M                                                     HYDR 96
      TIME=TIME+DELT                                                    HYDR 97
      TIME2=TIME-DELT2                                                  HYDR 98
      HTIME(I)=TIME/3600.                                               HYDR 99
C                                                                       HYDR100
C******** WATERSHED ELEMENTS (OVERLAND FLOW)                            HYDR101
C                                                                       HYDR102
      CALL WSHED                                                        HYDR103
C                                                                       HYDR104
C******** GUTTER ELEMENTS                                               HYDR105
C                                                                       HYDR106
      IF(NOG.EQ.0) GO TO 340                                            HYDR107
      CALL GUTTER                                                       HYDR108
  340 CONTINUE                                                          HYDR109
C                                                                       HYDR110
C******** HYDROGRAPH CONSTRUCTION                                       HYDR111
C                                                                       HYDR112
C******** WATERSHEDS CONNECTED DIRECTLY TO INLET                        HYDR113
      HGRAPH(I)=0.                                                      HYDR114
      DO 360 JK=1,NIN                                                   HYDR115
      IF(NWTOI(JK).EQ.0) GO TO 380                                      HYDR116
      NX=NWTOI(JK)                                                      HYDR117
  360 HGRAPH(I)=HGRAPH(I)+WFLOW(NX)                                     HYDR118
C                                                                       HYDR119
C******** GUTTERS CONNECTED TO INLET                                    HYDR120
  380 IF(NOG.EQ.0) GO TO 420                                            HYDR121
      DO 400 JK=1,NING                                                  HYDR122
      IF(NGTOI(JK).EQ.0) GO TO 420                                      HYDR123
      NX=NGTOI(JK)                                                      HYDR124
  400 HGRAPH(I)=HGRAPH(I)+GFLOW(NX)                                     HYDR125
  420 CONTINUE                                                          HYDR126
C******** SUM FOR CONTINUITY CHECK                                      HYDR127
      SUMOFF=SUMOFF+HGRAPH(I)*DELT                                      HYDR128
C                                                                       HYDR129
  430 CONTINUE                                                          HYDR130
  440 CONTINUE                                                          HYDR131
C                                                                       HYDR132
C******** CONTINUITY CHECK                                              HYDR133
      DO 460 N=1,NOW                                                    HYDR134
      J=NAMEW(N)                                                        HYDR135
      SUMST=SUMST+WDEPTH(J,1)*WAREA(J)*PCIMP(J)/10000.*(100.-PCTZER)    HYDR136
     1+WDEPTH(J,2)*(100.-PCIMP(J))/100.                                 HYDR137
  460 CONTINUE                                                          HYDR138
      ERROR=(SUMR-SUMI-SUMOFF-SUMST)*100./SUMR                          HYDR139
      WRITE(6,9000) SUMR,SUMI,SUMOFF,SUMST,ERROR                        HYDR140
 9000 FORMAT('1TOTAL RAINFALL (CU FT)                       ',F10.0//   HYDR141
     1       ' TOTAL INFILTRATION (CU FT)                   ',F10.0//   HYDR142
     2       ' TOTAL GUTTER FLOW AT INLET (CU FT)           ',F10.0//   HYDR143
     3       ' TOTAL SURFACE STORAGE AT END OF STORM (CU FT)',F10.0//   YDR144
     4       ' ERROR IN CONTINUITY, PERCENTAGE OF RAINFALL, ',F10.5)    HYDR145
C                                                                       HYDR146
C******** OUTPUT                                                        HYDR147
C                                                                       HYDR148
       CALL HCURVE(1,INLET)                                             HYDR149
       CALL HCURVE(2,INLET)                                             HYDR150
      RETURN                                                            HYDR151
      END                                                               HYDR152
