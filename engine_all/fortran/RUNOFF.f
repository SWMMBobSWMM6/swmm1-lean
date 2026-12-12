      SUBROUTINE RUNOFF                                                 RUNO  1
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            RUNO  2
C                                                                       RUNO  3
      WRITE(6,102)                                                      RUNO  4
  102 FORMAT('1    ENTRY MADE TO RUNOFF MODEL')                         RUNO  5
      INCNT=INCNT+1                                                     RUNO  6
      IOUTCT=IOUTCT+1                                                   RUNO  7
      CALL HYDRO                                                        RUNO  8
      CALL GRAPH(0)                                                     RUNO  9
      CALL SFQUAL                                                       RUNO 10
      RETURN                                                            RUNO 11
      END                                                               RUNO 12
