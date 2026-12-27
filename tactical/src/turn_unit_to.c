#include "game.h"

/* @000232e0: turns the unit of an entry towards a facing, one step at a
 * time, redrawing the picture of the battle as it goes. */
void turn_unit_to(struct entry14 *entry, unsigned char facing)
{
    struct battle_unit *unit;
    short cur;
    short step;

    unit = entry->source;
    cur = unit->facing + unit->turn_offset;
    if (cur > 7) {
        cur -= 8;
    }
    if (facing >= cur) {
        if (facing - 4 > cur) {
            step = -1;
        } else {
            step = 1;
        }
    } else {
        if (cur - 4 > facing) {
            step = 1;
        } else {
            step = -1;
        }
    }
    while (cur != facing) {
        pay_step_cost(1, unit);
        if (step_result != 0) {
            break;
        }
        unit->turn_offset += step;
        cur += step;
        if (unit->turn_offset == 8) {
            unit->turn_offset = 0;
        } else if (unit->turn_offset == 0xff) {
            unit->turn_offset = 7;
        }
        if (cur == 8) {
            cur = 0;
        }
        if (cur == -1) {
            cur = 7;
        }
        if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
            draw_view_window();
            copy_screen_range(1, screen, screen + 0xb400);
        }
    }
    unpack_picture(icons_picture, screen);
    draw_small_number(layer_view_mode, 0xf, screen + 0xbc68);
    darken_mode_block();
    if (DAT_00073a46 == 0) {
        draw_number_boxes();
        if (path_shown != 0) {
            copy_tile_transparent(screen + 0xa10, 0);
        }
        if (DAT_000726f0 != 0) {
            copy_tile_transparent(screen + 0xb10, 1);
        }
        draw_unit_item_panels();
        draw_unit_bars();
    }
}
