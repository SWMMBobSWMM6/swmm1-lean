/* CURVE.f -- translated by f2c (version 20200916).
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

/* Common Block Declarations */

Extern struct {
    real title[18], xlab[11], ylab[6], horiz[20], vert[42]	/* was [7][6] 
	    */;
    integer it;
} lab_;

#define lab_1 lab_

/* Table of constant values */

static real c_b6 = 10.f;
static integer c__0 = 0;
static integer c__100 = 100;
static integer c__99 = 99;

/* Subroutine */ int curve_(real *x, real *y, integer *npt, integer *ncv, 
	integer *nplot)
{
    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    double r_lg10(real *), pow_ri(real *, integer *);

    /* Local variables */
    static real a;
    static integer k, l, m, n;
    static real xo, yo, xt, yt;
    extern /* Subroutine */ int pine_(real *, real *, real *, real *, integer 
	    *, integer *);
    static real xmin, ymin, xmax, ymax;
    static integer nptm;
    static real xint, yint, range, frang, xscal, yscal;
    extern /* Subroutine */ int pplot_(integer *, integer *, integer *, 
	    integer *);
    static integer npoint;

    /* Parameter adjustments */
    --npt;
    y -= 202;
    x -= 202;

    /* Function Body */
    xmax = x[202];
    xmin = xmax;
    ymin = y[202];
    ymax = ymin;
    i__1 = *ncv;
    for (l = 1; l <= i__1; ++l) {
	nptm = npt[l];
	if (nptm == 0) {
	    goto L205;
	}
	i__2 = nptm;
	for (n = 1; n <= i__2; ++n) {
	    if (x[n + l * 201] < xmin) {
		xmin = x[n + l * 201];
	    }
	    if (x[n + l * 201] > xmax) {
		xmax = x[n + l * 201];
	    }
	    if (y[n + l * 201] < ymin) {
		ymin = y[n + l * 201];
	    }
	    if (y[n + l * 201] > ymax) {
		ymax = y[n + l * 201];
	    }
/* L204: */
	}
L205:
	;
    }
    range = (ymax - ymin) / 5.f;
    if (range > 0.f) {
	goto L2059;
    }
    if (ymax > 0.f) {
	ymin = 0.f;
    }
    if (ymax < 0.f) {
	ymax = 0.f;
    }
    range = (ymax - ymin) / 5.f;
L2059:
    a = r_lg10(&range);
    if (a < 0.f) {
	goto L220;
    }
    n = a;
    range /= pow_ri(&c_b6, &n);
    l = range + 1.001f;
L206:
    if (l == 2) {
	goto L209;
    }
    if (l > 4) {
	goto L207;
    }
    l = 4;
L207:
    if (l > 5) {
	l = 10;
    }
L209:
    frang = l * pow_ri(&c_b6, &n);
    goto L240;
L220:
    m = a - .9999f;
    n = -m;
    range *= pow_ri(&c_b6, &n);
    l = range + 1.001f;
L226:
    if (l == 2) {
	goto L229;
    }
    if (l > 4) {
	goto L227;
    }
    l = 4;
L227:
    if (l > 5) {
	l = 10;
    }
L229:
    frang = l / pow_ri(&c_b6, &n);
L240:
    k = ymin / frang;
    if (ymin < 0.f) {
	--k;
    }
    if (ymax <= (k + 5) * frang) {
	goto L250;
    }
    ++l;
    if (l < 11) {
	goto L245;
    }
    l = 2;
    ++n;
    if (a <= 0.f) {
	n += -2;
    }
L245:
    if (a >= 0.f) {
	goto L206;
    } else {
	goto L226;
    }
L250:
    ymin = k * frang;
    ymax = (k + 5) * frang;
    xscal = 100.f / (xmax - xmin);
    yscal = 50.f / (ymax - ymin);
    xint = (xmax - xmin) / 10.f;
    yint = (ymax - ymin) / 5.f;
    lab_1.xlab[0] = xmin;
    for (n = 1; n <= 10; ++n) {
	lab_1.xlab[n] = lab_1.xlab[n - 1] + xint;
/* L260: */
    }
    lab_1.ylab[5] = ymin;
    for (n = 1; n <= 5; ++n) {
/* L270: */
	lab_1.ylab[6 - n - 1] = lab_1.ylab[7 - n - 1] + yint;
    }
    pplot_(&c__0, &c__0, &c__100, nplot);
    k = 1;
    i__1 = *ncv;
    for (l = 1; l <= i__1; ++l) {
	if (npt[l] == 0) {
	    goto L440;
	}
	xo = xscal * (x[l * 201 + 1] - xmin);
	yo = yscal * (y[l * 201 + 1] - ymin);
	npoint = npt[l];
	i__2 = npoint;
	for (n = 2; n <= i__2; ++n) {
	    xt = xscal * (x[n + l * 201] - xmin);
	    yt = yscal * (y[n + l * 201] - ymin);
	    pine_(&xo, &yo, &xt, &yt, &k, nplot);
	    xo = xt;
	    yo = yt;
/* L400: */
	}
/* L420: */
L440:
	++k;
/* L450: */
    }
    pplot_(&c__0, &c__0, &c__99, nplot);
    return 0;
} /* curve_ */

