      SUBROUTINE TRCHEK                                                 TRCH  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TRCH  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       TRCH  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              TRCH  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    TRCH  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        TRCH  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTDF,TRIBA,SEDA,   TRCH  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, TRCH  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    TRCH  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     TRCH 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          TRCH 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  TRCH 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      TRCH 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      TRCH 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      TRCH 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         TRCH 16
      DIMENSION  NOCOMB(15), NOECON(10)                                 TRCH 17
C                                                                       TRCH 18
C                   NNCOMB = NO. OF ILLEGAL COMBINATIONS                TRCH 19
C                   NOCOMB = AN ILLEGAL COMBINATION PAIR                TRCH 20
C                                                                       TRCH 21
        NFLAG  = 1                                                      TRCH 22
        KNCOMB = 0                                                      TRCH 23
        NNCOMB = 11                                                     TRCH 24
        NOCOMB(1)  = 2211                                               TRCH 25
        NOCOMB(2)  = 3111                                               TRCH 26
        NOCOMB(3)  = 3211                                               TRCH 27
        NOCOMB(4)  = 3311                                               TRCH 28
        NOCOMB(5)  = 3411                                               TRCH 29
        NOCOMB(6)  = 4211                                               TRCH 30
        NOCOMB(7)  = 4311                                               TRCH 31
        NOCOMB(8)  = 7211                                               TRCH 32
        NOCOMB(9)  = 5233                                               TRCH 33
        NOCOMB(10) = 5234                                               TRCH 34
        NOCOMB(11) = 5243                                               TRCH 35
C                                                                       TRCH 36
 1000 DO 4200  I=1,NNCOMB                                               TRCH 37
 2000 DO 4100  K=1,7                                                    TRCH 38
        ITR100 = ITREAT(K)*100                                          TRCH 39
        ITR    = NOCOMB(I) - ITR100                                     TRCH 40
 3000 DO 4000  KK=1,7                                                   TRCH 41
      IF (ITREAT(KK) .NE. ITR)  GO TO 4000                              TRCH 42
        KNCOMB = KNCOMB + 1                                             TRCH 43
      IF (KNCOMB .EQ. 1)  WRITE(6,630)                                  TRCH 44
  630 FORMAT('0 THE FOLLOWING COMBINATIONS OF TREATMENT OPTIONS HAVE ', TRCH 45
     *       'BEEN SPECIFIED AS INADMISSABLE',                          TRCH 46
     *       ' * SIMULATION WILL THEREFORE BE DISCONTINUED', /,         TRCH 47
     *       '0       ITREAT    WITH    ITREAT',  /)                    TRCH 48
      WRITE(6,631)  ITREAT(K), ITR                                      TRCH 49
  631 FORMAT(' ', 9X, I2, 6X, 'WITH', 6X, I2)                           TRCH 50
 4000 CONTINUE                                                          TRCH 51
 4100 CONTINUE                                                          TRCH 52
 4200 CONTINUE                                                          TRCH 53
C                                                                       TRCH 54
      IF (KNCOMB .EQ. 0)  GO TO 5000                                    TRCH 55
        NFLAG = 0                                                       TRCH 56
C                                                                       TRCH 57
 5000 IF (ISTOR .EQ. 2 .AND. ITREAT(3) .NE. 35)  GO TO 25               TRCH 58
      GO TO 6000                                                        TRCH 59
   25 WRITE(6,610)                                                      TRCH 60
  610 FORMAT('0ISTOR = 02 IN THE INPUT DATA REQUIRES THAT ITREAT(3) ',  TRCH 61
     *       'BE SET TO 35 * NOT SO, SO SIMULATION IS DISCONTINUED')    TRCH 62
        NFLAG = 0                                                       TRCH 63
C                                                                       TRCH 64
C                   NNECON = NO. OF UNECONOMIC COMBINATIONS             TRCH 65
C                   NOECON = AN UNECONOMIC COMBINATION PAIR             TRCH 66
C                                                                       TRCH 67
 6000   KNECON = 0                                                      TRCH 68
        NNECON = 8                                                      TRCH 69
        NOECON(1) = 4233                                                TRCH 70
        NOECON(2) = 4234                                                TRCH 71
        NOECON(3) = 5232                                                TRCH 72
        NOECON(4) = 5235                                                TRCH 73
        NOECON(5) = 5242                                                TRCH 74
        NOECON(6) = 7232                                                TRCH 75
        NOECON(7) = 7233                                                TRCH 76
        NOECON(8) = 7235                                                TRCH 77
      DO 8200  I=1,NNECON                                               TRCH 78
      DO 8100  K=1,7                                                    TRCH 79
        ITR100 = ITREAT(K)*100                                          TRCH 80
        ITR    = NOECON(I) - ITR100                                     TRCH 81
      DO 8000  KK=1,7                                                   TRCH 82
      IF (ITREAT(KK) .NE. ITR)  GO TO 8000                              TRCH 83
        KNECON = KNECON + 1                                             TRCH 84
      IF (KNECON .EQ. 1)  WRITE(6,640)                                  TRCH 85
  640 FORMAT('0**** WARNING ****', /,                                   TRCH 86
     *       '0        THE FOLLOWING COMBINATIONS OF TREATMENT ',       TRCH 87
     *       'OPTIONS ARE CONSIDERED ECONOMICALLY INADVISEABLE',        TRCH 88
     *       ' - SIMULATION CONTINUES', /,                              TRCH 89
     *       '0       ITREAT    WITH    ITREAT',  /)                    TRCH 90
      WRITE(6,631)  ITREAT(K), ITR                                      TRCH 91
 8000 CONTINUE                                                          TRCH 92
 8100 CONTINUE                                                          TRCH 93
 8200 CONTINUE                                                          TRCH 94
C                                                                       TRCH 95
      IF (ITREAT(4) .NE. 43)  GO TO 9999                                TRCH 96
C                                                                       TRCH 97
C                   CHECK FOR DT-SIZE WITH HIGH RATE FILTERS            TRCH 98
        E = 0.0001                                                      TRCH 99
      IF (ABS(DT-0.5) .LT. E)  GO TO 8500                               TRCH100
      IF (ABS(DT-1.0) .LT. E)  GO TO 8500                               TRCH101
      IF (ABS(DT-2.0) .LT. E)  GO TO 8500                               TRCH102
      IF (ABS(DT-2.5) .LT. E)  GO TO 8500                               TRCH103
      IF (ABS(DT-5.0) .LT. E)  GO TO 8500                               TRCH104
      IF (ABS(DT-10.) .LT. E)  GO TO 8500                               TRCH105
      WRITE(6,650)  DT                                                  TRCH106
  650 FORMAT('0', 5X, 'DT =', F10.2, ' MIN. IS AN UNACCEPTABLE',        TRCH107
     *       ' VALUE WITH HIGH RATE FILTERS', /,                        TRCH108
     *       ' ', 10X, '(REQUIRED TO BE EITHER 0.5, 1.0, 2.0,',         TRCH109
     *       ' 2.5, 5.0, OR 10.0 MIN.)' )                               TRCH110
        NFLAG = 0                                                       TRCH111
 8500   HRFD  = 10.0/DT                                                 TRCH112
C                   ADD CHECK FOR CL2 ADDED AT ONE LOCATION ONLY        TRCH113
C                                                                       TRCH114
 9999 RETURN                                                            TRCH115
      END                                                               TRCH116
C=======================================================================TRCH117
