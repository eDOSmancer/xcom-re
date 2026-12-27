#include "game.h"

#define SCREEN_WIDTH 320
#define LINE_LONGS 40       /* a line of a window: 160 pixels, 4 at a time */
#define WINDOW_ROWS 96      /* rows of the whole window picture */
#define TOP_ROWS 15         /* rows of the three parts of the other picture */
#define FRAME_ROWS 52
#define BOTTOM_ROWS 29
#define PICTURE_TOP 0x3c00      /* offsets of those parts in interwin.dat */
#define PICTURE_BOTTOM 0x4560
#define PICTURE_FRAMES 0x5780
#define FRAME_BYTES 8320        /* 160 * 52 */
#define NO_WEAPON -1
#define SPRITE_WEAPON 5     /* first sprite of the weapons in inticon */
#define SPRITE_CENTRE 11    /* first sprite of the picture in the middle */
#define MIDDLE_RANGE 17     /* range at which the wire has no vertical part */
#define WIRE_DOTS 9
#define SHOTS 15            /* shots of one weapon under way */
#define BAR_ROWS 25         /* rows of the damage bar when it is full */
#define BAR_WIDTH 27
#define COLOUR_TEXT 0x5a
#define COLOUR_WIRE 0x5c
#define COLOUR_FRAME 0x5f   /* the damage bar leaves these pixels out */
#define COLOUR_DAMAGE 13

/*
 * @000301c0: draws the window of a link on the shadow screen, at one of the
 * four positions of the current layout; the record keeps the position. When
 * field_70 is set only a picture with an animation frame is shown. Else come
 * the picture, both weapons with their rounds and a wire up or down to their
 * range, the shots under way, the target, and a bar for the damage of the
 * craft. The timed text of the link is drawn in both cases.
 * Inferred: which loops share a counter.
 */
