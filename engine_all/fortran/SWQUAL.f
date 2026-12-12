      SUBROUTINE SWQUAL                                                 SWQU  1
C                                                                       SWQU  2
C                                       RECEIVING WATER QUALITY         SWQU  3
C                                                                       SWQU  4
C                                                                       SWQU  5
C                                       SPECIFICATION STATEMENTS        SWQU  6
C                                                                       SWQU  7
C                                       GENERAL AND CONTROL             SWQU  8
C                                                                       SWQU  9
      COMMON JGW,NTC,NQCYC,DELTQ,QE,QF,ALPHA(30),TITLSW(30),ICOL(10)    SWQU 10
     1 ,ISWCH(10),REAER(6),DECAY(6),XR(6),XME(6),XMF(6),XMEO(6)         SWQU 11
     2 ,N5,N6,N10,N20,N30,N40,NSTART,XRQD                               SWQU 12
C                                                                       SWQU 13
C                                       JUNCTIONS                       SWQU 14
C                                                                       SWQU 15
      COMMON NJ,NCHAN(100,8),QIN(100),QOU(100),VOL(100),VOLO(100)       SWQU 16
     1 ,AS(100)                                                         SWQU 17
C                                                                       SWQU 18
C                                       CHANNELS                        SWQU 19
C                                                                       SWQU 20
      COMMON NC,NJUNC(225,2),Q(225),LEN(225),U(225)                     SWQU 21
C                                                                       SWQU 22
C                                       STORMWATER                      SWQU 23
C                                                                       SWQU 24
      COMMON NJSW,JSW(20)                                               SWQU 25
     1,MJSW,ISW(20),TT(2),CT(6,20,2),INSTM                              SWQU 26
C                                                                       SWQU 27
C                                       QUALITY                         SWQU 28
C                                                                       SWQU 29
      COMMON KCON,KCONO,C2(6),CS(6),ICON(6),CSAT(6),C(100,6),SUMC(100,6)SWQU 30
     1 ,CMAX(100,6),CMIN(100,6),MADD(100,6),DCDT(100,6),CE(6,20,2)      SWQU 31
     2 ,TE( 6),TEP( 6),SLOPE(20),CSPIN(100,6),TITLE(6,6),TEO(6)         SWQU 32
C                                                                       SWQU 33
C                                       PRINTING                        SWQU 34
C                                                                       SWQU 35
      COMMON NQPRT,ITCPRT,LQCPRT,NSTPRT,NQCTOT,ISKIP,MSTPRT,NPRT,KPRT   SWQU 36
C                                                                       SWQU 37
C                                                                       SWQU 38
C                                       TAPES                           SWQU 39
C                                                                       SWQU 40
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            SWQU 41
C                                                                       SWQU 42
C                                       START PROGRAM                   SWQU 43
C                                       INPUT ROUTINE                   SWQU 44
C                                                                       SWQU 45
      REAL MADD,LEN                                                     SWQU 46
      N20 = NSCRAT(1)                                                   SWQU 47
      INSTM=0                                                           SWQU 48
C                                                                       SWQU 49
C                                       CALL TO SUBROUTINE INQUAL       SWQU 50
C                                                                       SWQU 51
      CALL INQUAL                                                       SWQU 52
C                                                                       SWQU 53
C                                       MAIN QUALITY LOOP               SWQU 54
C                                                                       SWQU 55
      DO 751 NTAG=NSTART,NTC                                            SWQU 56
      REWIND N10                                                        SWQU 57
      NSTPRT = NTAG                                                     SWQU 58
C                                                                       SWQU 59
C                                                                       SWQU 60
C                                       CALL TO QUALITY CYCLE SUBROUTINESWQU 61
C                                                                       SWQU 62
      CALL LOOPQL                                                       SWQU 63
      INSTM=INSTM+1                                                     SWQU 64
