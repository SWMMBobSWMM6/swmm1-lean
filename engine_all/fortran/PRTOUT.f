      SUBROUTINE PRTOUT                                                 PRTO  1
C                                                                       PRTO  2
C                                       PRINTING OUTPUT ROUTINE         PRTO  3
C                                                                       PRTO  4
C                                       HYDRODYNAMICS PROGRAM           PRTO  5
C                                       SPECIFICATION STATEMENTS        PRTO  6
C                                                                       PRTO  7
C                                                                       PRTO  8
C                                       CONTROL                         PRTO  9
C                                                                       PRTO 10
      COMMON /CONTR/ N5,N6,N20,N21,  NTCYC,NQCYC,NHCYC,  NT,NQSWRT      PRTO 11
     1,  DELTQ,DELT,TZERO,   ISWCH(10)                                  PRTO 12
C                                                                       PRTO 13
C                                       GENERAL                         PRTO 14
C                                                                       PRTO 15
      COMMON  ALPHA(30),  NJ,NC,   ICYC,KCYC,NCYC,   WIND,WDIR,EVAP     PRTO 16
     1,  PRECP(50),NEXIT                                                PRTO 17
C                                                                       PRTO 18
C                                       JUNCTIONS                       PRTO 19
C                                                                       PRTO 20
      COMMON  H(100),HN(100),HT(100),HBAR(100),HAVE(100)                PRTO 21
     1,  NCHAN(100,8),IPOINT(100,8),AS(100),VOL(100),X(100),Y(100)      PRTO 22
     2,  DEP(100),COF(100),QIN(100),QOU(100),QINST(100)                 PRTO 23
     3,  QINBAR(100),QOUBAR(100)                                        PRTO 24
C                                                                       PRTO 25
C                                       CHANNELS                        PRTO 26
C                                                                       PRTO 27
      COMMON LEN(225),NJUNC(225,2),B(225),R(225),A(225),AT(225),AK(225) PRTO 28
     1,   Q(225),QBAR(225),QAVE(225), V(225),VT(225),VBAR(225)          PRTO 29
     2, FWIND(225),NUMCH(225),NTEMP(8)                                  PRTO 30
     3,NCLOS(225)                                                       PRTO 31
C                                                                       PRTO 32
C                                       PRINTOUT AND PLOTTING           PRTO 33
C                                                                       PRTO 34
      COMMON   NPRT,IPRT,   NHPRT,JPRT(50),PRTH(30,50)                  PRTO 35
     1,  NQPRT,CPRT(50),PRTV(30,50),PRTQ(30,50),  IDUM(12),ICOL(10)     PRTO 36
     2,  LTIME,  NPLT,NPDEL,JPLT(50),HPLT(50)                           PRTO 37
C                                                                       PRTO 38
C                                       STAGE-TIME COEFFICIENTS         PRTO 39
C                                                                       PRTO 40
      COMMON YY(50) ,TT(50) ,AA(10),XX(10),SXX(10,10),SXY(10)           PRTO 41
     1,A1,A2,A3,A4,A5,A6,A7,PERIOD,JGW                                  PRTO 42
C                                                                       PRTO 43
C                                       STORMWATER                      PRTO 44
C                                                                       PRTO 45
      COMMON  TITLE(30),NJSW,QE(20,2),JSW(20)                           PRTO 46
     2, RAIN(100),INTIME(100),INRAIN,JBOUND(20),JJBOUN                  PRTO 47
