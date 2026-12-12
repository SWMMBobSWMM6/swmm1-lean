      SUBROUTINE HIGHRF                                                 HIGH  1
      COMMON  CONVER,KHOUR,KMIN,L,KMOD,NFLAG,BIG,HEAD1,HEAD2,           HIGH  2
     *  QDESYN,QQIF,WAOU(7),WAIN(7),QQOU(7),QQIN(7),WARM(7),QQRL,       HIGH  3
     *  BDIF,QQRM(7),BDOU(7),BDIN(7),BCOU(7),BCIN(7),BDRL,              HIGH  4
     *  SSIF,SSIN(7),SSOU(7),SCOU(7),SCIN(7),SSRM(7),SSRL,COIF,CORL,    HIGH  5
     *  ADEPTH(11),AASURF(11),ITREAT(7),ISTOR,IPRINT,ICOST,HRFD,        HIGH  6
     *  MODSIZ,ICHEM,ICL2,SCREEN,QQIFMX,DESF,IRANGE,KNTOF,TRIBA,SEDA,   HIGH  7
     *  SQM,SREFFH,BREFFH,NUNITH,UAREAH,OPRAMA,ICHEMH,HM,VOLDAF,ITABLE, HIGH  8
     *  MODCST,TOTCST,RECIRC,OVRDAF,TSURFA,OVRSED,NSED,JM(7),WTRMT5,    HIGH  9
     *  NSCRN,SCRCAP,SUAREA,FAREAB,NMS,AREAMS,VOLCON,VOLSED,ALUMUT,     HIGH 10
     *  BDINT(7),SSINT(7),WAINT(7),BDOUT(7),SSOUT(7),WAOUT(7),          HIGH 11
     *  WARMT(7),BDRMT(7),SSRMT(7),CHEMUT(8),CL2UT(8),QMOD(20),WTRMT1,  HIGH 12
     *  QQRMT(7),QQOUT(7),QQRMMX(7),QQOUMX(7),QQRMMN(7),QQOUMN(7),      HIGH 13
     *  BCRMT(7),BCOUT(7),BCRMMX(7),BCOUMX(7),BCRMMN(7),BCOUMN(7),      HIGH 14
     *  SCRMT(7),SCOUT(7),SCRMMX(7),SCOUMX(7),SCRMMN(7),SCOUMN(7),      HIGH 15
     *  BDRM(7),BCRM(7),SCRM(7)                                         HIGH 16
      COMMON  /TBLK/DT,NDT,KDT                                          HIGH 17
C                                                                       HIGH 18
CC                  ACCORDING TO AJB, THIS SUBROUTINE                   HIGH 19
CC                  IS ONLY VALID FOR DT = 10 MIN.                      HIGH 20
CC                  FIX UP FOR TIME GIVEN IN SUBRT. TRCHEK              HIGH 21
CC                                                                      HIGH 22
      IF (KDT .GT. 1)  GO TO 4300                                       HIGH 23
      ASSIGN 4310 TO LABEL                                              HIGH 24
        NDTBW  = HRFD*NUNITH - 1.0                                      HIGH 25
        SBOD   = 0.0                                                    HIGH 26
        S      = 0.0                                                    HIGH 27
C                   S      = SOLIDS HELD IN FILTER (LB/SQ.FT)           HIGH 28
C                                                                       HIGH 29
 4300 GO TO LABEL,(4310,4320,4330,4340,4350)                            HIGH 30
C                   INITIALLY, BEFORE ANY BACKWASH IS NECESSARY         HIGH 31
 4310   FACTOR  = S*20.0/SQM                                            HIGH 32
      IF (FACTOR .GT. 1.0)  FACTOR = 1.0                                HIGH 33
        SREFF   = 0.5*SREFFH*(1.0 + FACTOR)                             HIGH 34
        BREFF   = 0.5*BREFFH*(1.0 + FACTOR)                             HIGH 35
