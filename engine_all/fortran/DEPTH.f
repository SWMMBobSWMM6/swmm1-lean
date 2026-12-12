      FUNCTION DEPTH(ALPHA)                                             DEPT  1
C     COMPUTES NORMALIZED DEPTH IN CONDUIT GIVEN NORMALIZED AREA, ALPHA.DEPT  2
      DIMENSION QI(160),QO(160)                                         DEPT  3
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         DEPT  4
     1                 NN(25),MM(25),ANORM(15,51),QNORM(15,51),         DEPT  5
     2                 DNORM(15,51),AFACT(15),RFACT(15)                 DEPT  6
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      DEPT  7
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     DEPT  8
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   DEPT  9
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  DEPT 10
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           DEPT 11
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    DEPT 12
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    DEPT 13
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              DEPT 14
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       DEPT 15
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               DEPT 16
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     DEPT 17X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),DEPT 18
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),DEPT 19
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   DEPT 20X
     *  DUMSTR(11),DUMDEP(11),                                          DEPT 21
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  DEPT 22
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      DEPT 23X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               DEPT 24
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 DEPT 25
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  DEPT 26
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   DEPT 27
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        DEPT 28X
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     DEPT 29
      IF(ALPHA.EQ.0.0) GO TO 80                                         DEPT 30
      NT = NTYPE(M)                                                     DEPT 31
C     KDEPTH(NT) = 1 FOR CONDUIT WITH A FUNCTIONAL D-A RELATIONSHIP.    DEPT 32
C     KDEPTH(NT) = 2 FOR CONDUIT WITH A TABULAR D-A RELATIONSHIP.       DEPT 33
C     KDEPTH(NT) = 3 FOR ELEMENT OTHER THAN CONDUIT.                    DEPT 34
      IF (KDEPTH(NT).EQ.2) GO TO 50                                     DEPT 35
      IF (NT.EQ.2) GO TO 80                                             DEPT 36
      IF (NT.EQ.10) GO TO 100                                           DEPT 37
      IF (NT.EQ.11) GO TO 110                                           DEPT 38
      IF (NT.EQ.12) GO TO 120                                           DEPT 39
C     ROUTINE FOR TABULAR D-A CURVE.                                    DEPT 40
C     LINEAR  INTRPOLATION BETWEEN TABULAR POINTS IS USED.              DEPT 41
   50 DALPHA = ANORM(NT,2)-ANORM(NT,1)                                  DEPT 42
      I = ALPHA/DALPHA+1.0                                              DEPT 43
      DEPTH = DNORM(NT,I)+(ALPHA-ANORM(NT,I))/DALPHA*(DNORM(NT,I+1)-    DEPT 44
     1 DNORM(NT,I))                                                     DEPT 45
      RETURN                                                            DEPT 46
C     IN RECTANGULAR CONDUIT, NORMALIZED DEPTH EQUALS NORMALIZED AREA.  DEPT 47
   80 DEPTH = ALPHA                                                     DEPT 48
      RETURN                                                            DEPT 49
C     FUNCTIONAL FORM FOR MODIFIED BASKET-HANDLE.                       DEPT 50
  100 AA = ALPHA*AFULL(M)                                               DEPT 51
      IF (AA.GT.GEOM3(M)) GO TO 105                                     DEPT 52
      DEPTH = AA/GEOM2(M)/(GEOM1(M)+GEOM2(M)/2.0)                       DEPT 53
      RETURN                                                            DEPT 54
  105 ALF = (AA-GEOM3(M)+P5(M)/2.0)/P5(M)                               DEPT 55
      I = ALF/0.02+1.0                                                  DEPT 56
      DD = DNORM(1,I)+(ALF-ANORM(1,I))/0.02*(DNORM(1,I+1)-DNORM(1,I))   DEPT 57
      DEPTH = ((DD-0.5)*GEOM2(M)+GEOM1(M))/(GEOM1(M)+GEOM2(M)/2.0)      DEPT 58
      RETURN                                                            DEPT 59
C     FUNCTIONAL FORM FOR RECTANGULAR, TRIANGULAR BOTTOM.               DEPT 60
  110 AA = ALPHA*AFULL(M)                                               DEPT 61
      AB = GEOM3(M)*GEOM2(M)/2.0                                        DEPT 62
      IF (AA-AB) 111,113,115                                            DEPT 63
  111 DEPTH = GEOM3(M)/GEOM1(M)*SQRT(AA/AB)                             DEPT 64
      RETURN                                                            DEPT 65
  113 DEPTH = GEOM3(M)/GEOM1(M)                                         DEPT 66
      RETURN                                                            DEPT 67
  115 DEPTH = (GEOM3(M)+(AA-AB)/GEOM2(M))/GEOM1(M)                      DEPT 68
      RETURN                                                            DEPT 69
C     FUNCTIONAL FORM FOR RECTANGULAR, ROUND BOTTOM.                    DEPT 70
  120 AA = ALPHA*AFULL(M)                                               DEPT 71
      IF (AA.GT.P6(M)) GO TO 125                                        DEPT 72
      ALF = ALPHA*AFULL(M)/(3.1415965*GEOM3(M)*GEOM3(M))                DEPT 73
      I = ALF/0.02+1.0                                                  DEPT 74
      DEPTH = DNORM(1,I)+(DNORM(1,I+1)-DNORM(1,I))/0.02*(ALF-ANORM(1,I))DEPT 75
      DEPTH = DEPTH*2.0*GEOM3(M)/(P2(M)*DIST(M))                        DEPT 76
      RETURN                                                            DEPT 77
  125 DD = P2(M)*DIST(M)-GEOM1(M)                                       DEPT 78
      DEPTH = (DD+(AA-P6(M))/GEOM2(M))/(P2(M)*DIST(M))                  DEPT 79
      RETURN                                                            DEPT 80
      END                                                               DEPT 81
