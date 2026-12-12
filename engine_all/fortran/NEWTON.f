      SUBROUTINE NEWTON(ALPHA,PS,C11,C2,KFLAG)                          NEWT  1
C     NEWTON-RAPHSON ITERATION ASSUMING FUNCTIONAL FORM FOR Q-A CURVE.  NEWT  2
      DIMENSION QI(160),QO(160)                                         NEWT  3
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         NEWT  4
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            NEWT  5
     2              DNORM(15,51),AFACT(15),RFACT(15)                    NEWT  6
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      NEWT  7
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     NEWT  8
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   NEWT  9
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  NEWT 10
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           NEWT 11
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    NEWT 12
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    NEWT 13
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              NEWT 14
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       NEWT 15
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               NEWT 16
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     NEWT 17X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),NEWT 18
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),NEWT 19
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   NEWT 20X
     *  DUMSTR(11),DUMDEP(11),                                          NEWT 21
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  NEWT 22
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      NEWT 23X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               NEWT 24
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 NEWT 25
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  NEWT 26
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   NEWT 27
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        NEWT 28X
      EQUIVALENCE (QO(1),Q(1,2,2)),(QI(1),Q(1,1,2))                     NEWT 29
C     FIRST GUESS FOR ALPHA ASSIGNED IN CALLING PROGRAM.                NEWT 30
      KFLAG = 1                                                         NEWT 31
      HELP = 0.0                                                        NEWT 32
      ICHK = 0                                                          NEWT 33
      I = 0                                                             NEWT 34
   10 I=I+1                                                             NEWT 35
      PS = PSI(ALPHA)                                                   NEWT 36
      D=(PS+C11*ALPHA+C2)/(DPSI(ALPHA)+C11)                             NEWT 37
      IF (ABS(D).LE.EPSIL) GO TO 20                                     NEWT 38
      ALPHA = ALPHA-D                                                   NEWT 39
      IF (ALPHA.LT.0.0.OR.ALPHA.GT.1.0.OR.ICHK.EQ.1) GO TO 15           NEWT 40
      IF (I.LE.20) GO TO 10                                             NEWT 41
      ALPHA = ALPHA+D/2.0                                               NEWT 42
      ICHK = 1                                                          NEWT 43
      GO TO 10                                                          NEWT 44
C     IF NEED BE, ASSIGN NEW VALUES TO ALPHA BY MARCHING ALONG ABSCISSA.NEWT 45
   15 ALPHA = HELP                                                      NEWT 46
      HELP = HELP+0.05                                                  NEWT 47
      I = 0                                                             NEWT 48
      ICHK = 0                                                          NEWT 49
      IF (HELP.LE.1.05) GO TO 10                                        NEWT 50
C     ITERATION DOES NOT CONVERGE. RETURN TO MAIN FOR ERROR MESSAGE.    NEWT 51
      KFLAG = 2                                                         NEWT 52
      RETURN                                                            NEWT 53
   20 IF (ALPHA.GE.0.0.AND.ALPHA.LE.1.0) RETURN                         NEWT 54
      GO TO 15                                                          NEWT 55
      END                                                               NEWT 56
