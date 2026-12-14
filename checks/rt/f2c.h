/* A stand-in for f2c.h, written for this repository (not AT&T's header).
   It gives the 67 C files of SWMM 1 the type names and macros they use, so they compile unchanged.
   INTEGER and REAL are four bytes each, as INTEGER*4 and REAL*4 were, so the COMMON blocks keep
   the layout of the cards. The functions are in rt.c. */
#ifndef F2C_SHIM_H
#define F2C_SHIM_H
typedef int integer;
typedef float real;
typedef double doublereal;
typedef int ftnlen;
typedef int ftnint;
typedef int flag;
typedef int logical;
typedef short shortint;
typedef struct { flag cierr; ftnint ciunit; flag ciend; char *cifmt; ftnint cirec; } cilist;
typedef struct { flag aerr; ftnint aunit; } alist;
#define TRUE_ (1)
#define FALSE_ (0)
#define Extern extern
#define VOID void
#define abs(x) ((x) >= 0 ? (x) : -(x))
#define dabs(x) (doublereal)abs(x)
#define min(a,b) ((a) <= (b) ? (a) : (b))
#define max(a,b) ((a) >= (b) ? (a) : (b))
#define dmin(a,b) (doublereal)min(a,b)
#define dmax(a,b) (doublereal)max(a,b)
#endif
