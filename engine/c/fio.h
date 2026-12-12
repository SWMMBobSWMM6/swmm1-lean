/* fio.h -- a small Fortran-IV (IBM 360 style) I/O runtime for the SWMM1 port.
 * Units: 5 = card reader (input text), 6 = line printer (output text with
 * carriage-control in column 1), 1..20 = tapes (unformatted records).
 */
#ifndef FIO_H
#define FIO_H

typedef struct { char t; void *p; } FItem;   /* t: 'i' int, 'r' float, 'a' A4 word (int) */

#define FIO_MAXITEMS 1024
extern FItem FL[FIO_MAXITEMS];
extern int   FN;
#define LB()   (FN = 0)
#define LI(x)  (FL[FN++] = (FItem){'i', &(x)})
#define LR(x)  (FL[FN++] = (FItem){'r', &(x)})
#define LA(x)  (FL[FN++] = (FItem){'a', &(x)})
extern int   FIV[FIO_MAXITEMS];   /* value items (implied-DO index etc.) */
extern float FRV[FIO_MAXITEMS];
#define LIV(v) (FIV[FN] = (v), FL[FN] = (FItem){'i', &FIV[FN]}, FN++)
#define LRV(v) (FRV[FN] = (v), FL[FN] = (FItem){'r', &FRV[FN]}, FN++)

void fio_reset(void);                       /* clear all units */
void fio_set_cards(const char *text, int len);
void fio_read (int unit, const char *fmt);  /* formatted READ  of FL[0..FN) */
void fio_write(int unit, const char *fmt);  /* formatted WRITE of FL[0..FN) */
void fio_uread (int unit);                  /* unformatted READ  (one record) */
void fio_uwrite(int unit);                  /* unformatted WRITE (one record) */
void fio_rewind(int unit);
int  fio_eof(void);                         /* 1 if a READ ran past the deck */
void fio_stop(void);                        /* STOP: sets the stop flag */
void fio_stop_at(int where);                /* STOP with a card number for the host */
int  fio_stop_where(void);
int  fio_stopped(void);
int  fio_overflow(void);          /* 1: printout truncated, 2: a tape filled up */

/* access for the host */
const char *fio_print_text(void);  int fio_print_len(void);
const char *fio_unit_data(int unit); int fio_unit_len(int unit);
int  fio_cards_read(void);
int  fio_cards_remaining(void);   /* non-blank cards left on unit 5 */
#endif
