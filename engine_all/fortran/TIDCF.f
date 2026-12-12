      SUBROUTINE TIDCF(KO,NI,MAXIT,NCHTID)                              TIDC  1
C                                                                       TIDC  2
C                                       STAGE TIME COEFFICIENTS         TIDC  3
C                                       HYDRODYNAMICS PROGRAM           TIDC  4
C                                       SPECIFICATION STATEMENTS        TIDC  5
C                                                                       TIDC  6
C                                                                       TIDC  7
C                                       CONTROL                         TIDC  8
C                                                                       TIDC  9
      COMMON /CONTR/ N5,N6,N20,N21,  NTCYC,NQCYC,NHCYC,  NT,NQSWRT      TIDC 10
     1,  DELTQ,DELT,TZERO,   ISWCH(10)                                  TIDC 11
C                                                                       TIDC 12
C                                       GENERAL                         TIDC 13
C                                                                       TIDC 14
      COMMON  ALPHA(30),  NJ,NC,   ICYC,KCYC,NCYC,   WIND,WDIR,EVAP     TIDC 15
     1,  PRECP(50),NEXIT                                                TIDC 16
C                                                                       TIDC 17
C                                       JUNCTIONS                       TIDC 18
C                                                                       TIDC 19
      COMMON  H(100),HN(100),HT(100),HBAR(100),HAVE(100)                TIDC 20
     1,  NCHAN(100,8),IPOINT(100,8),AS(100),VOL(100),X(100),Y(100)      TIDC 21
     2,  DEP(100),COF(100),QIN(100),QOU(100),QINST(100)                 TIDC 22
     3,  QINBAR(100),QOUBAR(100)                                        TIDC 23
C                                                                       TIDC 24
C                                       CHANNELS                        TIDC 25
C                                                                       TIDC 26
      COMMON LEN(225),NJUNC(225,2),B(225),R(225),A(225),AT(225),AK(225) TIDC 27
     1,   Q(225),QBAR(225),QAVE(225), V(225),VT(225),VBAR(225)          TIDC 28
     2, FWIND(225),NUMCH(225),NTEMP(8)                                  TIDC 29
     3,NCLOS(225)                                                       TIDC 30
C                                                                       TIDC 31
C                                       PRINTOUT AND PLOTTING           TIDC 32
C                                                                       TIDC 33
      COMMON   NPRT,IPRT,   NHPRT,JPRT(50),PRTH(30,50)                  TIDC 34
     1,  NQPRT,CPRT(50),PRTV(30,50),PRTQ(30,50),  IDUM(12),ICOL(10)     TIDC 35
     2,  LTIME,  NPLT,NPDEL,JPLT(50),HPLT(50)                           TIDC 36
C                                                                       TIDC 37
C                                       STAGE-TIME COEFFICIENTS         TIDC 38
C                                                                       TIDC 39
      COMMON YY(50) ,TT(50) ,AA(10),XX(10),SXX(10,10),SXY(10)           TIDC 40
     1,A1,A2,A3,A4,A5,A6,A7,PERIOD,JGW                                  TIDC 41
C                                                                       TIDC 42
C                                       STORMWATER                      TIDC 43
C                                                                       TIDC 44
      COMMON TITLE(30),NJSW,QE(20,2),JSW(20)                            TIDC 45
     2, RAIN(100),INTIME(100),INRAIN,JBOUND(20),JJBOUN                  TIDC 46
C                                                                       TIDC 47
C                                       TAPES                           TIDC 48
C                                                                       TIDC 49
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            TIDC 50
C                                                                       TIDC 51
C                                                                       TIDC 52
C                                       TIDE COEFFICIENTS               TIDC 53
C                                                                       TIDC 54
C                                                                       TIDC 55
C                                       TYPE DESIGNATION                TIDC 56
C                                                                       TIDC 57
      INTEGER CPRT                                                      TIDC 58
      REAL LEN                                                          TIDC 59
C                                                                       TIDC 60
C                                       TIDAL CURVE FIT, 7 TERM         TIDC 61
C                                       SINUSOIDAL EQUATION             TIDC 62
C                                                                       TIDC 63
      WRITE (N6,140) KO,NI,MAXIT,NCHTID                                 TIDC 64
  140 FORMAT  (7H0 KO IS,I3,19H NUMBER OF TERMS IS,I4,32H MAXIMUM NUMBERTIDC 65
     1 OF ITERATIONS IS,I4,21H TIDE CHECK SWITCH IS,I2)                 TIDC 66
