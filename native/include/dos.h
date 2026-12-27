/*
 * Put before every source of the game (gcc -include): what Watcom C for DOS
 * had and gcc has not. The sources themselves stay as they are.
 */
#ifndef NATIVE_DOS_H
#define NATIVE_DOS_H

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <time.h>

/* one flat memory: a far pointer is a near one, and there is one way to call */
#define __far
#define __near
#define __cdecl
#define __interrupt

/* The library functions whose behaviour the game counts on: host/dosfile.c, host/crt.c */
FILE *dos_fopen(const char *name, const char *mode);
int dos_stat(const char *name, struct stat *st);
int dos_rand(void);
void dos_srand(unsigned seed);
time_t dos_time(time_t *t);
void dos_exit(int code) __attribute__((noreturn));
void *forward_copy(void *to, const void *from, size_t size);

#define fopen dos_fopen
#define stat(name, st) dos_stat(name, st)
#define rand dos_rand
#define srand dos_srand
#define time dos_time
#define exit dos_exit
#define stricmp strcasecmp
/* Watcom's memcpy is `rep movs`: overlapping copies go forward */
#define memcpy forward_copy

/* <conio.h>, <malloc.h>, <io.h>, <i86.h> */
int kbhit(void);
int getch(void);
int inp(int port);
int outp(int port, int value);
int cprintf(const char *format, ...);
void *_nmalloc(size_t size);
void _nfree(void *block);
long filelength(int handle);

struct DWORDREGS { unsigned int eax, ebx, ecx, edx, esi, edi, cflag; };
struct WORDREGS { unsigned short ax, _1, bx, _2, cx, _3, dx, _4, si, _5, di, _6; unsigned int cflag; };
struct BYTEREGS { unsigned char al, ah; unsigned short _1; unsigned char bl, bh; unsigned short _2;
                  unsigned char cl, ch; unsigned short _3; unsigned char dl, dh; unsigned short _4; };
union REGS { struct DWORDREGS x; struct WORDREGS w; struct BYTEREGS h; };
struct SREGS { unsigned short es, cs, ss, ds, fs, gs; };
int int386(int number, union REGS *in, union REGS *out);

/*
 * The game waits in empty loops for variables that the timer interrupt
 * changes. Every read of such a variable goes through here: due interrupts
 * run, the window is served, and the processor may rest (host/host.c).
 */
volatile void *native_poll(volatile void *variable);
#define POLLED(variable) (*(__typeof__(&(variable)))native_poll(&(variable)))

#endif
