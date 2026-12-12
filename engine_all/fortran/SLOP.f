      SUBROUTINE SLOP                                                   SLOP  2
C     ROUTINE TO SEQUENCE ELEMENTS FOR COMPUTATION.                     SLOP  3
C     THIS VERSION OF SLOP USES VECTOR 'NIN' TO POINT TO INTERNAL NUMBERSLOP  4
C     EXTERNAL ELEMENT NUMBERS MUST BE NUMERIC AND LE 1000.             SLOP  5
      COMMON/NAMES/ NAME(4,25),GNO,YES,BLANK                            SLOP  6
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         SLOP  7
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            SLOP  8
     2              DNORM(15,51),AFACT(15),RFACT(15)                    SLOP  9
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      SLOP 10
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     SLOP 11
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   SLOP 12
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  SLOP 13
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           SLOP 14
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    SLOP 15
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    SLOP 16
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              SLOP 17
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       SLOP 18
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               SLOP 19
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     SLOP 20X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),SLOP 21
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),SLOP 22
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   SLOP 23X
     *  DUMSTR(11),DUMDEP(11),                                          SLOP 24
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  SLOP 25
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      SLOP 26X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               SLOP 27
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 SLOP 28
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  SLOP 29
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   SLOP 30
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        SLOP 31X
      NEP1 = NE+1                                                       SLOP 32
C     ZERO OUT ARRAYS                                                   SLOP 33
      DO 10 I=1,NE                                                      SLOP 34
      IR(I) = 0                                                         SLOP 35
   10 JR(I) = 0                                                         SLOP 36
C     COMPUTE INTERNAL UPSTREAM ELEMENT NUMBERS.                        SLOP 37
      DO 15 N=1,NE                                                      SLOP 38
      DO 15 J=1,3                                                       SLOP 39
      IF (NUE(N,J)) 12,12,13                                            SLOP 40
C     IF THERE IS NO UPSTREAM ELEMENT, ASSIGN ARTIFICIAL VALUE.         SLOP 41
   12 INUE(N,J) = NEP1                                                  SLOP 42
      GO TO 15                                                          SLOP 43
   13 L = NUE(N,J)                                                      SLOP 44
C     UPSTREAM ELEMENT NUMBERS NOW FOUND FROM POINTING VECTOR, 'NIN'.   SLOP 45
      INUE(N,J) = NIN(L)                                                SLOP 46
   15 CONTINUE                                                          SLOP 47
C     SEQUENCE ELEMENTS FOR COMPUTATION.                                SLOP 48
C     FLOW MAY BE ROUTED IN ELEMENT I IF IT HAS BEEN ROUTED IN ALL      SLOP 49
C        UPSTREAM ELEMENTS.                                             SLOP 50
      DO 30 N=1,NE                                                      SLOP 51
      I = 1                                                             SLOP 52
   17 IF(IR(I)) 20,20,18                                                SLOP 53
   18 I = I+1                                                           SLOP 54
      IF (I-NE) 17,17,30                                                SLOP 55
   20 DO 25 J=1,3                                                       SLOP 56
      IF (NUE(I,J)) 25,25,22                                            SLOP 57
   22 L = INUE(I,J)                                                     SLOP 58
      IF (IR(L)) 18,18,25                                               SLOP 59
   25 CONTINUE                                                          SLOP 60
      IR(I) = 1                                                         SLOP 61
      JR(N) = I                                                         SLOP 62
   30 CONTINUE                                                          SLOP 63
      WRITE (6,905)                                                     SLOP 64
      DO 50 I=1,NE                                                      SLOP 65
      L = JR(I)                                                         SLOP 66
      NT = NTYPE(I)                                                     SLOP 67
   50 WRITE (6,906) NOE(I),NT,(NAME(J,NT),J=1,4),(NUE(I,J),J=1,3),I,    SLOP 68
     1NOE(L),L,(INUE(L,J),J=1,3)                                        SLOP 69
      RETURN                                                            SLOP 70
  905 FORMAT ('0EXTERNAL  TYPE  DESCRIPTION     UPSTREAM ELEMENTS  INTERSLOP 71
     1NAL'10X,'ELEMENT COMPUTATION SEQUENCE'/' ELEMENT'29X,'1    2    3 SLOP 72
     2   ELEMENT'9X,'EXTERNAL  INTERNAL  INTERNAL UPSTREAM'/' NUMBER'   SLOP 73
     3 45X,'NUMBER'10X,'NUMBER    NUMBER    ELEMENT NUMBERS')           SLOP 74
  906 FORMAT (I6,I8,3X,4A4,3I5,I9,I16,I10,I9,2I5)                       SLOP 75
      END                                                               SLOP 76
