      SUBROUTINE LOOPQL                                                 LOOP  1
C                                                                       LOOP  2
C                                       QUALITY CYCLE LOOP              LOOP  3
C                                                                       LOOP  4
C                                                                       LOOP  5
C                                       SPECIFICATION STATEMENTS        LOOP  6
C                                                                       LOOP  7
C                                       GENERAL AND CONTROL             LOOP  8
C                                                                       LOOP  9
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10)                      LOOP 10
      COMMON JGW,NTC,NQCYC,DELTQ,QE,QF,ALPHA(30),TITLSW(30),ICOL(10)    LOOP 11
     1 ,ISWCH(10),REAER(6),DECAY(6),XR(6),XME(6),XMF(6),XMEO(6)         LOOP 12
     2 ,N5,N6,N10,N20,N30,N40,NSTART,XRQD                               LOOP 13
C                                                                       LOOP 14
C                                       JUNCTIONS                       LOOP 15
C                                                                       LOOP 16
      COMMON NJ,NCHAN(100,8),QIN(100),QOU(100),VOL(100),VOLO(100)       LOOP 17
     1 ,AS(100)                                                         LOOP 18
C                                                                       LOOP 19
C                                       CHANNELS                        LOOP 20
C                                                                       LOOP 21
      COMMON NC,NJUNC(225,2),Q(225),LEN(225),U(225)                     LOOP 22
C                                                                       LOOP 23
C                                       STORMWATER                      LOOP 24
C                                                                       LOOP 25
      COMMON NJSW,JSW(20)                                               LOOP 26
     1,MJSW,ISW(20),TT(2),CT(6,20,2),INSTM                              LOOP 27
C                                                                       LOOP 28
C                                       QUALITY                         LOOP 29
C                                                                       LOOP 30
      COMMON KCON,KCONO,C2(6),CS(6),ICON(6),CSAT(6),C(100,6),SUMC(100,6)LOOP 31
     1 ,CMAX(100,6),CMIN(100,6),MADD(100,6),DCDT(100,6),CE(6,20,2)      LOOP 32
     2 ,TE( 6),TEP( 6),SLOPE(20),CSPIN(100,6),TITLE(6,6),TEO(6)         LOOP 33
C                                                                       LOOP 34
C                                       PRINTING                        LOOP 35
C                                                                       LOOP 36
      COMMON NQPRT,ITCPRT,LQCPRT,NSTPRT,NQCTOT,ISKIP,MSTPRT,NPRT,KPRT   LOOP 37
      COMMON /ST1/ TITEL(40)                                            LOOP 38
C                                                                       LOOP 39
C                                                                       LOOP 40
      REAL MADD,LEN                                                     LOOP 41
