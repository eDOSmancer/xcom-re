/* The machine under the game: what the files of host/ share. Nothing of the game is included here. */
#ifndef NATIVE_HOST_H
#define NATIVE_HOST_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   200
#define VGA             ((unsigned char *)0xa0000)
#define VGA_BYTES       0x10000

/* image.c: the original program's data at its original addresses */
void load_image(const char *program);
extern const struct image_info {
    const char *file;           /* where the program is in the game folder */
    unsigned long bytes;        /* its size and checksum: only the version the sources belong to is accepted */
    unsigned long checksum;
} image_info;                   /* made by build.py */

extern void *const low_memory_pointers[];        /* made by build.py: see there */

/* clock.c: time, the timer interrupt, waiting */
extern int clock_is_virtual;    /* scripted run: time moves with what the program does, not with the real clock */
uint64_t now_us(void);          /* since the start */
void clock_start(void);
void clock_spend(unsigned us);  /* virtual time that some work takes */
void clock_wait_until(uint64_t us);
void machine_run(void);         /* due interrupts, events and picture */

/* window.c: the window, mouse, keyboard */
extern unsigned char dac[256][3];
void window_open(void);
void window_close(void);
void window_show(void);         /* events in, picture out */
void input_mouse(int x, int y, int buttons);
void input_key(int code);       /* as getch gives it; extended keys as 0x100 + scan code */
int next_key(int take);         /* -1: none */
void next_mouse(int *x, int *y, int *buttons);

/* script.c: scripted input and pictures */
void script_open(void);
void script_run(uint64_t us);
void write_png(const char *name);

/* dosfile.c */
FILE *dos_fopen(const char *name, const char *mode);

/* sound.c */
void sound_run(void);
void sound_close(void);

void fail(const char *format, ...) __attribute__((noreturn, format(printf, 1, 2)));
extern const char *program_name;

#endif
