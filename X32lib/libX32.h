
// PROBLEMS
// FILE *
// char **list
// VARARGS used

#include <winsock2.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>


extern int validateIP4Dotted(char *s);

extern int X32Connect(int Xconnected, char* Xip_str, char* Xport_Str, int btime);
extern int X32Send(char *buffer, int lentgh);
extern int X32Recv(char *buffer, int time_out);
 
extern void X32logfile(FILE *f); // FILE*  Specify log file for logf output
extern void X32logf(char *header, char *buf, int len);

extern double X32RpnCalc(char **s, char* t);
extern void die(const char *msg);
extern void push(double v);
extern double pop();

extern int Xcparse(char* buf, char* input);

extern void Xdump(char *buf, int len, int debug);

extern void  X32Infile(FILE *f) ; // Specify input file for following functions
extern int   XOff_On(char *buf, int k, char* Crit_0);
extern float Xr_float();
extern int   Xp_percent(char *buf, int k) ;
extern int   Xp_linf(char *buf, int k, float xmin, float lmaxmin, float xstep);
extern int   Xp_logf(char *buf, int k, float xmin, float lmaxmin, int nsteps);
extern int   Xp_int(char *buf, int k);
extern int   Xp_str(char *buf, int k);
extern int   Xp_list(char *buf, int k, char **list, int list_max); // LIST
extern int   Xp_fxlist(char *buf, int k, char **list, int list_max, int *p_ival); // LIST
extern int   Xp_bit(char *buf, int k);
extern int   Xp_frequency(char *buf, int k, int nsteps);
extern int   Xp_level(char *buf, int k, int nsteps);

extern int   Xsprint(char *bd, int index, char format, void *bs);  // VARARGS
extern int   Xfprint(char *bd, int index, char* text, char format, void *bs); // VARARGS