C                                                                       PRTO 48
C                                       TAPES                           PRTO 49
C                                                                       PRTO 50
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            PRTO 51
C                                                                       PRTO 52
C                                       TYPE DESIGNATIONS               PRTO 53
C                                                                       PRTO 54
      INTEGER CPRT                                                      PRTO 55
      REAL LEN                                                          PRTO 56
  100 FORMAT(1H115A4,20X,31HWATER RESOURCES ENGINEERS, INC./1H 15A4,20X,PRTO 57
     124HWALNUT CREEK, CALIFORNIA/1H  80X,29HRECEIVING WATER HYDRODYNAMIPRTO 58
     2CS//)                                                             PRTO 59
      DO 220 I=1,NHPRT,6                                                PRTO 60
      WRITE (6,100) ALPHA                                               PRTO 61
      WRITE (N6,102) TITLE                                              PRTO 62
  102 FORMAT(1H0,30A4)                                                  PRTO 63
      WRITE (N6,104) NT                                                 PRTO 64
  104 FORMAT (7H0DAY IS,I4)                                             PRTO 65
      WRITE (6,106)                                                     PRTO 66
  106 FORMAT (125H0  * * * * * * * * * * * * * * * * * * * *   T I M E  PRTO 67
     1H I S T O R Y  O F  S T A G E   * * * * * * * * * * * * * * * * * PRTO 68
     2* * *)                                                            PRTO 69
      WRITE(6,108) JPRT(I),JPRT(I+1),JPRT(I+2),JPRT(I+3),JPRT(I+4),     PRTO 70
     1 JPRT(I+5)                                                        PRTO 71
  108 FORMAT (1H0,23X,9H JUNCTION,I5,13H     JUNCTION,I5,13H     JUNCTIOPRTO 72
     1N,I5,13H     JUNCTION,I5,13H     JUNCTION,I5,13H     JUNCTION     PRTO 73
     2,I5/12H        HOUR,11X,101H HEAD(FEET)        HEAD(FEET)        HPRTO 74
     3EAD(FEET)        HEAD(FEET)        HEAD(FEET)        HEAD(FEET)/) PRTO 75
      T=TZERO-DELT*FLOAT(NHCYC)                                         PRTO 76
      LT=MIN0(I+5,NHPRT)                                                PRTO 77
      DO 220 L=1,LTIME                                                  PRTO 78
      T=T+DELT*FLOAT(NHCYC)                                             PRTO 79
      HOUR=T/3600.                                                      PRTO 80
  220 WRITE(6,110) HOUR,(PRTH(L,K),K=I,LT)                              PRTO 81
  110 FORMAT(1H ,F10.2,8X,F14.4,5F18.4)                                 PRTO 82
C                                                                       PRTO 83
C                                       PRINT FLOWS AND VELOCITIES      PRTO 84
C                                                                       PRTO 85
      DO 240 I=1,NQPRT,6                                                PRTO 86
      WRITE (6,100) ALPHA                                               PRTO 87
      WRITE (N6,102) TITLE                                              PRTO 88
      WRITE (N6,104) NT                                                 PRTO 89
      WRITE (6,112)                                                     PRTO 90
  112 FORMAT (125H0  * * * * * * * * * * * * * * *  T I M E  H I S T O RPRTO 91
     1 Y  O F  F L O W  A N D  V E L O C I T Y  * * * * * * * * * * * * PRTO 92
     2* * *)                                                            PRTO 93
      DO 230 IC=1,6                                                     PRTO 94
      JC=I-1+IC                                                         PRTO 95
      NX=CPRT(JC)                                                       PRTO 96
      IF(JC.GT.NQPRT)  NX=CPRT(NQPRT)                                   PRTO 96A
      IDUM(2*IC-1)= IABS(NJUNC(NX,1))                                   PRTO 97
      IDUM(2*IC)  = IABS(NJUNC(NX,2))                                   PRTO 98
  230 CONTINUE                                                          PRTO 99
      WRITE(6,114) (IDUM(IC),IC=1,12)                                   PRTO100
  114 FORMAT(1H0,18X,6(10H   CHANNEL,I3,I4)/                            PRTO101
     2,6X,114H HOUR              FLOW  VEL.       FLOW  VEL.       FLOW PRTO102
     3 VEL.       FLOW  VEL.       FLOW  VEL.       FLOW  VEL.,/,24X    PRTO103
     4 ,97H (CFS) (FPS)      (CFS) (FPS)      (CFS) (FPS)      (CFS) (FPPRTO104
     5S)      (CFS) (FPS)      (CFS) (FPS),/)                           PRTO105
      T=TZERO-DELT*FLOAT(NHCYC)                                         PRTO106
      LT=MIN0(I+5,NQPRT)                                                PRTO107
      DO 240 L=1,LTIME                                                  PRTO108
      T=T+DELT*FLOAT(NHCYC)                                             PRTO109
      HOUR=T/3600.                                                      PRTO110
  240 WRITE(6,116) HOUR,(PRTQ(L,K),PRTV(L,K),K=I,LT)                    PRTO111
  116 FORMAT (1H ,F10.2,8X,6(F10.0,F7.2))                               PRTO112
      IF (NEXIT.EQ.1) STOP 3333                                         PRTO113X
      DO 260 I = 1,NHPRT                                                PRTO114
      PRTH(1,I) = PRTH(LTIME,I)                                         PRTO115
  260 CONTINUE                                                          PRTO116
      DO 280 I = 1,NQPRT                                                PRTO117
      PRTQ(1,I) = PRTQ(LTIME,I)                                         PRTO118
      PRTV(1,I) = PRTV(LTIME,I)                                         PRTO119
  280 CONTINUE                                                          PRTO120
      NTINT=1                                                           PRTO121
      CALL OUTPUT(NTINT)                                                PRTO122
      IF(NJSW.GT.0)                                                     PRTO123
     1WRITE(N6,118) (JSW(L),L=1,NJSW)                                   PRTO124
  118 FORMAT(33H1HYDROGRAPH INPUT NODES TO SYSTEM,//(6X,10I10))         PRTO125
      RETURN                                                            PRTO126
      END                                                               PRTO127
