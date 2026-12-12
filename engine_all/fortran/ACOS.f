      FUNCTION ACOS(X)                                                  ACOS  1
      ARG = (1.0 - X) / (1.0 + X)                                       ACOS  2
      TARG = SQRT(ARG)                                                  ACOS  3
      ACOS = 2.0 * ATAN(TARG)                                           ACOS  4
      RETURN                                                            ACOS  5
      END                                                               ACOS  6
