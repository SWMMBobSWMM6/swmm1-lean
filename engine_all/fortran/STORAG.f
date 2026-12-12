      SUBROUTINE STORAG                                                 STOR  1
C                                                                       STOR  2
C     ME TREATMENT MODEL 3, 23 AUG. 1970.     (EJF)     (T-STEP BASIS)  STOR  3
C                                                                       STOR  4
C                        AVAILABLE SYSVOLS:   WATFOR = 08-12,14-16      STOR  5
C                                             FORTH  = 08-12,14-15,17-99STOR  6
C                                                                       STOR  7
C                   THIS M/PROG TO BE CALLED SUBROUTINE STORAG BY EXEC MSTOR  8
C                                                                       STOR  9
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           STOR 10
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       STOR 11
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              STOR 12
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    STOR 13
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HPFD,        STOR 14
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTDF,TRIBA,SEDA,   STOR 15
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, STOR 16
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    STOR 17
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     STOR 18
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          STOR 19
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  STOR 20
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      STOR 21
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      STOR 22
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      STOR 23
     *  BDRM(7),BCRM(7),SCRM(7)                                         STOR 24
      COMMON  /TBLK/DT,NDT,KDT                                          STOR 25
      COMMON  /BLK1/NAME(4,21)                                          STOR 26
      COMMON  /BLK2/QQARR(150),BDARR(150)                               STOR 27
      COMMON  /BLK3/JS,JNS,NPOLL,SSARR(150),COARR(150),POLL(160,5,5),   STOR 28
     *              QO(160,5)                                           STOR 29
      DIMENSION  TIME(160),TITLE(40),JN(5),TYTLE(20)                    STOR 30
      DATA  TYTLE / 4HOUTP, 4HUT F, 4HROM , 4HEXTE,                     STOR 31
     *              4HRNAL, 4H STO, 4HRAGE, 4H/TRE,                     STOR 32
     *              4HATME, 4HNT M, 4HODEL, 4HS   ,                     STOR 33
     *              4H    , 4H    , 4H    , 4H    ,                     STOR 34
     *              4H    , 4H    , 4H    , 4H    /                     STOR 35
        NSTIN = 10                                                      STOR 36
        NSTOUT = 11                                                     STOR 37
C                   READ FROM DISK                                      STOR 38
      REWIND NSTIN                                                      STOR 39
      READ(NSTIN)  (TITLE(I),I=1,40)                                    STOR 40
      DO 50  I=21,40                                                    STOR 41
   50   TITLE(I) = TYTLE(I-20)                                          STOR 42
      WRITE(06,601)  (TITLE(I),I=1,40)                                  STOR 43
  601 FORMAT(' ', 20A4)                                                 STOR 44
      WRITE(NSTOUT)  (TITLE(I), I=1,40)                                 STOR 45
      READ(NSTIN)  NDT,NOUTS,NPOLL,DT,TZERO,TRIBA                       STOR 46
      WRITE(NSTOUT)  NDT,NOUTS,NPOLL,DT,TZERO,TRIBA                     STOR 47
      READ(NSTIN)  (JN(N),N=1,NOUTS)                                    STOR 48
      WRITE(06,603)  (JN(J),J=1,NOUTS)                                  STOR 49
  603 FORMAT('0', 20X, 'TRANSPORT MODEL OUTFALLS AT THE FOLLOWING ',    STOR 50
     *       'ELEMENT NUMBERS:', /, ' ', 25X, 5I7)                      STOR 51
      WRITE(NSTOUT)  (JN(J),J=1,NOUTS)                                  STOR 52
C                   READ FROM CARD                                      STOR 53
      READ(05,500)  JNS                                                 STOR 54
  500 FORMAT(I10)                                                       STOR 55
C                   FIND OUTFLOW DATA FOR SELECTED EXT. ELEM. OF TRANSP.STOR 56
      DO 1000  J=1,NOUTS                                                STOR 57
 1000 IF(JN(J) .EQ. JNS)  GO TO 2000                                    STOR 58
      WRITE(06,699)  JNS                                                STOR 59
  699 FORMAT('0THE SELECTED EXTERNAL ELEMENT NUMBER,',                  STOR 60
     *       I3, ', IS NOT AVAILABLE FROM THE TRANSPORT MODEL',         STOR 61
     *       ' OUTPUT.  EXECUTION TERMINATED.')                         STOR 62
      STOP                                                              STOR 63
 2000   JS = J                                                          STOR 64
      WRITE(6,611)  JNS                                                 STOR 65
  611 FORMAT('0', 20X, 'INPUT TO TREATMENT MODEL SUPPLIED FROM ',       STOR 66
     *                 'TRANSPORT MODEL EXTERNAL ELEMENT NUMBER', I3)   STOR 67
C                   JN    = EXT. ELEM. NOS. OF TRANSPORT MODEL OUTFALLS STOR 68
C                   NOUTS = NO. OF OUTFALLS FROM TRANSPORT MODEL        STOR 69
C                   JNS   = JN OF OUTFALL TO BE TREATED                 STOR 70
C                   JS    = NO. OF OUTFALL FROM TRANS. MOD. TO BE TREATESTOR 71
C                   NPOLL = NO. OF POLLUTANTS                           STOR 72
C                   TRIBA = TOTAL TRIBUTARY AREA (ACRES)                STOR 73
      READ(5,501)  NRUNS, DESF                                          STOR 74
  501 FORMAT(I10, F10.2)                                                STOR 75
        DT     = DT/60.0                                                STOR 76
        CONVER = 1000000./(DT*60.*62.4)                                 STOR 77
        QQIFMX = 0.0                                                    STOR 78
