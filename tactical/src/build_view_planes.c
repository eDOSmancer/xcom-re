#include "game.h"

#define GRID_CELLS 29          /* the view planes hold 29 x 29 cells a level */
#define LEVEL_CELLS (GRID_CELLS * GRID_CELLS)
#define PLANE_CELLS (4 * LEVEL_CELLS)
#define NO_ENTRY 0xff

/*
 * @0003f570: fill the three planes of the 29 x 29 window at (y0, x0), four
 * levels each: for every cell the number of the entry, of the key slot and of
 * the cell mark that is there, 0xff (0xffff for marks) when there is none. Of
 * several key slots on one cell the one whose kind has the largest field_17
 * wins; on an empty cell the original looks up the kind of slot 0xff, past
 * the end of key_slots, but does not use the result. Levels below view_z are
 * left out, unless layer_view_mode is 2.
 * Inferred: which loops share y and x. One of several ways that give the order
 * of the last three stores; the frame slots do not decide between them.
 */
void build_view_planes(short y0, short x0)
{
    struct entry14 *entry;
    struct key_slot *slot;
    short y;
    short level_start;
    short x;
    short lowest;
    short kind;
    short mark_y;
    struct battle_unit *unit;
    short i;
    short mark_x;
    short z;
    short old_kind;
    struct cell_mark *mark;
    unsigned char old_slot;

    entry = entries;
    slot = key_slots;
    mark = cell_marks;
    if (layer_view_mode == 2) {
        lowest = 0;
    } else {
        lowest = view_z;
    }
    for (i = 0, entry_plane = unit_plane; i < PLANE_CELLS; i++) {
        *entry_plane++ = NO_ENTRY;
    }
    for (i = 0; i < 80; i++, entry++) {
        if (entry->is_active && (entry->taken_over
                    || (DAT_00073a46 != 0 && entry->side == 0))) {
            z = entry->level;
            if (z >= lowest) {
                unit = entry->source;
                if (unit->bit_0 == 0 && unit->health >= unit->stun) {
                    y = entry->y;
                    x = entry->x;
                    if (y >= y0 && x >= x0
                            && y < y0 + GRID_CELLS && x < x0 + GRID_CELLS) {
                        level_start = z * LEVEL_CELLS;
                        unit_plane[(y - y0) * GRID_CELLS + x - x0
                            + level_start] = i;
                    }
                }
            }
        }
    }
    slot_plane = item_plane;
    for (i = 0; i < PLANE_CELLS; i++) {
        *slot_plane++ = NO_ENTRY;
    }
    for (i = 0; i < 170; i++, slot++) {
        if (slot->kind != -1 && slot->entry_index == -1 && slot->key == -1
                && ((active_side == 0 && slot->is_marked)
                    || (active_side == 1 && slot->is_flagged))) {
            z = slot->cell[2];
            if (z >= lowest) {
                y = slot->cell[0];
                x = slot->cell[1];
                if (y >= y0 && x >= x0
                        && y < y0 + GRID_CELLS && x < x0 + GRID_CELLS) {
                    level_start = z * LEVEL_CELLS;
                    old_slot = item_plane[(y - y0) * GRID_CELLS + x - x0
                        + level_start];
                    old_kind = key_slots[old_slot].kind;
                    kind = slot->kind;
                    if (item_kinds[kind].field_17
                                > item_kinds[old_kind].field_17
                            || old_slot == NO_ENTRY) {
                        item_plane[(y - y0) * GRID_CELLS + x - x0
                            + level_start] = i;
                    }
                }
            }
        }
    }
    mark_plane = level_cell_table;
    for (i = 0; i < PLANE_CELLS; i++) {
        *mark_plane++ = -1;
    }
    for (i = 0; i < 400; i++, mark++) {
        if (mark->blast_kind != 0 && mark->flag_07 != 0) {
            z = mark->z_02;
            if (z >= lowest) {
                mark_y = mark->y_00;
                mark_x = mark->x_01;
                if (mark_y >= y0 && mark_x >= x0
                        && mark_y < y0 + GRID_CELLS
                        && mark_x < x0 + GRID_CELLS) {
                    level_start = z * LEVEL_CELLS;
                    level_cell_table[(mark_y - y0) * GRID_CELLS + mark_x
                        - x0 + level_start] = i;
                }
            }
        }
    }
}
