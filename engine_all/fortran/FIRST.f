      SUBROUTINE FIRST                                                  FIRS  1
C     ROUTINE PERFORMS INITIAL CALCULATIONS FOR EACH SEWER ELEMENT.     FIRS  2
      DIMENSION QI(160),QO(160),WELL2(160),QO1(160),QO2(160),PUMP(160)  FIRS  3
     1   , SURGE1(160),SURGE2(160)                                      FIRS  4
      COMMON/NAMES/ NAME(4,25),GNO,YES,BLANK                            FIRS  5
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         FIRS  6
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            FIRS  7
     2              DNORM(15,51),AFACT(15),RFACT(15)                    FIRS  8
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      FIRS  9
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     FIRS 10
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   FIRS 11
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  FIRS 12
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           FIRS 13
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    FIRS 14
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    FIRS 15
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              FIRS 16
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       FIRS 17
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               FIRS 18
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     FIRS 19
      EQUIVALENCE (WELL2(1),ROUGH(1))                                   FIRS 20
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    FIRS 21
      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) FIRS 22
C     CALCULATE AREAS AND MAX. FLOWS USING MANNING EQN. AND GEOMETRY.   FIRS 23
C     ALSO CALCULATE CERTAIN PARAMETERS USED IN ROUTING COMPUTATIONS.   FIRS 24
C     NTYPE=1 DENOTES CIRCULAR CONDUIT.                                 FIRS 25
C     NTYPE=2 DENOTES RECTANGULAR CONDUIT.                              FIRS 26
C     NTYPE=3 DENOTES PHILLIPS STANDARD EGG-SHAPED CONDUIT.             FIRS 27
C     NTYPE=4 DENOTES BOSTON HORSESHOE CONDUIT.                         FIRS 28
C     NTYPE=5 DENOTES GOTHIC CONDUIT.                                   FIRS 29
C     NTYPE=6 DENOTES CATENARY CONDUIT.                                 FIRS 30
C     NTYPE=7 DENOTES LOUISVILLE SEMI-ELLIPTIC CONDUIT.                 FIRS 31
C     NTYPE=8 DENOTES BASKET-HANDLE CONDUIT.                            FIRS 32
C     NTYPE=9 DENOTES SEMI-CIRCULAR CONDUIT.                            FIRS 33
C     NTYPE=10 DENOTES MODIFIED BASKET-HANDLE CONDUIT.                  FIRS 34
C     NTYPE=11 DENOTES RECTANGULAR CONDUIT, TRIANGULAR BOTTOM.          FIRS 35
C     NTYPE=12 DENOTES RECTANGULAR CONDUIT, ROUND BOTTOM.               FIRS 36
C     NTYPE=13,14,15 ARE USER SUPPLIED CONDUIT SHAPES.                  FIRS 37
C     NTYPE=16 DENOTES MANHOLE.                                         FIRS 38
C     NTYPE=17 DENOTES LIFT STATION.                                    FIRS 39
C     NTYPE=18 DENOTES TYPE 18 FLOW DIVIDER.                            FIRS 40
C     NTYPE=19 DENOTES STORAGE UNIT.                                    FIRS 41
C     NTYPE=20 DENOTES TYPE 20 FLOW DIVIDER.                            FIRS 42
C     NTYPE=21 DENOTES TYPE 21 FLOW DIVIDER.                            FIRS 43
C     NTYPE=22 DENOTES BACKWATER ELEMENT.                               FIRS 44
C     NTYPE=23,24,25 ARE NOT YET PROGRAMMED.                            FIRS 45
      K = 0                                                             FIRS 46
      DO 200 M=1,NE                                                     FIRS 47
      NT = NTYPE(M)                                                     FIRS 48
      GO TO (10,20,10,10,10,10,10,10,10,100,110,120,10,10,10,190,160,   FIRS 49
     1 190,190,190,170,190,190,190,190), NT                             FIRS 50
