      SUBROUTINE TRIAN(II,JJ,KK,LL)                                     TRIA  1
C                                       SUBROUTINE TRIAN                TRIA  2
C                                       HYDRODYNAMICS PROGRAM           TRIA  3
C                                       SPECIFICATION STATEMENTS        TRIA  4
C                                                                       TRIA  5
C                                                                       TRIA  6
C                                       CONTROL                         TRIA  7
C                                                                       TRIA  8
      COMMON /CONTR/ N5,N6,N20,N21,  NTCYC,NQCYC,NHCYC,  NT,NQSWRT      TRIA  9
     1,  DELTQ,DELT,TZERO,   ISWCH(10)                                  TRIA 10
C                                                                       TRIA 11
C                                       GENERAL                         TRIA 12
C                                                                       TRIA 13
      COMMON  ALPHA(30),  NJ,NC,   ICYC,KCYC,NCYC,   WIND,WDIR,EVAP     TRIA 14
     1,  PRECP(50),NEXIT                                                TRIA 15
C                                                                       TRIA 16
C                                       JUNCTIONS                       TRIA 17
C                                                                       TRIA 18
      COMMON  H(100),HN(100),HT(100),HBAR(100),HAVE(100)                TRIA 19
     1,  NCHAN(100,8),IPOINT(100,8),AS(100),VOL(100),X(100),Y(100)      TRIA 20
     2,  DEP(100),COF(100),QIN(100),QOU(100),QINST(100)                 TRIA 21
     3,  QINBAR(100),QOUBAR(100)                                        TRIA 22
C                                                                       TRIA 23
C                                       CHANNELS                        TRIA 24
C                                                                       TRIA 25
      COMMON LEN(225),NJUNC(225,2),B(225),R(225),A(225),AT(225),AK(225) TRIA 26
     1,   Q(225),QBAR(225),QAVE(225), V(225),VT(225),VBAR(225)          TRIA 27
     2, FWIND(225),NUMCH(225),NTEMP(8)                                  TRIA 28
     3,NCLOS(225)                                                       TRIA 29
C                                                                       TRIA 30
C                                       PRINTOUT AND PLOTTING           TRIA 31
C                                                                       TRIA 32
      COMMON   NPRT,IPRT,   NHPRT,JPRT(50),PRTH(30,50)                  TRIA 33
     1,  NQPRT,CPRT(50),PRTV(30,50),PRTQ(30,50),  IDUM(12),ICOL(10)     TRIA 34
     2,  LTIME,  NPLT,NPDEL,JPLT(50),HPLT(50)                           TRIA 35
C                                                                       TRIA 36
C                                       STAGE-TIME COEFFICIENTS         TRIA 37
C                                                                       TRIA 38
      COMMON YY(50) ,TT(50) ,AA(10),XX(10),SXX(10,10),SXY(10)           TRIA 39
     1,A1,A2,A3,A4,A5,A6,A7,PERIOD,JGW                                  TRIA 40
C                                                                       TRIA 41
C                                       STORMWATER                      TRIA 42
C                                                                       TRIA 43
      COMMON  TITLE(30),NJSW,QE(20,2),JSW(20)                           TRIA 44
     2, RAIN(100),INTIME(100),INRAIN,JBOUND(20),JJBOUN                  TRIA 45
C                                                                       TRIA 46
C                                       TAPES                           TRIA 47
C                                                                       TRIA 48
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            TRIA 49
C                                                                       TRIA 50
C                                                                       TRIA 51
      COMMON/TRI/T(5),NX(5)                                             TRIA 52
C                                                                       TRIA 53
C                                                                       TRIA 54
C                                       TYPE DESIGNATIONS               TRIA 55
C                                                                       TRIA 56
      INTEGER CPRT                                                      TRIA 57
      REAL LEN                                                          TRIA 58
      IF(II.NE.0) GO TO 300                                             TRIA 59
C                                                                       TRIA 60
C                                       ZERO POINTER ARRAY              TRIA 61
      DO 250 I=1,NJ                                                     TRIA 62
      DO 250J=1,8                                                       TRIA 63
      IPOINT(I,J)=0                                                     TRIA 64
      NCHAN(I,J)=0                                                      TRIA 65
  250 CONTINUE                                                          TRIA 66
      RETURN                                                            TRIA 67
C                                                                       TRIA 68
C                                       SET UP TRIANGLE PARAMETERS      TRIA 69
C                                                                       TRIA 70
  300 CONTINUE                                                          TRIA 71
      NX(1)=II                                                          TRIA 72
      NX(2)=JJ                                                          TRIA 73
      NX(3)=KK                                                          TRIA 74
      NX(4)=II                                                          TRIA 75
      NX(5)=JJ                                                          TRIA 76
      T(1) = (X(JJ) - X(KK))**2 + (Y(JJ) - Y(KK))**2                    TRIA 77
      T(2) = (X(KK) - X(II))**2 + (Y(KK) - Y(II))**2                    TRIA 78
      T(3) = (X(II) - X(JJ))**2 + (Y(II) - Y(JJ))**2                    TRIA 79
      T(4)=T(1)                                                         TRIA 80
      T(5)=T(2)                                                         TRIA 81
