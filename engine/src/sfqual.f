      SUBROUTINE SFQUAL                                                 SFQU  1 
C===========METCALF & EDDY ENGINEERS' SURFACE QUALITY MODEL============ SFQU  2 
C                                                                       SFQU  3 
      COMMON /TAPES/ INCNT,IOUTCT,JIN(10),JOUT(10),NSCRAT(5)            SFQU  4 
      COMMON NW,NG,NIN,HISTOG,TRAIN,DELT,DELT2,NOW,NOG,NSTEP,TAREA,     SFQU  5 
     1 TIME,TIME2,RI,RLOSS,SUMR,SUMI,SUMOFF,SUMST,NSHED,NING            SFQU  6 
      COMMON KNUM(160),INPUT(160),ASUB(160),GUTTER(160),KLAND(160)   ,  SFQU  7 
     *           TOTDD(160),REMDD(160),                                 SFQU  8 
     *           PO(160),                                               SFQU  9 
     *           RUNCFS(2,160),AVGFLO(160),                             SFQU 10 
     *           POP(160),POPSS(160),                                   SFQU 11 
     *           CBSUM(160),CBLBS(2,160),CBINC(160),                    SFQU 12 
     *           CBASTH(160),ATOT(160),C(160)                           SFQU 13 
     *          ,SFCOLI(160),IKOUNT(160),CCOLI(160),TCCOLI(160)         SFQU 14 
      COMMON JN(160),RUNTMP(160),IPOINT(160),BOD(160),SS(160)           SFQU 15 
      COMMON TITLE(40)                                                  SFQU 16 
      COMMON TPOPSS(160),TCBINC(160),TCBAST(160),TPOP(160)              SFQU 17 
      DATA NQUAL/3/                                                     SFQU 18 
C  READ NUMBER OF SUBAREAS , TIME INTERVAL IN MINUTES, AND STARTING TIMESFQU 19 
C     OF STORM.                                                         SFQU 20 
      READ(05,200)KTNUM,NINLTS,DT,KHOUR,KMIN,NTSTEP,NPRINT              SFQU 21 
  200 FORMAT(2I5,F5.0,4I5)                                              SFQU 22 
      IFPRNT=NSCRAT(3)                                                  SFQU 23 
      REWIND IFPRNT                                                     SFQU 24 
      WRITE(06,601) KTNUM,NINLTS,DT,KHOUR,KMIN                          SFQU 25 
  601 FORMAT('1NUMBER OF SUBAREAS, KTNUM =', I4, /                      SFQU 26 
     *       ' NUMBER OF INLETS,  NINLTS =', I4,/                       SFQU 27 
     *       ' TIME INTERVAL (MIN),   DT =', F6.2, /                    SFQU 28 
     *       ' STORM START TIME (HR:MIN) =', I3, ':', I2)               SFQU 29 
C  READ IN DATA FOR ESTIMATING AVAILABLE BOD AND DUST AND DIRT          SFQU 30 
      READ(05,201) DRYDAY,CLFREQ,NOPASS                                 SFQU 31 
  201 FORMAT (2F10.0,I5)                                                SFQU 32 
      WRITE(06,602) DRYDAY,CLFREQ,NOPASS                                SFQU 33 
  602 FORMAT('0DRYDAY =', F10.0, ', CLFREQ=', F10.0, ', NOPASS =', I5)  SFQU 34 
      IF(DRYDAY-CLFREQ) 10,10,11                                        SFQU 35 
   11 CLEAN=DRYDAY/CLFREQ                                               SFQU 36 
      NCLEAN=CLEAN                                                      SFQU 37 
      IF(NOPASS-2) 13,14,15                                             SFQU 38 
   13 IF(CLFREQ.GT.15.) REFF=0.60                                       SFQU 39 
      IF(CLFREQ.LE.15.) REFF=0.70                                       SFQU 40 
      IF(CLFREQ.LE.7.) REFF=0.75                                        SFQU 41 
      GO TO 10                                                          SFQU 42 
   14 IF(CLFREQ.GT.15.) REFF=0.88                                       SFQU 43 
      IF(CLFREQ.LE.15.) REFF=0.92                                       SFQU 44 
      IF(CLFREQ.LE.7.) REFF=0.95                                        SFQU 45 
      GO TO 10                                                          SFQU 46 
   15 REFF=0.98                                                         SFQU 47 
   10 CONTINUE                                                          SFQU 48 
                                                                        SFQU 49 
C  CATCHBASIN CONTRIBUTIONS                                             SFQU 50 
C  READ CB DENSITY (AVE NO PER ACRE), CONCENTRATION OF BOD IN MG/L      SFQU 51 
C     AND STORED VOLUME OF LIQUID IN GALLONS                            SFQU 52 
      READ(05,210) CBDEN,CBBOD,CBVOL                                    SFQU 53 
  210 FORMAT(3F10.0)                                                    SFQU 54 
      WRITE(06,603) CBDEN, CBBOD, CBVOL                                 SFQU 55 
  603 FORMAT('0AVERAGE NO. CB/ACRE,     CBDEN =', F10.0,/               SFQU 56 
     *       ' CB CONTENTS BOD (MG/L), CBBOD =', F10.0, /               SFQU 57 
     *       ' CB STORED VOLUME (GAL), CBVOL =', F10.0 )                SFQU 58 
      IF(CBDEN.EQ.0.0) GO TO 19                                         SFQU 59 
      POOCB=CBVOL*CBBOD*8.34/1000000.                                   SFQU 60 
