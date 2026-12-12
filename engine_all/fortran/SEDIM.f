      SUBROUTINE SEDIM                                                  SEDI  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           SEDI  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       SEDI  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              SEDI  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    SEDI  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        SEDI  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTOF,TRIBA,SEDA,   SEDI  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, SEDI  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    SEDI  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     SEDI 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          SEDI 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  SEDI 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      SEDI 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      SEDI 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      SEDI 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         SEDI 16
      COMMON  /TBLK/DT,NDT,KDT                                          SEDI 17
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          SEDI 18
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    SEDI 19
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 SEDI 20
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      SEDI 21
     *  DUMSTR(11),DUMDEP(11),                                          SEDI 22
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       SEDI 23
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             SEDI 24
     *  ISTMOD,ISTTYP,ISTOUT,                                           SEDI 25
     *  QPUMP,DSTART,DSTOP,                                             SEDI 26
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          SEDI 27
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           SEDI 28
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         SEDI 29
C                                                                       SEDI 30
      GO TO (3600,3700), ISTOR                                          SEDI 31
C                   SED TANKS TO BE INSTALLED (NO ASSOCIATED STORAGE)   SEDI 32
 3600   AREA   = SEDA*NSED                                              SEDI 33
      GO TO 3800                                                        SEDI 34
C                   SEDIMENTATION IN ASSOCIATED STORAGE UNIT            SEDI 35
C                                                                       SEDI 36
 3700 CALL INTERP(ADEPTH,AASURF,11,DEPTH,AREA,KFLAG)                    SEDI 37
C                                                                       SEDI 38
      IF (KFLAG .EQ. -10)  GO TO 901                                    SEDI 39
      IF (KFLAG .EQ.  10)  GO TO 902                                    SEDI 40
C       VOLSED = ??                                                     SEDI 41
C                                                                       SEDI 42
 3800   OVFRA  = QQIN(3)*646000.0/AREA                                  SEDI 43
      IF (OVFRA .LE. 300.0)  OVFRA = 300.0                              SEDI 44
        SREFF  = 0.656 + 0.06*SCIN(3)/190.0 - 0.4*(OVFRA-300.0)/2000.0  SEDI 45
      IF (SREFF .GE. 0.76)  SREFF = 0.76                                SEDI 46
      IF (SREFF .LE. 0.30)  SREFF = 0.30                                SEDI 47
        FACTOR = 0.646*8.35*DT/1440.0                                   SEDI 48
        SSRM(3) = SREFF*SCIN(3)*QQIN(3)*FACTOR                          SEDI 49
        BREFF   = 0.55*SREFF                                            SEDI 50
      IF (ICL2 .NE. 1)  GO TO 3805                                      SEDI 51
        BREFF = BREFF*1.15                                              SEDI 52
C?    CALL KILL(VOLSED,SCIF,SCIN(3),QQIN(3),CCIN,CCOU)                  SEDI 53
CC                  SOME OF ABOVE ARGUMENTS ARE NEEDED IN COMMON        SEDI 54
 3805   BDRM(3) = BREFF*BCIN(3)*QQIN(3)*FACTOR                          SEDI 55
        SSOU(3) = SSIN(3) - SSRM(3)                                     SEDI 56
        BDOU(3) = BDIN(3) - BDRM(3)                                     SEDI 57
        QQRM(3) = SSRM(3)*20.0/(8.35*DT*449.0)                          SEDI 58
      GO TO (3810,3820), ISTOR                                          SEDI 59
 3810 IF (QQRM(3) .LT. 0.1)  QQRM(3) = 0.1                              SEDI 60
        WARM(3) = QQRM(3)*DT*60.0                                       SEDI 61
        WAOU(3) = WAIN(3) - WARM(3)                                     SEDI 62
        QQOU(3) = QQIN(3) - QQRM(3)                                     SEDI 63
      GO TO 3850                                                        SEDI 64
 3820 IF (QQRM(3) .LT. 0.1 .AND. DEPTH .NE. 0.0)  QQRM(3) = 0.1         SEDI 65
      IF (DEPTH .EQ. 0.0)  QQRM(3) = 0.0                                SEDI 66
        WARM(3) = QQRM(3)*DT*60.0                                       SEDI 67
        WAOU(3) = WAIN(3) - WARM(3)                                     SEDI 68
        QQOU(3) = QQIN(3) - QQRM(3)                                     SEDI 69
      IF (WAOU(3) .LT. 0.0)  WAOU(3) = 0.0                              SEDI 70
      IF (QQOU(3) .LT. 0.0)  QQOU(3) = 0.0                              SEDI 71
C                   MASS BALANCE INEXACT IN THIS CASE                   SEDI 72
 3850   SCRM(3) = SSRM(3)/(QQRM(3)*FACTOR)                              SEDI 73
        BCRM(3) = BDRM(3)/(QQRM(3)*FACTOR)                              SEDI 74
        SCOU(3) = SSOU(3)/(QQOU(3)*FACTOR)                              SEDI 75
        BCOU(3) = BDOU(3)/(QQOU(3)*FACTOR)                              SEDI 76
C?      CL2UT   =                                                       SEDI 77
      GO TO 9999                                                        SEDI 78
C                                                                       SEDI 79
C------------------ ERROR MESSAGES -------------------------------------SEDI 80
C                                                                       SEDI 81
  901 WRITE(6,691)                                                      SEDI 82
  691 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS LESS THAN LSEDI 83
     *OWEST VALUE ON CURVE (IN SUBRT. SEDIM)')                          SEDI 84
      STOP                                                              SEDI 85
C                                                                       SEDI 86
  902 WRITE(6,692)                                                      SEDI 87
  692 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS GREATER THASEDI 88
     *N LARGEST VALUE ON CURVE (IN SUBRT. SEDIM)')                      SEDI 89
      STOP                                                              SEDI 90
C                                                                       SEDI 91
C                                                                       SEDI 92
 9999 RETURN                                                            SEDI 93
      END                                                               SEDI 94
C=======================================================================SEDI 95
