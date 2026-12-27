#include "game.h"

#define SCREEN_WIDTH 320
#define FRAME_PICTURE 0x29     /* picture of basebits.pck: the empty frame */

/*
 * @00018780: draw the small map of base `index` at target: the frame, then a
 * 2 x 2 block for every square, darker while the module is being built.
 */
void draw_base_thumbnail(short index, unsigned char *target)
{
    struct base_rec *rec;
    unsigned char *dst;
    unsigned char *src;
    int fill;
    short row;
    short col;
    short k;
    short cell;
    unsigned char value;
    unsigned short offset;

    rec = baselist;
    rec += index;
    offset = basebits_table[FRAME_PICTURE];
    draw_sprite(target, (char *)basebits_pictures + offset, 0x20);
    if (index < 8 && !rec->unused) {
        target += 2 * SCREEN_WIDTH + 2;
        for (row = 0; row < 6; row++) {
            for (col = 0; col < 6; col++) {
                cell = rec->module[row][col];
                if (cell != -1) {
                    fill = 0x30;
                    if (rec->days_left[row][col] != 0) {
                        fill = 0x20;
                    }
                    if (cell < 16) {
                        target[0] = fill + 1;
                        target[SCREEN_WIDTH] = target[1] = fill + 3;
                        target[SCREEN_WIDTH + 1] = 5 + fill;
                    } else if (cell == 16) {
                        src = block_pixels;
                        dst = target;
                        for (k = 0; k < 4; k++) {
                            for (cell = 0; cell < 4; cell++) {
                                value = *src++;
                                value += fill;
                                *dst++ = value;
                            }
                            dst += SCREEN_WIDTH - 4;
                        }
                    }
                }
                target += 2;
            }
            target += 2 * SCREEN_WIDTH - 12;
        }
    }
}
