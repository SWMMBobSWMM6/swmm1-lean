      SUBROUTINE TINTRP(X, Y, L, XE, YE, K)                             TINT  1
      DIMENSION X(L),Y(L)                                               TINT  2
C                                                                       TINT  3
C                   GIVEN XE,  INTRPOLATES LINEARLY FOR YE              TINT  4
C                   FLAGS M/PROG WITH K-VALUE, IF XE OUTSIDE RANGE      TINT  5
C                   ( FROM MCCRACKEN, PP. 61-64 )                       TINT  6
C                                                                       TINT  7
      IF (XE .GE. X(1) )  GO TO 2000                                    TINT  8
C                                                                       TINT  9
C                   XE IS .LT. LOWEST VALUE ON CURVE                    TINT 10
 1000   K  = -10                                                        TINT 11
      GO TO 9999                                                        TINT 12
C                                                                       TINT 13
C                   SEARCH FOR SMALLEST X(J) .GT. XE                    TINT 14
 2000 DO 2050  J=2,L                                                    TINT 15
      IF (XE-X(J) )  4000,3000,2050                                     TINT 16
 2050 CONTINUE                                                          TINT 17
C                   XE IS .GT. LARGEST VALUE ON CURVE                   TINT 18
C                                                                       TINT 19
        K  = 10                                                         TINT 20
      GO TO 9999                                                        TINT 21
C                                                                       TINT 22
C                   XE COINCIDES WITH AN X(J), SO  INTRPOLATION UNNECESSTINT 23
 3000   YE = Y(J)                                                       TINT 24
      GO TO 5000                                                        TINT 25
C                                                                       TINT 26
C                   NOW X(J) IS THE SMALLEST VALUE .GT. XE.             TINT 27
C                   COMPUTE YE BY LINEAR INTERPOLATION.                 TINT 28
C                                                                       TINT 29
 4000   YE = Y(J-1) + (Y(J)-Y(J-1))*(XE-X(J-1))/(X(J)-X(J-1))           TINT 30
 5000   K  = 0                                                          TINT 31
C                                                                       TINT 32
 9999 RETURN                                                            TINT 33
      END                                                               TINT 34
