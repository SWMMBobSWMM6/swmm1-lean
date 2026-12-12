      SUBROUTINE QUAL(DUMY2,DUMY3,DUMY4,DUMY5)                          QUAL  1
C     ROUTING SUBPROGRAM FOR POLLUTANTS MOVING THROUGH SEWER ELEMENTS   QUAL  2
C     COMPLETE MIXING ASSUMED IN ALL ELEMENTS SURFACE AND SUB-          QUAL  3
C     SURFACE INPUTS(PIPEFLOW,GROUNDWATER,SEWAGE, AND CATCHBASIN OUTFLOWQUAL  4
C      MIXING VOLUME IS THE DIFFERENTIATING FACTOR THAT AFFECTS QUALITY QUAL  5
C     CHANGE FROM ONE ELEMENT TO THE NEXT                               QUAL  6
      DIMENSION SURGE1(160),SURGE2(160),WELL1(160),WELL2(160)           QUAL  7
     1,QO(160),QI(160),QO1(160),QO2(160),PUMP(160)                      QUAL  8
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         QUAL  9
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            QUAL 10
     2              DNORM(15,51),AFACT(15),RFACT(15)                    QUAL 11
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      QUAL 12
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     QUAL 13
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   QUAL 14
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  QUAL 15
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           QUAL 16
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    QUAL 17
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    QUAL 18
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              QUAL 19
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       QUAL 20
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               QUAL 21
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     QUAL 22X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),QUAL 23
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),QUAL 24
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   QUAL 25X
     *  DUMSTR(11),DUMDEP(11),                                          QUAL 26
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  QUAL 27
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      QUAL 28X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               QUAL 29
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 QUAL 30
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  QUAL 31
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   QUAL 32
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        QUAL 33X
      EQUIVALENCE (PUMP(1),DIST(1)),(SURGE1(1),P1(1)),(SURGE2(1),P2(1)) QUAL 34
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    QUAL 35
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     QUAL 36
      EQUIVALENCE (WELL1(1),SLOPE(1)),(WELL2(1),ROUGH(1))               QUAL 37
      REAL KVAL                                                         QUAL 38
      P3=2./DT                                                          QUAL 39
      NT=NTYPE(M)                                                       QUAL 40
      GO TO(110,110,110,110,110,110,110,110,110,110,110,110,            QUAL 41
     1 110,110,110,120,130,120,120,120,120,120,150), NT                 QUAL 42
C     PIPE***MIXING VOLUME FOUND BY AVERAGING UPSTREAM AND DOWNSTREAM   QUAL 43
C     FLOW AREAS AND BY MULTIPLYING BY LENGTH OF PIPE                   QUAL 44
  110 VOL1=DIST(M)*(A(M,1,1)+A(M,2,1))/2.0*BARREL(M)                    QUAL 45
      VOL2=DIST(M)*(A(M,1,2)+A(M,2,2))/2.0*BARREL(M)                    QUAL 46
      AREAF=(A(M,1,2)+A(M,2,2))/2.                                      QUAL 47
      RHYD=RADH(AREAF)                                                  QUAL 48
      GO TO 160                                                         QUAL 49
C     MANHOLE***MIXING VOLUME IS VOLUME CURRENTLY STORED AS SURCHARGING QUAL 50
  120 VOL1=SURGE1(M)                                                    QUAL 51
      VOL2=SURGE2(M)                                                    QUAL 52
      SURGE1(M)=SURGE2(M)                                               QUAL 53
      GO TO 160                                                         QUAL 54
C     LIFT STATION***MIXING VOLUME IS VOLUME CURRENTLY IN WET WELL      QUAL 55
  130 VOL1=WELL1(M)                                                     QUAL 56
      VOL2=WELL2(M)                                                     QUAL 57
      WELL1(M)= WELL2(M)                                                QUAL 58
      GO TO 160                                                         QUAL 59
C     ME FLOW CONTROL STRUCTURES***MIXING VOLUMES INITIALLY ZERO        QUAL 60
  150 VOL1=0.0                                                          QUAL 61
      VOL2=0.0                                                          QUAL 62
C     QUALITY CONCENTRATIONS(LBS PER CU. FT.)***CPOLL(M,1,2)            QUAL 63
C     POUNDS POLLUTANT IN SEWAGE                                        QUAL 64
  160 DO 172 IP=1, NPOLL                                                QUAL 65
      TOTAL1=0.0                                                        QUAL 66
      DO 170 JP=1,3                                                     QUAL 67
      NNEED=INUE(M,JP)                                                  QUAL 68
      NTU=NTYPE(NNEED)                                                  QUAL 69
      IF(NTU.LE.17.OR.NTU.GE.23)GO TO 168                               QUAL 70
      KK=GEOM3(NNEED)                                                   QUAL 71
      QQ=QO2(NNEED)                                                     QUAL 72
      IF(NOE(M).EQ.KK)QQ=QO1(NNEED)                                     QUAL 73
      GO TO 170                                                         QUAL 74
  168 QQ=Q(NNEED,2,2)                                                   QUAL 75
  170 TOTAL1=TOTAL1+CPOLL(NNEED,2,2,IP)*QQ                              QUAL 76
      NNEED=IR(M)                                                       QUAL 77
      TOTAL3=PLUTO(NNEED,IP)                                            QUAL 78
      GO TO(210,220,240,230),IP                                         QUAL 79