C     CALCULATIONS FOR SHAPES DESCRIBED BY TABULAR Q-A RELATIONSHIPS.   FIRS 51
C     GEOM1(M)=MAXIMUM VERTICAL DIMENSION FOR THESE SHAPES.             FIRS 52
C     UNITS OF FEET AND SECONDS ARE USED THROUGHOUT.                    FIRS 53
   10 AFULL(M) = AFACT(NT)*GEOM1(M)*GEOM1(M)                            FIRS 54
      P1(M) = 1.49/ROUGH(M)*AFULL(M)*(RFACT(NT)*GEOM1(M))**0.6666667    FIRS 55
      P2(M) = GEOM1(M)/DIST(M)                                          FIRS 56
      P4(M) = PSIMAX(NT)                                                FIRS 57
      GO TO 150                                                         FIRS 58
C     CALCULATIONS FOR RECTANGULAR CONDUIT.                             FIRS 59
   20 AFULL(M) = GEOM1(M)*GEOM2(M)                                      FIRS 60
      RH = AFULL(M)/(2.0*(GEOM1(M)+GEOM2(M)))                           FIRS 61
      P1(M) = 1.49/ROUGH(M)*AFULL(M)*RH**0.6666667                      FIRS 62
      P5(M) = GEOM1(M)/GEOM2(M)                                         FIRS 63
      P6(M) = -1.333333*P5(M)                                           FIRS 64
      P7(M) = 2.0*P5(M)+2.0                                             FIRS 65
      P2(M) = GEOM1(M)/DIST(M)                                          FIRS 66
      P4(M) = PSI(ALFMAX(NT))                                           FIRS 67
      GO TO 150                                                         FIRS 68
C     CALCULATIONS FOR MODIFIED BASKET-HANDLE CONDUIT.                  FIRS 69
  100 GEOM3(M) = GEOM1(M)*GEOM2(M)                                      FIRS 70
      P5(M) = 0.7853982*GEOM2(M)*GEOM2(M)                               FIRS 71
      AFULL(M) = GEOM3(M)+P5(M)/2.0                                     FIRS 72
      RH = AFULL(M)/(GEOM2(M)*2.570796 +2.0*GEOM1(M))                   FIRS 73
      P1(M) = 1.49/ROUGH(M)*AFULL(M)*RH**0.6666667                      FIRS 74
      RH = GEOM3(M)/(2.0*(GEOM1(M)+GEOM2(M)))                           FIRS 75
      P6(M) = 1.49/ROUGH(M)*GEOM3(M)*RH**0.6666667/P1(M)                FIRS 76
      ALM = (GEOM3(M)+P5(M)*(ALFMAX(1)-0.5))/AFULL(M)                   FIRS 77
      P7(M) = 2.0*GEOM1(M)/GEOM2(M)+2.0                                 FIRS 78
      P2(M) = (GEOM1(M)+GEOM2(M)/2.0)/DIST(M)                           FIRS 79
      P4(M) = PSI(ALM)                                                  FIRS 80
      GO TO 150                                                         FIRS 81
C     CALCULATIONS FOR RECTANGULAR CONDUIT, TRIANGULAR BOTTOM.          FIRS 82
  110 AFULL(M) = GEOM2(M)*(GEOM1(M)-GEOM3(M)/2.0)                       FIRS 83
      P5(M) = 0.5*SIN(ATAN(2.0*GEOM3(M)/GEOM2(M)))                      FIRS 84
      P6(M) = GEOM3(M)/P5(M)+2.0*(GEOM1(M)-GEOM3(M))+GEOM2(M)           FIRS 85
      RH = P5(M)/SQRT(2.0*GEOM3(M)/GEOM2(M))*P6(M)                      FIRS 86
      P7(M) = RH**0.6666667/AFULL(M)**0.3333333                         FIRS 87
      P1(M) = 1.49/ROUGH(M)*AFULL(M)*(AFULL(M)/P6(M))**0.6666667        FIRS 88
      P2(M) = GEOM1(M)/DIST(M)                                          FIRS 89
      P4(M) = PSI(ALFMAX(NT))                                           FIRS 90
      GO TO 150                                                         FIRS 91