C                                       IF KO EQUALS ONE, PROGRAM WILL  TIDC 67
C                                       READ FOUR POINTS OF INFORMATION TIDC 68
C                                       AND EXPAND THEM FOR A FULL TIDE TIDC 69
C                                                                       TIDC 70
C                                       NT IS THE NUMBER OF INFORMATION TIDC 71
C                                       POINTS                          TIDC 72
C                                       MAXIT IS THE MAXIMUM NUMBER OF  TIDC 73
C                                       ITERATIONS                      TIDC 74
C                                       IF NCHTID EQUALS ONE, TIDAL     TIDC 75
C                                       INPUT-OUTPUT WILL BE PRINTED    TIDC 76
C                                                                       TIDC 77
C                                       DELTA IS THE ACCURACY           TIDC 78
C                                       LIMIT IN FEET                   TIDC 79
C                                                                       TIDC 80
      DELTA = 0.005                                                     TIDC 81
      NTT=7                                                             TIDC 82
      W = 2.*3.14159 /PERIOD                                            TIDC 83
      IF(KO.EQ.0) GO TO 225                                             TIDC 84
      TT(50) =TT(1)+PERIOD                                              TIDC 85
      YY(50)=YY(1)                                                      TIDC 86
      DO 220 I=1,4                                                      TIDC 87
      J=I+1                                                             TIDC 88
      IF (J.GT.4) J=50                                                  TIDC 89
      NI=NI+1                                                           TIDC 90
      TT(NI)=(3.*TT(I)+TT(J))/4.                                        TIDC 91
      YY(NI)=0.8535*YY(I)+0.1465*YY(J)                                  TIDC 92
      NI=NI+1                                                           TIDC 93
      TT(NI)=(TT(I)+TT(J))/2.                                           TIDC 94
      YY(NI)=(YY(I)+YY(J))/2.                                           TIDC 95
      NI=NI+1                                                           TIDC 96
      TT(NI)=(TT(I)+3.*TT(J))/4.                                        TIDC 97
      YY(NI)=0.1465*YY(I)+0.8535*YY(J)                                  TIDC 98
  220 CONTINUE                                                          TIDC 99
  225 CONTINUE                                                          TIDC100
      IF (NCHTID.NE.1) GO TO 240                                        TIDC101
      WRITE (N6,146)                                                    TIDC102
  146 FORMAT (29H0 NO.      TIME        VALUE  )                        TIDC103
      WRITE (N6,148) (I,TT(I), YY(I), I=1,NI)                           TIDC104
  148 FORMAT (I4, 2F12.3 )                                              TIDC105
  240 CONTINUE                                                          TIDC106
      DO 280 J=1,NTT                                                    TIDC107
      DO 260 K=1,NTT                                                    TIDC108
  260 SXX(K,J) = 0.                                                     TIDC109
      AA(J) = 0.                                                        TIDC110
  280 SXY(J) = 0.                                                       TIDC111
      NJ2 = NTT/2 + 1                                                   TIDC112
      DO 360 I = 1,NI                                                   TIDC113
      DO 320 J = 1,NTT                                                  TIDC114
      FJ1 = FLOAT(J-1)                                                  TIDC115
      FJ3 = FLOAT ( J-NJ2 )                                             TIDC116
      IF ( J.LE.NJ2 ) GO TO 300                                         TIDC117
      XX(J) = COS(FJ3*W*TT(I))                                          TIDC118
      GO TO 320                                                         TIDC119
  300 XX(J) = SIN(FJ1*W*TT(I))                                          TIDC120
      IF( J.EQ.1 )XX(J) = 1.                                            TIDC121
  320 SXY(J) = SXY(J) +XX(J) *YY(I)                                     TIDC122
      DO 340 J = 1,NTT                                                  TIDC123
      DO 340 K = 1,NTT                                                  TIDC124
  340 SXX(K,J) = SXX(K,J) +XX(K) *XX(J)                                 TIDC125
  360 CONTINUE                                                          TIDC126
      IT = 0                                                            TIDC127
  380 IT = IT + 1                                                       TIDC128
      DELMAX = 0.                                                       TIDC129
      DO 420 K = 1,NTT                                                  TIDC130
      SUM = 0.                                                          TIDC131
      DO 400 J = 1,NTT                                                  TIDC132
      IF (J.EQ.K) GO TO 400                                             TIDC133
      SUM = SUM -AA(J)*SXX(K,J)                                         TIDC134
  400 CONTINUE                                                          TIDC135
      SUM = (SUM+SXY(K))/SXX(K,K)                                       TIDC136
      DEL = ABS(SUM-AA(K))                                              TIDC137
      IF (DEL.GT.DELMAX ) DELMAX = DEL                                  TIDC138
  420 AA(K) = SUM                                                       TIDC139
      IF ( IT.GE.MAXIT ) GO TO 440                                      TIDC140
      IF (DELMAX.GT.DELTA ) GO TO 380                                   TIDC141
      GO TO 460                                                         TIDC142
  440 WRITE(N6,150)                                                     TIDC143
  150 FORMAT (69HCANNOT REACH DESIRED DELTA, INCREASE EITHER NI OR DELTATIDC144
     1 AND TRY AGAIN)                                                   TIDC145
      STOP 6666                                                         TIDC146X
  460 CONTINUE                                                          TIDC147
      A1 = AA(1)                                                        TIDC148
      A2 = AA(2)                                                        TIDC149
      A3 = AA(3)                                                        TIDC150
      A4 = AA(4)                                                        TIDC151
      A5 = AA(5)                                                        TIDC152
      A6 = AA(6)                                                        TIDC153
      A7 = AA(7)                                                        TIDC154
      IF (NCHTID.NE.1) GO TO 540                                        TIDC155
      WRITE (N6,152)                                                    TIDC156
  152 FORMAT (46H0      TIME    OBSERVED    COMPUTED      DIFF  )       TIDC157
      RES = 0.                                                          TIDC158
      DO 520 I = 1,NI                                                   TIDC159
      SUM = 0.                                                          TIDC160
      DO 500 J = 2,NTT                                                  TIDC161
      FJ1 = FLOAT ( J-1 )                                               TIDC162
      FJ3 = FLOAT ( J-NJ2 )                                             TIDC163
      IF ( J.LE.NJ2 ) GO TO 480                                         TIDC164
      SUM = SUM +AA(J) *COS(FJ3*W*TT(I))                                TIDC165
      GO TO 500                                                         TIDC166
  480 SUM = SUM +AA(J) *SIN(FJ1*W*TT(I))                                TIDC167
  500 CONTINUE                                                          TIDC168
      SUM = SUM +AA(1)                                                  TIDC169
      DIFF = SUM -YY(I)                                                 TIDC170
      RES = RES + ABS(DIFF)                                             TIDC171
  520 WRITE(N6,154) TT(I),YY(I),SUM,DIFF                                TIDC172
  154 FORMAT ( 4F12.4 )                                                 TIDC173
      WRITE (N6,156) RES                                                TIDC174
  156 FORMAT (6H0TOTAL , 30X, F12.4 )                                   TIDC175
  540 CONTINUE                                                          TIDC176
C                                                                       TIDC177
C                                       CONSTANTS FOR INPUT WAVE FORM   TIDC178
C                                                                       TIDC179
      WRITE(N6,158)JGW,A1,A2,A3,A4,A5,A6,A7,PERIOD                      TIDC180
  158 FORMAT(///46H COEFFICIENTS FOR TIDAL INPUT WAVE AT JUNCTIONI6//85HTIDC181
     1      A1        A2        A3        A4        A5        A6        TIDC182
     2A7      PERIOD(HRS)//7F10.3,F12.2///31H WHERE THE WAVEFORM IS GIVETIDC183
     3N BY//92H H(J) = A1 + A2.SIN(WT) + A3.SIN(2WT) + A4.SIN(3WT) + A5.TIDC184
     4COS(WT) + A6.COS(2WT) + A7.COS(3WT))                              TIDC185
      RETURN                                                            TIDC186
      END                                                               TIDC187
