      SUBROUTINE TRLINK                                                 TRLI  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           TRLI  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       TRLI  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              TRLI  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    TRLI  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        TRLI  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTOF,TRIBA,SEDA,   TRLI  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, TRLI  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    TRLI  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     TRLI 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          TRLI 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  TRLI 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      TRLI 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      TRLI 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      TRLI 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         TRLI 16
C                                                                       TRLI 17
        BDRMT(L)  = BDRMT(L) + BDRM(L)                                  TRLI 18
        SSRMT(L)  = SSRMT(L) + SSRM(L)                                  TRLI 19
        WARMT(L)  = WARMT(L) + WARM(L)                                  TRLI 20
        BDOUT(L)  = BDOUT(L) + BDOU(L)                                  TRLI 21
        SSOUT(L)  = SSOUT(L) + SSOU(L)                                  TRLI 22
        WAOUT(L)  = WAOUT(L) + WAOU(L)                                  TRLI 23
      IF (IRANGE .EQ. 0)  GO TO 5000                                    TRLI 24
      IF (QQRM(L) .GT. QQRMMX(L))  QQRMMX(L) = QQRM(L)                  TRLI 25
      IF (BCRM(L) .GT. BCRMMX(L))  BCRMMX(L) = BCRM(L)                  TRLI 26
      IF (SCRM(L) .GT. SCRMMX(L))  SCRMMX(L) = SCRM(L)                  TRLI 27
      IF (QQOU(L) .GT. QQOUMX(L))  QQOUMX(L) = QQOU(L)                  TRLI 28
      IF (BCOU(L) .GT. BCOUMX(L))  BCOUMX(L) = BCOU(L)                  TRLI 29
      IF (SCOU(L) .GT. SCOUMX(L))  SCOUMX(L) = SCOU(L)                  TRLI 30
      IF (QQRM(L) .LT. QQRMMN(L))  QQRMMN(L) = QQRM(L)                  TRLI 31
      IF (BCRM(L) .LT. BCRMMN(L))  BCRMMN(L) = BCRM(L)                  TRLI 32
      IF (SCRM(L) .LT. SCRMMN(L))  SCRMMN(L) = SCRM(L)                  TRLI 33
      IF (QQOU(L) .LT. QQOUMN(L))  QQOUMN(L) = QQOU(L)                  TRLI 34
      IF (BCOU(L) .LT. BCOUMN(L))  BCOUMN(L) = BCOU(L)                  TRLI 35
      IF (SCOU(L) .LT. SCOUMN(L))  SCOUMN(L) = SCOU(L)                  TRLI 36
        QQRMT(L) = QQRMT(L) + QQRM(L)                                   TRLI 37
        BCRMT(L) = BCRMT(L) + BCRM(L)                                   TRLI 38
        SCRMT(L) = SCRMT(L) + SCRM(L)                                   TRLI 39
        QQOUT(L) = QQOUT(L) + QQOU(L)                                   TRLI 40
        BCOUT(L) = BCOUT(L) + BCOU(L)                                   TRLI 41
        SCOUT(L) = SCOUT(L) + SCOU(L)                                   TRLI 42
 5000 IF (L .EQ. 7)  GO TO 9999                                         TRLI 43
C                                                                       TRLI 44
        WAIN(L+1) = WAOU(L)                                             TRLI 45
        QQIN(L+1) = QQOU(L)                                             TRLI 46
        BDIN(L+1) = BDOU(L)                                             TRLI 47
        BCIN(L+1) = BCOU(L)                                             TRLI 48
        SSIN(L+1) = SSOU(L)                                             TRLI 49
        SCIN(L+1) = SCOU(L)                                             TRLI 50
C                                                                       TRLI 51
 9999 RETURN                                                            TRLI 52
      END                                                               TRLI 53
C=======================================================================TRLI 54
