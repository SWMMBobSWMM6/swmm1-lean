/* VEL.f -- translated by f2c (version 20200916).
   You must link the resulting object file with libf2c:
	on Microsoft Windows system, link with libf2c.lib;
	on Linux or Unix systems, link with .../path/to/libf2c.a -lm
	or, if you install libf2c.a in a standard place, with -lf2c -lm
	-- in that order, at the end of the command line, as in
		cc *.o -lf2c -lm
	Source for libf2c is in /netlib/f2c/libf2c.zip, e.g.,

		http://www.netlib.org/f2c/libf2c.zip
*/

#include "f2c.h"

doublereal vel_(real *qq, real *aa)
{
    /* System generated locals */
    real ret_val;

/*     ROUTINE TO COMPUTE VELOCITY GIVEN FLOW AND AREA.                  VEL   2 */
    if (*aa <= 1e-4f) {
	goto L10;
    }
    ret_val = *qq / *aa;
    return ret_val;
L10:
    ret_val = 0.f;
    return ret_val;
} /* vel_ */