C                                                                       HIGH 36
        SCOU(4) = SCIN(4)*(1.0 - SREFF)                                 HIGH 37
        BCOU(4) = BCIN(4)*(1.0 - BREFF)                                 HIGH 38
        QQOU(4) = QQIN(4)                                               HIGH 39
        OPRA    = 449.0*QQIN(4)/(NUNITH*UAREAH)                         HIGH 40
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(DT/1440.0)           HIGH 41
        S       = S + DS                                                HIGH 42
        HO      = ((OPRA/OPRAMA)**1.18)*0.40*HM                         HIGH 43
        HCL     = (OPRA/OPRAMA)*(S/SQM)*0.60*HM                         HIGH 44
        H       = HO + HCL                                              HIGH 45
C                                                                       HIGH 46
        H1      = HM*0.90*(NUNITH - 1)/NUNITH                           HIGH 47
      IF (H .GE. H1)  ASSIGN 4320 TO LABEL                              HIGH 48
        QQRM(4) = 0.0                                                   HIGH 49
        BCRM(4) = BIG                                                   HIGH 50
        SCRM(4) = BIG                                                   HIGH 51
      GO TO 4390                                                        HIGH 52
C                   FIRST TIMESTEP OF BACKWASH                          HIGH 53
 4320   KDTBW   = 0                                                     HIGH 54
      ASSIGN 4330 TO LABEL                                              HIGH 55
        S1      = 0.0                                                   HIGH 56
        OPRA    = 449.0*QQIN(4)/(UAREAH*(NUNITH-1))                     HIGH 57
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(DT/1440.0)           HIGH 58
        S       = S + DS                                                HIGH 59
        SCOU(4) = SCIN(4)*(1.0 - SREFF)                                 HIGH 60
        BCOU(4) = BCIN(4)*(1.0 - BREFF)                                 HIGH 61
 4325   QQRM(4) = (UAREAH*15.0)/449.0                                   HIGH 62
        QQOU(4) = QQIN(4) - QQRM(4)                                     HIGH 63
        SCRM(4) = UAREAH*S*1440.0/(10.0*QQRM(4)*0.646*8.35)             HIGH 64
        DBOD    = BCIN(4)*BREFF*(OPRA/659.0)*8.35*(10.0/1440.0)         HIGH 65
        SBOD    = SBOD + DBOD                                           HIGH 66
        BCRM(4) = UAREAH*SBOD*1440.0/(10.0*QQRM(4)*0.646*8.35)          HIGH 67
      GO TO 4390                                                        HIGH 68
C                   SUBSEQUENT TIMESTEPS OF BACKWASH                    HIGH 69
 4330   KDTBW   = KDTBW + 1                                             HIGH 70
      IF (KDTBW .GE. NDTBW)  ASSIGN 4340 TO LABEL                       HIGH 71
        SREFF2  = (0.5 + NUNITH - 1.0)*SREFF/NUNITH                     HIGH 72
        BREFF2  = (0.5 + NUNITH - 1.0)*BREFF/NUNITH                     HIGH 73
        SCOU(4) = SCIN(4)*(1.0 - SREFF2)                                HIGH 74
        BCOU(4) = BCIN(4)*(1.0 - BREFF2)                                HIGH 75
        DS      = SCIN(4)*SREFF*(OPRA/695.0)*8.35*(10.0/1440.0)         HIGH 76
        S       = S + DS                                                HIGH 77
        FACTR1  = S1*20.0/SQM                                           HIGH 78
      IF (FACTR1 .GE. 1.0)  FACTR1 = 1.0                                HIGH 79
        SREFF1  = 0.5*SREFF*(1.0 + FACTR1)                              HIGH 80
        DS1     = SCIN(4)*SREFF1*(OPRA/695.0)*8.35*(10.0/1440.0)        HIGH 81
        S1      = S1 + DS1                                              HIGH 82
      GO TO 4325                                                        HIGH 83
