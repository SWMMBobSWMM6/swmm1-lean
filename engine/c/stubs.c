/* stubs.c -- Executive-block printer-plot routines and the quality block are
 * linked from their own files when present; these stubs keep the quantity
 * engine self-contained until then. */
#include "fio.h"
#ifndef HAVE_CURVE
void CURVE(float *X, float *Y, int *NPT, int NCV, int NPLOT){ (void)X;(void)Y;(void)NPT;(void)NCV;(void)NPLOT; }
void GRAPH(int IC){ (void)IC; }
#endif
#ifndef HAVE_SFQUAL
void SFQUAL(void){ }
#endif
