#include "game.h"

#define SCREEN_WIDTH 320 /* bytes per line in mode 13h */
#define RAMP_FIRST 0xe0 /* colours 0xe0 to 0xef are darkened */
#define RAMP_STEP 10 /* how far down a colour of the ramp moves */

/*
 * @00025fb0: darken a width by height rectangle of the screen, at column x
 * and line row * height + top. Each colour from 0xe0 to 0xef moves down by
 * RAMP_STEP, but not below RAMP_FIRST. Other colours are left alone.
 */
void darken_rect(short row, short height, short top, short x, short width)
{
    unsigned char *pixel;
    short colour;
    short line;
    short column;

    pixel = shadow_screen + (row * height + top) * SCREEN_WIDTH + x;
    for (line = 0; line < height; line++) {
        for (column = 0; column < width; column++) {
            colour = *pixel;
            if (colour > 0xdf && colour < 0xf0) {
                colour -= RAMP_STEP;
                if (colour < RAMP_FIRST) {
                    colour = RAMP_FIRST;
                }
                *pixel = colour;
            }
            pixel++;
        }
        pixel += SCREEN_WIDTH - width;
    }
}
