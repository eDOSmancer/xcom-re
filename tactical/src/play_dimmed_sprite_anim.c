#include "game.h"

#define ANIM_SLOTS 45        /* slots drawn at most: amount / 3 */
#define ANIM_FRAMES 18       /* frames, one copy to the screen each */
#define SCREEN_WIDTH 320
#define BLOCK_ROWS 144       /* rows of the saved block */
#define DWORDS_PER_ROW 80    /* 320 bytes as dwords */
#define SPRITE_WIDTH 128
#define SPRITE_COUNT 8       /* pictures of one sprite */
#define DIM_MASK 0xf0f0f0f0  /* keeps the high nibble of each byte */

/*
 * @000209d0: plays a dimmed animation of amount / 3 sprite slots over
 * ANIM_FRAMES frames. The screen block is copied aside, the screen is dimmed,
 * then each frame the block is restored and every slot waits or draws its next
 * picture. A slot of anim_slots is five shorts: the delay at the start,
 * the delay left, row, column, and the next picture.
 */
void play_dimmed_sprite_anim(short amount)
{
    short y_base = 16;
    short line;
    short x_base = 96;
    short count;
    short pass;
    short row;
    short picture;
    short dw;
    unsigned long *src;
    short column;
    unsigned long *dst;
    short *p;
    short i;

    dst = (unsigned long *)load_buffer;
    src = (unsigned long *)screen;
    count = amount / 3;
    if (count > ANIM_SLOTS) {
        count = ANIM_SLOTS;
    }
    for (line = 0; line < BLOCK_ROWS; line++) {
        for (dw = 0; dw < DWORDS_PER_ROW; dw++) {
            *dst++ = *src++;
        }
    }
    for (i = 0; i < count; i++) {
        p = anim_slots[i];
        p[1] = p[0];
        p[4] = 0;    /* the first picture */
    }
    clip_top = clip_left = 0;
    clip_right = SCREEN_WIDTH;
    clip_bottom = BLOCK_ROWS;
    dst = (unsigned long *)vga_memory;
    for (line = 0; line < BLOCK_ROWS; line++) {
        for (dw = 0; dw < DWORDS_PER_ROW; dw++) {
            *dst++ &= DIM_MASK;
        }
    }
    call_with_low_word(2);
    for (pass = 0; pass < ANIM_FRAMES; pass++) {
        src = (unsigned long *)load_buffer;
        dst = (unsigned long *)screen;
        for (line = 0; line < BLOCK_ROWS; line++) {
            for (dw = 0; dw < DWORDS_PER_ROW; dw++) {
                *dst++ = *src++;
            }
        }
        for (i = 0; i < count; i++) {
            p = anim_slots[i];
            p++;                 /* on the delay left from here on */
            if (*p != 0) {
                (*p)--;
            } else if (p[3] < SPRITE_COUNT) {
                picture = p[3];
                row = p[1] + y_base;
                column = p[2];
                column += x_base;
                draw_picture_clipped(column, row, (unsigned char *)
                        ((int)x1_pictures + x1_table[picture]),
                        SPRITE_WIDTH);
                p[3]++;
            }
        }
        call_with_low_word(1);
        copy_to_screen(1);
    }
    title_loaded = 0;
}
