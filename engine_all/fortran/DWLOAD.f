      SUBROUTINE DWLOAD(DWDAYS)                                         DWLO  1
C     THIS SUBROUTINE SETS UP INITIAL CONDITIONS OF SEDIMENTATION       DWLO  2
C     BASED UPON  'DWDAYS' OF DRY WEATHER FLOW PRIOR TO THE STORM       DWLO  3
      DIMENSION QI(160),QO(160),QO1(160),QO2(160)                       DWLO  4
      COMMON/DRWF/ DVDWF(7),DVBOD(7),DVSS(7),HVDWF(24),HVBOD(24),       DWLO  5
     1             HVSS(24),HVCOLI(24),KTNUM,KDAY,KHOUR,KMINS           DWLO  6
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         DWLO  7
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            DWLO  8
     2              DNORM(15,51),AFACT(15),RFACT(15)                    DWLO  9
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      DWLO 10
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     DWLO 11
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   DWLO 12
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  DWLO 13
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           DWLO 14
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    DWLO 15
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    DWLO 16
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              DWLO 17
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       DWLO 18
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               DWLO 19
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     DWLO 20X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),DWLO 21
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),DWLO 22
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   DWLO 23X
     *  DUMSTR(11),DUMDEP(11),                                          DWLO 24
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  DWLO 25
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      DWLO 26X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               DWLO 27
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 DWLO 28
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  DWLO 29
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   DWLO 30
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        DWLO 31X
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    DWLO 32
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     DWLO 33
      REAL KVAL                                                         DWLO 34
      DO 10 IK=1,NE                                                     DWLO 35
   10 SCOUR(IK)=0.0                                                     DWLO 36
C     BEGIN DO LOOP ON HOUR OF DAY                                      DWLO 37
      DO 200 KJ=1,24                                                    DWLO 38
