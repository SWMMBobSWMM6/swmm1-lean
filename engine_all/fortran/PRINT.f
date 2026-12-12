      SUBROUTINE  PRINT                                                 PRIN  1
C                                                                       PRIN  2
C********THIS IS A NEW SUBROUTINE WHICH WILL REPLACE THE OLD PRINT      PRIN  3
C        WHICH EXISTED AT THE TIME OF THE MARCH MEETING                 PRIN  4
C                                                                       PRIN  5
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            PRIN  6
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      PRIN  6A
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     PRIN  6B
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   PRIN  6C
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  PRIN  6D
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           PRIN  6E
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    PRIN  6F
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    PRIN  6G
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              PRIN  6H
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       PRIN  6I
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               PRIN  6J
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     PRIN  6K
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),PRIN  6L
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),PRIN  6M
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   PRIN  6N
     *  DUMSTR(11),DUMDEP(11),                                          PRIN  6O
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  PRIN  6P
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      PRIN  6Q
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               PRIN  6R
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 PRIN  6S
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  PRIN  6T
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   PRIN  6U
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        PRIN  6V
      COMMON /XX/  OUT2(10,200,4),PP(4)                                 PRIN  7X
      II=0                                                              PRIN  8
    5 II=II+1                                                           PRIN  9
      NTX=NSCRAT(II)                                                    PRIN 10
      REWIND NTX                                                        PRIN 11
      DO 10 J=1, 10                                                     PRIN 12
      NYN(J)=0                                                          PRIN 13
      DO 10 N=1,200                                                     PRIN 14
      OUT1(J,N)=0.0                                                     PRIN 15
      DO 10 I=1,4                                                       PRIN 16
      OUT2(J,N,I)=0.0                                                   PRIN 17
      PP(I)=0.0                                                         PRIN 18
   10 CONTINUE                                                          PRIN 19
      READ(NTX) NDT,NNYN,NPOLL,NNPE,DT,JPRINT,JPLOT                     PRIN 20
      READ(NTX)(NYN(I),I=1,NNYN)                                        PRIN 21
  900 FORMAT(10I5)                                                      PRIN 22
      DO 20 N=1,NDT                                                     PRIN 23
      DO 20 J=1,NNYN                                                    PRIN 24
      READ(NTX) QQ,(PP(I),I=1,NPOLL)                                    PRIN 25X
      OUT1(J,N)=QQ                                                      PRIN 26X
      DO 15  JJ=1,NPOLL                                                 PRIN 27
   15 OUT2(J,N,JJ)=PP(JJ)                                               PRIN 28
   20 CONTINUE                                                          PRIN 29
      IF(II.GT.1) GO TO 29                                              PRIN 30
C          PRINT INFLOWS                                                PRIN 30A
      WRITE(6,921)                                                      PRIN 31
      WRITE(6,911)(I,I=1,10)                                            PRIN 32
      DO 216 I= 1,NNYN                                                  PRIN 33
  216 WRITE(6,912) NYN(I),(OUT1(I,J),J=1,NDT)                           PRIN 34
      WRITE(6,922)                                                      PRIN 35
      WRITE(6,911)(I,I=1,10)                                            PRIN 36
      DO 217 I=1,NNYN                                                   PRIN 37
      DO 217 IP=1,NPOLL                                                 PRIN 38
      GO TO (30,32,36,34), IP                                           PRIN 39
   30 WRITE(6,960)                                                      PRIN 40
      GO TO 160                                                         PRIN 41
   32 WRITE(6,961)                                                      PRIN 42
      GO TO 160                                                         PRIN 43
   34 WRITE(6,962)                                                      PRIN 44
      GO TO 160                                                         PRIN 45
   36 WRITE(6,963)                                                      PRIN 46
  160 CONTINUE                                                          PRIN 47
      IF(IP.NE.3)WRITE(6,912) NYN(I),(OUT2(I,J,IP),J=1,NDT)             PRIN 48
      IF(IP.EQ.2)WRITE(6,967) NYN(I),(OUT2(I,J,IP),J=1,NDT)             PRIN 49
  217 CONTINUE                                                          PRIN 50
      IF(II.LE.1) GO TO 5                                               PRIN 51
C          PRINT OUTFLOWS                                               PRIN 51A
   29 WRITE(6,923)                                                      PRIN 52
      WRITE(6,911)(I,I=1,10)                                            PRIN 53
      DO 218 I=1,NNPE                                                   PRIN 54
  218 WRITE(6,912) NYN(I),(OUT1(I,J),J=1,NDT)                           PRIN 55C
  300 WRITE(6,924)                                                      PRIN 67C
      WRITE(6,911)(I,I=1,10)                                            PRIN 68
      DO 219 I=1,NNPE                                                   PRIN 69
      DO 219 IP=1,NPOLL                                                 PRIN 70
      GO TO (40,42,46,44),IP                                            PRIN 71
   40 WRITE(6,960)                                                      PRIN 72
      GO TO 161                                                         PRIN 73
   42 WRITE(6,961)                                                      PRIN 74
      GO TO 161                                                         PRIN 75
   44 WRITE(6,962)                                                      PRIN 76
      GO TO 161                                                         PRIN 77
   46 WRITE(6,963)                                                      PRIN 78
  161 CONTINUE                                                          PRIN 79
      IF(IP.NE.3) WRITE(6,912) NYN(I),(OUT2(I,J,IP),J=1,NDT)            PRIN 80
      IF(IP.EQ.3) WRITE(6,967) NYN(I),(OUT2(I,J,IP),J=1,NDT)            PRIN 81
  219 CONTINUE                                                          PRIN 82
