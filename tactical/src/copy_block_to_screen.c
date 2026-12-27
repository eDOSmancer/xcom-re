#include "game.h"

#define SCREEN_WIDTH 320

/*
 * @00039ff0: copy the picture at block_buffer into the clip rectangle of
 * the screen buffer.
 */
void copy_block_to_screen(void)
{
    short x;
    short y;
    unsigned char *src = block_buffer;
    unsigned char *dst;

    if (block_valid != 0) {
        dst = (screen + (block_y_start * SCREEN_WIDTH)) + block_x_start;
        for (y = block_y_start; y < block_y_end; y++) {
            for (x = block_x_start; x < block_x_end; x++) {
                *dst = *src;
                dst++;
                src++;
            }
            dst += (SCREEN_WIDTH + block_x_start) - block_x_end;
        }
    }
}
