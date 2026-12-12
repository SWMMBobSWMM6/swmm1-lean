      SUBROUTINE QPRINT                                                 QPRI  1
C                                                                       QPRI  2
C                                                                       QPRI  3
C                                       PRINT ROUTINE FOR QUALITY       QPRI  4
C                                       CYCLE OUTPUT.                   QPRI  5
C                                                                       QPRI  6
C                                       SPECIFICATION STATEMENTS        QPRI  7
C                                                                       QPRI  8
C                                       GENERAL AND CONTROL             QPRI  9
C                                                                       QPRI 10
      COMMON JGW,NTC,NQCYC,DELTQ,QE,QF,ALPHA(30),TITLSW(30),ICOL(10)    QPRI 11
     1 ,ISWCH(10),REAER(6),DECAY(6),XR(6),XME(6),XMF(6),XMEO(6)         QPRI 12
     2 ,N5,N6,N10,N20,N30,N40,NSTART,XRQD                               QPRI 13
C                                                                       QPRI 14
C                                       JUNCTIONS                       QPRI 15
C                                                                       QPRI 16
      COMMON NJ,NCHAN(100,8),QIN(100),QOU(100),VOL(100),VOLO(100)       QPRI 17
     1 ,AS(100)                                                         QPRI 18
C                                                                       QPRI 19
C                                       CHANNELS                        QPRI 20
C                                                                       QPRI 21
      COMMON NC,NJUNC(225,2),Q(225),LEN(225),U(225)                     QPRI 22
C                                                                       QPRI 23
C                                       STORMWATER                      QPRI 24
C                                                                       QPRI 25
      COMMON NJSW,JSW(20)                                               QPRI 26
     1,MJSW,ISW(20),TT(2),CT(6,20,2),INSTM                              QPRI 27
C                                                                       QPRI 28
C                                       QUALITY                         QPRI 29
C                                                                       QPRI 30
      COMMON KCON,KCONO,C2(6),CS(6),ICON(6),CSAT(6),C(100,6),SUMC(100,6)QPRI 31
     1 ,CMAX(100,6),CMIN(100,6),MADD(100,6),DCDT(100,6),CE(6,20,2)      QPRI 32
     2 ,TE( 6),TEP( 6),SLOPE(20),CSPIN(100,6),TITLE(6,6),TEO(6)         QPRI 33
C                                                                       QPRI 34
C                                       PRINTING                        QPRI 35
C                                                                       QPRI 36
      COMMON NQPRT,ITCPRT,LQCPRT,NSTPRT,NQCTOT,ISKIP,MSTPRT,NPRT,KPRT   QPRI 37
C                                                                       QPRI 38
C                                                                       QPRI 39
      REAL MADD                                                         QPRI 40
      IF (ISKIP.NE.NQPRT) GO TO 5020                                    QPRI 41
      NQCTOT = NQCTOT + 1                                               QPRI 42
 4100 FORMAT(1H015A4,15A4)                                              QPRI 43
      WRITE(N6,101) ALPHA                                               QPRI 44
      WRITE (N6,4100) TITLSW                                            QPRI 45
  101 FORMAT(1H115A4,36X,32H FWQA STORMWATER MODEL          /           QPRI 46
     1       1H 15A4,36X,25H                         /                  QPRI 47
     2       1H      96X,28H RECEIVING WATER QUALITY    //)             QPRI 48
      WRITE(N6,321) NSTPRT,MSTPRT                                       QPRI 49
  321 FORMAT(43H0JUNCTION CONCENTRATIONS, DURING TIME CYCLE,I4,15H ,QUALQPRI 50
     1ITY CYCLE,I4//)                                                   QPRI 51
      DO 322 KC=1,KCON                                                  QPRI 52
      WRITE(N6,325) KC,(TITLE(II,KC),II=1,6),ICOL                       QPRI 53
  325 FORMAT(//15X,20H  CONSTITUENT NUMBER,I3,6A4/9X,10I10/12H    JUNCTIQPRI 54
     1ON)                                                               QPRI 55
      DO 110 I=1,NJ,10                                                  QPRI 56
      L=MIN0(I+9,NJ)                                                    QPRI 57
  110 WRITE(N6,111) I,L,(C(J,KC),J=I,L)                                 QPRI 58
  111 FORMAT (I4,4H TO ,I3,1X,10F10.2)                                  QPRI 59
  322 CONTINUE                                                          QPRI 60
      ISKIP = 1
      GO TO 5010                                                        QPRI 61
 5020 CONTINUE                                                          QPRI 62
      ISKIP = ISKIP + 1                                                 QPRI 63
 5010 CONTINUE                                                          QPRI 64
      RETURN                                                            QPRI 65
      END                                                               QPRI 66
                                                                        QPRI 67
