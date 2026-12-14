/* PINE.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int pine_(real *x1, real *y1, real *x2, real *y2, integer *
	nsym, integer *nct)
{
    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Local variables */
    static integer n;
    static real xa, ya, axa, axb, aya, ayb;
    static integer ixa, ixb, iya, iyb;
    extern /* Subroutine */ int pplot_(integer *, integer *, integer *, 
	    integer *);

    axa = *x1;
    axb = *x2;
    aya = *y1;
    ayb = *y2;
    n = 1;
    if ((r__1 = axb - axa, dabs(r__1)) < (r__2 = ayb - aya, dabs(r__2))) {
	goto L290;
    }
/*                                                                       PINE  8 */
/*     SET PARAMETERS FOR X DIRECTION                                    PINE  9 */
/*                                                                       PINE 10 */
    if ((r__1 = axb - axa) < 0.f) {
	goto L241;
    } else if (r__1 == 0) {
	goto L400;
    } else {
	goto L245;
    }
L241:
    axa = *x2;
    axb = *x1;
    aya = *y2;
    ayb = *y1;
L245:
    ixa = axa + .5f;
    ixb = axb + .5f;
    iya = aya + .5f;
    iyb = ayb + .5f;
L250:
    if (ixa < 0 || ixa > 100) {
	goto L260;
    }
    if (iya < 0 || iya > 50) {
	goto L260;
    }
    pplot_(&ixa, &iya, nsym, nct);
L260:
    ++ixa;
    ya = n * (ayb - aya) / (axb - axa);
    iya = aya + ya + .5f;
    ++n;
    if (ixa <= ixb) {
	goto L250;
    }
    goto L400;
/*                                                                       PINE 33 */
/*     SET PARAMETERS FOR Y DIRECTION                                    PINE 34 */
/*                                                                       PINE 35 */
L290:
    if (ayb > aya) {
	goto L295;
    }
    ayb = *y1;
    aya = *y2;
    axb = *x1;
    axa = *x2;
L295:
    ixa = axa + .5f;
    ixb = axb + .5f;
    iya = aya + .5f;
    iyb = ayb + .5f;
L300:
    if (ixa < 0 || ixa > 100) {
	goto L310;
    }
    if (iya < 0 || iya > 50) {
	goto L310;
    }
    pplot_(&ixa, &iya, nsym, nct);
L310:
    ++iya;
    xa = n * (axb - axa) / (ayb - aya);
    ixa = xa + axa + .5f;
    ++n;
    if ((i__1 = iya - iyb) < 0) {
	goto L300;
    } else if (i__1 == 0) {
	goto L320;
    } else {
	goto L400;
    }
L320:
    ixa = ixb;
    goto L300;
L400:
    return 0;
} /* pine_ */

