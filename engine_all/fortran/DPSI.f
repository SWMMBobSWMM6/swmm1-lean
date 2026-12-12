      FUNCTION DPSI(ALPHA)                                              DPSI  1
C     FINDS DERIVATIVE OF FUNCTIONAL Q-A CURVE GIVEN A/AFULL (ALPHA).   DPSI  2
C*****NOTE, FOR NT=2,10,11,12, SUB PSI MUST HAVE BEEN CALLED PRIOR TO   DPSI  3
C     DPSI.                                                             DPSI  4
C     THIS WILL ALWAYS BE THE CASE IF DPSI IS CALLED ONLY FROM NEWTON.  DPSI  5
      COMMON /PSIDPS/ AA,AB,D1,D2,AAA,CATH,ALF,I,R                      DPSI  6
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         DPSI  7
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            DPSI  8
     2              DNORM(15,51),AFACT(15),RFACT(15)                    DPSI  9
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      DPSI 10
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     DPSI 11
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   DPSI 12
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  DPSI 13
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           DPSI 14
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    DPSI 15
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    DPSI 16
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              DPSI 17
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       DPSI 18
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               DPSI 19
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     DPSI 20X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),DPSI 21
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),DPSI 22
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   DPSI 23X
     *  DUMSTR(11),DUMDEP(11),                                          DPSI 24
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  DPSI 25
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      DPSI 26X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               DPSI 27
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 DPSI 28
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  DPSI 29
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   DPSI 30
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        DPSI 31X
      NT = NTYPE(M)                                                     DPSI 32
      IF(NT.EQ.2) GO TO 30                                              DPSI 33
      IF (NT.EQ.10) GO TO 100                                           DPSI 34
      IF (NT.EQ.11) GO TO 110                                           DPSI 35
      IF (NT.EQ.12) GO TO 120                                           DPSI 36
C     INCLUDE TABULAR DPSI CALC. IN CASE DPSI IS CALLED BY KLASS=2      DPSI 37
C     CONDUIT.                                                          DPSI 38
      MMM = MM(NT)                                                      DPSI 39
      DALPHA = ANORM(NT,2)-ANORM(NT,1)                                  DPSI 40
      I = ALPHA/DALPHA+1.0                                              DPSI 41
      IF (I.EQ.MMM) I=I-1                                               DPSI 42
      DPSI = (QNORM(NT,I+1)-QNORM(NT,I))/(ANORM(NT,I+1)-ANORM(NT,I))    DPSI 43
      RETURN                                                            DPSI 44
C     SPECIAL FUNCTIONAL FORM FOR RECTANGULAR CONDUITS.                 DPSI 45
   30 CONTINUE                                                          DPSI 46
      IF(ALPHA.LE.0.0) GO TO 45                                         DPSI 47
      IF (ALPHA.GT.ALFMAX(NT)) GO TO 35                                 DPSI 48
      IF (ALPHA.LT.0.0001) GO TO 40                                     DPSI 49
      DPSI = CATH*(P6(M)*ALPHA/AAA+1.666667)                            DPSI 50
      RETURN                                                            DPSI 51
   35 DPSI = (1.0-P4(M))/(1.0-ALFMAX(NT))                               DPSI 52
      RETURN                                                            DPSI 53
   40 IF (ALPHA.LE.1.0E-30) GO TO 45                                    DPSI 54
      DPSI = 1.666667*(ALPHA*P7(M))**0.6666667                          DPSI 55X
      RETURN                                                            DPSI 56
   45 DPSI = 1.0E-30                                                    DPSI 57
      RETURN                                                            DPSI 58
C     FUNCTIONAL FORM FOR MODIFIED BASKET-HANDLE.                       DPSI 59
  100 IF (ALPHA.EQ.0.0) GO TO 45                                        DPSI 60
      IF (AA.GT.GEOM3(M)) GO TO 105                                     DPSI 61
      IF (ALF.LT.0.0001) GO TO 103                                      DPSI 62
      DPSI = CATH*(-1.333333*R*ALF/AAA+1.666667)*AFULL(M)/GEOM3(M)      DPSI 63X
      RETURN                                                            DPSI 64
  103 DPSI = P6(M)*1.666667*(ALF*P7(M))**0.6666667*AFULL(M)/GEOM3(M)    DPSI 65X
      RETURN                                                            DPSI 66
  105 DPSI = (PSI(ALPHA+0.0005)-PSI(ALPHA-0.0005))/0.01                 DPSI 67
      RETURN                                                            DPSI 68
C     FUNCTIONAL FORM FOR RECTANGULAR, TRIANGULAR BOTTOM.               DPSI 69
  110 IF (ALPHA.EQ.0.0) GO TO 45                                        DPSI 70
      IF (AA.GT.AB) GO TO 115                                           DPSI 71
      DPSI = P7(M)*1.333333*ALPHA**0.3333333                            DPSI 72
      RETURN                                                            DPSI 73
  115 IF (ALPHA.GT.ALFMAX(NT)) GO TO 35                                 DPSI 74
      DPSI=CATH*(-0.6666667*ALPHA/AAA*(2.0*GEOM1(M)-GEOM3(M))+1.666667) DPSI 75
      RETURN                                                            DPSI 76
C     FUNCTIONAL FORM FOR RECTANGULAR, ROUND BOTTOM.                    DPSI 77
  120 IF (ALPHA.EQ.0.0) GO TO 45                                        DPSI 78
      IF (AA.GT.P6(M)) GO TO 125                                        DPSI 79
      DPSI = (QNORM(1,I+1)-QNORM(1,I))/0.02*P7(M)                       DPSI 80
      RETURN                                                            DPSI 81
  125 IF (ALPHA.GT.ALFMAX(NT)) GO TO 35                                 DPSI 82
      DPSI = CATH*(1.666667-1.333333*AFULL(M)/GEOM2(M)/D2)              DPSI 83
      RETURN                                                            DPSI 84
      END                                                               DPSI 85
