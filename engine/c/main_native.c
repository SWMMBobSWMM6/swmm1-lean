/* main_native.c -- host driver: swmm1 deck.dat [print.txt] [tape8.bin] */
#include <stdio.h>
#include <stdlib.h>
int swmm1_run(const char *cards, int n);
const char *swmm1_print_text(void); int swmm1_print_len(void);
const char *swmm1_tape_data(int u); int swmm1_tape_len(int u);
int swmm1_cards_read(void);

int main(int argc, char **argv){
    if(argc<2){ fprintf(stderr,"usage: swmm1 deck [print] [tape]\n"); return 2; }
    FILE *f=fopen(argv[1],"rb"); if(!f){ perror(argv[1]); return 2; }
    fseek(f,0,SEEK_END); long n=ftell(f); fseek(f,0,SEEK_SET);
    char *buf=malloc(n+1); fread(buf,1,n,f); fclose(f); buf[n]=0;
    int rc=swmm1_run(buf,(int)n);
    FILE *o = argc>2 ? fopen(argv[2],"wb") : stdout;
    fwrite(swmm1_print_text(),1,swmm1_print_len(),o);
    if(o!=stdout) fclose(o);
    if(argc>3){ FILE *t=fopen(argv[3],"wb"); fwrite(swmm1_tape_data(8),1,swmm1_tape_len(8),t); fclose(t); }
    fprintf(stderr,"rc=%d cards=%d print=%d bytes tape8=%d bytes tape10=%d bytes tape12=%d bytes\n",rc,swmm1_cards_read(),swmm1_print_len(),swmm1_tape_len(8),swmm1_tape_len(10),swmm1_tape_len(12));
    return rc;
}
