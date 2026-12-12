C                                       STORMWATER MAIN PROGRAM         MAIN  1
C                                                                       MAIN  2
      DIMENSION PNAME (6,2),TITLE1(10),STORM(4),RAIN(4)                 MAIN  3
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            MAIN  4
      COMMON CNAME(2)                                                   MAIN  5
      DATA PNAME / 4HWATE, 4HTRAN, 4HRECE, 4HENDP                       MAIN  6
     1 , 4HSTOR, 4HGRAP, 4HRSHE, 4HSPOR, 4HIVIN, 4HROGR                 MAIN  7
     2 , 4HAGE , 4HH   /                                                MAIN  8
      N5=5                                                              MAIN  9
      N6=6                                                              MAIN 10
      INCNT=0                                                           MAIN 11
      IOUTCT=0                                                          MAIN 12
      READ(05,399)TITLE1                                                MAIN 13
  399 FORMAT(10A4)                                                      MAIN 14
      READ(05,400)NSERYS,ACRES,ADDWF,NDESYR,DESFLO,NSTRMS,QTRUNK        MAIN 15
  400 FORMAT(I5,F10.1,F10.2,I5,F10.1,I5,F10.1)                          MAIN 16
      WRITE(06,401)NSERYS,TITLE1,ACRES,ADDWF,NDESYR,DESFLO,QTRUNK       MAIN 17
  401 FORMAT('1'/////26X,'FEDERAL WATER QUALITY ADMINISTRATION',        MAIN 18
     *10X,'CONTRACTS 14-12-501'/26X,'STORMWATER MANAGEMENT PROJECT',    MAIN 19
     *27X,'14-12-502',/82X,'14-12-503'///26X,'METCALF & EDDY, INC'//    MAIN 20
     *26X,'WATER RESOURCES ENGINEERS, INC'//26X,'UNIVERSITY OF' ,       MAIN 21
     *' FLORIDA'////31X,'DEMONSTRATION SERIES NO.',I3/'0',30X,          MAIN 22
     *10A4/31X,'COMBINED SEWER AREA OF',F8.2,'ACRES'/31X,'AVERAGE DAILY MAIN 23
     *DRY WEATHER FLOW =',F8.2,'CFS'/31X,I2,'-YEAR DESIGN FLOW =',F10.2,MAIN 24
     *'CFS'/31X,'AVAILABLE MAX. TRUNK CAPACITY =',F10.2,'CFS'//31X,'STORMAIN 25
     *MS STUDIED:          TOTAL RAINFALL, INCHES')                     MAIN 26
      DO 500 J=1,NSTRMS                                                 MAIN 27
      READ(05,402)STORM,RAIN                                            MAIN 28
  402 FORMAT(4A4,4A4)                                                   MAIN 29
      WRITE(06,403)STORM,RAIN                                           MAIN 30
  403 FORMAT(30X,4A4,16X,4A4)                                           MAIN 31
  500 CONTINUE                                                          MAIN 32
      WRITE(06,106)                                                     MAIN 33
      READ(N5,100) (JIN(J),JOUT(J),J=1,10)                              MAIN 34
      WRITE(N6,108) JIN,JOUT                                            MAIN 35
      READ(N5,100) (NSCRAT(I),I=1,5)                                    MAIN 36
      WRITE(N6,108) (NSCRAT(I),I=1,5)                                   MAIN 37
  220 CONTINUE                                                          MAIN 38
      READ(N5,102) CNAME                                                MAIN 39
      WRITE(N6,106) CNAME                                               MAIN 40
      DO 240 I = 1,6                                                    MAIN 41
      IF(CNAME(1).NE.PNAME(I,1).OR.CNAME(2).NE.PNAME(I,2)) GO TO 240    MAIN 42
      GO TO (260,280,300,340,360,380),I                                 MAIN 43
  240 CONTINUE                                                          MAIN 44
      WRITE(N6,110) CNAME                                               MAIN 45T
      STOP 1000                                                         MAIN 45A
  260 CALL RUNOFF                                                       MAIN 46
      GO TO 220                                                         MAIN 47
  280 CALL TRANS                                                        MAIN 48
      GO TO 220                                                         MAIN 49
  300 CALL RECEIV                                                       MAIN 50
      GO TO 220                                                         MAIN 51
  340 WRITE(N6,104)                                                     MAIN 52
      STOP                                                              MAIN 53
  360 CALL STORAG                                                       MAIN 54
      GO TO 220                                                         MAIN 55
  380 CONTINUE                                                          MAIN 56
      CALL GRAPH(1)                                                     MAIN 57
      GO TO 220                                                         MAIN 58
  100 FORMAT(20I4)                                                      MAIN 59
  102 FORMAT(20A4)                                                      MAIN 60
  104 FORMAT('1   STORMWATER SIMULATION ENDED')                         MAIN 61
  106 FORMAT(1H1,2A4)                                                   MAIN 62
  108 FORMAT('0  TAPE ASSIGNMENTS'/(10I10))                             MAIN 63
  110 FORMAT('0  CORRECT CNAME NOT FOUND - - ',2A4)                     MAIN 63T
      END                                                               MAIN 64
