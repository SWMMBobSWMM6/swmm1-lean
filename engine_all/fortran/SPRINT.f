      SUBROUTINE  SPRINT                                                SPRI  1
C                  COPIED BY EJF FROM RUN.AND.TRAN OF 17 AUG 70         SPRI  2
      COMMON  /TBLK/DT,NDT,KDT                                          SPRI  3
      COMMON  /BLK2/QQARR(150),BDARR(150)                               SPRI  4
      COMMON  /BLK3/JS,JNS,NPOLL,SSARR(150),COARR(150),POLL(160,5,5),   SPRI  5
     *              QO(160,5)                                           SPRI  6
      DIMENSION  DUM(150)                                               SPRI  7
C                   PRINT INFLOWS                                       SPRI  8
      WRITE(6,921)                                                      SPRI  9
      WRITE(6,911)(I,I=1,10)                                            SPRI 10
      WRITE(6,912)  JNS,(QQARR(KDT),KDT=1,NDT)                          SPRI 11
      WRITE(6,922)                                                      SPRI 12
      WRITE(6,911)(I,I=1,10)                                            SPRI 13
      DO 217 K=1,NPOLL                                                  SPRI 14
      GO TO (30,33,36), K                                               SPRI 15
   30 WRITE(6,960)                                                      SPRI 16
      DO 31  KDT=1,NDT                                                  SPRI 17
   31   DUM(KDT) = BDARR(KDT)/DT                                        SPRI 18
   32 WRITE(6,912)  JNS,(DUM(KDT),KDT=1,NDT)                            SPRI 19
      GO TO 217                                                         SPRI 20
   33 WRITE(6,961)                                                      SPRI 21
      DO 34  KDT=1,NDT                                                  SPRI 22
   34   DUM(KDT) = SSARR(KDT)/DT                                        SPRI 23
      GO TO 32                                                          SPRI 24
   36 WRITE(6,963)                                                      SPRI 25
      DO 37  KDT=1,NDT                                                  SPRI 26
   37   DUM(KDT) = COARR(KDT)/DT                                        SPRI 27
      WRITE(6,967) JNS,(DUM(KDT),KDT=1,NDT)                             SPRI 28
  217 CONTINUE                                                          SPRI 29
C                   PRINT OUTFLOWS                                      SPRI 30
   29 WRITE(6,923)                                                      SPRI 31
      WRITE(6,911)(I,I=1,10)                                            SPRI 32
      WRITE(6,912) JNS,(QO(KDT,JS),KDT=1,NDT)                           SPRI 33
  300 WRITE(6,924)                                                      SPRI 34
      WRITE(6,911)(I,I=1,10)                                            SPRI 35
      DO 219 K=1,NPOLL                                                  SPRI 36
      GO TO (40,42,46),K                                                SPRI 37
   40 WRITE(6,960)                                                      SPRI 38
      GO TO 161                                                         SPRI 39
   42 WRITE(6,961)                                                      SPRI 40
      GO TO 161                                                         SPRI 41
   46 WRITE(6,963)                                                      SPRI 42
  161 CONTINUE                                                          SPRI 43
      IF(K.NE.3) WRITE(6,912) JNS,(POLL(KDT,K,JS),KDT=1,NDT)            SPRI 44
      IF(K.EQ.3) WRITE(6,967) JNS,(POLL(KDT,K,JS),KDT=1,NDT)            SPRI 45
  219 CONTINUE                                                          SPRI 46
