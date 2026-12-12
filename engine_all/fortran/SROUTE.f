      SUBROUTINE SROUTE                                                 SROU  1
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          SROU  2
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    SROU  3
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 SROU  4
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      SROU  5
     *  DUMSTR(11),DUMDEP(11),                                          SROU  6
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       SROU  7
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             SROU  8
     *  ISTMOD,ISTTYP,ISTOUT,                                           SROU  9
     *  QPUMP,DSTART,DSTOP,                                             SROU 10
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          SROU 11
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           SROU 12
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         SROU 13
      COMMON  /TBLK/DT,NDT,KDT                                          SROU 14
      DIMENSION    DUMTRM(11),DUMAO2(11)                                SROU 15
C                                                                       SROU 16
      DT=DT*60.0                                                        SROU 17
C                                                                       SROU 18
C                   INPUTS ARE  DT, QINST, KDT, STORO,                  SROU 19
C                               QOUTO, ATERM(11), AO2DT2(11)            SROU 20
C                   OUTPUTS ARE QOUST, STORE(150)                       SROU 21
C                   NOTE..  ALL FLOWS ARE IN CFS.                       SROU 22
C                                                                       SROU 23
      IF (KDT .GT. 1)  GO TO 1000                                       SROU 24
C                                                                       SROU 25
C                   INITIALISE                                          SROU 26
C                                                                       SROU 27
        QINSTL = 0.0                                                    SROU 28
        QOUSTL = QOUTO                                                  SROU 29
        STORL  = STORO                                                  SROU 30
        DT2    = DT/2.0                                                 SROU 31
C                                                                       SROU 32
 1000   TERM   = (QINSTL + QINST)*DT2 - (QOUSTL*DT2                     SROU 33
     *           - STORL)                                               SROU 34
      IF (TERM .GE. 0.0)  GO TO 2000                                    SROU 35
      WRITE(6,601)  TERM, KDT                                           SROU 36
  601 FORMAT(' ', '** RESET TERM =', F12.5, ' TO ZERO  ', I10)          SROU 37
        TERM   = 0.0                                                    SROU 38
C                                                                       SROU 39
C                   FIND 'O2DT2' CORRESPONDING TO 'TERM' ABOVE,         SROU 40
C                   BY LINEAR INTERPOLATION.                            SROU 41
C                                                                       SROU 42
 2000 DO 2050  I=1,11                                                   SROU 43
        DUMTRM(I) = ATERM(I)                                            SROU 44
 2050   DUMAO2(I) = AO2DT2(I)                                           SROU 45
C                                                                       SROU 46
      CALL INTERP(DUMTRM,DUMAO2,11,TERM,O2DT2,KFLAG)                    SROU 47
C                                                                       SROU 48
      IF  (KFLAG .NE. 0)  GO TO 901                                     SROU 49
        STOR  = TERM - O2DT2                                            SROU 50
        QOUST = O2DT2/DT2                                               SROU 51
CC    WRITE(6,61)                                                       SROU 52
C                                                                       SROU 53
C                   INITIALISE FOR NEXT TIME-STEP                       SROU 54
C                                                                       SROU 55
        QINSTL = QINST                                                  SROU 56
        QOUSTL = QOUST                                                  SROU 57
        STORL  = STOR                                                   SROU 58
      GO TO 9999                                                        SROU 59
C                                                                       SROU 60
C---------          ERROR MESSAGES                                      SROU 61
C                                                                       SROU 62
  901 IF (KFLAG .EQ. 10)  GO TO 902                                     SROU 63
      WRITE(6,691)                                                      SROU 64
  691 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS LESS THAN LSROU 65
     *OWEST VALUE ON CURVE (IN SUBRT. ROUTE)')                          SROU 66
      STOP                                                              SROU 67
C                                                                       SROU 68
  902 WRITE(6,692)                                                      SROU 69
  692 FORMAT('0 *** TERMINATE - INPUT TO INTERP PROCEDURE IS GREATER THASROU 70
     *N LARGEST VALUE ON CURVE (IN SUBRT. ROUTE)')                      SROU 71
      STOP                                                              SROU 72
C                                                                       SROU 73
 9999 DT=DT/60.0                                                        SROU 74
      RETURN                                                            SROU 75
      END                                                               SROU 76
C=======================================================================SROU 77
