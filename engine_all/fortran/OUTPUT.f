      SUBROUTINE OUTPUT(NTINT)                                          OUTP  1
C                                       OUTPUT SUBROUTINE               OUTP  2
C                                       HYDRODYNAMICS PROGRAM           OUTP  3
C                                       SPECIFICATION STATEMENTS        OUTP  4
C                                                                       OUTP  5
C                                                                       OUTP  6
C                                       CONTROL                         OUTP  7
C                                                                       OUTP  8
      COMMON /CONTR/ N5,N6,N20,N21,  NTCYC,NQCYC,NHCYC,  NT,NQSWRT      OUTP  9
     1,  DELTQ,DELT,TZERO,   ISWCH(10)                                  OUTP 10
C                                                                       OUTP 11
C                                       GENERAL                         OUTP 12
C                                                                       OUTP 13
      COMMON  ALPHA(30),  NJ,NC,   ICYC,KCYC,NCYC,   WIND,WDIR,EVAP     OUTP 14
     1,  PRECP(50),NEXIT                                                OUTP 15
C                                                                       OUTP 16
C                                       JUNCTIONS                       OUTP 17
C                                                                       OUTP 18
      COMMON  H(100),HN(100),HT(100),HBAR(100),HAVE(100)                OUTP 19
     1,  NCHAN(100,8),IPOINT(100,8),AS(100),VOL(100),X(100),Y(100)      OUTP 20
     2,  DEP(100),COF(100),QIN(100),QOU(100),QINST(100)                 OUTP 21
     3,  QINBAR(100),QOUBAR(100)                                        OUTP 22
C                                                                       OUTP 23
C                                       CHANNELS                        OUTP 24
C                                                                       OUTP 25
      COMMON LEN(225),NJUNC(225,2),B(225),R(225),A(225),AT(225),AK(225) OUTP 26
     1,   Q(225),QBAR(225),QAVE(225), V(225),VT(225),VBAR(225)          OUTP 27
     2, FWIND(225),NUMCH(225),NTEMP(8)                                  OUTP 28
     3,NCLOS(225)                                                       OUTP 29
C                                                                       OUTP 30
C                                       PRINTOUT AND PLOTTING           OUTP 31
C                                                                       OUTP 32
      COMMON   NPRT,IPRT,   NHPRT,JPRT(50),PRTH(30,50)                  OUTP 33
     1,  NQPRT,CPRT(50),PRTV(30,50),PRTQ(30,50),  IDUM(12),ICOL(10)     OUTP 34
     2,  LTIME,  NPLT,NPDEL,JPLT(50),HPLT(50)                           OUTP 35
                                                                        OUTP 36
C                                                                       OUTP 37
C                                       STAGE-TIME COEFFICIENTS         OUTP 38
C                                                                       OUTP 39
      COMMON YY(50) ,TT(50) ,AA(10),XX(10),SXX(10,10),SXY(10)           OUTP 40
     1,A1,A2,A3,A4,A5,A6,A7,PERIOD,JGW                                  OUTP 41
C                                                                       OUTP 42
C                                       STORMWATER                      OUTP 43
C                                                                       OUTP 44
      COMMON  TITLE(30),NJSW,QE(20,2),JSW(20)                           OUTP 45
     2, RAIN(100),INTIME(100),INRAIN,JBOUND(20),JJBOUN                  OUTP 46
C                                                                       OUTP 47
C                                       TAPES                           OUTP 48
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            OUTP 49
C                                                                       OUTP 50
      COMMON /LAB/ TITL(18),XLAB(11),YLAB(6),HORIZ(20),VERT(7,6),IT     OUTP 51X
      COMMON/PLOT/T(5),NZ(5),AX(101,50),AY(101,50),NPT(50)              OUTP 52
      IF(NTINT.EQ.1) GO TO 210                                          OUTP 53
      READ(5,102) TITL                                                  OUTP 54
      READ(5,102) HORIZ                                                 OUTP 55
      IT=1                                                              OUTP 55A
      READ(5,102) (VERT(II,IT),II=1,7)                                  OUTP 56X
  102 FORMAT(20A4)                                                      OUTP 57
      RETURN                                                            OUTP 58
  210 CONTINUE                                                          OUTP 59
      DUMMY=0.                                                          OUTP 60
      TMAX=10000.                                                       OUTP 61
      N22 = JOUT(IOUTCT)                                                OUTP 62
      WRITE(N22) TMAX,(DUMMY,J=1,NPLT)                                  OUTP 63
      N=0                                                               OUTP 64
      REWIND N22                                                        OUTP 65
  220 N=N+1                                                             OUTP 66
      IF (N .GT. 101) GO TO 225                                         OUTP 67
      READ(N22) AX(N,1),(AY(N,J),J=1,NPLT)                              OUTP 68
      IF(AX(N,1).LT.1000.) GO TO 220                                    OUTP 69
  225 CONTINUE                                                          OUTP 70
      NCURVE=N-1                                                        OUTP 71
      NPTN=0                                                            OUTP 72
      N=0                                                               OUTP 73
  240 N=N+1                                                             OUTP 74
      NDC=N                                                             OUTP 75
  250 IF(JPLT(NDC).GE.0) GO TO 270                                      OUTP 76
      NDC=NDC+1                                                         OUTP 77
      GO TO 250                                                         OUTP 78
  270 CONTINUE                                                          OUTP 79
      DO 290 J=N,NDC                                                    OUTP 80
      K=J-N+1                                                           OUTP 81
      NPT(K)=NCURVE                                                     OUTP 82
      DO 290 I=1,NCURVE                                                 OUTP 83
      AX(I,K)=AX(I,1)                                                   OUTP 84
      AY(I,K)=AY(I,J)                                                   OUTP 85
  290 CONTINUE                                                          OUTP 86
      NX=NDC-N+1                                                        OUTP 87
      NPTN=NPTN+1                                                       OUTP 88
      CALL CURVE(AX,AY,NPT,NX,NPTN)                                     OUTP 89
      DO 300 J=N,NDC                                                    OUTP 90
      K=J-N+1                                                           OUTP 91
      NPT(K)=IABS(JPLT(J))                                              OUTP 92
  300 CONTINUE                                                          OUTP 93
      WRITE(6,50) (NPT(K),K=1,NX)                                       OUTP 94
   50 FORMAT(1H0,40X,20H       PLOT LEGEND  ,                           OUTP 95
     1               I5,4H = *,I5,4H = +,I5,4H = ',I5,4H = X,I5,4H = .) OUTP 96
      N=NDC                                                             OUTP 97
      IF(N.LT.NPLT) GO TO 240                                           OUTP 98
      RETURN                                                            OUTP 99
      END                                                               OUTP100
