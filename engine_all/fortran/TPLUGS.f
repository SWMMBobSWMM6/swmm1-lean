      SUBROUTINE TPLUGS                                                 TPLU  1
      COMMON/TABLES/KDEPTH(25),KLASS(25),PSIMAX(15),ALFMAX(15),         TPLU  2
     1              NN(25),MM(25),ANORM(15,51),QNORM(15,51),            TPLU  3
     2              DNORM(15,51),AFACT(15),RFACT(15)                    TPLU  4
      COMMON A(160,2,2) ,Q(160,2,2) , CPOLL(160,2,2,3), QMAX(160),      TPLU  5X
     1       QFULL(160), AFULL(160), DXDT(160),C1(160), SLOPE(160),     TPLU  6
     2       DIST(160), GEOM1(160), ROUGH(160), NOE(160), NUE(160,3),   TPLU  7
     3       INUE(160,3), NTYPE(160), JR(160), NKLASS, NE, NDT, EPSIL,  TPLU  8
     4       TIME, DT, M, KFULL, N, NOS, NPOLL, NPRINT, ITER,           TPLU  9
     5       QDWF(160), IOLD(160), P1(160), RNOFF(160), QINFIL(160),    TPLU 10
     6       WDWF(160,3), PLUTO(160,3), IR(160), P2(160), NIN(1000),    TPLU 11X
     7       P5(160),P6(160),P7(160),SCF(160),BARREL(160),              TPLU 12
     8       TITLE(40), NPE(20), NYN(20), NORDER(70), GEOM2(160),       TPLU 13X
     9       GEOM3(160) , P4(160),SCOUR(160), KSTORE(160)               TPLU 14
      COMMON  BODIN( 2,150),SSIN( 2,150),BODOUT,SSOUT,COLIN(2,150),     TPLU 15X
     *  QINST,QOUST,QINSTL( 2),QOUSTL( 2),STORL( 2),QOUTO( 2),STORO( 2),TPLU 16
     *  NSTOR,KSTOR,IPRINT( 2),IPOL( 2),IFLOOD( 2),ICOST( 2),DEPMAX( 2),TPLU 17
     *  ATERM( 2,11),AO2DT2( 2,11),BDEPTH( 2,11),BSTOR( 2,11),COLOUT,   TPLU 18X
     *  DUMSTR(11),DUMDEP(11),                                          TPLU 19
     *  KTSTEP,VOLIN( 2,150),VOLOUT( 2,150),STOR,CUMIN( 2),CUMOUT( 2),  TPLU 20
     *  SBOD( 2),SSS( 2),SCOL( 2),                                      TPLU 21X
     *  ISTMOD( 2),ISTTYP( 2),ISTOUT( 2),                               TPLU 22
     *  QPUMP( 2),DSTART( 2),DSTOP( 2),                                 TPLU 23
     *  DTON( 2),STORMX( 2),DTPUMP( 2),DTMORE( 2),STORF( 2),APLAN( 2),  TPLU 24
     *  CLAND( 2),CSTOR( 2),CPS( 2),CTOTAL( 2),CPCUYD( 2),CPACRE( 2),   TPLU 25
     *  LP,JP,LPREV( 2),LABEL,DETENT(150),FRAC(150),OUT1(10,200)        TPLU 26X
C                                                                       TPLU 27X
      DIMENSION QO1(150),QO2(150)                                       TPLU 28
      EQUIVALENCE (QO1(1),QMAX(1)),(QO2(1),QFULL(1))                    TPLU 29
