/* INTERP.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int interp_(real *x, real *y, integer *l, real *xe, real *ye,
	 integer *k)
{
    /* System generated locals */
    integer i__1;
    real r__1;

    /* Local variables */
    static integer j;

/*                                                                       INTE  3 */
/*                   GIVEN XE, INTERPOLATES LINEARLY FOR YE              INTE  4 */
/*                   FLAGS M/PROG WITH K-VALUE, IF XE OUTSIDE RANGE      INTE  5 */
/*                   ( FROM MCCRACKEN, PP. 61-64 )                       INTE  6 */
/*                                                                       INTE  7 */
    /* Parameter adjustments */
    --y;
    --x;

    /* Function Body */
    if (*xe >= x[1]) {
	goto L2000;
    }
/*                                                                       INTE  9 */
/*                   XE IS .LT. LOWEST VALUE ON CURVE                    INTE 10 */
/* L1000: */
    *k = -10;
    goto L9999;
/*                                                                       INTE 13 */
/*                   SEARCH FOR SMALLEST X(J) .GT. XE                    INTE 14 */
L2000:
    i__1 = *l;
    for (j = 2; j <= i__1; ++j) {
	if ((r__1 = *xe - x[j]) < 0.f) {
	    goto L4000;
	} else if (r__1 == 0) {
	    goto L3000;
	} else {
	    goto L2050;
	}
L2050:
	;
    }
/*                   XE IS .GT. LARGEST VALUE ON CURVE                   INTE 18 */
/*                                                                       INTE 19 */
    *k = 10;
    goto L9999;
/*                                                                       INTE 22 */
/*                   XE COINCIDES WITH AN X(J), SO INTERPOLATION UNNECESSINTE 23 */
L3000:
    *ye = y[j];
    goto L5000;
/*                                                                       INTE 26 */
/*                   NOW X(J) IS THE SMALLEST VALUE .GT. XE.             INTE 27 */
/*                   COMPUTE YE BY LINEAR INTERPOLATION.                 INTE 28 */
/*                                                                       INTE 29 */
L4000:
    *ye = y[j - 1] + (y[j] - y[j - 1]) * (*xe - x[j - 1]) / (x[j] - x[j - 1]);
L5000:
    *k = 0;
/*                                                                       INTE 32 */
L9999:
    return 0;
} /* interp_ */

