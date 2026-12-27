/* flags: -4r -ox -s */
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "iso.h"

/*
 * The scrolling steps of the battlefield view in C. The original is in
 * assembly (0x152c4 to 0x1568d). Each step moves the picture that is already
 * in the screen buffer; the caller then draws the cells of the strip that
 * came free. A strip keeps its old pixels until then.
 *
 * The callers split one scroll into 1, 2, 4, ... steps and pass how much of
 * it is left over: a step of FULL - rest pixels is made. rest is even where
 * columns move.
 */

#define SCREEN_WIDTH    320
#define VIEW_HEIGHT     144     /* the panel with the buttons is below */
#define FULL_COLUMNS    32      /* a whole scroll along one screen axis */
#define FULL_ROWS       16
#define FULL_DIAGONAL   16      /* columns; half as many rows */


/*
 * Move the picture in the view by some columns to the right and some rows
 * down, or left and up when negative.
 */
static void shift_view(int right, int down)
{
    unsigned char line[SCREEN_WIDTH];
    unsigned char *from;
    unsigned char *to;
    int width;
    int height;
    int i;
    int y;

    width = SCREEN_WIDTH - abs(right);
    height = VIEW_HEIGHT - abs(down);
    from = screen;
    to = screen;
    if (right > 0) {
        to += right;
    } else {
        from -= right;
    }
    if (down > 0) {
        to += down * SCREEN_WIDTH;
    } else {
        from -= down * SCREEN_WIDTH;
    }
    for (i = 0; i < height; i++) {
        /* on the way down the last row goes first, or it is overwritten */
        y = down > 0 ? height - 1 - i : i;
        if (down != 0) {
            memcpy(to + y * SCREEN_WIDTH, from + y * SCREEN_WIDTH, width);
        } else {                        /* both lie in the same row */
            memcpy(line, from + y * SCREEN_WIDTH, width);
            memcpy(to + y * SCREEN_WIDTH, line, width);
        }
    }
}


/* @000152c4: one step to the left */
void scroll_view_left(int rest)
{
    shift_view(rest - FULL_COLUMNS, 0);
}


/* @00015311: one step to the right */
void scroll_view_right(int rest)
{
    shift_view(FULL_COLUMNS - rest, 0);
}


/* @0001536e: one step down */
void scroll_view_down(int rest)
{
    shift_view(0, FULL_ROWS - rest);
}


/* @000153cc: one step up */
void scroll_view_up(int rest)
{
    shift_view(0, rest - FULL_ROWS);
}


/* @00015418: one step to the left and down */
void scroll_view_left_down(int rest)
{
    shift_view(rest - FULL_DIAGONAL, (FULL_DIAGONAL - rest) / 2);
}


/* @0001548e: one step to the right and down */
void scroll_view_right_down(int rest)
{
    shift_view(FULL_DIAGONAL - rest, (FULL_DIAGONAL - rest) / 2);
}


/* @00015508: one step to the left and up */
void scroll_view_left_up(int rest)
{
    shift_view(rest - FULL_DIAGONAL, (rest - FULL_DIAGONAL) / 2);
}


/* @00015572: one step to the right and up */
void scroll_view_right_up(int rest)
{
    shift_view(FULL_DIAGONAL - rest, (rest - FULL_DIAGONAL) / 2);
}


/*
 * @000155ec: blacken the first rows of the view, at least one: with 0 the
 * original does not stop. Nothing calls it.
 */
void clear_view_top(int rows)
{
    memset(screen, 0, rows * SCREEN_WIDTH);
}


/* @00015619: the same for the last rows of the view. Nothing calls it. */
void clear_view_bottom(int rows)
{
    memset(screen + (VIEW_HEIGHT - rows) * SCREEN_WIDTH, 0,
        rows * SCREEN_WIDTH);
}


/*
 * @00015652: blacken the first columns of the view, an even number of them.
 * Nothing calls it.
 */
void clear_view_left(int columns)
{
    int y;

    for (y = 0; y < VIEW_HEIGHT; y++) {
        memset(screen + y * SCREEN_WIDTH, 0, columns / 2 * 2);
    }
}
