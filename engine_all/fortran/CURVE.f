      SUBROUTINE CURVE (X,Y,NPT,NCV,NPLOT)                              CURV  1
      DIMENSION X(201,10),Y(201,10),NPT(10)                             CURV  2
      COMMON/LAB/ TITLE(18),XLAB(11),YLAB(6)                            CURV  3
     1,HORIZ(20),VERT(7,6),IT                                           CURV  4X
      XMAX=X(1,1)                                                       CURV  5
      XMIN=XMAX                                                         CURV  6
      YMIN=Y(1,1)                                                       CURV  7
      YMAX=YMIN                                                         CURV  8
      DO 205 L=1,NCV                                                    CURV  9
      NPTM=NPT(L)                                                       CURV 10
      IF(NPTM.EQ.0) GO TO 205                                           CURV 11
      DO 204 N=1,NPTM                                                   CURV 12
      IF(X(N,L).LT.XMIN) XMIN=X(N,L)                                    CURV 13
      IF(X(N,L).GT.XMAX) XMAX=X(N,L)                                    CURV 14
      IF(Y(N,L).LT.YMIN) YMIN=Y(N,L)                                    CURV 15
      IF(Y(N,L).GT.YMAX) YMAX=Y(N,L)                                    CURV 16
  204 CONTINUE                                                          CURV 17
  205 CONTINUE                                                          CURV 18
      RANGE=(YMAX-YMIN)/5.                                              CURV 19
      IF(RANGE.GT.0.) GO TO 2059                                        CURV 20
      IF(YMAX.GT.0.) YMIN=0.                                            CURV 21
      IF(YMAX.LT.0.) YMAX=0.                                            CURV 22
      RANGE=(YMAX-YMIN)/5.                                              CURV 23
 2059 CONTINUE                                                          CURV 24
      A=ALOG10(RANGE)                                                   CURV 25
      IF(A.LT.0.) GO TO 220                                             CURV 26
      N=A                                                               CURV 27
      RANGE=RANGE/(10.**N)                                              CURV 28
      L=RANGE+1.001                                                     CURV 29
  206 CONTINUE                                                          CURV 30
      IF(L.EQ.2) GO TO 209                                              CURV 31
      IF(L.GT.4) GO TO 207                                              CURV 32
      L=4                                                               CURV 33
  207 IF(L.GT.5) L=10                                                   CURV 34
  209 CONTINUE                                                          CURV 35
      FRANG=L*10.**N                                                    CURV 36
      GO TO 240                                                         CURV 37
  220 M=A-0.9999                                                        CURV 38
      N=-M                                                              CURV 39
      RANGE=RANGE*10.**N                                                CURV 40
      L=RANGE+1.001                                                     CURV 41
  226 CONTINUE                                                          CURV 42
      IF(L.EQ.2) GO TO 229                                              CURV 43
      IF(L.GT.4) GO TO 227                                              CURV 44
      L=4                                                               CURV 45
  227 CONTINUE                                                          CURV 46
      IF(L.GT.5) L=10                                                   CURV 47
  229 CONTINUE                                                          CURV 48
      FRANG=L/10.**N                                                    CURV 49
  240 CONTINUE                                                          CURV 50
      K=YMIN/FRANG                                                      CURV 51
      IF(YMIN.LT.0.) K=K-1                                              CURV 52
      IF(YMAX.LE.(K+5)*FRANG) GO TO 250                                 CURV 53
      L=L+1                                                             CURV 54
      IF(L.LT.11) GO TO 245                                             CURV 55
      L=2                                                               CURV 56
      N=N+1                                                             CURV 57
      IF(A.LE.0.) N=N-2                                                 CURV 58
  245 CONTINUE                                                          CURV 59
      IF(A) 226,206,206                                                 CURV 60
  250 YMIN=K*FRANG                                                      CURV 61
      YMAX=(K+5)*FRANG                                                  CURV 62
      XSCAL=100./(XMAX-XMIN)                                            CURV 63
      YSCAL=50./(YMAX-YMIN)                                             CURV 64
      XINT=(XMAX-XMIN)/10.                                              CURV 65
      YINT=(YMAX-YMIN)/5.                                               CURV 66
      XLAB(1) =XMIN                                                     CURV 67
      DO 260 N=1,10                                                     CURV 68
      XLAB(N+1)=XLAB(N)+XINT                                            CURV 69
  260 CONTINUE                                                          CURV 70
      YLAB(6)=YMIN                                                      CURV 71
      DO 270 N=1,5                                                      CURV 72
  270 YLAB(6-N)=YLAB(7-N)+YINT                                          CURV 73
      CALL PPLOT(0,0,100,NPLOT)                                         CURV 74
      K = 1                                                             CURV 75
      DO 450 L=1,NCV                                                    CURV 76
       IF(NPT(L).EQ.0) GO TO 440                                        CURV 77
      XO=XSCAL*(X(1,L)-XMIN)                                            CURV 78
      YO=YSCAL*(Y(1,L)-YMIN)                                            CURV 79
      NPOINT = NPT(L)                                                   CURV 80
      DO 400 N = 2,NPOINT                                               CURV 81
      XT = XSCAL*(X(N,L) - XMIN)                                        CURV 82
      YT = YSCAL*(Y(N,L) - YMIN)                                        CURV 83
      CALL PINE(XO,YO,XT,YT,K,NPLOT)                                    CURV 84
      XO = XT                                                           CURV 85
      YO = YT                                                           CURV 86
  400 CONTINUE                                                          CURV 87
  420 CONTINUE                                                          CURV 88
  440 K = K + 1                                                         CURV 89
  450 CONTINUE                                                          CURV 90
      CALL PPLOT(0,0,99,NPLOT)                                          CURV 91
      RETURN                                                            CURV 92
      END                                                               CURV 93
