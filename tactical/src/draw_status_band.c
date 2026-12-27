#include "game.h"

#define BAND_OFFSET 0xdc30 /* line 176, column 48 of the screen buffer */
#define BAND_LINES 24
#define BAND_LONGS 56 /* 224 bytes of each 320 byte line */
#define LINE_GAP_LONGS 24 /* the rest of the line */

/*
 * @00036960: fill a band of BAND_LINES lines (224 bytes each, 320 to a line)
 * of the screen with the pattern of step pattern_step, then set the text
 * origin and print the text of the result code step_result. title_loaded
 * is used here as a table of string indices: its element 0 is the flag that
 * draw_title_panel sets, so the table is reached through a cast.
 */
void draw_status_band(void)
{
    unsigned long *dst;
    unsigned long pattern;
    short line;
    short col;

    dst = (unsigned long *)(screen + BAND_OFFSET);
    pattern = status_band_pattern[pattern_step];
    for (line = 0; line < BAND_LINES; line++) {
        for (col = 0; col < BAND_LONGS; col++) {
            *dst++ = pattern;
        }
        dst += LINE_GAP_LONGS;
    }
    text_centre_x = 0xa0;
    text_wrap_width = 0xd0;
    text_centre_y = 0xbc;
    draw_text(game_text[((short *)&title_loaded)[step_result]],
                 0x10, 0xb8, 0, 1);
}
