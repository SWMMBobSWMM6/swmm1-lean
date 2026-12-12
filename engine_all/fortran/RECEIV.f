      SUBROUTINE RECEIV                                                 RECE  1
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            RECE  2
      DIMENSION QUAN(2),QUAL(2),ANAME(4)                                RECE  3
      DATA QUAN/4HQUAN,4HTITY/                                          RECE  4
      DATA QUAL/4HQUAL,4HITY /                                          RECE  5
      N5=5                                                              RECE  6
      N6=6                                                              RECE  7
      INCNT=INCNT+1                                                     RECE  8
      READ (N5,100) (ANAME(I),I=1,4)                                    RECE  9
  100 FORMAT(4A4,I4)                                                    RECE 10
      IF (ANAME(1).EQ.QUAN(1).AND.ANAME(2).EQ.QUAN(2)) GO TO 200        RECE 11
  150 IF(ANAME(3).EQ.QUAL(1).AND.ANAME(4).EQ.QUAL(2))GO TO 300          RECE 12
      GO TO 400                                                         RECE 13
  200 CALL SWFLOW                                                       RECE 14
      GO TO 150                                                         RECE 15
  300 CALL SWQUAL                                                       RECE 16
  400 WRITE(N6,500)                                                     RECE 17
  500 FORMAT (31H0RECEIVING SIMULATION COMPLETED)                       RECE 18
      RETURN                                                            RECE 19
      END                                                               RECE 20
