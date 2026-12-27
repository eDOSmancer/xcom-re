#include "game.h"

#define MARK_COUNT 400
#define SLOT_COUNT 170
#define SLOT_KIND_TESTED 0x1b

/*
 * @0002f5c0: fill the byte plane source_map_2 again. The first level gets
 * light_open; upwards a column keeps that value until a level below it has
 * something in the first byte of its map cell, from there on it gets
 * light_roofed. Then stamp_min_pattern is run at every light source: map
 * parts with a light_source in their terrain record, cell marks of blast
 * kind 1, and key slots of the kind SLOT_KIND_TESTED that no entry holds.
 *
 * The loops number their counters by depth (i, j, k), so the same variable
 * is a row in one nest and a level in the next; one name for each axis
 * changes the stack slots.
 */
void fill_byte_plane(void)
{
    struct key_slot *slot = key_slots;
    short stride = level_cells * 4;
    short j;
    short i;
    short k;
    unsigned char fill;
    unsigned char *plane;
    unsigned char *upper;
    unsigned char *below;
    unsigned char *cell;
    unsigned char *walk;
    struct cell_mark *mark;

    plane = source_map_2;
    cell = (unsigned char *)map;
    for (i = 0; i < grid_height; i++) {
        for (j = 0; j < grid_width; j++, cell += 4, plane++) {
            below = cell;
            fill = *plane = light_open;
            upper = plane + level_cells;
            for (k = 1; k < grid_levels; k++) {
                if (*below != 0) {
                    fill = light_roofed;
                }
                *upper = fill;
                upper += level_cells;
                below += stride;
            }
        }
    }
    walk = (unsigned char *)map;
    for (i = 0; i < grid_levels; i++) {
        for (j = 0; j < grid_height; j++) {
            for (k = 0; k < grid_width; k++) {
                if (*walk != 0 && mcd_records[*walk].light_source != 0) {
                    stamp_min_pattern(source_map_2, j, k);
                }
                walk += 3;
                if (*walk != 0 && mcd_records[*walk].light_source != 0) {
                    stamp_min_pattern(source_map_2, j, k);
                }
                walk++;
            }
        }
    }
    for (i = 0, mark = cell_marks; i < MARK_COUNT; i++, mark++) {
        if (mark->blast_kind == 1) {
            stamp_min_pattern(source_map_2, mark->y_00, mark->x_01);
        }
    }
    for (i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind == SLOT_KIND_TESTED && slot->entry_index == -1) {
            stamp_min_pattern(source_map_2, slot->cell[0], slot->cell[1]);
        }
    }
}
