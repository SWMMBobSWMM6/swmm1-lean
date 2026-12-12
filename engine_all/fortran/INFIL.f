      SUBROUTINE INFIL                                                  INFI  1
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         INFI  2
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            INFI  3
     2              DNORM(15,51),AFACT(15),RFACT(15)                    INFI  4
      COMMON/NAMES/ NAME(4,25),GNO,YES,BLANK                            INFI  5
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      INFI  6
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     INFI  7
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   INFI  8
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  INFI  9
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           INFI 10
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    INFI 11
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    INFI 12
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              INFI 13
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       INFI 14
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               INFI 15
C     SUBROUTINE TO ESTIMATE AND ALLOCATE SEWER INFILTRATION            INFI 16
      DIMENSION NDD(12),NDXDAY(380)                                     INFI 17
      READ(5,500) DINFIL,GINFIL,RINFIL                                  INFI 18
      READ(5,501) NDYUD,RSMAX,ULEN                                      INFI 23X
   15 READ(5,510) (NDD(I),I=1,12)                                       INFI 25X
      SINFIL=0.0                                                        INFI 19
      IF(GINFIL)10,10,50                                                INFI 20
   10 SUMINF=DINFIL+RINFIL                                              INFI 21
      IF(SUMINF.EQ.0.0)WRITE(6,600)                                     INFI 22
      IF(RSMAX.LE.0.0) GO TO 200                                        INFI 24
      MFREZ=0                                                           INFI 26
      MLTBE=0                                                           INFI 27
      MLTEN=0                                                           INFI 28
C     PLACE MONTHLY VALUES AT MIDDLE OF MONTH                           INFI 29
      II=0                                                              INFI 30
      DO 100 I=1,12                                                     INFI 31
      NDDAY=II+15                                                       INFI 32
      NDXDAY(NDDAY)=NDD(I)                                              INFI 33
      II=II+30                                                          INFI 34
  100 CONTINUE                                                          INFI 35
C     INTERPOLATE FOR FIRST AND LAST 15 DAYS OF 'YEAR'                  INFI 36
      NX=345                                                            INFI 37
      NY1=NDXDAY(345)                                                   INFI 38
      NY2=NDXDAY(15)                                                    INFI 39
      NX1=345                                                           INFI 40
      NX2=375                                                           INFI 41
      DO 110 I=1,30                                                     INFI 42
      NX=NX+1                                                           INFI 43
      NY=((NY2-NY1)*(NX-NX1))/30 + NY1                                  INFI 44
      NDXDAY(NX)=NY                                                     INFI 45
  110 CONTINUE                                                          INFI 46
C     CONVERT LAST 15 DAYS TO FIRST 15                                  INFI 47
      NX=360                                                            INFI 48
      DO 120 I=1,15                                                     INFI 49
      NX=NX+1                                                           INFI 50
      NDXDAY(I)=NDXDAY(NX)                                              INFI 51
  120 CONTINUE                                                          INFI 52
C     INTERPOLATE FROM NDDAY=16 THRU NDDAY=344                          INFI 53
      K=1                                                               INFI 54
      NX=16                                                             INFI 55
      NX1=15                                                            INFI 56
      NX2=45                                                            INFI 57
  130 NY1=NDXDAY(NX1)                                                   INFI 58
      NY2=NDXDAY(NX2)                                                   INFI 59
      NY=((NY2-NY1)*(NX-NX1))/30 +NY1                                   INFI 60
      NDXDAY(NX)=NY                                                     INFI 61
      K=K+1                                                             INFI 62
      NX=NX+1                                                           INFI 63
      IF(K.LE.30) GO TO 130                                             INFI 64
      NX1=NX1+30                                                        INFI 65
      NX2=NX2+30                                                        INFI 66
      K=1                                                               INFI 67
      IF(NX2.LE.345) GO TO 130                                          INFI 68
C     DETERMINE BEGINNING OF FREEZING PERIOD(MFREZ)                     INFI 69
      DO 150 I=1,360                                                    INFI 70
      IF(NDXDAY(I).GT.750) GO TO 160                                    INFI 71
  150 CONTINUE                                                          INFI 72
  160 MFREZ=I                                                           INFI 73
C     IF STORM DAY IS PRIOR TO FREEZING, SET SINFIL=0.0                 INFI 74
      IF(NDYUD.LE.MFREZ) GO TO 200                                      INFI 75
