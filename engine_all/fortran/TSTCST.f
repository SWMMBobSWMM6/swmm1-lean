      SUBROUTINE TSTCST                                                 TSTC  1
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         TSTC  2
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            TSTC  3
     2              DNORM(15,51),AFACT(15),RFACT(15)                    TSTC  4
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      TSTC  5X
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     TSTC  6
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   TSTC  7
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  TSTC  8
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           TSTC  9
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    TSTC 10
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    TSTC 11X
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              TSTC 12
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       TSTC 13X
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               TSTC 14
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     TSTC 15X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),TSTC 16
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),TSTC 17
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   TSTC 18X
     *  DUMSTR(11),DUMDEP(11),                                          TSTC 19
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  TSTC 20
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      TSTC 21X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               TSTC 22
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 TSTC 23
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  TSTC 24
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   TSTC 25
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        TSTC 26X
C                                                                       TSTC 27X
      DIMENSION QO1(150),QO2(150)                                       TSTC 28
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    TSTC 29
C                                                                       TSTC 30
      DO 9000  KSTOR=1,NSTOR                                            TSTC 31
      IF (ICOST(KSTOR) .LT.1)  GO TO 9000                               TSTC 32
C                                                                       TSTC 33
      WRITE(6,601)  KSTOR                                               TSTC 34
  601 FORMAT('1', 10X, 'SUMMARY OF STORAGE AND COSTS FOR UNIT NO.',I3,/)TSTC 35
      IF (IFLOOD(KSTOR) .EQ. 1)  GO TO 902                              TSTC 36
C                                                                       TSTC 37
        CLAND(KSTOR)  = CPACRE(KSTOR)*APLAN(KSTOR)/43560.0              TSTC 38
        CSTOR(KSTOR)  = CPCUYD(KSTOR)*STORMX(KSTOR)/27.0                TSTC 39
        CTOTAL(KSTOR) = CLAND(KSTOR) + CSTOR(KSTOR) + CPS(KSTOR)        TSTC 40
C                                                                       TSTC 41
C                   BRANCH TO OUTLET TYPE (ISTOUT)                      TSTC 42
C                                                                       TSTC 43
        K = ISTOUT(KSTOR)                                               TSTC 44
      GO TO (8000,8000, 901, 901,4600,4600, 901, 901), K                TSTC 45
C                                                                       TSTC 46
C------------------ COMPUTE AND PRINT STORAGE UNIT COSTS ---------------TSTC 47
C                                                                       TSTC 48
C                   F) OUTLET BY EXISTING PUMPS                         TSTC 49
C                                                                       TSTC 50
C                   FOLLOWING IS TEMPORARY, DOWN TO 8000                TSTC 51
C                                                                       TSTC 52
 4600   DTMORE(KSTOR) = STORF(KSTOR)/(QPUMP(KSTOR)*DT)                  TSTC 53
        DTPUMP(KSTOR) = DTON(KSTOR) - 1.0 + DTMORE(KSTOR)               TSTC 54
      WRITE(6,602)  DTMORE(KSTOR),DTPUMP(KSTOR)                         TSTC 55
  602 FORMAT('0', 15X, 'NO. TIMESTEPS PUMPED AFTER STORM, TO EMPTY, =', TSTC 56
     *                 F12.2, /,                                        TSTC 57
     *       ' ', 15X, 'TOTAL NO. TIMESTEPS OUTFLOW WAS PUMPED      =', TSTC 58
     *                 F12.2 )                                          TSTC 59
C                                                                       TSTC 60
C                   Z) ALL OUTLETS                                      TSTC 61
C                                                                       TSTC 62
 8000 CONTINUE                                                          TSTC 63
      WRITE(6,603)  APLAN(KSTOR),STORMX(KSTOR),CPACRE(KSTOR),           TSTC 64
     *              CLAND(KSTOR),CPCUYD(KSTOR),CSTOR(KSTOR),CPS(KSTOR), TSTC 65
     *              CTOTAL(KSTOR)                                       TSTC 66
  603 FORMAT(' ', 15X, 'PLAN AREA OF RESERVOIR (LAND REQUIREMENT)   =', TSTC 67
     *                 F12.2, ' SQ.FT.', /,                             TSTC 68
     *       ' ', 15X, 'MAX. STORAGE VOLUME USED (CONSTRUC. REQT.)  =', TSTC 69
     *                 F12.2, ' CU.FT.', /,                             TSTC 70
     *       '0', 15X, 'COST OF LAND, AT $',F7.0,'/ACRE . . . . . .= $',TSTC 71
     *                 F12.2, /,                                        TSTC 72
     *       ' ', 15X, 'COST OF RESERVOIR, AT $',F5.2,                  TSTC 73
     *                 ' /CU.YD. . . .= $',F12.2, /,                    TSTC 74
     *       ' ', 15X, 'COST OF PUMP STN. & SPECIAL STRUCTURES . .= $', TSTC 75
     *                 F12.2, /,                                        TSTC 76
     *       '0', 15X, 'TOTAL COST', 32X, '= $', F12.2)                 TSTC 77
C                                                                       TSTC 78
 9000 CONTINUE                                                          TSTC 79
      GO TO 9999                                                        TSTC 80
C                                                                       TSTC 81
C------------------ ERROR MESSAGES -------------------------------------TSTC 82
C                                                                       TSTC 83
C                                                                       TSTC 84
  901 WRITE(6,691)  ISTOUT(KSTOR), KSTOR                                TSTC 85
  691 FORMAT('0 *** ISTOUT =', I3, ', IN RESERVOIR NO.', I4,            TSTC 86
     *       ', IS OF A TYPE NOT PRESENTLY MODELED')                    TSTC 87
      STOP                                                              TSTC 88
C                                                                       TSTC 89
  902 WRITE(6,692)                                                      TSTC 90
  692 FORMAT('0', 10X, '***  UNIT FLOODED, SO SUMMARY IS INVALID')      TSTC 91
C                                                                       TSTC 92
 9999 RETURN                                                            TSTC 93
      END                                                               TSTC 94
C=======================================================================TSTC 95
