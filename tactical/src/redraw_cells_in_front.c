#include "game.h"

/*
 * @0003e060: redraws the map cells that lie in front of the walking unit,
 * after the unit itself was drawn on the cell (current_y, current_x). Each
 * facing has its own list of cells, and a longer one for a unit that covers
 * four cells. In view mode 2 every lower level follows with one large list,
 * moved by a row and a column for each level.
 */
void redraw_cells_in_front(void)
{
    short row = current_y;
    unsigned char facing = current_unit->facing;
    short col = current_x;
    short level = view_z;
    short count;
    struct cell_ref *list;

    switch (facing) {
    case 0:
        if (current_entry->in_group) {
            count = 18;
            list = DAT_00074186;
        } else {
            count = 12;
            list = DAT_00073f46;
        }
        break;
    case 1:
        if (current_entry->in_group) {
            count = 21;
            list = DAT_000741f2;
        } else {
            count = 15;
            list = DAT_00073f8e;
        }
        break;
    case 2:
        if (current_entry->in_group) {
            count = 18;
            list = DAT_00074270;
        } else {
            count = 12;
            list = DAT_00073fe8;
        }
        break;
    case 3:
        if (current_entry->in_group) {
            count = 15;
            list = DAT_000742dc;
        } else {
            count = 9;
            list = DAT_00074030;
        }
        break;
    case 4:
        if (current_entry->in_group) {
            count = 18;
            list = DAT_00074336;
        } else {
            count = 12;
            list = DAT_00074066;
        }
        break;
    case 5:
        if (current_entry->in_group) {
            count = 21;
            list = DAT_000743a2;
        } else {
            count = 15;
            list = DAT_000740ae;
        }
        break;
    case 6:
        if (current_entry->in_group) {
            count = 18;
            list = DAT_00074420;
        } else {
            count = 12;
            list = DAT_00074108;
        }
        break;
    case 7:
        if (current_entry->in_group) {
            count = 15;
            list = DAT_0007448c;
        } else {
            count = 9;
            list = DAT_00074150;
        }
        break;
    }
    draw_cell_list(list, count, row, col, level);
    if (layer_view_mode == 2 && view_z > 0) {
        for (level = view_z - 1; level >= 0; level--) {
            draw_cell_list(lower_level_cells, 72, row, col, level);
            row++;
            col++;
        }
    }
}