C     PARAMETERS FOR B O D                                              QUAL 80
  210 TOTAL2= DUMY2                                                     QUAL 81
C     THE NUMBER 0.2314815E-5 = 0.2/(24.0*60.0*60.0)                    QUAL 82
      D1 = 0.2314815E-5                                                 QUAL 83
      D2=0.0                                                            QUAL 84
      S=0.0                                                             QUAL 85
      GO TO 250                                                         QUAL 86
C     PARAMETERS FOR S S                                                QUAL 87
  220 TOTAL2=DUMY3                                                      QUAL 88
      D1=0.0                                                            QUAL 89
      D2=0.0                                                            QUAL 90
      S=0.0                                                             QUAL 91
      IF(QI(M).LE.0.0) GO TO 250                                        QUAL 92
      IF(KLASS(NT).GT.2) GO TO 245                                      QUAL 93
      SPG=2.7                                                           QUAL 94
      KVAL=.056                                                         QUAL 95
C     DETERMINE CRITICAL DIAMETER OF SOLIDS FOR MOTION.                 QUAL 96
      CRITD=RHYD*SLOPE(M)/(KVAL*(SPG-1.0))                              QUAL 97
      CRITD=CRITD*304.8                                                 QUAL 98
      IF(CRITD.LE..59) PCT1=-1.2471*CRITD+1.0                           QUAL 99
      IF(CRITD.GT..59.AND.CRITD.LE.2.0) PCT1=-.1501*CRITD+.3527         QUAL100
      IF(CRITD.GT.2.0.AND.CRITD.LE.10.0) PCT1=-.00656*CRITD+.0656       QUAL101
      IF(CRITD.GT.10.0) PCT1=0.0                                        QUAL102
      IF(CRITD.LE.0.0) PCT1=1.0                                         QUAL103
      PCT2=PCT1                                                         QUAL104
      SCOUR(M)=SCOUR(M)+PCT2*(TOTAL1+TOTAL2+TOTAL3)*DT                  QUAL105
      TOTAL4=(1.-PCT2)*(TOTAL1+TOTAL2+TOTAL3)+(1.-PCT1)*SCOUR(M)/DT     QUAL106
      CPOLL(M,1,2,2)=TOTAL4/QI(M)                                       QUAL107
      SCOUR(M)=PCT1*SCOUR(M)                                            QUAL108
C     THE NUMBER 84.28 = 2.7*62.4/2.0                                   QUAL109
      ULIMIT=84.28*AFULL(M)*DIST(M)*BARREL(M)                           QUAL110
      IF(SCOUR(M).GT.ULIMIT) GO TO 300                                  QUAL111
      GO TO 250                                                         QUAL112
  300 CPOLL(M,1,2,2)=((SCOUR(M)-ULIMIT)/QI(M))/DT + CPOLL(M,1,2,2)      QUAL113
      SCOUR(M)=ULIMIT                                                   QUAL114
      GO TO 250                                                         QUAL115
C     PARAMETERS FOR D O                                                QUAL116
  230 TOTAL2=DUMY4                                                      QUAL117
C     THE NUMBER 0.2314815E-5 = 0.2/(24.0*60.0*60.0)                    QUAL118
C     THE NUMBER 0.3472222E-5 = 0.3/(24.0*60.0*60.0)                    QUAL119
C     THE NUMBER 0.4356716E-3 = 7.0*8.34/134000.0                       QUAL120
      D1 = 0.2314815E-5                                                 QUAL121
      D2 = 0.3472222E-5                                                 QUAL122
      S = 0.4356716E-3                                                  QUAL123
      GO TO 250                                                         QUAL124
C     PARAMETERS FOR NONSETTLABLE, CONSERVATIVE POLLUTANT, (COLIFORM)   QUAL125
  240 TOTAL2=DUMY5                                                      QUAL126
      D1=0.0                                                            QUAL127
      D2=0.0                                                            QUAL128
      S=0.0                                                             QUAL129
      GO TO 250                                                         QUAL130
  245 IF(Q(M,1,2).LE.0.0001) GO TO 171                                  QUAL131
      CPOLL(M,1,2,IP)=(TOTAL1+TOTAL2+TOTAL3)/Q(M,1,2)                   QUAL132
  250 CONTINUE                                                          QUAL133
C     CONCENTRATION OF INFLOW TO ELEMENT                                QUAL134
      IF(Q(M,1,2).LE.0.0001) GO TO 171                                  QUAL135
      IF(IP.NE.2) CPOLL(M,1,2,IP)=(TOTAL1+TOTAL2+TOTAL3)/Q(M,1,2)       QUAL136
C     CONCENTRATION OF OUTFLOW FROM ELEMENT                             QUAL137
  171 IF(Q(M,2,2).LE.0.0001) GO TO 172                                  QUAL138
      CPOLL(M,2,2,IP)=(CPOLL(M,2,1,IP)*(VOL1*(P3-D1-D2)-Q(M,2,1))+      QUAL139
     1CPOLL(M,1,1,IP)*Q(M,1,1)+CPOLL(M,1,2,IP)*Q(M,1,2)+D2*S*(VOL1      QUAL140
     2+VOL2))/(VOL2*(P3+D1+D2)+Q(M,2,2))                                QUAL141
      IF(CPOLL(M,2,2,IP).LE.0.0) CPOLL(M,2,2,IP) =0.0                   QUAL142
  172 CONTINUE                                                          QUAL143
      RETURN                                                            QUAL144
      END                                                               QUAL145