C                    FIND TOTAL OUTPUT OF SS AND BOD IN POUNDS          SPRI 47
CC    TSSOUT=0.0                                                        SPRI 48
CC    TBODOT=0.0                                                        SPRI 49
CC    DO 1000 J=1,NDT                                                   SPRI 50
CC    TSSOUT=TSSOUT+OUT2(NNPE,J,2)*DT/60.                               SPRI 51
CC    TBODOT=TBODOT+OUT2(NNPE,J,1)*DT/60.                               SPRI 52
C1000 CONTINUE                                                          SPRI 53
      WRITE(06,924)                                                     SPRI 54
      WRITE(6,911)(I,I=1,10)                                            SPRI 55
      DO 236 K=1,NPOLL                                                  SPRI 56
      GO TO (50,52,56),K                                                SPRI 57
   50 WRITE(6,968)                                                      SPRI 58
      GO TO 234                                                         SPRI 59
   52 WRITE(6,969)                                                      SPRI 60
      GO TO 234                                                         SPRI 61
   56 WRITE(6,966)                                                      SPRI 62
  234 CONTINUE                                                          SPRI 63
      DO 235 KDT=1,NDT                                                  SPRI 64
      IF(QO(KDT,JS).EQ.0.0) GO TO 237                                   SPRI 65
      IF(K.NE.3) DUM(KDT) = POLL(KDT,K,JS)*267.5/QO(KDT,JS)             SPRI 66
      IF(K.EQ.3) DUM(KDT) = POLL(KDT,K,JS)/(QO(KDT,JS)*17040.0)         SPRI 67
      GO TO 238                                                         SPRI 68
  237 DUM(KDT)=0.0                                                      SPRI 69
  238 CONTINUE                                                          SPRI 70
  235 CONTINUE                                                          SPRI 71
      IF(K.NE.3) WRITE(6,912)JNS,(DUM(KDT),KDT=1,NDT)                   SPRI 72
      IF(K.EQ.3) WRITE (6,967)JNS,(DUM(KDT),KDT=1,NDT)                  SPRI 73
  236 CONTINUE                                                          SPRI 74
CC    WRITE(06,965) JNS,TSSOUT,JNS,TBODOT                               SPRI 75
CC965 FORMAT('1'/'0',5X,'TOTAL POUNDS OF SUSPENDED SOLIDS OUTPUT FROM ELSPRI 76
CC   *EMENT ',I4,' =',F10.2//' ',5X,'TOTAL POUNDS OF FIVE-DAY BOD OUTPUTSPRI 77
CC   * FROM ELEMENT ',I4,' =',F10.2////)                                SPRI 78
  311 RETURN                                                            SPRI 79
  911 FORMAT(' EXTERNAL'/' ELEMENT    TIME STEP'/' NUMBER', 3X,         SPRI 80
     *       10(I6,4X))                                                 SPRI 81
  912 FORMAT('0',I6,4X,10F10.3,/' ',(10X,10F10.3))                      SPRI 82
  921 FORMAT('1', /, ' ', 50X, 'INLET HYDROGRAPH - CFS')                SPRI 83
  922 FORMAT('0', /, ' ', 52X, 'INLET POLLUTOGRAPHS')                   SPRI 84
  923 FORMAT('0', /, ' ', 45X, 'TREATED OUTFLOW HYDROGRAPH - CFS')      SPRI 85
  924 FORMAT('0', /, ' ', 46X, 'TREATED OUTFLOW POLLUTOGRAPHS')         SPRI 86
  960 FORMAT('0', 50X, '*** BOD IN LB/MIN ***')                         SPRI 87
  961 FORMAT('0', 44X, '** SUSPENDED SOLIDS IN LB/MIN **')              SPRI 88
  963 FORMAT('0', 46X, '*** COLIFORMS IN MPN/MIN ***')                  SPRI 89
  966 FORMAT('0', 45X, '***COLIFORMS IN MPN/100ML ***')                 SPRI 90
  967 FORMAT('0', I6, 4X, 1P10E10.2, /, ' ', (10X, 10E10.2))            SPRI 91
  968 FORMAT('0', 50X, '*** BOD IN MG/L ***')                           SPRI 92
  969 FORMAT('0', 44X, '*** SUSPENDED SOLIDS IN MG/L ***')              SPRI 93
      END                                                               SPRI 94
C=======================================================================SPRI 95