C     FIND TOTAL OUTPUT OF SS AND BOD IN POUNDS                         PRIN 83
      TSSOUT=0.0                                                        PRIN 84
      TBODOT=0.0                                                        PRIN 85
      DO 1000 J=1,NDT                                                   PRIN 86
      TSSOUT=TSSOUT+OUT2(NNPE,J,2)*DT/60.                               PRIN 87
      TBODOT=TBODOT+OUT2(NNPE,J,1)*DT/60.                               PRIN 88
 1000 CONTINUE                                                          PRIN 89C
      WRITE(06,964)                                                     PRIN104C
      WRITE(6,911)(I,I=1,10)                                            PRIN105
      DO 236 I=1,NNPE                                                   PRIN106
      DO 236 IP=1,NPOLL                                                 PRIN107
      GO TO (50,52,56,54),IP                                            PRIN108
   50 WRITE(6,968)                                                      PRIN109
      GO TO 234                                                         PRIN110
   52 WRITE(6,969)                                                      PRIN111
      GO TO 234                                                         PRIN112
   54 WRITE(6,962)                                                      PRIN113
      GO TO 234                                                         PRIN114
   56 CONTINUE                                                          PRIN115
      IF(IP.EQ.3) WRITE(6,966)                                          PRIN116
  234 CONTINUE                                                          PRIN117
      DO 235 J=1,NDT                                                    PRIN118
      IF(OUT1(I,J).EQ.0.0) GO TO 237                                    PRIN119
      IF(IP.NE.3) OUT2(I,J,IP)=OUT2(I,J,IP)*267.5/OUT1(I,J)             PRIN120
      IF(IP.EQ.3) OUT2(I,J,IP)=OUT2(I,J,IP)/(OUT1(I,J)*17040.0)         PRIN121
      GO TO 238                                                         PRIN122
  237 OUT2(I,J,IP)=0.0                                                  PRIN123
  238 CONTINUE                                                          PRIN124
  235 CONTINUE                                                          PRIN125
      IF(IP.NE.3) WRITE(6,912)NYN(I),(OUT2(I,J,IP),J=1,NDT)             PRIN126
      IF(IP.EQ.3) WRITE (6,967)NYN(I),(OUT2(I,J,IP),J=1,NDT)            PRIN127
  236 CONTINUE                                                          PRIN128
      WRITE(06,965) NYN(NNPE),TSSOUT,NYN(NNPE),TBODOT                   PRIN129
  965 FORMAT('1'/'0',5X,'TOTAL POUNDS OF SUSPENDED SOLIDS OUTPUT FROM ELPRIN130
     *EMENT ',I4,' =',F10.2//' ',5X,'TOTAL POUNDS OF FIVE-DAY BOD OUTPUTPRIN131
     * FROM ELEMENT ',I4,' =',F10.2////)                                PRIN132
  311 RETURN                                                            PRIN133
  964 FORMAT(//42X,'SELECTED OUTFLOW POLLUTOGRAPHS           ')         PRIN134
  911 FORMAT(' EXTERNAL'/' ELEMENT    TIME STEP'/' NUMBER',3X,10(I6,4X))PRIN135
  912 FORMAT (/I6,4X,10F10.3,/,(10X,10F10.3))                           PRIN136
  921 FORMAT(//43X,'SELECTED INLET HYDROGRAPHS - CFS')                  PRIN137
  922 FORMAT(//43X,'SELECTED INLET POLLUTOGRAPHS           ')           PRIN138
  923 FORMAT(//42X,'SELECTED OUTFLOW HYDROGRAPHS - CFS')                PRIN139
  924 FORMAT(//42X,'SELECTED OUTFLOW POLLUTOGRAPHS           ')         PRIN140
  955 FORMAT('0',40X,'POLLUTANT',I5)                                    PRIN141
  960 FORMAT('0',40X,'*** BOD IN LBS/MIN ***')                          PRIN142
  961 FORMAT('0',40X,'** SUSPENDED SOLIDS IN LBS/MIN **')               PRIN143
  962 FORMAT('0',40X,'*** DO ***')                                      PRIN144
  963 FORMAT('0',40X,'*** COLIFORM IN MPN/MIN ***')                     PRIN145
  966 FORMAT('0',40X,'***COLIFORM IN MPN/100ML ***')                    PRIN146
  967 FORMAT(/I6,4X,1P10E10.2,/,(10X,10E10.2))                          PRIN147
  968 FORMAT('0',40X,'*** BOD IN MG/L ****')                            PRIN148
  969 FORMAT('0',40X,'*** SUSPENDED SOLIDS IN MG/L ***')                PRIN149
      END                                                               PRIN150