void draw_link_window(struct link_rec *link, short window)
{
    short row;
    short damage;
    short col;
    short step;
    unsigned char *bar;
    short j;
    short shade;
    short top;
    short i;
    short left;
    short k;
    unsigned char *cell;
    short sprite_2;
    unsigned char *cell_2;
    struct rec18 *weapon;
    unsigned long *src;
    struct unit_rec *info;
    unsigned long *dst;
    short frame;
    short sprite;

    info = link->p76;
    top = link_window_pos[link_count][window].top;
    left = link_window_pos[link_count][window].left;
    link->win_top = top;
    link->win_left = left;
    dst = (unsigned long *)shadow_screen + (left + top * SCREEN_WIDTH) / 4;
    if (link->field_70) {
        frame = link->field_74 - 5;
        src = (unsigned long *)((unsigned char *)interwin_data + PICTURE_TOP);
        for (row = 0; row < TOP_ROWS; row++) {
            for (col = 0; col < LINE_LONGS; col++) {
                *dst++ = *src++;
            }
            dst += LINE_LONGS;
        }
        src = (unsigned long *)((unsigned char *)interwin_data
                + PICTURE_FRAMES + frame * FRAME_BYTES);
        for (row = 0; row < FRAME_ROWS; row++) {
            for (col = 0; col < LINE_LONGS; col++) {
                *dst++ = *src++;
            }
            dst += LINE_LONGS;
        }
        src = (unsigned long *)((unsigned char *)interwin_data
                + PICTURE_BOTTOM);
        for (row = 0; row < BOTTOM_ROWS; row++) {
            for (col = 0; col < LINE_LONGS; col++) {
                *dst++ = *src++;
            }
            dst += LINE_LONGS;
        }
    } else {
        src = interwin_data;
        for (row = 0; row < WINDOW_ROWS; row++) {
            for (col = 0; col < LINE_LONGS; col++) {
                *dst++ = *src++;
            }
            dst += LINE_LONGS;
        }
        invert_link_zone(link);
        draw_link_sprite(link);
        print_decimal_at(link->distance, COLOUR_TEXT, top + 72, left + 116, 1);
        if (link->weapon_kind[0] != NO_WEAPON) {
            cell = shadow_screen + (top + 52) * SCREEN_WIDTH + left + 4;
            weapon = link->p7e[0];
            sprite = link->weapon_kind[0] + SPRITE_WEAPON;
            draw_indexed_sprite(cell, sprite, inticon_data, inticon_table);
            cell += 18 * SCREEN_WIDTH;
            print_decimal(info->rounds_1, COLOUR_TEXT, cell, 1);
            cell -= 3185;
            *cell++ = COLOUR_WIRE;
            *cell++ = COLOUR_WIRE;
            *cell = COLOUR_WIRE;
            if (weapon->range < MIDDLE_RANGE) {
                for (step = 0; step < MIDDLE_RANGE - weapon->range; step++) {
                    cell += SCREEN_WIDTH;
                    *cell = COLOUR_WIRE;
                }
            } else {
                for (i = 0; i < weapon->range - MIDDLE_RANGE; i++) {
                    cell -= SCREEN_WIDTH;
                    *cell = COLOUR_WIRE;
                }
            }
            for (i = 0; i < WIRE_DOTS; i++) {
                cell += 2;
                *cell = COLOUR_WIRE;
            }
        }
        if (link->weapon_kind[1] != NO_WEAPON) {
            cell_2 = shadow_screen + (top + 52) * SCREEN_WIDTH + left + 64;
            weapon = link->p7e[1];
            sprite_2 = link->weapon_kind[1] + SPRITE_WEAPON;
            draw_indexed_sprite(cell_2, sprite_2, inticon_data,
                    inticon_table);
            cell_2 += 18 * SCREEN_WIDTH;
            print_decimal(info->rounds_2, COLOUR_TEXT, cell_2, 1);
            cell_2 -= 3201;
            *cell_2-- = COLOUR_WIRE;
            *cell_2-- = COLOUR_WIRE;
            *cell_2 = COLOUR_WIRE;
            if (weapon->range < MIDDLE_RANGE) {
                for (i = 0; i < MIDDLE_RANGE - weapon->range; i++) {
                    cell_2 += SCREEN_WIDTH;
                    *cell_2 = COLOUR_WIRE;
                }
            } else {
                for (i = 0; i < weapon->range - MIDDLE_RANGE; i++) {
                    cell_2 -= SCREEN_WIDTH;
                    *cell_2 = COLOUR_WIRE;
                }
            }
            for (i = 0; i < WIRE_DOTS; i++) {
                cell_2 -= 2;
                *cell_2 = COLOUR_WIRE;
            }
        }
        for (k = 0; k < 2; k++) {
            for (j = 0; j < SHOTS; j++) {
                shade = link->field_24[k][j];
                if (shade != 0) {
                    if (link->weapon_kind[k] > 3) {
                        cell = (top + 76) * SCREEN_WIDTH + shadow_screen
                            + left + 40 + k + k;
                        shade_column(cell, link->distance, shade);
                    } else {
                        shade /= 8;
                        cell = (top + 74 - shade) * SCREEN_WIDTH
                            + shadow_screen + left + 40 + k + k;
                        shade_block(cell, link->weapon_kind[k]);
                    }
                }
            }
        }
        if (link->field_6c != 0) {
            bar = (top + 76) * SCREEN_WIDTH + shadow_screen + left + 41;
            shade_column(bar, link->distance, link->field_6c);
        }
        cell = (top + 40) * SCREEN_WIDTH + shadow_screen + left + 93;
        draw_indexed_sprite(cell, SPRITE_CENTRE + link->field_72, inticon_data,
                inticon_table);
        if (link->p76->damage != 0) {
            damage = link->p76->damage * BAR_ROWS
                / link->p7a->damage_capacity;
            if (damage != 0) {
                cell = shadow_screen + SCREEN_WIDTH * (top + 40)
                    + left + 88;
                shade = COLOUR_DAMAGE + blink_phase;
                for (row = 0; row < damage; row++) {
                    for (col = 0; col < BAR_WIDTH; col++) {
                        if (*cell != COLOUR_FRAME) {
                            *cell = shade;
                        }
                        cell++;
                    }
                    cell += SCREEN_WIDTH - BAR_WIDTH;
                }
            }
        }
    }
    draw_text_slot(link);
}
