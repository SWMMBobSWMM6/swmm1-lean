      SUBROUTINE BYPASS                                                 BYPA  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           BYPA  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       BYPA  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              BYPA  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    BYPA  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        BYPA  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTOF,TRIBA,SEDA,   BYPA  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, BYPA  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    BYPA  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     BYPA 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          BYPA 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  BYPA 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      BYPA 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      BYPA 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      BYPA 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         BYPA 16
C                                                                       BYPA 17
        WAOU(L) = WAIN(L)                                               BYPA 18
        QQOU(L) = QQIN(L)                                               BYPA 19
        WARM(L) = 0.0                                                   BYPA 20
        QQRM(L) = 0.0                                                   BYPA 21
        BDOU(L) = BDIN(L)                                               BYPA 22
        BCOU(L) = BCIN(L)                                               BYPA 23
        BDRM(L) = 0.0                                                   BYPA 24
        BCRM(L) = 0.0                                                   BYPA 25
        SSOU(L) = SSIN(L)                                               BYPA 26
        SCOU(L) = SCIN(L)                                               BYPA 27
        SSRM(L) = 0.0                                                   BYPA 28
        SCRM(L) = 0.0                                                   BYPA 29
C                                                                       BYPA 30
 9999 RETURN                                                            BYPA 31
      END                                                               BYPA 32
C=======================================================================BYPA 33