C  POOCB=LBS BOD AVAIL IN EACH CB AT START OF STORM                     SFQU 61 
C  CB'S ARE EXPECTED TO HAVE A CONSTANT CONCENTRATION REGARDLESS OF     SFQU 62 
C  LAND USE                                                             SFQU 63 
C     IF DRYDAY IS GREATER THAN 1.0                                     SFQU 64 
      IF(DRYDAY.GE.1) GO TO 19                                          SFQU 65 
      POOCB=SQRT(DRYDAY)*POOCB                                          SFQU 66 
   19 CONTINUE                                                          SFQU 67 
C                                                                       SFQU 68 
C                                                                       SFQU 69 
      WRITE(06,778)                                                     SFQU 70 
  778 FORMAT('0KNUM/INPUT/KLAND     ASUB     GUTTER')                   SFQU 71 
      DO 300 K=1,KTNUM                                                  SFQU 72 
      READ(05,202) KNUM(K),INPUT(K),KLAND(K),ASUB(K),GUTTER(K)          SFQU 73 
      WRITE(6,202) KNUM(K),INPUT(K),KLAND(K),ASUB(K),GUTTER(K)          SFQU 74 
  202 FORMAT (3I5,2F10.2)                                               SFQU 75 
C  GUTTER EQUALS GUTTER LENGTH IN 100'S OF FEET. DD=DUST AND DIRT       SFQU 76 
C     ACCUMULATION PER DAY. FACTORS ARE FROM CHICAGO APWA STUDY.        SFQU 77 
      IF(KLAND(K).EQ.1) DD    =0.7*GUTTER(K)                            SFQU 78 
      IF(KLAND(K).EQ.2) DD    =2.3*GUTTER(K)                            SFQU 79 
      IF(KLAND(K).EQ.3) DD    =3.3*GUTTER(K)                            SFQU 80 
      IF(KLAND(K).EQ.4) DD    =4.6*GUTTER(K)                            SFQU 81 
      IF(KLAND(K).EQ.5) DD    =1.5*GUTTER(K)                            SFQU 82 
      IF(DRYDAY-CLFREQ) 16,16,17                                        SFQU 83 
   16 TOTDD(K)=DRYDAY*DD                                                SFQU 84 
      GO TO 18                                                          SFQU 85 
C  GS IS A FACTOR IN A GEOMETRIC SERIES                                 SFQU 86 
C  TGS IS THE SUM OF THIS GEOMETRIC SERIES PLUS 1.0                     SFQU 87 
   17 TGS=1.00                                                          SFQU 88 
      DO 99 IK=1,NCLEAN                                                 SFQU 89 
      GS=(1.00-REFF)**IK                                                SFQU 90 
      TGS=TGS+GS                                                        SFQU 91 
   99 CONTINUE                                                          SFQU 92 
      TOTDD(K)=CLFREQ*DD*TGS                                            SFQU 93 
C  DRYDAYS MUST BE ADJUSTED TO ALLOW FOR CARRYOVER FOR EARLIER STORMS   SFQU 94 
C  TOTDD IS AVAILABLE DUST AND DIRT AT START OF STORM IN POUNDS         SFQU 95 
C  AVAILABLE BOD COMPUTATION FOLLOWS                                    SFQU 96 
   18 IF(KLAND(K).EQ.1) SFBOD    =5.0*TOTDD(K)/1000.                    SFQU 97 
      IF(KLAND(K).EQ.2) SFBOD    =3.6*TOTDD(K)/1000.                    SFQU 98 
      IF(KLAND(K).EQ.3) SFBOD    =7.7*TOTDD(K)/1000.                    SFQU 99 
      IF(KLAND(K).EQ.4) SFBOD    =3.0*TOTDD(K)/1000.                    SFQU100 
      IF(KLAND(K).EQ.5) SFBOD    =5.0*TOTDD(K)/1000.                    SFQU101 
C  SFBOD IS AVAILABLE SOLUABLE BOD CONTAINED IN THE DUST AND DIRT AT    SFQU102 
C  THE START OF THE STORM ON THE SURFACE IN POUNDS.                     SFQU103 
      PO(K)=SFBOD                                                       SFQU104 
      REMDD(K)=TOTDD(K)                                                 SFQU105 
C  REMDD = REMAINING DUST AND DIRT FROM PREVIOUS TIME STEP              SFQU106 
  300 CONTINUE                                                          SFQU107 
      A=0.0004*DT                                                       SFQU108 
      B=0.0025*DT                                                       SFQU109 
      TMINS=DT                                                          SFQU110 
C          = TIME INTERVAL IN MINUTES                                   SFQU111 
      TSEC=TMINS*60.0                                                   SFQU112 
      T=TMINS/60.0                                                      SFQU113 
      CONVER=1000000.0/(3600.0*T*62.4)                                  SFQU114 
      CONV2=60.0*283.2                                                  SFQU115 
