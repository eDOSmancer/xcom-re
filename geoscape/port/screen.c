/* flags: -4r -ox -s */
#include "hw_screen.h"

/* of <string.h>; that file does not go together with NULL of the game */
extern void __far *_fmemset(void __far *target, int value, unsigned size);
extern void __far *_fmemcpy(void __far *target, const void __far *source,
    unsigned size);
#pragma intrinsic(_fmemset, _fmemcpy)

/*
 * The screen buffers of X-COM, in C. The original is assembly (0x12128 to
 * 0x12369 of GEOSCAPE.EXE and TACTICAL.EXE). The game draws into numbered
 * buffers of 320 x 200 bytes and copies them to the video memory.
 */

#define SCREEN_SIZE     64000L
#define SCREEN_DWORDS   (SCREEN_SIZE / 4)
#define VIDEO_MODE_13H  0x13            /* 320 x 200, 256 colours */

/* a far pointer to the memory of a screen, in an eight-byte entry */
struct screen_slot {
    void __far *memory;
    unsigned short unused;              /* never written */
};

extern struct screen_slot screens[]; /* @00061834 */

#define NULL ((void *)0)
#define SCREEN_WIDTH    320             /* bytes in a line */
#define SCREEN_HEIGHT   200
#define MOUSE_SET_X_RANGE 7             /* mouse driver functions */
#define MOUSE_SET_Y_RANGE 8
#define BUTTON_MASK     3               /* left and right button */
#define PALETTE_INDEX   0x3c8           /* VGA: colour to write */
#define PALETTE_DATA    0x3c9           /* VGA: its red, green, blue */
#define SAVED           0xffff          /* flag value: a cursor is drawn */
#define NOT_SAVED       0
#define HIDDEN          (-1)            /* width of a cursor that is clipped
                                           away completely */
#define SPRITE_HEADER   12              /* bytes before the picture */

/* where the cursor is drawn: record inside the mouse block */
struct cursor_target {
    unsigned short screen;              /* +00 number of the screen */
    unsigned short left;                /* +02 not used by draw_cursor */
    unsigned short top;                 /* +04 added to the first line */
    unsigned short width_limit;         /* +06 clipped to this width */
    unsigned short height_limit;        /* +08 and this height */
    unsigned char rest[16];
};

/* the state of the mouse and of its cursor, set by read_mouse and by the
   timer; named as in the headers of the program where they are known */
struct mouse_block {
    int buttons;                        /* +00 bits 0 and 1 */
    int x;                              /* +04 */
    int y;                              /* +08 */
    int previous_buttons;               /* +0c not used here */
    int last_x;                         /* +10 not used here */
    int last_y;                         /* +14 not used here */
    int hotspot_x;                      /* +18 added to x for the cursor */
    int hotspot_y;                      /* +1c added to y for the cursor */
    int unused_20;                      /* +20 not used here */
    int mouse_off;                      /* +24 not used here */
    volatile int cursor_hidden;         /* +28 nonzero: draw no cursor; a
                                           timer interrupt may set it */
    int cursor_ack;                     /* +2c not used here */
    int cursor_drawn;                   /* +30 0 while the cursor is in the
                                           copy, -1 otherwise */
    unsigned char *cursor_sprite;       /* +34 */
    struct cursor_target target;        /* +38 */
};

extern struct mouse_block mouse; /* @00060de0 */

/* what is under the cursor, to put it back; unaligned like the original */
#pragma pack(1)
struct cursor_save {
    unsigned short drawn;               /* SAVED or NOT_SAVED */
    int x;                              /* where, in the screen */
    int y;
    int width;                          /* how much */
    int height;
    unsigned char *write;               /* next byte of pixels to fill */
    unsigned char pixels[1];            /* width * height bytes: the size of
                                           the area is not known */
};
#pragma pack()

extern struct cursor_save cursor_save; /* @00061874 */


/* @00012128: switch the display to the 320 x 200, 256 colour mode */
void set_video_mode_13h(void)
{
    bios_video(VIDEO_MODE_13H);
}


/* @00012144: let screen number `screen` live at `buffer` */
void set_screen_buffer(int screen, void __far *buffer)
{
    screens[screen].memory = buffer;
}


/* @00012169: fill screen number `screen` with zeros */
void clear_screen(int screen)
{
    _fmemset(screens[screen].memory, 0, SCREEN_SIZE);
}


