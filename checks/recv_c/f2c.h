/* A minimal stand-in for f2c.h, written for checks/recv_check.py only (not AT&T's header).
   It gives SWFLOW.c and LOOPQL.c the type names and macros they use, so the two files compile
   unchanged. integer and real are four bytes each, as INTEGER*4 and REAL*4 were, so the COMMON
   blocks keep the layout of the cards. */
#ifndef F2C_SHIM_H
#define F2C_SHIM_H
typedef int integer;
typedef float real;
typedef double doublereal;
typedef int ftnlen;
typedef int ftnint;
typedef int flag;
typedef struct { flag cierr; ftnint ciunit; flag ciend; char *cifmt; ftnint cirec; } cilist;
typedef struct { flag aerr; ftnint aunit; } alist;
#define Extern extern
#define abs(x) ((x) >= 0 ? (x) : -(x))
#define dabs(x) (doublereal)abs(x)
#define min(a,b) ((a) <= (b) ? (a) : (b))
#define max(a,b) ((a) >= (b) ? (a) : (b))
#endif
