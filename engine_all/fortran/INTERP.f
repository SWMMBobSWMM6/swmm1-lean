      SUBROUTINE INTERP(X, Y, L, XE, YE, K)                             INTE  1
      DIMENSION X(L),Y(L)                                               INTE  2
C                                                                       INTE  3
C                   GIVEN XE, INTERPOLATES LINEARLY FOR YE              INTE  4
C                   FLAGS M/PROG WITH K-VALUE, IF XE OUTSIDE RANGE      INTE  5
C                   ( FROM MCCRACKEN, PP. 61-64 )                       INTE  6
C                                                                       INTE  7
      IF (XE .GE. X(1) )  GO TO 2000                                    INTE  8
C                                                                       INTE  9
C                   XE IS .LT. LOWEST VALUE ON CURVE                    INTE 10
 1000   K  = -10                                                        INTE 11
      GO TO 9999                                                        INTE 12
C                                                                       INTE 13
C                   SEARCH FOR SMALLEST X(J) .GT. XE                    INTE 14
 2000 DO 2050  J=2,L                                                    INTE 15
      IF (XE-X(J) )  4000,3000,2050                                     INTE 16
 2050 CONTINUE                                                          INTE 17
C                   XE IS .GT. LARGEST VALUE ON CURVE                   INTE 18
C                                                                       INTE 19
        K  = 10                                                         INTE 20
      GO TO 9999                                                        INTE 21
C                                                                       INTE 22
C                   XE COINCIDES WITH AN X(J), SO INTERPOLATION UNNECESSINTE 23
 3000   YE = Y(J)                                                       INTE 24
      GO TO 5000                                                        INTE 25
C                                                                       INTE 26
C                   NOW X(J) IS THE SMALLEST VALUE .GT. XE.             INTE 27
C                   COMPUTE YE BY LINEAR INTERPOLATION.                 INTE 28
C                                                                       INTE 29
 4000   YE = Y(J-1) + (Y(J)-Y(J-1))*(XE-X(J-1))/(X(J)-X(J-1))           INTE 30
 5000   K  = 0                                                          INTE 31
C                                                                       INTE 32
 9999 RETURN                                                            INTE 33
      END                                                               INTE 34
