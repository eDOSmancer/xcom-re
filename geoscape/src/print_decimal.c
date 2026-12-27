#include "game.h"

/*
 * @00039d20: prints a signed decimal value at text_x, which it sets to x
 * first. The digits go from 1000000000 down, leading zeros are left out, and
 * a gap of 2 pixels follows each group of three digits when thousands_gap is
 * set. The glyph functions take the screen x as their third argument; a
 * nonzero small selects draw_small_char, zero selects draw_big_char.
 */
void print_decimal(int value, unsigned char colour, unsigned char *dst,
        short small)
{
    int divisor;
    short place;
    short seen;
    short digit;

    text_x = dst;
    if (value < 0) {
        if (small != 0) {
            draw_small_char('-', colour, text_x);
        } else {
            draw_big_char('-', colour, text_x);
        }
        value = -value;
    }
    divisor = 1000000000;
    seen = 0;
    place = 10;
    do {
        digit = 0;
        while (value >= divisor) {
            seen = 1;
            value -= divisor;
            digit++;
        }
        if (digit != 0 || seen || place == 1) {
            if (small != 0) {
                draw_small_char((unsigned char)('0' + digit), colour,
                                text_x);
            } else {
                draw_big_char((unsigned char)('0' + digit), colour,
                             text_x);
            }
            if (place % 3 == 1 && thousands_gap != 0) {
                text_x += 2;
            }
        }
        divisor /= 10;
        place--;
    } while (place > 0);
}