C     STORM OCCURED AFTER FREEZING BEGAN                                INFI 76
      NTOT=0                                                            INFI 77
      DO 170 I=MFREZ,360                                                INFI 78
      IF(NDXDAY(I).LE.750) GO TO 175                                    INFI 79
  170 NTOT=NTOT+(NDXDAY(I)-750)                                         INFI 80
  175 NAREA1=NTOT                                                       INFI 81
      MLTBE=I                                                           INFI 82
      NTOT=0                                                            INFI 83
      IF(NDYUD.LT.MLTBE) GO TO 200                                      INFI 84
      DO 180 I=MLTBE,360                                                INFI 85
      NTOT=NTOT+(750-NDXDAY(I))                                         INFI 86
      IF(NTOT.GE.NAREA1) GO TO 185                                      INFI 87
  180 CONTINUE                                                          INFI 88
C     IF EQUAL AREA NOT REACHED SET MLTEN=360                           INFI 89
  185 MLTEN=I                                                           INFI 90
      IF(NDYUD.GE.MLTEN) GO TO 200                                      INFI 91
C     CALCULATE SINFIL                                                  INFI 92
      XMLTBE=FLOAT(MLTBE)                                               INFI 93
      XNDYUD=FLOAT(NDYUD)                                               INFI 94
      XMLTEN=FLOAT(MLTEN)                                               INFI 95
      XXARG= ((XNDYUD-XMLTBE)/(XMLTEN-XMLTBE))*3.1416                   INFI 96
      SINFIL=RSMAX*SIN(XXARG)                                           INFI 97
      GO TO 40                                                          INFI 98
  200 SINFIL=0.0                                                        INFI 99
   40 QINF=RINFIL+SINFIL+DINFIL                                         INFI100
      GO TO 60                                                          INFI101
   50 QINF=GINFIL                                                       INFI102
   60 CONTINUE                                                          INFI103
      OPINF=0.0                                                         INFI104
      IF(ULEN.LE.0.0)ULEN=6.0                                           INFI105
      ATERM=SQRT(4.0*3.1416)/ULEN                                       INFI106
      OPNFIL=0.0                                                        INFI107
      DO 70 K=1,NE                                                      INFI108
      M=JR(K)                                                           INFI109
      NT=NTYPE(M)                                                       INFI110
      IF(KLASS(NT).GT.2)GO TO 70                                        INFI111
      OPINF=ATERM*SQRT(AFULL(M))*DIST(M)+OPINF                          INFI112
   70 CONTINUE                                                          INFI113
      WRITE(6,615)                                                      INFI114
      WRITE(6,620)DINFIL,GINFIL,SINFIL,RINFIL                           INFI115
      WRITE(6,630)                                                      INFI116
      DO 80 K=1,NE                                                      INFI117
      M=JR(K)                                                           INFI118
      NT=NTYPE(M)                                                       INFI119
      IF(KLASS(NT).GT.2)GO TO 80                                        INFI120
      OPNFIL=ATERM*SQRT(AFULL(M))*DIST(M)                               INFI121
      OP=OPNFIL/OPINF                                                   INFI122
      QINFIL(M)=QINF*OP/448.8                                           INFI123
      WRITE(6,640)NOE(M),QINFIL(M),OP                                   INFI124
   80 CONTINUE                                                          INFI125
  500 FORMAT(10F8.1)                                                    INFI126
  501 FORMAT(I5,6F8.1)                                                  INFI127
  510 FORMAT(16I5)                                                      INFI128
  600 FORMAT('1 NO FLOW ESTIMATES FOR DINFIL OR RINFIL WERE INCLUDED'//)INFI129
  615 FORMAT('0',20X,'TOTAL AREA INFILTRATION(IN GPM) DUE TO:'//,       INFI130
     110X,'BASE FLOW',5X,'GROUND WATER',11X,'MELT    ',5X,'  RAIN'//)   INFI131
  620 FORMAT(10X,F10.4,5X,F10.4,9X,F10.4,9X,F10.4,//)                   INFI132
  630 FORMAT('0',20X,'APPORTIONED INFILTRATION'//,10X,'ELEMENT NO.',5X, INFI133
     1'QINFIL(CFS)',15X,'OPNFIL'//)                                     INFI134
  640 FORMAT(' ',10X,I5,12X,F10.3,11X,F8.4)                             INFI135
  660 FORMAT(' ',2I5)                                                   INFI136
      RETURN                                                            INFI137
      END                                                               INFI138
