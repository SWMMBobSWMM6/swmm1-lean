      SUBROUTINE WSHED                                                  WSHE  1
C                                                                       WSHE  2
C     THIS SUBROUTINE COMPUTES THE INSTANTANEOUS WATER DEPTH            WSHE  3
C          AND FLOW RATE FOR THE WATERSHED AREAS                        WSHE  4
C                                                                       WSHE  5
C*************** SPECIFICATION STATEMENTS                               WSHE  6
C                                                                       WSHE  7
      COMMON NW,NG,NIN,HISTOG,TRAIN,DELT,DELT2,NOW,NOG,NSTEP,TAREA,     WSHE  8
     1 TIME,TIME2,RI,RLOSS,SUMR,SUMI,SUMOFF,SUMST,TZERO,NING            WSHE  9
      COMMON WFLOW(160),WWIDTH(160),WAREA(160),WSLOPE(160),WN(160),     WSHE 10
     1 WSTORE(160,3),WLMAX (160),WLMIN(160),DECAY(160),WDEPTH(160,3),   WSHE 11
     2 WCON(160,3),NAMEW(160),PCIMP(160)                                WSHE 12
      COMMON GFLOW(160),GWIDTH(160),GLEN(160),GSLOPE(160),GS1(160),     WSHE 13
     1 GS2(160),GN(160),GDEPTH(160),GCON(160),NPG(160),DFULL(160),      WSHE 14
     2 NGUT(160),SUMQW(160),PCTZER                                      WSHE 15
      COMMON NWTOG(160,10),NGTOG(160,10),NWTOI(10),NGTOI(160)           WSHE 16
      COMMON RAIN(160,10),NHYET(160),NRAIN,NRGAG,NHISTO,THISTO          WSHE 17
      COMMON QSUR(160),DELD(160),QIN(160)                               WSHE 18
      COMMON IPRNT(160),ISAVE(160),NPRNT,NSAVE,OUTFLW(160),INTERV,      WSHE 19
     1 INTCNT                                                           WSHE 20
C                                                                       WSHE 21
C******  SELECT AVERAGE RAINFALL DURING TIME INTERVAL                   WSHE 22
C                                                                       WSHE 23
      IND=1.+(TIME2-TZERO)/HISTOG                                       WSHE 24
C                                                                       WSHE 25
C******  BEGIN MAJOR LOOP FOR WSHED                                     WSHE 26
C                                                                       WSHE 27
      DO 320 N=1,NOW                                                    WSHE 28
      J=NAMEW(N)                                                        WSHE 29
      RI=0.                                                             WSHE 30
      NGAG=NHYET(J)                                                     WSHE 31
      IF(TIME2.LE.TRAIN) RI=RAIN(IND,NGAG)                              WSHE 32
      DELR=0.                                                           WSHE 33
      WFLOW(J)=0.                                                       WSHE 34
      IF(WAREA(J).EQ.0.) GO TO 320                                      WSHE 35
      DO 315 K=1,3                                                      WSHE 36
      IF(K-2) 201,205,210                                               WSHE 37
  201 WAR=WAREA(J)*PCIMP(J)/10000. *(100.-PCTZER)                       WSHE 38
      RLOSS=0.                                                          WSHE 39
      GO TO 220                                                         WSHE 40
  205 WAR=WAREA(J)*(100.-PCIMP(J))/100.                                 WSHE 41
      RLOSS=WLMIN(J)                                                    WSHE 42
      GO TO 215                                                         WSHE 43
  210 WAR=WAREA(J)*PCIMP(J)/10000.*PCTZER                               WSHE 44
      RLOSS=0.                                                          WSHE 45
      GO TO 220                                                         WSHE 46
C                                                                       WSHE 47
C******** COMPUTE AVERAGE INFILTRATION DURING TIME INTERVAL             WSHE 48
C                                                                       WSHE 49
  215 EXPON=DECAY(J)*TIME2                                              WSHE 50
      IF(EXPON.LT.60.) RLOSS=RLOSS+(WLMAX(J)-WLMIN(J))/EXP(EXPON)       WSHE 51
      IF((RI-RLOSS)*DELT+WDEPTH(J,K) .GT.0.) GO TO 220                  WSHE 52
C                                                                       WSHE 53
C******** INFILTRATION LOSS EXCEEDS AVAILABLE WATER                     WSHE 54
      RLOSS=RI+WDEPTH(J,K)/DELT                                         WSHE 55
      WDEPTH(J,K)=0.                                                    WSHE 56
      WFLO=0.                                                           WSHE 57
      GO TO 310                                                         WSHE 58
C                                                                       WSHE 59
C******** COMPUTE CHANGE IN DEPTH (NEWTON-RAPHSON)                      WSHE 60
C                                                                       WSHE 61
  220 IF((RI-RLOSS)*DELT+WDEPTH(J,K).LE.WSTORE(J,K)) GO TO 285          WSHE 62
      DO 260 I=1,11                                                     WSHE 63
      D0=WDEPTH(J,K)-WSTORE(J,K)+0.5*DELR                               WSHE 64
      IF(D0.LT.0.) D0=0.                                                WSHE 65
      F=DELR-DELT*(WCON(J,K)*D0**1.6666667+(RI-RLOSS))                  WSHE 66
      DF=1.-DELT*(0.83333333*WCON(J,K)*D0**0.6666667)                   WSHE 67
      DEL=DELR-F/DF                                                     WSHE 68
      IF(I.EQ.1) GO TO 240                                              WSHE 69
      IF((ABS(DEL-DELR)).LT.(ABS(0.01*DELR))) GO TO 280                 WSHE 70
  240 DELR=DEL                                                          WSHE 71
  260 CONTINUE                                                          WSHE 72
      IF(DELR.LT..0001*WDEPTH(J,K)) GO TO 280                           WSHE 73
      WRITE(6,1000) TIME,J,WDEPTH(J,K),DELR                             WSHE 74
 1000 FORMAT(' CHECK RESULTS.  NO CONVERGENCE IN *WSHED*'F8.0,I6,2E12.5)WSHE 75
  280 DCORR=WDEPTH(J,K)+DEL                                             WSHE 76
      DELR=0.                                                           WSHE 77
C                                                                       WSHE 78
C******** AVERAGE FLOW DURING TIME INTERVAL                             WSHE 79
C                                                                       WSHE 80
      WFLO=(RI-RLOSS)*WAR-(DCORR-WDEPTH(J,K))*WAR/DELT                  WSHE 81
      IF(WFLO.GT.0.) GO TO 290                                          WSHE 82
  285 WFLO=0.                                                           WSHE 83
      DCORR=WDEPTH(J,K)+(RI-RLOSS)*DELT                                 WSHE 84
C                                                                       WSHE 85
C******** TRANSFER DEPTH FOR NEXT TIME INTERVAL                         WSHE 86
C                                                                       WSHE 87
  290 WDEPTH(J,K)=DCORR                                                 WSHE 88
C******* SUM FOR CONTINUITY CHECK                                       WSHE 89
  310 SUMR=SUMR+RI*DELT*WAR                                             WSHE 90
      SUMI=SUMI+RLOSS*DELT*WAR                                          WSHE 91
      WFLOW(J)=WFLOW(J)+WFLO                                            WSHE 92
  315 CONTINUE                                                          WSHE 93
  320 CONTINUE                                                          WSHE 94
C                                                                       WSHE 95
      RETURN                                                            WSHE 96
      END                                                               WSHE 97