C     MODEL DWF FOR AN HOUR                                             DWLO 39
C     START WITH EMPTY SEWER EACH HOUR(EXCEPT FOR ANY DEPOSITION FROM   DWLO 40
C     PREVIOUS HOUR                                                     DWLO 41
      DO 5 IK=1,NE                                                      DWLO 42
      Q(IK,1,1)=0.0                                                     DWLO 43
      Q(IK,2,1)=0.0                                                     DWLO 44
      CPOLL(IK,2,1,2)=0.0                                               DWLO 45
      CPOLL(IK,1,1,2)=0.0                                               DWLO 46
    5 CONTINUE                                                          DWLO 47
      DO 100 I=1,NE                                                     DWLO 48
      M=JR(I)                                                           DWLO 49
      SUM1=0.0                                                          DWLO 50
      SUM2=0.0                                                          DWLO 51
C     ADD UP UPSTREAM FLOWS AND CONVERT LOADS TO LBS/SEC                DWLO 52
      DO 20 J=1,3                                                       DWLO 53
      L=INUE(M,J)                                                       DWLO 54
      NTU=NTYPE(L)                                                      DWLO 55
      IF(NTU.LE.17.OR.NTU.GE.23) GO TO 18                               DWLO 56
      KK=GEOM3(L)                                                       DWLO 57
      QQ=QO2(L)                                                         DWLO 58
      IF(NOE(M).EQ.KK) QQ=QO1(L)                                        DWLO 59
      GO TO 19                                                          DWLO 60
   18 QQ=Q(L,2,1)*BARREL(L)                                             DWLO 61
   19 SUM1=SUM1+QQ                                                      DWLO 62
   20 SUM2=SUM2+CPOLL(L,2,1,2)*QQ                                       DWLO 63
C     ADD DWF AND INFILTRATION FOR THIS HOUR                            DWLO 64
      SUM1=SUM1+QDWF(M)*HVDWF(KJ)      + QINFIL(M)                      DWLO 65
      SUM2=SUM2+WDWF(M,2)*HVSS(KJ)*HVDWF(KJ)                            DWLO 66
      Q(M,1,1)=SUM1/BARREL(M)                                           DWLO 67
      Q(M,2,1)=Q(M,1,1)                                                 DWLO 68
C     CALCULATE LOADS IN LBS/CF                                         DWLO 69
      IF(SUM1.LE.0.0) GO TO 100                                         DWLO 70
      CPOLL(M,1,1,2)= SUM2/SUM1                                         DWLO 71
      CPOLL(M,2,1,2)=SUM2/SUM1                                          DWLO 72
      NT=NTYPE(M)                                                       DWLO 73
      IF (NT.EQ.22) GO TO 28                                            DWLO 74
      IF(NT.LT.18.OR.NT.GT.22) GO TO 30                                 DWLO 75
C     IN A FLOW DIVIDER TYPE ELEMENT, ASSUME ALL DWF IS NOT DIVERTED.   DWLO 76
      QO1(M)=SUM1                                                       DWLO 77
      QO2(M)=0.0                                                        DWLO 78
      GO TO 30                                                          DWLO 79
   28 QO1(M) = 0.0                                                      DWLO 80
      QO2(M) = SUM1                                                     DWLO 81
C     IF A NON-CONDUIT DO NOT CALCULATE ANY DEPOSITION                  DWLO 82
   30 IF(KLASS(NT).EQ.3) GO TO 100                                      DWLO 83
C     ASSUME UNIFORM AREA OF FLOW THROUGHOUT ELEMENT                    DWLO 84
      PS=Q(M,1,1)/QFULL(M)                                              DWLO 85
      CALL FINDA(PS,A(M,1,1))                                           DWLO 86
C     FIND HYDRAULIC RADIUS GIVEN THE FLOW AREA.                        DWLO 87
      AREAF=A(M,1,1)                                                    DWLO 88
      RHYD=RADH(AREAF)                                                  DWLO 89
C     DETERMINE AMOUNT OF DEPOSITION AND SCOUR                          DWLO 90
      SPG=2.7                                                           DWLO 91
      KVAL=.056                                                         DWLO 92
C     FIND THE CRITICAL DIAMETER FOR MOTION OF SOLIDS.                  DWLO 93
      CRITD=RHYD*SLOPE(M)/(KVAL*(SPG-1.0))                              DWLO 94
      CRITD=CRITD*304.8                                                 DWLO 95
      IF(CRITD.LE..59) PCT1=-1.2471*CRITD+1.0                           DWLO 96
      IF(CRITD.GT..59.AND.CRITD.LE.2.0) PCT1=-.1501*CRITD+.3527         DWLO 97
      IF(CRITD.GT.2.0.AND.CRITD.LE.10.0) PCT1=-.00656*CRITD+.0656       DWLO 98
      IF(CRITD.GT.10.0) PCT1=0.0                                        DWLO 99
      IF(CRITD.LE.0.0) PCT1=1.0                                         DWLO100
      PCT2=PCT1                                                         DWLO101
      SCOUR(M)=SCOUR(M)+PCT2*SUM2*3600.                                 DWLO102
      SUM3=(1.0-PCT2)*SUM2+(1.0-PCT1)*SCOUR(M)/3600.                    DWLO103
      CPOLL(M,1,1,2)= SUM3 /SUM1                                        DWLO104
      CPOLL(M,2,1,2)=CPOLL(M,1,1,2)                                     DWLO105
      SCOUR(M)=PCT1*SCOUR(M)                                            DWLO106
  100 CONTINUE                                                          DWLO107
  200 CONTINUE                                                          DWLO108
C     ASSUME SAME BED LOAD ACCUMULATION FOR EACH DWDAY                  DWLO109
      DO 210 I=1,NE                                                     DWLO110
      M=JR(I)                                                           DWLO111
      SCOUR(M)=DWDAYS*SCOUR(M)                                          DWLO112
C     SET UPPER LIMIT OF BED LOAD AS HALF OF PIPE VOLUME                DWLO113
C     THE NUMBER 84.28=2.7*62.4/2.0                                     DWLO114
      ULIMIT=84.28*AFULL(M)*DIST(M)*BARREL(M)                           DWLO115
      IF(SCOUR(M).GT.ULIMIT) SCOUR(M)=ULIMIT                            DWLO116
  210 CONTINUE                                                          DWLO117
C     PRINT OUT INITIAL DWLOAD CONDITIONS                               DWLO118
      WRITE(6,900) DWDAYS                                               DWLO119
      WRITE(6,910)                                                      DWLO120
      DO 220 I=1,NE                                                     DWLO121
      M=JR(I)                                                           DWLO122
      NT=NTYPE(M)                                                       DWLO123
      IF(KLASS(NT).GT.2) GO TO 220                                      DWLO124
      WRITE(6,920) NOE(M),SCOUR(M)                                      DWLO125
  220 CONTINUE                                                          DWLO126
  900 FORMAT('1',28X,'INITIAL BED OF SOLIDS (LBS) IN SEWER DUE TO'/,    DWLO127
     130X,F5.1,' DAYS OF DRY WEATHER PRIOR TO STORM '///)               DWLO128
  910 FORMAT(' ',31X,'ELEMENT',20X,'SOLIDS IN',/,32X,'NUMBER',23X,'BOTTODWLO129
     1M'/,62X,'(LBS)'///)                                               DWLO130
  920 FORMAT(' ',30X,I6,20X,F10.5)                                      DWLO131
      RETURN                                                            DWLO132
      END                                                               DWLO133
