      FUNCTION RADH(AA)                                                 RADH  1
C     FUNCTION TO COMPUTE THE HYDRAULIC RADIUS FOR A GIVEN FLOW AREA.   RADH  2
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         RADH  3
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            RADH  4
     2              DNORM(15,51),AFACT(15),RFACT(15)                    RADH  5
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      RADH  6
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     RADH  7
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   RADH  8
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  RADH  9
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           RADH 10
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    RADH 11
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    RADH 12
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              RADH 13
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       RADH 14
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               RADH 15
C     PARAMETERS NEEDED ARE:                                            RADH 16
C                                                                       RADH 17
C        AA= AREA OF FLOW FOR WHICH RADH IS TO BE CALCULATED            RADH 18
C                                                                       RADH 19
      REAL L1                                                           RADH 20
      NT=NTYPE(M)                                                       RADH 21
      AF=AFULL(M)                                                       RADH 22
      IF(AA.LE.0.0) GO TO 330                                           RADH 23
      GO TO (100,300,400,400,400,400,400,400,400,500,520,540,400,       RADH 24
     1 400,400,200,200,200,200,200,200,200,200,200,200), NT             RADH 25
C     CIRCULAR PIPE                                                     RADH 26
  100 DIAM=GEOM1(M)                                                     RADH 27
  105 ALPHA=AA/AF                                                       RADH 28
      DALPHA=ANORM(1,2)-ANORM(1,1)                                      RADH 29
      I=ALPHA/DALPHA +1.0                                               RADH 30
      D1=DNORM(1,I)+(ALPHA-ANORM(1,I))/DALPHA*(DNORM(1,I+1)-DNORM(1,I)) RADH 31
      D1=D1*DIAM                                                        RADH 32
      RR=DIAM/2.0                                                       RADH 33
      IF(D1-RR)  110,120,130                                            RADH 34
C     HERE IF FLOW IS BELOW HALF WAY MARK                               RADH 35
  110 D2=RR-D1                                                          RADH 36
      L1= SQRT(RR**2-D2**2)                                             RADH 37
      ARG=L1/D2                                                         RADH 38
      THETA=2.0*ATAN(ARG)                                               RADH 39
      S=RR*THETA                                                        RADH 40
      RADH=AA/S                                                         RADH 41
      RETURN                                                            RADH 42
C     HERE IF FLOW IS AT HALF WAY MARK                                  RADH 43
  120 RADH=AA/(3.14159*RR)                                              RADH 44
      RETURN                                                            RADH 45
C     HERE IF FLOW IS OVER HALF WAY MARK                                RADH 46
  130 D2=D1-RR                                                          RADH 47
      L1= SQRT(RR**2-D2**2)                                             RADH 48
      THETA=2.0*ATAN2(L1,D2)                                            RADH 49
      S=RR*THETA                                                        RADH 50
      S= 2.0*3.14159*RR-S                                               RADH 51
      RADH=AA/S                                                         RADH 52
      RETURN                                                            RADH 53
C     NO CALCULATIONS FOR NON CONDUITS                                  RADH 54
  200 RADH=0.0                                                          RADH 55
      RETURN                                                            RADH 56
C     RECTANGULAR PIPE                                                  RADH 57
  300 XL=GEOM2(M)                                                       RADH 58
      DIAM=GEOM1(M)                                                     RADH 59
      RADH= AA/(XL+2.0*(AA/AF)*DIAM)                                    RADH 60
      RETURN                                                            RADH 61
C     HERE IF NO FLOW IN PIPE                                           RADH 62
  330 RADH=0.0                                                          RADH 63
      RETURN                                                            RADH 64
C     ASSUME EQUIVALENT CIRCULAR PIPE FOR ODD SHAPES                    RADH 65
  400 DIAM=SQRT(4.0*AF/3.1417)                                          RADH 66
      GO TO 105                                                         RADH 67
C     HYDRAULIC RADIUS FOR MODIFIED BASKET HANDLE CONDUIT.              RADH 68
  500 DD = (GEOM1(M)+GEOM2(M)/2.0)*DEPTH(AA/AFULL(M))                   RADH 69
      IF (DD.GT.GEOM1(M)) GO TO 505                                     RADH 70
      RADH = AA/(GEOM2(M)+2.0*DD)                                       RADH 71
      RETURN                                                            RADH 72
  505 CATHY = DD-GEOM1(M)                                               RADH 73
      THETA = ARSIN(2.0*CATHY/GEOM2(M))                                 RADH 74
      PER = 2.0*GEOM1(M)+GEOM2(M)*(1.0+THETA)                           RADH 75
      RADH = AA/PER                                                     RADH 76
      RETURN                                                            RADH 77
C     HYDRAULIC RADIUS FOR RECTANGULAR, TRIANGULAR BOTTOM.              RADH 78
  520 DD = GEOM1(M)*DEPTH(AA/AFULL(M))                                  RADH 79
      IF (DD.GT.GEOM3(M)) GO TO 525                                     RADH 80
      PER = DD/P5(M)                                                    RADH 81
      RADH = AA/PER                                                     RADH 82
      RETURN                                                            RADH 83
  525 CATHY = DD-GEOM3(M)                                               RADH 84
      PER = 2.0*CATHY+GEOM3(M)/P5(M)                                    RADH 85
      RADH = AA/PER                                                     RADH 86
      RETURN                                                            RADH 87
C     HYDRAULIC RADIUS FOR RECTANGULAR, ROUND BOTTOM.                   RADH 88
  540 IF (AA.GT.P6(M)) GO TO 545                                        RADH 89
      DIAM = 2.0*GEOM3(M)                                               RADH 90
      AF = 3.141597*GEOM3(M)*GEOM3(M)                                   RADH 91
      GO TO 105                                                         RADH 92
  545 CATHY = AA-P6(M)                                                  RADH 93
      PER = 2.0*CATHY/GEOM2(M)+GEOM3(M)*P5(M)                           RADH 94
      RADH = AA/PER                                                     RADH 95
      RETURN                                                            RADH 96
      END                                                               RADH 97
