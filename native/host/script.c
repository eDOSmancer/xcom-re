/*
 * A run without a window: XCOM_SCRIPT names a file with one action a line, at
 * seconds since the program's start. The clock is virtual, so every run is the
 * same. Pictures are 320 x 200 PNGs with the palette of the moment.
 *
 *      4.0 click 160 100       press the left button for 0.3 s (as scripts/play/mkmouse.py)
 *      4.0 right 160 100       the same with the right button
 *      4.0 move 160 100
 *      5.0 down 10 10          press and hold; `up` lets go
 *      6.0 key a               or: enter esc space back, or a number (0x148: arrow up)
 *      7.0 shot name.png
 *      7.0 hdshot name.png 1440 1080    the picture of the window at that size, in high resolution if that is on
 *      7.0 hdspeed 1440 1080   how long such a picture takes
 *      7.0 hdcheck 0.5 1600 1200    compare it with the enlarged small picture every 0.5 s (hd_compose.c)
 *      7.0 hd                  as the key F11
 *      8.0 shots 0.5 name      one picture every 0.5 s from now on, name_0001.png ...
 *      9.0 quit
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hd.h"

#define PRESS_US        300000
#define MOVE_US         270000

static FILE *script;
static struct action { double at; char what[12], a[64], b[16], c[16]; } next;
static int waiting;                     /* `next` is not done yet */
static uint64_t release_at, series_next, series_step;
static uint64_t check_next, check_step;
static int check_w, check_h;
static char series_name[64];
static int series_count, mouse_x = 160, mouse_y = 199;

static void read_action(void)
{
    char line[256];

    waiting = 0;
    while (script && fgets(line, sizeof line, script)) {
        memset(&next, 0, sizeof next);
        if (line[0] != '#' && sscanf(line, "%lf %11s %63s %15s %15s", &next.at, next.what, next.a, next.b,
                                      next.c) >= 2) {
            waiting = 1;
            return;
        }
    }
}

void script_open(void)
{
    const char *name = getenv("XCOM_SCRIPT");

    if (!name)
        return;
    clock_is_virtual = 1;
    script = fopen(name, "r");
    if (!script)
        fail("no script %s", name);
    read_action();
}

static int key_code(const char *name)
{
    static const struct { const char *name; int code; } table[] = {
        {"enter", '\r'}, {"esc", 27}, {"space", ' '}, {"back", 8},
    };

    for (unsigned i = 0; i < sizeof table / sizeof *table; i++)
        if (!strcmp(name, table[i].name))
            return table[i].code;
    return name[1] ? (int)strtol(name, NULL, 0) : (unsigned char)name[0];
}

