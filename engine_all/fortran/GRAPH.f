      SUBROUTINE GRAPH(IC)                                              GRAP  1
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            GRAP  2
      COMMON DUMMY(50)                                                  GRAP  3
      COMMON X(201,5),Y(201,5),NLOC(100),YT(160,150),NPT(100)           GRAP  4X
     1,ITAB(101),IPLOT(200)                                             GRAP  5
      COMMON/LAB/ TITL(18),XLAB(11),YLAB(6),HORIZ(20),VERT(7,6),IT      GRAP  6X
      IF(IC-1) 205,210,210                                              GRAP  7
  205 READ(5,100) NPLOT,NPCV,NQP                                        GRAP  8
      IF(NPLOT.EQ.0) RETURN                                             GRAP  9
      NLP=NQP+1                                                         GRAP 10
      READ(5,100) (IPLOT(N),N=1,NPLOT)                                  GRAP 11
      WRITE(6,106) NPLOT,(IPLOT(N),N=1,NPLOT)                           GRAP 12
  106 FORMAT(  '1HYDROGRAPHS WILL BE PLOTTED FOR THE FOLLOWING',I5,     GRAP 13
     1' POINTS'/(10I10))                                                GRAP 14
      IF(NPCV.LT.1) NPCV=1                                              GRAP 15
      NTAPE=JOUT(IOUTCT)                                                GRAP 16
      GO TO 220                                                         GRAP 17
  210 CONTINUE                                                          GRAP 18
      READ(5,100) NTAPE,NPCV,NQP,NPLOT                                  GRAP 19
      NLP=NQP+1                                                         GRAP 20
      IF(NPCV.EQ.0) NPCV=5                                              GRAP 21
      WRITE(6,102) NTAPE,NPCV                                           GRAP 22
      IF(NPLOT.LT.1) GO TO 212                                          GRAP 23
      READ(5,100)(IPLOT(N),N=1,NPLOT)                                   GRAP 24
      WRITE(6,106) NPLOT,(IPLOT(N),N=1,NPLOT)                           GRAP 25
  212 CONTINUE                                                          GRAP 26
  100 FORMAT(16I5)                                                      GRAP 27
  102 FORMAT('1     OUTPUT WILL BE PLOTTED FOR TAPE',I5,'  IN BLOCKS OF GRAP 28
     1',I5)                                                             GRAP 29
      READ(5,104) TITL                                                  GRAP 30
      READ(5,104) HORIZ                                                 GRAP 31
      DO 1   JJJ=1,NLP                                                  GRAP 31A
      READ(5,104) (VERT(II,JJJ),II=1,7)                                 GRAP 32X
    1 CONTINUE                                                          GRAP 32A
  220 CONTINUE                                                          GRAP 33
      REWIND NTAPE                                                      GRAP 34
      READ(NTAPE) TITL                                                  GRAP 35
      READ(NTAPE) NSTEPS,NCURVE,NQUAL,TDELT,TZERO,TAREA                 GRAP 36X
      WRITE(6,7091) NSTEPS,NCURVE,NQUAL,TDELT,TZERO,TAREA               GRAP 37X
 7091 FORMAT(3I10,3F10.1)                                               GRAP 38X
      NVAL=NCURVE*(NQUAL+1)                                             GRAP 39
       IF(NVAL.LE.150) GO TO 402                                        GRAP 40X
       WRITE(06,400) NVAL                                               GRAP 41
  400 FORMAT (' ','THE GRAPH SUBROUTINE IS ASKING FOR MORE OUTPUT FROM TGRAP 42
     *APE THAN THE DIMENSION OF  YT(160,150) ALLOWS.'/' ','A VALUE OF ',GRAP 43X
     *I4,'HAS BEEN REQUESTED.  THIS ERROR RESULTED IN A SYSTEM BLOW-UP AGRAP 44
     *T STANFORD ON FORTRAN H, JUNE 1970. DAS'////)                     GRAP 45
      STOP                                                              GRAP 46
  402 CONTINUE                                                          GRAP 47
      READ(NTAPE) (NLOC(M),M=1,NCURVE)                                  GRAP 48
      WRITE(6,7090) (NLOC(M),M=1,NCURVE)                                GRAP 49
      IF(NPLOT-1) 245,225,225                                           GRAP 50
  225 K=1                                                               GRAP 51
      DO 240 M=1,NPLOT                                                  GRAP 52
      DO 230 J=1,NCURVE                                                 GRAP 53
      IF(IPLOT(M)-NLOC(J)) 230,235,230                                  GRAP 54
  230 CONTINUE                                                          GRAP 55
  235 ITAB(K)=J                                                         GRAP 56
      K=K+1                                                             GRAP 57
  240 CONTINUE                                                          GRAP 58
      ITAB(K)=0                                                         GRAP 59
      GO TO 260                                                         GRAP 60
  245 DO 250 J=1,NCURVE                                                 GRAP 61
  250 ITAB(J)=J                                                         GRAP 62
      ITAB(NCURVE+1)=0                                                  GRAP 63
  260 CONTINUE                                                          GRAP 64
      MC=NSTEPS/100                                                     GRAP 65
      IF(MC*100.NE.NSTEPS) MC=MC+1                                      GRAP 66
      N=1                                                               GRAP 67
      NR=0                                                              GRAP 68
      DO 300 K=1,NSTEPS,MC                                              GRAP 69
      N=N+1                                                             GRAP 70
      DO 290 J=1,MC                                                     GRAP 71
      NR=NR+1                                                           GRAP 72
      IF(NR.GT.NSTEPS) GO TO 290                                        GRAP 73
      READ(NTAPE) TIMES,(YT(N,M),M=1,NVAL)                              GRAP 74
  290 CONTINUE                                                          GRAP 75
      DO 295 M=1,5                                                      GRAP 76
      X(N,M)=TIMES/3600.                                                GRAP 77
  295 CONTINUE                                                          GRAP 78
  300 CONTINUE                                                          GRAP 79
      DO 350 J=1,NLP                                                    GRAP 80
      IT=J                                                              GRAP 80A
      K=1                                                               GRAP 81
      L=ITAB(1)                                                         GRAP 82
      DO 320 M=1,NCURVE,NPCV                                            GRAP 83
      IF(L.EQ.0) GO TO 330                                              GRAP 84
      DO 310 MM=1,NPCV                                                  GRAP 85
      IF(J-1) 301,301,302                                               GRAP 86
  301 LX=L                                                              GRAP 87
      GO TO 303                                                         GRAP 88
  302 LX=NCURVE+(L-1)*NQUAL+J-1                                         GRAP 89
  303 NPT(MM)=N                                                         GRAP 90
      X(1,MM)=TZERO /3600.                                              GRAP 91
      Y(1,MM)=0.                                                        GRAP 92
      DO 305 NN=2,N                                                     GRAP 93
  305 Y(NN,MM)=YT(NN,LX)                                                GRAP 94
      K=K+1                                                             GRAP 95
      L=ITAB(K)                                                         GRAP 96
      IF(L) 315,315,310                                                 GRAP 97
  310 CONTINUE                                                          GRAP 98
      NCV=NPCV                                                          GRAP 99
      GO TO 318                                                         GRAP100
  315 NCV=MM                                                            GRAP101
  318 CONTINUE                                                          GRAP102
      ILAB=ITAB(K-1)                                                    GRAP103
      CALL CURVE(X,Y,NPT,NCV,NLOC(ILAB))                                GRAP104
  320 CONTINUE                                                          GRAP105
  330 CONTINUE                                                          GRAP106
  350 CONTINUE                                                          GRAP107
  104 FORMAT(20A4)                                                      GRAP108
 7090 FORMAT(10I10)                                                     GRAP109
      RETURN                                                            GRAP110
      END                                                               GRAP111
