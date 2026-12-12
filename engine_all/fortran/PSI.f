      FUNCTION PSI(ALPHA)                                               PSI   1
C     FINDS Q/QFULL (PSI) GIVEN A/AFULL (ALPHA) FOR FUNCTIONAL Q-A CURVEPSI   2
      COMMON /PSIDPS/ AA,AB,D1,D2,AAA,CATH,ALF,I,R                      PSI   3
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         PSI   4
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            PSI   5
     2              DNORM(15,51),AFACT(15),RFACT(15)                    PSI   6
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      PSI   7
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     PSI   8
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   PSI   9
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  PSI  10
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           PSI  11
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    PSI  12
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    PSI  13
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              PSI  14
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       PSI  15
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               PSI  16
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     PSI  17X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),PSI  18
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),PSI  19
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   PSI  20X
     *  DUMSTR(11),DUMDEP(11),                                          PSI  21
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  PSI  22
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      PSI  23X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               PSI  24
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 PSI  25
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  PSI  26
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   PSI  27
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        PSI  28X
      PSI = 0.0                                                         PSI  29
      IF(ALPHA.LE.0.0) RETURN                                           PSI  30
      NT = NTYPE(M)                                                     PSI  31
      IF (NT.EQ.2) GO TO 20                                             PSI  32
      IF (NT.EQ.10) GO TO 100                                           PSI  33
      IF (NT.EQ.11) GO TO 110                                           PSI  34
      IF (NT.EQ.12) GO TO 120                                           PSI  35
C     INCLUDE TABULAR PSI CALC. IN CASE PSI IS CALLED BY KLASS=2 CONDUITPSI  36
      DALPHA = ANORM(NT,2)-ANORM(NT,1)                                  PSI  37
      I = ALPHA/DALPHA+1.0                                              PSI  38
      PSI = QNORM(NT,I)+(QNORM(NT,I+1)-QNORM(NT,I))/DALPHA*(ALPHA-      PSI  39
     1 ANORM(NT,I))                                                     PSI  40
      RETURN                                                            PSI  41
C     SPECIAL FUNCTIONAL FORM FOR RECTANGULAR CONDUITS.                 PSI  42
   20 R = P5(M)                                                         PSI  43
      IF (ALPHA.GT.ALFMAX(NT)) GO TO 25                                 PSI  44
      AAA = 2.0*R*ALPHA+1.0                                             PSI  45
      CATH = (ALPHA*P7(M)/AAA)**0.6666667                               PSI  46
      PSI = ALPHA*CATH                                                  PSI  47
      RETURN                                                            PSI  48
   25 PSI = P4(M)+(ALPHA-ALFMAX(NT))*(1.0-P4(M))/(1.0-ALFMAX(NT))       PSI  49
      RETURN                                                            PSI  50
C     FUNCTIONAL FORM FOR MODIFIED BASKET-HANDLE.                       PSI  51
  100 AA = ALPHA*AFULL(M)                                               PSI  52
      IF (AA.GT.GEOM3(M)) GO TO 105                                     PSI  53
      ALF = AA/GEOM3(M)                                                 PSI  54
      R = GEOM1(M)/GEOM2(M)                                             PSI  55
      AAA = 2.0*ALF*R+1.0                                               PSI  56
      CATH = (ALF*P7(M)/AAA)**0.6666667*P6(M)                           PSI  57
      PSI = ALF*CATH                                                    PSI  58
      RETURN                                                            PSI  59
  105 RH = RADH(AA)                                                     PSI  60
      PSI = 1.49/ROUGH(M)*AA*RH**0.6666667/P1(M)                        PSI  61
      RETURN                                                            PSI  62
C     FUNCTIONAL FORM FOR RECTANGULAR, TRIANGULAR BOTTOM.               PSI  63
  110 AB = GEOM3(M)*GEOM2(M)/2.0                                        PSI  64
      AA = ALPHA*AFULL(M)                                               PSI  65
      IF (AA.GT.AB) GO TO 115                                           PSI  66
      PSI = P7(M)*ALPHA**1.333333                                       PSI  67
      RETURN                                                            PSI  68
  115 IF (ALPHA.GT.ALFMAX(NT)) GO TO 25                                 PSI  69
      AAA = GEOM3(M)/P5(M)-GEOM3(M)+(2.0*GEOM1(M)-GEOM3(M))*ALPHA       PSI  70
      CATH = (ALPHA*P6(M)/AAA)**0.6666667                               PSI  71
      PSI = ALPHA*CATH                                                  PSI  72
      RETURN                                                            PSI  73
C     FUNCTIONAL FORM FOR RECTANGULAR, ROUND BOTTOM.                    PSI  74
  120 AA = ALPHA*AFULL(M)                                               PSI  75
      IF (AA.GT.P6(M)) GO TO 125                                        PSI  76
      ALF = ALPHA*AFULL(M)/(3.1415965*GEOM3(M)*GEOM3(M))                PSI  77
      I = ALF/0.02+1.0                                                  PSI  78
      PSI = QNORM(1,I)+(QNORM(1,I+1)-QNORM(1,I))/0.02*(ALF-ANORM(1,I))  PSI  79
      PSI = PSI*P7(M)                                                   PSI  80
      RETURN                                                            PSI  81
  125 IF (ALPHA.GT.ALFMAX(NT)) GO TO 25                                 PSI  82
      D1 = GEOM3(M)*P5(M)+2.0*GEOM1(M)+GEOM2(M)                         PSI  83
      D2 = GEOM3(M)*P5(M)+2.0/GEOM2(M)*(AFULL(M)*ALPHA-P6(M))           PSI  84
      CATH = (ALPHA*D1/D2)**0.6666667                                   PSI  85
      PSI = ALPHA*CATH                                                  PSI  86
      RETURN                                                            PSI  87
      END                                                               PSI  88