void script_run(uint64_t us)
{
    char name[96];

    if (release_at && us >= release_at) {
        release_at = 0;
        input_mouse(mouse_x, mouse_y, 0);
    }
    if (series_step && us >= series_next) {
        series_next += series_step;
        snprintf(name, sizeof name, "%s_%04d.png", series_name, ++series_count);
        write_png(name);
    }
    if (check_step && us >= check_next) {
        check_next += check_step;
        hd_check(us / 1e6, check_w, check_h);
    }
    /* the pointer is there before the button goes down, as with a hand: the game looks at it once a picture */
    if (waiting && (!strcmp(next.what, "click") || !strcmp(next.what, "right"))
        && us + MOVE_US >= next.at * 1e6 && (mouse_x != atoi(next.a) || mouse_y != atoi(next.b)) && !release_at) {
        mouse_x = atoi(next.a);
        mouse_y = atoi(next.b);
        input_mouse(mouse_x, mouse_y, 0);
    }
    while (waiting && us >= next.at * 1e6) {
        if (!strcmp(next.what, "shot")) {
            write_png(next.a);
        } else if (!strcmp(next.what, "hdshot")) {
            hd_shot(next.a, atoi(next.b), atoi(next.c));
        } else if (!strcmp(next.what, "hdspeed")) {
            hd_speed(atoi(next.a), atoi(next.b));
        } else if (!strcmp(next.what, "hdcheck")) {
            check_step = atof(next.a) * 1e6;
            check_next = us + check_step;
            check_w = atoi(next.b);
            check_h = atoi(next.c);
        } else if (!strcmp(next.what, "hd")) {
            hd_switch();
        } else if (!strcmp(next.what, "shots")) {
            series_step = atof(next.a) * 1e6;
            series_next = us + series_step;
            snprintf(series_name, sizeof series_name, "%s", next.b);
        } else if (!strcmp(next.what, "key")) {
            input_key(key_code(next.a));
        } else if (!strcmp(next.what, "quit")) {
            sound_close();
            window_close();
            exit(98);
        } else if (!strcmp(next.what, "up")) {
            input_mouse(mouse_x, mouse_y, 0);
        } else {
            mouse_x = atoi(next.a);
            mouse_y = atoi(next.b);
            if (!strcmp(next.what, "move")) {
                input_mouse(mouse_x, mouse_y, 0);
            } else {
                input_mouse(mouse_x, mouse_y, strcmp(next.what, "right") ? 1 : 2);
                if (strcmp(next.what, "down"))
                    release_at = us + PRESS_US;
            }
        }
        read_action();
    }
}

/* ------------------------------------------------------------ PNG, 8 bits with palette, not compressed */

static uint32_t crc;

static void put(FILE *f, const void *data, unsigned size)
{
    const unsigned char *p = data;

    fwrite(data, 1, size, f);
    while (size--) {
        crc ^= *p++;
        for (int k = 0; k < 8; k++)
            crc = crc >> 1 ^ (crc & 1 ? 0xedb88320u : 0);
    }
}

static void put32(FILE *f, uint32_t v)
{
    unsigned char b[4] = {v >> 24, v >> 16, v >> 8, v};

    put(f, b, 4);
}

static void begin(FILE *f, unsigned size, const char *kind)
{
    put32(f, size);
    crc = 0xffffffff;
    put(f, kind, 4);
}

static void end(FILE *f)
{
    put32(f, ~crc);
}

void write_png(const char *name)
{
    enum { LINE = SCREEN_WIDTH + 1, RAW = LINE * SCREEN_HEIGHT, HALF = RAW / 2 };
    static unsigned char raw[RAW];
    unsigned char rgb[768];
    uint32_t a = 1, b = 0;
    FILE *f = fopen(name, "wb");

    if (!f) {
        fprintf(stderr, "cannot write %s\n", name);
        return;
    }
    for (int y = 0; y < SCREEN_HEIGHT; y++)
        memcpy(raw + y * LINE + 1, VGA + y * SCREEN_WIDTH, SCREEN_WIDTH);
    for (int i = 0; i < RAW; i++) {
        a = (a + raw[i]) % 65521;
        b = (b + a) % 65521;
    }
    for (int i = 0; i < 768; i++)
        rgb[i] = dac[i / 3][i % 3] << 2 | dac[i / 3][i % 3] >> 4;
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    begin(f, 13, "IHDR");
    put32(f, SCREEN_WIDTH);
    put32(f, SCREEN_HEIGHT);
    put(f, "\x08\x03\0\0\0", 5);
    end(f);
    begin(f, 768, "PLTE");
    put(f, rgb, 768);
    end(f);
    begin(f, 2 + 2 * 5 + RAW + 4, "IDAT");
    put(f, "\x78\x01", 2);
    for (int part = 0; part < 2; part++) {      /* a stored block holds at most 65535 bytes */
        unsigned n = part ? RAW - HALF : HALF;
        unsigned char head[5] = {part, n, n >> 8, ~n, ~n >> 8};

        put(f, head, 5);
        put(f, raw + part * HALF, n);
    }
    put32(f, b << 16 | a);
    end(f);
    begin(f, 0, "IEND");
    end(f);
    fclose(f);
}
