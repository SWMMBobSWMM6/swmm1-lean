/* KILL.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int skill_(real *convol, real *scif, real *scin, real *qqin, 
	real *ccin, real *ccou)
{
    static real f, cctr, qkill;

/*                                                                       KILL  2 */
/*                   GIVEN THE FIRST 5 ARGUMENTS,                        KILL  3 */
/*                   COMPUTES COLIFORM MPN IN OUTFLOW = CCOU             KILL  4 */
/*                                                                       KILL  5 */
/*                   COMPUTE FRACTION F DOSED (ASSUMING 15 MIN DETENT. TIKILL  6 */
/*                                                                       KILL  7 */
    qkill = *convol / 900.f;
    if (qkill > *qqin) {
	qkill = *qqin;
    }
    f = qkill / *qqin;
/*                   COMPUTE MPN COLIFORMS AFTER REMIXING OF DOSED FRACTIKILL 11 */
    *ccin = *ccin * *scin / *scif;
    cctr = *ccin * .001f;
    *ccou = f * cctr + (1.f - f) * *ccin;
/*                                                                       KILL 15 */
    return 0;
} /* skill_ */