C                   NRUNS = NO. OF DIFF. TREATMENT EXECS. TO BE RUN     STOR 79
C                           WITH TRANSPORT OUTPUT DATA                  STOR 80
C                   DESF = QDESYN/QQIFMX                                STOR 81
C                      FOR DESIGN STORM, SPECIFY DESF (PROGRAM FINDS QDESTOR 82
C                      FOR OTHER STORMS, READ IN QDESYN (SET DESF .LE. 0STOR 83
C                                                                       STOR 84
      WRITE(6,600)  NRUNS, DT, NDT, TRIBA, NOUTS, NPOLL, TZERO          STOR 85
  600 FORMAT('0', //, '0NUMBER OF RUNS            =', I10, /,           STOR 86
     *                '0TIME-STEP SIZE            =', F10.2, ' MIN,', /,STOR 87
     *                '0NO. TIME-STEPS MODELED    =',   I10, /,         STOR 88
     *                '0TRIBUTARY AREA            =', F10.2, ' ACRES',/,STOR 89
     *                '0NO. TRANSP. MOD. OUTFALLS =', I10, /,           STOR 90
     *                '0NO. OF POLLUTANTS         =', I10, /,           STOR 91
     *                '0TIME ZERO                 =', F10.1, ' SEC')    STOR 92
C                                                                       STOR 93
C                   NRUNS  = NO. OF TREATMENT SIMULATION RUNS MADE, THISSTOR 94
C                   DT     = TIME-STEP SIZE (MIN)                       STOR 95
C                   NDT    = NO. OF TIME-STEPS TO BE MODELED            STOR 96
C                   KDT = TIME-STEP NUMBER                              STOR 97
C                                                                       STOR 98
C------------------ READ INPUT HYDROGRAPHS AND POLLUTOGRAPHS -----------STOR 99
C                                                                       STOR100
C                   STANDARD UNITS FOR INPUT ARE CFS, LB/MIN & MPN/MIN  STOR101
 1100 DO 2222 KDT=1,NDT                                                 STOR102
      READ(NSTIN)  TIME(KDT),(QO(KDT,J),J=1,NOUTS),                     STOR103
     *             ((POLL(KDT,K,J),J=1,NOUTS),K=1,NPOLL)                STOR104
C                   STANDARD UNITS FOR INTERNAL COMPUTATIONS ARE        STOR105
C                       CFS, MG/L, CU.FT/DT, LB/DT, MPN/100ML, MPN/DT   STOR106
        QQARR(KDT) = QO(KDT,JS)                                         STOR107
        BDARR(KDT) = POLL(KDT,1,JS)*DT                                  STOR108
        SSARR(KDT) = POLL(KDT,2,JS)*DT                                  STOR109
        COARR(KDT) = POLL(KDT,3,JS)*DT                                  STOR110
      IF (QQARR(KDT) .GT. QQIFMX)  QQIFMX = QQARR(KDT)                  STOR111
 2222 CONTINUE                                                          STOR112
 3000 DO 7777  KRUN=1,NRUNS                                             STOR113
      WRITE(6,677)  KRUN                                                STOR114
  677 FORMAT('1-------  RUN NO.', I2, '  -------')                      STOR115
C                                                                       STOR116
C------------------ READ, CALC. AND WRITE ALL TREATMENT UNIT CHARACTERISSTOR117
C                                                                       STOR118
      CALL TRTDAT                                                       STOR119
C                                                                       STOR120
      IF (NFLAG .EQ. 0)  GO TO 9999                                     STOR121
C                                                                       STOR122
C------------------ FEED HYDROGRAPH(S) TO STORAGE UNIT(S) --------------STOR123
C                                                                       STOR124
C                                                                       STOR125
C                   4000-6666 IS MAIN DRIVING LOOP                      STOR126
C                                                                       STOR127
 4000 DO 6666  KDT=1,NDT                                                STOR128
C                                                                       STOR129
CCC                 IF STORAGE UNIT HAS FLOODED, TREAT SHOULDN'T BE CALLSTOR130
        QQIF = QQARR(KDT)                                               STOR131
        BDIF = BDARR(KDT)                                               STOR132
        SSIF = SSARR(KDT)                                               STOR133
        COIF = COARR(KDT)                                               STOR134
C                                                                       STOR135
      CALL TREAT                                                        STOR136
C                                                                       STOR137
        QO(KDT,JS)     = QQRL                                           STOR138
        POLL(KDT,1,JS) = BDRL/DT                                        STOR139
        POLL(KDT,2,JS) = SSRL/DT                                        STOR140
        POLL(KDT,3,JS) = CORL/DT                                        STOR141
CCC                 PRINT TABLES & WRITE OUTPUTS ON TAPE (DISC - IN ORIGSTOR142
C                   ***  -  PRESENTLY ONLY FOR RUN 1                    STOR143
      IF (KRUN .EQ. 1)  WRITE(NSTOUT)  TIME(KDT),(QO(KDT,J),J=1,NOUTS), STOR144
     *                  ((POLL(KDT,K,J),J=1,NOUTS),K=1,NPOLL)           STOR145
 6666 CONTINUE                                                          STOR146
      IF (ITABLE .EQ. 1)  CALL SPRINT                                   STOR147
C                                                                       STOR148
      CALL TRCOST                                                       STOR149
C                                                                       STOR150
 7777 CONTINUE                                                          STOR151
C                                                                       STOR152
 8000 WRITE(6,900)                                                      STOR153
  900 FORMAT('1 ')                                                      STOR154
C                                                                       STOR155
      GO TO 9999                                                        STOR156
C                                                                       STOR157
C------------------ ERROR MESSAGES -------------------------------------STOR158
C                                                                       STOR159
CC    GO TO 9999                                                        STOR160
C                                                                       STOR161
 9999 RETURN                                                            STOR162
      END                                                               STOR163
C=======================================================================STOR164
