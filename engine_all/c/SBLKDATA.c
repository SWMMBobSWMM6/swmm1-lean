/* SBLKDATA.f -- translated by f2c (version 20200916).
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

struct blk1_1_ {
    integer name__[84]	/* was [4][21] */;
};

#define blk1_1 (*(struct blk1_1_ *) &blk1_)

/* Initialized data */

struct {
    char e_1[336];
    integer e_2;
    } blk1_ = { "NO SEP. STORAGE  STORAGE ROUTED   NO BAR RACKS     BAR RACK"
	    "S    NO INLET PUMPING INLET PUMPING   BYPASS LEVEL 3 DISS AIR FL"
	    "OAT'NFINE SCR + D.A.F  FINE SCREENS   SEDIMENTATION   BYPASS LEV"
	    "EL 4  MICROSTRAINERS HIGHRATE FILTERSNO EFFL. SCREENSEFFLUENT SC"
	    "REENSNO OUTLET PUMPS  OUTLET PUMPING NO CONTACT TANK   CONTACT T"
	    "ANK      STORAGE     ", 0 };


/* =======================================================================BLOC  1 */
/* Subroutine */ int stblk_(void)
{
    return 0;
} /* stblk_ */


