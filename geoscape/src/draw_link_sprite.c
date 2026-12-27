#include "game.h"

#define SPRITE_SIZE 13      /* sprites are 13 x 13 pixels */
#define SPRITE_BYTES 169
#define SCREEN_STRIDE 320   /* bytes per row of the screen buffer */
#define SHADE_LO 0x70       /* shade range: 0x70 to 0x7f */
#define SHADE_HI 0x80
#define SHADE_BIAS 0x10
#define SHADE_FLOOR 0x6b

/*
 * @00030c00: draw the sprite of a link record on the screen, 13 x 13 pixels.
 * anim_frame chooses it: 0 gives sprite field_0c + countdown, a value above 80
 * sprite (anim_frame - 80) / 2, anything else none. Pixels of the sprite that
 * are not 0 shade the screen by the rule of shade_block, twice as strong
 * when countdown is not 0. Above a distance of 0x218 the top is cut off.
 */
void draw_link_sprite(struct link_rec *link)
{
    short x;
    unsigned char c;
    unsigned char *bitmap;
    short col;
    short row;
    unsigned char *screen;
    short factor;
    short y;
    short frame;
    short clip;
    short draw;

    clip = 0;
    draw = 1;
    factor = 1;
    screen = shadow_screen;
    frame = link->anim_frame;
    if (frame != 0) {
        if (frame > 80) {
            bitmap = link_sprite_pictures + (frame - 80) / 2 * SPRITE_BYTES;
        } else {
            draw = 0;
        }
    } else {
        bitmap = link_sprite_pictures
            + (link->field_0c + link->countdown) * SPRITE_BYTES;
    }
    if (link->distance < 0x288 && draw != 0) {
        row = (0x250 - link->distance) / 8 + (link->win_top + 3);
        col = link->win_left + 0x23;
        row -= 6;
        if (link->distance > 0x218) {
            clip = (0x218 - link->distance) / 8;
            row += clip;
            bitmap += clip * SPRITE_SIZE;
        }
        screen += row * SCREEN_STRIDE + col;
        if (link->countdown != 0) {
            factor = 2;
        }
        for (y = clip; y < SPRITE_SIZE; y++) {
            for (x = 0; x < SPRITE_SIZE; screen++, x++, bitmap++) {
                if (*bitmap != 0) {
                    c = *screen;
                    if (c >= SHADE_LO && c < SHADE_HI) {
                        if (c < cycle_phase) {
                            c -= *bitmap * factor;
                            if (c < SHADE_LO) {
                                c += SHADE_BIAS;
                                if (c < cycle_phase) {
                                    c = SHADE_LO
                                        - ((unsigned char)cycle_phase - c);
                                    if (c < SHADE_FLOOR) {
                                        c = SHADE_FLOOR;
                                    }
                                }
                            }
                        } else {
                            c -= *bitmap * factor;
                            if (c < cycle_phase) {
                                c = SHADE_LO
                                    - ((unsigned char)cycle_phase - c);
                                if (c < SHADE_FLOOR) {
                                    c = SHADE_FLOOR;
                                }
                            }
                        }
                    }
                    *screen = c;
                }
            }
            screen += SCREEN_STRIDE - SPRITE_SIZE;
        }
    }
}
