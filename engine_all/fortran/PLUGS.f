      SUBROUTINE PLUGS                                                  PLUG  1
      COMMON  /STBK/QIN(150),BODIN(150),SUSIN(150),COLIN(150),          PLUG  2
     *  QINST,QOUST,QINSTL,QOUSTL,STORL,QOUTO,STORO,                    PLUG  3
     *  ISPRIN,IPOL,DEPMAX,QOMAX,DEPTH,                                 PLUG  4
     *  ATERM(11),AO2DT2(11),BDEPTH(11),BSTOR(11),                      PLUG  5
     *  DUMSTR(11),DUMDEP(11),                                          PLUG  6
     *  VOLIN(150),VOLOUT(150),STOR,CUMIN,CUMOUT,                       PLUG  7
     *  SBOD,SSS,SCOL,BODOUT,SUSOUT,COLOUT,                             PLUG  8
     *  ISTMOD,ISTTYP,ISTOUT,                                           PLUG  9
     *  QPUMP,DSTART,DSTOP,                                             PLUG 10
     *  DTON,STORMX,DTPUMP,DTMORE,STORF,APLAN,                          PLUG 11
     *  CLAND,CSTOR,CPS,CTOTAL,CPCUYD,CPACRE,                           PLUG 12
     *  LP,JP,LPREV,LABEL,DETENT(150),FRAC(150)                         PLUG 13
      COMMON  /TBLK/DT,NDT,KDT                                          PLUG 14