C                                                                       SWQU 65
C                                       PRINT DAY AVERAGE CONCENTRATIONSSWQU 66
C                                                                       SWQU 67
      DO 359 J = 1,NJ                                                   SWQU 68
      DO 359 KC=1,KCON                                                  SWQU 69
  359 SUMC(J,KC)=(SUMC(J,KC)-0.5*C(J,KC))/NQCYC                         SWQU 70
      IF (NTAG.LT.KPRT) GO TO 3220                                      SWQU 71
      IF (NTAG.GT.KPRT.AND.KPRT.EQ.1) GO TO 1600                        SWQU 72
      GO TO 4300                                                        SWQU 73
 1600 WRITE(N6,3030)                                                    SWQU 74
 3030  FORMAT(42H KPRT IS ALWAYS GOING TO BE LESS THAN NTAG)            SWQU 75
      STOP 5555                                                         SWQU 76X
 4300 CONTINUE                                                          SWQU 77
      KPRT=KPRT+NPRT                                                    SWQU 78
  752 CONTINUE                                                          SWQU 79
      DO 322 KC=1,KCON                                                  SWQU 80
      WRITE (N6,4100) TITLSW                                            SWQU 81
 4100 FORMAT(1H115A4,15A4)                                              SWQU 82
      WRITE(6,101) ALPHA                                                SWQU 83
  101 FORMAT(1H015A4,36X,32H WATER RESOURCES ENGINEERS, INC./           SWQU 84
     1       1H 15A4,36X,25H WALNUT CREEK, CALIFORNIA/                  SWQU 85
     2       1H      96X,28H DYNAMIC STORM WATER QUALITY//)             SWQU 86
      WRITE (6,321) NTAG,KC,(TITLE(II,KC),II=1,6),ICOL                  SWQU 87
  321 FORMAT('0'10X,'AVERAGE JUNCTION CONCENTRATIONS DURING TIDAL OR TIMSWQU 88
     1E CYCLE'I4,', CONSTITLENT NUMBER'I3,5X,6A4//9X,10I10/'    JUNCTIONSWQU 89
     2')                                                                SWQU 90
      DO 110 I=1,NJ,10                                                  SWQU 91
      L=MIN0(I+9,NJ)                                                    SWQU 92
  110 WRITE (6,111) I,L,(SUMC(J,KC),J=I,L)                              SWQU 93
  111 FORMAT(I4,5H  TO ,I3,1X,10E10.4)                                  SWQU 94
      IF(ISWCH(2).EQ.1) GO TO 322                                       SWQU 95
      WRITE (6,112)                                                     SWQU 96
  112 FORMAT('0'50X,'MAXIMUMS'/'   JUNCTION')                           SWQU 97
      DO 113 I=1,NJ,10                                                  SWQU 98
      L=MIN0(I+9,NJ)                                                    SWQU 99
  113 WRITE (6,111) I,L,(CMAX(J,KC),J=I,L)                              SWQU100
      WRITE (6,114)                                                     SWQU101
  114 FORMAT('0'50X,'MINIMUMS'/'   JUNCTION')                           SWQU102
      DO 115 I=1,NJ,10                                                  SWQU103
      L=MIN0(I+9,NJ)                                                    SWQU104
  115 WRITE (6,111) I,L,(CMIN(J,KC),J=I,L)                              SWQU105
  322 CONTINUE                                                          SWQU106
C                                                                       SWQU107
C                                       RESET SUMS FOR NEXT DAY CYCLE   SWQU108
C                                                                       SWQU109
 3220 CONTINUE                                                          SWQU110
      DO 323 J=1,NJ                                                     SWQU111
      VOLO(J)=VOL(J)                                                    SWQU112
      DO 323 KC=1,KCON                                                  SWQU113
      CMAX(J,KC)=0.                                                     SWQU114
      CMIN(J,KC)=C(J,KC)                                                SWQU115
  323 SUMC(J,KC)=0.5*C(J,KC)                                            SWQU116
      IF (NTAG.EQ.NTC) GO TO 4140                                       SWQU117
      REWIND N10                                                        SWQU118
C                                                                       SWQU119
C                                       ISWCH 10 SET BY N30 READ-IN     SWQU120
C                                                                       SWQU121
      IF (ISWCH(10).EQ.1) GO TO 4140                                    SWQU122
      DO 4120 I=1,NQCYC                                                 SWQU123
      READ(N20) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU124
      WRITE(N10)NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU125
 4120 CONTINUE                                                          SWQU126
      REWIND N10                                                        SWQU127
 4140 CONTINUE                                                          SWQU128
C                                                                       SWQU129
C                                                                       SWQU130
C                                       END OF MAIN DO-LOOP             SWQU131
C                                                                       SWQU132
  751 CONTINUE                                                          SWQU133
      IF (ISWCH(3).EQ.1) GO TO 4160                                     SWQU134
      RETURN                                                            SWQU135
C                                                                       SWQU136
C                                       WRITE A RESTART TAPE            SWQU137
C                                                                       SWQU138
 4160 CONTINUE                                                          SWQU139
      WRITE (N40) JGW,KCON,KCONO,NTC,NPRT,NJSW,TITLE,C2,CS,ICON,CSAT,   SWQU140
     1 REAER,DECAY,XR,XME,XMF,XMEO,(VOLO(J),(C(J,K),SUMC(J,K),          SWQU141
     2 MADD(J,K),CMAX(J,K),CMIN(J,K),K=1,KCON),J=1,NJ)                  SWQU142
      DO 4465 I=1,NQCYC                                                 SWQU143
      REWIND N10                                                        SWQU144
      READ(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU145
      WRITE(N40)NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     SWQU146
 4465 CONTINUE                                                          SWQU147
      END FILE N40                                                      SWQU148
      REWIND N40                                                        SWQU149
      RETURN                                                            SWQU150
      END                                                               SWQU151
