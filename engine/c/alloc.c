/* alloc.c -- a static card buffer the host writes the deck into (no malloc needed) */
static char g_deck[256*1024];
char *swmm1_alloc(int n){ (void)n; return g_deck; }
int swmm1_alloc_max(void){ return (int)sizeof g_deck; }
