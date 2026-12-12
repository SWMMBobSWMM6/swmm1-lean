      SUBROUTINE PPLOT(IX,IY,K,NCT)                                     PPLO  1
      DIMENSION A(51,101),SYM(9)                                        PPLO  2
      COMMON /LAB/ TITLE(18),XLAB(11),YLAB(6)                           PPLO  3
     1,HORIZ(20),VERT(7,6),IT                                           PPLO  4X
      DATA SYM / 4H****,4H++++, 4H'''', 4HXXXX, 4H...., 4H2222,         PPLO  5
     1 4H    , 4HIIII, 4H---- /                                         PPLO  6
      IF(K-99) 200,220,230                                              PPLO  7
  200 A(51-IY,IX+1)=SYM(K)                                              PPLO  8
      RETURN                                                            PPLO  9
  220 CONTINUE                                                          PPLO 10
      I=0                                                               PPLO 11
      WRITE(6,103) TITLE,NCT                                            PPLO 12
      DO 225 II=1,6                                                     PPLO 13
      I=I+1                                                             PPLO 14
      IF(YLAB(1).LE.100000.)WRITE(6,101)YLAB(II),(A(I,J),J=1,101)       PPLO 15
      IF(YLAB(1).GT.100000.)WRITE(6,107)YLAB(II),(A(I,J),J=1,101)       PPLO 16
      IF(II.EQ.6) GO TO 228                                             PPLO 17
      DO 224 JJ=1,9                                                     PPLO 18
      I=I+1                                                             PPLO 19
      IF(I.NE.28) GO TO 221                                             PPLO 20
      WRITE(6,108) VERT(5,IT),VERT(6,IT),VERT(7,IT),(A(I,J),J=1,101)    PPLO 21X
      GO TO 224                                                         PPLO 22
  221 IF(I.NE.24) GO TO 222                                             PPLO 23
      WRITE(6,106) VERT(1,IT),VERT(2,IT),(A(I,J),J=1,101)               PPLO 24X
      GO TO 224                                                         PPLO 25
  222 IF(I.NE.26) GO TO 223                                             PPLO 26
      WRITE(6,106) VERT(3,IT),VERT(4,IT),(A(I,J),J=1,101)               PPLO 27X
      GO TO 224                                                         PPLO 28
  223 WRITE(6,100) (A(I,J),J=1,101)                                     PPLO 29
  224 CONTINUE                                                          PPLO 30
  225 CONTINUE                                                          PPLO 31
  228 CONTINUE                                                          PPLO 32
      WRITE(6,102) XLAB                                                 PPLO 33
      WRITE(6,105) HORIZ                                                PPLO 34
  100 FORMAT(18X,101A1)                                                 PPLO 35
  101 FORMAT(' ',F16.3,1X,101A1)                                        PPLO 36
  102 FORMAT(' ',F19.1,10F10.1)                                         PPLO 37
  103 FORMAT(1H1,20X,18A4,I6/)                                          PPLO 38
  105 FORMAT(/30X,20A4)                                                 PPLO 39
  106 FORMAT(3X,2A4,7X,101A1)                                           PPLO 40
  107 FORMAT(' ',1PE16.2,1X,101A1)                                      PPLO 41
  108 FORMAT(3X,3A4,3X,101A1)                                           PPLO 41A
  230 DO 250 I=1,50                                                     PPLO 42
      DO 240 J=1,101                                                    PPLO 43
  240 A(I,J)=SYM(7)                                                     PPLO 44
      A(I,1)=SYM(8)                                                     PPLO 45
  250 CONTINUE                                                          PPLO 46
      DO 260 J=1,101                                                    PPLO 47
  260 A(51,J)=SYM(9)                                                    PPLO 48
      DO 270  I=1,101,10                                                PPLO 49
  270 A(51,I)=SYM(8)                                                    PPLO 50
      DO 290 I=11,41,10                                                 PPLO 51
      A(I,1)=SYM(9)                                                     PPLO 52
  290 CONTINUE                                                          PPLO 53
      RETURN                                                            PPLO 54
      END                                                               PPLO 55