C  CONV2 CONVERTS FLOW IN CFS TO FLOW IN 100ML/MIN                      SFQU116 
C                                                                       SFQU117 
C                                                                       SFQU118 
      INPT=NSCRAT(1)                                                    SFQU119 
      REWIND INPT                                                       SFQU120 
      READ(INPT) NOW,(JN(N),N=1,NOW)                                    SFQU121 
      IF(NOW.NE.NINLTS) STOP                                            SFQU122 
      DO 1260 N=1,NINLTS                                                SFQU123 
      TPOP(N)=0.0                                                       SFQU124 
      TPOPSS(N)=0.0                                                     SFQU125 
      TCBAST(N)=0.0                                                     SFQU126 
      TCBINC(N)=0.0                                                     SFQU127 
      J=1                                                               SFQU128 
      DO 1245 K=1,KTNUM                                                 SFQU129 
      CCOLI(K)=0.0                                                      SFQU130 
      TCCOLI(K)=0.0                                                     SFQU131 
      IKOUNT(K)=0                                                       SFQU132 
      IF(JN(N)-INPUT(K))1240,1250,1240                                  SFQU133 
 1240 IF(K.EQ.KTNUM) GO TO 1245                                         SFQU134 
      IF(INPUT(K+1).NE.INPUT(K)) J=J+1                                  SFQU135 
 1245 CONTINUE                                                          SFQU136 
 1250 IPOINT(N)=J                                                       SFQU137 
 1260 CONTINUE                                                          SFQU138 
      J=1                                                               SFQU139 
      DO 1270 K=1,KTNUM                                                 SFQU140 
      JN(J)=INPUT(K)                                                    SFQU141 
      IF(K.EQ.KTNUM)GO TO 1270                                          SFQU142 
      IF(INPUT(K+1).NE.INPUT(K)) J=J+1                                  SFQU143 
 1270 CONTINUE                                                          SFQU144 
      TZERO=0.                                                          SFQU145 
      TZERO=3600.*FLOAT(KHOUR)+60.*FLOAT(KMIN)                          SFQU146 
      NOUT=JOUT(IOUTCT)                                                 SFQU147 
      REWIND NOUT                                                       SFQU148 
      TIME=TZERO                                                        SFQU149 
      READ(NOUT) TITLE                                                  SFQU150 
      REWIND NOUT                                                       SFQU151 
      WRITE(NOUT)(TITLE(I),I=1,40)                                      SFQU152 
      WRITE(NOUT) NTSTEP,NINLTS,NQUAL,TSEC,TZERO,TAREA                  SFQU153X
      WRITE(NOUT) (JN(K),K=1,NINLTS)                                    SFQU154 
      WRITE(06,779)                                                     SFQU155 
  779 FORMAT('1  TIME',9X,'RUNOFF IN CFS AT SELECTED POINTS          BODSFQU156 
     * AT SELECTED POINTS                SUSPENDED SOLIDS AT SELECTED POSFQU157 
     *INTS')                                                            SFQU158 
      WRITE(06,780)((JN(IA),IA=1,4),KK=1,3)                             SFQU159 
  780 FORMAT(' ',6X,12I10)                                              SFQU160 
      NOLD=1                                                            SFQU161 
      NEW=2                                                             SFQU162 
      TIMES=TZERO                                                       SFQU163 
      MKOUNT=0                                                          SFQU164 
      DO 444 KTSTEP=1,NTSTEP                                            SFQU165 
      MKOUNT=MKOUNT+1                                                   SFQU166 
      IF(MKOUNT.GT.NPRINT) MKOUNT=1                                     SFQU167 
      TIMES=TIMES+TSEC                                                  SFQU168 
      J=1                                                               SFQU169 
C  READ RUNOFF VALUES AT INCREMENTS =DT                                 SFQU170 
      READ(INPT)(RUNTMP(N),N=1,NINLTS)                                  SFQU171 
      DO 203 N=1,NINLTS                                                 SFQU172 
      K=IPOINT(N)                                                       SFQU173 
  203 RUNCFS(NEW,K)=RUNTMP(N)                                           SFQU174 
      DO 222 I=1,NINLTS                                                 SFQU175 
C     CALCULATE AVERAGE RUNOFF IN TIME INTERVAL                         SFQU176 
      IF(KTSTEP.EQ.1) AVGFLO(I)=RUNCFS(NEW,I)/2.0                       SFQU177 
      IF(KTSTEP.GT.1)AVGFLO(I)=(RUNCFS(NOLD,I)+RUNCFS(NEW,I))/2.0       SFQU178 
      IF(KTSTEP.EQ.1) ATOT(I)=0.0                                       SFQU179 
      POPSS(I)=0.0                                                      SFQU180 
      CBASTM(I)=0.0                                                     SFQU181 
      RUNCFS(NOLD,I)=RUNCFS(NEW,I)                                      SFQU182 
  222 CONTINUE                                                          SFQU183 
      DO 333 JJ=1,KTNUM                                                 SFQU184 
      SFCOLI(JJ)=0.0                                                    SFQU185 
      IKOUNT(J)=IKOUNT(J)+1                                             SFQU186 
C     ...CONVERT RUNOFF FROM CFS TO INCHES/HOUR...                      SFQU187 
      IF(KTSTEP.GT.1) GO TO 224                                         SFQU188 
      JK=JJ+1                                                           SFQU189 
      DO 223 JKL=1,5                                                    SFQU190 
      IF(ATOT(J).EQ.0.0) ATOT(J)=ASUB(JJ)                               SFQU191 
      IF(JK.GT.KTNUM) GO TO 224                                         SFQU192X
      IF(INPUT(JK).NE.INPUT(JJ)) GO TO 224                              SFQU193 
      ATOT(J)=ATOT(J)+ASUB(JK)                                          SFQU194 
      JK=JK+1                                                           SFQU195 
  223 CONTINUE                                                          SFQU196 
  224 IF(ATOT(J).GT.0.0) GO TO 226                                      SFQU197 
      RUNOFF=0.0                                                        SFQU198 
      GO TO 225                                                         SFQU199 
  226 RUNOFF=AVGFLO(J)/ATOT(J)                                          SFQU200 
  225 IF(KTSTEP.EQ.1) C(JJ)=0.90                                        SFQU201 
      IF(KTSTEP.EQ.1) CBSUM(JJ)=0.0                                     SFQU202 
      IF(GUTTER(JJ).EQ.0.0) GO TO 22                                    SFQU203 
      ERT=EXP(-4.6*RUNOFF*T)                                            SFQU204 
      P=PO(JJ)*ERT                                                      SFQU205 
      IF(RUNOFF.LE.0.0) GO TO 22                                        SFQU206 
      C(JJ)=C(JJ)-0.0025*DT                                             SFQU207 
      IF(C(JJ).LT.0.25) C(JJ)=0.25                                      SFQU208 
      POP(JJ)=PO(JJ)-P                                                  SFQU209 
      D=2.60-1.25*RUNOFF**0.5                                           SFQU210 
      IF(RUNOFF.GE.1.0) D=1.0                                           SFQU211 
      E=100.0*RUNOFF                                                    SFQU212 
      IF(E.GT.300.0)E=300.0                                             SFQU212A
      AVAIL=0.057+1.4*RUNOFF**1.1                                       SFQU213 
      IF(AVAIL.GT.0.75) AVAIL=0.75                                      SFQU213A
C     POPSS(JJ)=AVAIL*REMDD(JJ)*(1.0-ERT)                               SFQU214 
      POPSS(JJ)=ASUB(JJ)*(A*E+B*E**D)*C(JJ)*REMDD(JJ)/TOTDD(JJ)         SFQU215 
C  POPSS(KTSTEP,JJ)=POUNDS OF SS REMOVED DURING TIME DT                 SFQU216 
C  SUBSCRIPT JJ IS SUBAREA (COMMON LAND USE) FROM WHICH SOLIDS ARE      SFQU217 
C  REMOVED.                                                             SFQU218 
      F=POPSS(JJ)                                                       SFQU219 
      IF(F.GE.C(JJ)*REMDD(JJ)) POPSS(JJ)=C(JJ)*REMDD(JJ)                SFQU220 
      IF(KLAND(J).EQ.1)SFCOLI(JJ)=590000000*POPSS(JJ)/DT                SFQU221 
      IF(KLAND(J).EQ.2)SFCOLI(JJ)=1220000000*POPSS(JJ)/DT               SFQU222 
      IF(KLAND(J).EQ.3)SFCOLI(JJ)=770000000*POPSS(JJ)/DT                SFQU223 
      IF(KLAND(J).GE.4)SFCOLI(JJ)=454000000*POPSS(JJ)/DT                SFQU224 
C  SFCOLI IS TOTAL COLIFORMS IN RUNOFF IN MPN/MIN                       SFQU225 
      CCOLI(JJ)=SFCOLI(JJ)/(AVGFLO(J)*CONV2)                            SFQU226 
      TCCOLI(JJ)=TCCOLI(JJ)+CCOLI(JJ)                                   SFQU227 
      BODNS=0.05*POPSS(JJ)                                              SFQU228 
      POP(JJ)=POP(JJ)+BODNS                                             SFQU229 
C  CATCHBASIN CONTRIBUTIONS                                             SFQU230 
      IF(CBDEN.EQ.0.0) GO TO 20                                         SFQU231 
      CBNUM=CBDEN*ASUB(JJ)                                              SFQU232 
      POCB=CBNUM*POOCB                                                  SFQU233 
      DRAIN=(RUNOFF*ASUB(JJ) *TSEC*7.48)/CBNUM                          SFQU234 
C  DRAIN = DRAINAGE IN GALLONS TO EACH CATCHBASIN                       SFQU235 
      CBSUM(JJ)=CBSUM(JJ)+DRAIN                                         SFQU236 
      CBCENT=(1.0-EXP(-CBSUM(JJ)/(1.5*CBVOL)))                          SFQU237 
C  CBCENT IS PERCENT OF POLLUTION REMOVED/100.                          SFQU238 
      CBLBS(NEW,JJ)=CBCENT*POCB                                         SFQU239 
      IF(KTSTEP.EQ.1) CBINC(JJ)=CBLBS(NEW,JJ)                           SFQU240 
      IF(KTSTEP.GT.1) CBINC(JJ)=CBLBS(NEW,JJ)-CBLBS(NOLD,JJ)            SFQU241 
      GO TO 21                                                          SFQU242 
   20 CBINC(JJ)=0.0                                                     SFQU243 
   21 CONTINUE                                                          SFQU244 
C  PRESENT COMPUTATIONS ASSUME CBS EFFECT ONLY BOD                      SFQU245 
C                                                                       SFQU246 
C                                                                       SFQU247 
      GO TO 23                                                          SFQU248 
   22 POP(JJ)=0.0                                                       SFQU249 
      IF(KTSTEP.GT.1) GO TO 98                                          SFQU250 
      CBLBS(NEW,JJ)=0.0                                                 SFQU251 
   98 POPSS(JJ)=0.0                                                     SFQU252 
      CBINC(JJ)=0.0                                                     SFQU253 
      IF(KTSTEP.EQ.1) GO TO 505                                         SFQU254 
      CBLBS(NEW,JJ)=CBLBS(NOLD,JJ)                                      SFQU255 
  505 CBSUM(JJ)=CBSUM(JJ)                                               SFQU256 
      GO TO 23                                                          SFQU257 
   29 POP(JJ)=0.0                                                       SFQU258 
      POPSS(JJ)=0.0                                                     SFQU259 
      CBINC(JJ)=0.0                                                     SFQU260 
   23 CONTINUE                                                          SFQU261 
      CBLBS(NOLD,JJ)=CBLBS(NEW,JJ)                                      SFQU262 
      PO(JJ)=P                                                          SFQU263 
      REMDD(JJ)=REMDD(JJ)-POPSS(JJ)                                     SFQU264 
      CBASTM(JJ)=CBINC(JJ)+POP(JJ)                                      SFQU265 
      IF(JJ.EQ.1) GO TO 330                                             SFQU266 
      IF(INPUT(JJ-1).EQ.INPUT(JJ)) GO TO 332                            SFQU267 
C  THIS IS A NEW INLET                                                  SFQU268 
      POPSS(J)=POPSS(JJ)                                                SFQU269 
      CBINC(J)=CBINC(JJ)                                                SFQU270 
      POP(J)=POP(JJ)                                                    SFQU271 
      CBASTM(J)=CBASTM(JJ)                                              SFQU272 
      SFCOLI(J)=SFCOLI(JJ)                                              SFQU273 
      TCCOLI(J)=TCCOLI(JJ)                                              SFQU274 
      CCOLI(J)=CCOLI(JJ)                                                SFQU275 
      GO TO 330                                                         SFQU276 
  332 CONTINUE                                                          SFQU277 
      POPSS(J)=POPSS(J)+POPSS(JJ)                                       SFQU278 
      CBINC(J)=CBINC(J)+CBINC(JJ)                                       SFQU279 
      POP(J)=POP(J)+POP(JJ)                                             SFQU280 
      CBASTM(J)=CBASTM(J)+CBASTM(JJ)                                    SFQU281 
      SFCOLI(J)=SFCOLI(J)+SFCOLI(JJ)                                    SFQU282 
      TCCOLI(J)=TCCOLI(J)+TCCOLI(JJ)                                    SFQU283 
      CCOLI(J)=CCOLI(J)+CCOLI(JJ)                                       SFQU284 
  330 CONTINUE                                                          SFQU285 
      IF(KTSTEP.EQ.NTSTEP)  KNUM(J)=INPUT(JJ)                           SFQU286 
      IF(JJ.EQ.KTNUM) GO TO 333                                         SFQU287 
      IF(INPUT(JJ+1).NE.INPUT(JJ)) J=J+1                                SFQU288 
  333 CONTINUE                                                          SFQU289 
      DO 440 J=1,NINLTS                                                 SFQU290 
      BOD(J)=CBASTM(J) /DT                                              SFQU291 
      IF(NPRINT.EQ.0) GO TO 440                                         SFQU292 
      IF(KTSTEP.EQ.1) GO TO 439                                         SFQU293 
      IF(MKOUNT.LT.NPRINT) GO TO 440                                    SFQU294 
  439 WRITE(IFPRNT)RUNCFS(NEW,J),AVGFLO(J),POPSS(J),CBINC(J),POP(J),CBASSFQU295 
     *TM(J),CCOLI(J)                                                    SFQU296 
  440 SS(J)=POPSS(J) /DT                                                SFQU297 
      WRITE(NOUT) TIMES,(RUNCFS(NEW,J),J=1,NINLTS),(BOD(J),SS(J),SFCOLI(SFQU298 
     *J),J=1,NINLTS)                                                    SFQU299 
      DO 442 J=1,NINLTS                                                 SFQU300 
      TPOP(J)=TPOP(J)+POP(J)                                            SFQU301 
      TPOPSS(J)=TPOPSS(J)+POPSS(J)                                      SFQU302 
      TCBAST(J)=TCBAST(J)+CBASTM(J)                                     SFQU303 
      TCBINC(J)=TCBINC(J)+CBINC(J)                                      SFQU304 
      BOD(J)=BOD(J)*DT                                                  SFQU305 
  442 SS(J)=SS(J)*DT                                                    SFQU306 
      WRITE(6,7093) TIMES,(RUNCFS(NEW,IA),IA=1,4),(BOD(IA),IA=1,4),     SFQU307 
     1(SS(IA),IA=1,4)                                                   SFQU308 
 7093 FORMAT(' ',F8.0,12F10.2)                                          SFQU309 
  444 CONTINUE                                                          SFQU310 
      KSKIP=0                                                           SFQU311 
      LL=1                                                              SFQU312 
      KOUNT=0                                                           SFQU313 
      TTPPSS=0.0                                                        SFQU314 
      TTCBNC=0.0                                                        SFQU315 
      TTPOP=0.0                                                         SFQU316 
      TTCBST=0.0                                                        SFQU317 
      TSUMDD=0.0                                                        SFQU318 
      TSMBD=0.0                                                         SFQU319 
      TSUMCB=0.0                                                        SFQU320 
      TBOD=0.0                                                          SFQU321 
      WRITE(6,614)NTSTEP                                                SFQU322 
  614 FORMAT('1',10X,'TOTAL QUANTITIES TRANSFERRED TO THE SEWER FROM THESFQU323 
     * INDICATED AREAS DURING',I4,' TIME STEPS',//)                     SFQU324 
      WRITE(6,630)                                                      SFQU325 
  630 FORMAT('0',T20,' KLAND',T38,'TYPE OF LAND USE'/' ',T20,'--------',SFQU326 
     *T32,'---------------------------'/'0',T23,'1',T33,'SINGLE FAMILY RSFQU327 
     *ESIDENTIAL'/'0',T23,'2',T33,'MULTI-FAMILY RESIDENTIAL'/'0',T23,'3'SFQU328 
     *,T33,'COMMERCIAL'/'0',T23,'4',T33,'INDUSTRIAL'/'0',T23,'5',T33,'UNSFQU329 
     *DEVELOPED OR PARKLAND',////)                                      SFQU330 
      WRITE(6,605)                                                      SFQU331 
  605 FORMAT(' ',T89,'A M O U N T    T R A N S F E R R E D'/' ',T82,'---SFQU332 
     *-----------------------------------------------'/' ',T124,'AVERAGESFQU333 
     *'/' ',T54,'BOD PRIOR TO STORM, LBS.',T83,'SUSPENDED',T123,'COLIFORSFQU334 
     *M'/' ',T9,'LAND',T40,'DUST & DIRT',T52,'--------------------------SFQU335 
     *-----',T84,'SOLIDS',T95,'F I V E D A Y  B O D',T125,'CONC.'/' ',T9SFQU336 
     *,'USE',T19,'AREA',T26,'GUTTER LENGTH  PRIOR TO',T65,'NON-',T76,'INSFQU337 
     *',T84,'(POPSS)   (CBINC) + (POP)  = (CBASTM)   (CCOLI)'/' ',T2,'INSFQU338 
     *PUT (KLAND)  ACRES   HUNDRED FEET   STORM, LBS.   SOLUBLE   SOLUBLSFQU339 
     *E CATCHBASIN  POUNDS   POUNDS    POUNDS    POUNDS    MPN/100ML'/' SFQU340 
     *','---------------------------------------------------------------SFQU341 
     *------------------------------------------------------------------SFQU342 
     *--'/)                                                             SFQU343 
      DO 666 J=1,NINLTS                                                 SFQU344 
      SUMDD = 0.0                                                       SFQU345 
      SUMBOD = 0.0                                                      SFQU346 
      SUMCB = 0.0                                                       SFQU347 
      IF(NPRINT.NE.0) GO TO 613                                         SFQU348 
      GO TO 615                                                         SFQU349 
  613 WRITE(06,209)  KNUM(J),NTSTEP                                     SFQU350 
  209 FORMAT('1'/10X,'TOTAL QUANTITIES REMOVED FROM THE AREA SERVING INPSFQU351 
     *UT NO. ',I3,','/32X,'DURING ',I3,' TIME STEPS'//)                 SFQU352 
  615 CONTINUE                                                          SFQU353 
      DO 334 KL=LL,KTNUM                                                SFQU354 
      KK=KL                                                             SFQU355 
  335 IF(KLAND(KK).EQ.1) SFBOD=5.0*TOTDD(KK)/1000.                      SFQU356 
      IF(KLAND(KK).EQ.2) SFBOD=3.6*TOTDD(KK)/1000.                      SFQU357 
      IF(KLAND(KK).EQ.3) SFBOD=7.7*TOTDD(KK)/1000.                      SFQU358 
      IF(KLAND(KK).EQ.4) SFBOD=3.0*TOTDD(KK)/1000.                      SFQU359 
      IF(KLAND(KK).EQ.5) SFBOD=5.0*TOTDD(KK)/1000.                      SFQU360 
      BODNS=TOTDD(KK)*0.05                                              SFQU361 
      POCB=POOCB*CBDEN*ASUB(KK)                                         SFQU362 
      SUMDD=SUMDD+TOTDD(KK)                                             SFQU363 
      SUMBOD=SUMBOD+BODNS+SFBOD                                         SFQU364 
      SUMCB=SUMCB+POCB                                                  SFQU365 
  341 CONTINUE                                                          SFQU366 
      IF(KOUNT.NE.KTNUM) KOUNT=KK+1                                     SFQU367 
      IF(KK.EQ.KTNUM) GO TO 334                                         SFQU368 
      IF(INPUT(KK+1).EQ.INPUT(KK)) WRITE(6,631)INPUT(KK),KLAND(KK),ASUB(SFQU369 
     *KK),GUTTER(KK),TOTDD(KK),SFBOD,BODNS,POCB                         SFQU370 
  631 FORMAT(' ',I5,I7,T17,F8.2,T25,F11.2,T39,F11.2,T52,F8.2,T62,F8.2,T7SFQU371 
     *2,F8.2)                                                           SFQU372 
      IF(INPUT(KK+1).NE.KNUM(J)) GO TO 340                              SFQU373 
  334 CONTINUE                                                          SFQU374 
  340 CONTINUE                                                          SFQU375 
      LL=KOUNT                                                          SFQU376 
      IF(NPRINT.EQ.0) GO TO 660                                         SFQU377 
      WRITE(06,610)                                                     SFQU378 
  610 FORMAT('0',19X,'SUSPENDED SOLIDS',6X,'FIVE-DAY BIOCHEMICAL OXYGEN SFQU379 
     *DEMAND',5X,'COLIFORM CONC.'/' ',1X,'TIME',4X,'RUNCFS',3X,'(POPSS)'SFQU380 
     *,2X,'(CONCSS)',3X,'(CBINC)',1X,'+',3X,'(POP)',1X,'=  (CBASTM)   (CSFQU381 
     *ONBOD)',8X,'(CCOLI)'/' ',12X,'CFS',4X,'LBS/DT',6X,'MG/L',4X,'LBS/DSFQU382 
     *T',4X,'LBS/DT',4X,'LBS/DT',6X,'MG/L',7X,'MPN/100ML')              SFQU383 
      IHOUR=KHOUR                                                       SFQU384 
      IMIN=KMIN                                                         SFQU385 
      REWIND IFPRNT                                                     SFQU386 
      IF(KSKIP.EQ.0) GO TO 557                                          SFQU387 
      DO 556 MM=1,KSKIP                                                 SFQU388 
      READ(IFPRNT) SKIP1,SKIP2,SKIP3,SKIP4,SKIP5,SKIP6,SKIP7            SFQU389 
  556 CONTINUE                                                          SFQU390 
  557 CONTINUE                                                          SFQU391 
      ISKIP=NINLTS-1                                                    SFQU392 
      NUSTEP=NTSTEP/NPRINT                                              SFQU393 
      DO 555 KTSTEP=1,NUSTEP                                            SFQU394 
      READ(IFPRNT)RUNCFS(NEW,J),AVGFLO(J),POPSS(J),CBINC(J),POP(J),CBASTSFQU395 
     *M(J),CCOLI(J)                                                     SFQU396 
      IF(KTSTEP.EQ.NUSTEP) GO TO 554                                    SFQU397 
      DO 553 N=1,ISKIP                                                  SFQU398 
      READ(IFPRNT) SKIP1,SKIP2,SKIP3,SKIP4,SKIP5,SKIP6,SKIP7            SFQU399 
  553 CONTINUE                                                          SFQU400 
  554 CONTINUE                                                          SFQU401 
      IF(KTSTEP.EQ.1) GO TO 303                                         SFQU402 
      IMIN=IMIN+(TMINS*NPRINT)                                          SFQU403 
      IF(IMIN.GE.60) IHOUR=IHOUR+1                                      SFQU404 
      IF(IMIN.GE.60) IMIN=IMIN-60                                       SFQU405 
      IF(IHOUR.GE.25) IHOUR=1                                           SFQU406 
  303 IF(AVGFLO(J).GT.0.0) GO TO 301                                    SFQU407 
      CONBOD=0.0                                                        SFQU408 
      CONCSS=0.0                                                        SFQU409 
      GO TO 302                                                         SFQU410 
  301 CONTINUE                                                          SFQU411 
      CONBOD=CONVER*CBASTM(J)/AVGFLO(J)                                 SFQU412 
      CONCSS=CONVER*POPSS(J)/AVGFLO(J)                                  SFQU413 
  302 CONTINUE                                                          SFQU414 
      WRITE(06,208) IHOUR,IMIN,RUNCFS(NEW,J),POPSS(J),CONCSS,CBINC(J),POSFQU415 
     *P(J),CBASTM(J),CONBOD,CCOLI(J)                                    SFQU416 
  208 FORMAT(' ',I2,1H:,I2,7F10.2,1PE10.2)                              SFQU417 
      IF(KTSTEP.NE.NUSTEP) GO TO 555                                    SFQU418 
      WRITE(06,611) TPOPSS(J),TCBINC(J),TPOP(J),TCBAST(J)               SFQU419 
  611 FORMAT('0',' POUNDS REMOVED',F10.2,10X,3F10.2)                    SFQU420 
  555 CONTINUE                                                          SFQU421 
      KSKIP=KSKIP+1                                                     SFQU422 
      GO TO 665                                                         SFQU423 
  660 PCNTSS=TPOPSS(J)/SUMDD*100.0                                      SFQU424 
      PCTBOD=TPOP(J)/SUMBOD*100.0                                       SFQU425 
      PCNTCB=TCBINC(J)/SUMCB*100.0                                      SFQU426 
      TPCBOD=TCBAST(J)/(SUMCB+SUMBOD)*100.0                             SFQU427 
      CCOLI(J)=TCCOLI(J)/IKOUNT(J)                                      SFQU428 
C     SUM THE REMOVALS FOR ALL AREAS                                    SFQU429 
      TTPPSS=TTPPSS+TPOPSS(J)                                           SFQU430 
      TTCBNC=TTCBNC+TCBINC(J)                                           SFQU431 
      TTPOP=TTPOP+TPOP(J)                                               SFQU432 
      TTCBST=TCBAST(J)+TTCBST                                           SFQU433 
C     SUM THE ORIGINAL LOAD FOR ALL AREAS                               SFQU434 
      TSUMDD=TSUMDD+SUMDD                                               SFQU435 
      TSMBD=TSMBD+SUMBOD                                                SFQU436 
      TSUMCB=TSUMCB+SUMCB                                               SFQU437 
      TBOD=TBOD+SUMCB+SUMBOD                                            SFQU438 
      WRITE(6,612)INPUT(KK),KLAND(KK),ASUB(KK),GUTTER(KK),TOTDD(KK),SFBOSFQU439 
     *D,BODNS,POCB,TPOPSS(J),TCBINC(J),TPOP(J),TCBAST(J),CCOLI(J),PCNTSSSFQU440 
     *,PCNTCB,PCTBOD,TPCBOD                                             SFQU441 
  612 FORMAT(' ',I5,I7,T17,F8.2,T25,F11.2,T39,F11.2,T52,F8.2,T62,F8.2,T7SFQU442 
     *2,F8.2,T82,F9.2,T92,F8.2,T102,F8.2,T112,F8.2,T122,1PE9.2/' ',T82, SFQU443 
     *0PF8.1,' %',F7.1,' % ',F7.1,' % ',F7.1,' % '/)                    SFQU444 
  665 CONTINUE                                                          SFQU445 
  666 CONTINUE                                                          SFQU446 
  777 CONTINUE                                                          SFQU447 
      IF(NPRINT.GT.0) GO TO 888                                         SFQU448 
C     FIND THE TOTAL REMOVALS FOR ALL AREAS, IN PERCENT                 SFQU449 
      TPCTSS=TTPPSS/TSUMDD*100.0                                        SFQU450 
      TPCTBD=TTPOP/TSMBD*100.0                                          SFQU451 
      TPCTCB=TTCBNC/TSUMCB*100.0                                        SFQU452 
      TPTBOD=TTCBST/TBOD*100.0                                          SFQU453 
      NEXDAY = 0                                                        SFQU454 
      ENDTIM=(FLOAT(KHOUR)+(FLOAT(KMIN))/60.)+(DT*FLOAT(NTSTEP))/60.    SFQU455 
      IF(ENDTIM.GE.25) NEXDAY=NEXDAY+1                                  SFQU456 
      IF(ENDTIM.GE.25) ENDTIM=ENDTIM-24                                 SFQU457 
      IF(ENDTIM.GE.25) NEXDAY=NEXDAY+1                                  SFQU458 
      IF(ENDTIM.GE.25) ENDTIM=ENDTIM-24                                 SFQU459 
      WRITE(6,616)NTSTEP,TTPPSS,TTCBNC,TTPOP,TTCBST,ENDTIM,NEXDAY,TPCTSSSFQU460 
     *,TPCTCB,TPCTBD,TPTBOD                                             SFQU461 
  616 FORMAT(' ','------------------------------------------------------SFQU462 
     *------------------------------------------------------------------SFQU463 
     *-----------'/'0',5X,'TOTAL TRANSFERRED FROM ALL INLET AREAS DURIN SFQU464 
     *G ',I3,' TIMESTEPS',T82,F9.2,T92,F8.2,T102,F8.2,T112,F8.2,/' ',5X,SFQU465 
     *'ENDING AT ',F4.1,' HRS., ',I1,' DAY(S) LATER',T82,F8.1,' %',F7.1,SFQU466 
     *' % ',F7.1,' % ',F7.1,' % ',///)                                  SFQU467 
  888 CONTINUE                                                          SFQU468 
      WRITE(06,211)                                                     SFQU469 
  211 FORMAT(1H1)                                                       SFQU470 
      RETURN                                                            SFQU471 
      END                                                               SFQU472 
