/* A minimal stand-in for f2c.h, written for checks/slop_check.py only (not AT&T's header).
   It gives SLOP.c the type names it uses, so that file compiles unchanged. integer and real are four
   bytes each, as INTEGER*4 and REAL*4 were, so the COMMON block keeps the layout of the cards. */
#ifndef F2C_SHIM_H
#define F2C_SHIM_H
typedef int integer;
typedef float real;
typedef double doublereal;
typedef int ftnlen;
typedef int ftnint;
typedef int flag;
typedef struct { flag cierr; ftnint ciunit; flag ciend; char *cifmt; ftnint cirec; } cilist;
#define Extern extern
#endif
