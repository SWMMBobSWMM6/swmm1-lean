      SUBROUTINE FINDA(PS,AA)                                           FIND  1
C     CALCULATES THE FLOW AREA IN CONDUITS GIVEN THE FLOW RATE.         FIND  2
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         FIND  3
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            FIND  4
     2              DNORM(15,51),AFACT(15),RFACT(15)                    FIND  5
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      FIND  6
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     FIND  7
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   FIND  8
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  FIND  9
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           FIND 10
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    FIND 11
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    FIND 12
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              FIND 13
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       FIND 14
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               FIND 15
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     FIND 16X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),FIND 17
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),FIND 18
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   FIND 19X
     *  DUMSTR(11),DUMDEP(11),                                          FIND 20
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  FIND 21
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      FIND 22X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               FIND 23
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 FIND 24
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  FIND 25
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   FIND 26
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        FIND 27X
      AA = 0.0                                                          FIND 28
      IF (PS.EQ.0.0) RETURN                                             FIND 29
      NT = NTYPE(M)                                                     FIND 30
      IF (KLASS(NT).EQ.1) GO TO 150                                     FIND 31
C     CONDUITS WITH TABULAR Q-A RELATIONSHIP.                           FIND 32
      MMM = MM(NT)                                                      FIND 33
      DALPHA = ANORM(NT,2)-ANORM(NT,1)                                  FIND 34
      DO 110 I=1,MMM                                                    FIND 35
      IF (PS-QNORM(NT,I+1)) 107,108,110                                 FIND 36
  107 ALPHA = ANORM(NT,I)+(PS-QNORM(NT,I))/(QNORM(NT,I+1)-QNORM(NT,I))* FIND 37
     1DALPHA                                                            FIND 38
      GO TO 111                                                         FIND 39
  108 ALPHA = ANORM(NT,I+1)                                             FIND 40
      GO TO 111                                                         FIND 41
  110 CONTINUE                                                          FIND 42
  111 AA = ALPHA*AFULL(M)                                               FIND 43
      RETURN                                                            FIND 44
C     CONDUITS WITH FUNCTIONAL Q-A RELATIONSHIP.                        FIND 45
  150 C2 = -PS                                                          FIND 46
      ALPHA=0.2                                                         FIND 47
      CALL NEWTON(ALPHA,PS,0.0,C2,KFLAG)                                FIND 48
      IF (KFLAG.EQ.2) GO TO 155                                         FIND 49
      AA = ALPHA*AFULL(M)                                               FIND 50
      RETURN                                                            FIND 51
  155 WRITE (6,910) TIME,N,NOE(M),A(M,1,1)                              FIND 52
      AA = A(M,1,1)                                                     FIND 53
      RETURN                                                            FIND 54
  910 FORMAT (/' **WARNING: NEWTON UNABLE TO FIND AREA GIVEN FLOW. TIME=FIND 55
     1'F7.1,', TIME STEP='I3,', EXT. ELE. NUM.='I4,', USE OLD UPSTREAM AFIND 56
     2REA='F6.2)                                                        FIND 57
      END                                                               FIND 58
