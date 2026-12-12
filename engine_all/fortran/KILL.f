      SUBROUTINE SKILL(CONVOL,SCIF,SCIN,QQIN,CCIN,CCOU)                  KILL  1
C                                                                       KILL  2
C                   GIVEN THE FIRST 5 ARGUMENTS,                        KILL  3
C                   COMPUTES COLIFORM MPN IN OUTFLOW = CCOU             KILL  4
C                                                                       KILL  5
C                   COMPUTE FRACTION F DOSED (ASSUMING 15 MIN DETENT. TIKILL  6
C                                                                       KILL  7
        QKILL = CONVOL/(15.0*60.0)                                      KILL  8
      IF (QKILL .GT. QQIN)  QKILL = QQIN                                KILL  9
        F     = QKILL/QQIN                                              KILL 10
C                   COMPUTE MPN COLIFORMS AFTER REMIXING OF DOSED FRACTIKILL 11
        CCIN  = CCIN*SCIN/SCIF                                          KILL 12
        CCTR  = CCIN*0.001                                              KILL 13
        CCOU  = F*CCTR + (1.0-F)*CCIN                                   KILL 14
C                                                                       KILL 15
      RETURN                                                            KILL 16
      END                                                               KILL 17
C=======================================================================KILL 18
