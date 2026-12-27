#include "game.h"

#define SCREEN_WIDTH 320
#define VIEW_HEIGHT 144      /* rows of the battle view above the panel */
#define LEVEL_HEIGHT 24      /* height of a unit runs 0 to -24 in a level */
#define STEP_DOWN_MIN (-16)  /* only from this low a position the unit drops */
#define PANEL_TEXT 0xbc68    /* place in the screen buffer */

/*
 * The record index of a cell: its object (byte 3) when both it and the
 * floor (byte 0) are set, else the floor.
 */
static int top_tile(unsigned char *cell)
{
    if (cell[0] == 0 || cell[3] == 0) {
        return cell[0];
    }
    return cell[3];
}


/*
 * @0003af20: the active unit at (y, x) drops one level (current_z - 1)
 * when the ground below it is gone or it has sunk a whole level; its entry
 * (and the three others of a big unit) move down and the view is redrawn.
 */
void step_unit_at(short y, short x)
{
    unsigned char *cell;
    struct mcd_rec *rec;

    if (current_unit->height <= STEP_DOWN_MIN) {
        cell = cell_address(x, y, current_z - 1);
        rec = &mcd_records[top_tile(cell)];

        if (rec->no_floor == 0 || current_unit->height == -LEVEL_HEIGHT) {
            current_unit->height += LEVEL_HEIGHT;
            current_entry->level--;
            if (current_entry->in_group != 0) {
                current_entry[1].level--;
                current_entry[2].level--;
                current_entry[3].level--;
            }
            current_z--;
            view_z = current_z;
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
        }
    }
}
