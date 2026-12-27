#include "game.h"

#define SCREEN_WIDTH 320
#define VIEW_HEIGHT 144      /* rows of the battle view above the panel */
#define LEVEL_HEIGHT 24      /* height of a unit runs 0 to -24 in a level */
#define STEP_UP_MIN 16       /* from this height up the unit may climb */
#define SLOPE_SHOWN (-14)    /* a ground level above this is animated */
#define TOP_LEVEL 16         /* height when it arrives on a level */
#define PANEL_TEXT 0xbc68    /* place in the screen buffer */

/*
 * @0003a9e0: the active unit (current_unit, with its entry current_entry) at
 * the point (current_y, current_x, current_z) climbs to the next
 * level while the floor under it is gone, redrawing the view. When it
 * cannot climb, it only sets or clears bit 2 of the unit's flags.
 */
void step_unit_up(void)
{
    unsigned char *cell;
    struct mcd_rec *rec;
    short moved;
    short redraw;

    cell = cell_address(current_x, current_y,
                                         current_z);
    rec = &mcd_records[cell[0]];
    moved = 0;
    redraw = 0;
    if ((current_unit->bit_1 == 0 || current_unit->height >= STEP_UP_MIN)
        && current_z + 1 < grid_levels) {
        while (rec->no_floor != 0 && current_z < grid_levels - 1
               && rec->t_level != -LEVEL_HEIGHT) {
            cell = cell_address(current_x, current_y,
                                                 current_z + 1);
            rec = &mcd_records[cell[0]];
            if (cell[3] != 0) {
                rec = &mcd_records[cell[3]];
            }
            if (rec->t_level == -LEVEL_HEIGHT) {
                continue;
            }
            moved = 1;
            if (rec->t_level > SLOPE_SHOWN) {
                if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
                    step_unit_to_level(TOP_LEVEL);
                }
                redraw = 1;
            }
            current_entry->level++;
            if (current_entry->in_group != 0) {
                current_entry[1].level++;
                current_entry[2].level++;
                current_entry[3].level++;
            }
            current_z++;
            view_z = current_z;
            current_unit->height = -TOP_LEVEL;
        }
        if (moved != 0) {
            if (cell[3] != 0) {
                rec = &mcd_records[cell[3]];
            }
            if (redraw != 0) {
                if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
                    step_unit_to_level(rec->t_level);
                }
            }
            current_unit->height = rec->t_level;
            refresh_unit_view();
            if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
                clip_left = 0;
                clip_right = SCREEN_WIDTH;
                clip_top = 0;
                clip_bottom = VIEW_HEIGHT;
                draw_view_window();
                unpack_picture(icons_picture, screen);
                if (active_side == 0) {
                    draw_small_number(layer_view_mode, 15,
                                      screen + PANEL_TEXT);
                    darken_mode_block();
                }
            }
            DAT_00073a1c = 1;
            rec = &mcd_records[cell[0]];
            if (rec->no_floor != 0) {
                current_unit->bit_2 = 0;
            }
            DAT_0008d53e = 0;
        }
    } else if (rec->no_floor != 0) {
        if (current_unit->bit_1 != 0
            && current_z != grid_levels - 1) {
            current_unit->bit_2 = 1;
        }
    } else {
        current_unit->bit_2 = 0;
    }
}
