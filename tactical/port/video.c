/* flags: -4r -oaxet -s */
#include <string.h>
#include "game.h"
#include "hw_text.h"
#include "text.h"

/* The video mode and the copy of the work screen to the screen. */

#define SCREEN          ((unsigned char *)0xa0000)
#define SCREEN_WIDTH    320
#define TEXT_MODE       3               /* 80x25 text */
#define ROW_OFFSET_MASK 0xffff          /* a 16-bit product */
#define ROW_COUNT_MASK  0xff            /* the row count is one byte */


/* @00013184: back to the 80x25 text mode (the picture is lost) */
void set_text_mode(void)
{
    bios_set_video_mode(TEXT_MODE);
}


/*
 * @000131a0: copy a rectangle of the work screen to the screen. left and
 * right are the first and the last column, top and bottom the first and
 * the last row.
 *
 * original bug: the offset of the first row is calculated in 16 bits and
 * the number of rows is counted in 8 bits, so a rectangle from row 205 down
 * or of 256 rows or more is wrong. A rectangle of 1 or 2 columns that starts
 * at an address not divisible by 4, or one with right before left, makes the
 * original copy far too much. The one caller never does any of these.
 */
void show_rectangle(int left, int top, int right, int bottom)
{
    int offset;
    int width;
    int rows;

    width = right - left + 1;
    rows = (bottom - top + 1) & ROW_COUNT_MASK;
    if (rows == 0) {
        rows = ROW_COUNT_MASK + 1;
    }
    offset = left + ((SCREEN_WIDTH * top) & ROW_OFFSET_MASK);
    for (; rows != 0; rows--) {
        memcpy(SCREEN + offset, work_screen + offset, width);
        offset += SCREEN_WIDTH;
    }
}