/* @0001218f: the far pointer to the memory of screen number `screen` */
void __far *screen_buffer(int screen)
{
    return screens[screen].memory;
}


/*
 * @000121bd: exchange the contents of two screens, a doubleword at a time
 * from the end. Nothing calls it: dead.
 */
void swap_screens(int first, int second)
{
    unsigned long __far *one = screens[first].memory;
    unsigned long __far *two = screens[second].memory;
    int i;

    for (i = SCREEN_DWORDS - 1; i >= 0; i--) {
        unsigned long saved = one[i];

        one[i] = two[i];
        two[i] = saved;
    }
}


/* the sprites of the game have big endian sizes */
static int big_endian_word(const unsigned char *p)
{
    return (short)(p[0] << 8 | p[1]);
}


/*
 * draw_cursor and read_mouse also run inside the timer interrupt. The DOS
 * extender gives an interrupt a stack segment of its own there, so the
 * address of a local variable must not be passed on: what is passed by
 * address lies in these variables instead.
 */
static struct mouse_reply reply;

/* one direction of the pointer picture while it is cut to the target */
struct span {
    int start;                          /* first column or row drawn */
    int size;                           /* how many */
    int skipped;                        /* how many are cut off in front */
};
static struct span across;
static struct span down;

/* cut the span to 0..limit; gives 0 when nothing is left of it */
static int clip_span(struct span *span, int limit)
{
    int end = span->start + span->size;
    int room;

    if (end <= 0) {
        return 0;
    }
    if ((unsigned int)end <= (unsigned int)span->start) {
        span->skipped = span->size - end;
        span->size = end;
        span->start = 0;
    }
    room = limit - span->start;
    if (room <= 0) {
        return 0;
    }
    if ((unsigned int)room <= (unsigned int)span->size) {
        span->size = room;
    }
    return 1;
}


/*
 * @000123e1: draw a sprite at (x, y) into screen number target->screen,
 * clipped to target->width_limit by target->height_limit, and remember what
 * was under it in cursor_save. Pixels with the value 0 are transparent.
 * The sprite starts with its width and height as big endian words and 12
 * bytes of header.
 * original bug: erase_cursor puts the saved pixels back without
 * target->top, which draw_cursor adds to the line; they agree while top is
 * 0.
 */
void draw_cursor(struct cursor_target *target, int x, int y,
    unsigned char *sprite)
{
    int width;
    int height;
    int row_skip;                       /* bytes of the sprite to jump */
    unsigned char __far *line;
    const unsigned char *source;
    unsigned char *write;
    int row;
    int column;

    across.start = x;
    across.size = big_endian_word(sprite);
    across.skipped = 0;
    down.start = y;
    down.size = big_endian_word(sprite + 2);
    down.skipped = 0;
    row_skip = across.size;
    if (!clip_span(&across, target->width_limit)
        || !clip_span(&down, target->height_limit)
        || across.size == HIDDEN) {
        cursor_save.drawn = NOT_SAVED;
        return;
    }
    x = across.start;
    y = down.start;
    width = across.size;
    height = down.size;
    row_skip -= width;
    source = sprite + (unsigned int)down.skipped
        * (unsigned short)(sprite[0] << 8 | sprite[1]);
    cursor_save.x = x;
    cursor_save.y = y;
    cursor_save.width = width;
    cursor_save.height = height;
    write = cursor_save.pixels;
    cursor_save.write = write;
    cursor_save.drawn = SAVED;
    source += SPRITE_HEADER + across.skipped;
    line = (unsigned char __far *)screens[target->screen].memory;
    line += (unsigned int)(y + target->top) * SCREEN_WIDTH + x;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            unsigned char pixel;

            *write = line[column];
            write++;
            cursor_save.write = write;
            pixel = *source++;
            if (pixel != 0) {
                line[column] = pixel;
            }
        }
        line += SCREEN_WIDTH;
        source += row_skip;
    }
}