C                                                                       TPLU 30
C                   GIVEN KTSTEP, VOLIN, VOLOUT & STORE ARRAYS, KTSTEP &TPLU 31
C                   FINDS LP AND JP (NUMBERS OF FIRST AND LAST PART-PLUGTPLU 32
C                   COMPUTES DETENT AND FRAC ARRAYS (KP=JP,LP)          TPLU 33
C                   (SUBPROGRAM BY G.T.)                                TPLU 34
C                                                                       TPLU 35
        LABEL  = 0                                                      TPLU 36
        LP      = KTSTEP                                                TPLU 37
        JP      = LPREV(KSTOR)                                          TPLU 38
        VIKK   = VOLIN(KSTOR,KTSTEP)                                    TPLU 39
        VOKK   = VOLOUT(KSTOR,KTSTEP)                                   TPLU 40
        SUM1=0.0                                                        TPLU 40A
        SUM    = 0.0                                                    TPLU 41
 1000   SUM    = SUM + VOLIN(KSTOR,LP)                                  TPLU 42
        SUM1= SUM + VOKK - VIKK                                         TPLU 42A
        BACK = SUM1 - STOR                                              TPLU 43
      IF (BACK .GT. VOKK)  GO TO 1100                                   TPLU 44
      GO TO 1200                                                        TPLU 45
 1100   BACK = VOKK                                                     TPLU 46
 1200 IF(BACK) 1300,1400,2000                                           TPLU 47
 1300   LP      = LP - 1                                                TPLU 48
      IF(LP-1)  5000,1000,1000                                          TPLU 49
C                                                                       TPLU 50
 1400 WRITE(6,601)                                                      TPLU 51
  601 FORMAT('0 A PART-PLUG = 0.  EXECUTION TERMINATED.')               TPLU 52
      STOP 1400                                                         TPLU 53
C                                                                       TPLU 54
 2000 IF(VIKK .LE. 0.0)  GO TO 4000                                     TPLU 55
      IF(LP .EQ. KTSTEP)  GO TO 3000                                    TPLU 56
C                                                                       TPLU 57
C                   GENERAL CASE                                        TPLU 58
C                        A NUMBER OF PLUGS AND PART-PLUGS LEAVE         TPLU 59
C                                                                       TPLU 60
      IF(LP .EQ. 1)  GO TO 2500                                         TPLU 61
      IF(JP .GT. 1)  GO TO 2800                                         TPLU 62
        NF     = JP + 1                                                 TPLU 63
      IF(NF .EQ. LP)  GO TO 2600                                        TPLU 64
        SOUT   = 0.0                                                    TPLU 65
        ML     = LP - 1                                                 TPLU 66
        NF     = JP + 1                                                 TPLU 67
      DO 2050  L=NF,ML                                                  TPLU 68
 2050   SOUT   = SOUT + VOLIN(KSTOR,L)                                  TPLU 69
        SOUT   = SOUT + BACK                                            TPLU 70
        STOT   = SOUT + VOLIN(KSTOR,JP)                                 TPLU 71
      IF(STOT .GE. VOKK)  GO TO 2400                                    TPLU 72
        FRAC(JP)= 1.0                                                   TPLU 73
 2100   RIJP    = KTSTEP - JP                                           TPLU 74
        DETENT(JP) = RIJP*DT                                            TPLU 75
      DO 2200  L=NF,ML                                                  TPLU 76
        FRAC(L)= 1.0                                                    TPLU 77
        RIL    = KTSTEP - L                                             TPLU 78
 2200   DETENT(L) = RIL*DT                                              TPLU 79
 2300   FRAC(LP)= BACK/VOLIN(KSTOR,LP)                                  TPLU 80
        RILP    = KTSTEP - LP                                           TPLU 81
        DETENT(LP) = RILP*DT                                            TPLU 82
        LPREV(KSTOR)  = LP                                              TPLU 83
      GO TO 9999                                                        TPLU 84
C                                                                       TPLU 85
 2400   FRONT  = VOKK - SOUT                                            TPLU 86
        FRAC(JP)= FRONT/VOLIN(KSTOR,JP)                                 TPLU 87
      GO TO 2100                                                        TPLU 88
C                                                                       TPLU 89
 2500   FRONT  = VOKK - BACK                                            TPLU 90
      GO TO 2300                                                        TPLU 91
C                                                                       TPLU 92
 2600   SOUT   = BACK + VOLIN(KSTOR,JP)                                 TPLU 93
      IF(SOUT .GE. VOKK)  GO TO 2700                                    TPLU 94
        FRAC(JP)= 1.0                                                   TPLU 95
        RIJP    = KTSTEP - JP                                           TPLU 96
        DETENT(JP) = RIJP*DT                                            TPLU 97
      GO TO 2300                                                        TPLU 98
C                                                                       TPLU 99
 2700   FRONT  = VOKK - BACK                                            TPLU100
        FRAC(JP)= FRONT/VOLIN(KSTOR,JP)                                 TPLU101
        RIJP    = KTSTEP - JP                                           TPLU102
        DETENT(JP) = RIJP*DT                                            TPLU103
      GO TO 2300                                                        TPLU104
C                                                                       TPLU105
 2800 IF (LP .EQ. JP)  GO TO 4100                                       TPLU106
        NF     = JP + 1                                                 TPLU107
      IF(NF .EQ. LP)  GO TO 2700                                        TPLU108
        SOUT   = 0.0                                                    TPLU109
        ML     = LP - 1                                                 TPLU110
      DO 2850  L=NF,ML                                                  TPLU111
 2850   SOUT   = SOUT + VOLIN(KSTOR,L)                                  TPLU112
        SOUT   = SOUT + BACK                                            TPLU113
      GO TO 2400                                                        TPLU114
C                                                                       TPLU115
C                   SPECIAL CASE                                        TPLU116
C                        INFLOW PLUG LARGER THAN BASIN VOLUME           TPLU117
C                                                                       TPLU118
 3000 IF(LP .EQ. 1)  GO TO 3700                                         TPLU119
      IF(JP .GT. 1)  GO TO 3800                                         TPLU120
        NF     = JP + 1                                                 TPLU121
      IF(NF .EQ. LP)  GO TO 3500                                        TPLU122
        SOUT   = 0.0                                                    TPLU123
        ML     = LP - 1                                                 TPLU124
        NF     = JP + 1                                                 TPLU125
      DO 3050  L=NF,ML                                                  TPLU126
 3050   SOUT   = SOUT + VOLIN(KSTOR,L)                                  TPLU127
        SOUT   = SOUT + BACK                                            TPLU128
        STOT   = SOUT + VOLIN(KSTOR,JP)                                 TPLU129
      IF(STOT .GE. VOKK)  GO TO 3400                                    TPLU130
       FRAC(JP)= 1.0                                                    TPLU131
 3100   RIJP    = KTSTEP - JP                                           TPLU132
        DETENT(JP) = RIJP*DT                                            TPLU133
      DO 3200  L=NF,ML                                                  TPLU134
        FRAC(L)= 1.0                                                    TPLU135
        RIL    = KTSTEP - L                                             TPLU136
 3200   DETENT(L) = RIL*DT                                              TPLU137
 3300   FRAC(LP)= BACK/VOLIN(KSTOR,LP)                                  TPLU138
        DETENT(LP) = DT*STOR/VIKK                                       TPLU139
        LPREV(KSTOR)  = LP                                              TPLU140
      GO TO 9999                                                        TPLU141
C                                                                       TPLU142
 3400   FRONT  = VOKK - SOUT                                            TPLU143
        FRAC(JP)= FRONT/VOLIN(KSTOR,JP)                                 TPLU144
      GO TO 3100                                                        TPLU145
C                                                                       TPLU146
 3500   SOUT   = BACK + VOLIN(KSTOR,JP)                                 TPLU147
        RIJP    = KTSTEP - JP                                           TPLU148
        DETENT(JP) = RIJP*DT                                            TPLU149
      IF(SOUT .GE. VOKK)  GO TO 3600                                    TPLU150
        FRAC(JP)= 1.0                                                   TPLU151
      GO TO 3300                                                        TPLU152
C                                                                       TPLU153
 3600   FRONT  = VOKK - BACK                                            TPLU154
        FRAC(JP)= FRONT/VOLIN(KSTOR,JP)                                 TPLU155
      GO TO 3300                                                        TPLU156
C                                                                       TPLU157
 3700   FRONT  = VOKK - BACK                                            TPLU158
        FRAC(LP)= BACK/VIKK                                             TPLU159
        DETENT(LP) = DT*STOR/VIKK                                       TPLU160
        LPREV(KSTOR)  = LP                                              TPLU161
      GO TO 9999                                                        TPLU162
C                                                                       TPLU163
 3800 IF (LP .EQ. JP)  GO TO 4100                                       TPLU164
        NF     = JP + 1                                                 TPLU165
      IF(NF .EQ. LP)  GO TO 3600                                        TPLU166
        SOUT   = 0.0                                                    TPLU167
        ML     = LP - 1                                                 TPLU168
      DO 3850  L=NF,ML                                                  TPLU169
 3850   SOUT   = SOUT + VOLIN(KSTOR,L)                                  TPLU170
        SOUT   = SOUT + BACK                                            TPLU171
        FRONT  = VOKK - SOUT                                            TPLU172
        FRAC(JP)= FRONT/VOLIN(KSTOR,JP)                                 TPLU173
      GO TO 3100                                                        TPLU174
C                                                                       TPLU175
C                   SPECIAL END CONDITION                               TPLU176
C                        NO INFLOW, OUTFLOW FROM STORAGE                TPLU177
C                                                                       TPLU178
 4000 IF (LP .EQ. JP)  GO TO 4100                                       TPLU179
        NF     = JP + 1                                                 TPLU180
      IF(NF .EQ. LP)  GO TO 4200                                        TPLU181
        SOUT   = 0.0                                                    TPLU182
        ML     = LP - 1                                                 TPLU183
      DO 4050  L=NF,ML                                                  TPLU184
 4050   SOUT   = SOUT + VOLIN(KSTOR,L)                                  TPLU185
        SOUT   = SOUT + SUM - STOR                                      TPLU186
      GO TO 2400                                                        TPLU187
C                                                                       TPLU188
 4100   FRAC(LP)= BACK/VOLIN(KSTOR,LP)                                  TPLU189
        RILP    = KTSTEP - LP                                           TPLU190
        DETENT(LP) = RILP*DT                                            TPLU191
        LPREV(KSTOR)  = LP                                              TPLU192
      GO TO 9999                                                        TPLU193
C                                                                       TPLU194
 4200   FRONT  = VOKK - BACK                                            TPLU195
        FRAC(JP)= FRONT/VOLIN(KSTOR,JP)                                 TPLU196
        RILP    = KTSTEP - LP                                           TPLU197
        DETENT(JP) = RILP*DT                                            TPLU198
      GO TO 2300                                                        TPLU199
C                                                                       TPLU200
 5000   LABEL  = 5000                                                   TPLU201
      GO TO 9999                                                        TPLU202
C                                                                       TPLU203
 9999 RETURN                                                            TPLU204
      END                                                               TPLU205
C=======================================================================TPLU206