C                                                                       LOOP 42
C                                                                       LOOP 43
      IF(INSTM.LT.1) IFLG=0                                             LOOP 44
      IF(INSTM.NE.1) GO TO 190                                          LOOP 45
      N21=JIN(INCNT)                                                    LOOP 46
      IF(N21.EQ.0) GO TO 190                                            LOOP 47
      REWIND N21                                                        LOOP 48
      READ (N21) TITEL                                                  LOOP 49
      WRITE (6,7093) TITEL                                              LOOP 50
 7093 FORMAT(1H1,20A4)                                                  LOOP 51
      READ(N21) NSTEPS,MJSW,NCON ,TDELT,TZERO,TAREA                     LOOP 52X
      TZ=TZERO/3600.                                                    LOOP 53
      WRITE(6,7091) NSTEPS,MJSW,NCON,TDELT,TZ,TAREA                     LOOP 54X
 7091 FORMAT(1H0,' DATA TRANSMITTED FROM INPUT FILE'/                   LOOP 55
     1' NUMBER OF STEPS            ='I5/                                LOOP 56
     2' NUMBER OF INPUT POINTS     ='I5/                                LOOP 57
     3' NUMBER OF CONSTITUENTS     ='I5/                                LOOP 58
     4' TIME INCREMENT             ='F8.0,' SECS'/                      LOOP 59
     5' INITIAL TIME               ='F10.2,' HRS'/                      LOOP 60X
     6' TOTAL AREA                 ='F10.2,' ACREA')                    LOOP 60A
      READ(N21) (ISW(L),L=1,MJSW)                                       LOOP 61
      WRITE (6,6501) (ISW(L),L=1,MJSW)                                  LOOP 63
 6501 FORMAT(1H0,'INPUT POINTS ARE LISTED BELOW',/(10X,10I10))          LOOP 64
      READ(N21) TT(1),(D,L=1,MJSW),((CT(K,L,1),K=1,NCON),L=1,MJSW)      LOOP 65
      TH=TT(1)/3600.                                                    LOOP 67
      WRITE(6,6503)                                                     LOOP 68
 6503 FORMAT(1H0,' LOADINGS FROM DATA FILE'//7X,'TIME BOD LBS/MIN SS LBSLOOP 69
     1/MIN')                                                            LOOP 70
      WRITE(6,6502) TH,((CT(K,L,1),K=1,NCON),L=1,MJSW)                  LOOP 71
 6502 FORMAT(F12.2,10F11.3)                                             LOOP 72
      READ(N21) TT(2),(D,L=1,MJSW),((CT(K,L,2),K=1,NCON),L=1,MJSW)      LOOP 73
      TH=TT(2)/3600.                                                    LOOP 75
      WRITE(6,6502) TH,((CT(K,L,2),K=1,NCON),L=1,MJSW)                  LOOP 76
      NINREC=2                                                          LOOP 77
      I1=1                                                              LOOP 78
      I2=2                                                              LOOP 79
      TIME=TZERO                                                        LOOP 80
      TTP=TIME                                                          LOOP 81
  190 CONTINUE                                                          LOOP 82
C                                       MAIN LOOP                       LOOP 83
C                                                                       LOOP 84
      DO 548 ICYC=1,NQCYC                                               LOOP 85
      MSTPRT=ICYC                                                       LOOP 86
C                                                                       LOOP 87
C                                       READ HYDRAULIC INFORMATION FROM LOOP 88
C                                       FAST DRUM(DISC)                 LOOP 89
C                                                                       LOOP 90
      READ(N10) NQ,(Q(N),U(N),N=1,NC),(VOL(J),QIN(J),QOU(J),J=1,NJ)     LOOP 91
      DO 200 J=1,NJ                                                     LOOP 92
      IF(QIN(J).LT.0.) QIN(J)=0.                                        LOOP 93
  200 CONTINUE                                                          LOOP 94
C                                                                       LOOP 95
C                                                                       LOOP 96
C                                       VARIABLE FLOW INTERPOLATION     LOOP 97
C                                       OR AVERAGING                    LOOP 98
C                                                                       LOOP 99
      IF(INSTM.EQ.0) GO TO 4470                                         LOOP100
      TIME=TIME+DELTQ                                                   LOOP101
      IF(N21.EQ.0) GO TO 2050                                           LOOP102
      DO 2010 L=1,MJSW                                                  LOOP103
      J=ISW(L)                                                          LOOP104
      DO 2010 K=1,NCON                                                  LOOP105
 2010 MADD(J,K)=CSPIN(J,K)*DELTQ/.1857                                  LOOP106
      WRITE(6,6503)                                                     LOOP107
 2012 IF(TIME-TT(I2)) 2040,2015,2015                                    LOOP108
 2015 DO 2020 L=1,MJSW                                                  LOOP109
      J=ISW(L)                                                          LOOP110
      DO 2020 K=1,NCON                                                  LOOP111
 2020 MADD(J,K)=MADD(J,K)+CT(K,L,I1)*(TT(I2)-TTP)                       LOOP112
      TTP=TT(I2)                                                        LOOP113
      ITEMP=I2                                                          LOOP114
      I2=I1                                                             LOOP115
      I1=ITEMP                                                          LOOP116
      IF(NINREC-NSTEPS) 2025,2030,2030                                  LOOP117
 2025 READ(N21) TT(I2),(D,L=1,MJSW),((CT(K,L,I2),K=1,NCON),L=1,MJSW)    LOOP118
      TH=TT(I2)/3600.                                                   LOOP120
      WRITE(6,6502) TH,((CT(K,L,I2),K=1,NCON),L=1,MJSW)                 LOOP121
      NINREC=NINREC+1                                                   LOOP122
      GO TO 2012                                                        LOOP123
 2030 TT(I2)=TT(I1)+TT(I1)-TT(I2)                                       LOOP124
      DO 2035 L=1,MJSW                                                  LOOP125
      DO 2035 K=1,NCON                                                  LOOP126
 2035 CT(K,L,I2)=0.                                                     LOOP127
      GO TO 2012                                                        LOOP128
 2040 DO 2045 L=1,MJSW                                                  LOOP129
      J=ISW(L)                                                          LOOP130
      DO 2045 K=1,NCON                                                  LOOP131
 2045 MADD(J,K)=(MADD(J,K)+CT(K,L,I1)*(TIME-TTP))/DELTQ *  267.408      LOOP132
      TTP=TIME                                                          LOOP133
 2050 IF(NJSW.EQ.0) GO TO 4470                                          LOOP134
      DO 4400 K=1,KCONO                                                 LOOP135
      IF (TIME.LE.TE(K)) GO TO 4400                                     LOOP136
      TEO(K) = TE(K)                                                    LOOP137
      DO 4440 L =1,NJSW                                                 LOOP138
      CE(K,L,1) = CE(K,L,2)                                             LOOP139
 4440 CONTINUE                                                          LOOP140
C                                                                       LOOP141
C                                       READ TIME AND LOADING RATE      LOOP142
C                                                                       LOOP143
      READ (N5,4320) TE(K),(CE(K,L,2), L = 1,NJSW)                      LOOP144
 4320 FORMAT (8F10.0)                                                   LOOP145
      TEP(K) = TE(K)/3600.                                              LOOP146
      WRITE (N6,4380) K,TEP(K)                                          LOOP147
 4380 FORMAT (1H010X,42H INPUT, POUNDS PER DAY, CONSTITUENT NUMBER,I5,5HLOOP148
     1 AT  ,F6.2,17H HOURS FROM START/)                                 LOOP149
      DO 4420 L =1,NJSW                                                 LOOP150
      WRITE (N6,4340) JSW(L), CE(K,L,2)                                 LOOP151
 4340 FORMAT(1H 10X,I5,10E10.4)                                         LOOP152
 4420 CONTINUE                                                          LOOP153
 4400 CONTINUE                                                          LOOP154
      DO 4460 K=1,KCONO                                                 LOOP155
      DO 4460 L =1,NJSW                                                 LOOP156
      J = JSW(L)                                                        LOOP157
      SLOPE(L)=(CE(K,L,2)-CE(K,L,1))/(TE(K)-TEO(K))                     LOOP158
      MADD(J,K)=CSPIN(J,K)+(CE(K,L,1)+SLOPE(L)*(TIME-TEO(K)))*0.1857    LOOP159
 4460 CONTINUE                                                          LOOP160
 4470 CONTINUE                                                          LOOP161
C                                                                       LOOP162
C                                                                       LOOP163
C                                       SET BOUNDARY CONCENTRATION      LOOP164
C                                       CONDITIONS                      LOOP165
C                                                                       LOOP166
      DO 230 KC=1,KCONO                                                 LOOP167
      IC=ICON(KC)                                                       LOOP168
      IF(IFLG-1) 208,210,220                                            LOOP169
  208 DO 209 KCC=1,KCON                                                 LOOP170
      XME(KCC)=1.                                                       LOOP171
  209 XMEO(KCC)=0.                                                      LOOP172
  210 IF(QIN(JGW)) 211,211,215                                          LOOP173
  211 IF(QOU(JGW)) 215,215,221                                          LOOP174
  215 IFLG=1                                                            LOOP175
      IF(IC.EQ.0) GO TO 218                                             LOOP176
      MADD(JGW,IC)=((XRQD/XME(IC)*XMEO(IC)+CSAT(KC))*QIN(JGW))/DELTQ    LOOP177
  218 MADD(JGW,KC)=((XRQD/XME(KC)*XMEO(KC)+CS(KC)  )*QIN(JGW))/DELTQ    LOOP178
      GO TO 230                                                         LOOP179
  220 IF(QOU(JGW)) 215,215,226                                          LOOP180
  221 IFLG=2                                                            LOOP181
      DO 223 KCC=1,KCON                                                 LOOP182
      XME(KCC)=1.                                                       LOOP183
  223 XMEO(KCC)=0.                                                      LOOP184
  226 IF(IC.EQ.0) GO TO 227                                             LOOP185
      XME(IC)=XME(IC)+QOU(JGW)                                          LOOP186
      XMEO(IC)=XMEO(IC)+QOU(JGW)*(C(JGW,IC)-CSAT(KC))                   LOOP187
  227 XME(KC)=XME(KC)+QOU(JGW)                                          LOOP188
      XMEO(KC)=XMEO(KC)+QOU(JGW)*(C(JGW,KC)-CS(KC))                     LOOP189
  230 CONTINUE                                                          LOOP190
C                                                                       LOOP191
C                                                                       LOOP192
C                                       COMPUTE CONCENTRATION CHANGES   LOOP193
C                                                                       LOOP194
      DO 280 J=1,NJ                                                     LOOP195
      IF(NCHAN(J,1).EQ.0) GO TO 280                                     LOOP196
      SUMQ=0.                                                           LOOP197
      DO 245 KC=1,KCON                                                  LOOP198
  245 DCDT(J,KC)=0.                                                     LOOP199
C                                                                       LOOP200
C                                                                       LOOP201
C                                       ADVECTIVE MOVEMENT IN CHANNELS  LOOP202
C                                                                       LOOP203
      DO 260 K=1,8                                                      LOOP204
      N=NCHAN(J,K)                                                      LOOP205
      IF(N.EQ.0) GO TO 260                                              LOOP206
      JL=NJUNC(N,1)                                                     LOOP207
      JH=NJUNC(N,2)                                                     LOOP208
      IF((J.EQ.JL).AND.(Q(N).GE.0.)) GO TO 260                          LOOP209
      IF((J.EQ.JH).AND.(Q(N).LE.0.)) GO TO 260                          LOOP210
      IF((ABS(U(N)*DELTQ)).GT.LEN(N)) U(N)=SIGN(LEN(N)/DELTQ,U(N))      LOOP211
      SUMQ=SUMQ+ABS(Q(N))                                               LOOP212
      DO 250 KC=1,KCON                                                  LOOP213
  250 DCDT(J,KC)=DCDT(J,KC)+ABS(Q(N))*(U(N)*(C(JL,KC)-C(JH,KC))/LEN(N)) LOOP214
  260 CONTINUE                                                          LOOP215
  265 CONTINUE                                                          LOOP216
      DO 270 KC=1,KCON                                                  LOOP217
      IF (SUMQ.EQ.0.) GO TO 270                                         LOOP218
      DCDT(J,KC)=(DCDT(J,KC)/SUMQ)*DELTQ                                LOOP219
  270 CONTINUE                                                          LOOP220
  280 CONTINUE                                                          LOOP221
C                                                                       LOOP222
C                                                                       LOOP223
C                                       UPDATE CONCENTRATION AND CHECK  LOOP224
C                                       DEPLETION                       LOOP225
C                                                                       LOOP226
      DO 285 J=1,NJ                                                     LOOP227
      IF(NCHAN(J,1).EQ.0) GO TO 285                                     LOOP228
      DO 284 KC=1,KCON                                                  LOOP229
      C(J,KC)=C(J,KC)+DCDT(J,KC)                                        LOOP230
      IF(C(J,KC).LT.0.) C(J,KC)=0.                                      LOOP231
  284 CONTINUE                                                          LOOP232
  285 CONTINUE                                                          LOOP233
C                                                                       LOOP234
C                                                                       LOOP235
C                                       SOURCE CONTRIBUTION             LOOP236
C                                                                       LOOP237
      DO 289 J=1,NJ                                                     LOOP238
      IF (VOL(J) .LE. 0.0) GO TO 289                                    LOOP239
      DO 288 KC=1,KCON                                                  LOOP240
  288 C(J,KC) = C(J,KC)+(MADD(J,KC)/VOL(J))*DELTQ                       LOOP241
  289 CONTINUE                                                          LOOP242
C                                                                       LOOP243
C                                                                       LOOP244
C                                       DECAY AND REAERATION            LOOP245
C                                                                       LOOP246
      IF(ISWCH(4).NE.1) GO TO 300                                       LOOP247
      DO 295 J=1,NJ                                                     LOOP248
      IF(NCHAN(J,1).EQ.0) GO TO 295                                     LOOP249
      DO 290 KC=1,KCONO                                                 LOOP250
      IC=ICON(KC)                                                       LOOP251
      IF(IC.EQ.0) GO TO 290                                             LOOP252
      CLOSS=C(J,KC)*DECAY(KC)                                           LOOP253
      IF(CLOSS.GT.C(J,IC)) CLOSS=C(J,IC)                                LOOP254
      OGAIN=(CSAT(KC)-C(J,IC))*AS(J)*REAER(KC)                          LOOP255
      IF(OGAIN.LT.0.) OGAIN=0.                                          LOOP256
      C(J,KC)=C(J,KC)-CLOSS                                             LOOP257
      C(J,IC)=C(J,IC)-CLOSS+OGAIN                                       LOOP258
      IF(C(J,IC).GT.CSAT(KC)) C(J,IC)=CSAT(KC)                          LOOP259
      IF(C(J,IC).LT.0.) C(J,IC)=0.                                      LOOP260
  290 CONTINUE                                                          LOOP261
  295 CONTINUE                                                          LOOP262
  300 CONTINUE                                                          LOOP263
C                                                                       LOOP264
C                                                                       LOOP265
C                                       ACCUMULATE MINIMUM, MAXIMUM,    LOOP266
C                                       AND MEAN CONCENTRATIONS         LOOP267
C                                                                       LOOP268
      DO 320 J=1,NJ                                                     LOOP269
      DO 320 KC=1,KCON                                                  LOOP270
      IF(CMIN(J,KC).GT.C(J,KC)) CMIN(J,KC)=C(J,KC)                      LOOP271
      IF(CMAX(J,KC).LT.C(J,KC)) CMAX(J,KC)=C(J,KC)                      LOOP272
  320 SUMC(J,KC)=SUMC(J,KC)+C(J,KC)                                     LOOP273
      IF (NQPRT.EQ.0) GO TO 4500                                        LOOP274
      IF (NSTPRT.LT.ITCPRT) GO TO 4500                                  LOOP275
      IF (LQCPRT.LT.NQCTOT) GO TO 4500                                  LOOP276
      CALL QPRINT                                                       LOOP277
 4500 CONTINUE                                                          LOOP278
C                                                                       LOOP279
C                                                                       LOOP280
C                                       END QUALITY CYCLE LOOP          LOOP281
C                                                                       LOOP282
  548 CONTINUE                                                          LOOP283
      RETURN                                                            LOOP284
      END                                                               LOOP285
