#include "game.h"

/*
 * @000366a0: draws the number value (0 to 9999) in the small font, from text
 * position x, in the given colour. Leading zeros are not drawn, but a value
 * of 0 is drawn as one digit. A non-zero mode draws with draw_small_char, a
 * zero mode with draw_big_char. Each character moves text_x on, so every call
 * takes text_x again.
 */
void draw_number(short value, unsigned char colour, unsigned char *dst,
        short mode)
{
    short thousands = 0;
    short hundreds = 0;
    short tens = 0;

    text_x = dst;
    while (value >= 1000) {
        value -= 1000;
        thousands++;
    }
    while (value >= 100) {
        value -= 100;
        hundreds++;
    }
    while (value >= 10) {
        value -= 10;
        tens++;
    }
    if (thousands != 0) {
        if (mode != 0) {
            draw_small_char(thousands + '0', colour, text_x);
            draw_small_char(hundreds + '0', colour, text_x);
            draw_small_char(tens + '0', colour, text_x);
            draw_small_char(value + '0', colour, text_x);
        } else {
            draw_big_char(thousands + '0', colour, text_x);
            draw_big_char(hundreds + '0', colour, text_x);
            draw_big_char(tens + '0', colour, text_x);
            draw_big_char(value + '0', colour, text_x);
        }
        return;
    }
    if (hundreds != 0) {
        if (mode != 0) {
            draw_small_char(hundreds + '0', colour, text_x);
            draw_small_char(tens + '0', colour, text_x);
            draw_small_char(value + '0', colour, text_x);
        } else {
            draw_big_char(hundreds + '0', colour, text_x);
            draw_big_char(tens + '0', colour, text_x);
            draw_big_char(value + '0', colour, text_x);
        }
        return;
    }
    if (tens != 0) {
        if (mode != 0) {
            draw_small_char(tens + '0', colour, text_x);
            draw_small_char(value + '0', colour, text_x);
        } else {
            draw_big_char(tens + '0', colour, text_x);
            draw_big_char(value + '0', colour, text_x);
        }
        return;
    }
    if (mode != 0) {
        draw_small_char(value + '0', colour, text_x);
    } else {
        draw_big_char(value + '0', colour, text_x);
    }
}