C                   FIRST TIMESTEP AFTER BACKWASH COMPLETED             HIGH 84
 4340 ASSIGN 4350 TO LABEL                                              HIGH 85
        SREFF2  = (0.5 + NUNITH - 1.0)*SREFF/NUNITH                     HIGH 86
        BREFF2  = (0.5 + NUNITH - 1.0)*BREFF/NUNITH                     HIGH 87
        SCOU(4) = SCIN(4)*(1.0 - SREFF2)                                HIGH 88
        BCOU(4) = BCIN(4)*(1.0 - BREFF2)                                HIGH 89
        QQRM(4) = 0.0                                                   HIGH 90
        QQOU(4) = QQIN(4)                                               HIGH 91
        DS1     = SCIN(4)*SREFF1*(OPRA/695.0)*8.35*(10.0/1440.0)        HIGH 92
        S1      = S1 + DS1                                              HIGH 93
        SCRM(4) = BIG                                                   HIGH 94
        BCRM(4) = BIG                                                   HIGH 95
      GO TO 4390                                                        HIGH 96
C                   SUBSEQUENT TIMESTEPS AFTER BACKWASH COMPLETION      HIGH 97
 4350   FACTOR  = 1.0                                                   HIGH 98
        SREFF   = 0.5*SREFFH*(1.0 + FACTOR)                             HIGH 99
        BREFF   = 0.5*BREFFH*(1.0 + FACTOR)                             HIGH100
        SCOU(4) = SCIN(4)*(1.0 - SREFF)                                 HIGH101
        BCOU(4) = BCIN(4)*(1.0 - BREFF)                                 HIGH102
        QQOU(4) = QQIN(4)                                               HIGH103
        OPRA    = 449.0*QQIN(4)/(NUNITH*UAREAH)                         HIGH104
        DS1     = SCIN(4)*SREFF1*(OPRA/695.0)*8.35*(10.0/1440.0)        HIGH105
        S1      = S1 + DS1                                              HIGH106
        QQRM(4) = 0.0                                                   HIGH107
        SCRM(4) = BIG                                                   HIGH108
        BCRM(4) = BIG                                                   HIGH109
        HO      = ((OPRA/OPRAMA)**1.18)*0.40*HM                         HIGH110
        HCL     = (OPRA/OPRAMA)*(S1/SQM)*0.60*HM                        HIGH111
        H       = HO + HCL                                              HIGH112
      IF (H .LT. HM)  GO TO 4390                                        HIGH113
        SBOD    = 0.0                                                   HIGH114
        S       = S1                                                    HIGH115
      ASSIGN 4320 TO LABEL                                              HIGH116
C                                                                       HIGH117
C                   ALL TIMESTEPS                                       HIGH118
 4390   BDOU(4) = QQOU(4)*BCOU(4)*0.646*8.35*DT/1440.0                  HIGH119
        SSOU(4) = QQOU(4)*SCOU(4)*0.646*8.35*DT/1440.0                  HIGH120
        BDRM(4) = BDIN(4) - BDOU(4)                                     HIGH121
        SSRM(4) = SSIN(4) - SSOU(4)                                     HIGH122
        WARM(4) = QQRM(4)*DT*60.0                                       HIGH123
        WAOU(4) = WAIN(4) - WARM(4)                                     HIGH124
C                  DOSE POLYMERS AT 4 MG/L AND ALUM AT 150 MG/L         HIGH125
        CHEMUH = QQIN(4)*0.646*8.35*4.0*DT/1440.0                       HIGH126
        ALUMUH = QQIN(4)*0.646*8.35*150.0*DT/1440.0                     HIGH127
        CHEMUT(4) = CHEMUT(4) + CHEMUH                                  HIGH128
        ALUMUT    = ALUMUT    + ALUMUH                                  HIGH129
C                                                                       HIGH130
      RETURN                                                            HIGH131
      END                                                               HIGH132
C=======================================================================HIGH133
