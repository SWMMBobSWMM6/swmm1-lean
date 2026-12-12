      SUBROUTINE PINE(X1,Y1,X2,Y2,NSYM,NCT)                             PINE  1
      AXA=X1                                                            PINE  2
      AXB=X2                                                            PINE  3
      AYA=Y1                                                            PINE  4
      AYB=Y2                                                            PINE  5
      N=1                                                               PINE  6
      IF(ABS(AXB-AXA).LT.ABS(AYB-AYA)) GO TO 290                        PINE  7
C                                                                       PINE  8
C     SET PARAMETERS FOR X DIRECTION                                    PINE  9
C                                                                       PINE 10
      IF(AXB-AXA) 241,400,245                                           PINE 11
  241 CONTINUE                                                          PINE 12
      AXA=X2                                                            PINE 13
      AXB=X1                                                            PINE 14
      AYA=Y2                                                            PINE 15
      AYB=Y1                                                            PINE 16
  245 CONTINUE                                                          PINE 17
      IXA=AXA+.5                                                        PINE 18
      IXB=AXB+.5                                                        PINE 19
      IYA=AYA+.5                                                        PINE 20
      IYB=AYB+.5                                                        PINE 21
  250 CONTINUE                                                          PINE 22
      IF(IXA.LT.0.OR.IXA.GT.100) GO TO 260                              PINE 23
      IF(IYA.LT.0.OR.IYA.GT.50) GO TO 260                               PINE 24
      CALL PPLOT(IXA,IYA,NSYM,NCT)                                      PINE 25
  260 CONTINUE                                                          PINE 26
      IXA=IXA+1                                                         PINE 27
      YA=(N*(AYB-AYA))/(AXB-AXA)                                        PINE 28
      IYA=AYA+YA+0.5                                                    PINE 29
      N=N+1                                                             PINE 30
      IF(IXA.LE.IXB) GO TO 250                                          PINE 31
      GO TO 400                                                         PINE 32
C                                                                       PINE 33
C     SET PARAMETERS FOR Y DIRECTION                                    PINE 34
C                                                                       PINE 35
  290 CONTINUE                                                          PINE 36
      IF(AYB.GT.AYA)   GO TO 295                                        PINE 37
      AYB=Y1                                                            PINE 38
      AYA=Y2                                                            PINE 39
      AXB=X1                                                            PINE 40
      AXA=X2                                                            PINE 41
  295 CONTINUE                                                          PINE 42
      IXA=AXA+.5                                                        PINE 43
      IXB=AXB+.5                                                        PINE 44
      IYA=AYA+.5                                                        PINE 45
      IYB=AYB+.5                                                        PINE 46
  300 CONTINUE                                                          PINE 47
      IF(IXA.LT.0.OR.IXA.GT.100) GO TO 310                              PINE 48
      IF(IYA.LT.0.OR.IYA.GT.50) GO TO 310                               PINE 49
      CALL PPLOT(IXA,IYA,NSYM,NCT)                                      PINE 50
  310 CONTINUE                                                          PINE 51
      IYA=IYA+1                                                         PINE 52
      XA=(N*(AXB-AXA))/(AYB-AYA)                                        PINE 53
      IXA=XA+AXA+0.5                                                    PINE 54
      N=N+1                                                             PINE 55
      IF(IYA-IYB) 300,320,400                                           PINE 56
  320 IXA = IXB                                                         PINE 57
      GO TO 300                                                         PINE 58
  400 RETURN                                                            PINE 59
      END                                                               PINE 60
