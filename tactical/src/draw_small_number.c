#include "game.h"

#define SCREEN_WIDTH 320 /* bytes per line in mode 13h */
#define GLYPH_COLS 3
#define GLYPH_ROWS 5
#define GLYPH_BYTES (GLYPH_COLS * GLYPH_ROWS)
#define DIGIT_ADVANCE 4 /* 3 columns of ink and 1 byte of gap */

/*
 * @0001f510: draws value (0 to 999) in colour at dst, with the digit font
 * small_digit_font. Leading zeros are not drawn, the units digit always is.
 * Only the ink of each glyph is written. Nothing is returned.
 */
void draw_small_number(short value, unsigned char colour, unsigned char *dst)
{
    short digits[3] = {0, 0, 0};
    short started;
    short i;
    short row;
    short col;
    char *glyph;

    started = 0;
    while (value >= 100) {
        digits[0]++;
        value -= 100;
    }
    while (value >= 10) {
        digits[1]++;
        value -= 10;
    }
    digits[2] = value;
    for (i = 0; i < 3; i++) {
        if (i == 2) {
            started = 1;
        }
        if (digits[i] != 0 || started != 0) {
            started = 1;
            glyph = small_digit_font + digits[i] * GLYPH_BYTES;
            for (row = 0; row < GLYPH_ROWS; row++) {
                for (col = 0; col < GLYPH_COLS; col++) {
                    if (*glyph != 0) {
                        *dst = colour;
                    }
                    glyph++;
                    dst++;
                }
                dst += SCREEN_WIDTH - GLYPH_COLS;
            }
            dst += DIGIT_ADVANCE - GLYPH_ROWS * SCREEN_WIDTH;
        }
    }
}
