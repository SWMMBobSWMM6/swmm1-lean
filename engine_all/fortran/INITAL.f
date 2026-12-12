      SUBROUTINE INITAL                                                 INIT  1
C     ROUTINE INITIALIZES FLOWS, AREAS, AND CONCENTRATIONS TO VALUES    INIT  2
C        CORRESPONDING TO DRY WEATHER FLOW PLUS INFILTRATION.           INIT  3
C     WHEN THERE ARE NO INITIAL VALUES OF DWF OR INFIL, VALUES REMAIN 0.INIT  4
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         INIT  5
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            INIT  6
     2              DNORM(15,51),AFACT(15),RFACT(15)                    INIT  7
      COMMON/DRWF/ DVDWF(7),DVBOD(7),DVSS(7),HVDWF(24),HVBOD(24),       INIT  8
     1             HVSS(24),HVCOLI(24),KTNUM,KDAY,KHOUR,KMINS           INIT  9
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      INIT 10
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     INIT 11
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   INIT 12
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  INIT 13
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           INIT 14
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    INIT 15
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    INIT 16
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              INIT 17
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       INIT 18
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               INIT 19
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     INIT 20X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),INIT 21
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),INIT 22
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   INIT 23X
     *  DUMSTR(11),DUMDEP(11),                                          INIT 24
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  INIT 25
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      INIT 26X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               INIT 27
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 INIT 28
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  INIT 29
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   INIT 30
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        INIT 31X
      DIMENSION SUM2(6),QO(160),QI(160),QO1(160),QO2(160)               INIT 32
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    INIT 33
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     INIT 34
      WRITE (6,900)                                                     INIT 35
      WRITE (6,902)                                                     INIT 36
      DO 100 I=1,NE                                                     INIT 37
      M = JR(I)                                                         INIT 38
C     SUM UPSTREAM FLOWS AND POLLUTANT INFLOWS.                         INIT 39
      SUM1 = 0.0                                                        INIT 40
      DO 10 K=1,NPOLL                                                   INIT 41
   10 SUM2(K) = 0.0                                                     INIT 42
      DO 20 J=1,3                                                       INIT 43
      L=INUE(M,J)                                                       INIT 44
      NTU=NTYPE(L)                                                      INIT 45
      IF(NTU.LE.17.OR.NTU.GE.23) GO TO 18                               INIT 46
      KK=GEOM3(L)                                                       INIT 47
      QQ=QO2(L)                                                         INIT 48
      IF(NOE(M).EQ.KK)QQ=QO1(L)                                         INIT 49
      GO TO 19                                                          INIT 50
   18 QQ = Q(L,2,1)*BARREL(L)                                           INIT 51
   19 SUM1=SUM1+QQ                                                      INIT 52
      DO 20 K=1,NPOLL                                                   INIT 53
   20 SUM2(K)=SUM2(K)+CPOLL(L,2,1,K)*QQ                                 INIT 54
      SUM1 = SUM1+QINFIL(M)+QDWF(M)*DVDWF(KDAY)*HVDWF(KHOUR)            INIT 55
      Q(M,1,1) = SUM1/BARREL(M)                                         INIT 56
      Q(M,2,1) = Q(M,1,1)                                               INIT 57
      IF(Q(M,1,1).LT.0.0) Q(M,1,1)=0.0                                  INIT 58
      IF(Q(M,2,1).LT.0.0) Q(M,2,1) =0.0                                 INIT 59
      IF (SUM1.EQ.0.0) GO TO 40                                         INIT 60
      DO 30 K=1,NPOLL                                                   INIT 61
      IF(K.EQ.1) SUM2(K)=SUM2(K)+WDWF(M,K)*DVBOD(KDAY)*HVBOD(KHOUR)*    INIT 62
     *DVDWF(KDAY)*HVDWF(KHOUR)                                          INIT 63
      IF(K.EQ.2) SUM2(K)=SUM2(K)+WDWF(M,K)*DVSS(KDAY)*HVSS(KHOUR)*      INIT 64
     *DVDWF(KDAY)*HVDWF(KHOUR)                                          INIT 65
      IF (K.EQ.3) SUM2(K)=SUM2(K)+WDWF(M,K)*1.0*HVCOLI(KHOUR)*DVDWF(KDAYINIT 66
     *)*HVDWF(KHOUR)                                                    INIT 67
      CPOLL(M,1,1,K) = SUM2(K)/SUM1                                     INIT 68
   30 CPOLL(M,2,1,K) = CPOLL(M,1,1,K)                                   INIT 69
   40 NT = NTYPE(M)                                                     INIT 70
      IF (NT.EQ.22) GO TO 44                                            INIT 71
      IF(NT.LT.18.OR.NT.GT.22) GO TO 45                                 INIT 72
C     ASSUME ALL DWF IS NON-DIVERTED IN A FLOW DIVIDER TYPE ELEMENT.    INIT 73
      QO1(M)=SUM1                                                       INIT 74
      QO2(M)=0.0                                                        INIT 75
      GO TO 45                                                          INIT 76
   44 QO1(M) = 0.0                                                      INIT 77
      QO2(M) = SUM1                                                     INIT 78
   45 IF (KLASS(NT).EQ.3) GO TO 100                                     INIT 79
C     DETERMINE INITIAL FLOW AREA FOR CONDUITS.                         INIT 80
      PS = Q(M,1,1)/QFULL(M)                                            INIT 81
      CALL FINDA(PS,A(M,1,1))                                           INIT 82
      A(M,2,1) = A(M,1,1)                                               INIT 83
  100 WRITE (6,901) NOE(M),NT,SUM1,A(M,1,1),(CPOLL(M,1,1,K),K=1,NPOLL)  INIT 84
  900 FORMAT ('1ELEMENT FLOWS, AREAS, AND CONCENTRATIONS ARE INITIALIZEDINIT 85
     1 TO DRY WEATHER FLOW AND INFILTRATION VALUES.')                   INIT 86
  901 FORMAT(I6,I8,2F8.3,2F8.4,3X,1PE8.2,0P3F11.4)                      INIT 87
  902 FORMAT (' ELE.NO.  TYPE  FLOW    AREA   CONC1   CONC2      CONC3  INIT 88
     1    CONC4      CONC5      CONC6')                                 INIT 89
      RETURN                                                            INIT 90
      END                                                               INIT 91
