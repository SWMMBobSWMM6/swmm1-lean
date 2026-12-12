      SUBROUTINE HCURVE(NTYPE,INLET)                                    HCUR  1
      COMMON NW,NG,NIN,HISTOG,TRAIN,DELT,DELT2,NOW,NOG,NSTEP,TAREA,     HCUR  2
     1 TIME,TIME2,RI,RLOSS,SUMR,SUMI,SUMOFF,SUMST,TZERO,NING            HCUR  3
      COMMON WFLOW(160),WWIDTH(160),WAREA(160),WSLOPE(160),WN(160),     HCUR  4
     1 WSTORE(160,3),WLMAX (160),WLMIN(160),DECAY(160),WDEPTH(160,3),   HCUR  5
     2 WCON(160,3),NAMEW(160),PCIMP(160)                                HCUR  6
      COMMON GFLOW(160),GWIDTH(160),GLEN(160),GSLOPE(160),GS1(160),     HCUR  7
     1 GS2(160),GN(160),GDEPTH(160),GCON(160),NPG(160),DFULL(160),      HCUR  8
     2 NGUT(160),SUMQW(160),PCTZER                                      HCUR  9
      COMMON NWTOG(160,10),NGTOG(160,10),NWTOI(10),NGTOI(160)           HCUR 10
      COMMON RAIN(160,10),NHYET(160),NRAIN,NRGAG,NHISTO,THISTO          HCUR 11
      COMMON QSUR(160),DELD(160),QIN(160)                               HCUR 12
      COMMON IPRNT(160),ISAVE(160),NPRNT,NSAVE,OUTFLW(160),INTERV,      HCUR 13
     1 INTCNT                                                           HCUR 14
      COMMON DUMMY(40)                                                  HCUR 15
      COMMON HGRAPH(160),HTIME(160)                                     HCUR 16
      COMMON X(201,5),Y(201,5),NPT(5)                                   HCUR 17
      COMMON/LAB/ TITLE(18),XLAB(11),YLAB(6)                            HCUR 18
     1,HORIZ(20),VERT(7,6),IT                                           HCUR 19X
      DIMENSION    VER(7,2),TITL(7,2)                                   HCUR 20X
      DIMENSION TITEL(18),ORIZ(20)                                      HCUR 21
      DATA TITL     /4HRAIN,4HFALL,4H HYE,4HTOGR,4HAPH  ,4H    ,4H    , HCUR 22X
     .               4HINLE,4HT HY,4HDROG,4HRAPH,4H    ,4H     ,4H    / CUR 23X
      DATA TITEL / 16*4H    ,4HBASI,4HN NO /                            HCUR 24
      DATA ORIZ /8*4H    ,4HTIME,4H IN ,4HHOUR,4HS   ,8*4H    /         HCUR 25
      DATA VER / 4HRAIN,4HFALL,4H   I,4HN   ,4HIN /,4H  HR,4H           HCUR 26X
     1, 4H RUN,4HOFF ,4H   I,4HN   ,4H  CF,4HS   ,4H    /               HCUR 27X
      DO 750 I=1,18                                                     HCUR 28
  750 TITLE(I)=TITEL(I)                                                 HCUR 29
      DO 760 I=1,20                                                     HCUR 30
  760 HORIZ(I)=ORIZ(I)                                                  HCUR 31
C      RAINFALL HYETOGRAPH OR INLET HYDROGRAPH                          HCUR 32
      IT=1                                                              HCUR 32A
      DO 5 I=1,7                                                        HCUR 33X
      J = I+2                                                           HCUR 34
      VERT(I,IT)=VER(I,NTYPE)                                           HCUR 35X
      TITLE(J) = TITL(I,NTYPE)                                          HCUR 36
    5 CONTINUE                                                          HCUR 37
      IF(NTYPE.GT.1) GO TO 380                                          HCUR 38
      NGAGP=5                                                           HCUR 39
      TMAX=FLOAT(NSTEP)*DELT+TZERO                                      HCUR 40
      I=0                                                               HCUR 41
      DO 350 J=1,NRGAG,NGAGP                                            HCUR 42
      DO 300 K=1,NGAGP                                                  HCUR 43
      I=I+1                                                             HCUR 44
      IF(I.GT.NRGAG) GO TO 320                                          HCUR 45
      TIME=TZERO                                                        HCUR 46
      N=0                                                               HCUR 47
      DO 250 L=1,NHISTO                                                 HCUR 48
      N=N+1                                                             HCUR 49
      X(N,K)=TIME/3600.                                                 HCUR 50
      Y(N,K)=RAIN(L,I)*43200.                                           HCUR 51
      TIME=TIME+ HISTOG                                                 HCUR 52
      IF(TIME.GT.TMAX) GO TO 300                                        HCUR 53
      IF(NHISTO.GT.50) GO TO 250                                        HCUR 54
      N=N+1                                                             HCUR 55
      X(N,K)=TIME/3600.                                                 HCUR 56
      Y(N,K)=RAIN(L,I)*43200.                                           HCUR 57
  250 CONTINUE                                                          HCUR 58
      N=N+1                                                             HCUR 59
      X(N,K)=TMAX/3600.                                                 HCUR 60
      Y(N,K)=0.                                                         HCUR 61
  300 NPT(K)=N                                                          HCUR 62
      K=NGAGP+1                                                         HCUR 63
  320 K=K-1                                                             HCUR 64
      CALL CURVE(X,Y,NPT,K,INLET)                                       HCUR 65
      JT=J+K-1                                                          HCUR 66
      WRITE(6,9000) (K,K=J,JT)                                          HCUR 67
 9000 FORMAT(/30X,'RAINGAGE LEGEND',I8,4H = *,I8,4H = +,I8,4H = ',I8,   HCUR 68
     14H = X,I8,4H = .)                                                 HCUR 69
  350 CONTINUE                                                          HCUR 70
      RETURN                                                            HCUR 71
  380 X(1,1)=HTIME(1)                                                   HCUR 72
      Y(1,1)=HGRAPH(1)                                                  HCUR 73
C     CHOOSE THE SCALE DOWN FACTOR                                      HCUR 74
      M=(NSTEP+99)/100                                                  HCUR 75
      I = 1                                                             HCUR 76
      DO 10 J = M,NSTEP,M                                               HCUR 77
      I = I + 1                                                         HCUR 78
      X(I,1)=HTIME(I)                                                   HCUR 79
      Y(I,1)=HGRAPH(I)                                                  HCUR 80
   10 CONTINUE                                                          HCUR 81
   48 NPT(1)=I                                                          HCUR 82
      CALL CURVE(X,Y,NPT,1,INLET)                                       HCUR 83
      RETURN                                                            HCUR 84
      END                                                               HCUR 85