C                                                                       PLUG 15
C                   GIVEN KDT, VOLIN, VOLOUT & STORE ARRAYS, KDT & LPREVPLUG 16
C                   FINDS JP AND LP (NUMBERS OF FIRST AND LAST PART-PLUGPLUG 17
C                   COMPUTES DETENT AND FRAC ARRAYS (KP=JP,LP)          PLUG 18
C                   (SUBPROGRAM BY G.T.)                                PLUG 19
C                                                                       PLUG 20
      DT=DT*60.0                                                        PLUG 21
        LABEL  = 0                                                      PLUG 22
        LP      = KDT                                                   PLUG 23
        JP      = LPREV                                                 PLUG 24
        VIKK   = VOLIN(KDT)                                             PLUG 25
        VOKK   = VOLOUT(KDT)                                            PLUG 26
      SUM1 = 0.0                                                        PLUG 27
        SUM    = 0.0                                                    PLUG 28
 1000   SUM    = SUM + VOLIN(LP)                                        PLUG 29
      SUM1 = SUM + VOKK - VIKK                                          PLUG 30
        BACK = SUM1  - STOR                                             PLUG 31
      IF (BACK .GT. VOKK)  GO TO 1100                                   PLUG 32
      GO TO 1200                                                        PLUG 33
 1100   BACK = VOKK                                                     PLUG 34
 1200 IF(BACK) 1300,1400,2000                                           PLUG 35
 1300   LP      = LP - 1                                                PLUG 36
      IF(LP-1)  5000,1000,1000                                          PLUG 37
C                                                                       PLUG 38
 1400 WRITE(6,601)                                                      PLUG 39
  601 FORMAT('0 A PART-PLUG = 0.  EXECUTION TERMINATED.')               PLUG 40
      STOP 1400                                                         PLUG 41
C                                                                       PLUG 42
 2000 IF(VIKK .LE. 0.0)  GO TO 4000                                     PLUG 43
      IF(LP .EQ. KDT)  GO TO 3000                                       PLUG 44
C                                                                       PLUG 45
C                   GENERAL CASE                                        PLUG 46
C                        A NUMBER OF PLUGS AND PART-PLUGS LEAVE         PLUG 47
C                                                                       PLUG 48
      IF(LP .EQ. 1)  GO TO 2500                                         PLUG 49
      IF(JP .GT. 1)  GO TO 2800                                         PLUG 50
        NN     = JP + 1                                                 PLUG 51
      IF(NN .EQ. LP)  GO TO 2600                                        PLUG 52
        SOUT   = 0.0                                                    PLUG 53
        M      = LP - 1                                                 PLUG 54
        NN     = JP + 1                                                 PLUG 55
      DO 2050  L=NN,M                                                   PLUG 56
 2050   SOUT   = SOUT + VOLIN(L)                                        PLUG 57
        SOUT   = SOUT + BACK                                            PLUG 58
        STOT   = SOUT + VOLIN(JP)                                       PLUG 59
      IF(STOT .GE. VOKK)  GO TO 2400                                    PLUG 60
        FRAC(JP)= 1.0                                                   PLUG 61
 2100   RIJP    = KDT - JP                                              PLUG 62
        DETENT(JP) = RIJP*DT                                            PLUG 63
      DO 2200  L=NN,M                                                   PLUG 64
        FRAC(L)= 1.0                                                    PLUG 65
        RIL    = KDT - L                                                PLUG 66
 2200   DETENT(L) = RIL*DT                                              PLUG 67
 2300   FRAC(LP)= BACK/VOLIN(LP)                                        PLUG 68
        RILP    = KDT - LP                                              PLUG 69
        DETENT(LP) = RILP*DT                                            PLUG 70
        LPREV  = LP                                                     PLUG 71
      GO TO 9999                                                        PLUG 72
C                                                                       PLUG 73
 2400   FRONT  = VOKK - SOUT                                            PLUG 74
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG 75
      GO TO 2100                                                        PLUG 76
C                                                                       PLUG 77
 2500   FRONT  = VOKK - BACK                                            PLUG 78
      GO TO 2300                                                        PLUG 79
C                                                                       PLUG 80
 2600   SOUT   = BACK + VOLIN(JP)                                       PLUG 81
      IF(SOUT .GE. VOKK)  GO TO 2700                                    PLUG 82
        FRAC(JP)= 1.0                                                   PLUG 83
        RIJP    = KDT - JP                                              PLUG 84
        DETENT(JP) = RIJP*DT                                            PLUG 85
      GO TO 2300                                                        PLUG 86
C                                                                       PLUG 87
 2700   FRONT  = VOKK - BACK                                            PLUG 88
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG 89
        RIJP    = KDT - JP                                              PLUG 90
        DETENT(JP) = RIJP*DT                                            PLUG 91
      GO TO 2300                                                        PLUG 92
C                                                                       PLUG 93
 2800 IF (LP .EQ. JP)  GO TO 4100                                       PLUG 94
        NN     = JP + 1                                                 PLUG 95
      IF(NN .EQ. LP)  GO TO 2700                                        PLUG 96
        SOUT   = 0.0                                                    PLUG 97
        M      = LP - 1                                                 PLUG 98
      DO 2850  L=NN,M                                                   PLUG 99
 2850   SOUT   = SOUT + VOLIN(L)                                        PLUG100
        SOUT   = SOUT + BACK                                            PLUG101
      GO TO 2400                                                        PLUG102
C                                                                       PLUG103
C                   SPECIAL CASE                                        PLUG104
C                        INFLOW PLUG LARGER THAN BASIN VOLUME           PLUG105
C                                                                       PLUG106
 3000 IF(LP .EQ. 1)  GO TO 3700                                         PLUG107
      IF(JP .GT. 1)  GO TO 3800                                         PLUG108
        NN     = JP + 1                                                 PLUG109
      IF(NN .EQ. LP)  GO TO 3500                                        PLUG110
        SOUT   = 0.0                                                    PLUG111
        M      = LP - 1                                                 PLUG112
        NN     = JP + 1                                                 PLUG113
      DO 3050  L=NN,M                                                   PLUG114
 3050   SOUT   = SOUT + VOLIN(L)                                        PLUG115
        SOUT   = SOUT + BACK                                            PLUG116
        STOT   = SOUT + VOLIN(JP)                                       PLUG117
      IF(STOT .GE. VOKK)  GO TO 3400                                    PLUG118
       FRAC(JP)= 1.0                                                    PLUG119
 3100   RIJP    = KDT - JP                                              PLUG120
        DETENT(JP) = RIJP*DT                                            PLUG121
      DO 3200  L=NN,M                                                   PLUG122
        FRAC(L)= 1.0                                                    PLUG123
        RIL    = KDT - L                                                PLUG124
 3200   DETENT(L) = RIL*DT                                              PLUG125
 3300   FRAC(LP)= BACK/VOLIN(LP)                                        PLUG126
        DETENT(LP) = DT*STOR/VIKK                                       PLUG127
        LPREV  = LP                                                     PLUG128
      GO TO 9999                                                        PLUG129
C                                                                       PLUG130
 3400   FRONT  = VOKK - SOUT                                            PLUG131
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG132
      GO TO 3100                                                        PLUG133
C                                                                       PLUG134
 3500   SOUT   = BACK + VOLIN(JP)                                       PLUG135
        RIJP    = KDT - JP                                              PLUG136
        DETENT(JP) = RIJP*DT                                            PLUG137
      IF(SOUT .GE. VOKK)  GO TO 3600                                    PLUG138
        FRAC(JP)= 1.0                                                   PLUG139
      GO TO 3300                                                        PLUG140
C                                                                       PLUG141
 3600   FRONT  = VOKK - BACK                                            PLUG142
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG143
      GO TO 3300                                                        PLUG144
C                                                                       PLUG145
 3700   FRONT  = VOKK - BACK                                            PLUG146
        FRAC(LP)= BACK/VIKK                                             PLUG147
        DETENT(LP) = DT*STOR/VIKK                                       PLUG148
        LPREV  = LP                                                     PLUG149
      GO TO 9999                                                        PLUG150
C                                                                       PLUG151
 3800 IF (LP .EQ. JP)  GO TO 4100                                       PLUG152
        NN     = JP + 1                                                 PLUG153
      IF(NN .EQ. LP)  GO TO 3600                                        PLUG154
        SOUT   = 0.0                                                    PLUG155
        M      = LP - 1                                                 PLUG156
      DO 3850  L=NN,M                                                   PLUG157
 3850   SOUT   = SOUT + VOLIN(L)                                        PLUG158
        SOUT   = SOUT + BACK                                            PLUG159
        FRONT  = VOKK - SOUT                                            PLUG160
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG161
      GO TO 3100                                                        PLUG162
C                                                                       PLUG163
C                   SPECIAL END CONDITION                               PLUG164
C                        NO INFLOW, OUTFLOW FROM STORAGE                PLUG165
C                                                                       PLUG166
 4000 IF (LP .EQ. JP)  GO TO 4100                                       PLUG167
        NN     = JP + 1                                                 PLUG168
      IF(NN .EQ. LP)  GO TO 4200                                        PLUG169
        SOUT   = 0.0                                                    PLUG170
        M      = LP - 1                                                 PLUG171
      DO 4050  L=NN,M                                                   PLUG172
 4050   SOUT   = SOUT + VOLIN(L)                                        PLUG173
        SOUT   = SOUT + SUM - STOR                                      PLUG174
      GO TO 2400                                                        PLUG175
C                                                                       PLUG176
 4100    FRAC(LP)= BACK/VOLIN(LP)                                       PLUG177
        RILP    = KDT - LP                                              PLUG178
        DETENT(LP) = RILP*DT                                            PLUG179
        LPREV  = LP                                                     PLUG180
      GO TO 9999                                                        PLUG181
C                                                                       PLUG182
 4200   FRONT  = VOKK - BACK                                            PLUG183
        FRAC(JP)= FRONT/VOLIN(JP)                                       PLUG184
        RILP    = KDT - LP                                              PLUG185
        DETENT(JP) = RILP*DT                                            PLUG186
      GO TO 2300                                                        PLUG187
C                                                                       PLUG188
 5000   LABEL  = 5000                                                   PLUG189
      GO TO 9999                                                        PLUG190
C                                                                       PLUG191
 9999 DT=DT/60.0                                                        PLUG192
      RETURN                                                            PLUG193
      END                                                               PLUG194
C=======================================================================PLUG195