C                                                                       TRIA 82
C                                       DO ALL THREE SIDES              TRIA 83
C                                                                       TRIA 84
      NB=2                                                              TRIA 85
      IF(LL.EQ.0) NB=1                                                  TRIA 86
      DO 600 N=1,3,NB                                                   TRIA 87
C                                                                       TRIA 88
C                                       LOCATE CHANNELS ON POINTER ARRAYTRIA 89
C                                                                       TRIA 90
      I=MIN0(NX(N+1),NX(N+2))                                           TRIA 91
      J=MAX0(NX(N+1),NX(N+2))                                           TRIA 92
      DO 350 K=1,8                                                      TRIA 93
      IF(IPOINT(I,K).EQ.J) GO TO 370                                    TRIA 94
      IF(IPOINT(I,K).EQ.0) GO TO 360                                    TRIA 95
  350 CONTINUE                                                          TRIA 96
  360 IPOINT(I,K)=J                                                     TRIA 97
      NC=NC+1                                                           TRIA 98
      NCHAN(I,K)=NC                                                     TRIA 99
  370 M=NCHAN(I,K)                                                      TRIA100
C                                                                       TRIA101
C                                       M IS CHANNEL NUMBER JUST        TRIA102
C                                       ASSIGNED                        TRIA103
C                                                                       TRIA104
      NJUNC(M,1)=I                                                      TRIA105
      NJUNC(M,2)=J                                                      TRIA106
      SUB=T(N+1)+T(N+2)-T(N)                                            TRIA107
      G=SQRT(T(N))/2.                                                   TRIA108
      LEN(M)=2.*G                                                       TRIA109
      C=G/SQRT(4.*T(N+2)*T(N+1)-SUB**2)*SUB                             TRIA110
      G=G/2.*C                                                          TRIA111
      AS(I)=AS(I)+G                                                     TRIA112
      AS(J)=AS(J)+G                                                     TRIA113
      IF(C.LE.0.) WRITE(6,102) M,C                                      TRIA114
  102 FORMAT(' NEGATIVE WIDTH CHANNEL NO.',I5,'   WIDTH =',E12.4)       TRIA115
      B(M)=B(M)+C                                                       TRIA116
      R(M)=(DEP(I)+DEP(J))/2.                                           TRIA117
      A(M)=B(M)*R(M)                                                    TRIA118
      AK(M)=(COF(I)+COF(J))/2.                                          TRIA119
      V(M)=0.                                                           TRIA120
  600 CONTINUE                                                          TRIA121
      IF(LL.EQ.0) RETURN                                                TRIA122
      DO 750 NN=3,4                                                     TRIA123
      I=MIN0(NX(NN),LL)                                                 TRIA124
      J=MAX0(NX(NN),LL)                                                 TRIA125
      DO 620 K=1,8                                                      TRIA126
      IF(IPOINT(I,K).EQ.J) GO TO 640                                    TRIA127
      IF(IPOINT(I,K).EQ.0) GO TO 630                                    TRIA128
  620 CONTINUE                                                          TRIA129
  630 IPOINT(I,K)=J                                                     TRIA130
      NC=NC+1                                                           TRIA131
      NCHAN(I,K)=NC                                                     TRIA132
  640 M=NCHAN(I,K)                                                      TRIA133
      NJUNC(M,1)=I                                                      TRIA134
      NJUNC(M,2)=J                                                      TRIA135
      SUB=T(3)+T(4)-T(2)                                                TRIA136
      G=SQRT(T(2))/2.                                                   TRIA137
      LEN(M)=G                                                          TRIA138
      C=G/SQRT(4.*T(3)*T(4)-SUB**2)*SUB                                 TRIA139
      G=G/2.*C                                                          TRIA140
      AS(I)=AS(I)+G/2.                                                  TRIA141
      AS(J)=AS(J)+G/2.                                                  TRIA142
      IF(C.LE.0.) WRITE(6,102) M,C                                      TRIA143
      B(M)=B(M)+C                                                       TRIA144
      R(M)=(DEP(I)+DEP(J))/2.                                           TRIA145
      A(M)=B(M)*R(M)                                                    TRIA146
      AK(M)=(COF(I)+COF(J))/2.                                          TRIA147
      V(M)=0.                                                           TRIA148
  750 CONTINUE                                                          TRIA149
      RETURN                                                            TRIA150
      END                                                               TRIA151
