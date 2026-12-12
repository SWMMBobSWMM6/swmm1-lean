      SUBROUTINE TSROUT                                                 TSRO  1
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         TSRO  2
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            TSRO  3
     2              DNORM(15,51),AFACT(15),RFACT(15)                    TSRO  4
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      TSRO  5X
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     TSRO  6
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   TSRO  7
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  TSRO  8
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           TSRO  9
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    TSRO 10
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    TSRO 11X
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              TSRO 12
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       TSRO 13X
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               TSRO 14
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     TSRO 15X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),TSRO 16
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),TSRO 17
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   TSRO 18X
     *  DUMSTR(11),DUMDEP(11),                                          TSRO 19
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  TSRO 20
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      TSRO 21X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               TSRO 22
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 TSRO 23
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  TSRO 24
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   TSRO 25
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        TSRO 26X
C                                                                       TSRO 27X
      DIMENSION    DUMTRM(11),DUMAO2(11)                                TSRO 28
      DIMENSION QO1(150),QO2(150)                                       TSRO 29
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    TSRO 30
C                                                                       TSRO 31
C                                                                       TSRO 32
C                           ONLY WORKS FOR ONE UNIT (KSTOR) AT A TIME   TSRO 33
C                   INPUTS ARE  DT, QINST, KSTOR, KTSTEP, STORO( 2),    TSRO 34
C                               QOUTO( 2), ATERM( 2,11), AO2DT2( 2,11)  TSRO 35
C                   OUTPUTS ARE QOUST, STORE(100)                       TSRO 36
C                   NOTE..  ALL FLOWS ARE IN CFS.                       TSRO 37
C                                                                       TSRO 38
      IF (KTSTEP .GT. 1)  GO TO 1000                                    TSRO 39
C                                                                       TSRO 40
C                   INITIALISE                                          TSRO 41
C                                                                       TSRO 42
        QINSTL(KSTOR) = 0.0                                             TSRO 43
        QOUSTL(KSTOR) = QOUTO(KSTOR)                                    TSRO 44
        STORL(KSTOR)  = STORO(KSTOR)                                    TSRO 45
        DT2    = DT/2.0                                                 TSRO 46
C                                                                       TSRO 47
 1000   TERM   = (QINSTL(KSTOR) + QINST)*DT2 - (QOUSTL(KSTOR)*DT2       TSRO 48
     *           - STORL(KSTOR))                                        TSRO 49
      IF (TERM .GE. 0.0)  GO TO 2000                                    TSRO 50
      WRITE(6,601)  TERM, KTSTEP                                        TSRO 51
  601 FORMAT(' ', '** RESET TERM =', F12.5, ' TO ZERO  ', I10)          TSRO 52
        TERM   = 0.0                                                    TSRO 53
C                                                                       TSRO 54
C                   FIND 'O2DT2' CORRESPONDING TO 'TERM' ABOVE,         TSRO 55
C                   BY LINEAR  INTRPOLATION.                            TSRO 56
C                                                                       TSRO 57
 2000 DO 2050  II=1,11                                                  TSRO 58
        DUMTRM(II) = ATERM(KSTOR,II)                                    TSRO 59
 2050   DUMAO2(II) = AO2DT2(KSTOR,II)                                   TSRO 60
C                                                                       TSRO 61
      CALL TINTRP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)                    TSRO 62
C                                                                       TSRO 63
      IF  (KFLAG .NE. 0)  GO TO 901                                     TSRO 64
        STOR  = TERM - O2DT2                                            TSRO 65
        QOUST = O2DT2/DT2                                               TSRO 66
CC    WRITE(6,61)                                                       TSRO 67
      IF (ISTOUT(KSTOR).NE.9) GO TO 2200                                TSRO 68
C                                                                       TSRO 69
C                   COMPUTE OUTFLOW THROUGH ORIFICE.                    TSRO 70
C                                                                       TSRO 71
      DO 2100 II=1,11                                                   TSRO 72
 2100 DUMAO2(II) = OUT1(KSTOR,II)                                       TSRO 73
      CALL TINTRP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)                    TSRO 74
      IF (KFLAG.NE.0) GO TO 901                                         TSRO 75
      QO1(M) = O2DT2/DT2                                                TSRO 76
      QO2(M) = QOUST-QO1(M)                                             TSRO 77
C                                                                       TSRO 78
C                   INITIALISE FOR NEXT TIME-STEP                       TSRO 79
C                                                                       TSRO 80
 2200 QINSTL(KSTOR) = QINST                                             TSRO 81
        QOUSTL(KSTOR) = QOUST                                           TSRO 82
        STORL(KSTOR)  = STOR                                            TSRO 83
      GO TO 9999                                                        TSRO 84
C                                                                       TSRO 85
C---------          ERROR MESSAGES                                      TSRO 86
C                                                                       TSRO 87
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     TSRO 88
      WRITE(6,691)                                                      TSRO 89
  691 FORMAT('0 *** TERMINATE - INPUT TO TINTRP PROCEDURE IS LESS THAN LTSRO 90
     *OWEST VALUE ON CURVE (IN SUBRT. ROUTE)')                          TSRO 91
      STOP                                                              TSRO 92
C                                                                       TSRO 93
  902 WRITE(6,692)                                                      TSRO 94
  692 FORMAT('0 *** TERMINATE - INPUT TO TINTRP PROCEDURE IS GREATER THATSRO 95
     *N LARGEST VALUE ON CURVE (IN SUBRT. ROUTE)')                      TSRO 96
      STOP                                                              TSRO 97
C                                                                       TSRO 98
 9999 RETURN                                                            TSRO 99
      END                                                               TSRO100
C=======================================================================TSRO101