C     CALCULATIONS FOR RECTANGULAR CONDUIT, ROUND BOTTOM.               FIRS 92
  120 P5(M) = 2.0*ARSIN(GEOM2(M)/2.0/GEOM3(M))                          FIRS 93
      P6(M) = GEOM3(M)*GEOM3(M)/2.0*(P5(M)-SIN(P5(M)))                  FIRS 94
      AFULL(M) = GEOM2(M)*GEOM1(M)+P6(M)                                FIRS 95
      RH = AFULL(M)/(GEOM3(M)*P5(M)+2.0*GEOM1(M)+GEOM2(M))              FIRS 96
      P1(M) = 1.49/ROUGH(M)*AFULL(M)*RH**0.6666667                      FIRS 97
      AA = 3.1415965*GEOM3(M)*GEOM3(M)                                  FIRS 98
      P7(M) = 1.49/ROUGH(M)*AA*(GEOM3(M)/2.0)**0.6666667/P1(M)          FIRS 99
      P2(M) = (GEOM1(M)+GEOM3(M)*(1.0-COS(P5(M)/2.0)))/DIST(M)          FIRS100
      P4(M) = PSI(ALFMAX(NT))                                           FIRS101
C     CALCULATIONS COMMON TO ALL CONDUITS.                              FIRS102
C     CONVERT SLOPE FROM FT./100 FT. TO FT./FT.                         FIRS103
  150 SLOPE(M) = SLOPE(M)*0.01                                          FIRS104
      QFULL(M) = P1(M)*SQRT(SLOPE(M))                                   FIRS105
      QMAX(M) = P4(M)*QFULL(M)                                          FIRS106
      DXDT(M) = DIST(M)/DT                                              FIRS107
      C1(M) = DXDT(M)*AFULL(M)/QFULL(M)                                 FIRS108
C     DETERMINE IF FLOW IN CONDUIT IS SUPER-CRITICAL MOST OF TIME.      FIRS109
C     CRITERION IS DERIVED BY COMPARING NORMAL AND CRITICAL VELOCITIES. FIRS110
C     BOTH VELOCITIES DEPEND UPON DEPTH OF FLOW.                        FIRS111
C     FACTOR OF 0.3 CORRESPONDS TO CIRCULAR PIPE 95% FULL.              FIRS112
      AA=1.49/ROUGH(M)*SQRT(SLOPE(M)/32.2)*(P2(M)*DIST(M))**.1666667*0.3FIRS113
      SCF(M) = GNO                                                      FIRS114
      IF (AA.GE.1.0) SCF(M) = YES                                       FIRS115
      GO TO 200                                                         FIRS116
C     CALCULATIONS FOR LIFT STATION.                                    FIRS117
C     INITIAL VOLUME IN WET WELL IS HALF THE CAPACITY.                  FIRS118
  160 WELL2(M) = 0.5*GEOM1(M)                                           FIRS119
      GO TO 190                                                         FIRS120
C     DETERMINE NUMBER AND ELEMENT NUMBERS OF FLOW DIVIDER TYPE 21'S.   FIRS121
  170 K = K+1                                                           FIRS122
      IR(K) = M                                                         FIRS123
      GO TO 190                                                         FIRS124
C     INITIALIZE SURCHARGE VOLUME IN NON-CONDUITS.                      FIRS125
  190 SURGE1(M) = 0.0                                                   FIRS126
      SURGE2(M) = 0.0                                                   FIRS127
      SCF(M) = BLANK                                                    FIRS128
  200 CONTINUE                                                          FIRS129
      IF (K.EQ.0) RETURN                                                FIRS130
C     INITIALIZE FLOW SETTING FOR TYPE 21 FLOW DIVIDERS.                FIRS131
      DO 220 I=1,K                                                      FIRS132
      M= IR(I)                                                          FIRS133
      L=GEOM3(M)                                                        FIRS134
      L=NIN(L)                                                          FIRS135
  220 GEOM1(M)=(QFULL(L)/2.0)*BARREL(L)                                 FIRS136A
      RETURN                                                            FIRS137
      END                                                               FIRS138