/* @00012493: put back what draw_cursor covered, if it covered anything */
void erase_cursor(void)
{
    unsigned char __far *line;
    const unsigned char *saved;
    int row;

    if (cursor_save.drawn == NOT_SAVED) {
        return;
    }
    cursor_save.drawn = NOT_SAVED;
    line = (unsigned char __far *)screens[mouse.target.screen].memory;
    line += (unsigned int)cursor_save.y * SCREEN_WIDTH + cursor_save.x;
    saved = cursor_save.pixels;
    for (row = 0; row < cursor_save.height; row++) {
        _fmemcpy(line, saved, cursor_save.width);
        saved += cursor_save.width;
        line += SCREEN_WIDTH;
    }
}


/* @0001236a: start the mouse driver and limit the pointer to the screen.
   Gives -1 if there is a driver and 0 if not. */
int init_mouse(void)
{
    int present = mouse_reset();

    mouse_range(MOUSE_SET_X_RANGE, 0, SCREEN_WIDTH - 1);
    mouse_range(MOUSE_SET_Y_RANGE, 0, SCREEN_HEIGHT - 1);
    return present;
}


/* @000123ab: ask the driver where the pointer is and which of the left and
   right buttons are down */
void read_mouse(void)
{
    mouse_status(&reply);
    mouse.buttons = reply.buttons & BUTTON_MASK;
    mouse.x = reply.x;
    mouse.y = reply.y;
}


/* draw the mouse cursor into the screen that is about to be copied from */
static void put_cursor(int screen)
{
    mouse.cursor_drawn = 0;
    mouse.target.screen = screen;
    draw_cursor(&mouse.target, mouse.x + mouse.hotspot_x,
        mouse.y + mouse.hotspot_y, mouse.cursor_sprite);
}


/*
 * After a copy to the visible screen: take the cursor out of the buffer it
 * was drawn into and leave the mouse block as if no cursor was in a copy.
 * original bug: erase_cursor has just cleared cursor_save.drawn; it is set
 * again, so the next call erases the old pixels once more (harmless while
 * nothing draws between).
 */
static void finish_cursor(void)
{
    if (cursor_save.drawn != NOT_SAVED) {
        erase_cursor();
        cursor_save.drawn = SAVED;
    }
}


/*
 * @000121f5: copy screen `from` to screen `to`. A copy to screen 0, the
 * picture that is shown, carries the mouse cursor if it is not hidden: it
 * is drawn into the source, copied with it, and taken out of the source
 * again. The cursor is tested again after the copy, as the original does.
 */
void copy_screen(int from, int to)
{
    if (to == 0 && mouse.cursor_hidden == 0) {
        put_cursor(from);
    }
    _fmemcpy(screens[to].memory, screens[from].memory, SCREEN_SIZE);
    if (to == 0 && mouse.cursor_hidden == 0) {
        finish_cursor();
        mouse.target.screen = 0;
        mouse.cursor_drawn = -1;
    }
}


/*
 * @00012295: like copy_screen to the visible picture, but only for the
 * doublewords of `from` that differ from `to`: each is written to `to` and
 * to the same place in `record`. The cursor is drawn into `from` and taken
 * out of `from` and of `to` afterwards. Nothing calls it: dead.
 * original bug: when the last doubleword compared equal it is written as
 * well; and the cursor is always handled, also when `to` is not screen 0.
 */
void copy_screen_changes(int from, int to, int record)
{
    unsigned long __far *source = screens[from].memory;
    unsigned long __far *target = screens[to].memory;
    unsigned long __far *changes = screens[record].memory;
    long left = SCREEN_DWORDS;

    if (mouse.cursor_hidden == 0) {
        put_cursor(from);
    }
    do {
        while (*source == *target && left > 1) {
            source++;
            target++;
            changes++;
            left--;
        }
        *changes++ = *source;           /* the last one always */
        *target++ = *source++;
        left--;
    } while (left != 0);
    if (mouse.cursor_hidden == 0) {
        if (cursor_save.drawn != NOT_SAVED) {
            erase_cursor();
            cursor_save.drawn = SAVED;
            mouse.target.screen = to;
            erase_cursor();
            cursor_save.drawn = SAVED;
        }
        mouse.target.screen = 0;
        mouse.cursor_drawn = -1;
    }
}


/* @00012677: set colour number `index` of the palette (the three values are
   red, green and blue, 6 bits each) */
void set_palette_entry(int index, unsigned char *rgb)
{
    outb(PALETTE_INDEX, index);
    outb(PALETTE_DATA, rgb[0]);
    outb(PALETTE_DATA, rgb[1]);
    outb(PALETTE_DATA, rgb[2]);
}
