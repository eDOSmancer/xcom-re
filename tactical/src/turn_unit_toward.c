#include "game.h"

#define DIRECTIONS 8          /* a unit faces one of 8 directions */
#define SCREEN_WIDTH 320
#define VIEW_HEIGHT 144       /* rows of the battle view above the panel */
#define VIEW_BYTES 0xb400
#define PANEL_TEXT 0xbc68     /* places in the screen buffer */
#define LEFT_ICON 0xb20
#define RIGHT_ICON 0xb10

/*
 * @0003a7f0: turn the unit of an entry step by step, the shorter way round,
 * until it faces dir, and draw each step. Stops early when the reaction
 * check of a step sets step_result or DAT_000723c8.
 */
void turn_unit_toward(struct entry14 *self, unsigned char dir)
{
    struct battle_unit *unit;
    short step;

    unit = self->source;
    if (dir >= unit->facing) {
        if (dir - DIRECTIONS / 2 > unit->facing) {
            step = -1;
        } else {
            step = 1;
        }
    } else {
        if (unit->facing - DIRECTIONS / 2 > dir) {
            step = 1;
        } else {
            step = -1;
        }
    }
    DAT_000723c8 = 0;
    while (unit->facing != dir) {
        if (DAT_000723c8 != 0 && DAT_000723de != 0) {
            break;
        }
        if (DAT_000723de != 1) {
            pay_step_cost(1, unit);
            if (step_result != 0) {
                break;
            }
        }
        origin_search_done = 0;
        origin_search_fwd_done = 0;
        unit->facing += step;
        if (unit->facing == DIRECTIONS) {
            unit->facing = 0;
        }
        if (unit->facing == 0xff) {
            unit->facing = DIRECTIONS - 1;
        }
        if (DAT_000723de == 1) {
            collect_sector_entries(current_x, current_y, current_z,
                         current_unit->facing, 0x14);
        } else {
            refresh_unit_view();
        }
        if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
            clip_left = 0;
            clip_right = SCREEN_WIDTH;
            clip_top = 0;
            clip_bottom = VIEW_HEIGHT;
            draw_view_window();
            copy_screen_range(1, screen, screen + VIEW_BYTES);
        }
    }

    unpack_picture(icons_picture, screen);
    if (DAT_00073a46 == 0) {
        draw_small_number(layer_view_mode, 15, screen + PANEL_TEXT);
        darken_mode_block();
        draw_number_boxes();
        if (path_shown != 0) {
            copy_tile_transparent(screen + LEFT_ICON, 0);
        }
        if (DAT_000726f0 != 0) {
            copy_tile_transparent(screen + RIGHT_ICON, 1);
        }
        draw_unit_item_panels();
        draw_unit_bars();
    }
}
