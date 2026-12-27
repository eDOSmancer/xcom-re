/* flags: -4r -oaxet */
#include "game.h"

/*
 * Four routines that draw a sprite smaller, into a picture with 320 bytes per
 * line. Nothing calls any of them (dead code, an old way to draw the smaller
 * sprites), and the original has four copies of the same loop. Two clip, two
 * jump over dropped lines.
 *
 * A sprite is a stream of bytes: 0xff ends it, 0xfe and a count skip that
 * many pixels (over the end of a line, too), anything else is one pixel. The
 * sprite is width pixels wide. Of every 100 columns and of every 100 lines
 * "percent" are kept: a table of 320 entries says which (0 keeps the column
 * or line, 1 drops it), made like a line of Bresenham. Percent 0 draws
 * nothing. The sprite must have fewer than 320 lines: further on the code
 * reads what lies behind the table.
 *
 * With a clip, pixels are only drawn if they lie in left..right and
 * top..bottom of the shrunk picture; a pixel outside moves on without being
 * drawn. The "fast" routines jump over dropped lines in the stream instead of
 * walking over them pixel by pixel.
 */

#define SCREEN_WIDTH    320
#define SPRITE_SKIP     0xfe    /* then a count: pixels to leave alone */
#define SPRITE_END      0xff    /* end of the sprite */
#define MASK_SIZE       320     /* columns and lines of the table */
#define STEPS_PER_100   100

struct clip {
    int left;
    int right;
    int top;
    int bottom;
};

/* the first pixel of line "line" of the shrunk picture, 16 bit arithmetic */
#define LINE_START(base, line) \
    ((base) + (unsigned short)((line) * SCREEN_WIDTH))

/*
 * Make the table of kept (0) and dropped (1) columns or lines. The error
 * term is an 8 bit number, which is why a percent of more than 100 does odd
 * things.
 */
static void make_mask(unsigned char *mask, int percent)
{
    unsigned char step;
    unsigned char error;
    int i;

    step = STEPS_PER_100 - percent;
    error = STEPS_PER_100;
    for (i = 0; i < MASK_SIZE; i++) {
        if (error > step) {
            error -= step;
            mask[i] = 0;
        } else {
            error = error + STEPS_PER_100 - step;
            mask[i] = 1;
        }
    }
}

/*
 * The loop of all four. target is the top left corner of the shrunk
 * picture; clip may be NULL; with skip_lines the stream is read ahead over
 * the lines that are dropped.
 * original bug: a skip of 0 pixels takes the table for a count of 2^32.
 */
static void shrink_sprite(unsigned char *target, unsigned char *sprite,
    int width, int percent, const struct clip *clip, int skip_lines)
{
    unsigned char mask[MASK_SIZE];
    unsigned char *pixel;
    unsigned char code;
    unsigned long count;
    unsigned long column;
    unsigned long line;
    unsigned long next;
    unsigned long i;
    unsigned short y;
    unsigned short x;
    short pending;

    if (percent == 0) {
        return;
    }
    make_mask(mask, percent);
    pixel = target;
    y = 0;
    column = 0;
    line = 0;
    for (;;) {
        code = *sprite++;
        if (code == SPRITE_END) {
            return;
        }
        if (code == SPRITE_SKIP) {
            count = *sprite++;
            next = count + column;
            if (next < width) {
                do {
                    if (mask[column] == 0) {
                        pixel++;
                    }
                    column++;
                } while (--count != 0);
            } else {
                while (next >= width) {
                    next -= width;
                    line++;
                    if (mask[line] == 0) {
                        y++;
                    }
                }
                column = next;
                pixel = LINE_START(target, y);
                for (i = 0; i != column; i++) {
                    if (mask[i] == 0) {
                        pixel++;
                    }
                }
            }
        } else if (skip_lines && mask[line] != 0) {
            /*
             * A pixel in a dropped line: read the stream over all the
             * dropped lines (pending of them), then go on in the next line
             * that is kept, in the column where the stream stopped.
             */
            pending = 0;
            do {
                pending++;
                line++;
            } while (mask[line] != 0);
            sprite--;
            do {
                code = *sprite++;
                if (code == SPRITE_END) {
                    return;
                }
                if (code == SPRITE_SKIP) {
                    column += *sprite++;
                    while (column >= width) {
                        column -= width;
                        pending--;
                    }
                } else {
                    column++;
                    if (column == width) {
                        column = 0;
                        pending--;
                    }
                }
            } while (pending > 0);
            while (pending != 0) {
                pending++;
                line++;
            }
            if (mask[line] == 0) {
                y++;
            }
            pixel = LINE_START(target, y);
            for (i = 0; i != column; i++) {
                if (mask[i] == 0) {
                    pixel++;
                }
            }
        } else {
            if (mask[column] == 0 && mask[line] == 0) {
                x = pixel - LINE_START(target, y);
                if (clip == NULL || (x >= clip->left && x <= clip->right
                    && y >= clip->top && y <= clip->bottom)) {
                    *pixel = code;
                }
                pixel++;
            }
            column++;
            if (column == width) {
                line++;
                column = 0;
                if (mask[line] == 0) {
                    y++;
                }
                pixel = LINE_START(target, y);
            }
        }
    }
}


/*
 * @00013876: draw a sprite shrunk to percent, no clip. target is the top
 * left corner of the shrunk picture.
 */
void draw_shrunk_sprite(unsigned char *target, unsigned char *sprite,
    int width, int percent)
{
    shrink_sprite(target, sprite, width, percent, NULL, 0);
}

/* @000139a3: the same, jumping over dropped lines */
void draw_shrunk_sprite_fast(unsigned char *target, unsigned char *sprite,
    int width, int percent)
{
    shrink_sprite(target, sprite, width, percent, NULL, 1);
}

/* @0001346c: draw a sprite shrunk to percent into the clip */
void draw_shrunk_sprite_clipped(unsigned char *target, unsigned char *sprite,
    int width, int percent, int left, int right, int top, int bottom)
{
    struct clip clip;

    clip.left = left;
    clip.right = right;
    clip.top = top;
    clip.bottom = bottom;
    shrink_sprite(target, sprite, width, percent, &clip, 0);
}

/* @00013616: the same, jumping over dropped lines */
void draw_shrunk_sprite_fast_clipped(unsigned char *target,
    unsigned char *sprite, int width, int percent, int left, int right,
    int top, int bottom)
{
    struct clip clip;

    clip.left = left;
    clip.right = right;
    clip.top = top;
    clip.bottom = bottom;
    shrink_sprite(target, sprite, width, percent, &clip, 1);
}
