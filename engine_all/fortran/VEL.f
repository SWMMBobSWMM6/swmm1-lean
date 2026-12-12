      FUNCTION VEL(QQ,AA)                                               VEL   1
C     ROUTINE TO COMPUTE VELOCITY GIVEN FLOW AND AREA.                  VEL   2
      IF (AA.LE.0.0001) GO TO 10                                        VEL   3
      VEL = QQ/AA                                                       VEL   4
      RETURN                                                            VEL   5
   10 VEL = 0.0                                                         VEL   6
      RETURN                                                            VEL   7
      END                                                               VEL   8
