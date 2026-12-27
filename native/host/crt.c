/* The rest of the library and hardware calls of the game: see include/dos.h. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include "hd.h"

#define MOUSE_PRESENT   (-1)

static void screen_is_copied(void);

const char *program_name = "xcom";
int game_main(int argc, char **argv);

void fail(const char *format, ...)
{
    va_list list;

    va_start(list, format);
    fprintf(stderr, "%s: ", program_name);
    vfprintf(stderr, format, list);
    fputc('\n', stderr);
    va_end(list);
    exit(1);
}

int main(int argc, char **argv)
{
    int code;

    program_name = argv[0];
    script_open();
    clock_start();
    load_image(image_info.file);
    hd_open();
    window_open();
    code = game_main(argc, argv);
    sound_close();
    window_close();
    return code & 0xff;
}

void dos_exit(int code)
{
    sound_close();
    window_close();
    exit(code & 0xff);
}

/* the random numbers of Watcom C: the same sequence, or games differ */
static uint32_t random_state = 1;

int dos_rand(void)
{
    random_state = random_state * 0x41c64e6d + 0x3039;
    return random_state >> 16 & 0x7fff;
}

void dos_srand(unsigned seed)
{
    random_state = seed;
}

/* XCOM_TIME: the seconds to give, for runs that can be compared */
time_t dos_time(time_t *t)
{
    const char *fixed = getenv("XCOM_TIME");
    time_t now = fixed ? strtol(fixed, NULL, 0) : clock_is_virtual ? 915206400 : time(NULL);

    if (t)
        *t = now;
    return now;
}

void *forward_copy(void *to, const void *from, size_t size)
{
    void *start = to;

    __asm__ volatile ("rep movsb" : "+D" (to), "+S" (from), "+c" (size) : : "memory");
    return start;
}

/* port/screen.c copies and clears whole pictures with these two */
void *_fmemcpy(void *to, const void *from, size_t size)
{
    return forward_copy(to, from, size);
}

void *_fmemset(void *to, int value, size_t size)
{
    return memset(to, value, size);
}

/* the copy_screen of the game (port/screen.c, renamed by build.py); INTRO.EXE has none */
void game_copy_screen(int from, int to) __attribute__((weak));

/*
 * Every whole picture passes here; screen 0 is the one that is shown. The wait
 * comes before the copy: during it the game does not read the mouse.
 */
void copy_screen(int from, int to)
{
    if (to == 0)
        screen_is_copied();
    game_copy_screen(from, to);
    if (hd_copied)
        hd_copied(from, to);
}

/*
 * The main loops of the game make one picture after the other as fast as the
 * processor can, and the game time goes with them. A PC of 1994 set the pace
 * (53 ms for the globe on DOSBox at 30000 cycles, about a 486 at 66 MHz);
 * here XCOM_FRAME_MS does (milliseconds for each full picture).
 */
static void screen_is_copied(void)
{
    static uint64_t last;
    static int frame_us = -1;

    if (frame_us < 0)
        frame_us = getenv("XCOM_FRAME_MS") ? atoi(getenv("XCOM_FRAME_MS")) * 1000 : 53000;
    if (now_us() < last + frame_us)
        clock_wait_until(last + frame_us);
    else
        machine_run();
    last = now_us();
}

__attribute__((weak)) void *AllocDosMem(int bytes, unsigned short *selector) /* C of the game in two of the programs */
{
    *selector = 0;
    return calloc(1, bytes);
}

void FUN_0004970a(void) { }         /* library: closes the files */

/*
 * Cleared, so that every run is the same. Some loops of the game read one
 * record past the end of a block before they test the count (draw_world_entries):
 * the spare bytes keep that harmless. The address check wants to see it.
 */
void *_nmalloc(size_t size)
{
#ifdef __SANITIZE_ADDRESS__
    return calloc(1, size);
#else
    return calloc(1, size + 64);
#endif
}

void _nfree(void *block) { free(block); }

int kbhit(void)
{
    extern volatile void *native_poll(volatile void *);

    native_poll(NULL);
    return next_key(0) >= 0;
}

int getch(void)
{
    static int second;                  /* of an extended key: 0, then the scan code */
    int key;

    if (second) {
        key = second;
        second = 0;
        return key;
    }
    while ((key = next_key(1)) < 0)
        clock_wait_until(now_us() + 5000);
    if (key >= 0x100) {
        second = key & 0xff;
        return 0;
    }
    return key;
}

int cprintf(const char *format, ...)
{
    va_list list;
    int n;

    va_start(list, format);
    n = vfprintf(stderr, format, list);
    va_end(list);
    return n;
}

long filelength(int handle)
{
    struct stat st;

    return fstat(handle, &st) ? -1 : (long)st.st_size;
}

/* ------------------------------------------------------------ the primitives of port/hw*.h */

void es_from_ds(void) { }

void bios_video(int ax)
{
    if ((ax & 0xff) == 0x13) {
        memset(VGA, 0, SCREEN_WIDTH * SCREEN_HEIGHT);
        for (int i = 0; i < 16; i++)    /* the first colours of the BIOS, seen until the game sets its own */
            for (int k = 0; k < 3; k++)
                dac[i][k] = (i >> (2 - k) & 1 ? 0x2a : 0) + (i & 8 ? 0x15 : 0);
    }
}

void bios_set_video_mode(int mode) { bios_video(mode); }

int int386(int number, void *in, void *out)
{
    (void)out;
    if (number == 0x10)
        bios_video(*(unsigned *)in);
    return 0;
}

short mouse_reset(void) { return MOUSE_PRESENT; }
void mouse_range(int function, int low, int high) { (void)function, (void)low, (void)high; }

struct mouse_reply { unsigned short buttons, x, y; };

void mouse_status(struct mouse_reply *reply)
{
    int x, y, buttons;

    next_mouse(&x, &y, &buttons);
    reply->buttons = buttons;
    reply->x = x;
    reply->y = y;
}

unsigned long divide_64(unsigned long high, unsigned long low, unsigned long divisor)
{
    return ((unsigned long long)high << 32 | low) / divisor;
}

/*
 * DOS memory for the sound driver. The game asks for a block (its "selector" is
 * the number of the block here) and then for the block's address.
 */
int dpmi_call(int function, int bx, unsigned long *answer)
{
    static void *blocks[64];
    static unsigned count;

    if (function == 0x100 && count < 64) {
        blocks[count] = calloc(bx, 16);
        *answer = count++;
        return blocks[*answer] ? 0 : -1;
    }
    if (function == 6 && (unsigned)bx < count) {
        *answer = (unsigned long)blocks[bx];
        return 0;
    }
    return -1;
}
